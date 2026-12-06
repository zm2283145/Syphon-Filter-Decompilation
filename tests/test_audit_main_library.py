"""Fixtures for tools/audit_main_library.py (no SDK or game bytes) and the repository CI check."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import audit_main_library as audit  # noqa: E402

FULL = 0xFFFFFFFF
RANGES = [(0x800E3D80, 0x801028A4)]
SDK = [dict(name='CdStatus', symbol='CdStatus', address='0x800ED414', size=16)]


def test_repository_credits_no_library_routine_as_game_code():
    rows = audit.load('ps1_matching.json')['functions']
    sdk = audit.load('sdk_functions.json')['functions']
    assert audit.ci_errors(rows, sdk, audit.sdk_code_ranges(audit.load('main_data.json'))) == []


def test_row_overlapping_sdk_routine_named_like_it_or_in_psyq_range_fails():
    assert audit.ci_errors([dict(name='x', address='0x800ED418', size=8)], SDK, [])
    assert audit.ci_errors([dict(name='CdStatus', address='0x80020000', size=8)], SDK, [])
    assert audit.ci_errors([dict(name='GetVideoMode', address='0x800E4C68', size=16)], [], RANGES)
    assert audit.ci_errors([dict(name='Game', address='0x80020000', size=64)], SDK, RANGES) == []


def test_allowed_copy_outside_psyq_range_needs_evidence():
    assert audit.ALLOWED['CDPosToLong']
    assert audit.ci_errors([dict(name='y', address='0x800E3D7C', size=8)], [], RANGES)
    assert audit.ci_errors([dict(name='y', address='0x800E3D7C', size=8)], [], RANGES, allowed={'y': 'e'}) == []


def library(routines, addresses):
    lib = object.__new__(audit.Library)
    lib.addresses, lib.routines, lib.index, lib.by_name = addresses, routines, {}, {}
    for ri, (_, name, words, mask, _) in enumerate(routines):
        lib.by_name.setdefault(name, []).append(ri)
        for i, (w, m) in enumerate(zip(words, mask)):
            if m == FULL and w not in (0, 0x03E00008):
                lib.index.setdefault(w, []).append((ri, i))
    return lib


def jal(address):
    return 0x0C000000 | ((address & 0x0FFFFFFF) >> 2)


def test_other_name_match_needs_verified_calls_and_routine_start():
    words = (0x27BDFFE8, jal(0), 0x24040001, 0x03E00008, 0x27BD0018)
    mask = [FULL, 0xFC000000, FULL, FULL, FULL]
    lib = library([('LIBX.LIB/M/Wrap', 'Wrap', words, mask, {1: 'Callee'})], {'Callee': 0x800F0000})
    retail = list(words)
    retail[1] = jal(0x800F0000)
    assert lib.other_name('GameName', retail) == ['LIBX.LIB/M/Wrap+0x0']
    retail[1] = jal(0x80030000)  # same shape, game callee: a generic wrapper, not identity
    assert lib.other_name('GameName', retail) == []
    assert lib.other_name('GameName', [w for w in words[2:]]) == []  # short tail of a routine
    assert lib.same_name('Wrap', retail) == ['LIBX.LIB/M/Wrap']


def test_library_routine_inside_a_row_is_found():
    body = tuple(0x10000000 + i for i in range(20))
    lib = library([('LIBX.LIB/M/Big', 'Big', body, [FULL] * 20, {})], {})
    assert lib.inside([0x24020001, 0x24020002] + list(body) + [0x03E00008]) == ['LIBX.LIB/M/Big@+0x8']
    changed = [0x24020001] + list(body)
    changed[5] ^= 1
    assert lib.inside(changed) == []
