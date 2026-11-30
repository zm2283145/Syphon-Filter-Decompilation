"""Original instruction + authored model + true native/guest alias comparisons."""
import ctypes,hashlib,json,random,struct,sys
from functools import lru_cache
from pathlib import Path
import pytest
HERE=Path(__file__).resolve().parent;ROOT=next(p for p in HERE.parents if(p/'config/ps1_matching.json').exists());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from elf32 import function_bytes
from mips_leaf import execute
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1']
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
META={'ParticleInitEmitterPoint':(0x8004c354,0x8004cc28,56,1),'ParticleInitLifeColorNoInfrared':(0x8004c5dc,0x8004ceb0,20,2),
      'ParticleInitDirection':(0x8004c70c,0x8004cfe0,76,3),'ParticleInitNegativeDirection':(0x8004c758,0x8004d02c,88,3)}
PATHS=['native_layout','xport_bridge','xport_dispatch'];GB=0x80100000;GS=0x20000;MASK=0xffffffff
def api(lib,name,args,result):
    fn=getattr(lib,name);fn.argtypes=args;fn.restype=result;return fn
@lru_cache(maxsize=None)
def original_input(build_name,name):
    prototype=build_name.startswith('prototype');retail,proto,size,_=META[name];entry=proto if prototype else retail
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==MANIFEST['prototype_exe_sha256'if prototype else'retail_exe_sha256']
    code=image['data'][entry-image['load']:entry-image['load']+size]
    return entry,code,image['gp']
