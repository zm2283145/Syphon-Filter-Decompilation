"""Read-only, dependency-free validation of authored matching handoffs.

The JSON schema covers shapes; semantic checks cover paths, immutable artifacts,
claims, references and address conflicts. Commands and evidence are never run.
"""
from __future__ import annotations
import argparse
import codecs
import hashlib
import json
from pathlib import Path,PurePosixPath
import re
import sys

FORBIDDEN_SUFFIXES={'.iso','.bin','.cue','.img','.rom','.exe','.dll','.so','.o','.obj','.elf','.a','.lib','.map','.sym','.zip','.7z','.gz','.xz','.zst','.tar','.png','.jpg','.jpeg','.wav','.mp3','.mp4','.pdf'}
FORBIDDEN_COMPONENTS={'analysis','extracted','originals','original_inputs','original-inputs','isos','roms','game_assets','game-assets'}
ALLOWED_SUFFIXES={'.c','.h','.inc','.py','.json','.csv','.txt','.log','.md','.toml','.ini','.xml','.yaml','.yml','.patch','.diff'}
ROLE_SUFFIXES={'c':{'.c'},'header':{'.h','.inc'},'guest':{'.c','.inc'},'dispatch':{'.c','.inc'}}
PINNED_COMPILERS={'gcc-2.7.2-cdk','gcc-2.7.2-psx'}
SCHEMA_KEYWORDS={'$schema','$id','$defs','$ref','title','description','type','properties','required','additionalProperties','enum','const','minLength','pattern','minItems','uniqueItems','items','minimum','allOf','if','then'}


class HandoffError(ValueError):pass


def schema_supported(schema):
    """Fail closed if a future schema adds constraints this checker cannot apply."""
    if not isinstance(schema,dict):raise HandoffError('unsupported non-object schema node')
    unknown=set(schema)-SCHEMA_KEYWORDS
    if unknown:raise HandoffError(f'unsupported schema constraints: {sorted(unknown)!r}')
    if '$ref'in schema and not schema['$ref'].startswith('#/$defs/'):raise HandoffError('external schema references are unsupported')
    for group in ['properties','$defs']:
        for child in schema.get(group,{}).values():schema_supported(child)
    for key in ['items','if','then']:
        if key in schema:schema_supported(schema[key])
    for child in schema.get('allOf',[]):schema_supported(child)


def read_json(path):
    def pairs(items):
        result={}
        for key,value in items:
            if key in result:raise HandoffError(f'duplicate JSON key: {key!r}')
            result[key]=value
        return result
    try:
        with Path(path).open('rb')as stream:payload=stream.read(8*1024*1024+1)
        if len(payload)>8*1024*1024:raise HandoffError(f'JSON metadata exceeds8MiB: {path}')
        return json.loads(payload.decode('utf-8-sig'),object_pairs_hook=pairs)
    except (OSError,UnicodeError,json.JSONDecodeError,RecursionError)as error:raise HandoffError(f'cannot read JSON {path}: {error}')from error


