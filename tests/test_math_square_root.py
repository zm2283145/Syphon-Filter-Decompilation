"""Opaque SDK caller contracts, not native square-root algorithm proofs."""
import ctypes
from functools import lru_cache
import json
import mmap
from pathlib import Path
import random
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tests")]
from compare_builds import exe_info
from mips_leaf import execute

VERSIONS = ["prototype-1998-11-11", "retail-1.0", "retail-1.1"]
PATHS = ["native", "guest", "dispatch"]
NAMES = ["EGSMathFIX_ValueSquareRoot", "EGSMathINT_ValueSquareRoot"]
CONTRACT = ctypes.CFUNCTYPE(ctypes.c_uint32, ctypes.c_uint32)
MASK = 0xFFFFFFFF


def api(lib, name, arguments, result=ctypes.c_uint32):
    function = getattr(lib, name)
    function.argtypes, function.restype = arguments, result
    return function


@lru_cache(maxsize=None)
def original(version, index):
    path = ROOT / "analysis" / version / "extracted" / "SCUS_942.40"
    if not path.is_file():
        pytest.skip("Original executable not supplied locally")
    image = exe_info(path)
    manifest = json.loads((ROOT / "config" / "recovered_functions.json").read_text())
    older = version.startswith("prototype")
    assert image["sha256"] == manifest["prototype_exe_sha256" if older else "retail_exe_sha256"]
    entry = (0x800D2E8C if older else 0x800D9374) + index * 48
    provider = ([0x800E4894, 0x800E4554] if older else [0x800EAC44, 0x800EA904])[index]
    offset = entry - image["load"]
    return image["data"][offset:offset + 48], entry, provider, image["gp"]


def caller_oracle(version, index, data, base, value, output, response):
    code, entry, provider, gp = original(version, index)
    stack_base, sp = 0x9F100000, 0x9F100070
    stack = bytearray([0xA5] * 128)
    accesses, registers, events = [], [], []

    def invoke(arguments, memory, heap_base):
        assert arguments[:2] == (value, output) and heap_base == base
        events.append(value)
        memory[output - base:output - base + 4] = b"\xA5" * 4
        return response

    returned, after = execute(
        code, entry, [value, output], bytearray(data), base,
        stack_pointer=sp, global_pointer=gp, data_regions={stack_base: stack},
        hooks={provider: invoke}, registers_out=registers, access_log=accesses, max_steps=40)
    assert events == [value] and registers[28] == gp and registers[29] == sp
    assert [item for item in accesses if base <= item[1] < base + len(data)] == [
        ("write", output, 4)]
    assert returned == 0
    return returned, after


def call(lib, path, index, value, output, native_output):
    if path == "native":
        return api(lib, NAMES[index], [ctypes.c_uint32, ctypes.c_void_p])(value, native_output)
    if path == "guest":
        return api(lib, "sf_" + NAMES[index], [ctypes.c_uint32, ctypes.c_uint32])(value, output)
    arguments = (ctypes.c_uint32 * 2)(value, output)
    result = ctypes.c_uint32(0xBAD00BAD)
    dispatcher = api(lib, "sf_recovered_callbacks", [
        ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    assert dispatcher(0x800D9374 + index * 48, 2, arguments, ctypes.byref(result)) == 1
    return result.value


def fixture(request, version):
    return request.getfixturevalue("prototype_value_root_contract_native"
                                   if version.startswith("prototype") else "value_root_contract_native")


def exercise(lib, version, path, index, base, native_base, cases):
    setter = api(lib, "sf_test_value_root_provider_hooks", [CONTRACT, CONTRACT], None)
    rng = random.Random(version + NAMES[index] + "fullword caller")
    for case in range(cases):
        data = rng.randbytes(12)
        offset = 4 * (case % 3)
        value = [0, 1, MASK, 0x80000000, 0x7FFFFFFF, rng.getrandbits(32)][case % 6]
        response = [0, MASK, 0x80000000, 0x7FFFFFFF, rng.getrandbits(32)][case % 5]
        expected, after = caller_oracle(
            version, index, data, base, value, base + offset, response)
        events = []

        @CONTRACT
        def hook(word):
            events.append(word)
            ctypes.memset(native_base + offset, 0xA5, 4)
            return response

        hooks = [CONTRACT(), CONTRACT()]
        hooks[index] = hook
        ctypes.memmove(native_base, data, len(data))
        setter(*hooks)
        try:
            actual = call(lib, path, index, value, base + offset, native_base + offset)
        finally:
            setter(CONTRACT(), CONTRACT())
        assert events == [value] and actual == expected == 0, (version, path, index, case)
        assert ctypes.string_at(native_base, len(data)) == bytes(after), (version, path, index, case)


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
@pytest.mark.parametrize("index", [0, 1])
def test_value_root_fullword_contract(request, sandbox, version, path, index):
    base, _ = sandbox
    exercise(fixture(request, version), version, path, index, base, base, 256)


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
@pytest.mark.parametrize("index", [0, 1])
def test_value_root_ram_zero_output(request, psx_globals, version, path, index):
    native_base, _ = psx_globals
    exercise(fixture(request, version), version, path, index, 0, native_base, 32)


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("path", PATHS)
@pytest.mark.parametrize("index", [0, 1])
def test_value_root_high_native_output(request, prototype, path, index):
    version = VERSIONS[0] if prototype else VERSIONS[1]
    lib = fixture(request, version)
    backing = mmap.mmap(-1, 0x10000)
    view = (ctypes.c_uint8 * 0x10000).from_buffer(backing)
    address = ctypes.addressof(view)
    assert address > MASK
    base = api(lib, "sf_draft_guest_address", [ctypes.c_void_p])(address)
    assert 0xF0000000 <= base < 0xF0400000
    try:
        exercise(lib, version, path, index, base, address, 16)
    finally:
        del view
        backing.close()


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("index", [0, 1])
def test_value_root_dispatch_argument_snapshot_and_result_alias(request, sandbox, prototype, index):
    lib = fixture(request, VERSIONS[0] if prototype else VERSIONS[1])
    base, _ = sandbox
    words = (ctypes.c_uint32 * 4).from_address(base)
    words[:] = [MASK, base + 8, 0xBAD00BAD, 0xFEEDFACE]
    setter = api(lib, "sf_test_value_root_provider_hooks", [CONTRACT, CONTRACT], None)
    dispatcher = api(lib, "sf_recovered_callbacks", [
        ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    calls = []

    @CONTRACT
    def hook(value):
        calls.append(value)
        words[0], words[1] = 0, MASK
        return 0x80000001

    hooks = [CONTRACT(), CONTRACT()]
    hooks[index] = hook
    setter(*hooks)
    try:
        assert dispatcher(0x800D9374 + index * 48, 2, words,
                          ctypes.cast(base + 8, ctypes.POINTER(ctypes.c_uint32))) == 1
        assert calls == [MASK] and list(words) == [0, MASK, 0, 0xFEEDFACE]
        for argc in (0, 1):
            assert dispatcher(0x800D9374 + index * 48, argc, words, None) == -2
        assert dispatcher(0x800D9374 + index * 48, 2, None, None) == -2
        assert calls == [MASK]
    finally:
        setter(CONTRACT(), CONTRACT())
