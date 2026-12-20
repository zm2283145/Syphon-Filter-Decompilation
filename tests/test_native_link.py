import shutil
import struct
import subprocess

import pytest

import matching
import native_link as joint
import native_priorities
import native_sdk
from psyq_lib import Module, Obj, Section, parse_obj


def unit(name, addr, code=True, **bindings):
    return joint.Unit('MAIN', dict(name=name, address=addr, size=8), None, code, bindings)


def test_movie_decoder_data_requires_contiguous_initialized_owners_in_its_bank():
    units = [unit('first', 0x1000, False), unit('last', 0x1008, False)]
    units[0].bank = 'MOVIE'
    targets = {('MOVIE', 'first'): b'a' * 8, ('MOVIE', 'last'): b'b' * 8}
    expected = b'a' * 8 + b'b' * 4
    assert native_sdk.section_owners(units, targets, 0x1000, expected, 'MOVIE') is None
    units[1].bank = 'MOVIE'
    units[1].storage = True
    assert native_sdk.section_owners(units, targets, 0x1000, expected, 'MOVIE') is None
    units[1].storage = False
    assert native_sdk.section_owners(units, targets, 0x1000, expected, 'MOVIE') == [(0x1000, 0), (0x1008, 1)]
    with pytest.raises(ValueError, match='placement mismatch'):
        native_sdk.section_owners(units, targets, 0x1000, expected[:-1] + b'c', 'MOVIE')


def test_movie_card_bss_needs_two_independent_references_in_the_zero_tail():
    obj = Obj()
    text = Section(1, '.text', 0, 4)
    bss = Section(2, '.bss', 0, 4)
    bss.bss = 16
    obj.sections = {1: text, 2: bss}
    base = 0x80140000
    text.data = struct.pack('<4I', 0x3c020000, 0x8c420000, 0x3c030000, 0xac62000c)
    raw = bytearray(struct.pack('<4I', 0x3c028014, 0x8c420010, 0x3c038014, 0xac62001c)) + bytes(16)
    ref = ('secbase', 2)
    shifted = (('op', 0x2c), ('const', 12), ref)
    text.patches = [(0, 0x52, ref), (4, 0x54, ref), (8, 0x52, shifted), (12, 0x54, shifted)]

    def check(end=32):
        return joint.movie_card_storage(obj, text, bss, base, base + 16, raw, base,
                                        (base + 16, base + end), 'LIBCARD:PATCH')

    assert check()['references'] == [(0, 4, 0), (8, 12, 12)]
    with pytest.raises(ValueError, match='Invalid MOVIE card BSS'):
        check(31)
    raw[31] = 1
    with pytest.raises(ValueError, match='Invalid MOVIE card BSS'):
        check()
    raw[31] = 0
    raw[12] ^= 4
    with pytest.raises(ValueError, match='Unconfirmed MOVIE card BSS'):
        check()
    raw[12] ^= 4
    text.patches = text.patches[:2]
    with pytest.raises(ValueError, match='Unconfirmed MOVIE card BSS'):
        check()


def test_movie_end_tail_uses_both_existing_data_objects_and_the_original_pairs():
    text = Section(1, '.text', 0, 4)
    text.data = bytearray(128)
    base = 0x80141960
    units = [unit('first', base + 112, False), unit('last', base + 124, False)]
    targets = {}
    for u, off, hi, length in zip(units, (112, 124), (36, 44), (12, 4)):
        u.bank = 'MOVIE'
        u.row['size'] = length
        targets['MOVIE', u.name] = bytes(length)
        expr = (('op', 0x2c), ('const', off), ('secbase', 1))
        text.patches.extend([(hi, 0x52, expr), (hi + 4, 0x54, expr)])

    def check():
        return joint.movie_card_tail(text, base, 112, units, targets)

    assert check() == [0, 1]
    start = unit('_ExitCard', base)
    start.row['size'] = 112
    payload, refs = native_sdk.translate(Obj(), text, [start] + units, start)
    assert len(payload) == 112
    assert refs == ['.reloc _ExitCard+36,R_MIPS_HI16,first', '.reloc _ExitCard+40,R_MIPS_LO16,first',
                    '.reloc _ExitCard+44,R_MIPS_HI16,last', '.reloc _ExitCard+48,R_MIPS_LO16,last']
    units[1].bank = 'INIT'
    with pytest.raises(ValueError, match='Missing MOVIE END data'):
        check()
    units[1].bank = 'MOVIE'
    text.data[112] = 1
    with pytest.raises(ValueError, match='Unexpected MOVIE END tail'):
        check()
    text.data[112] = 0
    text.patches.pop()
    with pytest.raises(ValueError, match='Unexpected MOVIE END reference'):
        check()


def test_movie_coverage_rejects_overlap_gaps_and_code_claims_on_the_end_tail():
    scope = dict(load_address=0x1000, code=[dict(file_offset=8, size=8)], storage_bounds=(0x1018, 0x1030))
    prefix = unit('prefix', 0x1000, False)
    code = unit('movie', 0x1008)
    tail = unit('suffix', 0x1010, False)
    units = [prefix, code, tail]
    for u in units:
        u.bank = 'MOVIE'
    joint.check_movie_coverage(scope, units)
    with pytest.raises(ValueError, match='Incomplete initialized MOVIE image'):
        joint.check_movie_coverage(scope, units[:-1])
    for addr in (0x100c, 0x1014):
        tail.row['address'] = addr
        with pytest.raises(ValueError, match='Invalid linked MOVIE span'):
            joint.check_movie_coverage(scope, units)
    tail.row['address'] = 0x1010
    tail.code = True
    with pytest.raises(ValueError, match='Invalid linked MOVIE span'):
        joint.check_movie_coverage(scope, units)


def test_movie_reset_requires_the_control_pointer_and_the_taken_path_store():
    decoder = unit('DecDCToutCallback', 0x8013ec6c)
    decoder.bank = 'MOVIE'
    decoder.row['module'] = 'LIBPRESS'
    content = bytearray(0x3f4)
    struct.pack_into('<4I', content, 0x38, 0x10a2001b, 0x3c028000, 0x0800003e, 0)
    struct.pack_into('<4I', content, 0xa8, 0x3c030000, 0x8c630144, 0, 0xac620000)
    imports = {('__sf_movie_80141a3c', 6, 0x144)}
    assert joint.movie_reset_bit(decoder, content, 0x3c, imports)
    assert not joint.movie_reset_bit(decoder, content, 0x3c, set())
    content[0xb4] = 4
    assert not joint.movie_reset_bit(decoder, content, 0x3c, imports)


def test_closed_cycle_lost_when_an_import_has_no_provider():
    units = {0: unit('caller', 0x1000), 1: unit('callee', 0x2000, unknown=0x3000)}
    imports = {0: {('callee', 4, 0)}, 1: {('caller', 4, 0)}}
    assert joint.close(units, imports)[0] == [0, 1]
    imports[1].add(('unknown', 7, 0))
    assert joint.close(units, imports) == ([], {}, {0: 'callee', 1: 'unknown'})


def test_priority_counts_cycle_and_diamond_once_and_requires_both_roots():
    units = [unit('a', 0x1000), unit('b', 0x2000), unit('caller', 0x3000),
             unit('other', 0x4000), unit('table', 0x5000, False)]
    imports = {0: {('b', 4, 0)}, 1: {('a', 4, 0), ('x', 6, 0)},
               2: {('a', 4, 0), ('b', 4, 0), ('table', 6, 0)},
               3: {('x', 6, 0), ('y', 6, 0)}, 4: {('y', 2, 0)}}
    trace = {}
    args = dict(enumerate(units)), imports
    result = joint.select_providers(*args, trace)
    assert result == joint.select_providers(*args)
    report = {'MAIN': {'excluded': {units[k].name: n for k, n in result[2].items()}}}
    ranked = native_priorities.rank(units, imports, report, {'MAIN': trace})
    assert ranked['cycles'] == [['MAIN:a', 'MAIN:b']]
    assert [(r['code'], r['still_blocked']) for r in ranked['singles']] == [(16, 16), (0, 16)]
    assert ranked['bundles'][0]['code'] == 32


def test_priority_keeps_displaced_table_dependency_behind_a_name_collision():
    units = [unit('label', 0x1000, False), unit('data', 0x2000, False),
             unit('table', 0x2008, False), unit('hook', 0x3000, label=0x2000),
             unit('read', 0x4000, label=0x2000)]
    imports = {0: set(), 1: set(), 2: {('callback', 2, 0)},
               3: {('label', 6, 8)}, 4: {('label', 6, 0)}}
    trace = {}
    _, _, missing = joint.select_providers(dict(enumerate(units)), imports, trace)
    report = {'MAIN': {'excluded': {units[k].name: n for k, n in missing.items()}}}
    ranked = native_priorities.rank(units, imports, report, {'MAIN': trace})
    assert ranked['singles'][0]['functions'] == ['MAIN:read']
    assert ranked['bundles'][0]['functions'] == ['MAIN:hook', 'MAIN:read']


def test_priority_follows_rejected_main_call_but_not_another_bank():
    units = [unit('main', 0x1000, field=0x2000)]
    imports = {0: {('field', 6, 0)}}
    traces, report = {}, {}
    for k, bank in enumerate(('MAIN', 'A', 'B')):
        if k:
            units.append(unit('caller', 0x3000, local=0x4000, alias=0x1000))
            units[k].bank = bank
            imports[k] = {('local', 6, 0), ('alias', 4, 0)}
        traces[bank] = {}
        _, _, missing = joint.select_providers({k: units[k]}, imports, traces[bank])
        report[bank] = {'excluded': {units[k].name: missing[k]}}
    ranked = native_priorities.rank(units, imports, report, traces)
    assert ranked['singles'][0]['functions'] == ['MAIN:main']
    assert ranked['singles'][0]['still_blocked'] == 16
    assert [r['functions'] for r in ranked['bundles']] == [
        ['A:caller', 'MAIN:main'], ['B:caller', 'MAIN:main']]


def test_split_data_bindings_still_require_a_provider():
    a = unit('a', 0x1000, False, callback=0x2004)
    b = unit('b', 0x1008, False)
    joint.share_data_bindings([a, b])
    imports = {0: {('callback', 2, 0)}, 1: set()}
    assert not joint.close({0: b}, imports)[0]
    assert joint.close({0: b, 1: unit('fn', 0x2000)}, imports)[0] == [0, 1]
    b.bindings['callback'] = 0x2000
    with pytest.raises(ValueError, match='Conflicting native data'):
        joint.share_data_bindings([a, b])


def test_overlapping_data_view_cannot_double_count_a_closed_table():
    fn = unit('fn', 0x1000)
    fn.table = dict(address=0x2000, size=4)
    units = {0: fn, 1: unit('view', 0x2000, False), 2: unit('reader', 0x3000)}
    imports = {0: set(), 1: set(), 2: {('view', 6, 4)}}
    assert joint.select_providers(units, imports)[0] == [0]
    imports[0].add(('unknown', 4, 0))
    assert joint.select_providers(units, imports)[0] == [1, 2]


def test_sdk_relocation_uses_section_partition_not_retail_operand():
    first, second = unit('first', 0x1000), unit('second', 0x1008)
    text = Section(1, '.text', 0, 4)
    text.data = bytearray(struct.pack('<4I', 0x0c000003, 0, 0, 0))
    text.patches = [(0, 0x4a, (('op', 0x2c), ('const', 12), ('secbase', 1)))]
    payload, relocs = native_sdk.translate(Obj(), text, [first, second], first)
    assert payload == struct.pack('<II', 0x0c000001, 0)
    assert relocs == ['.reloc first+0,R_MIPS_26,second']
    text.patches = [(0, 0x4a, (('op', 0x2c), ('const', 16), ('secbase', 1)))]
    assert native_sdk.translate(Obj(), text, [first, second], first) is None


def test_private_sdk_table_requires_contiguous_native_owners_and_real_text():
    text = Section(1, '.text', 0, 4)
    text.data = bytes(8)
    table = Section(2, '.rdata', 0, 4)
    table.data = bytes(12)
    table.patches = [(8, 0x10, (('op', 0x2c), ('const', 4), ('secbase', 1)))]
    code = unit('routine', 0x80010000)
    code.row.update(library='TEST.LIB', module='TEST')
    obj = Obj()
    obj.sections = {1: text, 2: table}
    units = [code, unit('a', 0x2000, False), unit('b', 0x2008, False)]
    targets = {('MAIN', 'a'): bytes(8), ('MAIN', 'b'): struct.pack('<II', code.start + 4, 0)}
    assert native_sdk.private_section(table, text, [code], units[:2], targets, 0x2000, obj) is None
    assert native_sdk.private_section(table, text, [code], units, targets, 0x2000, obj) == {1, 2}
    assert units[2].bindings == {'D_80010004': code.start + 4}
    targets['MAIN', 'b'] = bytes(8)
    with pytest.raises(ValueError, match='placement mismatch'):
        native_sdk.private_section(table, text, [code], units, targets, 0x2000, obj)
    table.patches = [(0, 16, ('secbase', 2)), (4, 16, ('sym', 3))]
    obj.xrefs[3] = 'routine'
    targets['MAIN', 'a'] = struct.pack('<II', 0x2000, code.start)
    assert native_sdk.private_section(table, text, [code], units[1:], targets, 0x2000, obj) is None
    assert native_sdk.private_section(table, text, [code], units, targets, 0x2000, obj) == {1, 2}


def test_sdk_suffix_cannot_supply_unowned_prefix_or_one_past():
    obj = Obj()
    text = Section(1, '.text', 0, 4)
    data = Section(2, '.data', 0, 4)
    data.data = bytes(16)
    obj.sections[2] = data
    def resolve(offset):
        expr = (('op', 44), ('const', offset), ('secbase', 2))
        return native_sdk.operand(expr, obj, text, [], {2: ('suffix', 8)})
    assert resolve(4) is None
    assert resolve(12) == ('suffix', 4)
    assert resolve(16) is None


def test_sdk_missing_peer_prunes_whole_section_and_callers():
    caller, entry = unit('caller', 0x1000), unit('entry', 0x2000)
    entry.peers = {1, 2}
    assert not joint.close({0: caller, 1: entry}, {0: {('entry', 4, 0)}, 1: set()})[0]


def test_sdk_common_requires_consensus_and_real_allocation(tmp_path):
    obj = parse_obj(b'LNK\x02' + struct.pack('<BHHIB', 48, 7, 1, 26, 5) + b'field\0')
    assert obj.xdefs[7] == ('field', 1, None)
    obj.sections[1] = Section(1, '.bss', 0, 4)
    archives = {tmp_path / 'TEST.LIB': [Module('alloc', [], obj)]}
    sites = {'field': {0x80130000: {'one': (0, 4, 0)}}}
    assert not list(native_sdk.storage_proofs(archives, sites))
    sites['field'][0x80130000]['two'] = (16, 20, 4)
    assert list(native_sdk.storage_proofs(archives, sites))[0][:3] == ('field', 0x80130000, 26)
    assert not list(native_sdk.storage_proofs({}, sites))
    assert not list(native_sdk.storage_proofs({tmp_path / 'TEST.LIB': [Module('a', [], obj),
                                                                       Module('b', [], obj)]}, sites))
    sites['field'][0x80130004] = {'three': (0, 4, 0)}
    assert not list(native_sdk.storage_proofs(archives, sites))


def test_sdk_common_displacement_and_wrong_opcode():
    obj = Obj()
    obj.xrefs[1] = 'record'
    text = Section(1, '.text', 0, 4)
    expr = (('op', 0x2c), ('const', 20), ('sym', 1))
    text.patches = [(0, 0x52, expr), (4, 0x54, expr)]
    text.data = struct.pack('<II', 0x3c020000, 0x84430014)
    raw = struct.pack('<II', 0x3c028013, 0x8443fffc)
    assert list(native_sdk.storage_references(obj, text, raw)) == [('record', 0x8012ffe8, 0, 4, 20)]
    assert not list(native_sdk.storage_references(obj, text, struct.pack('<II', 0x3c038013, 0x8443fffc)))
    with pytest.raises(ValueError, match='differs from archive'):
        list(native_sdk.storage_references(obj, text, struct.pack('<II', 0x3c028013, 0x8444fffc)))


def test_signed_divide_guard_does_not_exempt_other_lui_instructions():
    guard = struct.pack('<6I', 0x2401ffff, 0x14410004, 0x3c018000, 0x14810002, 0, 0x6000d)
    assert joint.divide_guard(guard, 8)
    assert not joint.divide_guard(guard[:-4] + bytes(4), 8)


def test_alias_requires_resident_bytes_and_calls_require_code():
    units = {0: unit('caller', 0x1000, field=0x2004), 1: unit('record', 0x2000, False)}
    imports = {0: {('field', 6, 0)}, 1: set()}
    assert joint.close(units, imports) == ([0, 1], {'field': (1, 0x2004)}, {})
    for ref in [('field', 6, 4), ('record', 4, 0), ('record', 7, -4)]:
        assert joint.close(units, {0: {ref}, 1: set()})[0] == [1]
    units[0].bindings['record'] = None  # Named peer bank, not this resident record.
    assert joint.close(units, {0: {('record', 2, 0)}, 1: set()})[0] == [1]


def test_span_lookup_rejects_gaps_and_handles_adjacent_displaced_targets():
    units = {0: unit('caller', 0x4000, field=0), 1: unit('first', 0x1000, False),
             2: unit('next', 0x1008, False), 3: unit('last', 0x1020, False)}
    imports = {k: set() for k in units}
    for address in (0xfff, 0x1000, 0x1007, 0x1008, 0x100f, 0x1010, 0x101f, 0x1020, 0x1027, 0x1028, 0x5000):
        owner = next((k for k in (1, 2, 3) if units[k].start <= address < units[k].start + 8), None)
        for base in (address, 0x1000, 0x1020):
            units[0].bindings['field'] = base
            imports[0] = {('field', 6, address - base)}
            trace = {}
            active, aliases, _ = joint.close(units, imports, trace)
            assert (0 in active) == (owner is not None)
            if owner is not None:
                assert trace['edges'][0] == {aliases['field'][0], owner}
            else:
                assert not aliases


def test_level_calls_need_explicit_init_entry_and_its_closed_dependencies():
    caller = unit('level', 0x1000, entry=None)
    caller.bank = 'MUSEUM'
    caller.row['external_functions'] = [dict(name='entry', address=0x2000, bank='INIT')]
    units = {0: caller, 1: unit('constructor', 0x2000), 2: unit('text', 0x2100, False),
             3: unit('unused', 0x2200)}
    for k in (1, 2, 3):
        units[k].bank = 'INIT'
    imports = {0: {('entry', 4, 0)}, 1: {('text', 6, 0)}, 2: set(), 3: set()}
    trace = {}
    keys, _, _ = joint.select_providers({k: units[k] for k in (1, 2, 3)}, imports, trace)
    assert joint.init_dependencies(units, [0], imports, set(keys), trace['edges']) == [1, 2]
    assert joint.init_dependencies(units, [0], imports, {2, 3}, trace['edges']) == []
    assert joint.close(units, imports)[1] == {'entry': (1, 0x2000)}
    for ref in (('entry', 4, 4), ('entry', 6, 0), ('constructor', 4, 0), ('text', 6, 0)):
        assert 0 not in joint.close(units, {**imports, 0: {ref}})[0]
    units[1].bank = 'PARK2'
    assert 0 not in joint.close(units, imports)[0]


def test_map_cannot_substitute_an_object_at_the_same_address():
    units = {0: unit('a', 0x1000)}
    with pytest.raises(ValueError, match='provider'):
        joint.check_map(' .text  0x1000  0x8  1.o\n', units, [0])


def test_displaced_array_access_needs_both_data_labels():
    units = {0: unit('caller', 0x1000), 1: unit('base', 0x2000, False), 2: unit('tail', 0x2008, False)}
    imports = {0: {('base', 6, 9)}, 1: set(), 2: set()}
    assert joint.close(units, imports)[0] == [0, 1, 2]
    imports[2].add(('unknown', 2, 0))
    assert joint.close(units, imports)[0] == [1]


def test_spu_queue_requires_both_halfword_indices():
    text = bytearray(0xac)
    struct.pack_into('<I', text, 0x98, 0x00061840)
    struct.pack_into('<I', text, 0xa0, 0x24a5fe78)
    assert not joint.spu_queue_index(text, 0xa0)
    struct.pack_into('<I', text, 0xa8, 0x00072040)
    assert joint.spu_queue_index(text, 0xa0)


def test_page_map_requires_both_bank_clears():
    raw = bytearray(0x14c)
    struct.pack_into('<9I', raw, 0x3c, 0x0000a021, 0x3c168012, 0x26d67ca8, 0x2411001f,
                     0x26c2001f, 0xa0400000, 0x2631ffff, 0x0621fffd, 0x2442ffff)
    struct.pack_into('<4I', raw, 0x13c, 0x26940020, 0x2a820040, 0x1440ffc0, 0x26d60020)
    targets = {('INIT', 'InitStreaming'): raw}
    assert next(joint.display_storage(targets))[:2] == (0x80127ca8, 64)
    raw[0x140] = 32
    with pytest.raises(ValueError, match='INIT InitStreaming'):
        next(joint.display_storage(targets))


def test_file_and_callback_searches_must_match_initialization():
    raw = bytearray(0x7c)
    struct.pack_into('<7I', raw, 0x20, 0x24020050, 0x3c018012, 0x00220821, 0xac235264,
                     0x2442ffec, 0x0441fffb, 0x00002821)
    struct.pack_into('<4I', raw, 0x44, 0x3c048012, 0x24845260, 0x24830004, 0x8c620000)
    struct.pack_into('<5I', raw, 0x68, 0x24840014, 0x24a50001, 0x28a20005, 0x1440fff6, 0x24630014)
    targets = {('MAIN', 'FindFreeFile'): raw}
    raw[0x70] = 6
    with pytest.raises(ValueError, match='FindFreeFile'):
        next(joint.file_animation_storage(targets))
    raw[0x70] = 5

    raw = bytearray(0x7c)
    struct.pack_into('<7I', raw, 0x20, 0x24020040, 0x3c018013, 0x00220821, 0xac2341e4,
                     0x2442fff0, 0x0441fffb, 0x00002821)
    struct.pack_into('<4I', raw, 0x44, 0x3c048013, 0x248441e0, 0x24830004, 0x8c620000)
    struct.pack_into('<5I', raw, 0x68, 0x24840010, 0x24a50001, 0x28a20005, 0x1440fff6, 0x24630010)
    targets['MAIN', 'FindFreeCallback'] = raw
    pools = joint.file_animation_storage(targets)
    assert next(pools)[:2] == (0x80125260, 100)
    assert next(pools)[:2] == (0x801341e0, 80)
    raw[0x78] = 20
    pools = joint.file_animation_storage(targets)
    next(pools)
    with pytest.raises(ValueError, match='FindFreeCallback'):
        next(pools)


def test_pause_replay_witness_requires_a_zero_start_and_only_proves_one_byte():
    raw = bytearray(0x170)
    struct.pack_into('<I', raw, 0x5c, 0xaf80076c)
    struct.pack_into('<9I', raw, 0xd0, 0x8f83076c, 0xaf820768, 0x3c018013, 0x00230821,
                     0xa0300d08, 0x8f82076c, 0x87830764, 0x24420001, 0xaf82076c)
    struct.pack_into('<10I', raw, 0x148, 0x0c038fcd, 0x00008021, 0x8f82076c, 0, 0x18400012,
                     0, 0x87830764, 0x3c018013, 0x00300821, 0x90250d08)
    targets = {('MAIN', 'PauseMusicUnderscore'): raw}
    assert next(joint.indexed_fields(targets))[:2] == (0x80130d08, 1)
    struct.pack_into('<I', raw, 0x14c, 0x24100001)
    with pytest.raises(ValueError, match='PauseMusicUnderscore'):
        next(joint.indexed_fields(targets))


def test_sector_hit_limit_must_match_the_two_word_stores():
    loop = bytearray(0x50)
    sector = bytearray(0x2ec)
    finish = bytearray(0xc4)
    struct.pack_into('<I', loop, 0x4c, 0xaf800dd0)
    struct.pack_into('<9I', sector, 0x2a0, 0x3c188011, 0x27186a38, 0x8f0e0000, 0x3c0f8013,
                     0x25effc08, 0x29c10014, 0x1020000c, 0x8e2c0000, 0x000e68c0)
    struct.pack_into('<5I', sector, 0x2d8, 0x01ed7820, 0xadf10000, 0xadf20004, 0x25ce0001, 0xaf0e0000)
    struct.pack_into('<5I', finish, 0x50, 0x001410c0, 0x3c038013, 0x2463fc08, 0x00432821, 0x8cb00000)
    struct.pack_into('<I', finish, 0xc0, 0x8ca30004)
    targets = {('MAIN', 'GTELOSLoop'): loop, ('MAIN', 'EGSDisplayLOSSectorPolys'): sector,
               ('MAIN', 'GTELOSFinish'): finish}
    assert next(joint.los_hit_storage(targets))[:2] == (0x8012fc08, 160)
    sector[0x2b4] += 1
    with pytest.raises(ValueError, match='EGSDisplayLOSSectorPolys'):
        next(joint.los_hit_storage(targets))


def test_hip_motion_stores_leave_every_fourth_byte_unclaimed():
    raw = bytearray(0x214)
    struct.pack_into('<4I', raw, 0x15c, 0x00008021, 0x3c039249, 0x34632493, 0x26140001)
    struct.pack_into('<I', raw, 0x190, 0x00109880)
    for offset, store in ((0x19c, 0xa0229408), (0x1d0, 0xa0229409), (0x1fc, 0xa023940a)):
        struct.pack_into('<3I', raw, offset, 0x3c018012, 0x00330821, store)
    struct.pack_into('<3I', raw, 0x208, 0x02808021, 0x2a02000e, 0x1440ffd4)
    targets = {('MAIN', 'CASGetHipMotion'): raw}
    spans = list(joint.hip_motion_storage(targets))
    assert len(spans) == 14
    assert spans[0][:2] == (0x80119408, 3)
    assert spans[-1][:2] == (0x8011943c, 3)
    raw[0x204] += 1
    with pytest.raises(ValueError, match='CASGetHipMotion'):
        list(joint.hip_motion_storage(targets))


def test_icon_position_walk_must_include_icon_zero():
    update = bytearray(0x6e4)
    struct.pack_into('<3I', update, 0x6a4, 0x00008821, 0x3c108012, 0x2610b38c)
    struct.pack_into('<8I', update, 0x6c4, 0x02002021, 0x02402821, 0x0c00e62a, 0x02603021,
                     0x26310001, 0x2a220017, 0x1440fff9, 0x2610000c)
    setter = struct.pack('<12I', 0, 0x00803821, 0x84e20000, 0x00004021, 0x00a25823, 0x84e20002,
                         0x8ce30004, 0, 0x18600010, 0x00c25023, 0x00004821, 0x8ce40008)
    targets = {('MAIN', 'InterfaceModeRadarAnimate'): update, ('MAIN', 'SpriteSetMultiXY'): setter}
    assert next(joint.strip_storage(targets))[:2] == (0x8011b38c, 276)
    update[0x6ac] += 12
    with pytest.raises(ValueError, match='InterfaceModeRadarAnimate'):
        next(joint.strip_storage(targets))


def test_interface_sprite_getter_must_match_the_creation_stride():
    setup = bytearray(0x118)
    struct.pack_into('<3I', setup, 0x10, 0x00008821, 0xafb40060, 0x0000a021)
    struct.pack_into('<9I', setup, 0x68, 0x3c028012, 0x244295d8, 0x02828021, 0x02002821,
                     0x24060080, 0x24070080, 0xafa00010, 0x0c037848, 0xafa00014)
    struct.pack_into('<I', setup, 0xbc, 0xa2020014)
    struct.pack_into('<5I', setup, 0x104, 0x2694002c, 0x26310001, 0x2a220040, 0x1440ffc8, 0x26730004)
    getter = bytearray(struct.pack('<9I', 0x00041040, 0x00441021, 0x00021080, 0x00441023,
                                   0x00021080, 0x3c038012, 0x246395d8, 0x03e00008, 0x00431021))
    targets = {('MAIN', 'SpriteSetupInterface'): setup, ('MAIN', 'SpriteGet'): getter}
    assert next(joint.interface_storage(targets))[:2] == (0x801195d8, 2816)
    getter[0x10] = 0x40
    with pytest.raises(ValueError, match='SpriteGet'):
        next(joint.interface_storage(targets))


def test_init_target_argument_requires_the_matching_main_record_extent():
    init = bytearray(0x60)
    main = bytearray(0x1e0)
    struct.pack_into('<5I', init, 0x4c, 0x3c058013, 0x24a5c8b0, 0x00003021, 0x0c00c9e1, 0x00003821)
    struct.pack_into('<I', main, 0x10, 0x00a08021)
    struct.pack_into('<5I', main, 0x24, 0x1600000b, 0xafbf0020, 0x0c037905, 0x240400d8, 0x00408021)
    struct.pack_into('<I', main, 0x54, 0xae500014)
    struct.pack_into('<I', main, 0x1bc, 0xae0000d4)
    struct.pack_into('<I', main, 0x1dc, 0xa6020000)
    targets = {('INIT', 'InitConfigureSwitchObject'): init, ('MAIN', 'TargetInitGobj'): main}
    assert next(joint.target_storage(targets))[:2] == (0x8012c8b0, 216)
    main[0x30] -= 4
    with pytest.raises(ValueError, match='TargetInitGobj'):
        next(joint.target_storage(targets))
    main[0x30] += 4
    init[0x58] += 1
    with pytest.raises(ValueError, match='InitConfigureSwitchObject'):
        next(joint.target_storage(targets))


def test_overlay_target_needs_the_static_argument_and_full_bank_extent(monkeypatch):
    monkeypatch.setattr(joint, 'target_record_size', lambda targets: 216)
    code = bytearray(0x1ec)
    struct.pack_into('<7I', code, 0x1d0, 0x3c058015, 0x24a5b9d4, 0x00003021, 0x00003821,
                     0x2402000c, 0x0c00c9e1, 0xa2220022)
    targets = {('BASEEXT', 'ALERTLIGHTObjDispatch'): code}
    bounds = {'BASEEXT': (0x8014b954, 0x8014baac)}
    assert next(joint.overlay_storage(targets, bounds))[:2] == (0x8014b9d4, 216)
    with pytest.raises(ValueError, match='BASEEXT'):
        next(joint.overlay_storage(targets, {'BASEEXT': (0x8014b954, 0x8014baab)}))
    code[0x1d4] += 4
    with pytest.raises(ValueError, match='ALERTLIGHTObjDispatch'):
        next(joint.overlay_storage(targets, bounds))


def test_menu_reset_excludes_the_separate_title_id():
    code = bytearray(0x64)
    struct.pack_into('<8I', code, 0x44, 0x3403ffff, 0x24110022, 0x3c028014, 0x2442644c,
                     0xa4430000, 0x2631ffff, 0x0621fffd, 0x2442fffe)
    targets = {('MENU', 'MenuBuildItems'): code}
    start, size, _ = next(joint.menu_storage(targets))
    assert (start, start + size) == (0x80146408, 0x8014644e)
    code[0x60] = 0xfc
    with pytest.raises(ValueError, match='MenuBuildItems'):
        next(joint.menu_storage(targets))


def test_controller_status_does_not_own_the_gap_to_the_next_port():
    read, status = bytearray(0x50), bytearray(0x50)
    struct.pack_into('<3I', read, 4, 0x2ca20008, 0x14400009, 0xafbf0010)
    struct.pack_into('<3I', status, 4, 0x2c820008, 0x14400009, 0xafbf0010)
    struct.pack_into('<7I', read, 0x30, 0x00051100, 0x00451023, 0x00021080,
                     0x3c038012, 0x24632478, 0x00431021, 0xac820000)
    struct.pack_into('<8I', status, 0x30, 0x00041100, 0x00441023, 0x00021080,
                     0x3c018012, 0x00220821, 0x90232478, 0x00001021, 0xa0a30000)
    targets = {('MAIN', 'EGSDeviceControllerRead'): read, ('MAIN', 'EGSDeviceControllerGetStatus'): status}
    fields = list(joint.controller_storage(targets))
    assert len(fields) == 8 and fields[-1][:2] == (0x8012261c, 1)
    assert sum(size for _, size, _ in fields) == 8
    read[4] = 7
    with pytest.raises(ValueError, match='EGSDeviceControllerRead'):
        list(joint.controller_storage(targets))


def test_controller_poll_checks_both_direct_paths_and_only_live_slots():
    code = bytearray(0x134)
    struct.pack_into('<I', code, 0x10, 0x241200b4)
    struct.pack_into('<II', code, 0xcc, 0x08000044, 0x265200f0)
    struct.pack_into('<I', code, 0x10c, 0x265200f0)
    struct.pack_into('<4I', code, 0x124, 0x26100001, 0x2a020002, 0x1440ffca, 0x26310022)
    for offset, addend, first in [(0xf0, -119, 61), (0xfc, -59, 121), (0x108, 1, 181)]:
        struct.pack_into('<III', code, offset - 8, 0x3c010000, 0x00320821, 0xa0200000 | (addend & 0xffff))
        assert joint.pad_clear_destinations(code, offset, addend) == (first, first + 240)
        with pytest.raises(ValueError, match='direct-pad store'):
            joint.pad_clear_destinations(code, offset, addend + 1)
        for index in (0x10, 0xcc, 0xd0, offset - 4, offset, 0x10c, 0x128, 0x12c, 0x130):
            code[index] ^= 1
            with pytest.raises(ValueError, match='direct-pad store'):
                joint.pad_clear_destinations(code, offset, addend)
            code[index] ^= 1


def test_packet_storage_rejects_controller_init_with_wrong_port_stride():
    init = bytearray(0x20)
    struct.pack_into('<4I', init, 0x10, 0x3c048012, 0x24842658, 0x0c040555, 0x24850020)
    with pytest.raises(ValueError, match='EGSDeviceControllerInit'):
        list(joint.pad_packet_storage({('MAIN', 'EGSDeviceControllerInit'): init}))


def test_movie_probe_rejects_a_different_resident_bank():
    foreign = unit('MoviePlayNextFrame', 0x8013e578)
    foreign.bank = 'TCACHE'
    with pytest.raises(ValueError, match='MOVIE resident'):
        joint.movie_calls(None, [foreign], [0], {}, {}, None)


def test_free_list_terminator_must_be_in_the_last_initialized_node():
    init = bytearray(0x94)
    struct.pack_into('<11I', init, 4, 0x00001821, 0x3c028012, 0x24422a94, 0x2445ffe8, 0x00402021,
                     0x286227cc, 0x10400006, 0, 0x3c018012, 0x00230821, 0xac242a90)
    struct.pack_into('<8I', init, 0x38, 0x3c018012, 0x00230821, 0xac202a90, 0x10600006, 0,
                     0x3c018012, 0x00230821, 0xac252a8c)
    struct.pack_into('<13I', init, 0x60, 0x3c018012, 0xac202a8c, 0x3c018012, 0x00230821,
                     0xac202a88, 0x2463000c, 0x24a5000c, 0x286227d8, 0x1440ffe5, 0x2484000c,
                     0x3c028012, 0x24422a88, 0xaf820990)
    targets = {('MAIN', 'EGSListInit'): init}
    assert next(joint.list_storage(targets))[:2] == (0x80122a88, 10200)
    init[0x18] += 12
    with pytest.raises(ValueError, match='EGSListInit'):
        next(joint.list_storage(targets))


def test_stream_request_allocator_must_read_the_initialized_free_flag():
    init = bytearray(0x50)
    alloc = bytearray(0xd8)
    struct.pack_into('<3I', init, 0, 0x00002021, 0x2405ffff, 0x00001821)
    struct.pack_into('<10I', init, 0x28, 0x3c018013, 0x00230821, 0xac25bd44, 0x3c018013,
                     0x00230821, 0xac24bd48, 0x24840001, 0x2882001e, 0x1440fff7, 0x24630024)
    struct.pack_into('<4I', alloc, 0x30, 0x3c028013, 0x2442bd28, 0x00628021, 0xae040000)
    struct.pack_into('<11I', alloc, 0xac, 0x00004021, 0x00001821, 0x3c018013, 0x00230821,
                     0x8c22bd44, 0, 0x1440ffda, 0x25080001, 0x2902001e, 0x1440fff8, 0x24630024)
    targets = {('MAIN', 'InitStreamRequests'): init, ('MAIN', 'StreamRequest'): alloc}
    assert next(joint.stream_request_storage(targets))[:2] == (0x8012bd28, 1080)
    alloc[0xbc] += 4
    with pytest.raises(ValueError, match='StreamRequest'):
        next(joint.stream_request_storage(targets))


def test_fake_face_vertices_must_start_after_the_thirty_faces():
    raw = bytearray(0xac)
    struct.pack_into('<8I', raw, 8, 0x00004821, 0x3c028013, 0x2442cd3c, 0x244b0528,
                     0x00402021, 0xac800008, 0x00004021, 0x00093140)
    struct.pack_into('<9I', raw, 0x40, 0x24e70008, 0xaca2001c, 0x24a50004, 0x25080001,
                     0x29020004, 0xa4600000, 0xa4600002, 0x1440fff5, 0xa4600004)
    struct.pack_into('<9I', raw, 0x88, 0x3c018013, 0x00290821, 0xa020d624, 0xac800000,
                     0xac800004, 0x25290001, 0x2922001e, 0x1440ffdd, 0x2484002c)
    targets = {('MAIN', 'CollisionInitFakeFacePool'): raw}
    assert [span[:2] for span in joint.fake_face_storage(targets)] == [
        (0x8012cd3c, 2280), (0x8012d624, 30)]
    raw[0x14] -= 4
    with pytest.raises(ValueError, match='CollisionInitFakeFacePool'):
        list(joint.fake_face_storage(targets))


def test_actor_face_checks_the_one_face_limit_and_omits_vertex_padding():
    face = bytearray(0x358)
    struct.pack_into('<2I', face, 0x60, 0x14400006, 0x00004021)
    struct.pack_into('<12I', face, 0x7c, 0x3c0d8012, 0x25ad1fc4, 0x3c028012, 0x24421fb4, 0x244cffb8,
                     0x00003021, 0x244affec, 0x00404821, 0x24020004, 0x3c018012, 0x00260821, 0xac221fa0)
    struct.pack_into('<11I', face, 0xac, 0x00002821, 0x00083940, 0x01202021, 0x01a01821, 0x00e31021,
                     0xac820000, 0x24840004, 0x24a50001, 0x28a20004, 0x1440fffa, 0x24630008)
    struct.pack_into('<19I', face, 0xd8, 0x2542000c, 0x3c018012, 0x00260821, 0xac221fa8, 0x3c028011,
                     0x24426850, 0x3c018012, 0x00260821, 0x8c231fa8, 0x01021021, 0x3c018012, 0x00260821,
                     0xac221fa4, 0xa4600006, 0x3c018012, 0x00260821, 0x8c221fa4, 0, 0xa0400000)
    struct.pack_into('<3I', face, 0x124, 0x2502ffff, 0x04400006, 0x00cc1021)
    struct.pack_into('<6I', face, 0x144, 0x3c018012, 0x00260821, 0xac201f98, 0x25020001, 0x1c400009, 0)
    struct.pack_into('<8I', face, 0x17c, 0x3c018012, 0x00260821, 0xac201f9c, 0x24c6002c, 0x254a002c,
                     0x25080001, 0x1900ffc1, 0x2529002c)
    struct.pack_into('<13I', face, 0x324, 0x3c028012, 0x8c421fa8, 0, 0xa4400000, 0x3c038012, 0x8c631fa8,
                     0x24021000, 0xa4620002, 0x3c038012, 0x8c631fa8, 0x3c028012, 0x24421f98, 0xa4600004)
    for i, (load, x) in enumerate(((0x1d0, 0x1fc), (0x234, 0x250), (0x288, 0x2a0), (0x2d8, 0x2f0))):
        struct.pack_into('<2I', face, load, 0x3c038012, 0x8c631fb4 + 4 * i)
        struct.pack_into('<I', face, x, 0xa4620000)
        struct.pack_into('<2I', face, x + 12, 0x3c048012, 0x8c841fb4 + 4 * i)
        struct.pack_into('<I', face, x + 24, 0xa4820002)
        struct.pack_into('<2I', face, x + 36, 0x3c048012, 0x8c841fb4 + 4 * i)
        struct.pack_into('<I', face, x + 48, 0xa4820004)
    targets = {('MAIN', 'sub_80097F98'): face}
    assert sorted(span[:2] for span in joint.actor_face_storage(targets)) == [
        (0x80116850, 1), (0x80121f98, 44), (0x80121fc4, 6), (0x80121fcc, 6),
        (0x80121fd4, 6), (0x80121fdc, 6)]
    for offset in [0xd4, 0x120, 0x194, 0x320]:
        face[offset] ^= 4
        with pytest.raises(ValueError, match='sub_80097F98'):
            list(joint.actor_face_storage(targets))
        face[offset] ^= 4


