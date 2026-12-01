"""Caller proofs only: SDK data contents, algorithms and runtime are not recovered."""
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
GB, GS = 0x80120000, 0x10000
SB, SS = 0x0F000000, 0x100
INIT = ctypes.CFUNCTYPE(ctypes.c_int32)
CONTROL = ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_uint8, ctypes.c_int32, ctypes.c_int32)
MANIFEST = json.loads((ROOT / "config/recovered_functions.json").read_text())


def api(lib, name, args, result):
    function = getattr(lib, name)
    function.argtypes, function.restype = args, result
    return function


@lru_cache(maxsize=None)
def original(version, name):
    path = ROOT / "analysis" / version / "extracted/SCUS_942.40"
    if not path.is_file():
        pytest.skip("Local original executable not supplied")
    image = exe_info(path)
    prototype = version.startswith("prototype")
    assert image["sha256"] == MANIFEST["prototype_exe_sha256" if prototype else "retail_exe_sha256"]
    row = next(r for r in json.loads((ROOT / "config/ps1_matching.json").read_text())["functions"]
               if r["name"] == name)
    entry = int(row["prototype" if prototype else "address"], 16)
    size = row["prototype_size" if prototype else "size"]
    code = image["data"][entry - image["load"]:entry - image["load"] + size]
    assert len(code) == size
    assert hashlib.sha256(code).hexdigest() == row["prototype_target_sha256" if prototype else "target_sha256"]
    return entry, code, image["gp"]


