"""Authored fixtures exercise authentication and disjoint namespace guards."""
import copy,hashlib,json,sys
from pathlib import Path
import pytest

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
import probe_overlay as module

def sha(b):return hashlib.sha256(b).hexdigest()

@pytest.fixture
def fixture(tmp_path,monkeypatch):
    root=tmp_path
    for path in ['config','analysis/retail-1.0/extracted/BIN','local/package']:(root/path).mkdir(parents=True,exist_ok=True)
    core=b'authored_core_bytes';core_path=root/'analysis/retail-1.0/extracted/SCUS_942.40';core_path.write_bytes(core)
    core_cfg=dict(original_executable_sha256=sha(core),global_pointer='0x80100000',text_start='0x80010000',text_end_exclusive=hex(0x80010000+len(core)),text_sha256=sha(core),compiler_flags=['-quiet','-O2','-G8','-mips1','-mcpu=3000','-msoft-float'],assembler_version='2.77')
    (root/'config/ps1_matching.json').write_text(json.dumps(core_cfg))
    monkeypatch.setattr(module,'exe_info',lambda p:dict(sha256=sha(core_path.read_bytes()),load=0x80010000,data=core,gp=0x80100000))
    # Authored bytes, not a game fixture or a disguised executable.
    payload=bytes(8)+b'gap-data'+b'testword';path=root/'analysis/retail-1.0/extracted/BIN/FIXTURE.OVL';path.write_bytes(payload)
    source=root/'local/package/native.c';source.write_text('void Fixture(void) { }\n')
    header=root/'local/package/context.h';header.write_text('/* authored fixture context */\n')
    flags={k:True for k in ['entry_verified','whole_extent_verified','incoming_reviewed','source_owner_reviewed','API_reviewed','original_and_emitted_namespace_clear']};flags.update(source_sha256=sha(source.read_bytes()),header_sha256=sha(header.read_bytes()))
    manifest=dict(schema_version=1,build='retail-1.0',clearance=flags,overlay_units=[dict(id='FIXTURE',path='analysis/retail-1.0/extracted/BIN/FIXTURE.OVL',sha256=sha(payload),load_address='0x80140000',qualified_code_intervals=[dict(address='0x80140000',size=8,sha256=sha(payload[:8]))])],target=dict(unit='FIXTURE',name='Fixture',address='0x80140000',size=8,sha256=sha(payload[:8])),source='local/package/native.c',header='local/package/context.h',out='authored-fixture-first',external_functions=[],global_symbols=[])
    return root,manifest

def prepare(fixture,mutate=None):
    root,m=fixture;m=copy.deepcopy(m)
    if mutate:mutate(m,root)
    path=root/'local/package/review.json';path.write_text(json.dumps(m))
    return module.prepare(path,root)

def test_authenticates_raw_overlay_without_executable_wrapper(fixture):
    request,provenance=prepare(fixture)
    assert request['target']==bytes(8) and provenance['kind']=='authenticated_raw_overlay'
    assert provenance['original_file_offset']==0 and request['image']['load']==0x80140000
    assert request['linker_config']==dict(text_start='0x80140000',text_end_exclusive='0x80140008')
    assert request['baseline']==['-quiet','-O2','-G8','-mips1','-mcpu=3000','-msoft-float']
    assert len(request['trials'])==1 and request['trials'][0]['assembler_flags']==[]

def test_core_and_overlay_dependencies_stay_in_separate_domains(fixture):
    root,m=fixture
    m['external_functions']=[dict(unit='MAIN',name='CoreProvider',address='0x80010000',size=4,sha256=sha(b'auth'),entry_verified=True,extent_kind='entry_reference_context')]
    request,_=prepare((root,m))
    assert 'PROVIDE(CoreProvider = 0x80010000)'in request['script']
    assert '.text 0x80140000'in request['script']

