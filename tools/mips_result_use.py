"""Conservative outgoing-v0 first-use analysis; not whole-program ABI proof."""
import collections,json,struct

def signed(x):return(x&0x7fff)-(x&0x8000)

def decode(w):
    op,rs,rt,rd,fun=w>>26,(w>>21)&31,(w>>16)&31,(w>>11)&31,w&63
    read=set();write=set();load=False;kind='ordinary'
    if w==0:return read,write,load,'nop'
    if op==0:
        if fun in [0,2,3]:read={rt};write={rd};kind='shift'
        elif fun in [4,6,7]:read={rs,rt};write={rd};kind='variable_shift'
        elif fun in [8,9]:read={rs};write={rd}if fun==9 else set();kind='jalr'if fun==9 else'jr'
        elif fun in [16,18]:write={rd};kind='read_hilo'
        elif fun in [17,19]:read={rs};kind='write_hilo'
        elif fun in [24,25,26,27]:read={rs,rt};kind='multiply_divide'
        elif fun in [32,33,34,35,36,37,38,39,42,43]:
            read={rs,rt};write={rd};kind='arithmetic'
            if rs==rt and fun in [34,35,38,42,43]:read=set()
        elif fun in [12,13]:kind='trap'
        else:kind='unsupported'
    elif op in [1,4,5,6,7]:
        read={rs,rt}if op in [4,5]else{rs};kind='branch'
        # Link/other REGIMM encodings need a separately reviewed call model.
        if op==1 and rt not in [0,1]:kind='unsupported'
        if op in [6,7] and rt!=0:kind='unsupported'
    elif op in [2,3]:kind='jal'if op==3 else'jump';write={31}if op==3 else set()
    elif op in [8,9,10,11,12,13,14]:
        read={rs};write={rt};kind='immediate'
        if op==12 and w&0xffff==0:read=set()
    elif op==15:write={rt};kind='constant'
    elif op in [32,33,34,35,36,37,38]:
        read={rs,rt}if op in [34,38]else{rs};write={rt};load=True;kind='load'
    elif op in [40,41,42,43,46]:read={rs,rt};kind='store'
    else:kind='unsupported'
    return read-{0},write-{0},load,kind

def first_use(image,start,end,callsite,max_states=8192):
    data,base=image['data'],image['load']
    def word(pc):
        if not start<=pc<end:return None
        return struct.unpack_from('<I',data,pc-base)[0]
    outcomes=[];visited=set();queue=collections.deque([(callsite+8,None,[])])
    def record(kind,pc,path,**extra):outcomes.append(dict(kind=kind,address=hex(pc),path=[hex(p)for p in path],**extra))
    def ordinary(pc,pending,path):
        w=word(pc)
        if w is None:record('left_code_scope',pc,path);return None
        read,write,load,kind=decode(w)
        if kind=='unsupported':record('unsupported',pc,path);return None
        if kind=='trap':record('exception_boundary',pc,path+[pc]);return None
        if 2 in read:record('first_v0_read',pc,path+[pc],operation=kind);return None
        if 2 in write and not load:record('overwritten',pc,path+[pc],operation=kind);return None
        if pending is not None:record('overwritten_after_load_delay',pending,path+[pc],delay_instruction=hex(pc));return None
        return pc if load and 2 in write else None,kind,w
    while queue and len(visited)<max_states:
        pc,pending,path=queue.popleft()
        if(pc,pending)in visited:continue
        visited.add((pc,pending));w=word(pc)
        if w is None:record('left_code_scope',pc,path);continue
        read,write,load,kind=decode(w)
        if kind in ['jump','branch','jr','jal','jalr']:
            if 2 in read:
                if kind=='branch' and((w>>26 in [4,5])and((w>>21)&31)==((w>>16)&31)):
                    pass
                else:record('first_v0_read',pc,path+[pc],operation=kind);continue
            if pending is not None:record('overwritten_after_load_delay',pending,path+[pc],delay_instruction=hex(pc));continue
            delayed=ordinary(pc+4,None,path+[pc])
            if delayed is None:continue
            delay_pending,delay_kind,delay_word=delayed
            if delay_kind in ['jump','branch','jr','jal','jalr']:record('control_in_delay_slot',pc+4,path+[pc]);continue
            next_path=path+[pc,pc+4]
            if kind in ['jal','jalr']:
                record('later_call_before_v0_read',pc,next_path,target=hex(0x80000000|((w&0x3ffffff)<<2))if kind=='jal'else'unknown');continue
            if kind=='jr':
                result='return_preserves_v0'if((w>>21)&31)==31 else'indirect_jump'
                if delay_pending is not None:result='uncertain_return_with_pending_v0_load'
                record(result,pc,next_path);continue
            if kind=='jump':queue.append((0x80000000|((w&0x3ffffff)<<2),delay_pending,next_path));continue
            op=w>>26;rs=(w>>21)&31;rt=(w>>16)&31;target=pc+4+4*signed(w&0xffff)
            if op in [4,5]and rs==rt:targets=[target]if op==4 else[pc+8]
            else:targets=[target,pc+8]
            for successor in targets:queue.append((successor,delay_pending,next_path))
        else:
            result=ordinary(pc,pending,path)
            if result is not None:queue.append((pc+4,result[0],path+[pc]))
    if queue:record('state_limit',callsite,[])
    unique={json.dumps(dict((k,v)for k,v in r.items()if k!='path'),sort_keys=True):r for r in outcomes}
    return list(unique.values())
