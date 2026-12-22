"""Whole-file overlay differences must never imply regional native-code credit."""
import copy
import importlib.util
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('regional_overlay_tracking', ROOT / 'regional/overlays/track.py')
overlays = importlib.util.module_from_spec(spec)
spec.loader.exec_module(overlays)


def test_published_inventory_tracks_every_region_bank_and_us_file_alias_separately():
    result = overlays.tracking()
    assert overlays.read_json(ROOT / overlays.OUTPUT) == result
    assert {r['build'] for r in result['regions']} == {'ntsc-j', 'pal-e', 'pal-f', 'pal-g', 'pal-i', 'pal-s'}
    assert all(r['overlay_count'] == 18 and r['file_relations'] == {'changed_file': 18} for r in result['regions'])
    assert all(g['versions'] == ['retail-1.0', 'retail-1.1', 'ntsc-u-v1.1-new'] for g in result['us_file_alias_groups'])
    assert len(result['us_file_alias_groups']) == 18
    for region in result['regions']:
        italian = region['build'] == 'pal-i'
        added = 1400 if italian else 0
        assert region['qualified_data_scopes'] == region['qualified_padding_scopes'] == []
        assert [(s['bank'], s['name'], s['size']) for s in region['qualified_code_scopes']] == [
            ('INIT', 'InitClearRecords', 68), ('INIT', 'ObjectMakeMinimumBox', 188), ('INIT', 'ObjectMakeMaximumBox', 188),
            ('MOVIE', 'MovieSetDoubleDecodeBuffers', 36), ('MOVIE', 'MovieSetStreamBufferNumSectors', 16),
            ('MOVIE', 'MovieOpen', 596), ('MOVIE', 'MovieClose', 92), ('MOVIE', 'MoviePause', 108),
            ('MOVIE', 'MovieOutCallback', 284)] + (
                [('INIT', 'LevelLoadData', 280), ('CHOPPER', 'ChopperTargeting', 1120)] if italian else [])
        assert region['data_differences'] is region['padding_differences'] is None
        assert region['code_differences']['verified_identical_bytes'] + region['code_differences']['verified_different_bytes'] == 1576 + added
        assert 0 < region['code_differences']['verified_different_bytes'] <= 1132 + added
        assert len(region['exact_c_counterparts']) == 9 + 2 * italian
        assert sum(f['unmapped_file_bytes'] for f in region['files']) + 1576 + added == region['total_file_bytes']
        banks = ('BIN/INIT.OVL', 'BIN/MOVIE.OVL') + (('BIN/CHOPPER.OVL',) if italian else ())
        assert all(f['scope_status'] == ('partial_native_code_scope' if f['path'] in banks else 'unmapped')
                   and f['file_aliases'] == [] for f in region['files'])
        for file in region['files']:
            observation = file['byte_observations']
            assert observation['same_offset_equal_bytes'] + observation['same_offset_different_bytes'] + observation['target_only_tail_bytes'] == file['size']
    assert {s['bank'] for s in result['distinct_qualified_code_contents']} == {'INIT', 'MOVIE', 'CHOPPER'}
    assert sum(len(s['regional_instances']) for s in result['distinct_qualified_code_contents']) == 56
    assert result['independently_exact_counterpart_bytes'] == 10856
    assert result['matched_code_bytes_added'] == 10856
    assert result['matched_data_bytes_added'] == result['unique_reconstructed_bytes_added'] == 0


@pytest.mark.parametrize('mutate,reason', [
    (lambda p: p['entries'][1]['row']['compiled']['guest'].update(exact=False), 'canonical native/guest'),
    (lambda p: p['entries'][1]['row'].update(file_offset=0), 'fingerprinted root'),
    (lambda p: p['original_loader_effects']['cases'][0].update(loaded_bank_bytes_verified=False), 'loader paths'),
    (lambda p: p['original_loader_effects']['cases'][1].update(overlay_provider_success=True), 'loader paths'),
    (lambda p: p['original_loader_effects']['cases'][0]['actual_original_memcpy_arguments'][0].__setitem__(0, 0x80140000), 'loader paths'),
    (lambda p: p['guarded_MAIN_caller'].update(target='0x80140000'), 'MAIN call'),
])
def test_italian_chopper_credit_rejects_wrong_banks_incomplete_C_and_unloaded_paths(monkeypatch, mutate, reason):
    proof = copy.deepcopy(overlays.read_json(ROOT / overlays.LOS))
    mutate(proof)
    original = overlays.read_json
    monkeypatch.setattr(overlays, 'read_json', lambda path: proof if Path(path) == ROOT / overlays.LOS else original(path))
    with pytest.raises(ValueError, match=reason):
        overlays.tracking()