def check_shape(value,schema,defs,where='$'):
    if '$ref'in schema:
        reference=schema['$ref']
        if not reference.startswith('#/$defs/'):raise HandoffError(f'{where}: external schema references are unsupported')
        return check_shape(value,defs[reference.rsplit('/',1)[1]],defs,where)
    if 'const'in schema and (type(value)is not type(schema['const'])or value!=schema['const']):raise HandoffError(f'{where}: expected {schema["const"]!r}')
    if 'enum'in schema and not any(type(value)is type(item)and value==item for item in schema['enum']):raise HandoffError(f'{where}: value must be one of {schema["enum"]!r}')
    kind=schema.get('type')
    correct={'object':isinstance(value,dict),'array':isinstance(value,list),'string':isinstance(value,str),'integer':isinstance(value,int)and not isinstance(value,bool)}
    if kind and not correct.get(kind,False):raise HandoffError(f'{where}: expected {kind}')
    if isinstance(value,dict):
        for key in schema.get('required',[]):
            if key not in value:raise HandoffError(f'{where}: missing required field {key!r}')
        properties=schema.get('properties',{})
        if schema.get('additionalProperties')is False:
            extra=set(value)-set(properties)
            if extra:raise HandoffError(f'{where}: unknown fields {sorted(extra)!r}')
        for key,item in value.items():
            if key in properties:check_shape(item,properties[key],defs,where+'.'+key)
    if isinstance(value,list):
        if len(value)<schema.get('minItems',0):raise HandoffError(f'{where}: too few items')
        if schema.get('uniqueItems')and len({json.dumps(item,sort_keys=True)for item in value})!=len(value):raise HandoffError(f'{where}: duplicate items')
        if 'items'in schema:
            for index,item in enumerate(value):check_shape(item,schema['items'],defs,f'{where}[{index}]')
    if isinstance(value,str):
        if len(value)<schema.get('minLength',0):raise HandoffError(f'{where}: empty text is not allowed')
        if 'pattern'in schema and re.search(schema['pattern'],value)is None:raise HandoffError(f'{where}: invalid format')
    if isinstance(value,int)and 'minimum'in schema and value<schema['minimum']:raise HandoffError(f'{where}: below minimum')
    for constraint in schema.get('allOf',[]):
        try:check_shape(value,constraint['if'],defs,where)
        except HandoffError:continue
        check_shape(value,constraint['then'],defs,where)


def safe_artifact(root,text):
    if '\\'in text or ':'in text or any(ord(c)<32 for c in text):raise HandoffError(f'artifact path is not portable: {text!r}')
    parts=PurePosixPath(text)
    if parts.is_absolute()or '..'in parts.parts or not parts.parts:raise HandoffError(f'artifact path escapes package: {text!r}')
    if any(part.casefold()in FORBIDDEN_COMPONENTS for part in parts.parts):raise HandoffError(f'original-input artifact path is forbidden: {text!r}')
    suffix=parts.suffix.casefold()
    if suffix in FORBIDDEN_SUFFIXES or suffix not in ALLOWED_SUFFIXES:raise HandoffError(f'binary/original-input artifact suffix is forbidden: {text!r}')
    try:resolved=(root/Path(*parts.parts)).resolve(strict=True)
    except OSError as error:raise HandoffError(f'missing artifact {text!r}: {error}')from error
    if not resolved.is_relative_to(root):raise HandoffError(f'artifact resolves outside package: {text!r}')
    if not resolved.is_file():raise HandoffError(f'artifact is not a regular file: {text!r}')
    return resolved


def text_sha256(path):
    digest=hashlib.sha256();decoder=codecs.getincrementaldecoder('utf-8-sig')();first=True
    try:
        with path.open('rb')as stream:
            while True:
                payload=stream.read(65536)
                if not payload:break
                if first:
                    if payload.startswith((b'PS-X EXE',b'\x7fELF',b'MZ',b'PK\x03\x04'))or payload[0x8001:0x8006]==b'CD001':raise HandoffError(f'binary/original-input artifact content: {path.name!r}')
                    first=False
                if b'\0'in payload:raise HandoffError(f'binary artifact contains NUL bytes: {path.name!r}')
                text=decoder.decode(payload)
                if any(ord(c)<32 and c not in '\t\n\r'for c in text):raise HandoffError(f'binary control bytes in artifact: {path.name!r}')
                digest.update(payload)
            decoder.decode(b'',final=True)
    except OSError as error:raise HandoffError(f'cannot read artifact {path.name!r}: {error}')from error
    except UnicodeError as error:raise HandoffError(f'artifact is not UTF-8 text: {path.name!r}')from error
    return digest.hexdigest()


def indexed(items,key,label):
    result={}
    for item in items:
        name=item[key]
        if name in result:raise HandoffError(f'duplicate {label}: {name!r}')
        result[name]=item
    return result


def binding_map(items,default_unit,label):
    result={}
    for item in items:
        key=(item.get('unit',default_unit),item['variant'])
        if key in result:raise HandoffError(f'duplicate {label} binding: {key}')
        if item.get('address'):
            address=int(item['address'],16)
            if address==0:raise HandoffError(f'{label}: null address cannot be a reported binding')
        result[key]=item
    return result


