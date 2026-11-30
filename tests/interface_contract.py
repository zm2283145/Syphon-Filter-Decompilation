"""Authored adversarial caller model; dependencies remain unverified contracts."""
from pathlib import Path
import ctypes,sys
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"tests"))
from mips_leaf import execute as execute_original

class Memory:
 def __init__(self,buffers,physical=None):
  self.buffers=buffers;self.physical=physical
 def locate(self,address,width):
  for start,data in self.buffers.items():
   if start<=address and address+width<=start+len(data):return start,data,address-start
  raise AssertionError(('unmapped data',hex(address),width))
 def read(self,address,width=4):
  start,data,offset=self.locate(address,width)
  raw=ctypes.string_at(self.physical[start]+offset,width) if self.physical else data[offset:offset+width]
  return int.from_bytes(raw,'little')
 def write(self,address,value,width=4):
  start,data,offset=self.locate(address,width);raw=(value&((1<<(8*width))-1)).to_bytes(width,'little')
  if self.physical:ctypes.memmove(self.physical[start]+offset,raw,width)
  else:data[offset:offset+width]=raw
 def from_canonical(self,address):
  if not address:return 0
  start,data,offset=self.locate(address,1)
  return self.physical[start]+offset if self.physical else address
 def to_canonical(self,address):
  if not address:return 0
  if not self.physical:return address
  for start,data in self.buffers.items():
   actual=self.physical[start]
   if actual<=address<actual+len(data):return start+address-actual
  raise AssertionError(('unknown native pointer',hex(address)))
 def cstring(self,address):
  result=[]
  for i in range(64):
   byte=self.read(address+i,1)
   if byte==0:return bytes(result)
   result.append(byte)
  raise AssertionError('unterminated test string')
 def bytes(self,start):
  data=self.buffers[start]
  return ctypes.string_at(self.physical[start],len(data)) if self.physical else bytes(data)

