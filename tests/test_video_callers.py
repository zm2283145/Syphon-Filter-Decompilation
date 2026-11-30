"""Whole original setter/getter chains, native/guest/dispatch and aliases."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from video_model import Memory,SLOTS,address,signed16,model,state
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
def image(v):
 path=ROOT/'analysis'/v/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);assert im['sha256']==HASHES[v];return im
def code(im,name,proto):
 a=SLOTS[name][1 if proto else 0];return a,im['data'][a-im['load']:a-im['load']+SLOTS[name][2]]
def original(im,name,proto,initial,value,base,length):
 start,body=code(im,name,proto);callee='SetVideoMode'if name=='EGSDeviceSetVideoType'else'GetVideoMode'if name=='EGSDeviceGetVideoType'else None
 log=[];trace=[];registers=[];stack=base+length-0x40;m=initial.clone()
 result,after=execute(body,start,[value]if name in['SetVideoMode','EGSDeviceSetVideoType']else[],m.regions[base],base,max_steps=128,code_regions=dict([code(im,callee,proto)])if callee else{},stack_pointer=stack,global_pointer=im['gp'],data_regions={a:b for a,b in m.regions.items()if a!=base},access_log=log,call_trace=trace,registers_out=registers)
 reference=initial.clone();expected,expected_log=model(name,reference,proto,value)
 original_reference=reference.clone()
 if callee:
    original_reference.write(stack-8,0x7fff0000);expected_log=[('write',stack-8,4)]+expected_log+[('read',stack-8,4)]
    assert len(trace)==1 and trace[0][0]==SLOTS[callee][1 if proto else 0]
    if name=='EGSDeviceSetVideoType':assert trace[0][1][0]==signed16(value)
 else:assert trace==[]
 assert result==expected and log==expected_log and m.regions==original_reference.regions
 assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==stack and registers[30]==0
 return result,reference
def call(lib,name,implementation,value,args,out):
 if implementation=='dispatch':
    fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    parameter=ctypes.cast(args,ctypes.POINTER(ctypes.c_uint32))if name in['SetVideoMode','EGSDeviceSetVideoType']else None
    result=ctypes.cast(out,ctypes.POINTER(ctypes.c_uint32));assert fn(SLOTS[name][0],1 if parameter else 0,parameter,result)==1
    return result[0]
 fn=getattr(lib,name if implementation=='native'else'sf_'+name);fn.argtypes=[ctypes.c_uint32]if name in['SetVideoMode','EGSDeviceSetVideoType']else[];fn.restype=ctypes.c_uint32
 return fn(*([value]if fn.argtypes else[]))
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_video_original(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;a=address(proto);lib=request.getfixturevalue('prototype_native'if proto else'native');rng=random.Random('video '+name)
 arg_alias=out_alias=changed_input=negative_result=high_old=0
 for case in range(1024):
    initial,value,args,out=state(base,length,proto,case,rng);old=initial.read(a);expected,reference=original(im,name,proto,initial,value,base,length);initial.install()
    actual=call(lib,name,implementation,value,args,out);assert actual==expected,(version,name,implementation,case,hex(value),hex(old))
    if implementation=='dispatch':reference.write(out,expected)
    reference.assert_host();arg_alias+=args==a;out_alias+=out==a;changed_input+=signed16(value)!=value;negative_result+=bool(expected&0x80000000);high_old+=old>0xffff
 assert arg_alias and out_alias and changed_input and negative_result and high_old
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_video_composed_chain(request,sandbox,psx_globals,version,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;a=address(proto);lib=request.getfixturevalue('prototype_native'if proto else'native');rng=random.Random('composed video')
 sequence=['SetVideoMode','GetVideoMode','EGSDeviceGetVideoType','EGSDeviceSetVideoType','GetVideoMode','EGSDeviceGetVideoType']
 for case in range(128):
    current,value,args,out=state(base,length,proto,case,rng)
    for index,name in enumerate(sequence):
        if name in['SetVideoMode','EGSDeviceSetVideoType']:value=current.read(args)
        expected,reference=original(im,name,proto,current,value,base,length);current.install()
        assert call(lib,name,implementation,value,args,out)==expected,(version,implementation,case,index)
        if implementation=='dispatch':reference.write(out,expected)
        reference.assert_host();current=reference
@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_video_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 arg=(ctypes.c_uint32*1)(0);result=ctypes.c_uint32(0xdeadbeef)
 for name in['SetVideoMode','EGSDeviceSetVideoType']:
    for count,pointer in[(0,arg),(1,None)]:assert fn(SLOTS[name][0],count,pointer,ctypes.byref(result))==-1 and result.value==0xdeadbeef
 assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0 and result.value==0xdeadbeef
