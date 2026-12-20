import hashlib
import json

import pytest

import audit_native_link as audit


def executable(name='entry', raw=b'abcd', address=0x80015540):
    section = dict(name='.u2', size=len(raw), flags=6, type=1, address=address, data=raw)
    symbol = dict(name=name, section=1, value=address, binding=1)
    return dict(type=2, sections=[dict(name='', flags=0), section], symbols=[symbol])


def test_table_alignment_requires_full_compiler_section_and_symbol_owner(tmp_path, monkeypatch):
    raw = b'abcdefgh' + bytes(8)
    row = dict(name='table', size=16, address=0x80015540, target_sha256=hashlib.sha256(raw).hexdigest())
    provider = dict(name='table', kind='data', object='2.o', size=8, address=row['address'])
    elf = executable('table', raw)
    obj = executable('table', raw, 0)
    obj['type'] = 1
    obj['sections'][1].update(name='.data', alignment=16)
    monkeypatch.setattr(audit, 'read_elf', lambda path: obj)

    def check():
        audit.check_aligned_table(tmp_path, elf, [provider], row, 8)

    check()
    for field, key, value in [(obj['sections'][1], 'alignment', 4), (obj['sections'][1], 'size', 8),
                              (obj['sections'][1], 'data', raw[:-1] + b'x'),
                              (elf['sections'][1], 'data', raw[:8]), (elf['symbols'][0], 'section', 0),
                              (provider, 'size', 16), (row, 'target_sha256', '0' * 64)]:
        original = field[key]
        field[key] = value
        with pytest.raises(ValueError):
            check()
        field[key] = original


def test_audit_accepts_only_a_complete_rooted_body():
    elf = executable()
    rows = {('MAIN', 'entry'): dict(size=4, address='0x80015540', target_sha256=hashlib.sha256(b'abcd').hexdigest())}
    assert list(audit.tracked_functions(elf, rows, 'MAIN', {})) == [('MAIN', 'entry')]
    assert not list(audit.tracked_functions(executable(raw=b'ab'), rows, 'MAIN', {}))
    assert not list(audit.tracked_functions(executable(address=0x80015544), rows, 'MAIN', {}))
    for key, value in [('binding', 0), ('value', 0x80015542), ('section', 0xfff1)]:
        sample = executable()
        sample['symbols'][0][key] = value
        assert not list(audit.tracked_functions(sample, rows, 'MAIN', {}))
    with pytest.raises(ValueError, match='Unexpected body'):
        list(audit.tracked_functions(executable(raw=b'abce'), rows, 'MAIN', {}))


def test_audit_checks_the_selected_physical_bank_on_both_discs():
    elf = executable(address=0x80141e30)
    inputs = {'MENU': (0x80141e30, b'abcd'), 'MOVIE': (0x80141e30, b'efgh')}
    copies = {'first': inputs, 'second': inputs.copy()}
    assert audit.check_image('PARK2-state', elf, {'.u2': 'MENU'}, copies) == (1, 0)
    with pytest.raises(ValueError, match='first PARK2-state MOVIE'):
        audit.check_image('PARK2-state', elf, {'.u2': 'MOVIE'}, copies)
    copies['second']['MENU'] = (0x80141e30, b'abcf')
    with pytest.raises(ValueError, match='second PARK2-state MENU'):
        audit.check_image('PARK2-state', elf, {'.u2': 'MENU'}, copies)
    with pytest.raises(ValueError, match='Ambiguous switched section'):
        audit.switched_sections({'MAIN': {'uncredited_park_damage': {
            'banks': {'MENU': ['.u2'], 'MOVIE': ['.u2']}}}, 'MENU': {}, 'MOVIE': {}})


