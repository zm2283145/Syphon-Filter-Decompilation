"""Authored state: signed index, all signed-half classes, wrap and control aliases.

Ready to reuse root native/prototype_native/sandbox/psx_globals fixtures.
No original payload, tables or SDK hooks are embedded.
"""
from pathlib import Path
import ctypes,functools,mmap,random,struct,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/recovered_functions.json').is_file());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];ROUTES=['native','guest','dispatch'];MASK=0xffffffff
CLASSES={14,24,34,93,95,115,116,119}
def signed16(value):return((value&0x7fff)-(value&0x8000))
def norm(address):return address|0x80000000 if address<0x200000 else address
def controls(proto):return(0x8010f660,0x80110490)if proto else(0x80115ccc,0x80116b98)
@functools.lru_cache(None)
def image(version):
    path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    im=exe_info(path);assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if version.startswith('prototype')else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e');return im
class State:
    def __init__(self,regions):self.regions=regions
    def locate(self,a,n):
        a=norm(a)
        for base,data in self.regions.items():
            if base<=a and a+n<=base+len(data):return data,a-base
        raise ValueError(('unmapped authored state',hex(a),n))
    def get(self,a,n=4):d,o=self.locate(a,n);return int.from_bytes(d[o:o+n],'little')
    def put(self,a,value,n=4):d,o=self.locate(a,n);d[o:o+n]=(value&((1<<(n*8))-1)).to_bytes(n,'little')
    def install(self):
        for a,data in self.regions.items():ctypes.memmove(a,bytes(data),len(data))
    def assert_host(self):
        for a,data in self.regions.items():assert ctypes.string_at(a,len(data))==bytes(data),hex(a)
