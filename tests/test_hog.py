"""Full original lookup/index code with authored strings and BIOS contracts."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=OUT.parent
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from hog_model import Memory,Contract,model,state,norm,u,s
SLOTS={'EGSHogGetBlock':(0x800dfcf4,0x800d9980,112),'EGSHogGetBlockByName':(0x800dfd64,0x800d99f0,332)}
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_uint32)
@pytest.mark.parametrize('version',['retail-1.0','retail-1.1','prototype-1998-11-11'])
@pytest.mark.parametrize('name,profile',[('EGSHogGetBlock','none'),('EGSHogGetBlockByName','standard'),('EGSHogGetBlockByName','mutation')])
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_hog_original(request,sandbox,psx_globals,version,name,profile,implementation):
 p=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not p.exists():pytest.skip('Local original not supplied')
 im=exe_info(p);proto=version.startswith('prototype');assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if proto else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e')
 lib=request.getfixturevalue('prototype_native'if proto else'native');base,length=sandbox;stack=base+length-0x40
 fn=getattr(lib,name if implementation=='native'else'sf_'+name);fn.restype=ctypes.c_uint32
 fn.argtypes=[ctypes.c_void_p,ctypes.c_int32 if name=='EGSHogGetBlock'else ctypes.c_void_p,ctypes.c_void_p]if implementation=='native'else[ctypes.c_uint32]*3
 lib.sf_test_hog_hook.argtypes=[HOOK];dispatcher=lib.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
 target=SLOTS[name][1 if proto else 0];size=SLOTS[name][2];compare=0x800e64d4 if proto else 0x800ec884;code=im['data'][target-im['load']:target-im['load']+size]
 rng=random.Random('hog '+name+profile);completed=attempts=compares=physical=0;results=set();aliases=0
 while completed<256:
    case=attempts;attempts+=1;assert attempts<15000
    initial,args,argptr,resultptr=state(base,length,name,case,rng);reference=initial.clone();contract=Contract(reference,args[0],args[2],case,profile)
    try:expected,expected_log=model(name,reference,args,contract)
    except ValueError:continue
    original=initial.clone();original_contract=Contract(original,args[0],args[2],case,profile);log=[];regs=[]
    result,after=execute(code,target,args,original.arena,base,max_steps=8192,hooks={compare:lambda a,m,b:original_contract.compare(*a[:2])},stack_pointer=stack,global_pointer=im['gp'],data_regions={0:original.ram,0x80000000:original.ram},access_log=log,registers_out=regs)
    detail=(version,name,profile,implementation,case,[hex(a)for a in args])
    assert result==expected and original.ram==reference.ram and after[:-0x100]==reference.arena[:-0x100],detail
    assert original_contract.events==contract.events,detail
    assert[e for e in log if not base+length-0x100<=e[1]<base+length]==expected_log,(detail,log,expected_log)
    assert regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==stack and regs[30]==0,detail
    ctypes.memmove(0x80000000,bytes(initial.ram),0x200000);ctypes.memmove(base,bytes(initial.arena),length)
    actual=Memory(initial.ram,initial.arena,base,True);host_contract=Contract(actual,args[0],args[2],case,profile);errors=[]
    def response(left,right):
        try:return host_contract.compare(left,right)
        except Exception as e:errors.append(repr(e));return 1
    callback=HOOK(response);lib.sf_test_hog_hook(callback)
    if implementation=='dispatch':
        out=ctypes.cast(norm(resultptr),ctypes.POINTER(ctypes.c_uint32));argarray=ctypes.cast(argptr,ctypes.POINTER(ctypes.c_uint32))
        assert dispatcher(SLOTS[name][0],3,argarray,out)==1 and out[0]==result,detail;reference.write(resultptr,result)
    else:assert fn(*args)==result,detail
    assert not errors and lib.sf_test_hog_errors()==0,(detail,errors)
    assert host_contract.events==contract.events,detail
    assert ctypes.string_at(0x80000000,0x200000)==bytes(reference.ram)and ctypes.string_at(base,length-0x100)==bytes(reference.arena[:-0x100]),detail
    completed+=1;results.add(result);compares+=len(contract.events);physical+=any(a<0x200000 for op,a,width in expected_log);aliases+=args[2]in[args[0],0x80021004,0x80021008,0x8002100c,0x80021010,0x80021040]
 assert physical>0 and aliases>0 and {1}<=results
 if name=='EGSHogGetBlock':assert {0,14}<=results and compares==0
 else:assert {0,5}<=results and compares>0
@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_hog_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 args=(ctypes.c_uint32*3)(0,0,0);result=ctypes.c_uint32(0xdeadbeef)
 for target in[0x800dfcf4,0x800dfd64]:
    for argc,pointer in[(0,args),(2,args),(3,None)]:assert fn(target,argc,pointer,ctypes.byref(result))==-3 and result.value==0xdeadbeef
