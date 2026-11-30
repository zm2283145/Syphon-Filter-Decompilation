"""Independent PS1 word models; all table/sentinel values are authored."""
def u32(v):return v&0xffffffff
def s32(v):v=u32(v);return v-0x100000000 if v&0x80000000 else v
class Memory:
    def __init__(self,regions):self.regions=regions;self.log=[]
    def locate(self,a):
        a=u32(a)
        for start,data in self.regions.items():
            if start<=a and a+4<=start+len(data):return data,a-start
        raise ValueError(('outside authored view',hex(a)))
    def read(self,a):
        self.log.append(('read',u32(a),4));data,off=self.locate(a);return int.from_bytes(data[off:off+4],'little')
    def write(self,a,v):
        self.log.append(('write',u32(a),4));data,off=self.locate(a);data[off:off+4]=u32(v).to_bytes(4,'little')
def model(name,m,value,addresses):
    ids,bullet,foot,pool,table=addresses
    if name=='BulletTextureGet':
        index=m.read(ids+4*value) if value<26 else 2
        return u32(bullet+44*index) if index else 0
    if name=='SpriteFootFxTextureGet':return u32(foot+44*value)
    if name=='SpriteInitTemporary':
        for i in range(42):m.write(pool+44*i+40,0);m.write(table+4*i,0xffffffff)
        return None
    index=u32(s32(u32((value-pool)*0xba2e8ba3))>>2)
    if index>=42:return 2
    header=s32(m.read(table+4*index))
    if header<=0:return 3
    count=1;result=0
    while count<header:
        slot=table+4*u32(index+count)
        if m.read(slot)!=0:
            result=3;break
        count+=1;m.write(slot,0xffffffff);header=s32(m.read(table+4*index))
    else:
        if m.read(table+4*u32(index+count))!=0:result=3
    m.write(table+4*index,0xffffffff)
    return result

def state(name,addresses,case,rng):
    ids,bullet,foot,pool,table=addresses
    region=pool-64;regions={ids:bytearray(rng.randbytes(104)),region:bytearray(rng.randbytes(64+1848+172+64))}
    m=Memory(regions)
    scalar=[0,1,2,25,26,27,0x7fffffff,0x80000000,0xffffffff,0x40000000,0x10000000,0x10000001]
    value=scalar[case] if case<len(scalar) else rng.getrandbits(32)
    for i in range(26):m.write(ids+4*i,rng.choice([0,1,2,0xffffffff,0x80000000,rng.getrandbits(32)]))
    if name=='BulletTextureGet' and case%2:value=case%30
    if name=='SpriteDisposeTemporary':
        index=case%46;value=u32(pool+44*index+[0,11,22,33][(case//46)%4])
        if case%13==0:value=rng.getrandbits(32)
        if index<42:
            header=[-1,0,1,2,42-index,43-index,0x7fffffff,-0x80000000][(case//7)%8]
            m.write(table+4*index,header)
            for j in range(index+1,43):m.write(table+4*j,0)
            terminal=index+header
            if header>0:
                if terminal<=42:m.write(table+4*terminal,[0,-1,1,0x80000000][(case//3)%4])
                elif index<42:m.write(table+4*42,rng.choice([-1,1,2]))
                if header>1 and case%5==1:m.write(table+4*(index+1),rng.choice([-1,1,2]))
    return regions,value
