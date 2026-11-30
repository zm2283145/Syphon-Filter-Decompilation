"""Whole original texture→real-Hog chain; only BIOS equality/TIM hooks."""
from pathlib import Path
import ctypes,random,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(q for q in OUT.parents if(q/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'));sys.path.insert(0,str(ROOT/'tests'));sys.path.insert(0,str(OUT))
from compare_builds import exe_info
from mips_leaf import execute
from chain_model import Memory,Dependencies,texture_model,initial,slots,norm,HANDLE,IMAGE_A,KEY_A
CREATE_HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,*[ctypes.c_uint32]*4);HOG_HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,*[ctypes.c_uint32]*2)
HASHES={'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e','prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'}
def image(version):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original not supplied')
 im=exe_info(path);assert im['sha256']==HASHES[version];return im
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_SpriteCreateFootFx_real_EGSHogGetBlockByName_EGSTextureCreate_chain(request,sandbox,psx_globals,version,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;names,footfx=slots(proto)
 lib=request.getfixturevalue('prototype_real_texture_hog_native'if proto else'real_texture_hog_native')
 lib.sf_test_sprite_followup_global.argtypes=[ctypes.c_uint32];lib.sf_test_sprite_followup_global.restype=ctypes.c_size_t;hostfootfx=lib.sf_test_sprite_followup_global(2)
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_size_t
 lib.sf_test_creation_hook.argtypes=[CREATE_HOOK];lib.sf_test_hog_hook.argtypes=[HOG_HOOK]
 function=getattr(lib,'SpriteCreateFootFx'if implementation=='native'else'sf_SpriteCreateFootFx');function.argtypes=[ctypes.c_uint32];function.restype=ctypes.c_uint32
 dispatcher=lib.sf_recovered_callbacks;dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
 addresses={'foot':(0x8003a6b4,80),'init':(0x80039dec,96),'texture':(0x800d7944,100),'hog':(0x800d99f0,332)}if proto else{'foot':(0x80039fdc,80),'init':(0x80039718,96),'texture':(0x800ddd24,100),'hog':(0x800dfd64,332)}
 strcmp=0x800e64d4 if proto else 0x800ec884;tim=0x800e3a04 if proto else 0x800e9db4
 def raw(address,size):return im['data'][address-im['load']:address-im['load']+size]
 regions={a:raw(a,n)for label,(a,n)in addresses.items()if label!='foot'};entry,size=addresses['foot'];rng=random.Random('real texture hog '+str(proto));results=set();mutated=0
 for case in range(64):
    start,argptr,resultptr=initial(base,length,proto,case,rng);expected=start.clone();oracle=Dependencies(expected,proto,case);result=texture_model(expected,proto,case,oracle)
    original=start.clone();observed=Dependencies(original,proto,case);calls=[];registers=[]
    returned,after=execute(raw(entry,size),entry,[HANDLE],original.arena,base,max_steps=8192,code_regions=regions,hooks={strcmp:lambda a,m,b:observed.compare(*a[:2]),tim:lambda a,m,b:observed.tim(*a[:2])},call_trace=calls,registers_out=registers,stack_pointer=base+length-0x40,global_pointer=im['gp'],data_regions={0:original.ram,0x80000000:original.ram})
    detail=(version,implementation,case)
    assert returned==result and original.ram==expected.ram and after[:-0x100]==expected.arena[:-0x100],detail
    assert observed.events==oracle.events,detail
    assert sum(a==addresses['hog'][0]for a,args in calls)==2,detail
    assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==base+length-0x40,detail
    ctypes.memmove(0x80000000,bytes(start.ram),0x200000);ctypes.memmove(base,bytes(start.arena),length)
    if implementation=='native':ctypes.memmove(hostfootfx,bytes(start.ram[footfx-0x80000000:footfx-0x80000000+88]),88)
    actual=Memory(start.ram,start.arena,base,footfx,True,hostfootfx if implementation=='native'else None);hostdeps=Dependencies(actual,proto,case);errors=[];archive_calls=[]
    def pointer(word):
        if implementation!='native'or not 0xf0000000<=word<0xf0400000:return word
        host=lib.sf_draft_guest_ptr(word)
        if hostfootfx<=host<hostfootfx+88:return footfx+host-hostfootfx
        if host<=0xffffffff:return host
        raise ValueError('unexpected high host pointer')
    def create_response(kind,a,b,c):
        try:
            if kind==0:archive_calls.append((a,b,c));return 1
            return hostdeps.tim(pointer(a),pointer(b))
        except Exception as e:errors.append(repr(e));return 0xffffffff
    def compare_response(left,right):
        try:return hostdeps.compare(pointer(left),pointer(right))
        except Exception as e:errors.append(repr(e));return 1
    create_hook=CREATE_HOOK(create_response);hog_hook=HOG_HOOK(compare_response);lib.sf_test_creation_hook(create_hook);lib.sf_test_hog_hook(hog_hook)
    if implementation=='dispatch':
        args=ctypes.cast(argptr,ctypes.POINTER(ctypes.c_uint32));out=ctypes.cast(norm(resultptr),ctypes.POINTER(ctypes.c_uint32));assert dispatcher(0x80039fdc,1,args,out)==1 and out[0]==result,detail;expected.write(resultptr,result)
    else:assert function(HANDLE)==result,detail
    assert not errors and not archive_calls,(detail,errors,archive_calls)
    assert lib.sf_test_creation_errors()==lib.sf_test_hog_errors()==0 and hostdeps.events==oracle.events,detail
    actual_ram=bytearray(ctypes.string_at(0x80000000,0x200000))
    if implementation=='native':actual_ram[footfx-0x80000000:footfx-0x80000000+88]=ctypes.string_at(hostfootfx,88)
    assert actual_ram==expected.ram and ctypes.string_at(base,length-0x100)==bytes(expected.arena[:-0x100]),detail
    results.add(result);mutated+=observed.tim_calls>1
 assert results=={0,1}and mutated>0

@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('contract',[False,True])
def test_canonical_hog_never_replaced(request,sandbox,psx_globals,prototype,contract):
 fixture=('prototype_'if prototype else'')+('texture_hog_contract_native'if contract else'real_texture_hog_native');lib=request.getfixturevalue(fixture);base,length=sandbox;names,footfx=slots(prototype)
 state,args,result=initial(base,length,prototype,1,random.Random(12));ctypes.memmove(0x80000000,bytes(state.ram),0x200000);ctypes.memmove(base,bytes(state.arena),length)
 memory=Memory(state.ram,state.arena,base,footfx,True);deps=Dependencies(memory,prototype,1);archive=[]
 def response(kind,a,b,c):archive.append((kind,a,b,c));memory.write(c,0x11223344);return 1
 create_hook=CREATE_HOOK(response);hog_hook=HOG_HOOK(lambda a,b:deps.compare(a,b));lib.sf_test_creation_hook.argtypes=[CREATE_HOOK];lib.sf_test_hog_hook.argtypes=[HOG_HOOK];lib.sf_test_creation_hook(create_hook);lib.sf_test_hog_hook(hog_hook)
 canonical=lib.sf_EGSHogGetBlockByName;canonical.argtypes=[ctypes.c_uint32]*3;canonical.restype=ctypes.c_int32
 output=base+0x200;assert canonical(HANDLE,KEY_A,output)==0 and ctypes.c_uint32.from_address(output).value==IMAGE_A+0x200
 assert archive==[] and len(deps.events)>0
 if contract:
    count=len(deps.events);texture=lib.sf_SpriteInitTextureRam;texture.argtypes=[ctypes.c_uint32]*3;texture.restype=ctypes.c_uint32
    assert texture(HANDLE,KEY_A,output)==0 and ctypes.c_uint32.from_address(output).value==0x11223344
    assert archive==[(0,HANDLE,KEY_A,output)]and len(deps.events)==count
