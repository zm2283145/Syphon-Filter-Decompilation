"""True native/guest/dispatch versus original under explicit position contracts."""
import ctypes,json,random,struct,sys
from pathlib import Path
import pytest
ROOT=Path(__file__).resolve().parents[1];sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1']
NAMES=['EGSFrameSetPositionLocal','EGSFrameMove','EGSFrameMoveLocal']
BY_NAME={f['name']:f for f in MANIFEST['functions']}
IDENTITY=[dict(version=v,executable_sha256=MANIFEST['prototype_exe_sha256' if v.startswith('prototype') else 'retail_exe_sha256'],functions=[dict(name=n,address=BY_NAME[n]['prototype' if v.startswith('prototype') else 'retail'],size=BY_NAME[n]['size']) for n in NAMES]) for v in VERSIONS]
PATHS=['native_layout','xport_bridge','xport_dispatch'];MASK=0xffffffff
def original_image(version):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    return exe_info(path)
META={'EGSFrameSetPositionLocal':(0x800dc978,2),'EGSFrameMove':(0x800dc9d8,3),'EGSFrameMoveLocal':(0x800dca6c,2)}
def api(library,name,args,result):
    fn=getattr(library,name);fn.argtypes=args;fn.restype=result;return fn
def call(library,name,path,args):
    address,arity=META[name]
    if path=='xport_dispatch':
        fn=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
        result=ctypes.c_uint32(0xdeadbeef);arguments=(ctypes.c_uint32*arity)(*args)
        assert fn(address,arity,arguments,ctypes.byref(result))==1;return result.value
    types=[ctypes.c_uint32]*arity if path=='xport_bridge'else([ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p]if arity==3 else[ctypes.c_void_p]*2)
    return api(library,('sf_'if path=='xport_bridge'else'')+name,types,ctypes.c_int32)(*args)&MASK

