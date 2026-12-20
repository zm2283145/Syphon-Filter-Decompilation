"""Checks for the partial PAL MAIN links that do not need disc inputs."""
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'regional/joint'))
import italian_main as joint
import italian_rotation as rotation


def test_assembly_callers_and_targets_are_existing_regional_bindings():
    version, = joint.load_versions([joint.VERSION])
    ledger = joint.ledger_for(version)
    us = {f['name']: f for f in joint.read_json(joint.US_CONFIG)['functions']}
    retained = {f['name']: f for f in ledger['functions']}
    external = {f['name'] for f in ledger['external_functions']}
    spans = {r['address']: r for r in joint.function_spans(joint.matching_config(version, ledger))}
    bindings = joint.bindings_for(ledger)
    for name, (caller, offset) in joint.ASSEMBLY_CALLS.items():
        # Either still an external binding, or now a hand-written assembly ledger row.
        assert (name in external and name not in retained) or retained[name].get('asm_source') == us[name]['asm_source']
        assert joint.asm_source_path(us[name])
        assert spans[bindings[name]]['size'] >= us[name]['size']
        assert retained[caller]['us_address'] == us[caller]['address']
        assert 0 <= offset <= min(us[caller]['size'], retained[caller]['size']) - 4 and offset % 4 == 0


def test_reject_conflicting_external_and_c_provider_addresses():
    row = dict(name='target', address='0x80020000')
    ledger = dict(functions=[row], global_symbols=[], external_functions=[row])
    assert joint.bindings_for(ledger) == {'target': 0x80020000}
    ledger['external_functions'] = [dict(row, address='0x80020004')]
    with pytest.raises(ValueError, match='Conflicting regional bindings'):
        joint.bindings_for(ledger)


@pytest.mark.parametrize('opcode,address', [(2, 0x80020000), (3, 0x80020004)])
def test_direct_call_requires_jal_and_exact_destination(opcode, address):
    target = 0x80020000
    joint.check_call(struct.pack('<I', (3 << 26) | 0x8000), 0, target)
    code = struct.pack('<I', (opcode << 26) | ((address & 0xfffffff) >> 2))
    with pytest.raises(ValueError, match='Original direct call'):
        joint.check_call(code, 0, target)


def test_require_named_call_relocation_with_no_addend():
    def obj(symbol, kind=4, addend=0, repeat=1):
        text = struct.pack('<I', (3 << 26) | addend)
        rel = struct.pack('<II', 0, 256 | kind)
        return dict(symbols=[{}, dict(name=symbol)], sections=[
            dict(name='.text', data=text), dict(name='.rel.text', data=rel * repeat)])

    joint.check_named_call(obj('callee'), 0, 'callee')
    for bad in [obj('alias'), obj('callee', kind=5), obj('callee', addend=1),
                obj('callee', repeat=0), obj('callee', repeat=2)]:
        with pytest.raises(ValueError, match='direct call relocation'):
            joint.check_named_call(bad, 0, 'callee')


def test_original_requires_a_complete_authenticated_payload():
    image = bytearray(0x804)
    struct.pack_into('<I', image, 0x18, 0x80010000)
    row = dict(name='provider', address='0x80010000', size=4, target_sha256=joint.sha(bytes(4)))
    assert joint.original(image, row) == bytes(4)
    for bad in (dict(row, size=8), dict(row, address='0x8000FFFC'), dict(row, target_sha256='a' * 64)):
        with pytest.raises(ValueError, match='Original span mismatch'):
            joint.original(image, bad)


def test_registered_sdk_candidates_are_complete_unshared_section_extents():
    version, = joint.load_versions([joint.VERSION])
    ledger = joint.ledger_for(version)
    bindings = joint.bindings_for(ledger)
    spans = {s['address']: s for s in joint.function_spans(joint.matching_config(version, ledger))}
    callers = {row['name']: row for row in ledger['functions']}
    exports = joint.load_sdk_functions(joint.read_json(joint.US_CONFIG))
    for name, (caller, offset) in joint.SDK_CALLS.items():
        row, = (r for r in exports if r['name'] == name)
        assert name == row['symbol'] and name not in callers
        assert spans[bindings[name]]['size'] == row['size']
        assert sum(r['library'] == row['library'] and r['module'] == row['module'] for r in exports) == 1
        assert 0 <= offset <= callers[caller]['size'] - 4 and offset % 4 == 0
    assert bindings['sf_hog_compare'] == bindings['strcmp']


