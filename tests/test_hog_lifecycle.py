"""Real recovered Open→Close→Close chain, authored image and scoped heap contracts."""
import ctypes,mmap,random
import pytest
from test_hog_close import image,HASHES,Memory,Contract,state,reference,SLOTS,CALLEES,configure,CloseContract,close_reference,original_close,invoke_close
from mips_leaf import execute

def original_open(im,name,proto,m,provider,args):
 hooks={};arities={1:1,2:1,3:2,4:4,5:1,6:2,7:4}
 for kind,pair in CALLEES.items():
  def invoke(arguments,memory,memory_base,kind=kind):return provider.call(kind,*arguments[:arities[kind]])
  hooks[pair[1 if proto else 0]]=invoke
 slot=SLOTS[name];entry=slot[1 if proto else 0];body=im['data'][entry-im['load']:entry-im['load']+slot[2]]
 common=SLOTS['EGSHogOpen_Common'];address=common[1 if proto else 0]
 regions={a:data for a,data in m.regions.items()if a!=m.base}
 regs=[]
 result,_=execute(body,entry,args,m.regions[m.base],m.base,stack_pointer=m.base+m.length-0x80,global_pointer=im['gp'],data_regions=regions,hooks=hooks,code_regions={address:im['data'][address-im['load']:address-im['load']+352]},registers_out=regs,max_steps=512)
 assert regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==m.base+m.length-0x80 and regs[30]==0
 return result
def compiled_open(lib,name,implementation,m,p,args,high):
 if implementation=='dispatch':
  fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
  resultptr=m.base+0x900
  assert fn(SLOTS[name][0],len(args),ctypes.cast(m.pointer(p['args']),ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(resultptr,ctypes.POINTER(ctypes.c_uint32)))==1
  return m.read(resultptr),resultptr
 fn=getattr(lib,name if implementation=='native'else'sf_'+name);fn.restype=ctypes.c_uint32
 if implementation=='native':
  fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32]if name=='EGSHogOpen_Common'else[ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32]if name=='EGSHogOpenWithBuffer'else[ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p]
  if high:
   args=args.copy()
   for index in([2]if name=='EGSHogOpen_Common'else[0,2]):args[index]=m.pointer(args[index])
 else:fn.argtypes=[ctypes.c_uint32]*len(args)
 return fn(*args),None
def lifecycle(request,sandbox,version,name,implementation,high):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_close_contract_native'if proto else'hog_close_contract_native')
 guard=configure(lib,CloseContract(None,[[],[]]));backing=None
 if high:
  backing=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(backing);host=ctypes.addressof(view);assert host>0xffffffff
  arena=lib.sf_draft_guest_address(host);assert 0xf0000000<=arena<0xf0400000 and lib.sf_draft_guest_ptr(arena)==host
 else:arena=0x80020000
 rng=random.Random('HOG real lifecycle')
 for case in range(32 if high else 128):
  start,p,args=state(base,length,proto,case,rng,name,arena)
  # Success-only file contracts initialize both required automatic outputs.
  # Heap storage stays backed after free; no arbitrary host free is performed.
  p.update(output=arena+0x40,open_status=0,size_status=0,read_status=0,close_status=0,fail_alloc=0,size=0x100,mutate_out=set(),mutate_args=False,mutate_size=False)
  args[2]=p['output']
  if name!='EGSHogOpen_Common':args[0]=arena+0x3000;start.write_bytes(args[0],b'authored.hog\0')
  if name!='EGSHogOpen':args[3]=0 if case%2==0 else arena+0x2000;args[4]=0x100
  for index,value in enumerate(args):start.write(p['args']+4*index,value)
  expected=start.clone();oracle=Contract(expected,p,proto);expected_result,oracle=reference(name,expected,p,proto,args);assert expected_result==0
  original=start.clone();observed=Contract(original,p,proto)
  assert original_open(im,name,proto,original,observed,args)==0 and original.snapshot()==expected.snapshot()and observed.events==oracle.events
  start.resolver=lib.sf_draft_guest_ptr;start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=Contract(physical,p,proto);hook=configure(lib,provider)
  actual,outstatus=compiled_open(lib,name,implementation,physical,p,args,high)
  assert actual==0 and provider.events==oracle.events and not provider.errors and lib.sf_test_hog_open_errors()==0
  if outstatus is not None:expected.write(outstatus,0);original.write(outstatus,0)
  assert physical.snapshot()==expected.snapshot()
  handle=expected.read(p['output']);image_word=expected.read(handle)
  assert handle==p['h1']and image_word==(p['image']if name=='EGSHogOpen'or args[3]==0 else args[3])
  # All storage is authored and backed. The supplied-buffer path deliberately
  # frees its caller-supplied image; Close has no ownership flag to exempt it.
  close_plan=[[],[]]
  if case%8==3:close_plan[0]=[(p['h1']+4,0x12345678)]
  if case%8==5:close_plan[1]=[(p['output'],0xdeadbeef)]
  # Keep the successful ownership-chain output outside freed storage. The raw
  # backed-storage contract tests cover partial output/handle/argument aliases.
  argslot=p['args'];statusptr=base+0x920
  for m in[expected,original,physical]:m.write(argslot,p['output'])
  close_oracle=CloseContract(expected,close_plan);assert close_reference(expected,close_oracle,p['output'])==0
  close_observed=CloseContract(original,close_plan);assert original_close(im,proto,original,close_observed,p['output'])==0
  assert original.snapshot()==expected.snapshot()and close_observed.events==close_oracle.events==[('free',image_word),('free',handle)]
  close_provider=CloseContract(physical,close_plan);hook=configure(lib,close_provider)
  actual,stored=invoke_close(lib,implementation,physical,p['output'],argslot,statusptr,high and implementation=='native')
  assert actual==0 and close_provider.events==close_oracle.events and not close_provider.errors
  if stored is not None:expected.write(stored,0);original.write(stored,0)
  assert physical.snapshot()==expected.snapshot()and physical.read(p['output'])==0
  # A second Close sees the cleared output and makes no allocator calls.
  nofree=CloseContract(expected,[[],[]]);assert close_reference(expected,nofree,p['output'])==1 and nofree.events==[]
  nofree_orig=CloseContract(original,[[],[]]);assert original_close(im,proto,original,nofree_orig,p['output'])==1 and nofree_orig.events==[]
  assert original.snapshot()==expected.snapshot()
  nofree_c=CloseContract(physical,[[],[]]);hook=configure(lib,nofree_c)
  actual,stored=invoke_close(lib,implementation,physical,p['output'],argslot,statusptr,high and implementation=='native')
  assert actual==1 and nofree_c.events==[]and not nofree_c.errors and lib.sf_test_hog_open_errors()==0
  if stored is not None:expected.write(stored,1)
  assert physical.snapshot()==expected.snapshot()
 if high:del view
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_open_close_lifecycle(request,sandbox,psx_globals,version,name,implementation):lifecycle(request,sandbox,version,name,implementation,False)
@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_open_close_high_views(request,sandbox,psx_globals,version,name,implementation):lifecycle(request,sandbox,version,name,implementation,True)

