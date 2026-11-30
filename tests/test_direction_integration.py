"""Original vs native body, real selected guest body and address dispatcher.

All four dependency contracts are adversarial and unverified. Native pointer
slots have host width: packet/global-slot aliases are covered on guest paths;
native paths cover packet aliases and helper mutation of host-width globals.
"""
from pathlib import Path
import ctypes
import random
import sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from direction_contract import Memory,Contract,model,execute

HASHES={
    'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
    'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
    'retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_direction_original_contract(request,sandbox,psx_globals,build_name,implementation):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    prototype=build_name.startswith('prototype')
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    image=exe_info(path)
    assert image['sha256']==HASHES[build_name]
    entry,size=(0x80040f60,696) if prototype else (0x80040ba8,724)
    code=image['data'][entry-image['load']:entry-image['load']+size]
    gp=image['gp']
    view,first,second,window=([gp+0x29c,gp+0x2b8,gp+0x2bc,gp+0xcdc] if prototype else
                              [gp+0x2c4,gp+0x2e0,gp+0x2e4,gp+0xd30])
    globals=[view,first,second,window]
    base,length=sandbox
    arena,arena_size=0x801c0000,0x10000
    assert psx_globals[0]<=arena and arena+arena_size<=sum(psx_globals)
    controls=gp+0x200
    window_region=window-0x100
    bindings=({3:0x8003a768,4:0x8003a638,5:0x800d7854,9:0x800d8200} if prototype else
              {3:0x8003a090,4:0x80039f60,5:0x800ddc34,9:0x800de5e0})
    arities={3:1,4:1,5:4,9:2}
    library.sf_test_direction_global.argtypes=[ctypes.c_uint32]
    library.sf_test_direction_global.restype=ctypes.c_size_t
    addresses=[library.sf_test_direction_global(i) for i in range(4)]
    library.sf_test_interface_errors.argtypes=[]
    library.sf_test_interface_errors.restype=ctypes.c_uint32
    function=getattr(library,'iSetupDirectionSprites' if implementation=='native_layout' else 'sf_iSetupDirectionSprites')
    function.argtypes=[ctypes.c_int32]
    function.restype=None if implementation=='native_layout' else ctypes.c_int32
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_size_t,ctypes.c_uint32,*([ctypes.c_size_t]*4))
    library.sf_test_interface_set_hook.argtypes=[HOOK]
    library.sf_test_interface_set_hook.restype=None
    native=implementation=='native_layout'
    rng=random.Random('direction contracts '+implementation)
    modes=[2,3,2,3,2,3,2,3,0,1,4,-1,0x10002,0x102,-2147483646,0x103]
    for case in range(512):
        mode=modes[(case//16)%len(modes)]
        initial={base:bytearray(rng.randbytes(length)),arena:bytearray(rng.randbytes(arena_size)),
                 controls:bytearray(rng.randbytes(0x200)),window_region:bytearray(rng.randbytes(0x200)),
                 0x80011cc4:bytearray(b's/intrface.c\0'+bytes(3))}
        seed=Memory(initial)
        seed.write(first,arena+0x2000)
        seed.write(second,arena+0x5000)
        # Explicit signed-halfword boundaries and captured-coordinate wrapping.
        shorts=[0,1,32767,32768,65535,65509,32794,65000]
        seed.write(view,shorts[(case//16)%8],2)
        seed.write(view+2,shorts[((case//16)+1)%8],2)
        seed.write(view+6,shorts[((case//16)+3)%8],2)
        original_buffers={a:d.copy() for a,d in initial.items()}
        original=Contract(Memory(original_buffers),globals,case,prototype,arena,native)
        hooks={target:(lambda kind:lambda args,mem,mem_base:original.invoke(kind,list(args[:arities[kind]])))(kind)
               for kind,target in bindings.items()}
        accesses,registers=[],[]
        stack=base+length-0x40
        expected,after=execute(code,entry,[mode],original_buffers[base],base,max_steps=30000,
                               hooks=hooks,stack_pointer=stack,global_pointer=gp,
                               data_regions={a:d for a,d in original_buffers.items() if a!=base},
                               access_log=accesses,registers_out=registers)
        reference_buffers={a:d.copy() for a,d in initial.items()}
        reference=Contract(Memory(reference_buffers),globals,case,prototype,arena,native)
        expected_result,expected_access=model(reference,mode)
        detail=(build_name,implementation,case,mode)
        assert expected==expected_result,detail
        assert registers[16:24]==[0]*8 and registers[28]==gp and registers[29]==stack and registers[30]==0,detail
        observed=[item for item in accesses if not stack-40<=item[1]<stack]
        assert observed==expected_access,detail
        assert original.events==reference.events,detail
        left,right=stack-base-40,stack-base
        assert after[:left]==reference_buffers[base][:left] and after[right:]==reference_buffers[base][right:],detail
        for a in initial:
            if a!=base:assert original_buffers[a]==reference_buffers[a],(detail,hex(a),'model')
        for a,data in initial.items():ctypes.memmove(a,bytes(data),len(data))
        overrides={}
        pointer_slots=[]
        if native:
            overrides={a:(physical,width) for a,physical,width in zip(globals,addresses,[8,4,4,4])}
            pointer_slots=[first,second]
        memory=Memory(initial,True,overrides,pointer_slots)
        if native:
            memory.write(view,seed.read(view))
            memory.write(view+4,seed.read(view+4))
            memory.write(first,seed.read(first))
            memory.write(second,seed.read(second))
            memory.write(window,seed.read(window))
        candidate=Contract(memory,globals,case,prototype,arena,native)
        errors=[]
        def callback(raw_kind,a,b,c,d):
            try:
                guest=bool(raw_kind&0x100)
                kind=raw_kind&255
                assert guest==(not native)
                args=[a,b,c,d][:arities[kind]]
                if kind==5 and native:
                    assert ctypes.string_at(c,13)==b's/intrface.c\0'
                    args[2]=0x80011cc4
                return candidate.invoke(kind,args)
            except BaseException as error:
                errors.append(error)
                return arena+0x2000
        hook=HOOK(callback)
        library.sf_test_interface_set_hook(hook)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            arguments=(ctypes.c_uint32*1)(mode&0xffffffff)
            handled=dispatcher(0x80040ba8,1,arguments,ctypes.byref(result))
            assert handled==1,detail
            actual=result.value
        else:actual=function(mode)
        assert not errors,(detail,errors)
        assert library.sf_test_interface_errors()==0,detail
        if not native:assert actual==expected_result,detail
        assert candidate.events==original.events,detail
        for a,data in original_buffers.items():
            result=memory.bytes(a)
            if a==base:
                assert result[:left]==data[:left] and result[right:]==data[right:],detail
            else:assert result==data,(detail,hex(a),'candidate')

@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_direction_dispatch_arity(request,fixture):
    library=request.getfixturevalue(fixture)
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    result=ctypes.c_uint32(0xdeadbeef)
    arguments=(ctypes.c_uint32*1)(2)
    for argc,args in [(0,arguments),(1,None)]:
        assert dispatcher(0x80040ba8,argc,args,ctypes.byref(result))==-1
        assert result.value==0xdeadbeef
