"""ROM-free PAL joint evidence validation and coverage tests."""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from link import pal_evidence as pal


def evidence():
    return json.loads((ROOT / 'link/pal.json').read_bytes())['versions'][pal.PAL[0]]['evidence']


@pytest.mark.parametrize('version', pal.PAL)
def test_only_whole_matched_core_units(version):
    report = json.loads((ROOT / 'regional/progress' / version / 'report.json').read_bytes())
    units = {u['name']: u for u in report['units']}
    complete = pal.linked_units(version)
    stats = pal.link_stats(version)
    assert isinstance(complete, frozenset) and len(complete) == stats['linked_units']
    assert stats['functions'] == len(complete) + stats['assembly_functions'] + stats['sdk_functions']
    size = 0
    for name in complete:
        unit = units[name]
        function, = unit['functions']
        assert name == 'core/' + function['name']
        assert int(unit['measures']['total_code']) == int(unit['measures']['matched_code']) == int(function['size'])
        size += int(function['size'])
    assert size == stats['linked_unit_bytes'] == stats['code'] - stats['assembly_bytes'] - stats['sdk_bytes']


@pytest.mark.parametrize('version', pal.PAL)
def test_scoped_initializers(version):
    rows = pal.initialized_data(version)
    assert sum(r['size'] for r in rows) == pal.link_stats(version)['data']
    assert all(a['address'] + a['size'] <= b['address'] for a, b in zip(rows, rows[1:]))
    assert all((ROOT / r['source_path']).is_file() and r['section'] in {'.data', '.rdata', '.sdata'} for r in rows)
    sources = {r['name']: r['source_path'] for r in rows}
    assert pal.REGIONAL_SOURCES.items() <= sources.items()
    table, = (r for r in rows if r['name'] == 'ratan_tbl')
    assert table['size'] == 1025 * 2


def test_unsupported_build_has_no_regional_link_claim(tmp_path):
    for version in ('SLPS_022.16_MAIN', 'SCUS_942.40_REV1_MAIN'):
        assert pal.linked_units(version, tmp_path) == frozenset()
        assert pal.initialized_data(version, tmp_path) == ()
        assert pal.link_stats(version, tmp_path) == {}


def test_changed_snapshot_rejected(tmp_path):
    document = json.loads((ROOT / 'link/pal.json').read_bytes())
    document['versions'][pal.PAL[0]]['evidence']['units'].pop()
    (tmp_path / 'link').mkdir()
    (tmp_path / 'link/pal.json').write_text(json.dumps(document), encoding='utf-8')
    with pytest.raises(ValueError, match='Changed PAL link evidence'):
        pal.linked_units(pal.PAL[0], tmp_path)


@pytest.mark.parametrize('error', ['duplicate', 'sdk', 'stats', 'inputs'])
def test_bad_link_claim_rejected(error):
    entry = evidence()
    if error == 'duplicate':
        entry['units'].append(entry['units'][-1])
    elif error == 'sdk':
        entry['units'] = sorted(entry['units'][1:] + ['core/EnterCriticalSection'])
    elif error == 'stats':
        entry['stats']['code'] += 4
    else:
        entry['inputs_sha256'] = '0' * 64
    with pytest.raises(ValueError, match='unverified PAL unit|Inconsistent PAL link totals|Stale PAL link inputs'):
        pal._check(ROOT, pal.PAL[0], entry)


@pytest.mark.parametrize('error', ['overlap', 'padding', 'code', 'bss', 'fingerprint'])
def test_bad_initializer_rejected(error):
    entry = evidence()
    rows = entry['initialized']
    if error == 'overlap':
        rows[1][1] = rows[0][1]
    elif error == 'padding':
        next(r for r in rows if r[0] == 'ratan_tbl')[2] += 14
    elif error == 'code':
        rows[0][1] = 0x80014ddc
    elif error == 'bss':
        rows[-1][1] = entry['initialized_range'][1]
    else:
        rows[0][3] = 'invalid'
    with pytest.raises(ValueError, match='initialized'):
        pal._check(ROOT, pal.PAL[0], entry)