@pytest.mark.parametrize('build_name',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',list(META))
def test_move_original_native(request,sandbox,build_name,implementation,name):
    record=next(row for row in IDENTITY if row['version']==build_name)
    image=original_image(build_name);assert image['sha256']==record['executable_sha256']
    original=next(row for row in record['functions']if row['name']==name);entry=int(original['address'],16)
    code=image['data'][entry-image['load']:entry-image['load']+original['size']]
    proto=build_name.startswith('prototype');getter=0x800d63a0 if proto else 0x800dc780;setter=0x800d64cc if proto else 0x800dc8ac
    regions={}
    if name=='EGSFrameMoveLocal':
        move=next(row for row in record['functions']if row['name']=='EGSFrameMove');at=int(move['address'],16)
        regions[at]=image['data'][at-image['load']:at-image['load']+move['size']]
    library=request.getfixturevalue('prototype_frame_positions_contract_native'if proto else'frame_positions_contract_native')
    configure=api(library,'sf_test_move_configure',[ctypes.c_uint32]*4+[ctypes.POINTER(ctypes.c_uint32)],None)
    count=api(library,'sf_test_move_count',[],ctypes.c_uint32);event=api(library,'sf_test_move_event',[ctypes.c_uint32]*2,ctypes.c_size_t)
    base,size=sandbox;rng=random.Random(name)
    for case in range(1024):
        data=bytearray(rng.randbytes(size));frame=base+0x200;relative=[0,frame,base+0x400][case%3]
        delta=[base+0x800,frame,frame+4,frame+20,base+0x400,base+0x404,base+0x410][(case//3)%7]
        flags=(case//5)%64
        getter_return=[0,0,0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)][case%8]
        setter_return=[0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)][case%6]
        values=[rng.choice([0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)])for _ in range(3)]
        args=[frame,relative,delta]if name=='EGSFrameMove'else[frame,delta]
        events=[]
        def words(memory,address):return struct.unpack_from('<3I',memory,address-base)
        def record_event(kind,a,b,p,memory):
            events.append((kind,a,b,p,*words(memory,delta),*(words(memory,p)if kind==2 else(0,0,0))))
        def get_hook(arguments,memory,memory_base):
            f,r,p=arguments[:3];record_event(1,f,r,p,memory)
            if flags&1:struct.pack_into('<3I',memory,delta-base,*[0x12340000+i for i in range(3)])
            if flags&2 and f:struct.pack_into('<3I',memory,f-base,*[0x24680000+i for i in range(3)])
            if flags&4 and r:struct.pack_into('<3I',memory,r-base,*[0x369a0000+i for i in range(3)])
            struct.pack_into('<3I',memory,p-base,*values);return getter_return
        def set_hook(arguments,memory,memory_base):
            f,r,p=arguments[:3];record_event(2,f,r,p,memory)
            if flags&8:struct.pack_into('<3I',memory,p-base,*[0x456b0000+i for i in range(3)])
            if flags&16 and f:struct.pack_into('<3I',memory,f-base,*[0x567c0000+i for i in range(3)])
            if flags&32 and r:struct.pack_into('<3I',memory,r-base,*[0x678d0000+i for i in range(3)])
            return setter_return
        registers=[]
        expected,memory=execute(code,entry,args,data.copy(),base,max_steps=128,stack_pointer=base+size-16,
            global_pointer=image['gp'],hooks={getter:get_hook,setter:set_hook},code_regions=regions,registers_out=registers)
        assert registers[29]==base+size-16 and registers[28]==image['gp']and registers[16:24]==[0]*8 and registers[30]==0
        ctypes.memmove(base,bytes(data),size);configure(delta,flags,getter_return,setter_return,(ctypes.c_uint32*3)(*values))
        assert call(library,name,implementation,args)==expected
        assert ctypes.string_at(base,size-0x100)==memory[:size-0x100],(build_name,implementation,name,case)
        assert count()==len(events)==(1 if name=='EGSFrameSetPositionLocal'or getter_return else 2)
        actual=[tuple(event(i,j)for j in range(10))for i in range(len(events))]
        for actual_event,expected_event in zip(actual,events):
            assert actual_event[:3]+actual_event[4:]==expected_event[:3]+expected_event[4:]
        if name!='EGSFrameSetPositionLocal':
            if ctypes.sizeof(ctypes.c_void_p)>4:assert actual[0][3]>MASK
            if len(events)==2:assert actual[0][3]==actual[1][3]and events[0][3]==events[1][3]
        else:assert actual[0][3]==delta

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
def test_move_dispatch_arity(request,prototype,name):
    library=request.getfixturevalue('prototype_frame_positions_contract_native'if prototype else'frame_positions_contract_native')
    fn=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    address,arity=META[name]
    for length in range(arity):
        arguments=(ctypes.c_uint32*3)();result=ctypes.c_uint32(0xdeadbeef)
        assert fn(address,length,arguments,ctypes.byref(result))==-arity and result.value==0xdeadbeef
    result=ctypes.c_uint32(0xdeadbeef)
    assert fn(address,arity,None,ctypes.byref(result))==-arity and result.value==0xdeadbeef

@pytest.mark.parametrize('getter_return',[0,1,0xffffffff,0x80000000])
def test_EGSFrameMove_always_reads_delta_even_on_getter_error(getter_return):
    """Original instruction observation, separate from true-host proof."""
    record=next(row for row in IDENTITY if row['version']=='retail-1.0');meta=next(row for row in record['functions']if row['name']=='EGSFrameMove')
    image=original_image('retail-1.0');entry=int(meta['address'],16)
    code=image['data'][entry-image['load']:entry-image['load']+148];base=0x81000000;delta=base+0x100;data=bytearray(0x2000)
    struct.pack_into('<3I',data,delta-base,MASK,0x80000000,0x7fffffff);access=[];calls=[]
    def get_hook(args,memory,memory_base):struct.pack_into('<3I',memory,args[2]-base,1,0x80000000,1);return getter_return
    def set_hook(args,memory,memory_base):calls.append(struct.unpack_from('<3I',memory,args[2]-base));return 0x12345678
    result,_=execute(code,entry,[base+0x200,0,delta],data,base,stack_pointer=base+0x1ff0,hooks={0x800dc780:get_hook,0x800dc8ac:set_hook},access_log=access)
    assert [(address,width)for kind,address,width in access if kind=='read'and delta<=address<delta+12]==[(delta,4),(delta+4,4),(delta+8,4)]
    assert calls==([(0,0,0x80000000)]if getter_return==0 else[])
    assert result==(0x12345678 if getter_return==0 else getter_return)

@pytest.mark.parametrize('build_name',VERSIONS)
@pytest.mark.parametrize('getter_return',[0,0xffffffff])
def test_EGSFrameMove_synthetic_delta_over_local_position_mips_only(build_name,getter_return):
    """Deliberate caller-stack pointer domain; not true-host ABI proof."""
    record=next(row for row in IDENTITY if row['version']==build_name)
    meta=next(row for row in record['functions']if row['name']=='EGSFrameMove')
    image=original_image(build_name);entry=int(meta['address'],16)
    code=image['data'][entry-image['load']:entry-image['load']+148]
    base=0x81000000;size=0x2000;stack=base+size-16;position=stack-0x20
    proto=build_name.startswith('prototype');getter=0x800d63a0 if proto else 0x800dc780;setter=0x800d64cc if proto else 0x800dc8ac
    for offset in [-12,-8,-4,0,4]:
        delta=position+offset;data=bytearray([0x9a]*size);events=[]
        expected=bytearray(data);struct.pack_into('<3I',expected,position-base,MASK,0x80000000,1)
        for i in range(3):
            first=struct.unpack_from('<I',expected,position-base+4*i)[0]
            second=struct.unpack_from('<I',expected,delta-base+4*i)[0]
            struct.pack_into('<I',expected,position-base+4*i,(first+second)&MASK)
        def get_hook(args,memory,memory_base):struct.pack_into('<3I',memory,args[2]-base,MASK,0x80000000,1);return getter_return
        def set_hook(args,memory,memory_base):events.append(struct.unpack_from('<3I',memory,args[2]-base));return 0x24681357
        result,actual=execute(code,entry,[base+0x100,0,delta],data,base,stack_pointer=stack,global_pointer=image['gp'],
            hooks={getter:get_hook,setter:set_hook})
        assert actual[position-base:position-base+12]==expected[position-base:position-base+12]
        assert events==([struct.unpack_from('<3I',expected,position-base)]if getter_return==0 else[])
        assert result==(0x24681357 if getter_return==0 else getter_return)
