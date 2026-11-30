"""Original LevelGetModel to real Hog chain; explicit string contracts only."""
from pathlib import Path
import ctypes,mmap,random,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').is_file());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
from hog_model import Memory,Contract,model,state,norm
HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_uint32)
class ModelContract(Contract):
 def __init__(self,m,handle,output,case,profile,global_word):super().__init__(m,handle,output,case,profile);self.global_word=global_word
 def compare(self,left,right):
  result=super().compare(left,right)
  if self.case%3==0:self.m.write(self.global_word,0x11223344^len(self.events))
  return result
@pytest.mark.parametrize('version',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('route',['native','guest','dispatch'])
@pytest.mark.parametrize('profile',['standard','mutation'])
def test_LevelGetModel_real_EGSHogGetBlockByName_original(request,sandbox,psx_globals,version,route,profile):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable unavailable')
 im=exe_info(path);proto=version.startswith('prototype');assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if proto else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e')
 lib=request.getfixturevalue('prototype_native'if proto else'native');base,length=sandbox;entry=0x80016f40 if proto else 0x80017270;helper=0x800d99f0 if proto else 0x800dfd64;strcmp=0x800e64d4 if proto else 0x800ec884;global_word=0x801102fc if proto else 0x801169c8
 def raw(a,n):return im['data'][a-im['load']:a-im['load']+n]
 function=getattr(lib,('sf_'if route!='native'else'')+'LevelGetModel');function.argtypes=[ctypes.c_void_p,ctypes.c_void_p]if route=='native'else[ctypes.c_uint32]*2;function.restype=ctypes.c_uint32
 dispatch=lib.sf_recovered_callbacks;dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32;lib.sf_test_hog_hook.argtypes=[HOOK]
 rng=random.Random('level real hog '+version+profile);done=attempts=alias=mutation=0;results=set()
 while done<128:
  case=attempts;attempts+=1;assert attempts<5000
  start,args,argptr,resultptr=state(base,length,'EGSHogGetBlockByName',case,rng);handle,name,output=args
  if case%9==0:output=global_word
  start.write(global_word,handle);start.write(argptr,name);start.write(argptr+4,output)
  reference=start.clone();expected_contract=ModelContract(reference,handle,output,case,profile,global_word)
  try:
   expected,events=model('EGSHogGetBlockByName',reference,[handle,name,output],expected_contract)
   if expected:reference.write(output,0)
  except ValueError:continue
  original=start.clone();original_contract=ModelContract(original,handle,output,case,profile,global_word);calls=[];registers=[];log=[]
  observed,after=execute(raw(entry,68),entry,[name,output],original.arena,base,max_steps=8192,code_regions={helper:raw(helper,332)},hooks={strcmp:lambda a,m,b:original_contract.compare(*a[:2])},call_trace=calls,registers_out=registers,stack_pointer=base+length-64,global_pointer=im['gp'],data_regions={0:original.ram,0x80000000:original.ram},access_log=log)
  detail=(version,route,profile,case)
  assert observed==expected and original.ram==reference.ram and after[:-256]==reference.arena[:-256],detail
  assert original_contract.events==expected_contract.events and sum(a==helper for a,argv in calls)==1,detail
  assert registers[16:24]==[0]*8 and registers[28]==im['gp']and registers[29]==base+length-64 and registers[30]==0,detail
  # Original stack writes execute; only the known last256B frame area is
  # excluded from heap comparison, as in the retained real-Hog test suite.
  wanted=[('read',global_word,4),*events]+([('write',output,4)]if expected else[])
  assert[e for e in log if not base+length-256<=e[1]<base+length]==wanted,detail
  ctypes.memmove(0x80000000,bytes(start.ram),0x200000);ctypes.memmove(base,bytes(start.arena),length);actual=Memory(start.ram,start.arena,base,True);actual_contract=ModelContract(actual,handle,output,case,profile,global_word);errors=[]
  def callback(left,right):
   try:return actual_contract.compare(left,right)
   except Exception as e:errors.append(repr(e));return 1
  hook=HOOK(callback);lib.sf_test_hog_hook(hook)
  if route=='dispatch':
   target=ctypes.cast(norm(resultptr),ctypes.POINTER(ctypes.c_uint32));assert dispatch(0x80017270,2,ctypes.cast(argptr,ctypes.POINTER(ctypes.c_uint32)),target)==1 and target[0]==observed,detail;reference.write(resultptr,observed)
  else:assert function(name,output)==observed,detail
  assert not errors and lib.sf_test_hog_errors()==0 and actual_contract.events==expected_contract.events,(detail,errors)
  assert ctypes.string_at(0x80000000,0x200000)==bytes(reference.ram)and ctypes.string_at(base,length-256)==bytes(reference.arena[:-256]),detail
  results.add(observed);alias+=output in[global_word,handle,0x80021004,0x80021008,0x8002100c,0x80021010,0x80021040];mutation+=bool(expected_contract.events)and case%3==0;done+=1
 assert results=={0,1,5}and alias>5 and mutation>0

_window_owners=[]
@pytest.mark.parametrize('version',['prototype-1998-11-11','retail-1.0','retail-1.1'])
@pytest.mark.parametrize('route',['native','guest','dispatch'])
def test_LevelGetModel_full_native_pointer_windows(request,sandbox,psx_globals,version,route):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable unavailable')
 im=exe_info(path);proto=version.startswith('prototype');assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if proto else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e')
 lib=request.getfixturevalue('prototype_native'if proto else'native');base,length=sandbox;entry=0x80016f40 if proto else 0x80017270;helper=0x800d99f0 if proto else 0x800dfd64;strcmp=0x800e64d4 if proto else 0x800ec884;global_word=0x801102fc if proto else 0x801169c8
 owner=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(owner);host=ctypes.addressof(view)
 if host<=0xffffffff:pytest.skip('Requires a high native mapping')
 _window_owners.append((owner,view))
 lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32;token=lib.sf_draft_guest_address(host);assert 0xf0000000<=token<0xf0400000
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_size_t;lib.sf_test_hog_hook.argtypes=[HOOK]
 fn=getattr(lib,('sf_'if route!='native'else'')+'LevelGetModel');fn.argtypes=[ctypes.c_void_p]*2 if route=='native'else[ctypes.c_uint32]*2;fn.restype=ctypes.c_uint32
 dispatch=lib.sf_recovered_callbacks;dispatch.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatch.restype=ctypes.c_int32
 for case in range(6):
  data=bytearray(b'\xa5'*0x10000);global_data=bytearray(256)
  def write(a,v):
   target,off=(global_data,a-(global_word&~255))if(global_word&~255)<=a<(global_word&~255)+256 else(data,a-token)
   target[off:off+4]=(v&0xffffffff).to_bytes(4,'little')
  write(token+0x100,token+0x1000);write(token+0x1004,2);write(token+0x1008,0x40);write(token+0x100c,0x80);write(token+0x1010,0x200);write(token+0x1040,0x10);write(token+0x1044,0x30)
  data[0x1080:0x1087]=b'\0alpha\0';query=b'alpha\0'if case%2==0 else b'absent\0';data[0x800:0x800+len(query)]=query
  handle=0 if case==5 else token+0x100;output=[token+0x1004,token+0x400,global_word][case%3];write(global_word,handle);initial,global_initial=bytes(data),bytes(global_data);events=[]
  def original_compare(args,m,b):
   left,right=args[:2];events.append((left,right));write(global_word,0xdeadbeef)
   a=data[left-token:data.index(0,left-token)];c=data[right-token:data.index(0,right-token)];return 0 if a==c else 1
  result,_=execute(im['data'][entry-im['load']:entry-im['load']+68],entry,[token+0x800,output],bytearray(length),base,max_steps=2048,code_regions={helper:im['data'][helper-im['load']:helper-im['load']+332]},hooks={strcmp:original_compare},stack_pointer=base+length-64,global_pointer=im['gp'],data_regions={token:data,global_word&~255:global_data})
  assert result==(1 if case==5 else 0 if case%2==0 else 5)
  ctypes.memmove(host,initial,0x10000);ctypes.memmove(global_word&~255,global_initial,256);seen=[]
  def actual_compare(left,right):
   seen.append((left,right));ctypes.c_uint32.from_address(global_word).value=0xdeadbeef
   return 0 if ctypes.string_at(lib.sf_draft_guest_ptr(left))==ctypes.string_at(lib.sf_draft_guest_ptr(right))else 1
  hook=HOOK(actual_compare);lib.sf_test_hog_hook(hook)
  if route=='dispatch':
   args=(ctypes.c_uint32*2)(token+0x800,output);out=ctypes.c_uint32(0xcafebabe);assert dispatch(0x80017270,2,args,ctypes.byref(out))==1 and out.value==result
  else:assert fn(host+0x800 if route=='native'else token+0x800,(host+output-token if output>=token else output)if route=='native'else output)==result
  assert seen==events and lib.sf_test_hog_errors()==0 and bytes(view)==bytes(data)and ctypes.string_at(global_word&~255,256)==bytes(global_data)
