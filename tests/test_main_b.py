"""main-b reconstructions (retail MAIN >= 0x80088000): native, guest and dispatch smoke tests.

Byte identity is proven by tools/matching.py; these tests check the host
native bodies, the guest-memory bodies and the address dispatcher agree on
the observable effects that do not need fixed retail globals."""
import ctypes
import json
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from compare_builds import exe_info
from mips_leaf import execute

MANIFEST = {f['name']: f for f in json.loads((ROOT / 'config/recovered_functions.json').read_text())['functions']}
MAIN_B = [name for name, f in MANIFEST.items() if f.get('test_kind') == 'main_b']


def dispatch(native, address, args):
    dispatcher = native.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    array = (ctypes.c_uint32 * max(1, len(args)))(*args)
    result = ctypes.c_uint32(0xdeadbeef)
    assert dispatcher(address, len(args), array, ctypes.byref(result)) == 1
    return result.value


def test_main_b_entries_are_retail_only_and_dispatchable(native):
    assert MAIN_B
    for name in MAIN_B:
        entry = MANIFEST[name]
        assert int(entry['retail'], 16) >= 0x80088000, name
        assert entry['prototype'] is None and entry['prototype_status'] == 'not_targeted'


def test_build_tile1_native_guest_and_original(native, sandbox):
    address, size = sandbox
    rng = random.Random('EGSDisplayBuildTile1')
    path = ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40'
    code = None
    if path.exists():
        executable = exe_info(path)
        entry = int(MANIFEST['EGSDisplayBuildTile1']['retail'], 16)
        code = executable['data'][entry - executable['load']:entry - executable['load'] + 32]
    tile = native.sf_test_main_b_tile1
    tile.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_uint32]
    tile.restype = None
    for case in range(32):
        data = bytearray(rng.randbytes(size))
        packet = address + 0x100 + 4 * (case % 8)
        color, xy = rng.getrandbits(32), rng.getrandbits(32)
        ctypes.memmove(address, bytes(data), size)
        tile(packet, color, xy)
        native_memory = ctypes.string_at(address, size)
        ctypes.memmove(address, bytes(data), size)
        dispatch(native, 0x800C816C, [packet, color, xy])
        guest_memory = ctypes.string_at(address, size)
        assert native_memory == guest_memory
        words = struct.unpack_from('<4I', native_memory, packet - address + 4)
        assert words == (0, 0x02000000, color | 0x68000000, xy)
        if code is not None:
            _, expected = execute(code, entry, [packet, color, xy], data.copy(), address, max_steps=64)
            assert native_memory == expected


@pytest.mark.parametrize('which,calls,result', [
    # 1/2 (EGSDisplayHAStart2/HAStart) now forward into the verified EGSDisplayHAStart3 body.
    # The frame wrappers now enter the verified matrix setters. Only the remaining dependencies increment this fixture counter.
    # 9 (ResetMIDICallback) now enters the verified SoundSeqCallback body, which returns at once for access -1.
    (0, 1, 0), (3, 2, 0), (4, 1, 0), (5, 0, 0), (6, 0, 0),
    (8, 1, 0), (9, 0, 0), (10, 1, 0), (11, 1, 16), (12, 0, 1)])
def test_native_wrappers_call_their_callee_once(native, which, calls, result):
    configure = native.sf_test_sdk_rotation_configure
    configure.argtypes = [ctypes.c_void_p] * 3 + [ctypes.c_uint32] * 4
    configure.restype = None
    configure(None, None, None, 0, 0, 0, 0)
    run = native.sf_test_main_b_native
    run.argtypes = [ctypes.c_uint32]
    run.restype = ctypes.c_int32
    count = native.sf_test_main_b_native_calls
    count.restype = ctypes.c_uint32
    assert run(which) == result
    assert count() == calls


