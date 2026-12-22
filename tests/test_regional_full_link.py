"""Whole-release links: bound to the matched lists, complete, and clear about what they cover."""
import copy
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from link import full_evidence, publish

VERSIONS = list(json.loads((ROOT / full_evidence.PATH).read_bytes())['versions'])
version = pytest.mark.parametrize('version', VERSIONS)


@version
def test_every_matched_byte_is_linked_once(version):
    record = full_evidence.load(version)
    stats = full_evidence.stats(record)
    build = json.loads((ROOT / 'regional/progress' / version / 'build.json').read_bytes())
    assert stats['main_linked_code'] == build['main_matched_bytes'] == build['main_code_bytes']
    assert stats['overlay_linked_code'] == build['overlay_matched_bytes'] == build['overlay_code_bytes']
    assert stats['main_linked_data'] == build['main_data_matched_bytes'] + full_evidence.inline_data(version)
    assert stats['overlay_linked_data'] == build['overlay_data_matched_bytes']
    assert len(record['whole_files']) == 17 and 'TCACHE' not in record['whole_files']


@version
def test_supplied_game_files_are_in_no_total(version):
    record = full_evidence.load(version)
    assert record['banks']['MAIN']['media'] == [1, 157800]
    assert sum(v[1] for k, v in record['banks']['MAIN'].items() if k not in ('media', 'storage', 'library_data')) == sum(
        full_evidence.expected(version)['MAIN'].values())
    assert 'TCACHE.OVL' in full_evidence.COVERS['left_out']
    named = record['banks']['MOVIE'].get('library_data')
    assert named == ([1, 16] if version == 'SLPS_022.16_MAIN' else None)
    whole = record['whole_executable']
    assert whole['supplied_game_data'] == 157800 + 186652 + 258688
    assert whole['linked'] == sum(full_evidence.expected(version)['MAIN'].values())


@version
def test_references_between_overlays_have_one_proven_owner(version):
    record = full_evidence.load(version)
    assert sorted(record['numbers'].values()) == ['0x0', '0x80000000', '0x80000001', '0x80000002', '0x8000000c']
    found = record['overlay_references']
    assert found['owners']['level initializer'] == 21 and sorted(found['slots']) == ['slot_init', 'slot_level', 'slot_low']


def test_an_address_alone_does_not_choose_an_overlay():
    sys.path[:0] = [str(ROOT / d) for d in ('regional/tools', 'tools', 'link')]
    import full_link
    owners = full_link.Owners()
    item = full_link.Input('MAIN', 'Caller', 'code', 0x80010000, b'')
    maps = {'MAIN': full_link.Map([])}
    for bank, name in (('PARK', 'First'), ('CAVE', 'Second')):
        maps[bank] = full_link.Map([full_link.Input(bank, name, 'code', 0x80147000, bytes(16))])
    assert owners.choose(item, 'Second', 0x80147000, maps, 0, 4) == ('CAVE', 'own name')
    with pytest.raises(ValueError, match='no single owner'):
        owners.choose(item, 'UnknownName', 0x80147000, maps, 0, 4)

@pytest.mark.parametrize('damage,match', [
    (lambda r: r.update(inputs_sha256='0' * 64), 'Stale'),
    (lambda r: r.update(elf_sha256='x'), 'fingerprint'),
    (lambda r: r['banks']['MAIN']['code'].__setitem__(1, 4), 'every matched byte'),
    (lambda r: r['banks'].pop('TITLE'), 'every matched byte'),
    (lambda r: r['whole_executable'].update(sha256='0' * 64), 'whole executable'),
    (lambda r: r['whole_executable'].update(linked=r['whole_executable']['linked'] + 157800,
                                            supplied_game_data=r['whole_executable']['supplied_game_data'] - 157800), 'whole executable'),
])
def test_changed_evidence_is_rejected(monkeypatch, damage, match):
    read = full_evidence._read

    def changed(path):
        doc = read(path)
        if str(path).endswith('regional_full.json'):
            doc = copy.deepcopy(doc)
            damage(doc['versions'][VERSIONS[0]])
        return doc
    monkeypatch.setattr(full_evidence, '_read', changed)
    with pytest.raises(ValueError, match=match):
        full_evidence.load(VERSIONS[0])


@version
def test_published_view_marks_the_whole_report_linked(version):
    raw = json.loads((ROOT / 'regional/progress' / version / 'report.json').read_bytes())
    report, summary = publish.publish_view(version, raw)
    m = report['measures']
    assert m['complete_code'] == m['total_code'] and m['complete_data'] == m['total_data']
    assert summary['covers'] == full_evidence.COVERS


def test_an_unmatched_unit_cannot_be_published_as_linked():
    raw = json.loads((ROOT / 'regional/progress' / VERSIONS[0] / 'report.json').read_bytes())
    unit = next(u for u in raw['units'] if int(u['measures'].get('matched_code', 0)))
    unit['measures']['matched_code'] = '0'
    with pytest.raises(ValueError, match='Unmatched unit'):
        publish.publish_view(VERSIONS[0], raw)
