"""Cut/behind request writers against complete original function instructions."""
import ctypes
import json
from pathlib import Path
import random
import struct
import sys
import pytest

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').exists())
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
META={'GameCameraRequestCut':(0x800201dc,0x8001fe8c,20),
      'GameCameraRequestCutToBehind':(0x800201f0,0x8001fea0,32),
      'GameCameraRequestGetBehind':(0x80020210,0x8001fec0,20)}


@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
@pytest.mark.parametrize('name',list(META))
def test_camera_cut_requests(native,prototype_native,sandbox,psx_globals,build_name,implementation,name):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    prototype=build_name.startswith('prototype');library=prototype_native if prototype else native
    image=exe_info(path)
    assert image['sha256']==MANIFEST['prototype_exe_sha256'if prototype else'retail_exe_sha256']
    retail,proto,count=META[name];entry=proto if prototype else retail
    code=image['data'][entry-image['load']:entry-image['load']+count]
    original_control=0x80113b2c if prototype else 0x80119194
    guest_control=0x80119194
    assert psx_globals[0]<=guest_control-0x10<guest_control+0xa0<=psx_globals[0]+psx_globals[1]
    library.sf_test_camera_control_address.argtypes=[];library.sf_test_camera_control_address.restype=ctypes.c_void_p
    native_control=library.sf_test_camera_control_address()
    function=getattr(library,name if implementation=='native_layout'else'sf_'+name)
    function.argtypes=[];function.restype=None
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    base,size=sandbox;rng=random.Random(name+'cut_requests')
    for case in range(512):
        data=bytearray(rng.randbytes(size));control=bytearray(rng.randbytes(0xb0))
        control[0x10+0x86]=case%256
        action=[0,1,5,0xffffffff,0x80000000,0x7fffffff,rng.getrandbits(32)][case%7]
        struct.pack_into('<I',control,0x10+0x60,action)
        expected_control=control.copy();registers=[];access=[]
        result,expected_memory=execute(code,entry,[],data.copy(),base,data_regions={original_control-0x10:expected_control},
            global_pointer=image['gp'],stack_pointer=base+size-16,registers_out=registers,access_log=access)
        assert result==(1 if name=='GameCameraRequestCut'else 5)  # Original incidental v0, not a claimed source return type.
        assert registers[16:24]==[0]*8 and registers[30]==0 and registers[29]==base+size-16 and registers[28]==image['gp']
        writes=[(address-original_control,width)for kind,address,width in access if kind=='write']
        assert writes==([(0x86,1)]if name=='GameCameraRequestCut'else[(0x86,1),(0x60,4)]if name=='GameCameraRequestCutToBehind'else[(0x60,4)])
        assert expected_memory==data
        ctypes.memmove(base,bytes(data),size)
        ctypes.memmove(native_control,bytes(control[0x10:0x98]),0x88)
        ctypes.memmove(guest_control-0x10,bytes(control),len(control))
        if implementation=='xport_dispatch':
            output=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(retail,0,None,ctypes.byref(output))==1
            assert output.value==0
        else:function()
        if implementation=='native_layout':
            assert ctypes.string_at(native_control,0x88)==expected_control[0x10:0x98]
            assert ctypes.string_at(guest_control-0x10,len(control))==control
        else:
            assert ctypes.string_at(guest_control-0x10,len(control))==expected_control
            assert ctypes.string_at(native_control,0x88)==control[0x10:0x98]
        assert ctypes.string_at(base,size)==data,(name,implementation,build_name,case)
