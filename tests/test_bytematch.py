import hashlib
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from bytematch import functional_list, prepare, source_digest, validate_report


def example(root):
    (root / 'src').mkdir()
    (root / 'src/example.c').write_text('int Example(void) { return 0; }\n')
    return {'version': 3, 'measures': {'total_code': 32, 'matched_code': 0},
            'units': [{'name': 'game/example', 'metadata': {'source_path': 'src/example.c'},
                       'functions': [{'name': 'Example', 'size': 32}]}]}


def test_missing_report_generates_no_fake_progress(tmp_path):
    assert prepare('SCUS_942.40', tmp_path) is None
    assert not (tmp_path / 'local').exists()


def test_report_requires_real_totals_and_local_source_paths(tmp_path):
    report = example(tmp_path)
    assert validate_report(report, tmp_path) == {'Example'}
    report['measures']['matched_code'] = 33
    with pytest.raises(ValueError, match='totals'):
        validate_report(report, tmp_path)
    report['measures']['matched_code'] = 0
    report['units'][0]['metadata']['source_path'] = '../outside.c'
    with pytest.raises(ValueError, match='inside'):
        validate_report(report, tmp_path)


def test_reports_reject_embedded_code_payloads(tmp_path):
    report = example(tmp_path)
    report['units'][0]['instructions'] = ['authored fixture']
    with pytest.raises(ValueError, match='payloads'):
        validate_report(report, tmp_path)


def test_functional_names_follow_actual_report_symbols():
    manifest = {'functions': [{'name': 'Example', 'retail': '0x80010000'}, {'name': 'Absent', 'retail': '0x80010020'}]}
    assert functional_list(manifest, {'Example'}) == {'functions': [{'name': 'Example', 'confidence': 'high'}]}
    assert functional_list(manifest, {'sf_Example'})['functions'][0]['name'] == 'sf_Example'


def test_stale_source_report_is_rejected(tmp_path):
    report = example(tmp_path)
    directory = tmp_path / 'config/progress/SCUS_942.40'
    directory.mkdir(parents=True)
    (tmp_path / 'config/recovered_functions.json').write_text(json.dumps({'functions': [{'name': 'Example', 'retail': '0x80010000'}]}))
    raw = json.dumps(report).encode()
    (directory / 'report.json').write_bytes(raw)
    (directory / 'provenance.json').write_text(json.dumps({'report_sha256': hashlib.sha256(raw).hexdigest(), 'source_digest': source_digest(tmp_path)}))
    out = prepare('SCUS_942.40', tmp_path)
    assert json.loads((out / 'functional.json').read_text())['functions'][0]['name'] == 'Example'
    (tmp_path / 'src/example.c').write_text('int Example(void) { return 1; }\n')
    with pytest.raises(ValueError, match='Source changed'):
        prepare('SCUS_942.40', tmp_path)
