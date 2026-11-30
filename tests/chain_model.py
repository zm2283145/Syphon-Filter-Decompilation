"""Authored real archive→texture chain, external BIOS/TIM responses only."""
import ctypes
def u(v):return v&0xffffffff
def s(v):return(v&0x7fffffff)-(v&0x80000000)
def norm(v):return v|0x80000000 if 0<=v<0x200000 else v
def slots(proto):return(0x8010f864,0x80116c58)if proto else(0x80115ef4,0x8011aad0)
HANDLE=0x80020000;IMAGE_A=0x80021000;IMAGE_B=0x80022000;KEY_A=0x80025000;KEY_OLD=0x80025020;KEY_B=0x80025040
class Memory:
 def __init__(self,ram,arena,base,footfx,physical=False,host_footfx=None):self.ram,self.arena,self.base,self.footfx,self.physical,self.host_footfx=ram,arena,base,footfx,physical,host_footfx
 def clone(self):return Memory(self.ram.copy(),self.arena.copy(),self.base,self.footfx)
 def locate(self,a,width):
    a=norm(u(a))
    if a%width:raise ValueError('unaligned authored access')
    if 0x80000000<=a and a+width<=0x80200000:return self.ram,a-0x80000000
    if self.base<=a and a+width<=self.base+len(self.arena)-0x100:return self.arena,a-self.base
    raise ValueError(('outside authored data',hex(a),width))
 def host(self,a,width):
    a=norm(u(a))
    if self.host_footfx and self.footfx<=a<self.footfx+88:
        if a+width>self.footfx+88:raise ValueError('outside bounded footfx span')
        return self.host_footfx+a-self.footfx
    return a
 def read(self,a,width=4):
    buf,off=self.locate(a,width);return int.from_bytes(ctypes.string_at(self.host(a,width),width)if self.physical else buf[off:off+width],'little')
 def write(self,a,v,width=4):
    buf,off=self.locate(a,width);raw=(v&((1<<(8*width))-1)).to_bytes(width,'little')
    if self.physical:ctypes.memmove(self.host(a,width),raw,width)
    else:buf[off:off+width]=raw
 def string(self,a):
    result=[]
    for i in range(64):
        v=self.read(a+i,1)
        if v==0:return bytes(result)
        result.append(v)
    raise ValueError('bounded authored string')
class Dependencies:
 def __init__(self,m,proto,case):self.m,self.proto,self.case,self.events,self.tim_calls=m,proto,case,[],0
 def compare(self,left,right):
    a,b=self.m.string(left),self.m.string(right);self.events.append(('strcmp',left,right,a.hex(),b.hex()))
    for x,y in zip(a+b'\0',b+b'\0'):
        if x!=y:return u(x-y)
    return 0
 def tim(self,data,output):
    m=self.m;self.tim_calls+=1;names,footfx=slots(self.proto)
    self.events.append(('tim',data,output,m.read(data),m.read(output)))
    for off in range(0,32,4):m.write(output+off,m.read(data+off%16)^(0x33221100+self.case+off))
    m.write(output-12,0x80026000+self.tim_calls*0x40)
    if self.tim_calls==1:
        # These changes must be observed by the second real lookup.
        m.write(HANDLE,IMAGE_B);m.write(names+4,KEY_B)
        m.write(IMAGE_B+4,0 if self.case%7==0 else 3)
        m.write(IMAGE_B+8,0x60 if self.case%2 else 0x40)
        m.write(IMAGE_B+12,0xc0 if self.case%3 else 0x80)
    return 0xdeadbeef
def texture_model(m,proto,case,deps):
 from hog_oracle import model as hog
 names,footfx=slots(proto)
 def create(output):
    data=m.read(output)
    if data==0 or m.read(data)!=16:return 19
    deps.tim(data+4,output+12);m.write(output+40,0);m.write(output+9,0,1);m.write(output+8,0,1);return 0
 def init(key,output):
    result,_=hog('EGSHogGetBlockByName',m,[HANDLE,key,output],deps)
    return int(result==0 and create(output)==0)
 init(m.read(names),footfx)
 return init(m.read(names+4),footfx+44)
def initial(base,length,proto,case,rng):
 names,footfx=slots(proto);m=Memory(bytearray(0x200000),bytearray(rng.randbytes(length)),base,footfx)
 for a,raw in[(KEY_A,b'alpha\0'),(KEY_OLD,b'missing\0'),(KEY_B,b'beta\0')]:
    buf,off=m.locate(a,1);buf[off:off+len(raw)]=raw
 for image in[IMAGE_A,IMAGE_B]:
    m.write(image,0x12345678);m.write(image+4,3);m.write(image+8,0x40);m.write(image+12,0x80);m.write(image+16,0x200)
    for table in[0x40,0x60]:
        for i in range(3):m.write(image+table+4*i,0x40*i+(0x100 if table==0x60 else 0))
    for off in[0x80,0xc0]:
        raw=b'alpha\0old\0tail\0'if image==IMAGE_A else b'\0beta\0tail\0';buf,pos=m.locate(image+off,1);buf[pos:pos+len(raw)]=raw
    for off in[0x200,0x240,0x280,0x300,0x340,0x380]:
        for i in range(0,40,4):m.write(image+off+i,rng.getrandbits(32))
        m.write(image+off,16)
 m.write(HANDLE,IMAGE_A);m.write(names,KEY_A if case%11 else KEY_OLD);m.write(names+4,KEY_OLD)
 if case%13==0:m.write(IMAGE_A+0x200,17)
 buf,off=m.locate(footfx,1);buf[off:off+88]=rng.randbytes(88)
 args=base+0x300;m.write(args,HANDLE)
 result=[base+0x380,HANDLE,names,names+4,footfx,footfx+44][case%6]
 return m,args,result
