"""Exact original/native/guest/dispatch comparisons using authored external views."""
import ctypes,random,sys
from pathlib import Path
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from sprite_model import execute,allocation_model,allocation_state,u32,s32

HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
        'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
        'retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}
ENTRIES={'SpriteGet':(0x80039f60,0x8003a638,36,2048),'SpriteGetTemporary':(0x8003a090,0x8003a768,280,1024)}

def image_data(build_name):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path)
    assert image['sha256']==HASHES[build_name]
    return image

def configure(library):
    library.sf_test_sprite_global.argtypes=[ctypes.c_uint32]
    library.sf_test_sprite_global.restype=ctypes.c_size_t
    addresses=[library.sf_test_sprite_global(i) for i in range(3)]
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype=ctypes.c_int32
    return addresses,dispatcher

@pytest.mark.parametrize('name',list(ENTRIES))
@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_sprite_original(request,sandbox,psx_globals,name,build_name,implementation):
    image=image_data(build_name)
    prototype=build_name.startswith('prototype')
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    addresses,dispatcher=configure(library)
    template,pool,table=([0x80115760,0x80116cb0,0x801173e8] if prototype else
                         [0x801195d8,0x8011ab28,0x8011b260])
    region=template-256
    region_size=table+512-region
    assert psx_globals[0]<=region and region+region_size<=sum(psx_globals)
    base,length=sandbox
    stack=base+length-0x40
    retail,proto,size,cases=ENTRIES[name]
    entry=proto if prototype else retail
    code=image['data'][entry-image['load']:entry-image['load']+size]
    native=implementation=='native_layout'
    function=getattr(library,name if native else 'sf_'+name)
    function.argtypes=[ctypes.c_uint32 if name=='SpriteGet' else ctypes.c_int32]
    function.restype=ctypes.c_void_p if native else ctypes.c_uint32
    rng=random.Random('sprite helper '+name+implementation)
    special=[0,1,2,53,122,123,124,0xffffffff,0x80000000,0x7fffffff,0x10000000,0x40000000,0x04000000,0x10000001]
    for case in range(cases):
        initial=bytearray(rng.randbytes(region_size))
        stack_initial=bytearray(rng.randbytes(length))
        if name=='SpriteGet':
            value=special[case] if case<len(special) else rng.getrandbits(32)
        else:
            value,state=allocation_state(case,rng,native)
            for i,item in enumerate(state):initial[table-region+4*i:table-region+4*i+4]=u32(item).to_bytes(4,'little')
        args_address=base+0x40
        result_address=base+0x80
        if implementation=='xport_dispatch':
            # The dispatcher may read the scalar from the allocator map and
            # later overwrite that same word with its result.
            if case%4==0:args_address=table+4*(case%42)
            if case%5==0:result_address=args_address
            elif case%5==1:result_address=table+4*((case//5)%42)
            elif case%5==2:result_address=pool+4*((case//5)%11)
        if region<=args_address<region+region_size:
            initial[args_address-region:args_address-region+4]=u32(value).to_bytes(4,'little')
            # An allocator count in a live map slot could destroy a canonical
            # header/interior and hang. Use the word immediately after the
            # declared42-entry view for allocator input aliases instead.
            if name=='SpriteGetTemporary':
                args_address=table+4*100
                initial[args_address-region:args_address-region+4]=u32(value).to_bytes(4,'little')
                # Restore the canonical table after moving the scalar.
                for i,item in enumerate(state):
                    if i!=100:initial[table-region+4*i:table-region+4*i+4]=u32(item).to_bytes(4,'little')
                if case%5==0:result_address=args_address
        else:stack_initial[args_address-base:args_address-base+4]=u32(value).to_bytes(4,'little')
        original_region=initial.copy()
        original_stack=stack_initial.copy()
        accesses,registers=[],[]
        expected,after=execute(code,entry,[u32(value)],original_stack,base,max_steps=30000,
                               stack_pointer=stack,global_pointer=image['gp'],
                               data_regions={region:original_region},access_log=accesses,registers_out=registers)
        detail=(name,build_name,implementation,case,value)
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        assert after==stack_initial,detail
        reference=initial.copy()
        if name=='SpriteGet':
            modeled=u32(template+44*u32(value))
            log=[]
        else:modeled,log=allocation_model(value,table,pool,reference,region)
        assert expected==modeled and accesses==log and original_region==reference,detail
        ctypes.memmove(base,bytes(stack_initial),length)
        ctypes.memmove(region,bytes(initial),region_size)
        if native:
            for canonical,physical,width in zip([template,pool,table],addresses,[44,1848,168]):
                ctypes.memmove(physical,bytes(initial[canonical-region:canonical-region+width]),width)
        if implementation=='xport_dispatch':
            args=ctypes.cast(args_address,ctypes.POINTER(ctypes.c_uint32))
            result=ctypes.cast(result_address,ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(retail,1,args,result)==1,detail
            actual=result[0]
            if region<=result_address<region+region_size:
                original_region[result_address-region:result_address-region+4]=u32(expected).to_bytes(4,'little')
            else:original_stack[result_address-base:result_address-base+4]=u32(expected).to_bytes(4,'little')
        else:actual=function(u32(value) if name=='SpriteGet' else value)
        if native:
            if not actual:actual=0
            else:
                index=0 if name=='SpriteGet' else 1
                actual=u32([template,pool][index]+u32(actual-addresses[index]))
        assert actual==expected,detail
        actual_region=bytearray(ctypes.string_at(region,region_size))
        if native:
            for canonical,physical,width in zip([template,pool,table],addresses,[44,1848,168]):
                actual_region[canonical-region:canonical-region+width]=ctypes.string_at(physical,width)
        assert actual_region==original_region,detail
        assert ctypes.string_at(base,length)==original_stack,detail

@pytest.mark.parametrize('fixture',['native','prototype_native'])
@pytest.mark.parametrize('target',[0x80039f60,0x8003a090],ids=['SpriteGet','SpriteGetTemporary'])
def test_sprite_dispatch_arity(request,fixture,target):
    library=request.getfixturevalue(fixture)
    _,dispatch=configure(library)
    result=ctypes.c_uint32(0xdeadbeef)
    args=(ctypes.c_uint32*1)(1)
    for argc,pointer in [(0,args),(1,None)]:
        assert dispatch(target,argc,pointer,ctypes.byref(result))==-1
        assert result.value==0xdeadbeef

@pytest.mark.parametrize('build_name',list(HASHES))
def test_SpriteGetTemporary_zero_header_original_does_not_terminate(sandbox,build_name):
    image=image_data(build_name)
    prototype=build_name.startswith('prototype')
    entry=0x8003a768 if prototype else 0x8003a090
    table=0x801173e8 if prototype else 0x8011b260
    pool=0x80116cb0 if prototype else 0x8011ab28
    code=image['data'][entry-image['load']:entry-image['load']+280]
    memory=bytearray(512)
    base,size=sandbox
    with pytest.raises(RuntimeError):
        allocation_model(1,table,pool,memory,table,max_steps=100)
    with pytest.raises((RuntimeError,ValueError),match='[Ss]tep|[Tt]erminat'):
        execute(code,entry,[1],bytearray(size),base,max_steps=1000,
                stack_pointer=base+size-0x40,global_pointer=image['gp'],data_regions={table:memory})
