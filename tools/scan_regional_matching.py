"""Read-only regional PS1 code-window research; outputs are ignored metadata only.

Raw/normalized occurrences are candidates, never automatic function identity,
C matching proof or progress. Extra-SDK scopes require an explicit reviewed
receipt; the scanner validates its fingerprints without approving its meaning.
"""
from pathlib import Path
import argparse,collections,hashlib,json,struct,sys,time
HERE=Path(__file__).resolve().parent;ROOT=next(p for p in HERE.parents if(p/'tools/compare_builds.py').is_file());sys.path.insert(0,str(ROOT/'tools'))
from compare_builds import exe_info,normalize,signed16
sha=lambda b:hashlib.sha256(b).hexdigest()

def require(condition,message):
 if not condition:raise ValueError(message)

OUTPUT=None
def save(name,value):
 p=OUTPUT/name;tmp=p.with_suffix(p.suffix+'.tmp')
 if p.is_symlink()or tmp.is_symlink():raise ValueError('Refusing symlink output')
 tmp.write_text(json.dumps(value,indent=2)+'\n',encoding='utf-8',newline='\n');tmp.replace(p)
def block(im,address,size):
 off=address-im['load']
 if size<0 or off<0 or off+size>len(im['data']):raise ValueError('Requested block outside loaded image')
 return im['data'][off:off+size]
