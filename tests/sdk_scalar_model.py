"""Authored canonical RAM and opaque guest callback words; no SDK hardware."""
from pathlib import Path
import ctypes,functools,random,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'tools/compare_builds.py').is_file());sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];ROUTES=['native','guest','dispatch']
FUNCTIONS={'CheckCallback':(0x800e42d8,0x800ddee8,16,0x8010e2b2,0x80107c4a,2),'CdStatus':(0x800ed414,0x800e7004,16,0x80114ccc,0x8010e664,1),'CdSyncCallback':(0x800ed598,0x800e7188,20,0x80114cc0,0x8010e658,4)}
@functools.lru_cache(None)
def image(version):
 path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
 if not path.exists():pytest.skip('Local original not supplied')
 im=exe_info(path);assert im['sha256']==('ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'if version.startswith('prototype')else'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e');return im
def original(im,proto,name,value,data,start,base,length):
 retail,old,size,word,oldword,width=FUNCTIONS[name];entry=old if proto else retail;word=oldword if proto else word;log=[];regs=[];calls=[]
 result,_=execute(im['data'][entry-im['load']:entry-im['load']+size],entry,[value]if width==4 else[],bytearray(length),base,max_steps=16,global_pointer=im['gp'],stack_pointer=base+length-64,data_regions={start:data},access_log=log,registers_out=regs,call_trace=calls)
 assert calls==[]and regs[16:24]==[0]*8 and regs[28]==im['gp']and regs[29]==base+length-64 and regs[30]==0
 assert log==[('read',word,width)]+([('write',word,4)]if width==4 else[])
 return result
def bind(lib,route,name):
 if route=='dispatch':
  fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32;return fn
 fn=getattr(lib,('sf_'if route=='guest'else'')+name);fn.argtypes=[ctypes.c_uint32]if name=='CdSyncCallback'else[];fn.restype=ctypes.c_uint32;return fn

def compare_cases(request,sandbox,psx_globals,version,route,name):
 base,length=sandbox;proto=version.startswith('prototype');lib=request.getfixturevalue('prototype_native'if proto else'native');im=image(version);retail,old,size,word,oldword,width=FUNCTIONS[name];word=oldword if proto else word;start=word&~255;fn=bind(lib,route,name);rng=random.Random('SDK words '+version+name)
 cases=256 if name=='CdStatus'else 1024
 for case in range(cases):
  data=bytearray(rng.randbytes(256));offset=word-start;mask=(1<<(8*width))-1;before=case&mask if name=='CdStatus'else rng.getrandbits(8*width);data[offset:offset+width]=before.to_bytes(width,'little');value=[0,1,0xffffffff,0x80000000,0x7fffffff,0x80012344,0x1f800000,rng.getrandbits(32)][case%8]
  args=[base+0x100,word&~3,start+0x80][case%3];result=[base+0x180,word&~3,(word&~3)+4,(word&~3)-4,args][(case//3)%5]
  ctypes.memmove(start,bytes(data),256)
  if width==4:ctypes.c_uint32.from_address(args).value=value
  # Only the setter consumes an incoming word. For getters an aliased argument
  # is irrelevant, so the authored global bytes may still be varied this way.
  data[:]=ctypes.string_at(start,256);observed=int.from_bytes(data[offset:offset+width],'little');expected=bytearray(data);got=original(im,proto,name,value,expected,start,base,length);assert got==observed
  if width==4:assert int.from_bytes(expected[offset:offset+4],'little')==value
  else:assert expected==data
  if route=='dispatch':
   expected_result=got
   if start<=result<start+256:expected[result-start:result-start+4]=got.to_bytes(4,'little')
   p=ctypes.cast(result,ctypes.POINTER(ctypes.c_uint32));a=ctypes.cast(args,ctypes.POINTER(ctypes.c_uint32));assert fn(retail,1 if width==4 else 0,a,p)==1 and p[0]==expected_result
  else:assert (fn(value) if width==4 else fn())==got
  assert ctypes.string_at(start,256)==bytes(expected),(version,route,name,case)