def validate_handoff(manifest,package_root,schema):
    schema_supported(schema)
    check_shape(manifest,schema,schema['$defs'])
    root=Path(package_root).resolve(strict=True)
    if not root.is_dir():raise HandoffError('package root must be a directory')
    unit=manifest['package']['unit']
    artifacts=indexed(manifest['artifacts'],'path','artifact path');resolved_paths=set()
    for name,artifact in artifacts.items():
        path=safe_artifact(root,name)
        if path in resolved_paths:raise HandoffError(f'artifacts alias the same file: {name!r}')
        resolved_paths.add(path)
        if artifact['role']in ROLE_SUFFIXES and path.suffix.casefold()not in ROLE_SUFFIXES[artifact['role']]:raise HandoffError(f'artifact role/suffix mismatch: {name!r}')
        if text_sha256(path)!=artifact['sha256'].lower():raise HandoffError(f'artifact SHA256 mismatch: {name!r}')
    def artifact_ref(name,label):
        if name not in artifacts:raise HandoffError(f'{label}: undeclared artifact {name!r}')
        return artifacts[name]
    tests=indexed(manifest['tests'],'id','test id')
    for name,test in tests.items():
        if 'evidence'in test and artifact_ref(test['evidence'],f'test {name}')['role']!='evidence':raise HandoffError(f'test {name}: evidence must reference an evidence artifact')
        if test['status']=='passed'and (test['failures']!=0 or test['cases']==0):raise HandoffError(f'test {name}: passed status requires positive cases and zero failures')
        if test['status']=='failed'and test['failures']==0:raise HandoffError(f'test {name}: failed status requires failures')
    functions=indexed(manifest['functions'],'name','function name')
    dependencies=indexed(manifest['unverified_dependencies'],'id','dependency id')
    data=indexed(manifest['data'],'id','data id')
    executables=indexed(manifest.get('executables',[]),'variant','executable variant')
    gp=binding_map(manifest['gp'],unit,'GP')
    for key,binding in gp.items():
        if binding.get('address')and int(binding['address'],16)%4:raise HandoffError(f'GP binding must be word aligned: {key}')
    symbol_bindings={};spans={};variants={}
    def symbol(name,key,address,kind):
        if address%4 and kind in {'function','dependency'}:raise HandoffError(f'{kind} {name}: address must be word aligned')
        previous=symbol_bindings.get((key,name))
        if previous is not None and previous!=address:raise HandoffError(f'conflicting addresses for {name!r} in {key}')
        for (other_key,other_name),other_address in symbol_bindings.items():
            if other_key==key and other_name!=name and other_address==address:raise HandoffError(f'conflicting address aliases {name!r}/{other_name!r} in {key}; report aliases on one identity')
        symbol_bindings[key,name]=address
    for name,function in functions.items():
        table=binding_map(function['ps1'],unit,f'function {name}');variants[name]=table
        if function['identity']['original_name_status']!='unknown'and (not function['identity']['evidence']or not function['identity'].get('original_name')):raise HandoffError(f'{name}: original-name claim requires its name and evidence')
        for area,field in [('native','c'),('guest','c'),('dispatch','file')]:
            claim=function[area]
            for ref in ['c','header','file']:
                if ref in claim:
                    artifact=artifact_ref(claim[ref],f'{name}.{area}')
                    allowed={'header':{'header'},'c':{'c'}if area=='native'else{'guest','c'},'file':{'dispatch','c'}}[ref]
                    if artifact['role']not in allowed:raise HandoffError(f'{name}.{area}.{ref}: artifact role does not match claimed source kind')
            if claim['status']=='passed'and field not in claim:raise HandoffError(f'{name}.{area}: passed claim requires {field} artifact')
        for key,variant in table.items():
            if 'compiler'in variant and variant['compiler']['id']not in PINNED_COMPILERS:raise HandoffError(f'{name}: unknown pinned compiler')
            if 'compiled_size'in variant and variant['compiled_size']%4:raise HandoffError(f'{name}: compiled size must be a multiple of four')
            if 'proof_file'in variant and artifact_ref(variant['proof_file'],f'{name}.ps1')['role']!='evidence':raise HandoffError(f'{name}: PS1 proof must reference an evidence artifact')
            if variant.get('address'):
                start=int(variant['address'],16);symbol(name,key,start,'function')
                if 'size'in variant:
                    size=variant['size'];end=start+size
                    if size%4 or end>0x100000000:raise HandoffError(f'{name}: invalid/wrapping function size')
                    for a,b,other in spans.get(key,[]):
                        if start<b and a<end:raise HandoffError(f'overlapping function addresses: {name!r}/{other!r} in {key}')
                    spans.setdefault(key,[]).append((start,end,name))
            if variant['status']=='exact':
                if 'c'not in function['native']:raise HandoffError(f'{name}: exact PS1 claim requires an authored C artifact')
                if variant['compiled_sha256'].lower()!=variant['target_sha256'].lower():raise HandoffError(f'{name}: exact claim has unequal compiled/target hashes')
                if variant.get('compiled_size',variant['size'])!=variant['size']:raise HandoffError(f'{name}: exact claim has unequal sizes')
                if variant['proof']=='identical_executable':
                    base=table.get((key[0],variant['same_as_variant']))
                    if base is None or base['status']!='exact':raise HandoffError(f'{name}: identical-executable proof needs an exact base variant')
                    for field in ['address','size','target_sha256','compiled_sha256','compiler']:
                        if base[field]!=variant[field]:raise HandoffError(f'{name}: identical-executable proof disagrees on {field}')
                    x,y=executables.get(key[1]),executables.get(variant['same_as_variant'])
                    if not x or not y or x['sha256'].lower()!=y['sha256'].lower():raise HandoffError(f'{name}: identical-executable proof requires equal whole-EXE metadata hashes')
            if variant['status']=='not_exact'and variant['compiled_size']==variant['size']and variant['compiled_sha256'].lower()==variant['target_sha256'].lower():raise HandoffError(f'{name}: not_exact contradicts equal hashes and sizes')
    dependency_bindings={};data_bindings={}
    for identifier,dependency in dependencies.items():
        if 'hook'in dependency:
            hook=artifact_ref(dependency['hook'],f'dependency {identifier}')
            if hook['role']not in {'support','test','c','guest','header'}:raise HandoffError(f'dependency {identifier}: hook must reference authored support/test source')
        table=binding_map(dependency['bindings'],unit,f'dependency {identifier}');dependency_bindings[identifier]=table
        for key,binding in table.items():
            if binding['status']=='bound':
                address=int(binding['address'],16);symbol(dependency['name'],key,address,'dependency')
                for start,end,owner in spans.get(key,[]):
                    if start<=address<end and not(address==start and dependency['name']==owner):raise HandoffError(f'dependency {identifier}: conflicting interior/name binding inside package function {owner!r}')
    for identifier,item in data.items():
        if 'proven_bytes'in item and 'size'in item and item['proven_bytes']>item['size']:raise HandoffError(f'data {identifier}: proven extent exceeds view')
        table=binding_map(item['bindings'],unit,f'data {identifier}');data_bindings[identifier]=table
        for key,binding in table.items():
            if binding['status']=='bound':
                address=int(binding['address'],16)
                if address+item.get('size',0)>0x100000000:raise HandoffError(f'data {identifier}: wrapping view extent')
                symbol(item['name'],key,address,'data')
    for name,function in functions.items():
        for identifier in function['unverified_dependencies']:
            if identifier not in dependencies:raise HandoffError(f'{name}: unknown dependency {identifier!r}')
        for identifier in function.get('data',[]):
            if identifier not in data:raise HandoffError(f'{name}: unknown data binding {identifier!r}')
        for called in function.get('verified_calls',[]):
            if called not in functions:raise HandoffError(f'{name}: unknown verified callee {called!r}')
    def hardware_dependencies(name,seen=None):
        seen=set()if seen is None else seen
        if name in seen:return set()
        seen.add(name);function=functions[name]
        found={i for i in function['unverified_dependencies']if dependencies[i]['kind']in {'math_contract','gte_contract'}}
        for called in function.get('verified_calls',[]):found.update(hardware_dependencies(called,seen))
        return found
    for name,function in functions.items():
        for key,variant in variants[name].items():
            if variant['status']!='exact':continue
            for identifier in function['unverified_dependencies']:
                binding=dependency_bindings[identifier].get(key)
                if not binding or binding['status']=='pending':raise HandoffError(f'{name}: exact variant {key} has unresolved dependency binding {identifier!r}')
            for identifier in function.get('data',[]):
                binding=data_bindings[identifier].get(key)
                if not binding or binding['status']=='pending':raise HandoffError(f'{name}: exact variant {key} has unresolved data binding {identifier!r}')
            for called in function.get('verified_calls',[]):
                if variants[called].get(key,{}).get('status')!='exact':raise HandoffError(f'{name}: verified callee {called!r} lacks exact counterpart for {key}')
        for area in ['native','guest','dispatch','gte']:
            claim=function[area];ids=claim.get('tests',[])
            for identifier in ids:
                if identifier not in tests:raise HandoffError(f'{name}.{area}: unknown test {identifier!r}')
            if claim['status']in {'passed','verified'}:
                scope='gte_numeric'if area=='gte'else area
                if not ids or not any(tests[i]['status']=='passed'and scope in tests[i]['scope']for i in ids):raise HandoffError(f'{name}.{area}: claim needs passed tests scoped to {scope}')
        hardware_hooks=hardware_dependencies(name)
        if function['native']['status']=='passed'or function['guest']['status']=='passed'or function['gte']['status']=='hooked':
            for identifier in set(function['unverified_dependencies'])|hardware_hooks:
                if 'hook'not in dependencies[identifier]:raise HandoffError(f'{name}: tested/hooked dependency {identifier!r} requires its support artifact')
        if function['gte']['status']=='hooked'and not hardware_hooks:raise HandoffError(f'{name}: hooked GTE/math claim requires explicit math dependencies')
        if function['gte']['status']=='verified'and hardware_hooks:raise HandoffError(f'{name}: unverified math/GTE hooks cannot establish GTE numerical correctness')
        if function['gte']['status']=='not_applicable'and any(dependencies[i]['kind']=='gte_contract'for i in hardware_hooks):raise HandoffError(f'{name}: GTE contract dependency contradicts not_applicable')
    return dict(validation='valid',schema_version=1,functions=len(functions),exact_ps1_variants=sum(v['status']=='exact'for table in variants.values()for v in table.values()),nonmatching_ps1_variants=sum(v['status']=='not_exact'for table in variants.values()for v in table.values()),pending_ps1_variants=sum(v['status']in {'pending','not_available'}for table in variants.values()for v in table.values()),native_passed=sum(f['native']['status']=='passed'for f in functions.values()),guest_passed=sum(f['guest']['status']=='passed'for f in functions.values()),dispatch_passed=sum(f['dispatch']['status']=='passed'for f in functions.values()),gte_hooked=sum(f['gte']['status']=='hooked'for f in functions.values()),artifacts=len(artifacts))


