"""Retail transform against native, selected production guest and dispatch.

Two explicit GTE contracts receive identical arbitrary outputs/mutations. Full
hardware/normalization/matrix arithmetic remains outside this wrapper proof.
"""
from pathlib import Path
import ctypes,random,struct,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from transform_model import execute,perform,expected_rotation

@pytest.mark.parametrize('build_name',['retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
@pytest.mark.parametrize('memory_space',['low','window'])
def test_transform_original(request,sandbox,build_name,implementation,memory_space):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    library=request.getfixturevalue('native')
    image=exe_info(path)
    assert image['sha256']=='bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'
    entry=0x80019b94
    code=image['data'][entry-image['load']:0x80019d60-image['load']]
    up=struct.pack('<4I',0,4096,0,0)
    assert image['data'][0x80010168-image['load']:0x80010178-image['load']]==up
    low,size=sandbox
    stack=low+size-0x40
    library.sf_test_transform_window_buffer.argtypes=[]
    library.sf_test_transform_window_buffer.restype=ctypes.c_size_t
    library.sf_draft_guest_address.argtypes=[ctypes.c_void_p]
    library.sf_draft_guest_address.restype=ctypes.c_uint32
    library.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32]
    library.sf_draft_guest_ptr.restype=ctypes.c_void_p
    physical=low if memory_space=='low' else library.sf_test_transform_window_buffer()
    canonical=low if memory_space=='low' else library.sf_draft_guest_address(physical)
    caller_size=size if memory_space=='low' else 0x3000
    if memory_space=='window':
        assert physical>0xffffffff and canonical>=0xf0000000
        for offset in [0,4,0x100,caller_size-1]:
            assert library.sf_draft_guest_ptr(canonical+offset)==physical+offset
    native=implementation=='native_layout'
    function=getattr(library,'CameraTransformPointLevel' if native else 'sf_CameraTransformPointLevel')
    function.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p] if native else [ctypes.c_int32,ctypes.c_int32,ctypes.c_uint32]
    function.restype=ctypes.c_uint32
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t,ctypes.c_size_t)
    library.sf_test_transform_set_hook.argtypes=[HOOK]
    library.sf_test_transform_set_hook.restype=None
    library.sf_test_transform_errors.argtypes=[]
    library.sf_test_transform_errors.restype=ctypes.c_uint32
    rng=random.Random('transform package '+memory_space)
    count=4096 if memory_space=='low' else 1024
    for case in range(count):
        initial=bytearray(rng.randbytes(caller_size))
        low_initial=initial if memory_space=='low' else bytearray(rng.randbytes(size))
        frame=canonical+0x1000
        offsets=list(range(-32,65,4))
        point=canonical+0x2000 if case%4==0 else frame+offsets[case%len(offsets)]
        output=canonical+0x2400 if case%5==0 else point if case%5==1 else frame+offsets[(case//5)%len(offsets)]
        struct.pack_into('<H',initial,frame-canonical+10,[0,1,0xffff,0x8000,0x7fff,4096,0xf000][case%7])
        normalized=[rng.getrandbits(32) for _ in range(3)] if case%4 else [0,0,0]
        produced=[rng.getrandbits(32) for _ in range(3)]
        mutation=[rng.getrandbits(32) for _ in range(3)]
        translation_mutation=[rng.getrandbits(32) for _ in range(3)]
        caller=initial.copy()
        stack_memory=caller if memory_space=='low' else low_initial.copy()
        original_events=[]
        def original_storage(address,width):
            if canonical<=address and address+width<=canonical+caller_size:return caller,address-canonical
            if low<=address and address+width<=low+size:return stack_memory,address-low
            raise AssertionError(('unmapped original contract',hex(address),width))
        def original_read(address,width):
            data,offset=original_storage(address,width)
            return int.from_bytes(data[offset:offset+width],'little')
        def original_write(address,value,width):
            data,offset=original_storage(address,width)
            data[offset:offset+width]=(value&((1<<(width*8))-1)).to_bytes(width,'little')
        def original_hook(kind,args):
            return perform(kind,args[0],args[1],args[2],original_read,original_write,original_events,
                           frame,point,output,case,normalized,produced,mutation,translation_mutation)
        hooks={0x800c720c:lambda args,mem,mem_base:original_hook(1,args),
               0x800eadf4:lambda args,mem,mem_base:original_hook(2,args)}
        regions={0x80010168:up}
        if memory_space=='window':regions[canonical]=caller
        accesses,registers=[],[]
        expected,after=execute(code,entry,[point,frame,output],stack_memory,low,max_steps=256,
                               hooks=hooks,stack_pointer=stack,global_pointer=image['gp'],
                               data_regions=regions,access_log=accesses,registers_out=registers)
        detail=(build_name,implementation,memory_space,case)
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        log=[('read',0x80010168+4*i,4) for i in range(4)]+[('read',frame+2*i,2) for i in range(9)]+[('read',frame+20+4*i,4) for i in range(3)]
        for i in range(3):log.extend([('read',output+4*i,4),('write',output+4*i,4)])
        assert [a for a in accesses if not stack-160<=a[1]<stack]==log,detail
        assert original_events[-1][1]==expected_rotation(initial[frame-canonical:frame-canonical+32],normalized),detail
        assert len(original_events)==(2 if struct.unpack_from('<h',initial,frame-canonical+10)[0] else 1),detail
        assert expected==original_read(output+8,4),detail
        ctypes.memmove(low,bytes(low_initial),size)
        if memory_space=='window':ctypes.memmove(physical,bytes(initial),caller_size)
        native_events=[]
        errors=[]
        physical_frame=physical+frame-canonical
        physical_point=physical+point-canonical
        physical_output=physical+output-canonical
        def read_host(address,width):return int.from_bytes(ctypes.string_at(address,width),'little')
        def write_host(address,value,width):ctypes.memmove(address,(value&((1<<(width*8))-1)).to_bytes(width,'little'),width)
        def callback(raw_kind,a,b,c):
            try:
                assert bool(raw_kind&0x100)==(not native)
                return perform(raw_kind&255,a,b,c,read_host,write_host,native_events,
                               physical_frame,physical_point,physical_output,case,normalized,produced,mutation,translation_mutation)
            except BaseException as error:
                errors.append(error)
                return 0
        hook=HOOK(callback)
        library.sf_test_transform_set_hook(hook)
        if implementation=='xport_dispatch':
            arguments=(ctypes.c_uint32*3)(point,frame,output)
            result=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(entry,3,arguments,ctypes.byref(result))==1,detail
            actual=result.value
        elif native:actual=function(physical_point,physical_frame,physical_output)
        else:actual=function(point,frame,output)
        assert not errors,(detail,errors)
        assert library.sf_test_transform_errors()==0,detail
        assert actual==expected and native_events==original_events,detail
        observed=ctypes.string_at(physical,caller_size)
        if memory_space=='low':
            left,right=stack-low-160,stack-low
            assert observed[:left]==caller[:left] and observed[right:]==caller[right:],detail
        else:
            assert observed==caller,detail
            observed_stack=ctypes.string_at(low,size)
            left,right=stack-low-160,stack-low
            assert observed_stack[:left]==after[:left] and observed_stack[right:]==after[right:],detail

def test_transform_dispatch_arity(native):
    dispatcher=native.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    args=(ctypes.c_uint32*3)(0,0,0)
    result=ctypes.c_uint32(0xdeadbeef)
    for argc,pointer in [(0,args),(1,args),(2,args),(3,None)]:
        assert dispatcher(0x80019b94,argc,pointer,ctypes.byref(result))==-3
        assert result.value==0xdeadbeef

def test_transform_prototype_entry_is_unavailable(prototype_native):
    dispatcher=prototype_native.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    result=ctypes.c_uint32(0xdeadbeef)
    assert dispatcher(0x80019b94,0,None,ctypes.byref(result))==0
    assert result.value==0xdeadbeef
