"""Verify the clock caller, not the SDK registration or callback algorithms."""
import ctypes
from functools import lru_cache
import hashlib
import json
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tests")]
from compare_builds import exe_info
from mips_leaf import execute

VERSIONS = ["prototype-1998-11-11", "retail-1.0", "retail-1.1"]
PATHS = ["native_layout", "xport_bridge", "xport_dispatch"]
GB, GS = 0x80110000, 0x8000
STACK_BASE, STACK_SIZE = 0x0F000000, 0x100
ENTRY = 0x800D88FC
HOOK = ctypes.CFUNCTYPE(None, ctypes.c_uint32)
MANIFEST = json.loads((ROOT / "config/recovered_functions.json").read_text())


def api(lib, name, args, result):
    function = getattr(lib, name)
    function.argtypes, function.restype = args, result
    return function


@lru_cache(maxsize=None)
def original(version):
    path = ROOT / "analysis" / version / "extracted/SCUS_942.40"
    if not path.is_file():
        pytest.skip("Local original executable not supplied")
    prototype = version.startswith("prototype")
    image = exe_info(path)
    assert image["sha256"] == MANIFEST["prototype_exe_sha256" if prototype else "retail_exe_sha256"]
    slot = next(row for row in json.loads((ROOT / "config/ps1_matching.json").read_text())["functions"]
                if row["name"] == "EGSDeviceCounterInitSystemClock")
    entry = int(slot["prototype" if prototype else "address"], 16)
    code = image["data"][entry - image["load"]:entry - image["load"] + 52]
    assert len(code) == slot["prototype_size" if prototype else "size"] == 52
    assert hashlib.sha256(code).hexdigest() == slot["prototype_target_sha256" if prototype else "target_sha256"]
    return entry, code, image["gp"], (
        (0x80110214, 0x800D2028, 0x800DDE24) if prototype else
        (0x8011689C, 0x800D87E0, 0x800E4214))


def write(heap, base, globals, address, width, value):
    if base <= address and address + width <= base + len(heap):
        region, offset = heap, address - base
    else:
        assert GB <= address and address + width <= GB + len(globals)
        region, offset = globals, address - GB
    region[offset:offset + width] = value.to_bytes(width, "little")


def registration(heap, base, globals, callback, mutations):
    event = (callback, hashlib.sha256(heap).digest(), hashlib.sha256(globals).digest())
    for address, width, value in mutations:
        write(heap, base, globals, address, width, value)
    return event


