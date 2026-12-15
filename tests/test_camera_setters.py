"""Pytest-ready original/native/guest32/dispatch setter contract comparisons.

Math/SDK boundaries are deliberately adversarial probes. The reverse-vector
wrapper and196E4 execute real code. These tests reuse the shared sandbox
fixture through private conftest; no fixture or original data is copied.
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
SETTERS=['CameraMoveSetVectorClamped','CameraMoveSetAngleClamped','CameraMoveSetAngleFromDirection']
RETAIL=[0x8001902c,0x800191f0,0x800193ec,0x800196e4,0x800e2338]
PROTO=[0x80018c6c,0x80018e30,0x8001902c,0x80019324,0x800dbec0]
SIZES=[452,508,356,132,40]
RETAIL_HELPERS=[0x800dbbd4,0x800ec68c,0x800e0c00,0x800e0d14,0x80019630,0x800196ac]
PROTO_HELPERS=[0x800d57f4,0x800e62dc,0x800da88c,0x800da9a0,0x80019270,0x800192ec]
EDGES=[0,1,2,0x7fffffff,0x80000000,0xffffffff,0x12345678]
MASKS=[(0,0,0),(1,0,0),(0,1,0),(0,0,1),(1,1,1),(2,1,0),(0xffffffff,0,1)]
OFFSETS=[0x400,-0x2c,-0x28,-0x20,-0x1c,-0x10,*range(0,0x124,4),0x128,0x12c,0x130,0x134]

@functools.lru_cache(None)
def original_image(build):
    path=REPO/'analysis'/build/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original input not supplied')
    image=exe_info(path)
    assert image['sha256']==MANIFEST['prototype_exe_sha256' if build.startswith('prototype') else 'retail_exe_sha256']
    return image

def word(memory,base,address):
    if not base<=address<=base+len(memory)-4:raise ValueError('Authored helper access outside mapped data')
    if address&3:raise ValueError('Authored helper unaligned guest word access')
    return struct.unpack_from('<I',memory,address-base)[0]
def put(memory,base,address,value,width=4):
    if not base<=address<=base+len(memory)-width:raise ValueError('Authored helper access outside mapped data')
    memory[address-base:address-base+width]=(value&((1<<(8*width))-1)).to_bytes(width,'little')

def canonical(row,base,size):
    row=list(row)
    pointers={1:[3],2:[1,2,3],3:[1,2],4:[1,2],5:[2],6:[3]}[row[0]]
    for index in pointers:
        value=row[index]
        row[index]=value if base<=value<base+size-0x400 else 'local'
    return row

def original_hook(kind,events,owner,packet,replacement,seed,flags,response):
    def invoke(args,memory,base):
        a,b,c=args[:3]
        row=[0]*16;row[:4]=[kind,a,b,c if kind in [1,2,6] else 0]
        if kind in [3,4,5]:row[3]=0
        events.append(row)
        read=lambda address:word(memory,base,address)
        write=lambda address,value,width=4:put(memory,base,address,value,width)
        if kind==1:
            for i in range(8):write(c+4*i,0x11000000^a^seed^(0x01010101*i))
            if flags&1:write(packet+0x20,read(packet+0x20)+1)
        elif kind==2:
            x,y,z=[read(b+4*i) for i in range(3)]
            m=[read(a+4*i) for i in range(8)]
            row[4:7]=[x,y,z];row[7:15]=m
            out=[x+2*y-3*z+m[0],5*x-y+z+m[1],x+7*y+z+m[2]]
            if flags&32:out[0]=out[2]=0
            for i,v in enumerate(out):write(c+4*i,v)
            if flags&2:write(packet+0x24,read(packet+0x24)+1)
        elif kind==3:
            x,y,z=[read(a+4*i) for i in range(3)];row[4:7]=[x,y,z]
            write(b,x+3*y+7*z+seed)
            if flags&4:write(owner+0x13c,replacement)
        elif kind==4:
            x,z=read(a),read(a+8);row[4]=x;row[6]=z
            write(b,5*x-2*z+seed)
        elif kind==5:
            write(b,((a<<3)|(a>>29))^0x13243546^seed)
            if flags&8:write(packet+0x24,read(packet+0x24)+1)
        else:
            write(c,a-b+0x12456789+seed)
            if flags&16:write(packet+0x2c,seed&1,1)
        return response
    return invoke

def initial_case(name,index,base,size,rng):
    owner=base+0x200
    offset=OFFSETS[index%len(OFFSETS)] if index<768 else [0x134,0x130,0x12c,0x38][index%4]
    packet=owner+offset
    masks=list(MASKS[(index//len(OFFSETS))%len(MASKS)])
    frame=(index//7)%2;reference=(index//11)%2
    flags=[0,1,2,4,8,16,32,3,12,24,63][index%11]
    if index>=768:
        reference=1
        if name=='CameraMoveSetVectorClamped':frame=0
        if name=='CameraMoveSetAngleFromDirection' and offset in [0x134,0x130,0x12c]:
            masks[(0x13c-offset-8)//4]=0
    memory=bytearray(rng.randbytes(size))
    for i in range(3):
        put(memory,base,packet+8+4*i,EDGES[(index+i)%7])
        put(memory,base,owner+0x9c+4*i,EDGES[(index+i+2)%7])
        put(memory,base,owner+0xac+4*i,EDGES[(index+i+4)%7])
        put(memory,base,packet+0x1c+4*i,masks[i])
    if index%9==0:
        put(memory,base,packet+8,0);put(memory,base,packet+16,0)
    put(memory,base,packet+20,EDGES[(index+3)%7])
    put(memory,base,packet+0x2c,[0,1,2,255][index%4],1)
    put(memory,base,owner+4,1 if name=='CameraMoveSetVectorClamped' else 2)
    put(memory,base,owner+0x13c,base+0x1800 if reference else 0)
    put(memory,base,owner+0x140,base+0x1900 if frame else 0)
    put(memory,base,base+0x1900,0x12340000+(index&0xffff))
    for at in [0x1800,0x1840,0x1a00,0x1a40]:
        for i in range(3):put(memory,base,base+at+4*i,0x12340000^(at<<4)^i)
    if index>=768 and offset in [0x134,0x130,0x12c]:
        axis=(0x13c-offset-8)//4
        put(memory,base,base+0x1800+axis*4,0xffffffc0)
        put(memory,base,base+0x1a00+axis*4,0xffffffc0)
    seed=EDGES[(index//3)%7]^index
    response=[0,1,0x100,0x101,0x80000000,0xffffffff][index%6]
    return memory,owner,packet,base+0x1a00,seed,flags,response

@pytest.mark.parametrize('build_name',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
@pytest.mark.parametrize('name',SETTERS)
def test_setters_against_original(setters_math_contract_native,sandbox,build_name,implementation,name):
    native=setters_math_contract_native;base,size=sandbox
    image=original_image(build_name);prototype=build_name.startswith('prototype')
    addresses=PROTO if prototype else RETAIL;bindings=PROTO_HELPERS if prototype else RETAIL_HELPERS
    regions={a:image['data'][a-image['load']:a-image['load']+n] for a,n in zip(addresses,SIZES)}
    entry=addresses[SETTERS.index(name)]
    fn=getattr(native,name if implementation=='native_layout' else 'sf_'+name)
    fn.argtypes=[ctypes.c_void_p]*2 if implementation=='native_layout' else [ctypes.c_uint32]*2
    fn.restype=ctypes.c_uint32
    native.sf_test_setters_configure.argtypes=[ctypes.c_uint32]*6;native.sf_test_setters_configure.restype=None
    native.sf_test_setters_event_count.argtypes=[];native.sf_test_setters_event_count.restype=ctypes.c_uint32
    native.sf_test_setters_event.argtypes=[ctypes.c_uint32]*2;native.sf_test_setters_event.restype=ctypes.c_size_t
    dispatcher=native.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    rng=random.Random(name+'private_setter_adversaries');checked=rejected=0
    for index in range(1024):
        initial,owner,packet,replacement,seed,flags,response=initial_case(name,index,base,size,rng)
        events=[]
        hooks={a:original_hook(i+1,events,owner,packet,replacement,seed,flags,response) for i,a in enumerate(bindings)}
        registers=[];accesses=[]
        try:
            expected,after=execute(regions[entry],entry,[owner,packet],initial.copy(),base,
                code_regions=regions,hooks=hooks,stack_pointer=base+size-0x40,global_pointer=image['gp'],
                registers_out=registers,access_log=accesses,max_steps=2048)
        except ValueError as exc:
            if 'outside mapped data' not in str(exc) and 'unaligned guest' not in str(exc):raise
            # Explicit non-crashing domain: control aliases may create unmapped
            # original guest references. Never feed these rejected cases to C.
            rejected+=1;continue
        if any(address&(width-1) for operation,address,width in accesses if width>1):
            # Shared subset support does not model PS1 address-error traps.
            # Do not claim unaligned-load execution as a real CPU comparison.
            rejected+=1;continue
        assert registers[16:24]==[0]*8 and registers[29]==base+size-0x40
        ctypes.memmove(base,bytes(initial),size)
        native.sf_test_setters_configure(owner,packet,replacement,seed,flags,response)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(RETAIL[SETTERS.index(name)],2,(ctypes.c_uint32*2)(owner,packet),ctypes.byref(result))==1
            actual=result.value
        else:actual=fn(owner,packet)
        detail=(build_name,name,implementation,index,packet-owner,flags)
        assert actual==expected,detail
        assert ctypes.string_at(base,size-0x400)==after[:size-0x400],detail
        count=native.sf_test_setters_event_count();assert count==len(events) and count<=32,detail
        actual_events=[[native.sf_test_setters_event(i,j) for j in range(16)] for i in range(count)]
        assert [canonical(row,base,size) for row in actual_events]==[canonical(row,base,size) for row in events],(detail,actual_events,events)
        checked+=1
    assert checked>=768,(name,checked,rejected)
    print(name,build_name,implementation,{'checked':checked,'unmapped_or_unaligned_original_cases_rejected':rejected})

def test_guest_pointer_windows(setters_math_contract_native):
    native=setters_math_contract_native
    native.sf_draft_guest_address.argtypes=[ctypes.c_void_p];native.sf_draft_guest_address.restype=ctypes.c_uint32
    native.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];native.sf_draft_guest_ptr.restype=ctypes.c_void_p
    # A shared-library static stays owned/alive and is high even when Linux's
    # Python allocator happens to place create_string_buffer below4GiB.
    native.sf_test_setters_high_buffer.argtypes=[];native.sf_test_setters_high_buffer.restype=ctypes.c_size_t
    pointer=native.sf_test_setters_high_buffer()
    if pointer<=0xffffffff:pytest.skip('This fixture needs a high native address')
    token=native.sf_draft_guest_address(pointer)
    for offset in [0,4,12,16,20,28,32,0x100,0x7ffc]:
        assert native.sf_draft_guest_ptr(token+offset)==pointer+offset
        assert native.sf_draft_guest_address(pointer+offset)==token+offset
        ctypes.c_uint32.from_address(pointer+offset).value=0xa55a0000^offset
        assert ctypes.c_uint32.from_address(native.sf_draft_guest_ptr(token+offset)).value==0xa55a0000^offset
    second=native.sf_draft_guest_address(pointer+0x10000)
    assert second!=token and native.sf_draft_guest_ptr(second+28)==pointer+0x10000+28
    for low in [0,0x10000000,0x80010000,0xffffffff]:
        assert native.sf_draft_guest_address(low)==low

def test_dispatch_arity(setters_math_contract_native):
    fn=setters_math_contract_native.sf_recovered_callbacks
    fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    fn.restype=ctypes.c_int32
    result=ctypes.c_uint32(0x12345678)
    for target in RETAIL[:3]:
        for argc in [0,1,2]:assert fn(target,argc,None,ctypes.byref(result))==-2
        assert result.value==0x12345678
    assert fn(0xdeadbeef,0,None,ctypes.byref(result))==0

def test_sdk_guest_return_preserves_high_output_token(setters_math_contract_native,sandbox):
    native=setters_math_contract_native;base,size=sandbox
    native.sf_test_setters_high_buffer.restype=ctypes.c_size_t
    native.sf_draft_guest_address.argtypes=[ctypes.c_void_p];native.sf_draft_guest_address.restype=ctypes.c_uint32
    pointer=native.sf_test_setters_high_buffer()
    matrix=native.sf_draft_guest_address(pointer)
    output=native.sf_draft_guest_address(pointer+0x10000)
    native.sf_test_setters_configure.argtypes=[ctypes.c_uint32]*6
    native.sf_test_setters_configure(base+0x200,base+0x300,0,0,128,0)
    (ctypes.c_uint32*3).from_address(base+0x100)[:]=[3,5,7]
    fn=native.sf_ApplyTransposeMatrixLV;fn.argtypes=[ctypes.c_uint32]*3;fn.restype=ctypes.c_uint32
    assert fn(matrix,base+0x100,output)==output
