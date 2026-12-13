"""Authored ROM-free matching fixtures; never a game-function matching claim."""
import copy
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import overlay_matching as om
from bytematch import source_digest
from elf32 import write_text_elf
from matching import check_report
from overlay_scopes import build_report_units, load_scopes


def sha(data):
    return hashlib.sha256(data).hexdigest()


def save(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value), encoding='utf-8')


@pytest.fixture
def fixture(tmp_path):
    for name in ['src/recovered', 'src/xport', 'include/sf', 'config', 'tools', 'analysis/fixture', 'local/report']:
        (tmp_path / name).mkdir(parents=True, exist_ok=True)
    (tmp_path / 'include/sf/fixture.h').write_text('typedef unsigned int uint32;\n')
    for kind, folder, name in [('native', 'recovered', 'OverlayLeaf'), ('guest', 'xport', 'sf_OverlayLeaf')]:
        (tmp_path / f'src/{folder}/overlay.c').write_text('#include "sf/fixture.h"\nuint32 ' + name + '(void)\n{\n    return 0;\n}\n')
    for name in ['overlay_matching.py', 'matching.py', 'matching_cache.py', 'elf32.py', 'maspsx_adapter.py']:
        (tmp_path / 'tools' / name).write_text('# Authored metadata fixture, not a compiler\n')
    save(tmp_path / 'config/matching_toolchain.json', dict(gcc=dict(version='gcc-2.7.2-cdk', sha256='a' * 64), maspsx=dict(commit='b' * 40)))
    # An authored eight-byte return-zero routine within authored unknown code.
    leaf = struct.pack('<II', 0x03e00008, 0x00001021)
    raw = bytes(8) + leaf + bytes(16) + b'gap?' + b'fixture!'
    scope = dict(id='FIXTURE', category_id='overlay_fixture', name='Fixture overlay',
                 input='analysis/fixture/FIXTURE.OVL', file_size=len(raw), file_sha256=sha(raw),
                 load_address='0x80140000', source_path='src/xport', scope_status='root_reviewed_supported_native_partition',
                 code=[dict(file_offset=0, size=32, sha256=sha(raw[:32]), kind='authored_instruction_fixture')],
                 data=[dict(file_offset=36, size=8, sha256=sha(raw[36:]), kind='authored_data_fixture')],
                 unclassified=[dict(file_offset=32, size=4, sha256=sha(raw[32:36]), kind='explicit_gap')])
    (tmp_path / scope['input']).write_bytes(raw)
    save(tmp_path / 'config/overlay_scopes.json', dict(schema_version=1, default_category='core', versions={'Fixture': [scope]}))
    fn = dict(name='OverlayLeaf', guest_name='sf_OverlayLeaf', address='0x80140008', size=8,
              target_sha256=sha(leaf), native_source='src/recovered/overlay.c', guest_source='src/xport/overlay.c',
              compiler='gcc-2.7.2-cdk', compiler_extra_flags=[], assembler_flags=[], global_symbols=[])
    for kind, symbol in [('native', 'OverlayLeaf'), ('guest', 'sf_OverlayLeaf')]:
        fn[kind + '_body_sha256'] = sha(om.source_body(tmp_path, fn[kind + '_source'], symbol, 'src/recovered' if kind == 'native' else 'src/xport').encode())
    unit = dict(id='FIXTURE', input=scope['input'], file_sha256=scope['file_sha256'], load_address='0x80140000',
                header='include/sf/fixture.h', header_sha256=om.file_hash(tmp_path / 'include/sf/fixture.h'), functions=[fn])
    manifest = dict(schema_version=1, versions={'Fixture': [unit]})
    save(tmp_path / 'config/overlay_matching.json', manifest)
    config = dict(version='Fixture', original_executable_sha256='c' * 64, global_pointer='0x80110000',
                  text_start='0x80010000', text_end_exclusive='0x80010010', text_size=16, text_sha256='d' * 64,
                  compiler='gcc-2.7.2-cdk', compiler_flags=['-quiet', '-O2', '-G8', '-mips1', '-mcpu=3000', '-msoft-float'], assembler_version='2.77',
                  function_inventory='config/inventory.json', overlay_scope_inventory='config/overlay_scopes.json',
                  overlay_matching_inventory='config/overlay_matching.json', functions=[dict(name='Core', address='0x80010000', size=16)])
    save(tmp_path / 'config/inventory.json', dict(version='Fixture', original_executable_sha256='c' * 64,
         text_start=config['text_start'], text_end_exclusive=config['text_end_exclusive'], entries=[dict(name='Core', address='0x80010000')]))
    save(tmp_path / 'config/ps1_matching.json', config)
    return tmp_path, config, manifest, raw, leaf


