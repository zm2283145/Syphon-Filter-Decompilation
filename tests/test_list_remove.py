"""Original/native/guest/dispatch and independent legacy-result projection."""
from pathlib import Path
import ctypes,random,struct,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from mips_leaf import execute
from remove_model import Memory,model,clone,state,normalize,u32
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85','retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}
def original(version):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==HASHES[version];return image

def seed_prefix(ambient):
    # Authored ONE-INSTRUCTION test harness: addiu v0,a2,0 before ORIGINAL entry.
    # a2 is harness setup only. Both originalAPI and all productionAPIs stay2args.
    # No original instruction bytes are authored/cached here; they are hash-read.
    return struct.pack('<I',(9<<26)|(6<<21)|(2<<16))

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch','legacy_result','check_stream_adapter'])
def test_EGSListRemove_original(request,sandbox,psx_globals,build_name,implementation):
    image=original(build_name);prototype=build_name.startswith('prototype');global_state=0x8010ff38 if prototype else 0x801165f8
    entry,size=(0x800d8384,112)if prototype else(0x800de6e0,164);region=global_state-0x40
    assert psx_globals[0]==0x80000000 and sum(psx_globals)>=0x80200000
    library=request.getfixturevalue('prototype_native'if prototype else'native');base,length=sandbox;stack=base+length-0x40
    native=implementation=='native_layout';dispatch=implementation=='xport_dispatch';legacy=implementation=='legacy_result';scoped=implementation=='check_stream_adapter'
    name='EGSListRemove'if native else'sf_list_remove_legacy_result'if legacy else'sf_list_remove_check_stream_requests'if scoped else'sf_EGSListRemove'
    function=getattr(library,name);function.argtypes=[ctypes.c_void_p,ctypes.c_uint32]if native else[ctypes.c_uint32]*2;function.restype=ctypes.c_uint32 if legacy or scoped else None
    library.sf_test_list_state_address.restype=ctypes.c_size_t;host_region=library.sf_test_list_state_address()-0x40
    dispatcher=library.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32);library.sf_test_remove_set_ambient_hook.argtypes=[HOOK]
    rng=random.Random('remove '+implementation);completed=attempts=zero_free=alias_count=underflows=capture_aliases=0;paths=set()
    while completed<1024:
        case=attempts;attempts+=1;assert attempts<30000
        initial,head,node,args_address,result_address,ambient=state(base,length,global_state,case,prototype,rng,dispatch)
        if scoped:ambient=0xffffffff
        reference=clone(initial);reference_memory=Memory(reference)
        try:expected,expected_access,path=model(reference_memory,global_state,head,node,prototype,ambient)
        except ValueError:continue
        original_regions=clone(initial);registers=[];accesses=[]
        code=image['data'][entry-image['load']:entry-image['load']+size]
        result,after=execute(seed_prefix(ambient)+code,entry-4,[head,node,ambient],original_regions[base],base,max_steps=256,stack_pointer=stack,global_pointer=image['gp'],data_regions={a:b for a,b in original_regions.items()if a!=base},access_log=accesses,registers_out=registers)
        detail=(build_name,implementation,case,hex(head),hex(node),hex(ambient),path)
        assert result==expected and accesses==expected_access,detail
        assert after==reference[base] and original_regions==reference,detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        for a,data in initial.items():
            if a!=0:ctypes.memmove(a,bytes(data),len(data))
        if native:ctypes.memmove(host_region,bytes(initial[region]),0x100)
        candidate=Memory(initial,True,region,host_region if native else None);errors=[];seen=[]
        def ambient_callback(passed_head):
            if passed_head!=head:errors.append(('wrong head',passed_head,head))
            seen.append(passed_head)
            return ambient^1 if scoped else ambient
        callback=HOOK(ambient_callback);library.sf_test_remove_set_ambient_hook(callback)
        if dispatch:
            args=ctypes.cast(args_address,ctypes.POINTER(ctypes.c_uint32));out=ctypes.cast(normalize(result_address),ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(0x800de6e0,2,args,out)==1 and out[0]==0,detail
            Memory(original_regions).write(result_address,0)
        else:
            observed=function(head,node)
            if legacy or scoped:assert observed==result,detail
        assert not errors,(detail,errors)
        assert library.sf_test_remove_ambient_errors()==0,detail
        assert library.sf_test_remove_ambient_calls()==(1 if legacy and node==0 else 0),detail
        assert len(seen)==(1 if legacy and node==0 else 0),detail
        for a,data in original_regions.items():
            if a!=0:assert candidate.bytes(a)==bytes(data),(detail,hex(a))
        zero_free+=any(a==('write',4,4)for a in expected_access)
        alias_count+=path=='removed'and(head in[global_state,global_state+4]or node in[global_state,global_state+4])
        underflows+=path=='removed'and result==0xffffffff
        if path=='removed'and('write',global_state+4,4)in expected_access:
            capture_aliases+=expected_access.index(('read',global_state+4,2))<max(i for i,event in enumerate(expected_access)if event==('write',global_state+4,4))
        paths.add(path);completed+=1
    assert 'ambient_node0'in paths and'empty_head'in paths and'removed'in paths
    assert zero_free>0 and alias_count>0 and underflows>0 and capture_aliases>0
    if not prototype:assert {'upper_byte','range','alignment'}<=paths

@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_EGSListRemove_dispatch_arity(request,fixture):
    library=request.getfixturevalue(fixture);dispatch=library.sf_recovered_callbacks
    dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
    args=(ctypes.c_uint32*2)(0,0);result=ctypes.c_uint32(0xdeadbeef)
    for argc,pointer in[(0,args),(1,args),(2,None)]:
        assert dispatch(0x800de6e0,argc,pointer,ctypes.byref(result))==-2
        assert result.value==0xdeadbeef

@pytest.mark.parametrize('build_name',['retail-1.0','retail-1.1'])
def test_EGSListRemove_upper_boundary_original(sandbox,build_name):
    """Accepted80200000 boundary reaches node read; no mirror/host extent guessed."""
    image=original(build_name);entry=0x800de6e0;code=image['data'][entry-image['load']:entry-image['load']+164]
    base,length=sandbox;memory=bytearray(length);head=base+0x100;memory[0x100:0x104]=(1).to_bytes(4,'little');access=[]
    with pytest.raises(ValueError,match='outside mapped data'):execute(code,entry,[head,0x80200000],memory,base,max_steps=128,stack_pointer=base+length-0x40,global_pointer=image['gp'],access_log=access)
    assert access==[('read',head,4),('read',0x80200004,4)]

@pytest.mark.parametrize('build_name',list(HASHES))
def test_check_stream_requests_actual_node0_context_original(sandbox,build_name):
    """A returning CD hook can clear active node after the caller's earlier test.

    Execute the WHOLE original caller and original Remove, no syntheticv0 seed.
    The actual caller's li -1 proves this one null-node return locally.
    """
    image=original(build_name);prototype=build_name.startswith('prototype')
    entry,end,remove,rsize,active_offset,cdread,cdcontrol=((0x800821a0,0x800825e4,0x800d8384,112,1036,0x800ea110,0x800e72ec)if prototype else(0x8008294c,0x80082de0,0x800de6e0,164,1076,0x800f0520,0x800ed6fc))
    ram=bytearray(0x200000);active=image['gp']+active_offset;node=0x80020000;obj=0x80021000
    def write(address,value):ram[address-0x80000000:address-0x80000000+4]=u32(value).to_bytes(4,'little')
    write(active,node);write(node,obj);write(obj+4,1);ram[obj-0x80000000+12]=1
    events=[]
    def read_hook(args,memory,base):events.append(('CdReadSync',list(args[:2])));return 0
    def control_hook(args,memory,base):
        events.append(('CdControlF',list(args[:2])));write(active,0);return 0
    code=image['data'][entry-image['load']:end-image['load']];leaf=image['data'][remove-image['load']:remove-image['load']+rsize]
    base,length=sandbox;calls=[];access=[]
    result,after=execute(code,entry,[0],bytearray(length),base,max_steps=4096,code_regions={remove:leaf},hooks={cdread:read_hook,cdcontrol:control_hook},stack_pointer=base+length-0x40,global_pointer=image['gp'],data_regions={0x80000000:ram},call_trace=calls,access_log=access)
    assert result==0xffffffff
    assert [x[0]for x in calls]==[cdread,cdcontrol,remove]
    assert calls[-1][1][1]==0
    assert events==[('CdReadSync',[1,0x801103d8 if prototype else 0x80116ab8]),('CdControlF',[9,0])]
    assert int.from_bytes(ram[obj-0x80000000+28:obj-0x80000000+32],'little')==0xffffffff
    assert ram[obj-0x80000000+12]==0
