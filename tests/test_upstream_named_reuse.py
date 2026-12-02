"""Actual upstream algorithms under original/address-ABI host/guest/dispatch."""
from pathlib import Path
from functools import lru_cache
import ctypes,json,mmap,random,struct,sys
import pytest
OUT=Path(__file__).resolve().parent;ROOT=next(p for p in OUT.parents if(p/'config/ps1_matching.json').exists());sys.path[:0]=[str(OUT),str(ROOT/'tools'),str(ROOT/'tests')]
from compare_builds import exe_info
from mips_leaf import execute
META={r['name']:r for r in json.loads((ROOT/'config/upstream_named_reuse.json').read_text())['functions']}
MANIFEST={r['name']:r for r in json.loads((ROOT/'config/recovered_functions.json').read_text())['functions']}
NAMES=[name for name in META if MANIFEST[name].get('test_kind')=='upstream_named_reuse']
VERSIONS=['prototype-1998-11-11','retail-1.0','retail-1.1'];PATHS=['native','guest','dispatch'];U32=ctypes.c_uint32;MASK=0xffffffff
def api(lib,name,args=(),result=U32):
    fn=getattr(lib,name);fn.argtypes=list(args);fn.restype=result;return fn
_high_windows={}
def high_storage(lib):
    key=lib._handle
    if key not in _high_windows:
        backing=mmap.mmap(-1,0x20000);view=(ctypes.c_uint8*0x20000).from_buffer(backing);base=ctypes.addressof(view);assert base>MASK
        translate=api(lib,'sf_draft_guest_address',[ctypes.c_void_p]);resolve=api(lib,'sf_draft_guest_ptr',[U32],ctypes.c_void_p)
        for offset in range(0,0x10001,0x1000):
            physical=base+offset;token=translate(physical)
            if 0xf0000000<=token<0xf0400000 and(token&0xffff)+0x4000<=0x10000:
                assert resolve(token)==physical and resolve(token+0x3fff)==physical+0x3fff
                _high_windows[key]=(backing,view,physical,token);break
        else:pytest.fail('Could not represent complete16KiB authored arena in one retained native-pointer window')
    return _high_windows[key]
@lru_cache(maxsize=None)
def original(version,name):
    row=META[name];proto=version.startswith('prototype');path=ROOT/'analysis'/version/'extracted/SCUS_942.40'
    if not path.is_file():pytest.skip('Original executable not supplied locally')
    im=exe_info(path);manifest=json.loads((ROOT/'config/recovered_functions.json').read_text());assert im['sha256']==manifest['prototype_exe_sha256'if proto else'retail_exe_sha256'];entry=int(row['prototype'if proto else'retail'],0);code=im['data'][entry-im['load']:entry-im['load']+row['size']]
    assert __import__('hashlib').sha256(code).hexdigest()==row['prototype_target_sha256'if proto else'target_sha256']
    addresses=(0x80110304,0x801057fc,0x80121b80,0x801103b0,0x80105804,0x8010eac4,0x8012d8cc,0x80113b2c,0x801056d8)if proto else(0x801169d4,0x8010bc98,0x80121930,0x80116a88,0x8010bca8,0x8011512c,0x8012d724,0x80119194,0x8010bb4c)
    addresses+=(0x8010ff28,0x8010fa0c,0x80106ad8,0x8010788c)if proto else(0x801165e8,0x8011609c,0x8010d024,0x8010df08)
    addresses+=(0x8010fd78,)if proto else(0x80116418,)
    addresses+=(0x801056cc,0x80145bf0)if proto else(0x8010bb40,0x8014c0a8)
    addresses+=(0x801317c8,)if proto else(0x801311b0,)
    addresses+=(0x80130150,)if proto else(0x8012ff98,)
    addresses+=(0x8010fff0,)if proto else(0x80116678,)
    addresses+=(0x80121158,)if proto else(0x80120ef8,)
    addresses+=(0x8010fe74,)if proto else(0x80116520,)
    addresses+=(0x8010fd8c,)if proto else(0x8011642c,)
    return code,entry,im['gp'],addresses
def invoke(lib,name,path,args):
    row=META[name];result=ctypes.c_int32 if row['returns_value']else None
    if path!='dispatch':
        types=[ctypes.c_int16]if name=='FindMIDIByID'else[U32]*len(args)
        if name=='TextSetWindowColor':types=[ctypes.c_uint8,*([ctypes.c_int8]*3)]
        answer=api(lib,('sf_'if path=='guest'else'')+name,types,result)(*args)
        return(answer&MASK)if row['returns_value']else None
    arguments=(U32*len(args))(*args);returned=U32(0xdeadbeef)
    assert api(lib,'sf_recovered_callbacks',[U32,U32,ctypes.POINTER(U32),ctypes.POINTER(U32)],ctypes.c_int32)(int(row['retail'],0),len(args),arguments,ctypes.byref(returned))==1
    if row['returns_value']:return returned.value
    assert returned.value==0 # authored void-dispatch policy, not original v0
    return None

HA_CALLBACK=0x7ffe0100
HA_HOOK=ctypes.CFUNCTYPE(ctypes.c_size_t,U32,*([ctypes.c_size_t]*4))

@lru_cache(maxsize=None)
def animation_callees(version):
    proto=version.startswith('prototype')
    manifest=json.loads((ROOT/'config/recovered_functions.json').read_text())
    slots={r['name']:r for r in json.loads((ROOT/'config/ps1_matching.json').read_text())['functions']}
    image=exe_info(ROOT/'analysis'/version/'extracted/SCUS_942.40')
    assert image['sha256']==manifest['prototype_exe_sha256'if proto else'retail_exe_sha256']
    regions={}
    for name in ['EGSDisplayGetHA','EGSListRemove']:
        row=next(r for r in manifest['functions']if r['name']==name)
        entry=int(row['prototype'if proto else'retail'],0)
        size=row.get('prototype_size',row['size'])if proto else row['size']
        code=image['data'][entry-image['load']:entry-image['load']+size]
        assert __import__('hashlib').sha256(code).hexdigest()==slots[name]['prototype_target_sha256'if proto else'target_sha256']
        regions[entry]=code
    return regions