def test_string_setup_requires_two_strided_pairs_and_literal_formats():
    init = bytearray(0x90)
    struct.pack_into('<12I', init, 8, 0x3404ffff, 0x00001821, 0x3c018013, 0x00230821,
                     0xa4240cf8, 0x3c018013, 0x00230821, 0xac200cfc, 0x24630008, 0x28620010,
                     0x1440fff7, 0)
    struct.pack_into('<17I', init, 0x4c, 0x8f850568, 0x10430003, 0, 0x3c078011, 0x24e76378,
                     0x3c068011, 0x8cc6de84, 0x3c048013, 0x24840130, 0x0c03b249, 0, 0x8f850564,
                     0x8f8606e0, 0x3c048012, 0x24847d70, 0x0c03b249, 0)
    writer = bytearray(0x798)
    struct.pack_into('<I', writer, 0x14, 0x0080a021)
    struct.pack_into('<11I', writer, 0x44, 0x80a50000, 0, 0x10a001ff, 0x00009021, 0x2417002d,
                     0x2416002b, 0x24150020, 0x24130030, 0x24020025, 0x14a201ca, 0x02921021)
    struct.pack_into('<I', writer, 0x794, 0xa0450000)
    targets = {('MAIN', 'StringInitMessages'): init, ('MAIN', 'sprintf'): writer,
               ('MAIN', 'D_801161D0'): struct.pack('<I', 0x800128e8), ('MAIN', 'D_800128E8'): b'A',
               ('MAIN', 'D_801161CC'): struct.pack('<I', 0x800128d8), ('MAIN', 'D_800128D8'): b'B'}
    assert [span[:2] for span in joint.string_init_storage(targets)] == [
        (0x80130cf8, 2), (0x80130cfc, 4), (0x80130d00, 2), (0x80130d04, 4),
        (0x80130130, 1), (0x80127d70, 1)]
    for prefix in [b'', b'\0', b'%s']:
        targets['MAIN', 'D_800128D8'] = prefix
        with pytest.raises(ValueError, match='literal first character'):
            list(joint.string_init_storage(targets))
    init[0x28] = 4
    with pytest.raises(ValueError, match='StringInitMessages'):
        list(joint.string_init_storage(targets))


def test_display_backup_requires_two_matching_walks_and_the_last_matrix_word():
    save = bytearray(0x84)
    struct.pack_into('<7I', save, 8, 0x00008021, 0xafb10014, 0x3c118011, 0x26315d74, 0xafb20018,
                     0x3c128013, 0x26520158)
    struct.pack_into('<9I', save, 0x2c, 0x8e220000, 0, 0x1040000e, 0x00109880, 0x8c420000,
                     0x00002821, 0x8c440000, 0x0c036ef5, 0x02403021)
    struct.pack_into('<9I', save, 0x60, 0x94420004, 0x3c018013, 0x00330821, 0xac22c9e8,
                     0x26310004, 0x26100001, 0x2a020002, 0x1440ffeb, 0x26520020)
    restore = bytearray(0x88)
    struct.pack_into('<10I', restore, 8, 0x00008821, 0xafb3001c, 0x3c138013, 0x2673c9e8, 0xafb00010,
                     0x3c108011, 0x26105d74, 0xafb20018, 0x3c128013, 0x26520158)
    struct.pack_into('<9I', restore, 0x34, 0x8e020000, 0, 0x1040000c, 0x00002821, 0x8c420000,
                     0, 0x8c440000, 0x0c037103, 0x02403021)
    struct.pack_into('<9I', restore, 0x64, 0x8e620000, 0, 0xa4620004, 0x26730004, 0x26100004,
                     0x26310001, 0x2a220002, 0x1440ffec, 0x26520020)
    getter = bytearray(0xbc)
    setter = bytearray(0xb4)
    struct.pack_into('<I', getter, 0x14, 0x00c08021)
    struct.pack_into('<I', setter, 0x10, 0x00c08821)
    for word in range(8):
        reg = (word % 4) << 16
        offset = (word // 4) * 0x20 + word % 4 * 4
        struct.pack_into('<I', getter, 0x88 + offset + (4 if word == 7 else 0), 0xae020000 + reg + 4 * word)
        struct.pack_into('<I', setter, 0x84 + offset, 0x8e220000 + reg + 4 * word)
    targets = {('MAIN', 'CameraSaveAndScaleDisplays'): save, ('MAIN', 'CameraUpdateBeforeDisplay'): restore,
               ('MAIN', 'EGSFrameGetMatrix'): getter, ('MAIN', 'EGSFrameSetMatrix'): setter}
    assert [span[:2] for span in joint.camera_backup_storage(targets)] == [(0x80130158, 64), (0x8012c9e8, 8)]
    for name, offset in [('CameraSaveAndScaleDisplays', 0x78), ('CameraUpdateBeforeDisplay', 0x70),
                         ('EGSFrameGetMatrix', 0xb8), ('EGSFrameSetMatrix', 0xb0)]:
        targets['MAIN', name][offset] ^= 4
        with pytest.raises(ValueError, match=name):
            list(joint.camera_backup_storage(targets))
        targets['MAIN', name][offset] ^= 4


def test_electrocution_checks_bone_pairs_and_excludes_current_matrix_padding():
    saved = bytearray(0x48)
    struct.pack_into('<4I', saved, 0x18, 0xaca30000, 0xaca40004, 0xaca60008, 0xaca7000c)
    struct.pack_into('<4I', saved, 0x38, 0xaca30010, 0xaca40014, 0xaca60018, 0xaca7001c)
    restored = bytearray(0x29c)
    for offset, word in [(0x10, 0x00a08821), (0x20, 0x00c08021), (0xdc, 0x8e220000),
                         (0x1e4, 0x8e25001c), (0x280, 0xae020014), (0x28c, 0xae020018), (0x298, 0xae02001c)]:
        struct.pack_into('<I', restored, offset, word)
    for lane in range(9):
        struct.pack_into('<I', restored, 0x150 + lane * 12, 0xa6020000 + lane * 2)
    animate = bytearray(0x664)
    for index, bone in enumerate([0x8c440038, 0x8c440018, 0x8c440030]):
        struct.pack_into('<7I', animate, 0x7c + index * 40, 0x3c058012, 0x24a5f298 + index * 32,
                         bone, 0x3c068012, 0x24c6f2f8 + index * 32, 0x0c01fb46, 0 if index else 0x8021)
        struct.pack_into('<5I', animate, 0x608 + index * 36, bone, 0x3c058012, 0x24a5f298 + index * 32,
                         0x0c01fb16, 0)
    targets = {('MAIN', 'iAnimateFrameSaveOffLocalMatrix'): saved,
               ('MAIN', 'iAnimateFrameRestoreLocalMatrix'): restored,
               ('MAIN', 'AnimateGobjElectrocute'): animate}
    assert sorted(span[:2] for span in joint.electrocution_storage(targets)) == [
        (0x8011f298, 32), (0x8011f2b8, 32), (0x8011f2d8, 32),
        (0x8011f2f8, 18), (0x8011f30c, 12), (0x8011f318, 18), (0x8011f32c, 12),
        (0x8011f338, 18), (0x8011f34c, 12)]
    animate[0x650] = 0x38
    with pytest.raises(ValueError, match='AnimateGobjElectrocute'):
        list(joint.electrocution_storage(targets))
    animate[0x650] = 0x30
    restored[0x1b0] = 18
    with pytest.raises(ValueError, match='iAnimateFrameRestoreLocalMatrix'):
        list(joint.electrocution_storage(targets))


def test_execution_timers_require_the_final_field_and_matching_lookup_stride():
    init = bytearray(0x40)
    struct.pack_into('<15I', init, 0x4, 0x00002021, 0x00001821, 0x3c018011, 0x00230821, 0xac206ba8,
                     0x3c018011, 0x00230821, 0xac206bac, 0x3c018011, 0x00230821, 0xac206bb0, 0x24840001,
                     0x28820010, 0x1440fff4, 0x2463000c)
    lookup = bytearray(0x38)
    struct.pack_into('<8I', lookup, 0x0, 0x00002821, 0x3c038011, 0x24636ba8, 0x8c620000, 0, 0x14440004, 0,
                     0x8c620004)
    struct.pack_into('<4I', lookup, 0x28, 0x24a50001, 0x28a20010, 0x1440fff6, 0x2463000c)
    targets = {('MAIN', 'SysExeTickQueueInit'): init,
               ('MAIN', 'SysExeTickGetTimerTicks'): lookup}
    assert [span[:2] for span in joint.exe_timer_storage(targets)] == [(0x80116ba8, 192)]
    lookup[0x34] = 8
    with pytest.raises(ValueError, match='SysExeTickGetTimerTicks'):
        list(joint.exe_timer_storage(targets))
    lookup[0x34] = 12
    init[0x2c] -= 4
    with pytest.raises(ValueError, match='SysExeTickQueueInit'):
        list(joint.exe_timer_storage(targets))


def test_display_ot_headers_require_the_pair_and_table_pointer_read():
    reset = bytearray(0xac)
    struct.pack_into('<3I', reset, 0x2c, 0x00009821, 0x0c03a409, 0x00008021)
    struct.pack_into('<2I', reset, 0x50, 0x3c128014, 0x2652d560)
    struct.pack_into('<15I', reset, 0x70, 0x3c018014, 0x00300821, 0x8c22d560, 0, 0x10400004, 0x00002021,
                     0x00002821, 0x0c03a711, 0x02403021, 0x26520014, 0x26310014, 0x26730001, 0x2a620002,
                     0x1440ffee, 0x26100014)
    clear = bytearray(0x38)
    struct.pack_into('<10I', clear, 0x10, 0xacc40008, 0x8cc40000, 0x8cc20004, 0x24030004, 0xacc5000c,
                     0x8cc50000, 0x00831804, 0x00431021, 0x2442fffc, 0xacc20010)
    targets = {('MAIN', 'EGSDisplayResetBuffers'): reset,
               ('MAIN', 'GsClearOt'): clear}
    assert [span[:2] for span in joint.display_ot_storage(targets)] == [(0x8013d560, 40)]
    clear[0x18] = 0
    with pytest.raises(ValueError, match='GsClearOt'):
        list(joint.display_ot_storage(targets))
    clear[0x18] = 4
    reset[0xa0] = 3
    with pytest.raises(ValueError, match='EGSDisplayResetBuffers'):
        list(joint.display_ot_storage(targets))


def test_npc_slots_require_matching_limits_strides_and_record_extents(monkeypatch):
    monkeypatch.setattr(joint, 'target_record_size', lambda targets: 216)
    init = bytearray(0x30)
    struct.pack_into('<5I', init, 0x0, 0x00001821, 0x2405ffff, 0x3c048013, 0x2484f120, 0xac850000)
    struct.pack_into('<4I', init, 0x20, 0x24630001, 0x28620006, 0x1440fff9, 0x24840004)
    add = bytearray(0x5c)
    struct.pack_into('<20I', add, 0xc, 0x00001821, 0x3c068013, 0x24c6f120, 0x8cc20000, 0, 0x04410003, 0,
                     0x08019653, 0x00602821, 0x24630001, 0x28620006, 0x1440fff7, 0x24c60004, 0x84830002,
                     0x00051080, 0x3c018013, 0x00220821, 0xac23f120, 0x0c01953d, 0)
    slot = bytearray(0x144)
    struct.pack_into('<12I', slot, 0x8, 0x00808821, 0xafb20070, 0x00a09021, 0x001228c0, 0x00b22823,
                     0x00052880, 0x00b22823, 0x000528c0, 0x3c028012, 0x2442cf28, 0x00a22821, 0x24060002)
    struct.pack_into('<3I', slot, 0x44, 0x24070002, 0x0c00c9e1, 0xa052004d)
    struct.pack_into('<11I', slot, 0x50, 0x02202021, 0x00002821, 0x24020001, 0x00003021, 0x00003821,
                     0x00128040, 0x8e230014, 0x02128021, 0xa4620002, 0x8e220014, 0x00108080)
    struct.pack_into('<11I', slot, 0x84, 0x3c038012, 0x2463d438, 0xac4000b8, 0x02121021, 0x00021080,
                     0x00521021, 0x000210c0, 0x00431021, 0xae22000c, 0x0c012221, 0xafa00010)
    struct.pack_into('<I', slot, 0xb0, 0x02202021)
    struct.pack_into('<14I', slot, 0xc4, 0x02128023, 0x00108080, 0x02128023, 0x001080c0, 0x3c028012,
                     0x2442de28, 0x02028021, 0x8e23000c, 0x24020333, 0xac700198, 0xafa20010, 0xafa20014,
                     0x0c012890, 0xafa00018)
    struct.pack_into('<5I', slot, 0x130, 0x00121880, 0x240200a0, 0x3c018012, 0x00230821, 0xac22e638)
    alloc = bytearray(0xbc)
    struct.pack_into('<9I', alloc, 0x6c, 0x000710c0, 0x00471023, 0x00021080, 0x00471023, 0x000210c0,
                     0x3c038012, 0x2463cf28, 0x00431021, 0xad020014)
    struct.pack_into('<11I', alloc, 0x90, 0x00071040, 0x00471021, 0x00021080, 0x00471021, 0x00021080,
                     0x00471021, 0x000210c0, 0x3c038012, 0x2463d438, 0x00431021, 0xad02000c)
    move = bytearray(0x13c)
    struct.pack_into('<8I', move, 0x38, 0x8e22000c, 0, 0x14400007, 0x2630000c, 0x0c037905, 0x240401a8,
                     0x14400003, 0xae22000c)
    struct.pack_into('<3I', move, 0xe8, 0x8e020000, 0x326300ff, 0xac4001a4)
    struct.pack_into('<I', move, 0x10c, 0x02202021)
    struct.pack_into('<2I', move, 0x134, 0x0c01218a, 0)
    reset = bytearray(0x174)
    struct.pack_into('<I', reset, 8, 0x00809821)
    struct.pack_into('<4I', reset, 0x24, 0x8e64000c, 0, 0x10800083, 0x00809021)
    struct.pack_into('<I', reset, 0x14c, 0x02402021)
    struct.pack_into('<I', reset, 0x158, 0x27a50010)
    struct.pack_into('<2I', reset, 0x16c, 0x0c0120ae, 0xafa30018)
    basic = bytearray(struct.pack('<8I', 0x00a03821, 0x10e00011, 0x00803021, 0x8ce20000,
                                  0x8ce30004, 0x8ce40008, 0x8ce5000c, 0xacc20000))
    cas = bytearray(0x68)
    struct.pack_into('<I', cas, 0x24, 0x8c91000c)
    struct.pack_into('<13I', cas, 0x34, 0x8e220198, 0, 0x14400007, 0x26300198, 0x0c037905, 0x24040158,
                     0x14400003, 0xae220198, 0x0801294f, 0x00001021, 0x8e020000, 0, 0xac520000)
    targets = {('MAIN', 'NPCInit'): init,
               ('MAIN', 'NPCListAdd'): add,
               ('MAIN', 'NPCInitSlot'): slot,
               ('MAIN', 'NPCAllocSlot'): alloc,
               ('MAIN', 'MovementGobjInit'): move,
               ('MAIN', 'MovementGobjReset'): reset,
               ('MAIN', 'MovementBasicInfoReset'): basic,
               ('MAIN', 'MovementGobjInitCAS'): cas}
    assert [span[:2] for span in joint.npc_slot_storage(targets)] == [
        (0x8011cf28, 1296), (0x8011d438, 2544),
        *((0x8011de28 + i * 344, 4) for i in range(6)), (0x8011e638, 24)]
    for name, offset in [('NPCInit', 0x24), ('NPCListAdd', 0x34), ('NPCAllocSlot', 0xa8),
                         ('NPCInitSlot', 0xcc), ('MovementGobjInit', 0xf0), ('MovementGobjInitCAS', 0x48),
                         ('MovementBasicInfoReset', 0x1c), ('NPCInitSlot', 0x140)]:
        targets['MAIN', name][offset] ^= 4
        with pytest.raises(ValueError, match=name):
            list(joint.npc_slot_storage(targets))
        targets['MAIN', name][offset] ^= 4


def test_hmd_ordering_tables_need_the_stride_and_the_clear_tail():
    init = bytearray(0x94)
    struct.pack_into('<8I', init, 0x18, 0x3c118013, 0x2631ee58, 0xafb00010, 0x00008021,
                     0xafbf0020, 0x3c018013, 0x00300821, 0xac33ee58)
    struct.pack_into('<10I', init, 0x48, 0x3c018013, 0x00300821, 0xac22ee5c, 0x0c03a711,
                     0x02203021, 0x26310014, 0x26520001, 0x2a420018, 0x1440fff0, 0x26100014)
    clear = bytearray(0x38)
    for offset, word in ((0x10, 0xacc40008), (0x20, 0xacc5000c), (0x34, 0xacc20010)):
        struct.pack_into('<I', clear, offset, word)
    targets = {('MAIN', 'HMDInitOT'): init, ('MAIN', 'GsClearOt'): clear}
    assert [span[:2] for span in joint.hmd_ot_storage(targets)] == [(0x8012ee58, 480)]
    clear[0x34] = 0x0c
    with pytest.raises(ValueError, match='GsClearOt'):
        list(joint.hmd_ot_storage(targets))


def test_polygon_clear_must_cover_the_last_record_seen_by_removal():
    init = bytearray(struct.pack('<8I', 59 * 56 | 0x24020000, 0x3c018013, 0x00220821,
                                 0xac20e150, 0x2442ffc8, 0x0441fffb, 0, 0xaf80086c))
    register = bytearray(0x248)
    struct.pack_into('<I', register, 4, 0x8f83086c)
    struct.pack_into('<8I', register, 0x48, 0x24620001, 0xaf82086c, 0x000310c0, 0x00431023,
                     0x000210c0, 0x3c038013, 0x2463e130, 0x00438821)
    struct.pack_into('<I', register, 0x158, 0xae230034)
    struct.pack_into('<I', register, 0x244, 0xa6220000)
    remove = bytearray(0x3c)
    struct.pack_into('<5I', remove, 0, 0x00002821, 0x00001821, 0x3c018013, 0x00230821, 0x8c22e154)
    struct.pack_into('<7I', remove, 0x20, 0x3c018013, 0x00230821, 0xac20e150, 0x24a50001,
                     0x28a2003c, 0x1440fff4, 0x24630038)
    targets = {('MAIN', 'InitDamagePolys'): init, ('MAIN', 'EGSDisplayRegisterDamage'): register,
               ('MAIN', 'EGSDisplayRemoveDamage'): remove}
    assert next(joint.polygon_storage(targets))[:2] == (0x8012e130, 3360)
    init[0] -= 56
    with pytest.raises(ValueError, match='InitDamagePolys'):
        next(joint.polygon_storage(targets))


def test_texture_rows_require_adjacent_storage_and_complete_name_tables():
    table = bytearray(60)
    targets = {('MAIN', 'gMultiTextures'): table}
    end = 0x8011aad0
    for row, count in [(0, 6), (1, 16), (2, 12), (4, 8), (3, 16)]:
        names = 0x8010c228 - row * 64
        end -= 44 * count
        struct.pack_into('<III', table, row * 12, count, names, end)
        targets['MAIN', f'D_{names:08X}'] = bytes(count * 4)
    assert sum(size for _, size, _ in joint.texture_rows(targets)) == 58 * 44
    table[8] += 4
    with pytest.raises(ValueError, match='multi-texture'):
        list(joint.texture_rows(targets))
    table[8] -= 4
    targets['MAIN', 'D_8010C228'] = bytes(20)
    with pytest.raises(ValueError, match='multi-texture'):
        list(joint.texture_rows(targets))


def test_joystick_copy_does_not_claim_intermediate_configurations():
    base = 0x80128e90
    u = unit('JoystickCopyConfig0To7', 0x800349f8, mJoyBtnInfo=base)
    refs = {4: ('mJoyBtnInfo', 5), 8: ('mJoyBtnInfo', 6)}
    words = [0, 0x3c028013, 0x24429910, 0x00403021, 0x24c7f580]
    for start, count in [(0, 4), (16, 2)]:
        for op in (0x8ce20000, 0xacc20000):
            words.extend(op + start + i * 0x10004 for i in range(count))
    words.extend([0x24c60018, 0x25080001, 0x29020010, 0x1440fff0, 0x24e70018])
    raw = bytearray(struct.pack('<22I', *words))
    assert [p[:2] for p in joint.joystick_rows(u, raw, refs)] == [(base, 384), (base + 2688, 384)]
    raw[0x10] += 4
    with pytest.raises(ValueError, match='joystick'):
        list(joint.joystick_rows(u, raw, refs))


def test_particle_fade_jump_must_reach_the_low_half_before_the_store():
    text = bytearray(0x180)
    struct.pack_into('<5I', text, 0x16c, 0x0800005e, 0x3c02801f, 0x3c028000, 0x34427f7f, 0xae220000)
    assert joint.state_sentinel('ParticleFireShow', text, 0x170)
    text[0x16c] += 1
    assert not joint.state_sentinel('ParticleFireShow', text, 0x170)


def test_sound_bank_flag_must_update_the_same_count_word():
    text = bytearray(0x51c)
    struct.pack_into('<4I', text, 0x50c, 0x8c43000c, 0x3c048000, 0x00641825, 0xac43000c)
    assert joint.state_sentinel('SetupAllLoaded', text, 0x510)
    text[0x518] += 4
    assert not joint.state_sentinel('SetupAllLoaded', text, 0x510)


def test_delay_slot_event_requires_branch_to_the_comparison():
    text = bytearray(0x204)
    struct.pack_into('<II', text, 0x138, 0x16e70031, 0x3c028000)
    struct.pack_into('<I', text, 0x200, 0x16e20007)
    assert joint.state_sentinel('CASAnimEventCB', text, 0x13c)
    text[0x138] -= 1
    assert not joint.state_sentinel('CASAnimEventCB', text, 0x13c)


def test_target_flag_requires_the_reset_field_not_a_pointer_load():
    text = bytearray(0x30)
    struct.pack_into('<I', text, 0x10, 0x3c028000)
    struct.pack_into('<I', text, 0x28, 0xac8200a8)
    assert joint.state_sentinel('TargetResetRecord', text, 0x10)
    struct.pack_into('<I', text, 0x28, 0x8c4200a8)
    assert not joint.state_sentinel('TargetResetRecord', text, 0x10)


def test_math_sign_bit_requires_the_reviewed_branch_and_mask():
    text = bytearray(0xd0)
    struct.pack_into('<II', text, 0x70, 0x14400012, 0x3c028000)
    struct.pack_into('<I', text, 0xbc, 0x01221024)
    assert joint.math_high_bit('__gtdf2', text, 0x74)
    assert not joint.math_high_bit('__gedf2', text, 0x74)
    text[0x70] -= 1
    assert not joint.math_high_bit('__gtdf2', text, 0x74)
    text[0x70] += 1
    struct.pack_into('<I', text, 0xbc, 0x8c420000)
    assert not joint.math_high_bit('__gtdf2', text, 0x74)


def test_stream_common_requires_read_write_and_unique_matching_declaration(tmp_path):
    obj = Obj()
    obj.sections[1] = Section(1, '.bss', 0, 4)
    obj.xdefs[7] = ('StRingBase', 1, None)
    obj.common_sizes[7] = 4
    archives = {tmp_path / 'LIBCD.LIB': [Module('CDROM', [], obj)]}
    addr = 0x8013c640
    refs = {'StRingBase': [(addr, 0, 4, 0), (addr, 8, 12, 0)], 'StEmu_Idx': []}
    key = ('LIBCD.LIB', 'C_011')
    raw = bytearray(struct.pack('<4I', 0x3c018014, 0xac23c640, 0x3c048014, 0x8c84c640))
    consumer = ':'.join(key)
    sites = {'StRingBase': {addr: {consumer: (0, 4, 0)}}}
    external = {name: (consumer, decl, a, r) for name, decl, a, r in native_sdk.external_common(key, raw, refs)}
    assert list(native_sdk.storage_proofs(archives, sites, external))[0][:3] == ('StRingBase', addr, 4)
    obj.common_sizes[7] = 8
    assert not list(native_sdk.storage_proofs(archives, sites, external))
    raw[15] = 0xac
    assert not list(native_sdk.external_common(key, raw, refs))


def test_local_word_rejects_a_partial_access_or_mismatched_size():
    obj = Obj()
    obj.sections[1] = Section(1, '.bss', 0, 4)
    obj.xdefs[7] = ('field', 1, None)
    obj.common_sizes[7] = 4
    args = ('field', (0x80131000, 0, 4, 0), (0x80131000, 35))
    raw = struct.pack('<II', 0x3c028013, 0x8c421000)
    native_sdk.local_word(obj, raw, *args)
    with pytest.raises(ValueError, match='Unverified SDK word'):
        native_sdk.local_word(obj, struct.pack('<II', 0x3c028013, 0x94421000), *args)
    obj.common_sizes[7] = 8
    with pytest.raises(ValueError, match='Unverified SDK word'):
        native_sdk.local_word(obj, raw, *args)


def test_midi_bias_requires_register_index_and_correct_dispatch_case():
    text = bytearray(0xb58)
    struct.pack_into('<III', text, 0xb4c, 0x3c010000, 0x00300821, 0x9025fff0)
    assert joint.midi_index(text, 0xb54, -16)
    assert not joint.midi_index(text, 0xb54, -24)
    struct.pack_into('<I', text, 0xb50, 0)
    assert not joint.midi_index(text, 0xb54, -16)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_terrain_renderer_relocates_both_arrays_and_rejects_changed_operands(tmp_path):
    renderers = []
    for suffix, size in [('40A4', 5504), ('59CC', 388), ('5B50', 3600)]:
        u = unit('iegsDisplay_800D' + suffix, 0x800d0000 + int(suffix, 16))
        u.row.update(size=size, asm_source=f'src/asm/iegs_display_800d{suffix.lower()}.s')
        renderers.append(u)
    joint.symbolic_assembly(renderers, tmp_path)
    draw, split, poly = [joint.inspect(u, tmp_path / (u.name + '.o')) for u in renderers]
    assert {('D_8011644C', 6, 2), ('D_8011655C', 6, 1), ('iegsCheckScreenSplit', 4, 0)} <= draw
    for name in ('gPointSourceArray', 'gSubdivideCount', 'gSubdividePolys', 'gCameraWSMatrix',
                 'gGabeInCamera', 'gInfraredColor', 'gFlashIntensity'):
        assert {(name, 5, 0), (name, 6, 0)} <= draw
    for refs in (draw, split, poly):
        assert {('D_8011649C', 5, 0), ('D_8011649C', 6, 0)} <= refs
    for refs in (draw, split):
        assert {('GsOUT_PACKET_P', 5, 0), ('GsOUT_PACKET_P', 6, 0)} <= refs
    assert ('iegsDisplay_800D5B50', 4, 0) in split
    assert ('D_801164A0', 6, 0) in poly
    source = (matching.ROOT / renderers[0].row['asm_source']).read_text()
    for operand in ('-32680', '-1480', '25949($t5)', '26888($at)'):
        with pytest.raises(ValueError, match='model sort operand'):
            joint.terrain_render_refs(renderers[0].name, source.replace(operand, '0'))


def test_terrain_storage_requires_both_queue_walkers_and_the_last_point_source(monkeypatch):
    # Focus on the independent limits, strides, and highest field of
    # each record. The full link checks all other sites against retail.
    draw = 'iegsDisplay_800D40A4'
    sites = {(draw, 0xf5c): 0x2901005f, (draw, 0xfe8): 0xad740010,
             ('iSubdivideLoop', 0x78): 0x8e050010, ('iSubdivideLoop', 0x94): 0x26100014,
             ('InitPointSources', 0x198): 0x2922000a, ('SortHMDs', 0xca8): 0x2862000a,
             ('SortHMDs', 0xcf4): 0xac24fa60, (draw, 0x494): 0x2508002c}
    seen = set()
    verify = joint.check_storage_words

    def check(targets, bank, name, offset, *words):
        for i, word in enumerate(words):
            site = (name, offset + 4 * i)
            if site in sites:
                seen.add(site)
                verify(targets, bank, name, site[1], word)

    monkeypatch.setattr(joint, 'check_storage_words', check)
    targets = {('MAIN', name): bytearray(0xfec) for name, _ in sites}
    for (name, offset), word in sites.items():
        struct.pack_into('<I', targets['MAIN', name], offset, word)
    spans = list(joint.terrain_render_storage(targets))
    assert seen == sites.keys()
    assert [(a, n) for a, n, _ in spans] == [(0x80128058, 1900), (0x8012fa38, 440)]
    for name, offset in sites:
        targets['MAIN', name][offset] ^= 1
        with pytest.raises(ValueError, match=name):
            list(joint.terrain_render_storage(targets))
        targets['MAIN', name][offset] ^= 1


def test_renderer_lights_claim_only_the_first_record_and_the_three_color_bytes():
    targets = {}

    def put(name, offset, *words):
        raw = targets.setdefault(('MAIN', name), bytearray(0xa20))
        struct.pack_into(f'<{len(words)}I', raw, offset, *words)

    display, objects = 'EGSDisplaySort', 'sub_800CDE88'
    put(display, 0x288, 0xaf800df0)
    put(display, 0x31c, 0x3c058013, 0x24a5fd08, 0x8f840df0, 0x8e030008, 0x00043100, 0x8c630014,
        0x00c52821, 0xaca30000)
    put(display, 0x348, 0x24840001, 0xaf840df0, 0xaca30004)
    put(display, 0x364, 0xaca30004, 0xaca40008)
    put(display, 0x38c, 0x3c018013, 0x00260821, 0xac22fd14)
    put(objects, 0x4f4, 0x3c028011, 0x8c426a58, 0, 0x18400062, 0x00009021, 0x00121900,
        0x3c028013, 0x2442fd08, 0x00628021, 0x8609000c, 0x8e06000c)
    for offset, load in [(0x5c0, 0x8e020000), (0x5d4, 0x8e030004), (0x5e4, 0x8e020008)]:
        put(objects, offset, load)
    put(objects, 0x674, 0x3c028011, 0x8c426a58, 0x26520001, 0x0242102a, 0x1440ffa1, 0x00121900)
    put(display, 0x1dc, 0x3c118014, 0x2631c628, 0x84420010, 0x02203021, 0xafa0001c, 0x0c03ae9e)
    put(display, 0x20c, 0x24040001, 0x0c03a575, 0x02202821)
    put('SortHMDs', 0xa10, 0x3c058014, 0x24a5c628, 0x0c03a575, 0x24040001)
    put('OuterProduct12', 0x38, 0xe8d90000, 0xe8da0004, 0xe8db0008)
    put('GsSetFlatLight', 0x10, 0x00a08021)
    put('GsSetFlatLight', 0x24, 0x9212000c, 0x9213000d, 0x9214000e)
    assert [r[:2] for r in joint.render_light_storage(targets)] == [(0x8012fd08, 16), (0x8013c628, 15)]
    for name, offset in [(display, 0x288), (display, 0x394), (objects, 0x50c), (objects, 0x688),
                         ('SortHMDs', 0xa14), ('OuterProduct12', 0x40), ('GsSetFlatLight', 0x2c)]:
        targets['MAIN', name][offset] ^= 1
        with pytest.raises(ValueError, match=name):
            list(joint.render_light_storage(targets))
        targets['MAIN', name][offset] ^= 1


def test_sector_collision_checks_both_loops_and_preserves_the_runtime_bound():
    update = bytearray(0x1d0)
    struct.pack_into('<16I', update, 0xfc, 0x8f820d48, 0, 0x18400009, 0x00008021, 0x3c018013, 0x00300821,
                     0xa020c7d8, 0x8f820d48, 0x26100001, 0x0202102a, 0x1440fff9, 0, 0x3c048013, 0x2484c7d8,
                     0x0c0320c7, 0)
    struct.pack_into('<8I', update, 0x164, 0x8f820d48, 0, 0x18400018, 0x00008021,
                     0x00402021, 0x3c018013, 0x00300821, 0x9023c7d8)
    struct.pack_into('<4I', update, 0x1c0, 0x26100001, 0x0204102a, 0x1440ffeb, 0)
    hot = bytearray(0x28) + struct.pack('<7I', 0x84620002, 0x3c018013, 0x00220821,
                                       0x9022c7d8, 0, 0x0002102b, 0xa0c20000)
    targets = {('MAIN', 'TerrainUpdateActivation'): update, ('MAIN', 'CobjHandleHotBoxXZ'): hot,
               ('MAIN', 'EGSDisplayRegisterSectorFaceCollisionArray'): struct.pack('<I', 0xaf840828)}
    span, = joint.sector_collision_storage(targets)
    assert span[:2] == (0x8012c7d8, 1)
    for buf, offset in [(update, 0x108), (update, 0x114), (update, 0x170), (update, 0x180), (hot, 0x34)]:
        buf[offset] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.sector_collision_storage(targets))
        buf[offset] ^= 1


def test_taser_light_reuses_only_the_existing_second_word():
    caller = unit('ParticleTaserRetract', 0x8004d0cc, mPointSrcLights=0x8011cdd4)
    word = unit('__sf_bss_8011cdd8', 0x8011cdd8, False)
    word.storage = True
    word.row.update(size=4, witness=('MAIN', caller.name, 0x18, 'mPointSrcLights'))
    storage = {word.start: word}
    raw = bytearray(0x14) + struct.pack('<9I', 0x3c048012, 0x2484cdd8, 0x8c830000, 0x24020003,
                                       0xa7820e7e, 0x10600003, 0, 0x0c0335a3, 0)
    off = bytearray(0x34)
    struct.pack_into('<3I', off, 8, 0x00808021, 0xafbf0014, 0x8e050000)
    struct.pack_into('<3I', off, 0x28, 0x0c0379b8, 0, 0xae000000)
    targets = {('MAIN', caller.name): raw, ('MAIN', 'EGSDisplayPointSourceOff'): off}
    operand = 'la\t$4,mPointSrcLights+4'
    assert joint.taser_light_ref(caller, operand, targets, storage) == 'la\t$4,__sf_bss_8011cdd8'
    with pytest.raises(ValueError, match='taser light'):
        joint.taser_light_ref(caller, operand[:-2], targets, storage)
    with pytest.raises(ValueError, match='taser light'):
        joint.taser_light_ref(caller, operand, targets, {})
    off[0x30] ^= 4
    with pytest.raises(ValueError, match='EGSDisplayPointSourceOff'):
        joint.taser_light_ref(caller, operand, targets, storage)


def test_collision_pool_starts_at_slot_one_and_excludes_slot_zero():
    def at(offset, *words):
        return bytearray(offset) + struct.pack(f'<{len(words)}I', *words)

    targets = {
        ('MAIN', 'CobjInit'): at(8, 0x24100001, 0xafb1001c, 0x3c118012, 0x2631e9ac, 0xafbf0020, 0xaf8003f0,
                                 0x3c058011, 0x24a56058, 0x0c01ceca, 0x02202021, 0x26100001, 0x2a020073,
                                 0x1440fff9, 0x26310014),
        ('MAIN', 'SfListPrependUnique'): at(0x30, 0x8ca30000, 0, 0xac830010, 0x0801cedc, 0xaca40000),
        ('MAIN', 'SfCobjAddGobjToList'): at(0x60, 0x8f8403f0, 0, 0x8c820010, 0, 0xaf8203f0,
                                            0x8ce20000, 0x8ce30004, 0x8ce50008, 0x8ce6000c, 0xac820000,
                                            0xac830004, 0xac850008, 0xac86000c, 0x8ce20010, 0, 0xac820010,
                                            0x24020001, 0x01002821, 0x0c01ceca, 0xa0820007),
        ('MAIN', 'SfCobjRemoveGobjFromList'): at(0x64, 0x90c30007, 0x24020001, 0x14620005, 0,
                                                 0x8f8203f0, 0xaf8603f0, 0x0801cf33, 0xacc20010),
    }
    (base, length, proof), = joint.collision_info_storage(targets)
    assert (base, length) == (0x8011e998 + 20, 2280)
    for name, site in [('CobjInit', 8), ('CobjInit', 0x14), ('CobjInit', 0x34), ('CobjInit', 0x3c),
                       ('SfListPrependUnique', 0x38), ('SfCobjAddGobjToList', 0x9c),
                       ('SfCobjRemoveGobjFromList', 0x64)]:
        targets['MAIN', name][site] ^= 1
        with pytest.raises(ValueError, match=name):
            list(joint.collision_info_storage(targets))
        targets['MAIN', name][site] ^= 1

    node = unit('__sf_bss_8011e9ac', base, False)
    node.storage = True
    node.row.update(size=length, witness=proof)
    init = unit('CobjInit', 0x80073e48, mCobjInfoAllocation=base - 20, SfCobjInfoUnusedListAddr=0x80116058,
                mCobjInfoUnusedList=0x80116058)
    operand = 'la\t$17,mCobjInfoAllocation+20'
    assert joint.collision_info_ref(init, operand, {base: node}) == 'la\t$17,__sf_bss_8011e9ac'
    for bad in (operand.replace('+20', ''), operand.replace('+20', '+40'), operand + '\n' + operand):
        with pytest.raises(ValueError, match='collision info allocation'):
            joint.collision_info_ref(init, bad, {base: node})
    node.row['size'] = length - 20
    with pytest.raises(ValueError, match='collision info allocation'):
        joint.collision_info_ref(init, operand, {base: node})


