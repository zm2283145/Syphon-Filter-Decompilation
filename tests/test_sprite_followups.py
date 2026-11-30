"""Shared-fixture original/native/guest/dispatch tests, including externalword42."""
import ctypes,random,sys
from pathlib import Path
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(Path(__file__).resolve().parent))
from compare_builds import exe_info
from mips_leaf import execute
from sprite_followup_model import Memory,model,state,u32
HASHES={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85','retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}
ENTRIES={'BulletTextureGet':(0x80039f84,0x8003a65c,88),'SpriteFootFxTextureGet':(0x8003a02c,0x8003a704,36),'SpriteInitTemporary':(0x8003a050,0x8003a728,64),'SpriteDisposeTemporary':(0x8003a1a8,0x8003a880,256)}
def image_for(version):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==HASHES[version];return image
def addresses(prototype):return [0x80105e44,0x80116b50,0x80116c58,0x80116cb0,0x801173e8] if prototype else [0x8010c27c,0x8011a9c8,0x8011aad0,0x8011ab28,0x8011b260]
@pytest.mark.parametrize('name',list(ENTRIES))
@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_sprite_followup_original(request,sandbox,psx_globals,name,build_name,implementation):
    image=image_for(build_name);prototype=build_name.startswith('prototype');bound=addresses(prototype)
    ids,bullet,foot,pool,table=bound;region=pool-64
    assert psx_globals[0]<=ids and region+64+1848+172+64<=sum(psx_globals)
    library=request.getfixturevalue('prototype_native' if prototype else 'native')
    library.sf_test_sprite_followup_global.argtypes=[ctypes.c_uint32];library.sf_test_sprite_followup_global.restype=ctypes.c_size_t
    host=[library.sf_test_sprite_followup_global(i) for i in range(5)]
    native=implementation=='native_layout';dispatch=implementation=='xport_dispatch';init=name=='SpriteInitTemporary';pointer=name in ['BulletTextureGet','SpriteFootFxTextureGet']
    function=getattr(library,name if native else 'sf_'+name)
    function.argtypes=[] if init else [ctypes.c_void_p if native and name=='SpriteDisposeTemporary' else ctypes.c_uint32]
    function.restype=None if init else (ctypes.c_void_p if native and pointer else ctypes.c_int32 if name=='SpriteDisposeTemporary' else ctypes.c_uint32)
    dispatcher=library.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    retail,proto,size=ENTRIES[name];entry=proto if prototype else retail;code=image['data'][entry-image['load']:entry-image['load']+size]
    base,length=sandbox;stack=base+length-0x40;rng=random.Random(name+implementation)
    completed=attempts=boundary_reads=0
    while completed<512:
        case=attempts;attempts+=1;assert attempts<10000
        initial,value=state(name,bound,case,rng);scratch=bytearray(rng.randbytes(length));args_address=base+0x40;result_address=base+0x80
        if dispatch:
            if case%4==0:args_address=ids+4*(case%26)
            elif case%4==1:args_address=table+4*42
            result_address=[base+0x80,args_address,table+4*(case%43),pool+44*(case%42)+40][case%4]
            if not init:
                if base<=args_address<base+length:scratch[args_address-base:args_address-base+4]=u32(value).to_bytes(4,'little')
                else:Memory(initial).write(args_address,value)
        expected_regions={a:b.copy() for a,b in initial.items()};memory=Memory(expected_regions)
        try:expected=model(name,memory,value,bound)
        except ValueError:continue
        original_regions={a:b.copy() for a,b in initial.items()};accesses=[];registers=[]
        observed,after=execute(code,entry,[] if init else [value],scratch.copy(),base,max_steps=4096,stack_pointer=stack,global_pointer=image['gp'],data_regions=original_regions,access_log=accesses,registers_out=registers)
        detail=(name,build_name,implementation,case,hex(value))
        assert accesses==memory.log,detail
        if name=='SpriteDisposeTemporary':
            assert all(table<=a<=table+168 for action,a,width in accesses),detail
        if not init:assert observed==expected,detail
        assert original_regions==expected_regions and after==scratch,detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp'] and registers[29]==stack and registers[30]==0,detail
        for a,data in initial.items():ctypes.memmove(a,bytes(data),len(data))
        ctypes.memmove(base,bytes(scratch),length)
        if native:
            ctypes.memmove(host[0],bytes(initial[ids]),104)
            ctypes.memmove(host[3],bytes(initial[region][64:64+1848]),1848)
            ctypes.memmove(host[4],bytes(initial[region][64+1848:64+1848+172]),172)
        if dispatch:
            args=ctypes.cast(args_address,ctypes.POINTER(ctypes.c_uint32));out=ctypes.cast(result_address,ctypes.POINTER(ctypes.c_uint32))
            assert dispatcher(retail,0 if init else 1,args,out)==1,detail
            result=out[0]
            if base<=result_address<base+length:after[result_address-base:result_address-base+4]=u32(0 if init else observed).to_bytes(4,'little')
            else:Memory(original_regions).write(result_address,0 if init else observed)
            assert result==(0 if init else observed),detail
        else:
            argument=host[3]+u32(value-pool) if native and name=='SpriteDisposeTemporary' else value
            result=function() if init else function(argument)
            if pointer and native:
                result=0 if result is None else u32((bullet if name=='BulletTextureGet' else foot)+(result-host[1 if name=='BulletTextureGet' else 2]))
            if not init:assert u32(result)==observed,detail
        if native:
            assert ctypes.string_at(host[0],104)==bytes(original_regions[ids]),detail
            assert ctypes.string_at(host[3],1848)==bytes(original_regions[region][64:64+1848]),detail
            assert ctypes.string_at(host[4],172)==bytes(original_regions[region][64+1848:64+1848+172]),detail
        else:
            for a,data in original_regions.items():assert ctypes.string_at(a,len(data))==bytes(data),(detail,hex(a))
        assert ctypes.string_at(base,length)==bytes(after),detail
        boundary_reads+=('read',table+168,4)in accesses;completed+=1
    if name=='SpriteDisposeTemporary':assert boundary_reads>0

