"""Opaque SDK value-caller contracts, not native numerical algorithm proofs."""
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
NAMES = ["EGSMathFIX_ValueSquareRoot", "EGSMathINT_ValueSquareRoot",
         "EGSMath_ValueArctan", "EGSMath_ValueSin", "EGSMath_ValueCos"]
CONTRACT = ctypes.CFUNCTYPE(ctypes.c_uint32, ctypes.c_uint32)
PAIR_CONTRACT = ctypes.CFUNCTYPE(ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32)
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
    provider = ([0x800E4894, 0x800E4554, 0x800E5D74, 0x800E3FF4, 0x800E40C4] if older else
                [0x800EAC44, 0x800EA904, 0x800EC124, 0x800EA3A4, 0x800EA474])[index]
    offset = entry - image["load"]
    return image["data"][offset:offset + 48], entry, provider, image["gp"]


def caller_oracle(version, index, data, base, values, output, response):
    code, entry, provider, gp = original(version, index)
    stack_base, sp = 0x9F100000, 0x9F100070
    stack = bytearray([0xA5] * 128)
    accesses, registers, events = [], [], []

    def invoke(arguments, memory, heap_base):
        assert arguments[:len(values) + 1] == (*values, output) and heap_base == base
        events.append(values)
        memory[output - base:output - base + 4] = b"\xA5" * 4
        return response

    returned, after = execute(
        code, entry, [*values, output], bytearray(data), base,
        stack_pointer=sp, global_pointer=gp, data_regions={stack_base: stack},
        hooks={provider: invoke}, registers_out=registers, access_log=accesses, max_steps=40)
    assert events == [values] and registers[28] == gp and registers[29] == sp
    assert [item for item in accesses if base <= item[1] < base + len(data)] == [
        ("write", output, 4)]
    assert returned == 0
    return returned, after