@pytest.mark.parametrize('address,args,expected,result', [
    (0x800CDB60, [], [0, 0, 0, 0, 0], 0),
    (0x800C5D68, [], [0xFFFFFFFF, 0, 0, 0, 0], 0),
])
def test_guest_wrappers_forward_arguments(native, address, args, expected, result):
    calls = native.sf_test_main_b_guest_calls
    calls.restype = ctypes.c_uint32
    arg = native.sf_test_main_b_guest_arg
    arg.argtypes = [ctypes.c_uint32]
    arg.restype = ctypes.c_uint32
    before = calls()
    assert dispatch(native, address, args) == result
    assert calls() == before + 1
    assert [arg(i) for i in range(5)] == expected

def test_get_sound_vol_selects_tone_fields(native, sandbox):
    base, _ = sandbox
    block, tones = base + 0x100, base + 0x200
    ctypes.c_uint32.from_address(block + 4).value = tones
    ctypes.c_uint8.from_address(block + 12).value = 3
    for index, (kind, stored, current) in enumerate(((1, 24, 63), (11, 5, 99), (2, 37, 81))):
        row = tones + index * 24
        ctypes.c_uint16.from_address(row).value = kind
        ctypes.c_uint8.from_address(row + 9).value = current
        ctypes.c_uint8.from_address(row + 12).value = stored

    address = int(MANIFEST['GetSoundVol']['retail'], 16)
    cases = [(-1, 0, 0xffffffff), (3, -1, 0), (0, -2, 63), (0, -1, 24),
             (0, 1, 0), (1, -2, 37), (1, 7, 37), (2, -2, 81)]
    for index, selector, expected in cases:
        assert dispatch(native, address, [block, index, selector]) == expected


def test_release_xa_clears_only_the_first_matching_slot(native, guest_globals):
    slots = (ctypes.c_uint32 * 6).from_address(0x8012FBF0)
    block = 0x80131000
    initial = [0x80132000, block, 0, block, 0x80133000, 0]
    slots[:] = initial
    address = int(MANIFEST['ReleaseXA']['retail'], 16)
    dispatch(native, address, [0x80134000])
    assert list(slots) == initial
    dispatch(native, address, [block])
    assert list(slots) == [initial[0], 0, 0, block, initial[4], 0]

@pytest.mark.parametrize("rotated", [False, True])
def test_geometry_box_corners_and_padding(native, sandbox, rotated):
    address, _ = sandbox
    box, points, matrix = address + 64, address + 128, address + 256
    minimum, maximum = (-5, 2, 8), (11, 6, 18)
    native_get = native.EGSGeometry_GetBoxPoints
    native_get.argtypes = [ctypes.c_void_p] * 3
    native_get.restype = ctypes.c_int32
    identity = native.sf_test_sdk_rotation_identity_address
    identity.restype = ctypes.c_size_t
    identity_address = identity()
    previous_identity = ctypes.string_at(identity_address, 32)
    rotation = (0, -4096, 0, 4096, 0, 0, 0, 0, 4096)
    unit = (4096, 0, 0, 0, 4096, 0, 0, 0, 4096)
    try:
        ctypes.memmove(identity_address, struct.pack("<10h3i", *unit, 0, 0, 0, 0), 32)
        ctypes.memmove(box, struct.pack("<8i", *minimum, 0, *maximum, 0), 32)
        ctypes.memmove(matrix, struct.pack("<10h3i", *rotation, 0, 3, 4, 5), 32)
        for invoke in (native_get, lambda *args: dispatch(native, 0x800E29B0, args)):
            assert invoke(0, points, 0) == 1
            assert invoke(box, 0, 0) == 1
            ctypes.memset(points, 0x5A, 64)
            assert invoke(box, points, matrix if rotated else 0) == 0
            for corner in range(8):
                x, y, z = [maximum[j] if corner & (1 << j) else minimum[j] for j in range(3)]
                expected = (3 - y, 4 + x, 5 + z) if rotated else (x, y, z)
                assert struct.unpack("<4h", ctypes.string_at(points + 8 * corner, 8)) == (*expected, 0x5A5A)
    finally:
        ctypes.memmove(identity_address, previous_identity, 32)