def authored_ledger(fixture):
    root, config, manifest, _, leaf = fixture
    unit, fn = manifest['versions']['Fixture'][0], manifest['versions']['Fixture'][0]['functions'][0]
    build = root / 'local/report'
    variants = {}
    for kind, symbol in [('native', fn['name']), ('guest', fn['guest_name'])]:
        folder = build / 'overlay-matching' / 'FIXTURE' / fn['name'] / kind
        folder.mkdir(parents=True, exist_ok=True)
        elf, base = folder / 'function.elf', folder / 'base.elf'
        for p in [elf, base]:
            write_text_elf(p, leaf, int(fn['address'], 16), symbol)
        pp, script = folder / 'function.i', folder / 'function.ld'
        pp.write_text('/* Authored parser test frontend fixture, not a real compile. */')
        script.write_text('/* Authored parser test linker fixture. */')
        variants[kind] = dict(symbol=symbol, source=fn[kind + '_source'], body_sha256=fn[kind + '_body_sha256'],
                              header=unit['header'], header_sha256=unit['header_sha256'], profile=om._profile(config, fn),
                              compiled_size=8, compiled_sha256=sha(leaf), exact=True,
                              preprocessed_sha256=om.file_hash(pp), linker_sha256=om.file_hash(script),
                              linked_artifact=elf.relative_to(root).as_posix(), linked_artifact_sha256=om.file_hash(elf),
                              base_artifact=base.relative_to(root).as_posix(), base_artifact_sha256=om.file_hash(base))
    return dict(schema_version=1, version='Fixture', source_digest=source_digest(root), build_directory='local/report',
                provenance=om.matching_provenance(config, root), tools=om._stable_tools(root, {'gcc-2.7.2-cdk'}),
                complete=True, functions=[dict(unit='FIXTURE', name=fn['name'], address=fn['address'], size=8,
                    target_sha256=fn['target_sha256'], exact=True, **variants)])


def measures(code, data, count, units, matched=0, matched_functions=0):
    return dict(total_code=str(code), total_data=str(data), total_functions=count, total_units=units,
                matched_code=str(matched), matched_functions=matched_functions)


def report_fixture(fixture):
    root, config, _, _, _ = fixture
    units = [dict(name='core/Core', metadata=dict(source_path='src/xport', complete=False, progress_categories=['core']),
                  measures=measures(16, 0, 1, 1, 16, 1), functions=[dict(name='Core', size='16', fuzzy_match_percent=100)])]
    for s in om.split_range_units(load_scopes(config, root), om.load_matching(config, root)):
        code = s['kind'] == 'code'
        recovered = s['recovered']
        units.append(dict(name=s['name'], metadata=dict(source_path=s['source_path'], complete=False, progress_categories=['overlays', s['category']]),
                          measures=measures(s['size'] if code else 0, 0 if code else s['size'], int(code), 1, s['size'] if recovered else 0, int(recovered)),
                          sections=[dict(name='.text' if code else '.data', size=str(s['size']))],
                          functions=[dict(name=s['symbol'], address='0', size=str(s['size']), fuzzy_match_percent=100 if recovered else 0)] if code else []))
    return dict(version=2, units=units, measures=measures(48, 8, 4, 5, 24, 2),
                categories=[dict(id='core', name='Main executable', measures=measures(16, 0, 1, 1, 16, 1)),
                            dict(id='overlays', name='Supported overlays', measures=measures(32, 8, 3, 4, 8, 1)),
                            dict(id='overlay_fixture', name='Fixture overlay', measures=measures(32, 8, 3, 4, 8, 1))])


def test_raw_identity_sources_and_exact_partition_are_independent(fixture):
    root, config, _, _, _ = fixture
    units = om.load_matching(config, root, authenticate=True)
    spans = om.split_range_units(load_scopes(config, root), units)
    assert [(s['kind'], s['size'], s['recovered']) for s in spans] == [('code', 8, False), ('code', 8, True), ('code', 16, False), ('data', 8, False)]
    assert sum(s['size'] for s in spans) == 40  # Four unclassified bytes excluded.
    (root / units[0]['input']).unlink()
    assert om.load_matching(config, root) == units
    with pytest.raises(FileNotFoundError):
        om.load_matching(config, root, authenticate=True)


