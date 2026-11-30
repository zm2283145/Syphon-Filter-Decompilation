"""Real4-wrapper→FIXMul→SquareRoot12 chains, plus retained Root0 contract."""
import ctypes,hashlib,random,struct
import pytest
import test_numeric_dependencies as numeric_helpers

NAMES=['EGSMathFIX_VectorGetXZComponent','EGSMathINT_VectorGetXZComponent',
       'EGSMathFIX_VectorGetXYComponent','EGSMathFIX_VectorGetYZComponent']
RETAIL=[0x800da15c,0x800da108,0x800da214,0x800da2cc,0x800c6d4c,0x800eac44]
PROTO=[0x800d3d40,0x800d3cec,0x800d3df8,0x800d3eb0,0x800c1e10,0x800e4894]
SIZES=[100,84,100,100,68,148];OFFSETS=list(range(-16,36,4))
IMPLEMENTATIONS=numeric_helpers.IMPLEMENTATIONS

def put(memory,base,address,value):struct.pack_into('<I',memory,address-base,value&0xffffffff)
def word(memory,base,address):return struct.unpack_from('<I',memory,address-base)[0]
def invoke(native,which,implementation,input_vector,output):
    result=ctypes.c_uint32(0x12345678)
    fn=native.sf_test_combined_vector_invoke
    fn.argtypes=[ctypes.c_uint32]*4+[ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_uint32
    trap=fn(which,IMPLEMENTATIONS.index(implementation),input_vector,output,ctypes.byref(result))
    return trap,result.value

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('name',NAMES)
def test_combined_numeric_chain(numeric_native,numeric_mips,sandbox,build_name,implementation,name):
    native=numeric_native;base,size=sandbox;which=NAMES.index(name)
    image=numeric_helpers.original_image(build_name);prototype=build_name.startswith('prototype')
    addresses=PROTO if prototype else RETAIL;entry=addresses[which]
    table=numeric_helpers.TABLE_PROTO if prototype else numeric_helpers.TABLE_RETAIL
    root0_address=0x800e4554 if prototype else 0x800ea904
    regions={a:image['data'][a-image['load']:a-image['load']+n] for a,n in zip(addresses,SIZES)}
    data=image['data'][table-image['load']-640:table-image['load']+384]
    assert hashlib.sha256(data[:640]).hexdigest()==numeric_helpers.PREFIX_SHA
    assert hashlib.sha256(data[640:]).hexdigest()==numeric_helpers.POSITIVE_SHA
    storage=numeric_helpers.bind(native,data);assert storage
    native.sf_test_vector_math_configure.argtypes=[ctypes.c_uint32]*9;native.sf_test_vector_math_configure.restype=None
    native.sf_test_vector_math_event_count.argtypes=[];native.sf_test_vector_math_event_count.restype=ctypes.c_uint32
    native.sf_test_vector_math_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_vector_math_event.restype=ctypes.c_uint32
    rng=random.Random('real numeric chain '+name);initial_seed=bytearray(rng.randbytes(size))
    for case in range(768):
        initial=initial_seed.copy();owner=base+0x200;output=owner+OFFSETS[case%len(OFFSETS)]
        for axis in range(4):
            value=numeric_helpers.EDGES[(case//13+axis*7)%len(numeric_helpers.EDGES)] if case<384 else rng.getrandbits(32)
            put(initial,base,owner+axis*4,value)
        if case%31==0:
            for axis in range(3):put(initial,base,owner+axis*4,0)
        response=[0,1,0x7fffffff,0x80000000,0xffffffff,0x89abcdef][case%6]
        seed=case^0x9a123456;flags=8 if case&1 else 0;root0_events=[]
        def root0(args,memory,origin):
            root0_events.append([2,args[0],0,0])
            if flags&8:
                put(memory,origin,owner,word(memory,origin,owner)^seed)
                put(memory,origin,output,seed^0x66778899)
            return response
        memory=initial.copy();accesses=[];registers=[];calls=[]
        expected,_=numeric_mips.execute(regions[entry],entry,[owner,output],memory,base,
            code_regions=regions,hooks={root0_address:root0},data_regions={table-640:data},
            stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers,
            access_log=accesses,call_trace=calls,max_steps=1024)
        assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        assert [a for a,_ in calls]==([root0_address] if which==1 else [addresses[4],addresses[4],addresses[5]])
        indices=[(a-table)//2 for operation,a,width in accesses if operation=='read' and table-640<=a<table+384]
        assert len(indices)<=1
        ctypes.memmove(base,bytes(initial),size)
        native.sf_test_numeric_reset_trace()
        native.sf_test_vector_math_configure(0,owner,output,0,0,response,0,seed,flags)
        trap,result=invoke(native,which,implementation,owner,output)
        detail=(build_name,name,implementation,case,output-owner)
        assert trap==0 and result==expected==0,detail
        assert ctypes.string_at(base,size-0x400)==memory[:size-0x400],detail
        assert native.sf_test_numeric_lookup_count()==len(indices),detail
        if indices:assert native.sf_test_numeric_lookup_index()==indices[0],detail
        assert native.sf_test_vector_math_event_count()==len(root0_events),detail
        assert [[native.sf_test_vector_math_event(i,j) for j in range(4)] for i in range(len(root0_events))]==root0_events,detail

def test_production_square_root0_alias_routing(numeric_native,sandbox):
    native=numeric_native;base,_=sandbox
    native.sf_test_vector_math_configure.argtypes=[ctypes.c_uint32]*9
    native.sf_test_vector_math_configure(0,base+0x200,base+0x300,0,0,0x89abcdef,0,0,0)
    root0=native.sf_SquareRoot0;root0.argtypes=[ctypes.c_int32];root0.restype=ctypes.c_uint32
    assert root0(-1234567)==0x89abcdef
    native.sf_test_vector_math_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_vector_math_event.restype=ctypes.c_uint32
    assert [native.sf_test_vector_math_event(0,i) for i in range(4)]==[2,(-1234567)&0xffffffff,0,0]

def test_production_view_binding_fails_closed(numeric_native):
    native=numeric_native;native.sf_numeric_bind_square_root12_view.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_uint32]
    native.sf_numeric_bind_square_root12_view.restype=ctypes.c_uint32
    data=ctypes.create_string_buffer(1024);pointer=ctypes.addressof(data)
    for binding in [(None,0,192),(pointer,-321,512),(pointer,192,1),(pointer,0,513),(pointer,191,2),(pointer,0,0),(pointer+1,0,192)]:
        assert native.sf_numeric_bind_square_root12_view(pointer,0,192)==1
        assert native.sf_numeric_bind_square_root12_view(*binding)==0
        assert numeric_helpers.invoke(native,1,'native_layout',4096)==(0x100,0x12345678)
    native.sf_numeric_unbind_square_root12_view.argtypes=[];native.sf_numeric_unbind_square_root12_view.restype=None
    native.sf_numeric_unbind_square_root12_view()
    assert numeric_helpers.invoke(native,1,'xport_dispatch',4096)==(0x100,0x12345678)

@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_real_wrapper_missing_prefix_preserves_output(numeric_native,sandbox,implementation):
    native=numeric_native;base,_=sandbox
    native.sf_numeric_unbind_square_root12_view.argtypes=[];native.sf_numeric_unbind_square_root12_view.restype=None
    native.sf_numeric_unbind_square_root12_view()
    (ctypes.c_uint32*4).from_address(base+0x200)[:]=[4096,0,0,0x12345678]
    ctypes.c_uint32.from_address(base+0x300).value=0x55aa66bb
    assert invoke(native,0,implementation,base+0x200,base+0x300)==(0x100,0x12345678)
    assert ctypes.c_uint32.from_address(base+0x300).value==0x55aa66bb
