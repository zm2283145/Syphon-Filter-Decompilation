"""Independent halfword/word models with explicit physical/KSEG0 aliases."""
import ctypes
def u32(v):return v&0xffffffff
def s32(v):v=u32(v);return v-0x100000000 if v&0x80000000 else v
def normalize(v):v=u32(v);return v|0x80000000 if v<0x200000 else v
def clone(regions):
    result={a:b.copy()for a,b in regions.items()if a not in [0,0x80000000]}
    ram=regions[0].copy();result[0]=ram;result[0x80000000]=ram;return result
class Memory:
    def __init__(self,regions,physical=False,origin_region=None,host_region=None):self.regions,self.physical,self.origin_region,self.host_region=regions,physical,origin_region,host_region
    def locate(self,a,width):
        a=normalize(a)
        if a%width:raise ValueError('unaligned authored view')
        for start,data in self.regions.items():
            if start<=a and a+width<=start+len(data):return data,a-start
        raise ValueError(('outside authored view',hex(a),width))
    def host(self,a):
        a=normalize(a)
        if self.host_region and self.origin_region<=a<self.origin_region+0x80:return self.host_region+(a-self.origin_region)
        return a
    def read(self,a,width=4):
        data,off=self.locate(a,width)
        return int.from_bytes(ctypes.string_at(self.host(a),width)if self.physical else data[off:off+width],'little')
    def write(self,a,value,width=4):
        data,off=self.locate(a,width);raw=(value&((1<<(8*width))-1)).to_bytes(width,'little')
        if self.physical:ctypes.memmove(self.host(a),raw,width)
        else:data[off:off+width]=raw
    def bytes(self,a):return ctypes.string_at(self.host(a),len(self.regions[a]))if self.physical else bytes(self.regions[a])

class Contract:
    def __init__(self,memory,base,origin,multi,case,prototype,kind):
        self.m,self.base,self.origin,self.multi,self.case,self.prototype,self.kind=memory,base,origin,multi,case,prototype,kind
        self.events=[];self.cursor=memory.read(u32(multi+4))if prototype and kind==2 else None
    def invoke(self,args):
        self.events.append(tuple(args));count=len(self.events);m=self.m;mode=self.case%6
        if self.kind==1:
            head,node=args
            if mode==1:m.write(self.origin+2,count*0x1111,2)
            if mode==2:m.write(node+8,self.base+0x10c0)
            if mode==3:m.write(4,node)
            m.write(head,0 if count>=1+self.case%3 else self.base+0x1040+0x40*(count%3))
        elif self.prototype:
            node=self.cursor
            if mode==1:m.write(self.multi+4,0)
            if mode==2:m.write(node,0xffffffff)
            if mode==3:m.write(self.origin,self.case,2)
            next_node=self.base+0x1040+0x40*(count%3)
            m.write(node+8,0 if count>=1+self.case%3 else next_node)
            self.cursor=m.read(node+8)
        else:
            if mode==1:m.write(self.multi+8,0xfffffff0)
            elif mode==2:m.write(self.multi+8,self.base+0x1000+44*count)
            elif mode==3:m.write(self.origin+2,count*0x2222,2)
            elif mode==4:m.write(self.multi+8,0x80000000)
            m.write(self.multi+4,0 if count>=1+self.case%3 else 3)
        return u32(0x76543210+self.case+count)

def model(name,memory,args,origin,prototype,contract=None):
    log=[]
    def read(a,width=4):a=u32(a);log.append(('read',a,width));return memory.read(a,width)
    def write(a,v,width=4):a=u32(a);log.append(('write',a,width));memory.write(a,v,width)
    if name=='EGSTextureGetSpriteXY':
        sprite,out=args
        if sprite==0:return 22,log
        x=read(sprite+4,2);ox=read(origin,2);write(out,x+ox,2)
        y=read(sprite+6,2);oy=read(origin+2,2);write(out+2,y+oy,2)
        return 0,log
    if name=='SpriteDestroyMulti':
        multi=args[0]
        if not prototype:write(multi+4,0);return None,log
        node=read(multi+4);steps=0
        while node!=0:
            node=read(multi+4);contract.invoke([u32(multi+4),node]);node=read(multi+4);steps+=1
            if steps>32:raise ValueError('traversal exceeds test bound')
        return None,log
    window,multi=args;steps=0
    if prototype:
        node=read(multi+4)
        while node!=0:
            data=read(node);contract.invoke([window,data]);node=read(node+8);steps+=1
            if steps>32:raise ValueError('traversal exceeds test bound')
    else:
        count=s32(read(multi+4));i=0
        while i<count:
            i+=1;data=u32(read(multi+8)+44*(i-1));contract.invoke([window,data]);count=s32(read(multi+4));steps+=1
            if steps>32:raise ValueError('traversal exceeds test bound')
    return None,log

def state(name,base,size,origin,case,prototype,rng,dispatch):
    ram=bytearray(rng.randbytes(0x100));region=origin-0x40
    regions={base:bytearray(rng.randbytes(size)),region:bytearray(rng.randbytes(0x80)),0:ram,0x80000000:ram};m=Memory(regions)
    args_addr=base+0x300;result=base+0x380
    if name=='EGSTextureGetSpriteXY':
        sprites=[base+0x100,base+0x102,origin-4,origin-2,origin,origin+2,origin+4,0x10,0x80000010,0x80000000,0]
        sprite=sprites[case%len(sprites)]
        outputs=[base+0x140,sprite,sprite+2,sprite+4,sprite+6,origin-2,origin,origin+2,0,2,4,0x80000004]
        out=outputs[(case//len(sprites))%len(outputs)]
        if sprite==0 and case%3==0:out=0xffffffff
        args=[sprite,u32(out)]
    else:
        objects=[base+0x100,origin-0x10,origin,origin+4,0,0x10,0x80000010,0x80000000]
        multi=objects[case%len(objects)]
        nodes=[base+0x1000+0x40*i for i in range(6)]
        if case%9==1:nodes[0]=0x30
        elif case%9==2:nodes[0]=0x80000030
        elif case%9==3:nodes[0]=origin+0x10
        for i,node in enumerate(nodes):
            m.write(node,rng.getrandbits(32));m.write(node+4,0);m.write(node+8,nodes[i+1]if i<4 else 0)
        m.write(multi,rng.getrandbits(32))
        m.write(multi+4,([0,nodes[0],nodes[1],nodes[2]][(case//8)%4])if prototype else [0,1,2,5,-1,-0x80000000][(case//8)%6])
        if not prototype:m.write(multi+8,[base+0x1000,0xfffffff0,0,0x80000000][(case//48)%4])
        args=[multi]if name=='SpriteDestroyMulti'else[rng.getrandbits(32),multi]
    if dispatch:
        if case%4==0:args_addr=origin-0x20
        elif case%4==1:args_addr=0x40
        for i,arg in enumerate(args):m.write(args_addr+4*i,arg)
        candidates=[base+0x380,args_addr,origin,origin+4,4,args[-1]if name!='EGSTextureGetSpriteXY'else args[1]]
        result=candidates[(case//3)%len(candidates)]
        try:m.locate(result,4)
        except ValueError:result=base+0x380
    return regions,args,args_addr,result
