"""Complete original callers with real list callees, models and authored RAM."""
import ctypes
import hashlib
import json
from pathlib import Path
import random
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tests")]
from compare_builds import exe_info
from list_model import Memory, clone, model as add_model
from mips_leaf import execute
from remove_model import model as remove_model

MANIFEST = json.loads((ROOT / "config/recovered_functions.json").read_text())
SLOTS = {row["name"]: row for row in json.loads((ROOT / "config/ps1_matching.json").read_text())["functions"]}
VERSIONS = ["prototype-1998-11-11", "retail-1.0", "retail-1.1"]
NAMES = ["EGSDisplayPointSourceOn", "EGSDisplayPointSourceOff"]
PATHS = ["native_layout", "xport_bridge", "xport_dispatch"]
GB, GS = 0x80100000, 0x20000
STACK, STACK_SIZE = 0x0F000000, 0x100
U32 = ctypes.c_uint32


def api(lib, name, args=(), result=U32):
    function = getattr(lib, name)
    function.argtypes, function.restype = list(args), result
    return function


def original(version, name):
    path = ROOT / "analysis" / version / "extracted/SCUS_942.40"
    if not path.is_file():
        pytest.skip("Local original executable not supplied")
    image = exe_info(path)
    prototype = version.startswith("prototype")
    assert image["sha256"] == MANIFEST["prototype_exe_sha256" if prototype else "retail_exe_sha256"]
    row = SLOTS[name]
    entry = int(row["prototype" if prototype else "address"], 0)
    size = row.get("prototype_size", row["size"]) if prototype else row["size"]
    code = image["data"][entry - image["load"]:entry - image["load"] + size]
    assert hashlib.sha256(code).hexdigest() == row["prototype_target_sha256" if prototype else "target_sha256"]
    return image, entry, code


