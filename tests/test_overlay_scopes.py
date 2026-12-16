"""Authored scope fixtures protect Code/Data totals and zero unknown credit."""
import copy
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from elf32 import read_elf, write_text_elf
from matching import check_report
from bytematch import prepare, source_digest, version_scope_provenance
from overlay_report_elf import write_scope_elf
from overlay_scopes import (build_report_units, load_scopes, progress_categories,
                            range_units, scope_provenance)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write_json(path, value):
    path.write_text(json.dumps(value), encoding='utf-8')


@pytest.fixture
def fixture(tmp_path):
    for directory in ['src/xport', 'config', 'analysis/fixture', 'local/report']:
        (tmp_path / directory).mkdir(parents=True, exist_ok=True)
    payload = bytes(16) + b'gap?' + b'fixture!'
    scope = dict(id='FIXTURE', category_id='overlay_fixture', name='Fixture overlay',
                 input='analysis/fixture/FIXTURE.OVL', file_size=len(payload), file_sha256=sha(payload),
                 load_address='0x80140000', scope_status='root_reviewed_supported_native_partition',
                 source_path='src/xport',
                 code=[dict(file_offset=0, size=16, sha256=sha(payload[:16]), kind='authored_code')],
                 data=[dict(file_offset=20, size=8, sha256=sha(payload[20:]), kind='authored_data')],
                 unclassified=[dict(file_offset=16, size=4, sha256=sha(payload[16:20]), kind='unknown_gap')])
    (tmp_path / scope['input']).write_bytes(payload)
    store = dict(id='STORE', category_id='overlay_store', name='Store overlay (data only)',
                 input='analysis/fixture/STORE.OVL', file_size=8, file_sha256=sha(b'fixture!'),
                 load_address='0x80140000', scope_status='root_reviewed_supported_native_partition',
                 source_path='src/xport', code=[],
                 data=[dict(file_offset=0, size=8, sha256=sha(b'fixture!'), kind='authored_data')],
                 unclassified=[])
    (tmp_path / store['input']).write_bytes(b'fixture!')
    catalog = dict(schema_version=1, default_category='core', versions={'Fixture': [scope, store]},
                   pending_overlays=[dict(id='overlay_unknown', status='pending_code_data_scope_review')],
                   pending_program_categories=[dict(id='scripts', status='pending_format_review')])
    write_json(tmp_path / 'config/overlay_scopes.json', catalog)
    config = dict(version='Fixture', original_executable_sha256='a' * 64, text_start='0x80010000',
                  text_end_exclusive='0x80010010', text_size=16, function_inventory='config/inventory.json',
                  overlay_scope_inventory='config/overlay_scopes.json',
                  functions=[dict(name='Known', address='0x80010000', size=16)])
    inventory = {key: config[key] for key in ['version', 'original_executable_sha256', 'text_start', 'text_end_exclusive']}
    inventory['entries'] = [dict(name='Known', address='0x80010000')]
    write_json(tmp_path / 'config/inventory.json', inventory)
    ledger = dict(functions=[dict(name='Known', target_size=16, exact=True)])
    return tmp_path, config, catalog, ledger


def measure(code, data, functions, units, matched=0, matched_functions=0):
    return dict(total_code=str(code), total_data=str(data), matched_code=str(matched),
                total_functions=functions, matched_functions=matched_functions, total_units=units)


def authored_report(fixture):
    root, config, _, _ = fixture
    core = dict(name='core/Known', measures=measure(16, 0, 1, 1, 16, 1),
                metadata=dict(source_path='src/xport', complete=False, progress_categories=['core']),
                functions=[dict(name='Known', size='16', fuzzy_match_percent=100)])
    units = [core]
    for unit in range_units(load_scopes(config, root)):
        code = unit['kind'] == 'code'
        units.append(dict(name=unit['name'], measures=measure(unit['size'] if code else 0, 0 if code else unit['size'], int(code), 1),
                          metadata=dict(source_path='src/xport', complete=False, progress_categories=['overlays', unit['category']]),
                          sections=[dict(name='.text' if code else '.data', size=str(unit['size']))],
                          functions=[dict(name=unit['symbol'], size=str(unit['size']), address='0')] if code else []))
    return dict(version=2, measures=measure(32, 16, 2, 4, 16, 1), units=units,
                categories=[dict(id='core', name='Main executable', measures=measure(16, 0, 1, 1, 16, 1)),
                            dict(id='overlays', name='Supported overlays', measures=measure(16, 16, 1, 3)),
                            dict(id='overlay_fixture', name='Fixture overlay', measures=measure(16, 8, 1, 2)),
                            dict(id='overlay_store', name='Store overlay (data only)', measures=measure(0, 8, 0, 1))])


