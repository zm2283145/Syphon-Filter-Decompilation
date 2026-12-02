"""Authored metadata/bytes only; no game images or private reservations."""
import json
from pathlib import Path
import random
import sys

import pytest

ROOT = next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0, str(ROOT/'tools'))
from matching_reservations import (
    Reservation, ReservationIndex, authenticate_input, resolve_legacy, resolve_reference, sha256,
)


@pytest.fixture
def inputs(tmp_path):
    result = []
    for kind, bank, content in [('main', '', b'authored retail'),
                                ('main', '', b'authored prototype'),
                                ('overlay', 'FIRST', b'authored bank one'),
                                ('overlay', 'SECOND', b'authored bank one')]:
        path = tmp_path / str(len(result))
        path.write_bytes(content)
        result.append(authenticate_input(path, sha256(content), kind, bank,
                                         0x80000000 if kind == 'overlay' else None))
    return result


def observation(source='evidence', pointer='/0/functions/0', field='address', size=16):
    return dict(path=source, pointer=pointer, address_field=field,
                address='0x80001000', size=size, size_fields=[['size', size]])


def test_foreign_observations_do_not_hide_unknown_or_real_holds(inputs):
    retail, prototype, first, second = inputs
    pin = sha256(b'evidence')
    index = ReservationIndex(inputs)
    rows = [Reservation('x', str(n), 0x80001000, 16, kind, identity, pin)
            for n, (kind, identity) in enumerate([
                ('failed-emission', prototype), ('failed-emission', retail),
                ('unknown', None), ('failed-emission', second)])]
    index.replace('x', rows, pin)
    result = index.query(retail, 0x80001000, 4)
    assert result['blocked'] and len(result['same_input']) == len(result['unknown_input']) == 1
    assert len(result['foreign_input']) == 2
    index.replace('x', [rows[0], rows[3]], pin)
    result = index.query(first, 0x80001000, 4)
    assert not result['blocked'] and len(result['foreign_input']) == 2


def test_version_label_alone_never_authenticates_input(inputs):
    document = {'version': 'RETAIL', 'functions': [{'address': '0x80001000', 'size': 16}]}
    row = resolve_legacy(observation(), document, sha256(b'evidence'), inputs)
    assert row.identity is None


def test_nearest_explicit_review_identity_wins_over_baseline(inputs):
    retail, prototype, *_ = inputs
    document = dict(baseline_executable_sha256=retail.sha256, versions=[
        dict(version='FOREIGN', review=dict(executable_sha256=prototype.sha256),
             functions=[dict(candidate_address='0x80001000')]),
        dict(version='UNKNOWN', functions=[dict(candidate_address='0x80001000')])])
    first = resolve_legacy(observation(pointer='/0/versions/0/functions/0', field='candidate_address'),
                           document, sha256(b'evidence'), inputs)
    unknown = resolve_legacy(observation(pointer='/0/versions/1/functions/0', field='candidate_address'),
                             document, sha256(b'evidence'), inputs)
    assert first.identity == prototype and unknown.identity is None


def test_configuration_build_sizes_and_companion_are_not_interchangeable(inputs):
    retail, prototype, *_ = inputs
    document = dict(version='RETAIL', original_executable_sha256=retail.sha256,
        functions=[dict(address='0x80001000', prototype='0x80001000',
                        size=16, prototype_size=64, target_sha256=sha256(b'function'))])
    row = observation(size=64)
    pin = sha256(json.dumps(document).encode())
    primary = resolve_legacy(row, document, pin, inputs)
    unknown = resolve_legacy(dict(row, address_field='prototype'), document, pin, inputs)
    companion = dict(retail_exe_sha256=retail.sha256, prototype_exe_sha256=prototype.sha256)
    proto = resolve_legacy(dict(row, address_field='prototype'), document, pin, inputs, companion)
    assert (primary.identity, primary.size, primary.kind) == (retail, 16, 'recovered-c')
    assert unknown.identity is None and (proto.identity, proto.size) == (prototype, 64)


def test_overlay_bank_is_required_even_for_identical_input_bytes(inputs):
    _, _, first, second = inputs
    document = dict(versions={'US': [
        dict(id='FIRST', input='first.ovl', load_address='0x80000000',
             file_sha256=first.sha256, code=[dict(address='0x80001000')]),
        dict(id='SECOND', input='second.ovl', load_address='0x80000000',
             file_sha256=second.sha256, code=[dict(address='0x80001000')])]})
    row = resolve_legacy(observation(pointer='/0/versions/US/0/code/0'),
                         document, sha256(b'evidence'), inputs)
    assert row.identity == first
    document['versions']['US'][0]['id'] = 'UNREVIEWED_BANK'
    assert resolve_legacy(observation(pointer='/0/versions/US/0/code/0'),
                          document, sha256(b'evidence'), inputs).identity is None


def test_data_bindings_block_but_callable_references_are_not_recovered_c(inputs):
    retail, *_ = inputs
    document = dict(version='RETAIL', original_executable_sha256=retail.sha256, functions=[],
        global_symbols=[dict(address='0x80001000', size=4)],
        external_functions=[dict(address='0x80001000')])
    pin = sha256(b'evidence')
    data = resolve_legacy(observation(pointer='/0/global_symbols/0', size=4), document, pin, inputs)
    call = resolve_legacy(observation(pointer='/0/external_functions/0'), document, pin, inputs)
    assert data.kind == 'data-binding' and call.kind == 'reference'
    index = ReservationIndex(inputs)
    index.replace('evidence', [call], pin)
    assert not index.query(retail, 0x80001000, 4)['blocked']
    index.replace('evidence', [call, data], pin)
    assert index.query(retail, 0x80001000, 4)['blocked']