@pytest.mark.parametrize('mutate,reason', [
    (lambda u: u.update(file_sha256='f' * 64), 'raw identity'),
    (lambda u: u.update(load_address='0x80140004'), 'raw identity'),
    (lambda u: u.update(header_sha256='f' * 64), 'header changed'),
    (lambda u: u['functions'][0].update(address='0x8014001c'), 'qualified code'),
    (lambda u: u['functions'][0].update(size=True), 'integer'),
    (lambda u: u['functions'][0].update(native_source='local/fake.c'), 'outside'),
    (lambda u: u['functions'][0].update(guest_source='../fake.c'), 'Unsafe'),
    (lambda u: u['functions'][0].update(native_body_sha256='f' * 64), 'body changed'),
    (lambda u: u['functions'][0].update(guest_body_sha256='f' * 64), 'body changed'),
    (lambda u: u['functions'][0].update(assembler_flags=['-G0']), 'flag variants'),
    (lambda u: u['functions'][0].update(compiler='unreviewed'), 'pinned CDK'),
    (lambda u: u['functions'][0].update(external_functions=[dict(name='unreviewed', address='0x00000004')]), 'outside MAIN/same-bank'),
    (lambda u: u['functions'].append(copy.deepcopy(u['functions'][0])), 'Conflicting'),
    (lambda u: u['functions'][0].update(global_symbols=[dict(name='word', address='0x80140000', size=4, access_width=4)]), 'intersects'),
    (lambda u: u['functions'][0].update(global_symbols=[dict(name='word', address='0x80010000', size=4, access_width=4)]), 'intersects'),
])
def test_manifest_rejects_unreviewed_source_scope_and_profile(fixture, mutate, reason):
    root, config, manifest, _, _ = fixture
    mutate(manifest['versions']['Fixture'][0])
    save(root / config['overlay_matching_inventory'], manifest)
    with pytest.raises(ValueError, match=reason):
        om.load_matching(config, root)


def test_target_fingerprint_requires_actual_raw_whole_function(fixture):
    root, config, manifest, _, _ = fixture
    manifest['versions']['Fixture'][0]['functions'][0]['target_sha256'] = 'f' * 64
    save(root / config['overlay_matching_inventory'], manifest)
    om.load_matching(config, root)  # ROM-free metadata cannot read a missing original.
    with pytest.raises(ValueError, match='whole-function'):
        om.load_matching(config, root, authenticate=True)


def test_reviewed_overlay_assembler_profile_allows_only_expand_div(fixture):
    root, config, manifest, _, _ = fixture
    fn = manifest['versions']['Fixture'][0]['functions'][0]
    fn['assembler_flags'] = ['--expand-div']
    save(root / config['overlay_matching_inventory'], manifest)
    assert om.load_matching(config, root)[0]['functions'][0]['assembler_flags'] == ['--expand-div']
    for flags in [['--expand-div', '-G0'], ['--absolute-la'], ['--dont-force-G0']]:
        fn['assembler_flags'] = flags
        save(root / config['overlay_matching_inventory'], manifest)
        with pytest.raises(ValueError, match='flag variants'):
            om.load_matching(config, root)


def add_peer_bank(root, config, load='0x80100000', code_size=16, entry_prefix=True):
    """An authored co-resident peer bank: a return, then an entry at +8."""
    raw = struct.pack('<IIII', 0x03E00008, 0, 0x03E00008, 0) + bytes(8)
    if not entry_prefix:
        raw = bytes(8) + raw[8:]
    scopes = json.loads((root / config['overlay_scope_inventory']).read_text())
    scopes['versions']['Fixture'].append(dict(
        id='PEER', category_id='overlay_peer', name='Peer overlay', input='analysis/fixture/PEER.OVL',
        file_size=len(raw), file_sha256=sha(raw), load_address=load, source_path='src/xport',
        scope_status='root_reviewed_supported_native_partition',
        code=[dict(file_offset=0, size=code_size, sha256=sha(raw[:code_size]), kind='authored_instruction_fixture')],
        data=[], unclassified=[dict(file_offset=code_size, size=len(raw) - code_size, sha256=sha(raw[code_size:]), kind='explicit_gap')]))
    (root / 'analysis/fixture/PEER.OVL').write_bytes(raw)
    save(root / config['overlay_scope_inventory'], scopes)


EVIDENCE = 'authored fixture: peer bank stays resident while the caller bank runs'


@pytest.mark.parametrize('call,peer,reason', [
    (dict(name='PeerEntry', address='0x80100008', bank='PEER'), {}, 'identity evidence'),
    (dict(name='PeerEntry', address='0x80100008', bank='NOPE', identity_evidence=EVIDENCE), {}, 'named peer bank'),
    (dict(name='PeerEntry', address='0x80100008', bank='FIXTURE', identity_evidence=EVIDENCE), {}, 'named peer bank'),
    (dict(name='PeerEntry', address='0x80140008', bank='PEER', identity_evidence=EVIDENCE), dict(load='0x80140000'), 'overlapping'),
    (dict(name='PeerEntry', address='0x80100010', bank='PEER', identity_evidence=EVIDENCE), {}, 'peer bank qualified code'),
    (dict(name='PeerEntry', address='0x8010000a', bank='PEER', identity_evidence=EVIDENCE), {}, 'peer bank qualified code'),
])
def test_cross_bank_call_needs_evidence_co_residency_and_peer_code(fixture, call, peer, reason):
    root, config, manifest, _, _ = fixture
    add_peer_bank(root, config, **peer)
    manifest['versions']['Fixture'][0]['functions'][0]['external_functions'] = [call]
    save(root / config['overlay_matching_inventory'], manifest)
    with pytest.raises(ValueError, match=reason):
        om.load_matching(config, root)


