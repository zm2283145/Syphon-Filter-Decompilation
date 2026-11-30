"""Real MultiCreate/GetXY chains for nonnull, readable positive-count inputs.

The independent old caller contract remains tested elsewhere. GetXY's null
sprite leaves coordinates unwritten; no replacement stack values are invented.
"""
import ctypes,random
import pytest
from test_multi_helpers import image_data,seed_state,HASHES
from multi_model import Memory,Contract,s16
from mips_leaf import execute

def create_model(memory,multi,count,sprites,origin,prototype,hook):
    events=[]
    def read(address,width=4):
        events.append(('read',address,width));return memory.read(address,width)
    def write(address,value,width=4):
        events.append(('write',address,width));memory.write(address,value,width)
    write(multi+2,0,2);write(multi,0,2)
    if prototype:
        write(multi+4,0)
        for i in range(count):hook.list_add(multi+4,sprites+44*i)
    else:write(multi+8,sprites);write(multi+4,count)
    for i in range(count):
        sprite=sprites+44*i
        x=(read(sprite+4,2)+read(origin,2))&0xffff
        y=(read(sprite+6,2)+read(origin+2,2))&0xffff
        ox=read(origin,2);old=read(multi,2);write(multi,old+x-ox,2)
        oy=read(origin+2,2);old=read(multi+2,2);write(multi+2,old+y-oy,2)
    x=s16(read(multi,2));y=s16(read(multi+2,2))
    quotient=lambda value:abs(value)//count*(-1 if value<0 else 1)
    write(multi,quotient(x),2);write(multi+2,quotient(y),2)
    return events

@pytest.mark.parametrize('build_name',list(HASHES))
@pytest.mark.parametrize('implementation',['native_layout','xport_bridge','xport_dispatch'])
def test_SpriteCreateMulti_real_EGSTextureGetSpriteXY_chain(request,sandbox,psx_globals,build_name,implementation):
    image=image_data(build_name);prototype=build_name.startswith('prototype')
    library=request.getfixturevalue('prototype_real_sprite_xy_native' if prototype else 'real_sprite_xy_native')
    base,size=sandbox;stack=base+size-0x40;origin=0x8012c7f8 if prototype else 0x8012c7b0
    assert psx_globals[0]<=origin and origin+4<=sum(psx_globals)
    entry,length,frame=(0x80039e4c,364,64)if prototype else(0x80039778,296,56)
    xy=0x800d7efc if prototype else 0x800de2dc;add=0x800d8200 if prototype else 0x800de5e0
    cut=lambda address,n:image['data'][address-image['load']:address-image['load']+n]
    code=cut(entry,length);regions={xy:cut(xy,64)}
    native=implementation=='native_layout';dispatch=implementation=='xport_dispatch'
    function=getattr(library,'SpriteCreateMulti'if native else'sf_SpriteCreateMulti')
    function.argtypes=[ctypes.c_void_p,ctypes.c_int32,ctypes.c_void_p]if native else[ctypes.c_uint32,ctypes.c_int32,ctypes.c_uint32];function.restype=None
    library.sf_test_multi_origin_address.restype=ctypes.c_size_t;native_origin=library.sf_test_multi_origin_address()
    library.sf_test_multi_errors.restype=ctypes.c_uint32
    dispatcher=library.sf_recovered_callbacks
    dispatcher.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)];dispatcher.restype=ctypes.c_int32
    HOOK=ctypes.CFUNCTYPE(ctypes.c_uint32,ctypes.c_uint32,ctypes.c_size_t,ctypes.c_size_t)
    library.sf_test_multi_set_hook.argtypes=[HOOK]
    rng=random.Random('real GetXY '+implementation)
    for case in range(1024):
        initial,multi,window,args=seed_state('SpriteCreateMulti',base,size,origin,case,prototype,rng)
        assert 1<=args[1]<=8 and args[2]!=0
        arguments_address=base+0x400 if case%2 else multi-12
        result_address=[base+0x480,multi,multi+4,arguments_address+4][case%4]
        if dispatch:
            m=Memory(initial)
            for i,value in enumerate(args):m.write(arguments_address+4*i,value)
        reference={a:b.copy()for a,b in initial.items()};reference_memory=Memory(reference)
        reference_hook=Contract(reference_memory,'SpriteCreateMulti',base,multi,origin,case,prototype,window)
        expected_access=create_model(reference_memory,multi,args[1],args[2],origin,prototype,reference_hook)
        original={a:b.copy()for a,b in initial.items()};original_memory=Memory(original)
        original_hook=Contract(original_memory,'SpriteCreateMulti',base,multi,origin,case,prototype,window)
        hooks={add:lambda a,m,b:original_hook.list_add(a[0],a[1])}if prototype else{}
        accesses=[];registers=[];calls=[]
        _,after=execute(code,entry,args,original[base],base,code_regions=regions,hooks=hooks,
            data_regions={origin:original[origin]},stack_pointer=stack,global_pointer=image['gp'],
            access_log=accesses,registers_out=registers,call_trace=calls,max_steps=10000)
        detail=(build_name,implementation,case,args)
        assert [target for target,_ in calls]==([add]*args[1]if prototype else[])+[xy]*args[1],detail
        assert [event for event in accesses if not stack-frame<=event[1]<stack]==expected_access,detail
        assert registers[16:24]==[0]*8 and registers[28]==image['gp']and registers[29]==stack and registers[30]==0,detail
        left,right=stack-base-frame,stack-base
        assert after[:left]==reference[base][:left]and after[right:]==reference[base][right:],detail
        assert original[origin]==reference[origin]and original_hook.events==reference_hook.events,detail
        for a,data in initial.items():ctypes.memmove(a,bytes(data),len(data))
        if native:ctypes.memmove(native_origin,bytes(initial[origin]),4)
        candidate_memory=Memory(initial,True,origin,native_origin if native else None)
        candidate_hook=Contract(candidate_memory,'SpriteCreateMulti',base,multi,origin,case,prototype,window)
        errors=[]
        def callback(kind,a,b):
            try:
                assert prototype and kind==(2 if native else 0x102)
                return candidate_hook.list_add(a,b)
            except BaseException as error:errors.append(error);return 0
        callback_ref=HOOK(callback);library.sf_test_multi_set_hook(callback_ref)
        if dispatch:
            assert dispatcher(0x80039778,3,ctypes.cast(arguments_address,ctypes.POINTER(ctypes.c_uint32)),ctypes.cast(result_address,ctypes.POINTER(ctypes.c_uint32)))==1,detail
            reference_memory.write(result_address,0)
        else:function(*args)
        assert not errors and library.sf_test_multi_errors()==0,detail
        assert candidate_hook.events==reference_hook.events,detail
        observed=candidate_memory.bytes(base)
        assert observed[:left]==reference[base][:left]and observed[right:]==reference[base][right:],detail
        assert candidate_memory.bytes(origin)==reference[origin],detail