@pytest.mark.parametrize('fault', ['wrong_export', 'patch', 'truncated', 'wrong_hash'])
def test_sdk_source_must_be_the_entire_unrelocated_text(fault):
    from types import SimpleNamespace
    data = bytes(range(16))
    row = dict(name='Example', symbol='Example', size=len(data), target_sha256=joint.sha(data))
    section = SimpleNamespace(name='.text', id=3, data=data, patches=[])
    obj = SimpleNamespace(sections={3: section}, xdefs={0: ('Example', 3, 0)})
    assert joint.sdk_payload(obj, row) == data
    if fault == 'wrong_export':
        obj.xdefs[0] = ('Example', 3, 4)
    elif fault == 'patch':
        section.patches.append((0, 0x4a, ()))
    elif fault == 'truncated':
        section.data = data[:-4]
    else:
        section.data = data[::-1]
    with pytest.raises(ValueError, match='complete unrelocated SDK section'):
        joint.sdk_payload(obj, row)


def test_regional_data_operands_require_lui_or_gp_and_signed_low_half():
    from italian_data import operand
    pair = struct.pack('<2I', 0x3c028011, 0x9442f000)
    assert operand(pair, 4, 6, 0) == 0x8010f000
    assert operand(struct.pack('<I', 0x8f84fff0), 0, 7, 0x80110000) == 0x8010fff0
    with pytest.raises(ValueError, match='Expected LUI'):
        operand(bytes(8), 4, 6, 0)
    with pytest.raises(ValueError, match='gp-relative'):
        operand(pair, 4, 7, 0)
    with pytest.raises(ValueError, match='Unexpected data relocation'):
        operand(pair, 4, 4, 0)


def test_italian_data_sources_have_matching_declared_extents_and_readers():
    from italian_data import OBJECTS, READERS, load_main_data
    version, = joint.load_versions([joint.VERSION])
    ledger = joint.ledger_for(version)
    bindings = joint.bindings_for(ledger)
    callers = {r['name']: r for r in ledger['functions']}
    objects = load_main_data(joint.read_json(joint.US_CONFIG))['objects']
    sources = {r['name']: r for r in objects}
    starts = {}
    spans = []
    for name, (symbol, displacement, size) in OBJECTS.items():
        row = sources[name]
        assert row['section'] in ('.data', '.sdata') and row['size'] == size
        us = int(row['address'], 16) - displacement
        assert starts.setdefault(symbol, us) == us
        addr = bindings[symbol] + displacement
        spans.append((addr, addr + size))
        assert any((sym, delta) == (symbol, displacement)
                   for sites in READERS.values() for _, sym, delta in sites)
    spans.sort()
    assert all(left[1] <= right[0] for left, right in zip(spans, spans[1:]))
    for name, sites in READERS.items():
        assert all(0 <= offset <= callers[name]['size'] - 4 for offset, _, _ in sites)


def test_direct_initialized_words_use_distinct_whole_word_accessors():
    from italian_data import WORDS, direct_words, load_main_data
    config = joint.read_json(joint.US_CONFIG)
    version, = joint.load_versions([joint.VERSION])
    ledger = joint.ledger_for(version)
    accesses = {r['name']: r for r in ledger['functions']}
    us_symbols = joint.read_json(joint.ROOT / config['global_symbols_inventory'])['global_symbols']
    objects = direct_words(WORDS, {r['name']: r for r in load_main_data(config)['objects']},
                           {r['name']: r for r in us_symbols}, {r['name']: r for r in ledger['global_symbols']})
    assert objects.keys() == WORDS.keys()
    for entry in WORDS.values():
        assert set(entry) == {'symbol', 'load', 'store'}
        for action in ('load', 'store'):
            name, offset = entry[action]
            assert 0 <= offset <= accesses[name]['size'] - 4 and not offset % 4


