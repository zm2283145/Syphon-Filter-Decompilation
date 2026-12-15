"""Real movement handlers, scalar clamp, add wrappers and component copy.

All reconstructed callees execute their actual original instructions. Only
three unverified larger setters are hooked, with visible ABI/memory effects.
"""
import ctypes
import itertools
import json
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from compare_builds import exe_info
from mips_leaf import execute

MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())
FUNCTIONS = {f['name']: f for f in MANIFEST['functions']}
NAMES = ['sub_80018C6C', 'CameraMoveSetTarget', 'CameraMoveSetDirection', 'CameraMoveAddTarget',
         'CameraMoveSetScalarClamped', 'CameraMoveAddScalar', 'CameraMoveAddVector', 'CameraMoveAddAngle', 'CameraMoveSnapToTarget']
VALUES = [0, 1, 2, 0x7fffffff, 0x80000000, 0xffffffff, 0x12345678]


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', NAMES)
def test_orientation_chain_against_original(orientation_contract_native, sandbox, build_name, implementation, name):
    native = orientation_contract_native
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype = build_name.startswith('prototype')
    image = exe_info(path)
    assert image['sha256'] == MANIFEST['prototype_exe_sha256' if prototype else 'retail_exe_sha256']
    key = 'prototype' if prototype else 'retail'
    def original(symbol):
        metadata = FUNCTIONS[symbol]
        entry = int(metadata[key], 16)
        offset = entry-image['load']
        return entry, image['data'][offset:offset+metadata.get('prototype_size', metadata['size'])]
    entry, code = original(name)
    regions = dict(original(n) for n in [*NAMES, 'CameraMoveReadValue'])
    # These setters are now reconstructed, while this separate caller profile
    # deliberately replaces them with arbitrary response/mutation contracts.
    bindings = {symbol: int(FUNCTIONS[symbol][key], 16) for symbol in
                ['CameraMoveSetVectorClamped', 'CameraMoveSetAngleClamped', 'CameraMoveSetAngleFromDirection']}
    base, size = sandbox
    channel = base+0x100
    stack_top = base+size-0x40
    native.sf_test_orientation_configure.argtypes = [ctypes.c_uint32]
    native.sf_test_orientation_configure.restype = None
    native.sf_test_orientation_count.argtypes = []
    native.sf_test_orientation_count.restype = ctypes.c_uint32
    native.sf_test_orientation_event.argtypes = [ctypes.c_uint32, ctypes.c_uint32]
    native.sf_test_orientation_event.restype = ctypes.c_uint32
    fn = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    fn.argtypes = (([ctypes.c_int32] if name == 'sub_80018C6C' else []) + [ctypes.c_void_p]*2
                   if implementation == 'native_layout' else [ctypes.c_uint32]*FUNCTIONS[name]['argument_count'])
    fn.restype = ctypes.c_uint32
    dispatcher = native.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    if name in NAMES[:4]:
        # Sweep command/format dispatch and explicit unsupported values.
        cases = ((fmt, enabled, scratch_offset, response, variant, command)
                 for fmt, command, response, scratch_offset in itertools.product(
                     [0, 1, 2, 3, 0x7fffffff, 0x80000000, 0xffffffff],
                     [0, 1, 2, 3, 4, 0xffffffff, 0x80000000, 0x7fffffff] if name == 'sub_80018C6C' else [0],
                     [0, 1, 0x100, 0x101, 0x7fffffff, 0x80000000, 0xffffffff], [0x200, 0x100, 0x40, 0])
                 for enabled, variant in [(response & 255, (scratch_offset // 16) % 7)])
    else:
        # Signed limits (including inverted limits), exact-byte enable modes,
        # overlapping controls, null components, wrapping additions and masks.
        cases = ((*case, 0) for case in itertools.product(
            [0, 1, 2, 3, 0xffffffff], [0, 1, 2, 255], [0x200, 0x100, 0x40, 0],
            [0, 1, 0x100, 0x101, 0xffffffff], range(7)))
    # Also target stores that can overwrite a later component mask or the
    # enabled byte itself. Coarse disjoint/same-buffer layouts miss these.
    overlap_offsets = [0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c,
                       0x30, 0x34, 0x38, 0x3c, 0x44, 0x48, 0x4c, 0x50,
                       0x54, 0x60, 0x64, 0x80, 0x88, 0x8c, 0x90, 0x94]
    component_offsets = [-1, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x8c, 0x9c, 4]
    extra = (([0, 1, 2, 3, 0xffffffff][i // 24 % 5], [0, 1, 255][i // 5 % 3],
              overlap_offsets[i % len(overlap_offsets)], [0xffffff01, 0x100, 0xffffffff][i % 3],
              i % 7, [0, 1, 2, 3, 4, 0xffffffff][i // 5 % 6],
              component_offsets[i % len(component_offsets)] if name == 'CameraMoveSnapToTarget' else None)
             for i in range(256))
    cases = itertools.chain(((*case, None) for case in cases), extra)
    rng = random.Random(name+'orientation_chain')
    for index, (fmt, enabled, scratch_offset, response, variant, command, component_offset) in enumerate(cases):
        initial = bytearray(size)
        initial[:0x600] = rng.randbytes(0x600)
        scratch = channel+scratch_offset
        def put(address, value):
            struct.pack_into('<I', initial, address-base, value)
        put(channel+4, fmt)
        for i in range(3):
            put(scratch+8+4*i, VALUES[(variant+i) % 7])
            put(channel+0x9c+4*i, VALUES[(variant+i+2) % 7])
            put(channel+0xac+4*i, VALUES[(variant+i+4) % 7])
            put(scratch+0x1c+4*i, [0, 1, 2, 0xffffffff][(variant+i) % 4])
        initial[scratch-base+0x2c] = enabled
        components = 0 if variant == 6 else scratch+0x1c
        if component_offset is not None:
            components = 0 if component_offset == -1 else channel+component_offset
            if components:
                for i in range(3):
                    put(components+4*i, [1, 1, 2, 0xffffffff][(variant+i) % 4])
        args = ([command, channel, scratch] if name == 'sub_80018C6C' else
                [channel, components if name == 'CameraMoveSnapToTarget' else scratch])
        events = []
        def hook(kind):
            def invoke(arguments, memory, memory_base):
                owner, packet = arguments[:2]
                events.append((kind, owner, packet))
                memory[owner-base] ^= kind
                memory[packet-base+0x2d] ^= kind+0x40
                return response
            return invoke
        hooks = {bindings[symbol]: hook(kind) for kind, symbol in enumerate(
                 ['CameraMoveSetVectorClamped', 'CameraMoveSetAngleClamped', 'CameraMoveSetAngleFromDirection'], 1)}
        registers = []
        expected, after = execute(code, entry, args, initial.copy(), base, max_steps=1024,
                                  code_regions=regions, hooks=hooks, stack_pointer=stack_top,
                                  global_pointer=image['gp'], registers_out=registers)
        assert registers[16:24] == [0]*8 and registers[30] == 0
        assert registers[28] == image['gp'] and registers[29] == stack_top
        ctypes.memmove(base, bytes(initial), size)
        native.sf_test_orientation_configure(response)
        if implementation == 'xport_dispatch':
            output = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(FUNCTIONS[name]['retail'], 16), len(args),
                              (ctypes.c_uint32*len(args))(*args), ctypes.byref(output)) == 1
            actual = output.value
        else:
            actual = fn(*args)
        detail = (build_name, name, implementation, index, fmt, scratch_offset)
        assert actual == expected, detail
        assert ctypes.string_at(base, size-0x100) == after[:size-0x100], detail
        assert native.sf_test_orientation_count() == len(events), detail
        assert [tuple(native.sf_test_orientation_event(i, j) for j in range(3))
                for i in range(len(events))] == events, detail
