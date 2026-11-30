"""Direct reverse-wrapper contract using existing setter SDK support only.

ApplyTransposeMatrixLV remains an explicit unverified numeric SDK boundary.
No copied fixture implementation, support modifications, or original bytes.
"""
from pathlib import Path
import ctypes,functools,itertools,json,random,struct,sys
import pytest
HERE=Path(__file__).resolve().parent
REPO=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((REPO/'config/recovered_functions.json').read_text())
NAME='EGSGeometry_ReverseTransformVector'
RETAIL=0x800e2338;PROTO=0x800dbec0;SIZE=40
SDK_RETAIL=0x800ec68c;SDK_PROTO=0x800e62dc
OFFSETS=[0,4,8,12,16,20,24,28,0x80]
CONTRACTS=[(0,0),(0,1),(0,0x7fffffff),(0,0x80000000),(0,0xffffffff),(0,0x12345678),
           (2,0x89abcdef),(32,0x87654321),(128,0),(130,1),(160,0xffffffff)]
IMPLEMENTATIONS=['native_layout','xport_bridge','xport_dispatch']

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

def configure(native,owner,packet,seed,flags,response):
    native.sf_test_setters_configure.argtypes=[ctypes.c_uint32]*6;native.sf_test_setters_configure.restype=None
    native.sf_test_setters_event_count.argtypes=[];native.sf_test_setters_event_count.restype=ctypes.c_uint32
    native.sf_test_setters_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_setters_event.restype=ctypes.c_size_t
    native.sf_test_setters_configure(owner,packet,0,seed,flags,response)

def invoke(native,implementation,input_vector,matrix,output,guest_arguments=None):
    # Native pointers are64bit host values; the guest wrapper's first two
    # parameters retain its existing signed32 ABI while preserving their bits.
    args=guest_arguments or (input_vector,matrix,output)
    if implementation=='xport_dispatch':
        fn=native.sf_recovered_callbacks
        fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
        fn.restype=ctypes.c_int32
        result=ctypes.c_uint32(0xdeadbeef)
        assert fn(RETAIL,3,(ctypes.c_uint32*3)(*args),ctypes.byref(result))==1
        return result.value
    fn=getattr(native,NAME if implementation=='native_layout' else 'sf_'+NAME)
    fn.argtypes=[ctypes.c_void_p]*3 if implementation=='native_layout' else [ctypes.c_int32,ctypes.c_int32,ctypes.c_uint32]
    fn.restype=ctypes.c_int32
    return fn(input_vector,matrix,output) if implementation=='native_layout' else fn(*args)

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_reverse_transform_against_original(setters_math_contract_native,sandbox,build_name,implementation):
    native=setters_math_contract_native;base,size=sandbox
    image=original_image(build_name);prototype=build_name.startswith('prototype')
    entry=PROTO if prototype else RETAIL;sdk=SDK_PROTO if prototype else SDK_RETAIL
    code=image['data'][entry-image['load']:entry-image['load']+SIZE]
    rng=random.Random('reverse_wrapper_aliases');seed_memory=bytearray(rng.randbytes(size));checked=0
    # The existing SDK probe snapshots8 matrix words and exactlyXYZ before
    # writing XYZ. This hook models that explicit test contract, not SDK math.
    for input_offset,matrix_offset,output_offset in itertools.product(OFFSETS,repeat=3):
        input_vector=base+0x200+input_offset;matrix=base+0x200+matrix_offset;output=base+0x200+output_offset
        for flags,response in CONTRACTS:
            initial=seed_memory.copy();memory=initial.copy();events=[];registers=[];accesses=[]
            seed=(0x91234567^checked)&0xffffffff;packet=base+0x1800
            def hook(args,mem,origin):
                m,v,o=args[:3]
                xyz=[word(mem,origin,v+4*i) for i in range(3)]
                matrix_words=[word(mem,origin,m+4*i) for i in range(8)]
                events.append([2,m,v,o,*xyz,*matrix_words,0])
                x,y,z=xyz
                result=[x+2*y-3*z+matrix_words[0],5*x-y+z+matrix_words[1],x+7*y+z+matrix_words[2]]
                if flags&32:result[0]=result[2]=0
                for i,value in enumerate(result):put(mem,origin,o+4*i,value)
                if flags&2:put(mem,origin,packet+0x24,word(mem,origin,packet+0x24)+1)
                return o if flags&128 else response
            expected,_=execute(code,entry,[input_vector,matrix,output],memory,base,hooks={sdk:hook},
                stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers,access_log=accesses)
            assert accesses==[('write',base+size-0x48,4),('read',base+size-0x48,4)]
            assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
            assert len(events)==1 and events[0][1:4]==[matrix,input_vector,output]
            assert word(memory,base,output+12)==word(initial,base,output+12)
            ctypes.memmove(base,bytes(initial),size)
            configure(native,base+0x1000,packet,seed,flags,response)
            actual=invoke(native,implementation,input_vector,matrix,output)
            detail=(build_name,implementation,input_offset,matrix_offset,output_offset,flags,response)
            assert actual==expected==0,detail
            assert ctypes.string_at(base,size-0x400)==memory[:size-0x400],detail
            assert native.sf_test_setters_event_count()==1,detail
            assert [[native.sf_test_setters_event(0,j) for j in range(16)]]==events,detail
            assert ctypes.c_uint32.from_address(output+12).value==word(initial,base,output+12),detail
            checked+=1
    assert checked==8019

