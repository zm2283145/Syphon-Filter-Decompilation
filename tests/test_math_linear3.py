"""Whole caller contracts, separate from the different original solver bodies."""
import ctypes
from functools import lru_cache
import json
import mmap
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tests")]
from compare_builds import exe_info
from mips_leaf import execute

NAME = "EGSMathINT_SolveLinear3VectorEquationForParameters"
MASK = 0xFFFFFFFF
VERSIONS = ["prototype-1998-11-11", "retail-1.0", "retail-1.1"]
PATHS = ["native", "guest", "dispatch"]
CONTRACT = ctypes.CFUNCTYPE(
    ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.c_uint32)


def api(lib, name, arguments, result=ctypes.c_uint32):
    function = getattr(lib, name)
    function.argtypes = arguments
    function.restype = result
    return function


@lru_cache(maxsize=None)
def original(version):
    path = ROOT / "analysis" / version / "extracted" / "SCUS_942.40"
    if not path.is_file():
        pytest.skip("Original executable not supplied locally")
    image = exe_info(path)
    manifest = json.loads((ROOT / "config/recovered_functions.json").read_text())
    prototype = version.startswith("prototype")
    assert image["sha256"] == manifest[
        "prototype_exe_sha256" if prototype else "retail_exe_sha256"]
    entry, provider, gp = ((0x800D4F8C, 0x800D43B4, 0x8010F600) if prototype
                           else (0x800DB3C4, 0x800DA628, 0x80115C68))
    offset = entry - image["load"]
    return image["data"][offset:offset + 88], entry, provider, gp


def transpose(data):
    return [struct.unpack_from("<I", data, 16 * record + 4 * field)[0]
            for field in range(3) for record in range(4)]


def caller_oracle(version, data, base, forwarded, dependency):
    code, entry, provider, gp = original(version)
    stack_base = 0x9F100000
    stack = bytearray([0xA5]) * 0x4000
    sp = stack_base + len(stack) - 16
    local = sp - 72 + 16
    registers, accesses, events = [], [], []

    def invoke(arguments, memory, heap_base):
        assert arguments[:2] == (local, forwarded) and heap_base == base
        words = list(struct.unpack_from("<12I", stack, local - stack_base))
        events.append(words)
        return dependency(words, memory)

    returned, after = execute(
        code, entry, [base, forwarded], bytearray(data), base,
        stack_pointer=sp, global_pointer=gp, data_regions={stack_base: stack},
        hooks={provider: invoke}, registers_out=registers,
        access_log=accesses, max_steps=80)
    assert len(events) == 1 and events[0] == transpose(data)
    assert registers[28] == gp and registers[29] == sp
    assert [item for item in accesses if base <= item[1] < base + 60] == [
        ("read", base + 16 * record + 4 * field, 4)
        for record in range(4) for field in range(3)]
    return returned, after


