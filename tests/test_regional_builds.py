"""Regional builds are tracked in regional/, decoupled from the US provenance digest."""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'regional/tools'))
import matching
import regional_lib
import report_regional

VERSIONS = regional_lib.load_versions()
IDS = [v['version'] for v in VERSIONS]


def test_registry_lists_every_regional_build_once_and_keeps_us_separate():
    registry = json.loads((ROOT / 'config/bytematch.json').read_text())
    assert registry['regional_registry'] == 'regional/versions.json'
    assert set(registry['matching_configs']) == {'SCUS_942.40_MAIN'}
    assert set(IDS) | {'SCUS_942.40_MAIN'} == set(registry['versions'])
    workflow = (ROOT / '.github/workflows/source-checks.yml').read_text()
    regional_job = workflow[workflow.index('\n  regional:'):]
    assert 'continue-on-error: true' in regional_job
    for version in IDS:
        assert f'- {version}\n' in regional_job
        assert f'version: {version}\n' not in workflow[:workflow.index('\n  regional:')]


@pytest.mark.parametrize('version', VERSIONS, ids=IDS)
def test_ledger_rows_are_tracked_c_inside_scope_with_exact_spans(version):
    ledger = regional_lib.ledger_for(version)
    bodies = matching.source_bodies()
    config = regional_lib.matching_config(version, ledger)
    assert config['text_size'] == int(config['text_end_exclusive'], 16) - int(config['text_start'], 16)
    for row in ledger['functions']:
        assert bodies[row['name']][0] == row['source_path'] and row['source_path'].startswith('src/')
    slots = {s['name']: s for s in matching.function_spans(config)}
    for row in ledger['functions']:
        assert slots[row['name']]['address'] == int(row['address'], 16)
        assert slots[row['name']]['size'] == row['size']
    assert sum(s['size'] for s in matching.coverage(config)) == config['text_size'] - sum(a['size'] for a in config['embedded_assets'])
    assert ledger['verified_functions'] == len(ledger['functions'])
    assert ledger['verified_bytes'] == sum(f['size'] for f in ledger['functions'])
    regional_lib.defines(version)
    matching.linker_script(config, int(ledger['functions'][0]['address'], 16))


@pytest.mark.parametrize('version', IDS)
def test_regional_digest_reads_only_regional_inputs(version):
    # US source/config/tool changes must not alter a regional report's provenance.
    for path in regional_lib.digest_inputs(version):
        assert path.resolve().is_relative_to((ROOT / 'regional').resolve()) and path.is_file()
    assert not (ROOT / 'regional').resolve().is_relative_to((ROOT / 'config').resolve())

@pytest.mark.parametrize('version', VERSIONS, ids=IDS)
def test_committed_report_provenance_matches_regional_inputs(version):
    folder = regional_lib.PROGRESS / version['version']
    if not (folder / 'report.json').exists():
        pytest.skip('No regional report committed yet')
    raw = (folder / 'report.json').read_bytes().replace(b'\r\n', b'\n')
    assert json.loads((folder / 'provenance.json').read_text()) == report_regional.provenance(version, raw)
    ledger = regional_lib.ledger_for(version)
    assert report_regional.summary(version, json.loads(raw), ledger) == json.loads((folder / 'build.json').read_text())


def test_regional_switches_are_named_only():
    with pytest.raises(ValueError, match='regional preprocessor'):
        regional_lib.defines({'preprocessor_define': 'SF_VERSION_TYPO'})
    assert regional_lib.defines({'preprocessor_define': None}) == ['-DSF_PS1_MATCHING']

@pytest.mark.parametrize('flag', [
    '--absolute-externs=', '--absolute-externs=bad/name',
    '--absolute-externs=a,,b', '--absolute-externs=1name',
])
def test_regional_builder_rejects_invalid_absolute_symbol_names(monkeypatch, flag):
    import copy
    import match_regional

    version = VERSIONS[0]
    ledger = copy.deepcopy(regional_lib.ledger_for(version))
    ledger['functions'][0]['assembler_flags'] = [flag]
    monkeypatch.setattr(match_regional, 'ledger_for', lambda _: ledger)
    monkeypatch.setattr(match_regional, 'tool_fingerprints', lambda *args: {})
    with pytest.raises(ValueError, match='Unsupported matching assembler flag'):
        match_regional.build_version(version, {})