def test_cross_bank_call_into_peer_entry_and_authenticated_entry_check(fixture):
    root, config, manifest, _, _ = fixture
    add_peer_bank(root, config)
    call = dict(name='PeerEntry', address='0x80100008', bank='PEER', identity_evidence=EVIDENCE)
    manifest['versions']['Fixture'][0]['functions'][0]['external_functions'] = [call]
    save(root / config['overlay_matching_inventory'], manifest)
    om.load_matching(config, root, authenticate=True)
    call['address'] = '0x80100004'  # Mid-function: no return precedes it.
    save(root / config['overlay_matching_inventory'], manifest)
    om.load_matching(config, root)  # ROM-free metadata cannot see the peer bytes.
    with pytest.raises(ValueError, match='function entry'):
        om.load_matching(config, root, authenticate=True)


@pytest.mark.parametrize('symbol,reason', [
    (dict(name='LinkSize', value='0x9038'), 'absolute symbol'),
    (dict(name='LinkSize', value='0x9038', identity_evidence='short'), 'absolute symbol'),
    (dict(name='OverlayLeaf', value='0x9038', identity_evidence=EVIDENCE), 'absolute symbol'),
    (dict(name='LinkSize', value='0x80149038', identity_evidence=EVIDENCE), 'link-constant'),
    (dict(name='LinkSize', value='0x0', identity_evidence=EVIDENCE), 'link-constant'),
    (dict(name='LinkSize', value='0x9039', identity_evidence=EVIDENCE), 'link-constant'),
])
def test_absolute_symbols_are_evidenced_link_constants_only(fixture, symbol, reason):
    root, config, manifest, _, _ = fixture
    fn = manifest['versions']['Fixture'][0]['functions'][0]
    fn['absolute_symbols'] = [dict(name='LinkSize', value='0x9038', identity_evidence=EVIDENCE)]
    save(root / config['overlay_matching_inventory'], manifest)
    om.load_matching(config, root)
    fn['absolute_symbols'] = [symbol]
    save(root / config['overlay_matching_inventory'], manifest)
    with pytest.raises(ValueError, match=reason):
        om.load_matching(config, root)


def test_ledger_authenticates_both_compiled_artifacts_and_ROM_free_metadata(fixture):
    root, config, _, _, _ = fixture
    ledger = authored_ledger(fixture)
    assert om.load_ledger(config, root, ledger, authenticate_artifacts=True) == ledger
    (root / 'analysis/fixture/FIXTURE.OVL').unlink()
    assert om.load_ledger(config, root, ledger) == ledger
    with pytest.raises(ValueError, match='require their compiler ledger'):
        om.load_ledger(config, root)


@pytest.mark.parametrize('mutate,reason', [
    (lambda l: l.update(source_digest='f' * 64), 'stale'),
    (lambda l: l.update(complete=False), 'stale'),
    (lambda l: l['tools']['worker'].update(overlay_matching='f' * 64), 'worker'),
    (lambda l: l['functions'][0].update(size=12), 'extent'),
    (lambda l: l['functions'][0]['native'].update(compiled_sha256='f' * 64), 'compiled hash'),
    (lambda l: l['functions'][0]['guest'].update(compiled_size=12), 'compiled hash'),
    (lambda l: l['functions'][0]['guest'].update(exact=False), 'compiled hash'),
    (lambda l: l['functions'][0]['native'].update(base_artifact='analysis/fixture/FIXTURE.OVL'), 'outside local'),
    (lambda l: l['functions'][0]['native'].update(base_artifact='local/report/overlays/FIXTURE/code_0.elf'), 'independent compiler'),
])
def test_ROM_free_ledger_does_not_trust_exact_flags_or_target_objects(fixture, mutate, reason):
    root, config, _, _, _ = fixture
    ledger = authored_ledger(fixture)
    mutate(ledger)
    with pytest.raises(ValueError, match=reason):
        om.load_ledger(config, root, ledger)