@lru_cache(maxsize=None)
def data_bindings(build_name):
    def bindings(name):
        _,code,gp=original_input(build_name,name);words=struct.unpack('<'+'I'*(len(code)//4),code);small=[];absolute=[]
        for i,w in enumerate(words):
            if w>>26==43 and(w>>21)&31==28:small.append((gp+(((w&65535)^32768)-32768))&MASK)
            if w>>26==15 and i+1<len(words):
                n=words[i+1]
                if(n>>21)&31==(w>>16)&31 and n>>26 in[9,43]:absolute.append((((w&65535)<<16)+(((n&65535)^32768)-32768))&MASK)
        return small,absolute
    ps,pa=bindings('ParticleInitEmitterPoint');ls,_=bindings('ParticleInitLifeColorNoInfrared');ds,da=bindings('ParticleInitDirection')
    assert len(ps)==1 and len(ls)==3 and len(ds)==2 and len(da)==3
    return dict(point=pa[0],kind=ps[0],direction=da[0],life=ls[0],color=ls[1],fade=ls[2],spread=ds[0],mode=ds[1])
def model(name,args,heap,base,globals,bindings):
    def storage(address):return(globals,address-GB)if GB<=address<GB+GS else(heap,address-base)
    def read(address):data,offset=storage(address);return struct.unpack_from('<I',data,offset)[0]
    def write(address,value):data,offset=storage(address);struct.pack_into('<I',data,offset,value&MASK)
    b=bindings
    if name=='ParticleInitLifeColorNoInfrared':write(b['life'],args[0]);write(b['color'],args[1]);write(b['fade'],0);return None
    source=args[0]
    if name=='ParticleInitEmitterPoint':
        write(b['kind'],0);x,y,z=read(source),read(source+4),read(source+8)
        write(b['point'],x);write(b['point']+4,y);write(b['point']+8,z)
        result=read(source+12);write(b['point']+12,result);return result
    spread=(args[1]^0x80000000)-0x80000000;half=spread>>1;negative=name=='ParticleInitNegativeDirection'
    x=read(source);write(b['direction'],(-x if negative else x)-half)
    y=read(source+4);write(b['direction']+4,(-y if negative else y)-half)
    z=read(source+8);write(b['spread'],spread>>8);write(b['mode'],args[2])
    result=((-z if negative else z)-half)&MASK;write(b['direction']+8,result);return result
def call(lib,name,path,args):
    target,_,_,arity=META[name];void=name=='ParticleInitLifeColorNoInfrared'
    if path=='xport_dispatch':
        fn=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
        result=ctypes.c_uint32(0xdeadbeef);a=(ctypes.c_uint32*arity)(*args);assert fn(target,arity,a,ctypes.byref(result))==1
        return None if void else result.value
    if path=='native_layout':
        types=[ctypes.c_uint32]*2 if void else[ctypes.c_void_p]if arity==1 else[ctypes.c_void_p,ctypes.c_int32,ctypes.c_uint32]
        api(lib,name,types,None)(*args);return None
    types=[ctypes.c_uint32]*arity if arity<3 else[ctypes.c_uint32,ctypes.c_int32,ctypes.c_int32]
    result=api(lib,'sf_'+name,types,None if void else ctypes.c_int32)(*args)
    return None if void else result&MASK

@pytest.mark.parametrize('build_name',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',list(META))
def test_particle_initializers(request,sandbox,psx_globals,build_name,implementation,name):
    lib=request.getfixturevalue('prototype_native'if build_name.startswith('prototype')else'native')
    native_base=api(lib,'sf_test_particle_globals_address',[],ctypes.c_size_t)();assert api(lib,'sf_test_particle_globals_size',[],ctypes.c_uint32)()==GS
    assert psx_globals[0]<=GB and GB+GS<=psx_globals[0]+psx_globals[1]
    entry,code,gp=original_input(build_name,name);b=data_bindings(build_name);base,size=sandbox
    offsets=[base+0x800,*[b['point']+i for i in [-12,-8,-4,0,4,8,12,16]],*[b['direction']+i for i in [-12,-8,-4,0,4,8,12]],
             *[b['kind']+i for i in [-12,-8,-4,0,4]],b['life'],b['color'],b['fade'],b['spread']-8,b['spread']-4,b['spread'],b['mode']-8,b['mode']-4,b['mode']]
    edges=[0,1,MASK,0x80000000,0x7fffffff,0x80000001,0xfffffffe,0x100,0xff,0xffff,0x1ffff,0x3ffff]
    rng=random.Random(name)
    for case in range(1024):
        heap=bytearray(rng.randbytes(size));globals=bytearray(rng.randbytes(GS));expected_globals=globals.copy();expected_heap=heap.copy()
        source=offsets[case%len(offsets)];word=edges[(case//3)%len(edges)]if case%3 else rng.getrandbits(32);mode=edges[(case//7)%len(edges)]if case%5 else rng.getrandbits(32)
        args=[word,mode]if name=='ParticleInitLifeColorNoInfrared'else[source]if name=='ParticleInitEmitterPoint'else[source,word,mode]
        expected=model(name,args,expected_heap,base,expected_globals,b);original_globals=globals.copy();registers=[]
        returned,original_heap=execute(code,entry,args,heap.copy(),base,max_steps=64,stack_pointer=base+size-16,global_pointer=gp,
            data_regions={GB:original_globals},registers_out=registers)
        assert original_globals==expected_globals and original_heap==expected_heap,(build_name,name,case,'model')
        if expected is not None:assert returned==expected
        assert registers[29]==base+size-16 and registers[28]==gp and registers[16:24]==[0]*8
        ctypes.memmove(base,bytes(heap),size);ctypes.memmove(native_base,bytes(globals),GS);ctypes.memmove(GB,bytes(globals),GS)
        actual_args=list(args)
        if implementation=='native_layout'and name!='ParticleInitLifeColorNoInfrared'and GB<=source<GB+GS:actual_args[0]=native_base+source-GB
        result=call(lib,name,implementation,actual_args)
        if implementation!='native_layout':assert result==expected
        active=native_base if implementation=='native_layout'else GB;inactive=GB if implementation=='native_layout'else native_base
        assert ctypes.string_at(active,GS)==expected_globals,(build_name,implementation,name,case,'global aliases')
        assert ctypes.string_at(inactive,GS)==globals
        assert ctypes.string_at(base,size)==expected_heap

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
def test_particle_dispatch_arity(request,prototype,name):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');target,_,_,arity=META[name]
    fn=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    for length in range(arity):
        result=ctypes.c_uint32(0xdeadbeef);args=(ctypes.c_uint32*3)()
        assert fn(target,length,args,ctypes.byref(result))==-arity and result.value==0xdeadbeef
    result=ctypes.c_uint32(0xdeadbeef)
    assert fn(target,arity,None,ctypes.byref(result))==-arity and result.value==0xdeadbeef

def test_ParticleInitEmitterPoint_full_snapshot_negative_control():
    base=0x81000000;heap=bytearray(0x1000);globals=bytearray(GS);b=data_bindings('retail-1.0');source=b['point']-4
    struct.pack_into('<5I',globals,b['point']-GB-4,0x11111111,0x22222222,0x33333333,0x44444444,0x55555555)
    snap=struct.unpack_from('<4I',globals,source-GB);wrong=globals.copy();struct.pack_into('<4I',wrong,b['point']-GB,*snap)
    original_globals=globals.copy();result=model('ParticleInitEmitterPoint',[source],heap,base,globals,b)
    entry,code,gp=original_input('retail-1.0','ParticleInitEmitterPoint')
    original_return,_=execute(code,entry,[source],heap.copy(),base,global_pointer=gp,data_regions={GB:original_globals})
    assert original_globals==globals and original_return==result
    assert globals!=wrong and result==0x33333333 and snap[3]==0x44444444

def test_ParticleInitDirection_snapshot_and_logical_shift_negative_controls():
    base=0x81000000;heap=bytearray(0x1000);globals=bytearray(GS);b=data_bindings('retail-1.0');source=b['direction']-4
    struct.pack_into('<4I',globals,source-GB,1,2,3,4);snap=struct.unpack_from('<3I',globals,source-GB)
    expected=globals.copy();result=model('ParticleInitDirection',[source,0x80000000,0xffffffff],heap,base,expected,b)
    entry,code,gp=original_input('retail-1.0','ParticleInitDirection');original_globals=globals.copy()
    original_return,_=execute(code,entry,[source,0x80000000,0xffffffff],heap.copy(),base,global_pointer=gp,data_regions={GB:original_globals})
    assert original_globals==expected and original_return==result
    half=-0x40000000;wrong_snapshot=tuple((v-half)&MASK for v in snap);actual=struct.unpack_from('<3I',expected,b['direction']-GB)
    assert actual!=wrong_snapshot and result==actual[2]
    assert actual[0]!=(snap[0]-(0x80000000>>1))&MASK