def test_terrain_face_pool_requires_the_free_list_links_and_last_vertex():
    targets = {}

    def put(name, offset, *words):
        raw = targets.setdefault(('MAIN', name), bytearray(0x149c))
        struct.pack_into(f'<{len(words)}I', raw, offset, *words)

    put('iEGSDisplaySort', 0x274, 0x0c03311f, 0, 0x02402021, 0x878607fa, 0x0c034c40, 0x03c02821)
    put('FinalizePointSources', 0x1e4, 0x0c0331c0, 0)
    put('EGSFastInitFaceList', 4, 0x3c048013, 0x24841218, 0xafbf0010, 0xaf840868, 0x0c03319e, 0x24050096)
    put('EGSFaceListInit', 4, 0x00052c00, 0x00052c03, 0x18a0000f, 0x00003021, 0x24a8ffff, 0x00801821,
        0x2407002c, 0x00c8102a, 0x10400003, 0x00871021, 0x080331ac, 0xac620004, 0xac600004,
        0x2463002c, 0x24c60001, 0x00c5102a, 0x1440fff6, 0x24e7002c)
    put('sub_800D3100', 0x5b4, 0x0c035029, 0x02403821)
    draw = 'iegsDisplay_800D40A4'
    put(draw, 0x1328, 0x8c4d0008, 0x3c0f8011, 0x8def64d0, 0x25ae0028, 0x11e00060, 0x8dcb0000,
        0x4880d800, 0x8ded0004, 0xadcf0000, 0x3c018011, 0xac2d64d0, 0xadeb0004)
    put('AddFaceToFaceList', 0, 0xaca00000, 0x8c820008, 0, 0x8c420028, 0, 0xaca20004, 0x8c820008,
        0, 0xac450028, 0x8ca20004, 0, 0x10400002, 0, 0xac450000)
    put(draw, 0x1360, 0x05c00030, 0x240e0004, 0x240e0003, 0xadee0008)
    put(draw, 0x1424, 0xadee0008)
    put(draw, 0x1444, 0xadee001c)
    put(draw, 0x1458, 0xadee0020, 0x024b7021, 0xadee0028)
    put(draw, 0x1488, 0xadee0024, 0x222e0004, 0x240d0002, 0x08035517, 0xadee000c)
    put(draw, 0x13b8, 0x25ee0014, 0xadee0010)
    put(draw, 0x13d0, 0xa5eb0014)
    put(draw, 0x13e0, 0xa5eb0016)
    put(draw, 0x13f0, 0xa5ee0018, 0x00007012, 0xa5ee001a)
    put('SetupSound', 0x14, 0x3c048013, 0x24842be0)
    span, = joint.terrain_face_storage(targets)
    assert span[:2] == (0x80131218, 6600)
    assert span[0] + span[1] == 0x80132be0
    for name, site in [('EGSFastInitFaceList', 0x18), ('EGSFaceListInit', 0x34), ('EGSFaceListInit', 0x48),
                       ('AddFaceToFaceList', 0x34), (draw, 0x1330), (draw, 0x1460), ('SetupSound', 0x18)]:
        targets['MAIN', name][site] ^= 1
        with pytest.raises(ValueError, match=name):
            list(joint.terrain_face_storage(targets))
        targets['MAIN', name][site] ^= 1


def test_image_loops_prove_only_three_indexed_words_in_each_of_five_slots():
    reset = struct.pack('<8I', 0x24020110, 0x3c018013, 0x00220821, 0xac20dfdc, 0x2442ffbc, 0x0441fffb, 0, 0xaf8008d0)
    tone = bytearray(0xcc)
    struct.pack_into('<I', tone, 0x6c, 0x00002021)
    struct.pack_into('<17I', tone, 0x88, 0x00001821, 0xaf820ec0, 0x3c018013, 0x00230821, 0xac30dfe4,
                     0x26101f40, 0x3c018013, 0x00230821, 0xac20dfdc, 0x3c018013, 0x00230821, 0xac20e018,
                     0x24840001, 0x28820005, 0x1440fff3, 0x24630044, 0xaf8008d0)
    targets = {('MAIN', 'InitImages'): bytearray(reset), ('MAIN', 'EGSDisplayInfraredOn'): tone}
    spans = list(joint.image_slot_storage(targets))
    assert len(spans) == 15
    assert {(a, n) for a, n, _ in spans} == {(0x8012dfd8 + i * 68 + d, 4)
                                             for i in range(5) for d in (4, 12, 64)}
    for name, site in [('InitImages', 0), ('InitImages', 0x10), ('EGSDisplayInfraredOn', 0x98),
                       ('EGSDisplayInfraredOn', 0xb4), ('EGSDisplayInfraredOn', 0xbc),
                       ('EGSDisplayInfraredOn', 0xc4)]:
        targets['MAIN', name][site] ^= 1
        with pytest.raises(ValueError, match=name):
            list(joint.image_slot_storage(targets))
        targets['MAIN', name][site] ^= 1

    storage = {}
    for addr, size, proof in spans:
        owner = unit(f'__sf_bss_{addr:08x}', addr, False)
        owner.storage = True
        owner.row.update(size=size, witness=proof)
        storage[addr] = owner
    reset = unit('InitImages', 0x800d0000, gImages=0x8012dfd8)
    enable = unit('EGSDisplayInfraredOn', 0x800cfc9c, gImages=0x8012dfd8)
    decl = '.extern\tgImages, 340\n'
    clear = decl + 'sw\t$0,gImages+4($2)'
    setup = decl + 'sw\t$16,gImages+12($3)\nsw\t$0,gImages+4($3)\nsw\t$0,gImages+64($3)'
    assert joint.image_field_refs(reset, clear, storage).strip() == 'sw\t$0,__sf_bss_8012dfdc($2)'
    assert joint.image_field_refs(enable, setup, storage).splitlines()[1:] == [
        'sw\t$16,__sf_bss_8012dfe4($3)', 'sw\t$0,__sf_bss_8012dfdc($3)', 'sw\t$0,__sf_bss_8012e018($3)']
    for bad in (setup.replace('+12', '+8'), setup.replace('$3', '$4'), setup + '\nla\t$2,gImages'):
        with pytest.raises(ValueError, match='image slot reference'):
            joint.image_field_refs(enable, bad, storage)
    del storage[0x8012e128]
    with pytest.raises(ValueError, match='Missing image slot field'):
        joint.image_field_refs(enable, setup, storage)


def test_terrain_flags_reject_a_changed_mask_consumer():
    for name, offset, use in [('iegsCheckScreenSplit', 0x40, 0x64), ('iegsDisplay_800D40A4', 0x574, 0x578),
                              ('iegsDisplay_800D40A4', 0x1010, 0x101c), ('sub_800D3100', 0x38c, 0x390)]:
        producer, consumers = joint.NUMERIC_USES[name][offset]
        body = bytearray(max(consumers) + 4)
        for at, value in {offset: producer, **consumers}.items():
            struct.pack_into('<I', body, at, value)
        assert joint.state_sentinel(name, body, offset)
        body[use] ^= 1
        assert not joint.state_sentinel(name, body, offset)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_model_sorters_relocate_both_matrices_the_packet_pointer_and_the_sort_word(tmp_path):
    def assembly(name, address, size, path):
        u = unit(name, address)
        u.row.update(size=size, asm_source='src/asm/' + path)
        return u

    hmd = assembly('EGSDisplaySortHMD', 0x800d1be0, 1416, 'egs_display_sort_hmd.s')
    small = assembly('EGSDisplaySortSmallHMD', 0x800d2424, 1068, 'egs_display_sort_small_hmd.s')
    gmd = assembly('EGSDisplaySortGMD', 0x800cf0e4, 1224, 'egs_display_sort_gmd.s')
    emergency = assembly('EGSEmergencyBreak', 0x800c77dc, 24, 'egs_emergency_break.s')
    joint.symbolic_assembly([hmd, small, gmd, emergency], tmp_path)

    def refs(u):
        return joint.inspect(u, tmp_path / (u.name + '.o'))

    packet = {('GsOUT_PACKET_P', 5, 0), ('GsOUT_PACKET_P', 6, 0)}
    shared = packet | {(name, kind, 0) for name in ('GsLIGHTWSMATRIX', 'GsWSMATRIX', 'D_8011652C',
                                                   'D_80116530', 'D_8011651C') for kind in (5, 6)}
    shared |= {('D_8011644C', 5, 0), ('D_8011644C', 6, 2)}
    assert refs(hmd) == shared | {('EGSDisplaySetupGTE_SP', 4, 0), ('gSortInfo', 5, 0), ('gSortInfo', 6, 0)}
    assert refs(small) == shared | {('iegsSetupGTE_800D2168', 4, 0)}
    assert refs(gmd) == packet | {(name, kind, 0) for name in ('D_801164A0', 'D_80116518', 'D_8011649C')
                                  for kind in (5, 6)}
    assert refs(emergency) == {('gEmergencyRA', 5, 0), ('gEmergencyRA', 6, 0)}
    source = (matching.ROOT / hmd.row['asm_source']).read_text()
    for low in ('12364($t9)', '25678($t0)', '-14176($at)', '-9320'):
        with pytest.raises(ValueError, match='model sort operand'):
            joint.model_sort_refs(hmd.name, source.replace(low, '0'))


def test_sector_quip_and_display_flags_require_the_consuming_instructions():
    for name, start, site, words in [
            ('ActivateSector', 0x90, 0x9c, (0x8e020010, 0x02c02021, 0x8c430020, 0x3c058000,
                                           0x00651825, 0x08000093, 0xac430020)),
            ('NPCPlayNextQuipXA', 0x84, 0x88, (0x8c820020, 0x3c038000, 0x00431025, 0xac820020)),
            ('EGSDisplaySort', 0x36c, 0x37c, (0x3044ffff, 0x8e03001c, 0x240200ff, 0x14620003,
                                             0x3c028000, 0x080000e3, 0x00821025, 0x00801021,
                                             0x3c010000, 0x00260821, 0xac22000c))]:
        text = bytearray(start) + struct.pack(f'<{len(words)}I', *words)
        assert joint.state_sentinel(name, text, site)
        text[-4] ^= 4
        assert not joint.state_sentinel(name, text, site)


def test_continue_draw_segment_bit_requires_the_masked_packet_walk():
    u = unit('ContinueDraw', 0x800e7d98)
    u.row.update(library='LIBGPU.LIB', module='BREAK', size=380)
    body = bytearray(380)
    struct.pack_into('<I', body, 0x1c, 0x3c0500ff)
    struct.pack_into('<I', body, 0x28, 0x34a5ffff)
    struct.pack_into('<26I', body, 0x48, 0x8d020000, 0x3c038000, 0x00451024, 0x00431025, 0x8c420000, 0,
                     0x00451024, 0x10450012, 0x01002021, 0x3c0300ff, 0x3463ffff, 0x3c058000, 0x00c03821,
                     0x8c820000, 0x00803021, 0x00431024, 0x00452025, 0x8c820000, 0, 0x00431024, 0x00451025,
                     0x8c420000, 0, 0x00431024, 0x1443fff3, 0)
    for site in (0x4c, 0x74):
        assert joint.draw_packet_segment(u, body, site)
        for offset in (0x28, 0x50, 0x88, 0xa8):
            body[offset] ^= 1
            assert not joint.draw_packet_segment(u, body, site)
            body[offset] ^= 1
    u.row['module'] = 'OTHER'
    assert not joint.draw_packet_segment(u, body, 0x4c)


def test_continue_draw_common_needs_the_header_and_both_command_words():
    raw = bytearray(624)
    refs = [(0x80131018, site, site + 4, 0) for site in (0x104, 0x1b0, 0x1dc, 0x21c)]
    struct.pack_into('<3I', raw, 0x104, 0x3c048013, 0x24841018, 0x24020002)
    struct.pack_into('<I', raw, 0x120, 0xa0820003)
    struct.pack_into('<5I', raw, 0x128, 0x3c03e100, 0xac800008, 0x304207ff, 0x00431025, 0xac820004)
    struct.pack_into('<4I', raw, 0x1b0, 0x3c058013, 0x24a51018, 0x3c03ff00, 0x8ca20000)
    struct.pack_into('<I', raw, 0x1d0, 0xaca20000)
    struct.pack_into('<4I', raw, 0x1dc, 0x3c068013, 0x24c61018, 0x3c04ff00, 0x8cc30000)
    struct.pack_into('<I', raw, 0x1fc, 0xacc30000)
    struct.pack_into('<3I', raw, 0x21c, 0x3c028013, 0x24421018, 0x00441024)
    native_sdk.check_draw_packet(raw, refs)
    with pytest.raises(ValueError, match='ContinueDraw'):
        native_sdk.check_draw_packet(raw, refs[:-1])
    for site in (0x120, 0x12c, 0x138, 0x1d0, 0x1fc):
        raw[site] ^= 4
        with pytest.raises(ValueError, match='ContinueDraw'):
            native_sdk.check_draw_packet(raw, refs)
        raw[site] ^= 4


def test_cas_action_flags_require_a_direct_caller_and_constant_delay_slot():
    request = 'CASRequestAction'
    caller = unit('PLAYERObjDispatch', 0x8002337c, CASRequestAction=0x80028f3c)
    code = struct.pack('<II', 0x0c000000, 0x24050001)
    raw = struct.pack('<II', 0x0c00a3cf, 0x24050001)
    refs = {0: (request, 4)}
    assert list(joint.cas_immediate_actions(caller, code, raw, refs)) == [
        (0x80119441, 1, ('MAIN', caller.name, 4, 'SfByte_80119440+1'))]
    for bad in ({0: (request, 5)}, {0: ('other', 4)}, {**refs, 4: ('other', 6)}):
        assert not list(joint.cas_immediate_actions(caller, code, raw, bad))
    for word in (0x24050000, 0x24050003, 0x24060001, 0x02002821):
        delay = struct.pack('<I', word)
        assert not list(joint.cas_immediate_actions(caller, code[:4] + delay, raw[:4] + delay, refs))
    assert not list(joint.cas_immediate_actions(caller, code, bytes(8), refs))
    assert not list(joint.cas_immediate_actions(caller, raw, raw, refs))


def test_cas_flag_relocation_does_not_need_storage_at_action_zero():
    fields = {}
    actions = joint.CAS_IMMEDIATE_ACTIONS
    assert len(actions) == len(set(actions)) == 45 and min(actions) == 1
    for action in actions:
        addr = 0x80119440 + action
        field = unit(f'action_{action}', addr, False)
        field.storage = True
        field.row.update(size=1, witness=('MAIN', 'request', 4, f'SfByte_80119440+{action}'))
        fields[addr] = field
    keys = dict(CASRequestAction=0, iCASRequest=1)
    keys.update((field.name, i) for i, field in enumerate(fields.values(), 2))
    for name, original, expected in [
            ('SfCASFinish_80029CC4', 'la\t$8,SfByte_80119440', 'la\t$8,action_1-1'),
            ('SfCASNotify_80029924', 'sb\t$0,SfByte_80119440($21)', 'sb\t$0,action_1-1($21)')]:
        caller = unit(name, 0x80020000, SfByte_80119440=0x80119440)
        assert joint.cas_pending_ref(caller, original, fields, keys) == expected
        assert caller.peers == set(range(47))
        for addr in fields:
            with pytest.raises(ValueError, match='pending CAS action'):
                joint.cas_pending_ref(caller, original, {a: v for a, v in fields.items() if a != addr}, keys)
        with pytest.raises(ValueError, match='pending CAS operand'):
            joint.cas_pending_ref(caller, original + '+4', fields, keys)


def test_sort_hmds_references_every_slot_without_owning_the_leading_word():
    sorter = unit('SortHMDs', 0x800d0058, gImages=0x8012dfd8)
    fields, keys = {}, {}
    for slot in range(5):
        base = 0x8012dfd8 + 68 * slot
        for offset, producer, site in ((4, 'InitImages', 0xc), (8, 'SortHMDs', 0xb5c),
                                       (12, 'EGSDisplayInfraredOn', 0x98), (16, 'SortHMDs', 0x934),
                                       (40, 'SortHMDs', 0x958), (64, 'EGSDisplayInfraredOn', 0xb4)):
            addr = base + offset
            field = unit(f'word_{addr:x}', addr, False)
            field.storage = True
            field.row.update(size=4, witness=('MAIN', producer, site, 'gImages'))
            keys[field.name] = len(keys)
            fields[addr] = field
    load = 'la\t$3,gImages'
    assert joint.image_pointer_refs(sorter, load, fields, keys) == 'la\t$3,word_8012dfdc-4'
    assert sorter.peers == set(range(30))
    for addr in fields:
        with pytest.raises(ValueError, match='image member'):
            joint.image_pointer_refs(sorter, load, {a: u for a, u in fields.items() if a != addr}, keys)
    for bad in (load.replace('la', 'lw'), load + '+4', load + '\nlw\t$4,gImages'):
        with pytest.raises(ValueError, match='image pointer'):
            joint.image_pointer_refs(sorter, bad, fields, keys)


def test_point_source_view_depends_on_frame_flag_and_actual_consumer():
    caller = unit('InitPointSources', 0x800cc214, gCameraAnim=0x80128dc0)
    storage = {}
    for name, addr, size, witness in [
            ('frame', 0x80128dcc, 4, ('MAIN', 'InitPointSources', 0x17c, 'gCameraAnim')),
            ('flag', 0x80128dca, 1, ('MAIN', 'FinalizePointSources', 0x64, 'gCameraAnim+10')),
            ('reset', 0x80128dd4, 2, ('MAIN', 'InitPointSources', 0x174, 'gCameraAnim')),
            ('common', 0x80128de0, 20, dict(provider='LIBSND.LIB:VM_G', symbol='_svm_rattr'))]:
        field = unit(name, addr, False)
        field.storage = True
        field.row.update(size=size, witness=witness)
        storage[addr] = field
    text = '.extern\tgCameraAnim, 32\nla\t$2,gCameraAnim\nsh\t$0,gCameraAnim+20\nsw\t$3,gCameraAnim+12\n'
    owners = dict(flag=1, common=2, FinalizePointSources=3)
    out = joint.camera_view_refs(caller, text, {}, storage, owners)
    assert out.strip() == 'la\t$2,frame-12\nsh\t$0,reset\nsw\t$3,frame'
    assert caller.peers == {1, 2, 3}
    for addr in storage:
        with pytest.raises(ValueError, match='member owner'):
            joint.camera_view_refs(caller, text, {}, {a: v for a, v in storage.items() if a != addr}, owners)
    for bad in (text + 'lb\t$2,gCameraAnim\n', text.replace('la\t', 'lw\t'), text.replace('+12', '+16')):
        with pytest.raises(ValueError, match='pointer use'):
            joint.camera_view_refs(caller, bad, {}, storage, owners)


def test_camera_frame_displacement_only_forms_a_pointer():
    for name, site, reg in [('InitPointSources', 0x150, 2),
                            ('FriendlyPreparePlayerAndCameraFaceListsBeforeUse', 0x44, 4),
                            ('FriendlyRevertPlayerAndCameraFaceListsAfterUse', 0x1c, 4)]:
        code = bytearray(site + 28)
        struct.pack_into('<2I', code, site, 0x3c000000 | reg << 16, 0x2400fff4 | reg << 21 | reg << 16)
        assert joint.camera_pointer_pair(name, code, site + 4)
        assert not joint.camera_pointer_pair(name, code, site)
        code[site + 7] = 0x8c
        assert not joint.camera_pointer_pair(name, code, site + 4)
        if name in joint.FRIENDLY_VIEWS:
            struct.pack_into('<4I', code, site + 12, 0x8c630008, 0x3c028000, 0x0043102b, 0x10400004)
            assert joint.state_sentinel(name, code, site + 16)
            code[site + 20] ^= 1
            assert not joint.state_sentinel(name, code, site + 16)


def test_camera_fields_use_only_the_existing_halfword_and_sdk_word():
    collision = unit('GameCamCollide', 0x800959ec, gCameraAnim=0x80128dc0)
    reset = unit('EGSDisplayReinitCameras', 0x800ccb40, gCameraAnim=0x80128dc0)
    half = unit('half', 0x80128dd4, False)
    common = unit('common', 0x80128de0, False)
    half.storage = common.storage = True
    half.row['size'] = 2
    common.row.update(size=20, witness={'provider': 'LIBSND.LIB:VM_G', 'symbol': '_svm_rattr'})
    storage = {half.start: half, common.start: common}
    sources = {('MAIN', collision.name): bytes(0x2ec) + struct.pack('<2I', 0x3c118013, 0x8e318de8),
               ('MAIN', reset.name): bytes(0x68) + struct.pack('<4I', 0x3c018013, 0xa4208dd4, 0x3c018013, 0xac208de8),
               ('MAIN', 'InitPointSources'): bytes(0x170) + struct.pack('<2I', 0x3c018013, 0xa4208dd4)}
    view = '.extern\tgCameraAnim, 44\n'
    load = view + 'lw\t$17,gCameraAnim+40\n'
    clear = view + 'sh\t$0,gCameraAnim+20\nsw\t$0,gCameraAnim+40\n'
    assert joint.camera_field_refs(collision, load, sources, storage).strip() == 'lw\t$17,common+8'
    assert joint.camera_field_refs(reset, clear, sources, storage).strip() == 'sh\t$0,half\nsw\t$0,common+8'
    for changed in (load.replace('+40', '+4'), load + 'la\t$4,gCameraAnim\n', load.replace('lw', 'lh')):
        with pytest.raises(ValueError, match='camera field'):
            joint.camera_field_refs(collision, changed, sources, storage)
    sources['MAIN', collision.name] = bytes(0x2ec) + struct.pack('<2I', 0x3c118013, 0x8e318dec)
    with pytest.raises(ValueError, match='GameCamCollide'):
        joint.camera_field_refs(collision, load, sources, storage)
    half.row['size'] = 1
    with pytest.raises(ValueError, match='reset halfword'):
        joint.camera_field_refs(reset, clear, sources, storage)
    common.row['witness']['symbol'] = '_other'
    with pytest.raises(ValueError, match='camera model owner'):
        joint.camera_field_refs(reset, clear, sources, storage)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_protected_context_relocates_stack_state_and_both_flag_bytes(tmp_path):
    call = unit('EGSDeviceProtectedCall', 0x800c77f4)
    call.row.update(size=212, asm_source='src/asm/egs_device_protected_call.s')
    ret = unit('EGSDeviceProtectReturn', 0x800c78c8)
    ret.row.update(size=120, asm_source='src/asm/egs_device_protect_return.s')
    joint.symbolic_assembly([call, ret], tmp_path)
    stores = joint.inspect(call, tmp_path / 'call.o')
    loads = joint.inspect(ret, tmp_path / 'ret.o')
    shared = {(name, kind, 0) for name in ('D_801165A8', 'D_801165AC', 'D_801165B0') for kind in (5, 6)}
    assert stores == shared | {(name, kind, 0) for name in ('D_80116598', 'D_801165B4', 'D_801165BC')
                               for kind in (5, 6)}
    assert loads == shared | {('D_801165B8', 5, 0), ('D_801165B8', 6, 2), ('D_801165B8', 6, 3)}
    assert ret.widths['D_801165B8', 2] == ret.widths['D_801165B8', 3] == 1
    source = (matching.ROOT / ret.row['asm_source']).read_text()
    with pytest.raises(ValueError, match='protected context'):
        joint.protected_context_refs(ret.name, source.replace('26028($sp)', '26032($sp)'))


def test_terrain_counter_relocation_requires_the_same_halfword():
    source = '.extern\tsf_npc_initialized_view, 4\nlhu\t$3,sf_npc_initialized_view+2\nsh\t$3,sf_npc_initialized_view+2\n'
    bindings = {'sf_npc_initialized_view': 0x801169b8, 'SfHalf_801169BA': 0x801169ba}
    assert joint.terrain_counter(source, bindings) == (
        '.extern\tSfHalf_801169BA, 2\nlhu\t$3,SfHalf_801169BA\nsh\t$3,SfHalf_801169BA\n')
    bindings['sf_npc_initialized_view'] += 2
    with pytest.raises(ValueError, match='terrain counter'):
        joint.terrain_counter(source, bindings)


def test_sector_counter_store_must_match_its_load():
    source = (matching.ROOT / 'src/asm/egs_display_los_sector_polys.s').read_text()
    result = joint.sector_counter_refs(source)
    for offset in (264, 268):
        assert result.count(f'%lo(EGSDisplaySectorOnScreen+{offset})') == 2
    with pytest.raises(ValueError, match='sector counter'):
        joint.sector_counter_refs(source.replace('27664($at)', '27660($at)'))


def test_symbolic_memory_requires_whole_fields_and_leaves_arithmetic_alone():
    source = 'sb $0,-2146381788\nlw $2,-2146381788\nli $3,-2146381788\n'
    result, refs = joint.symbolic_memory(source, [(0x8010d024, 0x8010d025)])
    assert refs == {'__sf_mem_8010d024': 0x8010d024}
    assert result == source.replace('-2146381788', '__sf_mem_8010d024', 1)
    assert joint.symbolic_memory(source, []) == (source, {})


def test_spu_heap_flag_requires_the_matching_mask_use():
    text = bytearray(0x44)
    struct.pack_into('<I', text, 0x24, 0x3c088000)
    assert not joint.spu_allocation_flag('_SpuIsInAllocateArea_', text, 0x24)
    struct.pack_into('<I', text, 0x40, 0x00681024)
    assert joint.spu_allocation_flag('_SpuIsInAllocateArea_', text, 0x24)
    assert not joint.spu_allocation_flag('another', text, 0x24)


def test_packed_audio_data_requires_an_unpatched_archive_match(tmp_path):
    data = unit('_spu_rev_param', 0x2000, False)
    data.row['size'] = 680
    obj = Obj()
    section = Section(1, '.data', 0, 4)
    obj.sections[1] = section
    section.data = bytes(688)
    archives = {tmp_path / 'LIBSPU.LIB': [Module('S_RMP2', [], obj)]}
    targets = {('MAIN', data.name): bytes(688)}
    native_sdk.numeric_audio([data], targets, archives)
    section.patches = [(132, 16, ('sym', 2))]
    with pytest.raises(ValueError, match='Unverified SDK numeric'):
        native_sdk.numeric_audio([data], targets, archives)


def test_single_switch_tail_requires_bound_and_no_explicit_last_word():
    source = ('sltu $2,$3,3\nlw $2,$L4($2)\nj $2\n.rdata\n.align 3\n$L4:\n'
              '.word $L1\n.word $L2\n.word $L3\n.text\n')
    assert joint.switch_tail(source, 16)
    assert not joint.switch_tail(source.replace(',3', ',4'), 16)
    assert not joint.switch_tail(source.replace('.text', '.word 0\n.text'), 16)


@pytest.mark.parametrize('name,start,size,address,sites', [
    ('TitleCardResult', 0x80148070, 448, 0x80146d24,
     [(0x60, 7, 0x10400011, 0), (0xe4, 7, 0x1040002d, 32)]),
    ('InterfaceModeMenuAnimate', 0x8004308c, 3964, 0x80011d50,
     [(0x4b4, 25, 0x1040007e, 0), (0xb94, 25, 0x10400067, 104)]),
    ('DOORObjDispatch', 0x8008edec, 2756, 0x80012eb0,
     [(0xb0, 41, 0x10400279, 0), (0x56c, 121, 0x1040007a, 168)]),
    ('MainLoop', 0x800145b4, 1416, 0x80010000, [(0xfc, 10, 0x104000bb, 24)]),
])
def test_mixed_switches_require_every_target_both_bounds_and_only_the_internal_gap(name, start, size, address, sites):
    code = bytearray(size)
    table = bytearray(sites[-1][3] + sites[-1][1] * 4)
    reads, entries = bytearray(), bytearray()
    if name == 'MainLoop':
        table[:16] = rb'\COMMON\%s.DEM;1'
        struct.pack_into('<2I', code, 0x2f8, 0x3c050000, 0x24a50000)
        reads.extend(struct.pack('<4I', 0x2f8, 0x105, 0x2fc, 0x106))
    for at, count, branch, base in sites:
        struct.pack_into('<9I', code, at, 0x2c620000 | count, branch, 0x00031080, 0x3c010000,
                         0x00220821, 0x8c220000 | base, 0, 0x00400008, 0)
        reads.extend(struct.pack('<4I', at + 12, 0x105, at + 20, 0x106))
        for i in range(count):
            entries.extend(struct.pack('<2I', base + i * 4, 2))
    elf = dict(sections=[dict(name='.text', data=code), dict(name='.rodata', data=table),
                         dict(name='.rel.text', type=9, data=reads), dict(name='.rel.rodata', type=9, data=entries)],
               symbols=[dict(section=0, value=0), dict(section=1, value=0)])
    owner = unit(name, start)
    owner.row['size'] = size
    owner.table = dict(address=address, size=len(table))
    if name == 'TitleCardResult':
        assert not joint.local_table(elf, 1, 0, size, owner)
        owner.bank = 'TITLE'
    assert joint.local_table(elf, 1, 0, size, owner)
    assert not joint.local_table(elf, 1, 0, size)
    for buf, where in [(table, sites[-1][3] - 1), (table, sites[-1][3]), (entries, -4), (entries, 0),
                       (reads, -4), (code, sites[0][0]), (code, sites[-1][0] + 20), (code, sites[-1][0] + 28)]:
        buf[where] ^= 1
        assert not joint.local_table(elf, 1, 0, size, owner)
        buf[where] ^= 1
    if name == 'MainLoop':
        struct.pack_into('<10I', table, 24, 0x16c, 0x3f0, 0x3f0, 0x120, 0x1a0, 0x16c, 0x3f0, 0x1b0, 0x1fc, 0x3b8)
        struct.pack_into('<2I', code, 0x12c, 0x14400005, 0x24040004)
        assert joint.main_loop_switch(owner, elf, code) == (0x118,)
        # A legal local target is still invalid if it enters the middle of the priority setup.
        for data, off in [(table, 0x24), (table, 0x28), (table, 0x34), (code, 0x12c), (code, 0x130)]:
            value, = struct.unpack_from('<I', data, off)
            struct.pack_into('<I', data, off, 0x148)
            with pytest.raises(ValueError, match='MainLoop message switch'):
                joint.main_loop_switch(owner, elf, code)
            struct.pack_into('<I', data, off, value)
        table[1] ^= 1
        assert not joint.local_table(elf, 1, 0, size, owner)


def test_jump_table_requires_every_word_to_target_its_own_code():
    table = dict(data=struct.pack('<II', 0, 4))
    rel = dict(name='.rel.rodata', type=9, data=struct.pack('<IIII', 0, 2, 4, 2))
    elf = dict(sections=[dict(name=''), dict(name='.text'), dict(name='.rodata', **table), rel],
               symbols=[dict(value=0, section=1)])
    assert joint.local_table(elf, 2, 1, 8)
    assert not joint.local_table(elf, 2, 1, 4)
    rel['data'] = rel['data'][:8]
    assert not joint.local_table(elf, 2, 1, 8)


def test_overlay_storage_requires_a_reviewed_zero_tail():
    scope = dict(id='MENU', load_address=0x8013d630)
    tail = dict(file_offset=4, size=4, sha256=matching.sha(bytes(4)))
    image = b'DATA' + bytes(4)
    assert joint.overlay_storage_bounds(scope, {}, image) is None
    assert joint.overlay_storage_bounds(scope, dict(excluded=[tail]), image) == (0x8013d634, 0x8013d638)
    for bad in (image + bytes(4), image[:-1] + b'x'):
        with pytest.raises(ValueError, match='MENU'):
            joint.overlay_storage_bounds(scope, dict(excluded=[tail]), bad)


def test_overlay_access_needs_its_own_bank_and_complete_field(monkeypatch):
    u = unit('reader', 0x80140000, field=0x80149000)
    elf = dict(symbols=[dict(name='field')], sections=[
        dict(name='.text', data=struct.pack('<II', 0x3c020000, 0x8c430004)),
        dict(name='.rel.text', data=struct.pack('<IIII', 0, 5, 4, 6))])
    monkeypatch.setattr(joint, 'read_elf', lambda path: elf)
    raw = struct.pack('<II', 0x3c028015, 0x8c439004)
    bounds = (0x80149000, 0x80149008)
    assert not list(joint.observed_storage(u, raw, 0, bounds))
    u.bank = 'TITLE'
    assert not list(joint.observed_storage(u, raw, 0))
    assert not list(joint.observed_storage(u, raw, 0, (bounds[0], bounds[1] - 1)))
    assert list(joint.observed_storage(u, raw, 0, bounds)) == [
        (0x80149004, 4, ('TITLE', 'reader', 4, 'field'))]
    u.bindings['field'] = None
    assert not list(joint.observed_storage(u, raw, 0, bounds))


def test_storage_witness_is_a_direct_retail_access_not_a_declared_extent(monkeypatch):
    u = unit('reader', 0x80010000, field=0x80119000)
    elf = dict(symbols=[dict(name='field')], sections=[
        dict(name='.text', data=struct.pack('<II', 0x3c020000, 0x84430002)),
        dict(name='.rel.text', data=struct.pack('<IIII', 0, 5, 4, 6))])
    monkeypatch.setattr(joint, 'read_elf', lambda path: elf)
    raw = struct.pack('<II', 0x3c028012, 0x84439002)
    assert list(joint.observed_storage(u, raw, 0)) == [(0x80119002, 2, ('MAIN', 'reader', 4, 'field'))]
    for wrong in (0x3c038012, 0x3c028011):
        assert not list(joint.observed_storage(u, struct.pack('<I', wrong) + raw[4:], 0))


def test_wider_access_cannot_use_partial_bss():
    u = unit('load', 0x1000, ref=0x2006)
    u.widths['ref', 0] = 4
    storage = unit('field', 0x2000, False)
    storage.storage = True
    assert joint.close({0: u, 1: storage}, {0: {('ref', 7, 0)}, 1: set()})[0] == [1]


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_bone_facing_assembly_relocates_both_halves_of_the_light_pointer(tmp_path):
    u = unit('EGSDisplayFindHMDBoneNormalFacing', 0x800d2bf0)
    u.row.update(size=484, asm_source='src/asm/egs_display_find_hmd_bone_normal_facing.s')
    joint.symbolic_assembly([u], tmp_path)
    refs = joint.inspect(u, tmp_path / 'facing.o')
    assert {ref for ref in refs if ref[0] == 'SfFlatLightOff'} == {
        ('SfFlatLightOff', 5, 0), ('SfFlatLightOff', 6, 0)}


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_edge_minimum_must_pair_with_signed_upper_limit(tmp_path):
    u = unit('D_8010D118', 0x8010d118, False)
    u.row['size'] = 12
    for upper in (-2048, 2048):
        source = tmp_path / 'edge.s'
        source.write_text(f'.globl {u.name}\n{u.name}:\n.word 13\n.word D_80000001\n.word {upper}\n'
                          '.globl other\nother:\n.word 0, 0\n')
        other = unit('other', 0x8010d124, False)
        u.path = other.path = source
        joint.assemble_data([u, other], tmp_path)
        if upper == -2048:
            assert joint.inspect(u, tmp_path / 'edge.o') == set()
        else:
            with pytest.raises(ValueError, match='paired friendly'):
                joint.inspect(u, tmp_path / 'edge.o')


def test_address_formation_needs_a_real_dereference(monkeypatch):
    u = unit('reader', 0x80010000, array=0x80119000)
    elf = dict(symbols=[dict(name='array')], sections=[
        dict(name='.text', data=struct.pack('<II', 0x3c020000, 0x24420000)),
        dict(name='.rel.text', data=struct.pack('<IIII', 0, 5, 4, 6))])
    monkeypatch.setattr(joint, 'read_elf', lambda path: elf)
    raw = struct.pack('<II', 0x3c028012, 0x24429000)
    assert not list(joint.observed_storage(u, raw, 0))
    assert not list(joint.observed_storage(u, raw + struct.pack('<I', 0x8c630004), 0))
    assert list(joint.observed_storage(u, raw + struct.pack('<I', 0x8c430004), 0))[0][:2] == (0x80119004, 4)


def test_field_accesses_stop_when_the_base_is_replaced_or_control_splits():
    # Independent lw/subu, two stores, then replace the base with a loaded pointer.
    raw = struct.pack('<7I', 0x26100000, 0x8e22000c, 0x00431023, 0xae020000,
                      0xa6030004, 0x8e100008, 0xae020010)
    assert list(joint.field_accesses(raw, 0, 16, {})) == [(0, 4), (4, 2), (8, 4)]
    assert list(joint.field_accesses(raw, 0, 16, {12: ('other', 6)})) == [(4, 2), (8, 4)]
    for stop in (0x0c000000, 0x10000002, 0x03e00008, 0x00438021, 0x26100004):
        assert not list(joint.field_accesses(raw[:8] + struct.pack('<I', stop) + raw[12:], 0, 16, {}))
    assert not list(joint.field_accesses(struct.pack('<I', 0x0c000000) + raw, 4, 16, {}))


