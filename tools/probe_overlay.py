"""Raw-overlay first-trial adapter; no EXE fabrication or scope widening.

The caller supplies a reviewed, hash-pinned source/API/namespace manifest.
Original files and every emitted artifact stay local. No progress promotion.
"""
import argparse
import copy
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
from embedded_assets import main_code_ranges, main_data_view
from compare_builds import exe_info
from matching import linker_script
from probe_matching import choose_body,parse_trials,probe,file_sha,format_report

def integer(value):
    if type(value)is int:return value
    if isinstance(value,str):return int(value,0)
    raise ValueError('Expected integer address/size')

def digest(data):return hashlib.sha256(data).hexdigest()

def require_hash(data,expected,label):
    if not isinstance(expected,str)or not re.fullmatch('[0-9a-f]{64}',expected)or digest(data)!=expected:
        raise ValueError(label+' fingerprint mismatch')

def inside(address,size,ranges):
    return any(a<=address<address+size<=b for a,b in ranges)

def prepare(manifest_path,root=ROOT):
    root=Path(root).resolve();manifest_path=Path(manifest_path).resolve()
    if not manifest_path.is_relative_to(root/'local'):raise ValueError('Private manifest must stay in local/')
    raw=manifest_path.read_bytes();m=json.loads(raw)
    if m.get('schema_version')!=1 or m.get('build')!='retail-1.0':
        raise ValueError('First adapter supports explicitly reviewed US1.0 only')
    for flag in ['entry_verified','whole_extent_verified','incoming_reviewed','source_owner_reviewed','API_reviewed','original_and_emitted_namespace_clear']:
        if m.get('clearance',{}).get(flag)is not True:raise ValueError('Missing first-trial clearance: '+flag)
    config_path=root/'config/ps1_matching.json';config_bytes=config_path.read_bytes();core=json.loads(config_bytes)
    main=exe_info(root/'analysis/retail-1.0/extracted/SCUS_942.40')
    if main['sha256']!=core['original_executable_sha256']or main['gp']!=integer(core['global_pointer']):
        raise ValueError('Canonical main image/startup GP mismatch')
    start,end=integer(core['text_start']),integer(core['text_end_exclusive'])
    require_hash(main['data'][start-main['load']:end-main['load']],core['text_sha256'],'Main core')
    units={'MAIN':dict(load=main['load'],data=main['data'],sha256=main['sha256'],code=main_code_ranges(core),path=root/'analysis/retail-1.0/extracted/SCUS_942.40')}
    for row in core.get('text_data', []):
        offset = integer(row['address']) - main['load']
        require_hash(main['data'][offset:offset + integer(row['size'])], row['sha256'], 'Inline MAIN data')
    claims=[]
    for record in m['overlay_units']:
        unit=record['id']
        if unit in units or not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',unit):raise ValueError('Invalid/duplicate overlay unit')
        path=(root/record['path']).resolve()
        if not path.is_relative_to((root/'analysis').resolve())or path.suffix.upper()!='.OVL':raise ValueError('Original must be a local analysis overlay')
        data=path.read_bytes();require_hash(data,record['sha256'],unit)
        if data.startswith(b'PS-X EXE'):raise ValueError('Raw overlay must not be disguised as an executable')
        load=integer(record['load_address']);limit=load+len(data)
        if load%4 or not 0x80010000<=load<limit<=0x80200000:raise ValueError('Invalid overlay load range')
        if load<end and start<limit:raise ValueError('Overlay image overlaps permanent MAIN code')
        for a,b in claims:
            if load<b and a<limit:raise ValueError('Simultaneous overlay images overlap')
        claims.append((load,limit));ranges=[]
        for region in record['qualified_code_intervals']:
            a=integer(region['address']);n=integer(region['size'])
            if a%4 or n<=0 or n%4 or not load<=a<a+n<=limit:raise ValueError('Code interval outside overlay')
            if any(a<b and x<a+n for x,b in ranges):raise ValueError('Overlapping code intervals')
            require_hash(data[a-load:a-load+n],region['sha256'],'Code interval')
            ranges.append((a,a+n))
        units[unit]=dict(load=load,data=data,sha256=record['sha256'],code=ranges,path=path)
    target=m['target'];unit=units[target['unit']];address=integer(target['address']);size=integer(target['size']);name=target['name']
    if not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name)or address%4 or size%4 or not inside(address,size,unit['code']):raise ValueError('Target outside qualified overlay code')
    if target['unit']=='MAIN':raise ValueError('Use the existing main-executable probe for MAIN')
    data=unit['data'][address-unit['load']:address-unit['load']+size];require_hash(data,target['sha256'],'Target whole body')
    if 'rodata' in m:
        from overlay_matching import check_jump_table
        from overlay_scopes import load_scopes
        from overlay_data import load_overlay_data
        scopes = load_scopes(core, root)
        scope = next((s for s in scopes if s['id'] == target['unit']), None)
        if (not scope or scope['file_sha256'] != unit['sha256']
                or integer(scope['load_address']) != unit['load']):
            raise ValueError('Jump table needs a registered overlay image')
        inventory = load_overlay_data(core, scopes, root)
        check_jump_table(m['rodata'], target['unit'], unit['load'], address, size, inventory, unit['data'])
    names={name:address};bindings={k:[] for k in units};bindings[target['unit']].append(dict(name=name,address=hex(address),size=size))
    if 'rodata' in m:
        bindings[target['unit']][0]['rodata'] = m['rodata']
    for dependency in m.get('external_functions',[]):
        u=units[dependency['unit']];a=integer(dependency['address']);n=integer(dependency['size']);label=dependency['name']
        if dependency.get('entry_verified')is not True:raise ValueError('Dependency entry needs independent review')
        if dependency.get('extent_kind')not in {'whole_function','entry_reference_context'}:raise ValueError('Dependency reference extent kind must be explicit')
        if not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',label)or a%4 or n%4 or not inside(a,n,u['code']):raise ValueError('Dependency outside its qualified code namespace')
        if label in names:raise ValueError('Duplicate/conflicting code symbol')
        names[label]=a;require_hash(u['data'][a-u['load']:a-u['load']+n],dependency['sha256'],'Dependency reference context')
        bindings[dependency['unit']].append(dict(name=label,address=hex(a),size=n))
    all_code=[pair for u in units.values()for pair in u['code']]
    globals_=copy.deepcopy(m.get('global_symbols',[]))
    for symbol in globals_:
        a=integer(symbol['address']);n=integer(symbol['size']);label=symbol['name']
        if label in names:raise ValueError('Code/data symbol collision')
        names[label]=a
        if any(a < b and x < a + n for x, b in all_code) or not main_data_view(core, label, a, n):
            raise ValueError('Data view intersects qualified code or untracked MAIN storage')
    # Reuse the existing guard in EACH disjoint domain. Do not widen a domain
    # across intervening data or another bank. Merge only validated PROVIDEs.
    assignments=[];sections=None
    for unit_id,records in bindings.items():
        for a,b in units[unit_id]['code']:
            local=[r for r in records if a<=integer(r['address'])<b]
            if not local:continue
            own=any(r['name']==name for r in local)
            cfg=dict(text_start=hex(a),text_end_exclusive=hex(b),functions=local,external_functions=[],global_symbols=globals_ if own else [],global_pointer=hex(main['gp']) if own else None)
            script=linker_script(cfg,address);head,tail=script.split('\nSECTIONS ',1)
            assignments.append(head)
            if own:sections='SECTIONS '+tail
    if sections is None:raise ValueError('Missing target linker domain')
    script='\n'.join(assignments)+'\n'+sections
    candidate=(root/m['source']).resolve();header=(root/m['header']).resolve()
    if not candidate.is_relative_to(root/'local')or not header.is_relative_to(root):raise ValueError('Unsafe authored input path')
    if file_sha(candidate)!=m['clearance']['source_sha256']or file_sha(header)!=m['clearance']['header_sha256']:raise ValueError('First source/context changed after review')
    source_path,body=choose_body(root,name,candidate)
    if any(c in header.as_posix()for c in ['"','\n','\r']):raise ValueError('Unsafe context include')
    scope_start,scope_end=next((a,b)for a,b in unit['code']if a<=address<address+size<=b)
    request=dict(root=root,name=name,build=m['build']+':'+target['unit'],config_path=manifest_path,config_sha256=digest(raw),manifest_sha256=digest(config_bytes),config=core,linker_config=dict(text_start=hex(scope_start),text_end_exclusive=hex(scope_end)),script=script,image=dict(sha256=unit['sha256'],load=unit['load'],gp=main['gp']),executable=unit['path'],target=data,target_address=address,rodata=m.get('rodata'),source_path=source_path,source_body=body,header_path=header,header_bytes=header.read_bytes(),baseline=core['compiler_flags'],assembler_version=core['assembler_version'],trials=parse_trials(None,['gcc-2.7.2-cdk'],None,[],[],[]),omitted=[],out=m['out'],defines=['SF_PS1_MATCHING'])
    provenance=dict(kind='authenticated_raw_overlay',unit=target['unit'],whole_overlay_sha256=unit['sha256'],original_file_offset=address-unit['load'],real_load_address=hex(unit['load']),main_executable_sha256=main['sha256'],main_startup_GP=hex(main['gp']),manifest_sha256=digest(raw),code_namespaces=[dict(id=k,ranges=[dict(start=hex(a),end_exclusive=hex(b))for a,b in u['code']],original_sha256=u['sha256'])for k,u in units.items()],limitations=['Clearance metadata is a main/worker review certificate, not automatic semantic proof.','No original header fabricated; raw overlay bytes are authenticated directly.','One ordinary pinned CDK/G8/G0 trial; no flag/type/source variations or matching credit.'])
    return request,provenance

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('manifest',type=Path);p.add_argument('--check-only',action='store_true');a=p.parse_args()
    if not sys.platform.startswith('linux'):p.error('Use the existing WSL/Linux pinned toolchain')
    try:
        request,provenance=prepare(a.manifest)
        if a.check_only:print(json.dumps(provenance,indent=2));return 0
        result=probe(request)
        # Saved separate metadata, preserving the generic probe's immutable report.
        destination=ROOT/'local/probes'/request['out']/'overlay-provenance.json';destination.write_text(json.dumps(provenance,indent=2)+'\n')
        print(format_report(result))
        return 0 if result['summary']['exact']==1 else 1
    except (ValueError,KeyError,OSError)as error:p.error(str(error))

if __name__=='__main__':raise SystemExit(main())
