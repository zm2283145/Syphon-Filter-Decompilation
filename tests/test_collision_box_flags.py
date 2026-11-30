"""Named collision-box flag helpers: original/native/guest/dispatch checks."""
from pathlib import Path
import ctypes,functools,hashlib,json,random,struct
import pytest
from compare_builds import exe_info
from mips_leaf import execute
HERE=Path(__file__).resolve().parent
ROOT=next(p for p in [HERE,*HERE.parents]if(p/'config/recovered_functions.json').is_file())
CFG=json.loads((ROOT/'config/recovered_functions.json').read_text())
BUILDS=['prototype-1998-11-11','retail-1.0','retail-1.1']
NAMES=['CobjAddCollisionBoxGobj','CobjRemoveCollisionBoxGobj'];PATHS=['native_layout','guest_bridge','guest_dispatch']
PROTO=[0x800738fc,0x8007394c];RETAIL=[0x80073d88,0x80073dd8];SIZES=[80,32]
HASHES=['38bca0f4721cadf780c6f4d179f4bcb5422fd5b83076528240e8eeeb0e9251ce','949c4943a7b5b3ca885e7544aee65a5c7dbf763e33d47bd2b1ff94a993f1f3b7']
@functools.lru_cache(None)
def original(build,kind):
 path=ROOT/'analysis'/build/'extracted/SCUS_942.40'
 if not path.is_file():pytest.skip('Local original input not supplied')
 image=exe_info(path);assert image['sha256']==CFG['prototype_exe_sha256'if build.startswith('prototype')else'retail_exe_sha256']
 entry=(PROTO if build.startswith('prototype')else RETAIL)[kind]
 code=image['data'][entry-image['load']:entry-image['load']+SIZES[kind]]
 assert hashlib.sha256(code).hexdigest()==HASHES[kind]
 return image,entry,code

def library(libraries,build):
 lib=libraries['prototype'if build.startswith('prototype')else'retail']
 lib.sf_test_collision_call.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,*([ctypes.c_uint32]*4)];lib.sf_test_collision_call.restype=ctypes.c_uint32
 return lib

def call(lib,kind,implementation,owner,unused_1,unused_2,flag_1,flag_2):
 return lib.sf_test_collision_call(kind,PATHS.index(implementation),owner,unused_1,unused_2,flag_1,flag_2)

def corpus(kind):
 if kind:return [(v,0,0)for v in range(256)]
 rng=random.Random('collision flags exhaustive low-byte gating')
 values=[]
 for initial in range(256):
  for a,b in [(0,0),(1,0),(0,1),(1,1)]:values.append((initial,0xa5120000|a,0x65990000|b))
 for v in range(256):
  for a,b in [(v,0),(0,v),(v,v^255)]:values.append((rng.randrange(256),a,b))
 edges=[0,1,255,256,0x80000000,0xffffff00,0xffffffff,0x80000080,0x7fffffff,0x12345678]
 values.extend((rng.randrange(256),a,b)for a in edges for b in edges)
 values.extend((rng.randrange(256),rng.getrandbits(32),rng.getrandbits(32))for _ in range(2048))
 return values

@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',NAMES)
def test_collision_flags_original(collision_libraries,sandbox,build,implementation,name):
 kind=NAMES.index(name);lib=library(collision_libraries,build);image,entry,code=original(build,kind);base,size=sandbox;assert size>=512
 owner=base+64;state=base+160;stack=base+0x180;rng=random.Random(name+'independent guard bytes')
 for initial,a,b in corpus(kind):
  data=bytearray(rng.randbytes(512));struct.pack_into('<I',data,72,state);data[171]=initial
  if kind==0:struct.pack_into('<I',data,0x190,b)
  u,v=rng.getrandbits(32),rng.getrandbits(32);args=[owner,u,v,a,b]if kind==0 else[owner]
  registers=[];access=[];expected,after=execute(code,entry,args,data.copy(),base,stack_pointer=stack,global_pointer=image['gp'],registers_out=registers,access_log=access)
  wanted=data.copy();wanted[171]=(initial&0xf9)if kind else(initial|(2 if a&255 else 0)|(4 if b&255 else 0))
  assert expected==1 and after==wanted
  if kind==0:
   assert access[:2]==[('write',stack+16,4),('read',stack+16,1)]
   assert len(access)==2+3*bool(a&255)+3*bool(b&255)
  else:assert access==[('read',owner+8,4),('read',state+11,1),('write',state+11,1)]
  assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0
  ctypes.memmove(base,bytes(data),512)
  assert call(lib,kind,implementation,owner,u,v,a,b)==1 and ctypes.string_at(base,512)==bytes(wanted)

