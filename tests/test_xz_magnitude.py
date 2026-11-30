"""Original/native/guest32/dispatch XZ wrapper contract, honest math hooks.

Multiplication and square-root algorithms are not reimplemented or claimed by
these tests. Each independently supplied return may have any signed32 pattern.
"""
from pathlib import Path
import ctypes,functools,json,random,struct,sys
import pytest
HERE=Path(__file__).resolve().parent
REPO=next(p for p in [HERE,*HERE.parents] if (p/'config/recovered_functions.json').is_file())
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((REPO/'config/recovered_functions.json').read_text())
NAME='EGSMathFIX_VectorGetXZComponent'
RETAIL=0x800da15c;PROTO=0x800d3d40;SIZE=100
RETAIL_HELPERS=[0x800c6d4c,0x800eac44];PROTO_HELPERS=[0x800c1e10,0x800e4894]
EDGES=[0,1,2,0x7fffffff,0x80000000,0xffffffff,0x12345678]
OFFSETS=list(range(-16,36,4))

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

def hooks(bindings,events,owner,output,first,second,root,seed,flags):
    mul_count=0
    def multiply(args,memory,base):
        nonlocal mul_count
        a,b=args[:2];events.append([1,a,b,0])
        read=lambda address:word(memory,base,address)
        write=lambda address,value:put(memory,base,address,value)
        if mul_count==0:
            if flags&1:write(owner+8,read(owner+8)^seed)
            if flags&2:write(output,seed^0x55aa0011)
            value=first
        else:
            if flags&4:
                write(owner,read(owner)^seed)
                write(owner+8,read(owner+8)^((seed<<1)|(seed>>31)))
            value=second
        mul_count+=1
        return value
    def square_root(args,memory,base):
        events.append([2,args[0],0,0])
        if flags&8:
            put(memory,base,owner+8,word(memory,base,owner+8)^seed)
            put(memory,base,output,seed^0x66778899)
        return root
    return dict(zip(bindings,[multiply,square_root]))

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_xz_magnitude_against_original(xz_contract_native,sandbox,build_name,implementation):
    native=xz_contract_native;base,size=sandbox
    image=original_image(build_name);prototype=build_name.startswith('prototype')
    entry=PROTO if prototype else RETAIL;bindings=PROTO_HELPERS if prototype else RETAIL_HELPERS
    code=image['data'][entry-image['load']:entry-image['load']+SIZE]
    fn=getattr(native,NAME if implementation=='native_layout' else 'sf_'+NAME)
    fn.argtypes=[ctypes.c_void_p]*2 if implementation=='native_layout' else [ctypes.c_uint32]*2;fn.restype=ctypes.c_uint32
    native.sf_test_xz_configure.argtypes=[ctypes.c_uint32]*7;native.sf_test_xz_configure.restype=None
    native.sf_test_xz_event_count.argtypes=[];native.sf_test_xz_event_count.restype=ctypes.c_uint32
    native.sf_test_xz_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_xz_event.restype=ctypes.c_uint32
    dispatcher=native.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    rng=random.Random('xz_magnitude_independent_contract_edges')
    for index in range(1536):
        initial=bytearray(rng.randbytes(size));owner=base+0x200;output=owner+OFFSETS[index%len(OFFSETS)]
        for axis in range(4):put(initial,base,owner+axis*4,EDGES[(index//len(OFFSETS)+axis)%len(EDGES)])
        if index%9==0:put(initial,base,owner,0);put(initial,base,owner+8,0)
        first=EDGES[(index//3)%len(EDGES)];second=EDGES[(index//7)%len(EDGES)]
        root=EDGES[(index//5)%len(EDGES)];seed=(EDGES[(index//11)%len(EDGES)]^index)&0xffffffff;flags=index%16
        events=[];registers=[];accesses=[]
        expected,after=execute(code,entry,[owner,output],initial.copy(),base,
            hooks=hooks(bindings,events,owner,output,first,second,root,seed,flags),
            stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers,access_log=accesses)
        assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        # Hook accesses deliberately bypass the instruction access logger;
        # this checks only real wrapper instructions, including exact widths.
        assert [item for item in accesses if item[1]<base+size-0x400]==[
            ('read',owner,4),('read',owner+8,4),('write',output,4)]
        assert [row[0] for row in events]==[1,1,2]
        assert events[0][1]==events[0][2]==word(initial,base,owner)
        reloaded_z=word(initial,base,owner+8)
        if flags&1:reloaded_z^=seed
        if flags&2 and output==owner+8:reloaded_z=seed^0x55aa0011
        assert events[1][1]==events[1][2]==reloaded_z
        assert events[2][1]==(first+second)&0xffffffff
        ctypes.memmove(base,bytes(initial),size)
        native.sf_test_xz_configure(owner,output,first,second,root,seed,flags)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(RETAIL,2,(ctypes.c_uint32*2)(owner,output),ctypes.byref(result))==1
            actual=result.value
        else:actual=fn(owner,output)
        detail=(build_name,implementation,index,output-owner,flags)
        assert actual==expected==0,detail
        assert ctypes.string_at(base,size-0x400)==after[:size-0x400],detail
        assert native.sf_test_xz_event_count()==len(events)==3,detail
        actual_events=[[native.sf_test_xz_event(i,j) for j in range(4)] for i in range(3)]
        assert actual_events==events,(detail,actual_events,events)
        assert word(after,base,output)==root,detail

def test_xz_dispatch_arity(xz_contract_native):
    fn=xz_contract_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0x12345678)
    for argc in [0,1,2]:assert fn(RETAIL,argc,None,ctypes.byref(result))==-2
    assert result.value==0x12345678
    assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0