def test_audit_repeated_contexts_cannot_increase_ordinary_totals(tmp_path, monkeypatch):
    row = dict(name='entry', size=4, address=0x80015540, target_sha256=hashlib.sha256(b'abcd').hexdigest())
    config = {'functions': [row]}
    discs = {'first': {'MAIN': (0x80015540, b'abcd')}}
    report = dict(MAIN=dict(code=4, data=0, providers=[], excluded={'entry': 'cross-bank call'},
                            uncredited_park_damage=dict(image='PARK2-state.elf', banks={}, tracked=1,
                                                         path_functions=1, supplemental=[]),
                            uncredited_actions=dict(image='CAS-actions.elf')))
    (tmp_path / 'report.json').write_text(json.dumps(report))
    for file in ('MAIN.elf', 'PARK2-state.elf', 'CAS-actions.elf'):
        (tmp_path / file).touch()
    monkeypatch.setattr(audit, 'read_elf', lambda p: executable('another' if p.name == 'MAIN.elf' else 'entry'))
    result = audit.audit(tmp_path, config, discs, {}, {})
    assert result['initialized_sections'] == 3
    assert result['ordinary_bytes'] == 4
    assert result['main']['ordinary']['functions'] == 0
    assert result['main']['contextual'] == result['main']['tracked'] == dict(functions=1, size=4)
    assert result['evidence']['MAIN.entry'] == ['CAS-actions.elf', 'PARK2-state.elf']
    (tmp_path / 'unused.elf').touch()
    with pytest.raises(ValueError, match='stale'):
        audit.audit(tmp_path, config, discs, {}, {})


def test_audit_keeps_the_shared_address_and_supplemental_inventory_separate():
    elf = executable(address=0x80147e10)
    row = dict(size=4, address=0x80147e10, target_sha256=hashlib.sha256(b'abcd').hexdigest())
    rows = {('TITLE', 'entry'): row, ('SUBWAY', 'entry'): row}
    seen = set(audit.tracked_functions(elf, rows, 'PARK2-state', {'.u2': 'SUBWAY'}))
    assert seen == {('SUBWAY', 'entry')}
    assert audit.summarize(rows, set(), seen)['missing'] == ['TITLE.entry']
    rev1 = {('SUBWAY', 'entry'): row}
    assert audit.summarize(rev1, set(), seen)['missing'] == []
    assert audit.summarize(rev1, set(), seen)['contextual'] == dict(functions=1, size=4)


def test_all_tracked_bodies_must_be_in_one_switched_image():
    rows = {('MAIN', 'entry'): {}, ('MENU', 'skip'): {}}
    image = 'PARK2-state.elf'
    record = dict(image=image, tracked=2, path_functions=1, supplemental=['MENU.skip'])
    evidence = {('MAIN', 'entry'): [image], ('MENU', 'skip'): ['MENU.elf']}
    with pytest.raises(ValueError, match='Switched function inventory'):
        audit.verify_switched(record, evidence, rows)
    evidence['MENU', 'skip'].append(image)
    assert audit.verify_switched(record, evidence, rows)['tracked'] == 2
    for changes in (dict(path_functions=2), dict(supplemental=['MENU.missing']),
                    dict(supplemental=['MENU.skip', 'MENU.skip'])):
        with pytest.raises(ValueError, match='Switched function inventory'):
            audit.verify_switched(record | changes, evidence, rows)


def test_address_audit_allows_separate_switch_tables_but_no_duplicate_or_fill_bytes():
    expected = {'TITLE': [(0x1000, 0x1100)], 'PARK': [(0x1000, 0x1020)]}
    actual = {'TITLE': [(0x1040, 0x1100), (0x1000, 0x1040)], 'PARK': [(0x1000, 0x1020)]}
    audit.check_extents(actual, expected)
    with pytest.raises(ValueError, match='bank inventory'):
        audit.check_extents({'TITLE': actual['TITLE']}, expected)
    for split in (0x103c, 0x1044):
        changed = actual | {'TITLE': [(0x1000, split), (0x1040, 0x1100)]}
        with pytest.raises(ValueError, match='range mismatch|Overlapping'):
            audit.check_extents(changed, expected)
    with pytest.raises(ValueError, match='range mismatch'):
        audit.check_extents(actual | {'PARK': [(0x1000, 0x1028)]}, expected)