def fixture_inventory():
    raw = b'authored overlay fixture, not original game code'
    row = dict(path='BIN/FIXTURE.OVL', size=len(raw), sha256=overlays.sha(raw),
               inventory_hash_checked=True, inventory_size_checked=True)
    inventory = dict(schema_version=1, baseline='retail-1.0',
                     versions=[dict(id='retail-1.0', overlay_count=1, overlay_total_file_bytes=len(raw), files=[row])],
                     content_classes=[dict(path=row['path'], distinct_contents=1,
                                           groups=[dict(size=len(raw), sha256=row['sha256'], versions=['retail-1.0'])])],
                     pairwise_counts=[])
    return inventory, raw


def test_authentication_requires_whole_original_set_and_rejects_mismatch(tmp_path):
    inventory, raw = fixture_inventory()
    with pytest.raises(FileNotFoundError):
        overlays.authenticate('retail-1.0', tmp_path, inventory)
    original = tmp_path / 'BIN/FIXTURE.OVL'
    original.parent.mkdir()
    original.write_bytes(raw)
    assert overlays.authenticate('retail-1.0', tmp_path, inventory) == 1
    original.write_bytes(raw[:-1] + b'!')
    with pytest.raises(ValueError, match='fingerprint mismatch'):
        overlays.authenticate('retail-1.0', tmp_path, inventory)
    with pytest.raises(ValueError, match='Unknown overlay input build'):
        overlays.authenticate('unknown', tmp_path, inventory)


@pytest.mark.parametrize('mutate,match', [
    (lambda i: i['versions'][0]['files'].append(copy.deepcopy(i['versions'][0]['files'][0])), 'Invalid'),
    (lambda i: i['versions'][0]['files'][0].update(path='../outside.OVL'), 'Invalid'),
    (lambda i: i['versions'][0]['files'][0].update(inventory_hash_checked=False), 'Invalid'),
    (lambda i: i['versions'][0].update(overlay_total_file_bytes=1), 'totals'),
    (lambda i: i['content_classes'][0].update(distinct_contents=2), 'content classes'),
    (lambda i: i.update(pairwise_counts=[dict(left='a', right='b', counts={})]), 'pairwise'),
])
def test_inventory_rejects_stale_counts_aliases_and_unsafe_records(mutate, match):
    inventory, _ = fixture_inventory()
    mutate(inventory)
    with pytest.raises(ValueError, match=match):
        overlays.inventory_files(inventory)


def test_file_identity_does_not_ignore_size_or_create_native_scope():
    inventory, raw = fixture_inventory()
    altered = copy.deepcopy(inventory['versions'][0])
    altered.update(id='second', overlay_total_file_bytes=len(raw) + 1)
    altered['files'][0]['size'] += 1
    inventory['versions'].append(altered)
    inventory['content_classes'][0].update(
        distinct_contents=2,
        groups=inventory['content_classes'][0]['groups'] + [
            dict(size=len(raw) + 1, sha256=overlays.sha(raw), versions=['second'])])
    inventory['pairwise_counts'] = [dict(left='retail-1.0', right='second', counts={'changed': 1})]
    assert len(overlays.inventory_files(inventory)) == 2
    inventory['pairwise_counts'][0]['counts'] = {'identical': 1}
    with pytest.raises(ValueError, match='pairwise'):
        overlays.inventory_files(inventory)


def test_duplicate_json_keys_are_rejected(tmp_path):
    path = tmp_path / 'inventory.json'
    path.write_text('{"schema_version": 1, "schema_version": 2}', encoding='utf-8')
    with pytest.raises(ValueError, match='Duplicate'):
        overlays.read_json(path)


