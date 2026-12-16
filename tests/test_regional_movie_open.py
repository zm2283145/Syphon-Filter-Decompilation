"""MovieOpen proof must not turn opaque providers or partial windows into credit."""
import copy
import json
import struct
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/overlays')]
from movie_context import closure, compare_context
import track


@pytest.mark.parametrize('words,reason', [
    ([5 << 21 | 8, 0], 'indirect_non_return_transfer'),
    ([4 << 26 | 20, 0, 31 << 21 | 8, 0], 'edge_outside_checked_window'),
    ([2 << 26 | (0x80030000 >> 2 & 0x3ffffff), 0], 'external_tail'),
    ([31 << 21 | 8], 'missing_delay_slot'),
    ([31 << 21 | 8, 31 << 21 | 8], 'control_transfer_in_delay_slot'),
    ([20 << 26, 0], 'unsupported_branch_or_exception'),
    ([12, 0], 'unsupported_branch_or_exception'),
])
def test_original_context_rejects_unknown_or_open_control_paths(words, reason):
    graph = closure(struct.pack('<' + 'I' * len(words), *words), 0x80020000)
    assert not graph['original_reachable_paths_closed']
    if reason == 'external_tail':
        assert graph['external_tail_transfers']
    else:
        assert reason in {r['kind'] for r in graph['unknown_transfers']}


def test_returned_sdk_window_keeps_trailing_context_unassigned():
    graph = closure(struct.pack('<3I', 31 << 21 | 8, 0, 0), 0x80020000)
    assert graph['original_reachable_paths_closed']
    assert graph['checked_reachable_end_exclusive'] == 8
    assert graph['trailing_context_bytes_not_assigned_to_code'] == 4


def signed_division_window():
    return [4 << 21 | 5 << 16 | 26, 5 << 26 | 5 << 21 | 2, 0, 7 << 16 | 13,
            9 << 26 | 1 << 16 | 0xffff, 5 << 26 | 5 << 21 | 1 << 16 | 4,
            15 << 26 | 1 << 16 | 0x8000, 5 << 26 | 4 << 21 | 1 << 16 | 2,
            0, 6 << 16 | 13, 2 << 11 | 18, 31 << 21 | 8, 0]


@pytest.mark.parametrize('operation,kind', [(18, 'quotient'), (16, 'remainder')])
def test_exact_compiler_division_exceptions_require_opt_in_and_remain_explicit(operation, kind):
    words = signed_division_window()
    words[10] = 2 << 11 | operation
    data = struct.pack('<13I', *words)
    assert not closure(data, 0x80020000)['original_reachable_paths_closed']
    graph = closure(data, 0x80020000, compiler_division_guards=True)
    assert graph['original_reachable_paths_closed'] and not graph['unknown_interior_offsets']
    assert graph['checked_reachable_end_exclusive'] == len(data)
    assert graph['return_offsets'] == [44]
    assert graph['exception_exits'] == [
        dict(offset=12, division_offset=0, break_code=7, kind='division_by_zero'),
        dict(offset=36, division_offset=0, break_code=6, kind='signed_division_overflow')]
    assert graph['compiler_signed_division_guards'][0]['result_offset'] == 40
    assert graph['compiler_signed_division_guards'][0]['result_operation'] == kind


@pytest.mark.parametrize('index,replacement', [
    (1, 5 << 26 | 5 << 21 | 3),
    (2, 1),
    (3, 8 << 16 | 13),
    (4, 9 << 26 | 1 << 16 | 0xfffe),
    (5, 5 << 26 | 5 << 21 | 1 << 16 | 3),
    (6, 15 << 26 | 1 << 16 | 0x7fff),
    (7, 5 << 26 | 6 << 21 | 1 << 16 | 2),
    (8, 9 << 26 | 2 << 16),
    (9, 5 << 16 | 13),
    (10, 2 << 11 | 17),
])
def test_incomplete_or_changed_compiler_division_guard_is_not_accepted(index, replacement):
    words = signed_division_window()
    words[index] = replacement
    graph = closure(struct.pack('<13I', *words), 0x80020000, compiler_division_guards=True)
    assert not graph['original_reachable_paths_closed']
    assert 'unsupported_branch_or_exception' in {r['kind'] for r in graph['unknown_transfers']}


