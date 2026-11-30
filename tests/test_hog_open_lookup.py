"""Real authored archive open→already recovered indexed lookup composition."""
import ctypes,random
import pytest
from test_hog_open import HASHES,image,configure,run_original,run_c
from mips_leaf import execute
from hog_open_model import Memory,Contract,norm,reference,state
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',['EGSHogOpen_Common','EGSHogOpenWithBuffer','EGSHogOpen'])
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_open_then_indexed_lookup(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_open_contract_native'if proto else'hog_open_contract_native');rng=random.Random('authored archive composition')
 get_entry=0x800d9980 if proto else 0x800dfcf4;get_code=im['data'][get_entry-im['load']:get_entry-im['load']+112]
 for case in range(128):
    start,p,args=state(base,length,proto,case,rng,name)
    p.update(output=0x80020040,open_status=0,size_status=0,read_status=0,close_status=0,fail_alloc=0,size=0x100,mutate_out=set(),mutate_args=False,mutate_size=False)
    args[2]=p['output']
    if name!='EGSHogOpen_Common':args[0]=base+0x400
    if name!='EGSHogOpen':args[3]=[0,0x80022000,0x22000][case%3];args[4]=0x100
    for index,value in enumerate(args):start.write(p['args']+4*index,value)
    expected=start.clone();result,oracle=reference(name,expected,p,proto,args);assert result==0
    original=start.clone();old_result,observed=run_original(im,name,proto,original,p,args)
    assert old_result==0 and observed.events==oracle.events and original.snapshot()==expected.snapshot()
    start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=Contract(physical,p,proto);hook=configure(lib,provider)
    actual,outstatus=run_c(lib,name,implementation,args,p,physical,0)
    assert actual==0 and not provider.errors and provider.events==oracle.events
    if outstatus is not None:expected.write(outstatus,0);original.write(outstatus,0)
    assert physical.snapshot()==expected.snapshot()
    handle=expected.read(p['output']);image_word=expected.read(handle)
    assert expected.read(image_word+4)==2 and expected.read(image_word+8)==0x20 and expected.read(image_word+16)==0x80
    index=[-1,0,1,2][case%4];output=[0,base+0xa00,image_word+16,handle][(case//4)%4]
    for at,value in[(p['args'],handle),(p['args']+4,index),(p['args']+8,output)]:expected.write(at,value);original.write(at,value);physical.write(at,value)
    if output==0:lookup_status=1
    elif index<0 or index>=2:lookup_status=14
    else:
        pointer=(image_word+expected.read(image_word+16)+expected.read(image_word+expected.read(image_word+8)+4*index))&0xffffffff
        expected.write(output,pointer);lookup_status=0
    regions={a:b for a,b in original.regions.items()if a!=base};regions[0x20000]=original.regions[0x80020000]
    original_status,after=execute(get_code,get_entry,[handle,index,output],original.regions[base],base,max_steps=128,data_regions=regions,global_pointer=im['gp'],stack_pointer=base+length-0x80)
    assert original_status==lookup_status and original.snapshot()==expected.snapshot()
    if implementation=='dispatch':
        fn=lib.sf_recovered_callbacks;fn.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];fn.restype=ctypes.c_int32
        resultptr=base+0x920
        assert fn(0x800dfcf4,3,ctypes.cast(p['args'],ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(resultptr,ctypes.POINTER(ctypes.c_uint32)))==1
        assert ctypes.c_uint32.from_address(resultptr).value==lookup_status;expected.write(resultptr,lookup_status)
    else:
        fn=lib.EGSHogGetBlock if implementation=='native'else lib.sf_EGSHogGetBlock
        fn.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_void_p]if implementation=='native'else[ctypes.c_uint32,ctypes.c_int32,ctypes.c_uint32];fn.restype=ctypes.c_uint32
        assert fn(handle,index,output)==lookup_status
    assert not provider.errors and lib.sf_test_hog_open_errors()==0 and physical.snapshot()==expected.snapshot()
