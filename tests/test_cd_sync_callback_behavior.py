from sdk_scalar_model import *

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
def test_CdSyncCallback_original_RAM(request,sandbox,psx_globals,version,route):
 compare_cases(request,sandbox,psx_globals,version,route,'CdSyncCallback')

@pytest.mark.parametrize('prototype',[False,True])
def test_CdSyncCallback_dispatch_arity(request,prototype):
 lib=request.getfixturevalue('prototype_native'if prototype else'native');fn=bind(lib,'dispatch','CdSyncCallback');word=ctypes.c_uint32(0xdeadbeef);arg=(ctypes.c_uint32*1)(0xffffffff)
 for argc,args in[(0,arg),(1,None)]:assert fn(0x800ed598,argc,args,ctypes.byref(word))==-1 and word.value==0xdeadbeef
