"""Original/native/guest/dispatch numeric return/trap/data-read comparisons.

External table data is loaded locally only after whole-EXE and view hashes.
No original lookup arrays or generated approximations of negative data.
"""
from pathlib import Path
import ctypes,functools,hashlib,itertools,json,math,random,struct,sys
import pytest
HERE=Path(__file__).resolve().parent
REPO=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tests')]
from compare_builds import exe_info
MANIFEST=json.loads((REPO/'config/recovered_functions.json').read_text())
NAMES=['EGSMathFIXMul','SquareRoot12'];IMPLEMENTATIONS=['native_layout','xport_bridge','xport_dispatch']
RETAIL=[0x800c6d4c,0x800eac44];PROTO=[0x800c1e10,0x800e4894];SIZES=[68,148]
TABLE_RETAIL=0x8010fdb8;TABLE_PROTO=0x80109750
POSITIVE_SHA='45ca1b7b619b33961c03c82243b8baf59fc50c49b4d7eefc94b76edbd417a5c8'
PREFIX_SHA='1a7e3a1dc06feed15f2281b1ee4cf79bbc90e896dada247c1014d820d449f48a'
INTMIN=-0x80000000;INTMAX=0x7fffffff
EDGES=[INTMIN,INTMIN+1,-1048576,-65536,-16384,-8193,-8192,-8191,-4097,-4096,-4095,-2049,-2048,-2047,
       -2,-1,0,1,2,2047,2048,2049,4095,4096,4097,8191,8192,8193,16384,65536,1048576,INTMAX-1,INTMAX]

@functools.lru_cache(None)
def original_image(build):
    path=REPO/'analysis'/build/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original input not supplied')
    image=exe_info(path)
    assert image['sha256']==MANIFEST['prototype_exe_sha256' if build.startswith('prototype') else 'retail_exe_sha256']
    return image

def invoke(native,which,implementation,a,b=0):
    fn=native.sf_test_numeric_invoke
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_int32,ctypes.c_int32,ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_uint32
    result=ctypes.c_uint32(0x12345678)
    trap=fn(which,IMPLEMENTATIONS.index(implementation),a,b,ctypes.byref(result))
    return trap,result.value

