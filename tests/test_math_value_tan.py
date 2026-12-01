"""Whole caller contracts, not implementations of sine/cosine/division."""
import ctypes
import hashlib
import random
import struct

import pytest

from test_device_sdk_wrappers import GB, GS, SB, SS, PATHS, VERSIONS, api, original
from mips_leaf import execute

UNARY = ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_int32)
DIVIDE = ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_int32, ctypes.c_uint32)


def invoke(lib, path, value, output, result):
    if path == "xport_dispatch":
        args = (ctypes.c_uint32 * 2)(value, output)
        destination = ctypes.cast(result, ctypes.POINTER(ctypes.c_uint32))
        dispatch = api(lib, "sf_recovered_callbacks",
                       [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
        assert dispatch(0x800D9464, 2, args, destination) == 1
        return destination[0]
    if path == "native_layout":
        function = api(lib, "EGSMath_ValueTan",
                       [ctypes.c_int32, ctypes.POINTER(ctypes.c_int32)], ctypes.c_uint32)
        return function(ctypes.c_int32(value).value, ctypes.cast(output, ctypes.POINTER(ctypes.c_int32)))
    return api(lib, "sf_EGSMath_ValueTan", [ctypes.c_int32, ctypes.c_uint32],
               ctypes.c_uint32)(ctypes.c_int32(value).value, output)


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
def test_tangent_original(request, sandbox, psx_globals, version, path):
    lib = request.getfixturevalue("prototype_native" if version.startswith("prototype") else "native")
    entry, code, gp = original(version, "EGSMath_ValueTan")
    callees = ((0x800E3FF4, 0x800E40C4, 0x800C1E54) if version.startswith("prototype")
               else (0x800EA3A4, 0x800EA474, 0x800C6D90))
    base, size = sandbox
    rng = random.Random("fullword tangent caller " + version)
    set_hooks = api(lib, "sf_test_tan_set_hooks", [UNARY, UNARY, DIVIDE], None)
    sp = SB + SS - 16
    for case in range(256):
        heap, globals = bytearray(rng.randbytes(size)), bytearray(rng.randbytes(GS))
        words = [0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, rng.getrandbits(32)]
        value, sine, cosine, quotient = (words[case % 6], words[case // 6 % 6],
                                         words[case // 3 % 6], words[case // 11 % 6])
        output = [base + 0x100, GB + 0x200, base + size - 4, GB + GS - 4][case % 4]
        result_address = [output, base + 0x100, GB + 0x200, base + 0x300][case // 4 % 4]
        mutations = [(base + 0x100, rng.getrandbits(32)), (GB + 0x200, rng.getrandbits(32)),
                     (output, rng.getrandbits(32))]

        def dependency(events, memory, state, index, arguments):
            events.append((index, arguments, hashlib.sha256(memory).digest(), hashlib.sha256(state).digest()))
            address, word = mutations[index]
            region, offset = (memory, address - base) if base <= address < base + size else (state, address - GB)
            struct.pack_into("<I", region, offset, word)
            return (sine, cosine, quotient)[index]

        expected_heap, expected_globals, events = heap.copy(), globals.copy(), []
        dependency(events, expected_heap, expected_globals, 0, (value,))
        dependency(events, expected_heap, expected_globals, 1, (value,))
        if cosine:
            dependency(events, expected_heap, expected_globals, 2, (sine, cosine))
        expected_result, expected_output = (0, quotient) if cosine else (7, 0)
        region, offset = ((expected_heap, output - base) if base <= output < base + size
                          else (expected_globals, output - GB))
        struct.pack_into("<I", region, offset, expected_output)
        actual_globals, actual_events, accesses, registers = globals.copy(), [], [], []
        stack = bytearray([0xA5] * SS)
        hooks = {
            callees[0]: lambda args, mem, b: dependency(actual_events, mem, actual_globals, 0, tuple(args[:1])),
            callees[1]: lambda args, mem, b: dependency(actual_events, mem, actual_globals, 1, tuple(args[:1])),
            callees[2]: lambda args, mem, b: dependency(actual_events, mem, actual_globals, 2, tuple(args[:2])),
        }
        result, memory = execute(code, entry, [value, output], heap.copy(), base, global_pointer=gp,
                                 stack_pointer=sp, data_regions={GB: actual_globals, SB: stack},
                                 hooks=hooks, access_log=accesses, registers_out=registers, max_steps=64)
        assert result == expected_result and actual_events == events
        assert memory == expected_heap and actual_globals == expected_globals
        assert accesses == [("write", sp - 16, 4), ("write", sp - 12, 4), ("write", sp - 8, 4),
                            ("write", output, 4), ("read", sp - 8, 4), ("read", sp - 12, 4),
                            ("read", sp - 16, 4)]
        expected_stack = bytearray([0xA5] * SS)
        struct.pack_into("<III", expected_stack, SS - 32, 0, 0, 0x7FFF0000)
        assert stack == expected_stack
        assert registers[16:24] == [0] * 8 and registers[28] == gp and registers[29] == sp
        ctypes.memmove(base, bytes(heap), size)
        ctypes.memmove(GB, bytes(globals), GS)
        host_events, errors = [], []

        def provider(index, arguments):
            try:
                memory, state = bytearray(ctypes.string_at(base, size)), bytearray(ctypes.string_at(GB, GS))
                word = dependency(host_events, memory, state, index, tuple(a & 0xFFFFFFFF for a in arguments))
                ctypes.memmove(base, bytes(memory), size)
                ctypes.memmove(GB, bytes(state), GS)
                return ctypes.c_int32(word).value
            except BaseException as error:
                errors.append(repr(error))
                return 0

        sine_hook = UNARY(lambda word: provider(0, (word,)))
        cosine_hook = UNARY(lambda word: provider(1, (word,)))
        divide_hook = DIVIDE(lambda first, second: provider(2, (first, second)))
        set_hooks(sine_hook, cosine_hook, divide_hook)
        assert invoke(lib, path, value, output, result_address) == expected_result
        assert not errors and host_events == events
        if path == "xport_dispatch":
            region, offset = ((expected_heap, result_address - base) if base <= result_address < base + size
                              else (expected_globals, result_address - GB))
            struct.pack_into("<I", region, offset, expected_result)
        assert ctypes.string_at(base, size) == expected_heap
        assert ctypes.string_at(GB, GS) == expected_globals
    set_hooks(UNARY(), UNARY(), DIVIDE())


@pytest.mark.parametrize("prototype", [False, True])
def test_tangent_dispatch_guards(request, sandbox, prototype):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                    ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    base, size = sandbox
    initial = bytes([0xA5]) * size
    ctypes.memmove(base, initial, size)
    result, args = ctypes.c_uint32(0xDEADBEEF), (ctypes.c_uint32 * 2)(0x80000000, base)
    for count, values, destination in [(0, None, ctypes.byref(result)), (1, args, ctypes.byref(result)),
                                        (2, None, ctypes.byref(result)), (2, args, None)]:
        assert dispatch(0x800D9464, count, values, destination) == -2
    assert result.value == 0xDEADBEEF and ctypes.string_at(base, size) == initial
