"""Main executable data scope and SDK category: honest totals, zero unverified credit."""
import hashlib
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from main_data import (categories, check_data_report, core_unit_categories, data_units,
                       load_main_data)


def sha(data):
    return hashlib.sha256(data).hexdigest()


@pytest.fixture
def fixture(tmp_path):
    (tmp_path / 'config').mkdir()
    (tmp_path / 'src/data').mkdir(parents=True)
    (tmp_path / 'src/data/table.c').write_text('const int gTable[2] = {1, 2};\n')
    body = bytes(range(16)) + bytes(64) + b'\x01\0\0\0\x02\0\0\0' + bytes(8)
    image = bytearray(0x800) + body
    image[:8] = b'PS-X EXE'
    image[0x18:0x1c] = (0x80010000).to_bytes(4, 'little')
    image = bytes(image)
    spec = dict(schema_version=1, version='Fixture', original_executable_sha256=sha(image),
                sections=[dict(name='.rdata', address='0x80010000', size=16, sha256=sha(body[:16])),
                          dict(name='.data', address='0x80010050', size=16, sha256=sha(body[80:96]))],
                excluded=[dict(address='0x80010060', end_exclusive='0x80010080', reason='bss')],
                sdk_code_ranges=[dict(start='0x80010020', end_exclusive='0x80010050', libraries=['LIBAPI'])],
                objects=[dict(name='gTable', section='.data', address='0x80010050', size=8,
                              target_sha256=sha(body[80:88]), source_path='src/data/table.c')])
    (tmp_path / 'config/main_data.json').write_text(json.dumps(spec))
    config = dict(version='Fixture', original_executable_sha256=sha(image), text_start='0x80010010',
                  text_end_exclusive='0x80010050', main_data_inventory='config/main_data.json')
    return tmp_path, config, spec, image


def data_report(units, matched=None):
    matched = matched or {}
    return dict(units=[dict(name=u['name'], measures=dict(total_data=str(u['size']),
                                                          matched_data=str(matched.get(u['name'], 0))),
                            metadata=dict(complete=False, progress_categories=['core', 'main_data']))
                       for u in units])


def test_partition_categories_and_authentication(fixture):
    root, config, _, image = fixture
    spec = load_main_data(config, root, image=image)
    units = data_units(spec)
    assert [(u['name'], u['size'], u['recovered']) for u in units] == [
        ('main_data/rdata_80010000', 16, False), ('main_data/table', 8, True),
        ('main_data/data_80010058', 8, False)]
    assert [c['id'] for c in categories(spec)] == ['main_data', 'sdk']
    assert core_unit_categories(spec, 0x80010010, 16) == ['core']
    assert core_unit_categories(spec, 0x80010020, 48) == ['core', 'sdk']
    with pytest.raises(ValueError, match='straddles'):
        core_unit_categories(spec, 0x80010010, 32)
    with pytest.raises(ValueError, match='hash-checked'):
        load_main_data(config, root, image=image[:-1] + b'\xff')


def test_report_needs_verified_compiled_credit(fixture):
    root, config, _, _ = fixture
    spec = load_main_data(config, root)
    units = data_units(spec)
    assert check_data_report(data_report(units), spec)[:2] == (32, 0)
    ledger = dict(objects=[dict(name='gTable', exact=True, compiled_sha256=spec['objects'][0]['target_sha256'])])
    assert check_data_report(data_report(units, {'main_data/table': 8}), spec, ledger)[:2] == (32, 8)
    with pytest.raises(ValueError, match='credit'):
        check_data_report(data_report(units, {'main_data/table': 8}), spec)
    with pytest.raises(ValueError, match='credit'):
        check_data_report(data_report(units, {'main_data/rdata_80010000': 16}), spec, ledger)
    with pytest.raises(ValueError, match='coverage'):
        check_data_report(data_report(units[1:]), spec)


@pytest.mark.parametrize('mutate,reason', [
    (lambda s: s['sections'][0].update(address='0x80010010'), 'overlaps scoped core'),
    (lambda s: s['objects'][0].update(address='0x8001005C'), 'outside its section'),
    (lambda s: s['objects'][0].update(source_path='src/xport/table.c'), 'src/data'),
    (lambda s: s['sdk_code_ranges'][0].update(end_exclusive='0x80010060'), 'inside the scoped core'),
    (lambda s: s['excluded'][0].update(address='0x80010058'), 'overlaps tracked'),
])
def test_inventory_rejects_invalid_scopes(fixture, mutate, reason):
    root, config, spec, _ = fixture
    mutate(spec)
    (root / 'config/main_data.json').write_text(json.dumps(spec))
    with pytest.raises(ValueError, match=reason):
        load_main_data(config, root)

