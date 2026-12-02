"""Whole original movie-enable leaf versus native, guest and dispatcher C."""
import ctypes
import hashlib
import json
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT=Path(__file__).resolve().parents[1]
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute

U32=ctypes.c_uint32
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
SLOT=next(r for r in json.loads((ROOT/'config/ps1_matching.json').read_text())['functions'] if r['name']=='EGSDisplayAddMovie')
REGISTRY=json.loads((ROOT/'config/bytematch.json').read_text())
REGIONS=['ntsc-j','pal-e','pal-f','pal-g','pal-i','pal-s']

def api(lib,name,args,result=U32):
    fn=getattr(lib,name);fn.argtypes=args;fn.restype=result;return fn

@pytest.mark.parametrize('version',['retail-1.0','retail-1.1','prototype-1998-11-11',*REGIONS])
@pytest.mark.parametrize('path',['native','guest','dispatch'])
def test_EGSDisplayAddMovie_original(request,sandbox,version,path):
    proto=version.startswith('prototype')
    regional=version in REGIONS
    cfg=json.loads((ROOT/'config/versions'/ (version+'.json')).read_text()) if regional else None
    image_path=ROOT/REGISTRY['input_executables'][cfg['version']] if regional else ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not image_path.is_file():pytest.skip('Local original executable not supplied')
    image=exe_info(image_path)
    assert image['sha256']==(cfg['original_executable_sha256'] if regional else MANIFEST['prototype_exe_sha256' if proto else 'retail_exe_sha256'])
    slot=next(f for f in cfg['functions']if f['name']=='EGSDisplayAddMovie') if regional else SLOT
    entry=int(slot['prototype' if proto else 'address'],16)
    code=image['data'][entry-image['load']:entry-image['load']+44]
    assert hashlib.sha256(code).hexdigest()==slot['prototype_target_sha256' if proto else 'target_sha256']
    lib=request.getfixturevalue('prototype_native' if proto else 'native')
    base,length=sandbox;display=base+0x100
    fn=api(lib,('sf_' if path=='guest' else '')+'EGSDisplayAddMovie',[U32]) if path!='dispatch' else None
    dispatch=api(lib,'sf_recovered_callbacks',[U32,U32,ctypes.POINTER(U32),ctypes.POINTER(U32)],ctypes.c_int32)
    rng=random.Random('display movie flags')
    flags_list=[0,1,2,3,0x7fff,0x8000,0x8001,0x8002,0xfffd,0xffff]+[rng.randrange(65536) for _ in range(2048)]
    for flags in flags_list:
        initial=bytearray(rng.randbytes(length))
        struct.pack_into('<H',initial,0x106,flags)
        before=bytes(initial)
        accesses=[]
        result,after=execute(code,entry,[display],initial,base,stack_pointer=base+length-0x40,global_pointer=image['gp'],access_log=accesses)
        expected=bytearray(before)
        if not flags&2:struct.pack_into('<H',expected,0x106,flags|2)
        assert result==(29 if flags&2 else 0)
        assert after==expected
        assert accesses==[('read',display+6,2)]+([] if flags&2 else [('write',display+6,2)])
        ctypes.memmove(base,before,length)
        if fn:observed=fn(display)
        else:
            args=(U32*1)(display);out=U32(0xdeadbeef)
            assert dispatch(0x800c7a58,1,args,ctypes.byref(out))==1
            observed=out.value
        assert observed==result
        assert ctypes.string_at(base,length)==expected

def test_EGSDisplayAddMovie_dispatch_contract(native,sandbox):
    dispatch=api(native,'sf_recovered_callbacks',[U32,U32,ctypes.POINTER(U32),ctypes.POINTER(U32)],ctypes.c_int32)
    result=U32(0xdeadbeef)
    for argc,args in [(0,None),(1,None)]:
        assert dispatch(0x800c7a58,argc,args,ctypes.byref(result))==-1
        assert result.value==0xdeadbeef
    address=sandbox[0]+0x100;args=(U32*1)(address)
    ctypes.memmove(address,b'\xa5'*6+b'\x00\x80'+b'\xa5'*8,16)
    assert dispatch(0x800c7a58,1,args,None)==1
    assert ctypes.string_at(address,16)==b'\xa5'*6+b'\x02\x80'+b'\xa5'*8
    assert dispatch(0x800c7a58,1,args,ctypes.byref(result))==1 and result.value==29

@pytest.mark.parametrize('path',['native','guest'])
def test_EGSDisplayAddMovie_high_host_storage(native,path):
    # Exercise the existing high-host-pointer bridge, not just identity RAM.
    storage=(ctypes.c_ubyte*16)(*([0xa5]*16))
    pointer=ctypes.addressof(storage)
    assert pointer>0xffffffff
    address=api(native,'sf_draft_guest_address',[ctypes.c_void_p])(pointer)
    storage[6]=0;storage[7]=0x80
    fn=api(native,('sf_' if path=='guest' else '')+'EGSDisplayAddMovie',[U32])
    assert fn(address)==0 and bytes(storage)==b'\xa5'*6+b'\x02\x80'+b'\xa5'*8
    assert fn(address)==29
