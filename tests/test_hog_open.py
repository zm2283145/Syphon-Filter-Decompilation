"""Original/native/guest/dispatch with explicit adversarial SDK contracts."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from hog_open_model import Memory,Contract,InvalidState,SLOTS,CALLEES,norm,reference,state
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,*([ctypes.c_uint32]*5))
def image(v):
 path=ROOT/'analysis'/v/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);assert im['sha256']==HASHES[v];return im
def code(im,name,proto):
 a=SLOTS[name][1 if proto else 0];return a,im['data'][a-im['load']:a-im['load']+SLOTS[name][2]]
def run_original(im,name,proto,m,p,args):
 c=Contract(m,p,proto);hooks={}
 arities={1:1,2:1,3:2,4:4,5:1,6:2,7:4}
 for kind,pair in CALLEES.items():
    if kind==3 and p.get('real_size'):continue
    def handler(arguments,memory,memory_base,kind=kind):return c.call(kind,*arguments[:arities[kind]])
    hooks[pair[1 if proto else 0]]=handler
 start,body=code(im,name,proto);callees=dict([code(im,'EGSHogOpen_Common',proto)])if name!='EGSHogOpen_Common'else{}
 if p.get('real_size'):
    a=CALLEES[3][1 if proto else 0];callees[a]=im['data'][a-im['load']:a-im['load']+80]
 registers=[];trace=[]
 data_regions={a:b for a,b in m.regions.items()if a!=m.base}
 if 0x80020000 in m.regions:data_regions[0x20000]=m.regions[0x80020000]
 result,after=execute(body,start,args,m.regions[m.base],m.base,max_steps=512,code_regions=callees,hooks=hooks,stack_pointer=m.base+m.length-0x80,global_pointer=im['gp'],data_regions=data_regions,registers_out=registers,call_trace=trace)
 assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==m.base+m.length-0x80 and registers[30]==0
 return result,c
def configure(lib,c):
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_void_p
 lib.sf_test_hog_open_hook.argtypes=[HOOK];lib.sf_test_hog_open_hook.restype=None
 lib.sf_test_hog_open_errors.argtypes=[];lib.sf_test_hog_open_errors.restype=ctypes.c_uint32
 def invoke(kind,a,b,d,e):
    try:return c.call(kind,a,b,d,e)
    except BaseException as error:c.errors.append(repr(error));return 4
 hook=HOOK(invoke);lib.sf_test_hog_open_hook(hook);return hook
def run_c(lib,name,implementation,args,p,m,case,native_addresses=False):
 if implementation=='dispatch':
    fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result_word=[m.base+0x900,p['output'],p['args'],p['h2']][case%4]
    assert fn(SLOTS[name][0],len(args),ctypes.cast(m.pointer(p['args']),ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(m.pointer(result_word),ctypes.POINTER(ctypes.c_uint32)))==1
    return ctypes.c_uint32.from_address(m.pointer(result_word)).value,result_word
 fn=getattr(lib,name if implementation=='native'else'sf_'+name);fn.restype=ctypes.c_uint32
 if implementation=='native':
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32]if name=='EGSHogOpen_Common'else[ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32]if name=='EGSHogOpenWithBuffer'else[ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p]
    if native_addresses:
        args=args.copy()
        for index in([2]if name=='EGSHogOpen_Common'else[0,2]):
            if 0xf0000000<=args[index]<0xf0400000:args[index]=m.pointer(args[index])
 else:fn.argtypes=[ctypes.c_uint32]*len(args)
 return fn(*args),None
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_open_original(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_open_contract_native'if proto else'hog_open_contract_native');rng=random.Random('Hog opening '+name)
 completed=attempts=0;paths=set();kinds=set();physical_outputs=0
 while completed<1024:
    case=attempts;attempts+=1;assert attempts<12000
    start,p,args=state(base,length,proto,case,rng,name);expected_state=start.clone()
    try:expected,oracle=reference(name,expected_state,p,proto,args)
    except InvalidState:continue
    original=start.clone();result,original_contract=run_original(im,name,proto,original,p,args)
    detail=(version,name,implementation,case,args,original_contract.events)
    assert result==expected and original.snapshot()==expected_state.snapshot()and original_contract.events==oracle.events,detail
    start.install();physical=Memory(start.regions,base,length,True,lambda word:lib.sf_draft_guest_ptr(word));native_contract=Contract(physical,p,proto);hook=configure(lib,native_contract)
    actual,resultptr=run_c(lib,name,implementation,args,p,physical,case)
    assert not native_contract.errors and lib.sf_test_hog_open_errors()==0,(detail,native_contract.errors)
    assert actual==result and native_contract.events==oracle.events,(detail,native_contract.events,hex(actual),hex(result))
    if resultptr is not None:expected_state.write(resultptr,result)
    assert physical.snapshot()==expected_state.snapshot(),detail
    for h in[p['h1'],p['h2'],p['h3']]:
        if p['output']!=h+4 and resultptr!=h+4:assert physical.read(h+4)==0xa55ac33c,detail
    paths.add(expected);kinds.update(e[0]for e in oracle.events);physical_outputs+=p['output']==0;completed+=1
 assert physical_outputs and 1 in paths if name!='EGSHogOpen_Common'else physical_outputs
 assert 0 in paths and 3 in paths and any(x>0x7fffffff for x in paths)
 assert {'malloc','free','size','read','close'}<=kinds
 if name!='EGSHogOpen_Common':assert 'open'in kinds
 if name!='EGSHogOpen':assert 'assert'in kinds
@pytest.mark.parametrize('fixture',['hog_open_contract_native','prototype_hog_open_contract_native'])
def test_open_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 arg=(ctypes.c_uint32*5)(0,0,0,0,0);result=ctypes.c_uint32(0xdeadbeef)
 for name,(target,prototype,size)in SLOTS.items():
    need=3 if name=='EGSHogOpen'else 5
    for count,pointer in[(need-1,arg),(need,None)]:assert fn(target,count,pointer,ctypes.byref(result))==-need and result.value==0xdeadbeef
 assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0 and result.value==0xdeadbeef
