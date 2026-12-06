"""Authored placement fixtures for tools/audit_overlay_library.py (no SDK or game bytes)."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from audit_overlay_library import library_rows, placements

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