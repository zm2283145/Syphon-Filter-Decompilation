"""Behavior-only Root0 native/guest/dispatch and real integer-caller chains."""
from pathlib import Path
import ctypes,functools,hashlib,json,math,random,struct
import pytest
from compare_builds import exe_info
HERE=Path(__file__).resolve().parent
ROOT=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
CFG=json.loads((ROOT/'config/recovered_functions.json').read_text())
IMPLEMENTATIONS=['native_layout','guest_candidate','candidate_dispatch']
BUILD_NAMES=['prototype-1998-11-11','retail-1.0','retail-1.1']
NAMES=['SquareRoot0','EGSMathINT_VectorGetXZComponent','EGSMathINT_VectorGetXYComponent','EGSMathINT_VectorGetYZComponent']
RETAIL=[0x800ea904,0x800da108,0x800da1c0,0x800da278]
PROTO=[0x800e4554,0x800d3cec,0x800d3da4,0x800d3e5c]
TABLE_SHA='3f0083063d639f1fb35536144f32f71552279bce752e8eef5e6bf88425b39516'
@functools.lru_cache(None)
def original(build):
 path=ROOT/'analysis'/build/'extracted/SCUS_942.40'
 if not path.is_file():pytest.skip('Local original not supplied')
 result=exe_info(path);assert result['sha256']==CFG['prototype_exe_sha256' if build.startswith('prototype') else 'retail_exe_sha256']
 return result
def target(build):return PROTO if build.startswith('prototype') else RETAIL
def table_address(build):return 0x80109750 if build.startswith('prototype') else 0x8010fdb8
def original_view(build):
 data=original(build);table=table_address(build)
 result=data['data'][table-data['load']-640:table-data['load']+384]
 assert hashlib.sha256(result).hexdigest()==TABLE_SHA
 return result
def setup(native):
 native.sf_test_root0_configure.argtypes=[ctypes.c_uint32]*3;native.sf_test_root0_configure.restype=None
 native.sf_test_root0_register.argtypes=[ctypes.c_uint32];native.sf_test_root0_register.restype=ctypes.c_uint32
 native.sf_test_root0_event_count.argtypes=[];native.sf_test_root0_event_count.restype=ctypes.c_uint32
 native.sf_test_root0_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_root0_event.restype=ctypes.c_uint32
 native.sf_test_root0_invoke.argtypes=[ctypes.c_uint32]*4+[ctypes.POINTER(ctypes.c_uint32)];native.sf_test_root0_invoke.restype=ctypes.c_uint32
 native.sf_numeric_bind_square_root12_view.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_uint32];native.sf_numeric_bind_square_root12_view.restype=ctypes.c_uint32
 native.sf_numeric_unbind_square_root12_view.argtypes=[];native.sf_numeric_unbind_square_root12_view.restype=None
def configure(native,seed=0x93214567,forced=0,count=0):
 setup(native);native.sf_test_root0_configure(seed,forced,count)
 return [native.sf_test_root0_register(i) for i in range(32)]
