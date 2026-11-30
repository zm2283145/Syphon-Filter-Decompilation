"""Authored archive/TIM contracts; no original texture/TIM bytes or parsing."""
import ctypes
def norm(a):return(a|0x80000000)if 0<=a<0x200000 else a
def addresses(proto):return(0x8010f864,0x80116c58)if proto else(0x80115ef4,0x8011aad0)
class Memory:
 def __init__(self,ram,arena,base,footfx,host_footfx=None):self.ram,self.arena,self.base,self.footfx,self.host_footfx=ram,arena,base,footfx,host_footfx
 def clone(self):return Memory(self.ram.copy(),self.arena.copy(),self.base,self.footfx)
 def locate(self,a,width):
    a=norm(a&0xffffffff)
    if a%width:raise ValueError('unaligned authored access')
    if 0x80000000<=a and a+width<=0x80200000:return self.ram,a-0x80000000
    if self.base<=a and a+width<=self.base+len(self.arena)-0x100:return self.arena,a-self.base
    raise ValueError(('outside authored region',hex(a),width))
 def host(self,a,width):
    a=norm(a)
    if self.host_footfx and self.footfx<=a<self.footfx+88:
        if a+width>self.footfx+88:raise ValueError('outside bounded host footfx backing')
        return self.host_footfx+a-self.footfx
    return a
 def read(self,a,width=4):
    buf,off=self.locate(a,width)
    return int.from_bytes(ctypes.string_at(self.host(a,width),width)if self.host_footfx else buf[off:off+width],'little')
 def write(self,a,value,width=4):
    buf,off=self.locate(a,width);raw=(value&((1<<(8*width))-1)).to_bytes(width,'little')
    if self.host_footfx:ctypes.memmove(self.host(a,width),raw,width)
    else:buf[off:off+width]=raw
class Contracts:
 def __init__(self,m,proto,case):self.m,self.proto,self.case,self.events,self.calls=m,proto,case,[],0
 def hog(self,archive,name,output):
    self.calls+=1;m=self.m;names,footfx=addresses(self.proto)
    self.events.append(('hog',archive,name,norm(output),m.read(output),m.read(names+4)))
    # No archive-name dereference or original table contents are assumed.
    blob=[0x80024000,0,output+4,output+8,output+12,names,footfx+40,0x30][(self.case+self.calls)%8]
    m.write(output,blob);m.write(output+8,0xaabbccdd);m.write(output+40,0x98765432)
    if blob!=0:m.write(blob,16 if(self.case+self.calls)%3 else 17)
    m.write(names+4,(0x77880000+self.case+self.calls)&0xffffffff)
    return[0,1,0xffffffff,0x100,0,0x80000000,0,0][(self.case+self.calls)%8]
 def tim(self,data,output):
    m=self.m;names,footfx=addresses(self.proto)
    self.events.append(('tim',norm(data),norm(output),m.read(data),m.read(output)))
    # Read then write each word, deliberately exposing partial-overlap reloads.
    for off in range(0,32,4):m.write(output+off,m.read(data+(off%16))^(0x11335500+off+self.case))
    m.write(output-12,0x80025000) # cannot redirect caller's captured descriptor
    m.write(names+4,(0x55660000+self.case)&0xffffffff)
    return 0xdeadbeef
def model(name,m,proto,args,contract):
 log=[]
 def read(a,width=4):log.append(('read',a,width));return m.read(a,width)
 def write(a,v,width=4):log.append(('write',a,width));m.write(a,v,width)
 def create(texture):
    data=read(texture)
    if data==0 or read(data)!=16:return 19
    contract.tim((data+4)&0xffffffff,(texture+12)&0xffffffff)
    write(texture+40,0);write(texture+9,0,1);write(texture+8,0,1);return 0
 def init(archive,key,output):
    found=contract.hog(archive,key,output)==0
    if found and create(output)!=0:found=False
    return int(found)
 if name=='EGSTextureCreate':result=create(args[0])
 elif name=='SpriteInitTextureRam':result=init(*args)
 else:
    names,footfx=addresses(proto)
    init(args[0],read(names),footfx)
    result=init(args[0],read(names+4),footfx+44)
 return result,log
def state(base,length,proto,name,case,rng):
 names,footfx=addresses(proto);m=Memory(bytearray(0x200000),bytearray(rng.randbytes(length)),base,footfx)
 for a,count in[(0,0x100),(0x80020000,0x200),(0x80024000,0x200),(names-0x40,0xc0),(footfx,88)]:
    buf,off=m.locate(a,1);buf[off:off+count]=rng.randbytes(count)
 archive=[0,1,0xffffffff,0x80020000,base+0x180][case%5]
 textures=[base+0x100,0,0x20,0x80000020,0x80020000,footfx,footfx+4,footfx+44,names-12,names-40,names-8,names]
 texture=textures[case%len(textures)]
 blob=[0,0x80024000,texture+4,texture+8,texture+12,texture+36,footfx+40,names,names+4,0x30][(case//2)%10]
 m.write(texture,blob)
 if blob!=0:m.write(blob,[16,19,0xffffffff,0][(case//3)%4])
 m.write(names,0x12340000+case);m.write(names+4,0xabcd0000+case)
 args=[texture]if name=='EGSTextureCreate'else[archive,0x24680000+case,texture]if name=='SpriteInitTextureRam'else[archive]
 argptr=base+0x300
 for i,a in enumerate(args):m.write(argptr+4*i,a)
 result=[base+0x380,texture,texture+8,texture+40,names,names+4,footfx,footfx+44][(case//3)%8]
 return m,args,argptr,result
