"""SDK callers against original instructions; math dependencies are contracts.

GetOrientation executes the real recovered/original GetRotationMatrix body.
Five unverified SDK math/transform boundaries are explicitly modeled below.
"""
import ctypes
import json
import os
from pathlib import Path
import random
import struct
import subprocess
import sys
import pytest

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').exists())
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
MANIFEST=json.loads((ROOT/'config/recovered_functions.json').read_text())
META={'EGSFrameGetPosition':(0x800dc780,0x800d63a0,300),
      'EGSFrameSetPosition':(0x800dc8ac,0x800d64cc,204),
      'EGSFrameGetOrientation':(0x800dc730,0x800d6350,80),
      'EGSFrameGetRotationMatrix':(0x800db9e0,0x800d5600,500)}
BUILDS=['prototype-1998-11-11','retail-1.0','retail-1.1']
PATHS=['native_layout','xport_bridge','xport_dispatch']
MASK=0xffffffff


def setup(request,build_name,name):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    proto=build_name.startswith('prototype');image=exe_info(path)
    assert image['sha256']==MANIFEST['prototype_exe_sha256'if proto else'retail_exe_sha256']
    library=request.getfixturevalue('prototype_sdk_contract_native'if proto else'sdk_contract_native')
    retail,prototype,size=META[name];entry=prototype if proto else retail
    return image,library,proto,entry,image['data'][entry-image['load']:entry-image['load']+size]


def api(library,name,args,result):
    fn=getattr(library,name);fn.argtypes=args;fn.restype=result;return fn


def call(library,name,implementation,args):
    if implementation=='xport_dispatch':
        dispatcher=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
        arguments=(ctypes.c_uint32*3)(*args);result=ctypes.c_uint32(0xdeadbeef)
        assert dispatcher(META[name][0],3,arguments,ctypes.byref(result))==1
        return result.value
    if implementation=='native_layout':
        types=([ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p]if name=='EGSFrameSetPosition'else
               [ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p]if name=='EGSFrameGetOrientation'else[ctypes.c_void_p]*3)
        return api(library,name,types,ctypes.c_int32)(*args)&MASK
    return api(library,'sf_'+name,[ctypes.c_uint32]*3,ctypes.c_int32)(*args)&MASK


def preserved(registers,stack,gp):
    assert registers[16:24]==[0]*8 and registers[30]==0
    assert registers[29]==stack and registers[28]==gp