def test_camera_pointer_cannot_back_storage_outside_startup_clear():
    targets = {('MAIN', 'GameCameraSetModeSnapToWall'): bytes(0x68) + struct.pack('<III', 0x8f83011c, 0, 0x8c620000),
               ('MAIN', 'gCamera'): struct.pack('<I', joint.BSS_END)}
    with pytest.raises(ValueError, match='camera pointer'):
        joint.camera_word(targets, 0x80115c68)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_shared_literal_requires_the_complete_pool(tmp_path):
    reader = unit('reader', 0x1000)
    reader.table = dict(address=0x2000, size=16)
    reader.path = tmp_path / 'reader.o'
    source = ('.section .rodata\n.Lpool:\n.space 16\n.text\n.globl reader\n.ent reader\nreader:\n'
              'lui $2,%hi(.Lpool)\naddiu $2,$2,%lo(.Lpool)\n.end reader\n')
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', reader.path],
                   input=source.encode(), check=True)
    units = [reader, unit('start', 0x2000, False), unit('tail', 0x2008, False)]
    targets = {('MAIN', 'reader', 'table'): bytes(16)}
    joint.pool_literals(units, tmp_path, targets)
    refs = joint.inspect(reader, tmp_path / 'checked.o')
    assert reader.table is None and reader.peers == {1, 2}
    assert joint.close(dict(enumerate(units)), {0: refs, 1: set(), 2: set()})[0] == [0, 1, 2]
    assert joint.close(dict(enumerate(units[:2])), {0: refs, 1: set()})[0] == [1]


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_aligned_singleton_links_original_section_without_providing_fill(tmp_path):
    source = tmp_path / 'data.s'
    source.write_text('.globl a\n.data\na:\n.word 1, 2\n')
    subprocess.run(['mipsel-linux-gnu-as', '-EL', '-o', source.with_suffix('.o'), source], check=True)
    array = unit('a', 0x2000, False)
    array.row['size'] = 16
    array.path = source
    joint.assemble_data([array], tmp_path)
    assert array.size == 8 and array.padding == 8 and array.section_size == 16
    out = tmp_path / '0.o'
    assert joint.inspect(array, out) == set()
    assert out.read_bytes() == source.with_suffix('.o').read_bytes()
    joint.check_map(' .data 0x2000 0x10 0.o', {0: array}, [0])
    with pytest.raises(ValueError, match='extent'):
        joint.check_map(' .data 0x2000 0x8 0.o', {0: array}, [0])
    units = {0: array, 1: unit('reader', 0x1000, tail=0x2008)}
    assert joint.close(units, {0: set(), 1: {('tail', 7, 0)}})[0] == [0]


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
@pytest.mark.parametrize('extra', ['.word 3', '.word external', '.globl other\nother:'])
def test_unexpected_tail_or_ownership_in_aligned_singleton_fails(tmp_path, extra):
    source = tmp_path / 'data.s'
    source.write_text('.globl a\n.data\na:\n.word 1, 2\n')
    subprocess.run(['mipsel-linux-gnu-as', '-EL', '-o', source.with_suffix('.o')],
                   input=(source.read_text() + extra + '\n').encode(), check=True)
    array = unit('a', 0x2000, False)
    array.row['size'] = 16
    array.path = source
    with pytest.raises(ValueError, match='aligned singleton'):
        joint.assemble_data([array], tmp_path)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_data_split_keeps_raw_address_out_of_closed_neighbor(tmp_path):
    source = tmp_path / 'data.s'
    source.write_text('.globl a\n.data\na:\n.word 0x80100000, 0\n.globl b\nb:\n.word 1, 2\n')
    units = [unit('a', 0x1000, False), unit('b', 0x1008, False)]
    for u in units:
        u.path = source
    joint.assemble_data(units, tmp_path)
    assert joint.inspect(units[0], tmp_path / 'a.o') == 'possible fixed data pointer'
    assert joint.inspect(units[1], tmp_path / 'b.o') == set()


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_player_call_requires_init_and_unpatched_compiler_relocation(tmp_path):
    caller = unit('PLAYERObjDispatch', 0x8002337c, SfOvlEntry_80153D88=0x80153d88)
    callee = unit('PlayerInit', 0x80153d88)
    callee.bank = 'INIT'
    code = struct.pack('<II', 0x03e00008, 0)
    native_sdk.assemble_text(tmp_path, 1, callee, code, [])
    args = (tmp_path, [caller, callee], [1], {1: set()},
            {('MAIN', caller.name): bytes(0x90) + struct.pack('<II', 0x0c054f62, 0x27a50020),
             ('INIT', callee.name): code}, '0x80115c68', joint.INIT_CALLS[:1])
    for addend in (0, 1):
        native_sdk.assemble_text(tmp_path, 0, caller, bytes(0x90) + struct.pack('<II', 0x0c000000 + addend, 0x27a50020),
                                 ['.reloc PLAYERObjDispatch+144,R_MIPS_26,SfOvlEntry_80153D88'])
        if not addend:
            assert joint.init_calls(*args)[0][0]['provider'] == '1.o'
        else:
            with pytest.raises(ValueError, match='call relocation'):
                joint.init_calls(*args)
    callee.bank = 'PARK2'
    with pytest.raises(ValueError, match='closed INIT'):
        joint.init_calls(*args)


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_real_joint_link_and_retail_mismatch(tmp_path):
    units = {0: unit('fn', 0x80010000), 1: unit('table', 0x80020000, False, entry=0x80010000)}
    sources = ['.text\n.globl fn\n.ent fn\nfn:\n.set noreorder\njr $ra\nnop\n.end fn\n',
               '.data\n.globl table\ntable:\n.word entry, 7\n']
    imports = {}
    for k, u in units.items():
        u.path = tmp_path / f'input{k}.o'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', u.path],
                       input=sources[k].encode(), check=True)
        imports[k] = joint.inspect(u, tmp_path / f'{k}.o')
    assert imports == {0: set(), 1: {('entry', 2, 0)}}
    targets = {('MAIN', 'fn'): struct.pack('<II', 0x03e00008, 0),
               ('MAIN', 'table'): struct.pack('<II', 0x80010000, 7)}
    assert joint.link(tmp_path, 'MAIN', units, imports, targets, '0x80100000') == ([0, 1], {})
    targets['MAIN', 'table'] = bytes(8)
    with pytest.raises(ValueError, match='Joint retail mismatch: table'):
        joint.link(tmp_path, 'MAIN', units, imports, targets, '0x80100000')


def test_title_palette_only_covers_final_color_pair_in_a_complete_header():
    raw = bytearray(0x280)
    raw[:4] = b'SC\x13\x01'
    struct.pack_into('<16H', raw, 0x60, 0x6318, 0x56b5, 0x4e73, 0x4631, 0x3def, 0x35ad, 0x2d6b,
                     0x2529, 0x2108, 0x1ce7, 0x18c6, 0x14a5, 0x1084, 0x0c63, 0x0421, 0x8000)
    raw[0x80:0x200] = b'\x21' * 384
    assert joint.title_card_palette(raw) == {0x7c: 0x80000421}
    for off in (0, 2, 0x60, 0x7c, 0x7f, 0x200):
        raw[off] ^= 1
        with pytest.raises(ValueError):
            joint.title_card_palette(raw)
        raw[off] ^= 1
    with pytest.raises(ValueError):
        joint.title_card_palette(raw[:-1])
    raw[0x100:0x180] = bytes(128)
    with pytest.raises(ValueError):
        joint.title_card_palette(raw)


def test_title_verify_buffer_needs_matching_read_and_compare_lengths():
    get, read, compare = bytearray(0x18), bytearray(0x1dc), bytearray(0x584)
    struct.pack_into('<6I', get, 0, 0x3c028012, 0x244217b8, 0xac820000, 0x24020100, 0x10c00005, 0xaca20000)
    struct.pack_into('<19I', read, 0x190, 0x27a40018, 0x27a5001c, 0x0c024cab, 0x00003021,
                     0x8fa3001c, 0x3c028015, 0x8c42a808, 0, 0x00620018, 0x00002021, 0x3c058014,
                     0x24a56d10, 0x3c068015, 0x24c6b258, 0xafa30010, 0x00004812, 0x25270280, 0x0c050012, 0)
    struct.pack_into('<10I', compare, 0x55c, 0x27a40018, 0x27a5001c, 0x0c024cab, 0x00003021,
                     0x8fa50018, 0x8fa6001c, 0x3c048015, 0x2484b258, 0x0c03b48d, 0)
    targets = {('MAIN', 'SaveGetMemoryCardBlock'): get, ('TITLE', 'TitleRunCardOp'): read,
               ('TITLE', 'TitleExecute'): compare}
    assert [r[:2] for r in joint.title_verify_storage(targets)] == [(0x8014b258, 256)]
    for data, off in ((get, 0xc), (get, 0x14), (read, 0x1c4), (read, 0x1c8), (read, 0x1d4),
                      (compare, 0x570), (compare, 0x578)):
        data[off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.title_verify_storage(targets))
        data[off] ^= 1


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_title_direct_card_calls_do_not_create_general_cross_bank_bindings(tmp_path):
    stop = unit('MemCardStop', 0x8013f57c)
    stop.bank = 'MOVIE'
    caller = unit('TitleCardShutdown', 0x80147a70, stop=None)
    caller.bank = 'TITLE'
    caller.row.update(size=16, external_functions=[dict(name='stop', bank='MOVIE', address=hex(stop.start))])
    refs = {('stop', 4, 0)}
    code = bytearray(16)
    struct.pack_into('<I', code, 8, 0x0c000000)

    def check(*extra):
        native_sdk.assemble_text(tmp_path, 0, caller, code,
                                 [*extra, '.reloc TitleCardShutdown+8,R_MIPS_26,stop'])
        return joint.card_caller(caller, refs, {stop.name: stop})

    assert check().bindings['stop'] == stop.start
    assert caller.bindings['stop'] is None
    with pytest.raises(ValueError, match='card calls'):
        check('.reloc TitleCardShutdown,R_MIPS_26,stop')
    stop.bank = 'INIT'
    with pytest.raises(ValueError, match='card provider'):
        check()
    stop.bank = 'MOVIE'
    code[12] ^= 1
    with pytest.raises(ValueError, match='overlay call'):
        check()
    assert caller.bindings['stop'] is None


def test_title_callbacks_keep_repeated_slots_and_null_slots(monkeypatch):
    table = unit('D_TITLE_80146C40', 0x80146c40, False)
    table.bank = 'TITLE'
    table.row['size'] = 28
    entries = {}
    refs = {}
    for name, addr in [('TitleMoveSaveSlot', 0x80148cd4), ('TitleMoveMenuHighlight', 0x80148d88),
                       ('TitleSlotMenuSelect', 0x80148e70)]:
        entries[name] = unit(name, addr)
        entries[name].bank = 'TITLE'
        table.bindings[name] = addr
    for index, name in enumerate(['TitleMoveSaveSlot', 'TitleMoveMenuHighlight', 'TitleMoveMenuHighlight',
                                  None, 'TitleSlotMenuSelect', None, None]):
        if name:
            refs[4 * index] = [(name, 2, 0, 0)]
    data = bytearray(28)
    monkeypatch.setattr(joint, 'word_relocations', lambda _: (data, refs))
    joint.check_title_callbacks(table, entries)
    refs[12] = refs[0]
    with pytest.raises(ValueError):
        joint.check_title_callbacks(table, entries)
    del refs[12]
    for bad in (refs[0], refs[8] * 2, [('TitleMoveMenuHighlight', 4, 0, 0)]):
        refs[8] = bad
        with pytest.raises(ValueError):
            joint.check_title_callbacks(table, entries)
    refs[8] = refs[4]
    data[24] = 1
    with pytest.raises(ValueError):
        joint.check_title_callbacks(table, entries)
    data[24] = 0
    entries['TitleMoveMenuHighlight'].bank = 'MAIN'
    with pytest.raises(ValueError):
        joint.check_title_callbacks(table, entries)


def test_new_game_requires_state_four_menu_selection_mode_eight_and_level_store():
    table = bytearray(64)
    struct.pack_into('<I', table, 0x28, 0x80014754)
    targets = {('MAIN', 'MainLoop', 'table'): table}
    def emit(bank, name, off, *words):
        code = targets.setdefault((bank, name), bytearray(0x180))
        struct.pack_into(f'<{len(words)}I', code, off, *words)

    emit('TITLE', 'TitleReadPad', 0xd4, 0x3c028015, 0x8c42a8b0, 0,
         0x00021080, 0x3c018014, 0x00220821, 0x8c266c24, 0, 0x10c00016)
    emit('TITLE', 'TitleReadPad', 0x11c, 0x3084001f, 0x24030001, 0x00021080, 0x00451021,
         0x8c420000, 0x00831804, 0x00431024, 0x10400005, 0, 0x00c0f809, 0)
    emit('TITLE', 'TitleMainMenuSelect', 0x54, 0x3c038015, 0x8c63a8f0,
         0x24020001, 0x1062006a, 0x28620002, 0x10400005, 0, 0x10600007, 0)
    emit('TITLE', 'TitleEnterMode8', 4, 0x10800006, 0xafbf0010, 0x0c051e9c,
         0, 0x24020008, 0x3c018015, 0xac22a8b0)
    emit('TITLE', 'TitleExecute', 0x80, 0x0c005825, 0, 0x3c038015, 0x8c63a8b0,
         0x24020009, 0x1062000e, 0x2862000a, 0x10400005, 0x24020008, 0x10620029, 0)
    emit('MAIN', 'SysChangeLevel', 8, 0x00808021, 0x2e020015, 0x14400002,
         0xafbf0014, 0x00008021, 0x3c018011, 0xa02063b1, 0x0c005861, 0x24040004,
         0x3c018013, 0xa4300c88)
    joint.check_new_game(targets)
    for key, code in targets.items():
        for offset in range(0, len(code), 4):
            if code[offset:offset + 4] == bytes(4):
                continue
            code[offset] ^= 1
            with pytest.raises(ValueError):
                joint.check_new_game(targets)
            code[offset] ^= 1


def test_title_mode_stack_requires_matching_push_and_pop_layout():
    setup, push, pop = bytearray(0x68), bytearray(0xa4), bytearray(0x68)
    struct.pack_into('<2I', setup, 0x60, 0x3c018015, 0xac20a8ec)
    struct.pack_into('<14I', push, 0, 0x3c028015, 0x8c42a8ec, 0x27bdffe8, 0xafb00010,
                     0x00808021, 0x2842000a, 0x14400007, 0xafbf0014, 0x24040001, 0x00002821,
                     0x3c068014, 0x24c66d04, 0x0c03770d, 0x240703bc)
    struct.pack_into('<19I', push, 0x58, 0x3c058015, 0x8ca5a8b0, 0x24020003, 0x10a2000f,
                     0, 0x3c028015, 0x8c42a8ec, 0x3c048015, 0x8c84a8f0, 0x00021880, 0x24420001,
                     0x3c018015, 0x00230821, 0xa425b5d2, 0x3c018015, 0x00230821, 0xa424b5d0,
                     0x3c018015, 0xac22a8ec)
    struct.pack_into('<11I', pop, 0x3c, 0x3c038015, 0x8c63a8ec, 0, 0x2463ffff, 0x00031080,
                     0x3c018015, 0x00220821, 0x8424b5d0, 0x3c018015, 0x00220821, 0x8425b5d2)
    targets = {('TITLE', 'TitleSetupCardScreen'): setup, ('TITLE', 'TitleModePush'): push,
               ('TITLE', 'TitleModePop'): pop}
    assert [r[:2] for r in joint.title_mode_storage(targets)] == [(0x8014b5d0, 40)]
    for code, offset in ((setup, 0x64), (push, 0x14), (push, 0x7c), (push, 0x98), (pop, 0x48), (pop, 0x64)):
        code[offset] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.title_mode_storage(targets))
        code[offset] ^= 1


def test_title_card_proves_only_first_sprite_word_and_line_color():
    setup, sprites = bytearray(0xb0), bytearray(0x3c)
    card, build = bytearray(0x38c), bytearray(0x18)
    struct.pack_into('<4I', setup, 0xa0, 0x3c048015, 0x2484b088, 0x0c021235, 0x2405000a)
    struct.pack_into('<I', sprites, 0x08, 0x00809021)
    struct.pack_into('<7I', sprites, 0x20, 0x10a0001f, 0xafb00018, 0x3c140100, 0x24131000,
                     0x24900028, 0x24020008, 0xae540000)
    struct.pack_into('<2I', card, 0x60, 0x3c158015, 0x26b5ad94)
    struct.pack_into('<9I', card, 0x114, 0x02a02021, 0x3c050046, 0x34a51e28, 0x3207ffff,
                     0x00f43025, 0x0c032052, 0x00f23825, 0xaeb10004, 0x26b50018)
    struct.pack_into('<6I', build, 0, 0x3c020300, 0xac820008, 0x3c024000, 0x00a22825, 0xac800004, 0xac85000c)
    struct.pack_into('<9I', card, 0x344, 0x3c124046, 0x36521e28, 0x3c108015, 0x2610ad94,
                     0x00008821, 0x8e020000, 0, 0x14400007, 0)
    struct.pack_into('<3I', card, 0x380, 0x3c018015, 0x00310821, 0xac32ada0)
    targets = {('TITLE', 'TitleSetupCardScreen'): setup, ('MAIN', 'TextSpriteInitialize'): sprites,
               ('TITLE', 'AnimateMemCardScreen'): card, ('MAIN', 'EGSDisplayBuildLineF'): build}
    assert [r[:2] for r in joint.title_card_storage(targets)] == [(0x8014b088, 4), (0x8014ada0, 4)]
    for code, offset in ((setup, 0xa8), (sprites, 0x38), (card, 0x128), (build, 0x14), (card, 0x388)):
        code[offset] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.title_card_storage(targets))
        code[offset] ^= 1


def test_title_slot_arrays_need_exact_backward_clear_and_preincrement_loop():
    menu = bytearray(0x68)
    slots = bytearray(0xa8)
    struct.pack_into('<8I', menu, 0x48, 0x24110007, 0x3403ffff, 0x3c028015, 0x2442b466,
                     0xa4430000, 0x2631ffff, 0x0621fffd, 0x2442fffe)
    struct.pack_into('<I', slots, 0x1c, 0x00002821)
    struct.pack_into('<27I', slots, 0x3c,
                     0x3c078015, 0x24e7b46c, 0x3c068015, 0x24c6b458, 0x00001821,
                     0x2484000c, 0x24e70004, 0x24c60002, 0x2463000c,
                     0x3c018015, 0x00230821, 0xac2aa85c, 0x3c018015,
                     0x00230821, 0xac26a864, 0x8ce20000, 0, 0x18400005, 0x24a50001,
                     0x00021080, 0x00491021, 0x08052722, 0xac820000, 0xac880000,
                     0x28a20005, 0x1440ffec, 0x2484000c)
    targets = {('TITLE', 'TitleBuildMenu'): menu, ('TITLE', 'TitleBuildSlotMenu'): slots}
    assert [r[:2] for r in joint.title_slot_storage(targets)] == [(0x8014b458, 16), (0x8014b470, 20)]
    for code, offset in ((menu, 0x48), (menu, 0x64), (slots, 0x54), (slots, 0x9c)):
        code[offset] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.title_slot_storage(targets))
        code[offset] ^= 1


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_init_length_requires_linked_file_boundaries(tmp_path):
    symbol = 'SfAbs_00009038'
    scope = dict(id='INIT', load_address=0x8014c0a8, file_size=0x9038)
    first = unit('first', 0x8014c0a8, False)
    last = unit('last', 0x801550d8, False)
    caller = unit('ClearHeapBelow', 0x8014d744)
    caller.row.update(size=0x2c, absolute_symbols=[dict(name=symbol, value=0x9038)])
    units = [first, last, caller]
    for u in units:
        u.bank = 'INIT'
    for i, u in enumerate(units[:2]):
        u.path = tmp_path / f'{i}.s'
        u.path.write_text(f'.globl {u.name}\n.data\n{u.name}:\n.word 1, 2\n')
    joint.assemble_data(units, tmp_path)
    raw = bytes(0x1c) + struct.pack('<4I', 0x3c020000, 0x24420000, 0x00021082, 0x00822023)
    native_sdk.assemble_text(tmp_path, 2, caller, raw, [
        f'.reloc ClearHeapBelow+28,R_MIPS_HI16,{symbol}',
        f'.reloc ClearHeapBelow+32,R_MIPS_LO16,{symbol}'])
    imports = {i: joint.inspect(u, tmp_path / f'{i}.o') for i, u in enumerate(units)}
    caller.row['absolute_symbols'][0]['value'] += 1
    with pytest.raises(ValueError, match='INIT file boundaries'):
        joint.bind_init_size(units, imports, [scope])
    caller.row['absolute_symbols'][0]['value'] -= 1
    joint.bind_init_size(units, imports, [scope])
    assert joint.close({0: first, 2: caller}, imports)[0] == [0]
    assert joint.close({1: last, 2: caller}, imports)[0] == [1]
    targets = {('INIT', u.name): struct.pack('<II', 1, 2) for u in units[:2]}
    targets['INIT', caller.name] = raw[:0x1c] + struct.pack('<II', 0x3c020001, 0x24429038) + raw[0x24:]
    assert joint.link(tmp_path, 'INIT', dict(enumerate(units)), imports, targets, '0x80100000') == ([0, 1, 2], {})
    # Only contextual images that include the allocator may expose the packet start.
    image = joint.read_elf(tmp_path / 'INIT.elf')
    assert all(sym['name'] != 'SfData_801550E0' for sym in image['symbols'])
    args = (dict(enumerate(units)), imports, targets, '0x80100000')
    for bank, end in [('INIT', 1), ('MAIN', 1), ('INIT-call', 0)]:
        with pytest.raises(ValueError, match='packet boundary'):
            joint.link(tmp_path, bank, *args, packet_end=end)
    assert joint.link(tmp_path, 'INIT-call', *args, packet_end=1) == ([0, 1, 2], {})
    image = joint.read_elf(tmp_path / 'INIT-call.elf')
    labels = {s['name']: s for s in image['symbols']}
    packet = labels['SfData_801550E0']
    assert packet['section'] == labels['last']['section']
    assert packet['value'] == last.start + last.size and packet['size'] == 0

    # STATE carries the same section-end label plus the capacity computed
    # between the TCACHE and TITLE headers. Neither may stand in for the other.
    with pytest.raises(ValueError, match='Missing state boundaries'):
        joint.link(tmp_path, 'STATE-call', *args, packet_end=1)
    for key, bank, name, addr in ((3, 'TCACHE', 'tcacheOverlayId', 0x8013d630),
                                  (4, 'TITLE', 'titleOverlayId', 0x80146630)):
        header = unit(name, addr, False)
        header.bank = bank
        header.path = tmp_path / f'header{key}.o'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', header.path],
                       input=f'.data\n.globl {name}\n{name}:\n.word 1, 2\n'.encode(), check=True)
        args[0][key] = header
        imports[key] = joint.inspect(header, tmp_path / f'{key}.o')
        targets[bank, name] = struct.pack('<II', 1, 2)
    with pytest.raises(ValueError, match='texture cache boundaries'):
        joint.link(tmp_path, 'SUBWAY-init', *args, cache_bounds=(3, 4))
    with pytest.raises(ValueError, match='texture cache boundaries'):
        joint.link(tmp_path, 'STATE-call', *args, cache_bounds=(4, 3), packet_end=1)
    with pytest.raises(ValueError, match='texture cache boundaries'):
        joint.link(tmp_path, 'MOVIE-state', *args, cache_bounds=(3, 4), packet_end=1)
    assert joint.link(tmp_path, 'STATE-call', *args, cache_bounds=(3, 4), packet_end=1) == (list(range(5)), {})
    labels = {s['name']: s for s in joint.read_elf(tmp_path / 'STATE-call.elf')['symbols']}
    assert labels['SfData_801550E0']['section'] == labels['last']['section']
    assert labels['_tcache_size']['value'] == 0x9000


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_chopper_npc_marker_needs_initialized_end_and_both_observed_fields(tmp_path):
    name = joint.CHOPPER_NPC
    base = 0x8014b9d8
    bounds = [{'id': 'CHOPPER', 'storage_bounds': (base, base + 568)}]
    boundary = unit('D_CHOPPER_8014B9D0', base - 8, False)
    caller = unit('ChopperObjectInit', 0x80148000, **{name: base})
    caller.bank = boundary.bank = 'CHOPPER'
    caller.row['size'] = 0x2b0
    units = [boundary, caller]
    boundary.path = tmp_path / 'end.o'
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', boundary.path],
                   input=b'.data\n.globl D_CHOPPER_8014B9D0\nD_CHOPPER_8014B9D0:\n.word 1, 2\n', check=True)
    assert joint.inspect(boundary, tmp_path / '0.o') == set()
    joint.emit_storage(units, tmp_path, 'CHOPPER', {
        (base + 36, 4): ('CHOPPER', caller.name, 0x298, name),
        (base + 56, 2): ('CHOPPER', caller.name, 0x2a8, name)})
    raw = bytearray(caller.size)
    struct.pack_into('<13I', raw, 0x210, 0x3c028015, 0x2442b9d8, 0x3c018015, 0xac20bb44,
                     0x3c018015, 0xac20bb48, 0x3c018015, 0xac20bb4c, 0x3c018015, 0xac20bb74,
                     0x3c018015, 0xac20bb7c, 0xac82001c)
    struct.pack_into('<2I', raw, 0x294, 0x3c018015, 0xac22b9fc)
    struct.pack_into('<2I', raw, 0x2a4, 0x3c018015, 0xa42bba10)
    code = raw.copy()
    relocs = []
    for off, hi, lo in ((0x210, 0x3c020000, 0x24420000), (0x294, 0x3c010000, 0xac220024),
                        (0x2a4, 0x3c010000, 0xa42b0038)):
        struct.pack_into('<II', code, off, hi, lo)
        relocs.extend([f'.reloc {caller.name}+{off},R_MIPS_HI16,{name}',
                       f'.reloc {caller.name}+{off+4},R_MIPS_LO16,{name}'])
    refs = {(name, 5, 0), (name, 6, 0), (name, 6, 36), (name, 6, 56)}
    imports = {0: set(), 1: refs.copy(), 2: set(), 3: set()}
    targets = {('CHOPPER', caller.name): raw, ('CHOPPER', boundary.name): struct.pack('<II', 1, 2)}

    def bind():
        native_sdk.assemble_text(tmp_path, 1, caller, code, relocs)
        joint.bind_chopper_npc(units, imports, bounds, targets)

    boundary.row['size'] -= 1
    with pytest.raises(ValueError, match='NPC boundary'):
        bind()
    boundary.row['size'] += 1
    code[0x2a8] ^= 1
    with pytest.raises(ValueError, match='NPC relocation'):
        bind()
    code[0x2a8] ^= 1
    units[3].row['size'] += 2
    with pytest.raises(ValueError, match='NPC field'):
        bind()
    units[3].row['size'] -= 2
    bind()
    assert caller.peers == {0, 2, 3} and not imports[1]
    assert joint.link(tmp_path, 'CHOPPER', dict(enumerate(units)), imports, targets, '0x80100000') == (
        [0, 1, 2, 3], {})
    labels = {s['name']: s for s in joint.read_elf(tmp_path / 'CHOPPER.elf')['symbols']}
    assert labels[name]['section'] == labels[boundary.name]['section']
    assert labels[name]['value'] == base and labels[name]['size'] == 0


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_camera_packet_requires_exact_hi_lo_pair_and_no_other_references(tmp_path):
    symbol = 'SfData_801550E0'
    camera = unit('EGSDisplayCameraMalloc', 0x800caed0, SfData_801550E0=0x801550e0)
    raw = bytes(0xd8) + struct.pack('<II', 0x3c020000, 0x24420000)
    refs = {(symbol, 5, 0), (symbol, 6, 0), ('other', 7, 0)}
    for hi, lo in [(0xd8, 0xdc), (0xd4, 0xdc), (0xd8, 0xe0)]:
        native_sdk.assemble_text(tmp_path, 0, camera, raw + bytes(4), [
            f'.reloc {camera.name}+{hi},R_MIPS_HI16,{symbol}',
            f'.reloc {camera.name}+{lo},R_MIPS_LO16,{symbol}'])
        if (hi, lo) == (0xd8, 0xdc):
            assert joint.packet_refs(camera, refs) == {('other', 7, 0)}
            assert len(refs) == 3
            for bad in [refs | {(symbol, 6, 4)}, refs - {(symbol, 5, 0)}]:
                with pytest.raises(ValueError, match='camera packet'):
                    joint.packet_refs(camera, bad)
            camera.bindings[symbol] += 4
            with pytest.raises(ValueError, match='camera packet'):
                joint.packet_refs(camera, refs)
            camera.bindings[symbol] -= 4
        else:
            with pytest.raises(ValueError, match='camera packet'):
                joint.packet_refs(camera, refs)


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'objcopy')),
                    reason='requires matching binutils')
def test_subway_setter_must_bind_the_objective_callback_not_the_movie_callback(tmp_path):
    movie = unit('LevelSetObjectiveInstructionsCallback', 0x8001746c)
    objective = unit('sub_8001747C', 0x8001747c)
    caller = unit('SubwayObjectiveInstructions', 0x80148590, LevelSetObjectiveInstructionsCallback=movie.start)
    caller.bank = 'SUBWAY'
    caller.row['size'] = 16
    native_sdk.assemble_text(tmp_path, 2, caller, bytes(8) + struct.pack('<II', 0x0c000000, 0x00002021),
                             [f'.reloc {caller.name}+8,R_MIPS_26,{movie.name}'])
    with pytest.raises(ValueError, match='objective setter binding'):
        joint.subway_objective_setter(caller, tmp_path)
    caller.bindings[movie.name] = objective.start
    joint.subway_objective_setter(caller, tmp_path)
    imports = {0: set(), 1: set(), 2: joint.inspect(caller, tmp_path / 'checked.o')}
    assert imports[2] == {(objective.name, 4, 0)}
    assert joint.close({0: movie, 2: caller}, imports)[0] == [0]
    assert joint.close({0: movie, 1: objective, 2: caller}, imports)[0] == [0, 1, 2]


def test_checkpoint_storage_tracks_array_bounds_and_shared_reader_writer_offsets(monkeypatch):
    # Collect the full instruction sequences, then change one bound,
    # address, shift or stride at a time in the otherwise valid fixture.
    buffers = {}

    def capture(targets, bank, name, offset, *words):
        raw = buffers.setdefault((bank, name), bytearray(0x520))
        struct.pack_into(f'<{len(words)}I', raw, offset, *words)

    with monkeypatch.context() as patch:
        patch.setattr(joint, 'check_storage_words', capture)
        list(joint.continue_storage({}))
    spans = list(joint.continue_storage(buffers))
    assert [(addr, size) for addr, size, _ in spans] == [
        (0x8012197a, 198), (0x80121a40, 80), (0x80121a90, 1040), (0x80121ea0, 240)]
    assert spans[-1][0] + spans[-1][1] == 0x80121f90
    for name, sites in (
            ('SaveCreateContinue', (0xc, 0x14)),
            ('iSaveCreateContinue', (0x6c, 0x98, 0x274, 0x288, 0x294, 0x2dc, 0x2f8, 0x364, 0x368,
                                    0x374, 0x37c, 0x388, 0x3e0, 0x424, 0x42c, 0x448, 0x45c, 0x470, 0x478, 0x488)),
            ('SaveRestoreContinue', (0x130, 0x150, 0x248, 0x250, 0x264, 0x278)),
            ('WeaponGetSaveInfo', (8, 0x88, 0xf0, 0xf8, 0x108))):
        for off in sites:
            buffers['MAIN', name][off] ^= 1
            with pytest.raises(ValueError, match='storage witness'):
                list(joint.continue_storage(buffers))
            buffers['MAIN', name][off] ^= 1


def test_action_sequence_needs_a_complete_stride_through_the_negative_sentinel():
    first, second = unit('first', 0x1000, False), unit('second', 0x1030, False)
    first.row['size'], second.row['size'] = 48, 24
    targets = {('MAIN', 'first'): bytes(48), ('MAIN', 'second'): struct.pack('<h', -1) + bytes(22)}
    resident = {1: first, 2: second}
    assert joint.action_sequence(0x1018, resident, targets) == {1, 2}
    assert joint.action_sequence(0x101a, resident, targets) is None
    for field in ('code', 'storage'):
        setattr(second, field, True)
        assert joint.action_sequence(0x1000, resident, targets) is None
        setattr(second, field, False)
    second.row['address'] += 4
    assert joint.action_sequence(0x1000, resident, targets) is None
    second.row['address'] -= 4
    targets['MAIN', 'second'] = bytes(24)
    assert joint.action_sequence(0x1000, resident, targets) is None


def test_cas_masks_require_exact_slots_and_live_set_clear_operations(tmp_path):
    table = unit('gActionInfo', 0x801097d4, False, D_80000002=0x80000002, D_8000000C=0x8000000c)
    table.row['size'] = 108 * 44
    table.path = tmp_path / 'actions.s'
    lines = ['\t.word\t0\n'] * 1188
    lines[1082] = '\t.word\tD_80000002\n'
    lines[1094] = '\t.word\tD_8000000C\n'
    table.path.write_text('gActionInfo:\n' + ''.join(lines))
    raw = bytearray(table.size)
    struct.pack_into('<7I', raw, 98 * 44, 6, 98, 0, 0, 0x80000002, 12, 0x80109624)
    struct.pack_into('<7I', raw, 99 * 44, 0x10020, 99, 0, 0, 2, 0x8000000c, 0x80109774)
    init, enter, player = bytearray(0x90), bytearray(0x1a8), bytearray(0x40)
    struct.pack_into('<6I', player, 0x28, 0x3c058011, 0x24a597d4, 0x3c068013, 0x24c69a90, 0x0c00a22f, 0x24070014)
    struct.pack_into('<13I', init, 0x58, 0x8ca30018, 0, 0x84620000, 0, 0x04400003, 0x24630018, 0x0800a246,
                     0x24840001, 0xa4a4002a, 0x24c60001, 0x28c2006c, 0x1440fff3, 0x24a5002c)
    struct.pack_into('<I', enter, 0x10, 0x00a09021)
    struct.pack_into('<13I', enter, 0x174, 0x8e040010, 0x8e430010, 0x8c820000, 0, 0x00431025, 0xac820000,
                     0x8e040010, 0x8e420014, 0x8c830000, 0x00021027, 0x00621824, 0xac830000, 0x8e470024)
    targets = {('MAIN', 'gActionInfo'): raw, ('MAIN', 'CASInit'): init,
               ('MAIN', 'sub_800284C8'): enter, ('MAIN', 'PlayerCASInit'): player}
    for buf, off in ((raw, 4328), (raw, 4376), (init, 0x80), (init, 0x88), (player, 0x2c),
                     (enter, 0x178), (enter, 0x184), (enter, 0x190), (enter, 0x198), (enter, 0x19c)):
        buf[off] ^= 4
        with pytest.raises(ValueError, match='storage witness'):
            joint.action_masks([table], targets)
        buf[off] ^= 4
    table.bindings['D_80000002'] += 4
    with pytest.raises(ValueError, match='mask declaration'):
        joint.action_masks([table], targets)
    table.bindings['D_80000002'] -= 4
    joint.action_masks([table], targets)
    assert table.numeric == {4328: 0x80000002, 4376: 0x8000000c}
    lines = table.path.read_text().splitlines()[1:]
    assert lines[1082].split() == ['.word', '0x80000002']
    assert lines[1094].split() == ['.word', '0x8000000c']


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_animation_lists_keep_each_compiler_word_and_provider_dependency(tmp_path):
    source = tmp_path / 'source.s'
    actions = unit('gActionInfo', 0x801097d4, False, filename=0x80010100)
    actions.row['size'] = 1507 * 4
    neighbor = unit('D_8010AF60', 0x8010af60, False)
    actions.path = neighbor.path = source
    words = ['0'] * 1188 + ['filename'] * 150 + ['0'] + ['filename'] * 168
    source.write_text('\t.globl\tgActionInfo\ngActionInfo:\n' +
                      ''.join(f'\t.word\t{word}\n' for word in words) +
                      '\t.globl\tD_8010AF60\nD_8010AF60:\n.word 0, 0\n')
    units = [actions, neighbor]
    raw = b''.join(struct.pack('<I', 0 if word == '0' else 0x80010100) for word in words)
    targets = {('MAIN', actions.name): raw}
    actions.bindings['filename'] += 4
    with pytest.raises(ValueError, match='filename reference'):
        joint.split_animation_lists(units, targets, tmp_path)
    actions.bindings['filename'] -= 4
    joint.split_animation_lists(units, targets, tmp_path)
    assert [(u.start, u.size) for u in units] == [
        (0x801097d4, 4752), (0x8010af60, 8), (0x8010aa64, 604), (0x8010acc0, 672)]
    assert b''.join(targets['MAIN', u.name] for u in (actions, *units[2:])) == raw
    joint.assemble_data(units, tmp_path)
    imports = {k: joint.inspect(u, tmp_path / f'check{k}.o') for k, u in enumerate(units)}
    assert imports[2] == imports[3] == {('filename', 2, 0)}
    assert joint.close(dict(enumerate(units)), imports)[0] == [0, 1]
    units.append(unit('filename', 0x80010100, False))
    imports[4] = set()
    assert joint.close(dict(enumerate(units)), imports)[0] == [0, 1, 2, 3, 4]


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_init_call_checks_whole_dispatcher_and_provider(tmp_path):
    entry = next(row for row in joint.INIT_CALLS if row[0] == 'GENObjDispatch')
    name, site, symbol, delay, target = entry
    caller = unit(name, 0x80021000, GENObjInit=0x8014f6d0)
    caller.row['size'] = site + 8
    callee = unit(target, 0x8014f6d0)
    callee.bank = 'INIT'
    code = struct.pack('<II', 0x03e00008, 0)
    native_sdk.assemble_text(tmp_path, 1, callee, code, [])
    native_sdk.assemble_text(tmp_path, 0, caller, bytes(site) + struct.pack('<II', 0x0c000000, delay),
                             [f'.reloc {name}+{site},R_MIPS_26,{symbol}'])
    imports = {0: joint.inspect(caller, caller.path), 1: set()}
    targets = {('MAIN', name): bytes(site) + struct.pack('<II', 0x0c053db4, delay), ('INIT', target): code}
    args = (tmp_path, [caller, callee], [1], imports, targets, '0x80115c68', [entry])
    assert joint.init_calls(*args)[0][0]['whole_caller']
    targets['MAIN', name] = b'x' + targets['MAIN', name][1:]
    with pytest.raises(ValueError, match='Joint retail mismatch'):
        joint.init_calls(*args)
    caller.bindings[symbol] += 4
    with pytest.raises(ValueError, match='call relocation'):
        joint.init_calls(*args)


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_streaming_proof_needs_actual_tcache_bank_and_checked_pointer_store(tmp_path):
    request = unit('InitStreamRequests', 0x80082358, SfOverlayLoadBase=0x8013d630, gTextureCache=0x80116aa4)
    request.row['size'] = 28
    entry = unit('InitStreaming', 0x80152d6c, sf_istream_InitStreamRequests=request.start)
    entry.bank = 'INIT'
    header = unit('tcacheOverlayId', 0x8013d630, False)
    header.bank = 'TCACHE'
    header.row['size'] = 4
    pointer = unit('gTextureCache', 0x80116aa4, False)
    pointer.row['size'] = 4
    units = [request, entry, header, pointer]
    for i, u in enumerate(units[2:], 2):
        u.path = tmp_path / f'{i}.s'
        u.path.write_text(f'.data\n.globl {u.name}\n{u.name}:\n.word {5 if i == 2 else 0}\n')
    joint.assemble_data(units, tmp_path)
    raw = bytes(12) + struct.pack('<4I', 0x3c020000, 0x24420000, 0x3c010000, 0xac220000)
    native_sdk.assemble_text(tmp_path, 0, request, raw, [
        '.reloc InitStreamRequests+12,R_MIPS_HI16,SfOverlayLoadBase',
        '.reloc InitStreamRequests+16,R_MIPS_LO16,SfOverlayLoadBase',
        '.reloc InitStreamRequests+20,R_MIPS_HI16,gTextureCache',
        '.reloc InitStreamRequests+24,R_MIPS_LO16,gTextureCache'])
    native_sdk.assemble_text(tmp_path, 1, entry, struct.pack('<II', 0x0c000000, 0),
                             ['.reloc InitStreaming,R_MIPS_26,sf_istream_InitStreamRequests'])
    imports = {i: joint.inspect(u, tmp_path / f'{i}.o') for i, u in enumerate(units)}
    targets = {('MAIN', request.name): bytes(12) + struct.pack('<4I', 0x3c028014, 0x2442d630, 0x3c018011, 0xac226aa4),
               ('INIT', entry.name): struct.pack('<II', 0x0c0208d6, 0),
               ('TCACHE', header.name): struct.pack('<I', 5), ('MAIN', pointer.name): bytes(4)}
    args = (tmp_path, units, [3], imports, targets, '0x80115c68', [2])
    assert joint.stream_calls(*args)['provider'] == '2.o'
    header.bank = 'MENU'
    with pytest.raises(ValueError):
        joint.stream_calls(*args)
    header.bank = 'TCACHE'
    targets['MAIN', request.name] = raw
    with pytest.raises(ValueError, match='storage witness'):
        joint.stream_calls(*args)
    imports[0].remove(('SfOverlayLoadBase', 6, 0))
    with pytest.raises(ValueError, match='cache provider'):
        joint.stream_calls(*args)