def test_partition_authentication_excludes_gaps_and_pending_categories(fixture):
    root, config, _, _ = fixture
    scopes = load_scopes(config, root, authenticate=True)
    assert [s['id'] for s in scopes] == ['FIXTURE', 'STORE']
    assert progress_categories(scopes) == [dict(id='core', name='Main executable'),
        dict(id='overlays', name='Supported overlays'), dict(id='overlay_fixture', name='Fixture overlay'),
        dict(id='overlay_store', name='Store overlay (data only)')]
    provenance = scope_provenance(config, root)
    assert provenance['original_overlays'][0] == dict(id='FIXTURE', file_sha256=scopes[0]['file_sha256'],
                                                    code_bytes=16, data_bytes=8, excluded_bytes=4)
    # ROM-free validation uses the pinned classifications, not missing originals.
    for p in (root / 'analysis/fixture').iterdir():
        p.unlink()
    assert load_scopes(config, root) == scopes
    with pytest.raises(FileNotFoundError):
        load_scopes(config, root, authenticate=True)


def test_regional_registry_uses_the_same_scope_and_call_site_guards(fixture, monkeypatch):
    import matching
    root, config, catalog, _ = fixture
    (root / 'regional').mkdir()
    write_json(root / 'regional/scopes.json', catalog)
    config['overlay_scope_inventory'] = 'regional/scopes.json'
    assert load_scopes(config, root, authenticate=True) == catalog['versions']['Fixture']
    config['overlay_matching_inventory'] = 'regional/matching.json'
    write_json(root / 'regional/matching.json', dict(schema_version=1, versions=dict(Fixture=[
        dict(id='FIXTURE', functions=[dict(name='BankEntry', address='0x80140004', target_sha256='a' * 64)])])))
    caller = config['functions'][0]
    caller['overlay_calls'] = [dict(name='BankEntry', bank='FIXTURE', call_sites=['0x80010004'])]
    monkeypatch.setattr(matching, 'ROOT', root)
    assert matching.overlay_call_bindings(config, caller) == [('BankEntry', 0x80140004, [0x80010004])]
    jal = (0x0c000000 | (0x80140004 >> 2 & 0x03ffffff)).to_bytes(4, 'little')
    matching.check_overlay_call_sites(config, caller, bytes(4) + jal + bytes(8))
    with pytest.raises(ValueError, match='declared call sites'):
        matching.check_overlay_call_sites(config, caller, bytes(16))
    catalog['versions']['Fixture'][0]['unclassified'][0]['sha256'] = '0' * 64
    write_json(root / 'regional/scopes.json', catalog)
    with pytest.raises(ValueError, match='range fingerprint'):
        load_scopes(config, root, authenticate=True)


@pytest.mark.parametrize('mutate,reason', [
    (lambda c: c['versions']['Fixture'][0]['code'][0].update(size=12), 'partition'),
    (lambda c: c['versions']['Fixture'][0]['data'][0].update(file_offset=12), 'partition'),
    (lambda c: c['versions']['Fixture'][0]['code'][0].update(size=0), 'outside'),
    (lambda c: c['versions']['Fixture'][0]['code'][0].update(size=True), 'integer'),
    (lambda c: c['versions']['Fixture'][0]['code'][0].update(size=15), 'word aligned'),
    (lambda c: c['versions']['Fixture'][0].update(load_address='0x80200000'), 'load range'),
    (lambda c: c['versions']['Fixture'][0]['code'][0].update(address='0x80140004'), 'load plus'),
    (lambda c: c['versions']['Fixture'][0].update(scope_status='pending'), 'Pending'),
    (lambda c: c['versions']['Fixture'][0].update(code=[], data=[], unclassified=[dict(file_offset=0, size=28, sha256='a' * 64, kind='unknown')]), 'empty'),
    (lambda c: c['versions']['Fixture'].append(copy.deepcopy(c['versions']['Fixture'][0])), 'duplicate'),
    (lambda c: c['versions']['Fixture'][0].update(input='../outside.OVL'), 'Unsafe'),
    (lambda c: c['versions']['Fixture'][0].update(source_path='analysis/fixture'), 'source owner'),
    (lambda c: c['pending_overlays'].append(dict(id='overlay_fixture')), 'both pending'),
])
def test_bad_scope_metadata_fails_closed_before_any_object_generation(fixture, mutate, reason):
    root, config, catalog, _ = fixture
    mutate(catalog)
    write_json(root / 'config/overlay_scopes.json', catalog)
    with pytest.raises(ValueError, match=reason):
        load_scopes(config, root)
    assert not list((root / 'local/report').iterdir())


