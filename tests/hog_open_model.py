"""Independent authored file/heap contracts and sparse caller-memory oracle."""
import ctypes,struct

SLOTS={'EGSHogOpen_Common':(0x800df83c,0x800d94c8,352),'EGSHogOpenWithBuffer':(0x800dfae4,0x800d9770,144),'EGSHogOpen':(0x800dfb74,0x800d9800,120)}
CALLEES={1:(0x800de414,0x800d8034),2:(0x800de4a4,0x800d80c4),3:(0x800df148,0x800d8dd4),4:(0x800df198,0x800d8e24),5:(0x800df3b0,0x800d903c),6:(0x800deef4,0x800d8b80),7:(0x800ddc34,0x800d7854)}
def norm(a):return a|0x80000000 if 0<=a<0x200000 else a
def filename(proto):return 0x8001386c if proto else 0x800139e0
def sentinel(proto):return 0x8010ff64 if proto else 0x80116624
class InvalidState(ValueError):pass

class Memory:
 def __init__(self,regions,base,length,physical=False,resolver=None):
    self.regions,self.base,self.length=regions,base,length
    self.physical,self.resolver=physical,resolver
    self.locals=set();self.scratch=(base+length-0x100,base+length)
 def clone(self):
    low=self.regions[0].copy();regions={a:b.copy()for a,b in self.regions.items()if a not in[0,0x80000000]};regions[0]=low;regions[0x80000000]=low
    return Memory(regions,self.base,self.length)
 def locate(self,a,width):
    a=norm(a&0xffffffff)
    for start,data in self.regions.items():
        if start<=a and a+width<=start+len(data):return data,a-start
    raise InvalidState(('unmapped authored range',hex(a),width))
 def pointer(self,a):
    a=norm(a&0xffffffff)
    return int(self.resolver(a))if self.resolver else a
 def read(self,a,width=4):
    if width==4 and a%4:raise InvalidState('unaligned word')
    if self.physical:
        if a not in self.locals:self.locate(a,width)
        return int.from_bytes(ctypes.string_at(self.pointer(a),width),'little')
    data,offset=self.locate(a,width);return int.from_bytes(data[offset:offset+width],'little')
 def write(self,a,value,width=4):self.write_bytes(a,(value&((1<<(width*8))-1)).to_bytes(width,'little'))
 def write_bytes(self,a,raw):
    if self.physical:
        if a not in self.locals:self.locate(a,len(raw))
        ctypes.memmove(self.pointer(a),raw,len(raw))
    else:
        data,offset=self.locate(a,len(raw));data[offset:offset+len(raw)]=raw
 def text(self,a):
    if self.physical:
        # Native const filename can live in the host image/window, not guestRAM.
        return ctypes.string_at(self.pointer(a),11)
    data,offset=self.locate(a,11);return bytes(data[offset:offset+11])
 def install(self):
    for a,data in self.regions.items():
        if a:ctypes.memmove(self.pointer(a),bytes(data),len(data))
 def snapshot(self):
    rows={}
    for a,data in self.regions.items():
        if a==0:continue
        raw=ctypes.string_at(self.pointer(a),len(data))if self.physical else bytes(data)
        if a==self.base:
            cut=self.scratch[0]-a;raw=raw[:cut]
        rows[a]=raw
    return rows

class Contract:
 def __init__(self,memory,plan,proto):
    self.m,self.plan,self.proto=memory,plan,proto
    self.events=[];self.allocations=0;self.frees=0;self.size_output=None;self.errors=[]
 def mutate(self,stage):
    p=self.plan;m=self.m
    if stage in p['mutate_out']:
        m.write(p['output'],p['h2']if stage!='free'else p['h3'])
    if stage=='alloc2' and p['mutate_args']:
        m.write(p['args']+16,0xffffffff)
    if stage=='assert' and p['mutate_size']and self.size_output is not None:
        m.write(self.size_output,p['assert_size'])
 def call(self,kind,a=0,b=0,c=0,d=0):
    p,m=self.plan,self.m
    if kind==1:
        self.allocations+=1;ordinal=self.allocations
        self.events.append(('malloc',a));self.mutate('alloc'+str(ordinal))
        return 0 if p['fail_alloc']==ordinal else p['h1']if ordinal==1 else p['image']
    if kind==2:
        self.events.append(('free',a));self.frees+=1
        if self.frees==1:self.mutate('free')
        return 0
    if kind==3:
        if p.get('real_size'):
            raise AssertionError('Real size helper must execute, not be a contract hook')
        self.events.append(('size',a));m.locals.add(b);self.size_output=b
        if p['size_status']==0:m.write(b,p['size'])
        self.mutate('size');return p['size_status']
    if kind==4:
        self.events.append(('read',a,b,c));m.locals.add(d)
        m.write(d,p['reported_read']);self.mutate('read')
        if p['read_status']==0:
            payload=p['payload'][:min(c,len(p['payload']))]
            if payload:m.write_bytes(b,payload)
        return p['read_status']
    if kind==5:
        m.locals.add(a);self.events.append(('close',m.read(a)))
        m.write(a,p['closed_file']);self.mutate('close');return p['close_status']
    if kind==6:
        self.events.append(('open',a));m.locals.add(b)
        if p['open_status']==0:m.write(b,p['opened_file'])
        self.mutate('open');return p['open_status']
    if kind==7:
        self.events.append(('assert',a,b,m.text(c),d));self.mutate('assert');return 0
    raise AssertionError(('unknown contract',kind))

