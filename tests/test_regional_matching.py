"""Regional builds must isolate artifacts and certify their own C matches."""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import matching
from bytematch import prepare, source_digest
from test_bytematch import example
from embedded_assets import core_code_size


def test_versions_have_independent_linked_objects_and_keep_default_workspace():
    baseline = matching.build_directory({'version': 'SCUS_942.40_MAIN'})
    japan = matching.build_directory({'version': 'SLPS_022.16_MAIN'})
    pal = matching.build_directory({'version': 'SCES_019.10_MAIN'})
    assert baseline == matching.BUILD
    assert len({baseline / 'Example/function.elf', japan / 'Example/function.elf', pal / 'Example/function.elf'}) == 3


def test_registry_versions_have_complete_independent_scope_and_shared_source():
    from matching_versions import requests
    registry = json.loads((ROOT / 'config/bytematch.json').read_text())
    expected = {'SCUS_942.40_MAIN', 'SCUS_942.40_REV1_MAIN', 'SLPS_022.16_MAIN',
                'SCES_019.10_MAIN', 'SCES_019.11_MAIN', 'SCES_019.12_MAIN',
                'SCES_019.13_MAIN', 'SCES_019.14_MAIN'}
    assert expected <= set(registry['versions'])
    bodies = matching.source_bodies()
    workflow = (ROOT / '.github/workflows/source-checks.yml').read_text()
    hashes = {}
    for version, path, _ in requests():
        config = matching.load_config(ROOT / path)
        assert f'version: {version}\n' in workflow
        assert f'config: {path}\n' in workflow
        assert config['text_size'] > 900000  # unknown code remains in scope
        # Hand-written assembly routines (src/asm/*.s) have no C body.
        assert set(f['name'] for f in config['functions'] if not f.get('asm_source')) <= bodies.keys()
        slots = matching.function_spans(config)
        assert len(slots) > 1500  # avoid the original misleading coarse census
        assert sum(s['size'] for s in slots) == core_code_size(config)
        assert sum(s['size'] for s in matching.coverage(config)) == core_code_size(config)
        matching.preprocessor_defines(config)
        hashes[version] = config['original_executable_sha256']
    # Regional builds are tracked by regional/ (tests/test_regional_builds.py).
    regional = {v['version'] for v in json.loads((ROOT / registry['regional_registry']).read_text())['versions']}
    assert set(hashes) | regional == set(registry['versions'])
    assert not set(hashes) & regional


@pytest.mark.parametrize('defines', ['SF_VERSION_NTSC_J', ['-DVALUE=1'], ['SF_VERSION_NTSC_J=1'], ['SF_VERSION_NTSC_J', 'SF_VERSION_NTSC_J'], [[]], [None], ['SF_VERSION_TYPO'], ['SF_VERSION_NTSC_J', 'SF_VERSION_PAL_E']])
def test_regional_switches_cannot_inject_addresses_or_compiler_flags(defines):
    with pytest.raises(ValueError, match='regional preprocessor'):
        matching.preprocessor_defines({'preprocessor_defines': defines})


def test_regional_switches_preserve_shared_matching_mode():
    assert matching.preprocessor_defines({'preprocessor_defines': ['SF_VERSION_NTSC_J']}) == ['-DSF_PS1_MATCHING', '-DSF_VERSION_NTSC_J']


@pytest.mark.parametrize('version', ['..', '../other', '/absolute', None])
def test_configuration_version_cannot_escape_build_directory(tmp_path, monkeypatch, version):
    monkeypatch.setattr(matching, 'ROOT', tmp_path)
    path = tmp_path / 'config/version.json'
    path.parent.mkdir()
    path.write_text(json.dumps({'version': version}))
    with pytest.raises(ValueError, match='version identifier'):
        matching.load_config(path)


def test_regional_functional_list_requires_that_versions_own_exact_ledger(tmp_path):
    import hashlib
    report = example(tmp_path)
    version = 'SLPS_022.16_MAIN'
    directory = tmp_path / 'config/progress' / version
    directory.mkdir(parents=True)
    (tmp_path / 'config/recovered_functions.json').write_text(json.dumps({'functions': [{'name': 'Example', 'retail': '0x80010000'}]}))
    (tmp_path / 'config/bytematch.json').write_text(json.dumps({'matching_configs': {version: 'config/versions/jp.json'}}))
    config = {'version': version, 'original_executable_sha256': 'fixture', 'text_start': '0x80010000',
              'text_end_exclusive': '0x80010020', 'text_size': 32, 'function_inventory': 'config/inventory.json',
              'functions': [{'name': 'Example', 'address': '0x80010000', 'size': 32}]}
    (tmp_path / 'config/versions').mkdir()
    (tmp_path / 'config/versions/jp.json').write_text(json.dumps(config))
    inventory = {k: config[k] for k in ['version', 'original_executable_sha256', 'text_start', 'text_end_exclusive']}
    inventory['entries'] = [{'address': '0x80010000', 'name': 'Example'}]
    (tmp_path / 'config/inventory.json').write_text(json.dumps(inventory))
    report['measures'].update(total_functions=1, matched_functions=0)
    raw = json.dumps(report).encode()
    (directory / 'report.json').write_bytes(raw)
    digest = source_digest(tmp_path)
    ledger = {'version': version, 'source_digest': digest, 'functions': [{'name': 'Example', 'target_size': 32, 'exact': False}]}
    (directory / 'build.json').write_text(json.dumps(ledger))
    (directory / 'provenance.json').write_text(json.dumps({'report_sha256': hashlib.sha256(raw).hexdigest(), 'source_digest': digest}))
    out = prepare(version, tmp_path)
    assert json.loads((out / 'functional.json').read_text()) == {'functions': []}
    ledger['functions'][0]['exact'] = True
    (directory / 'build.json').write_text(json.dumps(ledger))
    # Exact functional credit requires the report and this version's rebuilt
    # ledger to agree, not merely a name shared with the US report.
    with pytest.raises(ValueError, match='matching totals'):
        prepare(version, tmp_path)
    report['measures'].update(matched_code=32, matched_functions=1)
    report['units'][0]['functions'][0]['fuzzy_match_percent'] = 100
    raw = json.dumps(report).encode()
    (directory / 'report.json').write_bytes(raw)
    (directory / 'provenance.json').write_text(json.dumps({'report_sha256': hashlib.sha256(raw).hexdigest(), 'source_digest': digest}))
    prepare(version, tmp_path)
    assert json.loads((out / 'functional.json').read_text())['functions'][0]['name'] == 'Example'
    ledger['version'] = 'SCUS_942.40_MAIN'
    (directory / 'build.json').write_text(json.dumps(ledger))
    with pytest.raises(ValueError, match='different version'):
        prepare(version, tmp_path)
