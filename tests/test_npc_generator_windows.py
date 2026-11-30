"""Caller-owned64-bit record storage travels through existing guest windows."""
import ctypes,mmap
import pytest
from test_npc_generators import image,SLOTS
from mips_leaf import execute
from npc_model import slots
_owners=[]
@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_npc_host_record_window(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');lib=request.getfixturevalue('prototype_native'if proto else'native');table,initialized,enabled=slots(proto)
 backing=mmap.mmap(-1,0x10000);buffer=(ctypes.c_uint8*0x10000).from_buffer(backing);host=ctypes.addressof(buffer)
 if host<=0xffffffff:pytest.skip('Requires a64-bit host mapping')
 _owners.append((backing,buffer));lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32
 token=lib.sf_draft_guest_address(host);assert 0xf0000000<=token<0xf0400000
 assert(token&0xffff)+0x122<=0x10000,'Authored generator record must fit the existing guest window'
 region=enabled&~0xff;control=bytearray(0x500);record=bytearray(0x10000);base,length=sandbox
 def write(a,v,width=4):control[a-region:a-region+width]=(v&((1<<(width*8))-1)).to_bytes(width,'little')
 index=0x90000003;write(table,(token-16*(index&0x0fffffff)+0x120)&0xffffffff);write(initialized,0xffff,2);write(enabled,0x7fffffff)
 record[0x120:0x122]=(0x8001 if name=='NPCEnableGenerator'else 0xffff).to_bytes(2,'little')
 original_record=record.copy();original_control=control.copy();entry=SLOTS[name][1 if proto else 0];size=SLOTS[name][2];code=im['data'][entry-im['load']:entry-im['load']+size]
 result,_=execute(code,entry,[index],bytearray(length),base,max_steps=128,global_pointer=im['gp'],stack_pointer=base+length-0x40,data_regions={region:original_control,token:original_record})
 ctypes.memmove(region,bytes(control),len(control));ctypes.memmove(host,bytes(record),len(record))
 if implementation=='dispatch':
    fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];args=(ctypes.c_uint32*1)(index);out=ctypes.c_uint32(0xdeadbeef)
    assert fn(SLOTS[name][0],1,args,ctypes.byref(out))==1 and out.value==result
 else:
    fn=getattr(lib,name if implementation=='native'else'sf_'+name);fn.argtypes=[ctypes.c_uint32];fn.restype=ctypes.c_uint32;assert fn(index)==result
 assert bytes(buffer)==bytes(original_record)and ctypes.string_at(region,len(control))==bytes(original_control)
