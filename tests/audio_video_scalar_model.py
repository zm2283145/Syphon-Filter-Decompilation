"""Independent sparse authored state for two reviewed scalar accessors."""
import ctypes
SLOTS={'SetMIDIVolPan':(0x800c5d58,0x800c0ea8,16),'GetVideoMode':(0x800e4c68,0x800de878,16)}
def addresses(proto):return(0x8010fd7c,0x80108d50)if proto else(0x8011641c,0x8010f3b8)
class Memory:
 def __init__(self,regions):self.regions=regions
 def clone(self):return Memory({a:b.copy()for a,b in self.regions.items()})
 def locate(self,a,n):
    assert a%n==0
    for base,data in self.regions.items():
        if base<=a and a+n<=base+len(data):return data,a-base
    raise ValueError(('unmapped authored scalar',hex(a),n))
 def read(self,a,n=4):data,off=self.locate(a,n);return int.from_bytes(data[off:off+n],'little')
 def write(self,a,v,n=4):data,off=self.locate(a,n);data[off:off+n]=(v&((1<<(n*8))-1)).to_bytes(n,'little')
 def install(self):
    for a,data in self.regions.items():ctypes.memmove(a,bytes(data),len(data))
 def assert_host(self):
    for a,data in self.regions.items():assert ctypes.string_at(a,len(data))==bytes(data),hex(a)
def model(name,m,proto,args):
 midi,video=addresses(proto)
 if name=='GetVideoMode':return m.read(video),[('read',video,4)]
 m.write(midi,args[0],2);m.write(midi+2,args[1],2)
 return None,[('write',midi,2),('write',midi+2,2)]
def state(base,length,proto,case,rng):
 midi,video=addresses(proto);regions={base:bytearray(rng.randbytes(length))}
 for a in[midi&~0xff,video&~0xff]:regions[a]=bytearray(rng.randbytes(0x100))
 m=Memory(regions);values=[0,1,0x7fff,0x8000,0xffff,0x10000,0x7fffffff,0x80000000,0xffffffff,0x12345678,0xffff0000]
 m.write(video,values[case%len(values)]if case%3 else rng.getrandbits(32));m.write(midi,values[(case//3)%len(values)]if case%4 else rng.getrandbits(32))
 argptr=[base+0x100,midi-4,midi,midi+4,video-4,video,video+4][case%7]
 if argptr==base+0x100:
    m.write(argptr,values[(case//2)%len(values)]if case%3 else rng.getrandbits(32));m.write(argptr+4,values[(case//5)%len(values)]if case%4 else rng.getrandbits(32))
 args=[m.read(argptr),m.read(argptr+4)];out=[base+0x200,argptr,midi,video,video+4,midi-4,base+0x100][(case//7)%7]
 return m,args,argptr,out
