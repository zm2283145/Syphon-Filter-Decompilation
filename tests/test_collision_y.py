"""Retail effects, genuine native graphs and retained guest scratch transport."""
import ctypes
import mmap
import random
import struct

import pytest

from mips_leaf import execute
from test_game_control_callers import original
from test_sdk_frames import api

U32, I32, P = ctypes.c_uint32, ctypes.c_int32, ctypes.c_void_p
ENTRY, BASE, SIZE = 0x80087FE4, 0x80100000, 0x40000
SOURCE, MODEL, NODES = 0x80130000, 0x80130040, 0x80130100
VALUES, COUNT, CACHE = 0x80132000, 0x8011613C, 0x80121098
VALUE_COUNT, NATIVE_VALUES = 416, 0x1000
MASK = 0xffffffff


class Source(ctypes.Structure):
    _fields_ = [('unknown', U32 * 2), ('model', P)]


class Model(ctypes.Structure):
    _fields_ = [('unknown', U32 * 10), ('first', P)]


class Node(ctypes.Structure):
    _fields_ = [('previous', P), ('next', P), ('member_count', I32),
                ('byte_data', P), ('value', P),
                ('inline_xyz', ctypes.c_uint16 * 3), ('flags', ctypes.c_uint16)]


def word(memory, address):
    return struct.unpack_from('<I', memory, address - BASE)[0]


def put_word(memory, address, value):
    struct.pack_into('<I', memory, address - BASE, value & MASK)


def pointer(index):
    return VALUES + index * 16 if index is not None else 0


def value_id(address):
    if not address:
        return None
    assert VALUES <= address < VALUES + VALUE_COUNT * 16
    assert (address - VALUES) % 16 == 0
    return (address - VALUES) // 16


def scenario(case):
    rng = random.Random(0x87fe4000 + case)
    mode = [0, 1, 2, 255, 0x101, 0x100, MASK, 0xffff0101][case % 8]
    count = [0, 1, 2, 398, 399, 400][case % 6]
    if mode & 255 == 1 and case % 5 == 0:
        count = -1
    cached = [i if i < max(count, 0) else
              (None if i % 3 == 0 else rng.randrange(VALUE_COUNT))
              for i in range(400)]
    if mode & 255 == 1 and count > 3 and case % 3 == 0:
        cached[2] = cached[1]
    nodes = []
    for _ in range([0, 1, 2, 4][case % 4]):
        members = [rng.randrange(VALUE_COUNT) for _ in range(5)]
        nodes.append((rng.choice([-1, 0, 1, 2, 5]), members,
                      rng.choice(members) if case % 2 else rng.randrange(VALUE_COUNT)))
    if case % 16 == 0:
        count, cached = 399, list(range(400))
        nodes = [(2, [399, 400, 0, 0, 0], 401),
                 (2, [0, 400, 0, 0, 0], 402)]
    elif case % 16 == 2:
        count, cached = 0, [None] * 400
        nodes = [(3, [0, 0, 400, 0, 0], 400),
                 (3, [400, 401, 0, 0, 0], 401)]
    memory = bytearray([0xa5] * SIZE)
    put_word(memory, SOURCE + 8, MODEL)
    put_word(memory, MODEL + 40, NODES if nodes else 0)
    put_word(memory, COUNT, count)
    for i, index in enumerate(cached):
        put_word(memory, CACHE + 4 * i, pointer(index))
    for i, (member_count, members, primary) in enumerate(nodes):
        address = NODES + i * 0x100
        put_word(memory, address, address - 0x100 if i else 0)
        put_word(memory, address + 4, address + 0x100 if i + 1 < len(nodes) else 0)
        put_word(memory, address + 8, member_count)
        put_word(memory, address + 12, VALUES + 8)
        put_word(memory, address + 16, pointer(primary))
        for j, index in enumerate(members):
            put_word(memory, address + 28 + j * 4, pointer(index))
    for i in range(VALUE_COUNT):
        y = ([0, 1, 0x7fff, 0x8000, 0xffff][i % 5]
             if i < 10 else rng.getrandbits(16))
        struct.pack_into('<HHIII', memory, VALUES - BASE + 16 * i,
                         i ^ 0xa5a5, y, rng.getrandbits(32),
                         rng.getrandbits(32), rng.getrandbits(32))
    return memory, mode, count, cached, nodes


def retained_scratch(memory, mode, count, cached, nodes):
    values = [struct.unpack_from('<H', memory, VALUES - BASE + i * 16 + 2)[0]
              for i in range(VALUE_COUNT)]
    active = list(cached[:max(count, 0)])

    def flip(index):
        result = -values[index]
        values[index] = result & 0xffff
        return result & MASK

    result = 1
    if mode & 255 == 1:
        for index in active:
            flip(index)
        result = 0 if count > 0 else 1
    for member_count, members, primary in nodes:
        if mode & 255 != 1:
            for index in members[:max(member_count, 0)]:
                if index not in active:
                    result = len(active) + 1
                    if len(active) >= 400:
                        return result
                    active.append(index)
                    flip(index)
        result = flip(primary)
    return result


