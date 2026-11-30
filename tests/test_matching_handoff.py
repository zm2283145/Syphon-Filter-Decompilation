"""Synthetic metadata/path tests; no original binaries or builds are required."""
import copy
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import pytest

HERE=Path(__file__).resolve().parent
TOOL=next(p for p in [HERE/'check_matching_handoff.py',HERE.parent/'tools/check_matching_handoff.py']if p.is_file())
spec=importlib.util.spec_from_file_location('sf_matching_handoff_checker',TOOL);checker=importlib.util.module_from_spec(spec);spec.loader.exec_module(checker)
SCHEMA=checker.read_json(checker.schema_path())


def artifact(root,name,role,text='/* authored test source */\n',binary=False):
    path=root/name;path.parent.mkdir(parents=True,exist_ok=True)
    payload=text if binary else text.encode()
    path.write_bytes(payload)
    return dict(path=name,role=role,ownership='authored',sha256=hashlib.sha256(payload).hexdigest())


@pytest.fixture
def valid(tmp_path):
    files=[artifact(tmp_path,'source.c','c','int foo(void){return 1;}\n'),artifact(tmp_path,'types.h','header'),artifact(tmp_path,'proof.json','evidence','{"synthetic":true}\n')]
    digest=hashlib.sha256(b'synthetic metadata, not real PS1 bytes').hexdigest()
    variant=dict(variant='retail-1.0',status='exact',address='0x80010000',size=16,target_sha256=digest,compiled_sha256=digest,compiler=dict(id='gcc-2.7.2-cdk',flags=['-O2','-G8','-mips1','-mcpu=3000','-msoft-float']),proof='linked_bytes',proof_file='proof.json')
    function=dict(name='foo',identity=dict(original_name_status='unknown',evidence=[]),ps1=[variant],native=dict(status='pending',c='source.c',header='types.h'),guest=dict(status='pending'),dispatch=dict(status='not_applicable'),gte=dict(status='not_applicable'),unverified_dependencies=[],knowledge=dict(proven=['Synthetic authored metadata only.'],unknown=['Original source names and declarations.']),limitations=['Not an actual matching proof.'])
    value=dict(schema_version=1,package=dict(id='synthetic',unit='MAIN',description='Authored validation fixture.'),artifacts=files,functions=[function],unverified_dependencies=[],data=[],gp=[],tests=[],limitations=[])
    return tmp_path,value


def validate(case):return checker.validate_handoff(case[1],case[0],SCHEMA)


def dep(case,name='callee',address='0x80020000',kind='call_contract'):
    root,value=case
    value['artifacts'].append(artifact(root,'hook.c','support'))
    value['unverified_dependencies']=[dict(id='callee',name=name,kind=kind,status='unverified',bindings=[dict(variant='retail-1.0',status='bound',address=address)],hook='hook.c',notes=['Authored test response.'])]
    value['functions'][0]['unverified_dependencies']=['callee']


def test_minimal_exact_does_not_imply_native_or_gte(valid):
    result=validate(valid)
    assert result['exact_ps1_variants']==1 and result['native_passed']==0 and result['guest_passed']==0 and result['gte_hooked']==0


def test_pending_only_needs_no_code_prototype_or_tests(valid):
    root,value=valid
    value['artifacts']=[];f=value['functions'][0];f['ps1']=[dict(variant='retail-1.0',status='pending')];f['native']=dict(status='pending');f['guest']=dict(status='not_applicable')
    assert validate(valid)['pending_ps1_variants']==1


def test_unavailable_prototype_is_honest(valid):
    valid[1]['functions'][0]['ps1'].append(dict(variant='prototype',status='not_available',notes=['Input not supplied.']))
    assert validate(valid)['pending_ps1_variants']==1


@pytest.mark.parametrize('field,value',[('schema_version',2),('schema_version',True),('unknown',1)])
def test_version_and_unknown_fields(valid,field,value):
    valid[1][field]=value
    with pytest.raises(checker.HandoffError):validate(valid)


