"""Real Move/MoveLocal + position SDK bodies; three lower numeric ABI hooks."""
import ctypes,json,random,struct,sys
from pathlib import Path
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').exists())
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1']
PATHS=['native_layout','xport_bridge','xport_dispatch'];MASK=0xffffffff
EXE_SHA={'prototype-1998-11-11':'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
         'retail-1.0':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
         'retail-1.1':'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'}
META={'EGSFrameMove':(0x800dc9d8,0x800d65f8,148,3),'EGSFrameMoveLocal':(0x800dca6c,0x800d668c,36,2)}
def api(library,name,args,result):
    fn=getattr(library,name);fn.argtypes=args;fn.restype=result;return fn
def call(library,name,path,args):
    address,_,_,arity=META[name]
    if path=='xport_dispatch':
        fn=api(library,'sf_recovered_callbacks',[ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint32),ctypes.POINTER(ctypes.c_uint32)],ctypes.c_int32)
        result=ctypes.c_uint32(0xdeadbeef);arguments=(ctypes.c_uint32*arity)(*args)
        assert fn(address,arity,arguments,ctypes.byref(result))==1;return result.value
    types=[ctypes.c_uint32]*arity if path=='xport_bridge'else([ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p]if arity==3 else[ctypes.c_void_p]*2)
    return api(library,('sf_'if path=='xport_bridge'else'')+name,types,ctypes.c_int32)(*args)&MASK

