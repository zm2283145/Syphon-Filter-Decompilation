"""Independent caller model and explicit SDK contracts; no original assets."""
from pathlib import Path
import ctypes,types
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
import sys
sys.path.insert(0,str(ROOT/'tests'))
from mips_leaf import execute, MipsBreak as CpuBreak
def u32(value):return value&0xffffffff
def s32(value):return (value&0x7fffffff)-(value&0x80000000)
def s16(value):return (value&0x7fff)-(value&0x8000)

class Memory:
    def __init__(self,buffers,physical=False,origin=None,native_origin=None):
        self.buffers=buffers;self.physical=physical;self.origin=origin;self.native_origin=native_origin
    def locate(self,address,width):
        for start,data in self.buffers.items():
            if start<=address and address+width<=start+len(data):return data,address-start
        raise AssertionError(('unmapped',hex(address),width))
    def address(self,address,width):
        if self.native_origin and self.origin<=address and address+width<=self.origin+4:return self.native_origin+address-self.origin
        return address
    def read(self,address,width=4):
        data,offset=self.locate(address,width)
        raw=ctypes.string_at(self.address(address,width),width) if self.physical else data[offset:offset+width]
        return int.from_bytes(raw,'little')
    def write(self,address,value,width=4):
        data,offset=self.locate(address,width)
        raw=(value&((1<<(width*8))-1)).to_bytes(width,'little')
        if self.physical:ctypes.memmove(self.address(address,width),raw,width)
        else:data[offset:offset+width]=raw
    def bytes(self,start):
        return ctypes.string_at(self.address(start,len(self.buffers[start])),len(self.buffers[start])) if self.physical else bytes(self.buffers[start])

class Contract:
    def __init__(self,memory,name,base,multi,origin,case,prototype,window):
        self.memory,self.name,self.base,self.multi,self.origin=memory,name,base,multi,origin
        self.case,self.prototype,self.window=case,prototype,window
        self.events=[];self.gets=self.adds=0
        self.initial_head=memory.read(multi+4) if prototype else 0
        self.last_node=0
    def get_xy(self,sprite):
        m=self.memory;i=self.gets;self.gets+=1;c=self.case
        payload=tuple(m.read(sprite+4*k) for k in range(3))
        pair=[(payload[1]^(0xa315+17*i+c))&65535,((payload[1]>>16)^(0x1234+31*i+3*c))&65535]
        self.events.append((1,sprite,payload,tuple(pair)))
        m.write(self.origin,(0x8765+c+11*i)&65535,2)
        m.write(self.origin+2,(0x4321-c-7*i)&65535,2)
        if c%3==0:
            m.write(self.multi,(0x8000+137*i+c)&65535,2)
            m.write(self.multi+2,(0xffff-59*i-c)&65535,2)
        if not self.prototype and c%4==0:
            m.write(self.multi+4,2)
            m.write(self.multi+8,self.base+0x1800)
        return pair
    def list_add(self,head,sprite):
        m=self.memory;c=self.case;i=self.adds;self.adds+=1
        self.events.append((2,head,sprite))
        if self.name=='SpriteCreateMulti':
            assert self.prototype and head==self.multi+4
            node=self.base+0x2000+12*i
            prior=m.read(head)
            m.write(node,sprite);m.write(node+4,0);m.write(node+8,prior);m.write(head,node)
            if c%3==0:m.write(self.multi,0xdeadbeef)
            return node
        assert head==u32(self.window+144)
        # Deliberate header and iterator changes occur during the call. The
        # caller must retain its current packet and reread count/next afterward.
        if not self.prototype:
            if c%8 in [1,2]:m.write(self.multi+8,self.base+0x1800+4*(i%3))
            if c%8==2:m.write(self.multi+4,1 if i==0 else 0)
        else:
            current=self.initial_head if i==0 else m.read(self.last_node+8)
            self.last_node=current
            if c%8==1:m.write(self.multi+4,self.base+0x2080)
            if c%8==2:m.write(current+8,0)
            if c%8==3:m.write(current,self.base+0x1800)
        result=self.base+0x2800+4*i
        if sprite+40==self.multi+4:result=0
        if self.prototype and sprite+40==self.last_node+8:result=0
        if sprite+40==self.multi+8:result=self.base+0x1800
        m.write(head,result)
        return result

def model(contract,args,step_limit=256):
    m=contract.memory;multi=contract.multi;proto=contract.prototype
    log=[];steps=0
    def read(address,width=4):log.append(('read',address,width));return m.read(address,width)
    def write(address,value,width=4):log.append(('write',address,width));m.write(address,value,width)
    def advance():
        nonlocal steps
        steps+=1
        if steps>step_limit:raise RuntimeError('Model step limit')
    if contract.name=='SpriteCreateMulti':
        _,count,sprites=args
        write(multi+2,0,2);write(multi,0,2)
        if proto:
            write(multi+4,0)
            for i in range(u32(count)):
                advance();contract.list_add(multi+4,u32(sprites+44*i))
        else:write(multi+8,sprites);write(multi+4,count)
        for i in range(u32(count)):
            advance();pair=contract.get_xy(u32(sprites+44*i))
            origin=read(contract.origin,2);old=read(multi,2);write(multi,old+pair[0]-origin,2)
            origin=read(contract.origin+2,2);old=read(multi+2,2);write(multi+2,old+pair[1]-origin,2)
        x=s16(read(multi,2))
        if count==0:return log,True
        y=s16(read(multi+2,2))
        def quotient(value):return (abs(value)//abs(count))*(-1 if (value<0)!=(count<0) else 1)
        write(multi,quotient(x),2);write(multi+2,quotient(y),2)
        return log,False
    if contract.name=='SpriteSetMultiXY':
        _,x,y=args
        if proto:node=read(multi+4)
        dx=u32(x-s16(read(multi,2)));dy=u32(y-s16(read(multi+2,2)))
        if proto:
            while node:
                advance();sprite=read(node)
                oldx=read(sprite+4,2);oldy=read(sprite+6,2)
                write(sprite+4,oldx+dx,2);write(sprite+6,oldy+dy,2)
                node=read(node+8)
        else:
            i=0;count=s32(read(multi+4))
            while i<count:
                advance();sprite=u32(read(multi+8)+44*i)
                oldx=read(sprite+4,2);oldy=read(sprite+6,2)
                write(sprite+4,oldx+dx,2);write(sprite+6,oldy+dy,2)
                i+=1;count=s32(read(multi+4))
        write(multi,x,2);write(multi+2,y,2)
        return log,False
    if proto:
        node=read(multi+4)
        while node:
            advance();sprite=read(node)
            link=contract.list_add(u32(contract.window+144),sprite)
            write(sprite+40,link);node=read(node+8)
    else:
        i=0;count=s32(read(multi+4))
        while i<count:
            advance();sprite=u32(read(multi+8)+44*i)
            link=contract.list_add(u32(contract.window+144),sprite)
            write(sprite+40,link);i+=1;count=s32(read(multi+4))
    return log,False
