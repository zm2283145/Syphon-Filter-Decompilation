"""Independent authored callback-word state; no callback code/data payloads."""
import ctypes
NAMES=['NPCCombatModeCallback','NPCSetCopDeactivateCallback','NPCSetInteractEnteredRangeCallback','NPCSetInteractExitedRangeCallback','NPCSetInteractOtherCallback','NPCInitData']
SLOTS=dict(zip(NAMES,[(0x80066f40,0x800664a8,16),(0x80066f50,0x800664b8,16),(0x80066f60,0x800664c8,16),(0x80066f70,0x800664d8,16),(0x80066f80,0x800664e8,16),(0x80056548,0x80057ff0,64)]))
def words(proto):return[0x8010f94c,0x8010f950,0x8011011c,0x80110120,0x80110124]if proto else[0x80115fe0,0x80115fe4,0x80116780,0x80116784,0x80116788]
class Memory:
 def __init__(self,regions):self.regions=regions
 def clone(self):return Memory({a:b.copy()for a,b in self.regions.items()})
 def locate(self,a):
    assert a%4==0
    for base,data in self.regions.items():
        if base<=a and a+4<=base+len(data):return data,a-base
    raise ValueError(('unmapped authored word',hex(a)))
 def read(self,a):data,off=self.locate(a);return int.from_bytes(data[off:off+4],'little')
 def write(self,a,v):data,off=self.locate(a);data[off:off+4]=(v&0xffffffff).to_bytes(4,'little')
 def install(self):
    for a,data in self.regions.items():ctypes.memmove(a,bytes(data),len(data))
 def assert_host(self):
    for a,data in self.regions.items():assert ctypes.string_at(a,len(data))==bytes(data),hex(a)
def model(name,m,proto,value):
 addresses=words(proto);log=[]
 selected=range(5)if name=='NPCInitData'else[NAMES.index(name)]
 for index in selected:
    slot=addresses[index];log.append(('read',slot,4));old=m.read(slot)
    log.append(('write',slot,4));m.write(slot,0 if name=='NPCInitData'else value)
 return old,log
def state(base,length,proto,case,rng):
 addresses=words(proto);regions={base:bytearray(rng.randbytes(length))}
 for a in sorted({a&~0xff for a in addresses}):regions[a]=bytearray(rng.randbytes(0x100))
 m=Memory(regions);values=[0,1,0x7fffffff,0x80000000,0xffffffff,0x80116780,0x12345678,0x00010000,0xffff0000]
 for i,a in enumerate(addresses):m.write(a,values[(case//3+i)%len(values)]if case%4 else rng.getrandbits(32))
 token=values[case%len(values)]if case%3 else rng.getrandbits(32)
 args=([base+0x100]+addresses)[case%6]
 if args==base+0x100:m.write(args,token)
 token=m.read(args)
 out=([base+0x200,args]+addresses)[(case//5)%7]
 return m,token,args,out