@pytest.mark.parametrize('area',['native','guest','dispatch','gte'])
def test_status_is_explicit(valid,area):
    del valid[1]['functions'][0][area]['status']
    with pytest.raises(checker.HandoffError,match='status'):validate(valid)


def test_unknown_status_rejected(valid):
    valid[1]['functions'][0]['native']['status']='probably'
    with pytest.raises(checker.HandoffError):validate(valid)


def test_unknown_pinned_compiler(valid):
    valid[1]['functions'][0]['ps1'][0]['compiler']['id']='gcc-latest'
    with pytest.raises(checker.HandoffError,match='compiler.id'):validate(valid)


@pytest.mark.parametrize('field',['address','size','compiler','target_sha256','compiled_sha256','proof','proof_file'])
def test_exact_requires_complete_proof_metadata(valid,field):
    del valid[1]['functions'][0]['ps1'][0][field]
    with pytest.raises(checker.HandoffError):validate(valid)


def test_empty_flags_rejected(valid):
    valid[1]['functions'][0]['ps1'][0]['compiler']['flags']=[]
    with pytest.raises(checker.HandoffError):validate(valid)


@pytest.mark.parametrize('hash_value',['x'*64,'1'*63,'0x'+'1'*64,''])
def test_invalid_hashes(valid,hash_value):
    valid[1]['functions'][0]['ps1'][0]['compiled_sha256']=hash_value
    with pytest.raises(checker.HandoffError):validate(valid)


def test_stale_artifact_hash(valid):
    (valid[0]/'source.c').write_text('int changed;\n')
    with pytest.raises(checker.HandoffError,match='SHA256'):validate(valid)


def test_unequal_exact_hashes(valid):
    valid[1]['functions'][0]['ps1'][0]['compiled_sha256']='1'*64
    with pytest.raises(checker.HandoffError,match='unequal'):validate(valid)


def test_unequal_exact_sizes(valid):
    valid[1]['functions'][0]['ps1'][0]['compiled_size']=20
    with pytest.raises(checker.HandoffError,match='unequal'):validate(valid)


def test_nonmatching_report_is_allowed(valid):
    v=valid[1]['functions'][0]['ps1'][0];v.update(status='not_exact',compiled_size=12,compiled_sha256='1'*64)
    assert validate(valid)['exact_ps1_variants']==0


def test_nonmatching_cannot_report_equal_hash_and_size(valid):
    valid[1]['functions'][0]['ps1'][0].update(status='not_exact',compiled_size=16)
    with pytest.raises(checker.HandoffError,match='contradicts'):validate(valid)


@pytest.mark.parametrize('address,size',[('0x80010002',16),('0xFFFFFFFC',8),('0x80010000',2),('0x00000000',16),('0x180010000',16)])
def test_invalid_addresses_and_spans(valid,address,size):
    valid[1]['functions'][0]['ps1'][0].update(address=address,size=size)
    with pytest.raises(checker.HandoffError):validate(valid)


def test_overlapping_functions_rejected(valid):
    other=copy.deepcopy(valid[1]['functions'][0]);other['name']='bar';other['ps1'][0]['address']='0x80010004';valid[1]['functions'].append(other)
    with pytest.raises(checker.HandoffError,match='overlapping'):validate(valid)


def test_duplicate_entries_rejected(valid):
    other=copy.deepcopy(valid[1]['functions'][0]);other['name']='bar';valid[1]['functions'].append(other)
    with pytest.raises(checker.HandoffError,match='conflicting address'):validate(valid)


def test_same_addresses_in_distinct_units_are_separate(valid):
    other=copy.deepcopy(valid[1]['functions'][0]);other['name']='bar';other['ps1'][0]['unit']='OVERLAY';valid[1]['functions'].append(other)
    assert validate(valid)['functions']==2


@pytest.mark.parametrize('path',['../escape.c','/absolute.c','C:/outside.c','C:\\outside.c','\\\\server\\source.c','source.c:stream','sub/../../source.c','bad\x00name.c'])
def test_path_escapes_and_nonportable_names(valid,path):
    valid[1]['artifacts'][0]['path']=path;valid[1]['functions'][0]['native']['c']=path
    with pytest.raises(checker.HandoffError,match='path'):validate(valid)


