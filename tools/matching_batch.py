"""Plan reviewed matching batches from explicit, validated worker handoffs.

Read-only: this checks authored artifacts and recorded claims, not original code.
It never executes a handoff command, merges sources or awards matching credit.
"""
import argparse
import ast
import json
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[1]
if not (ROOT/'tools/check_matching_handoff.py').is_file():
    ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from check_matching_handoff import read_json, schema_path, validate_handoff
from matching_config import read_config


def check_fixture_names(path):
    """Catch static top-level fixture shadowing in one Python namespace."""
    names={}
    for function in ast.parse(Path(path).read_text(),filename=str(path)).body:
        if not isinstance(function,(ast.FunctionDef,ast.AsyncFunctionDef)):continue
        for decorator in function.decorator_list:
            target=decorator.func if isinstance(decorator,ast.Call) else decorator
            if not isinstance(target,ast.Attribute) or not isinstance(target.value,ast.Name) or (target.value.id,target.attr)!=('pytest','fixture'):continue
            name=function.name
            if isinstance(decorator,ast.Call):
                for keyword in decorator.keywords:
                    if keyword.arg=='name':
                        if not isinstance(keyword.value,ast.Constant) or not isinstance(keyword.value.value,str):
                            raise ValueError('Cannot statically check dynamic fixture name in '+str(path))
                        name=keyword.value.value
            if name in names:
                raise ValueError(f'Duplicate fixture {name!r} in {path}: lines {names[name]} and {function.lineno}')
            names[name]=function.lineno
    return len(names)


def reconcile_bindings(symbols):
    """Contradictions block; compatible overlapping views still require review."""
    def note(a,b,field,message):
        for row in [a['row'],b['row']]:
            if row is not None and message not in row[field]:row[field].append(message)
    for i,a in enumerate(symbols):
        for b in symbols[i+1:]:
            if a['row'] is None and b['row'] is None:continue
            address_a,address_b=a['address'],b['address']
            if a['name']==b['name']:
                if address_a!=address_b or (a['kind']=='data')!=(b['kind']=='data'):
                    note(a,b,'blockers','Conflicting symbol binding: '+a['name'])
                elif a['kind']==b['kind']=='data' and a['size']!=b['size']:
                    note(a,b,'binding_reviews','Reconcile differing view extents: '+a['name'])
                continue
            if max(address_a,address_b)>=min(address_a+a['size'],address_b+b['size']):continue
            if a['kind']==b['kind']=='data':
                note(a,b,'binding_reviews','Reconcile overlapping data views/ownership: '+a['name']+' / '+b['name'])
            elif (a['kind']=='data')!=(b['kind']=='data'):
                note(a,b,'blockers','Data/callable binding intersection: '+a['name']+' / '+b['name'])
            elif 'function' in {a['kind'],b['kind']} and not a['kind']==b['kind']=='function':
                note(a,b,'blockers','Binding intersects another function identity: '+a['name']+' / '+b['name'])
            elif address_a==address_b and a['kind']==b['kind']=='dependency':
                note(a,b,'binding_reviews','Reconcile dependency aliases: '+a['name']+' / '+b['name'])