def call(lib, path, index, values, output, native_output):
    if path == "native":
        return api(lib, NAMES[index], [ctypes.c_uint32] * len(values) +
                   [ctypes.c_void_p])(*values, native_output)
    if path == "guest":
        return api(lib, "sf_" + NAMES[index], [ctypes.c_uint32] * (len(values) + 1))(*values, output)
    argc = len(values) + 1
    arguments = (ctypes.c_uint32 * argc)(*values, output)
    result = ctypes.c_uint32(0xBAD00BAD)
    dispatcher = api(lib, "sf_recovered_callbacks", [
        ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    assert dispatcher(0x800D9374 + index * 48, argc, arguments, ctypes.byref(result)) == 1
    return result.value


def fixture(request, version, index):
    name = "value_root_contract_native" if index < 2 else "trig_caller_contract_native"
    return request.getfixturevalue(("prototype_" if version.startswith("prototype") else "") + name)


def provider_hooks(lib, index):
    if index < 2:
        types, name, slot = [CONTRACT, CONTRACT], "sf_test_value_root_provider_hooks", index
    else:
        types, name, slot = [PAIR_CONTRACT, CONTRACT, CONTRACT], "sf_test_trig_provider_hooks", index - 2
    return api(lib, name, types, None), types, slot


def exercise(lib, version, path, index, base, native_base, cases):
    setter, types, slot = provider_hooks(lib, index)
    rng = random.Random(version + NAMES[index] + "fullword caller")
    for case in range(cases):
        data = rng.randbytes(12)
        offset = 4 * (case % 3)
        value = [0, 1, MASK, 0x80000000, 0x7FFFFFFF, rng.getrandbits(32)][case % 6]
        values = (value, rng.getrandbits(32)) if index == 2 else (value,)
        response = [0, MASK, 0x80000000, 0x7FFFFFFF, rng.getrandbits(32)][case % 5]
        expected, after = caller_oracle(
            version, index, data, base, values, base + offset, response)
        events = []

        @types[slot]
        def hook(*words):
            events.append(words)
            ctypes.memset(native_base + offset, 0xA5, 4)
            return response

        hooks = [kind() for kind in types]
        hooks[slot] = hook
        ctypes.memmove(native_base, data, len(data))
        setter(*hooks)
        try:
            actual = call(lib, path, index, values, base + offset, native_base + offset)
        finally:
            setter(*(kind() for kind in types))
        assert events == [values] and actual == expected == 0, (version, path, index, case)
        assert ctypes.string_at(native_base, len(data)) == bytes(after), (version, path, index, case)


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("index", [2, 3, 4])
def test_trig_production_adapters_preserve_fullword_boundaries(request, prototype, index):
    lib = request.getfixturevalue("prototype_native" if prototype else "native")
    words = [0, 1, MASK, 0x80000000, 0x7FFFFFFF, 0xFEDCBA98]
    if index == 2:
        configure = api(lib, "sf_test_angle_configure", [ctypes.c_uint32] * 7, None)
        event_count = api(lib, "sf_test_angle_event_count", [])
        event = api(lib, "sf_test_angle_event", [ctypes.c_uint32, ctypes.c_uint32], ctypes.c_size_t)
        provider = api(lib, "sf_math_arctan_provider", [ctypes.c_uint32, ctypes.c_uint32])
        for position, first in enumerate(words):
            second, response = words[-position - 1], words[(position + 2) % len(words)]
            configure(0, 0, 0, 0, response, 0, 0)
            assert provider(first, second) == response
            assert event_count() == 1
            assert [event(0, field) for field in range(3)] == [2, first, second]
        configure(0, 0, 0, 0, 0, 0, 0)
        return
    unary = ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_int32)
    divide = ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_int32, ctypes.c_uint32)
    setter = api(lib, "sf_test_tan_set_hooks", [unary, unary, divide], None)
    provider = api(lib, "sf_math_sin_provider" if index == 3 else "sf_math_cos_provider",
                   [ctypes.c_uint32])
    events = []

    @unary
    def sine(value):
        events.append(("sin", value & MASK))
        return ctypes.c_int32(0x80000001).value

    @unary
    def cosine(value):
        events.append(("cos", value & MASK))
        return 0x7FFFFFFE

    setter(sine, cosine, divide())
    try:
        for value in words:
            events.clear()
            assert provider(value) == (0x80000001 if index == 3 else 0x7FFFFFFE)
            assert events == [("sin" if index == 3 else "cos", value)]
    finally:
        setter(unary(), unary(), divide())


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
@pytest.mark.parametrize("index", range(5))
def test_value_root_fullword_contract(request, sandbox, version, path, index):
    base, _ = sandbox
    exercise(fixture(request, version, index), version, path, index, base, base, 256)


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
@pytest.mark.parametrize("index", range(5))
def test_value_root_ram_zero_output(request, psx_globals, version, path, index):
    native_base, _ = psx_globals
    exercise(fixture(request, version, index), version, path, index, 0, native_base, 32)


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("path", PATHS)
@pytest.mark.parametrize("index", range(5))
def test_value_root_high_native_output(request, prototype, path, index):
    version = VERSIONS[0] if prototype else VERSIONS[1]
    lib = fixture(request, version, index)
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
@pytest.mark.parametrize("index", range(5))
def test_value_root_dispatch_argument_snapshot_and_result_alias(request, sandbox, prototype, index):
    lib = fixture(request, VERSIONS[0] if prototype else VERSIONS[1], index)
    base, _ = sandbox
    inputs = (MASK, 0x80000000) if index == 2 else (MASK,)
    argc = len(inputs) + 1
    words = (ctypes.c_uint32 * (argc + 2)).from_address(base)
    output = base + 4 * argc
    words[:] = [*inputs, output, 0xBAD00BAD, 0xFEEDFACE]
    setter, types, slot = provider_hooks(lib, index)
    dispatcher = api(lib, "sf_recovered_callbacks", [
        ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    calls = []

    @types[slot]
    def hook(*values):
        calls.append(values)
        words[0], words[1] = 0, MASK
        return 0x80000001

    hooks = [kind() for kind in types]
    hooks[slot] = hook
    setter(*hooks)
    try:
        assert dispatcher(0x800D9374 + index * 48, argc, words,
                          ctypes.cast(output, ctypes.POINTER(ctypes.c_uint32))) == 1
        expected = [0, MASK, output, 0, 0xFEEDFACE] if index == 2 else [0, MASK, 0, 0xFEEDFACE]
        assert calls == [inputs] and list(words) == expected
        for short_argc in range(argc):
            assert dispatcher(0x800D9374 + index * 48, short_argc, words, None) == -2
        assert dispatcher(0x800D9374 + index * 48, argc, None, None) == -2
        assert calls == [inputs]
        words[:] = [*inputs, output, 0xBAD00BAD, 0xFEEDFACE]
        assert dispatcher(0x800D9374 + index * 48, argc, words, None) == 1
        assert words[argc] == 0x80000001 and calls == [inputs, inputs]
    finally:
        setter(*(kind() for kind in types))