def animation_callback_effect(case,base,write):
    # Explicit unverified callback contract, shared only by the two call boundaries.
    count=case%6
    nodes=0x801e0000 if case//6%2 else base+0x400
    effect=case//60%4
    if effect==2:write(base+0x100+32,0)
    for index in range(count):
        payload=base+0x1000+index*64
        if effect in [1,3]:write(payload,0 if effect==3 else nodes+(count-1)*16)
        write(payload+8,0x5aa5ffff^(index<<16))
        write(payload+28,0)
        write(payload+36,0xdeadbeef)

def setup(name,case,heap,base,rng,addresses):
    row=META[name];args=[rng.getrandbits(32)for _ in range(row['argument_count'])];obj=base+0x100
    def write(a,v):struct.pack_into('<I',heap,a-base,v&MASK)
    globals={addresses[0]:bytearray(rng.randbytes(4)),addresses[1]:bytearray(rng.randbytes(4)),addresses[2]:bytearray(rng.randbytes(32))}
    globals.update({addresses[3]:bytearray(rng.randbytes(4)),addresses[4]:bytearray(rng.randbytes(8)),addresses[5]:bytearray(rng.randbytes(4))})
    globals.update({addresses[6]:bytearray(rng.randbytes(4)),addresses[7]:bytearray(rng.randbytes(4)),addresses[8]:bytearray(rng.randbytes(2))})
    globals.update({addresses[9]:bytearray(rng.randbytes(16)),addresses[10]:bytearray(rng.randbytes(8)),addresses[11]:bytearray(rng.randbytes(4)),addresses[12]:bytearray(rng.randbytes(72))})
    globals[addresses[13]]=bytearray(rng.randbytes(8))
    globals[addresses[14]]=bytearray(rng.randbytes(8))
    globals[addresses[16]]=bytearray(rng.randbytes(72))
    globals[addresses[17]]=bytearray(rng.randbytes(48))
    if args:args[0]=obj
    if name=='EGSDisplayRegisterInfraredModel':
        values=[0,1,0x7fffffff,0x80000000,MASK,0xff00ff00,rng.getrandbits(32)]
        args[0]=values[case%len(values)]
        globals[addresses[20]-4]=bytearray(rng.randbytes(12))
    elif name=='TextSetWindowColor':
        args[0]=(case%256)|[0,0x100,0x80000000,0xffffff00][case//256%4]
        values=[0,1,127,128,255,256,MASK,0x80000000,rng.getrandbits(32)]
        args[1:]=[values[(case+index*3)%len(values)]for index in range(3)]
        globals[addresses[19]-4]=bytearray(rng.randbytes(152))
    elif name=='EGSDisplayHAGetHipMotionArray':
        offset=[0,1,4,0x100,0x102,0x1234,0x1afc][case//8%7]
        # The byte header may be unaligned; the actual tag LW must remain aligned.
        header=base+0x1000+(-offset&3)
        block=header+offset
        tag=((offset&255)<<24)|((offset>>8)<<16)|[0xefef,0xefee,0xffff,0][case%4]
        write(obj+12,block)
        heap[header-base]=[0xea,0,0xff][case//4%3]
        write(block-4,tag)
    elif name=='EGSDisplayHAStop':
        count=case%6
        nodes=0x801e0000 if case//6%2 else base+0x400
        globals[0x801e0000]=bytearray(rng.randbytes(0x1000))
        state=0x8010ff38 if addresses[0]==0x80110304 else 0x801165f8
        globals[state-16]=bytearray(rng.randbytes(32))
        struct.pack_into('<IH',globals[state-16],16,0x801e0800,case&65535)
        def node_write(address,value):
            if nodes==0x801e0000:struct.pack_into('<I',globals[nodes],address-nodes,value&MASK)
            else:write(address,value)
        desired=[0,1,-1,32767,32768,65535,-0x80000000,0x7fffffff,65536,rng.getrandbits(32)][case//6%10]
        args[1]=desired&MASK
        write(obj+32,nodes if count else 0)
        for index in range(count):
            node=nodes+index*16
            payload=base+0x1000+index*64
            node_write(node,0 if desired<0 and case//66%7==6 else payload)
            node_write(node+4,node-16 if index else 0)
            node_write(node+8,node+16 if index+1<count else 0)
            write(payload,node)
            kind=desired if index==case//66%6 and 0<=desired<=32767 else[-32768,-1,0,1,32767][(index+case)%5]
            struct.pack_into('<h',heap,payload-base+4,kind)
            write(payload+28,HA_CALLBACK if case//30%2 else 0)
            write(payload+32,[0,1,0x7fffffff,0x80000000,MASK][case//6%5])
            write(payload+36,[0,1,0x80000000,MASK,rng.getrandbits(32)][case//30%5])
    elif name=='EGSDisplayGetHA':
        count=case%7
        desired=[-32768,-1,0,1,32767,32768,65535,65536,0x7fffffff,-0x80000000,ctypes.c_int32(rng.getrandbits(32)).value][case//7%11]
        args[1]=desired&MASK
        order=list(range(count))
        if case//77%2:order.reverse()
        write(obj+32,base+0x300+order[0]*16 if count else 0)
        for rank,index in enumerate(order):
            node=base+0x300+index*16
            payload=base+0x600+index*16
            if desired<0:
                payload=[0,MASK,0x80000000,payload][case//77%4]
            else:
                kind=desired if rank>=case//77%7 and desired<=32767 else[-32768,-1,0,1,32767][(rank+case)%5]
                struct.pack_into('<h',heap,payload-base+4,kind)
            write(node,payload)
            write(node+8,(MASK if desired<0 else base+0x300+order[rank+1]*16 if rank+1<count else 0))
    elif name=='InterfaceSetRadarWorldRadius':
        args[0]=[1,-1,2,-2,3,-3,31,-31,0x3ffffff,0x4000000,0x4000001,0x7ffffff,0x8000001,0x7fffffff,0x80000001,MASK,rng.getrandbits(32)][case%17]&MASK
        if not(args[0]<<5&MASK):args[0]=1
        globals[addresses[18]-4]=bytearray(rng.randbytes(16))
    elif name=='EGSGeometry_GetFuzzyDistancePoint2Point':
        pairs=[
            ((0,0,0),(0,0,0)),((0,0,0),(4,8,12)),
            ((1,1,1),(4,4,4)),((0,0,0),(0x7fffffff,)*3),
            ((0x80000000,0,0),(0,0,0)),
            ((0x80000000,0x7fffffff,MASK),(1,0x80000000,0x80000000)),
            (tuple(rng.getrandbits(32)for _ in range(3)),tuple(rng.getrandbits(32)for _ in range(3)))]
        left,right=pairs[case%len(pairs)]
        order=[(0,1,2),(0,2,1),(1,0,2),(1,2,0),(2,0,1),(2,1,0)][case//7%6]
        second=obj+[0,4,8,12,-4,-8,0x80][case//42%7]
        for axis,index in enumerate(order):write(obj+axis*4,left[index])
        for axis,index in enumerate(order):write(second+axis*4,right[index])
        output=[obj,obj+4,obj+8,second,second+4,second+8,obj-4,base+0x800][case//7%8]
        args[:]=[obj,second,output]
    elif name=='MovementGobjUpdateMovement':
        child=[obj-196,obj-68,obj,obj+0x100,base+0x800][case%5]
        flags=[0,1,0x80,0xff,0x100,0x10000,0x80000000,0xffffff00,0x101,0x80000001,MASK,rng.getrandbits(32)]
        args[1:]=[flags[case%12],flags[case//12%12]]
        values=[0,1,0x7fffffff,0x80000000,MASK,rng.getrandbits(32)]
        for group in[20,24,28,52,56,60]:
            for axis in range(3):write(child+(group+axis)*4,values[(case+group+axis)%len(values)])
        write(obj+12,child if args[1]&255 or args[2]&255 else 0)
    elif name=='MovementBasicInfoUpdateCurrent':
        args[0]=obj+[0,4,8,12,16,20,60][case%7]
        values=[0,1,0x7fffffff,0x80000000,MASK,rng.getrandbits(32)]
        for index in range(32):write(args[0]+index*4,values[(case+index)%len(values)])
    elif name=='FindMIDIByID':
        scenario,chosen=case%8,case//8%7
        wanted=[0,1,0x7fff,0x8000,0xffff,0x10000,0x80000000,0xffff0001,rng.getrandbits(32)][case//56%9]
        args[0]=wanted
        entries=[]
        for index in range(7):
            record=base+0x400+((index*3+case//56)%7)*32
            match=index==6 or scenario in[1,2]and index==chosen or scenario==3 and index>=chosen
            write(record,wanted)
            write(record+12,(rng.getrandbits(16)<<16)|((wanted if match else wanted^(index+1))&0xffff))
            entries.append(record)
        globals[addresses[17]][:32]=struct.pack('<8I',*entries,0xa55aa55a)
        if scenario==7 and chosen<6:
            struct.pack_into('<I',globals[addresses[17]],chosen*4,addresses[17])
            args[0]=struct.unpack_from('<H',globals[addresses[17]],12)[0]|(rng.getrandbits(16)<<16)
    elif name=='FindMIDIDesc':
        count,scenario,chosen=case%10,case//10%8,case//80%10
        wanted=[0,1,0x7fff,0x8000,0x10000,0x80000000,MASK,rng.getrandbits(32)][case//80%8]
        args[0]=wanted
        entries=[]
        for index in range(11):
            record=base+0x400+((index*7+case//80)%11)*32
            match=index>count or scenario in[1,2]and index==chosen or scenario==3 and index>=chosen
            write(record,wanted if match else wanted^0x10000^(index+1))
            write(record+12,wanted)
            entries.append(record)
        entries[count]=0
        if scenario==7 and count:
            entries[0]=addresses[17]+4
            args[0]=entries[1]
        globals[addresses[17]][:]=struct.pack('<12I',*entries,0xa55aa55a)
    elif name in['FindSoundBlockByID','FindSoundBlockByNum']:
        scenario,chosen=case%8,case//8%17
        key_offset=0 if name=='FindSoundBlockByID'else 8
        wanted=[0,1,0x7fff,0x8000,0x10000,0x80000000,MASK,rng.getrandbits(32)][case//136%8]
        args[0]=wanted
        entries=[]
        for index in range(16):
            bank=base+0x400+((index*7+case//136)%16)*32
            present=scenario!=0 and(scenario!=3 or index%3!=0 or index==chosen)
            match=scenario in[2,3]and index==chosen or scenario==4 and index>=chosen or scenario==5 and index==15
            key=wanted if match else wanted^0x10000^(index+1)
            write(bank+key_offset,key)
            write(bank+8-key_offset,wanted if scenario==6 else wanted^MASK)
            entries.append(bank if present else 0)
        if scenario==7 and chosen<16:
            alias=(chosen+1)%14
            entries[chosen]=addresses[16]+alias*4
            args[0]=entries[alias+key_offset//4]
        sentinel=base+0x900
        write(sentinel+key_offset,args[0])
        globals[addresses[16]][:]=struct.pack('<18I',*entries,sentinel,0xa55aa55a)
    elif name=='GetVoiceFromField':
        masks=[0,1,1<<23,1<<24,0xffffff,0x80000000,MASK,0x555555,0xaaaaaa,rng.getrandbits(32)]
        selectors=[0,1,2,23,24,0xffff,0x10000,0x10001,0x7fff,0x8000,MASK,0x80000000,0xffff0001,rng.getrandbits(32)]
        args[:]=masks[case%len(masks)],selectors[case//len(masks)%len(selectors)]
    elif name=='SysSoundIsXAPlaying':
        globals[addresses[21]-4]=bytearray(rng.randbytes(12))
        value=(case&255)|[0,0x100,0x80000000,0xffffff00][case//256%4]
        struct.pack_into('<I',globals[addresses[21]-4],4,value)
    elif name in['SetGlobalExcite','SysSetMusicExciteLevel']:
        args[0]=case if case<256 else(rng.getrandbits(24)<<8)|(case&255)
    elif name=='SysUpdateMusicExciteLevel':
        current=case&255
        extremes=[-0x80000000,-1,0,1,127,128,255,256,0x7fffffff,ctypes.c_int32(rng.getrandbits(32)).value]
        args[0]=[current,current-1,current-6,extremes[case%len(extremes)]][case//256%4]&MASK
        struct.pack_into('<I',globals[addresses[13]],0,(rng.getrandbits(24)<<8)|current)
    elif name=='GetGlobalExcite':
        struct.pack_into('<I',globals[addresses[13]],0,[0,1,0x7f,0x80,0xff,0x100,0x1234abcd,0x80000000,MASK,rng.getrandbits(32)][case%10])
    elif name=='EGSMemAvail':
        values=[0,1,0x7fffffff,0x80000000,MASK,rng.getrandbits(32)]
        struct.pack_into('<2I',globals[addresses[9]],0,values[case%6],values[case//6%6])
    elif name=='EGSMemInit':
        boundary=addresses[15]
        args[0]=[0,1,boundary-1,boundary,boundary+1,0x7fffffff,0x80000000,0x801ff000,MASK,rng.getrandbits(32)][case%10]
    elif name=='JoystickIsDirInputDeactivated':
        scenario,sample=case%4,case//4
        primary=[0,1,0x7fffffff,0x80000000,MASK,0x100,0x10000,rng.getrandbits(32)][sample%8]if scenario==0 else 0
        secondary=sample&255 if scenario==1 else 0
        mode=[0,1,5,7,0x10005,0x10007,0x80000005,MASK][sample%8]if scenario==2 else 0
        activation=sample&255 if scenario==3 else 0
        struct.pack_into('<I',globals[addresses[4]],0,primary)
        globals[addresses[4]][4]=secondary
        struct.pack_into('<I',globals[addresses[14]],0,mode)
        globals[addresses[8]][0]=activation
    elif name=='EGSDisplayGetPointSector':
        count=case%7
        scenario=case//7%16
        order=list(range(count))
        if case//112%2:order.reverse()
        first=case//112%max(1,count)
        x,z=0,0
        if scenario==10:x,z=-0x7fffffff,0x7ffffffe
        elif scenario==11:x,z=0x7ffffffe,-0x7fffffff
        elif scenario==14:x,z=ctypes.c_int32(rng.getrandbits(32)).value,ctypes.c_int32(rng.getrandbits(32)).value
        write(obj,x);write(obj+8,z)
        globals[addresses[6]][:]=struct.pack('<I',base+0x300+order[0]*16 if count else 0)
        if not count or scenario in[0,1,2,13]:args[0]=0
        for rank,index in enumerate(order):
            node=base+0x300+index*16
            payload=base+0x600+index*64
            region=base+0x900+index*64
            descriptor=base+0xc00+index*16
            flags=rng.getrandbits(32)|0x01000000
            kind=[0,-32768,-16,239,241,32767][(case+index)%6]
            xmin,xmax,zmin,zmax=-1,1,-1,1
            if scenario==0 or scenario==13 or scenario==4 and rank<first:
                flags&=~0x01000000
            elif scenario==1:kind=-1
            elif scenario==2:kind=240
            elif scenario==5 and rank<first:kind=[-1,240][rank%2]
            elif scenario==6:xmin=0
            elif scenario==7:xmax=0
            elif scenario==8:zmin=0
            elif scenario==9:zmax=0
            elif scenario in[10,11]:xmin,zmin,xmax,zmax=-0x80000000,-0x80000000,0x7fffffff,0x7fffffff
            elif scenario==12:xmin,xmax=1,-1
            elif scenario==14:
                xmin,xmax=sorted(ctypes.c_int32(rng.getrandbits(32)).value for _ in range(2))
                zmin,zmax=sorted(ctypes.c_int32(rng.getrandbits(32)).value for _ in range(2))
                kind=[-1,240,kind][rank%3]
            elif scenario==15 and rank<first:
                if rank%3==0:flags&=~0x01000000
                elif rank%3==1:kind=-1
                else:xmin=0
            write(node,payload);write(node+8,base+0x300+order[rank+1]*16 if rank+1<count else 0)
            write(payload+16,region);write(region+40,flags)
            write(region+32,descriptor if flags&0x01000000 else 0)
            struct.pack_into('<h',heap,descriptor-base+2,kind)
            for offset,value in[(0,xmin),(16,xmax),(8,zmin),(24,zmax)]:write(region+offset,value)
    elif name=='GameCameraGetPrimaryGobj':
        globals[addresses[7]][:]=struct.pack('<I',[0,1,0x7fffffff,0x80000000,MASK,base+0x600,rng.getrandbits(32)][case%7])
    elif name=='JoystickDeactivateMenu':
        args[0]=[0,1,0x7f,0x80,0xff,0x100,0x80000000,MASK,rng.getrandbits(32)][case%9]
    elif name=='MovementBasicInfoReset':
        args[1]=0 if case%12==0 else obj+[-64,-16,-4,0,4,8,12,16,60,64,68][case%12-1]
    elif name=='GameSysIsTime':
        tick=[0,1,0x7fffffff,0x80000000,MASK,rng.getrandbits(32)][case%6];args[0]=[0,tick,(tick-1)&MASK,(tick+1)&MASK,0x80000000,MASK][case//6%6];elapsed=(tick-args[0])&MASK;args[1]=[0,1,elapsed,(elapsed-1)&MASK,(elapsed+1)&MASK,MASK][case//36%6];globals[addresses[3]][:]=struct.pack('<I',tick)
    elif name=='getShift':
        bit=case//6%31;args[0]=rng.getrandbits(32)if case%7==6 else[0,MASK,0x80000000,(1<<bit)-1,1<<bit,(1<<bit)+1][case%6]
    elif name=='JoystickDirInputDeactivate':
        args=[rng.getrandbits(32),[0,1,0x7f,0x80,0xff,0x100,0x80000000,MASK][case%8]]
    elif name=='_spu_getInTransfer':globals[addresses[5]][:]=struct.pack('<I',[0,1,2,0x7fffffff,0x80000000,MASK,rng.getrandbits(32)][case%7])
    elif name=='EGSDisplayFlashlightFrame':args[2]=[0,1,0x7f,0x80,0xff,0x100,0x80000000,0xffffff00,MASK][case%9]
    elif name=='EGSDisplayDeleteMovie':struct.pack_into('<H',heap,obj-base+6,[0,1,2,3,0xfffd,0xffff][case%6])
    elif name=='EGSDisplayPointSourceParams':args[1]=[0,1,0x7fff,0x8000,0xffff,0x10000,0x80000000,MASK][case%8]
    elif name=='EGSDisplayFlashlightParams':args[1:]=[0,0x80000000,MASK]if case%2 else args[1:]
    elif name=='EndFlash':write(obj+28,obj+[8,12,28,0x400][case%4])
    elif name=='EGSDisplaySetFogColor':args[1]=obj+[-2,-1,0,1,15,16,17,18,235,236,237,238,239,0x400][case%14]
    elif name=='JoystickGobjIsInFullRetreat':
        actor=[-32768,-1,0,1,32767][case%5];struct.pack_into('<h',heap,obj-base+2,actor);match=case%3==0;index=(actor&MASK)if match else rng.getrandbits(32);state=[0,1,2,0x7fffffff,0x80000000,MASK][case//5%6];globals[addresses[0]][:]=struct.pack('<I',index);globals[addresses[1]][:]=struct.pack('<I',state)
    elif name=='AddFaceToFaceList':
        visual=base+0x300;node=[base+0x600,obj,visual+36,visual+40][case%4];head=[0,base+0x700,node][case//4%3];args[1]=node;write(obj+8,visual);write(visual+40,head)
    elif name=='EGSDisplayGetHAWithType':
        count=case%7;desired=[0,1,MASK,0x80000000,0x7fffffff][case//7%5];args[1]=desired;write(obj+32,base+0x300 if count else 0)
        for i in range(count):
            node=base+0x300+i*16;payload=base+0x600+i*64;write(node,payload);write(node+8,node+16 if i+1<count else 0);write(payload+40,desired if i==case//35%7 else rng.getrandbits(32))
    return args,globals
@lru_cache(maxsize=None)
def xa_getter(version):
    proto=version.startswith('prototype')
    image=exe_info(ROOT/'analysis'/version/'extracted/SCUS_942.40')
    manifest=json.loads((ROOT/'config/recovered_functions.json').read_text())
    assert image['sha256']==manifest['prototype_exe_sha256'if proto else'retail_exe_sha256']
    entry=0x800c1204 if proto else 0x800c60b4
    code=image['data'][entry-image['load']:entry-image['load']+12]
    expected=('854a73a403d0b03ea43f06766a8ad85f40bb42997953651abdd34d621bd1babe'if proto
              else'94cd31f94d88175ccccaf301fc2040dc1dc1ee4ba12a1e806e1ff077374a9c60')
    assert __import__('hashlib').sha256(code).hexdigest()==expected
    return {entry:code} # Genuine fullword reference dependency, not additional C credit.
def exercise(lib,version,name,path,base,size,physical,cases):
    # Keep both callee frames and O32 caller arguments inside reserved scratch.
    code,entry,gp,addresses=original(version,name);stack=base+size-128;stop=size-256;rng=random.Random(name+version)
    callee_names={'SysSetMusicExciteLevel':['SetGlobalExcite'],'SysUpdateMusicExciteLevel':['GetGlobalExcite','SetGlobalExcite']}.get(name,[])
    callees={original(version,callee)[1]:original(version,callee)[0]for callee in callee_names}
    if name=='EGSDisplayHAStop':callees=animation_callees(version)
    if name=='SysSoundIsXAPlaying':callees=xa_getter(version)
    callback_effects,callback_words=set(),set()
    for case in range(cases):
        initial=bytearray(rng.randbytes(size));args,globals=setup(name,case,initial,base,rng,addresses);expected=initial.copy();expected_globals={a:b.copy()for a,b in globals.items()};registers=[];calls=[]
        expected_callbacks=[]
        def original_callback(values,memory,memory_base):
            expected_callbacks.append((0x10a,*values[:3],0))
            animation_callback_effect(case,base,lambda a,v:struct.pack_into('<I',memory,a-base,v&MASK))
            return 0x55aa7777
        hooks={HA_CALLBACK:original_callback}if name=='EGSDisplayHAStop'else {}
        limit=512 if name in['EGSDisplayGetPointSector','GetVoiceFromField']else 256 if name in['FindSoundBlockByID','FindSoundBlockByNum']else 160
        returned,_=execute(code,entry,args,expected,base,data_regions=expected_globals,global_pointer=gp,stack_pointer=stack,registers_out=registers,max_steps=limit,code_regions=callees,call_trace=calls,hooks=hooks)
        expected_calls=list(callees)
        if name=='EGSDisplayHAStop':
            expected_calls=expected_calls[:1]if returned==45 else expected_calls
            if expected_callbacks:
                expected_calls.insert(1,HA_CALLBACK)
                callback_effects.add(case//60%4)
                callback_words.add(expected_callbacks[0][3])
        assert [address for address,_ in calls]==expected_calls,(version,name,path,case)
        assert registers[16:24]==[0]*8 and registers[28]==gp and registers[29]==stack,(version,name,path,case)
        ctypes.memmove(physical,bytes(initial),size)
        for address,data in globals.items():ctypes.memmove(address,bytes(data),len(data))
        if name=='EGSDisplayHAStop':
            observed=[]
            def native_callback(kind,a,b,c,d):
                observed.append((kind,a,b,c,d))
                animation_callback_effect(case,base,lambda a,v:ctypes.memmove(physical+a-base,struct.pack('<I',v&MASK),4))
                return 0x55aa7777
            callback=HA_HOOK(native_callback)
            setter=api(lib,'sf_test_interface_set_hook',[HA_HOOK],None)
            setter(callback)
            try:
                actual=invoke(lib,name,path,args)
                assert observed==expected_callbacks,(version,path,case)
                assert api(lib,'sf_test_interface_errors')()==0
            finally:setter(HA_HOOK())
        else:actual=invoke(lib,name,path,args)
        detail=(version,name,path,case)
        if META[name]['returns_value']:assert actual==returned,detail
        assert ctypes.string_at(physical,stop)==bytes(expected[:stop]),detail
        for address,data in expected_globals.items():assert ctypes.string_at(address,len(data))==bytes(data),detail
    if name=='EGSDisplayHAStop'and cases>=1024:
        assert callback_effects=={0,1,2,3}
        assert {0,1,0x80000000,MASK}<=callback_words
@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('path',PATHS)
def test_radar_wrapped_zero_divisor_break(request,sandbox,psx_globals,prototype,path):
    from mips_leaf import MipsBreak
    lib=request.getfixturevalue('prototype_scalar_native'if prototype else'scalar_native')
    version='prototype-1998-11-11'if prototype else'retail-1.0'
    code,entry,gp,addresses=original(version,'InterfaceSetRadarWorldRadius')
    base,size=sandbox
    address=addresses[18]-4
    before=bytes(range(16))
    fn=api(lib,'sf_test_scalar_invoke',[U32,U32,ctypes.c_int32,ctypes.c_int32,U32,ctypes.POINTER(U32)])
    for radius in[0,0x08000000,0x80000000,0xf8000000]:
        state=bytearray(before)
        with pytest.raises(MipsBreak)as caught:
            execute(code,entry,[radius],bytearray(size),base,data_regions={address:state},
                global_pointer=gp,stack_pointer=base+size-128,max_steps=160)
        assert(caught.value.code,caught.value.subcode,caught.value.raw_code)==(7,0,0x1c00)
        assert state==before
        ctypes.memmove(address,before,len(before))
        result=U32(0xdeadbeef)
        # The existing catcher reports6 for an intercepted abort, not a MIPS code.
        assert fn(3,PATHS.index(path),ctypes.c_int32(radius).value,0,0,ctypes.byref(result))==6
        assert api(lib,'sf_test_guest_break_code')()==0x00070000
        assert result.value==0xdeadbeef and ctypes.string_at(address,len(before))==before

@pytest.mark.parametrize('name',NAMES)
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('path',PATHS)
def test_upstream_original(request,sandbox,psx_globals,name,version,path):
    lib=request.getfixturevalue('prototype_native'if version.startswith('prototype')else'native');base,size=sandbox
    exercise(lib,version,name,path,base,size,base,1024)
@pytest.mark.parametrize('prototype',[False,True])
@pytest.mark.parametrize('path',PATHS)
def test_audio_word_view_and_signed_selector(request,psx_globals,prototype,path):
    lib=request.getfixturevalue('prototype_native'if prototype else'native')
    for selector,expected in[(0,0),(0x10000,0),(0x80000000,0),(0x10001,MASK),(0xffff,MASK)]:
        assert invoke(lib,'GetVoiceFromField',path,[1,selector])==expected
    address=0x8010fd8c if prototype else 0x8011642c
    other=0x8011642c if prototype else 0x8010fd8c
    for value in[0,1,0x100,0x1ff,0x80000000,0xffffff00,MASK]:
        windows={address-4:struct.pack('<3I',0xa55aa55a,value,0x5aa55aa5),
                 other-4:struct.pack('<3I',0x12345678,(value^0xff)&MASK,0x87654321),
                 0x8010fdc4:struct.pack('<I',(value^0x55)&MASK)}
        for pointer,data in windows.items():ctypes.memmove(pointer,data,len(data))
        assert invoke(lib,'SysSoundIsXAPlaying',path,[])==value&255
        for pointer,data in windows.items():assert ctypes.string_at(pointer,len(data))==data
@pytest.mark.parametrize('name',NAMES)
@pytest.mark.parametrize('version',VERSIONS)
@pytest.mark.parametrize('path',PATHS)
def test_upstream_high_address_window(request,psx_globals,name,version,path):
    lib=request.getfixturevalue('prototype_native'if version.startswith('prototype')else'native');backing,view,physical,token=high_storage(lib)
    exercise(lib,version,name,path,token,0x4000,physical,64)
@pytest.mark.parametrize('name',NAMES)
@pytest.mark.parametrize('prototype',[False,True])
def test_dispatch_guards(request,psx_globals,sandbox,name,prototype):
    lib=request.getfixturevalue('prototype_native'if prototype else'native');row=META[name];fn=api(lib,'sf_recovered_callbacks',[U32,U32,ctypes.POINTER(U32),ctypes.POINTER(U32)],ctypes.c_int32);args=(U32*max(1,row['argument_count']))();result=U32(0xdeadbeef)
    if row['argument_count']:
        for count,pointer in[(row['argument_count']-1,args),(row['argument_count'],None)]:assert fn(int(row['retail'],0),count,pointer,ctypes.byref(result))==-row['argument_count'] and result.value==0xdeadbeef
    assert fn(0xdeadbeef,row['argument_count'],args,ctypes.byref(result))==0 and result.value==0xdeadbeef
    if name in['GetVoiceFromField','SysSoundIsXAPlaying']:
        assert fn(int(row['retail'],0),row['argument_count'],args,None)==-2
        assert result.value==0xdeadbeef
    if name in['EGSGeometry_GetFuzzyDistancePoint2Point','MovementGobjUpdateMovement']:
        base,size=sandbox
        obj,second,output=base+0x100,base+0x300,base+0x500
        flags=[(0,0),(1,0),(0,1),(0xff,0xff),(0x100,0x10000),(0x80000000,0x1000001)]
        for first,last in flags:
            initial=bytearray(b'\xa5'*size)
            if name=='EGSGeometry_GetFuzzyDistancePoint2Point':
                struct.pack_into('<3I',initial,obj-base,0,0,0)
                struct.pack_into('<3I',initial,second-base,4,8,12)
                expected=initial.copy();struct.pack_into('<I',expected,output-base,15)
                args[:]=[obj,second,output];answer=0
            else:
                struct.pack_into('<I',initial,obj-base+12,second)
                expected=initial.copy()
                for enabled,index in[(first&255,20),(last&255,52)]:
                    if enabled:
                        for axis in range(3):
                            offset=second-base+(index+axis)*4
                            values=[struct.unpack_from('<I',initial,offset+delta)[0]for delta in[0,16,32]]
                            struct.pack_into('<I',expected,offset,sum(values)&MASK)
                args[:]=[obj,first,last];answer=1
            for result_pointer in[None,ctypes.byref(result)]:
                ctypes.memmove(base,bytes(initial),size);result.value=0xdeadbeef
                assert fn(int(row['retail'],0),3,args,result_pointer)==1
                assert ctypes.string_at(base,size)==bytes(expected)
                if result_pointer is not None:assert result.value==answer
    elif name=='MovementBasicInfoUpdateCurrent':
        base,size=sandbox
        args[0]=base+0x104
        initial=bytearray((index*37+11)&255 for index in range(size))
        expected=initial.copy();expected[0x104:0x144]=initial[0x144:0x184]
        for result_pointer in[None,ctypes.byref(result)]:
            ctypes.memmove(base,bytes(initial),size);result.value=0xdeadbeef
            assert fn(int(row['retail'],0),1,args,result_pointer)==1
            assert ctypes.string_at(base,size)==bytes(expected)
            if result_pointer is not None:assert result.value==1
    elif name in['EGSDisplayGetHA','InterfaceSetRadarWorldRadius','EGSDisplayHAGetHipMotionArray','EGSDisplayHAStop','TextSetWindowColor','EGSDisplayRegisterInfraredModel']:
        base,size=sandbox
        _,_,_,addresses=original('prototype-1998-11-11'if prototype else'retail-1.0',name)
        initial=bytearray(b'\xa5'*size)
        values,regions=setup(name,7 if name=='EGSDisplayHAStop'else 93,initial,base,random.Random(name),addresses)
        args[:]=values
        expected_regions={address:bytes(data)for address,data in regions.items()}
        ctypes.memmove(base,bytes(initial),size)
        for address,data in expected_regions.items():ctypes.memmove(address,data,len(data))
        answer=invoke(lib,name,'guest',values)
        expected=ctypes.string_at(base,size)
        expected_regions={address:ctypes.string_at(address,len(data))for address,data in regions.items()}
        for result_pointer in[None,ctypes.byref(result)]:
            ctypes.memmove(base,bytes(initial),size)
            for address,data in regions.items():ctypes.memmove(address,bytes(data),len(data))
            result.value=0xdeadbeef
            assert fn(int(row['retail'],0),len(values),args,result_pointer)==1
            assert ctypes.string_at(base,size)==expected
            for address,data in expected_regions.items():assert ctypes.string_at(address,len(data))==data
            if result_pointer is not None:assert result.value==(answer if row['returns_value']else 0)
    elif name in['FindMIDIByID','FindMIDIDesc']:
        address=0x80130150 if prototype else 0x8012ff98
        record=address+0x100
        for match in[False,True]:
            args[0]=0xffff8000 if name=='FindMIDIByID'else 0x80000000
            key=args[0]if match else args[0]^1
            data=struct.pack('<4I',key,0xa55aa55a,0x5aa55aa5,key&0xffff)
            table=struct.pack('<8I',*([record]*6),0,0xa55aa55a)
            for result_pointer in[None,ctypes.byref(result)]:
                ctypes.memmove(address,table,len(table));ctypes.memmove(record,data,len(data));result.value=0xdeadbeef
                assert fn(int(row['retail'],0),1,args,result_pointer)==1
                assert ctypes.string_at(address,len(table))==table and ctypes.string_at(record,len(data))==data
                if result_pointer is not None:assert result.value==((0 if match else MASK)if name=='FindMIDIByID'else(record if match else 0))
    elif name in['FindSoundBlockByID','FindSoundBlockByNum']:
        address=0x801317c8 if prototype else 0x801311b0
        bank=address+0x100
        record=struct.pack('<3I',0x80000000,0xa55aa55a,MASK)
        table=struct.pack('<18I',*([0]*15+[bank]),bank,0xa55aa55a)
        for match in[False,True]:
            args[0]=(0x80000000 if name=='FindSoundBlockByID'else MASK)if match else 0x12345678
            for result_pointer in[None,ctypes.byref(result)]:
                ctypes.memmove(address,table,len(table));ctypes.memmove(bank,record,len(record));result.value=0xdeadbeef
                assert fn(int(row['retail'],0),1,args,result_pointer)==1
                assert ctypes.string_at(address,len(table))==table and ctypes.string_at(bank,len(record))==record
                if result_pointer is not None:assert result.value==(bank if match else 0)
    elif name=='SaveObjectivesNTimersClear':
        address=0x80121b80 if prototype else 0x80121930
        for result_pointer in[None,ctypes.byref(result)]:
            ctypes.memset(address,0xa5,32);result.value=0xdeadbeef
            assert fn(int(row['retail'],0),0,None,result_pointer)==1
            assert ctypes.string_at(address,32)==struct.pack('<8I',0,0,0,0,0,0,0x7fffffff,0)
            if result_pointer is not None:assert result.value==0
    elif name=='GameCameraGetPrimaryGobj':
        address=0x80113b2c if prototype else 0x80119194
        for value in[0,1,0x80000000,MASK]:
            ctypes.memmove(address,struct.pack('<I',value),4)
            for result_pointer in[None,ctypes.byref(result)]:
                result.value=0xdeadbeef
                assert fn(int(row['retail'],0),0,None,result_pointer)==1
                assert ctypes.string_at(address,4)==struct.pack('<I',value)
                if result_pointer is not None:assert result.value==value
    elif name=='JoystickActivate':
        address=0x801056d8 if prototype else 0x8010bb4c
        for result_pointer in[None,ctypes.byref(result)]:
            ctypes.memmove(address,b'\xa5\x5a',2);result.value=0xdeadbeef
            assert fn(int(row['retail'],0),0,None,result_pointer)==1
            assert ctypes.string_at(address,2)==b'\x00\x5a'
            if result_pointer is not None:assert result.value==0
    elif name=='EGSMemInit':
        address,boundary=(0x8010ff28,0x80145bf0)if prototype else(0x801165e8,0x8014c0a8)
        for value in[0,boundary-1,boundary,boundary+1,0x801ff000,MASK]:
            args[0]=value
            for result_pointer in[None,ctypes.byref(result)]:
                ctypes.memmove(address-4,struct.pack('<6I',0xa5a55a5a,1,2,3,4,0x5a5aa5a5),24);result.value=0xdeadbeef
                assert fn(int(row['retail'],0),1,args,result_pointer)==1
                assert ctypes.string_at(address-4,24)==struct.pack('<6I',0xa5a55a5a,boundary,value,value,value,0x5a5aa5a5)
                if result_pointer is not None:assert result.value==(value-boundary)&MASK
    elif name=='JoystickIsDirInputDeactivated':
        state,mode,activation=(0x80105804,0x801056cc,0x801056d8)if prototype else(0x8010bca8,0x8010bb40,0x8010bb4c)
        for first,second,kind,last in[(0,2,0x10005,2),(0,1,0,2),(0,2,5,2),(0x80000000,2,0,2),(0,2,0,1)]:
            regions={state:struct.pack('<2I',first,0xa5a5a500|second),mode:struct.pack('<2I',kind,0x5a5aa5a5),activation:bytes([last,0xa5])}
            for result_pointer in[None,ctypes.byref(result)]:
                for address,data in regions.items():ctypes.memmove(address,data,len(data))
                result.value=0xdeadbeef
                assert fn(int(row['retail'],0),0,None,result_pointer)==1
                for address,data in regions.items():assert ctypes.string_at(address,len(data))==data
                if result_pointer is not None:assert result.value==int(bool(first)or second==1 or kind in[5,7]or last==1)
    elif name in['EGSMemAvail','UnpauseTerrainStream','ClearMIDIMuteStatus']:
        base,active,error,mute=(0x8010ff28,0x8010fa0c,0x80106ad8,0x8010788c)if prototype else(0x801165e8,0x8011609c,0x8010d024,0x8010df08)
        for result_pointer in[None,ctypes.byref(result)]:
            ctypes.memmove(base,struct.pack('<2I',MASK,1),8)
            ctypes.memset(active,0xa5,8);ctypes.memset(error,0x5a,4);ctypes.memset(mute,0x3c,72);result.value=0xdeadbeef
            assert fn(int(row['retail'],0),0,None,result_pointer)==1
            assert ctypes.string_at(base,8)==struct.pack('<2I',MASK,1)
            assert ctypes.string_at(active,8)==(b'\xa5'*4+b'\x00'+b'\xa5'*3 if name=='UnpauseTerrainStream'else b'\xa5'*8)
            assert ctypes.string_at(error,4)==(b'\x00'+b'\x5a'*3 if name=='UnpauseTerrainStream'else b'\x5a'*4)
            assert ctypes.string_at(mute,72)==(b'\x3c'*4+b'\x00'*64+b'\x3c'*4 if name=='ClearMIDIMuteStatus'else b'\x3c'*72)
            if result_pointer is not None:assert result.value=={'EGSMemAvail':2,'UnpauseTerrainStream':0,'ClearMIDIMuteStatus':mute}[name]
    elif name in['SetGlobalExcite','GetGlobalExcite','SysSetMusicExciteLevel','SysUpdateMusicExciteLevel']:
        address=0x8010fd78 if prototype else 0x80116418
        for value in[0,1,0x7f,0x80,0xff,0x100,0x1234abcd,0x80000000,MASK]:
            args[0]=value
            for result_pointer in[None,ctypes.byref(result)]:
                before=struct.pack('<2I',value,0xa5a55a5a);ctypes.memmove(address,before,8);result.value=0xdeadbeef
                assert fn(int(row['retail'],0),row['argument_count'],args if row['argument_count']else None,result_pointer)==1
                expected=value&255
                if name=='SysUpdateMusicExciteLevel':
                    target=ctypes.c_int32(value).value
                    if target<expected:expected-=5
                    if expected<target:expected=target
                if name!='GetGlobalExcite':expected=min(expected&255,127)
                assert ctypes.string_at(address,8)==(before if name=='GetGlobalExcite'else struct.pack('<2I',expected,0xa5a55a5a))
                if result_pointer is not None:assert result.value==expected
    elif name=='_spu_getInTransfer':
        address=0x8010eac4 if prototype else 0x8011512c
        for value in[0,1,2,MASK]:
            ctypes.memmove(address,struct.pack('<I',value),4)
            for result_pointer in[None,ctypes.byref(result)]:
                result.value=0xdeadbeef
                assert fn(int(row['retail'],0),0,None,result_pointer)==1
                assert ctypes.string_at(address,4)==struct.pack('<I',value)
                if result_pointer is not None:assert result.value==(value!=1)


# Public dispatcher guard semantics are covered in the ordinary parameterized
# test above. Its zero-argument path intentionally accepts a null args vector.