def test_whole_file_and_each_range_hash_are_authenticated(fixture):
    root, config, catalog, _ = fixture
    path = root / catalog['versions']['Fixture'][0]['input']
    data = path.read_bytes()
    path.write_bytes(b'x' + data[1:])
    with pytest.raises(ValueError, match='file fingerprint'):
        build_report_units(config, root / 'local/report', root)


    path.write_bytes(data)
    catalog['versions']['Fixture'][0]['unclassified'][0]['sha256'] = '0' * 64
    write_json(root / 'config/overlay_scopes.json', catalog)
    with pytest.raises(ValueError, match='range fingerprint'):
        build_report_units(config, root / 'local/report', root)


def test_original_objects_cannot_be_generated_outside_local(fixture):
    root, config, _, _ = fixture
    with pytest.raises(ValueError, match='ignored local'):
        build_report_units(config, root / 'public_report', root)


def test_objects_are_target_only_section_relative_and_have_unique_range_symbols(fixture):
    root, config, _, _ = fixture
    scopes, units = build_report_units(config, root / 'local/report', root)
    assert len(units) == 3 and all('base_path' not in unit for unit in units)
    symbols = []
    for unit in units:
        elf = read_elf(root / unit['target_path'])
        assert elf['type'] == 1
        symbol = [s for s in elf['symbols'] if s['name']][0]
        symbols.append(symbol['name'])
        assert symbol['value'] == 0
        section = elf['sections'][symbol['section']]
        assert section['address'] == 0 and section['size'] == symbol['size']
    assert len(symbols) == len(set(symbols))
    assert '__unrecovered_code_range_FIXTURE_0' in symbols
    assert '__unrecovered_data_range_STORE_0' in symbols
    assert sum(s['size'] for s in range_units(scopes)) == 32  # 4-byte gap excluded.


def test_range_object_writer_rejects_unknown_empty_or_overlapping_payloads(tmp_path):
    for segments, bank in [([], 'EMPTY'), ([('.text', 0x80140000, bytes(4), 'code')], '../BANK'),
                           ([('.text', 0x80140000, bytes(8), 'code'), ('.data', 0x80140004, bytes(4), 'data')], 'BANK')]:
        with pytest.raises(ValueError):
            write_scope_elf(tmp_path / 'bad.elf', segments, bank)


def test_report_keeps_core_code_and_overlay_code_data_independent(fixture):
    root, config, _, ledger = fixture
    report = authored_report(fixture)
    check_report(report, config, ledger, root)
    assert report['categories'][0]['measures']['total_code'] == '16'
    assert report['measures']['total_data'] == '16'