def call(lib, path, base, native_base, forwarded, result=None):
    if path == "native":
        return api(lib, NAME, [ctypes.c_void_p, ctypes.c_uint32])(
            native_base, forwarded)
    if path == "guest":
        return api(lib, "sf_" + NAME, [ctypes.c_uint32, ctypes.c_uint32])(
            base, forwarded)
    arguments = (ctypes.c_uint32 * 2)(base, forwarded)
    output = ctypes.c_uint32(0xBAD00BAD) if result is None else result
    assert api(lib, "sf_recovered_callbacks", [
        ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)(
            0x800DB3C4, 2, arguments, ctypes.byref(output)) == 1
    return output.value


def exercise_contract(lib, version, path, base, native_base, cases):
    rng = random.Random("linear3 caller fullword contract " + version)
    setter = api(lib, "sf_test_linear3_provider_hook", [CONTRACT], None)
    for case in range(cases):
        data = bytearray(rng.randbytes(60))
        for record in range(4):
            for field in range(3):
                edges = [0, 1, MASK, 0x80000000, 0x7FFFFFFF,
                         0xFFFF0000, 0x0000FFFF, 0x80000001]
                value = edges[(case + record + field) % len(edges)]
                if case >= 128:
                    value = rng.getrandbits(32)
                struct.pack_into("<I", data, 16 * record + 4 * field, value)
        expected_words = transpose(data)
        forwarded = [0, MASK, 0x80000000, base, base + 56,
                     rng.getrandbits(32)][case % 6]
        returned = [0, MASK, 0x80000000, 0x7FFFFFFF,
                    rng.getrandbits(32)][case % 5]
        mutation = rng.getrandbits(32)
        mutation_offset = 4 * (case % 15)

        def dependency(words, memory):
            assert words == expected_words
            struct.pack_into("<I", memory, mutation_offset, mutation)
            return returned

        expected, after = caller_oracle(
            version, data, base, forwarded, dependency)
        calls = []

        @CONTRACT
        def hook(coefficients, word):
            calls.append((list(coefficients[:12]), word))
            ctypes.c_uint32.from_address(
                native_base + mutation_offset).value = mutation
            coefficients[case % 12] ^= MASK
            return returned

        ctypes.memmove(native_base, bytes(data), 60)
        setter(hook)
        try:
            actual = call(lib, path, base, native_base, forwarded)
        finally:
            setter(CONTRACT())
        assert calls == [(expected_words, forwarded)], (version, path, case)
        assert actual == expected == returned, (version, path, case)
        assert ctypes.string_at(native_base, 60) == bytes(after), (
            version, path, case)


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
def test_linear3_original_caller_contract(request, sandbox, version, path):
    fixture = ("prototype_linear3_contract_native" if version.startswith("prototype")
               else "linear3_contract_native")
    base, _ = sandbox
    exercise_contract(request.getfixturevalue(fixture), version, path,
                      base, base, 512)


@pytest.mark.parametrize("prototype", [False, True])
@pytest.mark.parametrize("path", PATHS)
def test_linear3_high_native_window(request, prototype, path):
    fixture = ("prototype_linear3_contract_native" if prototype
               else "linear3_contract_native")
    lib = request.getfixturevalue(fixture)
    backing = mmap.mmap(-1, 0x10000)
    view = (ctypes.c_uint8 * 0x10000).from_buffer(backing)
    address = ctypes.addressof(view)
    assert address > MASK
    base = api(lib, "sf_draft_guest_address", [ctypes.c_void_p])(address)
    assert 0xF0000000 <= base < 0xF0400000
    assert api(lib, "sf_draft_guest_ptr", [ctypes.c_uint32],
               ctypes.c_void_p)(base) == address
    try:
        exercise_contract(lib, VERSIONS[0] if prototype else VERSIONS[1],
                          path, base, address, 64)
    finally:
        del view
        backing.close()


@pytest.mark.parametrize("version", VERSIONS)
@pytest.mark.parametrize("path", PATHS)
def test_linear3_existing_production_backend(request, sandbox, version, path):
    """Same retained US backend on both sides: wiring, not a solver proof."""
    lib = request.getfixturevalue(
        "prototype_native" if version.startswith("prototype") else "native")
    provider = api(lib, "sf_math_linear3_provider", [
        ctypes.POINTER(ctypes.c_uint32), ctypes.c_uint32])
    base, _ = sandbox
    rng = random.Random("linear3 unchanged production composition")
    for case in range(32):
        data = bytearray(rng.randbytes(512))
        if case % 2:
            values = [1, 0, 0, 17, 0, 1, 0, 23, 0, 0, 1, 29, 3, 4, 5]
        else:
            values = [rng.getrandbits(32) for _ in range(15)]
        struct.pack_into("<15I", data, 0, *values)
        forwarded = base + [0, 4, 16, 48, 128, 256][case % 6]
        ctypes.memmove(base, bytes(data), len(data))

        def dependency(words, memory):
            coefficients = (ctypes.c_uint32 * 12)(*words)
            returned = provider(coefficients, forwarded)
            memory[:] = ctypes.string_at(base, len(data))
            return returned

        expected, after = caller_oracle(version, data, base, forwarded, dependency)
        ctypes.memmove(base, bytes(data), len(data))
        assert call(lib, path, base, base, forwarded) == expected
        assert ctypes.string_at(base, len(data)) == bytes(after)


@pytest.mark.parametrize("prototype", [False, True])
def test_linear3_dispatch_snapshot_aliases_and_guards(request, sandbox, prototype):
    lib = request.getfixturevalue(
        "prototype_linear3_contract_native" if prototype else "linear3_contract_native")
    base, _ = sandbox
    dispatcher = api(lib, "sf_recovered_callbacks", [
        ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
        ctypes.POINTER(ctypes.c_uint32)], ctypes.c_int32)
    setter = api(lib, "sf_test_linear3_provider_hook", [CONTRACT], None)
    arguments = (ctypes.c_uint32 * 2)(base, MASK)
    result = ctypes.c_uint32(0xBAD00BAD)
    for count, pointer in [(0, arguments), (1, arguments), (2, None)]:
        assert dispatcher(0x800DB3C4, count, pointer, ctypes.byref(result)) == -2
        assert result.value == 0xBAD00BAD
    for result_offset in [0, 4, 56, 128, None]:
        data = bytearray(range(160))
        struct.pack_into("<2I", data, 128, base, MASK)
        expected_words = transpose(data)
        calls = []

        @CONTRACT
        def hook(coefficients, word):
            calls.append((list(coefficients[:12]), word))
            ctypes.c_uint32.from_address(base + 128).value = 0
            ctypes.c_uint32.from_address(base + 132).value = 0
            return 0x80000001

        ctypes.memmove(base, bytes(data), len(data))
        setter(hook)
        try:
            output = (None if result_offset is None else
                      ctypes.cast(base + result_offset, ctypes.POINTER(ctypes.c_uint32)))
            assert dispatcher(
                0x800DB3C4, 2,
                ctypes.cast(base + 128, ctypes.POINTER(ctypes.c_uint32)), output) == 1
        finally:
            setter(CONTRACT())
        struct.pack_into("<2I", data, 128, 0, 0)
        if result_offset is not None:
            struct.pack_into("<I", data, result_offset, 0x80000001)
        assert calls == [(expected_words, MASK)]
        assert ctypes.string_at(base, len(data)) == bytes(data)