@pytest.mark.parametrize('file', ['function.elf', 'base.elf', 'function.i', 'function.ld'])
def test_local_artifact_hash_mutation_fails_closed(fixture, file):
    root, config, _, _, _ = fixture
    ledger = authored_ledger(fixture)
    p = root / ledger['functions'][0]['native']['linked_artifact']
    p.with_name(file).write_bytes(b'corrupt')
    with pytest.raises(ValueError, match='changed'):
        om.load_ledger(config, root, ledger, authenticate_artifacts=True)


def test_genuine_report_slots_keep_bases_separate_and_unknown_data_target_only(fixture):
    root, config, _, _, _ = fixture
    ledger = authored_ledger(fixture)
    _, units = build_report_units(config, root / 'local/report', root, ledger)
    known = [u for u in units if 'base_path' in u]
    assert len(known) == 1 and known[0]['base_path'] != known[0]['target_path']
    assert '/overlay-matching/' in known[0]['base_path']
    assert len([u for u in units if 'base_path' not in u]) == 3
    core = dict(functions=[dict(name='Core', target_size=16, exact=True)], overlay_matching=ledger)
    check_report(report_fixture(fixture), config, core, root)


def test_report_rejects_counter_only_or_guest_unverified_promotion(fixture):
    root, config, _, _, _ = fixture
    ledger = authored_ledger(fixture)
    core = dict(functions=[dict(name='Core', target_size=16, exact=True)], overlay_matching=ledger)
    report = report_fixture(fixture)
    report['units'][1]['measures']['matched_code'] = '8'
    with pytest.raises(ValueError, match='promoted'):
        check_report(report, config, core, root)
    ledger['functions'][0]['guest']['compiled_sha256'] = 'f' * 64
    with pytest.raises(ValueError, match='compiled hash'):
        check_report(report_fixture(fixture), config, core, root)


def test_compile_runner_calls_each_native_and_guest_without_originals(fixture, monkeypatch):
    root, config, _, _, _ = fixture
    expected = authored_ledger(fixture)
    (root / 'analysis/fixture/FIXTURE.OVL').unlink()
    monkeypatch.setattr(om, '_authenticate_tools', lambda *a: None)
    import matching_cache
    monkeypatch.setattr(matching_cache, 'tool_fingerprints', lambda *a: dict(compilers={}))
    calls = []
    def compile_variant(config, unit, fn, variant, build, root, tools, use_cache, scope):
        assert scope['id'] == unit['id']
        calls.append((unit['id'], fn['name'], variant, use_cache))
        return expected['functions'][0][variant]
    monkeypatch.setattr(om, '_compile_variant', compile_variant)
    ledger = om.compile_matching(config, root / 'local/report', root, use_cache=False)
    assert [(c[2], c[3]) for c in calls] == [('native', False), ('guest', False)]
    assert ledger['complete'] and (root / 'local/report/overlay-build.json').is_file()


def test_nonmatching_guest_preserves_failed_ledger_and_stops_report_promotion(fixture, monkeypatch):
    root, config, _, _, _ = fixture
    expected = authored_ledger(fixture)
    monkeypatch.setattr(om, '_authenticate_tools', lambda *a: None)
    import matching_cache
    monkeypatch.setattr(matching_cache, 'tool_fingerprints', lambda *a: dict(compilers={}))
    def compile_variant(config, unit, fn, variant, build, root, tools, use_cache, scope):
        assert scope['id'] == unit['id']
        row = copy.deepcopy(expected['functions'][0][variant])
        row['exact'] = variant == 'native'
        return row
    monkeypatch.setattr(om, '_compile_variant', compile_variant)
    with pytest.raises(ValueError, match='no report promotion'):
        om.compile_matching(config, root / 'local/report', root, use_cache=False)
    assert (root / 'local/report/overlay-build.failed.json').is_file()
    assert not (root / 'local/report/overlay-build.json').is_file()