@pytest.mark.parametrize('fixture',['native','prototype_native'])
@pytest.mark.parametrize('target',[0x80039f84,0x8003a02c,0x8003a1a8],ids=['BulletTextureGet','SpriteFootFxTextureGet','SpriteDisposeTemporary'])
def test_sprite_followup_dispatch_arity(request,fixture,target):
    library=request.getfixturevalue(fixture);dispatch=library.sf_recovered_callbacks
    dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
    args=(ctypes.c_uint32*1)(0);result=ctypes.c_uint32(0xdeadbeef)
    for argc,pointer in [(0,args),(1,None)]:
        assert dispatch(target,argc,pointer,ctypes.byref(result))==-1
        assert result.value==0xdeadbeef

@pytest.mark.parametrize('build_name',list(HASHES))
def test_SpriteDisposeTemporary_malformed_beyond_native_view_original(sandbox,build_name):
    """Original/model only: a malformed header can read beyond the43-word view."""
    image=image_for(build_name);prototype=build_name.startswith('prototype');bound=addresses(prototype)
    ids,bullet,foot,pool,table=bound;base,length=sandbox
    initial={table:bytearray(44*4)};m=Memory(initial)
    m.write(table,43);m.write(table+43*4,1)
    expected={a:b.copy()for a,b in initial.items()};memory=Memory(expected)
    assert model('SpriteDisposeTemporary',memory,pool,bound)==3
    original={a:b.copy()for a,b in initial.items()};accesses=[]
    entry=0x8003a880 if prototype else 0x8003a1a8
    code=image['data'][entry-image['load']:entry-image['load']+256]
    result,after=execute(code,entry,[pool],bytearray(length),base,max_steps=4096,stack_pointer=base+length-0x40,global_pointer=image['gp'],data_regions=original,access_log=accesses)
    assert result==3 and after==bytearray(length) and original==expected
    assert accesses==memory.log
    assert ('read',table+43*4,4)in accesses
    assert ('write',table+42*4,4)in accesses