@pytest.mark.parametrize('fault', ['same_caller', 'overlap', 'regional_size', 'different_us', 'wrong_section'])
def test_direct_word_rejects_unproven_views(fault):
    from italian_data import direct_words
    manifest = dict(storage=dict(symbol='view', load=['read', 8], store=['write', 12]))
    definitions = dict(storage=dict(section='.sdata', address='0x80118000', size=4))
    us = dict(view=dict(address='0x80118000', size=4))
    regional = dict(view=dict(address='0x80119000', size=4))
    assert direct_words(manifest, definitions, us, regional) == {'storage': ('view', 0, 4)}
    if fault == 'same_caller':
        manifest['storage']['store'][0] = 'read'
    elif fault == 'overlap':
        regional['half'] = dict(address='0x80119002', size=2)
    elif fault == 'regional_size':
        regional['view']['size'] = 1
    elif fault == 'different_us':
        us['view']['address'] = '0x80118004'
    else:
        definitions['storage']['section'] = '.bss'
    with pytest.raises(ValueError):
        direct_words(manifest, definitions, us, regional)


@pytest.mark.parametrize('fault', ['high', 'index', 'load', 'address'])
def test_rotation_operands_must_reconstruct_one_table(fault):
    raw = bytearray(656)
    for off in rotation.ROTATION_LOADS:
        struct.pack_into('<III', raw, off - 8, 0x3c018011, 0x00380821, 0x8c39fff0)
    assert rotation.rotation_table(raw) == 0x8010fff0
    raw[{'high': 34, 'index': 36, 'load': 42, 'address': 40}[fault]] ^= 1
    with pytest.raises(ValueError):
        rotation.rotation_table(raw)


@pytest.mark.parametrize('fault', ['wrong_label', 'nonlocal', 'other_instruction', 'truncated'])
def test_rotation_code_allows_only_local_jumps_and_table_load_displacements(fault):
    left, right = bytearray(656), bytearray(656)
    for body, address in ((left, 0x80030000), (right, 0x80040000)):
        for pos in (60, 164, 300):
            struct.pack_into('<I', body, pos, 0x08000000 | ((address + pos + 16) & 0xfffffff) >> 2)
    right[40] = 8
    rotation.check_rotation_code(left, right, 0x80030000, 0x80040000)
    if fault == 'wrong_label':
        right[60] ^= 1
    elif fault == 'nonlocal':
        left[61] |= 1
        right[61] |= 1
    elif fault == 'other_instruction':
        right[44] = 1
    else:
        right.pop()
    with pytest.raises(ValueError):
        rotation.check_rotation_code(left, right, 0x80030000, 0x80040000)


def test_math_tables_have_separate_forward_and_inverse_views():
    from italian_data import load_main_data
    from italian_math import INVERSE, POOL
    rows = load_main_data(joint.read_json(joint.US_CONFIG))['objects']
    sources = {r['name']: r for r in rows}
    root = sources['SQRT']
    assert root['size'] == 384
    base = int(root['address'], 16)
    offset = 420
    for key in INVERSE:
        owner = sources[key]
        assert int(owner['address'], 16) == base + offset
        offset += owner['size']
    assert offset == 840
    assert sources[POOL]['section'] == '.rdata' and sources[POOL]['size'] == 16


@pytest.mark.parametrize('normal', [False, True])
def test_signed_indexed_table_operands(normal):
    from italian_math import indexed_address
    words = (0x3c018011, 0x002c0821, 0x842dfff0) if normal else (0x3c0d8011, 0x01ac6821, 0x85adfff0)
    body = struct.pack('<3I', *words)
    assert indexed_address(body, 8, normal) == 0x8010fff0
    for pos in (2, 4, 10):
        damaged = bytearray(body)
        damaged[pos] ^= 1
        with pytest.raises(ValueError, match='indexed signed halfword'):
            indexed_address(damaged, 8, normal)


def test_math_pair_rejects_every_unexplained_difference():
    from italian_math import check_pair
    before = bytes(range(32))
    after = bytearray(before)
    after[20:22] = b'AB'
    check_pair(before, after, 20)
    for pos in (0, 19, 22, 31):
        damaged = bytearray(after)
        damaged[pos] ^= 1
        with pytest.raises(ValueError):
            check_pair(before, damaged, 20)
    with pytest.raises(ValueError):
        check_pair(before, after[:-1], 20)