@pytest.mark.parametrize('mutate,match', [
    (lambda e: e['file_comparisons'].pop(), 'omit'),
    (lambda e: e['file_comparisons'][0].update(same_offset_different_bytes=-1), 'observations'),
    (lambda e: e['counterparts'][0].update(load_address='0x80100000'), 'native overlay scope'),
    (lambda e: e['counterparts'][0]['compiled']['native'].update(compiled_size=64), 'compiler proof'),
    (lambda e: e['counterparts'][0]['compiled']['guest'].update(exact=False), 'compiler proof'),
    (lambda e: e['counterparts'][0].update(progress_credit=68), 'native overlay scope'),
])
def test_tracking_rejects_missing_raw_evidence_or_false_whole_C_and_progress_claims(monkeypatch, mutate, match):
    evidence = copy.deepcopy(overlays.read_json(ROOT / overlays.EVIDENCE))
    mutate(evidence)
    original = overlays.read_json
    monkeypatch.setattr(overlays, 'read_json',
                        lambda path: evidence if Path(path) == ROOT / overlays.EVIDENCE else original(path))
    with pytest.raises(ValueError, match=match):
        overlays.tracking()


def overlap_clear_records(evidence):
    row = evidence['additional_counterparts'][0]
    original = evidence['counterparts'][0]
    row.update(file_offset=original['file_offset'], address=original['address'])
    for anchor in row['complete_caller_anchors']:
        anchor['genuine_jal_target'] = row['address']


@pytest.mark.parametrize('mutate,match', [
    (lambda e: e['additional_counterparts'].pop(), 'omits'),
    (lambda e: e['additional_counterparts'][0]['compiled']['guest'].update(exact=False), 'compiler proof'),
    (lambda e: e['additional_counterparts'][0]['complete_caller_anchors'][0].update(genuine_jal_target='0x80100000'), 'caller'),
    (overlap_clear_records, 'overlap'),
    (lambda e: e['additional_functions'][0].update(size=184), 'dependency-free'),
])
def test_additional_overlay_credit_requires_complete_nonoverlapping_roots_and_genuine_callers(monkeypatch, mutate, match):
    evidence = copy.deepcopy(overlays.read_json(ROOT / overlays.EVIDENCE))
    mutate(evidence)
    original = overlays.read_json
    monkeypatch.setattr(overlays, 'read_json',
                        lambda path: evidence if Path(path) == ROOT / overlays.EVIDENCE else original(path))
    with pytest.raises(ValueError, match=match):
        overlays.tracking()


@pytest.mark.parametrize('mutate,match', [
    (lambda e: e['counterparts'].pop(), 'omits'),
    (lambda e: e['counterparts'].append(copy.deepcopy(e['counterparts'][0])), 'Duplicate'),
    (lambda e: e['counterparts'][0].update(load_address='0x80100000'), 'closed boundary'),
    (lambda e: e['counterparts'][0]['global_symbols'][0].update(size=8), 'RAM word'),
    (lambda e: e['counterparts'][0]['caller'].update(genuine_jal='0x80010000'), 'caller transfer'),
    (lambda e: e['counterparts'][0]['compiled']['guest'].update(exact=False), 'canonical native/guest'),
    (lambda e: e['counterparts'][0].update(aligned_equal_code_bytes=36, aligned_different_code_bytes=1), 'closed boundary'),
    (lambda e: e['counterparts'][0].update(normalized_sha256='0' * 64), 'closed boundary'),
])
def test_movie_credit_requires_each_native_route_word_view_and_complete_unchanged_C(monkeypatch, mutate, match):
    evidence = copy.deepcopy(overlays.read_json(ROOT / overlays.MOVIE))
    mutate(evidence)
    original = overlays.read_json
    monkeypatch.setattr(overlays, 'read_json',
                        lambda path: evidence if Path(path) == ROOT / overlays.MOVIE else original(path))
    with pytest.raises(ValueError, match=match):
        overlays.tracking()