@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',NAMES)
def test_collision_pointer_reload_aliases(collision_libraries,sandbox,psx_globals,build,implementation,name):
 kind=NAMES.index(name);lib=library(collision_libraries,build);image,entry,code=original(build,kind);base,_=sandbox;stack=base+0x180;rng=random.Random(name+'pointer cell aliases')
 for alias_byte in range(4):
  for index in range(64):
   owner=0x80010004+index*4;state=owner-3+alias_byte;start=owner-32
   for a,b in ([(0,0),(1,0),(0,1),(1,1)]if kind==0 else[(0,0)]):
    if kind==0 and alias_byte==3 and a and b:continue
    primary=bytearray(rng.randbytes(128));struct.pack_into('<I',primary,40,state)
    regions={start:primary};second=state|(2<<(8*alias_byte))if a else state;second_flag=second+11
    if kind==0 and b and not(start<=second_flag<start+128):regions[second_flag-8]=bytearray(rng.randbytes(24))
    for at,buf in regions.items():assert psx_globals[0]<=at and at+len(buf)<=psx_globals[0]+psx_globals[1]
    before={at:bytes(buf)for at,buf in regions.items()};data=bytearray(rng.randbytes(512));struct.pack_into('<I',data,0x190,b)
    access=[];args=[owner,0xdeadbeef,0x87654321,a,b]if kind==0 else[owner]
    expected,after=execute(code,entry,args,data.copy(),base,stack_pointer=stack,global_pointer=image['gp'],data_regions=regions,access_log=access)
    assert expected==1
    if kind==0 and a and b:
     assert ('read',second_flag,1)in access and sum(e==('read',owner+8,4)for e in access)==2
    ctypes.memmove(base,bytes(data),512)
    for at,buf in before.items():ctypes.memmove(at,buf,len(buf))
    assert call(lib,kind,implementation,owner,0xdeadbeef,0x87654321,a,b)==1
    assert ctypes.string_at(base,512)==bytes(after)
    for at,buf in regions.items():assert ctypes.string_at(at,len(buf))==bytes(buf)

@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
def test_CobjAddCollisionBoxGobj_fifth_argument_preload(collision_libraries,sandbox,build,implementation):
 lib=library(collision_libraries,build);image,entry,code=original(build,0);base,_=sandbox;stack=base+0x180;owner=base+64;state=stack+5
 for fifth in [0,0x100,0xffffff00,1,128,255]:
  data=bytearray(b'\x53'*512);struct.pack_into('<I',data,72,state);struct.pack_into('<I',data,0x190,fifth)
  expected,after=execute(code,entry,[owner,0x11111111,0x22222222,1,fifth],data.copy(),base,stack_pointer=stack,global_pointer=image['gp'])
  assert expected==1 and after[0x190]==((fifth&255)|2|(4 if fifth&255 else 0))
  if fifth&255==0:assert after[0x190]==2 # Reloading a modified fifth arg would wrongly set4.
  ctypes.memmove(base,bytes(data),512)
  assert call(lib,0,implementation,owner,0x11111111,0x22222222,1,fifth)==1 and ctypes.string_at(base,512)==bytes(after)

@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
def test_CobjAddCollisionBoxGobj_disabled_invalid_owner(collision_libraries,sandbox,build,implementation):
 lib=library(collision_libraries,build);image,entry,code=original(build,0);base,_=sandbox;stack=base+0x180
 for owner in [0,1,0xffffffff,0xdeadbeef]:
  data=bytearray(b'\x37'*512);struct.pack_into('<I',data,0x190,0x12345600);access=[]
  result,after=execute(code,entry,[owner,0,0,0xffffff00,0x12345600],data.copy(),base,stack_pointer=stack,global_pointer=image['gp'],access_log=access)
  assert result==1 and after==data and access==[('write',stack+16,4),('read',stack+16,1)]
  ctypes.memmove(base,bytes(data),512)
  assert call(lib,0,implementation,owner,0,0,0xffffff00,0x12345600)==1 and ctypes.string_at(base,512)==bytes(data)