def invoke(lib, path, name, args, result):
    if path == "xport_dispatch":
        entry = 0x800D8B38 if name.endswith("Environment") else 0x800D8B4C
        words = (ctypes.c_uint32 * len(args))(*args) if args else None
        output = ctypes.cast(result, ctypes.POINTER(ctypes.c_uint32))
        dispatch = api(lib, "sf_recovered_callbacks",
                       [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
        assert dispatch(entry, len(args), words, output) == 1
        return output[0]
    function = name if path == "native_layout" else "sf_" + name
    types = [ctypes.POINTER(ctypes.c_uint32)] if path == "native_layout" and args else [ctypes.c_uint32] * len(args)
    values = [ctypes.cast(args[0], ctypes.POINTER(ctypes.c_uint32))] if types and path == "native_layout" else args
    return api(lib, function, types, ctypes.c_uint32)(*values)


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
def test_drawing_environment_original(request, sandbox, psx_globals, version, path):
    lib = request.getfixturevalue("prototype_native" if version.startswith("prototype") else "native")
    name = "EGSDeviceGraphicsGetDrawingEnvironment"
    entry, code, gp = original(version, name)
    environment = 0x8012F1E0 if version.startswith("prototype") else 0x8012F038
    base, size = sandbox
    rng = random.Random("SDK address only " + version)
    for case in range(256):
        heap, globals = bytearray(rng.randbytes(size)), bytearray(rng.randbytes(GS))
        output = [base + 0x100, environment, environment + 4, GB + 0xFFFC][case % 4]
        result_address = [output, base + 0x200, environment, environment + 4][case // 4 % 4]
        expected_heap, expected_globals = heap.copy(), globals.copy()
        region, offset = (expected_heap, output - base) if base <= output < base + size else (expected_globals, output - GB)
        struct.pack_into("<I", region, offset, environment)
        actual_globals, accesses, registers = globals.copy(), [], []
        result, memory = execute(code, entry, [output], heap.copy(), base, global_pointer=gp,
                                 data_regions={GB: actual_globals}, access_log=accesses,
                                 registers_out=registers, max_steps=12)
        assert result == 0 and memory == expected_heap and actual_globals == expected_globals
        assert accesses == [("write", output, 4)]
        assert registers[28] == gp
        ctypes.memmove(base, bytes(heap), size)
        ctypes.memmove(GB, bytes(globals), GS)
        assert invoke(lib, path, name, [output], result_address) == 0
        if path == "xport_dispatch":
            region, offset = ((expected_heap, result_address - base) if base <= result_address < base + size
                              else (expected_globals, result_address - GB))
            struct.pack_into("<I", region, offset, 0)
        assert ctypes.string_at(base, size) == expected_heap
        assert ctypes.string_at(GB, GS) == expected_globals


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
def test_cd_initializer_original(request, sandbox, psx_globals, version, path):
    lib = request.getfixturevalue("prototype_native" if version.startswith("prototype") else "native")
    entry, code, gp = original(version, "EGSDeviceCdInit")
    callees = (0x800E6EA4, 0x800E71B0) if version.startswith("prototype") else (0x800ED2B4, 0x800ED5C0)
    base, size = sandbox
    rng = random.Random("opaque SDK requests " + version)
    set_hooks = api(lib, "sf_test_device_set_hooks", [INIT, CONTROL], None)
    sp = SB + SS - 16
    for case in range(256):
        heap, globals = bytearray(rng.randbytes(size)), bytearray(rng.randbytes(GS))
        returns = [0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, rng.getrandbits(32)]
        init_return, control_return = returns[case % 6], returns[case // 6 % 6]
        mutations = [(base + 0x100, rng.getrandbits(32)), (GB + 0x200, rng.getrandbits(32))]

        def dependency(events, memory, state, index, arguments):
            events.append((index, arguments, hashlib.sha256(memory).digest(), hashlib.sha256(state).digest()))
            address, value = mutations[index]
            region, offset = (memory, address - base) if address >= base and address < base + size else (state, address - GB)
            struct.pack_into("<I", region, offset, value)
            return (init_return, control_return)[index]

        expected_heap, expected_globals, events = heap.copy(), globals.copy(), []
        dependency(events, expected_heap, expected_globals, 0, ())
        dependency(events, expected_heap, expected_globals, 1, (14, 128, 0))
        actual_globals, actual_events, accesses, registers = globals.copy(), [], [], []
        stack = bytearray([0xA5] * SS)
        hooks = {
            callees[0]: lambda args, mem, b: dependency(actual_events, mem, actual_globals, 0, ()),
            callees[1]: lambda args, mem, b: dependency(actual_events, mem, actual_globals, 1, tuple(args[:3])),
        }
        result, memory = execute(code, entry, [], heap.copy(), base, global_pointer=gp,
                                 stack_pointer=sp, data_regions={GB: actual_globals, SB: stack},
                                 hooks=hooks, access_log=accesses, registers_out=registers, max_steps=30)
        assert result == 0 and actual_events == events
        assert memory == expected_heap and actual_globals == expected_globals
        assert accesses == [("write", sp - 8, 4), ("read", sp - 8, 4)]
        expected_stack = bytearray([0xA5] * SS)
        struct.pack_into("<I", expected_stack, SS - 24, 0x7FFF0000)
        assert stack == expected_stack
        assert registers[16:24] == [0] * 8 and registers[28] == gp and registers[29] == sp
        ctypes.memmove(base, bytes(heap), size)
        ctypes.memmove(GB, bytes(globals), GS)
        host_events, errors = [], []

        def provider(index, arguments):
            try:
                memory, state = bytearray(ctypes.string_at(base, size)), bytearray(ctypes.string_at(GB, GS))
                value = dependency(host_events, memory, state, index, arguments)
                ctypes.memmove(base, bytes(memory), size)
                ctypes.memmove(GB, bytes(state), GS)
                return ctypes.c_int32(value).value
            except BaseException as error:
                errors.append(repr(error))
                return 0

        init = INIT(lambda: provider(0, ()))
        control = CONTROL(lambda command, parameter, result: provider(1, (command, parameter, result)))
        set_hooks(init, control)
        result_address = [base + 0x100, GB + 0x200, base + 0x300][case % 3]
        assert invoke(lib, path, "EGSDeviceCdInit", [], result_address) == 0
        assert not errors and host_events == events
        if path == "xport_dispatch":
            region, offset = ((expected_heap, result_address - base) if base <= result_address < base + size
                              else (expected_globals, result_address - GB))
            struct.pack_into("<I", region, offset, 0)
        assert ctypes.string_at(base, size) == expected_heap
        assert ctypes.string_at(GB, GS) == expected_globals
    set_hooks(INIT(), CONTROL())


@pytest.mark.parametrize("prototype", [False, True])
def test_sdk_wrapper_dispatch_guards(request, sandbox, psx_globals, prototype):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                    ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    calls = []
    init, control = INIT(lambda: calls.append("init") or 0), CONTROL(lambda *args: calls.append(args) or 0)
    set_hooks = api(lib, "sf_test_device_set_hooks", [INIT, CONTROL], None)
    set_hooks(init, control)
    base, size = sandbox
    heap, globals = bytes([0xA5]) * size, bytes([0x5A]) * GS
    ctypes.memmove(base, heap, size)
    ctypes.memmove(GB, globals, GS)
    result, words = ctypes.c_uint32(0xDEADBEEF), (ctypes.c_uint32 * 2)(base, 0xFFFFFFFF)
    for count, args, output in [(0, None, ctypes.byref(result)), (1, None, ctypes.byref(result)), (1, words, None)]:
        assert dispatch(0x800D8B38, count, args, output) == -1
    assert dispatch(0x800D8B4C, 0, None, None) == -2
    assert result.value == 0xDEADBEEF and not calls
    assert ctypes.string_at(base, size) == heap and ctypes.string_at(GB, GS) == globals
    assert dispatch(0x800D8B4C, 2, words, ctypes.byref(result)) == 1 and result.value == 0
    assert calls == ["init", (14, 128, 0)]
    set_hooks(INIT(), CONTROL())
