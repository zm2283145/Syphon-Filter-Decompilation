"""Original-MIPS comparisons with authored RAM; no original payload embedded."""
from pathlib import Path
import ctypes,functools,mmap,random,struct,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'tools/compare_builds.py').is_file());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];ROUTES=['native','guest','dispatch'];MASK=0xffffffff

# Guest tokens describe64KiB windows from their registered base, without
# owning Python mappings. Keep one caller-owned backing per loaded library;
# registering a tiny interior pointer then closing it poisons later reuse.
_high_output_windows={}
def high_output_window(lib):
 key=lib._handle
 if key not in _high_output_windows:
  memory=mmap.mmap(-1,0x20000);view=(ctypes.c_uint8*0x20000).from_buffer(memory);base=ctypes.addressof(view)
  assert base>MASK
  translate=lib.sf_draft_guest_address;translate.argtypes=[ctypes.c_void_p];translate.restype=ctypes.c_uint32
  for offset in range(0,0x10001,0x1000):
   at=base+offset;token=translate(at)
   if 0xf0000000<=token<0xf0400000 and(token&0xffff)+256<=0x10000:
    _high_output_windows[key]=(memory,view,at,token,offset);break
  else:pytest.fail('Could not represent the complete authored output/guard span in one guest window')
 return _high_output_windows[key]

def signed(v):return(v&0x7fffffff)-(v&0x80000000)
def norm(a):return a|0x80000000 if a<0x200000 else a
def controls(proto):return(0x8010f660,0x80110388)if proto else(0x80115ccc,0x80116a5c)
@functools.lru_cache(None)
def image(version):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if version.startswith('prototype')else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e');return im
class State:
 def __init__(self,regions):self.regions=regions
 def locate(self,a,n):
  a=norm(a)
  for base,data in self.regions.items():
   if base<=a and a+n<=base+len(data):return data,a-base
  raise ValueError(('unmapped authored state',hex(a),n))
 def get(self,a,n=4):d,o=self.locate(a,n);return int.from_bytes(d[o:o+n],'little')
 def put(self,a,v,n=4):d,o=self.locate(a,n);d[o:o+n]=(v&((1<<(8*n))-1)).to_bytes(n,'little')
 def clone(self):return State({a:bytearray(d)for a,d in self.regions.items()})
 def install(self):
  for a,d in self.regions.items():ctypes.memmove(a,bytes(d),len(d))
 def assert_host(self):
  for a,d in self.regions.items():assert ctypes.string_at(a,len(d))==bytes(d),hex(a)
 def bytes(self):return{a:bytes(d)for a,d in self.regions.items()}
def create(base,length,proto,rng):
 table,count=controls(proto);return State({base:bytearray(rng.randbytes(length)),table&~255:bytearray(rng.randbytes(512)),count&~255:bytearray(rng.randbytes(512))})
def model(m,proto,index,output):
 table,count=controls(proto);log=[('read',count,4)]
 if signed(index)>=signed(m.get(count))or signed(index)<0:return 0,log
 record=(m.get(table)+76*(index&MASK))&MASK;log.append(('read',table,4))
 for group in[0,16]:
  words=[]
  for off in range(group,group+16,4):words.append(m.get((record+4+off)&MASK));log.append(('read',(record+4+off)&MASK,4))
  for i,value in enumerate(words):at=(output+group+4*i)&MASK;m.put(at,value);log.append(('write',at,4))
 return 1,log

def original(im,proto,m,index,output,base,length):
 entry=0x80016d1c if proto else 0x8001704c;body=im['data'][entry-im['load']:entry-im['load']+140];log=[];regs=[];trace=[]
 extra={a:d for a,d in m.regions.items()if a!=base}
 if 0x80040000 in extra:extra[0x40000]=extra.pop(0x80040000)
 result,_=execute(body,entry,[index,output],m.regions[base],base,max_steps=64,stack_pointer=base+length-64,global_pointer=im['gp'],data_regions=extra,access_log=log,registers_out=regs,call_trace=trace)
 assert trace==[]and regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==base+length-64 and regs[30]==0
 return result,log

