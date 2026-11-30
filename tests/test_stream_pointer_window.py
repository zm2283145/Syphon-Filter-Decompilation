"""Native64-bit heads and verbatim guest32 adapters share a bounded window."""
import ctypes,struct
import pytest
from test_stream import image,code,SLOTS,HOOK
from mips_leaf import execute

@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_FlushStreamReqList_host_head_window(request,sandbox,psx_globals,version,implementation):
    im=image(version);proto=version.startswith('prototype');lib=request.getfixturevalue('prototype_stream_contract_native'if proto else'stream_contract_native')
    local=(ctypes.c_uint32*16)(*range(16));host=ctypes.addressof(local)
    if host<=0xffffffff:pytest.skip('This case requires a64-bit host allocation')
    lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32
    token=lib.sf_draft_guest_address(host);assert 0xf0000000<=token<0xf0400000
    node1,node2=0x80020000,0x80020060;ram=bytearray(0x200000)
    def write(a,v):ram[a-0x80000000:a-0x80000000+4]=v.to_bytes(4,'little')
    write(node1+8,node2);local[0]=node1
    head=bytearray(bytes(local));initial_head=bytes(head);initial_ram=bytes(ram);events=[]
    target=0x800d8384 if proto else 0x800de6e0
    def remove(args,memory,base):
        h,node=args[:2];assert h==token;events.append((h,node))
        head[:4]=(0x12345678).to_bytes(4,'little');write(node+8,0)
        return 0x11223344
    base,length=sandbox;entry=SLOTS['FlushStreamReqList'][1 if proto else 0]
    raw,_=execute(code(im,entry,84),entry,[token],bytearray(length),base,max_steps=256,hooks={target:remove},global_pointer=im['gp'],stack_pointer=base+length-0x40,data_regions={token:head,0x80000000:ram})
    assert raw==0x11223344 and events==[(token,node1),(token,node2)]
    ctypes.memmove(host,initial_head,len(head));ctypes.memmove(0x80000000,initial_ram,len(ram));actual=[]
    def actual_remove(h,node):
        actual.append((h,node));assert h==token
        local[0]=0x12345678;ctypes.c_uint32.from_address(node+8).value=0
        return 0x11223344
    callback=HOOK(actual_remove);cd=HOOK(lambda a,b:0);lib.sf_test_stream_hooks.argtypes=[HOOK,HOOK];lib.sf_test_stream_hooks(callback,cd)
    if implementation=='native':
        lib.FlushStreamReqList.argtypes=[ctypes.c_void_p];lib.FlushStreamReqList(host)
    elif implementation=='guest':
        lib.sf_FlushStreamReqList.argtypes=[ctypes.c_uint32];lib.sf_FlushStreamReqList(token)
    else:
        result=ctypes.c_uint32(0xdeadbeef);args=(ctypes.c_uint32*1)(token)
        lib.sf_recovered_callbacks.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)]
        assert lib.sf_recovered_callbacks(0x800828a4,1,args,ctypes.byref(result))==1 and result.value==0
    assert actual==events and bytes(local)==bytes(head)
    assert ctypes.string_at(0x80000000,0x200000)==bytes(ram)