def make_plan(packages, config, variant='retail-1.0', unit=None, max_functions=20):
    if variant!='retail-1.0':
        raise ValueError('This planner supports retail-1.0 report integration only; prototype planning needs a separate scope/configuration')
    version=config['version'];aliases={version,version.replace('.','_')}
    if unit is not None and unit not in aliases:raise ValueError('Unit must identify the configured report version')
    unit=version
    if type(max_functions) is not int or max_functions<1:
        raise ValueError('max_functions must be a positive integer')
    known=config['functions']
    start,end=int(config['text_start'],16),int(config['text_end_exclusive'],16)
    claims=[];result=[];ids=set();symbols=[]
    def symbol(name,address,size,kind,row):
        symbols.append(dict(name=name,address=int(address,16),size=size or 1,kind=kind,row=row))
    for key,kind in [('functions','function'),('external_functions','dependency'),('global_symbols','data')]:
        for value in config.get(key,[]):symbol(value['name'],value['address'],value.get('size',1),kind,None)
    for path,manifest in packages:
        identifier=manifest['package']['id']
        if identifier in ids:raise ValueError('Duplicate package id: '+identifier)
        ids.add(identifier)
        row=dict(package=identifier,manifest=str(path),functions=[],new_bytes=0,blockers=[],contracts=[],binding_reviews=[])
        result.append(row)
        if manifest['package']['unit'] not in aliases:
            row['blockers'].append('Package unit differs from requested unit')
        for function in manifest['functions']:
            name=function['name'];reasons=[]
            variants=[v for v in function['ps1'] if v['variant']==variant and v.get('unit',manifest['package']['unit']) in aliases]
            selected=variants[0] if len(variants)==1 else None
            if selected is None or selected['status']!='exact':
                row['blockers'].append(name+': requested variant is not exact')
                continue
            address,size=int(selected['address'],16),selected['size']
            symbol(name,selected['address'],size,'function',row)
            if address<start or address+size>end:
                reasons.append('outside configured main core')
            existing=[f for f in known if max(address,int(f['address'],16))<min(address+size,int(f['address'],16)+f['size']) or f['name']==name]
            same=[f for f in existing if (f['name'],int(f['address'],16),f['size'],f['target_sha256'])==(name,address,size,selected['target_sha256'])]
            if existing and not (len(existing)==1 and len(same)==1):
                reasons.append('conflicts with configured function name/span/fingerprint')
            integrated=bool(same)
            if not integrated:
                for area in ['native','guest','dispatch']:
                    if function[area]['status']!='passed':reasons.append(area+' comparison is not passed')
                claims.append((address,address+size,identifier,name,row))
                row['new_bytes']+=size
            status='already_configured' if integrated else 'review_candidate'
            row['functions'].append(dict(name=name,address=selected['address'],size=size,status=status))
            row['blockers'].extend(name+': '+reason for reason in reasons)
            row['contracts'].extend(function['unverified_dependencies'])
        row['contracts']=sorted(set(row['contracts']))
        for key,kind in [('data','data'),('unverified_dependencies','dependency')]:
            for value in manifest.get(key,[]):
                for binding in value['bindings']:
                    if binding['variant']==variant and binding.get('unit',manifest['package']['unit']) in aliases and binding['status']=='bound':
                        symbol(value['name'],binding['address'],value.get('size',1),kind,row)
    reconcile_bindings(symbols)
    for i,(start_a,end_a,id_a,name_a,row_a) in enumerate(claims):
        for start_b,end_b,id_b,name_b,row_b in claims[i+1:]:
            if id_a!=id_b and (name_a==name_b or max(start_a,start_b)<min(end_a,end_b)):
                row_a['blockers'].append('Conflicting queued claim: '+id_b+'/'+name_b)
                row_b['blockers'].append('Conflicting queued claim: '+id_a+'/'+name_a)
    ready=[]
    for row in result:
        count=sum(f['status']=='review_candidate' for f in row['functions'])
        row['new_functions']=count
        if count>max_functions:row['blockers'].append('Whole package exceeds configured batch function limit')
        row['state']='blocked' if row['blockers'] else 'configured' if count==0 else 'ready_for_review'
        if row['state']=='ready_for_review':ready.append(row)
    ready.sort(key=lambda r:(-r['new_bytes'],r['package']))
    batches=[]
    for row in ready:
        target=next((b for b in batches if b['new_functions']+row['new_functions']<=max_functions),None)
        if target is None:
            target=dict(packages=[],functions=[],new_functions=0,new_bytes=0);batches.append(target)
        target['packages'].append(row['package']);target['new_functions']+=row['new_functions'];target['new_bytes']+=row['new_bytes']
        target['functions'].extend(f['name'] for f in row['functions'] if f['status']=='review_candidate')
    for batch in batches:
        batch['focused_after_merge']=['python','tools/check_matching_change.py']
        for name in batch['functions']:batch['focused_after_merge']+=['--function',name]
        batch['focused_after_merge'].append('--run')
        batch['publication_gates_once_per_batch']=[
            ['python','tools/matching.py','--no-cache'],
            ['python','-m','pytest','-q'],
            ['python','tools/matching.py','--verify'],
            ['python','tools/check_repo.py','--staged']]
    return dict(schema_version=1,variant=variant,unit=unit,packages=result,batches=batches,
                scope='Recorded readiness only. Review and focused integration tests precede one full host/report/ROM-free gate per batch. Run the host suite on Windows and Linux; inspect focused selection for indirect calls and fixtures. No sources merged or progress awarded.')


def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifests',type=Path,nargs='+')
    parser.add_argument('--config',type=Path,default=ROOT/'config/ps1_matching.json')
    parser.add_argument('--variant',choices=['retail-1.0'],default='retail-1.0')
    parser.add_argument('--unit',help='Defaults to config.version; legacy dot-to-underscore spelling accepted')
    parser.add_argument('--max-functions',type=int,default=20)
    parser.add_argument('--fixtures',type=Path,action='append',help='Statically check another fixture namespace; defaults to shared conftest.py')
    args=parser.parse_args(argv)
    packages=[]
    try:
        schema=read_json(schema_path())
        fixture_checks={str(path):check_fixture_names(path) for path in (args.fixtures or [ROOT/'tests/conftest.py'])}
        for path in args.manifests:
            value=read_json(path)
            validate_handoff(value,path.parent,schema)
            packages.append((path,value))
        result=make_plan(packages,read_config(args.config),args.variant,args.unit,args.max_functions)
        result['static_fixture_checks']=fixture_checks
    except (ValueError,OSError,KeyError,TypeError,SyntaxError) as error:
        parser.error(str(error))
    print(json.dumps(result,indent=2))
    return 0


if __name__=='__main__':raise SystemExit(main())
