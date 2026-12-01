"""Complete original leaf vs authored model and true native/bridge/dispatch.

No numerical hooks or original data payload. All inputs/state are authored.
"""
import ctypes,hashlib,json,random,struct,sys
from functools import lru_cache
from pathlib import Path
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').exists());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
META={'SetNextTickAllowMsgLongText':(0x8008be60,0x8008a4a0),'EGSDisplayRegisterFaceCollisionAnim':(0x800cc72c,0x800c6ec8),'EGSDisplayRegisterSnifferAnim':(0x800d0d9c,0x800cb06c)}
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];PATHS=['native_layout','xport_bridge','xport_dispatch'];GB=0x80100000;GS=0x40000;MASK=0xffffffff
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
def api(lib,name,args,result):
    function=getattr(lib,name);function.argtypes=args;function.restype=result;return function
@lru_cache(maxsize=None)
def original(version,name):
    prototype=version.startswith('prototype');path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==MANIFEST['prototype_exe_sha256'if prototype else'retail_exe_sha256']
    size=12 if name=='EGSDisplayRegisterSnifferAnim'else 32
    entry=META[name][prototype];code=image['data'][entry-image['load']:entry-image['load']+size];words=struct.unpack('<'+'I'*(size//4),code);sx=lambda word:((word&65535)^32768)-32768
    slot=next(row for row in json.loads((ROOT/'config/ps1_matching.json').read_text())['functions']if row['name']==name)
    assert hashlib.sha256(code).hexdigest()==slot['prototype_target_sha256'if prototype else'target_sha256']
    if name=='EGSDisplayRegisterSnifferAnim':
        assert words[0]>>26==43 and(words[0]>>21)&31==28 and(words[0]>>16)&31==4 and words[1:]==(0x03e00008,0)
        bindings=[image['gp']+sx(words[0])]
    elif name=='SetNextTickAllowMsgLongText':
        assert words[0]>>26==35 and(words[0]>>21)&31==28 and words[5]>>26==43 and sx(words[0])==sx(words[5]);bindings=[image['gp']+sx(words[0])]
    else:
        assert words[1]>>26==43 and(words[1]>>21)&31==28 and words[2]>>26==15 and words[4]>>26==15
        bindings=[image['gp']+sx(words[1]),((words[2]&65535)<<16)+sx(words[3]),((words[4]&65535)<<16)+sx(words[5])]
    return entry,code,image['gp'],bindings
def model(name,word,globals,bindings):
    accesses=[]
    if name=='EGSDisplayRegisterSnifferAnim':
        struct.pack_into('<I',globals,bindings[0]-GB,word);accesses.append(('write',bindings[0],4));result=None
    elif name=='SetNextTickAllowMsgLongText':
        old=struct.unpack_from('<I',globals,bindings[0]-GB)[0];accesses.append(('read',bindings[0],4));result=int(old<word)
        if result:struct.pack_into('<I',globals,bindings[0]-GB,word);accesses.append(('write',bindings[0],4))
    else:
        result=1
        for address,value in zip(bindings,[1,word,word]):struct.pack_into('<I',globals,address-GB,value);accesses.append(('write',address,4))
    return result,accesses
def call(lib,name,path,word):
    void=name=='EGSDisplayRegisterSnifferAnim'
    if path!='xport_dispatch':return api(lib,('sf_'if path=='xport_bridge'else'')+name,[ctypes.c_uint32],None if void else ctypes.c_uint32)(word)
    result=ctypes.c_uint32(0xdeadbeef);args=(ctypes.c_uint32*1)(word)
    dispatch=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    assert dispatch(META[name][0],1,args,ctypes.byref(result))==1
    if void:
        assert result.value==0 # Authored void-dispatch policy, not original v0.
        return None
    return result.value

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',list(META))
def test_helpers(request,sandbox,psx_globals,version,implementation,name):
    lib=request.getfixturevalue('prototype_native'if version.startswith('prototype')else'native');entry,code,gp,bindings=original(version,name);base,size=sandbox
    assert psx_globals[0]<=GB and GB+GS<=psx_globals[0]+psx_globals[1]
    rng=random.Random(version+name);edges=[0,1,MASK,0xfffffffe,0x7fffffff,0x80000000,0x80000001,0x100,0xff,0xffff,0xffff0000,0x801168c8,0x8012fa40,0xf0000000]
    pattern=bytes(range(256));guard=pattern*(GS//256);heap=bytearray(pattern*(size//256))
    for case in range(512):
        globals=bytearray(guard);word=edges[case%len(edges)]if case<196 or case%2 else rng.getrandbits(32)
        for address in bindings:struct.pack_into('<I',globals,address-GB,rng.getrandbits(32))
        if name=='SetNextTickAllowMsgLongText':struct.pack_into('<I',globals,bindings[0]-GB,edges[(case//len(edges))%len(edges)]if case<196 else rng.getrandbits(32))
        expected=globals.copy();result,footprint=model(name,word,expected,bindings);actual=globals.copy();log=[];registers=[]
        original_result,original_heap=execute(code,entry,[word],heap.copy(),base,global_pointer=gp,stack_pointer=base+size-16,data_regions={GB:actual},registers_out=registers,access_log=log,max_steps=32)
        assert(result is None or original_result==result)and actual==expected and original_heap==heap and log==footprint,(version,name,case,'original/model')
        assert registers[4]==word and registers[28]==gp and registers[29]==base+size-16 and registers[16:24]==[0]*8
        ctypes.memmove(GB,bytes(globals),GS);ctypes.memmove(base,bytes(heap),size)
        assert call(lib,name,implementation,word)==result,(version,implementation,name,case,'full-v0')
        assert ctypes.string_at(GB,GS)==expected and ctypes.string_at(base,size)==heap,(version,implementation,name,case,'complete state')

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
def test_dispatch_validation_and_extra_args(request,psx_globals,prototype,name):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');version=VERSIONS[0]if prototype else VERSIONS[1];_,_,_,bindings=original(version,name)
    dispatch=api(lib,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    state=bytes([0x5a])*GS;ctypes.memmove(GB,state,GS);result=ctypes.c_uint32(0xdeadbeef);args=(ctypes.c_uint32*3)(MASK,0x12345678,0x87654321)
    for count,pointer in [(0,args),(1,None),(0,None)]:
        assert dispatch(META[name][0],count,pointer,ctypes.byref(result))==-1 and result.value==0xdeadbeef and ctypes.string_at(GB,GS)==state
    # The shared dispatch API requires a writable result pointer; the private
    # rehearsal's optional-result convention is not part of this interface.
    expected=bytearray(state);expected_result,_=model(name,MASK,expected,bindings)
    assert dispatch(META[name][0],3,args,ctypes.byref(result))==1 and result.value==(0 if expected_result is None else expected_result)and ctypes.string_at(GB,GS)==expected
    if name=='EGSDisplayRegisterSnifferAnim':
        assert dispatch(META[name][0],1,args,None)==-1 and ctypes.string_at(GB,GS)==expected
    result.value=0xdeadbeef
    assert dispatch(0xdeadbeef,1,args,ctypes.byref(result))==0 and result.value==0xdeadbeef

def test_unsigned_and_whole_word_negative_controls():
    bindings=[GB+4];state=bytearray(16);struct.pack_into('<I',state,4,0x80000000)
    before=state.copy();result,_=model('SetNextTickAllowMsgLongText',0x7fffffff,state,bindings)
    assert result==0 and state==before # signed comparison would overwrite.
    other=bytearray(64);result,_=model('EGSDisplayRegisterFaceCollisionAnim',0xfedcba98,other,[GB,GB+16,GB+48])
    assert result==1 and struct.unpack_from('<I',other,16)[0]==0xfedcba98 and struct.unpack_from('<I',other,48)[0]==0xfedcba98
