"""ROM-free checks for the reviewed US switched-image evidence."""
import json
from pathlib import Path
import sys

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from link import us_evidence as evidence


def test_whole_units_share_the_us_identity_and_verified_section_alignment():
    whole = evidence.linked_units(evidence.US)
    spans = evidence.linked_spans(evidence.REV1)
    assert 'core/main' in whole
    assert 'overlays/MENU/code_0/MenuMapUpdatePlayerArrow' in whole
    assert len(whole) == len(spans) == 3053
    assert sum(n for parts in spans.values() for _, n in parts) == 1175040
    assert spans['main_data/libgte_rsin_tbl'] == [(0, 2064)]
    assert spans['main_data/libgte_ratan_tbl'] == [(0, 2064)]
    assert spans['main_data/libspu_rev_startaddr'] == [(0, 48)]
    assert spans['main_data/libspu_rev_param'] == [(0, 688)]


def test_no_scope_transfer_to_other_regions(tmp_path):
    for version in ('SCES_019.13_MAIN', 'SLPS_022.16_MAIN', 'SCUS_942.40'):
        assert evidence.linked_units(version, tmp_path) == frozenset()
        assert evidence.linked_spans(version, tmp_path) == {}


def test_switched_banks_do_not_share_coverage():
    rows = {'a': ('MENU', 10, 8), 'b': ('TITLE', 10, 8)}
    intervals = {'MENU': [(10, 18)], 'TITLE': [(10, 12), (14, 18)]}
    assert evidence._spans(rows, intervals) == {'a': [(0, 8)], 'b': [(0, 2), (4, 4)]}
    with pytest.raises(ValueError, match='Overlapping'):
        evidence._spans(dict(rows, duplicate=rows['a']), intervals)
    with pytest.raises(ValueError, match='partition'):
        evidence._spans(rows, dict(intervals, MENU=[(10, 19)]))


def test_reject_changed_alias_even_if_executable_matches(monkeypatch):
    config = evidence.read_config()
    scopes = evidence.load_scopes(config)
    revision = [dict(row) for row in scopes]
    revision[0]['file_sha256'] = '0' * 64
    monkeypatch.setattr(evidence, 'load_scopes', lambda *args: revision)
    with pytest.raises(ValueError, match='identity mismatch'):
        evidence._identity(config, scopes, evidence.ROOT)


def test_reject_unverified_ranges_and_stale_inputs(tmp_path, monkeypatch):
    inventory = evidence._catalog(evidence.ROOT)
    monkeypatch.setattr(evidence, '_catalog', lambda root: inventory)
    path = tmp_path / 'link/us.json'
    path.parent.mkdir()
    original = (evidence.ROOT / 'link/us.json').read_text()
    for mutate in [
        lambda d: d['ranges']['MAIN'][0].__setitem__(1, '0x800FFFFF'),
        lambda d: d['ranges'].pop('MENU'),
        lambda d: d['versions'].pop(evidence.REV1),
        lambda d: d['versions'][evidence.US].update(banks_sha256='0' * 64),
        lambda d: d['linked_alignment'].pop('rsin_tbl'),
        lambda d: d.update(units_sha256='0' * 64),
        lambda d: d.update(targets_sha256='0' * 64),
        lambda d: d.update(image_sha256='0' * 64),
        lambda d: d.update(schema_version=True),
    ]:
        altered = json.loads(original)
        mutate(altered)
        path.write_text(json.dumps(altered))
        with pytest.raises(ValueError, match='stale or invalid'):
            evidence.linked_units(evidence.US, tmp_path)
    path.write_text('{"image":"bogus",' + original[1:])
    with pytest.raises(ValueError, match='Duplicate'):
        evidence.linked_spans(evidence.REV1, tmp_path)


def test_cached_coverage_is_insufficient(tmp_path, monkeypatch):
    import audit_native_link

    def no_disc(*args):
        raise ValueError('private release missing')

    monkeypatch.setattr(audit_native_link, 'retail_inputs', no_disc)
    (tmp_path / 'coverage.json').write_text('{"images":90}')
    with pytest.raises(ValueError, match='private release missing'):
        evidence.generate(tmp_path)
