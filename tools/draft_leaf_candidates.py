"""Rank private leaf candidates and generate unreviewed C. Never awards progress.

Inputs are local discovery hints, not verified identities or source ownership.
Ordinary runs never download tools. All generated output remains in ignored local/.
"""
from pathlib import Path
import argparse,csv,hashlib,json,os,re,struct,subprocess,sys,time
from bootstrap_m2c import ROOT,ignored_path,load_pin,run_m2c
from leaf_templates import analyze,assembly,generate,Unsupported
sys.path.insert(0,str(ROOT/'tools'))
from compare_builds import exe_info

WARNING='UNREVIEWED DRAFT; identity, boundaries, ABI, source ownership and native/guest behavior remain unverified; zero progress credit.'
sha=lambda data:hashlib.sha256(data).hexdigest()
number=lambda value:int(value,0)if isinstance(value,str)else int(value)

def raw_result(compiled,target):
    equal=compiled==target
    return dict(status='raw_equal_draft'if equal else'raw_different_draft',compiled_size=len(compiled),target_size=len(target),compiled_sha256=sha(compiled),target_sha256=sha(target),raw_equal=equal,progress_credit=0)

def checked_code(path,name,entry):
    from probe_matching import inspect_artifact
    from matching import rodata_status
    code,sections=inspect_artifact(path,name,entry)
    rodata_status({},sections) # No original data slot is declared by this draft tool.
    return code

def fresh_probe_paths(folder):
    folder=ignored_path(folder)
    folder.mkdir(exist_ok=False) # Never follow pre-existing child output symlinks.
    return[ignored_path(folder/('probe.'+suffix))for suffix in ['i','s','o','elf','ld']]

def write_new(path,text):
    path=ignored_path(path);path.parent.mkdir(parents=True,exist_ok=True)
    if path.exists()and path.read_text()!=text:raise ValueError('Refusing to overwrite existing different output: '+str(path))
    if not path.exists():path.write_text(text,encoding='utf-8',newline='\n')

def select(queue,config,excluded=()):
    """Reject ambiguous discovery rows; configured addresses are never drafted."""
    names=set();addresses=set();result=[];skipped=[]
    known_names={f['name']for f in config['functions']};known_spans=[(number(f['address']),number(f['address'])+f['size'])for f in config['functions']]
    for row in queue:
        name=row['name'];address=number(row['retail']);size=row['return_bounded_candidate_size']
        if not re.fullmatch(r'[A-Za-z_]\w*',name)or name in names or address in addresses:raise ValueError('Unsafe/duplicate/conflicting discovery identity')
        names.add(name);addresses.add(address)
        if not isinstance(size,int)or isinstance(size,bool)or size%4 or not 8<=size<=128 or address%4:raise ValueError('Invalid bounded candidate')
        if not re.fullmatch('[0-9a-f]{64}',row.get('retail_sha256','')):raise ValueError('Invalid candidate hash')
        overlaps=any(address<end and start<address+size for start,end in known_spans)
        reason='configured name/span overlap'if name in known_names or overlaps else'excluded/claimed'if name in set(excluded)else None
        (skipped if reason else result).append(dict(row,skip_reason=reason)if reason else dict(row))
    return result,skipped

