"""Whole original callers, opaque consumed-ABI requests, and shared RAM owners."""
import ctypes
import random

import pytest

from mips_leaf import execute
from test_game_control_callers import invoke, original
from test_level_object_matrix import State, high_output_window


MASK = 0xffffffff
EDGES = [0, 1, 0x7fff, 0x8000, 0xffff, 0x10000, 0xffff0001,
         0x7fffffff, 0x80000000, MASK]
HOOK = ctypes.CFUNCTYPE(ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32,
                       ctypes.POINTER(ctypes.c_uint32))
ROOTS = ['DamageDestroyImmediately', 'PlayerJumpCASAnimCB']


def signed_half(value):
    return ctypes.c_int16(value).value & MASK


def slots(build):
    return ((0x8010f660, 0x8010f984, 0x800265fc) if build == 'prototype'
            else (0x80115ccc, 0x80116010, 0x800246c0))


@pytest.fixture(params=['retail', 'prototype'])
def actors(request, native, prototype_native, guest_globals):
    build = request.param
    library = native if build == 'retail' else prototype_native
    library.sf_test_actor_set_hook.argtypes = [HOOK]
    library.sf_test_actor_set_hook.restype = None
    library.sf_recovered_callbacks.argtypes = [ctypes.c_uint32, ctypes.c_uint32,
        ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    library.sf_recovered_callbacks.restype = ctypes.c_int32
    for prefix in ['', 'sf_']:
        function = getattr(library, prefix + ROOTS[0])
        function.argtypes = [ctypes.c_int32, ctypes.c_int32]
        function.restype = ctypes.c_uint32
        function = getattr(library, prefix + ROOTS[1])
        function.argtypes = [ctypes.c_int16] + [ctypes.c_uint32] * 3
        function.restype = ctypes.c_uint32
    yield library, build
    library.sf_test_actor_set_hook(HOOK())


def authored_state(base, size, table, hook, rng):
    regions = {base: bytearray(rng.randbytes(size))}
    for address in [table, hook]:
        page = address & ~255
        regions.setdefault(page, bytearray(rng.randbytes(512)))
    return State(regions)


def compare_host(state, base, size):
    for address, data in state.regions.items():
        assert ctypes.string_at(address, len(data)) == bytes(data)


@pytest.mark.parametrize('name', ROOTS)
@pytest.mark.parametrize('implementation', ['native', 'guest', 'dispatch'])
def test_actor_original_requests_aliasing_and_mutations(actors, sandbox, name, implementation):
    library, build = actors
    executable, entry, code = original(build, name)
    base, size = sandbox
    table, hook_slot, provider = slots(build)
    rng = random.Random((name, build, implementation).__repr__())
    record, state = base + 0x800, base + 0x1000
    is_damage = name == ROOTS[0]
    first = int.from_bytes(code[:4], 'little')
    assert first >> 16 == 0x27bd
    frame_size = -ctypes.c_int16(first & 0xffff).value
    assert 0 < frame_size <= 64
    stack_low, stack_high = base + size - 16 - frame_size, base + size - 16
    for case in range(1024):
        memory = authored_state(base, size, table, hook_slot, rng)
        index = EDGES[case % len(EDGES)] if case % 3 else rng.getrandbits(32)
        selected = index if is_damage else signed_half(index)
        memory.put(table, (record - 76 * selected) & MASK)
        memory.put(record + 0x34, state)
        result = EDGES[(case // 3) % len(EDGES)] if case % 3 else rng.getrandbits(32)
        target = [0, 0x8009abcc, 0x80100370, 0xabcdfedc][case % 4]
        health = [base + 0x1200, hook_slot - 8, state + 0x10,
                  state + 0x1a, record + 0x2c][(case // 4) % 5]
        memory.put(state + 0x18, health)
        memory.put(state + 0x23, case & 255, 1)
        memory.put(hook_slot, target)
        reason = EDGES[(case // 7) % len(EDGES)] if case % 3 else rng.getrandbits(32)
        raw = [reason, index] if is_damage else [index] + [rng.getrandbits(32) for _ in range(3)]
        if not is_damage:
            target = provider
        expected = memory.clone()
        if is_damage:
            expected.put(state + 0x23, expected.get(state + 0x23, 1) | 2, 1)
            expected.put(health + 8, 0xffff, 2)
            arguments = [signed_half(index), signed_half(reason)]
        else:
            arguments = [state, *raw[1:]]
        captured = (expected.get(state + 0x23, 1),
                    expected.get(health + 8, 2), expected.get(hook_slot))
        new_table, new_state, new_hook = [rng.getrandbits(32) for _ in range(3)]
        new_flags, new_health = rng.getrandbits(8), rng.getrandbits(16)

        def mutate(data):
            data.put(state + 0x23, new_flags, 1)
            data.put(health + 8, new_health, 2)
            data.put(record + 0x34, new_state)
            data.put(hook_slot, new_hook)
            data.put(table, new_table)

        if target:
            mutate(expected)
        want = result if target else MASK
        emulated = memory.clone()
        seen = []

        def original_call(words, heap, address):
            assert address == base
            emulated.regions[base] = heap
            seen.append((target, list(words[:len(arguments)]),
                         (emulated.get(state + 0x23, 1), emulated.get(health + 8, 2),
                          emulated.get(hook_slot))))
            mutate(emulated)
            return result

        registers, trace, accesses = [], [], []
        returned, actual = execute(code, entry, raw, emulated.regions[base], base,
            max_steps=64, stack_pointer=base + size - 16, global_pointer=executable['gp'],
            hooks={target: original_call} if target else {},
            data_regions={a: d for a, d in emulated.regions.items() if a != base},
            registers_out=registers, call_trace=trace, access_log=accesses)
        wanted = [(target, arguments, captured)] if target else []
        assert returned == want and seen == wanted
        assert [address for address, _ in trace] == ([target] if target else [])
        assert registers[16:24] == [0] * 8 and registers[28] == executable['gp']
        assert registers[29] == base + size - 16 and registers[30] == 0
        original_expected = bytearray(expected.regions[base])
        original_expected[stack_low-base:stack_high-base] = actual[stack_low-base:stack_high-base]
        assert actual == original_expected
        for address, data in emulated.regions.items():
            if address != base:
                assert data == expected.regions[address]
        if is_damage:
            assert accesses.index(('write', state + 0x23, 1)) < accesses.index(('read', state + 0x18, 4))
            assert accesses.index(('read', hook_slot, 4)) < accesses.index(('write', health + 8, 2))
        else:
            assert not any(event[0] == 'write' and
                           not stack_low <= event[1] < stack_high for event in accesses)
        memory.install()
        seen.clear()

        def host_call(actual_target, argc, words):
            seen.append((actual_target, list(words[:argc]),
                         (ctypes.c_uint8.from_address(state + 0x23).value,
                          ctypes.c_uint16.from_address(health + 8).value,
                          ctypes.c_uint32.from_address(hook_slot).value)))
            ctypes.c_uint8.from_address(state + 0x23).value = new_flags
            ctypes.c_uint16.from_address(health + 8).value = new_health
            ctypes.c_uint32.from_address(record + 0x34).value = new_state
            ctypes.c_uint32.from_address(hook_slot).value = new_hook
            ctypes.c_uint32.from_address(table).value = new_table
            return result

        callback = HOOK(host_call)
        library.sf_test_actor_set_hook(callback)
        assert invoke(library, implementation, name, raw) == want
        assert seen == wanted
        compare_host(expected, base, size)


@pytest.mark.parametrize('name,argc', [(ROOTS[0], 2), (ROOTS[1], 4)])
def test_actor_dispatch_rejects_short_null_and_supports_discard(actors, sandbox, name, argc):
    library, build = actors
    # Production dispatch is keyed by the canonical US address in either build.
    address = 0x8006a2b8 if name == ROOTS[0] else 0x80024c40
    result = ctypes.c_uint32(0xdeadbeef)
    words = (ctypes.c_uint32 * argc)()
    seen = []
    callback = HOOK(lambda target, count, args: seen.append((target, count)) or 0)
    library.sf_test_actor_set_hook(callback)
    for count in range(argc):
        assert library.sf_recovered_callbacks(address, count, words, ctypes.byref(result)) == -argc
        assert library.sf_recovered_callbacks(address, count, None, None) == -argc
    assert library.sf_recovered_callbacks(address, argc, None, ctypes.byref(result)) == -argc
    assert result.value == 0xdeadbeef and seen == []
    table, hook, provider = slots(build)
    base, size = sandbox
    memory = authored_state(base, size, table, hook, random.Random(address))
    memory.put(table, base + 0x800)
    memory.put(base + 0x834, base + 0x1000)
    memory.put(base + 0x1018, base + 0x1200)
    memory.put(hook, 0x8009abcc)
    memory.install()
    assert invoke(library, 'dispatch', name, [0] * argc, discard=True) is None
    assert seen == [(0x8009abcc, 2)] if name == ROOTS[0] else seen == [(provider, 4)]


@pytest.mark.parametrize('name', ROOTS)
@pytest.mark.parametrize('implementation', ['native', 'guest', 'dispatch'])
def test_actor_full_width_host_mappings(actors, name, implementation):
    library, build = actors
    backing, view, actual, token, offset = high_output_window(library)
    assert actual > MASK
    table, hook_slot, provider = slots(build)
    target, result = 0x8009abcc, 0x80000000
    selected, reason = -1, 0x8001
    for result in [0, 0x80000000, MASK]:
        ctypes.memset(ctypes.addressof(view), 0xa5, len(view))
        ctypes.c_uint32.from_address(table).value = (token + 64 - 76 * selected) & MASK
        ctypes.c_uint32.from_address(actual + 64 + 0x34).value = token + 128
        ctypes.c_uint32.from_address(actual + 128 + 0x18).value = token + 192
        ctypes.c_uint32.from_address(hook_slot).value = target
        initial = bytearray(view)
        expected = bytearray(initial)
        seen = []
        if name == ROOTS[0]:
            expected[offset + 128 + 0x23] |= 2
            expected[offset + 192 + 8:offset + 192 + 10] = b'\xff\xff'
            raw, words, called = [reason, MASK], [MASK, 0xffff8001], target
        else:
            raw, words, called = [MASK, 0x80000000, MASK, 0], [token + 128, 0x80000000, MASK, 0], provider

        def host_call(actual_target, argc, arguments):
            seen.append((actual_target, list(arguments[:argc]), bytes(view)))
            return result

        callback = HOOK(host_call)
        library.sf_test_actor_set_hook(callback)
        assert invoke(library, implementation, name, raw) == result
        assert seen == [(called, words, bytes(expected))]
        assert bytes(view) == bytes(expected)
