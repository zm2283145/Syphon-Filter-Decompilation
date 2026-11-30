"""Compile unchanged pinned upstream definitions into honest raw candidates.

Source census is owned by upstream_source_inventory. This adapter owns only
bounded original-code selection, explicit C/header context, pinned compilation
and checked raw comparison. It never installs tools, patches originals, stages
files or changes matching progress. Run --probe under Linux/WSL.
"""
import argparse,collections,hashlib,json,re,struct,subprocess,sys
from pathlib import Path
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
from upstream_source_inventory import UPSTREAM_COMMIT,MAIN,git_source_snapshot,source_definitions,git_project_sources,census,current_named_addresses
from compare_builds import exe_info
from organize_xport import masked_c
from probe_matching import inspect_artifact
from matching import rodata_status
COMPILERS=('gcc-2.7.2-cdk','gcc-2.7.2-psx')
FLAGS=['-quiet','-O2','-G8','-mips1','-mcpu=3000','-msoft-float']
IDENTIFIER=re.compile(r'[A-Za-z_][A-Za-z_0-9]*\Z')
sha=lambda b:hashlib.sha256(b).hexdigest()

def safe_output(root,path):
    root=Path(root).resolve();base=root/'local';path=Path(path).resolve()
    if base.resolve()!=base:raise ValueError('Ignored local/ root must not be redirected')
    if not base.is_relative_to(root)or not path.is_relative_to(base)or path==base:raise ValueError('Audit outputs must stay below ignored local/')
    return path

def overlaps(address,size,spans):return any(address<lo+length and lo<address+size for lo,length in spans)

