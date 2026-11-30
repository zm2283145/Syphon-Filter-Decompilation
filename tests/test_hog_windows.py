"""Real64-bit native handle/name/output backing and guest32 window aliases."""
import ctypes,mmap
import pytest
from pathlib import Path
from test_hog import ROOT,SLOTS,HOOK
from compare_builds import exe_info
from mips_leaf import execute
_buffers=[] # Registered window owners retain lifetime through the session.
@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_EGSHogGetBlock_EGSHogGetBlockByName_host_window(request,sandbox,version,name,implementation):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original executable not supplied')
 im=exe_info(path);proto=version.startswith('prototype')
 assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if proto else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e')
 lib=request.getfixturevalue('prototype_native'if proto else'native');backing=mmap.mmap(-1,0x10000);local=(ctypes.c_uint8*0x10000).from_buffer(backing);host=ctypes.addressof(local)
 if host<=0xffffffff:pytest.skip('This case requires a64-bit host allocation')
 _buffers.append((local,backing))
 lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_size_t
 token=lib.sf_draft_guest_address(host);assert 0xf0000000<=token<0xf0400000
 data=bytearray(0x10000)
 def word(offset,value):data[offset:offset+4]=(value&0xffffffff).to_bytes(4,'little')
 word(0x100,token+0x1000);word(0x1004,2);word(0x1008,0x40);word(0x100c,0x80);word(0x1010,0x200);word(0x1040,0x10);word(0x1044,0x30)
 data[0x1080:0x1087]=b'\0alpha\0';data[0x800:0x806]=b'alpha\0'
 initial=bytes(data);query=1 if name=='EGSHogGetBlock'else token+0x800;args=[token+0x100,query,token+0x1004]
 entry=SLOTS[name][1 if proto else 0];size=SLOTS[name][2];code=im['data'][entry-im['load']:entry-im['load']+size];compare=0x800e64d4 if proto else 0x800ec884;events=[]
 def read_string(a):
    off=a-token;end=data.index(0,off);return bytes(data[off:end])
 def response_original(a,m,b):events.append(tuple(a[:2]));return 0 if read_string(a[0])==read_string(a[1])else 1
 base,length=sandbox
 result,_=execute(code,entry,args,bytearray(length),base,max_steps=1024,hooks={compare:response_original},stack_pointer=base+length-0x40,global_pointer=im['gp'],data_regions={token:data})
 assert result==0 and int.from_bytes(data[0x1004:0x1008],'little')==token+0x1230
 ctypes.memmove(host,initial,0x10000);seen=[]
 def response_actual(left,right):
    seen.append((left,right));a=ctypes.string_at(lib.sf_draft_guest_ptr(left));b=ctypes.string_at(lib.sf_draft_guest_ptr(right));return 0 if a==b else 1
 callback=HOOK(response_actual);lib.sf_test_hog_hook.argtypes=[HOOK];lib.sf_test_hog_hook(callback)
 if implementation=='native':
    fn=getattr(lib,name);fn.argtypes=[ctypes.c_void_p,ctypes.c_int32 if name=='EGSHogGetBlock'else ctypes.c_void_p,ctypes.c_void_p];fn.restype=ctypes.c_uint32
    assert fn(host+0x100,query if name=='EGSHogGetBlock'else host+0x800,host+0x1004)==0
 elif implementation=='guest':
    fn=getattr(lib,'sf_'+name);fn.argtypes=[ctypes.c_uint32]*3;fn.restype=ctypes.c_uint32;assert fn(*args)==0
 else:
    fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
    values=(ctypes.c_uint32*3)(*args);out=ctypes.c_uint32(0xdeadbeef);assert fn(SLOTS[name][0],3,values,ctypes.byref(out))==1 and out.value==0
 assert seen==events and bytes(local)==bytes(data)and lib.sf_test_hog_errors()==0
