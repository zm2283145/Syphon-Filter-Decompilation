from sdk_scalar_model import *

@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('route',ROUTES)
@pytest.mark.parametrize('name',['CheckCallback','CdStatus'])
def test_CheckCallback_CdStatus_original_RAM(request,sandbox,psx_globals,version,route,name):
 compare_cases(request,sandbox,psx_globals,version,route,name)

@pytest.mark.parametrize('route',ROUTES)
def test_CheckCallback_all_unsigned_halfwords(request,sandbox,psx_globals,route):
 base,length=sandbox;im=image('retail-1.0');lib=request.getfixturevalue('native');name='CheckCallback';retail,old,size,word,oldword,width=FUNCTIONS[name];start=word&~255;data=bytearray(b'\xa5'*256);fn=bind(lib,route,name);out=ctypes.c_uint32(0)
 ctypes.memmove(start,bytes(data),256)
 for value in range(65536):
  data[word-start:word-start+2]=value.to_bytes(2,'little');assert original(im,False,name,0,data,start,base,length)==value
  ctypes.c_uint16.from_address(word).value=value
  if route=='dispatch':assert fn(retail,0,None,ctypes.byref(out))==1 and out.value==value
  else:assert fn()==value
  assert ctypes.string_at(start,256)==bytes(data)
