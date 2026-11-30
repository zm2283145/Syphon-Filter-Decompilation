"""Execute the original caller/display code with one explicit activation stub.

This module isolates caller contracts despite the callee now being recovered.
Both sides receive the same arbitrary activation result and pointer side effect.
Real display instructions execute on the MIPS side; native and guest C execute
the verified adapter. test_camera_activation checks the actual activation chain.
"""
import ctypes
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
MATCHING = json.loads((ROOT / 'config/ps1_matching.json').read_text())


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
def test_activation_then_display_against_original_calls(caller_contract_native, sandbox, build_name, implementation):
    native = caller_contract_native
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    image = exe_info(path)
    prototype = build_name.startswith('prototype')
    expected_hash = MANIFEST['prototype_exe_sha256'] if prototype else MANIFEST['retail_exe_sha256']
    assert image['sha256'] == expected_hash
    address_key = 'prototype' if prototype else 'retail'
    caller = FUNCTIONS['CameraActivateAndDisplay']
    display_fn = FUNCTIONS['CameraDisplay']
    activation = next(f for f in MATCHING['functions'] if f['name'] == 'CameraActivate')
    activation = dict(activation, prototype=FUNCTIONS['CameraActivate']['prototype'])
    entry = int(caller[address_key], 16)
    display_entry = int(display_fn[address_key], 16)
    activation_entry = int(activation['prototype' if prototype else 'address'], 16)

    def original(fn):
        offset = int(fn[address_key], 16) - image['load']
        return image['data'][offset:offset + fn['size']]

    base, size = sandbox
    camera, display, replacement = [base + offset for offset in [0x100, 0x800, 0x1000]]
    stack_top = base + size - 16
    observable_size = size - 0x100  # Dedicated MIPS scratch stack is not a C object.
    native.sf_test_configure_activation.argtypes = [ctypes.c_uint32] * 3
    native.sf_test_configure_activation.restype = None
    for name in ['calls', 'camera', 'mode']:
        fn = getattr(native, 'sf_test_activation_' + name)
        fn.argtypes = []
        fn.restype = ctypes.c_uint32
    function = getattr(native, 'CameraActivateAndDisplay' if implementation == 'native_layout' else 'sf_CameraActivateAndDisplay')
    function.argtypes = [ctypes.c_void_p, ctypes.c_uint8]
    function.restype = ctypes.c_uint32
    rng = random.Random('CameraActivateAndDisplay')
    results = [0, 1, 2, 255, 256, 257, 0xffffffff, 0x80000001, 0xffffff01]
    modes = [0, 1, 2, 255, 256, 257, 0xffffffff, 0x80000001]
    for case in range(128):
        data = bytearray(rng.randbytes(size))
        owner = camera if case % 7 else 0
        mode = modes[case % len(modes)] if case < 64 else rng.getrandbits(32)
        result = results[case % len(results)] if case < 96 else rng.getrandbits(32)
        replace = case % 3 == 0
        new_display = replacement if case % 5 else 0
        struct.pack_into('<I', data, camera - base, display if case % 4 else 0)
        # Make a valid display call visibly flip its flag, rather than relying
        # on random data that could already have the requested state.
        for candidate in [display, replacement]:
            flags = (rng.getrandbits(16) & 0xfffe) | (0 if mode & 255 == 1 else 1)
            struct.pack_into('<H', data, candidate-base+6, flags)

        def activate(arguments, memory, memory_base):
            assert arguments[:2] == (owner, mode & 255)
            if replace and owner:
                struct.pack_into('<I', memory, owner-memory_base, new_display)
            return result

        trace, final_registers = [], []
        expected, expected_memory = execute(original(caller), entry, [owner, mode], data.copy(), base,
            code_regions={display_entry: original(display_fn)}, hooks={activation_entry: activate},
            stack_pointer=stack_top, call_trace=trace, registers_out=final_registers)
        assert final_registers[16:24] == [0] * 8  # s0-s7 restored after clobbering calls.
        assert final_registers[29] == stack_top
        assert final_registers[30] == 0
        expected_targets = [activation_entry] + ([display_entry] if result & 255 == 1 else [])
        assert [target for target, _ in trace] == expected_targets
        assert all(arguments[:2] == (owner, mode & 255) for _, arguments in trace)
        ctypes.memmove(base, bytes(data), size)
        native.sf_test_configure_activation(result, int(replace), new_display)
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            arguments = (ctypes.c_uint32 * 2)(owner, mode)
            output = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), 2, arguments, ctypes.byref(output)) == 1
            actual = output.value
        else:
            actual = function(owner, mode)
        assert actual == expected, (build_name, implementation, case)
        assert native.sf_test_activation_calls() == 1
        assert native.sf_test_activation_camera() == owner
        assert native.sf_test_activation_mode() == mode & 255
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size], (build_name, implementation, case)