@pytest.mark.parametrize('mutate,match', [
    (lambda e: e['counterparts'].pop(), 'omits'),
    (lambda e: e['counterparts'].append(copy.deepcopy(e['counterparts'][0])), 'Duplicate'),
    (lambda e: e.update(movie_context_sha256='0' * 64), 'original MOVIE context'),
    (lambda e: e['counterparts'][0].update(size=20), 'closed return'),
    (lambda e: e['counterparts'][0].update(file_offset=0), 'closed return'),
    (lambda e: e['counterparts'][0].update(complete_delay_slot=False), 'closed return'),
    (lambda e: e['counterparts'][0].update(original_effect_cases=0), 'closed return'),
    (lambda e: e['counterparts'][0].update(progress_credit=16), 'closed return'),
    (lambda e: e['counterparts'][0]['caller'].update(genuine_jal='0x80010000'), 'named C caller'),
    (lambda e: e['counterparts'][0].update(decoded_minimum_word_address='0x80100001'), 'RAM word'),
    (lambda e: e['counterparts'][0]['compiled']['guest'].update(exact=False), 'canonical native/guest'),
    (lambda e: e['counterparts'][0]['compiled']['native']['profile'].update(defines=['-DSF_PS1_MATCHING']),
     'canonical native/guest'),
    (lambda e: e['counterparts'][0]['compiled']['native'].update(linked_artifact_sha256='0'),
     'canonical native/guest'),
])
def test_sector_credit_rejects_stale_routes_open_roots_and_incomplete_C(monkeypatch, mutate, match):
    evidence = copy.deepcopy(overlays.read_json(ROOT / overlays.SECTOR))
    mutate(evidence)
    original = overlays.read_json
    monkeypatch.setattr(overlays, 'read_json',
                        lambda path: evidence if Path(path) == ROOT / overlays.SECTOR else original(path))
    with pytest.raises(ValueError, match=match):
        overlays.tracking()


def test_native_reference_normalization_preserves_branch_and_non_address_constants():
    import struct
    spec = importlib.util.spec_from_file_location('regional_overlay_proof', ROOT / 'regional/overlays/prove_init.py')
    proof = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(proof)
    # Authored ISA fixtures: a RAM address pair, a conditional branch, a scalar constant.
    def fixture(low=0x1000, branch=1, constant=7):
        return struct.pack('<4I', (15 << 26) | (4 << 16) | 0x8010,
                           (9 << 26) | (4 << 21) | (4 << 16) | low,
                           (4 << 26) | (4 << 21) | branch, (9 << 26) | (2 << 16) | constant)
    normalize = lambda data: proof.context(data, 0x80020000, 0x80010000, 0x80100000)[0]
    assert normalize(fixture()) == normalize(fixture(low=0x2000))
    assert normalize(fixture()) != normalize(fixture(branch=2))
    assert normalize(fixture()) != normalize(fixture(constant=8))
    jump = lambda target: struct.pack('<3I', (2 << 26) | ((target >> 2) & 0x3ffffff), 0, 0)
    edges = lambda data: proof.internal_jumps(proof.context(data, 0x80020000, 0x80010000, 0x80100000)[1], 0x80020000)
    assert edges(jump(0x80020004)) != edges(jump(0x80020008))


JAPAN = (524, 192092)  # matched overlay routines and bytes


def report_fixture():
    import sys
    sys.path.insert(0, str(ROOT / 'regional/tools'))
    import regional_lib
    import report_regional
    version = next(v for v in regional_lib.load_versions() if v['build'] == 'ntsc-j')
    report = overlays.read_json(ROOT / 'regional/progress' / version['version'] / 'report.json')
    report['units'] = [u for u in report['units'] if not u['name'].startswith('overlays/')]
    report['categories'] = [c for c in report['categories'] if c['id'] == 'core']
    report['measures'] = copy.deepcopy(report['categories'][0]['measures'])
    spec = report_regional.overlays.scope(version)
    size = sum(e['row']['size'] for e in spec['entries'])
    waiting = spec['uncredited']
    for category in report_regional.overlays.categories(spec):
        included = spec['entries'] if category['id'] == 'overlays' else [
            e for e in spec['entries'] if category['id'] == 'overlay_' + e['bank'].lower()]
        unmatched = [f for f in waiting if category['id'] in ('overlays', 'overlay_' + f['bank'].lower())]
        subtotal = sum(e['row']['size'] for e in included)
        report['categories'].append(dict(category, measures=dict(
            total_code=str(subtotal + sum(f['size'] for f in unmatched)), matched_code=str(subtotal),
            total_functions=len(included) + len(unmatched), matched_functions=len(included))))
    for entry in spec['entries']:
        row = entry['row']
        measures = dict(total_code=str(row['size']), matched_code=str(row['size']), total_functions=1, matched_functions=1)
        report['units'].append(dict(
            name='overlays/' + entry['bank'] + '/' + row['name'], measures=measures, sections=[dict(name='.text', size=str(row['size']))],
            functions=[dict(name=row['name'], size=str(row['size']), fuzzy_match_percent=100)],
            metadata=dict(source_path=entry['function']['native_source'], progress_categories=['overlays', 'overlay_' + entry['bank'].lower()])))
    for f in waiting:
        report['units'].append(dict(
            name='overlays/' + f['bank'] + '/' + f['name'], measures=dict(total_code=str(f['size']), total_functions=1),
            sections=[dict(name='.text', size=str(f['size']))], functions=[dict(name=f['name'], size=str(f['size']))],
            metadata=dict(source_path='src/xport', progress_categories=['overlays', 'overlay_' + f['bank'].lower()])))
    for key, amount in (('total_code', size + sum(f['size'] for f in waiting)), ('matched_code', size)):
        report['measures'][key] = str(int(report['measures'][key]) + amount)
    return report_regional, regional_lib, version, report