def test_init_streaming_needs_both_page_loops_and_complete_filename():
    code = bytearray(0x14c)
    struct.pack_into('<6I', code, 0x28, 0x0c0208d6, 0xafb00060, 0x3c1e8013, 0x27deff68, 0x0000b821, 0x0000a021)
    struct.pack_into('<19I', code, 0x60, 0x3c078015, 0x24e7c0a8, 0x3c028013, 0x84420c88, 0x3c038010, 0x24632d1c,
                     0x00021080, 0x12800003, 0x00431021, 0x3c078015, 0x24e7c470, 0x8c460000, 0x3c058015,
                     0x24a5c45c, 0x0c03b249, 0x03c02021, 0x27a40010, 0x0c037ad4, 0x03c02821)
    struct.pack_into('<28I', code, 0xdc, 0x00008821, 0x3c028011, 0x9442606a, 0x3c138013, 0x2673dbb8, 0x24420001,
                     0x3c018011, 0xa422606a, 0x0c03b6c9, 0x02e0a821, 0x24520001, 0x02402021,
                     0x02b38021, 0x26050004, 0x0c03b688, 0xae000000, 0x26730010, 0xa2110009,
                     0xa211000a, 0x26310001, 0x2a220021, 0x1440fff5, 0x26520010, 0x26f70210,
                     0x26940020, 0x2a820040, 0x1440ffc0, 0x26d60020)
    targets = {('INIT', 'InitStreaming'): code, ('MAIN', 'D_80102D1C'): bytes(80) + struct.pack('<I', 0x80010128),
               ('MAIN', 'D_80010128'): b'TRANSTUN\0', ('INIT', 'D_INIT_8014C470'): b'1\0',
               ('INIT', 'D_INIT_8014C45C'): b'\\%s\\VRAM%s.HOG;1\0'}
    assert [row[:2] for row in joint.streaming_storage(targets)] == [(0x8012dbb8, 1056), (0x8012ff68, 22)]
    for offset in (0x9c, 0x11c, 0x12c, 0x138, 0x140):
        code[offset] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.streaming_storage(targets))
        code[offset] ^= 1
    targets['INIT', 'D_INIT_8014C470'] = bytes(4)
    with pytest.raises(ValueError, match='streaming filename'):
        list(joint.streaming_storage(targets))


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
@pytest.mark.parametrize('definitions, numbers, image', [
    (joint.DISPATCH_CLASSES, [17, 25, 41, 54, 63, 78, 83, 117], 'INIT-call'),
    (joint.QUEUED_CLASSES, [16, 37, 39, 47, 48, 57, 90, 91], 'INIT-queue'),
    (joint.LEVEL_CLASSES['BASEEXT'], [22, 110], 'BASEEXT-dispatch'),
    (joint.LEVEL_CLASSES['WHOUSE'], [23], 'WHOUSE-dispatch'),
    (joint.LEVEL_CLASSES['MUSEUM'], [67], 'MUSEUM-dispatch'),
    (joint.LEVEL_CLASSES['MUSEUM2'], [114], 'MUSEUM2-dispatch'),
])
def test_dispatch_slots_need_complete_handlers_and_original_relocations(tmp_path, definitions, numbers, image):
    table = unit('D_801028A4', 0x801028a4, False)
    table.path = tmp_path / 'table.o'
    table.row['size'] = 128 * 4
    words = ['0'] * 128
    expected = bytearray(table.size)
    selected, imports, targets = {}, {}, {('MAIN', table.name): expected}
    bank = image.split('-')[0] if image.endswith('-dispatch') else 'MAIN'
    for k, (alias, name, classes) in enumerate(definitions):
        handler = unit(name, 0x80010000 + k * 8 if bank == 'MAIN' else int(alias[2:], 16))
        handler.bank = bank
        selected[k] = handler
        code = struct.pack('<II', 0x03e00008, 0)
        native_sdk.assemble_text(tmp_path, k, handler, code, [])
        imports[k] = set()
        targets[bank, name] = code
        table.bindings[alias] = handler.start
        for number in classes:
            words[number] = alias
            struct.pack_into('<I', expected, 4 * number, handler.start)

    def assemble():
        asm = '.data\n.globl D_801028A4\nD_801028A4:\n' + ''.join(f'.word {v}\n' for v in words)
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', table.path], input=asm.encode(), check=True)

    assemble()
    def inputs():
        return joint.dispatch_inputs(tmp_path, table, len(definitions), selected, imports, targets,
                                     classes=definitions, image=image + '.elf', bank=bank)

    slots = inputs()
    assert sorted(row['class_id'] for row in slots) == numbers
    assert all(row['image'] == image + '.elf' for row in slots)
    assert joint.link(tmp_path, image, selected, imports, targets, '0x80115c68')[1] == {}
    selected[0].bank = 'PARK'
    with pytest.raises(ValueError):
        inputs()
    selected[0].bank = bank
    words[definitions[-1][2][-1]] += '+4'
    assemble()
    with pytest.raises(ValueError, match='dispatch relocation'):
        inputs()
    table.bindings[definitions[0][0]] += 4
    with pytest.raises(ValueError, match='dispatch provider'):
        inputs()


def test_init_cas_clear_does_not_claim_unwritten_slot_fields():
    init = bytes(8) + struct.pack('<6I', 0x3c108013, 0x26109a90, 0x02002021, 0xafbf0014, 0x0c0543de, 0x2405009e)
    clear = bytes(4) + struct.pack('<13I', 0x18a0000c, 0x00001821, 0xa0800000, 0xac80000c, 0xac800010,
                                  0xac800004, 0xac800008, 0xac800018, 0xac80001c, 0x24630001, 0x0065102a,
                                  0x1440fff6, 0x24840020)
    targets = {('INIT', 'CASAnimInit'): bytearray(init), ('INIT', 'InitClearRecords'): bytearray(clear)}
    written = {p for addr, size, _ in joint.cas_slot_storage(targets) for p in range(addr, addr + size)}
    assert len(written) == 158 * 25
    assert {p - 0x80129a90 for p in written if p < 0x80129ab0} == {0, *range(4, 20), *range(24, 32)}
    for key, offset in [('CASAnimInit', 0x1c), ('InitClearRecords', 0x34)]:
        targets['INIT', key][offset] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.cas_slot_storage(targets))
        targets['INIT', key][offset] ^= 1


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_cas_lists_require_matching_entry_pairs_and_terminators(tmp_path):
    table = unit('D_80103F94', 0x80103f94, False, callback=0x80024c40)
    init = unit('CASAnimInit', 0x80150fbc)
    init.bank = 'INIT'
    table.path = tmp_path / 'callbacks.s'
    text, retail, relocs, raw = bytearray(), bytearray(), [], bytearray()
    lines = ['.globl D_80103F94', 'D_80103F94:']
    for count in [1, 1] + [2] * 28:
        addr = table.start + len(raw)
        name = f'sf_cas_cb_{addr:08X}'
        init.bindings[name] = addr
        relocs.extend([f'.reloc CASAnimInit+{len(text)},R_MIPS_HI16,{name}',
                       f'.reloc CASAnimInit+{len(text) + 4},R_MIPS_LO16,{name}'])
        text.extend(struct.pack('<II', 0x3c040000, 0x24840000))
        retail.extend(struct.pack('<II', 0x3c048010, 0x24840000 | (addr & 65535)))
        for frame in range(count):
            raw.extend(struct.pack('<II', frame, table.bindings['callback']))
            lines.extend([f'.word {frame}', '.word callback'])
        raw.extend(struct.pack('<iI', -1, 0))
        lines.extend(['.word -1', '.word 0'])
    table.row['size'] = len(raw)
    init.row['size'] = len(text)
    table.path.write_text('\n'.join(lines) + '\n')
    native_sdk.assemble_text(tmp_path, 0, init, text, relocs)
    units = [table, init]
    targets = {('MAIN', table.name): raw, ('INIT', init.name): retail}
    retail[4] ^= 1
    with pytest.raises(ValueError, match='callback relocation'):
        joint.split_callback_lists(units, targets, tmp_path)
    retail[4] ^= 1
    raw[8] ^= 1
    with pytest.raises(ValueError, match='callback boundary'):
        joint.split_callback_lists(units, targets, tmp_path)
    raw[8] ^= 1
    joint.split_callback_lists(units, targets, tmp_path)
    lists = [u for u in units if not u.code]
    assert len(lists) == 30
    assert b''.join(targets['MAIN', u.name] for u in lists) == raw
    joint.assemble_data(units, tmp_path)
    assert all(joint.inspect(u, tmp_path / 'checked.o') == {('callback', 2, 0)} for u in lists)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_terrain_comparison_needs_init_callback_and_conditional_skip(tmp_path):
    symbol = 'sf_stream_protected_callback'
    callback = unit('InitSetReadyFlag', 0x80152d58)
    callback.bank = 'INIT'
    call = unit('FlushStreamRequests', 0x80082ed4, sf_stream_protected_callback=callback.start)
    units = [callback, call, unit('DeactivateSector', 0x80014000), unit('FindBadCacheEntries', 0x80014100),
             unit('AllocateFromTerrainCache', 0x80014200)]
    target = bytearray(0x60) + struct.pack('<11I', 0x8c830010, 0x3c028015, 0x24422d58, 0x10620007, 0,
                                          0x3c028008, 0x24420750, 0xac820010, 0x2402ffff, 0xac82001c, 0xaf800434)
    code = target[:0x64] + struct.pack('<II', 0x3c020000, 0x24420000) + target[0x6c:]
    native_sdk.assemble_text(tmp_path, 1, call, code, [
        f'.reloc FlushStreamRequests+100,R_MIPS_HI16,{symbol}',
        f'.reloc FlushStreamRequests+104,R_MIPS_LO16,{symbol}'])
    imports = {k: set() for k in range(len(units))}
    imports[1] = {(symbol, 5, 0), (symbol, 6, 0)}
    args = (units, [0], imports, {('MAIN', call.name): target})
    assert joint.terrain_inputs(*args) == [1, 2, 3, 4]
    target[0x6c] ^= 1
    with pytest.raises(ValueError, match='storage witness'):
        joint.terrain_inputs(*args)
    target[0x6c] ^= 1
    call.bindings[symbol] += 4
    with pytest.raises(ValueError, match='terrain callback'):
        joint.terrain_inputs(*args)
    callback.bank = 'PARK'
    with pytest.raises(ValueError):
        joint.terrain_inputs(*args)


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_park_callback_tables_require_both_feet_and_actual_splash(tmp_path):
    splash = unit('ParkPlayerSplash', 0x80148804)
    splash.bank = 'PARK'
    foot = unit('PlayerFootCB', 0x800243fc, SfOvlEntry_80148804=splash.start, mFootFx=0x80116a00)
    foot.row['size'] = 0xe8
    left = unit('PlayerLeftFootCASAnimCB', 0x8002462c, PlayerFootCB=foot.start)
    right = unit('PlayerRightFootCASAnimCB', 0x80024604, PlayerFootCB=foot.start)
    units = [splash, foot, left, right, unit('mFootFx', 0x80116a00, False)]
    for addr in (0x80104104, 0x8010411c, 0x80104134):
        units.append(unit(f'sf_cas_cb_{addr:08X}', addr, False, left=left.start, right=right.start))
    targets = {}
    targets['PARK', splash.name] = struct.pack('<II', 0x03e00008, 0)
    native_sdk.assemble_text(tmp_path, 0, splash, targets['PARK', splash.name], [])
    raw = bytes(0xd0) + struct.pack('<6I', 0x8f830000, 0x24020001, 0x14620029, 0x24020002, 0x0c000000, 0x324400ff)
    native_sdk.assemble_text(tmp_path, 1, foot, raw, ['.reloc PlayerFootCB+208,R_MIPS_GPREL16,mFootFx',
                                                   '.reloc PlayerFootCB+224,R_MIPS_26,SfOvlEntry_80148804'])
    targets['MAIN', foot.name] = bytes(0xd0) + struct.pack('<6I', 0x8f830d98, 0x24020001, 0x14620029,
                                                         0x24020002, 0x0c052201, 0x324400ff)
    for i, u in enumerate((left, right), 2):
        native_sdk.assemble_text(tmp_path, i, u, struct.pack('<II', 0x0c000000, 0),
                                 [f'.reloc {u.name},R_MIPS_26,PlayerFootCB'])
        targets['MAIN', u.name] = struct.pack('<II', 0x0c0090ff, 0)
    for i, u in enumerate(units[4:], 4):
        u.path = tmp_path / f'{i}.s'
        words = '0, 0' if i == 4 else 'left, right'
        u.path.write_text(f'.data\n.globl {u.name}\n{u.name}:\n.word {words}\n')
        targets['MAIN', u.name] = bytes(8) if i == 4 else struct.pack('<II', left.start, right.start)
    joint.assemble_data(units, tmp_path)
    imports = {i: joint.inspect(u, tmp_path / f'{i}.o') for i, u in enumerate(units)}
    args = (tmp_path, units, [0, 4], imports, targets, '0x80115c68')
    assert joint.park_calls(*args)['provider'] == '0.o'
    foot.bindings['SfOvlEntry_80148804'] += 4
    with pytest.raises(ValueError, match='call relocation'):
        joint.park_calls(*args)
    splash.bank = 'PARK2'
    with pytest.raises(ValueError):
        joint.park_calls(*args)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_level_name_split_requires_both_indexed_bases_and_preserves_briefings(tmp_path):
    owner = unit('D_INIT_801545F4', 0x801545f4, False, D_INIT_8014C120=0x8014c120, D_801497D4=0x801497d4)
    owner.bank = 'INIT'
    owner.row['size'] = 168
    next_word = unit('D_INIT_8015469C', 0x8015469c, False)
    next_word.bank = 'INIT'
    owner.path = next_word.path = tmp_path / 'init.s'
    owner.path.write_text('\t.globl\tD_INIT_801545F4\nD_INIT_801545F4:\n' + '.word D_INIT_8014C120\n' * 21
                          + '.word D_801497D4\n' * 21 + '\t.globl\tD_INIT_8015469C\nD_INIT_8015469C:\n.word 0, 1\n')
    raw = struct.pack('<42I', *([0x8014c120] * 21 + [0x801497d4] * 21))
    enter = bytearray(0x1b0)
    struct.pack_into('<8I', enter, 0x54, 0x3c118013, 0x26310c88, 0x86220000, 0, 0x00021880,
                     0x3c018015, 0x00230821, 0x8c224648)
    struct.pack_into('<6I', enter, 0x198, 0x86220000, 0, 0x00021080, 0x3c018015, 0x00220821, 0x8c2645f4)
    units = [owner, next_word]
    targets = {('INIT', owner.name): raw, ('INIT', 'ENTEROverlay'): enter,
               ('INIT', 'LevelLoadData'): bytes(0x68) + enter[0x198:]}
    enter[0x70] ^= 1
    with pytest.raises(ValueError, match='storage witness'):
        joint.split_level_names(units, targets, tmp_path)
    enter[0x70] ^= 1
    joint.split_level_names(units, targets, tmp_path)
    assert [(u.start, u.size) for u in units] == [(0x801545f4, 84), (0x8015469c, 8), (0x80154648, 84)]
    assert targets['INIT', owner.name] + targets['INIT', units[2].name] == raw
    joint.assemble_data(units, tmp_path)
    assert joint.inspect(owner, tmp_path / 'checked.o') == {('D_INIT_8014C120', 2, 0)}
    assert joint.inspect(units[2], tmp_path / 'checked.o') == {('D_801497D4', 2, 0)}


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_briefings_use_the_named_bank_even_at_a_shared_address(tmp_path):
    table = unit('sf_enter_briefings_80154648', 0x80154648, False, D_801497D4=0x801497d4)
    table.bank = 'INIT'
    table.row['size'] = 84
    table.path = tmp_path / 'table.s'
    table.path.write_text(f'.globl {table.name}\n{table.name}:\n' + '.word D_801497D4\n' * 21)
    record = unit('D_SUBWAY_801497CC', 0x801497cc, False)
    record.bank = 'SUBWAY'
    record.row['size'] = 28
    record.path = tmp_path / 'subway.s'
    record.path.write_text(f'.globl {record.name}\n{record.name}:\n.word 0, 0, 1, 2, 3, 4, 5\n')
    units = [table, record]
    for u in units:
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', u.path.with_suffix('.o')],
                       input=b'.data\n' + u.path.read_bytes(), check=True)
    joint.assemble_data(units, tmp_path)
    imports = {i: joint.inspect(u, tmp_path / f'{i}.o') for i, u in enumerate(units)}
    targets = {('INIT', table.name): struct.pack('<I', 0x801497d4) * 21,
               ('INIT', 'D_INIT_801545F4'): struct.pack('<I', 0x8014c120) * 21,
               ('INIT', 'D_INIT_8014C120'): b'SUBWAY\0\0',
               ('SUBWAY', record.name): struct.pack('<7I', 0, 0, 1, 2, 3, 4, 5)}
    report = {'SUBWAY': {'providers': [dict(name=record.name, kind='data', object='1.o')]}}
    args = (tmp_path, units, imports, targets, '0x80115c68', report)
    proof = joint.briefing_links(*args)
    assert [v['level'] for v in proof] == list(range(21))
    assert {v['address'] for v in proof} == {'0x801497d4'}
    record.bank = 'SUBWAY2'
    with pytest.raises(ValueError, match='Wrong briefing provider'):
        joint.briefing_links(*args)
    record.bank = 'SUBWAY'
    targets['INIT', 'D_INIT_8014C120'] = b'PARK\0'
    with pytest.raises(ValueError, match='briefing reference'):
        joint.briefing_links(*args)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_hud_modes_split_only_after_seven_relocated_callbacks(tmp_path):
    path = tmp_path / 'radar.s'
    callbacks = {f'cb{i}': 0x80040000 + i * 8 for i in range(7)}
    owner = unit('D_80011B8C', 0x80011b8c, False)
    owner.row['size'] = 36
    next_block = unit('D_80011BB0', 0x80011bb0, False, **callbacks)
    next_block.row['size'] = 4
    owner.path = next_block.path = path
    units = [owner, next_block]
    words = ''.join(f'\t.word\t{name}\n' for name in callbacks)
    path.write_text('.data\n\t.globl\tD_80011B8C\nD_80011B8C:\n' + words +
                    '\t.word\t1\n\t.word\t16842753\n\t.globl\tD_80011BB0\nD_80011BB0:\n\t.word\t0\n')
    animate, meters = bytearray(0x68), bytearray(0x514)
    struct.pack_into('<3I', animate, 0x20, 0x24110001, 0x3c108001, 0x26101b8c)
    struct.pack_into('<8I', animate, 0x48, 0x8e020000, 0, 0x0040f809, 0x26100004,
                     0x02429025, 0x26310001, 0x2a220008, 0x1440fff1)
    for off in (8, 0x364, 0x508):
        struct.pack_into('<3I', meters, off, 0x3c018001, 0x00220821, 0x90221ba8)
    raw = struct.pack('<9I', *callbacks.values(), 1, 16842753)
    targets = {('MAIN', owner.name): raw, ('MAIN', 'InterfaceAnimate'): animate,
               ('MAIN', 'InterfaceMetersUpdate'): meters}
    meters[0x510] ^= 4
    with pytest.raises(ValueError, match='storage witness'):
        joint.split_mode_flags(units, targets, tmp_path)
    meters[0x510] ^= 4
    targets['MAIN', owner.name] = raw[:27] + bytes(1) + raw[28:]
    with pytest.raises(ValueError, match='callback or mode flags'):
        joint.split_mode_flags(units, targets, tmp_path)
    targets['MAIN', owner.name] = raw
    joint.split_mode_flags(units, targets, tmp_path)
    flags = units[-1]
    assert (owner.size, flags.start, flags.size) == (28, 0x80011ba8, 8)
    assert targets['MAIN', flags.name] == raw[28:]
    joint.assemble_data(units, tmp_path)
    refs = {k: joint.inspect(u, tmp_path / f'{k}.o') for k, u in enumerate(units)}
    assert refs[0] == {(name, 2, 0) for name in callbacks}
    assert refs[2] == set()
    assert joint.close(dict(enumerate(units)), refs)[0] == [1, 2]


def test_interface_table_requires_seven_ordered_resident_code_relocations(monkeypatch):
    addresses = (0x800410d0, 0x80041830, 0x800426a0, 0x8004308c, 0x80044008, 0x80044780, 0x800447e4)
    table = unit('D_80011B8C', 0x80011b8c, False, **dict(zip(joint.INTERFACE_MODES, addresses)))
    table.row['size'] = 28
    handlers = {name: unit(name, addr) for name, addr in table.bindings.items()}
    raw = bytearray(28)
    refs = {4 * i: [(name, 2, 0, 0)] for i, name in enumerate(joint.INTERFACE_MODES)}
    monkeypatch.setattr(joint, 'word_relocations', lambda _: (raw, refs))
    joint.check_interface_modes(table, handlers)
    refs[20], refs[24] = refs[24], refs[20]
    with pytest.raises(ValueError, match='interface mode table'):
        joint.check_interface_modes(table, handlers)
    refs[20], refs[24] = refs[24], refs[20]
    raw[24] = 4
    with pytest.raises(ValueError, match='interface mode table'):
        joint.check_interface_modes(table, handlers)
    raw[24] = 0
    handlers['sub_800447E4'].bank = 'TITLE'
    with pytest.raises(ValueError, match='interface mode table'):
        joint.check_interface_modes(table, handlers)
    handlers['sub_800447E4'].bank = 'MAIN'
    handlers['InterfaceModeScopeAnimate'].code = False
    with pytest.raises(ValueError, match='interface mode table'):
        joint.check_interface_modes(table, handlers)


def test_movie_request_uses_only_the_literal_prefix_and_checks_the_resume_callback():
    fmt = bytearray(b'\0' * 4 + b'\\CUT\\%s\0MOVIE\0')
    write, request, resume = bytearray(0x84c), bytearray(0x138), bytearray(0x30)
    struct.pack_into('<I', write, 0x14, 0x0080a021)
    struct.pack_into('<I', write, 0x3c, 0xafa50254)
    struct.pack_into('<11I', write, 0x44, 0x80a50000, 0, 0x10a001ff, 0x00009021,
                     0x2417002d, 0x2416002b, 0x24150020, 0x24130030, 0x24020025, 0x14a201ca, 0x02921021)
    struct.pack_into('<3I', write, 0x794, 0xa0450000, 0x0803b454, 0x26520001)
    struct.pack_into('<8I', write, 0x82c, 0x8fa30254, 0, 0x24620001, 0xafa20254, 0x80650001, 0, 0x14a0fe08, 0x24020025)
    struct.pack_into('<7I', request, 0x20, 0x3c048012, 0x248494b0, 0x3c058011, 0x24a55e6c,
                     0xafbf001c, 0x0c03b249, 0x00403021)
    struct.pack_into('<6I', request, 0x120, 0x3c048011, 0x24845e74, 0x3c068003, 0x24c6a254, 0x0c00573c, 0x2405000e)
    struct.pack_into('<6I', resume, 0x18, 0x0c005825, 0, 0x3c048012, 0x248494b0, 0x0c00595a, 0)
    targets = {('MAIN', 'ObjectDoMovieEx'): request, ('MAIN', 'iObjectDoMovieEx'): resume,
               ('MAIN', 'sprintf'): write, ('MAIN', 'gNotKilledByFallingObject'): fmt}
    assert list(joint.movie_request_storage(targets)) == [
        (0x801194b0, 5, ('MAIN', 'ObjectDoMovieEx', 0x34, 'gObjectMovieInfo'))]
    for data, off in ((fmt, 8), (fmt, 9), (fmt, 12), (write, 0x3c), (write, 0x79c), (write, 0x844),
                      (request, 0x24), (request, 0x2c), (request, 0x12c), (resume, 0x24), (resume, 0x28)):
        data[off] ^= 1
        with pytest.raises(ValueError):
            list(joint.movie_request_storage(targets))
        data[off] ^= 1


def test_display_fog_only_needs_the_fields_read_by_gs():
    sort, gs = bytearray(0x8c4), bytearray(60)
    struct.pack_into('<4I', sort, 0x8b4, 0x3c048013, 0x2484d77c, 0x0c03a6f1, 0)
    struct.pack_into('<15I', gs, 0, 0x27bdffe8, 0xafb00010, 0x00808021, 0xafbf0014,
                     0x86040000, 0x0c03ae2f, 0, 0x8e040004, 0x0c03ae32, 0,
                     0x92040008, 0x92050009, 0x9206000a, 0x0c03ae39, 0)
    targets = {('MAIN', 'EGSDisplaySort'): sort, ('MAIN', 'GsSetFogParam'): gs}
    assert [r[:2] for r in joint.camera_fog_storage(targets)] == [
        (0x8012d77c, 2), (0x8012d780, 4), (0x8012d784, 3)]
    for code, off in ((sort, 0x8b8), (sort, 0x8bc), (gs, 8), (gs, 0x10), (gs, 0x1c), (gs, 0x30)):
        code[off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.camera_fog_storage(targets))
        code[off] ^= 1


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_display_packet_pointers_require_both_halves_and_restore(tmp_path):
    start = unit('movieOverlayId', 0x8013d630, False)
    end = unit('titleOverlayId', 0x80146630, False)
    start.bank, end.bank = 'MOVIE', 'TITLE'
    first, second = 'SfOverlayLoadBase', 'SfSubdividePacketsB'
    f = unit('EGSDisplaySubdividePolys', 0x800c964c, SfOverlayLoadBase=start.start, SfSubdividePacketsB=0x80141e30)
    code = bytearray(0xc8)
    struct.pack_into('<7I', code, 0x34, 0x3c030000, 0x24630000, 0x14400004, 0x24624730,
                     0x3c030000, 0x24630000, 0x24624730)
    target = bytearray(len(code))
    struct.pack_into('<26I', target, 0x20, 0x30500001, 0x320200ff, 0x1040000c, 0, 0x878207f6,
                     0x3c038014, 0x2463d630, 0x14400004, 0x24624730, 0x3c038014, 0x24631e30, 0x24624730,
                     0x3c018013, 0xac23c8a0, 0xaf820838, 0x0c03255b, 0x24040001, 0x320200ff, 0x14400005, 0,
                     0x0c03255b, 0x00002021, 0x080325b5, 0, 0x3c018013, 0xac31c8a0)
    refs = {(s, kind, 0) for s in (first, second) for kind in (5, 6)}
    rel = [f'.reloc {f.name}+{site + delta},R_MIPS_{kind},{symbol}'
           for site, symbol in ((0x34, first), (0x44, second)) for delta, kind in ((0, 'HI16'), (4, 'LO16'))]

    def check(records):
        native_sdk.assemble_text(tmp_path, 0, f, code, records)
        return joint.split_packet_refs(f, refs, start, end, {('MAIN', f.name): target})

    assert check(rel) == {(first, 5, 0), (first, 6, 0)}
    for records in (rel[:2], rel[2:]):
        with pytest.raises(ValueError):
            check(records)
    for data, off in ((code, 0x40), (code, 0x4c), (target, 0x48), (target, 0x84)):
        data[off] ^= 1
        with pytest.raises(ValueError):
            check(rel)
        data[off] ^= 1
    f.bindings[second] += 4
    with pytest.raises(ValueError):
        check(rel)


def test_stall_name_requires_copy_destination_bios_stub_and_later_use():
    stall, copy, tick = bytearray(0x9c), bytearray(16), bytearray(0x70)
    struct.pack_into('<10I', stall, 0x74, 0x1240000f, 0x27a40010, 0x3c058011, 0x24a55ca0,
                     0x0c03b249, 0x02403021, 0x3c048014, 0x2484c720, 0x0c03b225, 0x27a50010)
    struct.pack_into('<4I', copy, 0, 0x240a00a0, 0x01400008, 0x24090019, 0)
    struct.pack_into('<6I', tick, 0x58, 0x3c048014, 0x2484c720, 0x3c058014, 0x24a5d630,
                     0x0c005680, 0x00003021)
    targets = {('MAIN', 'SysStall'): stall, ('MAIN', 'strcpy'): copy, ('MAIN', 'SysMovieTransitionTick'): tick}
    assert [r[:2] for r in joint.stall_name_storage(targets)] == [(0x8013c720, 1)]
    for code, off in ((stall, 0x90), (stall, 0x94), (copy, 8), (tick, 0x5c), (tick, 0x68)):
        code[off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.stall_name_storage(targets))
        code[off] ^= 1


def test_scope_uses_distinct_quad_triangle_and_sprite_layouts():
    targets = {}

    def emit(name, off, *words):
        code = targets.setdefault(('MAIN', name), bytearray(0x940))
        struct.pack_into(f'<{len(words)}I', code, off, *words)

    setup = 'InterfaceSetup'
    emit(setup, 0x89c, 0x00009821, 0x3c118012, 0x2631c498, 0x00008021, 0x02202021,
         0x3c050040, 0x34a5ff40, 0x00003021, 0x00003821, 0xafa00010, 0x0c031f3b, 0xafa00014,
         0x26310024, 0x3c018012, 0x00300821, 0xac20c498, 0x26730001, 0x2a62001a, 0x1440fff1, 0x26100024)
    emit(setup, 0x8ec, 0x00009821, 0x3c118012, 0x2631c840, 0x00008021, 0x02202021,
         0x3c050010, 0x34a56010, 0x00003021, 0x00003821, 0x0c031f10, 0xafa00010, 0x2631001c,
         0x3c018012, 0x00300821, 0xac20c840, 0x26730001, 0x2a620002, 0x1440fff2, 0x2610001c)
    emit('EGSDisplayBuildPoly4F', 0, 0x3c020500, 0xac820008, 0x3c022800, 0x00a22825,
         0xac800004, 0xac85000c, 0xac860010, 0xac870014, 0x8fa30010, 0x8fa50014, 0x24020004,
         0xac820020, 0xac830018, 0x03e00008, 0xac85001c)
    emit('EGSDisplayBuildPoly3F', 0, 0x3c020400, 0xac820008, 0x3c022000, 0xac800004,
         0x8fa30010, 0x00a22825, 0xac85000c, 0xac860010, 0xac870014, 0x03e00008, 0xac830018)
    zoom = 'InterfaceSetSniperDoodads'
    emit(zoom, 0x1e8, 0x3c048012, 0x2484c5b8)
    emit(zoom, 0x218, 0x080112e3, 0xac88000c, 0xac85000c, 0x24e70001, 0x28e20008, 0x1440fff7, 0x24840024)
    emit('iSysDisplayWindows', 0x48, 0x3c108012, 0x26108250, 0x02002021, 0xa3820021,
         0x0c021235, 0x24050005, 0x02202821, 0x2406ffff, 0x93840021, 0x0c02160b, 0x02003821)
    init = 'TextSpriteInitialize'
    emit(init, 8, 0x00809021, 0xafb1001c, 0x24b1ffff)
    emit(init, 0x30, 0x24900028, 0x24020008, 0xae540000)
    emit(init, 0x84, 0x0c0378c7, 0xae000000, 0x2610002c, 0x2631ffff, 0x2402ffff, 0x1622ffe6, 0x2652002c)
    assert [r[:2] for r in joint.scope_storage(targets)] == [
        (0x8011c498, 936), (0x8011c840, 56), (0x80118250, 220)]
    for name, off in ((setup, 0x8e0), (setup, 0x8e8), (setup, 0x910), (setup, 0x934),
                      (zoom, 0x1ec), (zoom, 0x230), ('EGSDisplayBuildPoly3F', 0x28),
                      ('EGSDisplayBuildPoly4F', 0x2c), ('iSysDisplayWindows', 0x5c), (init, 0x9c)):
        targets['MAIN', name][off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.scope_storage(targets))
        targets['MAIN', name][off] ^= 1


def test_hud_storage_uses_builder_calls_strides_and_outer_counts():
    targets = {('MAIN', 'InterfaceSetup'): bytearray(0x840),
               ('MAIN', 'TextSpriteInitialize'): bytearray(0xa0),
               ('MAIN', 'EGSDisplayBuildLineF'): bytearray(0x24),
               ('MAIN', 'EGSDisplayBuildPoly4F'): bytearray(0x30)}

    def emit(off, *words, name='InterfaceSetup'):
        struct.pack_into(f'<{len(words)}I', targets['MAIN', name], off, *words)

    emit(0x17c, 0x3c158012, 0x26b5b360, 0x02a03821, 0x00403021, 0x24c80020,
         0x8cc20000, 0x8cc30004, 0x8cc40008, 0x8cc5000c, 0xace20000, 0xace30004, 0xace40008,
         0xace5000c, 0x24c60010, 0x14c8fff6, 0x24e70010, 0x8cc20000, 0x8cc30004, 0x8cc40008,
         0xace20000, 0xace30004, 0xace40008)
    emit(0x1ec, 0x00009821)
    emit(0x200, 0x00009021, 0x3c028012, 0x2442bb44, 0x24510008, 0x00408021)
    emit(0x220, 0x02002021)
    emit(0x240, 0x0c031f3b, 0xafb40014, 0x24020003, 0xae020004, 0x26100024, 0x92220007,
         0x26730001, 0x34420002, 0xa2220007, 0x26310024, 0x3c018012, 0x00320821, 0xac20bb44,
         0x2a620002, 0x1440ffe9, 0x26520024)
    emit(0x354, 0x00009821)
    emit(0x360, 0x3c028012, 0x2442bb8c, 0x24500008, 0x00409021, 0x00008821, 0x02402021)
    emit(0x394, 0x0c031f3b, 0xafb40014, 0x26520024, 0x3c018012, 0x00310821, 0xac20bb8c,
         0x26310024, 0x92020007, 0x26730001, 0x34420002, 0xa2020007, 0x2a620002, 0x1440ffeb, 0x26100024)
    emit(0x3dc, 0x00009821, 0x24140002, 0x3c028012, 0x2442bc70, 0x24510008, 0x00408021, 0x00009021)
    emit(0x400, 0x02002021)
    emit(0x418, 0x0c032052, 0x34e70400, 0xae140004, 0x26100018, 0x92220007, 0x26730001,
         0x34420002, 0xa2220007, 0x26310018, 0x3c018012, 0x00320821, 0xac20bc70,
         0x2a620004, 0x1440ffec, 0x26520018)
    emit(0x18, 0xac860010, 0x03e00008, 0xac870014, name='EGSDisplayBuildLineF')
    emit(0x5a0, 0x00009821)
    emit(0x6dc, 0x3c028012, 0x2442b4a0, 0x24550008, 0x0040a021, 0xa79002a8, 0xa79002aa, 0xa79002ac, 0x02802021)
    emit(0x73c, 0x0c031f3b, 0xafa30014)
    emit(0x75c, 0xae820004, 0x3c018012, 0x003e0821, 0xac20b4a0)
    emit(0x804, 0x26b50024, 0x26940024, 0x27de0024, 0x8fa90058, 0x26730001,
         0x25290018, 0xafa90058, 0x8fa90060, 0x2a620004, 0x25290002, 0x1440ffb2, 0xafa90060)
    emit(0x28, 0x24020004, 0xac820020, name='EGSDisplayBuildPoly4F')
    emit(0x650, 0x3c108012, 0x2610bed0, 0x02002021, 0xaf820a28, 0xaf820a2c, 0xaf800a20, 0x0c021235, 0x24050006)
    emit(0x6b4, 0x3c048012, 0x2484bfd8, 0x3410ffff, 0xa79002ba, 0x0c021235, 0x24050008,
         0x3c048012, 0x2484b530, 0x0c021235, 0x24050013)
    init = 'TextSpriteInitialize'
    emit(8, 0x00809021, 0xafb1001c, 0x24b1ffff, name=init)
    emit(0x30, 0x24900028, 0x24020008, 0xae540000, name=init)
    emit(0x84, 0x0c0378c7, 0xae000000, 0x2610002c, 0x2631ffff, 0x2402ffff, 0x1622ffe6, 0x2652002c, name=init)
    assert [(a, n) for a, n, _ in joint.hud_storage(targets)] == [
        (0x8011b360, 44), (0x8011bc70, 96), (0x8011b4a0, 144), (0x8011bb44, 72), (0x8011bb8c, 72),
        (0x8011bed0, 264), (0x8011bfd8, 352), (0x8011b530, 836)]
    for name, off in [('InterfaceSetup', n) for n in (0x1b4, 0x250, 0x3c0, 0x424, 0x44c, 0x668, 0x6c8, 0x6d8, 0x824)] + [
            (init, 0x88), (init, 0x8c), ('EGSDisplayBuildLineF', 0x20), ('EGSDisplayBuildPoly4F', 0x2c)]:
        targets['MAIN', name][off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.hud_storage(targets))
        targets['MAIN', name][off] ^= 1


