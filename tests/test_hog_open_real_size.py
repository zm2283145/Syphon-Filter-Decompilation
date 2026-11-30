"""Real file-size leaf→Hog loader; remaining services stay explicit contracts."""
import random
import pytest
from test_hog_open import HASHES,image,configure,run_original,run_c
from hog_open_model import Memory,Contract,reference,state
@pytest.mark.parametrize('version',list(HASHES))
@pytest.mark.parametrize('name',['EGSHogOpen_Common','EGSHogOpenWithBuffer','EGSHogOpen'])
@pytest.mark.parametrize('implementation',['native','guest','dispatch'])
def test_real_file_size_then_hog(request,sandbox,psx_globals,version,name,implementation):
 im=image(version);proto=version.startswith('prototype');base,length=sandbox;lib=request.getfixturevalue('prototype_hog_open_real_size_native'if proto else'hog_open_real_size_native');rng=random.Random('real file size Hog')
 for case in range(128):
    start,p,args=state(base,length,proto,case,rng,name);file=0x80023000 if case%13 else 0
    size=[0,1,0x100,0x7ff,0x800,0x801,0x7fffffff,0xfffff800,0xffffffff][case%9]
    storage=[0,1,0x7fffffff,0x80000000,0xffffffff][(case//9)%5]
    start.write(0x80023000+4,size);start.write(0x80023000+8,storage)
    p.update(real_size=True,output=0x80020040,opened_file=file,open_status=0,size_status=0,read_status=0,close_status=0,fail_alloc=0,mutate_out=set(),mutate_args=False,mutate_size=False)
    args[2]=p['output']
    if name=='EGSHogOpen_Common':args[0]=file
    else:args[0]=base+0x400
    if name!='EGSHogOpen':args[3]=0 if case%2 else 0x80022000;args[4]=0xffffffff
    for at,value in enumerate(args):start.write(p['args']+at*4,value)
    expected=start.clone();result,oracle=reference(name,expected,p,proto,args)
    original=start.clone();original_result,c=run_original(im,name,proto,original,p,args)
    assert original_result==result and c.events==oracle.events and original.snapshot()==expected.snapshot()
    start.install();physical=Memory(start.regions,base,length,True,lib.sf_draft_guest_ptr);provider=Contract(physical,p,proto);hook=configure(lib,provider)
    returned,out=run_c(lib,name,implementation,args,p,physical,0)
    assert returned==result and not provider.errors and provider.events==oracle.events and lib.sf_test_hog_open_errors()==0
    if out is not None:expected.write(out,result)
    assert physical.snapshot()==expected.snapshot()
