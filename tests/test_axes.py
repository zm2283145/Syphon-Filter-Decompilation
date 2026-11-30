"""Original/native/guest/dispatch proof with an explicit matrix helper contract."""
import ctypes,json,random,struct,sys
from pathlib import Path
import pytest
ROOT=Path(__file__).resolve().parents[1]
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1']
AXES=['EGSFrameGetLocalX','EGSFrameGetLocalY','EGSFrameGetLocalZ']
BY_NAME={f['name']:f for f in MANIFEST['functions']}
IDENTITY=[dict(version=v,executable_sha256=MANIFEST['prototype_exe_sha256' if v.startswith('prototype') else 'retail_exe_sha256'],functions=[dict(name=n,address=BY_NAME[n]['prototype' if v.startswith('prototype') else 'retail'],calls=[dict(target=BY_NAME['EGSFrameGetRotationMatrix']['prototype' if v.startswith('prototype') else 'retail'])]) for n in AXES]) for v in VERSIONS]
def original_image(version):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    return exe_info(path)
PATHS=['native_layout','xport_bridge','xport_dispatch']
META={name:0x800dcacc+80*i for i,name in enumerate(['EGSFrameGetLocalX','EGSFrameGetLocalY','EGSFrameGetLocalZ'])}
MASK=0xffffffff
def api(library,name,args,result):
    fn=getattr(library,name);fn.argtypes=args;fn.restype=result;return fn
def call(library,name,path,args):
    if path=='xport_dispatch':
        fn=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
        values=(ctypes.c_uint32*3)(*args);result=ctypes.c_uint32(0xdeadbeef)
        assert fn(META[name],3,values,ctypes.byref(result))==1
        return result.value
    return api(library,('sf_'if path=='xport_bridge'else'')+name,
        [ctypes.c_uint32]*3 if path=='xport_bridge'else[ctypes.c_void_p]*3,ctypes.c_int32)(*args)&MASK

@pytest.mark.parametrize('build_name',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('axis',range(3),ids=AXES)
def test_axes_original_native(request,sandbox,build_name,implementation,axis):
    record=next(row for row in IDENTITY if row['version']==build_name)
    image=original_image(build_name);assert image['sha256']==record['executable_sha256']
    original=record['functions'][axis];name=original['name'];entry=int(original['address'],16)
    code=image['data'][entry-image['load']:entry-image['load']+80]
    library=request.getfixturevalue('prototype_axes_contract_native'if build_name.startswith('prototype')else'axes_contract_native')
    configure=api(library,'sf_test_axes_configure',[ctypes.c_uint32]*3+[ctypes.POINTER(ctypes.c_uint16)],None)
    count=api(library,'sf_test_axes_count',[],ctypes.c_uint32)
    event=api(library,'sf_test_axes_event',[ctypes.c_uint32],ctypes.c_size_t)
    base,size=sandbox;frame=base+0x200;relative=base+0x400;rng=random.Random(name)
    for case in range(768):
        data=bytearray(rng.randbytes(size))
        f=[0,frame,frame,frame][case%4];r=[relative,0,frame,relative][case%4]
        output=[base+0x800,frame,frame+4,frame+8,frame+12,frame+16,relative,relative+4,relative+12][(case//4)%9]
        rotation=[rng.choice([0,1,0x7fff,0x8000,0xffff,rng.getrandbits(16)])for _ in range(9)]
        flags=(case//7)%8;returned=[0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)][case%6]
        events=[]
        def hook(args,memory,memory_base):
            source,other,matrix=args[:3]
            words=lambda address:struct.unpack_from('<3I',memory,address-base)if address else(0,0,0)
            events.append((source,other,matrix,*words(source),*words(other),*words(output)))
            if flags&1 and source:struct.pack_into('<3I',memory,source-base,*[0x13570000+i for i in range(3)])
            if flags&2 and other:struct.pack_into('<3I',memory,other-base,*[0x24680000+i for i in range(3)])
            if flags&4:struct.pack_into('<3I',memory,output-base,*[0x36990000+i for i in range(3)])
            struct.pack_into('<9H',memory,matrix-base,*rotation)
            return returned
        registers=[]
        expected,memory=execute(code,entry,[f,r,output],data.copy(),base,max_steps=64,
            stack_pointer=base+size-16,global_pointer=image['gp'],hooks={int(original['calls'][0]['target'],16):hook},registers_out=registers)
        assert expected==0 and registers[29]==base+size-16 and registers[28]==image['gp']
        assert registers[16:24]==[0]*8 and registers[30]==0
        ctypes.memmove(base,bytes(data),size);configure(output,flags,returned,(ctypes.c_uint16*9)(*rotation))
        assert call(library,name,implementation,[f,r,output])==expected
        assert ctypes.string_at(base,size-0x100)==memory[:size-0x100],(build_name,implementation,name,case)
        assert count()==len(events)==1
        actual=tuple(event(i)for i in range(12));original_event=events[0]
        assert actual[:2]+actual[3:]==original_event[:2]+original_event[3:]
        if ctypes.sizeof(ctypes.c_void_p)>4:assert actual[2]>MASK

@pytest.mark.parametrize('axis',range(3),ids=AXES)
def test_axes_synthetic_stack_overlap_mips_only(axis):
    """Explicit non-host-ABI scope: output overlaps caller-local halfword matrix."""
    record=next(row for row in IDENTITY if row['version']=='retail-1.0')
    image=original_image('retail-1.0');original=record['functions'][axis]
    entry=int(original['address'],16);code=image['data'][entry-image['load']:entry-image['load']+80]
    base=0x81000000;size=0x2000;stack=base+size-16;matrix=stack-0x38+0x10
    target=int(original['calls'][0]['target'],16)
    values=[0x7fff,0x8000,0xffff,0x1357,0x2468,0xaaaa,0x8001,1,0]
    for offset in [-12,-8,-4,0,4,8,12,16,20]:
        output=matrix+offset;data=bytearray([0x9a]*size)
        def hook(args,memory,memory_base):struct.pack_into('<9H',memory,args[2]-base,*values);return MASK
        expected=bytearray(data);struct.pack_into('<9H',expected,matrix-base,*values)
        for index in range(3):
            value=struct.unpack_from('<h',expected,matrix-base+2*(axis+3*index))[0]
            struct.pack_into('<I',expected,output-base+4*index,value&MASK)
        result,actual=execute(code,entry,[base+0x100,0,output],data,base,max_steps=64,
            stack_pointer=stack,global_pointer=image['gp'],hooks={target:hook})
        assert result==0
        assert actual[output-base:output-base+12]==expected[output-base:output-base+12]

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('axis',range(3),ids=AXES)
def test_axes_dispatch_arity(request,prototype,axis):
    library=request.getfixturevalue('prototype_axes_contract_native'if prototype else'axes_contract_native')
    fn=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    for length in range(3):
        args=(ctypes.c_uint32*3)();result=ctypes.c_uint32(0xdeadbeef)
        assert fn(0x800dcacc+80*axis,length,args,ctypes.byref(result))==-3
        assert result.value==0xdeadbeef
    result=ctypes.c_uint32(0xdeadbeef)
    assert fn(0x800dcacc+80*axis,3,None,ctypes.byref(result))==-3
    assert result.value==0xdeadbeef