def test_missing_artifact(valid):
    (valid[0]/'source.c').unlink()
    with pytest.raises(checker.HandoffError,match='missing artifact'):validate(valid)


def test_symlink_escape(valid,tmp_path):
    outside=tmp_path.parent/(tmp_path.name+'_outside.c');outside.write_text('int outside;\n')
    link=valid[0]/'escape.c'
    try:link.symlink_to(outside)
    except OSError:pytest.skip('Symlink privilege unavailable')
    valid[1]['artifacts'][0]['path']='escape.c';valid[1]['functions'][0]['native']['c']='escape.c'
    with pytest.raises(checker.HandoffError,match='outside package'):validate(valid)


@pytest.mark.parametrize('filename',['game.iso','SCUS_942.40.bin','SIPHON.MAP','symbols.sym','analysis/source.c','extracted/fixture.json','original_inputs/input.json'])
def test_original_and_binary_paths_rejected(valid,filename):
    valid[1]['artifacts'].append(artifact(valid[0],filename,'evidence'))
    with pytest.raises(checker.HandoffError,match='forbidden'):validate(valid)


@pytest.mark.parametrize('payload',[b'PS-X EXE'+b'\0'*20,b'\x7fELF fake',b'MZfake',b'PK\x03\x04fake',b'int x;\0',b'\xff\xfe binary',b'abc\x01def'])
def test_binary_renamed_as_text_rejected(valid,payload):
    valid[1]['artifacts'].append(artifact(valid[0],'hidden.c','c',payload,True))
    with pytest.raises(checker.HandoffError):validate(valid)


def test_undeclared_source_rejected(valid):
    valid[1]['functions'][0]['native']['c']='not-declared.c'
    with pytest.raises(checker.HandoffError,match='undeclared artifact'):validate(valid)


def test_source_role_mismatch_rejected(valid):
    valid[1]['functions'][0]['native']['c']='types.h'
    with pytest.raises(checker.HandoffError,match='role'):validate(valid)


def test_non_regular_file_is_rejected_before_read(valid):
    if not hasattr(os,'mkfifo'):pytest.skip('FIFO creation unavailable')
    path=valid[0]/'pipe.c';os.mkfifo(path)
    valid[1]['artifacts'].append(dict(path='pipe.c',role='c',ownership='authored',sha256='1'*64))
    with pytest.raises(checker.HandoffError,match='regular file'):validate(valid)


def test_streaming_unicode_across_chunk_boundary(valid):
    text='a'*65535+'é'+'\n'
    valid[1]['artifacts'].append(artifact(valid[0],'unicode.txt','doc',text))
    assert validate(valid)['artifacts']==4


@pytest.mark.parametrize('name,text',[('pytest.ini','[pytest]\naddopts=-q\n'),('junit.xml','<?xml version="1.0"?><testsuite tests="1"/>\n')])
def test_authored_config_and_junit_text_allowed(valid,name,text):
    valid[1]['artifacts'].append(artifact(valid[0],name,'evidence',text))
    assert validate(valid)['artifacts']==4


def test_artifact_ownership_must_be_authored(valid):
    valid[1]['artifacts'][0]['ownership']='original_game'
    with pytest.raises(checker.HandoffError):validate(valid)


def test_name_claim_needs_evidence(valid):
    valid[1]['functions'][0]['identity'].update(original_name_status='confirmed',original_name='foo')
    with pytest.raises(checker.HandoffError,match='evidence'):validate(valid)


def test_name_claim_needs_name(valid):
    valid[1]['functions'][0]['identity'].update(original_name_status='confirmed',evidence=['MAP correspondence.'])
    with pytest.raises(checker.HandoffError,match='name'):validate(valid)


def test_explicit_unverified_call_contract_allowed(valid):
    dep(valid)
    assert validate(valid)['functions']==1


