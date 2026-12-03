"""Retail raw-word joystick setter; no inferred 28-byte native record."""
import ctypes
import random

import pytest

from mips_leaf import execute
from test_game_control_callers import original
from test_level_object_matrix import State, high_output_window


NAME = 'JoystickSetDirectionalInputType'
ENTRY, SLOT, MASK = 0x800396d8, 0x8010bb9c, 0xffffffff
EDGES = [0, 1, 0x7fff, 0x8000, 0xffff, 0x10000, 0x3fffffff,
         0x40000000, 0x7fffffff, 0x80000000, MASK]
U32 = ctypes.c_uint32
P32 = ctypes.POINTER(U32)


def configure(library):
    for prefix in ['', 'sf_']:
        function = getattr(library, prefix + NAME)
        function.argtypes, function.restype = [U32, U32], None
    dispatch = library.sf_recovered_callbacks
    dispatch.argtypes, dispatch.restype = [U32, U32, P32, P32], ctypes.c_int32
    return dispatch


def run_original(memory, base, size, index, value):
    image, entry, code = original('retail', NAME)
    access, registers, calls = [], [], []
    _, actual = execute(code, entry, [index, value], memory.regions[base], base,
        max_steps=16, stack_pointer=base + size - 16, global_pointer=image['gp'],
        data_regions={a: d for a, d in memory.regions.items() if a != base},
        access_log=access, registers_out=registers, call_trace=calls)
    memory.regions[base] = actual
    assert not calls and registers[16:24] == [0] * 8
    assert registers[28] == image['gp'] and registers[29] == base + size - 16
    assert registers[30] == 0
    return access


@pytest.mark.parametrize('route', ['native', 'guest', 'dispatch'])
def test_JoystickSetDirectionalInputType_original_raw_indices_wrap_and_aliases(native, sandbox, psx_globals, route):
    dispatch = configure(native)
    base, size = sandbox
    rng = random.Random('retail joystick direction ' + route)
    for case in range(512):
        memory = State({base: bytearray(rng.randbytes(size)),
                        SLOT & ~255: bytearray(rng.randbytes(256))})
        index = EDGES[case % len(EDGES)] if case % 3 else rng.getrandbits(32)
        value = EDGES[(case // 3) % len(EDGES)] if case % 3 else rng.getrandbits(32)
        destination = [base + 0x200 + 4 * (case % 31), SLOT - 4, SLOT, SLOT + 4][case % 4]
        base_word = (destination - 28 * index - 24) & MASK
        if case % 17 in [0, 1]:
            base_word = 0 if case % 17 == 0 else 0xfffffff0
            index = (((destination - base_word - 24) & MASK) // 4 *
                     pow(7, -1, 1 << 30)) & ((1 << 30) - 1)
            index |= (case % 4) << 30
        assert (base_word + 28 * index + 24) & MASK == destination
        memory.put(SLOT, base_word)
        args = [base + 0x80, destination, SLOT - 8][case % 3]
        if args <= SLOT < args + 8:
            args = base + 0x80
        if route == 'dispatch':
            memory.put(args, index)
            memory.put(args + 4, value)
        result = [base + 0x100, destination, SLOT, args + 4][(case // 4) % 4]
        discard = route == 'dispatch' and case % 5 == 0
        expected = memory.clone()
        expected.put(destination, value)
        emulated = memory.clone()
        assert run_original(emulated, base, size, index, value) == [
            ('read', SLOT, 4), ('write', destination, 4)]
        assert emulated.bytes() == expected.bytes()
        memory.install()
        if route == 'dispatch':
            output = None if discard else ctypes.cast(result, P32)
            assert dispatch(ENTRY, 2, ctypes.cast(args, P32), output) == 1
            if not discard:
                expected.put(result, 0)  # Void-dispatch protocol, not hardware V0.
        else:
            getattr(native, ('sf_' if route == 'guest' else '') + NAME)(index, value)
        expected.assert_host()


@pytest.mark.parametrize('route', ['native', 'guest', 'dispatch'])
def test_JoystickSetDirectionalInputType_final_address_only_high_native_mapping(native, sandbox, psx_globals, route):
    dispatch = configure(native)
    _, view, address, token, offset = high_output_window(native)
    base, size = sandbox
    for index in EDGES:
        value = (index ^ 0xa5f0317c) & MASK
        input_base = (token + 64 - 28 * index - 24) & MASK
        memory = State({base: bytearray(size), SLOT & ~255: bytearray(256),
                        token: bytearray(b'\xa5' * 128)})
        memory.put(SLOT, input_base)
        expected = memory.clone()
        expected.put(token + 64, value)
        emulated = memory.clone()
        assert run_original(emulated, base, size, index, value) == [
            ('read', SLOT, 4), ('write', token + 64, 4)]
        assert emulated.bytes() == expected.bytes()
        ctypes.memset(ctypes.addressof(view), 0xa5, len(view))
        ctypes.c_uint32.from_address(SLOT).value = input_base
        if route == 'dispatch':
            arguments, output = (U32 * 2)(index, value), U32(MASK)
            assert dispatch(ENTRY, 2, arguments, ctypes.byref(output)) == 1
            assert output.value == 0
        else:
            getattr(native, ('sf_' if route == 'guest' else '') + NAME)(index, value)
        wanted = bytearray(b'\xa5' * len(view))
        wanted[offset + 64:offset + 68] = value.to_bytes(4, 'little')
        assert bytes(view) == wanted
        assert ctypes.c_uint32.from_address(SLOT).value == input_base
        assert address > MASK


def test_JoystickSetDirectionalInputType_dispatch_rejects_missing_slots_before_any_effect(native, psx_globals):
    dispatch = configure(native)
    saved = ctypes.c_uint32.from_address(SLOT).value
    ctypes.c_uint32.from_address(SLOT).value = 0xdeadbeef
    output = U32(0xa5a5a5a5)
    arguments = (U32 * 2)(MASK, MASK)
    try:
        for argc, args in [(0, None), (1, arguments), (2, None)]:
            assert dispatch(ENTRY, argc, args, ctypes.byref(output)) == -2
            assert output.value == 0xa5a5a5a5
            assert ctypes.c_uint32.from_address(SLOT).value == 0xdeadbeef
    finally:
        ctypes.c_uint32.from_address(SLOT).value = saved
