"""Merge-ready shared-fixture comparisons for the two void helpers and modulus.

Requires scalar_native/scalar_modulus_contract_native/scalar_mips plus the
existing shared sandbox fixture. No fixture implementations or originals copied.
"""
from pathlib import Path
import ctypes,functools,itertools,json,random,struct,sys
import pytest
HERE=Path(__file__).resolve().parent
REPO=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tests')]
from compare_builds import exe_info
MANIFEST=json.loads((REPO/'config/recovered_functions.json').read_text())
NAMES=['EGSMath_ValueModulus','CameraWrapAngle','CameraUnwrapAngleNear']
RETAIL=[0x800d92f0,0x80019630,0x800196ac];PROTO=[0x800d2e08,0x80019270,0x800192ec];SIZES=[132,124,56]
IMPLEMENTATIONS=['native_layout','xport_bridge','xport_dispatch']
INTMIN=-0x80000000;INTMAX=0x7fffffff
EDGES=[INTMIN,INTMIN+1,-1048576,-8193,-8192,-8191,-4097,-4096,-4095,-2049,-2048,-2047,-2,-1,
       0,1,2,2047,2048,2049,4095,4096,4097,8191,8192,8193,1048576,INTMAX-1,INTMAX]
# Independent authored examples: value,period,trap,return,output before return/trap.
CORNERS=[(7,3,0,0,1),(-7,3,0,0,-1),(-1,3,0,0,2),(-3,3,0,0,0),(-4,3,0,0,-1),
 (6,3,0,0,0),(3,3,0,0,0),(0,3,0,0,0),(7,0,0,1,7),(INTMIN,0,0,1,INTMIN),
 (7,-3,0,0,1),(-7,-3,0,0,-1),(-1,-3,0,0,-1),(-3,-3,0,0,0),(INTMAX,1,0,0,0),
 (INTMIN,1,0,0,0),(INTMIN,-1,0,0,0),(INTMIN+1,-1,6,None,INTMIN),(INTMAX,-1,6,None,INTMIN),
 (0,-1,0,0,0),(INTMIN,INTMIN,0,0,0),(INTMAX,INTMIN,0,0,-1),(-1,INTMIN,0,0,INTMAX),
 (1,INTMIN,0,0,INTMIN+1),(INTMIN,INTMAX,0,0,-1),(1,-2147483647,0,0,-1)]

@functools.lru_cache(None)
def original_image(build):
    path=REPO/'analysis'/build/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original input not supplied')
    image=exe_info(path)
    assert image['sha256']==MANIFEST['prototype_exe_sha256' if build.startswith('prototype') else 'retail_exe_sha256']
    return image

def word(memory,offset):return struct.unpack_from('<I',memory,offset)[0]
def signed(value):return (value&0x7fffffff)-(value&0x80000000)

def invoke(native,which,implementation,first,second,output):
    fn=native.sf_test_scalar_invoke
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_int32,ctypes.c_int32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32)]
    fn.restype=ctypes.c_uint32
    result=ctypes.c_uint32(0x12345678)
    trap=fn(which,IMPLEMENTATIONS.index(implementation),first,second,output,ctypes.byref(result))
    return trap,result.value

def pairs_for(which):
    rng=random.Random('scalar_pairs_'+str(which))
    if which==0:
        return [(a,b) for a,b,*_ in CORNERS]+list(itertools.product(range(-12,13),range(-6,7)))+list(itertools.product(EDGES,EDGES))+[(rng.randrange(INTMIN,INTMAX+1),rng.randrange(INTMIN,INTMAX+1)) for _ in range(256)]
    if which==1:return [(v,0) for v in EDGES+[rng.randrange(INTMIN,INTMAX+1) for _ in range(128)]]
    return list(itertools.product(EDGES,EDGES))+[(rng.randrange(INTMIN,INTMAX+1),rng.randrange(INTMIN,INTMAX+1)) for _ in range(512)]

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
@pytest.mark.parametrize('name',NAMES)
def test_scalar_arithmetic_against_original(scalar_native,scalar_mips,sandbox,build_name,implementation,name):
    native=scalar_native;base,size=sandbox;which=NAMES.index(name)
    image=original_image(build_name);addresses=PROTO if build_name.startswith('prototype') else RETAIL
    regions={a:image['data'][a-image['load']:a-image['load']+n] for a,n in zip(addresses,SIZES)}
    entry=addresses[which]
    rng=random.Random(name+'full_state');seed=bytearray(rng.randbytes(size));traps=0;checked=0
    for (first,second),offset in itertools.product(pairs_for(which),[0x200,0x204,0x208,0x23c]):
        initial=seed.copy();memory=initial.copy();registers=[];trace=[];accesses=[]
        arguments=[first,base+offset] if which==1 else [first,second,base+offset]
        expected_trap=0;expected_result=None
        try:
            expected_result,_=scalar_mips.execute(regions[entry],entry,arguments,memory,base,
                code_regions=regions,stack_pointer=base+size-0x40,global_pointer=image['gp'],
                registers_out=registers,call_trace=trace,access_log=accesses)
        except scalar_mips.MipsBreak as exc:
            assert which==0 and exc.code==6 and exc.subcode==0 and exc.raw_code==0x1800
            expected_trap=6
        if not expected_trap:assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        if which==1:
            call_needed=first!=INTMIN and abs(first)>4096
            assert [t[0] for t in trace]==([addresses[0]] if call_needed else [])
            if first==INTMIN:assert word(memory,offset)==0x80001000
        ctypes.memmove(base,bytes(initial),size)
        trap,result=invoke(native,which,implementation,first,second,base+offset)
        detail=(build_name,name,implementation,first,second,offset)
        assert trap==expected_trap,(detail,trap,expected_trap)
        assert ctypes.string_at(base,size-0x400)==memory[:size-0x400],detail
        if trap:assert result==0x12345678,detail;traps+=1
        elif which==0:assert result==expected_result,detail
        else:
            # Dispatch writes its own deterministic zero carrier for void APIs;
            # the original incidental v0 is deliberately not treated as a result.
            assert result==(0 if implementation=='xport_dispatch' else 0x12345678),detail
        state_accesses=[item for item in accesses if item[1]<base+size-0x400]
        assert state_accesses and all(a==base+offset and width==4 for _,a,width in state_accesses),detail
        if which in [1,2]:assert state_accesses==[('write',base+offset,4)],detail
        checked+=1
    assert (traps>0)==(which==0)
    print(name,build_name,implementation,{'checked':checked,'observed_BREAK6':traps})