@pytest.mark.parametrize('mutate,reason', [
    (lambda r: r['units'].pop(), 'coverage'),
    (lambda r: r['units'][1]['measures'].update(matched_code='16'), 'promoted'),
    (lambda r: r['units'][2]['measures'].update(matched_data='8'), 'promoted'),
    (lambda r: r['units'][1]['functions'][0].update(fuzzy_match_percent=1), 'promoted'),
    (lambda r: r['units'][1]['functions'][0].update(name='OriginalFunction'), 'placeholder'),
    (lambda r: r['units'][1]['metadata'].update(source_path='src'), 'metadata'),
    (lambda r: r['units'][2]['functions'].append(dict(name='Invented', size='8')), 'invent'),
    (lambda r: r['measures'].update(total_code='36'), 'denominator'),
    (lambda r: r['measures'].update(total_data='20'), 'denominator'),
    (lambda r: r['measures'].update(matched_data='8'), 'raw-byte'),
    (lambda r: r['measures'].update(total_functions=20), 'counters'),
    (lambda r: r['categories'].append(dict(id='overlay_pending', name='Fake100', measures={})), 'categories'),
    (lambda r: r['categories'][0]['measures'].update(total_code='0'), 'accounting'),
    (lambda r: r['categories'][1]['measures'].update(matched_code='16'), 'accounting'),
    (lambda r: r['units'][0]['metadata'].update(progress_categories=['overlays']), 'core category'),
])
def test_report_rejects_false_code_data_credit_or_category_totals(fixture, mutate, reason):
    root, config, _, ledger = fixture
    report = authored_report(fixture)
    mutate(report)
    with pytest.raises(ValueError, match=reason):
        check_report(report, config, ledger, root)


def test_legacy_config_without_overlay_field_remains_supported(fixture):
    root, config, _, ledger = fixture
    config = dict(config)
    config.pop('overlay_scope_inventory')
    report = authored_report(fixture)
    report['units'] = report['units'][:1]
    report.pop('categories')
    report['measures'] = measure(16, 0, 1, 1, 16, 1)
    check_report(report, config, ledger, root)
    assert load_scopes(config, root) == []


def test_bytematch_provenance_binds_scopes_without_promoting_range_placeholders(fixture):
    root, config, _, ledger = fixture
    write_json(root / 'config/bytematch.json', dict(matching_configs={'Fixture': 'config/fixture_matching.json'}))
    write_json(root / 'config/fixture_matching.json', config)
    write_json(root / 'config/recovered_functions.json', dict(functions=[dict(name='Known', retail='0x80010000')]))
    report = authored_report(fixture)
    directory = root / 'config/progress/Fixture'
    directory.mkdir(parents=True)
    write_json(directory / 'report.json', report)
    ledger = dict(ledger, version='Fixture', source_digest=source_digest(root))
    write_json(directory / 'build.json', ledger)
    provenance = dict(source_digest=source_digest(root), report_sha256=sha((directory / 'report.json').read_bytes()),
                      overlay_scopes=version_scope_provenance('Fixture', root))
    write_json(directory / 'provenance.json', provenance)
    output = prepare('Fixture', root)
    assert json.loads((output / 'functional.json').read_text()) == dict(functions=[dict(name='Known', confidence='high')])
    provenance['overlay_scopes']['original_overlays'][0]['file_sha256'] = '0' * 64
    write_json(directory / 'provenance.json', provenance)
    with pytest.raises(ValueError, match='Overlay scope provenance'):
        prepare('Fixture', root)


def test_genuine_objdiff_reports_unknown_overlay_code_and_data_as_zero_credit(fixture):
    objdiff = ROOT / 'local/toolchain' / ('objdiff-cli.exe' if os.name == 'nt' else 'objdiff-cli')
    if not objdiff.is_file():
        pytest.skip('Pinned local objdiff CLI is unavailable; no download for this fixture')
    root, config, _, ledger = fixture
    build = root / 'local/report'
    scopes, units = build_report_units(config, build, root)
    for name in ['target', 'base']:
        write_text_elf(build / (name + '.elf'), bytes(16), 0x80010000, 'Known')
    core = dict(name='core/Known', target_path=str(build / 'target.elf'), base_path=str(build / 'base.elf'),
                metadata=dict(source_path='src/xport', complete=False, progress_categories=['core']))
    for unit in units:
        unit['target_path'] = str(root / unit['target_path'])
    write_json(build / 'objdiff.json', dict(build_target=False, build_base=False, units=[core, *units],
                                          progress_categories=progress_categories(scopes)))
    subprocess.run([str(objdiff), 'report', 'generate', '-p', str(build), '-o', str(build / 'report.json'), '-f', 'json-pretty'], check=True)
    report = json.loads((build / 'report.json').read_text())
    check_report(report, config, ledger, root)
    assert int(report['measures']['total_code']) == 32
    assert int(report['measures']['total_data']) == 16
    assert int(report['measures']['matched_code']) == 16
    assert int(report['measures'].get('matched_data', 0)) == 0