def test_exact_ps1_pending_host_needs_no_invented_hook(valid):
    dep(valid)
    del valid[1]['unverified_dependencies'][0]['hook']
    assert validate(valid)['native_passed']==0


def test_hooked_claim_needs_its_source(valid):
    dep(valid,kind='math_contract');valid[1]['functions'][0]['gte']['status']='hooked'
    del valid[1]['unverified_dependencies'][0]['hook']
    with pytest.raises(checker.HandoffError,match='requires its support artifact'):validate(valid)


def test_dependency_interior_address_conflicts(valid):
    dep(valid,address='0x80010004')
    with pytest.raises(checker.HandoffError,match='interior'):validate(valid)


def test_pending_dependency_cannot_back_exact_variant(valid):
    dep(valid);valid[1]['unverified_dependencies'][0]['bindings'][0]={'variant':'retail-1.0','status':'pending'}
    with pytest.raises(checker.HandoffError,match='unresolved dependency'):validate(valid)


def test_version_inapplicable_dependency_allowed(valid):
    dep(valid);valid[1]['unverified_dependencies'][0]['bindings'][0]={'variant':'retail-1.0','status':'not_applicable'}
    assert validate(valid)['functions']==1


def test_math_hooks_do_not_imply_gte_numerics(valid):
    dep(valid,kind='gte_contract');valid[1]['functions'][0]['gte']['status']='hooked'
    assert validate(valid)['gte_hooked']==1
    valid[1]['functions'][0]['gte'].update(status='verified',tests=['gte-test'])
    valid[1]['artifacts'].append(artifact(valid[0],'gte.log','evidence','1 passed\n'))
    valid[1]['tests']=[dict(id='gte-test',status='passed',platform='synthetic',scope=['gte_numeric'],command='never executed',evidence='gte.log',cases=1,failures=0,limitations=[])]
    with pytest.raises(checker.HandoffError,match='numerical correctness'):validate(valid)


def test_native_pass_requires_native_scope(valid):
    valid[1]['artifacts'].append(artifact(valid[0],'test.log','evidence','1 passed\n'))
    valid[1]['tests']=[dict(id='test',status='passed',platform='synthetic',scope=['guest'],command='not executed',evidence='test.log',cases=1,failures=0,limitations=[])]
    valid[1]['functions'][0]['native'].update(status='passed',tests=['test'])
    with pytest.raises(checker.HandoffError,match='scoped to native'):validate(valid)


def test_gte_claim_cannot_hide_hooks_behind_verified_calls(valid):
    dep(valid,kind='gte_contract');original=valid[1]['functions'][0];original['gte']['status']='hooked'
    caller=copy.deepcopy(original);caller['name']='caller';caller['ps1'][0]['address']='0x80030000';caller['unverified_dependencies']=[];caller['verified_calls']=['foo'];caller['gte']=dict(status='verified',tests=['gte-test'])
    valid[1]['functions'].append(caller)
    valid[1]['artifacts'].append(artifact(valid[0],'gte.log','evidence','1 passed\n'))
    valid[1]['tests']=[dict(id='gte-test',status='passed',platform='synthetic',scope=['gte_numeric'],command='never executed',evidence='gte.log',cases=1,failures=0,limitations=[])]
    with pytest.raises(checker.HandoffError,match='numerical correctness'):validate(valid)


def test_passed_test_cannot_have_failures(valid):
    valid[1]['artifacts'].append(artifact(valid[0],'test.log','evidence'))
    valid[1]['tests']=[dict(id='test',status='passed',platform='synthetic',scope=['native'],command='not executed',evidence='test.log',cases=1,failures=1,limitations=[])]
    with pytest.raises(checker.HandoffError,match='zero failures'):validate(valid)


def test_gp_duplicate_or_unaligned_rejected(valid):
    valid[1]['gp']=[dict(variant='retail-1.0',status='bound',address='0x80115C6A')]
    with pytest.raises(checker.HandoffError,match='aligned'):validate(valid)
    valid[1]['gp']*=2
    with pytest.raises(checker.HandoffError,match='duplicate'):validate(valid)


