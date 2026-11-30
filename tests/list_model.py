"""Independent word-level list model with explicit low-RAM alias identity."""
import ctypes
def u32(value):return value&0xffffffff
def normalize(address):return address|0x80000000 if address<0x200000 else address

def clone(buffers):
    result={a:d.copy() for a,d in buffers.items() if a not in [0,0x80000000]}
    ram=buffers[0].copy()
    result[0]=ram;result[0x80000000]=ram
    return result

class Memory:
    def __init__(self,buffers,physical=False,state_region=None,native_region=None):
        self.buffers,self.physical=buffers,physical
        self.state_region,self.native_region=state_region,native_region
    def locate(self,address,width):
        address=normalize(u32(address))
        if address%width:raise ValueError(('unaligned authored view',hex(address),width))
        for start,data in self.buffers.items():
            if start<=address and address+width<=start+len(data):return start,data,address-start
        raise ValueError(('unmapped authored view',hex(address),width))
    def host(self,address):
        address=normalize(u32(address))
        if self.native_region and self.state_region<=address<self.state_region+0x100:
            return self.native_region+address-self.state_region
        return address
    def read(self,address,width=4):
        start,data,offset=self.locate(address,width)
        raw=ctypes.string_at(self.host(address),width) if self.physical else data[offset:offset+width]
        return int.from_bytes(raw,'little')
    def write(self,address,value,width=4):
        start,data,offset=self.locate(address,width)
        raw=(value&((1<<(8*width))-1)).to_bytes(width,'little')
        if self.physical:ctypes.memmove(self.host(address),raw,width)
        else:data[offset:offset+width]=raw
    def bytes(self,start):
        data=self.buffers[start]
        return ctypes.string_at(self.host(start),len(data)) if self.physical else bytes(data)

class AssertionContract:
    def __init__(self,memory,state,head,base,case):
        self.memory,self.state,self.head,self.base,self.case=memory,state,head,base,case
        self.events=[]
    def invoke(self,args):
        assert args==[1,0,0x80013854,71]
        self.events.append(tuple(args))
        m=self.memory;c=self.case
        if c%4==1:
            # Repairing the global does not repair the captured local node0.
            m.write(self.state,self.base+0x1080)
        elif c%4==2:
            m.write(8,self.base+0x10c0)
            m.write(self.state+4,0xffff,2)
        elif c%4==3:
            m.write(self.head,self.base+0x1140)
            m.write(self.state,self.base+0x1080)
            m.write(8,self.base+0x10c0)
        return 0x12345678

def model(memory,state,head,data,prototype,assertion):
    log=[]
    def read(address,width=4):
        address=u32(address);log.append(('read',address,width));return memory.read(address,width)
    def write(address,value,width=4):
        address=u32(address);log.append(('write',address,width));memory.write(address,value,width)
    node=read(state)
    if node==0:
        if prototype:assertion.invoke([1,0,0x80013854,71])
        else:return 0,log
    following=read(node+8)
    write(state,following)
    write(following+4,0)
    write(node,data)
    old=read(head)
    write(node+4,0)
    write(node+8,old)
    old=read(head)
    if prototype or old!=0:write(old+4,node)
    write(head,node)
    count=read(state+4,2)
    write(state+4,count+1,2)
    return read(head),log

def make_state(base,size,state,case,prototype,rng,dispatch):
    region=state-0x40
    ram=bytearray(rng.randbytes(0x100))
    buffers={base:bytearray(rng.randbytes(size)),region:bytearray(rng.randbytes(0x100)),
             0:ram,0x80000000:ram,0x80013854:bytearray(b's/egsmisc.c\0')}
    m=Memory(buffers)
    nodes=[base+0x1000+0x40*i for i in range(8)]
    pointers=[0,0x10,0x30,0x50,0x80000010,0x80000030,*nodes,state,state+4,state+8,state-8,state-16]
    for start,length in [(0,0x100),(region,0x100)]:
        for offset in range(0,length,4):m.write(start+offset,rng.choice(pointers))
    for node in nodes:
        m.write(node,rng.choice(pointers));m.write(node+4,rng.choice(pointers));m.write(node+8,rng.choice(pointers))
    node=nodes[0]
    scenario=case%24
    if scenario==1:node=0
    elif scenario==2:node=0x10
    elif scenario==3:node=0x80000010
    elif scenario==4:node=state
    elif scenario==5:node=state+4
    elif scenario==6:node=state-8
    elif scenario==7:node=base+0x100
    head_choices=[base+0x100,0,4,8,0x10,0x80000010,state,state+4,state+8,state-4,node,node+4,node+8,nodes[1]+4,nodes[1]+8]
    head=head_choices[(case//24)%len(head_choices)]
    following=0 if scenario in [8,9] else rng.choice(pointers)
    old=0 if scenario in [9,10] else rng.choice(pointers)
    m.write(node+8,following)
    m.write(head,old)
    m.write(state,node)
    if head!=state+4:m.write(state+4,[0,1,0x7fff,0xfffe,0xffff][(case//7)%5],2)
    if scenario==11:
        node=0;m.write(state,0)
        if not prototype:head=0xffffffff
    data=rng.choice(pointers) if scenario%4 else rng.getrandbits(32)
    if scenario in [4,5,6] or head in [node,node+4,node+8]:data=rng.choice(pointers)
    argument_address=base+0x300
    if dispatch:
        if case%8==0:head=argument_address
        m.write(argument_address,head);m.write(argument_address+4,data)
    result_choices=[base+0x380,state,state+4,4,node,node+8,head]
    result=result_choices[(case//3)%len(result_choices)]
    try:m.locate(result,4)
    except ValueError:result=base+0x380
    return buffers,head,data,argument_address,result
