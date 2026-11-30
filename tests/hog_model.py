"""Authored archive views/strings, explicit BIOS comparison contracts."""
import ctypes
def u(v):return v&0xffffffff
def s(v):return(v&0x7fffffff)-(v&0x80000000)
def norm(a):return a|0x80000000 if 0<=a<0x200000 else a
class Memory:
 def __init__(self,ram,arena,base,physical=False):self.ram,self.arena,self.base,self.physical=ram,arena,base,physical
 def clone(self):return Memory(self.ram.copy(),self.arena.copy(),self.base)
 def locate(self,a,width):
    a=norm(u(a))
    if a%width:raise ValueError('unaligned authored access')
    if 0x80000000<=a and a+width<=0x80200000:return self.ram,a-0x80000000
    if self.base<=a and a+width<=self.base+len(self.arena)-0x100:return self.arena,a-self.base
    raise ValueError(('outside authored memory',hex(a),width))
 def read(self,a,width=4):
    buf,off=self.locate(a,width);return int.from_bytes(ctypes.string_at(norm(u(a)),width)if self.physical else buf[off:off+width],'little')
 def write(self,a,v,width=4):
    buf,off=self.locate(a,width);raw=(v&((1<<(width*8))-1)).to_bytes(width,'little')
    if self.physical:ctypes.memmove(norm(u(a)),raw,width)
    else:buf[off:off+width]=raw
 def string(self,a):
    result=[]
    for i in range(64):
        byte=self.read(u(a+i),1)
        if byte==0:return bytes(result)
        result.append(byte)
    raise ValueError('bounded authored string')
class Contract:
 def __init__(self,m,handle,output,case,profile):self.m,self.handle,self.output,self.case,self.profile,self.events=m,handle,output,case,profile,[]
 def compare(self,left,right):
    m=self.m;call=len(self.events)
    if call>=12:raise ValueError('bounded compare calls')
    a,b=m.string(left),m.string(right);self.events.append((left,right,a.hex(),b.hex(),m.read(self.handle)))
    if self.profile=='standard':
        for x,y in zip(a+b'\0',b+b'\0'):
            if x!=y:return u(x-y)
        return 0
    # Mutation is intentional and is not claimed as real BIOS strcmp behavior.
    target=0x80022000 if(self.case+call)%2 else 0x80021000
    if self.case%7 in[0,1,2,3]:m.write(self.handle,target)
    if self.case%7 in[1,2,3,4]:
        image=m.read(self.handle);m.write(image+4,[0,1,3,0xffffffff,5][(self.case+call)%5]);m.write(image+12,0xc0 if call%2 else 0x80)
    if self.case%7==5:m.write(left,0,1)
    if self.case%7==6:m.write(self.output,0xaabbccdd)
    return[0,1,0xffffffff,0x80000000,0,0x100][(self.case+call)%6]
def model(name,m,args,contract):
 log=[]
 def read(a,width=4):a=u(a);log.append(('read',a,width));return m.read(a,width)
 def write(a,v,width=4):a=u(a);log.append(('write',a,width));m.write(a,v,width)
 handle,query,output=args
 if handle==0:return 1,log
 image=read(handle)
 if image==0:return 1,log
 if name=='EGSHogGetBlock':
    if output==0:return 1,log
    if s(query)<0:return 14,log
    if s(query)>=s(read(image+4)):return 14,log
    entry_address=u(image+read(image+8)+4*query);payload=u(image+read(image+16));entry=read(entry_address)
    write(output,u(payload+entry));return 0,log
 if query==0 or output==0:return 1,log
 offset=index=0
 if s(read(image+4))<=0:return 5,log
 for iteration in range(16):
    image=read(handle);names=u(image+read(image+12))
    if contract.compare(query,u(names+offset))==0:break
    image=read(handle);names=u(image+read(image+12));byte=read(names+offset,1);offset=u(offset+1)
    if byte:
        cursor=u(names+offset)
        for _ in range(64):
            byte=read(cursor,1);cursor=u(cursor+1);offset=u(offset+1)
            if byte==0:break
        else:raise ValueError('bounded name skip')
    image=read(handle);count=s(read(image+4));index+=1
    if index>=count:break
 else:raise ValueError('bounded archive traversal')
 image=read(handle)
 if index>=s(read(image+4)):return 5,log
 entry_address=u(image+read(image+8)+4*index);payload=u(image+read(image+16));entry=read(entry_address)
 write(output,u(payload+entry));return 0,log
def state(base,length,name,case,rng):
 m=Memory(bytearray(0x200000),bytearray(rng.randbytes(length)),base)
 images=[0x80021000,0x80022000];packed=[b'',b'a',b'A',b'xyz',b'\x80\xff'];counts=[-1,0,1,2,5,0x7fffffff]
 for image in images:
    m.write(image,0x12345678);m.write(image+4,counts[(case//3)%len(counts)]);m.write(image+8,0x40);m.write(image+12,0x80);m.write(image+16,rng.getrandbits(32))
    for i in range(8):m.write(image+0x40+4*i,rng.getrandbits(32))
    for off,values in[(0x80,packed),(0xc0,list(reversed(packed)))]:
        data=b'\0'.join(values)+b'\0';buf,pos=m.locate(image+off,1);buf[pos:pos+len(data)]=data
 handles=[base+0x100,0,4,0x80000004,images[0]-4,images[0]+4,images[0]+8,images[0]+0x40]
 handle=handles[case%len(handles)];m.write(handle,images[(case//5)%2]if case%11 else 0)
 query=base+0x180
 value=[b'',b'a',b'xyz',b'absent',b'\x80\xff'][case%5];buf,pos=m.locate(query,1);buf[pos:pos+len(value)+1]=value+b'\0'
 if case%19==0:query=0
 elif case%17==0:query=0x20;m.write(query,0)
 output=[base+0x240,0,handle,images[0]+4,images[0]+8,images[0]+12,images[0]+16,images[0]+0x40,query,8,images[1]+4][(case//2)%11]
 if name=='EGSHogGetBlock':query=u([-1,0,1,4,5,0x7fffffff,0x80000000][(case//7)%7])
 args=[handle,query,output];args_address=base+0x300
 for i,a in enumerate(args):m.write(args_address+4*i,a)
 result=[base+0x380,output,handle,images[0]+4,images[1]+4,8][(case//3)%6]
 return m,args,args_address,result
