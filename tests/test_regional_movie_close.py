"""A closed MovieClose root must not credit opaque callees or adjacent windows."""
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
    (lambda p: p.update(movie_open_context_sha256='0' * 64), 'canonical source'),
    (lambda p: p['counterparts'][0].update(size=96), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(address='0x80130000'), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(file_offset=0), 'complete original effects'),
    (lambda p: p['counterparts'][0].update(progress_credit=92), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_graph'].update(unknown_interior_offsets=[4]), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_effects'][-1].update(result=17), 'complete original effects'),
    (lambda p: p['counterparts'][0]['original_effects'][2]['opaque_provider_calls'].reverse(), 'complete original effects'),
    (lambda p: p['counterparts'][0]['caller']['genuine_named_call_offsets'].pop(), 'named MovieOpen C caller'),
    (lambda p: p['counterparts'][0]['global_symbols'][0].update(size=4), 'decoded source operand'),
    (lambda p: p['counterparts'][0]['external_functions'][0].update(address='0x80130000'), 'decoded source operand'),
    (lambda p: p['counterparts'][0]['callee_contexts'].pop(), 'contexts are incomplete'),
    (lambda p: p['counterparts'][0]['callee_contexts'][0].update(code_credit=108), 'false code credit'),
    (lambda p: p['counterparts'][0]['callee_contexts'][0].update(function_extent_certified=True), 'function extent'),
    (lambda p: p['counterparts'][0]['callee_contexts'][2].update(target_sha256='0' * 64), 'already-proven MovieOpen'),
    (lambda p: p['counterparts'][0]['adjacent_contexts'][0].update(function_identity_and_extent_certified=True),
     'unsupported identity'),
    (lambda p: p['counterparts'][0]['compiled']['guest'].update(compiled_size=88), 'canonical native/guest'),
    (lambda p: p['counterparts'][0]['compiled']['native']['profile'].update(defines=['-DSF_PS1_MATCHING']),
     'canonical native/guest'),
])
def test_movie_close_requires_independent_original_callers_effects_bindings_and_whole_C(monkeypatch, mutate, match):
    proof = copy.deepcopy(track.read_json(ROOT / track.CLOSE))
    mutate(proof)
    read = track.read_json
    monkeypatch.setattr(track, 'read_json', lambda path: proof if Path(path) == ROOT / track.CLOSE else read(path))
    with pytest.raises(ValueError, match=match):
        track.tracking()