def state(base,length,proto,case,rng):
    obj,model=controls(proto);regions={base:bytearray(rng.randbytes(length)),obj&~0xff:bytearray(rng.randbytes(256)),model&~0xff:bytearray(rng.randbytes(256))};m=State(regions)
    edge=[0,1,0xffff,0x8000,0x7fff,666,0x10000+666,0xffff0000,0x12348000]
    index=edge[case%len(edge)]if case%3 else rng.getrandbits(32);record=[base+0x400,obj,model][case%3]
    value=[0,1,14,24,34,93,95,115,116,119,0x7fff,0x8000,0xffff,rng.getrandbits(16)][(case//3)%14]
    target=[base+0x800,model+2,base+0x804][(case//7)%3]
    # Model-pointer upper-half alias: solve base+20*definition == model+2.
    if target==model+2:
        model_base=(value<<16)|2
        definition=(((target-model_base)&MASK)//4*pow(5,-1,1<<30))&((1<<30)-1)
        record=base+0x400
    elif record==model:
        definition=(target*pow(21,-1,1<<32))&MASK;model_base=definition
    elif record==obj:
        definition=(record-76*signed16(index))&MASK;model_base=(target-20*definition)&MASK
    else:
        definition=[0,1,MASK,0x80000000,rng.getrandbits(32)][case%5];model_base=(target-20*definition)&MASK
    object_base=(record-76*signed16(index))&MASK
    # Include physical aliases only when they still resolve into authored RAM.
    if case%5==0 and record==base+0x400:
        record=0x40000+(case%64)*4;regions[0x80040000]=bytearray(512);object_base=(record-76*signed16(index))&MASK
    m.put(obj,object_base);m.put(model,model_base)
    if record!=obj and record!=model:m.put(record,definition)
    m.put(target,value,2)
    args=[base+0x100,obj,model,record][case%4]
    if args==base+0x100:m.put(args,index)
    elif args in(obj,model):
        # Keep argument/global aliases coherent instead of discarding almost
        # all of them as unmapped. An object-base word aliases its own argument
        # when base+76*signed16(base)==record; solve the low16 congruence77*i.
        record=base+0x400;m.put(record,definition)
        if args==obj:
            low=((record&65535)*pow(77,-1,65536))&65535
            m.put(obj,(record-76*signed16(low))&MASK)
        else:m.put(obj,(record-76*signed16(m.get(model)))&MASK)
    else:m.put(obj,(record-76*signed16(m.get(args)))&MASK)
    index=m.get(args);out=[base+0x180,obj,model,target&~3,args][(case//5)%5]
    return m,index,args,out
def expected(m,proto,index):
    obj,model=controls(proto)
    if signed16(index)==666:return 0,[]
    record=(m.get(obj)+76*signed16(index))&MASK;definition=m.get(record);at=(m.get(model)+20*definition)&MASK;value=signed16(m.get(at,2))
    return int(value in CLASSES),[('read',obj,4),('read',record,4),('read',model,4),('read',at,2)]
def original(im,proto,m,index,base,length):
    entry=0x80016f84 if proto else 0x800172b4;body=im['data'][entry-im['load']:entry-im['load']+220];log=[];regs=[];trace=[]
    # Low physical aliases need an interpreter data view at their actual address.
    extra={a:b for a,b in m.regions.items()if a!=base}
    if 0x80040000 in extra:extra[0x40000]=extra.pop(0x80040000)
    result,_=execute(body,entry,[index],m.regions[base],base,max_steps=96,stack_pointer=base+length-0x40,global_pointer=im['gp'],data_regions=extra,access_log=log,registers_out=regs,call_trace=trace)
    assert trace==[]and regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==base+length-0x40 and regs[30]==0
    return result,log
def call(lib,route,index,args,out):
    if route=='dispatch':
        fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
        p=ctypes.cast(out,ctypes.POINTER(ctypes.c_uint32));assert fn(0x800172b4,1,ctypes.cast(norm(args),ctypes.POINTER(ctypes.c_uint32)),p)==1;return p[0]
    fn=getattr(lib,('sf_'if route=='guest'else'')+'LevelGameObjectIsInvisibleClass');fn.argtypes=[ctypes.c_int16];fn.restype=ctypes.c_uint32;return fn(signed16(index))
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGameObjectIsInvisibleClass_original(request,sandbox,psx_globals,version,route):
    base,length=sandbox;proto=version.startswith('prototype');im=image(version);lib=request.getfixturevalue('prototype_native'if proto else'native');rng=random.Random('invisible alias '+version);done=attempts=0;sentinels=aliases=physical=negative=0
    while done<1024:
        case=attempts;attempts+=1;assert attempts<20000
        m,index,args,out=state(base,length,proto,case,rng)
        try:value,log=expected(m,proto,index)
        except ValueError:continue
        observed,observed_log=original(im,proto,m,index,base,length)
        assert observed==value and observed_log==log,(version,route,case,hex(index))
        m.install();assert call(lib,route,index,args,norm(out))==value
        if route=='dispatch':m.put(out,value)
        m.assert_host();sentinels+=signed16(index)==666;negative+=signed16(index)<0;aliases+=args in controls(proto);physical+=any(a<0x200000 for op,a,n in log);done+=1
    assert sentinels and aliases and physical and negative
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGameObjectIsInvisibleClass_all_signed_classes(request,sandbox,psx_globals,route):
    base,length=sandbox;obj,model=controls(False);lib=request.getfixturevalue('native');im=image('retail-1.0')
    m=State({base:bytearray(length),obj&~0xff:bytearray(256),model&~0xff:bytearray(256)});m.put(obj,base+0x400);m.put(model,base+0x800);m.put(base+0x400,0);m.put(base+0x100,0);m.install()
    for word in range(65536):
        m.put(base+0x800,word,2);value,log=expected(m,False,0);observed,actual_log=original(im,False,m,0,base,length);assert actual_log==log and observed==value
        ctypes.c_uint16.from_address(base+0x800).value=word
        assert call(lib,route,0,base+0x100,base+0x180)==value
        assert ctypes.c_uint16.from_address(base+0x800).value==word
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGameObjectIsInvisibleClass_sentinel_needs_no_tables(request,sandbox,psx_globals,version,route):
    base,length=sandbox;proto=version.startswith('prototype');obj,model=controls(proto);lib=request.getfixturevalue('prototype_native'if proto else'native');im=image(version)
    for upper in [0,1,0x7fff,0x8000,0xffff]:
        m=State({base:bytearray(length),obj&~0xff:bytearray(256),model&~0xff:bytearray(256)});m.put(obj,0);m.put(model,MASK);index=upper<<16|666;m.put(base+0x100,index)
        observed,log=original(im,proto,m,index,base,length);assert observed==0 and log==[];m.install();assert call(lib,route,index,base+0x100,base+0x180)==0
@pytest.mark.parametrize('fixture',['native','prototype_native'])
def test_LevelGameObjectIsInvisibleClass_dispatch_arity(request,fixture):
    lib=request.getfixturevalue(fixture);fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
    a=(ctypes.c_uint32*1)(666);out=ctypes.c_uint32(0xdeadbeef)
    for count,pointer in[(0,a),(1,None)]:assert fn(0x800172b4,count,pointer,ctypes.byref(out))==-1 and out.value==0xdeadbeef
    assert fn(0xdeadbeef,0,None,ctypes.byref(out))==0 and out.value==0xdeadbeef

@pytest.fixture(scope='session')
def invisible_high_tables():
    owners=[];addresses=[]
    for _ in range(2):
        backing=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(backing)
        owners.extend([backing,view]);addresses.append(ctypes.addressof(view))
    if any(a<=MASK for a in addresses):pytest.skip('Requires64-bit native table pointers')
    return owners,addresses

@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('route',ROUTES)
def test_LevelGameObjectIsInvisibleClass_high_native_table_windows(request,sandbox,psx_globals,invisible_high_tables,version,route):
    """Existing host-token extension; not a PS1 hardware-address claim."""
    owners,hosts=invisible_high_tables;base,length=sandbox;proto=version.startswith('prototype');obj,model=controls(proto);lib=request.getfixturevalue('prototype_native'if proto else'native');im=image(version)
    address=lib.sf_draft_guest_address;address.argtypes=[ctypes.c_void_p];address.restype=ctypes.c_uint32;tokens=[address(p)for p in hosts];assert all(0xf0000000<=p<0xf0400000 for p in tokens)
    for case,index in enumerate([0,1,0xffffffff,0x8000,0x7fff,0x12348000,0xffff029a,0x10000]):
        regions={base:bytearray(length),obj&~0xff:bytearray(256),model&~0xff:bytearray(256),tokens[0]:bytearray(0x10000),tokens[1]:bytearray(0x10000)};m=State(regions);definition=[0,MASK,0x80000000,0x12345678][case%4];value=[14,24,34,0xffff,0x8000,119,0,93][case]
        m.put(obj,(tokens[0]+0x100-76*signed16(index))&MASK);m.put(tokens[0]+0x100,definition);m.put(model,(tokens[1]+0x200-20*definition)&MASK);m.put(tokens[1]+0x200,value,2);m.put(base+0x100,index)
        expected_value,log=expected(m,proto,index);observed,actual_log=original(im,proto,m,index,base,length);assert observed==expected_value and actual_log==log
        for a,data in regions.items():ctypes.memmove(hosts[tokens.index(a)]if a in tokens else a,bytes(data),len(data))
        assert call(lib,route,index,base+0x100,base+0x180)==observed
        if route=='dispatch':m.put(base+0x180,observed)
        for a,data in regions.items():assert ctypes.string_at(hosts[tokens.index(a)]if a in tokens else a,len(data))==bytes(data)
