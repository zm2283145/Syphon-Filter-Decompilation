"""Execute recovered activation and its callers with the real recursive callee.

Only the still-unverified default-mode routine is stubbed on both sides.
Separate caller-contract tests retain arbitrary activation ABI responses.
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
from matching_config import read_config

MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())
FUNCTIONS = {f['name']: f for f in MANIFEST['functions']}
MATCHING = read_config(ROOT / 'config/ps1_matching.json')
NAMES = ['CameraActivate', 'CameraActivateAndDisplay', 'GameCameraActivate', 'GameCameraActivateAndDisplay']


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', NAMES)
def test_activation_and_real_callee_chains(default_mode_contract_native, sandbox, psx_globals, build_name, implementation, name):
    native = default_mode_contract_native
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    image = exe_info(path)
    prototype = build_name.startswith('prototype')
    expected_hash = MANIFEST['prototype_exe_sha256'] if prototype else MANIFEST['retail_exe_sha256']
    assert image['sha256'] == expected_hash
    key = 'prototype' if prototype else 'retail'
    symbol_key = 'prototype' if prototype else 'address'
    assert image['gp'] == int(MATCHING['prototype_global_pointer' if prototype else 'global_pointer'], 16)
    all_symbols = {s['name']: s for s in MATCHING['global_symbols']}
    symbols = {name: all_symbols[name]
               for name in ('gCamera', 'gCameraList', 'sf_game_camera_control')}
    caller = FUNCTIONS[name]
    entry = int(caller[key], 16)
    default_entry = int(FUNCTIONS['GameCameraSetModeDefault'][key], 16)

    def original(fn):
        offset = int(fn[key], 16) - image['load']
        return image['data'][offset:offset+fn['size']]

    regions = {int(FUNCTIONS[n][key], 16): original(FUNCTIONS[n])
               for n in NAMES + ['GameCameraDisplay', 'CameraDisplay'] if n != name}
    base, size = sandbox
    camera, second_camera, display, second_display = [base+o for o in [0x100, 0x400, 0x800, 0x1000]]
    stack_top, observable_size = base+size-16, size-0x100
    global_addresses = {n: int(symbols[n][symbol_key], 16) for n in symbols}
    guest_addresses = {n: int(symbols[n]['address'], 16) for n in symbols}
    ram_base, ram_size = psx_globals
    assert all(ram_base <= guest_addresses[n] <= ram_base+ram_size-symbols[n]['size'] for n in symbols)
    for helper in ['sf_test_camera_control_address', 'sf_test_camera_list_address']:
        getattr(native, helper).argtypes = []
        getattr(native, helper).restype = ctypes.c_void_p
    control_pointer = native.sf_test_camera_control_address()
    list_pointer = native.sf_test_camera_list_address()
    native.sf_test_set_camera.argtypes = [ctypes.c_uint32]
    native.sf_test_set_camera.restype = None
    native.sf_test_get_camera.argtypes = []
    native.sf_test_get_camera.restype = ctypes.c_uint32
    native.sf_test_configure_default_mode.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.c_int32]
    native.sf_test_configure_default_mode.restype = None
    native.sf_test_default_mode_calls.argtypes = []
    native.sf_test_default_mode_calls.restype = ctypes.c_uint32
    native.sf_test_default_mode_argument.argtypes = [ctypes.c_uint32]
    native.sf_test_default_mode_argument.restype = ctypes.c_uint32
    function = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    function.argtypes = ([ctypes.c_void_p, ctypes.c_uint8] if name.startswith('Camera') and implementation == 'native_layout'
                         else [ctypes.c_int32, ctypes.c_uint8] if name == 'CameraActivate'
                         else [ctypes.c_uint32, ctypes.c_uint8] if name == 'CameraActivateAndDisplay'
                         else [ctypes.c_uint8, ctypes.c_uint32])
    function.restype = ctypes.c_uint32
    rng = random.Random(name + 'real_activation')
    modes = [0, 1, 2, 255, 256, 257, 0xffffff01, 0xffffffff]
    for case in range(256):
        data = bytearray(rng.randbytes(size))
        control = bytearray(rng.randbytes(symbols['sf_game_camera_control']['size']))
        enabled = modes[(case // 24) % len(modes)] if case < 192 else rng.getrandbits(32)
        owner = [0, camera, second_camera][(case // 8) % 3]
        argument_camera = [0, camera, second_camera][case % 3]
        if name == 'CameraActivate' and case >= 192:
            argument_camera = rng.getrandbits(32)  # Activation never dereferences the camera itself.
        object_arg = [0, 0, base+0x1800, 0xffffffff][case % 4]
        cached = base+0x1c00 if case % 5 else 0
        current_mode = [-1, 0, 3, -0x80000000][(case // 3) % 4]
        replace_pointer, new_camera, new_mode = case % 3 == 0, second_camera if case % 7 else 0, 7
        candidates = [0, camera, second_camera, 0xffffffff]
        slots = bytearray(struct.pack('<II', candidates[case % 4], candidates[(case // 4) % 4]))
        if case >= 192:
            slots[:] = struct.pack('<II', *(rng.choice(candidates) for _ in range(2)))
        for pointer, target in [(camera, display), (second_camera, second_display)]:
            struct.pack_into('<I', data, pointer-base, target if case % 4 else 0)
        for pointer in [display, second_display]:
            flags = (rng.getrandbits(16) & 0xfffe) | (0 if enabled & 255 == 1 else 1)
            struct.pack_into('<H', data, pointer-base+6, flags)
        struct.pack_into('<I', control, 0, cached)
        struct.pack_into('<i', control, 0x58, current_mode)
        expected_control, expected_slots = control.copy(), slots.copy()
        global_word = bytearray(struct.pack('<I', owner))

        def default_mode(arguments, memory, memory_base):
            assert arguments[:3] == (1, object_arg, 1)
            if replace_pointer:
                global_word[:] = struct.pack('<I', new_camera)
                struct.pack_into('<i', expected_control, 0x58, new_mode)
            return 0x13579bdf

        args = [argument_camera, enabled] if name.startswith('Camera') else [enabled, object_arg]
        trace, final = [], []
        expected, expected_memory = execute(original(caller), entry, args, data.copy(), base,
            max_steps=512, code_regions=regions,
            data_regions={global_addresses['gCamera']: global_word,
                          global_addresses['gCameraList']: expected_slots,
                          global_addresses['sf_game_camera_control']: expected_control},
            global_pointer=image['gp'], stack_pointer=stack_top,
            hooks={default_entry: default_mode}, call_trace=trace, registers_out=final)
        assert final[16:24] == [0]*8
        assert final[28] == image['gp'] and final[29] == stack_top
        ctypes.memmove(base, bytes(data), size)
        ctypes.memmove(control_pointer, bytes(control), len(control))
        ctypes.memmove(guest_addresses['sf_game_camera_control'], bytes(control), len(control))
        ctypes.memmove(list_pointer, bytes(slots), len(slots))
        ctypes.memmove(guest_addresses['gCameraList'], bytes(slots), len(slots))
        ctypes.c_uint32.from_address(guest_addresses['gCamera']).value = owner
        native.sf_test_set_camera(owner)
        native.sf_test_configure_default_mode(int(replace_pointer), new_camera, new_mode)
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            arguments = (ctypes.c_uint32 * 2)(*args)
            output = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), 2, arguments, ctypes.byref(output)) == 1
            actual = output.value
        else:
            actual = function(*args) & 0xffffffff
        assert actual == expected, (name, build_name, implementation, case)
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size]
        actual_control = control_pointer if implementation == 'native_layout' else guest_addresses['sf_game_camera_control']
        actual_slots = list_pointer if implementation == 'native_layout' else guest_addresses['gCameraList']
        assert ctypes.string_at(actual_control, len(control)) == expected_control
        assert ctypes.string_at(actual_slots, len(slots)) == expected_slots
        actual_camera = native.sf_test_get_camera() if implementation == 'native_layout' else ctypes.c_uint32.from_address(guest_addresses['gCamera']).value
        assert actual_camera == struct.unpack('<I', global_word)[0]
        default_events = [a for target, a in trace if target == default_entry]
        assert native.sf_test_default_mode_calls() == len(default_events)
        if default_events:
            assert tuple(native.sf_test_default_mode_argument(i) for i in range(3)) == default_events[0][:3]