@pytest.mark.parametrize('fault', ['wrong_symbol', 'bad_section', 'misplaced_pair', 'wrong_import'])
def test_square_root_only_accepts_the_original_sdk_operand_pair(fault):
    from italian_math import sdk_unit
    from types import SimpleNamespace
    unit = SimpleNamespace(name='SquareRoot0', size=144, row=dict(symbol='SquareRoot0'))
    text = SimpleNamespace(name='.text', id=11, data=bytes(144), patches=[
        (92, 0x52, ('sym', 7)), (100, 0x54, ('sym', 7))])
    module = SimpleNamespace(sections={11: text}, xdefs={0: ('SquareRoot0', 11, 0)}, xrefs={7: 'SQRT'})
    if fault == 'wrong_symbol':
        module.xdefs[0] = ('SquareRoot12', 11, 0)
    elif fault == 'bad_section':
        text.data = bytes(128)
    elif fault == 'misplaced_pair':
        text.patches[0] = (96, 0x52, ('sym', 7))
    else:
        module.xrefs[7] = 'D_8010FF5C'
    with pytest.raises(ValueError):
        sdk_unit(None, module, unit)


@pytest.mark.parametrize('fault', ['different_table', 'bad_index', 'bad_load', 'wrong_jump', 'call'])
def test_arctangent_requires_two_consistent_indexes_and_three_local_jumps(fault):
    from italian_math import arctan_table
    raw = bytearray(384)
    for pos, dest in [(120, 180), (192, 336), (256, 316)]:
        struct.pack_into('<I', raw, pos, 0x08010000 | (dest >> 2))
    for pos in (180, 316):
        struct.pack_into('<3I', raw, pos, 0x3c038011, 0x00621821, 0x8463fff0)
    assert arctan_table(raw, 0x80040000) == 0x8010fff0
    if fault == 'call':
        raw[259] |= 4
    else:
        raw[{'different_table': 188, 'bad_index': 320, 'bad_load': 326, 'wrong_jump': 120}[fault]] ^= 1
    with pytest.raises(ValueError):
        arctan_table(raw, 0x80040000)


@pytest.mark.parametrize('fault', ['stride', 'misaligned', 'empty', 'branch', 'gp'])
def test_italian_storage_requires_startup_word_clear_and_gp(fault):
    from italian_storage import startup
    raw = bytearray(0x900)
    struct.pack_into('<I', raw, 16, 0x80010000)
    struct.pack_into('<I', raw, 24, 0x80010000)
    struct.pack_into('<9I', raw, 0x800, 0x3c028010, 0x24420000, 0x3c038010, 0x24631000,
                     0xac400000, 0x24420004, 0x0043082b, 0x1420fffc, 0)
    struct.pack_into('<2I', raw, 0x87c, 0x3c1c8010, 0x279cf000)
    assert startup(raw, 0x800ff000) == (0x80100000, 0x80101000)
    raw[0x800 + {'stride': 20, 'misaligned': 4, 'empty': 13, 'branch': 28, 'gp': 128}[fault]] ^= (
        0x10 if fault == 'empty' else 1)
    with pytest.raises(ValueError, match='storage clear'):
        startup(raw, 0x800ff000)


@pytest.mark.parametrize('fault', ['wrong_us', 'wrong_italian', 'wrong_register', 'unaligned', 'outside', 'alias'])
def test_storage_fields_require_paired_original_access(monkeypatch, fault):
    from types import SimpleNamespace
    import italian_storage as fields
    unit = SimpleNamespace(bank='MAIN', name='example', path=None)
    raw = struct.pack('<I', 0x8f820000)
    elf = dict(symbols=[dict(name='word')], sections=[dict(name='.text', data=raw),
               dict(name='.rel.text', data=struct.pack('<II', 0, 7))])
    monkeypatch.setattr(fields, 'read_elf', lambda path: elf)
    left, right = 0x80100000, 0x80102000
    regional = {'word': right}
    gp = right
    bounds = (right, right + 4)
    body = raw

    def spans():
        return list(fields.witnessed(unit, raw, body, {'word': left}, regional, left, gp,
                                     (left, left + 4), bounds))

    assert spans() == [((right, 4), ('MAIN', 'example', 0, 'word', 0))]
    if fault == 'wrong_us':
        left += 4
        raw = struct.pack('<I', 0x8f820004)
    elif fault == 'wrong_italian':
        gp += 4
    elif fault == 'wrong_register':
        body = struct.pack('<I', 0x8c820000)
    elif fault == 'unaligned':
        gp += 1
        regional['word'] = gp
        bounds = (right, right + 8)
    elif fault == 'outside':
        bounds = (right, right + 3)
    else:
        regional = {'different': right}
    assert not spans()