def reference(name,m,p,proto,args):
    c=Contract(m,p,proto);scratch=m.base+m.length-0x80;file_slot,size_slot,read_slot=scratch-0x60,scratch-0x5c,scratch-0x58
    if name=='EGSHogOpen_Common':file,unused,out,buffer,capacity=args;m.write(file_slot,file)
    else:
        name_word,unused,out=args[:3];buffer,capacity=args[3:5]if name=='EGSHogOpenWithBuffer'else(0,0)
        if name_word==0 or name_word==sentinel(proto)or out==0:return 1,c
        status=c.call(6,name_word,file_slot)
        if status:return status,c
    h=c.call(1,8);m.write(out,h)
    if h==0:return 3,c
    if p.get('real_size'):
        file_word=m.read(file_slot)
        if file_word==0:status=1
        else:
            size=m.read(file_word+4)
            if m.read(file_word+8)&0x80000000==0:size=((((size+0x7ff)&0xffffffff)>>11)<<11)&0xffffffff
            m.write(size_slot,size);status=0
    else:status=c.call(3,m.read(file_slot),size_slot)
    if status:
        c.call(5,file_slot);c.call(2,m.read(out));return status,c
    if buffer:
        if capacity<m.read(size_slot):c.call(7,1,0,filename(proto),216)
        m.write(m.read(out),buffer)
    else:
        image=c.call(1,m.read(size_slot));m.write(m.read(out),image)
        if m.read(m.read(out))==0:return 3,c
    image=m.read(m.read(out));status=c.call(4,m.read(file_slot),image,m.read(size_slot),read_slot)
    if status:c.call(5,file_slot)
    else:status=c.call(5,file_slot)
    if status==0:return 0,c
    c.call(2,m.read(m.read(out)));c.call(2,m.read(out));return status,c

def state(base,length,proto,case,rng,name,arena=0x80020000):
    low=bytearray(rng.randbytes(0x100));file_base=filename(proto)&~0xff
    regions={base:bytearray(rng.randbytes(length)),arena:bytearray(rng.randbytes(0x4000)),file_base:bytearray(rng.randbytes(0x100)),0:low,0x80000000:low}
    m=Memory(regions,base,length);m.write_bytes(filename(proto),b's/egshog.c\0')
    h1,h2,h3,image,buffer=arena+0x100,arena+0x200,arena+0x300,arena+0x1000,arena+0x2000
    for h in[h1,h2,h3]:m.write(h,buffer);m.write(h+4,0xa55ac33c)
    for at in[image,buffer]:m.write(at,buffer);m.write(at+4,2);m.write(at+8,0x20);m.write(at+12,0x40);m.write(at+16,0x80)
    scenario=case%16;outputs=[arena+0x40,h1,h1+4,h2,h2+4,base+0x880,0];output=outputs[(case//16)%len(outputs)]
    size_status=[0,4,0x80000001,0xffffffff][(case//7)%4]if scenario==2 else 0
    read_status=[4,0x80000002,0xffffffff][(case//11)%3]if scenario in[5,9,11]else 0
    close_status=[7,0x80000003,0xffffffff][(case//13)%3]if scenario in[6,9,10,11]else 0
    p=dict(output=output,args=base+0x880,h1=h1,h2=h2,h3=h3,image=image,size=0x100 if scenario!=15 else 0,size_status=size_status,read_status=read_status,close_status=close_status,open_status=0x80000004 if scenario==14 else 0,fail_alloc=1 if scenario==1 else 2 if scenario==3 else 0,opened_file=rng.getrandbits(32),closed_file=rng.getrandbits(32),reported_read=rng.getrandbits(32),mutate_out=set(),mutate_args=scenario==7,mutate_size=scenario==10,assert_size=0x80)
    p['payload']=struct.pack('<5I',buffer,2,0x20,0x40,0x80)+bytes(12)+struct.pack('<2I',4,12)+bytes(24)+b'alpha\0beta\0'+bytes(21)+bytes(range(32))
    if scenario==7:p['mutate_out'].add('alloc2')
    if scenario in[4,10]:p['mutate_out'].add('assert')
    if scenario in[5,6,9,11]:p['mutate_out'].add('close')
    if scenario in[5,11]:p['mutate_out'].add('free')
    if scenario==9:p['mutate_out'].add('read')
    if scenario==2:p['mutate_out'].add('size')
    name_word=[base+0x400,0,sentinel(proto),sentinel(proto)&0x1fffff][(case//80)%4]
    m.write_bytes(base+0x400,b'authored.hog\0')
    b=buffer if scenario in[4,6,10,12]else 0
    if scenario==12 and arena==0x80020000:b&=0x1fffff
    capacity=0 if scenario in[4,10]else 0x100
    args=[rng.getrandbits(32),rng.getrandbits(32),output,b,capacity]if name=='EGSHogOpen_Common'else[name_word,rng.getrandbits(32),output,b,capacity]if name=='EGSHogOpenWithBuffer'else[name_word,rng.getrandbits(32),output]
    for i,value in enumerate(args):m.write(p['args']+4*i,value)
    return m,p,args