def test_reverse_collision_matrix_needs_both_calls_and_all_eight_stores():
    caller, callee = bytearray(0x800), bytearray(0x190)
    for off in (0x690, 0x7e0):
        struct.pack_into('<5I', caller, off, 0x8e64000c, 0x3c058013, 0x24a5fce0, 0x0c01df6c, 0)
    struct.pack_into('<I', callee, 0x28, 0x0000c821)
    struct.pack_into('<10I', callee, 0x168, 0x1720000d, 0, *(0xacb00000 + i * 0x10004 for i in range(8)))
    targets = {('MAIN', 'GobjCollideLoop'): caller, ('MAIN', 'LOSSetupGTEBoth'): callee}
    assert list(joint.reverse_matrix_storage(targets)) == [
        (0x8012fce0, 32, ('MAIN', 'GobjCollideLoop', 0x69c, 'SfLosReverseMatrix'))]
    for code, off in ((caller, 0x698), (caller, 0x7ec), (callee, 0x28), (callee, 0x18c)):
        code[off] ^= 4
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.reverse_matrix_storage(targets))
        code[off] ^= 4


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_use_object_requires_priority_three_on_both_arms(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('UseObject', 0x8008ca44, SysPostMessage=post.start)
    client.row['size'] = 0xf0
    code = bytearray(client.size)
    struct.pack_into('<II', code, 0xb8, 0x08000037, 0x24050003)
    struct.pack_into('<9I', code, 0xcc, 0x24050003, 0x3c070000, 0x8ce70000, 0x02403021,
                     0xafa00010, 0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            '.reloc UseObject+184,R_MIPS_26,UseObject', '.reloc UseObject+232,R_MIPS_26,SysPostMessage'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check() == ('SysPostMessage', 3)
    for off in (0xbc, 0xcc):
        code[off] = 5
        with pytest.raises(ValueError):
            check()
        code[off] = 3
    struct.pack_into('<I', code, 0xb8, 0x08000038)
    with pytest.raises(ValueError, match='bypasses message priority'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
@pytest.mark.parametrize('name,start,size', [('SysExecute', 0x8001509c, 56), ('InterfaceUpdate', 0x8003fb30, 108)])
def test_frame_ranges_require_every_call_branch_and_original_relocation(tmp_path, name, start, size):
    base, off, label, words, refs = joint.FRAME_STEPS[name]
    caller = unit(name, base, **{sym: 0x80020000 for kind, sym in refs.values()})
    caller.row['size'] = off + size + 4
    code = bytearray(off) + bytearray(struct.pack(f'<{len(words)}I', *words)) + bytearray(4)
    kinds = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}
    relocs = [f'.reloc {name}+{pos},{kinds[kind]},{sym}' for pos, (kind, sym) in refs.items()]
    targets, imports = {('MAIN', name): bytes(code)}, {}

    def check(rows):
        native_sdk.assemble_text(tmp_path, 0, caller, code, rows)
        return joint.frame_step(tmp_path, 1, caller, imports, targets)

    part = check(relocs)
    assert (part.start, part.size) == (start, size)
    assert targets['MAIN', label] == code[off:off + size]
    assert len(imports[1]) == (4 if name == 'SysExecute' else 8)
    with pytest.raises(ValueError, match='Incomplete frame relocations'):
        check(relocs[:-1])
    with pytest.raises(ValueError, match='Unexpected frame relocation'):
        check([*relocs[:-1], relocs[-1].replace('R_MIPS_26', 'R_MIPS_32')])
    code[0x64 if name == 'InterfaceUpdate' else 0xd8] ^= 4
    with pytest.raises(ValueError, match='Unexpected frame instructions'):
        check(relocs)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_cas_posts_need_the_full_object_dispatcher_and_preserve_both_priorities(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    for name, expected in (('SfCASApply_800297A8', 5), ('SfCASNotify_80029924', [2, 5])):
        caller = unit(name, 0x80020000, SysPostMessage=post.start)
        caller.row['size'] = 0x3a0
        code = bytearray(caller.size)
        relocs = []
        sites = joint.OBJECT_SITES['MAIN', name]
        for site, pattern in sites:
            struct.pack_into(f'<{len(pattern)}I', code, site + 8 - 4 * len(pattern), *pattern)
            relocs.append(f'.reloc {name}+{site},R_MIPS_26,SysPostMessage')

        def check():
            native_sdk.assemble_text(tmp_path, 0, caller, code, relocs)
            return joint.queue_site(caller, post, {('SysPostMessage', 4, 0)}, object_calls=True)

        assert check() == ('SysPostMessage', expected)
        for site, pattern in sites:
            code[site + 4] ^= 4
            with pytest.raises(ValueError, match='Unexpected queued post'):
                check()
            code[site + 4] ^= 4
            pos = site + 8 - 4 * len(pattern)
            struct.pack_into('<I', code, 0, 0x10000000 | (pos // 4))
            with pytest.raises(ValueError, match='bypasses message priority'):
                check()
            struct.pack_into('<I', code, 0, 0)


def test_level_objectives_require_the_checkpoint_chain_and_no_unreviewed_posts(tmp_path, monkeypatch):
    units = [unit('post', 0x80015364), unit('complete', 0x80021000), unit('create', 0x80022000),
             unit('script', 0x80146900)]
    units[3].bank = 'SUBWAY'
    edges = {0: set(), 1: {2}, 2: {0}, 3: {1}}

    def select(pool, imports, trace):
        trace['edges'] = edges
        return set(pool), {}, {}

    def link(folder, image, pool, imports, targets, gp, trace):
        trace['edges'] = edges
        return set(pool), {}

    monkeypatch.setattr(joint, 'OBJECTIVE_SCRIPTS', {'SUBWAY': ('script',)})
    monkeypatch.setattr(joint, 'select_providers', select)
    monkeypatch.setattr(joint, 'link', link)
    report = {'SUBWAY': {}}

    def check():
        joint.objective_links(tmp_path, units, {3: set()}, {}, 0, report, dict(enumerate(units[:3])),
                              0, 1, 2, {2})

    check()
    assert report['SUBWAY']['uncredited_objectives']['image'] == 'SUBWAY-objectives.elf'
    edges[3].add(0)
    with pytest.raises(ValueError, match='Unexpected objective dependencies'):
        check()
    edges[3] = {2}
    with pytest.raises(ValueError, match='Incomplete objective providers'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_special_dispatch_requires_44_cases_and_priority_three(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    name = 'SPECIALObjDispatch'
    client = unit(name, 0x8002d58c, SysPostMessage=post.start)
    client.row['size'], client.table = 2060, dict(size=176)
    code = bytearray(2060)
    struct.pack_into('<10I', code, 0x90, 0x2443fffe, 0x2c62002c, 0x104001d6, 0x00031080,
                     0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
    struct.pack_into('<8I', code, 0x7d4, *joint.queued_post(3, 0x02003021, 0x00c03821))
    cases = {0: 0x7b8, 16: 0xb8, 17: 0x5b4, 39: 0x714, 40: 0x724, 43: 0x688}
    slots = [f'.word .text+{cases.get(i, 0x7f4)}' for i in range(44)]

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            f'.reloc {name}+0xa0,R_MIPS_HI16,.rodata', f'.reloc {name}+0xa8,R_MIPS_LO16,.rodata',
            f'.reloc {name}+0x7ec,R_MIPS_26,SysPostMessage', '.section .rodata', *slots, '.text'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)}, object_calls=True)

    assert check() == ('SysPostMessage', 3)
    for off in (0x94, 0x98, 0x7d4):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    slots[43] = '.word .text+0x7ec'
    with pytest.raises(ValueError, match='message caller switch'):
        check()


def test_cas_done_bit_needs_every_event_field_and_both_array_relocations():
    caller = unit('CASAnimInit', 0x80150fbc, gCASAnimInfo=0x80129a90)
    caller.bank, caller.row['size'] = 'INIT', 7580
    code = bytearray(caller.size)
    struct.pack_into('<I', code, 0x834, 0x3c078000)
    refs = bytearray()
    assert len(joint.CAS_DONE_STORES) == 13
    for site, slot in joint.CAS_DONE_STORES:
        struct.pack_into('<II', code, site - 4, 0x3c010000, 0xac270018 + 32 * slot)
        refs.extend(struct.pack('<4I', site - 4, 5, site, 6))
    elf = dict(symbols=[dict(name='gCASAnimInfo')], sections=[dict(name='.rel.text', data=refs)])

    def check():
        return joint.cas_done_event(caller, 0x834, code, elf)

    assert check()
    for pos in (0x834, 0x850, 0x854, 0x8dc, 0x1cc8):
        code[pos] ^= 4
        assert not check()
        code[pos] ^= 4
    struct.pack_into('<I', code, 0x838, 0x8ce20000)
    assert not check()
    struct.pack_into('<I', code, 0x838, 0)
    refs[-4] ^= 1
    assert not check()


def test_all_level_messages_check_initializer_and_both_gameplay_handlers(monkeypatch):
    handlers = {**joint.MESSAGE_HANDLERS, 1: ('D_801537AC', 'InitLevelPlayerSetup'),
                4: ('D_80034C28', 'GameSysJoystick'), 14: ('sub_8003FB0C', 'InterfaceUpdate'),
                16: ('sub_80055F5C', 'ParticleUpdate')}
    table = unit('D_80102AF4', 0x80102af4)
    table.row['size'] = 552
    owners, refs, data = {}, {}, bytearray(552)
    for n in range(46):
        struct.pack_into('<I', data, 12 * n, n)
    target = data.copy()
    for n, (alias, name) in handlers.items():
        bank = 'INIT' if n == 1 else 'MAIN'
        owner = unit(name, 0x801537ac if n == 1 else 0x80010000 + n * 64)
        owner.bank, owner.code = bank, True
        owners[bank, name] = owner
        table.bindings[alias] = owner.start
        struct.pack_into('<I', target, n * 12 + 4, owner.start)
        refs[n * 12 + 4] = [(alias, 2, 0, 0)]
    monkeypatch.setattr(joint, 'word_relocations', lambda u: (data, refs))

    def check():
        return joint.complete_level_messages(table, owners, {('MAIN', table.name): target})

    assert check() == {n: name for n, (_, name) in handlers.items()}
    for n in (1, 4, 14, 16):
        address = 12 * n + 4
        saved = refs.pop(address)
        with pytest.raises(ValueError, match='complete message relocations'):
            check()
        refs[address] = saved
    data[45 * 12 + 8] = 1
    with pytest.raises(ValueError, match='complete message row'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_player_setup_post_requires_level_switch_and_both_delay_slots(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    name, alias, level = 'InitLevelPlayerSetup', 'sf_iplay_SysPostMessage', 'sf_iplay_level_80130C88'
    client = unit(name, 0x801537ac, **{alias: post.start, level: 0x80130c88})
    client.bank, client.table, client.row['size'] = 'INIT', dict(size=60), 240
    code = bytearray(240)
    for off in (0x50, 0x74):
        struct.pack_into('<II', code, off, 0x08000030, 0x24040011)
    struct.pack_into('<12I', code, 0x84, 0x3c030000, 0x84630000, 0, 0x2c62000f, 0x10400007, 0x00031080,
                     0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
    struct.pack_into('<9I', code, 0xbc, *joint.TERRAIN_POST)
    slots = [f'.word .text+{72 if n in (0, 5, 7, 11, 14) else 180}' for n in range(15)]

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            f'.reloc {name}+0x50,R_MIPS_26,.text', f'.reloc {name}+0x74,R_MIPS_26,.text',
            f'.reloc {name}+0x84,R_MIPS_HI16,{level}', f'.reloc {name}+0x88,R_MIPS_LO16,{level}',
            f'.reloc {name}+0x9c,R_MIPS_HI16,.rodata', f'.reloc {name}+0xa4,R_MIPS_LO16,.rodata',
            f'.reloc {name}+0xd8,R_MIPS_26,{alias}', '.section .rodata', *slots, '.word 0', '.text'])
        return joint.queue_site(client, post, {(alias, 4, 0)}, object_calls=True)

    assert check() == (alias, 0)
    for off in (0x50, 0x54, 0x74, 0x78, 0x88, 0x90, 0x94, 0xbc, 0xc0):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    slots[7] = '.word .text+0xc0'
    with pytest.raises(ValueError, match='message caller switch'):
        check()


def test_npc_screen_position_requires_both_outputs_and_the_original_parameter():
    caller, project = 'NPCGenerate', 'EGSDisplayTransformWorldPointToScreen'
    targets = {('MAIN', caller): bytearray(0x18c), ('MAIN', project): bytearray(0x100)}
    words = ((caller, 0x144, 0x3c108012, 0x2610cf18, 0x8c450000, 0x0c032d09, 0x02003021),
             (project, 0x18, 0x00c08821),
             (project, 0x90, 0x8e240004, 0x8e250008, 0x0c031b64, 0xae220000),
             (project, 0xf4, 0x0c031b53, 0xafa40034, 0xae220004),
             (caller, 0x178, 0x8c42cf20), (caller, 0x188, 0x8e020000))
    for name, off, *values in words:
        struct.pack_into(f'<{len(values)}I', targets['MAIN', name], off, *values)
    assert list(joint.npc_screen_storage(targets)) == [(0x8011cf18, 8, ('MAIN', caller, 0x150, 'SfData_8011CF18'))]
    for name, off in ((caller, 0x148), (caller, 0x154), (project, 0x18), (project, 0x9c), (project, 0xfc)):
        targets['MAIN', name][off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.npc_screen_storage(targets))
        targets['MAIN', name][off] ^= 1


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_interface_mode_switch_and_both_post_paths(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    name = 'InterfaceUpdate'
    client = unit(name, 0x8003fb0c, SysPostMessage=post.start, SfInterfaceMode=0x80115f3c)
    client.row['size'] = 0x138
    client.table = dict(size=40)
    code = bytearray(0x138)
    struct.pack_into('<13I', code, 0xa8, 0x08000042, 0x2404000e, 0x8f830000, 0, 0x2c62000a, 0x1040000f,
                     0x00031080, 0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
    struct.pack_into('<9I', code, 0x104, 0x2404000e, *joint.queued_post(4, 0x3406fffe, 0x3407fffe))
    slots = [f'.word .text+{v}' for v in (252, 252, 220, 220, 252, 236, 252, 252, 252, 252)]

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            f'.reloc {name}+0xa8,R_MIPS_26,.text', f'.reloc {name}+0xb0,R_MIPS_GPREL16,SfInterfaceMode',
            f'.reloc {name}+0xc4,R_MIPS_HI16,.rodata', f'.reloc {name}+0xcc,R_MIPS_LO16,.rodata',
            f'.reloc {name}+0x120,R_MIPS_26,SysPostMessage', '.section .rodata', *slots, '.text'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)}, object_calls=True)

    assert check() == ('SysPostMessage', 4)
    for off in (0xa8, 0xb0, 0xb8, 0xbc, 0xd4, 0x108):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    slots[5] = '.word .text+0x10c'
    with pytest.raises(ValueError, match='message caller switch'):
        check()


def test_second_sorted_los_slot_requires_a_real_neighbor_read_and_swap():
    targets = {}

    def emit(name, off, *words):
        data = targets.setdefault(('MAIN', name), bytearray(0x1280))
        struct.pack_into(f'<{len(words)}I', data, off, *words)

    name = 'LOSSortHits'
    emit(name, 0x198, 0x3c038011, 0x8c636b74, 0, 0x2c620002,
                        0x14400020, 0x00604021, 0x1100001e, 0x250bffff, 0x3c0a8013, 0x254a0f10,
                        0x254c0004, 0x00008821, 0x11600016, 0x00004021, 0x01803821, 0x3c028011,
                        0x8c426b74, 0x01403021, 0x2449ffff, 0x8cc50000, 0x8ce40000, 0x8ca30004,
                        0x8c820004, 0, 0x0043102b, 0x10400004, 0, 0x25080001, 0xacc40000, 0xace50000)
    emit('NPCLosCheck', 0x1270, 0x00101080, 0x3c018013, 0x00220821, 0x8c350f14)
    assert list(joint.sorted_hit_storage(targets)) == [(0x80130f14, 4, ('MAIN', name, 0x1e8, 'losHitsSorted'))]
    for caller, off in ((name, 0x1a4), (name, 0x1c0), (name, 0x1e8), (name, 0x20c), ('NPCLosCheck', 0x127c)):
        targets['MAIN', caller][off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.sorted_hit_storage(targets))
        targets['MAIN', caller][off] ^= 1


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_startup_ranges_preserve_addends_and_exclude_the_unresolved_mode_jump(tmp_path):
    kinds = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16'}
    for step, address, size in zip(joint.STARTUP_STEPS, (0x80014e48, 0x80014ea4), (64, 164)):
        base, off, label, words, refs = step
        caller = unit('SysInit', base, **{sym: 0x80020000 for kind, sym in refs.values()})
        caller.row['size'] = 0x20c
        code = bytearray(caller.size)
        struct.pack_into(f'<{len(words)}I', code, off, *words)
        relocs = [f'.reloc SysInit+{pos},{kinds[kind]},{sym}' for pos, (kind, sym) in refs.items()]
        targets, imports = {('MAIN', caller.name): bytes(code)}, {}

        def check(rows):
            native_sdk.assemble_text(tmp_path, 0, caller, code, rows)
            return joint.frame_step(tmp_path, 1, caller, imports, targets, step)

        part = check(relocs)
        assert (part.start, part.size) == (address, size)
        if off == 0x138:
            assert ('__sf_pool_80010050', 6, 12) in imports[1]
            assert ('SfSysMessageQueue', 6, 4) in imports[1]
        with pytest.raises(ValueError, match='Incomplete frame relocations'):
            check(relocs[:-1])
        code[0x1bc if off == 0x138 else 0xdc] ^= 4
        with pytest.raises(ValueError, match='Unexpected frame instructions'):
            check(relocs)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_message_ranges_leave_unknown_handlers_open_and_reject_bad_pointers(tmp_path, monkeypatch):
    table = unit('D_80102AF4', 0x80102af4, False)
    table.row['size'] = 552
    data = bytearray().join(struct.pack('<III', n, 0, 0) for n in range(46))
    raw = data.copy()
    refs, keys, pool, imports = {}, {}, {}, {}
    for number, (symbol, name) in joint.MESSAGE_HANDLERS.items():
        target = 0x80020000 + number * 8
        table.bindings[symbol] = target
        pool[number] = unit(name, target)
        keys[name] = number
        refs[number * 12 + 4] = [(symbol, 2, 0, 0)]
        struct.pack_into('<I', raw, number * 12 + 4, target)
    monkeypatch.setattr(joint, 'word_relocations', lambda _: (data, refs))
    args = (tmp_path, table, 100, pool, keys, imports, {('MAIN', table.name): raw})
    joint.startup_rows(*args)
    covered = {i for k, u in pool.items() if k >= 100 for i in range(
        (u.start - table.start) // 12, (u.start - table.start + u.size) // 12)}
    assert covered == set(range(46)) - {1, 4, 14, 16}
    for buf, off in ((raw, 3 * 12 + 4), (data, 5 * 12 + 8), (data, 17 * 12)):
        buf[off] ^= 1
        with pytest.raises(ValueError):
            joint.startup_rows(*args)
        buf[off] ^= 1
    refs[8] = refs[40]
    with pytest.raises(ValueError, match='message range relocations'):
        joint.startup_rows(*args)


def test_sniper_window_outputs_follow_both_pointers_through_the_direction_query():
    targets = {}

    def emit(name, off, *words):
        data = targets.setdefault(('MAIN', name), bytearray(0x430))
        struct.pack_into(f'<{len(words)}I', data, off, *words)

    caller = 'SniperCheckLOS'
    emit(caller, 0x320, 0x27a40060, 0x8c420000, 0x00031823, 0x84450010, 0x27a20040,
          0xafa20060, 0x27a20050, 0xafa20070, 0x24021900, 0xafa20078, 0x3c028011,
          0x2442665c, 0xafa2007c, 0x3c028012, 0x24429550, 0xafa30054, 0xafb10068,
          0xafa0006c, 0xafa50058, 0xafa20080, 0x3c028012, 0x24429560, 0xafa20084,
          0x3c028011, 0x24426660, 0xafa2008c, 0x3c028012, 0x244295c0, 0xafa00088,
          0x0c00e9ff, 0xafa20090)
    emit('_LOSPointAlongDirection', 8, 0x00808021)
    emit('_LOSPointAlongDirection', 0x90, 0x02002021, 0x00621821, 0x27a20010, 0xafa30018,
          0x0c00e8f2, 0xac820004)
    query = '_LOSPoint2Point'
    emit(query, 8, 0x00808821)
    emit(query, 0x34c, 0x8e22002c, 0, 0x10400031, 0x00001021, 0x8e220030, 0, 0x1040002c)
    emit(query, 0x3b4, 0x3c028011, 0x8c426b84, 0x8e23002c, 0x0002102b, 0xa0620000)
    emit(query, 0x3e8, 0x8e220030, 0x8c640000, 0x8c650004, 0x8c660008, 0x8c67000c,
          0xac440000, 0xac450004, 0xac460008, 0xac47000c, 0x8c640010, 0, 0xac440010)
    assert list(joint.sniper_window_storage(targets)) == [
        (0x80116660, 1, ('MAIN', caller, 0x394, 'SfData_80116660')),
        (0x801195c0, 20, ('MAIN', caller, 0x394, 'SfSniperWindowInfo'))]
    for name, off in ((caller, 0x320), (caller, 0x380), (caller, 0x38c), (caller, 0x398),
                      ('_LOSPointAlongDirection', 0x90), ('_LOSPointAlongDirection', 0xa0),
                      (query, 0x364), (query, 0x3c4), (query, 0x3e8), (query, 0x414)):
        targets['MAIN', name][off] ^= 4
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.sniper_window_storage(targets))
        targets['MAIN', name][off] ^= 4


def test_explicit_camera_requests_need_a_non_null_slot_and_full_position_copy():
    targets = {}

    def emit(name, offset, *words):
        data = targets.setdefault(('MAIN', name), bytearray(0xb00))
        struct.pack_into(f'<{len(words)}I', data, offset, *words)

    caller = 'GameCamDeathViewCASAnimCB'
    emit(caller, 0x238, 0x24110002, 0x24020060, 0x16020041, 0x24110009,
         0x24110002, 0x24020060, 0x1602000b, 0x24120001)
    emit(caller, 0x34c, 0x1220000d, 0x24040001, 0x02202821, 0x02603021, 0x27a20040,
         0xafa20010, 0x27a20050, 0xafa20014, 0x3c028012, 0x24428438, 0x00003821,
         0xafa20018, 0x0c007525, 0xafb2001c)
    emit('GameCameraSetModeDeath', 0, 0x27bdffd0, 0x8fa20040, 0x8fa30044, 0x8fa80048,
         0x93a9004c, 0x308400ff, 0xafa4001c, 0x2404000c, 0xafbf0028, 0xafa20010,
         0xafa30014, 0xafa80018, 0x0c0074e1, 0xafa90020)
    emit('GameCameraSetMode', 0, 0x27bdffb8, 0x93a30064)
    emit('GameCameraSetMode', 0x28, 0x00a08821)
    emit('GameCameraSetMode', 0x44, 0x24020002, 0x16220009, 0xa3a30020, 0x27a40020,
         0x02002821, 0x8fa70060, 0x0c008264, 0x02603021)
    emit('PlayerUseCAS', 0x614, 0x02602021, 0x02002821, 0x3c068012, 0x24c693f0,
          0x00403821, 0x0c0093ff, 0)
    emit('PlayerUseObjectLook', 0x14, 0x00c04021, 0x2402ffff, 0x10e2002b, 0xafbf0030,
          0x2402029a, 0x10e20028, 0x00071080, 0x00471021, 0x00021080, 0x00471023,
          0x3c058011, 0x8ca55ccc, 0x00021080, 0x00451021, 0x8c430000, 0, 0x00031080,
          0x00431021, 0x3c038011, 0x8c636b98, 0x00021080, 0x00431021, 0x84430000,
          0x24020077, 0x14620015, 0x24040001, 0x00071c00, 0x00031c03, 0x00031080,
          0x00431021, 0x00021080, 0x00431023, 0x00021080, 0x00451021, 0x8c430018,
          0x00002821, 0xafa30018, 0x8c43001c, 0x27a60018, 0xafa3001c, 0x8c420020,
          0x01003821, 0xafa20020, 0x24020001, 0x0c007319, 0xafa20010)
    emit('WeaponTaser', 0xa8c, 0x24040001, 0x02402821, 0x3c078012, 0x24e7c968,
          0x0c00742b, 0x27a60060)
    for wrapper, mode in (('GameCameraSetModeSnapToWall', 4), ('GameCameraSetModeFirstPerson', 10)):
        emit(wrapper, 0, 0x27bdffc0, 0x8fa20050, 0xafb10034, 0x00a08821, 0xafb00030,
              0x00c08021, 0xa3a40010, 0x27a40010, 0x24050000 | mode, 0xafbf003c,
              0xafb20038, 0x0c008264, 0xa3a20028)
    emit('SfGameCameraModeRequest', 0, 0x27bdffd8, 0xafb10014, 0x00808821,
          0xafb00010, 0x00a08021, 0xafb20018, 0x00c09021, 0xafbf0020, 0xafb3001c)
    emit('GameCameraAddRequest', 0, 0x27bdffe0, 0xafb20018, 0x00809021,
          0xafb00010, 0x00a08021, 0xafb10014, 0x00008821, 0x12000029, 0xafbf001c)
    emit('SfGameCameraModeRequest', 0x24, 0x92220000, 0, 0x1040000c, 0x00e09821,
         0x02002021, 0x02402821, 0x0c0082a3, 0x02603021)
    emit('GameCameraAddRequest', 0x24, 0x10c00005, 0, 0x080082bd, 0x00c08821)
    emit('GameCameraAddRequest', 0x68, 0x12200016, 0x02402021, 0x0c00823d, 0x02002821,
         0x14400012, 0, 0xae320000, 0x8e020000, 0x8e030004, 0x8e040008, 0x8e05000c,
         0xae220004, 0xae230008, 0xae24000c, 0xae250010)
    assert list(joint.camera_request_storage(targets)) == [
        (0x80118438, 20, ('MAIN', caller, 0x378, 'SfData_80118438')),
        (0x801193f0, 20, ('MAIN', 'PlayerUseCAS', 0x628, 'SfData_801193F0')),
        (0x8011c968, 20, ('MAIN', 'WeaponTaser', 0xa9c, 'SfTaserCameraSlot'))]
    for name, off in ((caller, 0x378), ('GameCameraSetModeDeath', 0x2c), ('GameCameraSetMode', 0x58),
                      ('PlayerUseCAS', 0x620), ('PlayerUseObjectLook', 0x14), ('PlayerUseObjectLook', 0x78),
                      ('PlayerUseObjectLook', 0xb8), ('GameCameraSetModeSnapToWall', 0x20),
                      ('WeaponTaser', 0xa98), ('WeaponTaser', 0xaa0), ('GameCameraSetModeFirstPerson', 0x2c),
                      ('SfGameCameraModeRequest', 0x18), ('GameCameraAddRequest', 0x1c),
                      ('SfGameCameraModeRequest', 0x40), ('GameCameraAddRequest', 0x30), ('GameCameraAddRequest', 0xa0)):
        targets['MAIN', name][off] ^= 4
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.camera_request_storage(targets))
        targets['MAIN', name][off] ^= 4


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_queued_cas_list_requires_correct_slot_frame_and_closed_function(tmp_path):
    init = unit('CASAnimInit', 0x80150fbc, gCASAnimInfo=0x80129a90, sf_cas_cb_8010416C=0x8010416c)
    init.bank = 'INIT'
    label = 'sf_cas_cb_8010416C'
    table = unit(label, 0x8010416c, False, sub_80021B68=0x80021b68)
    table.path = tmp_path / 'table.o'
    table.row['size'] = 16
    fn = unit('GameCamDeathViewCASAnimCB', 0x80021b68)
    selected = {0: table, 1: fn}
    entries = [(26, 1, 0, 16, label, 'sub_80021B68', fn.name)]
    raw = struct.pack('<5I', 0x3c028010, 0x2442416c, 0xa2040340, 0x3c018013, 0xac229dec)
    code = bytearray(struct.pack('<5I', 0x3c020000, 0x24420000, 0xa2040340, 0x3c010000, 0xac22035c))
    refs = [f'.reloc CASAnimInit+0,R_MIPS_HI16,{label}', f'.reloc CASAnimInit+4,R_MIPS_LO16,{label}',
            '.reloc CASAnimInit+12,R_MIPS_HI16,gCASAnimInfo', '.reloc CASAnimInit+16,R_MIPS_LO16,gCASAnimInfo']

    def check(frame=1, closed=True):
        native_sdk.assemble_text(tmp_path, 0, init, code, refs)
        asm = f'.data\n.globl {label}\n{label}:\n.word {frame}, sub_80021B68, -1, 0\n'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', table.path], input=asm.encode(), check=True)
        return joint.queued_cas_inputs(init, selected, {1} if closed else set(), {0: {1}},
                                       {('INIT', init.name): raw}, entries)

    assert check() == {0: dict(slot=26, frame=1, callback=fn.name, table=label)}
    with pytest.raises(ValueError, match='Incomplete queued CAS list'):
        check(frame=2)
    with pytest.raises(ValueError, match='Incomplete queued CAS list'):
        check(closed=False)
    for off, word in ((16, 0xac22037c), (8, 0x24020000)):
        changed = code.copy()
        struct.pack_into('<I', code, off, word)
        with pytest.raises(ValueError, match='Incomplete queued CAS list'):
            check()
        code[:] = changed


def test_contact_message_size_requires_the_button_table_and_both_names():
    name = 'StringContactMeiXingMsg'
    body = bytearray(0xa8)
    struct.pack_into('<12I', body, 8, 0x24050001, 0x00001821, 0x3c048011, 0x2484baf4,
                     0x8c820000, 0, 0x10450013, 0x00033080, 0x24630001, 0x2c620009, 0x1440fff9, 0x24840004)
    struct.pack_into('<25I', body, 0x44, 0x8f850560, 0x2462fff6, 0x2c420002, 0x1440000c,
                     0x2462fff4, 0x2c420002, 0x14400009, 0, 0x8f8706bc, 0x08022f15, 0,
                     0x3c018011, 0x00260821, 0x8c26bb18, 0x08022f02, 0, 0x8f87055c,
                     0x3c048012, 0x248416d8, 0x0c03b249, 0, 0x3c048012, 0x248416d8, 0x0c021741, 0x24050064)
    formatter = bytearray(0x854)
    struct.pack_into('<I', formatter, 0x14, 0x0080a021)
    struct.pack_into('<II', formatter, 0x84c, 0x02921021, 0xa0400000)
    buttons = range(0x80115ed8, 0x80115eb4, -4)
    targets = {('MAIN', name): body, ('MAIN', 'sprintf'): formatter,
               ('MAIN', 'D_801161C8'): struct.pack('<I', 0x800128c0),
               ('MAIN', 'D_801161C4'): struct.pack('<I', 0x800128b4),
               ('MAIN', 'gMeiXingMsg'): struct.pack('<I', 0x80012c70),
               ('MAIN', 'D_800128C0'): b'Press %s to Contact %s\0',
               ('MAIN', 'D_800128B4'): b'Markinson\0', ('MAIN', 'D_80012C70'): b'Lian Xing\0',
               ('MAIN', 'D_8010BB18'): struct.pack('<9I', *buttons)}
    targets.update({('MAIN', f'D_{addr:08X}'): b'%sq\0' for addr in buttons})
    assert list(joint.contact_message_storage(targets)) == [(0x801216d8, 31, ('MAIN', name, 0x90, 'SfData_801216D8'))]
    for key, bad in [('D_800128B4', b'short\0'), ('D_80115EB8', b'long\0'), ('D_8010BB18', bytes(36))]:
        with pytest.raises(ValueError):
            list(joint.contact_message_storage(targets | {('MAIN', key): bad}))


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_movie_guard_uses_the_original_byte_and_conditional_stop_call(tmp_path):
    stop = unit('SysStopMovie', 0x8001629c)
    flag = unit('D_MOVIE_80141A20', 0x80141a20, False)
    flag.bank = 'MOVIE'
    flag.row['size'] = 4
    loop = unit('MainLoop', 0x800145b4, gMovieOpenFlag=flag.start, SysStopMovie=stop.start)
    loop.row['size'] = 0x588
    text = bytearray(loop.size)
    struct.pack_into('<7I', text, 0x120, 0x3c020000, 0x90420000, 0, 0x14400005, 0x24040004, 0x0c000000, 0)
    refs = ['.reloc MainLoop+288,R_MIPS_HI16,gMovieOpenFlag', '.reloc MainLoop+292,R_MIPS_LO16,gMovieOpenFlag',
            '.reloc MainLoop+308,R_MIPS_26,SysStopMovie']

    def check(relocs):
        native_sdk.assemble_text(tmp_path, 0, loop, text, relocs)
        return joint.movie_guard(loop, flag, stop)

    assert check(refs) == text[0x120:0x13c]
    for site in range(0x120, 0x13c, 4):
        text[site] ^= 1
        with pytest.raises(ValueError):
            check(refs)
        text[site] ^= 1
    for i in range(3):
        with pytest.raises(ValueError):
            check(refs[:i] + refs[i + 1:])
    flag.bank = 'TCACHE'
    with pytest.raises(ValueError):
        check(refs)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_terrain_posts_require_exact_priorities_and_zero_is_limited_to_reactivation(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    for name, size, priority, pattern in (
            ('GameReactivateTerrain', 0x64, 0, [(0x4c, joint.TERRAIN_POST)]),
            ('TerrainUpdateActivation', 0xe60, [2, 1, 4],
             [(0xa10, joint.queued_post(2, 0x86070002, 0x3406fffe)),
              (0xd40, joint.queued_post(1, 0x86470000, 0x3406fffe)),
              (0xd94, joint.queued_post(4, 0x3406fffe))])):
        caller = unit(name, 0x80016b98, SysPostMessage=post.start)
        caller.row['size'] = size
        code, relocs = bytearray(size), []
        for site, sequence in pattern:
            struct.pack_into(f'<{len(sequence)}I', code, site + 8 - len(sequence) * 4, *sequence)
            relocs.append(f'.reloc {name}+{site},R_MIPS_26,SysPostMessage')

        def validate():
            native_sdk.assemble_text(tmp_path, 0, caller, code, relocs)
            return joint.queue_site(caller, post, {('SysPostMessage', 4, 0)})

        assert validate() == ('SysPostMessage', priority)
        for site, sequence in pattern:
            pos = site + 8 - len(sequence) * 4
            code[pos] ^= 1
            with pytest.raises(ValueError):
                validate()
            code[pos] ^= 1
            struct.pack_into('<I', code, 0, 0x10000000 | (pos // 4))
            with pytest.raises(ValueError):
                validate()
            struct.pack_into('<I', code, 0, 0)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_level_message_rows_require_matching_handler_number_and_null_post_callback(tmp_path, monkeypatch):
    table = unit('D_80102AF4', 0x80102af4, False, D_80034C28=0x80034c28)
    table.row['size'] = 552
    joy = unit('GameSysJoystick', 0x80034c28)
    data = bytearray(552)
    struct.pack_into('<I', data, 0x30, 4)
    raw = data.copy()
    struct.pack_into('<I', raw, 0x34, joy.start)
    refs = {0x34: [('D_80034C28', 2, 0, 0)]}
    monkeypatch.setattr(joint, 'word_relocations', lambda _: (data, refs))
    hook = struct.pack('<4I', 0x3c028010, 0x24422af4, 0x3c018013, 0xac220c8c)
    tick = bytes(0x244) + struct.pack('<9I', 0x96030000, 0, 0x00031040, 0x00431021,
                                     0x3c038013, 0x8c630c8c, 0x00021080, 0x00431021, 0x8c420004)
    targets = {('MAIN', table.name): raw, ('MAIN', 'GameSysTableHook'): hook, ('MAIN', 'SysExecute'): tick}
    pool, imports = {}, {}
    args = (tmp_path, table, 4, joy, 0, pool, imports, targets)
    joint.message_row(*args)
    assert pool[0].start == 0x80102b24 and pool[0].size == 12
    assert imports[0] == {('D_80034C28', 2, 0)}
    for buf, off in ((data, 0x30), (data, 0x38), (raw, 0x34)):
        buf[off] ^= 1
        with pytest.raises(ValueError):
            joint.message_row(*args)
        buf[off] ^= 1
    refs[0x38] = refs[0x34]
    with pytest.raises(ValueError):
        joint.message_row(*args)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_movie_stop_post_requires_priority_three_and_interrupt_bypass(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('SysStopMovie', 0x8001629c, SysPostMessage=post.start)
    client.row['size'] = 0x210
    code = bytearray(client.size)
    struct.pack_into('<18I', code, 0x180, 0x14820008, 0x24050003, 0x3c040000, 0x24840000, 0x24050002, 0x0c000000,
                     0x00003021, 0x08000073, 0x24040002, 0x3c060000, 0x8cc6000c, 0x3c070000,
                     0x8ce70010, 0xafa00010, 0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)

    def check():
        refs = ['.reloc SysStopMovie+412,R_MIPS_26,.text', '.reloc SysStopMovie+448,R_MIPS_26,SysPostMessage']
        native_sdk.assemble_text(tmp_path, 0, client, code, refs)
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check() == ('SysPostMessage', 3)
    for off in (0x180, 0x184, 0x194, 0x19c, 0x1a4, 0x1c0, 0x1c4):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    struct.pack_into('<I', code, 0, 0x10000068)
    with pytest.raises(ValueError, match='bypasses'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_priority_four_caller_rejects_bypassed_setup_and_unreviewed_posts(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('iSndXACB', 0x8006c000, SysPostMessage=post.start)
    client.row['size'] = 0x7c
    code = bytes(0x60) + struct.pack('<7I', 0x24050004, 0x3406ffff, 0xafa00010, 0xafa00014,
                                    0xafa00018, 0x0c000000, 0xafa0001c)
    ref = '.reloc iSndXACB+116,R_MIPS_26,SysPostMessage'

    def check(text, *extra):
        native_sdk.assemble_text(tmp_path, 0, client, text, [*extra, ref])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check(code) == ('SysPostMessage', 4)
    for off, word in ((0x60, 0x24050005), (0x74, 0x0c000001), (0x78, 0x24050005),
                      (0, 0x10000018), (0, 0x08000019), (0, 0x00400008)):
        changed = bytearray(code)
        struct.pack_into('<I', changed, off, word)
        with pytest.raises(ValueError):
            check(changed)
    with pytest.raises(ValueError, match='queued post'):
        check(code, '.reloc iSndXACB+0,R_MIPS_26,SysPostMessage')


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_catacomb_door_messages_require_all_three_guarded_calls(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('CatacombPostDoorMessages', 0x80146978, SysPostMessage=post.start)
    client.bank = 'CATACOMB'
    client.row['size'] = 0x154
    code, refs = bytearray(client.size), []
    for site, priority in ((0x4c, 4), (0x110, 4), (0x13c, 3)):
        struct.pack_into('<6I', code, site - 16, 0x24050000 | priority, 0xafa00010,
                         0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)
        refs.append(f'.reloc {client.name}+{site},R_MIPS_26,SysPostMessage')

    def check(relocs):
        native_sdk.assemble_text(tmp_path, 0, client, code, relocs)
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check(refs) == ('SysPostMessage', [4, 4, 3])
    for off in (0x3c, 0x100, 0x12c):
        code[off] ^= 1
        with pytest.raises(ValueError, match='queued post'):
            check(refs)
        code[off] ^= 1
        struct.pack_into('<I', code, 0, 0x10000000 | (off // 4))
        with pytest.raises(ValueError, match='bypasses message priority'):
            check(refs)
        struct.pack_into('<I', code, 0, 0)
    with pytest.raises(ValueError, match='queued post'):
        check(refs[1:])


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_npc_use_range_has_two_priorities_at_one_post(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('NPCUpdateUseMsgRange', 0x80066f90, SysPostMessage=post.start)
    client.row['size'] = 0x21c
    code = bytearray(client.size)
    struct.pack_into('<II', code, 0x18c, 0x08000074, 0x24050003)
    struct.pack_into('<6I', code, 0x1cc, 0x24050004, 0xafa00010, 0xafa00014, 0xafa00018,
                     0x0c000000, 0xafa0001c)

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            f'.reloc {client.name}+396,R_MIPS_26,{client.name}',
            f'.reloc {client.name}+476,R_MIPS_26,SysPostMessage'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check() == ('SysPostMessage', [3, 4])
    for off in (0x190, 0x1cc):
        before = code[off]
        code[off] = 5
        with pytest.raises(ValueError):
            check()
        code[off] = before


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
@pytest.mark.parametrize('name, start, size, branch, default, cases', [
    ('EFFECTS2ObjDispatch', 0x94, 0x224, 0x1040005c, 0x210,
     {0: 0x208, 3: 0x1c4, 4: 0x16c, 8: 0xbc, 39: 0x1e4, 40: 0x1f4}),
    ('ObjectFireDispatch', 0x98, 0x2d0, 0x10400085, 0x2b8,
     {0: 0x2ac, 3: 0x1bc, 4: 0xc0, 18: 0x290, 24: 0x214, 40: 0x278}),
])
def test_queued_dispatch_requires_local_switch_and_fixed_priority(tmp_path, name, start, size, branch, default, cases):
    post = unit('sub_80015364', 0x80015364)
    client = unit(name, 0x8002ad54, SysPostMessage=post.start)
    client.row['size'] = size
    client.table = dict(size=164)
    site, setup = joint.QUEUE_SITES['MAIN', name]
    begin = site + 8 - len(setup) * 4
    code = bytearray(size)
    struct.pack_into(f'<{len(setup)}I', code, begin, *setup)
    struct.pack_into('<10I', code, start, 0x2443fffe, 0x2c620029, branch, 0x00031080,
                     0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
    slots = [f'.word .text+{cases.get(i, default)}' for i in range(41)]

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            f'.reloc {name}+{site},R_MIPS_26,SysPostMessage',
            f'.reloc {name}+{start + 16},R_MIPS_HI16,.rodata',
            f'.reloc {name}+{start + 24},R_MIPS_LO16,.rodata', '.section .rodata', *slots, '.text'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check() == ('SysPostMessage', 4)
    for off in (start, start + 4, start + 8, start + 32, begin):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    for replacement in (f'.word .text+{begin + 4}', f'.word .data+{default}', f'.word {default}'):
        slots[1] = replacement
        with pytest.raises(ValueError, match='message caller switch'):
            check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
@pytest.mark.parametrize('bank, name, address, size, count, start, load, branch, default, cases, sites', [
    ('WHOUSE', 'WhousePlatformObjDispatch', 0x80147e68, 0x634, 25, 0x3c, 0x8c500034, 0x10600175, 0x61c,
     {0: 0x554, 3: 0x544, 4: 0x4f4, 8: 0x64, 24: 0x41c}, (0x40c, 0x464)),
    ('MUSEUM2', 'TGTMUSEUM2ObjDispatch', 0x801478c8, 0x22c, 41, 0x38, 0x8c500034, 0x10600075, 0x218,
     {0: 0x190, 3: 0x10c, 4: 0xb4, 8: 0x60, 11: 0x150, 40: 0x128}, (0xfc,)),
    ('BASEEXT', 'SPOTLIGHTObjDispatch', 0x80149a64, 0x634, 41, 0x40, 0x8c520034, 0x10600173, 0x618,
     {0: 0x4cc, 3: 0x2d0, 4: 0x234, 8: 0x68, 11: 0x33c, 18: 0x3c8, 40: 0x33c}, (0x224, 0x2ac)),
])
def test_queued_level_dispatch_checks_each_switch_and_call(tmp_path, bank, name, address, size, count, start,
                                                           load, branch, default, cases, sites):
    post = unit('sub_80015364', 0x80015364)
    client = unit(name, address, SysPostMessage=post.start)
    client.bank = bank
    client.row['size'] = size
    client.table = dict(size=count * 4)
    code = bytearray(size)
    struct.pack_into('<12I', code, start - 8, 0x2484fffe, 0x00431021, 0x2c830000 | count, load, branch,
                     0x00041080, 0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
    for site in sites:
        struct.pack_into('<7I', code, site - 20, 0x24050004, 0xafa00010, 0xafa00014, 0xafa00018,
                         0xafa0001c, 0x0c000000, 0x00c03821)
    slots = [f'.word .text+{cases.get(i, default)}' for i in range(count)]

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            f'.reloc {name}+{start + 16},R_MIPS_HI16,.rodata',
            f'.reloc {name}+{start + 24},R_MIPS_LO16,.rodata',
            *(f'.reloc {name}+{site},R_MIPS_26,SysPostMessage' for site in sites),
            '.section .rodata', *slots, '.text'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check() == ('SysPostMessage', [4, 4] if len(sites) == 2 else 4)
    for off in (start - 8, start, start + 4, start + 8, start + 32, *(site - 20 for site in sites)):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    slots[-1] = f'.word .text+{sites[-1] - 16}'
    with pytest.raises(ValueError, match='message caller switch'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_point_action_switch_cannot_redirect_into_priority_setup(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('initPointAction', 0x8005c9e4, SysPostMessage=post.start)
    client.row['size'] = 0x6a4
    client.table = dict(size=28)
    code = bytearray(client.size)
    struct.pack_into('<6I', code, 0x164, 0x24050003, 0xafa00010, 0xafa00014, 0xafa00018,
                     0x0c000000, 0xafa0001c)
    struct.pack_into('<10I', code, 0x1f0, 0x2483ffff, 0x2c620007, 0x104000ff, 0x00031080,
                     0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)

    def check(first=0x218, section='.text'):
        native_sdk.assemble_text(tmp_path, 0, client, code, [
            '.reloc initPointAction+372,R_MIPS_26,SysPostMessage',
            '.reloc initPointAction+512,R_MIPS_HI16,.rodata',
            '.reloc initPointAction+520,R_MIPS_LO16,.rodata', '.section .rodata',
            f'.word {section}+{first}', '.word .text+0x2fc, .text+0x39c, .text+0x53c',
            '.word .text+0x5e8, .text+0x5f8, .text+0x338', '.text'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)})

    assert check() == ('SysPostMessage', 3)
    with pytest.raises(ValueError, match='message caller switch'):
        check(first=0x168)
    with pytest.raises(ValueError, match='message caller switch'):
        check(section='.data')
    for off, word in ((0x1f4, 0x2c620008), (0, 0x1000007e), (0, 0x00400008)):
        before = code[off:off + 4]
        struct.pack_into('<I', code, off, word)
        with pytest.raises(ValueError):
            check()
        code[off:off + 4] = before


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_queued_path_requires_both_ranges_and_original_branch_and_relocations(tmp_path):
    post = unit('sub_80015364', 0x80015364, SfSysMessageQueue=0x80116c68,
                SfSysGlobalMessageHandlers=0x80115000, SfSysLevelMessageTable=0x80115100)
    post.row['size'] = 0x378
    raw = bytearray(post.size)
    for off, word in ((0x38, 0x00a0a021), (0x4c, 0x10a000bd), (0x68, 0x104000b6),
                      (0x84, 0x16620011), (0xa8, 0x1040001b), (0xc4, 0x08000043),
                      (0xcc, 0x16620013), (0xd0, 0x328300ff), (0xf4, 0x10400008),
                      (0x298, 0x1840001d), (0x2c0, 0x1446000f), (0x2d8, 0x14530009),
                      (0x2f0, 0x14510003), (0x2f8, 0x16270012), (0x308, 0x1440ffe9), (0x370, 0x03e00008)):
        struct.pack_into('<I', raw, off, word)
    struct.pack_into('<6I', raw, 0x110, 0x0040f809, 0x02e03821, 0x328300ff, 0x24020005, 0x1462005a, 0x3402ffff)
    struct.pack_into('<13I', raw, 0x310, 0x324200ff, 0xa6020000, 0x328200ff, 0x3c038011,
                     0x24636c68, 0xa6020002, 0xae130004, 0xae110008, 0xae15000c, 0x8c620000, 0, 0x24420001, 0xac620000)
    code = raw.copy()
    relocs = [f'.reloc {post.name}+196,R_MIPS_26,{post.name}']
    for hi, lo, name in ((0x54, 0x58, 'SfSysMessageQueue'), (0x98, 0xa0, 'SfSysGlobalMessageHandlers'),
                         (0xb8, 0xc0, 'SfSysGlobalMessageHandlers'), (0xdc, 0xe0, 'SfSysLevelMessageTable'),
                         (0x28c, 0x290, 'SfSysMessageQueue'), (0x2b0, 0x2b8, 'SfSysMessageQueue'),
                         (0x2c8, 0x2d0, 'SfSysMessageQueue'), (0x2e0, 0x2e8, 'SfSysMessageQueue'),
                         (0x31c, 0x320, 'SfSysMessageQueue')):
        relocs += [f'.reloc {post.name}+{hi},R_MIPS_HI16,{name}', f'.reloc {post.name}+{lo},R_MIPS_LO16,{name}']
        struct.pack_into('<I', code, hi, 0x3c030000)
        struct.pack_into('<I', code, lo, 0x24630000)

    def split(refs):
        native_sdk.assemble_text(tmp_path, 0, post, code, refs)
        return joint.queue_parts(tmp_path, post, 1, {}, {('MAIN', post.name): raw})

    parts = split(relocs)
    assert parts[1].peers == {2}
    assert [(p.start - post.start, p.size) for p in parts.values()] == [(0, 0x128), (0x28c, 0xec)]
    with pytest.raises(ValueError, match='Missing queued relocations'):
        split(relocs[:-1])
    code[0x120] ^= 1
    with pytest.raises(ValueError, match='control flow'):
        split(relocs)

    code[0x120] ^= 1
    struct.pack_into('<6I', raw, 0x24, 0xafb10044, 0x00e08821, 0xafb20048, 0x00809021, 0xafb40050, 0x00a0a021)
    struct.pack_into('<27I', raw, 0x128, 0x1622000b, 0x3402fffe, 0x324200ff, 0x00021840, 0x00621821,
                     0x00031880, 0xae15000c, 0x3c018010, 0x00230821, 0x8c222ae0, 0x08005539, 0,
                     0x1622000e, 0x3402fffd, 0x324300ff, 0x00031040, 0x00431021, 0x3c038013,
                     0x8c630c8c, 0x00021080, 0x00431021, 0x8c420004, 0, 0x0040f809,
                     0x02002021, 0x080055aa, 0)
    code[0x24:0x3c] = raw[0x24:0x3c]
    code[0x128:0x194] = raw[0x128:0x194]
    for at, dest in ((0x150, 0x180), (0x18c, 0x344)):
        struct.pack_into('<I', code, at, 0x08000000 | dest // 4)
        relocs.append(f'.reloc {post.name}+{at},R_MIPS_26,{post.name}')
    for hi, lo, name in ((0x144, 0x14c, 'SfSysGlobalMessageHandlers'), (0x16c, 0x170, 'SfSysLevelMessageTable')):
        relocs += [f'.reloc {post.name}+{hi},R_MIPS_HI16,{name}', f'.reloc {post.name}+{lo},R_MIPS_LO16,{name}']
        struct.pack_into('<H', code, hi, 0)
        struct.pack_into('<H', code, lo, 0)

    def immediate():
        native_sdk.assemble_text(tmp_path, 0, post, code, relocs)
        return joint.queue_parts(tmp_path, post, 1, {}, {('MAIN', post.name): raw}, level=True)

    parts = immediate()
    assert [(p.start - post.start, p.size) for p in parts.values()] == [(0, 0x194), (0x344, 0x34)]
    assert parts[1].bindings[parts[2].name] == post.start + 0x344
    for data, off in ((code, 0x150), (code, 0x18c), (raw, 0x28), (raw, 0x158), (raw, 0x17c), (raw, 0x184)):
        data[off] ^= 1
        with pytest.raises(ValueError):
            immediate()
        data[off] ^= 1


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_level_post_requires_fixed_recipient_priority_and_no_late_entry(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    caller = unit('MainLoop', 0x800145b4, SysPostMessage=post.start)
    caller.row['size'] = 0x170
    raw = bytearray(caller.size)
    struct.pack_into('<9I', raw, 0xfc, 0x2c62000a, 0x104000bb, 0x00031080, 0x3c018001, 0x00220821,
                     0x8c220018, 0, 0x00400008, 0)
    struct.pack_into('<6I', raw, 0x12c, 0x14400005, 0x24040004, 0x0c0058a7, 0, 0x08005269, 0)
    struct.pack_into('<8I', raw, 0x144, 0x24050005, 0x3406fffe, 0x3407fffe, 0xafa00010, 0xafa00014,
                     0xafa00018, 0x0c000000, 0xafa0001c)
    table = bytearray(64)
    targets = {('MAIN', caller.name): raw, ('MAIN', caller.name, 'table'): table}

    def check():
        native_sdk.assemble_text(tmp_path, 0, caller, raw, ['.reloc MainLoop+348,R_MIPS_26,SysPostMessage'])
        return joint.level_post_input(tmp_path, 1, caller, 0x144, 4, 'SysPostMessage', post, {}, targets)

    assert check().size == 32
    for off in (0xfc, 0x110, 0x12c, 0x130, 0x13c, 0x144, 0x148, 0x14c, 0x160):
        raw[off] ^= 1
        with pytest.raises(ValueError):
            check()
        raw[off] ^= 1
    struct.pack_into('<I', table, 24, caller.start + 0x144)
    with pytest.raises(ValueError, match='switch'):
        check()
    struct.pack_into('<I', table, 24, caller.start + 0x120)
    struct.pack_into('<I', raw, 0, 0x10000051)
    with pytest.raises(ValueError, match='Branch into immediate'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_mission_entry_requires_all_direct_calls_and_an_uninterrupted_prefix(tmp_path):
    entry = unit('iPark2Init', 0x80146ca8, save=0x80092308, add=0x80017ed8)
    entry.bank = 'PARK2'
    entry.row['size'] = 0x40
    code = bytearray(entry.size)
    for site in (0x18, 0x24):
        struct.pack_into('<I', code, site, 0x0c000000)
    struct.pack_into('<I', code, 0x38, 0x10400011)
    relocs = ['.reloc iPark2Init+24,R_MIPS_26,save', '.reloc iPark2Init+36,R_MIPS_26,add']
    imports = {}
    targets = {('PARK2', entry.name): code}

    def check(rows):
        native_sdk.assemble_text(tmp_path, 0, entry, code, rows)
        return joint.mission_entry(tmp_path, 1, entry, 4, imports, targets)

    part = check(relocs)
    assert part.start == entry.start and part.size == 0x38 and part.bank == 'PARK2'
    assert imports[1] == {('save', 4, 0), ('add', 4, 0)}
    assert targets['PARK2', part.name] == code[:0x38]
    with pytest.raises(ValueError, match='call count'):
        check(relocs[:-1])
    for off, word in ((0, 0x10800001), (8, 0x00400008), (0x10, 0x0c000000),
                      (0x18, 0x0c000001), (0x24, 0x08000000), (0x38, 0x10400010)):
        before = code[off:off + 4]
        struct.pack_into('<I', code, off, word)
        with pytest.raises(ValueError):
            check(relocs)
        code[off:off + 4] = before
    with pytest.raises(ValueError, match='initializer'):
        joint.mission_entry(tmp_path, 1, entry, 3, imports, targets)


@pytest.mark.skipif(not all(shutil.which('mipsel-linux-gnu-' + tool) for tool in ('as', 'ld')),
                    reason='requires matching binutils')
def test_park_and_title_headers_are_exclusive_and_cross_relocations_are_rejected(tmp_path):
    units, imports, targets = {}, {}, {}

    def add(k, name, bank, addr, word, ref=None):
        path = tmp_path / f'{k}.o'
        u = joint.Unit(bank, dict(name=name, address=addr, size=4), path, False, {})
        asm = f'.data\n.globl {name}\n{name}:\n.word {ref or word}\n'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-no-pad-sections', '-o', path],
                       input=asm.encode(), check=True)
        units[k] = u
        imports[k] = joint.inspect(u, path)
        targets[bank, name] = struct.pack('<I', word)

    add(0, 'head', 'INIT', 0x8014c0a8, 3)
    add(1, 'end', 'INIT', 0x801550dc, 4)
    units[0].init_bounds = (0, 1)
    add(2, 'movieOverlayId', 'MOVIE', 0x8013d630, 2)
    add(3, 'titleOverlayId', 'TITLE', 0x80146630, 21)
    add(4, 'park2OverlayId', 'PARK2', 0x80146630, 17)
    add(5, 'parkData', 'PARK2', 0x80148e40, 5)
    add(6, 'titleData', 'TITLE', 0x80146634, 6)
    add(7, 'chopperOverlayId', 'CHOPPER', 0x80146630, 12)
    add(8, 'chopperData', 'CHOPPER', 0x80149ac0, 8)
    add(9, 'baseextOverlayId', 'BASEEXT', 0x80146630, 9)
    add(10, 'parkOverlayId', 'PARK', 0x80146630, 16)
    add(11, 'caveOverlayId', 'CAVE', 0x80146630, 11)
    add(12, 'baseData', 'BASEEXT', 0x80148e40, 12)
    add(13, 'caveData', 'CAVE', 0x80148e40, 13)
    add(14, 'subwayOverlayId', 'SUBWAY', 0x80146630, 13)
    add(15, 'subway3OverlayId', 'SUBWAY3', 0x80146630, 15)
    add(16, 'whouseOverlayId', 'WHOUSE', 0x80146630, 20)
    add(17, 'museumOverlayId', 'MUSEUM', 0x80146630, 18)
    add(18, 'museum2OverlayId', 'MUSEUM2', 0x80146630, 19)
    add(19, 'menuOverlayId', 'MENU', 0x8013d630, 6)
    add(20, 'movieWord', 'MOVIE', 0x80141a20, 7)
    add(21, 'menuWord', 'MENU', 0x80141a20, 6)
    add(22, 'levspecOverlayId', 'LEVSPEC', 0x80146630, 8)
    add(23, 'catacombOverlayId', 'CATACOMB', 0x80146630, 10)
    add(24, 'subway2OverlayId', 'SUBWAY2', 0x80146630, 14)
    add(25, 'tcacheOverlayId', 'TCACHE', 0x8013d630, 5)

    def link():
        return joint.link(tmp_path, 'PARK2-state', units, imports, targets, 0x80115c68, trace={},
                          packet_end=1, cache_bounds=(2, 3))

    with pytest.raises(ValueError, match='Overlapping providers'):
        joint.close(units, imports)
    with pytest.raises(ValueError, match='cache identifier'):
        link()
    add(2, 'movieOverlayId', 'MOVIE', 0x8013d630, 7)
    targets['TCACHE', 'tcacheOverlayId'] = struct.pack('<I', 6)
    with pytest.raises(ValueError, match='cache identifier'):
        link()
    targets['TCACHE', 'tcacheOverlayId'] = struct.pack('<I', 5)
    assert set(link()[0]) == set(units)
    add(21, 'menuWord', 'MENU', 0x80141a20, 0x80141a20, 'movieWord')
    with pytest.raises(subprocess.CalledProcessError):
        link()
    add(21, 'menuWord', 'MENU', 0x80141a20, 6)
    targets['PARK2', 'park2OverlayId'] = targets['TITLE', 'titleOverlayId']
    with pytest.raises(ValueError, match='overlay identifier'):
        link()
    targets['PARK2', 'park2OverlayId'] = struct.pack('<I', 17)
    targets['CHOPPER', 'chopperOverlayId'] = struct.pack('<I', 17)
    with pytest.raises(ValueError, match='overlay identifier'):
        link()
    targets['CHOPPER', 'chopperOverlayId'] = struct.pack('<I', 12)
    for provider, target in (('titleData', 0x80146634), ('parkData', 0x80148e40)):
        add(8, 'chopperData', 'CHOPPER', 0x80149ac0, target, provider)
        with pytest.raises(subprocess.CalledProcessError):
            link()
    add(8, 'chopperData', 'CHOPPER', 0x80149ac0, 8)
    add(5, 'parkData', 'PARK2', 0x80148e40, 0x80146634, 'titleData')
    # An otherwise resolvable, correctly placed word must fail at GNU ld.
    with pytest.raises(subprocess.CalledProcessError):
        link()


def test_menu_file_close_and_all_six_position_label_slots_are_witnessed():
    labels = bytearray(0x60)
    close = bytearray(0x2dc)
    file = bytearray(0x6c)
    struct.pack_into('<14I', labels, 0x28, 0x3c108014, 0x26106490, 0x0c031efe, 0x00008821,
                     0x96040000, 0x2405006e, 0x26100002, 0x26310001, 0x24060082, 0x0c021b91,
                     0x240700c8, 0x2a220006, 0x1440fff7, 0)
    struct.pack_into('<7I', close, 0x2c0, 0x3c048014, 0x2484645c, 0x2402ffff,
                     0x3c018014, 0xa4225da8, 0x0c037cec, 0)
    struct.pack_into('<6I', file, 8, 0x00808021, 0x12000005, 0xafbf0014, 0x8e040000, 0, 0x14800003)
    struct.pack_into('<4I', file, 0x5c, 0x8e030000, 0x00001021, 0xac640004, 0xae000000)
    targets = {('MENU', 'MenuClosePositionEditor'): labels, ('MENU', 'MenuClose'): close,
               ('MAIN', 'EGSFileClose'): file}
    assert [(a, n) for a, n, _ in joint.menu_file_and_labels(targets)] == [(0x80146490, 12), (0x8014645c, 4)]
    for buf, off in ((labels, 0x38), (labels, 0x40), (labels, 0x54), (close, 0x2c4), (close, 0x2d4),
                     (file, 0x14), (file, 0x68)):
        buf[off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            list(joint.menu_file_and_labels(targets))
        buf[off] ^= 1


def test_menu_entry_and_subway_zoom_reject_other_states_levels_or_branches(monkeypatch):
    loop = unit('MainLoop', 0x800145b4)
    menu = unit('MenuExecute', 0x80145acc)
    menu.bank = 'MENU'
    menu.row['size'] = 304
    cheat = unit('MenuApplyCheatCode', 0x80142500, sf_subway_zoom_object_80149B04=0x80149b04)
    zoom = unit('__sf_bss_SUBWAY_80149b04', 0x80149b04, False)
    zoom.row['size'] = 4
    units = {('MAIN', loop.name): loop, ('MENU', menu.name): menu,
             ('MENU', cheat.name): cheat, ('SUBWAY', zoom.name): zoom}
    table, code, branch = bytearray(64), bytearray(0x1e0), bytearray(0x100)
    struct.pack_into('<I', table, 52, loop.start + 0x1b0)
    struct.pack_into('<12I', code, 0xf0, 0x3c038011, 0x8c635c78, 0, 0x2c62000a, 0x104000bb,
                     0x00031080, 0x3c018001, 0x00220821, 0x8c220018, 0, 0x00400008, 0)
    struct.pack_into('<11I', code, 0x1b0, 0x0c0516b3, 0, 0x3c108011, 0x8e105c78,
                     0x24020007, 0x12020009, 0, 0x3c018011, 0xac205c78, 0x0c0209c9, 0)
    struct.pack_into('<9I', branch, 0xd0, 0x3c028013, 0x84420c88, 0, 0x14400031, 0x240400b8,
                     0x3c038015, 0x8c639b04, 0x2402ffff, 0x10620023)
    targets = {('MAIN', loop.name): code, ('MAIN', loop.name, 'table'): table, ('MENU', cheat.name): branch}
    rel = bytearray(struct.pack('<4I', 0xe4, 5, 0xe8, 6))
    monkeypatch.setattr(joint, 'read_elf', lambda path: dict(sections=[dict(name='.rel.text', data=rel)],
                                                           symbols=[dict(name='sf_subway_zoom_object_80149B04')]))
    monkeypatch.setattr(joint, 'overlay_call_bytes', lambda *args: args)
    assert joint.menu_transition(units, targets) == (loop, 0x1b0, 'MenuExecute', 0, menu)
    for buf, offset in ((table, 52), (code, 0xfc), (code, 0x1b0), (code, 0x1c4), (branch, 0xdc),
                        (branch, 0xe8), (rel, 0), (rel, 12)):
        buf[offset] ^= 1
        with pytest.raises(ValueError):
            joint.menu_transition(units, targets)
        buf[offset] ^= 1
    struct.pack_into('<I', branch, 0, 0x10000038)
    with pytest.raises(ValueError, match='Bypassed menu zoom'):
        joint.menu_transition(units, targets)


def test_menu_bank_only_resolves_its_level_zero_zoom_and_own_cache_data():
    caller = unit('MenuApplyCheatCode', 0x80140000, sf_subway_zoom_object_80149B04=0x80149b04, local=0x80141a20)
    caller.bank = 'MENU'
    zoom = unit('zoom', 0x80149b04, False)
    zoom.bank = 'SUBWAY'
    menu = unit('menu', 0x80141a20, False)
    movie = unit('movie', 0x80141a20, False)
    menu.bank, movie.bank = 'MENU', 'MOVIE'
    units = {0: caller, 1: zoom, 2: menu, 3: movie}
    imports = {0: {('sf_subway_zoom_object_80149B04', 6, 0), ('local', 5, 0)}, 1: set(), 2: set(), 3: set()}
    banks = (*joint.STATE_HEADERS, 'MENU')
    keys, aliases, missing = joint.close(units, imports, banks=banks)
    assert keys == [0, 1, 2, 3] and not missing
    assert aliases['local'] == (2, 0x80141a20)
    assert aliases['sf_subway_zoom_object_80149B04'] == (1, 0x80149b04)
    caller.row['name'] = 'OtherCaller'
    assert 0 in joint.close(units, imports, banks=banks)[2]
    caller.row['name'] = 'MenuApplyCheatCode'
    del units[2]
    assert 0 in joint.close(units, imports, banks=banks)[2]
    movie.bank = 'INIT'
    with pytest.raises(ValueError, match='cache slot'):
        joint.close(units, imports, banks=banks)


def test_complete_class_table_checks_each_dispatch_bank_and_all_four_null_words(monkeypatch):
    table = unit('D_801028A4', 0x801028a4, False)
    table.row['size'] = 512
    refs, providers, index = {}, {}, {}
    rows = (('PLAYERObjDispatch', 'PLAYERObjDispatch', (0,)), *joint.DISPATCH_CLASSES,
            *joint.QUEUED_CLASSES, *joint.OBJECT_CLASSES, *joint.DOOR_CLASSES, *joint.PARK_CLASSES)
    expected = [('MAIN', alias, name, slot) for alias, name, ids in rows for slot in ids]
    for bank, alias, name, i in [*expected, *joint.STATE_CLASSES]:
        if (bank, name) not in index:
            k = index[bank, name] = len(index)
            handler = providers[k] = unit(name, 0x80020000 + 8 * k)
            handler.bank = bank
        table.bindings[alias] = providers[index[bank, name]].start
        refs[i * 4] = [(alias, 2, 0, 0)]
    data = bytearray(512)
    monkeypatch.setattr(joint, 'word_relocations', lambda t: (data, refs))

    def check():
        return joint.complete_class_table(table, providers, 'PARK2-state.elf')

    slots, handlers = check()
    assert len(slots) == 124 and len(handlers) == 34
    assert set(range(128)) - {slot['class_id'] for slot in slots} == {38, 43, 50, 68}
    assert {slot['bank'] for slot in slots if slot['class_id'] == 30} == {'SUBWAY'}
    for i in (38, 43, 50, 68):
        data[4 * i] = 1
        with pytest.raises(ValueError, match='class word layout'):
            check()
        data[4 * i] = 0
        refs[4 * i] = refs[0]
        with pytest.raises(ValueError, match='class word layout'):
            check()
        del refs[4 * i]
    for i in (0, 3, 15, 30, 31, 60, 125, 127):
        ref = refs[4 * i]
        refs[4 * i] = refs[4]
        with pytest.raises(ValueError, match='class relocation'):
            check()
        refs[4 * i] = ref


def test_switched_tables_only_suppress_data_in_the_same_bank():
    table = dict(address=0x80146834, size=164)
    boss = unit('BOSSObjDispatch', 0x80147004)
    boss.bank, boss.table = 'PARK2', table
    data = unit('local', 0x80146830, False)
    data.bank = 'PARK2'
    other = unit('other', 0x80146830, False)
    other.bank = 'CAVE'
    units = {0: boss, 1: data, 2: other}
    imports = {k: set() for k in units}
    keys, _, missing = joint.select_providers(units, imports, banks=joint.STATE_HEADERS)
    assert keys == [0, 2] and missing == {1: 'overlapping compiler table'}
    other.code, other.table, other.bank = True, table, 'PARK2'
    other.row['address'] = 0x80148200
    with pytest.raises(ValueError, match='Overlapping switched tables'):
        joint.select_providers(units, imports, banks=joint.STATE_HEADERS)
    other.bank = 'CAVE'
    assert joint.select_providers(units, imports, banks=joint.STATE_HEADERS)[0] == [0, 2]
    other.table = dict(address=0x8014c0a0, size=164)
    with pytest.raises(ValueError, match='outside level slot'):
        joint.select_providers(units, imports, banks=joint.STATE_HEADERS)


def test_train_car_and_flame_frame_evidence_stops_at_each_displaced_field():
    targets = {}
    for bank, name, off, load, low in (
            ('SUBWAY', 'TRAINObjDispatch', 0x324, 0x92430001, 0x9ae8),
            ('SUBWAY3', 'TRAIN3ObjDispatch', 0x2c4, 0x92230001, 0x8cb8)):
        raw = targets[bank, name] = bytearray(off + 4)
        struct.pack_into('<8I', raw, off - 28, load, 0, 0x00031080, 0x00431021, 0x00021040,
                         0x3c018015, 0x00220821, 0x94230000 | low)
    raw = targets['PARK2', 'Park2UpdateFlameJets'] = bytearray(0x880)
    struct.pack_into('<I', raw, 0x20, 0x00009821)
    struct.pack_into('<I', raw, 0x58, 0x0000b021)
    struct.pack_into('<5I', raw, 0xb8, 0x3c028015, 0x2442bd48, 0x02c28021, 0x96020006, 0x8e030000)
    struct.pack_into('<8I', raw, 0x2e4, 0x8e220000, 0, 0x10400083, 0x24020047, 0x1662001d, 0, 0x3c038015, 0x8c63bd48)
    struct.pack_into('<6I', raw, 0x36c, 0x3c028015, 0x2442bd54, 0x02c22021, 0x8c820000, 0, 0x8c420014)
    struct.pack_into('<5I', raw, 0x864, 0x26d6000c, 0x26730001, 0x2a620048, 0x1440fe04, 0x26b50030)
    assert [(a, b) for a, b, _ in joint.level_handler_storage(targets)] == [
        (0x80149ae8, 2), (0x80148cb8, 2), (0x8014bd54, 4)]
    for buf in targets.values():
        for i in range(0, len(buf), 4):
            if not any(buf[i:i + 4]):
                continue
            buf[i] ^= 1
            with pytest.raises(ValueError, match='storage witness'):
                list(joint.level_handler_storage(targets))
            buf[i] ^= 1


def test_startup_ceiling_needs_the_stack_page_and_the_exact_heap_setup(tmp_path):
    caller = unit('SysInit', 0x80014d6c, EGSMemInit=0x800abc00)
    caller.row['size'] = 560
    stack = struct.pack('<II', 0x801ffff0, 0)
    for dest, low in (('EGSMemInit', 0x3484f000), ('EGSMemInit', 0x3484f010), ('Other', 0x3484f000)):
        raw = bytes(36) + struct.pack('<III', 0x3c04801f, 0x0c000000, low) + bytes(512)
        native_sdk.assemble_text(tmp_path, 0, caller, raw, [f'.reloc SysInit+40,R_MIPS_26,{dest}'])
        assert joint.inspect(caller, caller.path) == 'fixed address instruction'
        for header in (stack, bytes(8), struct.pack('<II', 0x801ffff0, 0x10)):
            result = joint.inspect(caller, caller.path, startup_stack=header)
            if (dest, low, header) == ('EGSMemInit', 0x3484f000, stack):
                assert result == {('EGSMemInit', 4, 0)}
            else:
                assert result == 'fixed address instruction'


def test_startup_camera_and_subway_exit_cover_only_displaced_fields():
    enter, camera, film = bytearray(0x44), bytearray(0x54), bytearray(0x1d8)
    targets = {('INIT', 'ENTEROverlay'): enter, ('MAIN', 'EGSDisplayCameraMalloc'): camera,
               ('SUBWAY', 'SubwayPrepareExitMovie'): film}
    struct.pack_into('<4I', enter, 0x34, 0x3c048013, 0x2484d78c, 0x0c032bb4, 0x24050190)
    struct.pack_into('<6I', camera, 0x28, 0x90820009, 0, 0x00022840, 0x000210c0, 0x00451021, 0x00021880)
    struct.pack_into('<II', camera, 0x4c, 0x9093000a, 0x10400003)
    struct.pack_into('<34I', film, 0x150,
                     0x3c058015, 0x8ca59858, 0x3c048015, 0x24849914, 0x3c018015, 0xac2099b0,
                     0x0c03b225, 0, 0x3c048014, 0x24846c10, 0x24020028, 0x3c018015, 0xa422999a,
                     0x24020140, 0x3c018015, 0xa4229994, 0x240200f0, 0x3c018015, 0xa4229996,
                     0x24020001, 0x3c068015, 0x24c68b5c, 0x3c018015, 0xa4209998, 0x3c018015,
                     0xa020999d, 0x3c018015, 0xac3099a0, 0x3c018015, 0xac3099a4, 0x3c018015,
                     0xa022999c, 0x0c00573c, 0x2405000e)
    assert [(a, b) for a, b, _ in joint.enter_camera_storage(targets)] == [(0x8012d795, 2)]
    assert [(a, b) for a, b, _ in joint.subway_movie_storage(targets)] == [(0x80149994, 10), (0x801499a0, 8)]
    for buf in targets.values():
        evidence = joint.subway_movie_storage if buf is film else joint.enter_camera_storage
        for i in range(0, len(buf), 4):
            if not any(buf[i:i + 4]):
                continue
            buf[i] ^= 1
            with pytest.raises(ValueError, match='storage witness'):
                list(evidence(targets))
            buf[i] ^= 1


def test_exclusive_banks_require_the_exact_caller_and_symbol_for_their_address():
    addr = 0x8014ab64
    client = unit('NPCIQEveryFrame', 0x8005de18, SfOvlEntry_8014AB64=addr)
    snow, wrong = unit('BaseextParticleBreath', addr), unit('OtherBank', addr)
    snow.bank, wrong.bank = 'BASEEXT', 'TITLE'
    imports = {0: {('SfOvlEntry_8014AB64', 4, 0)}, 1: set(), 2: set()}
    units = {0: client, 1: snow, 2: wrong}
    with pytest.raises(ValueError, match='Overlapping providers'):
        joint.close(units, imports)
    keys, aliases, missing = joint.close(units, imports, banks=joint.STATE_HEADERS)
    assert keys == [0, 1, 2] and not missing and aliases == {'SfOvlEntry_8014AB64': (1, addr)}
    assert 0 in joint.close({0: client, 2: wrong}, imports, banks=joint.STATE_HEADERS)[2]
    client.row['name'] = 'AnotherCaller'
    assert 0 in joint.close(units, imports, banks=joint.STATE_HEADERS)[2]
    imports[0] = {('BaseextParticleBreath', 4, 0)}
    assert 0 in joint.close(units, imports, banks=joint.STATE_HEADERS)[2]
    wrong.bank = 'BASEEXT'
    with pytest.raises(ValueError, match='Overlapping providers'):
        joint.close(units, imports, banks=joint.STATE_HEADERS)
    wrong.bank = 'MAIN'
    with pytest.raises(ValueError, match='Resident provider'):
        joint.close(units, imports, banks=joint.STATE_HEADERS)
    wrong.bank = 'CAVE'
    wrong.row['address'] = 0x8014c0a4
    with pytest.raises(ValueError, match='outside the level slot'):
        joint.close(units, imports, banks=joint.STATE_HEADERS)


def test_weather_dispatch_requires_the_two_original_relocated_callback_words(monkeypatch):
    weather = unit('D_8010C83C', 0x8010c83c, False, D_801480E4=0x801480e4, D_8014A5D0=0x8014a5d0)
    refs = {4: [('D_801480E4', 2, 0, 0)], 8: [('D_8014A5D0', 2, 0, 0)]}
    monkeypatch.setattr(joint, 'word_relocations', lambda u: (bytes(44), refs))
    units = {('MAIN', weather.name): weather,
             ('PARK', 'ParkParticleDisplayRain'): unit('ParkParticleDisplayRain', 0x801480e4),
             ('BASEEXT', 'BaseextParticleUpdateSnow'): unit('BaseextParticleUpdateSnow', 0x8014a5d0)}
    levels = [dict(bank=bank, level=n) for bank, ids in
              (('PARK', [3]), ('BASEEXT', [7, 8, 10]), ('CHOPPER', [9]), ('CAVE', [17, 18, 19])) for n in ids]
    report = {'INIT': {'uncredited_briefings': levels}}
    targets = {('MAIN', 'ssUpdateAndDisplay'): bytes(124)}
    with pytest.raises(ValueError, match='storage witness'):
        joint.weather_and_actor_calls(units, targets, report)
    refs[8] = refs[4]
    with pytest.raises(ValueError, match='weather callback'):
        joint.weather_and_actor_calls(units, targets, report)
    levels[4]['level'] = 10
    with pytest.raises(ValueError, match='actor overlay levels'):
        joint.weather_and_actor_calls(units, targets, report)


def test_park_damage_hook_cannot_bypass_level_four_or_redirect_the_call(monkeypatch):
    caller = unit('DamageGOBJ', 0x80069cb0)
    caller.row['size'] = 976
    targets = {('MAIN', caller.name): bytearray(976), ('PARK2', 'Park2PlayEncounterLine'): bytearray(44)}
    raw = targets['MAIN', caller.name]
    struct.pack_into('<15I', raw, 0x2c0, 0x3c038013, 0x84630c88, 0x24020004, 0x1462000b, 0x00008821,
                     0x8e020018, 0, 0x84430008, 0x24027fff, 0x14620005, 0, 0x8e020010, 0, 0x0002102b, 0x00408821)
    struct.pack_into('<7I', raw, 0x39c, 0x0c01a489, 0x2405000e, 0x322200ff, 0x10400003, 0, 0x0c051a97, 0x02002021)
    for off, word in ((0x320, 0x10430007), (0x334, 0x10400002), (0x358, 0x1040000e),
                      (0x370, 0x18400008), (0x378, 0x14400007)):
        struct.pack_into('<I', raw, off, word)
    struct.pack_into('<5I', targets['PARK2', 'Park2PlayEncounterLine'], 8,
                     0x00802821, 0x3c048015, 0x24848e40, 0x0c01b344, 0)
    units = {('MAIN', caller.name): caller, ('PARK2', 'Park2PlayEncounterLine'): unit('park', 0x80146a5c),
             ('MAIN', 'sub_800447E4'): unit('menu', 0x800447e4),
             ('TITLE', 'AnimateMemCardScreen'): unit('title', 0x80146de8)}
    level = dict(bank='PARK2', level=4)
    report = {'INIT': {'uncredited_briefings': [level]}}
    calls = []
    monkeypatch.setattr(joint, 'overlay_call_bytes', lambda u, off, name, delay, p: calls.append((off, p.start)))
    joint.park_damage_calls(units, targets, report)
    assert calls == [(0x3b0, 0x80146a5c), (0x38, 0x80146de8)]
    for off, word in ((0, 0x100000eb), (0x2c8, 0x24020005), (0x2e0, 0x24027ffe), (0x300, 0x24110001),
                      (0x320, 0x1043001f), (0x360, 0x00400008), (0x3a8, 0), (0x3b4, 0)):
        old = raw[off:off + 4]
        struct.pack_into('<I', raw, off, word)
        with pytest.raises(ValueError):
            joint.park_damage_calls(units, targets, report)
        raw[off:off + 4] = old
    level['level'] = 3
    with pytest.raises(ValueError, match='PARK2 level'):
        joint.park_damage_calls(units, targets, report)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
@pytest.mark.parametrize('name, size, result', [
    ('PLAYERObjDispatch', 3604, [4, 2, 4, 4, 4]),
    ('HotboxCallback', 0x480, 4), ('SaveRestoreContinue', 0x2bc, 5), ('PlayerUseCAS', 0x6b0, [4, 4]),
])
def test_damage_control_paths_check_delays_and_both_player_tables(tmp_path, name, size, result):
    post = unit('sub_80015364', 0x80015364)
    caller = unit(name, 0x80002000, SysPostMessage=post.start)
    caller.row['size'] = size
    code = bytearray(size)
    rows, sensitive = [], []
    for site, pattern in joint.PARK_SITES['MAIN', name]:
        start = site + 8 - len(pattern) * 4
        struct.pack_into(f'<{len(pattern)}I', code, start, *pattern)
        rows.append(f'.reloc {name}+{site},R_MIPS_26,SysPostMessage')
        sensitive.extend((start, site + 4))
    if name == 'PLAYERObjDispatch':
        struct.pack_into('<15I', code, 0x50, 0x96030000, 0x8c42000c, 0x2463fffe, 0xafa00020, 0xafa20020,
                         0x2c62002b, 0x8e26000c, 0x10400361, 0x00031080, 0x3c010000, 0x00220821,
                         0x8c220000, 0, 0x00400008, 0)
        rows.extend([f'.reloc {name}+116,R_MIPS_HI16,D_80010B58',
                     f'.reloc {name}+124,R_MIPS_LO16,D_80010B58'])
        sensitive.extend((0x50, 0x64, 0x74, 0x7c, 0x84))
    elif name == 'HotboxCallback':
        struct.pack_into('<7I', code, 0xe8, 0x24050004, 0x2406029a, 0xafa00010, 0xafa00014,
                         0xafa00018, 0x08000100, 0xafa0001c)
        rows.append(f'.reloc {name}+252,R_MIPS_26,.text')
        sensitive.extend((0xe8, 0xfc, 0x100))
    elif name == 'SaveRestoreContinue':
        struct.pack_into('<2I', code, 0x18c, 0x14500017, 0x2404002a)
        struct.pack_into('<2I', code, 0x1a0, 0x14400009, 0x24050005)
        struct.pack_into('<11I', code, 0x1c0, 0x2404002a, 0x24050005, 0x3406fffe, 0x26220004, 0x26230002,
                         0x86270000, 0x26310008, 0x26730001, 0xafa20010, 0x08000081, 0xafa30014)
        rows.append(f'.reloc {name}+484,R_MIPS_26,.text')
        sensitive.extend((0x18c, 0x190, 0x1a0, 0x1a4, 0x1c4, 0x1e4, 0x1e8))
    else:
        caller.table = dict(size=196)
        struct.pack_into('<15I', code, 0x44, 0x2684ffde, 0xafbf0034, 0xafb3002c, 0x00431021,
                         0x2c830020, 0x8c530034, 0x10600106, 0x00009021, 0x00041080, 0x3c010000,
                         0x00220821, 0x8c220000, 0, 0x00400008, 0)
        struct.pack_into('<10I', code, 0x128, 0x2443ffec, 0x2c620011, 0x1040006d, 0x00031080,
                         0x3c010000, 0x00220821, 0x8c220080, 0, 0x00400008, 0)
        for offset in (0x68, 0x138):
            rows.extend([f'.reloc {name}+{offset},R_MIPS_HI16,.rodata',
                         f'.reloc {name}+{offset + 8},R_MIPS_LO16,.rodata'])
        slots = [0x478] * 32 + [0x150, 0x188, 0x1c0, 0x1e8, 0x24c] + [0x2e8] * 10 + [0x284, 0x2d0]
        for i, dest in ((0, 0x80), (1, 0x470), (2, 0x440), (13, 0x3f4), (15, 0x468),
                        (16, 0x3f4), (30, 0x3f4), (31, 0x440)):
            slots[i] = dest
        rows.extend(['.section .rodata', *(f'.word .text+{dest}' for dest in slots), '.text'])
        sensitive.extend((0x44, 0x54, 0x70, 0x78, 0x128, 0x12c, 0x140, 0x148))

    def check():
        native_sdk.assemble_text(tmp_path, 0, caller, code, rows)
        return joint.queue_site(caller, post, {('SysPostMessage', 4, 0)}, object_calls=True)

    assert check() == ('SysPostMessage', result)
    for off in sensitive:
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    if name == 'PlayerUseCAS':
        rows[-2] = '.word .text+0x2c0'
        with pytest.raises(ValueError, match='player use switches'):
            check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_door_dispatch_has_two_switches_and_a_nonrelocated_alignment_word(tmp_path):
    post = unit('sub_80015364', 0x80015364)
    client = unit('DOORObjDispatch', 0x8008edec, SysPostMessage=post.start)
    client.row['size'] = 0xac4
    client.table = dict(size=652)
    code = bytearray(client.size)
    rows = []
    for site, priority in ((0x1a0, 4), (0x47c, 3), (0x7ac, 3)):
        struct.pack_into('<6I', code, site - 16, *joint.queued_post(priority))
        rows.append(f'.reloc DOORObjDispatch+{site},R_MIPS_26,SysPostMessage')
    for start, adjust, count, branch, load in ((0xac, 0x2443fffe, 41, 0x10400279, 0x8c220000),
                                               (0x568, 0x2683fffa, 121, 0x1040007a, 0x8c2200a8)):
        struct.pack_into('<10I', code, start, adjust, 0x2c620000 | count, branch, 0x00031080,
                         0x3c010000, 0x00220821, load, 0, 0x00400008, 0)
        rows.extend([f'.reloc DOORObjDispatch+{start + 16},R_MIPS_HI16,.rodata',
                     f'.reloc DOORObjDispatch+{start + 24},R_MIPS_LO16,.rodata'])
    slots = [0xa9c] * 41 + [0] + [0x75c] * 121
    for i, dest in ((0, 0xa90), (3, 0x144), (4, 0xf0), (8, 0xd4), (11, 0x370), (16, 0x3ec), (17, 0x434),
                    (18, 0x4a0), (19, 0x4fc), (22, 0x54c), (24, 0x170), (25, 0x7c8), (39, 0x7e4), (40, 0x878)):
        slots[i] = dest
    for index in (42, 46, 109, 132, 149, 154, 162):
        slots[index] = 0x590
    slots[98] = 0x6d0
    words = [f'.word .text+{off}' if off else '.word 0' for off in slots]

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, [*rows, '.section .rodata', *words, '.text'])
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)}, object_calls=True)

    assert check() == ('SysPostMessage', [4, 3, 3])
    for off in (0xac, 0xc4, 0xcc, 0x190, 0x46c, 0x568, 0x56c, 0x580, 0x588, 0x79c):
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    for index, bad in ((41, '.word .text+0'), (42, '.word 0x590'), (98, '.word .text+0x590'),
                       (162, '.word .text+0x7ac'), (40, '.word .text+0x58c')):
        before, words[index] = words[index], bad
        with pytest.raises(ValueError, match='door switch table'):
            check()
        words[index] = before


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
@pytest.mark.parametrize('name, result', [
    ('TRAINObjDispatch', 4), ('TRAIN3ObjDispatch', 4), ('CHOPPERObjDispatch', 4),
    ('FALLINGObjDispatch', 4), ('Park2UpdateFlameJets', [5, 5]),
    ('TGTObjDispatch', [4, 4, 4, 4]), ('INTERACTObjDispatch', [4, 3]), ('BaseextAlarmSwitch', [4, 5]),
    ('SysExecute', 5), ('ObjectSetStateAndRef', 5), ('iPlayerShoot', 4),
    ('DamageGobjCAS2', 4), ('LIGHTObjDispatch', 4), ('GLASSObjDispatch', 4),
    ('iSaveCreateContinue', 5), ('DoorMoveUpdate', 4), ('DoorLiftMoveUpdate', [4, 5, 5, 5, 4, 4]), ('ELEVATORObjDispatch', [3, 3, 5, 4]),
    ('AUTOPICKUPObjDispatch', 4), ('CAMERAObjDispatch', 4), ('SWITCHObjDispatch', [3, 3, 3]),
    ('sub_8008DE28', [4, 3]), ('sub_80091D08', [4, 3]), ('sub_80090D88', [4, 4]),
    ('PickupObjectTake', 5), ('PickupResumeUseMessages', 5), ('PickupSuspendUseMessages', 5), ('KeyDroppedByNPC', 5),
])
def test_object_calls_need_exact_priorities_and_every_entry_path(tmp_path, name, result):
    bank = next((b for b, caller in joint.PARK_SITES if caller == name), 'MAIN')
    key = bank, name
    assert key not in joint.QUEUE_SITES and key not in joint.QUEUE_GROUPS
    post = unit('sub_80015364', 0x80015364)
    client = unit(name, 0x80020000, SysPostMessage=post.start)
    client.bank = key[0]
    client.row['size'] = 0xb00
    code, rows, sensitive = bytearray(client.size), [], []
    for off, words in (joint.DOOR_SITES | joint.OBJECT_SITES | joint.PARK_SITES)[key]:
        start = off + 8 - 4 * len(words)
        struct.pack_into(f'<{len(words)}I', code, start, *words)
        sensitive.extend((start, off + 4))
        rows.append(f'.reloc {name}+{off},R_MIPS_26,SysPostMessage')
    if key in joint.QUEUE_JOIN:
        jump, dest, priority = joint.QUEUE_JOIN[key]
        struct.pack_into('<II', code, jump, 0x08000000 | (dest >> 2), 0x24050000 | priority)
        rows.append(f'.reloc {name}+{jump},R_MIPS_26,.text')
        sensitive.extend((jump, jump + 4))
    if key in joint.LEVEL_SWITCHES or key in joint.QUEUE_SWITCHES:
        count = 44 if name == 'sub_8008DE28' else 41
        if key in joint.LEVEL_SWITCHES:
            base, _, load, default, cases = joint.LEVEL_SWITCHES[key]
            struct.pack_into('<II', code, base - 8, 0x2484fffe, 0x00431021)
            prefix = (0x2c830029, load, 0x10600000 | ((default - base - 12) >> 2), 0x00041080)
        else:
            base, _, branch, default, cases = joint.QUEUE_SWITCHES[key]
            prefix = (0x2443fffe, 0x2c620000 | count, branch, 0x00031080)
        client.table = dict(size=count * 4)
        struct.pack_into('<10I', code, base, *prefix, 0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
        rows.extend([f'.reloc {name}+{base + 16},R_MIPS_HI16,.rodata',
                     f'.reloc {name}+{base + 24},R_MIPS_LO16,.rodata', '.section .rodata',
                     *(f'.word .text+{cases.get(i, default)}' for i in range(count)), '.text'])
        sensitive.extend((base + 4, base + 32))

    def check():
        native_sdk.assemble_text(tmp_path, 0, client, code, rows)
        return joint.queue_site(client, post, {('SysPostMessage', 4, 0)}, object_calls=True)

    assert check() == ('SysPostMessage', result)
    for off in sensitive:
        code[off] ^= 1
        with pytest.raises(ValueError):
            check()
        code[off] ^= 1
    struct.pack_into('<I', code, 0, 0x10000000 | (start >> 2))
    with pytest.raises(ValueError, match='bypasses message priority'):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_player_message_two_needs_both_views_of_the_switch_and_original_calls(tmp_path, monkeypatch):
    player = unit('PLAYERObjDispatch', 0x8002337c)
    player.path = tmp_path / 'player.o'
    table = unit('D_80010B58', 0x80010b58, False, D_80023408=player.start + 0x8c)
    table.row['size'] = 176
    word = struct.pack('<I', player.start + 0x8c) + bytes(172)
    slot = dict(address=table.start, size=172, target_sha256=matching.sha(word[:172]))
    player.row.update(size=3604, rodata_slots=[{}, slot])
    refs = {0: [('D_80023408', 2, 0, 0)]}
    monkeypatch.setattr(joint, 'word_relocations', lambda t: (bytes(176), refs))
    imports = {}
    raw = bytearray(player.size)
    struct.pack_into('<30I', raw, 0x50, 0x96030000, 0x8c42000c, 0x2463fffe, 0xafa00020, 0xafa20020,
                     0x2c62002b, 0x8e26000c, 0x10400361, 0x00031080, 0x3c018001, 0x00220821, 0x8c220b58,
                     0, 0x00400008, 0, 0x02202021, 0x0c054f62, 0x27a50020, 0x3c038013, 0x84630c88, 0x24020009,
                     0x14620004, 0x02202021, 0x00002821, 0x08008d0f, 0x24060003, 0x00002821, 0x24060001,
                     0x0c00c9e1, 0x24070001)
    struct.pack_into('<I', raw, 0x104, 0x10620018)
    targets = {('MAIN', player.name): raw, ('MAIN', table.name): word}
    code = bytearray(0x104)
    struct.pack_into('<I', code, 0xb0, 0x08000030)
    for off in (0x90, 0xc0):
        struct.pack_into('<I', code, off, 0x0c000000)
    (tmp_path / 'player.bin').write_bytes(code)
    relocs = ['.reloc PLAYERObjDispatch+144,R_MIPS_26,SfOvlEntry_80153D88',
              '.reloc PLAYERObjDispatch+176,R_MIPS_26,.text',
              '.reloc PLAYERObjDispatch+192,R_MIPS_26,TargetInitGobj',
              '.reloc PLAYERObjDispatch+256,R_MIPS_GPREL16,SfWord_80115E28']
    for off, lo, name in ((0x34, 0x38, 'gameObjectsInfo'), (0x74, 0x7c, '.rodata.sfslot1'),
                          (0x98, 0x9c, 'gSysInfo'), (0xf0, 0xf4, 'gPlayerOffset'), (0xf8, 0xfc, 'SfByte_80116B7C')):
        relocs.extend((f'.reloc PLAYERObjDispatch+{off},R_MIPS_HI16,{name}',
                       f'.reloc PLAYERObjDispatch+{lo},R_MIPS_LO16,{name}'))

    def check(case='.text + 0x8c', rows=relocs):
        source = ['.text', 'PLAYERObjDispatch:', '.incbin "player.bin"', *rows,
                  '.section .rodata.sfslot1,"a"', '.word ' + case, '.space 172', '']
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', player.path],
                       cwd=tmp_path, input='\n'.join(source).encode(), check=True)
        return joint.player_message(tmp_path, 1, player, table, imports, targets)

    entry, switch = check()
    assert entry.size == 0x104 and entry.start == player.start
    assert switch.size == 4 and switch.start == table.start
    assert (switch.name, 5, 0) in imports[1] and (switch.name, 6, 0) in imports[1]
    assert imports[2] == {('D_80023408', 2, 0)}
    for case in ('0x8c', '.text + 0x90', '.rodata.sfslot1 + 0x8c'):
        with pytest.raises(ValueError):
            check(case=case)
    for rows in (relocs[1:], relocs + [relocs[0]], [relocs[0].replace('53D88', '53D8C'), *relocs[1:]]):
        with pytest.raises(ValueError):
            check(rows=rows)
    for off in (0x58, 0x64, 0x6c, 0x7c, 0x84, 0x90, 0xb0, 0xc4, 0x104):
        raw[off] ^= 1
        with pytest.raises(ValueError, match='storage witness'):
            check()
        raw[off] ^= 1
    refs[0] = [('D_80023408', 4, 0, 0)]
    with pytest.raises(ValueError, match='switch input'):
        check()


def test_dispatch_slots_check_all_targets_and_exclude_the_compiler_pad(monkeypatch):
    player = unit('PLAYERObjDispatch', 0x8002337c)
    table = unit('D_80010B58', 0x80010b58, False)
    table.row['size'] = 176
    cases = joint.PLAYER_CASES
    literals = bytes(range(48))
    word = struct.pack('<43I', *(player.start + delta for delta in cases))
    row = dict(address=0x80010b14, size=48, target_sha256=matching.sha(literals))
    slot = dict(address=table.start, size=172, target_sha256=matching.sha(word),
                unowned_alignment_pad=dict(bytes=4, reason='43-entry table'))
    player.row.update(size=3604, rodata_slots=[row, slot])
    targets = {('MAIN', table.name): word + bytes(4)}
    for off in range(0, 48, 16):
        targets['MAIN', f'D_{0x80010b14 + off:08X}'] = literals[off:off + 16]
    refs = {}
    for i, delta in enumerate(cases):
        label = f'D_{player.start + delta:08X}'
        refs[4 * i] = [(label, 2, 0, 0)]
        table.bindings[label] = player.start + delta
    monkeypatch.setattr(joint, 'word_relocations', lambda t: (bytes(176), refs))
    elf = dict(symbols=[dict(section=1, value=0)], sections=[
        dict(name=''), dict(name='.text'), dict(name='.rodata.sfslot0', data=bytearray(literals)),
        dict(name='.rodata.sfslot1', data=bytearray(struct.pack('<44I', *cases, 0))),
        dict(name='.rel.rodata.sfslot1', data=bytearray(b''.join(struct.pack('<II', i, 2)
                                                                for i in range(0, 172, 4))))])
    assert joint.player_slots(player, table, elf, targets) == (1, 2, 3)
    for index, off in ((2, 47), (3, 168), (3, 172), (4, 12), (4, 336)):
        data = elf['sections'][index]['data']
        data[off] ^= 1
        with pytest.raises(ValueError, match='dispatch data'):
            joint.player_slots(player, table, elf, targets)
        data[off] ^= 1
    refs[168] = refs[0]
    with pytest.raises(ValueError, match='dispatch target'):
        joint.player_slots(player, table, elf, targets)


def test_mission_table_checks_the_active_bank_and_original_word_relocation(tmp_path, monkeypatch):
    table = unit('D_INIT_8014C128', 0x8014c128, False, D_801481F8=0x801481f8)
    table.bank = 'INIT'
    table.row['size'] = 84
    refs = {28: [('D_801481F8', 2, 0, 0)]}
    monkeypatch.setattr(joint, 'word_relocations', lambda t: (bytes(84), refs))
    entry = unit('iBaseextInit', 0x801481f8)
    entry.bank = 'BASEEXT'
    words = bytearray(84)
    struct.pack_into('<I', words, 28, entry.start)
    reset = bytearray(0xec)
    struct.pack_into('<11I', reset, 0x40, 0x3c038013, 0x84630c88, 0x3c058011, 0x8ca56a88,
                     0x24020002, 0x3c018011, 0xa4226a20, 0x00031880, 0x3c018015, 0x00230821, 0x8c23c128)
    struct.pack_into('<II', reset, 0xd0, 0x0060f809, 0x02002021)
    levels = [dict(level=i, bank='BASEEXT' if i == 7 else 'SUBWAY') for i in range(21)]
    targets = {('INIT', table.name): words, ('INIT', 'InitResetLevelDispatch'): reset}

    def check():
        return joint.mission_links(tmp_path, [table, entry], {}, {'BASEEXT': {1: entry}}, {}, targets,
                                   0, 10, {}, {'INIT': {'uncredited_briefings': levels}}, 20)

    reset[0x5c] ^= 1
    with pytest.raises(ValueError, match='storage witness'):
        check()
    reset[0x5c] ^= 1
    entry.row['address'] += 4
    with pytest.raises(ValueError, match='Wrong mission'):
        check()
    entry.row['address'] -= 4
    for value in [('D_801481F8', 2, 0, 4), ('D_801481F8', 4, 0, 0), ('D_801493CC', 2, 0, 0)]:
        refs[28] = [value]
        with pytest.raises(ValueError, match='Wrong mission'):
            check()
    levels[7]['level'] = 8
    with pytest.raises(ValueError, match='mission table'):
        check()


def test_init_archive_requires_complete_offsets_names_and_tim_extents():
    raw = bytearray(struct.pack('<6I', 0x1234, 1, 20, 24, 32, 0) + b'HUD.TIM\0')
    raw += struct.pack('<II', 16, 9)
    raw += struct.pack('<I4H', 16, 0, 0, 2, 1) + bytes(4)
    raw += struct.pack('<I4H', 20, 0, 0, 2, 1) + bytes(8)
    assert joint.hog_directory(bytes(raw), 1, True) == (0x1234, (0,), [b'HUD.TIM'], 32)
    for off in (4, 8, 12, 16, 20, 29, 31, 32, 36, 40, 48, 56, 64):
        raw[off] ^= 1
        with pytest.raises(ValueError):
            joint.hog_directory(bytes(raw), 1, True)
        raw[off] ^= 1
    with pytest.raises(ValueError, match='TIM extent'):
        joint.hog_directory(bytes(raw[:-1]), 1, True)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_init_probe_links_only_reconstructed_directory_and_authenticates_payload(tmp_path):
    raw = struct.pack('<7I', 0x1234, 2, 20, 28, 40, 0, 4) + b'A.HAN\0B.UPR\0' + bytes(8)
    targets = {}
    digest = matching.sha(raw)
    unit = joint.hog_input(tmp_path, 0, 'PCHAN', 0x800982fc, raw, 2, digest, targets)
    assert unit.size == 40 and targets['MAIN', unit.name] == raw[:40]
    assert next(s['data'] for s in joint.read_elf(unit.path)['sections'] if s['name'] == '.data') == raw[:40]
    with pytest.raises(ValueError, match='fingerprint'):
        joint.hog_input(tmp_path, 0, 'PCHAN', 0x800982fc, raw[:-1] + b'X', 2, digest, targets)
    with pytest.raises(ValueError, match='offsets'):
        joint.hog_directory(raw[:24] + bytes(4) + raw[28:], 2, False)
    with pytest.raises(ValueError, match='names'):
        joint.hog_directory(raw.replace(b'B.UPR', b'A.HAN'), 2, False)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_enter_archive_range_requires_calls_bases_and_delay_slots(tmp_path):
    caller = unit('ENTEROverlay', 0x8014d7ac)
    caller.bank = 'INIT'
    caller.row['size'] = 0x100
    code = bytearray(caller.size)
    struct.pack_into('<25I', code, 0x90,
                     0x3c040000, 0x24840000, 0x0c000000, 0, 0x3c040000, 0x24840000, 0x0c000000, 0,
                     0x3c030000, 0x24630000, 0x3c020000, 0x24420000, 0xac620000, 0x3c010000, 0xac230000,
                     0x0c000000, 0x24040001, 0x0c000000, 0x24040001, 0x0c000000, 0, 0x0c000000, 0,
                     0x3c010000, 0xac220000)
    relocs = []
    for off, sym in ((0x90, 'hogtex_8014C290'), (0xa0, 'hogtex_8014C2A4'), (0xb0, 'fakehanhog_80116900'),
                     (0xb8, 'pchan_800982FC'), (0xc4, 'gHanHogFile'), (0xec, 'startheap_80115CD0')):
        relocs.extend((f'.reloc ENTEROverlay+{off},R_MIPS_HI16,sf_enter_{sym}',
                       f'.reloc ENTEROverlay+{off + 4},R_MIPS_LO16,sf_enter_{sym}'))
    for off, sym in ((0x98, 'InitLoadHogTextures'), (0xa8, 'InitLoadHogTextures'), (0xcc, 'LoadPlayerAnimations'),
                     (0xd4, 'SetupSound'), (0xdc, 'SysInitMenuSoundBank'), (0xe4, 'EGSMemGetHeap')):
        relocs.append(f'.reloc ENTEROverlay+{off},R_MIPS_26,sf_enter_{sym}')

    def check(rows):
        native_sdk.assemble_text(tmp_path, 0, caller, code, rows)
        return joint.enter_hog_calls(tmp_path, 1, caller, {('INIT', caller.name): code})

    assert check(relocs).size == 100
    for i in (0, 3, 6, 10, 12, 13, 14, 17):
        with pytest.raises(ValueError, match='Missing ENTER archive relocation'):
            check(relocs[:i] + relocs[i + 1:])
    for off in (0x94, 0xa8, 0xb8, 0xc0, 0xcc, 0xd0, 0xd8, 0xe8, 0xf0):
        code[off] ^= 1
        with pytest.raises(ValueError, match='archive setup'):
            check(relocs)
        code[off] ^= 1


def test_multi_post_requires_preservation_of_argument_and_loop_priority():
    helper = unit('ObjectRefMultiSYSPOSTMSG0', 0x8002a890)
    helper.row['size'] = 0x118
    code = bytearray(helper.size)
    for off, word in ((0x18, 0x00c0a021), (0x70, 0x1062001c), (0x94, 0x10400007), (0xa4, 0x14620004),
                      (0xdc, 0x0800aa5f), (0xec, 0x1440ffd1), (0xf8, 0x8fb40030), (0x110, 0x03e00008)):
        struct.pack_into('<I', code, off, word)
    struct.pack_into('<8I', code, 0xbc, 0x328500ff, 0x00063403, 0x00073c03, 0xafa00010,
                     0xafa00014, 0xafa00018, 0x0c0054d9, 0xafa0001c)
    joint.multi_post_priority(helper, code)
    for off, word in ((0x10, 0x24060005), (0x18, 0x00a0a021), (0x48, 0x3c148011), (0x60, 0x0040a021),
                      (0x94, 0x1040000c), (0xbc, 0x3285000f), (0xd8, 0x24050005), (0xe0, 0x8fb40030),
                      (0xf0, 0x03e00008), (0x110, 0)):
        before = code[off:off + 4]
        struct.pack_into('<I', code, off, word)
        with pytest.raises(ValueError):
            joint.multi_post_priority(helper, code)
        code[off:off + 4] = before


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_multi_post_only_accepts_one_direct_relocation_and_exact_delay(tmp_path):
    helper = unit('ObjectRefMultiSYSPOSTMSG0', 0x8002a890)
    caller = unit('CavePostObjectMessage24', 0x80147ee4, ObjectRefMultiSYSPOSTMSG0=helper.start)
    caller.row['size'] = 0x2c
    raw = bytearray(caller.size)
    refs = {(helper.name, 4, 0)}

    def check(delay=0x24060003, extra=False):
        struct.pack_into('<II', raw, 0x14, 0x0c000000, delay)
        relocs = [f'.reloc {caller.name}+20,R_MIPS_26,{helper.name}']
        if extra:
            struct.pack_into('<II', raw, 4, 0x0c000000, 0x24060005)
            relocs.append(f'.reloc {caller.name}+4,R_MIPS_26,{helper.name}')
        native_sdk.assemble_text(tmp_path, 0, caller, raw, relocs)
        joint.multi_post_edge(caller, 0x14, helper, 0x24060003, refs)

    check()
    with pytest.raises(ValueError):
        check(delay=0x24060005)
    with pytest.raises(ValueError):
        check(extra=True)
    refs.add((helper.name, 2, 0))
    with pytest.raises(ValueError):
        check()


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_buffered_load_requires_real_boundary_objects_and_original_displacement(tmp_path):
    cache = unit('tcacheOverlayId', 0x8013d630, False)
    cache.bank = 'TCACHE'
    level = unit('subwayOverlayId', 0x80146630, False)
    level.bank = 'SUBWAY'
    boundary = unit('D_INIT_8014C0A8', 0x8014c0a8, False)
    boundary.bank = 'INIT'
    loader = unit('SysLoadOverlay', 0x80015a00, SfOverlayLoadBase=cache.start, sf_upstream_heap_boundary=boundary.start)
    target = bytes(0xd0) + struct.pack('<23I', 0x3c028015, 0x2442c0a8, 0x3c108014, 0x26106630,
                                       0x00501023, 0x00403821, 0x8fa3004c, 0x2402fffc, 0x24630003, 0x00621824,
                                       0x0067102b, 0x10400002, 0xafa3004c, 0x00603821, 0x02802021, 0x3c058014,
                                       0x24a5d630, 0x00073082, 0x0c031b92, 0xafa7004c, 0x8fa4004c, 0x0c0378ed,
                                       0x00902021)
    relocs = []
    for site in (0x88, 0xd8, 0x10c):
        relocs.extend([f'.reloc SysLoadOverlay+{site},R_MIPS_HI16,SfOverlayLoadBase',
                       f'.reloc SysLoadOverlay+{site + 4},R_MIPS_LO16,SfOverlayLoadBase'])
    code = bytearray(len(target))
    struct.pack_into('<II', code, 0xd8, 0x3c100001, 0x26109000)
    native_sdk.assemble_text(tmp_path, 0, loader, code, relocs)
    refs = {('SfOverlayLoadBase', 5, 0), ('SfOverlayLoadBase', 6, 0), ('SfOverlayLoadBase', 5, 0x10000),
            ('SfOverlayLoadBase', 6, -0x7000)}
    args = (loader, refs, cache, level, boundary, {('MAIN', loader.name): target})
    assert joint.buffered_loader_imports('SUBWAY-init', *args) == {r for r in refs if not r[2]}
    assert len(refs) == 4
    with pytest.raises(ValueError, match='copy bounds'):
        joint.buffered_loader_imports('STATE-call', *args)
    level.bank = 'TITLE'
    level.row['name'] = 'titleOverlayId'
    assert joint.buffered_loader_imports('STATE-call', *args) == {r for r in refs if not r[2]}
    with pytest.raises(ValueError, match='copy bounds'):
        joint.buffered_loader_imports('MOVIE-state', *args)
    cache.bank, cache.row['name'] = 'MOVIE', 'movieOverlayId'
    assert joint.buffered_loader_imports('MOVIE-state', *args) == {r for r in refs if not r[2]}
    with pytest.raises(ValueError, match='copy bounds'):
        joint.buffered_loader_imports('STATE-call', *args)
    cache.bank, cache.row['name'] = 'TCACHE', 'tcacheOverlayId'
    with pytest.raises(ValueError, match='copy bounds'):
        joint.buffered_loader_imports('SUBWAY-init', *args)
    level.row['name'] = 'subwayOverlayId'
    level.bank = 'PARK'
    with pytest.raises(ValueError, match='copy bounds'):
        joint.buffered_loader_imports('SUBWAY-init', *args)
    level.bank = 'SUBWAY'
    code[0xdc] ^= 4
    native_sdk.assemble_text(tmp_path, 0, loader, code, relocs)
    with pytest.raises(ValueError, match='copy bounds'):
        joint.buffered_loader_imports('SUBWAY-init', *args)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_tcache_capacity_keeps_compiler_pair_and_both_named_boundaries(tmp_path):
    cache = unit('tcacheOverlayId', 0x8013d630, False)
    cache.bank = 'TCACHE'
    level = unit('subwayOverlayId', 0x80146630, False)
    level.bank = 'SUBWAY'
    start, end = 'SfOverlayLoadBase', 'SfStateOverlayBase_80146630'
    caller = unit('SysStreamTextureCacheOverlay', 0x80015bec, **{start: cache.start, end: level.start})
    caller.row['linker_sizes'] = [dict(name='_tcache_size', start=start, end=end)]
    code = bytearray(0x88)
    struct.pack_into('<4I', code, 0x64, 0x3c050000, 0x24a50000, 0x3c060000, 0x24c60000)
    struct.pack_into('<I', code, 0x80, 0x0c000000)
    target = bytes(0x64) + struct.pack('<9I', 0x3c058014, 0x24a5d630, 0x3c060001, 0x24c69000,
                                       0x92020000, 0x3c07ff00, 0xafb20010, 0x0c020983, 0x00473825)
    relocs, refs = [], set()
    for site, symbol in ((0x64, start), (0x6c, '_tcache_size')):
        relocs.extend([f'.reloc {caller.name}+{site},R_MIPS_HI16,{symbol}',
                       f'.reloc {caller.name}+{site + 4},R_MIPS_LO16,{symbol}'])
        refs.update([(symbol, 5, 0), (symbol, 6, 0)])
    relocs.append(f'.reloc {caller.name}+128,R_MIPS_26,StreamOverlay')
    refs.add(('StreamOverlay', 4, 0))
    native_sdk.assemble_text(tmp_path, 0, caller, code, relocs)
    args = caller, refs, cache, level, {('MAIN', caller.name): target}
    assert joint.stream_capacity_imports(*args) == {r for r in refs if r[0] != '_tcache_size'}
    assert len(refs) == 5
    caller.bindings['_tcache_size'] = 0x9000
    with pytest.raises(ValueError, match='streaming capacity'):
        joint.stream_capacity_imports(*args)
    del caller.bindings['_tcache_size']
    level.row['address'] += 4
    with pytest.raises(ValueError, match='streaming capacity'):
        joint.stream_capacity_imports(*args)
    level.row['address'] -= 4
    code[0x70] ^= 4
    native_sdk.assemble_text(tmp_path, 0, caller, code, relocs)
    with pytest.raises(ValueError, match='streaming capacity'):
        joint.stream_capacity_imports(*args)


def test_init_entry_calls_cannot_reuse_another_overlay():
    entry = unit('ENTEROverlay', 0x8014d7ac)
    entry.bank = 'SUBWAY'
    with pytest.raises(ValueError, match='INIT entry code'):
        joint.enter_calls(None, entry, (), 0, {}, {}, {}, {})


def test_menu_packet_buffer_requires_state_seven_to_clear_the_split_flag(monkeypatch):
    apply = unit('SfSysStateApply', 0x80015e80, SfStreamFlags=0x8012d97a)
    stall = unit('SysStall', 0x80015cf0, SfStreamFlags=0x8012d97a)
    split = unit('EGSDisplaySubdividePolys', 0x800c964c, SfStreamFlags=0x8012d97a)
    stream = unit('SysStreamTextureCacheOverlay', 0x80015bec)
    units = {('MAIN', u.name): u for u in (apply, stall, split, stream)}
    targets = {k: bytearray(0x154) for k in units}
    table = targets['MAIN', apply.name, 'table'] = bytearray(44)
    struct.pack_into('<I', table, 28, apply.start + 0x118)
    struct.pack_into('<11I', targets['MAIN', apply.name], 0x118, 0x10a0001d, 0, 0x3c048011, 0x24845ca8,
                     0x3c028013, 0x9442d97a, 0x3c068001, 0x24c65ca0, 0x3042fffe, 0x3c018013, 0xa422d97a)
    struct.pack_into('<6I', targets['MAIN', stall.name], 0x5c, 0x3c028013, 0x9442d97a, 0,
                     0x3042fffe, 0x3c018013, 0xa422d97a)
    struct.pack_into('<2I', targets['MAIN', split.name], 0, 0x3c028013, 0x9042d97a)
    struct.pack_into('<4I', targets['MAIN', split.name], 0x20, 0x30500001, 0x320200ff, 0x1040000c, 0)
    calls = []
    monkeypatch.setattr(joint, 'overlay_call_bytes', lambda *args: calls.append(args))
    joint.menu_packet_guard(units, targets)
    assert calls == [(apply, 0x144, stall.name, 0x2405000e, stall), (stall, 0xa4, stream.name, 0x27a40010, stream)]
    for key, offset in [(('MAIN', apply.name, 'table'), 28), (('MAIN', apply.name), 0x138),
                        (('MAIN', stall.name), 0x68), (('MAIN', split.name), 0x28)]:
        targets[key][offset] ^= 1
        with pytest.raises(ValueError):
            joint.menu_packet_guard(units, targets)
        targets[key][offset] ^= 1
    split.bindings['SfStreamFlags'] += 2
    with pytest.raises(ValueError, match='menu stream guard'):
        joint.menu_packet_guard(units, targets)


def test_startup_small_bss_requires_both_sides_of_heap_call():
    raw = bytearray(168)
    struct.pack_into('<12I', raw, 0x74, 0x3c018011, 0xac3f68b0, 0x3c1c8011, 0x279c5c68,
                     0x03a0f021, 0x0c038fc9, 0x20840004, 0x3c1f8011, 0x8fff68b0, 0, 0x0c00515f, 0)
    inputs = {('MAIN', '__SN_ENTRY_POINT'): raw}
    assert [(a, n) for a, n, _ in joint.startup_storage(inputs)] == [(0x801168b0, 4)]
    for off in (0x78, 0x80, 0x88, 0x94, 0x9c):
        raw[off] ^= 1
        with pytest.raises(ValueError):
            list(joint.startup_storage(inputs))
        raw[off] ^= 1


def test_startup_descriptors_need_relocated_bases_and_exact_section_lengths(monkeypatch):
    unit_data = unit('D_8010E214', 0x8010e214, False, main=0x8001457c, D_801028A4=0x801028a4,
                     D_80116BA8=0x80116ba8)
    unit_data.row['size'] = 32
    data = bytearray(struct.pack('<8I', 0, 0, 0xee328, 0, 0x133c4, 0, 0x26a88, 0x8000))
    refs = {4: [('main', 2, 0, 0)], 12: [('D_801028A4', 2, 0, 0)], 20: [('D_80116BA8', 2, 0, 0)]}
    monkeypatch.setattr(joint, 'word_relocations', lambda _: (data, refs))
    targets = {('MAIN', 'D_8010E1FC'): bytearray(24)}
    assert joint.startup_layout(unit_data, targets) == (0x8010e20c, 0x8010e230)
    for buf, index in [(targets['MAIN', 'D_8010E1FC'], 16), (data, 8), (data, 16), (data, 24)]:
        buf[index] ^= 1
        with pytest.raises(ValueError, match='startup data descriptors'):
            joint.startup_layout(unit_data, targets)
        buf[index] ^= 1
    unit_data.bindings['D_80116BA8'] += 4
    with pytest.raises(ValueError, match='startup section limits'):
        joint.startup_layout(unit_data, targets)
    refs.pop(20)
    with pytest.raises(ValueError, match='startup data descriptors'):
        joint.startup_layout(unit_data, targets)


@pytest.mark.skipif(not shutil.which('mipsel-linux-gnu-as'), reason='requires matching assembler')
def test_startup_stack_mask_requires_ram_size_relocations_and_stack_destination(tmp_path):
    entry = unit('__SN_ENTRY_POINT', 0x800e3da4)
    entry.row.update(size=168, module='SNMAIN')
    for symbol, dest in [('_ramsize', 0x0048e825), ('other', 0x0048e825), ('_ramsize', 0x0048f025)]:
        text = bytearray(168)
        struct.pack_into('<6I', text, 0x24, 0x3c020000, 0x8c420000, 0, 0x2042fff8, 0x3c088000, dest)
        native_sdk.assemble_text(tmp_path, 0, entry, text,
                                 [f'.reloc __SN_ENTRY_POINT+36,R_MIPS_HI16,{symbol}',
                                  f'.reloc __SN_ENTRY_POINT+40,R_MIPS_LO16,{symbol}'])
        refs = joint.inspect(entry, entry.path)
        if symbol == '_ramsize' and dest == 0x0048e825:
            assert refs == {(symbol, 5, 0), (symbol, 6, 0)}
        else:
            assert refs == 'fixed address instruction'


def test_switched_image_needs_a_unique_complete_body_in_each_tracked_bank():
    first = unit('entry', 0x80147000)
    first.bank = 'SUBWAY'
    other = unit('entry', 0x80147000)
    other.bank = 'PARK'
    archive = unit('sdk', 0x800e4000)
    archive.row['library'] = 'LIBSN.LIB'
    raw = {('SUBWAY', 'entry'): bytes(8), ('PARK', 'entry'): bytes(range(8))}
    for u in (first, other):
        u.row['target_sha256'] = matching.sha(raw[u.bank, u.name])
    rows = [first, other, archive]
    pool = {2: first, 5: other}
    assert joint.tracked_inputs(rows, pool, raw) == {2, 5}
    with pytest.raises(ValueError, match='Duplicate tracked'):
        joint.tracked_inputs(rows + [first], pool, raw)
    with pytest.raises(ValueError, match='Missing tracked'):
        joint.tracked_inputs(rows, {2: first}, raw)
    wrong = unit('entry', first.start + 4)
    wrong.bank = first.bank
    for u in (wrong, joint.replace(first, padding=4), joint.replace(first, code=False)):
        with pytest.raises(ValueError, match='Wrong tracked'):
            joint.tracked_inputs(rows, {2: u, 5: other}, raw)
    with pytest.raises(ValueError, match='Wrong tracked'):
        joint.tracked_inputs(rows, pool | {6: first}, raw)
    raw['SUBWAY', 'entry'] = raw['PARK', 'entry']
    with pytest.raises(ValueError, match='Wrong tracked'):
        joint.tracked_inputs(rows, pool, raw)


def test_mixed_data_needs_source_words_between_real_switches_without_relocations(monkeypatch):
    source = unit('mixed', 0x80010000, False)
    source.row['size'] = 16
    raw = bytearray(16)
    refs = {4: [('first', 2, 0, 0)], 12: [('second', 2, 0, 0)]}
    monkeypatch.setattr(joint, 'word_relocations', lambda _: (raw, refs))
    start = source.start
    tables = [(start + 4, start + 8), (start + 12, start + 16)]
    assert list(joint.mixed_data_words(source, tables, tables)) == [(start, (0,)), (start + 8, (0,))]
    with pytest.raises(ValueError, match='outside compiler tables'):
        list(joint.mixed_data_words(source, tables, []))
    raw[8] = 33
    with pytest.raises(ValueError, match='train switch prefix'):
        list(joint.mixed_data_words(source, tables, tables))
    raw[8] = 0
    refs[8] = [('alias', 2, 0, 0)]
    with pytest.raises(ValueError, match='Unproven mixed data'):
        list(joint.mixed_data_words(source, tables, tables))


def test_switched_sdk_requires_full_fingerprint_for_each_archive_definition():
    sdk = unit('test_entry', 0x800e0000)
    sdk.row.update(library='LIBSN.LIB', target_sha256=matching.sha(bytes(8)))
    targets = {('MAIN', sdk.name): bytes(8)}
    assert joint.tracked_inputs([sdk], {4: sdk}, targets, sdk=True) == {4}
    assert not joint.tracked_inputs([sdk], {4: sdk}, targets)
    targets['MAIN', sdk.name] = bytes(7) + b'x'
    with pytest.raises(ValueError, match='Wrong tracked provider'):
        joint.tracked_inputs([sdk], {4: sdk}, targets, sdk=True)
