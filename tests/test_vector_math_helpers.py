"""Three exact wrappers, original/native/guest/dispatch, explicit math probes."""
from pathlib import Path
import ctypes,functools,json,random,struct,sys
import pytest
HERE=Path(__file__).resolve().parent
REPO=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tests')]
from compare_builds import exe_info
MANIFEST=json.loads((REPO/'config/recovered_functions.json').read_text())
NAMES=['EGSMathINT_VectorGetXZComponent','EGSMathFIX_VectorGetXYComponent','EGSMathFIX_VectorGetYZComponent']
RETAIL=[0x800da108,0x800da214,0x800da2cc];PROTO=[0x800d3cec,0x800d3df8,0x800d3eb0];SIZES=[84,100,100]
RETAIL_HELPERS=[0x800c6d4c,0x800ea904,0x800eac44];PROTO_HELPERS=[0x800c1e10,0x800e4554,0x800e4894]
EDGES=[0,1,2,0x7fffffff,0x80000000,0xffffffff,0x12345678]
OFFSETS=list(range(-16,36,4));IMPLEMENTATIONS=['native_layout','xport_bridge','xport_dispatch']

@functools.lru_cache(None)
def original_image(build):
    path=REPO/'analysis'/build/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original input not supplied')
    image=exe_info(path)
    assert image['sha256']==MANIFEST['prototype_exe_sha256' if build.startswith('prototype') else 'retail_exe_sha256']
    return image

def word(memory,base,address):
    assert base<=address<=base+len(memory)-4 and address%4==0
    return struct.unpack_from('<I',memory,address-base)[0]
def put(memory,base,address,value):
    assert base<=address<=base+len(memory)-4 and address%4==0
    struct.pack_into('<I',memory,address-base,value&0xffffffff)

def hook_set(bindings,events,which,owner,output,first,second,root0,root12,seed,flags):
    mul_count=0;first_axis=1 if which==2 else 0;second_axis=1 if which==1 else 2
    def multiply(args,memory,base):
        nonlocal mul_count
        a,b=args[:2];events.append([1,a,b,0])
        read=lambda address:word(memory,base,address)
        write=lambda address,value:put(memory,base,address,value)
        if mul_count==0:
            if flags&1:write(owner+4*second_axis,read(owner+4*second_axis)^seed)
            if flags&2:write(output,seed^0x55aa0011)
            result=first
        else:
            if flags&4:
                write(owner+4*first_axis,read(owner+4*first_axis)^seed)
                write(owner+4*second_axis,read(owner+4*second_axis)^((seed<<1)|(seed>>31)))
            result=second
        mul_count+=1;return result
    def root(kind,result):
        def invoke(args,memory,base):
            events.append([kind,args[0],0,0])
            if flags&8:
                put(memory,base,owner,word(memory,base,owner)^seed)
                put(memory,base,output,seed^0x66778899)
            return result
        return invoke
    return dict(zip(bindings,[multiply,root(2,root0),root(3,root12)]))

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('name',NAMES)
def test_vector_math_against_original(vector_math_contract_native,vector_math_mips,sandbox,build_name,implementation,name):
    native=vector_math_contract_native;base,size=sandbox;which=NAMES.index(name)
    image=original_image(build_name);prototype=build_name.startswith('prototype')
    entry=(PROTO if prototype else RETAIL)[which];bindings=PROTO_HELPERS if prototype else RETAIL_HELPERS
    code=image['data'][entry-image['load']:entry-image['load']+SIZES[which]]
    first_axis=1 if which==2 else 0;second_axis=1 if which==1 else 2
    fn=getattr(native,name if implementation=='native_layout' else 'sf_'+name)
    fn.argtypes=[ctypes.c_void_p]*2 if implementation=='native_layout' else [ctypes.c_uint32]*2;fn.restype=ctypes.c_uint32
    native.sf_test_vector_math_configure.argtypes=[ctypes.c_uint32]*9;native.sf_test_vector_math_configure.restype=None
    native.sf_test_vector_math_event_count.argtypes=[];native.sf_test_vector_math_event_count.restype=ctypes.c_uint32
    native.sf_test_vector_math_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_vector_math_event.restype=ctypes.c_uint32
    dispatcher=native.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    rng=random.Random(name+'vector_alias_contract');seed_memory=bytearray(rng.randbytes(size))
    for index in range(1536):
        initial=seed_memory.copy();owner=base+0x200;output=owner+OFFSETS[index%len(OFFSETS)]
        for axis in range(4):put(initial,base,owner+4*axis,EDGES[(index//len(OFFSETS)+axis)%len(EDGES)])
        if index%9==0:put(initial,base,owner+4*first_axis,0);put(initial,base,owner+4*second_axis,0)
        first=EDGES[(index//3)%len(EDGES)];second=EDGES[(index//7)%len(EDGES)]
        root0=EDGES[(index//5)%len(EDGES)];root12=EDGES[(index//13)%len(EDGES)]
        seed=(EDGES[(index//11)%len(EDGES)]^index)&0xffffffff;flags=index%16
        events=[];registers=[];accesses=[]
        expected,after=vector_math_mips.execute(code,entry,[owner,output],initial.copy(),base,
            hooks=hook_set(bindings,events,which,owner,output,first,second,root0,root12,seed,flags),
            stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers,access_log=accesses)
        assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        assert [item for item in accesses if item[1]<base+size-0x400]==[
            ('read',owner+4*first_axis,4),('read',owner+4*second_axis,4),('write',output,4)]
        if which==0:
            x=word(initial,base,owner);z=word(initial,base,owner+8)
            assert events==[[2,(x*x+z*z)&0xffffffff,0,0]]
        else:
            assert [row[0] for row in events]==[1,1,3]
            assert events[0][1]==events[0][2]==word(initial,base,owner+4*first_axis)
            reloaded=word(initial,base,owner+4*second_axis)
            if flags&1:reloaded^=seed
            if flags&2 and output==owner+4*second_axis:reloaded=seed^0x55aa0011
            assert events[1][1]==events[1][2]==reloaded
            assert events[2][1]==(first+second)&0xffffffff
        ctypes.memmove(base,bytes(initial),size)
        native.sf_test_vector_math_configure(which,owner,output,first,second,root0,root12,seed,flags)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(RETAIL[which],2,(ctypes.c_uint32*2)(owner,output),ctypes.byref(result))==1
            actual=result.value
        else:actual=fn(owner,output)
        detail=(build_name,name,implementation,index,output-owner,flags)
        assert actual==expected==0,detail
        assert ctypes.string_at(base,size-0x400)==after[:size-0x400],detail
        count=native.sf_test_vector_math_event_count();assert count==len(events),detail
        assert [[native.sf_test_vector_math_event(i,j) for j in range(4)] for i in range(count)]==events,detail
        assert word(after,base,output)==(root0 if which==0 else root12),detail

def test_vector_math_dispatch_arity(vector_math_contract_native):
    fn=vector_math_contract_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0x12345678)
    for target in RETAIL:
        for argc in [0,1,2]:assert fn(target,argc,None,ctypes.byref(result))==-2
        assert result.value==0x12345678
    assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0