@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_modulus_independent_arithmetic_examples(scalar_native,sandbox,implementation):
    base,size=sandbox
    for first,period,wanted_trap,wanted_return,wanted_output in CORNERS:
        ctypes.memset(base,0x91,size)
        trap,result=invoke(scalar_native,0,implementation,first,period,base+0x200)
        assert trap==wanted_trap,(first,period,implementation)
        assert ctypes.c_uint32.from_address(base+0x200).value==wanted_output&0xffffffff
        assert result==(0x12345678 if trap else wanted_return)

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_normalize_retained_modulus_contract(scalar_modulus_contract_native,scalar_mips,sandbox,build_name,implementation):
    native=scalar_modulus_contract_native;base,size=sandbox
    image=original_image(build_name);addresses=PROTO if build_name.startswith('prototype') else RETAIL;entry=addresses[1]
    code=image['data'][entry-image['load']:entry-image['load']+124]
    native.sf_test_modulus_contract_configure.argtypes=[ctypes.c_uint32]*2
    native.sf_test_modulus_contract_configure.restype=None
    native.sf_test_modulus_contract_count.argtypes=[];native.sf_test_modulus_contract_count.restype=ctypes.c_uint32
    native.sf_test_modulus_contract_argument.argtypes=[ctypes.c_uint32];native.sf_test_modulus_contract_argument.restype=ctypes.c_size_t
    probes=[INTMIN,-4097,-2049,-2048,0,2048,2049,4097,INTMAX]
    rng=random.Random('normalized_argument_home');seed=bytearray(rng.randbytes(size));checked=0
    values=EDGES+[rng.randrange(INTMIN,INTMAX+1) for _ in range(64)]
    for value,substitute,offset in itertools.product(values,probes,[0x200,0x204,0x208,0x23c]):
        status=[0,1,0x100,0x80000000,0xffffffff][checked%5]
        initial=seed.copy();memory=initial.copy();events=[];registers=[]
        def hook(args,mem,mem_base):
            a,b,c=args[:3];events.append((a,b,c))
            assert c==base+size-0x40
            struct.pack_into('<I',mem,c-mem_base,substitute&0xffffffff)
            return status
        scalar_mips.execute(code,entry,[value,base+offset],memory,base,hooks={addresses[0]:hook},
            stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers)
        assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        ctypes.memmove(base,bytes(initial),size)
        native.sf_test_modulus_contract_configure(substitute,status)
        trap,result=invoke(native,1,implementation,value,0,base+offset)
        detail=(build_name,implementation,value,substitute,offset,status)
        assert trap==0 and result==(0 if implementation=='xport_dispatch' else 0x12345678),detail
        assert ctypes.string_at(base,size-0x400)==memory[:size-0x400],detail
        calls=native.sf_test_modulus_contract_count();assert calls==len(events),detail
        if calls:
            assert calls==1 and events[0][:2]==(value&0xffffffff,4096)
            assert [native.sf_test_modulus_contract_argument(i) for i in [0,1]]==[value&0xffffffff,4096]
            home=native.sf_test_modulus_contract_argument(2)
            assert home%4==0 and not base<=home<base+size
        if value==INTMIN:assert not calls and word(memory,offset)==0x80001000
        checked+=1
    print(build_name,implementation,{'retained_normalize_contract_cases':checked})

def test_scalar_dispatch_arity(scalar_native):
    fn=scalar_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0x12345678)
    for target,arity in zip(RETAIL,[3,2,3]):
        for argc in range(arity+1):assert fn(target,argc,None,ctypes.byref(result))==-arity
        assert result.value==0x12345678
    assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0