def test_real_objdiff_reports_exact_slot_unknown_gaps_and_data_independently(fixture):
    root, config, _, _, _ = fixture
    executable = ROOT / 'local/toolchain' / ('objdiff-cli.exe' if os.name == 'nt' else 'objdiff-cli')
    if not executable.is_file():
        pytest.skip('Pinned objdiff CLI not installed; authored metadata tests remain ROM-free')
    toolchain = json.loads((ROOT / 'config/matching_toolchain.json').read_text())
    assert om.file_hash(executable) == toolchain['objdiff']['windows' if os.name == 'nt' else 'linux']['sha256']
    overlay = authored_ledger(fixture)
    build = root / 'local/report'
    scopes, units = build_report_units(config, build, root, overlay)
    for label in ['core-target.elf', 'core-base.elf']:
        write_text_elf(build / label, bytes(16), 0x80010000, 'Core')
    units.insert(0, dict(name='core/Core', target_path='local/report/core-target.elf', base_path='local/report/core-base.elf',
                        metadata=dict(source_path='src/xport', complete=False, progress_categories=['core'])))
    for unit in units:
        for field in ['target_path', 'base_path']:
            if field in unit:
                unit[field] = str((root / unit[field]).resolve())
    from overlay_scopes import progress_categories
    save(build / 'objdiff.json', dict(build_target=False, build_base=False, units=units, progress_categories=progress_categories(scopes)))
    subprocess.run([str(executable), 'report', 'generate', '-p', str(build), '-o', str(build / 'report.json'), '-f', 'json-pretty'], check=True, capture_output=True, text=True)
    report = json.loads((build / 'report.json').read_text())
    check_report(report, config, dict(functions=[dict(name='Core', target_size=16, exact=True)], overlay_matching=overlay), root)
    assert int(report['measures']['matched_code']) == 24
    category = next(c for c in report['categories'] if c['id'] == 'overlay_fixture')
    assert int(category['measures']['matched_code']) == 8
    assert int(category['measures'].get('matched_data', 0)) == 0


def test_ROM_free_bytematch_pins_typed_overlay_ledger_and_lists_actual_exact_names(fixture):
    root, config, _, _, _ = fixture
    from bytematch import prepare, version_scope_provenance, version_matching_provenance
    save(root / 'config/bytematch.json', dict(matching_configs={'Fixture': 'config/ps1_matching.json'}))
    save(root / 'config/recovered_functions.json', dict(functions=[dict(name='Core', retail='0x80010000')]))
    overlay = authored_ledger(fixture)
    directory = root / 'config/progress/Fixture'
    save(directory / 'build.json', dict(version='Fixture', source_digest=source_digest(root), functions=[dict(name='Core', target_size=16, exact=True)], overlay_matching=overlay))
    save(directory / 'report.json', report_fixture(fixture))
    raw = (directory / 'report.json').read_bytes()
    provenance = dict(report_sha256=sha(raw), source_digest=source_digest(root), overlay_scopes=version_scope_provenance('Fixture', root), overlay_matching=version_matching_provenance('Fixture', root))
    save(directory / 'provenance.json', provenance)
    (root / 'analysis/fixture/FIXTURE.OVL').unlink()
    out = prepare('Fixture', root)
    names = {f['name'] for f in json.loads((out / 'functional.json').read_text())['functions']}
    assert names == {'Core', 'OverlayLeaf'}
    provenance['overlay_matching']['compiler_ledger_sha256'] = 'f' * 64
    save(directory / 'provenance.json', provenance)
    with pytest.raises(ValueError, match='compiler provenance changed'):
        prepare('Fixture', root)


@pytest.mark.parametrize('variant', ['native', 'guest'])
def test_compiler_frontend_uses_authored_C_and_writes_independent_actual_artifacts(fixture, monkeypatch, variant):
    """Mock processes only; verify the exact real frontend/linker orchestration."""
    root, config, manifest, _, leaf = fixture
    unit = manifest['versions']['Fixture'][0]
    fn = unit['functions'][0]
    symbol = fn['name'] if variant == 'native' else fn['guest_name']
    commands = []
    def run(command, **kwargs):
        commands.append(command)
        assert kwargs['cwd'] == root
        if command[0] == 'cpp':
            assert '-DSF_PS1_MATCHING' in command and '-nostdinc' in command
            source = root / command[command.index('-o') - 1]
            assert '#include "sf/fixture.h"' in source.read_text()
            (root / command[command.index('-o') + 1]).write_text('/* Authored mock preprocessor output. */')
        elif command[0].endswith('/cc1'):
            (root / command[-1]).write_text('/* Authored mock assembler input. */')
        elif command[0] == 'python3':
            assert command[1] == 'tools/maspsx_adapter.py' and kwargs['stdin'].read()
            (root / command[-1]).write_bytes(b'authored mock object')
        else:
            assert command[0] == 'mipsel-linux-gnu-ld' and command[command.index('-e') + 1] == symbol
            write_text_elf(root / command[command.index('-o') + 1], leaf, int(fn['address'], 16), symbol)
    monkeypatch.setattr(om.subprocess, 'run', run)
    tools = dict(compilers={'gcc-2.7.2-cdk': 'e' * 64})
    scope = next(s for s in load_scopes(config, root) if s['id'] == unit['id'])
    monkeypatch.setattr(om, 'load_scopes', lambda *a, **kw: pytest.fail('variant reloaded the scope catalog'))
    row = om._compile_variant(config, unit, fn, variant, root / 'local/report', root, tools, False, scope)
    assert len(commands) == 4 and row['exact'] and row['compiled_size'] == 8
    assert row['base_artifact'] != row['linked_artifact']
    assert '/overlay-matching/FIXTURE/OverlayLeaf/' + variant + '/' in row['base_artifact']


