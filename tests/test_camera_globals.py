"""Check original global/GP addressing against native and guest camera code."""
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
from matching_config import read_config

MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())
FUNCTIONS = {f['name']: f for f in MANIFEST['functions']}
MATCHING = read_config(ROOT / 'config/ps1_matching.json')


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
def test_global_camera_display(native, sandbox, psx_globals, build_name, implementation):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    image = exe_info(path)
    prototype = build_name.startswith('prototype')
    expected_hash = MANIFEST['prototype_exe_sha256'] if prototype else MANIFEST['retail_exe_sha256']
    assert image['sha256'] == expected_hash
    assert image['gp'] == int(MATCHING['prototype_global_pointer' if prototype else 'global_pointer'], 16)
    key = 'prototype' if prototype else 'retail'
    caller, display_fn = FUNCTIONS['GameCameraDisplay'], FUNCTIONS['CameraDisplay']
    symbol = next(s for s in MATCHING['global_symbols'] if s['name'] == 'gCamera')
    global_address = int(symbol['prototype' if prototype else 'address'], 16)
    guest_global_address = int(symbol['address'], 16)
    ram_base, ram_size = psx_globals
    assert ram_base <= guest_global_address < ram_base + ram_size - 3

    def original(fn):
        offset = int(fn[key], 16) - image['load']
        return image['data'][offset:offset+fn['size']]

    entry, display_entry = int(caller[key], 16), int(display_fn[key], 16)
    base, size = sandbox
    camera, display = base + 0x100, base + 0x800
    stack_top = base + size - 16
    observable_size = size - 0x100
    native.sf_test_set_camera.argtypes = [ctypes.c_uint32]
    native.sf_test_set_camera.restype = None
    function = getattr(native, 'GameCameraDisplay' if implementation == 'native_layout' else 'sf_GameCameraDisplay')
    function.argtypes = [ctypes.c_uint8 if implementation == 'native_layout' else ctypes.c_int8]
    function.restype = ctypes.c_int32
    rng = random.Random('GameCameraDisplay')
    modes = [0, 1, 2, 127, 128, 255, 256, 257, 0xffffffff, 0x80000001]
    for case in range(128):
        data = bytearray(rng.randbytes(size))
        owner = camera if case % 5 else 0
        mode = modes[case % len(modes)] if case < 64 else rng.getrandbits(32)
        struct.pack_into('<I', data, camera-base, display if case % 3 else 0)
        flags = (rng.getrandbits(16) & 0xfffe) | (0 if mode & 255 == 1 else 1)
        struct.pack_into('<H', data, display-base+6, flags)
        global_word = bytearray(struct.pack('<I', owner))
        trace, final = [], []
        expected, expected_memory = execute(original(caller), entry, [mode], data.copy(), base,
            code_regions={display_entry: original(display_fn)}, data_regions={global_address: global_word},
            global_pointer=image['gp'], stack_pointer=stack_top, call_trace=trace, registers_out=final)
        assert [(target, args[:2]) for target, args in trace] == [(display_entry, (owner, mode & 255))]
        assert final[28] == image['gp'] and final[29] == stack_top
        assert final[16:24] == [0] * 8
        assert global_word == struct.pack('<I', owner)
        ctypes.memmove(base, bytes(data), size)
        native.sf_test_set_camera(owner)
        ctypes.c_uint32.from_address(guest_global_address).value = owner
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            arguments = (ctypes.c_uint32 * 1)(mode)
            result = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), 1, arguments, ctypes.byref(result)) == 1
            actual = result.value
        else:
            actual = function(mode) & 0xffffffff
        assert actual == expected, (build_name, implementation, case)
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size]
        assert ctypes.c_uint32.from_address(guest_global_address).value == owner


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', ['GameCameraActivate', 'GameCameraActivateAndDisplay'])
def test_global_camera_activation(caller_contract_native, sandbox, psx_globals, build_name, implementation, name):
    native = caller_contract_native
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    image = exe_info(path)
    prototype = build_name.startswith('prototype')
    expected_hash = MANIFEST['prototype_exe_sha256'] if prototype else MANIFEST['retail_exe_sha256']
    assert image['sha256'] == expected_hash
    assert image['gp'] == int(MATCHING['prototype_global_pointer' if prototype else 'global_pointer'], 16)
    key = 'prototype' if prototype else 'retail'
    symbol_key = 'prototype' if prototype else 'address'
    caller = FUNCTIONS[name]
    symbols = {s['name']: s for s in MATCHING['global_symbols']}
    g_address = int(symbols['gCamera'][symbol_key], 16)
    state_address = int(symbols['sf_game_camera_control'][symbol_key], 16)
    guest_g = int(symbols['gCamera']['address'], 16)
    guest_state = int(symbols['sf_game_camera_control']['address'], 16)
    state_size = symbols['sf_game_camera_control']['size']
    externals = {f['name']: f for f in MATCHING['external_functions']}
    activation_entry = int(FUNCTIONS['CameraActivate'][key], 16)
    default_entry = int(FUNCTIONS['GameCameraSetModeDefault'][key], 16)
    entry = int(caller[key], 16)

    def original(fn):
        offset = int(fn[key], 16) - image['load']
        return image['data'][offset:offset+fn['size']]

    regions = {int(FUNCTIONS[n][key], 16): original(FUNCTIONS[n])
               for n in ['GameCameraActivate', 'GameCameraDisplay', 'CameraDisplay'] if n != name}
    base, size = sandbox
    camera, second_camera, display, second_display = [base+o for o in [0x100, 0x400, 0x800, 0x1000]]
    stack_top, observable_size = base+size-16, size-0x100
    function = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    function.argtypes = [ctypes.c_uint8 if implementation == 'native_layout' or name == 'GameCameraActivate' else ctypes.c_int8,
                         ctypes.c_uint32 if implementation == 'native_layout' else ctypes.c_int32]
    function.restype = ctypes.c_int32
    native.sf_test_set_camera.argtypes = [ctypes.c_uint32]
    native.sf_test_set_camera.restype = None
    native.sf_test_get_camera.argtypes = []
    native.sf_test_get_camera.restype = ctypes.c_uint32
    native.sf_test_camera_control_address.argtypes = []
    native.sf_test_camera_control_address.restype = ctypes.c_void_p
    control_pointer = native.sf_test_camera_control_address()
    native.sf_test_configure_activation.argtypes = [ctypes.c_uint32]*3
    native.sf_test_configure_activation.restype = None
    native.sf_test_configure_default_mode.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.c_int32]
    native.sf_test_configure_default_mode.restype = None
    for field in ['calls', 'camera', 'mode']:
        getter = getattr(native, 'sf_test_activation_' + field)
        getter.argtypes = []
        getter.restype = ctypes.c_uint32
    native.sf_test_default_mode_calls.argtypes = []
    native.sf_test_default_mode_calls.restype = ctypes.c_uint32
    native.sf_test_default_mode_argument.argtypes = [ctypes.c_uint32]
    native.sf_test_default_mode_argument.restype = ctypes.c_uint32
    rng = random.Random(name)
    modes = [0, 1, 2, 127, 128, 255, 256, 257, 0xffffffff, 0x80000001]
    results = [0, 1, 2, 255, 256, 257, 0xffffffff, 0x80000001, 0xffffff01]
    for case in range(128):
        data = bytearray(rng.randbytes(size))
        control = bytearray(rng.randbytes(state_size))
        mode = modes[case % len(modes)] if case < 64 else rng.getrandbits(32)
        object_arg = [0, 0, base+0x1800, 0xffffffff][case % 4]
        cached_object = base+0x1c00 if (case // 3) % 2 else 0
        current_mode = [0xffffffff, 0, 3, 0x7fffffff, 0x80000000][(case // 16) % 5]
        owner = camera if case % 5 else 0
        result = results[case % len(results)] if case < 96 else rng.getrandbits(32)
        replace_pointer = case % 3 == 0
        new_camera = second_camera if case % 7 else 0
        new_mode = 7
        replace_display = case % 4 == 0
        new_display = second_display if case % 6 else 0
        struct.pack_into('<I', data, camera-base, display if case % 4 else 0)
        struct.pack_into('<I', data, second_camera-base, second_display if case % 6 else 0)
        for candidate in [display, second_display]:
            flags = (rng.getrandbits(16) & 0xfffe) | (0 if mode & 255 == 1 else 1)
            struct.pack_into('<H', data, candidate-base+6, flags)
        struct.pack_into('<I', control, 0, cached_object)
        struct.pack_into('<I', control, 0x58, current_mode)
        expected_control = control.copy()
        global_word = bytearray(struct.pack('<I', owner))

        def default_mode(arguments, memory, memory_base):
            assert arguments[:3] == (1, object_arg, 1)
            if replace_pointer:
                global_word[:] = struct.pack('<I', new_camera)
                struct.pack_into('<I', expected_control, 0x58, new_mode)
            return 0x13579bdf

        def activate(arguments, memory, memory_base):
            current_camera = struct.unpack('<I', global_word)[0]
            assert arguments[:2] == (current_camera, mode & 255)
            if replace_display and current_camera:
                struct.pack_into('<I', memory, current_camera-memory_base, new_display)
            return result

        trace, final = [], []
        expected, expected_memory = execute(original(caller), entry, [mode, object_arg], data.copy(), base,
            code_regions=regions, data_regions={g_address: global_word, state_address: expected_control},
            global_pointer=image['gp'], stack_pointer=stack_top,
            hooks={default_entry: default_mode, activation_entry: activate}, call_trace=trace, registers_out=final)
        activation_events = [a for target, a in trace if target == activation_entry]
        default_events = [a for target, a in trace if target == default_entry]
        if name == 'GameCameraActivateAndDisplay':
            assert sum(target == int(FUNCTIONS['GameCameraDisplay'][key], 16) for target, _ in trace) == 1
        assert final[16:24] == [0]*8
        assert final[28] == image['gp'] and final[29] == stack_top
        ctypes.memmove(base, bytes(data), size)
        ctypes.memmove(control_pointer, bytes(control), state_size)
        ctypes.memmove(guest_state, bytes(control), state_size)
        ctypes.c_uint32.from_address(guest_g).value = owner
        native.sf_test_set_camera(owner)
        native.sf_test_configure_activation(result, int(replace_display), new_display)
        native.sf_test_configure_default_mode(int(replace_pointer), new_camera, new_mode)
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            arguments = (ctypes.c_uint32 * 2)(mode, object_arg)
            output = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), 2, arguments, ctypes.byref(output)) == 1
            actual = output.value
        else:
            actual = function(mode, object_arg) & 0xffffffff
        assert actual == expected, (name, build_name, implementation, case)
        assert native.sf_test_activation_calls() == len(activation_events)
        if activation_events:
            assert (native.sf_test_activation_camera(), native.sf_test_activation_mode()) == activation_events[0][:2]
        assert native.sf_test_default_mode_calls() == len(default_events)
        if default_events:
            assert tuple(native.sf_test_default_mode_argument(i) for i in range(3)) == default_events[0][:3]
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size]
        actual_control = control_pointer if implementation == 'native_layout' else guest_state
        assert ctypes.string_at(actual_control, state_size) == expected_control
        actual_camera = native.sf_test_get_camera() if implementation == 'native_layout' else ctypes.c_uint32.from_address(guest_g).value
        assert actual_camera == struct.unpack('<I', global_word)[0]
