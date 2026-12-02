"""SF1's distinct HMD92 caller composed with the real point-sector212 routine."""
import ctypes
from functools import lru_cache
import hashlib
import json
from pathlib import Path
import random
import struct

import pytest

from compare_builds import exe_info
from mips_leaf import execute
from test_upstream_named_reuse import api, high_storage, original, setup

ROOT = Path(__file__).resolve().parents[1]
FUNCTION = json.loads((ROOT / "config/display_hmd_sector.json").read_text())["function"]
U32 = ctypes.c_uint32
MASK = 0xFFFFFFFF


@lru_cache(maxsize=None)
def hmd_original(version):
    path = ROOT / "analysis" / version / "extracted/SCUS_942.40"
    if not path.is_file():
        pytest.skip("Local original executable not supplied")
    image = exe_info(path)
    prototype = version.startswith("prototype")
    assert image["sha256"] == FUNCTION[
        "prototype_executable_sha256" if prototype else "retail_executable_sha256"]
    entry = int(FUNCTION["prototype" if prototype else "retail"], 16)
    code = image["data"][entry - image["load"]:entry - image["load"] + FUNCTION["size"]]
    assert hashlib.sha256(code).hexdigest() == FUNCTION[
        "prototype_target_sha256" if prototype else "target_sha256"]
    return code, entry


def invoke(lib, path, hmd):
    if path == "dispatch":
        args = (U32 * 1)(hmd)
        result = U32(0xDEADBEEF)
        assert api(lib, "sf_recovered_callbacks",
                   [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)],
                   ctypes.c_int32)(int(FUNCTION["retail"], 16), 1, args, ctypes.byref(result)) == 1
        return result.value
    name = ("sf_" if path == "guest" else "") + FUNCTION["name"]
    argument = ctypes.c_int32 if path == "guest" else U32
    return api(lib, name, [argument], ctypes.c_int32)(hmd) & MASK


def exercise(lib, version, path, base, size, physical, cases):
    code, entry = hmd_original(version)
    provider, provider_entry, gp, addresses = original(version, "EGSDisplayGetPointSector")
    rng = random.Random("SF1 HMD92 " + version)
    stack = base + size - 128
    for case in range(cases):
        memory = bytearray(rng.randbytes(size))
        _, globals_ = setup("EGSDisplayGetPointSector", case, memory, base, rng, addresses)
        hmd = base + 0x100
        frame = hmd if case % 3 == 0 else hmd + 4 if case % 3 == 1 else base + 0x180
        x, _, z = struct.unpack_from("<3I", memory, hmd - base)
        y = [0, 1, MASK, 0x80000000, 0x7FFFFFFF, rng.getrandbits(32)][case % 6]
        struct.pack_into("<I", memory, hmd - base + 12, frame)
        struct.pack_into("<3I", memory, frame - base + 20, x, y, z)
        expected = memory.copy()
        expected_globals = {a: data.copy() for a, data in globals_.items()}
        registers, calls = [], []
        result, _ = execute(code, entry, [hmd], expected, base, stack_pointer=stack,
                            code_regions={provider_entry: provider}, data_regions=expected_globals,
                            global_pointer=gp, registers_out=registers, call_trace=calls,
                            max_steps=768)
        assert [target for target, args in calls] == [provider_entry]
        assert registers[29] == stack and registers[28] == gp
        ctypes.memmove(physical, bytes(memory), size)
        for address, data in globals_.items():
            ctypes.memmove(address, bytes(data), len(data))
        assert invoke(lib, path, hmd) == result, (version, path, case)
        if path == "dispatch" and case < 6:
            args = (U32 * 1)(hmd)
            assert lib.sf_recovered_callbacks(
                int(FUNCTION["retail"], 16), 1, args, None) == 1
        assert ctypes.string_at(physical, size - 256) == bytes(expected[:-256])
        for address, data in expected_globals.items():
            assert ctypes.string_at(address, len(data)) == bytes(data)


@pytest.mark.parametrize("version", ["prototype-1998-11-11", "retail-1.0", "retail-1.1"])
@pytest.mark.parametrize("path", ["native", "guest", "dispatch"])
def test_hmd_sector_original(request, sandbox, psx_globals, version, path):
    lib = request.getfixturevalue("prototype_native" if version.startswith("prototype") else "native")
    base, size = sandbox
    exercise(lib, version, path, base, size, base, 224)


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("path", ["native", "guest", "dispatch"])
def test_hmd_sector_high_address(request, psx_globals, prototype, path):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    backing, view, physical, token = high_storage(lib)
    exercise(lib, "prototype-1998-11-11" if prototype else "retail-1.0",
             path, token, 0x4000, physical, 32)


@pytest.mark.parametrize("prototype", [False, True])
def test_hmd_sector_dispatch_guards(request, prototype):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    dispatch = api(lib, "sf_recovered_callbacks",
                   [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], ctypes.c_int32)
    args = (U32 * 1)()
    result = U32(0xDEADBEEF)
    target = int(FUNCTION["retail"], 16)
    assert dispatch(target, 0, args, ctypes.byref(result)) == -1
    assert dispatch(target, 1, None, ctypes.byref(result)) == -1
    assert dispatch(0xDEADBEEF, 1, args, ctypes.byref(result)) == 0
    assert result.value == 0xDEADBEEF
