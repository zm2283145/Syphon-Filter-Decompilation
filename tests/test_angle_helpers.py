"""Conditional comparisons with locally supplied, whole-file hash checked PS1 code.

The two numeric dependencies are explicit independent ABI probes. These tests
claim wrapper sequencing/aliases/widths/returns, not magnitude or atan accuracy.
"""
from pathlib import Path
import ctypes,functools,json,random,struct,sys
import pytest
HERE=Path(__file__).resolve().parent
REPO=HERE.parent
sys.path[:0]=[str(REPO/'tools'),str(REPO/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((REPO/'config/recovered_functions.json').read_text())
NAMES=['EGSGeometryFIX_VectorGetAngleFromXZPlane','EGSGeometry_VectorGetXZAngleFromZAxis']
RETAIL=[0x800e0c00,0x800e0d14];PROTO=[0x800da88c,0x800da9a0];SIZES=[84,64]
RETAIL_HELPERS=[0x800da15c,0x800ec124];PROTO_HELPERS=[0x800d3d40,0x800e5d74]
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

def hook(kind,events,owner,output,horizontal,status,angle,seed,flags):
    def invoke(args,memory,base):
        a,b=args[:2]
        row=[kind,a,b,0,0,0,0,0];events.append(row)
        read=lambda address:word(memory,base,address)
        write=lambda address,value:put(memory,base,address,value)
        if kind==1:
            row[3]=read(a);row[4]=read(a+8)
            if flags&1:write(owner+4,read(owner+4)^seed)
            if flags&2:write(output,seed^0x55aa0011)
            write(b,horizontal)
            return status
        if flags&4:
            write(owner,read(owner)^seed);write(owner+8,read(owner+8)^(seed<<1))
        if flags&8:write(output,seed^0x66778899)
        return angle
    return invoke

def canonical(row,base,size):
    row=list(row)
    if row[0]==1:
        assert base<=row[1]<base+size-0x400
        assert row[2]%4==0
        if base<=row[2]<base+size:
            assert row[2]==base+size-0x58
        row[2]='local'
    return row

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
@pytest.mark.parametrize('name',NAMES)
def test_angle_helpers_against_original(angle_contract_native,sandbox,build_name,implementation,name):
    native=angle_contract_native;base,size=sandbox
    image=original_image(build_name);prototype=build_name.startswith('prototype')
    addresses=PROTO if prototype else RETAIL;bindings=PROTO_HELPERS if prototype else RETAIL_HELPERS
    which=NAMES.index(name);entry=addresses[which]
    code=image['data'][entry-image['load']:entry-image['load']+SIZES[which]]
    fn=getattr(native,name if implementation=='native_layout' else 'sf_'+name)
    fn.argtypes=[ctypes.c_void_p]*2 if implementation=='native_layout' else [ctypes.c_uint32]*2;fn.restype=ctypes.c_uint32
    native.sf_test_angle_configure.argtypes=[ctypes.c_uint32]*7;native.sf_test_angle_configure.restype=None
    native.sf_test_angle_event_count.argtypes=[];native.sf_test_angle_event_count.restype=ctypes.c_uint32
    native.sf_test_angle_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_angle_event.restype=ctypes.c_size_t
    dispatcher=native.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    rng=random.Random(name+'angle_contract_edges')
    for index in range(1024):
        initial=bytearray(rng.randbytes(size));owner=base+0x200;output=owner+OFFSETS[index%len(OFFSETS)]
        for axis in range(4):put(initial,base,owner+axis*4,EDGES[(index//len(OFFSETS)+axis)%len(EDGES)])
        if index%9==0:put(initial,base,owner,0);put(initial,base,owner+8,0)
        horizontal=EDGES[(index//3)%len(EDGES)];status=EDGES[(index//7)%len(EDGES)]
        angle=EDGES[(index//5)%len(EDGES)];seed=(EDGES[(index//11)%len(EDGES)]^index)&0xffffffff;flags=index%16
        events=[];registers=[];accesses=[]
        hooks={a:hook(i+1,events,owner,output,horizontal,status,angle,seed,flags) for i,a in enumerate(bindings)}
        expected,after=execute(code,entry,[owner,output],initial.copy(),base,hooks=hooks,
            stack_pointer=base+size-0x40,global_pointer=image['gp'],registers_out=registers,access_log=accesses)
        assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        # Instruction accesses outside the private stack identify the exact
        # consumed input components, independent of test-hook reads/writes.
        state_accesses=[item for item in accesses if item[1]<base+size-0x400]
        wanted=[('read',owner+4,4),('write',output,4)] if which==0 else [('read',owner,4),('read',owner+8,4),('write',output,4)]
        assert state_accesses==wanted,(name,index,state_accesses)
        ctypes.memmove(base,bytes(initial),size)
        native.sf_test_angle_configure(owner,output,horizontal,status,angle,seed,flags)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(RETAIL[which],2,(ctypes.c_uint32*2)(owner,output),ctypes.byref(result))==1
            actual=result.value
        else:actual=fn(owner,output)
        detail=(build_name,name,implementation,index,output-owner,flags)
        assert actual==expected==0,detail
        assert ctypes.string_at(base,size-0x400)==after[:size-0x400],detail
        count=native.sf_test_angle_event_count();assert count==len(events)==(2 if which==0 else 1),detail
        actual_events=[[native.sf_test_angle_event(i,j) for j in range(8)] for i in range(count)]
        assert [canonical(row,base,size) for row in actual_events]==[canonical(row,base,size) for row in events],(detail,actual_events,events)
        assert word(after,base,output)==((-angle if which==0 else angle)&0xffffffff),detail

def test_angle_dispatch_arity(angle_contract_native):
    fn=angle_contract_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0x12345678)
    for target in RETAIL:
        for argc in [0,1,2]:assert fn(target,argc,None,ctypes.byref(result))==-2
        assert result.value==0x12345678
    assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0