def test_real_compiler_authentication_rejects_modified_cc1_without_running_it(fixture, monkeypatch):
    """Authored archive contents test hash authentication, not compiler behavior."""
    root, _, _, _, _ = fixture
    import io
    import tarfile
    folder = root / 'local/toolchain/gcc-2.7.2-cdk'
    folder.mkdir(parents=True)
    (folder / 'cc1').write_bytes(b'authored compiler fixture')
    archive = root / 'local/toolchain/gcc-2.7.2-cdk.tar.gz'
    with tarfile.open(archive, 'w:gz') as tar:
        data = b'authored compiler fixture'
        info = tarfile.TarInfo('cc1')
        info.size = len(data)
        tar.addfile(info, io.BytesIO(data))
    pins = dict(compiler_archives={'gcc-2.7.2-cdk': om.file_hash(archive)}, maspsx_commit='b' * 40)
    monkeypatch.setattr(om.subprocess, 'check_output', lambda c, **k: 'b' * 40 if 'rev-parse' in c else '')
    om._authenticate_tools(root, pins)
    (folder / 'cc1').write_bytes(b'changed compiler fixture')
    with pytest.raises(ValueError, match='pinned archive'):
        om._authenticate_tools(root, pins)


def test_overlay_inline_main_data_requires_one_exact_slot(fixture):
    root, config, manifest, _, _ = fixture
    config['main_data_inventory'] = 'config/main_data.json'
    config['functions'][0]['size'] = 8
    config['text_data'] = [dict(name='Color', address='0x80010008', size=4,
                                sha256='e' * 64, evidence='authored fixture')]
    fn = manifest['versions']['Fixture'][0]['functions'][0]
    slot = dict(name='Color', address='0x80010008', size=4, access_width=1)
    fn['global_symbols'] = [slot]
    path = root / 'config/overlay_matching.json'
    save(path, manifest)
    assert om.load_matching(config, root)
    for change in (dict(size=5), dict(name='Other'), dict(address='0x80010009', size=1)):
        fn['global_symbols'] = [dict(slot, **change)]
        save(path, manifest)
        with pytest.raises(ValueError, match='intersects qualified code'):
            om.load_matching(config, root)
    fn['global_symbols'] = []
    fn['external_functions'] = [dict(name='Callee', address='0x80010008')]
    save(path, manifest)
    with pytest.raises(ValueError, match='outside MAIN'):
        om.load_matching(config, root)


def test_overlay_jump_table_is_verified_without_data_credit():
    table = struct.pack('<III', 0x80140000, 0x80140008, 0x80140004)
    data = dict(objects=[dict(bank='Fixture', address='0x80140020', size=16, section='.rdata')])
    slot = dict(address='0x80140024', size=12, target_sha256=sha(table),
                unowned_alignment_pad=dict(bytes=4, reason='Odd entry count'))
    fn = dict(address='0x80140000', size=16, rodata=slot)
    assert om.check_jump_table(slot, 'Fixture', 0x80140000, 0x80140000, 16, data,
                               bytes(36) + table) == (0x80140024, 0x80140030)
    section = dict(name='.rodata', address=0x80140024, size=16, flags=2, data=table + bytes(4))
    proof = om.compiled_table(fn, [section])
    assert proof['exact'] and proof['compiled_sha256'] == sha(table)
    assert proof['target_size'] == 12 and proof['compiled_size'] == 16
    with pytest.raises(ValueError, match='outside its function'):
        om.check_jump_table(slot, 'Fixture', 0x80140000, 0x80140000, 8, data, bytes(36) + table)
    with pytest.raises(ValueError, match='fingerprint'):
        om.check_jump_table(slot, 'Fixture', 0x80140000, 0x80140000, 16, data, bytes(48))
    for wrong in (dict(address='0x80140028'), dict(address='0x80140025'), dict(size=0)):
        with pytest.raises(ValueError):
            om.check_jump_table(dict(slot, **wrong), 'Fixture', 0x80140000, 0x80140000, 16, data)
    with pytest.raises(ValueError, match='single tracked'):
        om.check_jump_table(slot, 'Other', 0x80140000, 0x80140000, 16, data)
    for sections in ([], [section, section], [dict(section, flags=3)], [dict(section, address=0x80140020)],
                     [dict(section, data=table + b'fail')], [dict(section, data=bytes(16))]):
        with pytest.raises(ValueError):
            om.compiled_table(fn, sections)
    with pytest.raises(ValueError, match='silently omit'):
        om.compiled_table({}, [section])


