"""Authored placement fixtures for tools/audit_overlay_library.py (no SDK or game bytes)."""
from pathlib import Path
import struct
import sys

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from audit_overlay_library import library_rows, placements
from psyq_lib import Obj, Section
from verify_movie_sdk import link, scoped_bytes, verify_service

FULL = 0xFFFFFFFF


def module(n, base=0x10000000):
    return [base + i for i in range(n)]


def test_whole_module_placement_with_relocated_words():
    lib = module(20)
    raw = [0] * 8 + [w for w in lib] + [0] * 4
    raw[8 + 3] = (lib[3] & 0xFC000000) | 0x123456  # relocated jal: only the opcode is kept
    mask = [FULL] * 20
    mask[3] = 0xFC000000
    found = placements(raw, 0x80100000, [('LIBX.LIB:MOD', lib, mask)])
    assert found == [(0x80100020, 0x80100070, 'LIBX.LIB:MOD')]
    rows = [dict(name='Inside', address='0x80100030', size=8), dict(name='Straddle', address='0x8010006c', size=8),
            dict(name='Game', address='0x80100070', size=16)]
    assert [r[0] for r in library_rows(rows, found)] == ['Inside', 'Straddle']


def test_unrelocated_difference_or_short_module_is_not_placement():
    lib = module(20)
    raw = [0] * 4 + lib
    raw[4 + 5] ^= 1
    assert placements(raw, 0x80100000, [('LIBX.LIB:MOD', lib, [FULL] * 20)]) == []
    short = module(8)
    assert placements(short, 0x80100000, [('LIBX.LIB:TINY', short, [FULL] * 8)]) == []


def test_movie_link_replaces_object_addends_and_carries_signed_low():
    obj = Obj()
    obj.xrefs[1] = 'callback'
    text = obj.sections[2] = Section(2, '.text', 0, 4)
    text.data = struct.pack('<4I', 0x3C020000, 0x24421234, 0x0C000009, 0xDEADBEEF)
    local = (('op', 0x2C), ('const', 4), ('secbase', 2))
    text.patches = [(0, 0x52, local), (4, 0x54, local), (8, 0x4A, ('sym', 1)), (12, 0x10, local)]
    result = link(obj, text, {'.text': 0x80107FFC}, {'callback': 0x80010014})
    assert struct.unpack('<4I', result) == (0x3C028011, 0x24428000, 0x0C004005, 0x80108000)
    with pytest.raises(ValueError, match='Invalid MOVIE jump'):
        link(obj, text, {'.text': 0x80107FFC}, {'callback': 0x90010014})
    text.patches.append(text.patches[0])
    with pytest.raises(ValueError, match='patch offset'):
        link(obj, text, {'.text': 0x80107FFC}, {'callback': 0x80010014})


def test_movie_service_needs_unique_unpatched_text_and_a_linked_reference():
    obj = Obj()
    text = obj.sections[2] = Section(2, '.text', 0, 4)
    text.data = bytes(range(16))
    obj.xdefs[1] = ('service', 2, 0)
    raw = bytes(4) + text.data
    verify_service(raw, 0x1000, obj, 'service', 0x1004, {'service'})
    for bank, refs in [(raw, set()), (raw + text.data, {'service'}), (raw[1:], {'service'})]:
        with pytest.raises(ValueError, match='service binding'):
            verify_service(bank, 0x1000, obj, 'service', 0x1004, refs)
    text.patches.append((0, 0x4A, ('sym', 1)))
    with pytest.raises(ValueError, match='service binding'):
        verify_service(raw, 0x1000, obj, 'service', 0x1004, {'service'})


def test_movie_sdk_counts_only_disjoint_in_scope_allocations():
    spans = [(0x1000, 0x1040, 'first'), (0x1080, 0x1100, 'last')]
    code = (0x1000, 0x10F0)
    assert scoped_bytes(spans, code, []) == 176
    with pytest.raises(ValueError, match='game source'):
        scoped_bytes(spans, code, [{'name': 'straddle', 'address': '0x107c', 'size': 8}])
    with pytest.raises(ValueError, match='Overlapping'):
        scoped_bytes(spans + [(0x10F0, 0x1150, 'duplicate')], code, [])
    with pytest.raises(ValueError, match='short'):
        scoped_bytes([(0x1040, 0x1050, 'wrapper')], code, [])