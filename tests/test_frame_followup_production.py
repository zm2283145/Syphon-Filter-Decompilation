"""Three MAIN frame callers through actual production tokens and dispatch.

Opaque providers and ordinary RAM/single-thread native validity boundaries are
explicit. No calls.c/interface_calls token or dispatcher substitutes are linked.
"""
import ctypes
import hashlib
import json
from pathlib import Path
import random
import struct
import subprocess
import sys
import uuid

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tests')]
from build_frame_dispatch import BODY_SHA256, EXPECTED, bind_library, build, production_projection
from compare_builds import exe_info
from mips_leaf import execute

U32 = ctypes.c_uint32
MASK = 0xFFFFFFFF
GUEST = 0x80000000
SIZE = 0x200000
PROVIDER = ctypes.CFUNCTYPE(U32, U32, ctypes.c_size_t, ctypes.c_size_t, ctypes.c_size_t)
IMAGES = {
    False: ('retail-1.0', 'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'),
    True: ('prototype-1998-11-11', 'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'),
}


def api(lib, name, args, result=U32):
    function = getattr(lib, name)
    function.argtypes, function.restype = args, result
    return function


@pytest.fixture(scope='module', params=[False, True], ids=['US', 'prototype'])
def frame_production(request):
    path, receipt = build(prototype=request.param)
    ram = ctypes.create_string_buffer(SIZE)
    lib = bind_library(path, ram)
    return lib, receipt, ram, path, request.param


def test_source_selection_is_actual_core_then_actual_page_fallback():
    source, receipt = production_projection()
    assert all(v == ['src/xport/recovered/callbacks.c'] for v in receipt['target_owners'].values())
    assert all(v == ['src/xport/game_callbacks_5.c'] for v in receipt['later_fallback_owners'].values())
    assert receipt['actual_sf_draft_call_source'] == 'src/xport/game_callbacks.c'
    assert receipt['actual_runtime_bridge_source'] == 'src/xport/game_draft_runtime.c'
    assert not receipt['host_token_adapter_used'] and not receipt['interface_calls_dependency_stub_used']
    assert {f['name']: f['sha256'] for f in receipt['fragments'] if f.get('name') in BODY_SHA256} == BODY_SHA256
    assert len([f for f in receipt['fragments'] if f.get('name', '').startswith('sf_callbacks_page_')]) == 8
    assert 'sf_native_tags[10]' in source


def test_actual_token_mapper_guest_and_high_native_roundtrip(frame_production):
    lib, _, ram, _, _ = frame_production
    ptr = api(lib, 'sf_draft_guest_ptr', [U32], ctypes.c_void_p)
    encode = api(lib, 'sf_draft_guest_address', [ctypes.c_void_p])
    native_ptr = api(lib, 'sf_draft_native_pointer', [U32], ctypes.c_void_p)
    assert ptr(0) is None
    assert ptr(GUEST + 0x20000) == ctypes.addressof(ram) + 0x20000
    assert encode(ctypes.addressof(ram) + 0x20000) == GUEST + 0x20000
    assert ptr(0x1F800000) is None
    storage = (U32 * 3)(1, 0x80000000, MASK)
    address = ctypes.addressof(storage)
    if address <= MASK:
        pytest.skip('High pointer representation requires address above4GiB')
    api(lib, 'sf_test_bind_native_span', [ctypes.c_void_p, ctypes.c_size_t], None)(address, ctypes.sizeof(storage))
    token = encode(address)
    assert token and ptr(token) == native_ptr(token) == address
    assert ptr(token + 12) is None
    api(lib, 'sf_test_bind_native_span', [ctypes.c_void_p, ctypes.c_size_t], None)(None, 0)


