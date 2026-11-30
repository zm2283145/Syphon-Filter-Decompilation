"""Actual link/owner/registered-boundary tests; no default numerical algorithm."""
from pathlib import Path
import ctypes,importlib.util,itertools,json,os,struct,subprocess,sys
import pytest
from functools import lru_cache
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').exists());sys.path[:0]=[str(OUT),str(ROOT/'tools')]
from build_host import build as shared_build
from frame_matrix_profiles import frame_matrix_profile
from test_frame_get_matrix import api,invoke
@lru_cache(maxsize=None)
def build(profile='default',prototype=False):
    options={'default':{},'sdk':{'sdk_math_contract':True},'getter':{'get_matrix_contract':True},'caller':{'stub_get_matrix':True}}
    return shared_build(prototype=prototype,**options[profile])
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t,ctypes.c_size_t)
def hook_api(lib):return api(lib,'sf_test_frame_matrix_set_hook',[ctypes.c_void_p],None)
def library(profile,prototype=False):return ctypes.CDLL(str(build(profile,prototype)))

@pytest.mark.parametrize('caller,sdk,getter',list(itertools.product([False,True],repeat=3)))
def test_profile_owners_and_invalid_combinations(caller,sdk,getter):
    if getter and(caller or sdk):
        with pytest.raises(ValueError):frame_matrix_profile(caller_contract=caller,sdk_math_contract=sdk,getter_math_contract=getter)
    else:
        plan=frame_matrix_profile(caller_contract=caller,sdk_math_contract=sdk,getter_math_contract=getter)
        assert(plan['owners']['getter']=='real')==(not caller)
        assert(plan['owners']['invert']=='getter_contract')==getter
        assert ('tools/host_compat/frame_get_matrix_contract.c'in plan['sources'])==getter
        assert bool(plan['stubbed'])==caller

@pytest.mark.parametrize('profile',['default','sdk','getter','caller'])
@pytest.mark.parametrize('prototype',[False,True])
def test_actual_profiles_link(profile,prototype):
    lib=library(profile,prototype)
    assert lib.EGSFrameGetMatrix and lib.sf_EGSFrameGetMatrix and lib.CompMatrixLV and lib.EGSMath_MatrixInvert

