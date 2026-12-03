"""Retail position effects; the retained guest scratch result is not an ABI proof."""
import ctypes
import mmap
import random
import struct

import pytest

from mips_leaf import execute
from test_game_control_callers import original
from test_level_object_matrix import high_output_window
from test_sdk_frames import api


NAME, ENTRY, MASK = 'SpriteSuperSetXY', 0x80039b44, 0xffffffff
U32 = ctypes.c_uint32
P32 = ctypes.POINTER(U32)
COUNTS = [1, 2, 3, 4, 5, 0, 6, MASK, 0x80000000, 0x10001, 0x10002]
EDGES = [0, 1, 0x7fffffff, 0x80000000, MASK, 0xffff0001]


def legacy_result(count, x, widths):
    if count == 1:
        return 4
    if count == 2:
        return (x + (widths[1] >> 1)) & MASK
    if count == 3:
        return widths[1] >> 1
    if count == 4:
        return (x + widths[2] + (widths[3] >> 1)) & MASK
    if count == 5:
        return widths[4] >> 1
    return 5


@pytest.mark.parametrize('route', ['native', 'guest', 'dispatch'])
def test_SpriteSuperSetXY_original_high_pointers_full_counts_and_legacy_result(
        native, sandbox, route):
    image, entry, code = original('retail', NAME)
    base, size = sandbox
    _, backing, high, token, _ = high_output_window(native)
    assert high > MASK
    function = api(native, NAME, [ctypes.c_void_p, ctypes.c_int32, U32, U32], None)
    guest = api(native, 'sf_' + NAME,
                [U32, ctypes.c_int32, ctypes.c_int32, ctypes.c_int16], ctypes.c_int32)
    dispatch = api(native, 'sf_recovered_callbacks', [U32, U32, P32, P32], ctypes.c_int32)
    rng = random.Random(NAME + route)
    for case in range(512):
        ram = bytearray(rng.randbytes(size))
        records = bytearray(rng.randbytes(256))
        count = COUNTS[case % len(COUNTS)]
        x, y = (rng.getrandbits(32) if case % 3 else EDGES[case % len(EDGES)],
                EDGES[(case // 3) % len(EDGES)])
        widths = [rng.getrandbits(16) for _ in range(5)]
        for i, width in enumerate(widths):
            struct.pack_into('<H', records, 16 + 44 * i + 8, width)
        struct.pack_into('<4I', ram, 0x40, token + 16, count, x, y)
        expected, expected_records = bytearray(ram), bytearray(records)
        accesses, registers = [], []
        _, expected = execute(code, entry, [token + 16, count, x, y],
            expected, base, max_steps=256, stack_pointer=base + size - 0x40,
            global_pointer=image['gp'], data_regions={token: expected_records},
            access_log=accesses, registers_out=registers)
        assert registers[16:24] == [0] * 8 and registers[28] == image['gp']
        assert registers[29] == base + size - 0x40 and registers[30] == 0
        assert all(width == 2 for kind, address, width in accesses)
        if count not in range(1, 6):
            assert not accesses and expected_records == records
        authored = legacy_result(count, x, widths)
        ctypes.memmove(base, bytes(ram), size)
        ctypes.memmove(high, bytes(records), 256)
        if route == 'native':
            function(high + 16, count, x, y)
        elif route == 'guest':
            assert guest(token + 16, count, x, y) & MASK == authored
        else:
            output = None if case % 7 == 0 else (
                high + 20 if case % 3 == 0 else base + 0x80)
            assert dispatch(ENTRY, 4, ctypes.cast(base + 0x40, P32),
                            None if output is None else ctypes.cast(output, P32)) == 1
            if output is not None:
                target, offset = ((expected_records, output - high) if output > MASK
                                  else (expected, output - base))
                struct.pack_into('<I', target, offset, authored)
        assert ctypes.string_at(base, size) == bytes(expected), (route, case)
        assert ctypes.string_at(high, 256) == bytes(expected_records), (route, case)


def test_SpriteSuperSetXY_unsupported_counts_do_not_resolve_or_access_pointer(native):
    function = api(native, NAME, [ctypes.c_void_p, ctypes.c_int32, U32, U32], None)
    guest = api(native, 'sf_' + NAME,
                [U32, ctypes.c_int32, ctypes.c_int32, ctypes.c_int16], ctypes.c_int32)
    for count in [0, 6, MASK, 0x80000000, 0x10001, 0x10005]:
        function(0xdeadbeefdeadbeef, count, MASK, MASK)
        assert guest(0, count, MASK, MASK) == 5


def test_SpriteSuperSetXY_width_access_ends_at_last_mapped_halfword(native):
    """The second width has no readable height/padding bytes after it."""
    page = mmap.PAGESIZE
    memory = mmap.mmap(-1, 3 * page)
    view = (ctypes.c_uint8 * (3 * page)).from_buffer(memory)
    address = ctypes.addressof(view)
    guard = address + 2 * page
    assert address > MASK
    if hasattr(ctypes, 'windll'):
        protect = ctypes.windll.kernel32.VirtualProtect
        protect.argtypes = [ctypes.c_void_p, ctypes.c_size_t, U32, P32]
        protect.restype = ctypes.c_int
        previous = U32()
        assert protect(guard, page, 1, ctypes.byref(previous))
        restore = lambda: protect(guard, page, previous.value, ctypes.byref(U32()))
    else:
        protect = ctypes.CDLL(None, use_errno=True).mprotect
        protect.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_int]
        protect.restype = ctypes.c_int
        assert protect(guard, page, 0) == 0
        restore = lambda: protect(guard, page, mmap.PROT_READ | mmap.PROT_WRITE) == 0
    try:
        start = guard - 54
        ctypes.memmove(start, b'\xa5' * 54, 54)
        ctypes.c_uint16.from_address(start + 8).value = 9
        ctypes.c_uint16.from_address(start + 52).value = 15
        function = api(native, NAME, [ctypes.c_void_p, ctypes.c_int32, U32, U32], None)
        function(start, 2, 100, MASK)
        assert struct.unpack('<2H', ctypes.string_at(start + 4, 4)) == (96, 65535)
        assert struct.unpack('<2H', ctypes.string_at(start + 48, 4)) == (107, 65535)
    finally:
        assert restore()
        del view
        memory.close()


def test_SpriteSuperSetXY_dispatch_rejects_missing_words_without_access(native):
    dispatch = api(native, 'sf_recovered_callbacks', [U32, U32, P32, P32], ctypes.c_int32)
    result, arguments = U32(0xdeadbeef), (U32 * 4)(0, 5, 0, 0)
    for argc, pointer in [(0, arguments), (1, arguments), (3, arguments), (4, None)]:
        assert dispatch(ENTRY, argc, pointer, ctypes.byref(result)) == -4
        assert result.value == 0xdeadbeef