def test_storage_fields_follow_only_verified_register_pairs_and_straight_line_loads():
    from italian_storage import accesses, field_address
    raw = struct.pack('<5I', 0x3c028011, 0x2442fff0, 0x8c430018, 0x03e00008, 0x8c44001c)
    assert field_address(raw, 4, True, 0) == 0x8010fff0
    assert field_address(raw, 0, True, 0) is None
    assert accesses(raw, 4, {}) == {(24, 4)}
    assert not accesses(raw, 4, {8: ('other', 6)})
    wrong = struct.pack('<I', 0x3c038011) + raw[4:]
    assert field_address(wrong, 4, True, 0) is None


@pytest.mark.parametrize('fault', ['third_view', 'offset_us', 'halfword', 'same_caller', 'same_name'])
def test_paired_data_requires_only_the_two_proven_views(fault):
    from italian_data import paired_words
    source = dict(slot=dict(address='0x80110000', section='.sdata', size=4))
    us = {name: dict(address='0x80110000', size=4) for name in ('read', 'write')}
    region = {name: dict(address='0x80111000', size=4) for name in ('read', 'write')}
    load = ('read', 'getter', 4, 6)
    store = ('write', 'setter', 8, 7)
    assert paired_words({'slot': (load, store)}, source, us, region) == {'slot': ('read', 0, 4)}
    if fault == 'third_view':
        region['alias'] = dict(address='0x80111002', size=2)
    elif fault == 'offset_us':
        us['write']['address'] = '0x80110004'
    elif fault == 'halfword':
        region['write']['size'] = 2
    elif fault == 'same_caller':
        store = ('write', 'getter', 8, 7)
    else:
        store = ('read', 'setter', 8, 7)
    with pytest.raises(ValueError):
        paired_words({'slot': (load, store)}, source, us, region)


@pytest.mark.parametrize('fault', ['different_scalar', 'tail', 'unaligned', 'collision', 'repeat', 'wrong_source'])
def test_weapon_table_accepts_only_bound_pointer_changes(fault):
    from italian_weapons import map_slots
    before, after = bytearray(912), bytearray(912)
    symbols = {f'label{i}': hex(0x80010000 + i * 8) for i in range(23)}
    for i in range(26):
        struct.pack_into('<I', before, i * 32, 0x80010000 + i % 23 * 8)
        struct.pack_into('<I', after, i * 32, 0x80020000 + i % 23 * 8)
    bindings, refs = map_slots(before, after, symbols)
    assert len(bindings) == 23 and len(refs) == 26
    assert refs[0] == refs[23 * 32]
    if fault == 'different_scalar':
        after[4] = 1
    elif fault == 'tail':
        after[-1] = 2
    elif fault == 'unaligned':
        after[4 * 32] |= 1
    elif fault == 'collision':
        after[4 * 32:4 * 32 + 4] = after[:4]
    elif fault == 'repeat':
        after[23 * 32:23 * 32 + 4] = after[32:36]
    else:
        before[0] |= 4
    with pytest.raises(ValueError):
        map_slots(before, after, symbols)


@pytest.mark.parametrize('fault', ['other_symbol', 'local', 'addend', 'duplicate', 'other_kind'])
def test_weapon_slots_require_named_undefined_word_relocations(monkeypatch, fault):
    import italian_weapons as weapons
    symbol = dict(name='target', section=0, value=0)
    data = bytearray(32)
    rel = dict(name='.rel.data', data=struct.pack('<II', 0, 2))
    obj = dict(symbols=[symbol], sections=[dict(name='.data', data=data), rel])
    monkeypatch.setattr(weapons, 'read_elf', lambda path: obj)
    weapons.confirm_slots(None, {0: 'target'})
    if fault == 'other_symbol':
        symbol['name'] = 'other'
    elif fault == 'local':
        symbol['section'] = 1
    elif fault == 'addend':
        data[0] = 1
    elif fault == 'duplicate':
        rel['data'] *= 2
    else:
        rel['data'] = struct.pack('<II', 0, 4)
    with pytest.raises(ValueError):
        weapons.confirm_slots(None, {0: 'target'})