def setup_native(library, address, memory, count, cached, nodes):
    assert address > MASK
    assert Node.value.offset == 32 and ctypes.sizeof(Node) == 48
    ctypes.memset(address, 0xcd, 0x4000)
    native_value = lambda i: address + NATIVE_VALUES + i * 16
    source = Source.from_address(address)
    model = Model.from_address(address + 0x40)
    source.model = ctypes.addressof(model)
    model.first = address + 0x100 if nodes else None
    for i, (member_count, members, primary) in enumerate(nodes):
        at = address + 0x100 + i * 0x100
        node = Node.from_address(at)
        node.previous = at - 0x100 if i else None
        node.next = at + 0x100 if i + 1 < len(nodes) else None
        node.member_count = member_count
        node.byte_data = native_value(0) + 8
        node.value = native_value(primary)
        table = (P * 5).from_address(at + ctypes.sizeof(Node))
        for j, index in enumerate(members):
            table[j] = native_value(index)
    for i in range(VALUE_COUNT):
        ctypes.memmove(native_value(i),
                       bytes(memory[VALUES - BASE + i * 16:VALUES - BASE + i * 16 + 16]), 16)
    counter = I32.in_dll(library, 'SfNegatedYCount')
    cache = (P * 400).in_dll(library, 'SfNegatedYValues')
    assert ctypes.addressof(counter) > MASK and ctypes.addressof(cache) > MASK
    counter.value = count
    for i, index in enumerate(cached):
        cache[i] = native_value(index) if index is not None else None
    return counter, cache


@pytest.mark.parametrize('route', ['native', 'guest', 'dispatch', 'discard'])
def test_CollisionNegateYValues_whole_retail_graph(native, guest_globals, route):
    image, entry, code = original('retail', 'CollisionNegateYValues')
    function = api(native, 'CollisionNegateYValues', [P, ctypes.c_uint8], None)
    guest = api(native, 'sf_CollisionNegateYValues', [U32, U32], I32)
    dispatch = api(native, 'sf_recovered_callbacks',
                   [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], I32)
    saved_count = I32.in_dll(native, 'SfNegatedYCount').value
    saved_cache = list((P * 400).in_dll(native, 'SfNegatedYValues'))
    try:
        with mmap.mmap(-1, 0x4000) as backing:
            address = ctypes.addressof(ctypes.c_char.from_buffer(backing))
            for case in range(128):
                initial, mode, count, cached, nodes = scenario(case)
                put_word(initial, BASE + 0x20, SOURCE)
                put_word(initial, BASE + 0x24, mode)
                expected = bytearray(initial)
                scratch = bytearray([0x6b] * 0x400)
                calls, registers = [], []
                execute(code, entry, [SOURCE, mode], expected, BASE,
                        global_pointer=image['gp'], data_regions={0x1f800000: scratch},
                        stack_pointer=0x1f8003e0, call_trace=calls,
                        registers_out=registers, max_steps=200000)
                assert calls == [] and registers[16:24] == [0] * 8
                assert registers[28] == image['gp'] and registers[29] == 0x1f8003e0
                assert registers[30] == 0 and scratch == bytes([0x6b]) * 0x400
                authored = retained_scratch(initial, mode, count, cached, nodes)
                counter, cache = setup_native(native, address, initial, count, cached, nodes)
                ctypes.memmove(BASE, bytes(initial), SIZE)
                before, old_cache = ctypes.string_at(address, 0x4000), list(cache)
                if route == 'native':
                    function(address, mode)
                elif route == 'guest':
                    assert guest(SOURCE, mode) & MASK == authored
                else:
                    output = [BASE + 0x80, COUNT, CACHE + 399 * 4, BASE + 0x20][case % 4]
                    assert dispatch(ENTRY, 2, ctypes.cast(BASE + 0x20, ctypes.POINTER(U32)),
                                    None if route == 'discard' else
                                    ctypes.cast(output, ctypes.POINTER(U32))) == 1
                    if route != 'discard':
                        put_word(expected, output, authored)
                if route == 'native':
                    assert ctypes.string_at(BASE, SIZE) == bytes(initial)
                    assert counter.value == struct.unpack_from('<i', expected, COUNT - BASE)[0]
                    for i, value in enumerate(cache):
                        index = value_id(word(expected, CACHE + i * 4))
                        assert value == (address + NATIVE_VALUES + index * 16
                                         if index is not None else None)
                    wanted = bytearray(before)
                    for i in range(VALUE_COUNT):
                        offset = VALUES - BASE + i * 16 + 2
                        wanted[NATIVE_VALUES + i * 16 + 2:NATIVE_VALUES + i * 16 + 4] = expected[offset:offset + 2]
                    assert ctypes.string_at(address, 0x4000) == wanted
                else:
                    assert ctypes.string_at(BASE, SIZE) == expected
                    assert ctypes.string_at(address, 0x4000) == before
                    assert counter.value == count and list(cache) == old_cache
    finally:
        I32.in_dll(native, 'SfNegatedYCount').value = saved_count
        (P * 400).in_dll(native, 'SfNegatedYValues')[:] = saved_cache


def test_CollisionNegateYValues_dispatch_missing_arguments(native):
    dispatch = api(native, 'sf_recovered_callbacks',
                   [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], I32)
    result, arguments = U32(0xdeadbeef), (U32 * 2)(0, 0)
    for count, pointer in [(0, arguments), (1, arguments), (2, None)]:
        assert dispatch(ENTRY, count, pointer, ctypes.byref(result)) == -2
        assert result.value == 0xdeadbeef
