"""Hash-checked original MIPS versus typed native, guest and dispatch.

The isolated profile deliberately binds CD/Remove contracts. The real profile
executes original Remove and the verbatim authored guest Remove respectively.
"""
from pathlib import Path
import ctypes,random,struct,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=OUT.parent
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from stream_model import Memory,Contracts,authored_state,slots,model,norm
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
SLOTS={'FlushStreamReqList':(0x800828a4,0x800820f8,84),'FlushAllStreamRequests':(0x800828f8,0x8008214c,84),'FlushStreamRequests':(0x80082ed4,0x80082658,260)}
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_uint32)
def image(version):
    p=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not p.exists():pytest.skip('Local original executable not supplied')
    result=exe_info(p);assert result['sha256']==HASHES[version];return result
def code(im,a,size):return im['data'][a-im['load']:a-im['load']+size]
def observe_arguments(trace,address):return[tuple(args[:2])for target,args in trace if target==address]

@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
@pytest.mark.parametrize('real',[False,True],ids=['isolated_contracts','real_remove'])
def test_stream_original(request,sandbox,psx_globals,version,name,implementation,real):
    im=image(version);proto=version.startswith('prototype');base,length=sandbox;stack=base+length-0x40
    assert psx_globals==(0x80000000,0x200000)
    fixture=('prototype_'if proto else'')+('real_stream_native'if real else'stream_contract_native')
    library=request.getfixturevalue(fixture)
    entry=SLOTS[name][1 if proto else 0];size=SLOTS[name][2]
    remove=0x800d8384 if proto else 0x800de6e0;cd=0x800e72ec if proto else 0x800ed6fc
    function=getattr(library,name if implementation=='native'else'sf_'+name)
    function.argtypes=[]if name=='FlushAllStreamRequests'else[ctypes.c_void_p if name=='FlushStreamReqList'and implementation=='native'else ctypes.c_uint32]
    function.restype=None
    library.sf_test_stream_hooks.argtypes=[HOOK,HOOK]
    dispatcher=library.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    rng=random.Random('stream '+name+str(proto)+str(real));completed=attempts=removed=cds=physical=0;aliases=set();raw_returns=set()
    while completed<128:
        case=attempts;attempts+=1;assert attempts<12000
        initial,arg,args_address,result_address,owner,alias=authored_state(base,length,proto,name,case,rng,real)
        ambient=[0,1,0xffffffff,0x12345678][case%4]
        reference=initial.clone();contract=Contracts(reference,proto,case,owner,real)
        try:expected,expected_access=model(name,reference,proto,arg,ambient,contract)
        except ValueError:continue
        original=initial.clone();original_contract=Contracts(original,proto,case,owner,False)
        hooks={cd:lambda args,mem,start:original_contract.cd(*args[:2])}
        regions={}
        if name=='FlushAllStreamRequests':
            target=SLOTS['FlushStreamReqList'][1 if proto else 0];regions[target]=code(im,target,84)
        if real:regions[remove]=code(im,remove,112 if proto else 164)
        else:hooks[remove]=lambda args,mem,start:original_contract.remove(*args[:2])
        accesses=[];trace=[];regs=[]
        # Authored harness seeds ambient v0 via a2 before the ORIGINAL entry.
        # Production arities remain0/1; no ambient argument enters productionC.
        prefix=struct.pack('<III',(9<<26)|(6<<21)|(2<<16),(2<<26)|((entry>>2)&0x3ffffff),0)
        regions[entry]=code(im,entry,size)
        raw,after=execute(prefix,0x80010000,[arg,0,ambient],original.arena,base,max_steps=8192,code_regions=regions,hooks=hooks,stack_pointer=stack,global_pointer=im['gp'],data_regions={0:original.ram,0x80000000:original.ram},access_log=accesses,call_trace=trace,registers_out=regs)
        detail=(version,name,implementation,real,case,hex(arg),alias)
        assert raw==expected,(detail,hex(raw),hex(expected))
        assert original.ram==reference.ram and after[:-0x100]==reference.arena[:-0x100],detail
        assert regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==stack and regs[30]==0,detail
        if real:
            assert observe_arguments(trace,remove)==[(event[1],event[2])for event in contract.events if event[0]=='remove'],detail
            assert original_contract.events==[event for event in contract.events if event[0]=='cd'],detail
        else:
            normal_access=[event for event in accesses if not(base+length-0x100<=event[1]<base+length)]
            assert normal_access==expected_access,(detail,normal_access,expected_access)
            assert original_contract.events==contract.events,detail
        ctypes.memmove(0x80000000,bytes(initial.ram),len(initial.ram));ctypes.memmove(base,bytes(initial.arena),length)
        actual=Memory(initial.ram,initial.arena,base,True);host_contract=Contracts(actual,proto,case,owner,False);errors=[]
        def remove_callback(head,node):
            try:return 0 if real else host_contract.remove(head,node)
            except Exception as error:errors.append(repr(error));return 0
        def cd_callback(command,parameter):
            try:return host_contract.cd(command,parameter)
            except Exception as error:errors.append(repr(error));return 0
        remove_hook=HOOK(remove_callback);cd_hook=HOOK(cd_callback);library.sf_test_stream_hooks(remove_hook,cd_hook)
        if implementation=='dispatch':
            args=ctypes.cast(args_address,ctypes.POINTER(ctypes.c_uint32));result=ctypes.cast(norm(result_address),ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(SLOTS[name][0],0 if name=='FlushAllStreamRequests'else 1,args,result)==1,detail
            reference.write(result_address,0)
        elif name=='FlushAllStreamRequests':function()
        else:function(arg)
        assert not errors,(detail,errors)
        assert library.sf_test_stream_errors()==0,detail
        assert host_contract.events==([e for e in contract.events if e[0]=='cd']if real else contract.events),detail
        assert ctypes.string_at(0x80000000,0x200000)==bytes(reference.ram),detail
        assert ctypes.string_at(base,length-0x100)==bytes(reference.arena[:-0x100]),detail
        completed+=1;aliases.add(alias);removed+=contract.calls;cds+=name=='FlushAllStreamRequests';raw_returns.add(raw)
        physical+=any(a<0x200000 for op,a,width in expected_access)
    assert removed>0 and len(aliases)>=10 and len(raw_returns)>1
    if name=='FlushAllStreamRequests':assert cds==128
    if not real:assert physical>0

@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_FlushStreamReqList_FlushStreamRequests_dispatch_arity(request,fixture):
    library=request.getfixturevalue(fixture);fn=library.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    args=(ctypes.c_uint32*1)(0);out=ctypes.c_uint32(0xdeadbeef)
    for target in[0x800828a4,0x80082ed4]:
        for argc,pointer in[(0,args),(1,None)]:
            assert fn(target,argc,pointer,ctypes.byref(out))==-1
            assert out.value==0xdeadbeef