@pytest.mark.parametrize('implementation',IMPLEMENTATIONS)
def test_reverse_transform_high_pointer_output_token(setters_math_contract_native,sandbox,implementation):
    native=setters_math_contract_native;base,_=sandbox
    native.sf_test_setters_high_buffer.argtypes=[];native.sf_test_setters_high_buffer.restype=ctypes.c_size_t
    native.sf_draft_guest_address.argtypes=[ctypes.c_void_p];native.sf_draft_guest_address.restype=ctypes.c_uint32
    native.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];native.sf_draft_guest_ptr.restype=ctypes.c_void_p
    high=native.sf_test_setters_high_buffer()
    if high<=0xffffffff:pytest.skip('This fixture requires a high native-owned buffer')
    matrix=high;input_vector=high+0x10000;output=high+0x10100
    tokens=[native.sf_draft_guest_address(p) for p in [input_vector,matrix,output]]
    assert tokens[2]!=output and native.sf_draft_guest_ptr(tokens[2])==output
    for offset in [0,4,8,12,28]:assert native.sf_draft_guest_ptr(tokens[2]+offset)==output+offset
    matrix_words=[0xffffffff,2,0x80000000,0x12345678,5,6,7,8]
    vector=[3,0x80000000,7,0xa5a5a5a5];padding=0x1234abcd
    def reset():
        (ctypes.c_uint32*8).from_address(matrix)[:]=matrix_words
        (ctypes.c_uint32*4).from_address(input_vector)[:]=vector
        (ctypes.c_uint32*4).from_address(output)[:]=[0xeeeeeeee]*3+[padding]
        configure(native,base+0x1000,base+0x1800,0,128,0x89abcdef)
    reset()
    sdk=native.sf_ApplyTransposeMatrixLV;sdk.argtypes=[ctypes.c_uint32]*3;sdk.restype=ctypes.c_uint32
    assert sdk(tokens[1],tokens[0],tokens[2])==tokens[2]
    expected=ctypes.string_at(output,16)
    reset()
    assert invoke(native,implementation,input_vector,matrix,output,tokens)==0
    assert native.sf_test_setters_event_count()==1
    assert [native.sf_test_setters_event(0,j) for j in [1,2,3]]==[matrix,input_vector,output]
    assert ctypes.string_at(output,16)==expected
    assert ctypes.c_uint32.from_address(output+12).value==padding
    assert list((ctypes.c_uint32*8).from_address(matrix))==matrix_words
    assert list((ctypes.c_uint32*4).from_address(input_vector))==vector

def test_reverse_transform_dispatch_arity(setters_math_contract_native):
    fn=setters_math_contract_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0x12345678)
    for argc in [0,1,2,3]:assert fn(RETAIL,argc,None,ctypes.byref(result))==-3
    assert result.value==0x12345678
