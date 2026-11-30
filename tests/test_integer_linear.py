"""Original/independent-model/true-host/guest/dispatch, no math hooks."""
import ctypes,json,mmap,random,struct,sys
from functools import lru_cache
from pathlib import Path
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MASK=0xffffffff
META={'EGSMathINT_ValueGetScaleForMultiplication':(0x800da5c0,0x800d434c,104),'EGSMathINT_Solve2LinearEquationsIn2Unknowns':(0x800da52c,0x800d42b8,148)}
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];PATHS=['native','guest','dispatch']
def signed(value):return ctypes.c_int32(value).value
def api(lib,name,args,result=ctypes.c_int32):
    fn=getattr(lib,name);fn.argtypes=list(args);fn.restype=result;return fn
@lru_cache(maxsize=None)
def original(version,name):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.is_file():pytest.skip('Original executable not supplied locally')
    image=exe_info(path);manifest=json.loads((ROOT/'config/recovered_functions.json').read_text());proto=version.startswith('prototype');assert image['sha256']==manifest['prototype_exe_sha256'if proto else'retail_exe_sha256'];ret,pro,size=META[name];entry=pro if proto else ret
    return image['data'][entry-image['load']:entry-image['load']+size],entry,image['gp']
def call(lib,name,path,a,b,actual_a=None,actual_b=None):
    if path=='dispatch':
        args=(ctypes.c_uint32*2)(a,b);result=ctypes.c_uint32(0xdeadbeef)
        assert api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)])(META[name][0],2,args,ctypes.byref(result))==1
        return result.value
    if path=='guest':return api(lib,'sf_'+name,[ctypes.c_int32 if name.endswith('ValueGetScaleForMultiplication')else ctypes.c_uint32,ctypes.c_uint32])(signed(a)if name.endswith('ValueGetScaleForMultiplication')else a,b)&MASK
    return api(lib,name,[ctypes.c_int32 if name.endswith('ValueGetScaleForMultiplication')else ctypes.c_void_p,ctypes.c_void_p])(signed(a)if name.endswith('ValueGetScaleForMultiplication')else(actual_a or a),actual_b or b)&MASK
def reference(name,initial,base,a,b):
    out=bytearray(initial);offset=b-base
    if name.endswith('ValueGetScaleForMultiplication'):
        value=signed(a);magnitude=signed((-value)&MASK)if value<0 else value
        value=0 if magnitude<=0x4000 else 4 if magnitude<=0x40000 else 8 if magnitude<=0x400000 else 12 if magnitude<=0x4000000 else 17
        struct.pack_into('<I',out,offset,value);return 0,out
    coefficients=struct.unpack_from('<6i',initial,a-base);x0,x1,x2,x3,x4,x5=coefficients
    determinant=(x1*x3-x4*x0)&MASK
    values=[determinant,(x5*x1-x2*x4)&MASK,determinant,(x2*x3-x5*x0)&MASK]
    struct.pack_into('<4I',out,offset,*values);return int(determinant==0),out

