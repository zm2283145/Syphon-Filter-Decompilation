"""Genuine high64-bit host-backed views; not new PS1 memory-mirror claims."""
import ctypes,mmap,random
import pytest
from test_hog_open import image,configure,run_original,run_c
from hog_open_model import SLOTS,Memory,Contract,reference,state
@pytest.mark.parametrize('version',['retail-1.0','prototype-1998-11-11'])
@pytest.mark.parametrize('name',list(SLOTS))
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_open_high_host_views(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_open_contract_native'if proto else'hog_open_contract_native')
 lib.sf_draft_guest_address.argtypes=[ctypes.c_void_p];lib.sf_draft_guest_address.restype=ctypes.c_uint32
 lib.sf_draft_guest_ptr.argtypes=[ctypes.c_uint32];lib.sf_draft_guest_ptr.restype=ctypes.c_void_p
 backing=mmap.mmap(-1,0x10000);view=(ctypes.c_uint8*0x10000).from_buffer(backing);actual=ctypes.addressof(view)
 assert actual>0xffffffff
 arena=lib.sf_draft_guest_address(actual);assert 0xf0000000<=arena<0xf0400000 and lib.sf_draft_guest_ptr(arena)==actual
 rng=random.Random('Hog host views')
 for case in range(16):
    start,p,args=state(base,length,proto,case,rng,name,arena)
    args[2]=arena+0x40;p['output']=args[2]
    if name!='EGSHogOpen_Common':
        args[0]=arena+0x3000;start.write_bytes(args[0],b'authored.hog\0')
    for index,value in enumerate(args):start.write(p['args']+index*4,value)
    expected_state=start.clone();expected,oracle=reference(name,expected_state,p,proto,args)
    original=start.clone();result,c=run_original(im,name,proto,original,p,args)
    assert result==expected and c.events==oracle.events and original.snapshot()==expected_state.snapshot()
    start.resolver=lib.sf_draft_guest_ptr;start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=Contract(physical,p,proto);hook=configure(lib,provider)
    returned,out=run_c(lib,name,implementation,args,p,physical,case,True)
    assert not provider.errors and lib.sf_test_hog_open_errors()==0
    assert returned==result and provider.events==oracle.events
    if out is not None:expected_state.write(out,result)
    assert physical.snapshot()==expected_state.snapshot()
 # Keep mmap and ctypes view alive until every registered-pointer access ends.
 del view