class Contract:
 def __init__(self,memory,base,globals,case,prototype,arena):
  self.memory=memory;self.base=base;self.arena=arena;self.weapon,self.descriptions,self.groups,self.window=globals
  self.case=case;self.prototype=prototype;self.stride=8 if prototype else 12
  self.events=[];self.previous=0;self.iteration=-1;self.current_id=0;self.description=0;self.destination=0
  self.scenario=0 if case==511 else case%11
  self.desired_count=0
 def prepare_weapon(self,weapon):
  self.current_id=weapon
  self.memory.write(self.weapon+32*weapon,(weapon+self.case)%16,1)
 def pointer(self,source):
  base=self.arena;scenario=self.scenario;case=self.case
  source_base=base+0x10000
  if not source:
   if scenario==9:return 0
   if scenario==2:return self.descriptions+4*((case//11)%8)
   if scenario==4:return self.weapon+32*((case//11)%24)+4
   if scenario==6:return self.groups+4*((case//11)%3)
   if scenario==1:
    offsets=[-40,-32,-16,-4,0,4,12,16,28,32,40,44,48,80]
    return source_base+offsets[(case//11)%len(offsets)]
   return base+0x4000
  if scenario==10:return 0
  if scenario==3:return self.descriptions+4*((case//11)%8)
  if scenario==5:return self.weapon+32*((case//11)%24)+4
  if scenario==7:return self.groups+4*((case//11)%3)
  return source_base
 def invoke(self,kind,args):
  m=self.memory;case=self.case
  if kind in [1,2]:
   weapon=args[0]&0xffffffff;self.events.append((kind,weapon))
   if kind==1:self.previous+=1
   result=(weapon+(27 if kind==1 else 1)+case%3)%28
   self.prepare_weapon(result)
   return result
  if kind==3:
   assert args[0]==6
   self.iteration+=1
   selected=m.read(self.weapon+32*self.current_id,1)
   self.description=self.descriptions+2*selected
   # Selected description must stay captured across this mutation.
   m.write(self.weapon+32*self.current_id,(selected+1)%16,1)
   m.write(self.description,(case+17*self.iteration)&255,1)
   m.write(self.description+1,(case+self.iteration+1)%9,1)
   self.destination=self.pointer(False)
   self.events.append((kind,6,self.destination))
   return self.destination
  if kind==5:
   assert not self.prototype and args[0]==1 and args[1]==0 and args[2]==0x80011cc4 and args[3]==2847
   assert m.cstring(args[2])==b's/intrface.c'
   self.events.append((kind,*args))
   m.write(self.description,m.read(self.description,1)^0x5a,1)
   return 0xdeadbeef
  if kind==4:
   self.events.append((kind,args[0]))
   source=self.pointer(True)
   if self.scenario in [9,10]:count=0
   elif self.scenario in [6,7]:count=1
   elif self.scenario in [2,3,4,5]:count=1+(case+self.iteration)%2
   elif case==511:count=255
   else:count=[0,1,2,6,7,8][(case+self.iteration)%6]
   # These bytes are deliberately changed by the source callback, and count
   # must be captured after the call but before potentially aliasing copies.
   self.desired_count=count
   m.write(self.description+1,count,1)
   return source
  if kind==6:
   multi,count,destination=args[:3]
   assert multi==self.groups+self.iteration*self.stride and count==self.desired_count and destination==self.destination
   self.events.append((kind,multi,count,destination))
   for j in range(count):
    assert m.read(destination+44*j+36)==m.read(destination+44*j+40)==0
   m.write(multi,count)
   m.write(multi+4,destination)
   if not self.prototype:m.write(multi+8,0xabc00000|self.iteration)
   # The wrapper must reload this global after create and before show.
   m.write(self.window,(m.read(self.window)+0x1111+self.iteration)&0xffffffff)
   return 0x80000000|case
  if kind==7:
   window,multi=args[:2];assert window==m.read(self.window)
   self.events.append((kind,window,multi))
   m.write(multi,m.read(multi)^0x55000000)
   if self.desired_count:
    m.write(self.destination+44*(self.desired_count-1)+40,0xcadd0000|self.iteration)
   return 0xffffffff
  if kind==8:
   multi,x,y=args[:3];x&=0xffffffff;y&=0xffffffff
   assert multi==self.groups+self.iteration*self.stride and x==(-294+98*self.iteration)&0xffffffff and y==(-80)&0xffffffff
   self.events.append((kind,multi,x,y))
   m.write(multi,(x&65535)|((y&65535)<<16))
   return 0x12345678
  raise AssertionError(kind)

def model(contract,weapon,prototype):
 m=contract.memory;log=[]
 def read(a,w=4):log.append(('read',a,w));return m.read(a,w)
 def write(a,v,w=4):log.append(('write',a,w));m.write(a,v,w)
 for i in range(3):weapon=contract.invoke(1,[weapon])
 for i in range(7):
  description=contract.descriptions+2*read(contract.weapon+32*weapon,1)
  destination=contract.invoke(3,[6])
  if not prototype and not destination:contract.invoke(5,[1,0,0x80011cc4,2847])
  source=contract.invoke(4,[read(description,1)])
  count=read(description+1,1)
  for j in range(count):
   for offset,words in [(0,4),(16,4),(32,3)]:
    snapshot=[read(source+44*j+offset+4*k) for k in range(words)]
    for k,value in enumerate(snapshot):write(destination+44*j+offset+4*k,value)
   write(destination+44*j+36,0);write(destination+44*j+40,0)
  multi=contract.groups+i*contract.stride
  contract.invoke(6,[multi,count,destination])
  contract.invoke(7,[read(contract.window),multi])
  contract.invoke(8,[multi,(-294+98*i)&0xffffffff,(-80)&0xffffffff])
  weapon=contract.invoke(2,[weapon])
 return log
