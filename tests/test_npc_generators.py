"""Original/native/guest/dispatch family comparisons, flag/control aliases."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from npc_model import Memory,model,state,slots,norm
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
SLOTS={'NPCInitTerrainGenerator':(0x8005fc80,0x800609f4,72),'NPCDisableGenerator':(0x8005fcd0,0x80060a44,52),'NPCEnableGenerator':(0x8005fd04,0x80060a78,72)}
def image(v):
 path=ROOT/'analysis'/v/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);assert im['sha256']==HASHES[v];return im
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_npc_original(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;table,initialized,enabled=slots(proto)
 library=request.getfixturevalue('prototype_native'if proto else'native');fn=getattr(library,name if implementation=='native'else'sf_'+name);fn.argtypes=[ctypes.c_uint32];fn.restype=ctypes.c_uint32
 dispatch=library.sf_recovered_callbacks;dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
 entry=SLOTS[name][1 if proto else 0];size=SLOTS[name][2];code=im['data'][entry-im['load']:entry-im['load']+size]
 rng=random.Random('npc '+name);completed=attempts=physical=counter_alias=pointer_alias=wraps=return_alias_differences=0;paths=set()
 while completed<1024:
    case=attempts;attempts+=1;assert attempts<15000
    start,index,args,resultptr=state(base,length,proto,case,rng,implementation=='dispatch');reference=start.clone()
    try:expected,expected_log,knowledge=model(name,reference,proto,index)
    except ValueError:continue
    original=start.clone();log=[];registers=[]
    result,after=execute(code,entry,[index],original.regions[base],base,max_steps=128,stack_pointer=base+length-0x40,global_pointer=im['gp'],data_regions={a:b for a,b in original.regions.items()if a!=base},access_log=log,registers_out=registers)
    detail=(version,name,implementation,case,hex(index),hex(knowledge['record']))
    assert result==expected and log==expected_log and original.regions==reference.regions,detail
    assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==base+length-0x40 and registers[30]==0,detail
    for a,data in start.regions.items():
        if a:ctypes.memmove(a,bytes(data),len(data))
    if implementation=='dispatch':
        parameters=ctypes.cast(args,ctypes.POINTER(ctypes.c_uint32));out=ctypes.cast(norm(resultptr),ctypes.POINTER(ctypes.c_uint32));assert dispatch(SLOTS[name][0],1,parameters,out)==1 and out[0]==result,detail;reference.write(resultptr,result)
    else:assert fn(index)==result,detail
    for a,data in reference.regions.items():
        if a:assert ctypes.string_at(a,len(data))==bytes(data),(detail,hex(a))
    actual_record=norm(knowledge['record']);physical+=any(a<0x200000 for op,a,width in expected_log)
    counter_alias+=actual_record in[initialized,enabled,enabled+2]
    pointer_alias+=actual_record in[table,table+2]
    wraps+=knowledge.get('count')in[0xffff,0x7fffffff,0xffffffff]
    return_alias_differences+=actual_record in[initialized,enabled,enabled+2]and reference.read(knowledge['record'],2)!=(result&0xffff)
    paths.add(knowledge['path']);completed+=1
 assert physical>0 and counter_alias>0 and pointer_alias>0 and wraps>0 and return_alias_differences>0
 assert paths==({'initialize_low_zero','initialize_low_nonzero'}if name=='NPCInitTerrainGenerator'else{'disable_positive','disable_zero','disable_negative'}if name=='NPCDisableGenerator'else{'enable_already','enable_empty','enable_active'})
@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_npc_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 args=(ctypes.c_uint32*1)(0);result=ctypes.c_uint32(0xdeadbeef)
 for name,(target,proto,size)in SLOTS.items():
    for argc,pointer in[(0,args),(1,None)]:assert fn(target,argc,pointer,ctypes.byref(result))==-1 and result.value==0xdeadbeef