def discover(matches,image,max_span=96):
    """Find return-bounded hints in compare_builds CSV; never certify identity."""
    accepted={'exact_unique','relocation_unique_candidate','relocation_edge_corroborated_candidate','short_span_multi_caller_candidate','short_span_callee_corroborated_candidate'}
    rows=[]
    for item in matches:
        if item['status']not in accepted or not item['retail_address']or not re.fullmatch(r'[A-Za-z_]\w*',item['names']):continue
        span=int(item['span_bytes']);address=number(item['retail_address']);offset=address-image['load']
        if not 8<=span<=max_span or span%4 or address%4 or not 0<=offset<=len(image['data'])-span:continue
        data=image['data'][offset:offset+span];words=struct.unpack('<'+'I'*(span//4),data)
        returns=[i for i,word in enumerate(words[:-1])if word==0x03e00008]
        calls=any(word>>26==3 or(word>>26==0 and word&63==9)for word in words)
        if not returns or calls:continue
        end=returns[-1]+2
        if any(words[end:]):continue
        rows.append(dict(name=item['names'],retail=item['retail_address'],prototype=item['prototype_address'],map_span=span,return_bounded_candidate_size=4*end,
                         counterpart_evidence=item['status'],retail_sha256=sha(data[:4*end]),status=WARNING))
    return rows

def image_and_config():
    config=json.loads((ROOT/'config/ps1_matching.json').read_text())
    image=exe_info(ROOT/'analysis/retail-1.0/extracted/SCUS_942.40')
    if image['sha256']!=config['original_executable_sha256']:raise ValueError('Original executable hash mismatch')
    return image,config

def scan(queue,config,image,excluded=()):
    selected,skipped=select(queue,config,excluded);rows=[]
    scope=(number(config['text_start']),number(config['text_end_exclusive']))
    for item in selected:
        address=number(item['retail']);size=item['return_bounded_candidate_size'];offset=address-image['load']
        if not scope[0]<=address<address+size<=scope[1]or not 0<=offset<=len(image['data'])-size:raise ValueError('Candidate outside hash-checked executable scope')
        code=image['data'][offset:offset+size]
        if sha(code)!=item['retail_sha256']:raise ValueError('Candidate bytes/hash mismatch: '+item['name'])
        row=dict(item,score=0,template_status='unsupported',warning=WARNING,progress_credit=0,
                 counterpart_status='queue_hint_requires_independent_call_map_review',boundary_status='return_bounded_hint_requires_review')
        try:
            result=analyze(code,image['gp'],scope);row.update(score=result['score'],family=result['family'],template_status='draftable',analysis=result)
        except Unsupported as error:row['refusal']=str(error)
        rows.append(row)
    return sorted(rows,key=lambda x:(-x['score'],x['return_bounded_candidate_size'],x['name'])),skipped

def draft(rows,image,out,backend,limit,names=()):
    generated=[]
    for item in rows:
        if names and item['name']not in names:continue
        if not names and item['template_status']!='draftable'and backend=='template':continue
        if len(generated)>=limit:break
        name=item['name'];folder=ignored_path(out/name);address=number(item['retail']);offset=address-image['load'];code=image['data'][offset:offset+item['return_bounded_candidate_size']]
        row={k:v for k,v in item.items()if k!='analysis'};row['drafts']=[]
        if backend in['template','both']and item['template_status']=='draftable':
            path=folder/'template.c';write_new(path,generate(name,item['analysis']))
            row['drafts'].append(dict(backend='template',source=str(path.relative_to(ROOT).as_posix()),source_sha256=sha(path.read_bytes()),bindings=item['analysis']['bindings'],status='unreviewed'))
        if backend in['m2c','both']:
            try:
                text,bindings=assembly(name,code,address,image['gp']);asm=folder/'original_function.s';write_new(asm,text)
                result=run_m2c(asm)
                write_new(folder/'m2c_result.json',json.dumps(result,indent=2)+'\n')
                if result['returncode']:row['m2c_status']='failed; inspect private diagnostic'
                else:
                    prefix='/* '+WARNING+' */\n#include <stdint.h>\n'+''.join('typedef '+c+' '+n+';\n'for n,c in [('s8','int8_t'),('u8','uint8_t'),('s16','int16_t'),('u16','uint16_t'),('s32','int32_t'),('u32','uint32_t'),('f32','float'),('f64','double')])
                    path=folder/'m2c.c';write_new(path,prefix+result['stdout'])
                    row['drafts'].append(dict(backend='m2c',source=path.relative_to(ROOT).as_posix(),source_sha256=sha(path.read_bytes()),bindings=bindings,status='unreviewed',tool=result['tool']))
                    row['m2c_status']='draft_generated'
            except(Unsupported,RuntimeError,ValueError)as error:row['m2c_status']='unavailable: '+str(error)
        generated.append(row)
    return generated

def probe(manifest):
    """Linux-only compiler worker; existing pinned tools, no bootstrap/cache reuse."""
    if os.name=='nt':raise RuntimeError('Use CLI --probe to delegate existing toolchain to WSL')
    manifest=ignored_path(manifest);bundle=json.loads(manifest.read_text());image,config=image_and_config();pin=load_pin();rows=[]
    if bundle.get('executable_sha256')!=image['sha256']:raise ValueError('Stale draft manifest executable')
    assembler=ROOT/'local/toolchain/maspsx'
    revision=subprocess.check_output(['git','-C',str(assembler),'rev-parse','HEAD'],text=True).strip()
    if revision!='2ef6e9cdd32a08d63955bd1982cb07d2c9e912fc'or subprocess.check_output(['git','-C',str(assembler),'status','--porcelain'],text=True).strip():raise ValueError('Assembler is not pinned/clean')
    flags=['-quiet','-O2','-G8','-mips1','-mcpu=3000','-msoft-float']
    for item in bundle['generated']:
        entry=number(item['retail']);size=item['return_bounded_candidate_size'];offset=entry-image['load'];target=image['data'][offset:offset+size]
        if sha(target)!=item['retail_sha256']:raise ValueError('Stale target draft')
        for draft_item in item['drafts']:
            src=ignored_path(ROOT/draft_item['source'])
            if sha(src.read_bytes())!=draft_item['source_sha256']:raise ValueError('Draft source changed; regenerate manifest in new output directory')
            for compiler in ['gcc-2.7.2-cdk','gcc-2.7.2-psx']:
                cc=ROOT/'local/toolchain'/compiler/'cc1'
                if sha(cc.read_bytes())!=pin['compiler_sha256'][compiler]:raise ValueError('Compiler pin mismatch')
                folder=ignored_path(src.parent/(draft_item['backend']+'_'+compiler))
                pp,asm,obj,elf,ld=fresh_probe_paths(folder)
                row=dict(name=item['name'],address=hex(entry),gp=hex(image['gp']),executable_sha256=image['sha256'],assembler_revision=revision,assembler_version='2.77',assembler_adapter_sha256=sha((ROOT/'tools/maspsx_adapter.py').read_bytes()),backend=draft_item['backend'],compiler=compiler,compiler_sha256=sha(cc.read_bytes()),flags=flags,
                         target_sha256=sha(target),source_sha256=sha(src.read_bytes()),status='failed',progress_credit=0,
                         native_status='not_tested',guest_status='not_tested',identity_status='unreviewed')
                try:
                    commands=[['cpp','-P','-DSF_PS1_MATCHING','-nostdinc','-Itools/ps1_compat',str(src),'-o',str(pp)],
                              [str(cc),*flags,str(pp),'-o',str(asm)]]
                    for command in commands:subprocess.run(command,cwd=ROOT,check=True,capture_output=True,text=True,timeout=60)
                    with asm.open('rb')as inp:subprocess.run([sys.executable,str(ROOT/'tools/maspsx_adapter.py'),'--aspsx-version=2.77','--run-assembler','-G8','--dont-force-G0','-o',str(obj)],stdin=inp,cwd=ROOT,check=True,capture_output=True,timeout=60)
                    bindings=draft_item['bindings']
                    if any(not re.fullmatch(r'[A-Za-z_]\w*',name)or not isinstance(value,int)or not 0x80010000<=value<0x80200000 for name,value in bindings.items()):raise ValueError('Unsafe linker binding')
                    ld.write_text('_gp = '+hex(image['gp'])+';\n'+''.join('PROVIDE('+name+' = '+hex(value)+');\n'for name,value in bindings.items())+'SECTIONS { .text '+hex(entry)+' : SUBALIGN(4) { *(.text) } /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.gnu.attributes) } }\n')
                    subprocess.run(['mipsel-linux-gnu-ld','-T',str(ld),'-e',item['name'],'-o',str(elf),str(obj)],cwd=ROOT,check=True,capture_output=True,text=True,timeout=60)
                    code=checked_code(elf,item['name'],entry);row.update(raw_result(code,target),artifact_status='checked_entry_and_no_generated_data')
                except subprocess.CalledProcessError as error:row['diagnostic']=str(error.stderr)
                except ValueError as error:row.update(status='invalid_artifact',diagnostic=str(error))
                rows.append(row)
    result=dict(schema_version=1,warning=WARNING,rows=rows,progress_credit=0)
    write_new(manifest.parent/'raw_probe.json',json.dumps(result,indent=2)+'\n');return result

def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--queue',type=Path,help='Optional existing discovery JSON; default discovers from comparison CSV');parser.add_argument('--matches',type=Path,default=ROOT/'analysis/comparison/core_code_matches.csv');parser.add_argument('--out',type=Path);parser.add_argument('--backend',choices=['template','m2c','both'],default='template');parser.add_argument('--limit',type=int,default=10);parser.add_argument('--name',action='append',default=[]);parser.add_argument('--exclude',action='append',default=[]);parser.add_argument('--rank-only',action='store_true');parser.add_argument('--probe',action='store_true');parser.add_argument('--worker-probe',type=Path);args=parser.parse_args()
    if args.worker_probe:
        result=probe(args.worker_probe);print(json.dumps(dict(probes=len(result['rows']),raw_equal=sum(row.get('raw_equal',False)for row in result['rows']),progress_credit=0)));return
    if args.out is None:parser.error('--out is required, beneath ignored local/')
    if not 1<=args.limit<=20:parser.error('--limit must be 1..20')
    if args.rank_only and(args.probe or args.name):parser.error('--rank-only cannot be combined with --probe/--name')
    out=ignored_path(args.out);image,config=image_and_config();start=time.monotonic()
    if args.queue:queue=json.loads(args.queue.read_text());input_path=args.queue
    else:
        with args.matches.open(newline='',encoding='utf-8')as file:queue=discover(csv.DictReader(file),image)
        input_path=args.matches
    rows,skipped=scan(queue,config,image,set(args.exclude))
    generated=[]if args.rank_only else draft(rows,image,out,args.backend,args.limit,set(args.name))
    if args.name and set(args.name)-{row['name']for row in generated}:raise ValueError('Requested names excluded, absent or exceed limit')
    bundle=dict(schema_version=1,warning=WARNING,progress_credit=0,executable_sha256=image['sha256'],discovery_input_sha256=sha(input_path.read_bytes()),excluded_names=sorted(set(args.exclude)),ranked=rows,skipped=skipped,generated=generated)
    path=out/'drafts.json';write_new(path,json.dumps(bundle,indent=2)+'\n')
    if args.probe:
        from bootstrap_matching import linux_run
        script=Path(__file__).resolve().relative_to(ROOT).as_posix();linux_run(['python3',script,'--worker-probe',path.relative_to(ROOT).as_posix()])
    print(json.dumps(dict(ranked=len(rows),skipped=len(skipped),template_draftable=sum(row['template_status']=='draftable'for row in rows),generated=len(generated),elapsed_seconds=round(time.monotonic()-start,3),manifest=str(path),progress_credit=0)))
if __name__=='__main__':main()
