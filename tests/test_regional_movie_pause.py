"""MoviePause108 proof cannot promote SDK context or bypass the independent caller."""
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
    (lambda p: p.update(movie_close_context_sha256='0' * 64), 'canonical source'),
    (lambda p: p['counterparts'][0].update(size=112), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(file_offset=0), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(progress_credit=108), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_graph'].update(unknown_interior_offsets=[4]), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_operand_pairs'].pop(), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_effects'][0].update(result=0), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_effects'][-1].update(result=17), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_effects'][4]['opaque_provider_calls'].reverse(), 'complete original effects'),
    (lambda p: p['counterparts'][0]['caller']['genuine_named_call_offsets'].pop(), 'named MovieClose C caller'),
    (lambda p: p['counterparts'][0]['global_symbols'][0].update(size=8), 'individually decoded operand'),
    (lambda p: p['counterparts'][0]['external_functions'][0].update(address='0x80010000'), 'individually decoded operand'),
    (lambda p: p['counterparts'][0]['sdk_context'].update(code_credit=28), 'false extent/code credit'),
    (lambda p: p['counterparts'][0]['sdk_context'].update(function_extent_certified=True), 'false extent/code credit'),
    (lambda p: p['counterparts'][0]['sdk_context']['original_graph']
     .update(trailing_context_bytes_not_assigned_to_code=0), 'checked32/reachable28'),
    (lambda p: p['counterparts'][0]['main_provider'].update(target_sha256='0' * 64), 'MAIN provider'),
    (lambda p: p['counterparts'][0]['adjacent_contexts'][0]
     .update(function_identity_and_extent_certified=True), 'unsupported identity'),
    (lambda p: p['counterparts'][0]['compiled']['guest'].update(compiled_size=104), 'canonical native/guest'),
])
def test_movie_pause_requires_complete_original_effects_callers_bindings_context_and_C(monkeypatch, mutate, match):
    proof = copy.deepcopy(track.read_json(ROOT / track.PAUSE))
    mutate(proof)
    read = track.read_json
    monkeypatch.setattr(track, 'read_json', lambda path: proof if Path(path) == ROOT / track.PAUSE else read(path))
    with pytest.raises(ValueError, match=match):
        track.tracking()