def setup(base, size, state, head, case, prototype, name, rng):
    ram = bytearray(rng.randbytes(0x100))
    buffers = {base: bytearray(rng.randbytes(size)), GB: bytearray(rng.randbytes(GS)),
               0: ram, 0x80000000: ram}
    memory = Memory(buffers)
    nodes = [GB + 0x18000 + index * 0x20 for index in range(4)]
    for index, node in enumerate(nodes):
        memory.write(node, rng.getrandbits(32))
        memory.write(node + 4, nodes[0] if index == 1 else 0)
        memory.write(node + 8, nodes[index + 1] if index in [0, 2] else 0)
    memory.write(head, nodes[0] if case % 4 else 0)
    memory.write(state, 0 if not prototype and case % 7 == 0 else nodes[2])
    memory.write(state + 4, [0, 1, 0x7FFF, 0xFFFE, 0xFFFF][case % 5], 2)
    slots = [base + 0x100, GB + 0x1000, head, state - 4, state,
             state + 4, nodes[2], nodes[2] + 4, 0x80000010]
    slot = slots[(case // 5) % len(slots)]
    node = [0, nodes[0], 0, nodes[1], nodes[0] if prototype else 0x7FFFFFFF][case % 5]
    frame = [0, 1, 0xFFFFFFFF, 0x80000000, rng.getrandbits(32)][case % 5]
    if slot == state - 4:
        frame = nodes[2]
    if slot == nodes[2] + 4:
        frame = nodes[3] if frame else 0
    if prototype and name.endswith("On") and slot == state:
        node = nodes[2]  # Keep the unreconstructed assertion outside this caller test.
    memory.write(slot, node)
    memory.write(slot + 4, frame)
    return buffers, slot


def model(buffers, state, head, slot, prototype, name):
    memory, log, calls = Memory(buffers), [], []

    def read(address):
        log.append(("read", address, 4))
        return memory.read(address)

    def write(address, value):
        log.append(("write", address, 4))
        memory.write(address, value)

    node = read(slot)
    if name.endswith("On"):
        if node or not read(slot + 4):
            return 0, log, calls
        assert not prototype or memory.read(state) != 0
        calls.append((head, slot))
        node, accesses = add_model(memory, state, head, slot, prototype, None)
        log.extend(accesses)
        write(slot, node)
    else:
        if not node:
            return 0, log, calls
        calls.append((head, node))
        _, accesses, _ = remove_model(memory, state, head, node, prototype, 0xDEADBEEF)
        log.extend(accesses)
        write(slot, 0)
    return 1, log, calls


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("name", NAMES)
@pytest.mark.parametrize("implementation", PATHS)
def test_point_source_original(request, sandbox, psx_globals, version, name, implementation):
    image, entry, code = original(version, name)
    prototype, native = version.startswith("prototype"), implementation == "native_layout"
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    state, head = (0x8010FF38, 0x8010FDD0) if prototype else (0x801165F8, 0x80116478)
    callee_name = "EGSListAdd" if name.endswith("On") else "EGSListRemove"
    _, callee, callee_code = original(version, callee_name)
    base, size = sandbox
    native_region = api(lib, "sf_test_list_state_address", result=ctypes.c_size_t)() - 0x40
    api(lib, "sf_test_list_set_assert_hook", [ctypes.c_void_p], None)(None)
    rng = random.Random("point source " + version + name)
    failed_adds = calls_seen = rejects = 0
    for case in range(256):
        initial, slot = setup(base, size, state, head, case, prototype, name, rng)
        expected = clone(initial)
        returned, expected_accesses, expected_calls = model(expected, state, head, slot, prototype, name)
        actual = clone(initial)
        stack = bytearray([0xA5] * STACK_SIZE)
        accesses, calls, registers = [], [], []
        result, _ = execute(code, entry, [slot], actual[base], base,
            data_regions={**{a: data for a, data in actual.items() if a != base}, STACK: stack},
            code_regions={callee: callee_code}, stack_pointer=STACK + 0xF0,
            global_pointer=image["gp"], max_steps=512, access_log=accesses,
            call_trace=calls, registers_out=registers)
        detail = version, name, implementation, case, hex(slot)
        assert result == returned and actual == expected, detail
        assert [(a, tuple(args[:2])) for a, args in calls] == [(callee, values) for values in expected_calls], detail
        assert [x for x in accesses if not STACK <= x[1] < STACK + STACK_SIZE] == expected_accesses, detail
        assert registers[16:24] == [0] * 8 and registers[28] == image["gp"] and registers[29] == STACK + 0xF0, detail
        frame = 56 if prototype and name.endswith("On") and calls else 24
        assert stack[:0xF0 - frame] == bytes([0xA5]) * (0xF0 - frame) and stack[0xF0:] == bytes([0xA5]) * 16
        for address, data in initial.items():
            if address:
                ctypes.memmove(address, bytes(data), len(data))
        if native:
            ctypes.memmove(native_region, bytes(initial[GB][state - 0x40 - GB:state + 0xC0 - GB]), 0x100)
        if implementation == "xport_dispatch":
            result_address = [base + 0x200, slot, slot + 4, head, state, state + 4][case % 6]
            arguments = (U32 * 1)(slot)
            output = ctypes.cast(result_address, ctypes.POINTER(U32))
            assert api(lib, "sf_recovered_callbacks", [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)],
                       ctypes.c_int32)(int(SLOTS[name]["address"], 0), 1, arguments, output) == 1
            observed = output[0]
            Memory(expected).write(result_address, returned)
        else:
            observed = api(lib, ("" if native else "sf_") + name, [U32])(slot)
        assert observed == returned and api(lib, "sf_test_list_assert_errors")() == 0, detail
        assert ctypes.string_at(base, size) == expected[base], detail
        globals = bytearray(ctypes.string_at(GB, GS))
        if native:
            globals[state - 0x40 - GB:state + 0xC0 - GB] = ctypes.string_at(native_region, 0x100)
        assert globals == expected[GB] and ctypes.string_at(0x80000000, 0x100) == expected[0], detail
        calls_seen += bool(expected_calls)
        rejects += not returned
        failed_adds += bool(name.endswith("On") and expected_calls and Memory(actual).read(slot) == 0)
    assert calls_seen and rejects
    if name.endswith("On") and not prototype:
        assert failed_adds


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("name", NAMES)
def test_point_source_dispatch_guards(request, sandbox, psx_globals, prototype, name):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    original(VERSIONS[0] if prototype else VERSIONS[1], name)
    base, size = sandbox
    before = bytes([0xA5]) * size
    ctypes.memmove(base, before, size)
    arguments, result = (U32 * 1)(base + 0x100), U32(0xDEADBEEF)
    dispatch = api(lib, "sf_recovered_callbacks",
        [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], ctypes.c_int32)
    for count, args, output in [(0, arguments, ctypes.byref(result)), (1, None, ctypes.byref(result)),
                                 (1, arguments, None)]:
        assert dispatch(int(SLOTS[name]["address"], 0), count, args, output) == -1
        assert result.value == 0xDEADBEEF and ctypes.string_at(base, size) == before