def schema_path():
    here=Path(__file__).resolve()
    candidates=[here.with_name('matching_handoff.schema.json'),here.parent.parent/'config/matching_handoff.schema.json']
    return next((p for p in candidates if p.is_file()),candidates[0])


def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest',type=Path)
    parser.add_argument('--package-root',type=Path,help='Explicit artifact root; defaults to manifest directory')
    parser.add_argument('--schema',type=Path,default=schema_path())
    parser.add_argument('--json',action='store_true',dest='as_json')
    args=parser.parse_args(argv)
    try:
        result=validate_handoff(read_json(args.manifest),args.package_root or args.manifest.parent,read_json(args.schema))
    except (HandoffError,OSError,KeyError,TypeError,RecursionError)as error:
        if args.as_json:print(json.dumps(dict(validation='invalid',error=str(error))))
        else:print(f'invalid handoff: {error}',file=sys.stderr)
        return 2
    if args.as_json:print(json.dumps(result,sort_keys=True))
    else:print(f'valid handoff: {result["functions"]} functions, {result["exact_ps1_variants"]} exact PS1 variants, {result["native_passed"]} native / {result["guest_passed"]} guest passed, {result["gte_hooked"]} math-hooked')
    return 0


if __name__=='__main__':raise SystemExit(main())