@pytest.mark.parametrize('build_name',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
def test_sdk_set_position(request,sandbox,build_name,implementation):
    name='EGSFrameSetPosition';image,library,proto,entry,code=setup(request,build_name,name)
    configure=api(library,'sf_test_sdk_set_position_configure',[ctypes.POINTER(ctypes.c_uint32)],None)
    count=api(library,'sf_test_sdk_set_position_count',[],ctypes.c_uint32)
    event=api(library,'sf_test_sdk_set_position_event',[ctypes.c_uint32],ctypes.c_size_t)
    transform=0x800d74e0 if proto else 0x800dd8c0
    base,size=sandbox;frame=base+0x100;node=base+0x400;alternate=base+0x600;rng=random.Random(name)
    for case in range(2048):
        data=bytearray(rng.randbytes(size));has_node=case%2
        struct.pack_into('<I',data,frame-base+0x20,node if has_node else 0)
        struct.pack_into('<I',data,node-base+0x20,rng.getrandbits(32))
        position=[base+0x1000,frame+0x14,node+0x14,frame+0x20,frame+0x18,alternate+0x14][(case//2)%6]
        relative=[0,base+0x2000,MASK,rng.getrandbits(32)][(case//3)%4]
        replacement=[node,alternate,frame+12,frame+8,frame+4,frame-12,frame][(case//5)%7]
        flags=(case//7)%8
        if has_node and flags&1 and position<=frame+0x20<position+12:flags|=4
        returned=[0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)][(case//11)%6]
        values=[rng.getrandbits(32)for _ in range(3)]
        if has_node and flags&4:
            if replacement==frame+12:values[0]=alternate
            elif replacement==frame+8:values[1]=(-alternate)&MASK
            elif replacement==frame+4:values[2]=alternate
        if not(has_node and flags&4 and replacement==frame+8):values[1]=[0,1,MASK,0x80000000,0x7fffffff,values[1]][case%6]
        config=[frame,replacement,flags,returned,*values,0];events=[]
        def hook(arguments,memory,memory_base):
            source,source_frame,destination_frame,destination=arguments
            incoming=struct.unpack_from('<3I',memory,source-base);events.append((source,source_frame,destination_frame,destination,*incoming))
            if flags&1:struct.pack_into('<3I',memory,source-base,*[v^(0x12340000+i)for i,v in enumerate(incoming)])
            if flags&2:
                struct.pack_into('<3I',memory,frame-base+0x14,0x11111111,0x22222222,0x33333333);memory[frame-base+0x2c]=0x6a
            if flags&4:struct.pack_into('<I',memory,frame-base+0x20,replacement)
            struct.pack_into('<3I',memory,destination-base,*values);return returned
        registers=[];expected,memory=execute(code,entry,[frame,relative,position],data.copy(),base,max_steps=256,
            stack_pointer=base+size-16,global_pointer=image['gp'],hooks={transform:hook},registers_out=registers)
        preserved(registers,base+size-16,image['gp'])
        ctypes.memmove(base,bytes(data),size);configure((ctypes.c_uint32*8)(*config))
        assert call(library,name,implementation,[frame,relative,position])==expected==returned
        assert ctypes.string_at(base,size-0x100)==memory[:size-0x100],(build_name,implementation,case)
        assert count()==len(events)==1
        actual=tuple(event(i)for i in range(7));original=events[0]
        assert actual[:3]+actual[4:]==original[:3]+original[4:]
        if ctypes.sizeof(ctypes.c_void_p)>4:assert actual[3]>MASK


@pytest.mark.parametrize('build_name',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
def test_sdk_get_position(request,sandbox,build_name,implementation):
    name='EGSFrameGetPosition';image,library,proto,entry,code=setup(request,build_name,name)
    configure=api(library,'sf_test_sdk_get_position_configure',[ctypes.c_uint32]*7,None)
    count=api(library,'sf_test_sdk_get_position_count',[],ctypes.c_uint32)
    event=api(library,'sf_test_sdk_get_position_event',[ctypes.c_uint32]*2,ctypes.c_size_t)
    inverse=0x800d4148 if proto else 0x800da474;apply=0x800e4a44 if proto else 0x800eadf4
    base,size=sandbox;rng=random.Random(name)
    for case in range(2048):
        data=bytearray(rng.randbytes(size));frame_area=base+0x100;relative_area=[base+0x400,frame_area+4,frame_area+8,frame_area+12][(case//7)%4]
        branch=case%4
        if branch==0:frame=relative=0 if case%8==0 else frame_area
        elif branch==1:frame,relative=frame_area,0
        elif branch==2:frame,relative=0,relative_area
        else:frame,relative=frame_area,relative_area
        position=[base+0x1000,frame_area+0x14,frame_area+0x18,frame_area+0x10,relative_area+0x14,relative_area+0x18,relative_area+0x10,frame_area+0x1c,frame_area+0xc][(case//3)%9]
        struct.pack_into('<I',data,frame_area-base+0x18,[0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)][(case//5)%6])
        seed=rng.getrandbits(32);flags=(case//11)%64;inverse_return=[0,1,MASK,0x80000000,rng.getrandbits(32)][(case//13)%5];apply_return=rng.getrandbits(32);events=[]
        def mutate(memory,address,value):
            if address:
                for i in range(3):
                    at=address-base+0x14+4*i;v=struct.unpack_from('<I',memory,at)[0];struct.pack_into('<I',memory,at,v^((value+i)&MASK))
        def invert(arguments,memory,memory_base):
            source,temporary=arguments[:2];values=struct.unpack_from('<8I',memory,source-base);before=struct.unpack_from('<3I',memory,position-base)
            events.append((1,source,temporary,0,0,*values,*before,0,0,0,0))
            if flags&1:
                for i in range(3):
                    at=position-base+4*i;v=struct.unpack_from('<I',memory,at)[0];struct.pack_into('<I',memory,at,v^((seed+i)&MASK))
            if flags&2:mutate(memory,relative,seed^0xabcdef00)
            if flags&4:mutate(memory,frame,seed^0xfedcba00)
            if frame:struct.pack_into('<9H',memory,temporary-base,*[(values[i%8]^seed^(0x104*i))&0xffff for i in range(9)])
            struct.pack_into('<3I',memory,temporary-base+20,*[values[5+i]^seed^(0x11110000+i)for i in range(3)]);return inverse_return
        def applied(arguments,memory,memory_base):
            matrix,source,destination=arguments[:3];rotation=struct.unpack_from('<9H',memory,matrix-base);translation=struct.unpack_from('<3I',memory,matrix-base+20);values=struct.unpack_from('<3I',memory,source-base)
            events.append((2,matrix,source,destination,0,*rotation,*translation,*values))
            struct.pack_into('<3I',memory,destination-base,*[(values[i]^seed^(rotation[2+i*3]*0x101))&MASK for i in range(3)])
            if flags&8:struct.pack_into('<3I',memory,matrix-base+20,*[translation[i]^0x55667788^seed^i for i in range(3)])
            if flags&16:mutate(memory,frame,seed^0x55550000)
            if flags&32:mutate(memory,relative,seed^0xaaaa0000)
            return apply_return
        registers=[];access=[];expected,memory=execute(code,entry,[frame,relative,position],data.copy(),base,max_steps=256,
            stack_pointer=base+size-16,global_pointer=image['gp'],hooks={inverse:invert,apply:applied},registers_out=registers,access_log=access)
        preserved(registers,base+size-16,image['gp'])
        if events:
            temporary=events[0][2]
            assert [(a-temporary,w)for k,a,w in access if k=='read'and temporary<=a<temporary+32]==[(20,4),(24,4),(28,4)]
        ctypes.memmove(base,bytes(data),size);configure(frame,relative,position,seed,flags,inverse_return,apply_return)
        assert call(library,name,implementation,[frame,relative,position])==expected==0
        assert ctypes.string_at(base,size-0x100)==memory[:size-0x100],(build_name,implementation,case)
        assert count()==len(events)==(0 if branch<2 else 1 if branch==2 else 2)
        actual=[tuple(event(i,j)for j in range(20))for i in range(len(events))]
        if len(events)==2:
            assert actual[0][2]==actual[1][1] and events[0][2]==events[1][1]
            assert actual[1][2]==actual[1][3]==position
        def normalized(value):
            value=list(value);value[2 if value[0]==1 else 1]='temporary';return tuple(value)
        assert list(map(normalized,actual))==list(map(normalized,events))


@pytest.mark.parametrize('build_name',BUILDS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',['EGSFrameGetRotationMatrix','EGSFrameGetOrientation'])
def test_sdk_rotation_and_real_orientation_chain(request,sandbox,psx_globals,build_name,implementation,name):
    image,library,proto,entry,code=setup(request,build_name,name)
    configure=api(library,'sf_test_sdk_rotation_configure',[ctypes.c_void_p]*3+[ctypes.c_uint32]*4,None)
    count=api(library,'sf_test_sdk_rotation_count',[],ctypes.c_uint32)
    event=api(library,'sf_test_sdk_rotation_event',[ctypes.c_uint32]*2,ctypes.c_size_t)
    native_identity=api(library,'sf_test_sdk_rotation_identity_address',[],ctypes.c_size_t)()
    original_identity=0x80107b84 if proto else 0x8010e1ec;guest_identity=0x8010e1ec
    assert psx_globals[0]<=guest_identity and guest_identity+32<=psx_globals[0]+psx_globals[1]
    transpose=0x800e5814 if proto else 0x800ebbc4;multiply=0x800e4934 if proto else 0x800eace4
    orientation=name=='EGSFrameGetOrientation'
    rotation_entry=META['EGSFrameGetRotationMatrix'][1 if proto else 0]
    at=rotation_entry-image['load'];regions={rotation_entry:image['data'][at:at+500]}if orientation else{}
    base,size=sandbox;rng=random.Random(name+'sdk_chain')
    for case in range(2048):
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


@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('name',list(META))
def test_sdk_dispatch_arity(request,prototype,name):
    library=request.getfixturevalue('prototype_sdk_contract_native'if prototype else'sdk_contract_native')
    dispatcher=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
    for length in range(3):
        args=(ctypes.c_uint32*max(length,1))();result=ctypes.c_uint32(0xdeadbeef)
        assert dispatcher(META[name][0],length,args,ctypes.byref(result))==-3
        assert result.value==0xdeadbeef
    result=ctypes.c_uint32(0xdeadbeef)
    assert dispatcher(META[name][0],3,None,ctypes.byref(result))==-3 and result.value==0xdeadbeef


@pytest.mark.parametrize('half',[0,1,0x7fff,0x8000,0xffff])
def test_sdk_mips_signed_halfword_and_load_delay(half):
    machine=struct.pack('<5I',0x84820000,0x24430007,0,0x03e00008,0);registers=[]
    result,_=execute(machine,0x80010000,[0x1000],bytearray(struct.pack('<H',half)),0x1000,registers_out=registers)
    assert result==((half&0x7fff)-(half&0x8000))&MASK and registers[3]==7


def test_sdk_pointer_window_matrix_offsets(sdk_contract_native):
    library=sdk_contract_native
    arena=api(library,'sf_test_sdk_window_buffer_address',[],ctypes.c_size_t)()
    if ctypes.sizeof(ctypes.c_void_p)<=4 or arena<=MASK:pytest.skip('High native pointers unavailable on this host')
    address=api(library,'sf_draft_guest_address',[ctypes.c_void_p],ctypes.c_uint32)
    pointer=api(library,'sf_draft_guest_ptr',[ctypes.c_uint32],ctypes.c_void_p)
    token=address(arena+0x10);assert 0xf0000000<=token<0xf0400000
    for offset in [0,4,16,20,28,31,95,0xffff]:
        assert pointer(token+offset)==arena+0x10+offset
        assert address(arena+0x10+offset)==token+offset
    for offset,value in [(20,0x12345678),(28,0xabcdef01),(92,0x13579bdf)]:
        ctypes.c_uint32.from_address(pointer(token+offset)).value=value
        assert ctypes.c_uint32.from_address(arena+0x10+offset).value==value
    new=address(arena+0x10010);assert pointer(new)==arena+0x10010


def test_sdk_pointer_window_capacity_in_fresh_process(sdk_contract_native):
    # Exhaustion must not poison the live SDK fixture's registry.
    code='''import ctypes,sys
library=ctypes.CDLL(sys.argv[1]);a=library.sf_draft_guest_address;a.argtypes=[ctypes.c_void_p];a.restype=ctypes.c_uint32
p=library.sf_draft_guest_ptr;p.argtypes=[ctypes.c_uint32];p.restype=ctypes.c_void_p
assert p(0xf03f0014) is None
for i in range(64):
    native=0x100000000+i*0x20000;token=a(native);assert token==0xf0000000+i*0x10000
    assert p(token+20)==native+20 and a(native+28)==token+28
assert a(0x200000000)==0
assert a(0x100000014)==0xf0000014
assert a(0x12345678)==0x12345678 and p(0x12345678)==0x12345678
assert p(0xf0400000)==0xf0400000
print('64 windows, offset reuse, reserved rejection and exhaustion verified')
'''
    env=dict(os.environ);env['PYTHONDONTWRITEBYTECODE']='1'
    result=subprocess.run([sys.executable,'-c',code,str(sdk_contract_native._name)],env=env,check=True,text=True,capture_output=True)
    assert 'exhaustion verified'in result.stdout
