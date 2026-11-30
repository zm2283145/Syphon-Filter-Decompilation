"""Conservative raw MIPS leaf templates. A draft/raw match grants no credit."""
import re,struct

class Unsupported(ValueError):pass
def sx16(word):return((word&65535)^32768)-32768
def constant(value):return('constant',value&0xffffffff)
ZERO=constant(0)
def binary(op,left,right):
    if left is None or right is None:raise Unsupported('read of unknown or load-delayed register')
    if left[0]==right[0]=='constant':
        a,b=left[1],right[1];return constant({'+':lambda:a+b,'-':lambda:a-b,'&':lambda:a&b,'|':lambda:a|b,'^':lambda:a^b,'<':lambda:int(a<b)}[op]())
    if op in['+','|','^']and right==ZERO:return left
    return('binary',op,left,right)
def expression(expr):
    kind=expr[0]
    if kind=='constant':return f'0x{expr[1]:08x}u'
    if kind=='argument':return'arg'+str(expr[1])
    if kind=='load':return'value_'+str(expr[1])
    if kind=='binary':return'('+expression(expr[2])+' '+expr[1]+' '+expression(expr[3])+')'
    if kind=='shift':
        source=expression(expr[2]);bits=expr[3]
        return('(uint32_t)((int32_t)('+source+') >> '+str(bits)+')'if expr[1]=='sra'else'('+source+(' << 'if expr[1]=='sll'else' >> ')+str(bits)+')')
    raise Unsupported('unknown expression')
def used_loads(expr):
    if expr is None:return set()
    if expr[0]=='load':return{expr[1]}
    if expr[0]=='binary':return used_loads(expr[2])|used_loads(expr[3])
    if expr[0]=='shift':return used_loads(expr[2])
    return set()
def arguments(expr):
    if expr is None:return set()
    if expr[0]=='argument':return{expr[1]}
    if expr[0]=='binary':return arguments(expr[2])|arguments(expr[3])
    if expr[0]=='shift':return arguments(expr[2])
    return set()
def ctype(width,signed=False):return('int'if signed else'uint')+str(width*8)+'_t'
def memory(base,offset,width,signed,kind):
    if base is None:raise Unsupported('unknown memory base')
    if base[0]not in['constant','argument','load']:raise Unsupported('computed address requires m2c/manual review')
    if base[0]=='constant':
        address=(base[1]+offset)&0xffffffff
        if not 0x80010000<=address<0x80200000:raise Unsupported('non-RAM/MMIO memory requires manual review')
        if address%width:raise Unsupported('unaligned global access')
        return dict(kind=kind,address=address,width=width,signed=signed)
    if not-4096<=offset<=4096 or offset%width:raise Unsupported('object offset/alignment outside bounded template')
    return dict(kind='object',base=base,offset=offset,width=width,signed=signed)
def mem_c(ref):
    if ref['kind']in['gp','absolute']:
        name=f"leaf_g_{ref['address']:08X}_{ref['width']}"
        return name if ref['kind']=='gp'else name+'[0]'
    address='(uintptr_t)('+expression(ref['base'])+')'
    if ref['offset']:address+=' + ('+str(ref['offset'])+')'
    return'*('+ctype(ref['width'],ref['signed'])+' *)('+address+')'
