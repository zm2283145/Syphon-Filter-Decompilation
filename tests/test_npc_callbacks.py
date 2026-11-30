"""Original/native/guest/dispatch, plus real original five-setter reset chain."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from npc_callback_model import Memory,NAMES,SLOTS,words,model,state
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
def image(v):
 path=ROOT/'analysis'/v/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);assert im['sha256']==HASHES[v];return im
def code(im,name,proto):
 entry=SLOTS[name][1 if proto else 0];size=SLOTS[name][2]
 return entry,im['data'][entry-im['load']:entry-im['load']+size]
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',NAMES)
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_callbacks_original(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox
 lib=request.getfixturevalue('prototype_native'if proto else'native');fn=getattr(lib,name if implementation=='native'else'sf_'+name)
 fn.argtypes=[]if name=='NPCInitData'else[ctypes.c_uint32];fn.restype=ctypes.c_uint32
 dispatch=lib.sf_recovered_callbacks;dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
 entry,body=code(im,name,proto);callees=dict(code(im,n,proto)for n in NAMES[:5])if name=='NPCInitData'else{}
 rng=random.Random('callback family '+name);aliased_arguments=aliased_results=zero_result=high_result=nonzero_result=0
 for case in range(1024):
    initial,token,args,out=state(base,length,proto,case,rng);reference=initial.clone();expected,expected_log=model(name,reference,proto,token)
    original=initial.clone();trace=[];log=[];registers=[];stack=base+length-0x40
    result,after=execute(body,entry,[]if name=='NPCInitData'else[token],original.regions[base],base,max_steps=128,code_regions=callees,stack_pointer=stack,global_pointer=im['gp'],data_regions={a:b for a,b in original.regions.items()if a!=base},access_log=log,call_trace=trace,registers_out=registers)
    original_reference=reference.clone()
    if name=='NPCInitData':
        original_reference.write(stack-8,0x7fff0000)
        expected_log=[('write',stack-8,4)]+expected_log+[('read',stack-8,4)]
        assert [(target,argv[0])for target,argv in trace]==[(SLOTS[n][1 if proto else 0],0)for n in NAMES[:5]]
    else:assert trace==[]
    detail=(version,name,implementation,case,hex(token),hex(out))
    assert result==expected and log==expected_log and original.regions==original_reference.regions,detail
    assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==stack and registers[30]==0,detail
    initial.install()
    if implementation=='dispatch':
        argptr=None if name=='NPCInitData'and case%2 else ctypes.cast(args,ctypes.POINTER(ctypes.c_uint32))
        assert dispatch(SLOTS[name][0],0 if name=='NPCInitData'else 1,argptr,ctypes.cast(out,ctypes.POINTER(ctypes.c_uint32)))==1,detail
        assert ctypes.c_uint32.from_address(out).value==result,detail
        reference.write(out,result)
    else:assert fn(*([]if name=='NPCInitData'else[token]))==result,detail
    reference.assert_host()
    aliased_arguments+=args in words(proto);aliased_results+=out in words(proto);zero_result+=result==0;nonzero_result+=result!=0;high_result+=bool(result&0x80000000)
 assert aliased_arguments and aliased_results and zero_result and nonzero_result and high_result
@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_callbacks_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 arg=(ctypes.c_uint32*1)(0);result=ctypes.c_uint32(0xdeadbeef)
 for name in NAMES[:5]:
    for count,pointer in[(0,arg),(1,None)]:assert fn(SLOTS[name][0],count,pointer,ctypes.byref(result))==-1 and result.value==0xdeadbeef
 assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0 and result.value==0xdeadbeef
