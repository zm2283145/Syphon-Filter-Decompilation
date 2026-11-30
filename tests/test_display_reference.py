"""Original/native/guest/dispatch checks for3 adjacent named SDK helpers."""
from pathlib import Path
import ctypes,functools,hashlib,json,random,struct
import pytest
from compare_builds import exe_info,normalize
from mips_leaf import execute
HERE=Path(__file__).resolve().parent
ROOT=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
CFG=json.loads((ROOT/'config/recovered_functions.json').read_text())
BUILDS=['prototype-1998-11-11','retail-1.0','retail-1.1']
NAMES=['EGSDisplayGetDefaultCamera','EGSAnimSetReferenceAnim','EGSDisplayRegisterScrimModel']
IMPLEMENTATIONS=['native_layout','guest_bridge','guest_dispatch']
PROTO=[0x800c5d28,0x800c5d38,0x800c5d48];RETAIL=[0x800cb544,0x800cb554,0x800cb564];SIZES=[16,16,12]
@functools.lru_cache(None)
def image(build):
 path=ROOT/'analysis'/build/'extracted/SCUS_942.40'
 if not path.is_file():pytest.skip('Local original not supplied')
 result=exe_info(path);assert result['sha256']==CFG['prototype_exe_sha256' if build.startswith('prototype') else 'retail_exe_sha256'];return result
def addresses(build):return(0x8012d840,0x8010fe30)if build.startswith('prototype')else(0x8012d698,0x801164dc)
def library(libraries,build):
 native=libraries['prototype'if build.startswith('prototype')else'retail']
 for n in ['camera','scrim']:
  fn=getattr(native,'sf_test_reference_'+n+'_address');fn.argtypes=[];fn.restype=ctypes.c_size_t
 native.sf_test_reference_call.argtypes=[ctypes.c_uint32]*3;native.sf_test_reference_call.restype=ctypes.c_size_t
 return native
def values(camera,scrim):
 result=[0,1,2,0xffffffff,0x80000000,0x7fffffff,0x12345678,camera,camera+0x9c,scrim]
 rng=random.Random('reference full32-bit opaque address words')
 return result+[rng.getrandbits(32)for _ in range(2048)]
def call(native,kind,implementation,value):return native.sf_test_reference_call(kind,IMPLEMENTATIONS.index(implementation),value)
@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('name',NAMES)
def test_display_reference_original(reference_libraries,psx_globals,build,implementation,name):
 native=library(reference_libraries,build);kind=NAMES.index(name);camera,scrim=addresses(build);original=image(build)
 mapped,size=psx_globals;assert mapped<scrim-16<camera and camera+176<=mapped+size
 native_camera=native.sf_test_reference_camera_address();native_scrim=native.sf_test_reference_scrim_address()
 entry=(PROTO if build.startswith('prototype')else RETAIL)[kind]
 code=original['data'][entry-original['load']:entry-original['load']+SIZES[kind]]
 rng=random.Random('reference independent RAM '+name);cases=values(camera,scrim) if kind else list(range(256))
 for value in cases:
  camera_initial=bytearray(rng.randbytes(192));scrim_initial=bytearray(rng.randbytes(36))
  camera_after=camera_initial.copy();scrim_after=scrim_initial.copy();registers=[];accesses=[]
  scratch=bytearray(b'\x93'*32)
  result,after=execute(code,entry,[]if kind==0 else[value],scratch,0x10000000,
    data_regions={camera-16:camera_after,scrim-16:scrim_after},global_pointer=original['gp'],registers_out=registers,access_log=accesses)
  assert after==b'\x93'*32 and registers[16:24]==[0]*8
  ctypes.memmove(native_camera,bytes(camera_initial[16:176]),160);ctypes.memmove(native_scrim,bytes(scrim_initial[16:20]),4)
  ctypes.memmove(camera-16,bytes(camera_initial),192);ctypes.memmove(scrim-16,bytes(scrim_initial),36)
  actual=call(native,kind,implementation,value)
  if kind==0:
   assert result==camera and actual==(native_camera if implementation=='native_layout'else camera)
   assert not accesses
   if implementation=='native_layout' and native_camera>0xffffffff:assert actual>0xffffffff
  else:
   # Original setters produce no defined return value.0 here belongs solely
   # to the authored harness/void-dispatch convention, not an original status.
   assert actual==0
  if implementation=='native_layout':
   assert ctypes.string_at(native_camera,160)==bytes(camera_after[16:176])
   assert ctypes.string_at(native_scrim,4)==bytes(scrim_after[16:20])
   assert ctypes.string_at(camera-16,192)==bytes(camera_initial) and ctypes.string_at(scrim-16,36)==bytes(scrim_initial)
  else:
   assert ctypes.string_at(camera-16,192)==bytes(camera_after) and ctypes.string_at(scrim-16,36)==bytes(scrim_after)
   assert ctypes.string_at(native_camera,160)==bytes(camera_initial[16:176]) and ctypes.string_at(native_scrim,4)==bytes(scrim_initial[16:20])
