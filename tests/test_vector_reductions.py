"""Original/model/true-host/guest/dispatch, exact wrap and sequential aliasing."""
import ctypes,json,mmap,random,struct,sys
from functools import lru_cache
from pathlib import Path
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MASK=0xffffffff
META={'EGSMath_VectorFIXtoINT':(0x800d9500,0x800d30bc,128,12),'EGSMath_VectorHalf':(0x800d9de4,0x800d3944,128,1)}
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];PATHS=['native','guest','dispatch']
def signed(x):return ctypes.c_int32(x).value
def api(lib,name,args,result=ctypes.c_int32):
    fn=getattr(lib,name);fn.argtypes=list(args);fn.restype=result;return fn
@lru_cache(maxsize=None)
def original(version,name):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.is_file():pytest.skip('Original input not supplied locally')
    im=exe_info(path);manifest=json.loads((ROOT/'config/recovered_functions.json').read_text());proto=version.startswith('prototype');assert im['sha256']==manifest['prototype_exe_sha256'if proto else'retail_exe_sha256'];ret,pro,size,shift=META[name];entry=pro if proto else ret
    return im['data'][entry-im['load']:entry-im['load']+size],entry,im['gp']
def reduced(word,shift):
    value=signed(word)
    if value>=0:return value>>shift
    wrapped=signed((-value)&MASK)
    return(-(wrapped//(1<<shift)))&MASK
def reference(name,initial,base,source,output):
    data=bytearray(initial);shift=META[name][3]
    for i in range(3):
        value=struct.unpack_from('<I',data,source-base+4*i)[0]
        struct.pack_into('<I',data,output-base+4*i,reduced(value,shift))
    return data
def call(lib,name,path,source,output,actual_source=None,actual_output=None):
    if path=='native':return api(lib,name,[ctypes.c_void_p]*2)(actual_source or source,actual_output or output)&MASK
    if path=='guest':return api(lib,'sf_'+name,[ctypes.c_uint32]*2)(source,output)&MASK
    args=(ctypes.c_uint32*2)(source,output);result=ctypes.c_uint32(0xdeadbeef)
    assert api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)])(META[name][0],2,args,ctypes.byref(result))==1
    return result.value
def exercise(lib,name,version,path,base,actual_base,cases):
    code,entry,gp=original(version,name);rng=random.Random('vector reductions '+name);deltas=[-16,-12,-8,-4,0,4,8,12,16,64];observed=set()
    edge=[0,1,MASK,0x7fffffff,0x80000000,0x80000001,2,3,0xfffffffd,4095,4096,4097,0xfffff001,0xfffff000,0xffffefff]
    for case in range(cases):
        source=base+128;output=source+deltas[case%len(deltas)];initial=bytearray(rng.randbytes(512))
        values=[edge[(case+i)%len(edge)]if case<256 else rng.getrandbits(32)for i in range(3)];struct.pack_into('<3I',initial,128,*values)
        expected=reference(name,initial,base,source,output);access=[];regs=[]
        returned,after=execute(code,entry,[source,output],initial.copy(),base,global_pointer=gp,registers_out=regs,access_log=access)
        detail=(name,version,path,case)
        assert returned==0 and after==expected,detail
        assert access==[item for i in range(3)for item in[('read',source+4*i,4),('write',output+4*i,4)]],detail
        assert regs[16:24]==[0]*8 and regs[28]==gp and regs[29]==0 and regs[30]==0
        ctypes.memmove(actual_base,bytes(initial),512)
        assert call(lib,name,path,source,output,actual_base+128,actual_base+output-base)==0 and ctypes.string_at(actual_base,512)==bytes(expected),detail
        assert expected[:output-base]==initial[:output-base]and expected[output-base+12:]==initial[output-base+12:]
        observed.add(output-source)
    assert observed==set(deltas)
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('name',list(META))
@pytest.mark.parametrize('path',PATHS)
def test_reductions_original(request,sandbox,version,name,path):
    lib=request.getfixturevalue('prototype_native'if version.startswith('prototype')else'native');base,size=sandbox
    exercise(lib,name,version,path,base,base,2048)
@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
@pytest.mark.parametrize('path',PATHS)
def test_reductions_high_native_windows(request,prototype,name,path):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');version=VERSIONS[0]if prototype else VERSIONS[1]
    backing=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(backing);address=ctypes.addressof(view);assert address>MASK
    base=api(lib,'sf_draft_guest_address',[ctypes.c_void_p],ctypes.c_uint32)(address);assert 0xf0000000<=base<0xf0400000
    exercise(lib,name,version,path,base,address,64)
    del view
@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
def test_reductions_dispatch_snapshot_and_result_aliases(request,sandbox,prototype,name):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');base,size=sandbox
    fn=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]);args=(ctypes.c_uint32*2)(base+128,base+132);result=ctypes.c_uint32(0xdeadbeef)
    for count,pointer in[(0,args),(1,args),(2,None)]:assert fn(META[name][0],count,pointer,ctypes.byref(result))==-2 and result.value==0xdeadbeef
    assert fn(0xdeadbeef,2,args,ctypes.byref(result))==0 and result.value==0xdeadbeef
    for result_at in[base+64,base+128,base+132,base+144]:
        data=bytearray(bytes(range(256))*2);struct.pack_into('<3I',data,128,0x80000000,0xffffffff,0x7fffffff);struct.pack_into('<2I',data,64,base+128,base+132)
        expected=reference(name,data,base,base+128,base+132);struct.pack_into('<I',expected,result_at-base,0)
        ctypes.memmove(base,bytes(data),512)
        assert fn(META[name][0],2,ctypes.cast(base+64,ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(result_at,ctypes.POINTER(ctypes.c_uint32)))==1
        assert ctypes.string_at(base,512)==bytes(expected)
        ctypes.memmove(base,bytes(data),512);expected=reference(name,data,base,base+128,base+132)
        assert fn(META[name][0],2,ctypes.cast(base+64,ctypes.POINTER(ctypes.c_uint32)),None)==1 and ctypes.string_at(base,512)==bytes(expected)
@pytest.mark.parametrize('name',list(META))
def test_int_min_division_and_snapshot_are_wrong(name):
    shift=META[name][3]
    assert reduced(0x80000000,shift)==(0x80000 if shift==12 else 0x40000000)
    assert reduced(0x80000000,shift)!=(int(-2147483648/(1<<shift))&MASK)
    base=0x81000000;source=base+32;output=source+4;data=bytearray(128);struct.pack_into('<3I',data,32,4096,8192,12288)
    expected=reference(name,data,base,source,output);wrong=data.copy();snapshot=struct.unpack_from('<3I',data,32)
    for i,value in enumerate(snapshot):struct.pack_into('<I',wrong,output-base+4*i,reduced(value,shift))
    assert expected!=wrong
