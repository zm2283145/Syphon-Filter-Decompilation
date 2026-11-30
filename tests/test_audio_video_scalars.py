"""Independent original/C comparisons; MIDI's void API has no numeric claim."""
from pathlib import Path
import ctypes,random,struct,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from audio_video_scalar_model import SLOTS,addresses,model,state
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
def image(v):
 path=ROOT/'analysis'/v/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);assert im['sha256']==HASHES[v];return im
def seed_tail_jump(seed,target):
 # Authored synthetic register fixture: LUI/ORI seed v0 then J target/NOP.
 # This is not copied game code and is never part of compiled matching C.
 return struct.pack('<4I',0x3c020000|(seed>>16),0x34420000|(seed&0xffff),0x08000000|((target&0x0fffffff)>>2),0)
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_scalars_original(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;midi,video=addresses(proto)
 lib=request.getfixturevalue('prototype_native'if proto else'native');fn=getattr(lib,name if implementation=='native'else'sf_'+name)
 fn.argtypes=[]if name=='GetVideoMode'else[ctypes.c_uint32,ctypes.c_uint32];fn.restype=ctypes.c_uint32 if name=='GetVideoMode'else None
 dispatch=lib.sf_recovered_callbacks;dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
 entry=SLOTS[name][1 if proto else 0];size=SLOTS[name][2];body=im['data'][entry-im['load']:entry-im['load']+size]
 rng=random.Random('reviewed automation '+name);arg_alias=out_alias=high_input=high_result=zero_result=0
 for case in range(1024):
    initial,args,argptr,out=state(base,length,proto,case,rng);reference=initial.clone();expected,expected_log=model(name,reference,proto,args)
    original=initial.clone();log=[];trace=[];registers=[];stack=base+length-0x40;seed=[0,1,0xffffffff,0x80000000,rng.getrandbits(32)][case%5]
    result,after=execute(seed_tail_jump(seed,entry),0x80700000,[]if name=='GetVideoMode'else args,original.regions[base],base,max_steps=32,code_regions={entry:body},stack_pointer=stack,global_pointer=im['gp'],data_regions={a:b for a,b in original.regions.items()if a!=base},access_log=log,call_trace=trace,registers_out=registers)
    detail=(version,name,implementation,case,[hex(a)for a in args],hex(out))
    assert result==(expected if name=='GetVideoMode'else seed),detail
    assert log==expected_log and original.regions==reference.regions and trace==[],detail
    assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==stack and registers[30]==0,detail
    initial.install()
    if implementation=='dispatch':
        ptr=None if name=='GetVideoMode'and case%2 else ctypes.cast(argptr,ctypes.POINTER(ctypes.c_uint32));outptr=ctypes.cast(out,ctypes.POINTER(ctypes.c_uint32));expected_dispatch=expected if name=='GetVideoMode'else 0
        assert dispatch(SLOTS[name][0],0 if name=='GetVideoMode'else 2,ptr,outptr)==1 and outptr[0]==expected_dispatch,detail
        reference.write(out,expected_dispatch)
    else:
        returned=fn(*([]if name=='GetVideoMode'else args))
        assert returned==(expected if name=='GetVideoMode'else None),detail
    reference.assert_host()
    arg_alias+=argptr in[midi-4,midi,video-4,video];out_alias+=out in[midi,video];high_input+=any(a>0xffff for a in args);high_result+=bool(result&0x80000000);zero_result+=result==0
 assert arg_alias and out_alias and high_input and high_result and zero_result
@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_scalars_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 args=(ctypes.c_uint32*2)(1,2);result=ctypes.c_uint32(0xdeadbeef)
 for count,pointer in[(0,args),(1,args),(2,None)]:assert fn(0x800c5d58,count,pointer,ctypes.byref(result))==-2 and result.value==0xdeadbeef
 assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0 and result.value==0xdeadbeef