@pytest.mark.parametrize('fault', ['counter', 'stride', 'wrong_register', 'wrong_high', 'us_address', 'limit'])
def test_particle_loop_requires_same_indexing_and_cleared_extents(fault):
    from italian_storage import array_fields
    name = 'SfParticlePool'
    relocations = {0x16c: (name, 5), 0x174: (name, 6)}
    text = bytearray(0x180)
    struct.pack_into('<I', text, 0x154, 0x24044098)
    struct.pack_into('<5I', text, 0x16c, 0x3c010000, 0x00240821, 0xa4250024, 0x2484ff98, 0x0481fffb)
    us, region = text.copy(), text.copy()
    for raw, high in ((us, 0x8010), (region, 0x8011)):
        struct.pack_into('<H', raw, 0x16c, high)
    bounds = (0x80110000, 0x80114100)

    def records():
        return list(array_fields('ParticleInit', us, region, text, relocations,
                                 {name: 0x80100000}, {name: 0x80110000},
                                 (0x80100000, 0x80104100), bounds))

    assert records() == [((0x80110000, 160 * 104), ('MAIN', 'ParticleInit', 0x174, name, 0))]
    if fault == 'counter':
        for raw in (us, region, text):
            raw[0x154] ^= 4
    elif fault == 'stride':
        region[0x178] ^= 4
    elif fault == 'wrong_register':
        region[0x176] ^= 0x20
    elif fault == 'wrong_high':
        relocations[0x16c] = ('other', 5)
    elif fault == 'us_address':
        us[0x174] ^= 4
    else:
        bounds = (0x80110000, 0x801140fc)
    with pytest.raises(ValueError):
        records()


def test_sdk_rotation_uses_its_own_register_pair():
    raw = bytearray(656)
    for off in rotation.ROTATION_LOADS:
        struct.pack_into('<III', raw, off - 8, 0x3c198011, 0x0338c821, 0x8f3950fc)
    assert rotation.rotation_table(raw, sdk=True) == 0x801150fc
    with pytest.raises(ValueError):
        rotation.rotation_table(raw)
    raw[184] ^= 1
    with pytest.raises(ValueError):
        rotation.rotation_table(raw, sdk=True)


@pytest.mark.parametrize('fault', ['hole', 'missing', 'patch', 'export', 'neighbor', 'other_image', 'ambiguous'])
def test_shared_sdk_sections_prove_the_whole_module_before_export_selection(fault):
    from types import SimpleNamespace
    blob = bytes(range(20))
    retail = bytearray(0x800) + blob
    struct.pack_into('<I', retail, 24, 0x80010000)
    image = retail.copy()
    struct.pack_into('<I', image, 24, 0x80020000)
    section = SimpleNamespace(id=3, name='.text', data=blob, patches=[])
    module = SimpleNamespace(sections={3: section}, xrefs={}, xdefs={1: ('first', 3, 0), 2: ('second', 3, 8)})
    rows = [dict(name=n, symbol=n, address=hex(0x80010000 + off), size=size, library='TEST', module='PART',
                 target_sha256=joint.sha(blob[off:off + size])) for n, off, size in [('first', 0, 8), ('second', 8, 12)]]

    def second():
        return joint.section_payload(module, rows[1], 0x80020008, rows, retail, image)

    assert second() == blob[8:]
    joint.confirm_interval(rows[0], 0x80020000, 20, rows, retail, image)
    with pytest.raises(ValueError):
        joint.confirm_interval(rows[0], 0x80020000, 16, rows, retail, image)
    if fault == 'hole':
        rows[0]['size'] = 4
    elif fault == 'missing':
        module.xdefs.pop(1)
    elif fault == 'patch':
        section.patches.append((4, 74, ()))
    elif fault == 'export':
        module.xdefs[1] = ('first', 3, 4)
    elif fault == 'neighbor':
        rows[0]['target_sha256'] = joint.sha(bytes(8))
    elif fault == 'other_image':
        image[0x800] ^= 1
    else:
        image.extend(blob)
    with pytest.raises(ValueError):
        second()


