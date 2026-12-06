"""Whole SDK leaf/effect comparisons; legacy result is not original V0 evidence."""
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
GB, GS = 0x80130000, 0x1000
ENTRY = 0x800E90D4
MANIFEST = json.loads((ROOT / "config/recovered_functions.json").read_text())
PROTOTYPE_SHA256 = "9b4904648ff3fadbbab79d29b4109d139863b1dc7655d0a1f6171b5880fd8a62"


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
    # GsInitCoordinate2 is PsyQ LIBGS code credited in SDK scope (config/sdk_functions.json).
    slot = next(row for row in json.loads((ROOT / "config/sdk_functions.json").read_text())["functions"]
                if row["name"] == "GsInitCoordinate2")
    entry = 0x800E2D24 if prototype else int(slot["address"], 16)
    code = image["data"][entry - image["load"]:entry - image["load"] + 112]
    assert len(code) == slot["size"] == 112
    assert hashlib.sha256(code).hexdigest() == (PROTOTYPE_SHA256 if prototype else slot["target_sha256"])
    return entry, code, image["gp"], 0x80130208 if prototype else 0x80130110


def model(heap, base, globals, table, parent, output):
    accesses = []

    def location(address):
        if base <= address and address + 4 <= base + len(heap):
            return heap, address - base
        assert GB <= address and address + 4 <= GB + len(globals)
        return globals, address - GB

    def read(address):
        region, offset = location(address)
        accesses.append(("read", address, 4))
        return struct.unpack_from("<I", region, offset)[0]

    def write(address, value):
        region, offset = location(address)
        accesses.append(("write", address, 4))
        struct.pack_into("<I", region, offset, value)

    for start, count in [(0, 3), (3, 3), (6, 2)]:
        words = [read(table + 4 * (start + index)) for index in range(count)]
        for index, word in enumerate(words):
            write(output + 4 + 4 * (start + index), word)
    compatibility_result = words[0]
    write(output + 72, parent)
    write(output, 0)
    if parent >= 2:
        compatibility_result = read(output + 72)
        write(compatibility_result + 76, output)
    return compatibility_result, accesses


def call(lib, implementation, parent, output):
    if implementation == "native_layout":
        return api(lib, "GsInitCoordinate2", [ctypes.c_uint32] * 2, None)(parent, output)
    if implementation == "xport_bridge":
        return api(lib, "sf_GsInitCoordinate2", [ctypes.c_uint32] * 2, ctypes.c_uint32)(parent, output)
    args = (ctypes.c_uint32 * 2)(parent, output)
    result = ctypes.c_uint32(0xDEADBEEF)
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                    ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    assert dispatch(ENTRY, 2, args, ctypes.byref(result)) == 1
    return result.value


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("implementation", PATHS)
def test_coordinate_effects(request, sandbox, psx_globals, version, implementation):
    lib = request.getfixturevalue("prototype_native" if version.startswith("prototype") else "native")
    entry, code, gp, table = original(version)
    base, size = sandbox
    assert psx_globals[0] <= GB and GB + GS <= psx_globals[0] + psx_globals[1]
    rng = random.Random("GsInitCoordinate2" + version)
    pattern = bytes(range(256))
    destinations = [base + 0x100, GB + 0x900] + [table + offset for offset in range(-32, 33, 4)]
    for case in range(512):
        heap, globals = bytearray(pattern * (size // 256)), bytearray(pattern * (GS // 256))
        words = [rng.getrandbits(32) for _ in range(8)]
        if case < 64:
            words = [0, 1, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0xFFFF0000, case, 0xFEDCBA98]
        struct.pack_into("<8I", globals, table - GB, *words)
        output = destinations[case % len(destinations)]
        parents = [0, 1, base + 0x900, GB + 0xD00, output, output - 4,
                   output + 4, output - 76, table - 76]
        parent = parents[(case // len(destinations)) % len(parents)]
        expected_heap, expected_globals = heap.copy(), globals.copy()
        compatibility_result, footprint = model(expected_heap, base, expected_globals, table, parent, output)
        actual_globals, log, registers = globals.copy(), [], []
        _, actual_heap = execute(code, entry, [parent, output], heap.copy(), base,
                                 global_pointer=gp, stack_pointer=base + size - 16,
                                 data_regions={GB: actual_globals}, registers_out=registers,
                                 access_log=log, max_steps=80)
        assert actual_heap == expected_heap and actual_globals == expected_globals
        assert log == footprint, (version, case, log, footprint)
        # Aggregate expansion reuses caller-saved argument registers.
        assert registers[16:24] == [0] * 8 and registers[28] == gp and registers[29] == base + size - 16
        ctypes.memmove(base, bytes(heap), size)
        ctypes.memmove(GB, bytes(globals), GS)
        returned = call(lib, implementation, parent, output)
        # Preserve the old guest result without promoting original scratch V0.
        assert returned == (None if implementation == "native_layout" else compatibility_result)
        assert ctypes.string_at(base, size) == expected_heap
        assert ctypes.string_at(GB, GS) == expected_globals, (version, implementation, case)


@pytest.mark.parametrize("prototype", [False, True])
def test_dispatch_arguments(request, sandbox, psx_globals, prototype):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    base, size = sandbox
    _, _, _, table = original(VERSIONS[0] if prototype else VERSIONS[1])
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                    ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    args, result = (ctypes.c_uint32 * 3)(0, base + 0x100, 0xFFFFFFFF), ctypes.c_uint32(0xDEADBEEF)
    heap, globals = bytes([0xA5]) * size, bytes([0x5A]) * GS
    ctypes.memmove(base, heap, size)
    ctypes.memmove(GB, globals, GS)
    for argc, pointer, output in [(0, args, ctypes.byref(result)), (1, args, ctypes.byref(result)),
                                  (2, None, ctypes.byref(result)), (2, args, None)]:
        assert dispatch(ENTRY, argc, pointer, output) == -2 and result.value == 0xDEADBEEF
        assert ctypes.string_at(base, size) == heap and ctypes.string_at(GB, GS) == globals
    expected_heap, expected_globals = bytearray(heap), bytearray(globals)
    expected_result, _ = model(expected_heap, base, expected_globals, table, 0, base + 0x100)
    assert dispatch(ENTRY, 3, args, ctypes.byref(result)) == 1 and result.value == expected_result
    assert ctypes.string_at(base, size) == expected_heap and ctypes.string_at(GB, GS) == expected_globals


def test_copy_is_not_a_full_matrix_snapshot():
    base, table = 0x10000000, GB + 0x100
    heap, globals = bytearray(0x1000), bytearray(GS)
    struct.pack_into("<8I", globals, table - GB, *range(1, 9))
    original_words = globals[table - GB:table - GB + 32]
    model(heap, base, globals, table, 0, table)
    assert globals[table - GB + 4:table - GB + 36] != original_words
