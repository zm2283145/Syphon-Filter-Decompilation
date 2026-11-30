"""Real axes+rotation caller chain; two SDK math helpers remain contracts."""
import ctypes,random,struct
import pytest
from test_axes import ROOT,IDENTITY,VERSIONS,PATHS,MASK,original_image,execute,api,call
META={name:(0x800dcacc+80*i,0x800d66ec+80*i,80)for i,name in enumerate(['EGSFrameGetLocalX','EGSFrameGetLocalY','EGSFrameGetLocalZ'])}
# call() from test_axes retains canonical retail dispatch addresses.
def setup(request,build_name,name):
    record=next(row for row in IDENTITY if row['version']==build_name)
    image=original_image(build_name);assert image['sha256']==record['executable_sha256']
    proto=build_name.startswith('prototype');library=request.getfixturevalue('prototype_native'if proto else'native')
    retail,prototype,size=META[name];entry=prototype if proto else retail
    return image,library,proto,entry,image['data'][entry-image['load']:entry-image['load']+size]
def preserved(registers,stack,gp):
    assert registers[16:24]==[0]*8 and registers[30]==0 and registers[29]==stack and registers[28]==gp
@pytest.mark.parametrize('build_name',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',list(META))
def test_axes_real_rotation_chain(request,sandbox,psx_globals,build_name,implementation,name):
    image,library,proto,entry,code=setup(request,build_name,name)
    configure=api(library,'sf_test_sdk_rotation_configure',[ctypes.c_void_p]*3+[ctypes.c_uint32]*4,None)
    count=api(library,'sf_test_sdk_rotation_count',[],ctypes.c_uint32)
    event=api(library,'sf_test_sdk_rotation_event',[ctypes.c_uint32]*2,ctypes.c_size_t)
    native_identity=api(library,'sf_test_sdk_rotation_identity_address',[],ctypes.c_size_t)()
    original_identity=0x80107b84 if proto else 0x8010e1ec;guest_identity=0x8010e1ec
    assert psx_globals[0]<=guest_identity and guest_identity+32<=psx_globals[0]+psx_globals[1]
    transpose=0x800e5814 if proto else 0x800ebbc4;multiply=0x800e4934 if proto else 0x800eace4
    orientation=True
    rotation_entry=0x800d5600 if proto else 0x800db9e0
    at=rotation_entry-image['load'];regions={rotation_entry:image['data'][at:at+500]}if orientation else{}
    base,size=sandbox;rng=random.Random(name+'sdk_chain')
    for case in range(384):
        data=bytearray(rng.randbytes(size));identity=bytearray(rng.randbytes(32));expected_identity=identity.copy()
        frame_area=base+0x100;relative_area=[base+0x400,frame_area+4,frame_area+8,frame_area+12][(case//7)%4]
        branch=case%4
        if branch==0:
            frame=relative=([0,frame_area,frame_area]if orientation else[0,frame_area,original_identity])[(case//4)%3]
        elif branch==1:frame,relative=([frame_area,frame_area]if orientation else[frame_area,original_identity])[(case//8)%2],0
        elif branch==2:frame,relative=0,([relative_area,relative_area]if orientation else[relative_area,original_identity])[(case//9)%2]
        else:
            frame=([frame_area,frame_area]if orientation else[frame_area,original_identity])[(case//11)%2]
            relative=([relative_area,relative_area]if orientation else[relative_area,original_identity])[(case//13)%2]
            if frame==relative:relative=relative_area
        output=[base+0x1000,frame_area,frame_area+4,frame_area+8,relative_area,relative_area+4,relative_area+12,original_identity][(case//3)%8]
        for i in range(9):
            value=[0,1,0xffff,0x7fff,0x8000,rng.getrandbits(16)][(case+i)%6]
            struct.pack_into('<H',data,frame_area-base+2*i,value);struct.pack_into('<H',expected_identity,2*i,value^((case*17)&0xffff))
        identity=expected_identity.copy();seed=rng.getrandbits(32);flags=(case//11)%128
        transpose_return=[0,1,MASK,0x80000000,rng.getrandbits(32)][(case//13)%5];multiply_return=rng.getrandbits(32);events=[]
        def storage(memory,address,width):
            if base<=address and address+width<=base+size:return memory,address-base
            assert original_identity<=address and address+width<=original_identity+32,(hex(address),width)
            return expected_identity,address-original_identity
        def unpack(memory,fmt,address):
            buffer,offset=storage(memory,address,struct.calcsize(fmt));return struct.unpack_from(fmt,buffer,offset)
        def pack(memory,fmt,address,*values):
            buffer,offset=storage(memory,address,struct.calcsize(fmt));struct.pack_into(fmt,buffer,offset,*values)
        def snapshot(memory,address):return (*unpack(memory,'<9H',address),*unpack(memory,'<3I',address+20))
        def mutate(memory,address,value):
            if address:
                for i in range(9):
                    at=address+2*i;old=unpack(memory,'<H',at)[0];pack(memory,'<H',at,(old^value^i)&0xffff)
                for i in range(3):
                    at=address+20+4*i;old=unpack(memory,'<I',at)[0];pack(memory,'<I',at,old^((value+i)&MASK))
        def transposed(arguments,memory,memory_base):
            source,destination=arguments[:2];values=snapshot(memory,source);events.append((1,source,destination,0,0,*values,*([0]*15)))
            index=[0,3,6,1,4,7,2,5,8]
            pack(memory,'<9H',destination,*[(values[index[i]]^seed^(i*0x321))&0xffff for i in range(9)])
            if flags&1:mutate(memory,source,seed^0x12340000)
            if flags&2:mutate(memory,frame,seed^0x56780000)
            if flags&4:pack(memory,'<H',destination+18,(seed^0xabcd)&0xffff)
            return transpose_return
        def multiplied(arguments,memory,memory_base):
            left,right,destination=arguments[:3];a=snapshot(memory,left);b=snapshot(memory,right);events.append((2,left,right,destination,0,*a,*b,0,0,0))
            pack(memory,'<9H',destination,*[((a[i]+b[(i+3)%9])^seed^a[9+i%3]^b[9+(i+1)%3])&0xffff for i in range(9)])
            pack(memory,'<3I',destination+20,*[seed^(0x55550000+i)for i in range(3)])
            if flags&8:mutate(memory,left,seed^0x33330000)
            if flags&16:mutate(memory,right,seed^0x44440000)
            if flags&32:mutate(memory,relative,seed^0x77770000)
            if flags&64:pack(memory,'<H',destination+18,(seed^0xdcba)&0xffff)
            return multiply_return
        registers=[];access=[];expected,memory=execute(code,entry,[frame,relative,output],data.copy(),base,max_steps=512,
            data_regions={original_identity:expected_identity},code_regions=regions,stack_pointer=base+size-16,global_pointer=image['gp'],
            hooks={transpose:transposed,multiply:multiplied},registers_out=registers,access_log=access)
        preserved(registers,base+size-16,image['gp'])
        if branch==3:
            temporary=events[0][2]
            assert not [(k,a,w)for k,a,w in access if a<temporary+20 and temporary+18<a+w]
        actual_identity=native_identity if implementation=='native_layout'else guest_identity
        def mapped(pointer):return actual_identity+pointer-original_identity if original_identity<=pointer<original_identity+32 else pointer
        args=list(map(mapped,[frame,relative,output]))
        # Orientation inputs are stored32-bit frame addresses; its output can
        # still alias the native identity object. Matrix API covers64-bit global inputs.
        if orientation and implementation=='native_layout':assert args[0]<=MASK and args[1]<=MASK
        ctypes.memmove(base,bytes(data),size);ctypes.memmove(native_identity,bytes(identity),32);ctypes.memmove(guest_identity,bytes(identity),32)
        configure(*args,seed,flags,transpose_return,multiply_return)
        assert call(library,name,implementation,args)==expected==0
        assert ctypes.string_at(base,size-0x100)==memory[:size-0x100],(name,build_name,implementation,case,'memory')
        assert ctypes.string_at(actual_identity,32)==expected_identity,(name,build_name,implementation,case,'identity')
        inactive=guest_identity if implementation=='native_layout'else native_identity
        assert ctypes.string_at(inactive,32)==identity
        assert count()==len(events)==(0 if branch<2 else 1 if branch==2 else 2)
        actual=[tuple(event(i,j)for j in range(32))for i in range(len(events))]
        if len(events)==2:assert actual[0][2]==actual[1][1] and events[0][2]==events[1][1]
        def normalized(value,host=False):
            value=list(value)
            if host:
                for index in [1,2,3]:
                    if actual_identity<=value[index]<actual_identity+32:value[index]=original_identity+value[index]-actual_identity
            if branch==3:value[2 if value[0]==1 else 1]='inverse_matrix'
            if orientation:
                if branch==2:value[2]='orientation_matrix'
                elif branch==3 and value[0]==2:value[3]='orientation_matrix'
            return tuple(value)
        assert [normalized(v,True)for v in actual]==[normalized(v)for v in events],(name,build_name,implementation,case,'events')