def test_changed_evidence_revokes_cached_foreign_identity(inputs):
    retail, prototype, *_ = inputs
    document = dict(version='FOREIGN', original_executable_sha256=prototype.sha256,
                    functions=[dict(address='0x80001000', size=16)])
    data = json.dumps(document).encode()
    index = ReservationIndex(inputs)
    assert index.refresh_legacy('evidence', data, sha256(data), [observation()])
    assert not index.refresh_legacy('evidence', data, sha256(data), [observation()])
    assert index.documents_parsed == 1 and not index.query(retail, 0x80001000, 4)['blocked']
    changed = data + b' '
    with pytest.raises(ValueError, match='content pin mismatch'):
        index.refresh_legacy('evidence', changed, sha256(data), [observation()])
    assert index.query(retail, 0x80001000, 4)['unknown_input']
    index.refresh_legacy('evidence', changed, sha256(changed), [observation()])
    assert index.documents_parsed == 2 and not index.query(retail, 0x80001000, 4)['blocked']
    with pytest.raises(ValueError, match='Cannot resolve'):
        index.refresh_legacy('evidence', changed, sha256(changed),
                             [observation(pointer='/0/functions/99')])
    assert index.query(retail, 0x80001000, 4)['unknown_input']


def test_candidate_identity_never_leaks_into_cited_observations(inputs):
    retail, *_ = inputs
    document = dict(version='RETAIL', original_executable_sha256=retail.sha256,
        functions=[dict(address='0x80001000', size=16, observations=[
            dict(address='0x80001000', size=16, path='some-other-input')])])
    cited = resolve_legacy(observation(pointer='/0/functions/0/observations/0'),
                           document, sha256(b'evidence'), inputs)
    assert cited.identity is None


@pytest.mark.parametrize('failure', ['invalid-evidence-pin', 'invalid-companion-pin',
                                     'non-json-row', 'wrong-source'])
def test_refresh_validation_failures_revoke_previous_foreign_clearance(inputs, failure):
    retail, prototype, *_ = inputs
    data = json.dumps(dict(original_executable_sha256=prototype.sha256,
        functions=[dict(address='0x80001000', size=16)])).encode()
    pin, rows, companion = sha256(data), [observation()], None
    index = ReservationIndex(inputs)
    index.refresh_legacy('evidence', data, pin, rows)
    assert not index.query(retail, 0x80001000, 4)['blocked']
    if failure == 'invalid-evidence-pin':
        pin = 'not-a-complete-sha256'
    elif failure == 'invalid-companion-pin':
        companion = (b'{}', 'not-a-complete-sha256')
    elif failure == 'non-json-row':
        rows = [dict(observation(), non_json=object())]
    else:
        rows = [observation(source='different-source')]
    with pytest.raises(ValueError):
        index.refresh_legacy('evidence', data, pin, rows, companion)
    result = index.query(retail, 0x80001000, 4)
    assert result['blocked'] and result['unknown_input'] and not result['foreign_input']


def test_pinned_reference_preserves_bank_role_and_rejects_unpinned_lineage(inputs):
    _, _, first, second = inputs
    reference = dict(versions={'US': [dict(id='FIRST', input='first.ovl', load_address='0x80000000',
        file_sha256=first.sha256, code=[dict(address='0x80001000', size=16)])]})
    reference_data = json.dumps(reference).encode()
    reference_pin = sha256(reference_data)
    wrapper = dict(status='numeric observations', pins=[dict(path='config/scopes.json', sha256=reference_pin)],
        observations=[dict(metadata_path='config/scopes.json', pointer='/0/versions/US/0/code/0',
                           address_field='address', size_field='size', address='0x80001000', size=16)])
    data = json.dumps(wrapper).encode()
    row = observation(pointer='/0/observations/0')
    resolved = resolve_reference(row, data, sha256(data), reference_data, reference_pin, inputs)
    assert (resolved.identity, resolved.kind) == (first, 'scope-code')
    index = ReservationIndex(inputs)
    index.replace('evidence', [resolved], sha256(data))
    assert not index.query(first, 0x80001000, 4)['blocked']
    assert index.query(first, 0x80001000, 4)['code_scopes']
    assert index.query(second, 0x80001000, 4)['foreign_input']
    assert len(resolved.lineage) == 2
    wrapper['pins'][0]['sha256'] = sha256(b'different metadata')
    data = json.dumps(wrapper).encode()
    with pytest.raises(ValueError, match='unambiguous'):
        resolve_reference(row, data, sha256(data), reference_data, reference_pin, inputs)


def test_interval_index_matches_half_open_oracle(inputs):
    retail, *_ = inputs
    rng, pin = random.Random(731), sha256(b'evidence')
    rows = [Reservation('evidence', str(n), rng.randrange(2000), rng.randrange(1, 200),
                        'held-native', retail, pin) for n in range(500)]
    rows.append(Reservation('evidence', 'wide', 0, 2**32, 'unknown', None, pin))
    index = ReservationIndex(inputs)
    index.replace('evidence', rows, pin)
    for _ in range(100):
        start, size = rng.randrange(2200), rng.randrange(1, 100)
        found = index.query(retail, start, size)
        actual = {r.pointer for key in ['same_input', 'unknown_input'] for r in found[key]}
        expected = {r.pointer for r in rows if r.start < start+size and start < r.end}
        assert actual == expected