@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_EGSDisplayGetDefaultCamera_reference_alias_sequence(reference_libraries,psx_globals,build,implementation):
 native=library(reference_libraries,build);camera,scrim=addresses(build)
 pointer=native.sf_test_reference_camera_address()if implementation=='native_layout'else camera
 scrim_pointer=native.sf_test_reference_scrim_address()if implementation=='native_layout'else scrim
 for case,value in enumerate(values(camera,scrim)[:512]):
  prefix=bytes((i+case)&255 for i in range(160));ctypes.memmove(pointer,prefix,160)
  old_scrim=0xa5126473;ctypes.c_uint32.from_address(scrim_pointer).value=old_scrim
  assert call(native,0,implementation,0)==pointer
  assert call(native,1,implementation,value)==0
  assert ctypes.c_uint32.from_address(pointer+0x9c).value==value
  assert ctypes.string_at(pointer,0x9c)==prefix[:0x9c]
  assert ctypes.c_uint32.from_address(scrim_pointer).value==old_scrim
  assert call(native,2,implementation,value^0xdeadbeef)==0
  assert ctypes.c_uint32.from_address(scrim_pointer).value==value^0xdeadbeef
  assert ctypes.c_uint32.from_address(pointer+0x9c).value==value
@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('name',NAMES)
def test_display_reference_dispatch_result_and_argument_aliases(reference_libraries,psx_globals,build,name):
 native=library(reference_libraries,build);camera,scrim=addresses(build)
 fn=native.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
 kind=NAMES.index(name)
 for output in [camera+0x9c,scrim]:
   ctypes.c_uint32.from_address(camera+0x9c).value=0x89123456;ctypes.c_uint32.from_address(scrim).value=0x56781234
   # Dispatcher arguments themselves alias the field the selected setter can
   # overwrite; its value must be read before the void result-store0.
   argument=ctypes.cast(camera+0x9c,ctypes.POINTER(ctypes.c_uint32));result=ctypes.cast(output,ctypes.POINTER(ctypes.c_uint32))
   assert fn(RETAIL[kind],0 if kind==0 else 1,None if kind==0 else argument,result)==1
   expected_camera=0x89123456;expected_scrim=0x89123456 if kind==2 else 0x56781234
   if output==camera+0x9c:expected_camera=camera if kind==0 else 0
   else:expected_scrim=camera if kind==0 else 0
   assert ctypes.c_uint32.from_address(camera+0x9c).value==expected_camera
   assert ctypes.c_uint32.from_address(scrim).value==expected_scrim
@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('name',NAMES)
def test_display_reference_dispatch_arity(reference_libraries,psx_globals,build,name):
 native=library(reference_libraries,build);camera,scrim=addresses(build)
 fn=native.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
 initial_camera=bytes(range(160));ctypes.memmove(camera,initial_camera,160);ctypes.c_uint32.from_address(scrim).value=0x12345678
 value=ctypes.c_uint32(0x56789123);result=ctypes.c_uint32(0xabcdef12)
 kind=NAMES.index(name);target=RETAIL[kind]
 if kind:
  assert fn(target,0,ctypes.byref(value),ctypes.byref(result))==-1
  assert fn(target,1,None,ctypes.byref(result))==-1
 else:
  assert fn(target,0,None,ctypes.byref(result))==1 and result.value==camera
  # Zero-argument getter ignores even extra/opaque argument storage.
  assert fn(target,99,ctypes.cast(1,ctypes.POINTER(ctypes.c_uint32)),ctypes.byref(result))==1 and result.value==camera
  result.value=0xabcdef12
 assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0
 assert result.value==0xabcdef12 and ctypes.string_at(camera,160)==initial_camera and ctypes.c_uint32.from_address(scrim).value==0x12345678
def test_reference_pairing_and_global_identity():
 prototype=image(BUILDS[0]);retail=image(BUILDS[1]);other=image(BUILDS[2])
 p=prototype['data'][0x800c5c08-prototype['load']:0x800c5d28-prototype['load']]
 r=retail['data'][0x800cb424-retail['load']:0x800cb544-retail['load']]
 assert len(p)==len(r)==288 and normalize(p,prototype['gp'])[0]==normalize(r,retail['gp'])[0]
 # Each tiny interval is then corroborated by the adjacent ordered helper
 # cluster, its independent globals/field relationship, and exact compiled C.
 for pa,ra,size in zip(PROTO,RETAIL,SIZES):
  pc=prototype['data'][pa-prototype['load']:pa-prototype['load']+size]
  rc=retail['data'][ra-retail['load']:ra-retail['load']+size]
  assert normalize(pc,prototype['gp'])[0]==normalize(rc,retail['gp'])[0]
  assert rc==other['data'][ra-other['load']:ra-other['load']+size]
 text=(ROOT/'analysis/prototype-1998-11-11/extracted/SIPHON.MAP').read_text()
 assert '8012D840  gCameraArray'in text and '8010FE30  gScrimModel'in text

@pytest.fixture(scope='session')
def reference_libraries(native,prototype_native):
 return {'retail':native,'prototype':prototype_native}