@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_failed_allocations_then_close(request,sandbox,psx_globals,version,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_close_contract_native'if proto else'hog_close_contract_native');rng=random.Random('Hog failed allocation lifetime')
 guard=configure(lib,CloseContract(None,[[],[]]));name='EGSHogOpen_Common'
 for case in range(64):
  start,p,args=state(base,length,proto,case,rng,name)
  p.update(output=0x80020040,open_status=0,size_status=0,read_status=0,close_status=0,fail_alloc=1+case%2,size=0x100,mutate_out=set(),mutate_args=False,mutate_size=False)
  args[2]=p['output'];args[3]=0;args[4]=0
  for i,value in enumerate(args):start.write(p['args']+4*i,value)
  expected=start.clone();result,oracle=reference(name,expected,p,proto,args);assert result==3
  original=start.clone();observed=Contract(original,p,proto)
  assert original_open(im,name,proto,original,observed,args)==3 and observed.events==oracle.events and original.snapshot()==expected.snapshot()
  assert all(event[0]not in['close','free']for event in oracle.events)
  if p['fail_alloc']==1:assert expected.read(p['output'])==0
  else:assert expected.read(p['output'])==p['h1']and expected.read(p['h1'])==0
  start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=Contract(physical,p,proto);hook=configure(lib,provider)
  actual,stored=compiled_open(lib,name,implementation,physical,p,args,False)
  assert actual==3 and provider.events==oracle.events and not provider.errors
  if stored is not None:expected.write(stored,3);original.write(stored,3)
  assert physical.snapshot()==expected.snapshot()
  close_oracle=CloseContract(expected,[[],[]]);assert close_reference(expected,close_oracle,p['output'])==1 and close_oracle.events==[]
  close_observed=CloseContract(original,[[],[]]);assert original_close(im,proto,original,close_observed,p['output'])==1 and close_observed.events==[]
  assert original.snapshot()==expected.snapshot()
  close_provider=CloseContract(physical,[[],[]]);hook=configure(lib,close_provider)
  for m in[expected,original,physical]:m.write(p['args'],p['output'])
  actual,stored=invoke_close(lib,implementation,physical,p['output'],p['args'],base+0x920)
  assert actual==1 and close_provider.events==[]and not close_provider.errors and lib.sf_test_hog_open_errors()==0
  if stored is not None:expected.write(stored,1)
  assert physical.snapshot()==expected.snapshot()
