"""Own original-C predicate comparisons; not a reconstructed XA state machine."""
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
WORD, PROTOTYPE_WORD = 0x80128DAC, 0x8011EB30
U32P = ctypes.POINTER(ctypes.c_uint32)


@lru_cache(maxsize=None)
def original(version):
    path = ROOT / "analysis" / version / "extracted/SCUS_942.40"
    if not path.is_file():
        pytest.skip("Local original executable not supplied")
    image = exe_info(path)
    config = json.loads((ROOT / "config/ps1_matching.json").read_text())
    row = next(r for r in config["functions"] if r["name"] == "SysSoundIsXAQueued")
    prototype = version.startswith("prototype")
    manifest = json.loads((ROOT / "config/recovered_functions.json").read_text())
    assert image["sha256"] == manifest["prototype_exe_sha256" if prototype else "retail_exe_sha256"]
    entry = int(row["prototype" if prototype else "address"], 16)
    size = row["prototype_size" if prototype else "size"]
    code = image["data"][entry - image["load"]:entry - image["load"] + size]
    assert size == len(code) == 24
    assert hashlib.sha256(code).hexdigest() == row["prototype_target_sha256" if prototype else "target_sha256"]
    return entry, code, image["gp"]


def api(lib, name, args, result):
    function = getattr(lib, name)
    function.argtypes, function.restype = args, result
    return function


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
def test_xa_queued_full_word_original(request, psx_globals, version, path):
    prototype = version.startswith("prototype")
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    entry, code, gp = original(version)
    word, other = (PROTOTYPE_WORD, WORD) if prototype else (WORD, PROTOTYPE_WORD)
    rng = random.Random("XA whole word " + version)
    values = list(range(256)) + [0xFFFFFFFD ^ (1 << bit) for bit in range(32)]
    values += [0xFFFFFFFD, 0x0000FFFD, 0x00FFFFFD, 0xFFFFFFFC,
               0xFFFFFFFE, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF]
    while len(values) < 512:
        values.append(0xFFFFFFFD if len(values) % 8 == 0 else rng.getrandbits(32))
    function = api(lib, "SysSoundIsXAQueued" if path == "native_layout" else "sf_SysSoundIsXAQueued",
                   [], ctypes.c_uint32)
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, U32P, U32P], ctypes.c_int32)
    for case, value in enumerate(values):
        state = bytearray(struct.pack("<I", value))
        accesses, registers = [], []
        expected = int(value == 0xFFFFFFFD)
        actual, memory = execute(code, entry, [], bytearray(16), 0x10000000,
                                 data_regions={word: state}, global_pointer=gp,
                                 access_log=accesses, registers_out=registers, max_steps=8)
        assert actual == expected and memory == bytes(16)
        assert state == struct.pack("<I", value) and accesses == [("read", word, 4)]
        assert registers[28] == gp
        regions = {address - 4: bytearray(rng.randbytes(12)) for address in [word, other]}
        struct.pack_into("<I", regions[word - 4], 4, value)
        struct.pack_into("<I", regions[other - 4], 4, 0 if expected else 0xFFFFFFFD)
        for address, data in regions.items():
            ctypes.memmove(address, bytes(data), len(data))
        if path == "xport_dispatch":
            result = ctypes.c_uint32(0xDEADBEEF)
            output_address = [word, other, word + 4, None][case % 4]
            output = ctypes.cast(output_address, U32P) if output_address else ctypes.pointer(result)
            unused = (ctypes.c_uint32 * 2)(0xFFFFFFFD, other)
            assert dispatch(0x8006CB3C, 2, unused, output) == 1 and output[0] == expected
            if output_address:
                region = regions[other - 4 if output_address == other else word - 4]
                struct.pack_into("<I", region, output_address - (other - 4 if output_address == other else word - 4), expected)
        else:
            assert function() == expected
        assert all(ctypes.string_at(address, len(data)) == data for address, data in regions.items())


@pytest.mark.parametrize("prototype", [False, True])
def test_xa_queued_dispatch_null_result(request, psx_globals, prototype):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    dispatch = api(lib, "sf_recovered_callbacks",
                   [ctypes.c_uint32, ctypes.c_uint32, U32P, U32P], ctypes.c_int32)
    word = PROTOTYPE_WORD if prototype else WORD
    value = struct.pack("<I", 0xFFFFFFFD)
    ctypes.memmove(word, value, 4)
    assert dispatch(0x8006CB3C, 0, None, None) == -2
    assert dispatch(0x8006CB3C, 0xFFFFFFFF, ctypes.cast(1, U32P), None) == -2
    assert ctypes.string_at(word, 4) == value
    result = ctypes.c_uint32(0xDEADBEEF)
    assert dispatch(0x8006CB3C, 0, None, ctypes.byref(result)) == 1
    assert result.value == 1 and ctypes.string_at(word, 4) == value
