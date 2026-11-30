"""Independent allocation model; original inputs stay local."""
from mips_leaf import execute

def u32(value):return value&0xffffffff
def s32(value):return (value&0x7fffffff)-(value&0x80000000)

def allocation_model(count,table,sprites,memory,memory_base,max_steps=1024):
    log=[]
    def read(index):
        address=u32(table+4*u32(index))
        offset=address-memory_base
        assert 0<=offset<=len(memory)-4,('model read out of view',hex(address))
        log.append(('read',address,4))
        return int.from_bytes(memory[offset:offset+4],'little',signed=True)
    def write(index,value):
        address=u32(table+4*u32(index))
        offset=address-memory_base
        assert 0<=offset<=len(memory)-4,('model write out of view',hex(address))
        log.append(('write',address,4))
        memory[offset:offset+4]=u32(value).to_bytes(4,'little')
    i=0
    steps=0
    if count<42:
        while True:
            steps+=1
            if steps>max_steps:raise RuntimeError('Model does not terminate within the specified bound')
            length=read(i)
            if length<=0:
                j=i
                if length<0:
                    end=s32(i+count)
                    while j<end:
                        steps+=1
                        if steps>max_steps:raise RuntimeError('Model does not terminate within the specified bound')
                        j=s32(j+1)
                        if read(j)>=0:break
                if j==s32(i+count):break
                i=j
            i=s32(i+read(i))
            if s32(i+count)>=42:break
    end=s32(i+count)
    if end>42:return 0,log
    write(i,count)
    j=s32(i+1)
    while j<end:
        write(j,0)
        j=s32(j+1)
    return u32(sprites+44*u32(i)),log

def allocation_state(case,rng,native):
    """Finite canonical states, plus bounded guest-only invalid-count stress."""
    table=[-1]*128
    counts=[1,2,3,5,6,7,21,40,41,42,43,44,64,0x7fffffff,0,1]
    count=counts[case%len(counts)]
    shape=(case//len(counts))%8
    if shape==1:
        table[:42]=[42]+[0]*41
    elif shape==2:
        table[:42]=[1]*42
    elif shape==3:
        table[:42]=[40]+[0]*39+[2,0]
    elif shape==4:
        table[:42]=[-1]*40+[2,0]
    elif shape in [5,6,7]:
        i=0
        while i<42:
            if rng.randrange(3):
                extent=min(rng.randrange(1,9),42-i)
                table[i]=extent
                table[i+1:i+extent]=[0]*(extent-1)
                i+=extent
            else:
                table[i]=-rng.randrange(1,8)
                i+=1
    # Native never indexes beyond its declared42 entries. A zero request
    # against a full pool can produce index42, so retain a free start there.
    if count==0 and native:table[0]=-1
    # Padding is authored mapped memory. These negative requests terminate
    # after a large positive skip and deliberately write outside42 entries.
    if not native and case%64 in [60,61,62,63]:
        count=[-1,-2,-3,-10][case%4]
        table[0]=42-count
    return count,table
