"""Full original/model/true-host/guest comparisons; two explicit math contracts."""
import ctypes,hashlib,json,random,struct,sys
from functools import lru_cache
from pathlib import Path
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').exists());sys.path[:0]=[str(OUT),str(ROOT/'tools'),str(ROOT/'tests')]
from frame_get_matrix_model import State,contracts,model
from compare_builds import exe_info
from mips_leaf import execute
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];PATHS=['native_layout','xport_bridge','xport_dispatch'];MASK=0xffffffff
def api(lib,name,args,result):
    f=getattr(lib,name);f.argtypes=args;f.restype=result;return f
@lru_cache(maxsize=None)
def original(version):
    proto=version.startswith('prototype');path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.is_file():pytest.skip('Local original executable not supplied')
    image=exe_info(path);manifest=json.loads((ROOT/'config/recovered_functions.json').read_text());assert image['sha256']==manifest['prototype_exe_sha256'if proto else'retail_exe_sha256']
    entry=0x800d57f4 if proto else 0x800dbbd4;identity=0x80107b84 if proto else 0x8010e1ec;invert=0x800d4148 if proto else 0x800da474;compose=0x800e4d24 if proto else 0x800eb0d4
    return image['data'][entry-image['load']:entry-image['load']+324],entry,image['gp'],identity,invert,compose
def invoke(lib,path,frame,relative,output):
    if path=='native_layout':return api(lib,'EGSFrameGetMatrix',[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p],ctypes.c_int32)(frame,relative,output)&MASK
    if path=='xport_bridge':return api(lib,'sf_EGSFrameGetMatrix',[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_int32],ctypes.c_int32)(frame,relative,ctypes.c_int32(output).value)&MASK
    args=(ctypes.c_uint32*3)(frame,relative,output);result=ctypes.c_uint32(0xdeadbeef);f=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32);assert f(0x800dbbd4,3,args,ctypes.byref(result))==1;return result.value