def test_default_profile_requires_all_italian_proofs():
    from pal_profiles import Profile
    assert joint.VERSION == 'SCES_019.13_MAIN'
    assert joint.PROFILES[joint.VERSION] == Profile()
    assert len(joint.PROFILES) == 5
    with pytest.raises(ValueError, match='matching PAL version'):
        joint.joint_main({'version': joint.VERSION}, {'version': 'SCES_019.10_MAIN'}, None)
    with pytest.raises(ValueError, match='matching PAL version'):
        joint.joint_main({'version': 'other'}, {'version': 'other'}, None)
    with pytest.raises(ValueError, match='Unrecognized profile omission'):
        joint.reviewed({'known': 3}, {'unknown'})


@pytest.mark.parametrize('key', list(joint.PROFILES))
def test_all_pal_profiles_select_reviewed_caller_and_data_pairs(key):
    from italian_data import data_profile, direct_words, paired_words, load_main_data
    from italian_math import CALLS
    from italian_storage import ARRAY_CALLERS
    from pal_storage import SITES
    profile = joint.PROFILES[key]
    version, = joint.load_versions([key])
    ledger = joint.ledger_for(version)
    assert ledger['version'] == key
    bindings = joint.bindings_for(ledger)
    functions = {r['name']: r for r in ledger['functions']}
    assembly = joint.reviewed(joint.ASSEMBLY_CALLS, profile.omitted_assembly)
    sdk = joint.reviewed(joint.SDK_CALLS | joint.SECTION_CALLS, profile.omitted_sdk)
    assert (len(assembly), len(sdk)) == ((11, 28) if key == joint.VERSION else (8, 25))
    for name, (caller, offset) in (assembly | sdk | CALLS).items():
        assert name in bindings and (name not in functions or functions[name].get('asm_source'))
        assert offset % 4 == 0 and 0 <= offset <= functions[caller]['size'] - 4
    for caller, sites in SITES.items():
        for symbol, hi, lo in sites:
            assert symbol in bindings
            assert hi % 4 == lo % 4 == 0 and 0 <= hi < lo <= functions[caller]['size'] - 4
    assert profile.omitted_arrays <= ARRAY_CALLERS
    assert (ARRAY_CALLERS - profile.omitted_arrays) <= functions.keys()
    objects, words, aliases, readers = data_profile(profile)
    assert readers.keys() <= functions.keys()
    assert ('hmdMin' in objects) == ('hmdMax' in objects) == ('EGSAnimHMDCreate' in readers)
    assert {'WeaponGetTip', 'WeaponReplace', 'WeaponTaser', 'CASGetAnimSequence'} <= readers.keys()
    for symbol, _, _ in objects.values():
        assert symbol in bindings
        assert any(symbol == s for sites in readers.values() for _, s, _ in sites)
    for record in words.values():
        assert record['load'][0] in functions and record['store'][0] in functions
    for pair in aliases.values():
        assert all(caller in functions for _, caller, _, _ in pair)
    config = joint.read_json(joint.US_CONFIG)
    sources = {r['name']: r for r in load_main_data(config)['objects']}
    us_symbols = joint.read_json(joint.ROOT / config['global_symbols_inventory'])['global_symbols']
    us = {r['name']: r for r in us_symbols}
    regional = {r['name']: r for r in ledger['global_symbols']}
    assert direct_words(words, sources, us, regional).keys() == words.keys()
    assert paired_words(aliases, sources, us, regional).keys() == aliases.keys()
    expected = {joint.VERSION: (71, 5), 'SCES_019.10_MAIN': (46, 4)}
    assert (len(words), len(aliases)) == expected.get(key, (44, 4))