def exercise(lib,version,name,path,base,actual_base,cases):
    code,entry,gp=original(version,name);rng=random.Random('linear2 scale '+name);size=512
    thresholds=[0,1,0x4000,0x40000,0x400000,0x4000000,0x7fffffff,0x80000000]
    boundary=[]
    for value in thresholds:
        for change in[-1,0,1]:boundary.extend([(value+change)&MASK,(-(value+change))&MASK])
    deltas=[-24,-20,-16,-12,-8,-4,0,4,8,12,16,20,24,28,0x100];paths=set();scales=set()
    for case in range(cases):
        initial=bytearray(rng.randbytes(size));a=base+128;b=a+deltas[case%len(deltas)]
        if name.endswith('ValueGetScaleForMultiplication'):a=boundary[case]if case<len(boundary)else rng.getrandbits(32)
        else:
            edges=[0,1,MASK,0x80000000,0x7fffffff,0xffff0000,0x00010000]
            values=[edges[(case+i)%len(edges)]if case<256 else rng.getrandbits(32)for i in range(6)]
            struct.pack_into('<6I',initial,a-base,*values)
        expected,model=reference(name,initial,base,a,b);regs=[];access=[]
        returned,after=execute(code,entry,[a,b],initial.copy(),base,global_pointer=gp,registers_out=regs,access_log=access)
        detail=(version,name,path,case,a,b)
        assert returned==expected and after==model,detail
        assert regs[16:24]==[0]*8 and regs[28]==gp and regs[29]==0 and regs[30]==0
        if name.endswith('ValueGetScaleForMultiplication'):
            assert access==[('write',b,4)];scales.add(struct.unpack_from('<I',after,b-base)[0])
        else:
            assert [item[1]-a for item in access[:6]]==[4,12,0,16,20,8]and all(item[0]=='read'and item[2]==4 for item in access[:6])
            assert access[6:]==[('write',b+8,4),('write',b,4),('write',b+4,4),('read',b,4),('write',b+12,4)]
        ctypes.memmove(actual_base,bytes(initial),size)
        actual_a=actual_base+a-base if name.endswith('Solve2LinearEquationsIn2Unknowns')else None;actual_b=actual_base+b-base
        assert call(lib,name,path,a,b,actual_a,actual_b)==expected and ctypes.string_at(actual_base,size)==bytes(after),detail
        paths.add(expected)
    if name.endswith('ValueGetScaleForMultiplication'):assert scales=={0,4,8,12,17}if cases>=2048 else scales<=set([0,4,8,12,17])
    elif cases>=2048:assert paths=={0,1}

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('name',list(META))
@pytest.mark.parametrize('path',PATHS)
def test_linear_original(request,sandbox,version,name,path):
    lib=request.getfixturevalue('prototype_native'if version.startswith('prototype')else'native');base,size=sandbox
    exercise(lib,version,name,path,base,base,2048)

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
@pytest.mark.parametrize('path',PATHS)
def test_linear_high_native_windows(request,prototype,name,path):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');version=VERSIONS[0]if prototype else VERSIONS[1]
    backing=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(backing);address=ctypes.addressof(view);assert address>MASK
    base=api(lib,'sf_draft_guest_address',[ctypes.c_void_p],ctypes.c_uint32)(address)
    assert 0xf0000000<=base<0xf0400000 and api(lib,'sf_draft_guest_ptr',[ctypes.c_uint32],ctypes.c_void_p)(base)==address
    exercise(lib,version,name,path,base,address,64)
    del view

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
def test_dispatch_aliases_and_arity(request,sandbox,prototype,name):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');base,size=sandbox;version=VERSIONS[0]if prototype else VERSIONS[1]
    fn=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]);args=(ctypes.c_uint32*2)(base+128,base+256);result=ctypes.c_uint32(0xdeadbeef)
    for count,pointer in[(0,args),(1,args),(2,None)]:assert fn(META[name][0],count,pointer,ctypes.byref(result))==-2 and result.value==0xdeadbeef
    assert fn(0xdeadbeef,2,args,ctypes.byref(result))==0 and result.value==0xdeadbeef
    rng=random.Random('linear2 dispatch result aliases')
    for result_at in[base+64,base+128,base+256,base+264]:
        data=bytearray(rng.randbytes(512));a=0x80000000 if name.endswith('ValueGetScaleForMultiplication')else base+128;b=base+256
        struct.pack_into('<2I',data,64,a,b);returned,expected=reference(name,data,base,a,b);struct.pack_into('<I',expected,result_at-base,returned)
        ctypes.memmove(base,bytes(data),512)
        assert fn(META[name][0],2,ctypes.cast(base+64,ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(result_at,ctypes.POINTER(ctypes.c_uint32)))==1
        assert ctypes.string_at(base,512)==bytes(expected)
        ctypes.memmove(base,bytes(data),512);returned,expected=reference(name,data,base,a,b)
        assert fn(META[name][0],2,ctypes.cast(base+64,ctypes.POINTER(ctypes.c_uint32)),None)==1 and ctypes.string_at(base,512)==bytes(expected)

def test_solver_snapshot_is_required():
    data=bytearray(128);base=0x81000000;source=base+32;output=source+4;struct.pack_into('<6i',data,32,1,2,3,4,5,6)
    returned,expected=reference('EGSMathINT_Solve2LinearEquationsIn2Unknowns',data,base,source,output)
    stale=data.copy();determinant=3;struct.pack_into('<I',stale,output-base+8,determinant);struct.pack_into('<I',stale,output-base,determinant)
    # Reloading coefficients after aliased determinant stores gives a different
    # right-hand numerator. The original captures all6coefficients first.
    values=struct.unpack_from('<6i',stale,32);wrong=(values[5]*values[1]-values[2]*values[4])&MASK
    assert wrong!=struct.unpack_from('<I',expected,output-base+4)[0]and returned==0
