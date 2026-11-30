"""Independent sparse authored state and original numeric/access contracts."""
import ctypes
def u(v):return v&0xffffffff
def s(v):return(v&0x7fffffff)-(v&0x80000000)
def norm(v):return v|0x80000000 if 0<=v<0x200000 else v
def slots(proto):return(0x801103f4,0x801102f6,0x80110168)if proto else(0x80116adc,0x801169ba,0x801167cc)
class Memory:
 def __init__(self,regions,physical=False):self.regions,self.physical=regions,physical
 def clone(self):
    result={a:b.copy()for a,b in self.regions.items()if a not in[0,0x80000000]};ram=self.regions[0].copy();result[0]=ram;result[0x80000000]=ram;return Memory(result)
 def locate(self,a,width):
    a=norm(u(a))
    if a%width:raise ValueError('unaligned authored access')
    for start,buf in self.regions.items():
        if start<=a and a+width<=start+len(buf):return buf,a-start
    raise ValueError(('outside authored memory',hex(a),width))
 def read(self,a,width=4):
    buf,off=self.locate(a,width);return int.from_bytes(ctypes.string_at(norm(u(a)),width)if self.physical else buf[off:off+width],'little')
 def write(self,a,v,width=4):
    buf,off=self.locate(a,width);raw=(v&((1<<(8*width))-1)).to_bytes(width,'little')
    if self.physical:ctypes.memmove(norm(u(a)),raw,width)
    else:buf[off:off+width]=raw
def model(name,m,proto,index):
 table,initialized,enabled=slots(proto);log=[];knowledge={}
 def read(a,width=4):a=u(a);log.append(('read',a,width));return m.read(a,width)
 def write(a,v,width=4):a=u(a);log.append(('write',a,width));m.write(a,v,width)
 record=u(read(table)+u(index<<4));flags=read(record,2);knowledge['record']=record;knowledge['initial_flags']=flags
 if name=='NPCInitTerrainGenerator':
    if(flags&0x7ff)==0:write(record,flags|0x7ff,2)
    count=read(initialized,2);flags=read(record,2);knowledge['count']=count
    result=flags&0xbfff;write(record,result,2);write(initialized,count+1,2);path='initialize_low_zero'if knowledge['initial_flags']&0x7ff==0 else'initialize_low_nonzero'
 elif name=='NPCDisableGenerator':
    count=read(enabled);knowledge['count']=count;result=flags&0xbfff;write(record,result,2)
    if s(count)>0:result=u(count-1);write(enabled,result);path='disable_positive'
    else:path='disable_negative'if s(count)<0 else'disable_zero'
 else:
    result=flags&0x7ff
    if flags&0x4000:path='enable_already'
    elif result==0:result=flags&0xc7ff;path='enable_empty'
    else:
        count=read(enabled);knowledge['count']=count;result=(flags&0xc7ff)|0x4000;write(record,result,2);write(enabled,count+1);path='enable_active'
 knowledge['path']=path
 return result,log,knowledge
def state(base,length,proto,case,rng,dispatch):
 table,initialized,enabled=slots(proto);region=enabled&~0xff;low=bytearray(rng.randbytes(0x100))
 regions={base:bytearray(rng.randbytes(length)),region:bytearray(rng.randbytes(0x500)),0x80020000:bytearray(rng.randbytes(0x800)),0:low,0x80000000:low};m=Memory(regions)
 indexes=[0,1,15,0xffffffff,0x80000000,0x10000000,0x90000001,0xfffffff0]
 index=indexes[case%len(indexes)]
 locations=[0,2,0x80000000,0x80000002,base+0x100,0x80020000,table,table+2,initialized,initialized-2,initialized+2,enabled,enabled+2,enabled-2,enabled+4,base+0x300]
 record=locations[(case//len(indexes))%len(locations)]
 m.write(table,u(record-u(index<<4)))
 m.write(initialized,[0,1,0x7ff,0x3fff,0x4000,0x7fff,0xfffe,0xffff][(case//3)%8],2)
 m.write(enabled,[0,1,2,0x7fffffff,0x80000000,0x80000001,0xffffffff,0xfffe0000,0x12345678][(case//5)%9])
 flags=[0,1,0x7ff,0x800,0x3800,0x3fff,0x4000,0x4001,0x47ff,0x7fff,0x8000,0x8001,0xbfff,0xc000,0xc001,0xc7ff,0xffff][(case//7)%17]
 if norm(record)not in[table,table+2]:m.write(record,flags,2)
 args=base+0x300;m.write(args,index)
 choices=[base+0x380,table,initialized-2,enabled,enabled+4,args,0,4,0x80020000]
 if norm(record)%4==0:choices.append(record)
 result=choices[(case//2)%len(choices)]
 return m,index,args,result
