"""Independent authored state for SDK word exchange and signed16 wrappers."""
import ctypes
SLOTS={'SetVideoMode':(0x800e4c54,0x800de864,20),'EGSDeviceSetVideoType':(0x800d7758,0x800d0fb8,36),'EGSDeviceGetVideoType':(0x800d777c,0x800d0fdc,36),'GetVideoMode':(0x800e4c68,0x800de878,16)}
def address(proto):return 0x80108d50 if proto else 0x8010f3b8
def signed16(value):return((value&0x7fff)-(value&0x8000))&0xffffffff
class Memory:
 def __init__(self,regions):self.regions=regions
 def clone(self):return Memory({a:b.copy()for a,b in self.regions.items()})
 def locate(self,a):
    assert a%4==0
    for base,data in self.regions.items():
        if base<=a and a+4<=base+len(data):return data,a-base
    raise ValueError(('unmapped authored video word',hex(a)))
 def read(self,a):data,off=self.locate(a);return int.from_bytes(data[off:off+4],'little')
 def write(self,a,v):data,off=self.locate(a);data[off:off+4]=(v&0xffffffff).to_bytes(4,'little')
 def install(self):
    for a,data in self.regions.items():ctypes.memmove(a,bytes(data),len(data))
 def assert_host(self):
    for a,data in self.regions.items():assert ctypes.string_at(a,len(data))==bytes(data),hex(a)
def model(name,m,proto,value):
 a=address(proto);old=m.read(a);log=[('read',a,4)]
 if name in['SetVideoMode','EGSDeviceSetVideoType']:
    m.write(a,signed16(value)if name=='EGSDeviceSetVideoType'else value);log.append(('write',a,4))
 return signed16(old)if name=='EGSDeviceGetVideoType'else old,log
def state(base,length,proto,case,rng):
 a=address(proto);m=Memory({base:bytearray(rng.randbytes(length)),a&~0xff:bytearray(rng.randbytes(0x100))})
 values=[0,1,0x7fff,0x8000,0xffff,0x10000,0x7fffffff,0x80000000,0xffffffff,0x12345678,0xffff0000]
 m.write(a,values[case%len(values)]if case%3 else rng.getrandbits(32))
 args=[base+0x100,a,a-4,a+4][case%4]
 if args==base+0x100:m.write(args,values[(case//3)%len(values)]if case%5 else rng.getrandbits(32))
 out=[base+0x200,args,a,a+4,a-4][(case//4)%5]
 return m,m.read(args),args,out