@pytest.mark.parametrize('instruction,kind', [
    (12, 'exception'), (7 << 16 | 13, 'exception'), (20 << 26, 'branch')])
def test_division_opt_in_does_not_hide_unrelated_exceptions_or_unsupported_delays(instruction, kind):
    for words, reason in (([instruction, 31 << 21 | 8, 0], 'unsupported_branch_or_exception'),
                          ([31 << 21 | 8, instruction], f'unsupported_{kind}_in_delay_slot')):
        graph = closure(struct.pack('<' + 'I' * len(words), *words), 0x80020000,
                        compiler_division_guards=True)
        assert not graph['original_reachable_paths_closed']
        assert reason in {r['kind'] for r in graph['unknown_transfers']}


def test_recognized_division_guard_does_not_certify_an_additional_break():
    words = signed_division_window()
    words.insert(11, 7 << 16 | 13)
    graph = closure(struct.pack('<14I', *words), 0x80020000, compiler_division_guards=True)
    assert not graph['original_reachable_paths_closed']
    assert [exit['offset'] for exit in graph['exception_exits']] == [12, 36]
    assert dict(kind='unsupported_branch_or_exception', offset=44) in graph['unknown_transfers']


def test_indexed_signed_low_address_is_decoded_without_masking_constants():
    def fixture(high, low, constant=7):
        return struct.pack('<6I', 15 << 26 | 8 << 16 | high,
                           8 << 21 | 4 << 16 | 8 << 11 | 33,
                           33 << 26 | 8 << 21 | 2 << 16 | low,
                           9 << 26 | 3 << 16 | constant, 31 << 21 | 8, 0)
    source = fixture(0x8010, 0x9000)
    target = fixture(0x8011, 0x9100)
    _, refs = compare_context(source, 0x80020000, 0x80100000, target, 0x80021000, 0x80100000)
    assert refs == [dict(offset=8, kind='indexed_absolute', source_address='0x800f9000', target_address='0x80109100')]
    with pytest.raises(ValueError, match='beyond decoded'):
        compare_context(source, 0x80020000, 0x80100000, fixture(0x8011, 0x9100, 8), 0x80021000, 0x80100000)