def bind(native,data,first=-320):
 setup(native);storage=ctypes.create_string_buffer(data)
 assert native.sf_numeric_bind_square_root12_view(storage,first,len(data)//2)==1
 native._root0_view_owner=storage
 return storage
def invoke(native,kind,implementation,input_value,output=0):
 result=ctypes.c_uint32(0x12345678)
 status=native.sf_test_root0_invoke(kind,IMPLEMENTATIONS.index(implementation),input_value&0xffffffff,output,ctypes.byref(result))
 return status,result.value
def events(native):
 result=[]
 for i in range(native.sf_test_root0_event_count()):
  kind,a,b=[native.sf_test_root0_event(i,j) for j in range(3)]
  if kind==3:a=(a&0x7fffffff)-(a&0x80000000)
  result.append((['','write','read','lookup'][kind],a,b))
 return result
def check_effects(profile,native,implementation,before,trace,table):
 expected=[];stateful=profile=='gte_contract' and implementation!='native_layout'
 for kind,a,b in trace:
  if kind=='memory':
   if b==2 and table-640<=a<table+384:expected.append(('lookup',(a-table)//2,0))
  elif stateful:
   expected.append((kind,a,b))
   if kind=='write':before[30]=b
   if kind=='read':before[31]=b
 assert events(native)==expected
 assert [native.sf_test_root0_register(i) for i in range(32)]==before
def scalar_values():
 result=set(range(-512,513));rng=random.Random('SquareRoot0 recovered inputs')
 result.update(rng.randrange(-0x80000000,0x80000000) for _ in range(4096))
 result.update(n<<22 for n in range(64,256));result.update(n<<22 for n in range(-256,-64))
 for bit in range(32):
  for delta in [-1,0,1]:
   for sign in [-1,1]:
    value=sign*((1<<bit)+delta)
    if -0x80000000<=value<=0x7fffffff:result.add(value)
 return sorted(result)
def execute(original_runner,build,kind,input_value,output,memory,base,view):
 image=original(build);addresses=target(build);table=table_address(build)
 sizes=[132,84,84,84]
 code={a:image['data'][a-image['load']:a-image['load']+size] for a,size in zip(addresses,sizes)}
 trace=[];state={};registers=[];sp=base+len(memory)-0x100;before_memory=bytes(memory)
 result,after=original_runner.execute(code[addresses[kind]],addresses[kind],[input_value] if kind==0 else [input_value,output],memory,base,code_regions=code,
  data_regions={table-640:view} if view is not None else None,stack_pointer=sp,global_pointer=image['gp'],
  registers_out=registers,gte_trace=trace,gte_state_out=state)
 assert registers[16:24]==[0]*8 and registers[29]==sp
 # Original callee stack stores are outside the observable fixture contract.
 after[sp-base-128:sp-base]=before_memory[sp-base-128:sp-base]
 return result,after,trace,state
@pytest.mark.parametrize('build',BUILD_NAMES)
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_SquareRoot0_original_scalar(root0_native,root0_original,sandbox,build,implementation):
 profile,native=root0_native;base,size=sandbox;view=original_view(build);bind(native,view)
 indices=set()
 for value in scalar_values():
  memory=bytearray(b'\xa3'*size);expected,after,trace,_=execute(root0_original,build,0,value,0,memory,base,view)
  before=configure(native,(value&0xffffffff)^0x89123456)
  assert invoke(native,0,implementation,value)==(0,expected)
  check_effects(profile,native,implementation,before,trace,table_address(build))
  indices.update((a-table_address(build))//2 for kind,a,width in trace if kind=='memory' and width==2)
  assert after==b'\xa3'*size
 assert indices==set(range(192))|set(range(-320,-128))
@pytest.mark.parametrize('build',BUILD_NAMES)
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('kind',[1,2,3],ids=NAMES[1:])
def test_SquareRoot0_real_integer_plane_chains(root0_native,root0_original,sandbox,build,implementation,kind):
 profile,native=root0_native;base,size=sandbox;view=original_view(build);bind(native,view)
 rng=random.Random('real Root0 chain '+NAMES[kind]);offsets=list(range(-16,36,4))
 edges=[0,1,0xffffffff,0x7fffffff,0x80000000,4096,65536,0x12345678,0x40000000]
 seed=bytearray(rng.randbytes(size))
 for case in range(768):
  initial=seed.copy();owner=base+0x300;output=owner+offsets[case%len(offsets)]
  words=[edges[(case//13+i*3)%len(edges)] if case<384 else rng.getrandbits(32) for i in range(4)]
  if case%31==0:words[:3]=[0,0,0]
  struct.pack_into('<4I',initial,owner-base,*words)
  expected,after,trace,_=execute(root0_original,build,kind,owner,output,initial.copy(),base,view)
  ctypes.memmove(base,bytes(initial),size);before=configure(native,case^0x56789123)
  assert invoke(native,kind,implementation,owner,output)==(0,expected)==(0,0)
  assert ctypes.string_at(base,size)==bytes(after)
  check_effects(profile,native,implementation,before,trace,table_address(build))
def authored_view():
 # Independent synthetic external state for alias/corner contracts, not a
 # negative sqrt approximation or an embedded original table.
 words=[((i*911+0x5321)&0xffff) for i in range(512)]
 return struct.pack('<512H',*words)
@pytest.mark.parametrize('build',BUILD_NAMES)
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('kind',[1,2,3],ids=NAMES[1:])
def test_SquareRoot0_real_chain_view_aliases(root0_native,root0_original,psx_globals,build,implementation,kind):
 profile,native=root0_native;table=table_address(build);base=table-0x800;size=0x2000
 mapped,mapped_size=psx_globals;assert mapped<=base and base+size<=mapped+mapped_size
 rng=random.Random('Root0 readonly-view aliases '+NAMES[kind]);seed=bytearray(rng.randbytes(size));read_overlap=0;input_overlap=set()
 for case in range(64):
  initial=seed.copy();initial[table-base-640:table-base+384]=authored_view()
  owner=table-0x200+(case%8)*16 if case%2==0 else base+0x40
  words=[rng.getrandbits(32) for _ in range(4)]
  if case%17==0:words[:3]=[0,0,0]
  struct.pack_into('<4I',initial,owner-base,*words)
  output=owner+((case//2)%4)*4
  if case%2:
   _,_,probe,_=execute(root0_original,build,kind,owner,output,initial.copy(),base,None)
   lookup=[a for event,a,width in probe if event=='memory' and width==2]
   if lookup:output=lookup[0]&~3
  expected,after,trace,_=execute(root0_original,build,kind,owner,output,initial.copy(),base,None)
  lookup=[a for event,a,width in trace if event=='memory' and width==2]
  if lookup and output<=lookup[0]<output+4:read_overlap+=1
  if owner<=output<owner+16:input_overlap.add(output-owner)
  ctypes.memmove(base,bytes(initial),size);setup(native)
  assert native.sf_numeric_bind_square_root12_view(table-640,-320,512)==1
  before=configure(native,case^0x89215673)
  assert invoke(native,kind,implementation,owner,output)==(0,expected)==(0,0)
  assert ctypes.string_at(base,size)==bytes(after)
  check_effects(profile,native,implementation,before,trace,table)
 assert read_overlap>0 and input_overlap>={0,4,8,12}
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_SquareRoot0_authored_wrap_and_sign_extension(root0_native,implementation):
 profile,native=root0_native
 # These independent expected words distinguish wrapped32-bit intermediate
 # arithmetic from wide shifts and arithmetic-right shifts of negative words.
 cases=[(4096,0,-1,0x000fffff),(0x40000000,0,32767,0x0003fff8),(-0x80000000,-192,-32768,0x000c0000),(1,0,32767,7)]
 for value,index,sample,expected in cases:
  bind(native,struct.pack('<h',sample),index);before=configure(native)
  assert invoke(native,0,implementation,value)==(0,expected)
  observed=events(native);assert observed[-1]==('lookup',index,0)
  if profile=='gte_contract' and implementation!='native_layout':assert [event[0] for event in observed]==['write','read','lookup']
  else:assert observed==[('lookup',index,0)] and [native.sf_test_root0_register(i) for i in range(32)]==before
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_SquareRoot0_view_failures_and_zero(root0_native,sandbox,implementation):
 profile,native=root0_native;base,size=sandbox;setup(native)
 # Invalid bindings clear a previous valid view, rather than retaining it.
 data=ctypes.create_string_buffer(authored_view())
 bindings=[(None,-320,512),(ctypes.addressof(data)+1,-320,512),(data,-321,512),(data,-320,513),(data,192,1),(data,0,0),(data,191,2)]
 for binding in bindings:
  bind(native,authored_view());assert native.sf_numeric_bind_square_root12_view(*binding)==0
  before=configure(native);assert invoke(native,0,implementation,4096)==(0x100,0x12345678)
  stateful=profile=='gte_contract' and implementation!='native_layout'
  assert events(native)==([('write',30,4096),('read',31,19)] if stateful else [])
  if stateful:before[30]=4096;before[31]=19
  assert [native.sf_test_root0_register(i) for i in range(32)]==before
 for value in [0,-1]:
  native.sf_numeric_unbind_square_root12_view();before=configure(native)
  assert invoke(native,0,implementation,value)==(0,0)
  stateful=profile=='gte_contract' and implementation!='native_layout'
  assert events(native)==([('write',30,value&0xffffffff),('read',31,32)] if stateful else [])
  if stateful:before[30]=value&0xffffffff;before[31]=32
  assert [native.sf_test_root0_register(i) for i in range(32)]==before
 # Missing negative prefix remains an explicit failure; it is not filled with0.
 bind(native,struct.pack('<192h',*(math.isqrt(n<<18) for n in range(64,256))),0)
 configure(native);assert invoke(native,0,implementation,-0x80000000)==(0x100,0x12345678)
 # Failure before the wrapper store preserves aliased input/output and result.
 for kind in [1,2,3]:
  for offset in [0,4,8,12]:
   owner=base+0x200;initial=struct.pack('<4I',4096,4096,4096,0x89125673)
   ctypes.memmove(owner,initial,16);native.sf_numeric_unbind_square_root12_view();configure(native)
   assert invoke(native,kind,implementation,owner,owner+offset)==(0x100,0x12345678)
   assert ctypes.string_at(owner,16)==initial
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_SquareRoot0_high_pointer_output(root0_native,implementation):
 profile,native=root0_native
 bind(native,struct.pack('<192h',*(math.isqrt(n<<18) for n in range(64,256))),0)
 storage=(ctypes.c_uint32*8)(3,4,12,0x12345678,0x76543210,0xabcdef98,0,0)
 native.sf_test_root0_guest_address.argtypes=[ctypes.c_void_p];native.sf_test_root0_guest_address.restype=ctypes.c_uint32
 owner=native.sf_test_root0_guest_address(storage);assert owner!=0
 if ctypes.addressof(storage)>0xffffffff:assert 0xf0000000<=owner<0xf0400000
 output=owner+12
 configure(native);assert invoke(native,2,implementation,owner,output)==(0,0)
 # XY has3^2+4^2=25. W is overwritten with5, neighboring words survive.
 assert list(storage)==[3,4,12,5,0x76543210,0xabcdef98,0,0]
def test_SquareRoot0_dispatch_arity_without_effects(root0_native):
 _,native=root0_native;before=configure(native)
 fn=native.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
 result=ctypes.c_uint32(0x12345678);args=(ctypes.c_uint32*2)(0,0)
 for address,arity in zip(RETAIL,[1,2,2,2]):
  assert fn(address,arity-1,args,ctypes.byref(result))==-arity
  assert fn(address,arity,None,ctypes.byref(result))==-arity
 assert fn(0xdeadbeef,2,args,ctypes.byref(result))==0
 assert events(native)==[] and result.value==0x12345678
 assert [native.sf_test_root0_register(i) for i in range(32)]==before
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_SquareRoot0_independent_positive_generator(root0_native,implementation):
 _,native=root0_native
 data=struct.pack('<192h',*(math.isqrt(n<<18) for n in range(64,256)))
 assert hashlib.sha256(data).hexdigest()=='45ca1b7b619b33961c03c82243b8baf59fc50c49b4d7eefc94b76edbd417a5c8'
 bind(native,data,0)
 for n in range(64,256):
  configure(native);assert invoke(native,0,implementation,n<<22)==(0,math.isqrt(n<<18)<<2)
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS[1:])
def test_SquareRoot0_optional_gte_consumes_readback(root0_gte_native,implementation):
 native=root0_gte_native
 bind(native,struct.pack('<192h',*(math.isqrt(n<<18) for n in range(64,256))),0)
 for value,count in [(4096,0),(4096,33),(4096,0xffffffff),(4096,32),(4096,20),(0,31),(-1,31),(-0x80000000,2)]:
  before=configure(native,0x89125673,1,count)
  assert invoke(native,0,implementation,value)==(0x200,0x12345678)
  assert events(native)==[('write',30,value&0xffffffff),('read',31,count)]
  text=f'{value&0xffffffff:032b}';actual=next((i for i,v in enumerate(text) if v!=text[0]),32)
  before[30]=value&0xffffffff;before[31]=actual
  assert [native.sf_test_root0_register(i) for i in range(32)]==before
 # A different returned count with the same even part proves the observed
 # API readback is consumed, while preserving the original low-bit masking.
 configure(native,0,1,18)
 assert invoke(native,0,implementation,4096)==(0,64)
 assert events(native)==[('write',30,4096),('read',31,18),('lookup',0,0)]