def invoke(lib, implementation, result_address):
    if implementation == "native_layout":
        return api(lib, "EGSDeviceCounterInitSystemClock", [], ctypes.c_uint32)()
    if implementation == "xport_bridge":
        return api(lib, "sf_EGSDeviceCounterInitSystemClock", [], ctypes.c_uint32)()
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                    ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    result = ctypes.cast(result_address, ctypes.POINTER(ctypes.c_uint32))
    assert dispatch(ENTRY, 0, None, result) == 1
    return result[0]


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("implementation", PATHS)
def test_clock_original(request, sandbox, psx_globals, version, implementation):
    lib = request.getfixturevalue("prototype_native" if version.startswith("prototype") else "native")
    entry, code, gp, (zero_base, callback, callee) = original(version)
    base, size = sandbox
    assert psx_globals[0] <= GB and GB + GS <= psx_globals[0] + psx_globals[1]
    rng = random.Random("clock caller" + version)
    pattern = bytes(range(256))
    set_hook = api(lib, "sf_test_clock_set_hook", [HOOK], None)
    stack_pointer = STACK_BASE + STACK_SIZE - 16
    for case in range(512):
        heap, globals = bytearray(pattern * (size // 256)), bytearray(pattern * (GS // 256))
        struct.pack_into("<III", globals, zero_base - GB, rng.getrandbits(32),
                         rng.getrandbits(32), rng.getrandbits(32))
        mutations = []
        for bit, address, width in [(1, zero_base, 4), (2, zero_base + 4, 4),
                                    (4, zero_base + 8, 1), (8, zero_base + 9, 1),
                                    (16, base + 0x100, 4), (32, GB + 0x6000, 4)]:
            if case & bit:
                mutations.append((address, width, rng.getrandbits(8 * width)))
        expected_heap, expected_globals = heap.copy(), globals.copy()
        write(expected_heap, base, expected_globals, zero_base, 4, 0)
        write(expected_heap, base, expected_globals, zero_base + 4, 4, 0)
        write(expected_heap, base, expected_globals, zero_base + 8, 1, 0)
        expected_event = registration(expected_heap, base, expected_globals, callback, mutations)
        actual_globals, stack = globals.copy(), bytearray([0xA5] * STACK_SIZE)
        original_events, registers, accesses = [], [], []

        def sdk(args, memory, memory_base):
            original_events.append(registration(memory, memory_base, actual_globals, args[0], mutations))
            return rng.getrandbits(32)  # Ignored incidental SDK return register.

        result, actual_heap = execute(
            code, entry, [], heap.copy(), base, global_pointer=gp,
            stack_pointer=stack_pointer, data_regions={GB: actual_globals, STACK_BASE: stack},
            hooks={callee: sdk}, registers_out=registers, access_log=accesses, max_steps=40)
        assert result == 0 and original_events == [expected_event]
        assert actual_heap == expected_heap and actual_globals == expected_globals
        assert accesses == [
            ("write", stack_pointer - 8, 4), ("write", zero_base, 4),
            ("write", zero_base + 4, 4), ("write", zero_base + 8, 1),
            ("read", stack_pointer - 8, 4)]
        expected_stack = bytearray([0xA5] * STACK_SIZE)
        struct.pack_into("<I", expected_stack, STACK_SIZE - 24, 0x7FFF0000)
        assert stack == expected_stack
        assert registers[16:24] == [0] * 8 and registers[28] == gp and registers[29] == stack_pointer

        ctypes.memmove(base, bytes(heap), size)
        ctypes.memmove(GB, bytes(globals), GS)
        host_events, errors = [], []

        def provider(word):
            try:
                actual = bytearray(ctypes.string_at(base, size))
                state = bytearray(ctypes.string_at(GB, GS))
                host_events.append(registration(actual, base, state, word, mutations))
                ctypes.memmove(base, bytes(actual), size)
                ctypes.memmove(GB, bytes(state), GS)
            except BaseException as error:
                errors.append(repr(error))

        hook = HOOK(provider)
        set_hook(hook)
        result_address = [base + 0x200, zero_base, zero_base + 4, zero_base + 8][case % 4]
        assert invoke(lib, implementation, result_address) == 0
        assert host_events == [expected_event] and not errors
        if implementation == "xport_dispatch":
            write(expected_heap, base, expected_globals, result_address, 4, 0)
        assert ctypes.string_at(base, size) == expected_heap
        assert ctypes.string_at(GB, GS) == expected_globals, (version, implementation, case)
    set_hook(HOOK())


@pytest.mark.parametrize("prototype", [False, True])
def test_clock_dispatch_guards(request, sandbox, psx_globals, prototype):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    original(VERSIONS[0] if prototype else VERSIONS[1])
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                    ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    calls = []
    hook = HOOK(lambda word: calls.append(word))
    set_hook = api(lib, "sf_test_clock_set_hook", [HOOK], None)
    set_hook(hook)
    base, size = sandbox
    heap, globals = bytes([0xA5]) * size, bytes([0x5A]) * GS
    ctypes.memmove(base, heap, size)
    ctypes.memmove(GB, globals, GS)
    assert dispatch(ENTRY, 0, None, None) == -2
    assert not calls and ctypes.string_at(base, size) == heap and ctypes.string_at(GB, GS) == globals
    result, args = ctypes.c_uint32(0xDEADBEEF), (ctypes.c_uint32 * 2)(0xFFFFFFFF, 0x80000000)
    assert dispatch(ENTRY, 2, args, ctypes.byref(result)) == 1 and result.value == 0
    assert calls == [0x800D2028 if prototype else 0x800D87E0]
    set_hook(HOOK())
