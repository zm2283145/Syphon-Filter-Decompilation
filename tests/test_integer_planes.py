"""Independent integer-plane wrapper contracts, no SDK numeric substitution."""
from pathlib import Path
import ctypes,functools,random,struct,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
from compare_builds import exe_info
NAMES=['EGSMathINT_VectorGetXYComponent','EGSMathINT_VectorGetYZComponent']
RETAIL=[0x800da1c0,0x800da278];PROTO=[0x800d3da4,0x800d3e5c]
EDGES=[0,1,2,0x7fffffff,0x80000000,0xffffffff,0x12345678]
BUILDS=['prototype-1998-11-11','retail-1.0','retail-1.1']
@functools.lru_cache(None)
def image_for(build):
    path=ROOT/'analysis'/build/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path)
    assert image['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85' if build.startswith('prototype') else 'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e')
    return image
def read(memory,base,address):return struct.unpack_from('<I',memory,address-base)[0]
def put(memory,base,address,value):struct.pack_into('<I',memory,address-base,value&0xffffffff)

@pytest.mark.parametrize('name',NAMES)
@pytest.mark.parametrize('build',BUILDS)
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_integer_planes_against_original(vector_math_contract_native,vector_math_mips,sandbox,name,build,implementation):
    library=vector_math_contract_native;base,size=sandbox;which=NAMES.index(name);axes=(0,1) if which==0 else (1,2)
    image=image_for(build);prototype=build.startswith('prototype');entry=(PROTO if prototype else RETAIL)[which]
    code=image['data'][entry-image['load']:entry-image['load']+84]
    fn=getattr(library,name if implementation=='native_layout' else 'sf_'+name)
    fn.argtypes=[ctypes.c_void_p]*2 if implementation=='native_layout' else [ctypes.c_uint32]*2;fn.restype=ctypes.c_uint32
    library.sf_test_vector_math_configure.argtypes=[ctypes.c_uint32]*9
    library.sf_test_vector_math_event_count.restype=ctypes.c_uint32
    library.sf_test_vector_math_event.argtypes=[ctypes.c_uint32]*2
    library.sf_test_vector_math_event.restype=ctypes.c_uint32
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    rng=random.Random(name+' '+implementation);seed_memory=rng.randbytes(size)
    dispatch=implementation=='xport_dispatch'
    for case in range(1024):
        initial=bytearray(seed_memory);owner=base+0x200;output=owner+4*((case%13)-4)
        for axis in range(4):put(initial,base,owner+4*axis,EDGES[(case//13+axis)%len(EDGES)] if case<512 else rng.getrandbits(32))
        arguments=base+0x300 if case%3==0 else owner-8 if case%3==1 else owner+16
        result_address=[base+0x340,output,owner,owner+4,arguments,arguments+4][case%6]
        if dispatch:put(initial,base,arguments,owner);put(initial,base,arguments+4,output)
        first=read(initial,base,owner+4*axes[0]);second=read(initial,base,owner+4*axes[1])
        scalar=(first*first+second*second)&0xffffffff
        returned=EDGES[(case//7)%len(EDGES)]^rng.getrandbits(32);seed=rng.getrandbits(32);flags=case%4
        def mutation(memory):
            if flags&1:put(memory,base,owner+4*axes[0],read(memory,base,owner+4*axes[0])^seed)
            if flags&2:put(memory,base,output,seed^0x66778899)
        modeled=initial.copy();mutation(modeled);put(modeled,base,output,returned)
        calls=[];accesses=[];registers=[]
        def original_hook(args,memory,memory_base):
            calls.append(args[0]);mutation(memory);return returned
        original,after=vector_math_mips.execute(code,entry,[owner,output],initial.copy(),base,
            hooks={0x800e4554 if prototype else 0x800ea904:original_hook},
            stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers,access_log=accesses)
        detail=(name,build,implementation,case,output-owner,result_address-owner)
        assert original==0 and calls==[scalar],detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==base+size-0x40 and registers[30]==0,detail
        assert [event for event in accesses if event[1]<base+size-0x400]==[('read',owner+4*axes[0],4),('read',owner+4*axes[1],4),('write',output,4)],detail
        assert after[:size-0x400]==modeled[:size-0x400],detail
        if dispatch:put(modeled,base,result_address,0)
        ctypes.memmove(base,bytes(initial),size)
        library.sf_test_vector_math_configure(4+which,owner,output,0,0,returned,0,seed,flags)
        if dispatch:
            assert dispatcher(RETAIL[which],2,ctypes.cast(arguments,ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(result_address,ctypes.POINTER(ctypes.c_uint32)))==1,detail
            actual=ctypes.c_uint32.from_address(result_address).value
        else:actual=fn(owner,output)
        assert actual==0 and library.sf_test_vector_math_event_count()==1,detail
        assert [library.sf_test_vector_math_event(0,i) for i in range(4)]==[2,scalar,0,0],detail
        assert ctypes.string_at(base,size-0x400)==modeled[:size-0x400],detail

@pytest.mark.parametrize('name',NAMES)
def test_integer_planes_dispatch_arity(vector_math_contract_native,name):
    fn=vector_math_contract_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0xdeadbeef);args=(ctypes.c_uint32*2)(0,0)
    for argc,values in [(0,args),(1,args),(2,None)]:assert fn(RETAIL[NAMES.index(name)],argc,values,ctypes.byref(result))==-2
    assert result.value==0xdeadbeef