@pytest.mark.parametrize('name',NAMES)
@pytest.mark.parametrize('implementation',PATHS)
def test_collision_native_high_pointer_tokens(collision_libraries,name,implementation):
 kind=NAMES.index(name);lib=library(collision_libraries,BUILDS[1]);owner=ctypes.create_string_buffer(12);state=ctypes.create_string_buffer(12)
 lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32
 state_token=lib.sf_draft_guest_address(ctypes.addressof(state));struct.pack_into('<I',owner,8,state_token);state[11]=b'\xa9'
 owner_arg=ctypes.addressof(owner)if implementation=='native_layout'else lib.sf_draft_guest_address(ctypes.addressof(owner))
 assert call(lib,kind,implementation,owner_arg,0xdeadbeef,0xffffffff,0x12345680,0x65432180)==1
 assert state.raw[11]==(0xa9&0xf9 if kind else 0xaf)
 assert owner.raw[8:12]==struct.pack('<I',state_token)

@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('name',NAMES)
def test_collision_dispatch_argument_result_aliases(collision_libraries,sandbox,build,name):
 kind=NAMES.index(name);lib=library(collision_libraries,build);image,entry,code=original(build,kind);base,_=sandbox;stack=base+0x180
 fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
 for output_offset in [8,16]:
  data=bytearray(b'\x23'*512);owner=base+0x100;state=owner+5;args=[owner,0x77889900,state,1,0]
  struct.pack_into('<5I',data,0x100,*args);struct.pack_into('<I',data,0x190,0)
  expected,after=execute(code,entry,args if kind==0 else[owner],data.copy(),base,stack_pointer=stack,global_pointer=image['gp'])
  struct.pack_into('<I',after,0x100+output_offset,expected);ctypes.memmove(base,bytes(data),512)
  argument=ctypes.cast(owner,ctypes.POINTER(ctypes.c_uint32));result=ctypes.cast(owner+output_offset,ctypes.POINTER(ctypes.c_uint32))
  assert fn(RETAIL[kind],5 if kind==0 else 1,argument,result)==1 and ctypes.string_at(base,512)==bytes(after)

@pytest.mark.parametrize('name',NAMES)
def test_collision_dispatch_rejected_arity(collision_libraries,sandbox,name):
 kind=NAMES.index(name);lib=library(collision_libraries,BUILDS[1]);base,_=sandbox;data=bytes(range(256));ctypes.memmove(base,data,256)
 fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
 args=(ctypes.c_uint32*5)(base+64,1,2,0,0);result=ctypes.c_uint32(0xabcdef12);argc=5 if kind==0 else 1
 for wrong in range(argc):assert fn(RETAIL[kind],wrong,args,ctypes.byref(result))==-argc
 assert fn(RETAIL[kind],argc,None,ctypes.byref(result))==-argc
 assert fn(0xdeadbeef,argc,args,ctypes.byref(result))==0
 assert result.value==0xabcdef12 and ctypes.string_at(base,256)==data

def test_collision_MAP_bounds_unique_identity():
 path=ROOT/'analysis/prototype-1998-11-11/extracted/SIPHON.MAP'
 if not path.is_file():pytest.skip('Local prototype MAP not supplied')
 text=path.read_text()
 for n,a in zip(NAMES,PROTO):assert f'{a:08X}  {n}'in text
 assert '8007396C  CobjRemoveBulletCollisionBoxGobj'in text
 for kind in range(2):
  codes=[]
  for build in BUILDS:
   image,entry,code=original(build,kind);codes.append(code);assert image['data'].count(code)==1
  assert codes[0]==codes[1]==codes[2]

@pytest.fixture(scope='session')
def collision_libraries(native,prototype_native):
 return {'retail':native,'prototype':prototype_native}