def test_canonical_overlay_summary_preserves_core_and_labels_the_unknown_remainder():
    reporter, library, version, report = report_fixture()
    ledger = library.ledger_for(version)
    result = reporter.summary(version, report, ledger)
    assert result['main_matched_bytes'] == (sum(f['size'] for f in ledger['functions'])
                                            + sum(r['size'] for r in library.sdk_functions(version, ledger)))
    assert (result['overlay_matched_bytes'], result['overlay_code_bytes']) == (JAPAN[1], 192092)
    assert (result['overlay_matched_functions'], result['overlay_functions']) == (JAPAN[0], 524)
    assert result['overlay_unmapped_file_bytes'] == 332736 - 192092  # every listed routine is mapped, matched or not
    assert result['overlay_unknown_data_and_padding'] is True
    alias = next(v for v in library.load_versions() if v.get('identity_alias_of'))
    with pytest.raises(ValueError, match='Unqualified regional overlay'):
        reporter.overlays.check(alias, report)


def test_an_unmatched_overlay_routine_cannot_carry_credit(monkeypatch):
    # Every Japanese routine is matched, so one is held back here to keep the rule tested.
    import sys
    sys.path.insert(0, str(ROOT / 'regional/tools'))
    import report_regional
    real = report_regional.overlays.scope

    def held_back(version):
        spec = real(version)
        last = spec['entries'][-1]
        row = last['row']
        waiting = dict(bank=last['bank'], name=row['name'], size=row['size'])
        return dict(spec, entries=spec['entries'][:-1], uncredited=[*spec['uncredited'], waiting])

    monkeypatch.setattr(report_regional.overlays, 'scope', held_back)
    reporter, _, version, report = report_fixture()
    reporter.overlays.check(version, report)
    report['units'][-1]['measures'].update(matched_code='4')
    with pytest.raises(ValueError, match='carries credit'):
        reporter.overlays.check(version, report)

def matched_unit(report):
    return next(u for u in report['units'] if u['name'].startswith('overlays/') and 'matched_code' in u['measures'])


@pytest.mark.parametrize('mutate,match', [
    (lambda r: r['categories'][1]['measures'].update(total_code='69'), 'denominator'),
    (lambda r: r['categories'][-1]['measures'].update(total_code='480'), 'denominator'),
    (lambda r: matched_unit(r)['measures'].update(matched_functions=2), 'denominator'),
    (lambda r: matched_unit(r)['functions'][0].update(fuzzy_match_percent=99), 'false overlay'),
    (lambda r: matched_unit(r)['sections'][0].update(size='72'), 'false overlay'),
    (lambda r: r['units'].append(copy.deepcopy(r['units'][-1])), 'scope differs'),
    (lambda r: r['measures'].update(matched_code='1'), 'global totals'),
])
def test_canonical_report_rejects_extra_scope_or_invented_overlay_credit(mutate, match):
    reporter, library, version, report = report_fixture()
    mutate(report)
    with pytest.raises(ValueError, match=match):
        reporter.summary(version, report, library.ledger_for(version))