def bind(native,data,first=-320):
    storage=ctypes.create_string_buffer(data)
    native.sf_test_numeric_bind_view.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_uint32]
    native.sf_test_numeric_bind_view.restype=None
    native.sf_test_numeric_bind_view(storage,first,len(data)//2)
    # The external view stays owned while the C library retains its pointer,
    # including between tests; replacement occurs only after the new bind.
    native._sf_numeric_view_owner=storage
    native.sf_test_numeric_lookup_count.argtypes=[];native.sf_test_numeric_lookup_count.restype=ctypes.c_uint32
    native.sf_test_numeric_lookup_index.argtypes=[];native.sf_test_numeric_lookup_index.restype=ctypes.c_int32
    native.sf_test_numeric_reset_trace.argtypes=[];native.sf_test_numeric_reset_trace.restype=None
    return storage

def multiply_pairs():
    rng=random.Random('fixed_mul_independent_pairs')
    pairs=list(itertools.product(range(-32,33),repeat=2))+list(itertools.product(EDGES,repeat=2))
    pairs += [(rng.randrange(INTMIN,INTMAX+1),rng.randrange(INTMIN,INTMAX+1)) for _ in range(2048)]
    for odd in [1,3,5,7,127,1023,524287]:
        period=4096*odd
        pairs += [(INTMIN,period),(period,INTMIN),(-1073741824,period*2)] if period*2<=INTMAX else [(INTMIN,period),(period,INTMIN)]
    return pairs

def root_values():
    rng=random.Random('root12_full_width_inputs');values=set(range(-512,513))|set(EDGES)
    values.update(rng.randrange(INTMIN,INTMAX+1) for _ in range(2048))
    for bit in range(32):
        for delta in [-1,0,1]:
            for sign in [1,-1]:
                value=sign*((1<<bit)+delta)
                if INTMIN<=value<=INTMAX:values.add(value)
    # Every positive and negative normalized lookup index is selected at this
    # exponent; no original table entries are materialized into source.
    values.update(n<<22 for n in range(64,256))
    values.update(n<<22 for n in range(-256,-64))
    return sorted(values)

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('name',NAMES)
def test_numeric_against_original(numeric_native,numeric_mips,sandbox,build_name,implementation,name):
    native=numeric_native;base,size=sandbox;which=NAMES.index(name)
    image=original_image(build_name);prototype=build_name.startswith('prototype')
    entry=(PROTO if prototype else RETAIL)[which];table=TABLE_PROTO if prototype else TABLE_RETAIL
    code=image['data'][entry-image['load']:entry-image['load']+SIZES[which]]
    table_data=image['data'][table-image['load']-640:table-image['load']+384]
    assert hashlib.sha256(table_data[:640]).hexdigest()==PREFIX_SHA
    assert hashlib.sha256(table_data[640:]).hexdigest()==POSITIVE_SHA
    storage=bind(native,table_data);assert storage
    cases=multiply_pairs() if which==0 else [(value,0) for value in root_values()]
    memory_seed=bytearray(b'\x93'*size);traps=0;indices=set()
    for a,b in cases:
        memory=memory_seed.copy();registers=[];accesses=[];expected_trap=0;expected=None
        try:
            expected,_=numeric_mips.execute(code,entry,[a,b],memory,base,stack_pointer=base+size-0x40,
                global_pointer=image['gp'],registers_out=registers,access_log=accesses,
                data_regions={table-640:table_data})
        except numeric_mips.MipsArithmeticOverflow as exc:
            assert which==0 and exc.pc==entry+64
            expected_trap=12
        assert memory==memory_seed
        if not expected_trap:assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        native.sf_test_numeric_reset_trace()
        trap,result=invoke(native,which,implementation,a,b)
        detail=(build_name,name,implementation,a,b)
        assert trap==expected_trap,(detail,trap,expected_trap)
        assert result==(0x12345678 if trap else expected),(detail,result,expected)
        count=native.sf_test_numeric_lookup_count()
        if which==0:
            assert not accesses and count==0
            product=a*b;scaled=(abs(product)>>12)&0xffffffff
            assert (trap==12)==(product<0 and scaled==0x80000000),detail
            if not trap:assert result==((-scaled if product<0 else scaled)&0xffffffff)
        elif a in [0,-1]:assert not accesses and count==0 and result==0
        else:
            assert len(accesses)==count==1 and accesses[0][0]=='read' and accesses[0][2]==2
            index=(accesses[0][1]-table)//2
            assert -320<=index<=-129 or 0<=index<=191
            assert native.sf_test_numeric_lookup_index()==index
            indices.add(index)
        traps+=bool(trap)
    if which==0:assert traps>=16
    else:assert set(range(192))|set(range(-320,-128))<=indices
    print(build_name,name,implementation,{'cases':len(cases),'integer_overflows':traps,'lookup_indices':len(indices)})

@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_positive_root_table_mathematical_generator(numeric_native,implementation):
    # Independently derived: normalized n represents n*2^(24-even); the
    # mantissa table is floor(sqrt(n)*512)=isqrt(n*2^18), n64..255.
    data=struct.pack('<192h',*(math.isqrt(n<<18) for n in range(64,256)))
    assert hashlib.sha256(data).hexdigest()==POSITIVE_SHA
    storage=bind(numeric_native,data,0);assert storage
    for n in range(64,256):
        trap,result=invoke(numeric_native,1,implementation,n<<22)
        assert trap==0 and result==math.isqrt(n<<18)<<8
    # A positive-only mathematical view cannot justify neighboring negative
    # data. Missing prefix fails closed, preserving the test result carrier.
    assert invoke(numeric_native,1,implementation,INTMIN)==(0x100,0x12345678)
    assert invoke(numeric_native,1,implementation,-1)==(0,0)

@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_numeric_missing_view_fails_closed(numeric_native,implementation):
    storage=bind(numeric_native,b'',0);assert storage
    assert invoke(numeric_native,1,implementation,4096)==(0x100,0x12345678)
    assert invoke(numeric_native,1,implementation,0)==(0,0)

@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_fix_mul_independent_edges(numeric_native,implementation):
    for a,b,wanted_trap,wanted in [(4096,4096,0,4096),(-4096,4096,0,-4096),(-1,1,0,0),
        (-4095,1,0,0),(-4097,1,0,-1),(INTMIN,INTMIN,0,0),(INTMIN,-4096,0,INTMIN),
        (INTMIN,4096,12,None),(4096,INTMIN,12,None),(1073741824,-8192,12,None)]:
        trap,result=invoke(numeric_native,0,implementation,a,b)
        assert trap==wanted_trap
        assert result==(0x12345678 if trap else wanted&0xffffffff)