def invoke(lib,route,index,output,args,result):
 if route=='dispatch':
  fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
  p=ctypes.cast(norm(result),ctypes.POINTER(ctypes.c_uint32));assert fn(0x8001704c,2,ctypes.cast(norm(args),ctypes.POINTER(ctypes.c_uint32)),p)==1;return p[0]
 fn=getattr(lib,('sf_'if route=='guest'else'')+'LevelGetGameObjectMatrix');fn.argtypes=[ctypes.c_int32,ctypes.c_uint32 if route=='guest'else ctypes.c_void_p];fn.restype=ctypes.c_int32;return fn(signed(index),output)

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGetGameObjectMatrix_original_overlap(request,sandbox,psx_globals,version,route):
 base,length=sandbox;proto=version.startswith('prototype');lib=request.getfixturevalue('prototype_native'if proto else'native');im=image(version);rng=random.Random('level matrix aliases '+version);table,count=controls(proto);valid=invalid=control=overlap=physical=0
 for case in range(1536):
  m=create(base,length,proto,rng);index=[0,1,2,17,0x1fffffff,0x40000000,0x7ffffffe][case%7];limit=[1,2,3,18,0x20000000,0x40000001,0x7fffffff][case%7]
  if case%4==0:index=[0xffffffff,0x80000000,0x7fffffff,0,1][(case//4)%5];limit=[0x7fffffff,0xffffffff,0x80000000,0,1][(case//4)%5]
  record=[base+0x400,table-4,count-4,base+0x600][(case//3)%4];source=record+4
  output=[base+0x900,source+4*((case//7)%17-8),table-16,count-16][case%4]
  if case%19==0:record=0x40040;source=record+4;m.regions[0x80040000]=bytearray(rng.randbytes(256));output=base+0xa00;physical+=1
  m.put(table,(record-76*index)&MASK);m.put(count,limit)
  args=[base+0x80,source,output][case%3];result=[base+0x100,output+8,table,count,args][(case//5)%5]
  # Dispatcher reads its two incoming words before stores by the target. Inputs
  # deliberately alias source/destination, without requiring fabricated values.
  if route=='dispatch':
   if norm(args)<=table<norm(args)+8 or norm(args)<=count<norm(args)+8:args=base+0x80
   m.put(args,index);m.put(args+4,output);index=m.get(args);output=m.get(args+4)
  before=m.clone();expected=m.clone();want,readwrite=model(expected,proto,index,output)
  guest=m.clone();got,events=original(im,proto,guest,index,output,base,length);assert got==want and guest.bytes()==expected.bytes()
  assert [(a,b,n)for a,b,n,*_ in events]==readwrite
  if route=='dispatch':expected.put(result,want)
  before.install();assert invoke(lib,route,index,output,args,result)==want;expected.assert_host()
  valid+=want;invalid+=1-want;control+=output<=table<output+32 or output<=count<output+32;overlap+=abs(norm(source)-norm(output))<32
 assert valid>700 and invalid>100 and control>200 and overlap>100 and physical>0

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGetGameObjectMatrix_rejected_no_pointer_access(request,sandbox,psx_globals,version,route):
 base,length=sandbox;proto=version.startswith('prototype');lib=request.getfixturevalue('prototype_native'if proto else'native');im=image(version);rng=random.Random('rejected getter');table,count=controls(proto)
 values=[0x80000000,0x80000001,0xffffffff,0,1,2,666,0x10000,0x7ffffffe,0x7fffffff];done=0
 for limit in values:
  for index in values:
   if signed(index)<signed(limit)and signed(index)>=0:continue
   m=create(base,length,proto,rng);m.put(count,limit);m.put(table,0xdeadbeef);args=base+0x80;result=base+0x100;output=0xdeadbeec;m.put(args,index);m.put(args+4,output)
   want=m.clone();orig=m.clone();got,events=original(im,proto,orig,index,output,base,length);assert got==0 and orig.bytes()==want.bytes()and[(a,b,n)for a,b,n,*_ in events]==[('read',count,4)]
   if route=='dispatch':want.put(result,0)
   m.install();assert invoke(lib,route,index,output,args,result)==0;want.assert_host();done+=1
 assert done==79

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGetGameObjectMatrix_high_output(request,sandbox,psx_globals,version,route):
 base,length=sandbox;proto=version.startswith('prototype');lib=request.getfixturevalue('prototype_native'if proto else'native');im=image(version);rng=random.Random('high output');table,count=controls(proto)
 memory,view,at,window_token,offset=high_output_window(lib);token=window_token+64
 for index in[0,1,0x7ffffffe]:
  m=create(base,length,proto,rng);record=base+0x400;m.put(table,(record-76*index)&MASK);m.put(count,0x7fffffff);out=base+0x900;expected=m.clone();want,_=model(expected,proto,index,out);orig=m.clone();assert original(im,proto,orig,index,out,base,length)[0]==want;assert orig.bytes()==expected.bytes();matrix=bytes(expected.locate(out,32)[0][out-base:out-base+32])
  args=base+0x80;result=base+0x100;m.put(args,index);m.put(args+4,token);m.install();ctypes.memset(ctypes.addressof(view),0xa5,len(view))
  assert invoke(lib,route,index,at+64 if route=='native'else token,args,result)==1
  guard=bytearray(b'\xa5'*len(view));guard[offset+64:offset+96]=matrix;assert bytes(view)==bytes(guard)
  if route=='dispatch':m.put(result,1)
  m.assert_host()