@pytest.mark.parametrize('name', EXPECTED)
@pytest.mark.parametrize('path', ['native', 'guest', 'production_dispatch'])
def test_original_callers_real_tokens_full_RAM_order_and_mutation(frame_production, name, path):
    lib, _, host, _, proto = frame_production
    version, image_hash = IMAGES[proto]
    original = ROOT / 'analysis' / version / 'extracted/SCUS_942.40'
    if not original.is_file():
        pytest.skip('Local original executable not supplied')
    image = exe_info(original)
    assert image['sha256'] == image_hash
    retail, prototype, extent, arity = EXPECTED[name]
    entry = prototype if proto else retail
    code = image['data'][entry - image['load']:entry - image['load'] + extent]
    matching = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    record = next(f for f in matching['functions'] if f['name'] == name)
    assert hashlib.sha256(code).hexdigest() == record['prototype_target_sha256' if proto else 'target_sha256']
    provider_entry = (0x800D57F4 if proto else 0x800DBBD4) if name == 'EGSFrameTransformPoint' else (0x800D5600 if proto else 0x800DB9E0)
    apply_entry = 0x800E4A44 if proto else 0x800EADF4
    host_base = ctypes.addressof(host)
    encode = api(lib, 'sf_draft_guest_address', [ctypes.c_void_p])
    ptr = api(lib, 'sf_draft_guest_ptr', [U32], ctypes.c_void_p)
    native_ptr = api(lib, 'sf_draft_native_pointer', [U32], ctypes.c_void_p)
    dispatch = api(lib, 'sf_test_actual_frame_dispatch', [U32, U32, ctypes.POINTER(U32)])
    set_provider = api(lib, 'sf_test_frame_provider', [PROVIDER], None)
    count = api(lib, 'sf_test_frame_provider_calls', [])
    if path == 'native':
        types = [U32, U32] + [ctypes.c_void_p] * 3 if arity == 5 else [ctypes.c_void_p, U32, U32, ctypes.c_void_p]
    else:
        types = [U32] * arity
    function = api(lib, ('sf_' if path == 'guest' else '') + name, types) if path != 'production_dispatch' else None
    rng = random.Random(name + version)
    for case in range(128):
        before = bytearray(b'\xA5') * SIZE
        before[0x20000:0x24000] = rng.randbytes(0x4000)
        frame = [0, GUEST + 0x20100, GUEST + 0x20400][case % 3]
        relative = [GUEST + 0x20400, 0, frame][(case // 3) % 3]
        axes = [GUEST + 0x20800, GUEST + 0x20900, GUEST + 0x20A00]
        if case % 4 == 1:
            axes = [GUEST + 0x20800] * 3
        elif case % 4 == 2:
            axes = [GUEST + 0x20800, GUEST + 0x20804, GUEST + 0x20808]
        elif case % 4 == 3:
            axes = [GUEST + 0x20408, GUEST + 0x20404, GUEST + 0x20400]
        point = GUEST + 0x20800
        output = [GUEST + 0x20B00, point, point + 4, GUEST + 0x20100, GUEST + 0x20400][case % 5]
        args = [frame, relative, *axes] if arity == 5 else [point, frame, relative, output]
        returned = [0, 1, MASK, 0x80000000, 0x7FFFFFFF, rng.getrandbits(32)][case % 6]
        matrix = bytearray(rng.randbytes(32))
        for i in range(9):
            struct.pack_into('<H', matrix, 2 * i, [0, 1, 0x7FFF, 0x8000, 0xFFFF, rng.getrandbits(16)][(case + i) % 6])
        written = [rng.getrandbits(32) for _ in range(3)]
        translation = [rng.getrandbits(32) for _ in range(3)]
        expected_ram = before.copy()
        expected_events, actual_events, errors, scratch = [], [], [], []
        def matrix_hook(arguments, memory, memory_base):
            a, b, m = arguments[:3]
            assert (a, b) == (frame, relative)
            scratch.append(m)
            expected_events.append((2 if name == 'EGSFrameTransformPoint' else 1, a, b, 'scratch'))
            if frame:
                struct.pack_into('<I', expected_ram, frame - GUEST, 0x13570000 ^ case)
            if relative:
                struct.pack_into('<I', expected_ram, relative - GUEST, 0x24680000 ^ case)
            memory[m - memory_base:m - memory_base + 32] = matrix
            return returned
        def apply_hook(arguments, memory, memory_base):
            m, p, o = arguments[:3]
            assert (m, p, o) == (scratch[0], point, output)
            expected_events.append((3, 'scratch', p, o))
            struct.pack_into('<3I', expected_ram, o - GUEST, *written)
            if case % 2:
                struct.pack_into('<3I', memory, m - memory_base + 20, *translation)
            return returned ^ MASK
        registers = []
        expected, _ = execute(code, entry, args, bytearray(0x2000), 0x0F000000,
                              stack_pointer=0x0F001F40, global_pointer=image['gp'], max_steps=512,
                              data_regions={GUEST: expected_ram}, hooks={provider_entry: matrix_hook, **({apply_entry: apply_hook} if arity == 4 else {})}, registers_out=registers)
        ctypes.memmove(host_base, bytes(before), SIZE)
        native_scratch = []
        def host_pointer(address):
            return host_base + address - GUEST if address else 0
        def guest_pointer(address):
            assert host_base <= address < host_base + SIZE
            return GUEST + address - host_base
        @PROVIDER
        def boundary(kind, a, b, c):
            try:
                if kind in (1, 2):
                    seen = (a, b) if kind == 2 else (guest_pointer(a) if a else 0, guest_pointer(b) if b else 0)
                    assert seen == (frame, relative)
                    native_scratch.append(c)
                    assert c > MASK and ptr(encode(c)) == native_ptr(encode(c)) == c
                    actual_events.append((kind, *seen, 'scratch'))
                    if frame:
                        ctypes.memmove(host_pointer(frame), struct.pack('<I', 0x13570000 ^ case), 4)
                    if relative:
                        ctypes.memmove(host_pointer(relative), struct.pack('<I', 0x24680000 ^ case), 4)
                    ctypes.memmove(c, bytes(matrix), 32)
                    return returned
                assert kind == 3 and (a, b, c) == (native_scratch[0], host_pointer(point), host_pointer(output))
                actual_events.append((3, 'scratch', guest_pointer(b), guest_pointer(c)))
                ctypes.memmove(c, struct.pack('<3I', *written), 12)
                if case % 2:
                    ctypes.memmove(a + 20, struct.pack('<3I', *translation), 12)
                return returned ^ MASK
            except BaseException as error:
                errors.append(repr(error))
                return 0
        set_provider(boundary)
        native_args = [frame, relative, *map(host_pointer, axes)] if arity == 5 else [host_pointer(point), frame, relative, host_pointer(output)]
        actual = function(*(native_args if path == 'native' else args)) if function else dispatch(retail, arity, (U32 * arity)(*args))
        assert not errors, (name, path, proto, case, errors)
        assert actual == expected, (name, path, proto, case, 'return')
        assert bytes(host) == expected_ram, (name, path, proto, case, 'full ordinary RAM')
        assert actual_events == expected_events, (name, path, proto, case, 'provider order/arguments')
        assert count() == (1 if arity == 5 else 2)
        assert registers[16:24] == [0] * 8 and registers[28] == image['gp'] and registers[29] == 0x0F001F40 and registers[30] == 0


@pytest.mark.parametrize('name', EXPECTED)
def test_actual_core_all_short_arities_and_null_preserve_result_before_helpers(frame_production, name):
    lib, _, ram, _, _ = frame_production
    target, _, _, required = EXPECTED[name]
    call = api(lib, 'sf_test_frame_core_callback', [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], ctypes.c_int32)
    count = api(lib, 'sf_test_frame_provider_calls', [])
    args = (U32 * required)()
    before = bytes(ram)
    calls = count()
    for length, values in [(n, args) for n in range(required)] + [(required, None)]:
        result = U32(0xDEADBEEF)
        assert call(target, length, values, ctypes.byref(result)) == -required
        assert result.value == 0xDEADBEEF and count() == calls and bytes(ram) == before


@pytest.mark.parametrize('name', EXPECTED)
def test_actual_sf_draft_call_fatal_arity_before_helpers_and_RAM(name):
    path, _ = build()
    for length in [*map(str, range(EXPECTED[name][3])), 'null']:
        output = path.parent / ('fatal-frame-' + uuid.uuid4().hex + '.json')
        run = subprocess.run([sys.executable, str(ROOT / 'tools/build_frame_dispatch.py'), '--failure', name + ':' + length, '--output', str(output)],
                             cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=40)
        assert run.returncode == 86, run.stdout
        receipt = json.loads(output.read_text())
        assert receipt['terminated'] and receipt['rejected_before_helpers_and_RAM']
        if length != 'null':
            assert 'requires at least' in receipt['diagnostic']
