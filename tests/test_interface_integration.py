"""Native, verbatim production guest body and dispatch vs original UI code.

All eight dependencies remain explicit adversarial contracts. No real allocator,
renderer, ID-selection, asset or assertion-runtime behavior is certified.
"""
from pathlib import Path
import ctypes,json,random,sys
import pytest

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from interface_contract import Memory,Contract,model,execute_original

ARITIES=[1,1,1,1,4,3,2,3]
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
        'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
        'retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}


@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_interface_original_contract(request,sandbox,psx_globals,build_name,implementation):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype=build_name.startswith('prototype')
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    image=exe_info(path)
    assert image['sha256']==HASHES[build_name]
    base,size=sandbox
    guest_base,guest_size=psx_globals
    arena,arena_size=0x801c0000,0x20000
    assert guest_base<=arena and arena+arena_size<=guest_base+guest_size
    globals=([0x80105f54,0x80011ba0,0x80118a1c,0x801102dc] if prototype else
             [0x8010c38c,0x80011b38,0x8011c8f0,0x80116998])
    lengths=[8192,512,56 if prototype else 84,4]
    bindings=([0x800469f8,0x80046a84,0x8003a768,0x8003a638,0x800d7854,0x80039e4c,0x8003a060,0x8003a008]
              if prototype else [0x800459f8,0x80045a84,0x8003a090,0x80039f60,0x800ddc34,0x80039778,0x80039920,0x800398a8])
    entry,length=(0x8004072c,380) if prototype else (0x80040328,424)
    code=image['data'][entry-image['load']:entry-image['load']+length]
    library.sf_test_interface_global.argtypes=[ctypes.c_uint32]
    library.sf_test_interface_global.restype=ctypes.c_size_t
    library.sf_test_interface_errors.argtypes=[]
    library.sf_test_interface_errors.restype=ctypes.c_uint32
    native_addresses=[library.sf_test_interface_global(i) for i in range(4)]
    function=getattr(library,'InterfaceBuildWeaponStrip' if implementation=='native_layout' else 'sf_InterfaceBuildWeaponStrip')
    function.argtypes=[ctypes.c_uint32]
    function.restype=None if implementation=='native_layout' else ctypes.c_uint32
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_size_t,ctypes.c_uint32,*([ctypes.c_size_t]*4))
    library.sf_test_interface_set_hook.argtypes=[HOOK]
    library.sf_test_interface_set_hook.restype=None
    rng=random.Random('interface integration contracts')
    for case in range(512):
        initial={base:bytearray(rng.randbytes(size)),arena:bytearray(rng.randbytes(arena_size))}
        initial.update({a:bytearray(rng.randbytes(n)) for a,n in zip(globals,lengths)})
        if not prototype:
            offset=0x80011cc4-globals[1]
            initial[globals[1]][offset:offset+16]=b's/intrface.c\0'+bytes(3)
        weapon=[0,1,27,0xffffffff,0x80000000][case%5]
        original_buffers={a:d.copy() for a,d in initial.items()}
        original=Contract(Memory(original_buffers),base,globals,case,prototype,arena)
        hooks={}
        for kind,(target,argc) in enumerate(zip(bindings,ARITIES),1):
            hooks[target]=(lambda kind,argc:lambda args,mem,mem_base:original.invoke(kind,list(args[:argc])))(kind,argc)
        accesses,registers=[],[]
        stack=base+size-0x40
        expected,after=execute_original(code,entry,[weapon],original_buffers[base],base,
            max_steps=300000,hooks=hooks,stack_pointer=stack,global_pointer=image['gp'],
            data_regions={a:d for a,d in original_buffers.items() if a!=base},
            access_log=accesses,registers_out=registers)
        assert expected==0 and registers[16:24]==[0]*8 and registers[28]==image['gp']
        assert registers[29]==stack and registers[30]==0
        model_buffers={a:d.copy() for a,d in initial.items()}
        reference=Contract(Memory(model_buffers),base,globals,case,prototype,arena)
        expected_access=model(reference,weapon,prototype)
        frame=48 if prototype else 56
        observed=[item for item in accesses if not stack-frame<=item[1]<stack]
        detail=(build_name,implementation,case)
        assert observed==expected_access,detail
        assert original.events==reference.events,detail
        left,right=stack-base-frame,stack-base
        assert after[:left]==model_buffers[base][:left] and after[right:]==model_buffers[base][right:],detail
        for a in [arena,*globals]:
            assert original_buffers[a]==model_buffers[a],(detail,'model globals',hex(a))
        physical={a:a for a in initial}
        if implementation=='native_layout':
            physical.update(dict(zip(globals,native_addresses)))
        for a,data in initial.items():
            ctypes.memmove(physical[a],bytes(data),len(data))
        candidate=Contract(Memory(initial,physical),base,globals,case,prototype,arena)
        errors=[]
        def invoke_native(raw_kind,a,b,c,d):
            try:
                guest=bool(raw_kind&0x100)
                kind=raw_kind&255
                assert guest==(implementation!='native_layout')
                args=[a,b,c,d]
                if kind==5:
                    if guest:
                        assert c==0x80011cc4
                    else:
                        assert ctypes.string_at(c,13)==b's/intrface.c\0'
                        args[2]=0x80011cc4
                elif kind==6:
                    args[0]=candidate.memory.to_canonical(a)
                    args[2]=candidate.memory.to_canonical(c)
                elif kind in [7,8]:
                    index=1 if kind==7 else 0
                    args[index]=candidate.memory.to_canonical(args[index])
                result=candidate.invoke(kind,args[:ARITIES[kind-1]])
                if kind in [3,4] and not guest:
                    return candidate.memory.from_canonical(result)
                return result
            except BaseException as error:
                errors.append(repr(error))
                return 0
        callback=HOOK(invoke_native)
        library.sf_test_interface_set_hook(callback)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(0x80040328,1,(ctypes.c_uint32*1)(weapon),ctypes.byref(result))==1
            actual=result.value
        else:
            actual=function(weapon)
        assert not errors,(detail,errors)
        assert library.sf_test_interface_errors()==0,detail
        if implementation!='native_layout':
            assert actual==expected==0,detail
        assert candidate.events==original.events,(detail,'callee events')
        actual_memory=candidate.memory.bytes(base)
        assert actual_memory[:left]==after[:left] and actual_memory[right:]==after[right:],detail
        for a in [arena,*globals]:
            assert candidate.memory.bytes(a)==original.memory.bytes(a),(detail,'native globals',hex(a))
        kinds=[kind for kind,*args in original.events]
        assert kinds.count(1)==3 and kinds.count(2)==7,detail
        assert all(kinds.count(k)==7 for k in [3,4,6,7,8]),detail
        assert kinds.count(5)==(7 if not prototype and original.scenario==9 else 0),detail


@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_interface_dispatch_rejects_missing_argument(request,fixture):
    library=request.getfixturevalue(fixture)
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    result=ctypes.c_uint32(0xdeadbeef)
    argument=(ctypes.c_uint32*1)(0)
    assert dispatcher(0x80040328,0,argument,ctypes.byref(result))==-1
    assert dispatcher(0x80040328,1,None,ctypes.byref(result))==-1
    assert result.value==0xdeadbeef
