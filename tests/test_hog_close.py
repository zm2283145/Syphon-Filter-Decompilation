"""Independent Close oracle against original MIPS, typed C and production guest."""
from pathlib import Path
import ctypes,hashlib,mmap,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'))
from compare_builds import exe_info
from mips_leaf import execute
from hog_open_model import Memory,Contract,state,reference,SLOTS,CALLEES
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,*([ctypes.c_uint32]*5))
def image(version):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Original executable not supplied locally')
 im=exe_info(path);assert im['sha256']==HASHES[version];return im
def function(im,proto):
 a=0x800d98f0 if proto else 0x800dfc64;return a,im['data'][a-im['load']:a-im['load']+108]
class CloseContract:
 def __init__(self,memory,mutations):self.m=memory;self.mutations=mutations;self.events=[];self.errors=[]
 def call(self,kind,a=0,b=0,c=0,d=0):
  assert kind==2,(kind,a,b,c,d)
  self.events.append(('free',a))
  for address,value in self.mutations[len(self.events)-1]:self.m.write(address,value)
  return 0xa1234567 # void dependency's incidental register is discarded
def close_reference(m,c,out):
 if out==0:return 1
 handle=m.read(out)
 if handle==0:return 1
 image_word=m.read(handle)
 if image_word==0:return 1
 c.call(2,image_word);c.call(2,m.read(out));m.write(out,0);return 0
def configure(lib,provider):
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_void_p
 lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32
 lib.sf_test_hog_open_hook.argtypes=[HOOK];lib.sf_test_hog_open_hook.restype=None
 lib.sf_test_hog_open_errors.argtypes=[];lib.sf_test_hog_open_errors.restype=ctypes.c_uint32
 def invoke(kind,a,b,c,d):
  try:return provider.call(kind,a,b,c,d)
  except BaseException as error:provider.errors.append(repr(error));return 0
 hook=HOOK(invoke);lib.sf_test_hog_open_hook(hook);return hook
def original_close(im,proto,m,c,out):
 a,body=function(im,proto);regs=[]
 def free(args,memory,memory_base):return c.call(2,args[0])
 regions={p:data for p,data in m.regions.items()if p!=m.base}
 result,_=execute(body,a,[out],m.regions[m.base],m.base,stack_pointer=m.base+m.length-0x80,global_pointer=im['gp'],data_regions=regions,hooks={(0x800d80c4 if proto else 0x800de4a4):free},registers_out=regs,max_steps=128)
 assert regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==m.base+m.length-0x80 and regs[30]==0
 return result
