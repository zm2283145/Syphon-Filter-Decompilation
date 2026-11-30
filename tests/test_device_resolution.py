"""Ordered original halfword reads/stores, aliases and full native outputs."""
from pathlib import Path
import ctypes,hashlib,random,sys
import pytest
OUT=Path(__file__).resolve().parent
ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(ROOT/'tests'))
from compare_builds import exe_info
from mips_leaf import execute
VERSIONS=['retail-1.0','retail-1.1','prototype-1998-11-11']
HASHES=['bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e']*2+['ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85']
norm=lambda a:a|0x80000000 if a<0x200000 else a

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',['native','guest','dispatch'])
def test_resolution_original(request,sandbox,psx_globals,version,route):
    proto=version.startswith('prototype');base,length=sandbox
    lib=request.getfixturevalue('prototype_native' if proto else 'native')
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.is_file():pytest.skip('Local original not supplied')
    im=exe_info(path);assert im['sha256']==HASHES[VERSIONS.index(version)]
    entry=0x800d129c if proto else 0x800d7a4c
    width,height=(0x80110208,0x8011020c) if proto else (0x80116890,0x80116894)
    body=im['data'][entry-im['load']:entry-im['load']+32]
    fn=getattr(lib,'EGSDeviceGraphicsGetResolution' if route=='native' else 'sf_EGSDeviceGraphicsGetResolution')
    fn.argtypes=[ctypes.c_void_p]*2;fn.restype=ctypes.c_uint32
    dispatch=lib.sf_recovered_callbacks
    dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    dispatch.restype=ctypes.c_int32
    rng=random.Random('sequential resolution');cross_alias=same=physical=0
    for case in range(512):
        low=bytearray(rng.randbytes(16));regions={base:bytearray(rng.randbytes(length)),width-8:bytearray(rng.randbytes(32)),0:low,0x80000000:low}
        def locate(a):
            a=norm(a)
            for start,data in regions.items():
                if start<=a<a+2<=start+len(data):return data,a-start
            raise AssertionError(hex(a))
        def read(a):d,i=locate(a);return int.from_bytes(d[i:i+2],'little')
        def write(a,v):d,i=locate(a);d[i:i+2]=v.to_bytes(2,'little')
        values=[0,1,0x7fff,0x8000,0xffff,rng.getrandbits(16)]
        write(width,values[case%6]);write(height,values[(case//6)%6])
        pointers=[base+0x100,width,height,width+2,height+2,0,2,4,6]
        a,b=pointers[case%9],pointers[(case//9)%9]
        cross_alias+=a==height;same+=a==b;physical+=a<0x200000 or b<0x200000
        initial={k:bytes(v) for k,v in regions.items()}
        write(a,read(width));write(b,read(height))
        expected={k:bytes(v) for k,v in regions.items()}
        original={k:bytearray(v) for k,v in initial.items() if k not in[0,0x80000000]};ram=bytearray(initial[0]);original[0]=ram;original[0x80000000]=ram
        log=[];registers=[]
        result,_=execute(body,entry,[a,b],original[base],base,max_steps=16,stack_pointer=base+length-64,global_pointer=im['gp'],data_regions={k:v for k,v in original.items() if k!=base},access_log=log,registers_out=registers)
        assert result==0 and {k:bytes(v) for k,v in original.items()}==expected
        assert log==[('read',width,2),('write',a,2),('read',height,2),('write',b,2)]
        assert registers[16:24]==[0]*8 and registers[28]==im['gp'] and registers[29]==base+length-64
        for k,v in initial.items():
            if k:ctypes.memmove(k,v,len(v))
        if route=='dispatch':
            args=(ctypes.c_uint32*2)(a,b);result=ctypes.c_uint32(0xdeadbeef)
            assert dispatch(0x800d7a4c,2,args,ctypes.byref(result))==1 and result.value==0
        else:assert fn(norm(a),norm(b))==0
        for k,v in expected.items():
            if k:assert ctypes.string_at(k,len(v))==v,(version,route,case,hex(a),hex(b),hex(k))
    assert cross_alias and same and physical

@pytest.mark.parametrize('fixture',['native','prototype_native'])
@pytest.mark.parametrize('route',['native','guest'])
def test_true_native_output_pointers(request,psx_globals,fixture,route):
    lib=request.getfixturevalue(fixture);proto=fixture.startswith('prototype')
    w,h=(0x80110208,0x8011020c) if proto else(0x80116890,0x80116894)
    ctypes.c_uint16.from_address(w).value=0xfedc;ctypes.c_uint16.from_address(h).value=0x89ab
    output=(ctypes.c_uint16*8)(*[0xa55a]*8);address=ctypes.addressof(output)
    assert address>0xffffffff
    fn=getattr(lib,'EGSDeviceGraphicsGetResolution' if route=='native' else 'sf_EGSDeviceGraphicsGetResolution');fn.argtypes=[ctypes.c_void_p]*2;fn.restype=ctypes.c_uint32
    assert fn(address+2,address+8)==0
    assert list(output)==[0xa55a,0xfedc,0xa55a,0xa55a,0x89ab,0xa55a,0xa55a,0xa55a]