def test_inline_helpers_must_be_pinned_static_inline_definitions(fixture):
    root, config, manifest, _, _ = fixture
    fn = manifest['versions']['Fixture'][0]['functions'][0]
    helper = {}
    for kind, folder, name in [('native', 'recovered', 'Helper'), ('guest', 'xport', 'sf_Helper')]:
        path = root / f'src/{folder}/overlay.c'
        path.write_text(path.read_text() + 'static inline uint32 ' + name + '(uint32 a)\n{\n    return a + 1;\n}\n')
        helper[kind + '_body_sha256'] = sha(om.source_body(root, fn[kind + '_source'], name, 'src/' + folder).encode())
    fn['inline_helpers'] = [dict(name='Helper', **helper)]
    save(root / config['overlay_matching_inventory'], manifest)
    assert om.load_matching(config, root)[0]['functions'][0]['inline_helpers'][0]['name'] == 'Helper'
    assert om.inline_helpers(root, fn, 'guest').startswith('static inline uint32 sf_Helper(')
    for mutate, reason in [(lambda h: h.update(native_body_sha256='f' * 64), 'helper body changed'),
                           (lambda h: h.update(name='OverlayLeaf'), 'Invalid overlay inline helper'),
                           (lambda h: h.update(extra=1), 'Invalid overlay inline helper')]:
        broken = copy.deepcopy(manifest)
        mutate(broken['versions']['Fixture'][0]['functions'][0]['inline_helpers'][0])
        save(root / config['overlay_matching_inventory'], broken)
        with pytest.raises(ValueError, match=reason):
            om.load_matching(config, root)
    # A helper that is not static inline would emit code of its own.
    path = root / 'src/recovered/overlay.c'
    path.write_text(path.read_text().replace('static inline uint32 Helper(', 'uint32 Helper('))
    fn['inline_helpers'][0]['native_body_sha256'] = sha(om.source_body(root, fn['native_source'], 'Helper', 'src/recovered').encode())
    save(root / config['overlay_matching_inventory'], manifest)
    with pytest.raises(ValueError, match='static inline'):
        om.load_matching(config, root)


def test_two_jump_tables_share_one_slot_with_an_interior_alignment_pad():
    # Two 3-entry tables (12 bytes each): gcc aligns the second to 8, leaving one zero word between them.
    first = struct.pack('<III', 0x80140000, 0x80140008, 0x80140004)
    second = struct.pack('<III', 0x8014000C, 0x80140000, 0x80140004)
    owned = first + bytes(4) + second
    data = dict(objects=[dict(bank='Fixture', address='0x80140020', size=48, section='.rdata')])
    pad = dict(offset=12, reason='zero word that 8-aligns the second jump table')
    slot = dict(address='0x80140020', size=28, target_sha256=sha(owned), interior_alignment_pads=[pad],
                unowned_alignment_pad=dict(bytes=4, reason='Odd entry count'))
    fn = dict(address='0x80140000', size=16, rodata=slot)
    original = bytes(32) + owned
    assert om.check_jump_table(slot, 'Fixture', 0x80140000, 0x80140000, 16, data, original) == (0x80140020, 0x8014003C)
    section = dict(name='.rodata', address=0x80140020, size=32, flags=2, data=owned + bytes(4))
    assert om.compiled_table(fn, [section])['exact']
    # Without the declaration the zero word is a jump target outside the function.
    bare = {k: v for k, v in slot.items() if k != 'interior_alignment_pads'}
    with pytest.raises(ValueError, match='outside its function'):
        om.check_jump_table(bare, 'Fixture', 0x80140000, 0x80140000, 16, data, original)
    with pytest.raises(ValueError, match='outside its function'):
        om.compiled_table(dict(fn, rodata=bare), [section])
    # A declared pad must be zero fill in the original and in the compiled section.
    nonzero = first + struct.pack('<I', 0x80140004) + second
    with pytest.raises(ValueError, match='not zero fill'):
        om.check_jump_table(dict(slot, target_sha256=sha(nonzero)), 'Fixture', 0x80140000, 0x80140000, 16, data, bytes(32) + nonzero)
    with pytest.raises(ValueError, match='not zero fill'):
        om.compiled_table(dict(fn, rodata=dict(slot, target_sha256=sha(nonzero))), [dict(section, data=nonzero + bytes(4))])
    for wrong in ([dict(pad, offset=8)], [dict(pad, offset=0)], [dict(pad, offset=24)], [dict(pad, reason='x')],
                  [pad, pad], [], 'pad', [dict(pad, extra=1)]):
        with pytest.raises(ValueError):
            om.check_jump_table(dict(slot, interior_alignment_pads=wrong), 'Fixture', 0x80140000, 0x80140000, 16, data)