@pytest.mark.parametrize('prototype',[False,True])
def test_default_real_copy_without_registered_math(sandbox,psx_globals,prototype):
    lib=library('default',prototype);base,size=sandbox;source=base+0x100;output=base+0x200;heap=bytearray(range(256))*(size//256);ctypes.memmove(base,bytes(heap),size);hook_api(lib)(None)
    assert invoke(lib,'native_layout',source,0,output)==0
    expected=bytearray(heap[0x100:0x120])
    for offset in[2,6,10,14]:struct.pack_into('<H',expected,offset,(-struct.unpack_from('<H',expected,offset)[0])&65535)
    struct.pack_into('<I',expected,24,(-struct.unpack_from('<I',expected,24)[0])&0xffffffff)
    assert ctypes.string_at(output,32)==expected
    assert api(lib,'sf_test_frame_matrix_calls',[],ctypes.c_uint32)()==0 and api(lib,'sf_test_setters_event_count',[],ctypes.c_uint32)()==0

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_default_registered_provider_only(sandbox,psx_globals,prototype,implementation):
    lib=library('default',prototype);base,size=sandbox;frame,relative,output=base+0x100,base+0x200,base+0x300;events=[];inverse=[]
    interface_hook_type=ctypes.CFUNCTYPE(ctypes.c_size_t,ctypes.c_uint32,*([ctypes.c_size_t]*4));ui_events=[]
    @interface_hook_type
    def ui(kind,a,b,c,d):ui_events.append(kind);return 0
    api(lib,'sf_test_interface_set_hook',[interface_hook_type],None)(ui)
    @HOOK
    def callback(kind,a,b,c):
        events.append((kind,a,b,c))
        if kind==1:
            assert a==relative and b>0xffffffff and c==0;inverse[:]=[b]
            ctypes.memmove(b,struct.pack('<9H',*range(1,10)),18);ctypes.memmove(b+20,struct.pack('<3I',0x80000000,0xffffffff,0x12345678),12)
        else:
            assert kind==2 and a==inverse[0]and b==frame and c==output
            assert struct.unpack('<9H',ctypes.string_at(a,18))==tuple(range(1,10))
            # The callback never observes the indeterminate local padding.
            ctypes.memmove(c,struct.pack('<9HH3I',*range(11,20),0xbeef,0x11223344,0x80000000,0xffffffff),32)
        return 0xfedcba98 if kind==1 else 0x87654321
    hook_api(lib)(ctypes.cast(callback,ctypes.c_void_p));ctypes.memset(base,0x5a,size)
    # Configuring the older SDK model does not steal default provider ownership.
    api(lib,'sf_test_sdk_get_position_configure',[ctypes.c_uint32]*7,None)(frame,relative,output,0x12345678,0,0,0)
    assert invoke(lib,implementation,frame,relative,output)==0
    expected=bytearray(struct.pack('<9HH3I',*range(11,20),0xbeef,0x11223344,0x80000000,0xffffffff))
    for offset in[2,6,10,14]:struct.pack_into('<H',expected,offset,(-struct.unpack_from('<H',expected,offset)[0])&65535)
    assert ctypes.string_at(output,32)==expected and len(events)==2 and ui_events==[]
    assert api(lib,'sf_test_frame_matrix_calls',[],ctypes.c_uint32)()==2 and api(lib,'sf_test_frame_matrix_errors',[],ctypes.c_uint32)()==0
    hook_api(lib)(None);api(lib,'sf_test_interface_set_hook',[ctypes.c_void_p],None)(None)

@pytest.mark.parametrize('prototype',[False,True])
def test_sdk_legacy_model_is_explicit(sandbox,prototype):
    lib=library('sdk',prototype);base,size=sandbox;relative,position=base+0x100,base+0x200;values=[0x10101010+i for i in range(8)];ctypes.memmove(relative,struct.pack('<8I',*values),32);ctypes.memset(position,0,12)
    hook_api(lib)(None);api(lib,'sf_test_sdk_get_position_configure',[ctypes.c_uint32]*7,None)(0,relative,position,0x12345678,0,0xdeadbeef,0)
    get=api(lib,'EGSFrameGetPosition',[ctypes.c_void_p]*3,ctypes.c_int32);assert get(None,relative,position)==0
    expected=[values[5+i]^0x12345678^(0x11110000+i)for i in range(3)];expected[1]=(-expected[1])&0xffffffff
    assert struct.unpack('<3I',ctypes.string_at(position,12))==tuple(expected)
    assert api(lib,'sf_test_sdk_get_position_count',[],ctypes.c_uint32)()==1 and api(lib,'sf_test_frame_matrix_calls',[],ctypes.c_uint32)()==0

@pytest.mark.parametrize('prototype',[False,True])
def test_old_transform_matrix_contract_is_explicit(sandbox,prototype):
    lib=library('caller',prototype);base,_=sandbox;output=base+0x300;seed=0x12345678
    api(lib,'sf_test_setters_configure',[ctypes.c_uint32]*6,None)(base+0x100,base+0x200,0,seed,0,0xfedcba98)
    assert invoke(lib,'xport_dispatch',base+0x400,0,output)==0xfedcba98
    assert struct.unpack('<8I',ctypes.string_at(output,32))==tuple(0x11000000^(base+0x400)^seed^(0x01010101*i)for i in range(8))
    assert api(lib,'sf_test_setters_event_count',[],ctypes.c_uint32)()==1 and api(lib,'sf_test_frame_matrix_calls',[],ctypes.c_uint32)()==0

@pytest.mark.parametrize('stage',['getter','invert','compose','guest_comp','after_sdk_config'])
def test_missing_default_provider_is_nonreturning(stage):
    target=build('default')
    script=r'''import ctypes,os,sys
if os.name=='nt':ctypes.windll.kernel32.SetErrorMode(0x8003)
else:
 import resource;resource.setrlimit(resource.RLIMIT_CORE,(0,0))
lib=ctypes.CDLL(sys.argv[1]);stage=sys.argv[2];buf=ctypes.create_string_buffer(160);p=ctypes.addressof(buf)
lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32;token=lib.sf_draft_guest_address(p)
if stage=='after_sdk_config':
 lib.sf_test_sdk_get_position_configure.argtypes=[ctypes.c_uint32]*7;lib.sf_test_sdk_get_position_configure(0,token,token,0,0,0,0)
print('provider-not-registered',flush=True)
if stage in ['getter','after_sdk_config']:
 lib.EGSFrameGetMatrix.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p];lib.EGSFrameGetMatrix(0,token,p+64)
elif stage=='invert':
 lib.EGSMath_MatrixInvert.argtypes=[ctypes.c_void_p]*2;lib.EGSMath_MatrixInvert(p,p+64)
elif stage=='compose':
 lib.CompMatrixLV.argtypes=[ctypes.c_void_p]*3;lib.CompMatrixLV(p,p+32,p+64)
else:
 lib.sf_CompMatrixLV.argtypes=[ctypes.c_uint32]*3;lib.sf_CompMatrixLV(token,token+32,token+64)
print('unexpected-return',flush=True)
'''
    result=subprocess.run([sys.executable,'-c',script,str(target),stage],cwd=OUT,text=True,capture_output=True,**({'creationflags':0x08000000}if os.name=='nt'else{}))
    assert 'provider-not-registered'in result.stdout and'unexpected-return'not in result.stdout
    assert result.returncode==(0xc0000409 if os.name=='nt'else-4)
