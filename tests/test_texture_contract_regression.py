"""Original full creation chains versus typed native/guest/dispatch contracts."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(q for q in OUT.parents if(q/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from creation_model import Memory,Contracts,model,state,addresses,norm
VERSIONS=['retail-1.0','retail-1.1','prototype-1998-11-11']
SLOTS={'SpriteInitTextureRam':(0x80039718,0x80039dec,96),'SpriteCreateFootFx':(0x80039fdc,0x8003a6b4,80),'EGSTextureCreate':(0x800ddd24,0x800d7944,100)}
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,*[ctypes.c_uint32]*4)
def original(v):
 p=ROOT/'analysis'/v/'extracted/SCUS_942.40'
 if not p.exists():pytest.skip('Local original not supplied')
 im=exe_info(p);assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if v.startswith('prototype')else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e');return im
def raw(im,a,n):return im['data'][a-im['load']:a-im['load']+n]
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_creation_original(request,sandbox,psx_globals,version,name,implementation):
 im=original(version);proto=version.startswith('prototype');base,length=sandbox;stack=base+length-0x40
 lib=request.getfixturevalue('prototype_texture_hog_contract_native'if proto else'texture_hog_contract_native');names,footfx=addresses(proto)
 lib.sf_test_sprite_followup_global.argtypes=[ctypes.c_uint32];lib.sf_test_sprite_followup_global.restype=ctypes.c_size_t;hostfootfx=lib.sf_test_sprite_followup_global(2)
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_size_t
 lib.sf_test_creation_hook.argtypes=[HOOK]
 fn=getattr(lib,name if implementation=='native'else'sf_'+name);fn.restype=ctypes.c_uint32
 fn.argtypes=([ctypes.c_void_p]if name=='EGSTextureCreate'else[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p]if name=='SpriteInitTextureRam'else[ctypes.c_uint32])if implementation=='native'else[ctypes.c_uint32]*(3 if name=='SpriteInitTextureRam'else 1)
 dispatcher=lib.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
 entry=SLOTS[name][1 if proto else 0];hog=0x800d99f0 if proto else 0x800dfd64;tim=0x800e3a04 if proto else 0x800e9db4
 rng=random.Random('creation '+name+str(proto));completed=attempts=timcalls=hogcalls=physical=0;results=set();outputs=set()
 while completed<256:
    case=attempts;attempts+=1;assert attempts<20000
    initial,args,argptr,resultptr=state(base,length,proto,name,case,rng)
    expected=initial.clone();contracts=Contracts(expected,proto,case)
    try:result,expected_log=model(name,expected,proto,args,contracts)
    except ValueError:continue
    original_state=initial.clone();observed=Contracts(original_state,proto,case)
    hooks={hog:lambda a,m,b:observed.hog(*a[:3]),tim:lambda a,m,b:observed.tim(*a[:2])}
    regions={}
    if name!='EGSTextureCreate':
        a=SLOTS['EGSTextureCreate'][1 if proto else 0];regions[a]=raw(im,a,100)
    if name=='SpriteCreateFootFx':
        a=SLOTS['SpriteInitTextureRam'][1 if proto else 0];regions[a]=raw(im,a,96)
    log=[];regs=[];calls=[]
    v0,after=execute(raw(im,entry,SLOTS[name][2]),entry,args,original_state.arena,base,max_steps=1024,code_regions=regions,hooks=hooks,global_pointer=im['gp'],stack_pointer=stack,data_regions={0:original_state.ram,0x80000000:original_state.ram},access_log=log,registers_out=regs,call_trace=calls)
    detail=(version,name,implementation,case,[hex(a)for a in args])
    assert v0==result and original_state.ram==expected.ram and after[:-0x100]==expected.arena[:-0x100],detail
    assert observed.events==contracts.events,detail
    assert[e for e in log if not base+length-0x100<=e[1]<base+length]==expected_log,(detail,log,expected_log)
    assert regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==stack and regs[30]==0,detail
    ctypes.memmove(0x80000000,bytes(initial.ram),0x200000);ctypes.memmove(base,bytes(initial.arena),length)
    if implementation=='native':ctypes.memmove(hostfootfx,bytes(initial.ram[footfx-0x80000000:footfx-0x80000000+88]),88)
    actual=Memory(initial.ram,initial.arena,base,footfx,hostfootfx if implementation=='native'else 1)
    # Non-native physical mode needs no footfx proxy, but Memory uses truthiness.
    if implementation!='native':actual.footfx=0xffffffff
    host_contract=Contracts(actual,proto,case);errors=[]
    def pointer(word):
        if implementation!='native':return word
        if not 0xf0000000<=word<0xf0400000:return word
        host=lib.sf_draft_guest_ptr(word)
        if hostfootfx<=host<hostfootfx+88:return footfx+host-hostfootfx
        if host<=0xffffffff:return host
        raise ValueError('unrecognized host window')
    def response(kind,a,b,c):
        try:return host_contract.hog(a,b,pointer(c))if kind==0 else host_contract.tim(pointer(a),pointer(b))
        except Exception as e:errors.append(repr(e));return 0xffffffff
    hook=HOOK(response);lib.sf_test_creation_hook(hook)
    if implementation=='dispatch':
        out=ctypes.cast(norm(resultptr),ctypes.POINTER(ctypes.c_uint32));argarray=ctypes.cast(argptr,ctypes.POINTER(ctypes.c_uint32))
        assert dispatcher(SLOTS[name][0],len(args),argarray,out)==1,detail
        assert out[0]==result,detail;expected.write(resultptr,result)
    else:assert fn(*args)==result,detail
    assert not errors,(detail,errors)
    assert lib.sf_test_creation_errors()==0 and host_contract.events==contracts.events,(detail,host_contract.events,contracts.events)
    actual_ram=bytearray(ctypes.string_at(0x80000000,0x200000))
    if implementation=='native':actual_ram[footfx-0x80000000:footfx-0x80000000+88]=ctypes.string_at(hostfootfx,88)
    assert actual_ram==expected.ram and ctypes.string_at(base,length-0x100)==bytes(expected.arena[:-0x100]),detail
    completed+=1;results.add(result);timcalls+=sum(e[0]=='tim'for e in contracts.events);hogcalls+=sum(e[0]=='hog'for e in contracts.events);physical+=any(a<0x200000 for op,a,width in expected_log)
    if name!='SpriteCreateFootFx':outputs.add(args[-1])
 assert timcalls>0 and len(results)>1
 if name!='EGSTextureCreate':assert hogcalls>=256
 if name!='SpriteCreateFootFx':assert physical>0 and len(outputs)>=10
@pytest.mark.parametrize('fixture',['texture_hog_contract_native','prototype_texture_hog_contract_native'])
def test_SpriteInitTextureRam_SpriteCreateFootFx_EGSTextureCreate_dispatch_arity(request,fixture):
 lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
 args=(ctypes.c_uint32*3)(0,0,0);result=ctypes.c_uint32(0xdeadbeef)
 for target,minimum in[(0x80039718,3),(0x80039fdc,1),(0x800ddd24,1)]:
    for argc,pointer in[(minimum-1,args),(minimum,None)]:
        assert fn(target,argc,pointer,ctypes.byref(result))==-minimum and result.value==0xdeadbeef

@pytest.fixture(autouse=True)
def canonical_hog_is_not_a_texture_contract(request):
 params=getattr(getattr(request.node,'callspec',None),'params',{})
 proto=str(params.get('version','')).startswith('prototype')or str(params.get('fixture','')).startswith('prototype')
 library=request.getfixturevalue('prototype_texture_hog_contract_native'if proto else'texture_hog_contract_native')
 response_type=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_uint32);seen=[]
 def unexpected(left,right):seen.append((left,right));return 1
 callback=response_type(unexpected);library.sf_test_hog_hook.argtypes=[response_type];library.sf_test_hog_hook(callback)
 yield
 assert seen==[], 'Texture-only contract profile unexpectedly executed canonical Hog comparison'
