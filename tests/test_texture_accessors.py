"""Original/native/guest/dispatch comparisons with safe authored origin backing."""
from pathlib import Path
import ctypes,random,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from mips_leaf import execute
from texture_model import Memory,Contract,clone,model,state,u32,normalize
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85','retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}
ENTRIES={'EGSTextureGetSpriteXY':(0x800de2dc,64,0,0x800d7efc,64,0,1024),'SpriteDestroyMulti':(0x800398a0,8,0,0x80039fb8,80,24,512),'SpriteHideMulti':(0x800399ac,124,48,0x8003a0c4,84,32,512)}
@pytest.mark.parametrize('name',list(ENTRIES))
@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_texture_accessor_original(request,sandbox,psx_globals,name,build_name,implementation):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==HASHES[build_name]
    prototype=build_name.startswith('prototype');origin=0x8012c7f8 if prototype else 0x8012c7b0;region=origin-0x40
    assert psx_globals[0]==0x80000000 and sum(psx_globals)>origin+0x40
    library=request.getfixturevalue('prototype_native'if prototype else'native')
    native=implementation=='native_layout';dispatch=implementation=='xport_dispatch';xy=name=='EGSTextureGetSpriteXY';destroy=name=='SpriteDestroyMulti'
    library.sf_test_multi_origin_address.restype=ctypes.c_size_t;host_region=library.sf_test_multi_origin_address()-0x40
    function=getattr(library,name if native else 'sf_'+name)
    function.argtypes=([ctypes.c_void_p,ctypes.c_void_p]if xy else[ctypes.c_void_p]if destroy else[ctypes.c_uint32,ctypes.c_void_p])if native else[ctypes.c_uint32]*(1 if destroy else 2)
    function.restype=ctypes.c_uint32 if xy else None
    dispatcher=library.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t);library.sf_test_texture_set_hook.argtypes=[HOOK]
    retail,rsize,rframe,proto,psize,pframe,cases=ENTRIES[name];entry,size,frame=(proto,psize,pframe)if prototype else(retail,rsize,rframe)
    code=image['data'][entry-image['load']:entry-image['load']+size];base,length=sandbox;stack=base+length-0x40;rng=random.Random(name+implementation)
    completed=attempts=calls=origin_y_aliases=zero_writes=0
    while completed<cases:
        case=attempts;attempts+=1;assert attempts<20000
        initial,args,args_addr,result_addr=state(name,base,length,origin,case,prototype,rng,dispatch)
        reference=clone(initial);ref_mem=Memory(reference)
        try:
            ref_hook=Contract(ref_mem,base,origin,args[0]if destroy else args[-1],case,prototype,1 if destroy else 2)if not xy else None
            expected,expected_access=model(name,ref_mem,args,origin,prototype,ref_hook)
        except ValueError:continue
        original=clone(initial);original_mem=Memory(original)
        original_hook=Contract(original_mem,base,origin,args[0]if destroy else args[-1],case,prototype,1 if destroy else 2)if not xy else None
        hooks={}
        if destroy and prototype:hooks[0x800d8384]=lambda a,m,b:original_hook.invoke(list(a[:2]))
        if not destroy and not xy:hooks[0x800c2ac4 if prototype else 0x800c7b68]=lambda a,m,b:original_hook.invoke(list(a[:2]))
        accesses=[];registers=[]
        result,after=execute(code,entry,args,original[base],base,max_steps=4096,hooks=hooks,stack_pointer=stack,global_pointer=image['gp'],data_regions={a:d for a,d in original.items()if a!=base},access_log=accesses,registers_out=registers)
        detail=(name,build_name,implementation,case,*map(hex,args))
        if xy:assert result==expected,detail
        assert [a for a in accesses if not stack-frame<=a[1]<stack]==expected_access,detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        if not xy:assert original_hook.events==ref_hook.events,detail
        left,right=stack-base-frame,stack-base
        assert after[:left]==reference[base][:left] and after[right:]==reference[base][right:],detail
        for a in [region,0x80000000]:assert original[a]==reference[a],detail
        for a,buffer in initial.items():
            if a!=0:ctypes.memmove(a,bytes(buffer),len(buffer))
        if native:ctypes.memmove(host_region,bytes(initial[region]),0x80)
        candidate_mem=Memory(initial,True,region,host_region if native else None)
        candidate_hook=Contract(candidate_mem,base,origin,args[0]if destroy else args[-1],case,prototype,1 if destroy else 2)if not xy else None
        errors=[]
        def callback(kind,a,b):
            try:
                assert kind==(1 if destroy else 2)
                return candidate_hook.invoke([a,b])
            except BaseException as error:errors.append(error);return 0
        callback_ref=HOOK(callback);library.sf_test_texture_set_hook(callback_ref)
        if dispatch:
            arguments=ctypes.cast(normalize(args_addr),ctypes.POINTER(ctypes.c_uint32));output=ctypes.cast(normalize(result_addr),ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(retail,len(args),arguments,output)==1,detail
            assert output[0]==(result if xy else 0),detail
            original_mem.write(result_addr,result if xy else 0)
        else:
            actual=function(*args)
            if xy:assert actual==result,detail
        assert not errors,(detail,errors)
        assert library.sf_test_texture_errors()==0,detail
        if not xy:assert candidate_hook.events==original_hook.events,detail;calls+=len(original_hook.events)
        observed=candidate_mem.bytes(base)
        assert observed[:left]==after[:left] and observed[right:]==after[right:],(detail,'candidate caller')
        for a in [region,0x80000000]:assert candidate_mem.bytes(a)==original[a],(detail,hex(a),'candidate')
        origin_y_aliases+=xy and args[0]!=0 and args[1]==origin+2
        zero_writes+=any(action=='write'and address in [0,2,4]for action,address,width in expected_access)
        completed+=1
    if xy:assert origin_y_aliases>0 and zero_writes>0
    elif prototype or not destroy:assert calls>0

@pytest.mark.parametrize('fixture',['native','prototype_native'])
@pytest.mark.parametrize('target,arity',[(0x800de2dc,2),(0x800398a0,1),(0x800399ac,2)],ids=['EGSTextureGetSpriteXY','SpriteDestroyMulti','SpriteHideMulti'])
def test_texture_accessor_dispatch_arity(request,fixture,target,arity):
    library=request.getfixturevalue(fixture);dispatch=library.sf_recovered_callbacks
    dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
    args=(ctypes.c_uint32*2)(0,0);result=ctypes.c_uint32(0xdeadbeef)
    for argc,pointer in [(0,args),(arity-1,args),(arity,None)]:
        assert dispatch(target,argc,pointer,ctypes.byref(result))==-arity
        assert result.value==0xdeadbeef

@pytest.mark.parametrize('name,build_name',[('SpriteDestroyMulti','prototype-1998-11-11'),('SpriteHideMulti','prototype-1998-11-11'),('SpriteHideMulti','retail-1.0'),('SpriteHideMulti','retail-1.1')])
def test_texture_accessor_bounded_prefix_original(sandbox,name,build_name):
    """No-op callees expose cycles/longcount prefixes; native loops are not run."""
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==HASHES[build_name]
    prototype=build_name.startswith('prototype');destroy=name=='SpriteDestroyMulti';origin=0x8012c7f8 if prototype else 0x8012c7b0
    base,length=sandbox;stack=base+length-0x40;multi=base+0x100;node=0x10
    initial,args,args_addr,result_addr=state(name,base,length,origin,0,prototype,random.Random('bounded prefix'),False)
    args=[multi]if destroy else[0x12345678,multi]
    setup=Memory(initial);setup.write(multi+4,node if prototype else 1000000)
    if prototype:setup.write(node,0xfffffff0);setup.write(node+8,node)
    else:setup.write(multi+8,0xfffffff0)
    class Nop:
        def __init__(self):self.events=[]
        def invoke(self,values):self.events.append(tuple(values));return 0x87654321
    reference=clone(initial);expected=Nop()
    with pytest.raises(ValueError,match='test bound'):model(name,Memory(reference),args,origin,prototype,expected)
    original=clone(initial);observed=Nop();retail,rs,rf,proto,ps,pf,cases=ENTRIES[name];entry,size,frame=(proto,ps,pf)if prototype else(retail,rs,rf)
    target=0x800d8384 if destroy else(0x800c2ac4 if prototype else 0x800c7b68)
    hook=lambda a,m,b:observed.invoke(list(a[:2]));code=image['data'][entry-image['load']:entry-image['load']+size]
    with pytest.raises(RuntimeError,match='exceeded step limit'):
        execute(code,entry,args,original[base],base,max_steps=1024,hooks={target:hook},stack_pointer=stack,global_pointer=image['gp'],data_regions={a:d for a,d in original.items()if a!=base})
    assert len(observed.events)>len(expected.events) and observed.events[:len(expected.events)]==expected.events
    left,right=stack-base-frame,stack-base
    assert original[base][:left]==reference[base][:left] and original[base][right:]==reference[base][right:]
    for address in [origin-0x40,0x80000000]:assert original[address]==reference[address]
