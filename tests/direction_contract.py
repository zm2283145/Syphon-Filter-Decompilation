"""Authored adversarial caller model; dependencies remain unverified contracts."""
from pathlib import Path
import ctypes,sys
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"tests"))
from mips_leaf import execute

class Memory:
    def __init__(self,buffers,physical=False,overrides=None,pointer_slots=()):
        self.buffers=buffers
        self.physical=physical
        self.overrides=overrides or {}
        self.pointer_slots=set(pointer_slots)
    def locate(self,address,width):
        for start,data in self.buffers.items():
            if start<=address and address+width<=start+len(data):return data,address-start
        raise AssertionError(('unmapped data',hex(address),width))
    def host(self,address,width):
        for start,(physical,length) in self.overrides.items():
            if start<=address and address+width<=start+length:return physical+address-start
        return address
    def read(self,address,width=4):
        data,offset=self.locate(address,width)
        if self.physical:
            physical=self.host(address,width)
            if address in self.pointer_slots and width==4:
                return ctypes.c_void_p.from_address(physical).value or 0
            return int.from_bytes(ctypes.string_at(physical,width),'little')
        return int.from_bytes(data[offset:offset+width],'little')
    def write(self,address,value,width=4):
        data,offset=self.locate(address,width)
        value &= (1<<(8*width))-1
        raw=value.to_bytes(width,'little')
        if self.physical:
            physical=self.host(address,width)
            if address in self.pointer_slots and width==4:
                ctypes.c_void_p.from_address(physical).value=value
            else:ctypes.memmove(physical,raw,width)
        else:data[offset:offset+width]=raw
    def bytes(self,start):
        if not self.physical:return bytes(self.buffers[start])
        result=bytearray(ctypes.string_at(start,len(self.buffers[start])))
        for canonical,(physical,length) in self.overrides.items():
            if start<=canonical and canonical+length<=start+len(result):
                raw=(self.read(canonical).to_bytes(4,'little') if canonical in self.pointer_slots
                     else ctypes.string_at(physical,length))
                result[canonical-start:canonical-start+length]=raw
        return bytes(result)

class Contract:
    def __init__(self,memory,globals,case,prototype,arena,native=False):
        self.memory=memory
        self.view,self.first,self.second,self.window=globals
        self.case=case
        self.prototype=prototype
        self.arena=arena
        self.scenario=case%16
        if native and self.scenario>=8:self.scenario%=8
        self.events=[]
        self.get_count=0
        self.list_count=0
    def invoke(self,kind,args):
        m=self.memory
        arena=self.arena
        case=self.case
        scenario=self.scenario
        if kind==3:
            assert args[0]==5
            # Allocation mutates the old pointer and coordinate inputs.
            m.write(self.first,arena+0x3000)
            m.write(self.second,arena+0x5000)
            m.write(self.view,0x12345678)
            m.write(self.view+4,0x87654321)
            m.write(self.window,0xfedcba98-case)
            result=0 if not self.prototype and case%7==0 else arena+0x2000
            self.events.append((kind,5,result))
            return result
        if kind==5:
            assert not self.prototype
            assert args==[1,0,0x80011cc4,3149]
            assert m.read(self.first)==0
            m.write(self.first,arena+0x2400)
            m.write(self.window,case^0x93427615)
            self.events.append((kind,*args))
            return 0xbad00000|case
        if kind==4:
            i=self.get_count
            self.get_count+=1
            assert args[0]==53-i
            base=arena+0x2000+0x200*((case//16)%4)+i*0x100
            if scenario==7:base=arena+0x5000+4*(case%5)
            if scenario==9:base=self.first-176
            m.write(self.first,base)
            m.write(self.second,arena+0x5000+4*((case//16)%5))
            m.write(self.window,(0x13254769*(i+1)+case)&0xffffffff)
            destination=base+44*(4-i)
            offsets=[-40,-32,-16,-4,0,4,12,16,28,32,40,44,48,80]
            source=arena+0x8000+64*i
            if scenario in [1,2,3]:source=destination+offsets[((case//16)+i)%len(offsets)]
            if scenario==2:source=destination
            if scenario==4:source=base
            if scenario==5:source=base+44*(4-i)-4*(i+1)
            if scenario==6:source=arena+0x5000+4*((case//16)%5)
            if scenario==8:source=self.view-16
            if scenario in [8,9]:
                for word in range(11):m.write(source+4*word,arena+0x6000+4*word)
            self.events.append((kind,args[0],source,base))
            return source
        if kind==9:
            j=self.list_count
            self.list_count+=1
            self.events.append((kind,*args))
            active=self.first if j<5 else self.second
            index=j if j<5 else j-5
            base=arena+0x3000+0x200*((case+j)%4)+4*((case//16)%5)
            if scenario==10:base=self.first-40-44*index
            if scenario==11:base=self.second-40-44*index
            if scenario==12:base=self.window-40-44*index
            if scenario==13:base=self.first-4-44*index
            if scenario==14:base=self.second-4-44*index
            if scenario==15:base=self.view-4-44*index
            m.write(active,base)
            m.write(self.window,(0x97531246+j+case)&0xffffffff)
            # The output target must be reloaded after this call. Link then
            # coordinate stores must continue using that captured target.
            if scenario<8:
                m.write(base+44*index+40,0xdead0000|j)
                m.write(base+44*index+(4 if j<5 else 6),0x5555,2)
            return arena+0x6800+4*j
        raise AssertionError(('unknown hook',kind,args))

def model(contract,mode):
    m=contract.memory
    log=[]
    def read(address,width=4):
        log.append(('read',address,width))
        return m.read(address,width)
    def write(address,value,width=4):
        log.append(('write',address,width))
        m.write(address,value,width)
    def signed16(value):return value if value<32768 else value-65536
    def copy44(output,input):
        for offset in [0,16]:
            values=[read(input+offset+4*i) for i in range(4)]
            for i,value in enumerate(values):write(output+offset+4*i,value)
        values=[read(input+32+4*i) for i in range(3)]
        for i,value in enumerate(values):write(output+32+4*i,value)
    if mode==2:
        y=signed16(read(contract.view+2,2))
        y+=signed16(read(contract.view+6,2))
        x=signed16(read(contract.view,2))-27
        y+=25
    elif mode==3:x,y=150,-60
    else:return 3,log
    allocated=contract.invoke(3,[5])
    write(contract.first,allocated)
    if not contract.prototype and allocated==0:
        contract.invoke(5,[1,0,0x80011cc4,3149])
    for sprite in [53,52,51]:
        source=contract.invoke(4,[sprite])
        base=read(contract.first)
        i=53-sprite
        copy44(base+44*(4-i),source)
        if i<2:copy44(base+44*i,base+44*(4-i))
    for slot,count,offset,value in [(contract.first,5,4,x),(contract.second,8,6,y)]:
        for i in range(count):
            window=read(contract.window)
            base=read(slot)
            result=contract.invoke(9,[(window+144)&0xffffffff,(base+44*i)&0xffffffff])
            output=(read(slot)+44*i)&0xffffffff
            write(output+40,result)
            write(output+offset,value,2)
    return 0,log