@pytest.mark.parametrize('mutate,match', [
    (lambda p: p['counterparts'].pop(), 'omits'),
    (lambda p: p['counterparts'].append(copy.deepcopy(p['counterparts'][0])), 'Duplicate'),
    (lambda p: p.update(sector_context_sha256='0' * 64), 'canonical source'),
    (lambda p: p['counterparts'][0].update(size=600), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(file_offset=0), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(progress_credit=596), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(normalized_sha256='0' * 64), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_graph'].update(unknown_interior_offsets=[4]), 'complete original effects'),
    (lambda p: p['counterparts'][0]['caller'].update(genuine_jal='0x80010000'), 'named C caller'),
    (lambda p: p['counterparts'][0]['global_symbols'][0].update(size=8), 'RAM views'),
    (lambda p: p['counterparts'][0]['global_symbols'][0].update(address='0x80100000'), 'decoded source operand'),
    (lambda p: p['counterparts'][0]['callee_contexts'][0].update(code_credit=1), 'false code credit'),
    (lambda p: p['counterparts'][0]['callee_contexts'].pop(), 'provider binding'),
    (lambda p: next(c for c in p['counterparts'][0]['callee_contexts'] if c['kind'] == 'opaque_SDK_context')
     .update(function_extent_certified=True), 'SDK context'),
    (lambda p: p['counterparts'][0]['compiled']['guest'].update(compiled_size=592), 'canonical native/guest'),
    (lambda p: p['counterparts'][0]['compiled']['native']['profile'].update(defines=['-DSF_PS1_MATCHING']),
     'canonical native/guest'),
])
def test_movie_open_requires_whole_root_bindings_original_effects_and_complete_C(monkeypatch, mutate, match):
    proof = copy.deepcopy(track.read_json(ROOT / track.OPEN))
    mutate(proof)
    original = track.read_json
    monkeypatch.setattr(track, 'read_json', lambda path: proof if Path(path) == ROOT / track.OPEN else original(path))
    with pytest.raises(ValueError, match=match):
        track.tracking()


def test_main_binding_address_hex_case_does_not_change_identity(monkeypatch):
    expected = track.tracking()['matched_code_bytes_added']
    proof = copy.deepcopy(track.read_json(ROOT / track.OPEN))
    for row in proof['counterparts']:
        for provider in row['callee_contexts']:
            if provider['kind'] == 'existing_MAIN_binding':
                provider['address'] = '0x' + provider['address'][2:].upper()
    original = track.read_json
    monkeypatch.setattr(track, 'read_json', lambda path: proof if Path(path) == ROOT / track.OPEN else original(path))
    assert expected > 0
    assert track.tracking()['matched_code_bytes_added'] == expected


@pytest.mark.parametrize('missing', [False, True])
def test_verified_report_exports_each_qualified_overlay_not_just_first(monkeypatch, tmp_path, missing):
    sys.path.insert(0, str(ROOT / 'regional/tools'))
    import report_regional
    version = dict(version='test')
    folder = tmp_path / 'progress/test'
    folder.mkdir(parents=True)
    (folder / 'report.json').write_text('{}\n')
    monkeypatch.setattr(report_regional, 'ROOT', tmp_path)
    monkeypatch.setattr(report_regional, 'PROGRESS', tmp_path / 'progress')
    monkeypatch.setattr(report_regional, 'BUILD', tmp_path / 'build')
    monkeypatch.setattr(report_regional, 'read_json', lambda path: dict(
        functions=[dict(name='CoreExact', compiled_sha256='a', exact=True)])
        if Path(path) == tmp_path / 'build/test/build.json' else {})
    monkeypatch.setattr(report_regional, 'provenance', lambda *args: {})
    monkeypatch.setattr(report_regional, 'ledger_for', lambda *args: dict(
        functions=[dict(name='CoreExact', target_sha256='a')]))
    monkeypatch.setattr(report_regional, 'summary', lambda *args: dict(main_matched_bytes=4, main_code_bytes=4))
    read = report_regional.read_json
    monkeypatch.setattr(report_regional, 'read_json', lambda path: dict(main_matched_bytes=4, main_code_bytes=4)
                        if Path(path) == folder / 'build.json' else read(path))
    monkeypatch.setattr(report_regional, 'validate_report', lambda *args:
                        {'CoreExact', 'InitClearRecords'} if missing else
                        {'CoreExact', 'InitClearRecords', 'MovieOpen', 'UnqualifiedProvider'})
    monkeypatch.setattr(report_regional.overlays, 'rebuild', lambda *args: None)
    monkeypatch.setattr(report_regional.overlays, 'rebuilt', lambda *args: None)
    monkeypatch.setattr(report_regional.overlays, 'scope', lambda *args: dict(
        row=dict(name='InitClearRecords'), entries=[dict(row=dict(name=name))
                                                  for name in ('InitClearRecords', 'MovieOpen')]))
    if missing:
        with pytest.raises(ValueError, match='lacks its report function: MovieOpen'):
            report_regional.verify(version)
    else:
        out = report_regional.verify(version)
        assert json.loads((out / 'functional.json').read_text()) == dict(functions=[
            dict(name=name, confidence='high') for name in ('CoreExact', 'InitClearRecords', 'MovieOpen')])