def event_row(lib,index):return[api(lib,'sf_test_get_matrix_event',[ctypes.c_uint32,ctypes.c_uint32],ctypes.c_size_t)(index,field)for field in range(32)]
def normalize_events(events,base,size,identity,native_identity=None,inverse=None):
    answer=[]
    for row in events:
        row=list(row)
        for i in[1,2,3]:
            value=row[i]
            if value==0:continue
            if native_identity is not None and value==native_identity:row[i]=identity
            elif value==identity or base<=value<base+size and value!=inverse:pass
            else:row[i]='inverse'
        answer.append(row)
    return answer
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
def test_get_matrix(request,sandbox,psx_globals,version,implementation):
    lib=request.getfixturevalue('prototype_get_matrix_contract_native'if version.startswith('prototype')else'get_matrix_contract_native');code,entry,gp,identity,invert_address,compose_address=original(version);base,size=sandbox;stack=base+size-16;inverse=stack-0x30
    native_identity=api(lib,'sf_test_sdk_rotation_identity_address',[],ctypes.c_size_t)();register_address=api(lib,'sf_draft_guest_address',[ctypes.c_void_p],ctypes.c_uint32);native_identity_token=register_address(native_identity)
    configure=api(lib,'sf_test_get_matrix_configure',[ctypes.c_size_t]*3+[ctypes.c_uint32]*4,None);count=api(lib,'sf_test_get_matrix_count',[],ctypes.c_uint32);rng=random.Random('GetMatrix'+version)
    for case in range(1024):
        branch=case%4;frame=base+0x400;relative=base+0xa00
        if branch==0:frame=relative=[0,frame,identity][(case//4)%3]
        elif branch==1:frame=[frame,identity][(case//4)%2];relative=0
        elif branch==2:frame=0;relative=[relative,identity][(case//4)%2]
        else:
            frame=[frame,identity][(case//4)%2]
            relative=[relative,base+0x404,identity if frame!=identity else base+0xa00][(case//8)%3]
        outputs=[base+0x1400,identity]
        for address in[frame,relative]:
            if base+0x100<=address<base+0x1000:outputs.extend(address+offset for offset in[-28,-16,-4,0,4,12,28])
        output=outputs[(case//4)%len(outputs)];flags=(case//4)%256;seed=rng.getrandbits(32);returns=[rng.getrandbits(32),[0,1,MASK,0x80000000][case%4]]
        heap=bytearray(rng.randbytes(size));ident=bytearray(rng.randbytes(32));initial=State(heap,base,ident,identity)
        for off in[2,6,10,14]:initial.write(output+off,[0,1,0xffff,0x8000,0x7fff,(case*193)&65535][(case+off)%6],2)
        initial.write(output+24,[0,1,MASK,0x80000000,0x7fffffff][case%5])
        model_heap,model_ident=heap.copy(),ident.copy();model_state=State(model_heap,base,model_ident,identity);model_events=[];functions=contracts(model_state,[frame,relative,output],seed,flags,returns,model_events);assert model(model_state,frame,relative,output,inverse,functions)==0
        original_heap,original_ident=heap.copy(),ident.copy();original_state=State(original_heap,base,original_ident,identity);events=[];hooks=contracts(original_state,[frame,relative,output],seed,flags,returns,events);registers=[]
        returned,original_heap=execute(code,entry,[frame,relative,output],original_heap,base,stack_pointer=stack,global_pointer=gp,data_regions={identity:original_ident},hooks={invert_address:hooks[0],compose_address:hooks[1]},registers_out=registers,max_steps=256)
        stop=stack-base-0x40
        assert returned==0 and original_heap[:stop]==model_heap[:stop]and original_heap[stack-base:]==model_heap[stack-base:]and original_ident==model_ident
        assert events==model_events and registers[16:24]==[0]*8 and registers[28]==gp and registers[29]==stack
        if branch==3 and not flags&8:assert original_heap[inverse-base+18:inverse-base+20]==heap[inverse-base+18:inverse-base+20]
        ctypes.memmove(base,bytes(heap),size);ctypes.memmove(identity,bytes(ident),32);ctypes.memmove(native_identity,bytes(ident),32)
        def host_pointer(address):return native_identity if implementation=='native_layout'and address==identity else address
        actual_frame=native_identity_token if implementation=='native_layout'and frame==identity else frame
        actual_relative=native_identity_token if implementation=='native_layout'and relative==identity else relative
        configure(host_pointer(frame),host_pointer(relative),host_pointer(output),seed,flags,*returns)
        assert invoke(lib,implementation,actual_frame,actual_relative,host_pointer(output))==0
        assert ctypes.string_at(base,stop)==original_heap[:stop]and ctypes.string_at(stack,size-(stack-base))==original_heap[stack-base:]
        active=native_identity if implementation=='native_layout'else identity;inactive=identity if implementation=='native_layout'else native_identity
        assert ctypes.string_at(active,32)==original_ident and ctypes.string_at(inactive,32)==ident
        actual_events=[event_row(lib,i)for i in range(count())]
        assert normalize_events(actual_events,base,size,identity,native_identity)==normalize_events(events,base,size,identity,inverse=inverse),(version,implementation,case)

@pytest.mark.parametrize('prototype',[False,True])
def test_dispatch_arity(request,prototype):
    lib=request.getfixturevalue('prototype_get_matrix_contract_native'if prototype else'get_matrix_contract_native');f=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32);args=(ctypes.c_uint32*3)();result=ctypes.c_uint32(0xdeadbeef)
    for argc,pointer in[(0,args),(1,args),(2,args),(3,None)]:assert f(0x800dbbd4,argc,pointer,ctypes.byref(result))==-3 and result.value==0xdeadbeef

@pytest.mark.parametrize('prototype',[False,True])
def test_dispatch_null_result(request,sandbox,prototype):
    lib=request.getfixturevalue('prototype_get_matrix_contract_native'if prototype else'get_matrix_contract_native');base,size=sandbox;source=base+0x100;output=base+0x200
    heap=bytearray(range(256))*(size//256);ctypes.memmove(base,bytes(heap),size)
    args=(ctypes.c_uint32*4)(source,0,output,0xdeadbeef);f=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    assert f(0x800dbbd4,4,args,None)==1
    state=State(heap,base,bytearray(32),0x8010e1ec);state.copy(output,source,4)
    for off in[2,6,10,14]:state.write(output+off,-state.read(output+off,2),2)
    state.write(output+24,-state.read(output+24));assert ctypes.string_at(base,size)==heap

def test_frame_copy_full_snapshot_is_wrong():
    base=0x81000000;source=base+0x100;destination=source+4;heap=bytearray(0x400);struct.pack_into('<12I',heap,0x100,*range(12));initial=heap.copy();state=State(heap,base,bytearray(32),0x8010e1ec)
    state.copy(destination,source,4);wrong=initial.copy();wrong[destination-base:destination-base+32]=initial[source-base:source-base+32]
    assert heap!=wrong and state.read(destination+16)==3

@pytest.mark.parametrize('implementation',['xport_bridge','xport_dispatch'])
def test_high_native_output_window(get_matrix_contract_native,sandbox,psx_globals,implementation):
    native=get_matrix_contract_native
    base,size=sandbox;frame=base+0x100;heap=bytearray(range(256))*(size//256);ctypes.memmove(base,bytes(heap),size)
    buffer=ctypes.create_string_buffer(96);pointer=ctypes.addressof(buffer)+32
    if pointer<=MASK:pytest.skip('Need a high native allocation for this address-window proof')
    token=api(native,'sf_draft_guest_address',[ctypes.c_void_p],ctypes.c_uint32)(pointer);assert token>=0xf0000000
    ctypes.memset(ctypes.addressof(buffer),0xa5,96)
    assert invoke(native,implementation,frame,0,token)==0
    expected=bytearray(heap[0x100:0x120])
    for off in[2,6,10,14]:struct.pack_into('<H',expected,off,(-struct.unpack_from('<H',expected,off)[0])&65535)
    struct.pack_into('<I',expected,24,(-struct.unpack_from('<I',expected,24)[0])&MASK)
    assert ctypes.string_at(pointer,32)==expected
    assert ctypes.string_at(ctypes.addressof(buffer),32)==bytes([0xa5])*32 and ctypes.string_at(pointer+32,32)==bytes([0xa5])*32