@pytest.mark.parametrize('fault', ['solver', 'hi', 'lo', 'missing', 'duplicate'])
def test_collision_parameters_require_paired_operands_and_the_solver_call(fault):
    from pal_storage import checked_sites
    params = 'SfCollisionSolveParams_8011E980'
    rows = 'SfCollisionSolveRows_8011E940'
    solver = 'EGSMathINT_SolveLinear2VectorEquationForParameters'
    symbols = [{'name': s} for s in ('', params, rows, solver)]
    refs = [(0x6fc, 1, 5), (0x700, 1, 6), (0x704, 2, 5), (0x708, 2, 6),
            (0x70c, 3, 4), (0x714, 1, 5), (0x718, 1, 6)]

    def inspect():
        raw = b''.join(struct.pack('<II', site, index << 8 | kind) for site, index, kind in refs)
        return checked_sites('sub_8007159C', {'sections': [{'name': '.rel.text', 'data': raw}], 'symbols': symbols})

    assert inspect()[0x70c] == (solver, 4)
    if fault == 'solver':
        symbols[3]['name'] = 'EGSMathFIXDiv'
    elif fault == 'hi':
        refs[0] = (0x6fc, 2, 5)
    elif fault == 'lo':
        refs[1] = (0x700, 1, 5)
    elif fault == 'missing':
        refs.pop()
    else:
        refs.append(refs[0])
    with pytest.raises(ValueError):
        inspect()


def test_joystick_row_transfer_keeps_the_gap_and_respects_both_startup_ranges():
    from pal_storage import transfer
    left, right = {'mJoyBtnInfo': 0x1000}, {'mJoyBtnInfo': 0x8000}
    source = ('MAIN', 'JoystickCopyConfig0To7', 8, 'mJoyBtnInfo')
    proof = (0x1000 + 7 * 384, 384, source)
    us, pal = (0x1000, 0x1c00), (0x8000, 0x8c00)
    assert transfer(proof, left, right, us, pal) == ((0x8a80, 384), source + (7 * 384,))
    with pytest.raises(ValueError):
        transfer(proof, left, right, (0x1000, 0x1bff), pal)
    with pytest.raises(ValueError):
        transfer(proof, left, right, us, (0x8000, 0x8bff))
    with pytest.raises(ValueError):
        transfer(proof, left, {'mJoyBtnInfo': 0x7fff}, us, pal)


def test_pal_array_proofs_require_both_ledgers_and_exclude_unreviewed_groups(monkeypatch):
    import pal_storage as storage

    symbol = 'losHitArray'
    hit = (0x8012c170, 1600, ('MAIN', 'GTELOSFinish', 0x1fc, symbol))
    sector = (0x8012fc08, 160, ('MAIN', 'EGSDisplayLOSSectorPolys', 0x2dc, 'losSectorHitArray'))
    us = [dict(name=symbol, address='0x8012c170', size=1600)]
    pal = dict(global_symbols=[dict(name=symbol, address='0x8012ce38', size=1600)])

    def proofs(rows):
        monkeypatch.setattr(storage, 'ARRAY_PROOFS', {lambda targets: rows: {symbol}})
        return list(storage.array_proofs({}, us, pal))

    assert proofs([sector, hit]) == [hit]
    with pytest.raises(ValueError, match='Missing PAL array proof'):
        proofs([sector])
    for invalid in ((hit[0] + 4, *hit[1:]), (hit[0], 1520, hit[2]), sector[:2] + (hit[2],)):
        with pytest.raises(ValueError, match='Different PAL array extent'):
            proofs([invalid])
    with pytest.raises(ValueError, match='Different PAL array extent'):
        proofs([hit, hit])
    pal['global_symbols'][0]['size'] = 1520
    with pytest.raises(ValueError, match='Different PAL array extent'):
        proofs([hit])


def test_pal_array_readers_must_retain_named_relocation_pairs():
    from pal_storage import checked_sites

    def reader(second):
        data = struct.pack('<IIII', 4, 0x105, 0xc, second)
        symbols = [{}, {'name': 'gHAnimationArray'}, {'name': 'gCallbackArray'}]
        return checked_sites('EGSHAnimationInit', {'sections': [{'name': '.rel.text', 'data': data}],
                                                  'symbols': symbols})

    assert reader(0x106)[0xc] == ('gHAnimationArray', 6)
    for wrong in (0x206, 0x107):
        with pytest.raises(ValueError, match='Unconfirmed storage reference'):
            reader(wrong)
