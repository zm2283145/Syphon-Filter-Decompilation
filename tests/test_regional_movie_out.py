"""Callback credit requires real registration, ordered effects and declared-forced C."""
import copy
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/overlays')]
import track


@pytest.mark.parametrize('mutate,match', [
    (lambda p: p['counterparts'].pop(), 'omits'),
    (lambda p: p['counterparts'].append(copy.deepcopy(p['counterparts'][0])), 'Duplicate'),
    (lambda p: p.update(movie_open_context_sha256='0' * 64), 'canonical declared-forced'),
    (lambda p: p['baseline']['function'].update(forced_match=[]), 'canonical declared-forced'),
    (lambda p: p['baseline']['source_effects'][0]['opaque_provider_calls'].reverse(), 'ordered effects'),
    (lambda p: p['baseline']['source_registration'].update(
        actual_returned_DMA_setter_installed_in_original_null_table4=False), 'registration'),
    (lambda p: p['baseline']['source_registration'].update(
        dispatch_scope='hardware interrupt delivered'), 'no-hardware scope'),
    (lambda p: p['counterparts'][0].update(size=280), 'registered284 scope'),
    (lambda p: p['counterparts'][0].update(progress_credit=284), 'registered284 scope'),
    (lambda p: p['counterparts'][0].update(declared_forced_constraints=[]), 'forced classification'),
    (lambda p: p['counterparts'][0]['original_effects'][-1]['final_minimum_state'].update(
        sf_movie_out_index='00000000'), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_registration']['registration_cases'].pop(), 'complete original effects'),
    (lambda p: p['counterparts'][0]['caller']['callback_named_relocations'].pop(), 'named MovieOpen'),
    (lambda p: p['counterparts'][0]['caller'].update(provider_named_JAL_offsets=[]), 'named MovieOpen'),
    (lambda p: p['counterparts'][0]['original_operand_pairs'].pop(), 'decoded operands'),
    (lambda p: p['counterparts'][0]['global_symbols'][0].update(size=8), 'minimum RAM/provider'),
    (lambda p: p['counterparts'][0]['external_functions'][0].update(address='0x80010000'), 'minimum RAM/provider'),
    (lambda p: p['counterparts'][0]['registration_contexts'].pop(), 'context omitted'),
    (lambda p: p['counterparts'][0]['registration_contexts'][3].update(code_credit=216), 'false extent/code'),
    (lambda p: p['counterparts'][0]['registration_contexts'][6].update(function_extent_certified=True), 'false extent/code'),
    (lambda p: p['counterparts'][0]['registration_contexts'][5]['original_operand_pairs'].pop(), 'decoded operands'),
    (lambda p: p['counterparts'][0].update(initial_DMA_slot=1), 'null-table initialization'),
    (lambda p: p['counterparts'][0].update(dispatch_pointer_address='0x80010000'), 'null-table initialization'),
    (lambda p: p['counterparts'][0]['provider_contexts'][0].update(code_credit=16), 'opaque provider'),
    (lambda p: p['counterparts'][0]['adjacent_contexts'][0].update(
        function_identity_and_extent_certified=True), 'adjacent context'),
    (lambda p: p['counterparts'][0]['compiled']['guest'].update(compiled_size=280), 'canonical native/guest'),
])
def test_callback_rejects_missing_registration_false_hardware_scope_and_incomplete_C(monkeypatch, mutate, match):
    proof = copy.deepcopy(track.read_json(ROOT / track.OUT))
    mutate(proof)
    read = track.read_json
    monkeypatch.setattr(track, 'read_json', lambda path: proof if Path(path) == ROOT / track.OUT else read(path))
    with pytest.raises(ValueError, match=match):
        track.tracking()