def word(im,pc):return struct.unpack_from('<I',im['data'],pc-im['load'])[0]
def coarse(data):
 words=list(struct.unpack('<'+'I'*(len(data)//4),data[:len(data)//4*4]));out=[]
 for w in words:
  op=w>>26
  if op in[2,3]:w&=0xfc000000
  elif op in[8,9,13]or 0x20<=op<=0x3a or op==15 and 0x8001<=w&0xffff<=0x8020:w&=0xffff0000
  out.append(w)
 return struct.pack('<'+'I'*len(out),*out)
def finds(haystack,needle):
 hits=[];pos=0
 while True:
  pos=haystack.find(needle,pos)
  if pos<0:return hits
  if pos%4==0:hits.append(pos)
  pos+=1

def startup(im,source):
 entry=im['entry'];limit=min(entry+512,im['load']+len(im['data']));todo=[entry];seen=set();calls=[];traps=[];outside=[]
 while todo:
  pc=todo.pop()
  if pc in seen:continue
  if not entry<=pc<limit:outside.append(hex(pc));continue
  seen.add(pc);w=word(im,pc);op=w>>26;rs=w>>21&31;rt=w>>16&31;fn=w&63
  ctrl=op in[1,2,3,4,5,6,7]or op==0 and fn in[8,9]
  if ctrl:require(pc+4<limit,'Startup delay slot outside scope');seen.add(pc+4)
  if op==3:calls.append(dict(site=hex(pc),target=hex(((pc+4)&0xf0000000)|((w&0x3ffffff)<<2))));todo.append(pc+8)
  elif op==2:todo.append(((pc+4)&0xf0000000)|((w&0x3ffffff)<<2))
  elif op in[1,4,5,6,7]:todo.extend([pc+8,pc+4+(signed16(w&0xffff)<<2)])
  elif op==0 and fn==13:traps.append(pc)
  elif op==0 and fn in[8,9]:outside.append(hex(pc))
  else:todo.append(pc+4)
 gps=[]
 for pc in sorted(seen):
  if pc+4 not in seen:continue
  hi,lo=word(im,pc),word(im,pc+4)
  if hi>>16==0x3c1c and lo>>16==0x279c:gps.append(dict(producer_sites=[hex(pc),hex(pc+4)],value=hex(((hi&0xffff)<<16)+signed16(lo&0xffff)),reachable=True))
 require(len(gps)==1 and int(gps[0]['value'],0)==im['gp'],'Unique reachable startup GP not established')
 main=[c for c in calls if int(c['site'],0)+8 in traps];end=max(seen)+4
 equal=normalize(block(im,entry,end-entry),im['gp'])[0]==normalize(block(source,source['entry'],end-entry),source['gp'])[0]if end-entry==168 else False
 return dict(value=hex(im['gp']),producer_sites=gps[0]['producer_sites'],reachable=True,header_gp=hex(struct.unpack_from('<I',im['raw'],20)[0]),startup_entry=hex(entry),startup_extent=end-entry,startup_sha256=sha(block(im,entry,end-entry)),normalized_equal_known_startup=equal,call_before_terminal_break=main,other_unknown_edges=outside)

def following_signature(payload,start,end):
 vals=struct.unpack('<16I',payload);seen={};pattern=[]
 for v in vals:
  if v not in seen:seen[v]=len(seen)
  pattern.append(seen[v])
 return dict(pointer_words=sum(0x80000000<=v<0x80200000 for v in vals),core_pointer_words=sum(start<=v<end for v in vals),zero_words=vals.count(0),repeat_pattern=pattern)

def core_scope(im,source,config,target_coarse):
 boot=startup(im,source);start=int(boot['call_before_terminal_break'][0]['target'],0)if len(boot['call_before_terminal_break'])==1 else None
 tail=int(config['boundary_evidence']['tail_address'],0);size=config['boundary_evidence']['tail_size'];src=block(source,tail,size);sn=normalize(src,source['gp'])[0];matches=[]
 for off in finds(target_coarse,coarse(src)):
  code=im['data'][off:off+size]
  if normalize(code,im['gp'])[0]!=sn:continue
  a=im['load']+off;end=a+size;data=block(im,end,64);sig=following_signature(data,start or im['load'],end);expected=following_signature(block(source,int(config['text_end_exclusive'],0),64),int(config['text_start'],0),int(config['text_end_exclusive'],0))
  matches.append(dict(address=hex(a),size=size,target_sha256=sha(code),raw_identical=code==src,normalized_equal=True,following_data_sha256=sha(data),following_data_pointer_signature=sig,following_signature_agrees=sig==expected,terminal_JR_RA_delay_then_padding=(word(im,a+96)==0x03e00008 and all(word(im,a+x)==0 for x in[100,104,108]))))
 supported=bool(start and boot['normalized_equal_known_startup']and len(matches)==1 and matches[0]['following_signature_agrees']and matches[0]['terminal_JR_RA_delay_then_padding'])
 scope=dict(status='conservative_main_core_supported'if supported else'pending_boundary_review',start=hex(start)if start else None,end_exclusive=hex(int(matches[0]['address'],0)+size)if supported else None,size=None,sha256=None,evidence=dict(startup=boot,SDK_tail_symbol_from_baseline='_remove_ChgclrPAD',SDK_tail_candidates=matches),limitations=['Main-to-final-SDK core convention only; excludes prefix/data/overlays, not a complete whole-disc code scope.','Normalized SDK identity and following pointer-table structure are supporting boundary evidence, not matching-code credit.'])
 if supported:scope['size']=int(scope['end_exclusive'],0)-start;scope['sha256']=sha(block(im,start,scope['size']))
 return scope,boot

def reference_pairs(src_refs,dst_refs):
 return[dict(instruction_offset=4*i,kind=s[0],source_address=hex(s[1]),target_address=hex(dst_refs[i][1]))for i,s in src_refs.items()if i in dst_refs and s[0]==dst_refs[i][0]]
def candidates(source,im,target_coarse,source_address,size,start,end):
 original=block(source,source_address,size);sn,sr=normalize(original,source['gp']);rows=[]
 for off in finds(target_coarse,coarse(original)):
  a=im['load']+off
  if a<start or a+size>end:continue
  code=im['data'][off:off+size]
  if len(code)!=size:continue
  norm,refs=normalize(code,im['gp'])
  if norm!=sn:continue
  rows.append(dict(address=hex(a),target_sha256=sha(code),raw_identical=code==original,normalized_equal=True,entry_evidence_status='window_candidate_not_proven_entry',reference_pairs=reference_pairs(sr,refs)))
 return rows

def scan_region(slug,source,config,inventory=False):
 summary=REGISTRY[slug];path=ROOT/summary['executable'];im=exe_info(path);expected=summary.get('exe_sha256')or summary.get('executable_sha256');require(im['sha256']==expected,'Regional executable hash mismatch');tc=coarse(im['data']);scope,boot=core_scope(im,source,config,tc);receipt_path=summary.get('scope_receipt')
 if receipt_path:
  rp=ROOT/receipt_path;receipt=json.loads(rp.read_text());a=int(receipt['start'],0);b=int(receipt['end_exclusive'],0)
  require(receipt['executable_sha256']==im['sha256']and a==int(scope['start'],0)and b>a,'Scope receipt identity/start mismatch')
  require(sha(block(im,a,b-a))==receipt['text_sha256']and sha(block(im,b,64))==receipt['following_data_sha256'],'Scope receipt payload hash mismatch')
  scope.update(status='approved_scope_receipt_hash_checked',start=hex(a),end_exclusive=hex(b),size=b-a,sha256=receipt['text_sha256'])
  scope['evidence']['approved_boundary_receipt']=dict(path=receipt_path,sha256=sha(rp.read_bytes()),scope='Explicit reviewed receipt, not automatic scope approval.')
 supported=scope['status']in['conservative_main_core_supported','approved_scope_receipt_hash_checked'];start=int(scope['start'],0)if supported else im['load'];end=int(scope['end_exclusive'],0)if supported else im['load']+len(im['data']);same=im['sha256']==source['sha256'];rows=[]
 for f in config['functions']:
  a=int(f['address'],0);require(sha(block(source,a,f['size']))==f['target_sha256'],'Source function hash mismatch')
  cs=candidates(source,im,tc,a,f['size'],start,end)
  if same:
   selected=next(c for c in cs if int(c['address'],0)==a);selected['entry_evidence_status']='inherited_existing_binding_whole_executable_identical';status='identical_executable_binding';unique=hex(a)
  else:status='unique_normalized_window_candidate'if len(cs)==1 else'ambiguous_windows'if cs else'unmatched';unique=cs[0]['address']if len(cs)==1 else None
  rows.append(dict(name=f['name'],source_address=f['address'],size=f['size'],source_target_sha256=f['target_sha256'],classification=status,unique_window_candidate_address=unique,candidates=cs,source_rodata=f.get('rodata'),matching_credit=0))
 result=dict(slug=slug,version_id=summary.get('version_id'),executable=summary['executable'],exe_sha256=im['sha256'],load_address=hex(im['load']),load_size=len(im['data']),entry=hex(im['entry']),startup_gp=boot,core_scope=scope,functions=rows,summary=dict(classification_counts=dict(collections.Counter(x['classification']for x in rows)),raw_window_count=sum(c['raw_identical']for r in rows for c in r['candidates']),normalized_window_count=sum(len(r['candidates'])for r in rows),matching_credit=0))
 return result

def read_registry(path):
 value=json.loads(path.read_text());rows=value.get('regions')if isinstance(value,dict)else value
 if not isinstance(rows,list)or not rows:raise ValueError('Inputs must be a nonempty region list or {regions: [...]} registry')
 output={}
 import re
 for row in rows:
  if not isinstance(row,dict)or not isinstance(row.get('slug'),str)or not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]*',row['slug']):raise ValueError('Invalid region slug')
  if row['slug']in output:raise ValueError('Duplicate region slug')
  if not isinstance(row.get('executable'),str)or not isinstance(row.get('exe_sha256',row.get('executable_sha256','')),str)or not re.fullmatch(r'[0-9a-fA-F]{64}',row.get('exe_sha256',row.get('executable_sha256',''))):raise ValueError('Each input needs executable path and SHA256')
  output[row['slug']]=row
 return output

def confined_output(root,value):
 local=(root/'local').resolve();out=(root/value).resolve()
 if not local.is_relative_to(root.resolve())or not out.is_relative_to(local)or out==local:raise ValueError('Output must be an ignored subdirectory inside repository local/')
 return out

def main(argv=None):
 global ROOT,OUTPUT,REGISTRY
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--config',type=Path,default=Path('config/ps1_matching.json'));parser.add_argument('--inputs',type=Path,required=True);parser.add_argument('--out',type=Path,required=True);parser.add_argument('--baseline-exe',type=Path,default=Path('analysis/retail-1.0/extracted/SCUS_942.40'));parser.add_argument('--root',type=Path,default=ROOT);args=parser.parse_args(argv)
 ROOT=args.root.resolve();OUTPUT=confined_output(ROOT,args.out);REGISTRY=read_registry(ROOT/args.inputs);config_path=ROOT/args.config;config=json.loads(config_path.read_text());source=exe_info(ROOT/args.baseline_exe)
 if source['sha256']!=config['original_executable_sha256']:raise ValueError('Baseline executable hash mismatch')
 if sha(block(source,int(config['text_start'],0),config['text_size']))!=config['text_sha256']:raise ValueError('Baseline code scope hash mismatch')
 for f in config['functions']:
  if not isinstance(f['size'],int)or f['size']<=0 or f['size']%4:raise ValueError('Function size must be positive instruction-aligned')
  if sha(block(source,int(f['address'],0),f['size']))!=f['target_sha256']:raise ValueError('Baseline function hash mismatch: '+f['name'])
 OUTPUT.mkdir(parents=True,exist_ok=True);regions=[]
 for slug in REGISTRY:
  t=time.perf_counter();r=scan_region(slug,source,config);r['scan_seconds']=round(time.perf_counter()-t,3);regions.append(r);save(slug+'_candidates.json',r);print(slug,r['core_scope']['status'],r['summary'],flush=True)
 save('regional_candidates.json',dict(schema_version=1,scope='Read-only source/region code-window research. Normalized matches, raw occurrences and approved scope receipts never award matching credit. No original byte arrays or function names/source ownership inferred.',baseline=dict(config_sha256=sha(config_path.read_bytes()),exe_sha256=source['sha256'],function_count=len(config['functions'])),regions=regions))
 return 0
if __name__=='__main__':raise SystemExit(main())