def test_duplicate_variant_rejected(valid):
    valid[1]['functions'][0]['ps1']*=2
    with pytest.raises(checker.HandoffError,match='duplicate'):validate(valid)


def test_identical_executable_proof(valid):
    first=valid[1]['functions'][0]['ps1'][0];second=copy.deepcopy(first);second.update(variant='retail-1.1',proof='identical_executable',same_as_variant='retail-1.0')
    valid[1]['functions'][0]['ps1'].append(second)
    digest='a'*64;valid[1]['executables']=[dict(variant=v,sha256=digest)for v in ['retail-1.0','retail-1.1']]
    assert validate(valid)['exact_ps1_variants']==2
    valid[1]['executables'][1]['sha256']='b'*64
    with pytest.raises(checker.HandoffError,match='whole-EXE'):validate(valid)


def test_duplicate_json_keys_rejected(tmp_path):
    file=tmp_path/'duplicate.json';file.write_text('{"schema_version":1,"schema_version":2}')
    with pytest.raises(checker.HandoffError,match='duplicate JSON'):checker.read_json(file)


def test_read_only_and_commands_are_informational(valid):
    root,value=valid
    value['tests']=[dict(id='pending',status='not_run',platform='synthetic',scope=['native'],command='touch THIS_COMMAND_MUST_NOT_RUN',limitations=[])]
    before={p.relative_to(root):p.read_bytes()for p in root.rglob('*')if p.is_file()}
    validate(valid)
    after={p.relative_to(root):p.read_bytes()for p in root.rglob('*')if p.is_file()}
    assert before==after and not(root/'THIS_COMMAND_MUST_NOT_RUN').exists()


def test_cli_json_and_invalid_exit(valid):
    root,value=valid;manifest=root/'handoff.json';manifest.write_text(json.dumps(value))
    result=subprocess.run([sys.executable,str(TOOL),str(manifest),'--json'],text=True,capture_output=True)
    assert result.returncode==0 and json.loads(result.stdout)['validation']=='valid'
    value['schema_version']=2;manifest.write_text(json.dumps(value))
    result=subprocess.run([sys.executable,str(TOOL),str(manifest),'--json'],text=True,capture_output=True)
    assert result.returncode==2 and json.loads(result.stdout)['validation']=='invalid'


def test_cli_malformed_schema_is_an_invalid_result(valid):
    root,value=valid;manifest=root/'handoff.json';manifest.write_text(json.dumps(value));schema=root/'bad-schema.json';schema.write_text('{}')
    result=subprocess.run([sys.executable,str(TOOL),str(manifest),'--schema',str(schema),'--json'],text=True,capture_output=True)
    assert result.returncode==2 and json.loads(result.stdout)['validation']=='invalid'


def test_future_schema_constraints_fail_closed(valid):
    altered=copy.deepcopy(SCHEMA);altered['oneOf']=[{}]
    with pytest.raises(checker.HandoffError,match='unsupported schema'):checker.validate_handoff(valid[1],valid[0],altered)


def test_schema_edit_cannot_silently_widen_pinned_compilers(valid):
    altered=copy.deepcopy(SCHEMA);altered['$defs']['compiler']['properties']['id']['enum'].append('unreviewed')
    valid[1]['functions'][0]['ps1'][0]['compiler']['id']='unreviewed'
    with pytest.raises(checker.HandoffError,match='unknown pinned compiler'):checker.validate_handoff(valid[1],valid[0],altered)


def test_nested_wrong_shape_is_rejected_portably(tmp_path):
    path=tmp_path/'nested.json';path.write_text('['*2000+']'*2000)
    result=subprocess.run([sys.executable,str(TOOL),str(path),'--json'],text=True,capture_output=True)
    assert result.returncode==2 and json.loads(result.stdout)['validation']=='invalid'


def test_schema_is_standard_json_schema_when_library_available():
    jsonschema=pytest.importorskip('jsonschema')
    jsonschema.Draft202012Validator.check_schema(SCHEMA)
