"""Conditional native/guest/dispatch proofs for versioned multi-sprite callers."""
from pathlib import Path
import ctypes,random,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from multi_model import Memory,Contract,model,execute,CpuBreak,u32,s32,s16
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
        'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
        'retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}
META={'SpriteCreateMulti':(0x80039778,296,0x80039e4c,364,56,64,3),
      'SpriteSetMultiXY':(0x800398a8,120,0x8003a008,88,8,0,3),
      'SpriteShowMulti':(0x80039920,140,0x8003a060,100,48,32,2)}

def image_data(build):
    path=ROOT/'analysis'/build/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    result=exe_info(path)
    assert result['sha256']==HASHES[build]
    return result

def seed_state(name,base,size,origin,case,prototype,rng):
    buffers={base:bytearray(rng.randbytes(size)),origin:bytearray(rng.randbytes(4))}
    m=Memory(buffers)
    multi=base+0x100
    sprites=base+0x1000
    nodes=base+0x2000
    window=base+0x2f70
    counts=[1,2,3,5,6,7,8,1,0,-1,-2,-2147483648,1,2,3,4]
    count=counts[(case//8)%len(counts)]
    if name=='SpriteCreateMulti':count=[1,2,3,5,6,7,8,1][(case//8)%8]
    for i in range(8):
        m.write(nodes+12*i,sprites+44*i)
        m.write(nodes+12*i+4,nodes+12*(i-1) if i else 0)
        m.write(nodes+12*i+8,nodes+12*(i+1) if i<min(max(count,0),8)-1 else 0)
    m.write(multi+4,nodes if count>0 else 0) if prototype else m.write(multi+4,count)
    if not prototype:m.write(multi+8,sprites)
    extreme=[0,1,32767,32768,65535,4096,61440,0x1234]
    m.write(multi,extreme[case%8],2);m.write(multi+2,extreme[(case//8)%8],2)
    x_values=[0,1,-1,-2147483648,2147483647,65536,-65536,32768]
    x=x_values[(case//16)%8]
    y=x_values[((case//16)+3)%8]
    scenario=case%8
    if name=='SpriteCreateMulti':
        if scenario==4:sprites=multi-44
        if scenario==5:sprites=multi
        if scenario==6:sprites=multi+4
        if scenario==7:sprites=multi-176
        args=[multi,count,sprites]
    elif name=='SpriteSetMultiXY':
        if not prototype and scenario in [4,5]:
            m.write(multi+4,3)
            if scenario==4:
                m.write(multi+8,multi)
                x=s16(m.read(multi,2))-3
                y=s16(m.read(multi+2,2))
            else:
                old=multi+4;new=sprites
                m.write(multi+8,old)
                x=s16(m.read(multi,2))+s16((new-old)&65535)
                y=s16(m.read(multi+2,2))+s16(((new>>16)-(old>>16))&65535)
        if prototype and scenario==4:
            m.write(multi+4,nodes)
            m.write(nodes,nodes+4)
            next_value=m.read(nodes+8)
            x=s16(m.read(multi,2))-s16(next_value&65535)
            y=s16(m.read(multi+2,2))-s16(next_value>>16)
        args=[multi,x,y]
    else:
        if not prototype and scenario==4:
            m.write(multi+4,3);m.write(multi+8,multi-36)
        if not prototype and scenario==5:
            m.write(multi+4,3);m.write(multi+8,multi-32)
        if prototype and scenario==4:
            m.write(multi+4,nodes);m.write(nodes,nodes-32)
        args=[window,multi]
    return buffers,multi,window,args

@pytest.mark.parametrize('name',list(META))
@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_multi_original(request,sandbox,psx_globals,name,build_name,implementation):
    image=image_data(build_name)
    prototype=build_name.startswith('prototype')
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    retail,size,proto,proto_size,frame_size,proto_frame,argc=META[name]
    entry,size,frame_size=(proto,proto_size,proto_frame) if prototype else (retail,size,frame_size)
    code=image['data'][entry-image['load']:entry-image['load']+size]
    base,length=sandbox
    origin=0x8012c7f8 if prototype else 0x8012c7b0
    assert psx_globals[0]<=origin and origin+4<=sum(psx_globals)
    library.sf_test_multi_origin_address.argtypes=[]
    library.sf_test_multi_origin_address.restype=ctypes.c_size_t
    native_origin=library.sf_test_multi_origin_address()
    library.sf_test_multi_errors.argtypes=[]
    library.sf_test_multi_errors.restype=ctypes.c_uint32
    function=getattr(library,name if implementation=='native_layout' else 'sf_'+name)
    native=implementation=='native_layout'
    if name=='SpriteCreateMulti':function.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_void_p] if native else [ctypes.c_uint32,ctypes.c_int32,ctypes.c_uint32]
    elif name=='SpriteSetMultiXY':function.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_int32] if native else [ctypes.c_uint32,ctypes.c_int32,ctypes.c_int32]
    else:function.argtypes=[ctypes.c_uint32,ctypes.c_void_p] if native else [ctypes.c_uint32,ctypes.c_uint32]
    function.restype=None
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t)
    library.sf_test_multi_set_hook.argtypes=[HOOK]
    library.sf_test_multi_set_hook.restype=None
    bindings={1:0x800d7efc if prototype else 0x800de2dc,2:0x800d8200 if prototype else 0x800de5e0}
    rng=random.Random('multi '+name)
    for case in range(512):
        initial,multi,window,args=seed_state(name,base,length,origin,case,prototype,rng)
        original_buffers={a:d.copy() for a,d in initial.items()}
        original_memory=Memory(original_buffers)
        original=Contract(original_memory,name,base,multi,origin,case,prototype,window)
        def original_get(arguments,mem,mem_base):
            pair=original.get_xy(arguments[0])
            original_memory.write(arguments[1],pair[0],2)
            original_memory.write(arguments[1]+2,pair[1],2)
            return 0x22000000|case
        hooks={bindings[1]:original_get,bindings[2]:lambda arguments,mem,mem_base:original.list_add(arguments[0],arguments[1])}
        accesses,registers=[],[]
        stack=base+length-0x40
        _,after=execute(code,entry,[u32(v) for v in args],original_buffers[base],base,
                        hooks=hooks,max_steps=10000,stack_pointer=stack,global_pointer=image['gp'],
                        data_regions={origin:original_buffers[origin]},access_log=accesses,registers_out=registers)
        detail=(name,build_name,implementation,case,args)
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        model_buffers={a:d.copy() for a,d in initial.items()}
        reference=Contract(Memory(model_buffers),name,base,multi,origin,case,prototype,window)
        expected_access,trapped=model(reference,args)
        assert not trapped,detail
        assert [item for item in accesses if not stack-frame_size<=item[1]<stack]==expected_access,detail
        assert original.events==reference.events,detail
        left,right=stack-base-frame_size,stack-base
        assert after[:left]==model_buffers[base][:left] and after[right:]==model_buffers[base][right:],detail
        assert original_buffers[origin]==model_buffers[origin],detail
        for a,data in initial.items():ctypes.memmove(a,bytes(data),len(data))
        if native:ctypes.memmove(native_origin,bytes(initial[origin]),4)
        candidate_memory=Memory(initial,True,origin,native_origin if native else None)
        candidate=Contract(candidate_memory,name,base,multi,origin,case,prototype,window)
        errors=[]
        def callback(raw_kind,a,b):
            try:
                assert bool(raw_kind&0x100)==(not native)
                kind=raw_kind&255
                if kind==1:
                    pair=candidate.get_xy(a)
                    ctypes.memmove(b,pair[0].to_bytes(2,'little')+pair[1].to_bytes(2,'little'),4)
                    return 0x22000000|case
                assert kind==2
                return candidate.list_add(a,b)
            except BaseException as error:
                errors.append(error)
                return 0
        hook=HOOK(callback)
        library.sf_test_multi_set_hook(hook)
        if implementation=='xport_dispatch':
            result=ctypes.c_uint32(0xdeadbeef)
            arguments=(ctypes.c_uint32*argc)(*[u32(v) for v in args])
            assert dispatcher(retail,argc,arguments,ctypes.byref(result))==1,detail
            assert result.value==0,detail
        else:function(*args)
        assert not errors,(detail,errors)
        assert library.sf_test_multi_errors()==0,detail
        assert candidate.events==original.events,detail
        actual=candidate_memory.bytes(base)
        assert actual[:left]==after[:left] and actual[right:]==after[right:],detail
        assert candidate_memory.bytes(origin)==original_buffers[origin],detail

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge'])
def test_SpriteCreateMulti_zero_trap_prefix(request,sandbox,psx_globals,build_name,implementation):
    image=image_data(build_name);prototype=build_name.startswith('prototype')
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    base,length=sandbox;stack=base+length-0x40
    entry,size,frame=(0x80039e4c,364,64) if prototype else (0x80039778,296,56)
    code=image['data'][entry-image['load']:entry-image['load']+size]
    origin=0x8012c7f8 if prototype else 0x8012c7b0
    native=implementation=='native_layout'
    function=getattr(library,'SpriteCreateMulti' if native else 'sf_SpriteCreateMulti')
    function.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_void_p] if native else [ctypes.c_uint32,ctypes.c_int32,ctypes.c_uint32]
    function.restype=None
    HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t)
    library.sf_test_multi_set_hook.argtypes=[HOOK]
    library.sf_test_multi_set_hook.restype=None
    rng=random.Random('multi trap prefix')
    for case in range(8):
        initial={base:bytearray(rng.randbytes(length)),origin:bytearray(rng.randbytes(4))}
        multi=base+0x100+4*case
        sprites=[0,base+0x1000,multi,multi+4,0xffffffff,base+0x1800,1,base][case]
        original={a:d.copy() for a,d in initial.items()};access=[]
        with pytest.raises(CpuBreak) as raised:
            execute(code,entry,[multi,0,sprites],original[base],base,max_steps=256,
                    stack_pointer=stack,global_pointer=image['gp'],data_regions={origin:original[origin]},access_log=access)
        assert raised.value.code==7 and raised.value.pc==(0x80039f30 if prototype else 0x80039820)
        reference={a:d.copy() for a,d in initial.items()}
        c=Contract(Memory(reference),'SpriteCreateMulti',base,multi,origin,case,prototype,base+0x2f70)
        log,trapped=model(c,[multi,0,sprites])
        assert trapped and [a for a in access if not stack-frame<=a[1]<stack]==log
        left,right=stack-base-frame,stack-base
        assert original[base][:left]==reference[base][:left] and original[base][right:]==reference[base][right:]
        ctypes.memmove(base,bytes(initial[base]),length)
        calls=[]
        def callback(kind,a,b):
            calls.append((kind,a,b))
            return 0
        hook=HOOK(callback);library.sf_test_multi_set_hook(hook)
        function(multi,0,sprites)
        assert calls==[(3 if native else 0x103,entry,raised.value.pc)]
        actual=ctypes.string_at(base,length)
        assert actual[:left]==original[base][:left] and actual[right:]==original[base][right:]

@pytest.mark.parametrize('build_name',list(HASHES))
def test_SpriteCreateMulti_negative_original_long_loop(sandbox,build_name):
    image=image_data(build_name);prototype=build_name.startswith('prototype')
    base,length=sandbox;stack=base+length-0x40
    entry,size=(0x80039e4c,364) if prototype else (0x80039778,296)
    code=image['data'][entry-image['load']:entry-image['load']+size]
    origin=0x8012c7f8 if prototype else 0x8012c7b0
    get_xy=0x800d7efc if prototype else 0x800de2dc
    list_add=0x800d8200 if prototype else 0x800de5e0
    for count in [-1,-2,-2147483648]:
        buffers={base:bytearray(length),origin:bytearray(4)};m=Memory(buffers)
        multi=base+0x100;sprites=base+0x1000
        c=Contract(m,'SpriteCreateMulti',base,multi,origin,0,prototype,base+0x2f70)
        def get(arguments,mem,mem_base):
            m.write(arguments[1],0)
            c.gets+=1
            return 0
        with pytest.raises(RuntimeError,match='step limit'):
            execute(code,entry,[multi,u32(count),sprites],buffers[base],base,max_steps=512,
                    stack_pointer=stack,global_pointer=image['gp'],data_regions={origin:buffers[origin]},
                    hooks={get_xy:get,list_add:lambda args,mem,mem_base:c.list_add(args[0],args[1])})
        assert c.adds>0 if prototype else c.gets>0
        reference={base:bytearray(length),origin:bytearray(4)}
        c=Contract(Memory(reference),'SpriteCreateMulti',base,multi,origin,0,prototype,base+0x2f70)
        with pytest.raises(RuntimeError,match='step limit'):model(c,[multi,count,sprites],step_limit=16)

@pytest.mark.parametrize('name',['SpriteSetMultiXY','SpriteShowMulti'])
def test_multi_prototype_cycle_original_is_unbounded(sandbox,name):
    image=image_data('prototype-1998-11-11')
    base,length=sandbox;origin=0x8012c7f8
    buffers={base:bytearray(length),origin:bytearray(4)};m=Memory(buffers)
    multi,nodes,sprite,window=base+0x100,base+0x2000,base+0x1000,base+0x2f70
    m.write(multi+4,nodes);m.write(nodes,sprite);m.write(nodes+8,nodes)
    c=Contract(m,name,base,multi,origin,0,True,window)
    args=[multi,1,-1] if name=='SpriteSetMultiXY' else [window,multi]
    entry,size=(META[name][2],META[name][3])
    code=image['data'][entry-image['load']:entry-image['load']+size]
    with pytest.raises(RuntimeError,match='step limit'):
        execute(code,entry,[u32(v) for v in args],buffers[base],base,max_steps=512,
                stack_pointer=base+length-0x40,global_pointer=image['gp'],
                data_regions={origin:buffers[origin]},hooks={0x800d8200:lambda arguments,mem,mem_base:c.list_add(arguments[0],arguments[1])})
    with pytest.raises(RuntimeError,match='step limit'):model(c,args,step_limit=16)

@pytest.mark.parametrize('fixture',['native','prototype_native'])
@pytest.mark.parametrize('name',list(META))
def test_multi_dispatch_arity(request,fixture,name):
    library=request.getfixturevalue(fixture)
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    argc=META[name][-1];target=META[name][0]
    args=(ctypes.c_uint32*3)(0,0,0);result=ctypes.c_uint32(0xdeadbeef)
    for count in range(argc):
        assert dispatcher(target,count,args,ctypes.byref(result))==-argc
        assert result.value==0xdeadbeef
    assert dispatcher(target,argc,None,ctypes.byref(result))==-argc
    assert result.value==0xdeadbeef