def test_writable_text_words_transfer_bytes_to_unmatched_data(fixture):
    from embedded_assets import core_code_size
    from matching import function_spans

    root, config, _, image = fixture
    config.update(text_size=64, functions=[], function_inventory='config/functions.json')
    word = dict(size=4, sha256=sha(bytes(4)), evidence='fixture stores to this address')
    config['text_data'] = [dict(word, name='counter', address='0x80010020'),
                           dict(word, name='state', address='0x80010024')]
    inventory = {key: config[key] for key in ('version', 'original_executable_sha256', 'text_start',
                                              'text_end_exclusive')}
    inventory['entries'] = [dict(address='0x80010010', name='before'), dict(address='0x80010028', name='after')]
    inventory_path = root / config['function_inventory']
    inventory_path.write_text(json.dumps(inventory))
    spans = function_spans(config, root)
    assert [(s['name'], s['size']) for s in spans] == [('before', 16), ('after', 40)]
    assert core_code_size(config) == sum(s['size'] for s in spans) == 56
    spec = load_main_data(config, root, image)
    units = data_units(spec)
    assert check_data_report(data_report(units), spec)[:2] == (40, 0)
    with pytest.raises(ValueError, match='credit'):
        check_data_report(data_report(units, {'main_data/text_data/80010020': 4}), spec)
    inventory['entries'].pop()
    inventory_path.write_text(json.dumps(inventory))
    with pytest.raises(ValueError, match='entry following data'):
        function_spans(config, root)
    config['text_data'][0]['sha256'] = '1' * 64
    with pytest.raises(ValueError, match='fingerprint'):
        load_main_data(config, root, image)


def test_presumed_padding_leaves_data_total_but_stays_authenticated(fixture):
    from embedded_assets import core_code_size

    root, config, _, image = fixture
    config.update(text_size=64)
    word = dict(size=4, sha256=sha(bytes(4)), evidence='fixture gap')
    reason = 'owner counts these zero bytes as padding; not proven alignment'
    config['text_data'] = [dict(word, name='gap', address='0x80010020', presumed_padding=reason),
                           dict(word, name='state', address='0x80010024')]
    spec = load_main_data(config, root, image)
    units = data_units(spec)
    assert 'main_data/text_data/80010020' not in {u['name'] for u in units}
    assert check_data_report(data_report(units), spec)[:2] == (36, 0)
    assert core_code_size(config) == 56
    base = dict(word, name='gap', address='0x80010020', presumed_padding=reason)
    for change in [dict(presumed_padding=' '), dict(source_path='src/data/table.c'),
                   dict(sha256=sha(b'\1' + bytes(3)))]:
        config['text_data'][0] = {**base, **change}
        with pytest.raises(ValueError, match='Presumed padding'):
            load_main_data(config, root)
    config['text_data'][0] = base
    altered = image[:0x820] + b'\1' + image[0x821:]
    config['original_executable_sha256'] = sha(altered)
    spec_path = root / 'config/main_data.json'
    spec_path.write_text(json.dumps(dict(json.loads(spec_path.read_text()), original_executable_sha256=sha(altered))))
    with pytest.raises(ValueError, match='fingerprint'):
        load_main_data(config, root, altered)


def test_inline_data_needs_its_own_compiled_placement(fixture):
    root, config, _, image = fixture
    (root / 'src/data/counter.c').write_text('int counter = 0;\n')
    word = dict(size=4, sha256=sha(bytes(4)), evidence='fixture stores to this address')
    config['text_data'] = [dict(word, name='counter', address='0x80010020', source_path='src/data/counter.c'),
                           dict(word, name='state', address='0x80010024')]
    spec = load_main_data(config, root, image)
    units = data_units(spec)
    report = data_report(units, {'main_data/text_data/80010020': 4})
    row = dict(name='counter', source_path='src/data/counter.c', exact=True, compiled_sha256=word['sha256'],
               compiled_address='0x80010020', compiled_size=4)
    assert check_data_report(report, spec, dict(objects=[row]))[:2] == (40, 4)
    with pytest.raises(ValueError, match='credit'):
        check_data_report(report, spec)
    for change in [dict(compiled_address='0x80010024'), dict(compiled_size=8), dict(source_path='src/data/table.c')]:
        with pytest.raises(ValueError, match='placement'):
            check_data_report(report, spec, dict(objects=[dict(row, **change)]))
    config['text_data'][0]['source_path'] = 'src/xport/counter.c'
    with pytest.raises(ValueError, match='src/data'):
        load_main_data(config, root)