def analyze(code,gp,text_range=None):
    if len(code)%4 or not 8<=len(code)<=128:raise Unsupported('bounded aligned leaf size required')
    words=struct.unpack('<'+'I'*(len(code)//4),code)
    returns=[i for i,w in enumerate(words)if w==0x03e00008]
    if returns!=[len(words)-2]:raise Unsupported('requires one terminal jr-ra and its delay slot')
    regs=[None]*32;regs[0]=ZERO;regs[28]=constant(gp)
    for i in range(4):regs[4+i]=('argument',i)
    pending=None;effects=[];loads=[];used=set();global_refs=[];saved=set(range(16,24))|{28,29,30,31}
    def read(index):return regs[index]
    for index,word in enumerate(words):
        op,rs,rt,rd,sa,fn=word>>26,(word>>21)&31,(word>>16)&31,(word>>11)&31,(word>>6)&31,word&63
        imm=sx16(word);write=None;next_pending=None
        if word in[0,0x03e00008]:pass
        elif op==0:
            if fn in[0,2,3]:
                if read(rt)is None:raise Unsupported('unknown shift source/load delay')
                write=(rd,('shift',{0:'sll',2:'srl',3:'sra'}[fn],read(rt),sa))
            elif fn in[33,35,36,37,38,43]:write=(rd,binary({33:'+',35:'-',36:'&',37:'|',38:'^',43:'<'}[fn],read(rs),read(rt)))
            else:raise Unsupported('unsupported integer/control/HI-LO instruction')
        elif op==15 and rs==0:write=(rt,constant((word&65535)<<16))
        elif op in[9,12,13,14]:write=(rt,binary({9:'+',12:'&',13:'|',14:'^'}[op],read(rs),constant(imm if op==9 else word&65535)))
        elif op in[32,33,35,36,37,40,41,43]:
            load=op in[32,33,35,36,37];width={32:1,33:2,35:4,36:1,37:2,40:1,41:2,43:4}[op]
            ref=memory(read(rs),imm,width,op in[32,33],'gp'if rs==28 else'absolute')
            if ref['kind']in['gp','absolute']:
                if not load and text_range and text_range[0]<=ref['address']<text_range[1]:raise Unsupported('write into scoped text requires manual classification')
                global_refs.append(ref)
            if load:
                if rt in saved:raise Unsupported('load writes callee-saved/stack/global-pointer register')
                identifier=len(loads);loads.append(ref);effects.append(('load',identifier,ref));next_pending=(rt,('load',identifier))
            else:
                if read(rt)is None:raise Unsupported('store reads unknown/load-delayed register')
                effects.append(('store',ref,read(rt)));used|=used_loads(read(rt))
                if ref['kind']=='object':used|=used_loads(ref['base'])
        else:raise Unsupported('branch/call/coproc/syscall outside strict straight-line templates')
        # R3000 previous load becomes visible AFTER current operand reads.
        if pending and pending[0]:regs[pending[0]]=pending[1]
        if write and write[0]:
            if write[0]in saved:raise Unsupported('callee-saved/stack/global-pointer write')
            regs[write[0]]=write[1]
        pending=next_pending
    result=regs[2];used|=used_loads(result)
    for ref in loads:
        if ref['kind']=='object':used|=used_loads(ref['base'])
    if set(range(len(loads)))-used:raise Unsupported('unused read/fault scope is not a safe template')
    stores=[effect for effect in effects if effect[0]=='store']
    if len(loads)>3 or len(stores)>3:raise Unsupported('too many memory effects for bounded templates')
    if not loads and not stores and(result is None or result[0]!='constant'):raise Unsupported('not an accessor/store/mask candidate')
    if stores and loads:family='read_modify_write';score=85
    elif stores:family='scalar_stores';score=90 if len(stores)<=2 else 80
    elif loads:family='getter'if len(loads)==1 else'pointer_getter';score=100 if len(loads)==1 else 75
    else:family='constant_return';score=60
    arg_ids=set();globals_by_key={};statements=[]
    for effect in effects:
        if effect[0]=='load':
            _,identifier,ref=effect
            statements.append('    value_'+str(identifier)+' = (uint32_t)'+mem_c(ref)+';')
        else:
            _,ref,value=effect;statements.append('    '+mem_c(ref)+' = ('+ctype(ref['width'])+')('+expression(value)+');');arg_ids|=arguments(value)
        if ref['kind']=='object':arg_ids|=arguments(ref['base'])
    arg_ids|=arguments(result)
    for ref in global_refs:
        key=(ref['address'],ref['width']);previous=globals_by_key.get(key)
        if previous and(previous['kind']!=ref['kind']or previous['signed']!=ref['signed']):raise Unsupported('inconsistent scalar view requires manual context')
        globals_by_key[key]=ref
    declarations=[];bindings={}
    for ref in globals_by_key.values():
        name=f"leaf_g_{ref['address']:08X}_{ref['width']}";declarations.append('extern '+ctype(ref['width'],ref['signed'])+' '+name+('[]'if ref['kind']=='absolute'else'')+';');bindings[name]=ref['address']
    if result is not None:statements.append('    return '+expression(result)+';')
    return dict(family=family,score=score,arity=max(arg_ids)+1 if arg_ids else 0,return_type='uint32_t'if result is not None else'void',
                declarations=declarations,local_declarations=['    uint32_t value_'+str(i)+';'for i in range(len(loads))],
                statements=statements,bindings=bindings,loads=len(loads),stores=len(stores),
                abi_status='machine-word draft only; original C signature/types/locals unknown')
def generate(name,analysis):
    if not re.fullmatch(r'[A-Za-z_]\w*',name):raise ValueError('Unsafe C identifier')
    parameters=', '.join('uint32_t arg'+str(i)for i in range(analysis['arity']))or'void'
    return('/* UNREVIEWED DRAFT: authored machine-word/offset labels, not original types or locals.\n'
            ' * Raw equality is not identity/ABI/native/guest validation or progress credit. */\n#include <stdint.h>\n'+
            '\n'.join(analysis['declarations'])+'\n'+analysis['return_type']+' '+name+'('+parameters+')\n{\n'+
            '\n'.join(analysis['local_declarations']+analysis['statements'])+'\n}\n')

REG=['zero','at','v0','v1','a0','a1','a2','a3',*[f't{i}'for i in range(8)],*[f's{i}'for i in range(8)],'t8','t9','k0','k1','gp','sp','fp','ra']
def assembly(name,code,entry,gp):
    """Text only. Symbolic GP labels preserve decoded addresses, never data."""
    if not re.fullmatch(r'[A-Za-z_]\w*',name)or not code or len(code)%4:raise Unsupported('unsafe name or unaligned instruction input')
    words=struct.unpack('<'+'I'*(len(code)//4),code);lines=['.text','glabel '+name];bindings={};r=lambda n:'$'+REG[n]
    for i,w in enumerate(words):
        pc=entry+4*i;op,rs,rt,rd,sa,fn=w>>26,(w>>21)&31,(w>>16)&31,(w>>11)&31,(w>>6)&31,w&63
        lines.append(f'.L{pc:08X}:');imm=sx16(w)
        if w==0:line='nop'
        elif op==0:
            if fn in[0,2,3]:line={0:'sll',2:'srl',3:'sra'}[fn]+' '+r(rd)+', '+r(rt)+', '+str(sa)
            elif fn in[33,35,36,37,38,39,42,43]:line={33:'addu',35:'subu',36:'and',37:'or',38:'xor',39:'nor',42:'slt',43:'sltu'}[fn]+' '+r(rd)+', '+r(rs)+', '+r(rt)
            elif fn==8:line='jr '+r(rs)
            elif fn in[16,18]:line=('mfhi'if fn==16 else'mflo')+' '+r(rd)
            elif fn in[24,25,26,27]:line={24:'mult',25:'multu',26:'div',27:'divu'}[fn]+' '+r(rs)+', '+r(rt)
            else:raise Unsupported('m2c formatter rejects syscall/unknown SPECIAL')
        elif op in[2,3]:
            target=((pc+4)&0xf0000000)|((w&0x3ffffff)<<2)
            label=f'.L{target:08X}'if entry<=target<entry+len(code)else f'leaf_fn_{target:08X}'
            if label.startswith('leaf_'):bindings[label]=target
            line=('j'if op==2 else'jal')+' '+label
        elif op in[1,4,5,6,7]:
            target=(pc+4+imm*4)&0xffffffff
            if not entry<=target<entry+len(code):raise Unsupported('branch leaves candidate bounds')
            if op==1:
                if rt not in[0,1]:raise Unsupported('branch-and-link needs manual context')
                line=('bltz'if rt==0 else'bgez')+' '+r(rs)+', '
            else:line={4:'beq',5:'bne',6:'blez',7:'bgtz'}[op]+' '+r(rs)+(', '+r(rt)if op in[4,5]else'')+', '
            line+=f'.L{target:08X}'
        elif op in[8,9,10,11,12,13,14]:line={8:'addi',9:'addiu',10:'slti',11:'sltiu',12:'andi',13:'ori',14:'xori'}[op]+' '+r(rt)+', '+r(rs)+', '+str(imm if op<12 else w&65535)
        elif op==15:line='lui '+r(rt)+', '+hex(w&65535)
        elif op in[32,33,35,36,37,40,41,43]:
            operand=str(imm)
            if rs==28:
                address=(gp+imm)&0xffffffff;label=f'leaf_g_{address:08X}';bindings[label]=address;operand='%gp_rel('+label+')'
            line={32:'lb',33:'lh',35:'lw',36:'lbu',37:'lhu',40:'sb',41:'sh',43:'sw'}[op]+' '+r(rt)+', '+operand+'('+r(rs)+')'
        else:raise Unsupported('m2c formatter rejects coprocessor/unknown opcode')
        lines.append('    '+line)
    return'\n'.join(lines)+'\n',bindings