@pytest.mark.parametrize("target,rotation_only", [
    (0x800DC0B8, True),
    (0x800DC40C, False),
])
def test_set_frame_matrix_restores_input_and_updates_owner(native, sandbox, target, rotation_only):
    base, _ = sandbox
    frame, owner, matrix = base + 128, base + 256, base + 384
    values = (100, 201, -38, 42, 7, -6, 521, 31, 900, 123, 1000, -4000, 1820)
    initial = struct.pack("<10h3i", *values)
    changed = list(values)
    for index in (1, 3, 5, 7, 11):
        changed[index] = -changed[index]
    expected = struct.pack("<10h3i", *changed)
    operation = native.EGSFrameSetRotationMatrix if rotation_only else native.EGSFrameSetMatrix
    operation.argtypes = [ctypes.c_void_p] * 3
    operation.restype = ctypes.c_int32
    for invoke in (operation, lambda *args: dispatch(native, target, args)):
        assert invoke(0, 0, 0) == 24
        for node in (0, owner):
            ctypes.memset(frame, 0, 48)
            ctypes.memset(owner, 0, 48)
            ctypes.memmove(matrix, initial, len(initial))
            ctypes.c_uint32.from_address(frame + 32).value = node
            assert invoke(frame, 0, matrix) == 0
            assert ctypes.string_at(matrix, 32) == initial
            dest = node or frame
            assert ctypes.string_at(dest, 32) == (expected[:18] + bytes(14) if rotation_only else expected)
            if node:
                assert ctypes.c_uint8.from_address(node + 44).value == 1


@pytest.mark.parametrize("wrapper", [0x800DC6E0, 0x800DC708])
def test_identity_matrix_wrappers_reject_null_frame(native, wrapper):
    assert dispatch(native, wrapper, [0, 0]) == 24


@pytest.mark.parametrize("components", [
    (2_000_000, -12, 40), (12, -2_000_000, 40), (12, 40, -2_000_000)
])
def test_vector_modulus_uses_fuzzy_distance_for_large_components(native, sandbox, components):
    base, _ = sandbox
    vector, out = base + 128, base + 224
    ctypes.memmove(vector, struct.pack("<4i", *components, 99), 16)
    native_modulus = native.EGSMath_VectorModulus
    native_modulus.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
    native_modulus.restype = ctypes.c_int32
    first, second, third = sorted(map(abs, components), reverse=True)
    for invoke in (native_modulus, lambda *args: dispatch(native, 0x800D9580, args)):
        ctypes.c_int32.from_address(out).value = -1
        assert invoke(vector, out) == 0
        assert ctypes.c_int32.from_address(out).value == first + ((second + third) >> 2)


def test_animation_frame_cursor_decodes_mask_and_stores_frame(native, sandbox):
    base, _ = sandbox
    display, definition, model = base + 32, base + 96, base + 176
    node, animation, stream = base + 256, base + 320, base + 400
    word = ctypes.c_uint32.from_address
    ctypes.memset(display, 0, 480)
    word(display + 16).value = definition
    word(definition + 32).value = model
    word(model + 4).value = 1
    word(node).value = animation
    ctypes.c_int16.from_address(animation + 4).value = 8
    word(animation + 12).value = stream
    # Frame 1 carries one four-byte encoded bone and three position bytes.
    encoded = bytes([0xF0, 1, 0, 1, 0xC0, 0, 0, 0, 0, 0, 0, 0xF0, 7, 0, 0, 0xF0, 252])
    native_frame = native.EGSDisplayHASetCurrentFrame
    native_frame.argtypes = [ctypes.c_void_p, ctypes.c_int32, ctypes.c_uint32]
    native_frame.restype = ctypes.c_int32
    for invoke in (native_frame, lambda *args: dispatch(native, 0x800CD230, args)):
        word(display + 32).value = 0
        assert invoke(display, 8, 7) == 45
        word(display + 32).value = node
        ctypes.memmove(stream, encoded, len(encoded))
        assert invoke(display, 8, 7) == 0
        assert word(animation + 16).value == stream + 11
        assert word(animation + 20).value == 7
        assert invoke(display, 8, 9) == 46