def closed_leaf(data,offset,maximum=128):
    """Conservative first-real-return CPU slot, not a MAP interval.

    Multiple returns, calls, syscalls, COP state and absolute jumps are outside
    this selector. Omission is not a claim that source is absent/unimplemented.
    """
    if offset<0 or offset%4 or maximum not in(128,256,512):return None
    words=[]
    for index in range(maximum//4):
        at=offset+index*4
        if at+4>len(data):return None
        value=struct.unpack_from('<I',data,at)[0];words.append(value)
        if value==0x03e00008:
            if at+8>len(data)or(index+2)*4>maximum:return None
            words.append(struct.unpack_from('<I',data,at+4)[0]);break
    else:return None
    control=lambda w:w>>26 in(1,2,3,4,5,6,7)or w>>26==0 and w&63 in(8,9)
    for index,w in enumerate(words):
        op,rt,fn=w>>26,(w>>16)&31,w&63
        if op in(2,3,0x10,0x11,0x12,0x13,0x32,0x3a)or op==0 and fn in(9,12):return None
        if op==0 and fn==8 and w!=0x03e00008:return None
        if op in(1,4,5,6,7):
            if op==1 and rt not in(0,1):return None
            target=index+1+(((w&65535)^32768)-32768)
            if not 0<=target<len(words)-1:return None
        if control(w)and(index+1==len(words)or control(words[index+1])):return None
    return data[offset:offset+4*len(words)]

def context_bytes(path,gp_literal=None):
    raw=Path(path).read_bytes();text=raw.decode('utf-8-sig')
    if b'\0'in raw or re.search(r'\b(?:asm|__asm|__asm__)\b',masked_c(text)):raise ValueError('Context must be ordinary C text, without assembly shortcuts')
    if gp_literal is not None:raw+=b'\n'+gp_literal+b'\n'
    return raw

def existing_gp_literal(snapshot,image):
    raw=snapshot['files'].get('src/game_draft.h',b'');match=re.search(rb'^#define SF_DRAFT_GP (0x[0-9a-fA-F]+[uU]?)\r?$',raw,re.M)
    if not match or int(match[1].rstrip(b'uU'),0)!=image['gp']:raise ValueError('Pinned upstream retail GP macro is absent or differs from original startup')
    return match[0].rstrip(b'\r')

def parse_bindings(values):
    result={}
    for value in values:
        name,address=value.split('=',1)
        if not IDENTIFIER.fullmatch(name)or name in result:raise ValueError('Binding names must be unique C identifiers')
        address=int(address,0)
        if not 0x80010000<=address<0x80200000:raise ValueError('Explicit address bindings must lie in scoped PS1 RAM')
        result[name]=address
    return result

def naming(root):
    result={}
    files=[root/'config/source_migration.json',*sorted((root/'config').glob('symbol_updates_batch*.json'))]
    for file in files:
        if not file.is_file():continue
        for row in json.loads(file.read_text()).get('entries',[]):
            if row.get('retail_address'):result[int(row['retail_address'],0)]=row
    return result

def select(snapshot,config,image,maximum,root):
    spans=[(int(f['address'],0),int(f['size']))for f in config['functions']];start,end=int(config['text_start'],0),int(config['text_end_exclusive'],0);groups=collections.defaultdict(list)
    projects=git_project_sources(root,snapshot['commit'],snapshot['files']);listed={r['path']for r in projects['source_items']};names=naming(root)
    for path,raw in snapshot['files'].items():
        if not path.endswith('.c'):continue
        for definition in source_definitions(path,raw):
            if definition['macro_template']:continue
            markers={(m['image'],m['address'])for m in definition['markers']}
            address=next(iter(markers))[1]if len(markers)==1 and next(iter(markers))[0]==MAIN else definition['identifier_address_hint']if not markers else None
            if address is None or not start<=address<end:continue
            groups[address].append(dict(definition,project_listed=path in listed,source_image=MAIN if markers else None))
    known=[int(row['address'],0)for row in json.loads((root/'config/retail_function_inventory.json').read_text())['entries']];selected=[]
    for address,definitions in groups.items():
        if all(d['explicit_abort_boundary']for d in definitions):continue
        code=closed_leaf(image['data'],address-image['load'],maximum)
        if not code or overlaps(address,len(code),spans)or any(address<a<address+len(code)for a in known):continue
        definitions.sort(key=lambda d:(d['source_image']!=MAIN,not d['project_listed'],d['explicit_abort_boundary'],d['path'],d['name']))
        named=names.get(address,{})
        selected.append(dict(address=hex(address),size=len(code),target_sha256=sha(code),name=named.get('original_symbol'),prototype=named.get('prototype_address'),definition=definitions[0],alternative_definitions=definitions[1:],canonical_entry_status='not_reviewed',original_source_ownership='unknown',native_guest_abi_status='not_reviewed'))
    return sorted(selected,key=lambda r:(not bool(r['name']),r['size'],int(r['address'],0)))

def execute_probe(root,out,row,snapshot,image,header,bindings):
    definition=row['definition'];text=snapshot['files'][definition['path']].decode('utf-8-sig');body=text[definition['start']:definition['end']];assert sha(body.encode())==definition['body_sha256'];name=definition['name']
    result=dict(row,source_body_unchanged=True,declared_source_signature=body[:body.index('{')].strip(),progress_credit=0,trials=[])
    if not IDENTIFIER.fullmatch(name):return dict(result,status='needs_context',reason='Unsupported source identifier')
    if'SF_DRAFT_GP'in body and '#define SF_DRAFT_GP 'not in header.read_text():return dict(result,status='needs_context',reason='Missing explicit target GP context; no invented register binding')
    folder=out/(row['address']+'_'+name);folder.mkdir(exist_ok=False);source=folder/'body.c';source.write_text('#include "'+header.name+'"\n'+body+'\n');pp=folder/'body.i'
    cpp=['cpp','-P','-DSF_PS1_MATCHING','-nostdinc','-I'+str(root/'tools/ps1_compat'),'-I'+str(header.parent),str(source),'-o',str(pp)];run=subprocess.run(cpp,capture_output=True,text=True,cwd=root)
    if run.returncode:return dict(result,status='needs_context',reason='Preprocessor failure',diagnostic=run.stderr[-4000:])
    entry=int(row['address'],0);target=image['data'][entry-image['load']:entry-image['load']+row['size']]
    for compiler in COMPILERS:
        tool=root/'local/toolchain'/compiler/'cc1';trial=dict(compiler=compiler,flags=FLAGS,compiler_sha256=sha(tool.read_bytes()),context_sha256=sha(header.read_bytes()),preprocessed_sha256=sha(pp.read_bytes()),explicit_symbol_bindings=bindings)
        place=folder/compiler;place.mkdir();asm,obj,elf,ld=[place/('function.'+suffix)for suffix in('s','o','elf','ld')]
        commands=[('compile',[str(tool),*FLAGS,str(pp),'-o',str(asm)]),('assemble',[sys.executable,'tools/maspsx_adapter.py','--aspsx-version=2.77','--run-assembler','-G8','--dont-force-G0','-o',str(obj)]),('link',['mipsel-linux-gnu-ld','-T',str(ld),'-e',name,'-o',str(elf),str(obj)])]
        provisions=''.join('PROVIDE('+symbol+' = '+hex(address)+');\n'for symbol,address in bindings.items());ld.write_text('_gp = '+hex(image['gp'])+';\n'+provisions+'SECTIONS { .text '+hex(entry)+' : SUBALIGN(4) { *(.text) } /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.gnu.attributes) } }\n')
        failed=False
        for stage,command in commands:
            if stage=='assemble':
                with asm.open('rb')as stream:run=subprocess.run(command,stdin=stream,capture_output=True,text=True,cwd=root)
            else:run=subprocess.run(command,capture_output=True,text=True,cwd=root)
            if run.returncode:trial.update(status='needs_context',stage=stage,diagnostic=run.stderr[-4000:]);failed=True;break
        if not failed:
            try:compiled,sections=inspect_artifact(elf,name,entry);rodata_status({},sections)
            except ValueError as error:trial.update(status='needs_context',stage='artifact_validation',diagnostic=str(error))
            else:trial.update(status='raw_exact_candidate'if compiled==target else'nonmatching_compiled',compiled_size=len(compiled),compiled_sha256=sha(compiled),exact=compiled==target,elf=elf.relative_to(out.parent).as_posix())
        result['trials'].append(trial)
    result['status']='raw_exact_candidate'if any(t['status']=='raw_exact_candidate'for t in result['trials'])else'nonmatching_compiled'if any(t['status']=='nonmatching_compiled'for t in result['trials'])else'needs_context'
    return result

def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--upstream-ref',default=UPSTREAM_COMMIT);parser.add_argument('--out',type=Path,required=True);parser.add_argument('--original',type=Path);parser.add_argument('--context',type=Path);parser.add_argument('--upstream-gp-literal',action='store_true');parser.add_argument('--bind',action='append',default=[]);parser.add_argument('--max-bytes',type=int,choices=(128,256,512),default=128);parser.add_argument('--limit',type=int,default=100);parser.add_argument('--all',action='store_true');parser.add_argument('--probe',action='store_true');args=parser.parse_args()
    if args.probe and sys.platform=='win32':raise ValueError('Pinned MIPS probes run under Linux/WSL; no implicit install/delegation')
    if not 1<=args.limit<=100:raise ValueError('Use bounded limit1..100 or explicit --all')
    out=safe_output(ROOT,args.out);out.mkdir(parents=True,exist_ok=False);config=json.loads((ROOT/'config/ps1_matching.json').read_text());image=exe_info(args.original or ROOT/'analysis/retail-1.0/extracted/SCUS_942.40');assert image['sha256']==config['original_executable_sha256'];snapshot=git_source_snapshot(ROOT,args.upstream_ref);candidates=select(snapshot,config,image,args.max_bytes,ROOT)
    header=out/'audit_context.h';header.write_bytes(context_bytes(args.context or Path(__file__).with_name('upstream_reuse_target_context.h'),existing_gp_literal(snapshot,image)if args.upstream_gp_literal else None));bindings=parse_bindings(args.bind)
    chosen=candidates if args.all else candidates[:args.limit];report=dict(schema_version=1,status='source_candidates_only_zero_progress',upstream_commit=snapshot['commit'],original_executable_sha256=image['sha256'],global_pointer=hex(image['gp']),configured_functions=len(config['functions']),max_bytes=args.max_bytes,eligible_candidates=len(candidates),context_sha256=sha(header.read_bytes()),explicit_symbol_bindings=bindings,census=census(snapshot,config,current_named_addresses(ROOT)),candidates=chosen,limits=['Raw equality is not original canonical entry, C ABI, native/guest behavior, source ownership or matching progress.','Incomplete/multi-return/call/COP/absolute-jump candidates are omitted conservatively; omission is not absent code.','Unknown original declarations/locals/folders and data identities stay unknown; context/bindings require separate review.'])
    if args.probe:
        work=out/'probes';work.mkdir();rows=[execute_probe(ROOT,work,row,snapshot,image,header,bindings)for row in chosen];report.update(status='executed_raw_candidates_zero_progress',rows=rows,outcomes=dict(collections.Counter(row['status']for row in rows)))
    (out/'report.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({k:v for k,v in report.items()if k not in('rows','candidates','census')},indent=2))
if __name__=='__main__':main()
