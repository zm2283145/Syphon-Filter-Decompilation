"""Independent flat-word model, authored RAM/state aliases and observedv0."""
import ctypes
def u32(v):return v&0xffffffff
def normalize(v):v=u32(v);return v|0x80000000 if v<0x200000 else v
def clone(regions):
    result={a:b.copy()for a,b in regions.items()if a not in[0,0x80000000]}
    ram=regions[0].copy();result[0]=ram;result[0x80000000]=ram;return result
class Memory:
    def __init__(self,regions,physical=False,state_region=None,host_region=None):self.regions,self.physical,self.state_region,self.host_region=regions,physical,state_region,host_region
    def locate(self,address,width):
        address=normalize(address)
        if address%width:raise ValueError('unaligned authored access')
        for a,b in self.regions.items():
            if a<=address and address+width<=a+len(b):return b,address-a
        raise ValueError(('outside authored view',hex(address),width))
    def host(self,address):
        address=normalize(address)
        if self.host_region and self.state_region<=address<self.state_region+0x100:return self.host_region+address-self.state_region
        return address
    def read(self,address,width=4):
        data,off=self.locate(address,width);raw=ctypes.string_at(self.host(address),width)if self.physical else data[off:off+width];return int.from_bytes(raw,'little')
    def write(self,address,value,width=4):
        data,off=self.locate(address,width);raw=(value&((1<<(8*width))-1)).to_bytes(width,'little')
        if self.physical:ctypes.memmove(self.host(address),raw,width)
        else:data[off:off+width]=raw
    def bytes(self,address):return ctypes.string_at(self.host(address),len(self.regions[address]))if self.physical else bytes(self.regions[address])

def model(memory,state,head,node,prototype,ambient):
    log=[]
    def read(a,width=4):a=u32(a);log.append(('read',a,width));return memory.read(a,width)
    def write(a,v,width=4):a=u32(a);log.append(('write',a,width));memory.write(a,v,width)
    if node==0:return ambient,log,'ambient_node0'
    if read(head)==0:return 0,log,'empty_head'
    if not prototype:
        if node>>24!=0x80:return 0x00ff0000,log,'upper_byte'
        if u32((node&0xffffff)-0x10000)>0x1f0000:return node&3,log,'range'
        if node&3:return node&3,log,'alignment'
    previous=read(node+4);next=read(node+8)
    if previous!=0:write(previous+8,next)
    else:write(head,next)
    if next!=0:write(next+4,read(node+4))
    free=read(state);count=read(state+4,2)
    write(state,node);count=u32(count-1)
    write(free+4,node);write(node+4,0);write(node+8,free);write(state+4,count,2)
    return count,log,'removed'

def state(base,size,global_state,case,prototype,rng,dispatch):
    ram=bytearray(rng.randbytes(0x100));region=global_state-0x40;arena=0x80020000
    regions={base:bytearray(rng.randbytes(size)),region:bytearray(rng.randbytes(0x100)),arena:bytearray(rng.randbytes(0x400)),0x80010000:bytearray(rng.randbytes(0x100)),0x801fff00:bytearray(rng.randbytes(0x100)),0:ram,0x80000000:ram}
    m=Memory(regions);nodes=[arena+0x40*i for i in range(8)]
    pointers=[0,0x10,0x30,0x80000000,0x80000010,*nodes,global_state,global_state+4,global_state+8,global_state-8,0x80010000,0x801fff40,base+0x100]
    for start,length in[(0,0x100),(region,0x100),(arena,0x400),(0x80010000,0x100),(0x801fff00,0x100)]:
        for off in range(0,length,4):m.write(start+off,rng.choice(pointers))
    candidates=[nodes[0],0,0x10,0x80000010,global_state,global_state+4,global_state-8,0x80010000,0x801fff40,0x8000ffff,0x80200001,0x80200004,0x80010001,0x81020000,base+0x100,0x80000000,0x7fffffff,0xffffffff]
    node=candidates[case%len(candidates)]
    if case%5==0:node=nodes[(case//5)%len(nodes)]
    heads=[base+0x100,global_state,global_state+4,global_state+8,global_state-4,0,4,8,nodes[0],nodes[0]+4,nodes[0]+8,node,node+4,node+8]
    head=heads[(case//len(candidates))%len(heads)]
    try:m.locate(head,4)
    except ValueError:head=base+0x100
    m.write(global_state,rng.choice(pointers));m.write(global_state+4,[0,1,0x7fff,0xfffe,0xffff][(case//5)%5],2)
    if case%7==1:m.write(head,0)
    else:m.write(head,rng.choice([*nodes,global_state,global_state+4,0x10,0x80000010]))
    if node==0 and case%2:head=0xffffffff
    args=base+0x300
    if dispatch:
        if case%4==0:head=args
        m.write(args,head);m.write(args+4,node)
    results=[base+0x380,global_state,global_state+4,4,nodes[0],nodes[0]+8,head]
    result=results[(case//3)%len(results)]
    try:m.locate(result,4)
    except ValueError:result=base+0x380
    ambient=[0,1,0xffffffff,0x12345678,0x80000000][case%5]
    return regions,head,u32(node),args,result,ambient
