"""Whole NPC caller through native, retained guest, and core dispatch paths.

The existing host pointer adapter and opaque normalization boundary are explicit;
these cases do not certify the production memory bus or GTE algorithm.
"""
import ctypes
import hashlib
import json
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tests')]
from compare_builds import exe_info
from mips_leaf import execute

U32 = ctypes.c_uint32
HOOK = ctypes.CFUNCTYPE(U32, U32, ctypes.c_size_t, ctypes.c_size_t, ctypes.c_size_t)
SLOT = next(f for f in json.loads((ROOT / 'config/ps1_matching.json').read_text())['functions']
            if f['name'] == 'NPCPathDeltaToAction')
MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())


def api(lib, name, args, result=U32):
    f = getattr(lib, name)
    f.argtypes, f.restype = args, result
    return f


@pytest.mark.parametrize('version', ['retail-1.0', 'retail-1.1', 'prototype-1998-11-11'])
@pytest.mark.parametrize('path', ['native', 'guest', 'dispatch'])
def test_NPCPathDeltaToAction_complete_original(request, psx_globals, version, path):
    original = ROOT / f'analysis/{version}/extracted/SCUS_942.40'
    if not original.is_file():
        pytest.skip('Local original executable not supplied')
    image = exe_info(original)
    prototype = version.startswith('prototype')
    assert image['sha256'] == MANIFEST['prototype_exe_sha256' if prototype else 'retail_exe_sha256']
    entry = int(SLOT['prototype' if prototype else 'address'], 16)
    code = image['data'][entry-image['load']:entry-image['load']+76]
    assert hashlib.sha256(code).hexdigest() == SLOT['prototype_target_sha256' if prototype else 'target_sha256']
    provider = 0x800c22d0 if prototype else 0x800c720c
    lib = request.getfixturevalue('prototype_native' if prototype else 'native')
    base, size = psx_globals
    fn = api(lib, ('sf_' if path == 'guest' else '') + 'NPCPathDeltaToAction', [U32]*4) if path != 'dispatch' else None
    dispatch = api(lib, 'sf_recovered_callbacks', [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], ctypes.c_int32)
    set_hook = api(lib, 'sf_test_transform_set_hook', [HOOK], None)
    rng = random.Random('NPC complete original caller and retained adapters')
    try:
        for alias in range(5):
            for i in range(80):
                ram = bytearray([0xa5])*size
                owner, reference, point, output = base+0x20000, base+0x20100, base+0x20200, base+0x20300
                if alias == 1:
                    point = reference
                elif alias == 2:
                    point = reference+4
                elif alias == 3:
                    reference = owner
                elif alias == 4:
                    point = owner
                for a in [owner, reference, point, output]:
                    for j in range(8):
                        struct.pack_into('<I', ram, a-base+4*j, rng.getrandbits(32))
                struct.pack_into('<I', ram, owner-base+12, reference)
                initial = bytes(ram)
                answer = [0, 1, 0xffffffff, 0x80000000, rng.getrandbits(32)][i % 5]
                mutation = rng.getrandbits(32)
                args = [rng.getrandbits(32), owner, point, output]
                expected_calls = []

                def opaque(words, memory, memory_base):
                    vector, out = words[:2]
                    expected_calls.append((struct.unpack_from('<3I', memory, vector-memory_base), out))
                    struct.pack_into('<I', ram, point-base, mutation)
                    struct.pack_into('<I', ram, out-base, mutation ^ 0xffffffff)
                    return answer

                returned, _ = execute(code, entry, args, bytearray(0x300), 0x0f000000,
                                      stack_pointer=0x0f000280, global_pointer=image['gp'],
                                      data_regions={base: ram}, hooks={provider: opaque})
                calls = []

                def actual(kind, vector, out, extra):
                    calls.append((kind, struct.unpack('<3I', ctypes.string_at(vector, 12)), out, extra))
                    U32.from_address(point).value = mutation
                    U32.from_address(out).value = mutation ^ 0xffffffff
                    return answer

                callback = HOOK(actual)
                set_hook(callback)
                ctypes.memmove(base, initial, size)
                if fn:
                    observed = fn(*args)
                else:
                    result = U32(0xdeadbeef)
                    assert dispatch(0x8005b438, 4, (U32*4)(*args), ctypes.byref(result)) == 1
                    observed = result.value
                assert observed == returned
                assert calls == [(0x101, expected_calls[0][0], output, 0)]
                assert ctypes.string_at(base, size) == ram
    finally:
        set_hook(HOOK())


def test_NPCPathDeltaToAction_dispatch_rejects_missing_arguments(native):
    dispatch = api(native, 'sf_recovered_callbacks', [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], ctypes.c_int32)
    result = U32(0xdeadbeef)
    for argc in range(4):
        assert dispatch(0x8005b438, argc, (U32*4)(0, 0, 0, 0), ctypes.byref(result)) == -4
        assert result.value == 0xdeadbeef
    assert dispatch(0x8005b438, 4, None, ctypes.byref(result)) == -4
    assert result.value == 0xdeadbeef
