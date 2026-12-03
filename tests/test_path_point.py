"""Retail caller with real canonical frame code and explicit dependency contracts.

The coordinate provider is opaque. The existing SDK profile contracts only
FrameTransformPoint; these cases use the already-covered node-free frame path.
Original automatic stack bytes are not host memory-layout assertions.
"""
import ctypes
import random
import struct

import pytest

from mips_leaf import execute
from test_game_control_callers import original
from test_level_object_matrix import State, high_output_window
from test_sdk_frames import api


NAME = 'PathSetPositionToPoint'
ENTRY, POINT, FRAME, MASK = 0x80022aa8, 0x800229f0, 0x800dc8ac, 0xffffffff
U32 = ctypes.c_uint32
P32 = ctypes.POINTER(U32)
HOOK = ctypes.CFUNCTYPE(U32, U32, U32, U32, U32, U32)
EDGES = [0, 1, 0x7fffffff, 0x80000000, MASK, 0xffff0001]


def original_call(memory, base, size, actor, point, field, frame, vector, values, returned):
    image, entry, code = original('retail', NAME)
    sp = base + size - 0x80
    local = sp - 24
    events, accesses, registers = [], [], []

    def put(ram, address, value):
        if base <= address < base + size:
            struct.pack_into('<I', ram, address - base, value & MASK)
        else:
            memory.put(address, value)

    def coordinate(arguments, ram, ram_base):
        events.append((POINT, arguments[:3]))
        assert arguments[:3] == (actor, point, local)
        put(ram, actor + 8, (field - 12) & MASK)
        put(ram, field, frame)
        struct.pack_into('<3I', ram, local - base, *vector)
        return returned ^ MASK

    def set_position(arguments, ram, ram_base):
        events.append((FRAME, arguments[:3]))
        assert arguments[:3] == (frame, 0, local)
        assert list(struct.unpack_from('<3I', ram, local - base)) == vector
        for i, value in enumerate([values[0], (-values[1]) & MASK, values[2]]):
            put(ram, frame + 0x14 + 4 * i, value)
        return returned

    result, memory.regions[base] = execute(code, entry, [actor, point],
        memory.regions[base], base, max_steps=32, stack_pointer=sp,
        global_pointer=image['gp'], data_regions={
            (0 if a == 0x80000000 else a): d
            for a, d in memory.regions.items() if a != base},
        hooks={POINT: coordinate, FRAME: set_position}, access_log=accesses,
        registers_out=registers)
    assert result == returned and len(events) == 2
    assert [(kind, at, width) for kind, at, width in accesses
            if not base + size - 0x100 <= at < base + size] == [
                ('read', actor + 8, 4), ('read', field, 4)]
    assert registers[16:24] == [0] * 8 and registers[28] == image['gp']
    assert registers[29] == sp and registers[30] == 0
    return result