@pytest.mark.parametrize('build_name',VERSIONS)
@pytest.mark.parametrize('implementation',PATHS)
@pytest.mark.parametrize('name',['EGSFrameMove','EGSFrameMoveLocal'])
def test_move_real_position_chain(request,sandbox,build_name,implementation,name):
    path=ROOT/'analysis'/build_name/'extracted/SCUS_942.40'
    if not path.exists():pytest.skip('Local original executable not supplied')
    image=exe_info(path);assert image['sha256']==EXE_SHA[build_name]
    proto=build_name.startswith('prototype');retail,prototype,size,_=META[name];entry=prototype if proto else retail
    code=image['data'][entry-image['load']:entry-image['load']+size]
    getter=0x800d63a0 if proto else 0x800dc780;setter=0x800d64cc if proto else 0x800dc8ac
    inverse=0x800d4148 if proto else 0x800da474;apply=0x800e4a44 if proto else 0x800eadf4;transform=0x800d74e0 if proto else 0x800dd8c0
    regions={address:image['data'][address-image['load']:address-image['load']+size]for address,size in [(getter,300),(setter,204)]}
    if name=='EGSFrameMoveLocal':
        address=META['EGSFrameMove'][1 if proto else 0]
        regions[address]=image['data'][address-image['load']:address-image['load']+148]
    library=request.getfixturevalue('prototype_sdk_contract_native'if proto else'sdk_contract_native')
    get_configure=api(library,'sf_test_sdk_get_position_configure',[ctypes.c_uint32]*7,None)
    get_count=api(library,'sf_test_sdk_get_position_count',[],ctypes.c_uint32)
    get_event=api(library,'sf_test_sdk_get_position_event',[ctypes.c_uint32]*2,ctypes.c_size_t)
    set_configure=api(library,'sf_test_sdk_set_position_configure',[ctypes.POINTER(ctypes.c_uint32)],None)
    set_count=api(library,'sf_test_sdk_set_position_count',[],ctypes.c_uint32)
    set_event=api(library,'sf_test_sdk_set_position_event',[ctypes.c_uint32],ctypes.c_size_t)
    base,size=sandbox;frame=base+0x200;node=base+0x600;alternate=base+0x800;probe=base+0xa00
    rng=random.Random(name+' real position chain')
    for case in range(1536):
        data=bytearray(rng.randbytes(size));relative=frame if name=='EGSFrameMoveLocal'else[0,frame,base+0x400,frame-4,frame-8][case%5]
        initial_node=[0,node,frame][(case//5)%3];replacement=[node,alternate,frame][(case//7)%3]
        struct.pack_into('<I',data,frame-base+0x20,initial_node)
        for at in [node,alternate]:struct.pack_into('<I',data,at-base+0x20,rng.getrandbits(32))
        delta=[base+0x1000,frame+0x14,frame+0x18,frame+0x1c,frame+0x20,node+0x14,base+0x400,base+0x404][(case//3)%8]
        for at in [frame+0x14,frame+0x18,frame+0x1c,delta]:
            if at!=frame+0x20:struct.pack_into('<I',data,at-base,rng.choice([0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)]))
        math_flags=(case//11)%64;transform_flags=(case//13)%8;seed=rng.getrandbits(32)
        inverse_return=rng.getrandbits(32);apply_return=rng.getrandbits(32)
        returned=[0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)][case%6]
        transformed=[rng.choice([0,1,MASK,0x80000000,0x7fffffff,rng.getrandbits(32)])for _ in range(3)]
        transform_config=[frame,replacement,transform_flags,returned,*transformed,0]
        args=[frame,relative,delta]if name=='EGSFrameMove'else[frame,delta]
        math_events=[];transform_events=[];ordered=[]
        def unpack(memory,fmt,address):return struct.unpack_from(fmt,memory,address-base)
        def pack(memory,fmt,address,*values):struct.pack_into(fmt,memory,address-base,*values)
        def mutate_frame(memory,address,value):
            if address:
                for i in range(3):
                    at=address+0x14+4*i;old=unpack(memory,'<I',at)[0];pack(memory,'<I',at,old^((value+i)&MASK))
        def invert_hook(arguments,memory,memory_base):
            source,matrix=arguments[:2];values=unpack(memory,'<8I',source);before=unpack(memory,'<3I',probe)
            math_events.append((1,source,matrix,0,0,*values,*before,0,0,0,0));ordered.append('inverse')
            if math_flags&1:
                for i in range(3):pack(memory,'<I',probe+4*i,before[i]^((seed+i)&MASK))
            if math_flags&2:mutate_frame(memory,relative,seed^0xabcdef00)
            if math_flags&4:mutate_frame(memory,frame,seed^0xfedcba00)
            pack(memory,'<9H',matrix,*[(values[i%8]^seed^(0x104*i))&0xffff for i in range(9)])
            pack(memory,'<3I',matrix+20,*[values[5+i]^seed^(0x11110000+i)for i in range(3)])
            return inverse_return
        def apply_hook(arguments,memory,memory_base):
            matrix,source,destination=arguments[:3];rotation=unpack(memory,'<9H',matrix);translation=unpack(memory,'<3I',matrix+20);values=unpack(memory,'<3I',source)
            math_events.append((2,matrix,source,destination,0,*rotation,*translation,*values));ordered.append('apply')
            pack(memory,'<3I',destination,*[values[i]^seed^(rotation[2+i*3]*0x101)for i in range(3)])
            if math_flags&8:pack(memory,'<3I',matrix+20,*[translation[i]^0x55667788^seed^i for i in range(3)])
            if math_flags&16:mutate_frame(memory,frame,seed^0x55550000)
            if math_flags&32:mutate_frame(memory,relative,seed^0xaaaa0000)
            return apply_return
        def transform_hook(arguments,memory,memory_base):
            source,from_frame,to_frame,output=arguments[:4];values=unpack(memory,'<3I',source)
            transform_events.append((source,from_frame,to_frame,output,*values));ordered.append('transform')
            if transform_flags&1:pack(memory,'<3I',source,*[values[i]^(0x12340000+i)for i in range(3)])
            if transform_flags&2:
                pack(memory,'<3I',frame+0x14,0x11111111,0x22222222,0x33333333);memory[frame-base+0x2c]=0x6a
            if transform_flags&4:pack(memory,'<I',frame+0x20,replacement)
            pack(memory,'<3I',output,*transformed);return returned
        registers=[]
        expected,memory=execute(code,entry,args,data.copy(),base,max_steps=512,stack_pointer=base+size-16,
            global_pointer=image['gp'],code_regions=regions,hooks={inverse:invert_hook,apply:apply_hook,transform:transform_hook},registers_out=registers)
        assert expected==returned and registers[29]==base+size-16 and registers[28]==image['gp']and registers[16:24]==[0]*8 and registers[30]==0
        ctypes.memmove(base,bytes(data),size)
        # Existing hook's owner_output is an authored stable probe. Move's
        # actual output is local scratch; no fabricated ambient host reads.
        get_configure(frame,relative,probe,seed,math_flags,inverse_return,apply_return)
        set_configure((ctypes.c_uint32*8)(*transform_config))
        assert call(library,name,implementation,args)==expected
        assert ctypes.string_at(base,size-0x100)==memory[:size-0x100],(build_name,implementation,name,case,'heap')
        assert set_count()==len(transform_events)==1
        actual_transform=tuple(set_event(i)for i in range(7));original_transform=transform_events[0]
        assert actual_transform[1:3]+actual_transform[4:]==original_transform[1:3]+original_transform[4:]
        if ctypes.sizeof(ctypes.c_void_p)>4:assert actual_transform[0]>MASK and actual_transform[3]>MASK
        assert get_count()==len(math_events)==(0 if relative in [0,frame]else 2)
        assert ordered==(['transform']if not math_events else['inverse','apply','transform'])
        actual_math=[tuple(get_event(i,j)for j in range(20))for i in range(len(math_events))]
        def normalized(event):
            event=list(event)
            if event[0]==1:event[2]='inverse_matrix'
            else:event[1]='inverse_matrix';event[2]='move_position';event[3]='move_position'
            return tuple(event)
        assert list(map(normalized,actual_math))==list(map(normalized,math_events)),(build_name,implementation,name,case,'math events')
        if math_events:
            assert actual_math[0][2]==actual_math[1][1]
            assert actual_math[1][2]==actual_math[1][3]==actual_transform[0]
            assert math_events[0][2]==math_events[1][1]
            assert math_events[1][2]==math_events[1][3]==original_transform[0]
