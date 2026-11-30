"""Original/native/guest/dispatch comparison with pool/global/RAM aliases."""
from pathlib import Path
import ctypes,random,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from mips_leaf import execute
from list_model import Memory,AssertionContract,clone,model,make_state,normalize,u32
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
        'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
        'retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_EGSListAdd_original(request,sandbox,psx_globals,build_name,implementation):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    prototype=build_name.startswith('prototype')
    image=exe_info(path);assert image['sha256']==HASHES[build_name]
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    entry,size,frame,state=(0x800d8200,156,32,0x8010ff38) if prototype else (0x800de5e0,100,0,0x801165f8)
    code=image['data'][entry-image['load']:entry-image['load']+size]
    base,length=sandbox;stack=base+length-0x40;region=state-0x40
    assert psx_globals[0]==0x80000000 and sum(psx_globals)>=state+0xc0
    native=implementation=='native_layout';dispatch=implementation=='xport_dispatch'
    library.sf_test_list_state_address.argtypes=[];library.sf_test_list_state_address.restype=ctypes.c_size_t
    native_region=library.sf_test_list_state_address()-0x40
    library.sf_test_list_assert_errors.argtypes=[];library.sf_test_list_assert_errors.restype=ctypes.c_uint32
    function=getattr(library,'EGSListAdd' if native else 'sf_EGSListAdd')
    function.argtypes=[ctypes.c_void_p,ctypes.c_uint32] if native else [ctypes.c_uint32]*2
    function.restype=ctypes.c_uint32
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(None,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t,ctypes.c_int32)
    library.sf_test_list_set_assert_hook.argtypes=[HOOK];library.sf_test_list_set_assert_hook.restype=None
    rng=random.Random('list add '+implementation)
    completed=attempts=assertions=zero_next=0
    while completed<2048:
        case=attempts;attempts+=1
        assert attempts<20000,'Too few bounded authored alias states'
        initial,head,data,arguments_address,result_address=make_state(base,length,state,case,prototype,rng,dispatch)
        reference=clone(initial);reference_memory=Memory(reference)
        reference_assert=AssertionContract(reference_memory,state,head,base,case)
        try:modeled,expected_access=model(reference_memory,state,head,data,prototype,reference_assert)
        except ValueError:continue
        original=clone(initial);original_memory=Memory(original)
        original_assert=AssertionContract(original_memory,state,head,base,case)
        hooks={0x800d7854:lambda args,mem,mem_base:original_assert.invoke(list(args))} if prototype else {}
        accesses,registers=[],[]
        result,after=execute(code,entry,[head,data],original[base],base,max_steps=256,
                             hooks=hooks,stack_pointer=stack,global_pointer=image['gp'],
                             data_regions={a:d for a,d in original.items() if a!=base},
                             access_log=accesses,registers_out=registers)
        detail=(build_name,implementation,completed,case,hex(head),hex(data))
        assert result==modeled,detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        assert [a for a in accesses if not stack-frame<=a[1]<stack]==expected_access,detail
        assert original_assert.events==reference_assert.events,detail
        left,right=stack-base-frame,stack-base
        assert after[:left]==reference[base][:left] and after[right:]==reference[base][right:],detail
        for a in [region,0x80000000,0x80013854]:assert original[a]==reference[a],(detail,hex(a),'model')
        for a,buffer in initial.items():
            if a!=0:ctypes.memmove(a,bytes(buffer),len(buffer))
        if native:ctypes.memmove(native_region,bytes(initial[region]),0x100)
        candidate_memory=Memory(initial,True,region,native_region if native else None)
        candidate_assert=AssertionContract(candidate_memory,state,head,base,case)
        errors=[]
        def callback(failed,message,filename,line):
            try:
                assert failed==1 and message==0 and line==71
                assert ctypes.string_at(filename,12)==b's/egsmisc.c\0'
                candidate_assert.invoke([failed,message,0x80013854,line])
            except BaseException as error:errors.append(error)
        callback_ref=HOOK(callback);library.sf_test_list_set_assert_hook(callback_ref)
        if dispatch:
            args=ctypes.cast(arguments_address,ctypes.POINTER(ctypes.c_uint32))
            output=ctypes.cast(normalize(result_address),ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(0x800de5e0,2,args,output)==1,detail
            actual=output[0]
            original_memory.write(result_address,result)
        else:actual=function(head,data)
        assert not errors,(detail,errors)
        assert library.sf_test_list_assert_errors()==0,detail
        assert actual==result,detail
        assert candidate_assert.events==original_assert.events,detail
        observed=candidate_memory.bytes(base)
        assert observed[:left]==after[:left] and observed[right:]==after[right:],(detail,'candidate caller')
        for a in [region,0x80000000,0x80013854]:assert candidate_memory.bytes(a)==original[a],(detail,hex(a),'candidate')
        assertions+=len(original_assert.events)
        zero_next+=any(a==('write',4,4) for a in expected_access)
        completed+=1
    assert zero_next>0
    if prototype:assert assertions>0

@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_EGSListAdd_dispatch_arity(request,fixture):
    library=request.getfixturevalue(fixture)
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    args=(ctypes.c_uint32*2)(0,0);result=ctypes.c_uint32(0xdeadbeef)
    for argc,pointer in [(0,args),(1,args),(2,None)]:
        assert dispatcher(0x800de5e0,argc,pointer,ctypes.byref(result))==-2
        assert result.value==0xdeadbeef
