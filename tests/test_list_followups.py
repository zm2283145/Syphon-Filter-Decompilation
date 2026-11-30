"""Original/native/guest/dispatch comparisons using authored shared-fixture views."""
from pathlib import Path
import ctypes,random,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from mips_leaf import execute
from followup_model import Memory,clone,normalize,AssertionContract,RemoveContract,add_to_end,flush,make_add,make_flush
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85','retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
@pytest.mark.parametrize('name',['EGSListAddToEnd','EGSListFlush'])
def test_list_followup_original(request,sandbox,psx_globals,build_name,implementation,name):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==HASHES[build_name]
    prototype=build_name.startswith('prototype');adding=name=='EGSListAddToEnd'
    entry,size,frame=((0x800d829c,232,40) if prototype else (0x800de644,156,0)) if adding else ((0x800d83f4,88,32) if prototype else (0x800de784,88,32))
    state=0x8010ff38 if prototype else 0x801165f8;region=state-0x40
    code=image['data'][entry-image['load']:entry-image['load']+size]
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    base,length=sandbox;stack=base+length-0x40;native=implementation=='native_layout';dispatch=implementation=='xport_dispatch'
    assert psx_globals[0]==0x80000000 and sum(psx_globals)>=state+0xc0
    library.sf_test_list_state_address.restype=ctypes.c_size_t;native_region=library.sf_test_list_state_address()-0x40
    function=getattr(library,name if native else 'sf_'+name)
    function.argtypes=([ctypes.c_void_p] if native else [ctypes.c_uint32])+([ctypes.c_uint32]*2 if adding else [])
    function.restype=ctypes.c_uint32 if adding else None
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    ASSERT=ctypes.CFUNCTYPE(None,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t,ctypes.c_int32)
    REMOVE=ctypes.CFUNCTYPE(None,ctypes.c_size_t,ctypes.c_uint32)
    library.sf_test_list_set_assert_hook.argtypes=[ASSERT];library.sf_test_list_set_remove_hook.argtypes=[REMOVE]
    rng=random.Random(name+' '+implementation);completed=attempts=assertions=removed=low_writes=0
    while completed<1024:
        case=attempts;attempts+=1;assert attempts<30000,'Too few bounded authored states'
        if adding:
            initial,head,after,data,args_address,result_address=make_add(base,length,state,case,prototype,rng,dispatch);args=[head,after,data]
        else:
            initial,head,args_address,result_address=make_flush(base,length,state,case,rng,dispatch);args=[head]
        reference=clone(initial);ref_mem=Memory(reference);ref_assert=AssertionContract(ref_mem,state,head,base,case);ref_remove=RemoveContract(ref_mem,state,base,case)
        try:
            if adding:modeled,expected_access=add_to_end(ref_mem,state,*args,prototype,ref_assert)
            else:expected_access=flush(ref_mem,head,ref_remove);modeled=None
            ref_mem.locate(result_address,4)
        except ValueError:continue
        original=clone(initial);original_mem=Memory(original);original_assert=AssertionContract(original_mem,state,head,base,case);original_remove=RemoveContract(original_mem,state,base,case)
        hooks={}
        if adding and prototype:hooks[0x800d7854]=lambda a,m,b:original_assert.invoke(list(a))
        if not adding:hooks[0x800d8384 if prototype else 0x800de6e0]=lambda a,m,b:original_remove.invoke(list(a[:2]))
        accesses=[];registers=[]
        result,after_memory=execute(code,entry,args,original[base],base,max_steps=2048,hooks=hooks,stack_pointer=stack,global_pointer=image['gp'],data_regions={a:d for a,d in original.items() if a!=base},access_log=accesses,registers_out=registers)
        detail=(name,build_name,implementation,completed,case,*map(hex,args))
        if adding:assert result==modeled,detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        assert [a for a in accesses if not stack-frame<=a[1]<stack]==expected_access,detail
        assert original_assert.events==ref_assert.events and original_remove.events==ref_remove.events,detail
        left,right=stack-base-frame,stack-base
        assert after_memory[:left]==reference[base][:left] and after_memory[right:]==reference[base][right:],detail
        for a in [region,0x80000000,0x80013854]:assert original[a]==reference[a],(detail,hex(a),'model')
        for a,buffer in initial.items():
            if a!=0:ctypes.memmove(a,bytes(buffer),len(buffer))
        if native:ctypes.memmove(native_region,bytes(initial[region]),0x100)
        candidate_mem=Memory(initial,True,region,native_region if native else None);candidate_assert=AssertionContract(candidate_mem,state,head,base,case);candidate_remove=RemoveContract(candidate_mem,state,base,case);errors=[]
        def assertion_callback(failed,message,filename,line):
            try:
                assert failed==1 and message==0 and line==91
                assert ctypes.string_at(filename,12)==b's/egsmisc.c\0'
                candidate_assert.invoke([failed,message,0x80013854,line])
            except BaseException as error:errors.append(error)
        def remove_callback(h,n):
            try:candidate_remove.invoke([h,n])
            except BaseException as error:errors.append(error)
        assertion_ref=ASSERT(assertion_callback);remove_ref=REMOVE(remove_callback)
        library.sf_test_list_set_assert_hook(assertion_ref);library.sf_test_list_set_remove_hook(remove_ref)
        if dispatch:
            arguments=ctypes.cast(args_address,ctypes.POINTER(ctypes.c_uint32));output=ctypes.cast(normalize(result_address),ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(0x800de644 if adding else 0x800de784,len(args),arguments,output)==1,detail
            actual=output[0];original_mem.write(result_address,result if adding else 0)
            assert actual==(result if adding else 0),detail
        else:
            actual=function(*args)
            if adding:assert actual==result,detail
        assert not errors,(detail,errors)
        assert library.sf_test_list_assert_errors()==library.sf_test_list_remove_errors()==0,detail
        assert candidate_assert.events==original_assert.events and candidate_remove.events==original_remove.events,detail
        observed=candidate_mem.bytes(base)
        assert observed[:left]==after_memory[:left] and observed[right:]==after_memory[right:],(detail,'candidate caller')
        for a in [region,0x80000000,0x80013854]:assert candidate_mem.bytes(a)==original[a],(detail,hex(a),'candidate')
        assertions+=len(original_assert.events);removed+=len(original_remove.events);low_writes+=any(a==('write',4,4) for a in expected_access);completed+=1
    if adding:
        assert low_writes>0
        if prototype:assert assertions>0
    else:assert removed>0

@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_EGSListAddToEnd_EGSListFlush_dispatch_arity(request,fixture):
    library=request.getfixturevalue(fixture);dispatch=library.sf_recovered_callbacks
    dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
    args=(ctypes.c_uint32*3)(0,0,0);result=ctypes.c_uint32(0xdeadbeef)
    for target,arity in [(0x800de644,3),(0x800de784,1)]:
        for argc,pointer in [(0,args),(arity-1,args),(arity,None)]:
            assert dispatch(target,argc,pointer,ctypes.byref(result))==-arity
            assert result.value==0xdeadbeef

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('name',['EGSListAddToEnd','EGSListFlush'])
def test_list_followup_cycle_prefix_original(sandbox,build_name,name):
    """Bounded original/model evidence only; never invoke unbounded native loops."""
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==HASHES[build_name]
    prototype=build_name.startswith('prototype');adding=name=='EGSListAddToEnd'
    entry,size,frame=((0x800d829c,232,40) if prototype else (0x800de644,156,0)) if adding else ((0x800d83f4,88,32) if prototype else (0x800de784,88,32))
    state=0x8010ff38 if prototype else 0x801165f8;base,length=sandbox;stack=base+length-0x40
    initial,head,unused,result_address=make_flush(base,length,state,0,random.Random('bounded cycle'),False)
    setup=Memory(initial);node=base+0x1040;free=base+0x1080
    setup.write(head,node);setup.write(node+8,node);setup.write(state,free);setup.write(free+8,0)
    reference=clone(initial);memory=Memory(reference);assertion=AssertionContract(memory,state,head,base,0);removal=RemoveContract(memory,state,base,0)
    with pytest.raises(ValueError,match='cyclic traversal'):
        if adding:add_to_end(memory,state,head,0,123,prototype,assertion)
        else:flush(memory,head,removal)
    original=clone(initial);original_mem=Memory(original);original_removal=RemoveContract(original_mem,state,base,0)
    hooks={} if adding else {0x800d8384 if prototype else 0x800de6e0:lambda a,m,b:original_removal.invoke(list(a[:2]))}
    code=image['data'][entry-image['load']:entry-image['load']+size]
    with pytest.raises(RuntimeError,match='exceeded step limit'):
        execute(code,entry,[head,0,123] if adding else [head],original[base],base,max_steps=1024,hooks=hooks,stack_pointer=stack,global_pointer=image['gp'],data_regions={a:d for a,d in original.items() if a!=base})
    left,right=stack-base-frame,stack-base
    assert original[base][:left]==reference[base][:left] and original[base][right:]==reference[base][right:]
    for address in [state-0x40,0x80000000,0x80013854]:assert original[address]==reference[address]
    if not adding:
        assert len(original_removal.events)>32
        assert set(original_removal.events)==set(removal.events)=={(head,node)}
