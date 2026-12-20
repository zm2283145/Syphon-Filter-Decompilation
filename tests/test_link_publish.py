"""Check published ByteMatch views against the unmodified matching ledgers."""
from pathlib import Path
import json
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from link import pal_evidence as pal, publish
from link.us_evidence import US, REV1


def original(version):
    folder = 'config' if version == US else 'regional'
    return json.loads((ROOT / folder / 'progress' / version / 'report.json').read_bytes())


def test_both_us_views_include_the_original_aligned_sections_without_splitting():
    raw = original(US)
    primary, _ = publish.publish_view(US, raw)
    alias, evidence = publish.publish_view(REV1, raw)
    assert primary == alias and evidence['identity_source'] == US
    assert original(US) == raw
    m = primary['measures']
    assert int(m['complete_code']) == int(m['matched_code']) == 1021384
    assert int(m['complete_data']) == 153656
    assert int(m['matched_data']) == int(m['total_data']) == 153656
    assert m['complete_units'] == m['total_units'] == 3053
    assert {u['name'] for u in primary['units']} == {u['name'] for u in raw['units']}
    assert sorted(evidence['linked_alignment'].values()) == [8, 8, 14, 14]
    core = next(c['measures'] for c in primary['categories'] if c['id'] == 'core')
    assert int(core['complete_data']) == 99192
    assert int(core['complete_code']) == 817724


def test_no_partial_link_credit_for_changed_inventory():
    raw = original(US)
    raw['units'][0]['name'] += '_changed'
    with pytest.raises(ValueError, match='inventory'):
        publish.publish_view(US, raw)


def test_truncated_input_section_cannot_receive_link_credit(monkeypatch):
    raw = original(US)
    spans = publish.us.linked_spans(US)
    spans['main_data/libgte_rsin_tbl'] = [(0, 2050)]
    monkeypatch.setattr(publish.us, 'linked_spans', lambda version: spans)
    with pytest.raises(ValueError, match='Incomplete US unit'):
        publish.publish_view(US, raw)


@pytest.mark.parametrize('version', pal.PAL)
def test_region_preserves_all_code_and_accounts_for_all_initialized_gaps(version):
    raw = original(version)
    result, summary = publish.publish_view(version, raw)
    m = result['measures']
    for field in ('matched_code', 'total_code', 'matched_functions', 'total_functions'):
        assert m[field] == raw['measures'][field]
    assert int(m['complete_code']) == summary['linked_unit_bytes']
    assert summary['linked_unit_bytes'] < summary['code']
    assert int(m['matched_data']) == int(m['complete_data']) == summary['data']
    assert int(m['total_data']) > summary['data']
    data = next(c['measures'] for c in result['categories'] if c['id'] == 'main_data')
    assert data['total_data'] == m['total_data']
    for name, (lo, hi) in pal.initialized_ranges(version).items():
        group = [u for u in result['units'] if 'main_data' in u['metadata']['progress_categories']
                 and u['sections'][0]['name'] == name]
        assert sum(int(u['measures']['total_data']) for u in group) == hi-lo
        for unit in group:
            if not unit['metadata']['complete']:
                assert int(unit['measures']['matched_data']) == 0
    for unit in result['units']:
        if unit['metadata']['complete']:
            assert 'overlays' not in unit['metadata']['progress_categories']


def test_japan_does_not_inherit_unproven_link_coverage():
    version = 'SLPS_022.16_MAIN'
    raw = original(version)
    result, summary = publish.publish_view(version, raw)
    assert not summary
    assert result['measures']['matched_code'] == raw['measures']['matched_code']
    assert int(result['measures']['complete_code']) == int(result['measures']['total_data']) == 0
    assert not any(u['metadata']['complete'] for u in result['units'])