@pytest.mark.parametrize('route', ['native', 'guest', 'dispatch'])
def test_PathSetPositionToPoint_post_call_reload_native_pointers_and_real_frame(
        sdk_contract_native, sandbox, route):
    library = sdk_contract_native
    base, size = sandbox
    _, backing, high_address, token, _ = high_output_window(library)
    assert high_address > MASK
    pointer = api(library, 'sf_draft_guest_ptr', [U32], ctypes.c_void_p)
    native = api(library, NAME, [ctypes.c_void_p, U32], ctypes.c_int32)
    guest = api(library, 'sf_' + NAME, [ctypes.c_int32] * 2, ctypes.c_int32)
    dispatch = api(library, 'sf_recovered_callbacks', [U32, U32, P32, P32], ctypes.c_int32)
    set_hook = api(library, 'sf_test_control_set_hook', [HOOK], None)
    configure = api(library, 'sf_test_sdk_set_position_configure', [P32], None)
    count = api(library, 'sf_test_sdk_set_position_count', [], U32)
    event = api(library, 'sf_test_sdk_set_position_event', [U32], ctypes.c_size_t)
    rng = random.Random('retail path point ' + route)
    try:
        for case in range(512):
            memory = State({base: bytearray(rng.randbytes(size)),
                            token: bytearray(rng.randbytes(256))})
            actor = [base + 0x100, token + 0x20][case % 2]
            field = [base + 0x600, token + 0xc0][(case // 2) % 2]
            frame = [base + 0x400, token + 0x80, actor, actor + 8, field][case % 5]
            memory.put(frame + 0x20, 0)
            point = EDGES[case % len(EDGES)] if case % 3 else rng.getrandbits(32)
            vector = [rng.getrandbits(32) for _ in range(3)]
            values = [rng.getrandbits(32), EDGES[case % len(EDGES)], rng.getrandbits(32)]
            returned = EDGES[(case // 3) % len(EDGES)]
            old_actor = memory.get(actor + 8)
            args = base + 0x80
            memory.put(args, actor)
            memory.put(args + 4, point)
            output = [base + 0x90, frame + 0x14, actor + 8][(case // 5) % 3]
            discard = route == 'dispatch' and case % 7 == 0
            expected = memory.clone()
            original_call(expected, base, size, actor, point, field, frame,
                          vector, values, returned)
            seen = []

            def coordinate(kind, a0, a1, a2, a3):
                actual_actor, actual_output = pointer(a0), pointer(a2)
                seen.append((kind, a0, a1, a3, actual_actor, actual_output,
                             U32.from_address(actual_actor + 8).value))
                U32.from_address(actual_actor + 8).value = (field - 12) & MASK
                U32.from_address(pointer(field)).value = frame
                ctypes.memmove(actual_output, struct.pack('<3I', *vector), 12)
                return returned ^ MASK

            callback = HOOK(coordinate)
            for address, data in memory.regions.items():
                ctypes.memmove(high_address if address == token else address, bytes(data), len(data))
            configure((U32 * 8)(frame, 0, 0, returned, *values, 0))
            set_hook(callback)
            if route == 'dispatch':
                result = None if discard else ctypes.cast(pointer(output), P32)
                assert dispatch(ENTRY, 2, ctypes.cast(args, P32), result) == 1
                if not discard:
                    expected.put(output, returned)
            else:
                result = (native(pointer(actor), point) if route == 'native'
                          else guest(ctypes.c_int32(actor).value, ctypes.c_int32(point).value))
                assert result & MASK == returned
            assert len(seen) == 1 and seen[0][:4] == (6, actor, point, 0)
            assert seen[0][4] == pointer(actor) and seen[0][5] > MASK
            assert seen[0][6] == old_actor
            assert count() == 1
            assert event(0) == seen[0][5] and (event(1), event(2)) == (0, 0)
            assert [event(i) for i in range(4, 7)] == vector
            for address, data in expected.regions.items():
                actual = high_address if address == token else address
                length = len(data) - 0x100 if address == base else len(data)
                assert ctypes.string_at(actual, length) == bytes(data[:length]), (route, case, hex(address))
    finally:
        set_hook(HOOK())


@pytest.mark.parametrize('field', [0, 4, 8, 12, 28])
def test_PathSetPositionToPoint_original_wrapped_object_words(sandbox, field):
    base, size = sandbox
    memory = State({base: bytearray(size), 0x80000000: bytearray(32)})
    actor, frame = base + 0x100, base + 0x400
    original_call(memory, base, size, actor, MASK, field, frame,
                  [0x80000000, MASK, 1], [1, 2, 3], 0x80000000)
    assert memory.get(actor + 8) == (field - 12) & MASK
    assert memory.get(field) == frame


def test_PathSetPositionToPoint_dispatch_rejects_missing_slots_without_provider(sdk_contract_native):
    dispatch = api(sdk_contract_native, 'sf_recovered_callbacks',
                   [U32, U32, P32, P32], ctypes.c_int32)
    output = U32(0xdeadbeef)
    arguments = (U32 * 2)(0, 0)
    for argc, args in [(0, arguments), (1, arguments), (2, None)]:
        assert dispatch(ENTRY, argc, args, ctypes.byref(output)) == -2
        assert output.value == 0xdeadbeef