def test_generic_runner_builds_complete_report_metadata_before_compiler(fixture):
    request,_=prepare(fixture)
    # Deliberate authored preprocessor failure: exercise the real frontend and
    # report constructor without any compiler/tool download or game fixture.
    result=module.probe(request,verifier=lambda root,compilers:dict(authored_fixture=True),runner=lambda *a,**k:1)
    assert result['complete']and result['trials'][0]['stage']=='preprocess'
    assert result['bindings']['code_scope_start']=='0x80140000'
    assert result['bindings']['code_scope_end_exclusive']=='0x80140008'

@pytest.mark.parametrize('mutation,reason',[
    (lambda m,r:m['overlay_units'][0].update(sha256='0'*64),'fingerprint'),
    (lambda m,r:m['target'].update(sha256='0'*64),'fingerprint'),
    (lambda m,r:m['target'].update(address='0x80140008'),'outside'),
    (lambda m,r:m['overlay_units'][0]['qualified_code_intervals'][0].update(size=9),'Code interval'),
    (lambda m,r:m['overlay_units'][0].update(load_address='0x80140001'),'load range'),
    (lambda m,r:m['overlay_units'][0].update(load_address='0x80010000'),'MAIN code'),
    (lambda m,r:m['clearance'].update(incoming_reviewed=False),'clearance'),
    (lambda m,r:(r/'local/package/native.c').write_text('void Fixture(void) { return; }'),'source/context'),
    (lambda m,r:m.update(global_symbols=[dict(name='Fixture',address='0x80140010',size=4)]),'collision'),
    (lambda m,r:m.update(global_symbols=[dict(name='Data',address='0x80140000',size=4)]),'intersects'),
    (lambda m,r:m.update(external_functions=[dict(unit='MAIN',name='Wrong',address='0x80140000',size=4,sha256=sha(bytes(4)),entry_verified=True,extent_kind='entry_reference_context')]),'namespace'),
    (lambda m,r:m['overlay_units'].append(dict(m['overlay_units'][0],id='OTHER')),'overlap'),
    (lambda m,r:m.update(build='prototype-1998-11-11'),'US1.0'),
])
def test_bad_authentication_scope_or_context_fails_before_compiler(fixture,mutation,reason):
    with pytest.raises(ValueError,match=reason):prepare(fixture,mutation)


def test_probe_authenticates_inline_main_data_and_rejects_calls(fixture):
    root, m = fixture
    path = root / 'config/ps1_matching.json'
    core = json.loads(path.read_text())
    core['main_data_inventory'] = 'config/main_data.json'
    data = (root / 'analysis/retail-1.0/extracted/SCUS_942.40').read_bytes()[4:8]
    core['text_data'] = [dict(name='Color', address='0x80010004', size=4,
                              sha256=sha(data), evidence='authored fixture')]
    path.write_text(json.dumps(core))
    m['global_symbols'] = [dict(name='Color', address='0x80010004', size=4, access_width=1)]
    request, _ = prepare(fixture)
    assert 'PROVIDE(Color = 0x80010004)' in request['script']
    m['global_symbols'][0]['name'] = 'Other'
    with pytest.raises(ValueError, match='Data view'):
        prepare(fixture)
    m['global_symbols'] = []
    m['external_functions'] = [dict(name='Callee', address='0x80010004', size=4, unit='MAIN',
                                    entry_verified=True, extent_kind='whole_function', sha256=sha(data))]
    with pytest.raises(ValueError, match='Dependency outside'):
        prepare(fixture)
    core['text_data'][0]['sha256'] = '0' * 64
    path.write_text(json.dumps(core))
    with pytest.raises(ValueError, match='Inline MAIN data'):
        prepare(fixture)


def test_probe_jump_table_requires_a_registered_bank(fixture):
    root, m = fixture
    m['rodata'] = dict(address='0x80140008', size=4, target_sha256=sha(b'test'))
    with pytest.raises(ValueError, match='registered overlay'):
        prepare((root, m))