def invoke_close(lib,implementation,m,out,args_address,result_address,high_native=False):
 if implementation=='dispatch':
  m.write(args_address,out)
  fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
  assert fn(0x800dfc64,1,ctypes.cast(m.pointer(args_address),ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(m.pointer(result_address),ctypes.POINTER(ctypes.c_uint32)))==1
  return m.read(result_address),result_address
 fn=lib.EGSHogClose if implementation=='native'else lib.sf_EGSHogClose
 fn.argtypes=[ctypes.c_void_p]if implementation=='native'else[ctypes.c_uint32];fn.restype=ctypes.c_uint32
 value=m.pointer(out)if high_native and out else out
 return fn(value),None
def close_state(base,length,case,rng,arena=0x80020000):
 low=bytearray(rng.randbytes(0x100));regions={base:bytearray(rng.randbytes(length)),arena:bytearray(rng.randbytes(0x4000)),0:low,0x80000000:low};m=Memory(regions,base,length)
 h1,h2=arena+0x100,arena+0x200
 out=[0,arena+0x40,h1,h1+4,h2,h2+4,base+0x500,0x20,0x80000020][case%9]
 handle=[0,h1,h2,0x40,0x80000040][(case//9)%5]
 if handle:m.write(handle,[0,rng.getrandbits(32),arena+0x1000][(case//45)%3])
 m.write(out,handle)
 args=base+0x500;result=[base+0x700,out or base+0x700,args,h1+4][(case//135)%4]
 # Reinstall the actual argument before cloning. It may alias the guarded output.
 m.write(args,out)
 values=[0,h2,0xffffffff,0x40,rng.getrandbits(32)]
 mutations=[[],[]]
 if case&1:mutations[0].append((out or 0x80000000,values[(case//2)%len(values)]))
 if case&2:mutations[0].append((args,rng.getrandbits(32)))
 if case&4:mutations[0].append((h1+4,rng.getrandbits(32)))
 if case&8:mutations[1].append((out or 0x80000000,rng.getrandbits(32)))
 if case&16:mutations[1].append((h2,rng.getrandbits(32)))
 return m,out,args,result,mutations
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_close_original(request,sandbox,psx_globals,version,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_close_contract_native'if proto else'hog_close_contract_native');rng=random.Random('HOG Close independent corpus')
 results=set();free_counts=set()
 for case in range(2048):
  start,out,args,resultptr,mutations=close_state(base,length,case,rng)
  expected=start.clone();oracle=CloseContract(expected,mutations);result=close_reference(expected,oracle,out)
  original=start.clone();observed=CloseContract(original,mutations);assert original_close(im,proto,original,observed,out)==result
  detail=(version,implementation,case,hex(out),oracle.events)
  assert original.snapshot()==expected.snapshot()and observed.events==oracle.events,detail
  start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=CloseContract(physical,mutations);hook=configure(lib,provider)
  actual,result_word=invoke_close(lib,implementation,physical,out,args,resultptr)
  assert actual==result and provider.events==oracle.events and not provider.errors and lib.sf_test_hog_open_errors()==0,detail
  if result_word is not None:expected.write(result_word,result)
  assert physical.snapshot()==expected.snapshot(),detail
  results.add(result);free_counts.add(len(oracle.events))
 assert results=={0,1}and free_counts=={0,2}
@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_close_high_views(request,sandbox,psx_globals,version,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_close_contract_native'if proto else'hog_close_contract_native')
 # Configure resolver signatures before registering a genuine 64-bit host range.
 dummy=CloseContract(None,[[],[]]);guard=configure(lib,dummy)
 backing=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(backing);address=ctypes.addressof(view);assert address>0xffffffff
 arena=lib.sf_draft_guest_address(address);assert 0xf0000000<=arena<0xf0400000 and lib.sf_draft_guest_ptr(arena)==address
 rng=random.Random('Close registered views')
 for case in range(128):
  start,out,args,resultptr,mutations=close_state(base,length,case+128,rng,arena)
  expected=start.clone();oracle=CloseContract(expected,mutations);result=close_reference(expected,oracle,out)
  original=start.clone();observed=CloseContract(original,mutations);assert original_close(im,proto,original,observed,out)==result and original.snapshot()==expected.snapshot()and observed.events==oracle.events
  start.resolver=lib.sf_draft_guest_ptr;start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=CloseContract(physical,mutations);hook=configure(lib,provider)
  actual,result_word=invoke_close(lib,implementation,physical,out,args,resultptr,implementation=='native')
  assert actual==result and provider.events==oracle.events and not provider.errors and lib.sf_test_hog_open_errors()==0
  if result_word is not None:expected.write(result_word,result)
  assert physical.snapshot()==expected.snapshot()
 del view
@pytest.mark.parametrize('fixture',['hog_close_contract_native','prototype_hog_close_contract_native'])
def test_close_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
 args=(ctypes.c_uint32*1)(0);result=ctypes.c_uint32(0xabcdef01)
 assert fn(0x800dfc64,0,args,ctypes.byref(result))==-1
 assert fn(0x800dfc64,1,None,ctypes.byref(result))==-1
 assert fn(0xdeadbeef,1,args,ctypes.byref(result))==0 and result.value==0xabcdef01
