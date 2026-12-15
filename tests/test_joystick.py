"""Real joystick setter and camera call chains with versioned binding layouts.

Only the large, still-unverified camera apply routine is stubbed on both sides.
All other loaded callees execute original instructions or reconstructed C.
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
ENTRIES = ['GameSysJoystickSetMode', 'GameCameraRequestJoystickMode', 'GameCameraSetModeDefault',
           'GameCameraActivate', 'GameCameraActivateAndDisplay',
           'GameSysJoystickGetMode', 'GameCameraGetMode', 'GameCameraGetAction']
GETTERS = {'GameSysJoystickGetMode', 'GameCameraGetMode', 'GameCameraGetAction'}


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', ENTRIES)
def test_joystick_and_full_camera_chains(request, sandbox, psx_globals, build_name, implementation, name):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype = build_name.startswith('prototype')
    native = request.getfixturevalue('prototype_native' if prototype else 'native')
    image = exe_info(path)
    assert image['sha256'] == MANIFEST['prototype_exe_sha256' if prototype else 'retail_exe_sha256']
    key, symbol_key = ('prototype', 'prototype') if prototype else ('retail', 'address')
    assert image['gp'] == int(MATCHING['prototype_global_pointer' if prototype else 'global_pointer'], 16)
    symbols = {s['name']: s for s in MATCHING['global_symbols']}
    addresses = {n: int(s[symbol_key], 16) for n, s in symbols.items() if s.get(symbol_key) is not None}
    guest_addresses = {n: int(s['address'], 16) for n, s in symbols.items()}
    caller = FUNCTIONS[name]
    apply_fn = next(f for f in MATCHING['external_functions'] if f['name'] == 'GameCameraApplyMode')
    apply_entry = int(apply_fn[symbol_key], 16)
    stride, state_offset = (28, 0x14) if prototype else (24, 0x10)
    config_stride, table_size = 16 * stride, 8 * 16 * stride
    native.sf_test_joystick_record_stride.restype = ctypes.c_uint32
    native.sf_test_joystick_state_offset.restype = ctypes.c_uint32
    assert (native.sf_test_joystick_record_stride(), native.sf_test_joystick_state_offset()) == (stride, state_offset)

    def original(fn):
        offset = int(fn[key], 16) - image['load']
        return image['data'][offset:offset+fn['size']]

    regions = {int(FUNCTIONS[n][key], 16): original(FUNCTIONS[n]) for n in ENTRIES +
               ['GameCameraRequestModeBit', 'CameraActivate', 'CameraDisplay', 'GameCameraDisplay'] if n != name}
    base, size = sandbox
    camera, other_camera, display, other_display, contexts, priorities, joystick_modes = [base+o for o in [0x100, 0x400, 0x800, 0x1000, 0x2000, 0x2100, 0x2200]]
    stack_top, observable_size = base+size-16, size-0x100
    pointers = {}
    for field in ['camera_control', 'camera_list', 'joystick_control']:
        getter = getattr(native, 'sf_test_' + field + '_address')
        getter.argtypes, getter.restype = [], ctypes.c_void_p
        pointers[field] = getter()
    native.sf_test_set_camera.argtypes, native.sf_test_set_camera.restype = [ctypes.c_uint32], None
    native.sf_test_get_camera.argtypes, native.sf_test_get_camera.restype = [], ctypes.c_uint32
    native.sf_test_set_joystick_table.argtypes, native.sf_test_set_joystick_table.restype = [ctypes.c_uint32], None
    native.sf_test_configure_mode_dependencies.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.c_int32, ctypes.c_uint32, ctypes.c_uint32]
    native.sf_test_configure_mode_dependencies.restype = None
    native.sf_test_mode_event_count.argtypes, native.sf_test_mode_event_count.restype = [], ctypes.c_uint32
    native.sf_test_mode_event_field.argtypes, native.sf_test_mode_event_field.restype = [ctypes.c_uint32, ctypes.c_uint32], ctypes.c_uint32
    function = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    function.argtypes = ([] if name in GETTERS else [ctypes.c_int32] if name == 'GameSysJoystickSetMode' else
                         [ctypes.c_int32, ctypes.c_uint8 if implementation == 'native_layout' else ctypes.c_int8]
                         if name == 'GameCameraRequestJoystickMode' else [ctypes.c_uint8, ctypes.c_uint32, ctypes.c_int8]
                         if name == 'GameCameraSetModeDefault' else [ctypes.c_uint8, ctypes.c_uint32])
    function.restype = ctypes.c_uint32
    rng = random.Random(name + 'real_joystick')
    enables = [0, 1, 2, 255, 256, 257, 0xffffffff, 0x80000001]
    masks = [0, 1, 2, 1 << 12, 1 << 13, 1 << 20, 1 << 31, 0xffffffff]
    for case in range(256):
        data = bytearray(rng.randbytes(size))
        control = bytearray(rng.randbytes(symbols['sf_game_camera_control']['size']))
        joy = bytearray(rng.randbytes(12))
        bindings = bytearray(rng.randbytes(table_size))
        old_mode = case % 8
        new_mode = (case // 8) % 8
        enabled = enables[(case // 8) % len(enables)] if case < 192 else rng.getrandbits(32)
        request_mode = (case // 2) % 32
        owner = [camera, other_camera, 0][case % 3]
        object_arg = [0, 0, base+0x2800, 0xffffffff][case % 4]
        cached = base+0x2c00 if case % 5 else 0
        current_mode = [-1, 0, -1, 3][(case // 4) % 4]
        option = [0, 1, 127, 128, 255, 0xffffffff][case % 6]
        mode_mask = masks[(case // 3) % len(masks)] if case < 192 else rng.getrandbits(32)
        joy_mask = masks[(case // 5) % len(masks)] if case < 192 else rng.getrandbits(32)
        priority = [0, 1, 12, 13, 20, 21, 31, 32, 0xffffffff][case % 9]
        alias = case % 8 == 0 and name not in GETTERS and name != 'GameSysJoystickSetMode'
        for i in range(32):
            struct.pack_into('<I', data, priorities-base+4*i, priority if i in [0, request_mode] else rng.getrandbits(32))
        for i in range(21):
            struct.pack_into('<I', data, contexts-base+4*i, rng.getrandbits(32))
            struct.pack_into('<I', data, joystick_modes-base+4*i, rng.randrange(8))
        original_modes, guest_modes = joystick_modes, joystick_modes
        if alias:
            # The setter overwrites this selected table entry while copying
            # binding state. The caller must reload it after the real call.
            old_mode, enabled, current_mode, cached, joy_mask = 0, 1, -1, base+0x2c00, 1
            for i in [0, request_mode]:
                struct.pack_into('<I', data, priorities-base+4*i, 0)
            original_modes = addresses['mJoyBtnInfo'] + config_stride + state_offset
            guest_modes = guest_addresses['mJoyBtnInfo'] + config_stride + state_offset
            struct.pack_into('<I', bindings, state_offset, 0xfedcba98)
            struct.pack_into('<I', bindings, config_stride+state_offset, 1)
        candidates = [0, camera, other_camera, 0xffffffff]
        slots = bytearray(struct.pack('<II', candidates[(case // 2) % 4], candidates[(case // 8) % 4]))
        for pointer, target in [(camera, display), (other_camera, other_display)]:
            struct.pack_into('<I', data, pointer-base, target if case % 4 else 0)
        for pointer in [display, other_display]:
            struct.pack_into('<H', data, pointer-base+6, rng.getrandbits(16))
        struct.pack_into('<I', control, 0, cached)
        struct.pack_into('<I', control, 0x58, rng.getrandbits(32) if name in GETTERS else current_mode & 0xffffffff)
        struct.pack_into('<I', control, 0x60, rng.getrandbits(32))
        struct.pack_into('<I', control, 0x64, mode_mask)
        struct.pack_into('<I', control, 0x6c, joy_mask)
        struct.pack_into('<I', control, 0x78, contexts)
        struct.pack_into('<I', control, 0x7c, priorities)
        struct.pack_into('<I', control, 0x80, original_modes)
        struct.pack_into('<I', joy, 0, rng.getrandbits(32) if name == 'GameSysJoystickGetMode' else old_mode)
        struct.pack_into('<I', joy, 8, addresses['mJoyBtnInfo'] + old_mode*config_stride)
        expected_control, expected_slots, expected_joy, expected_bindings = control.copy(), slots.copy(), joy.copy(), bindings.copy()
        global_word = bytearray(struct.pack('<I', owner))
        mutate, new_camera, new_camera_mode, apply_result = case % 3 == 0, other_camera if case % 7 else 0, -7, rng.getrandbits(32)
        events = []

        def apply(arguments, memory, memory_base):
            events.append((1, arguments[0], arguments[1] & 255, arguments[2] & 255,
                           struct.unpack_from('<I', expected_control, 0)[0], struct.unpack_from('<I', expected_control, 0x64)[0]))
            if mutate:
                global_word[:] = struct.pack('<I', new_camera)
                struct.pack_into('<i', expected_control, 0x58, new_camera_mode)
            return apply_result

        args = ([] if name in GETTERS else [new_mode] if name == 'GameSysJoystickSetMode' else
                [request_mode, enabled] if name == 'GameCameraRequestJoystickMode' else
                [enabled, object_arg, option] if name == 'GameCameraSetModeDefault' else [enabled, object_arg])
        final = []
        expected, expected_memory = execute(original(caller), int(caller[key], 16), args, data.copy(), base,
            max_steps=1024, code_regions=regions, global_pointer=image['gp'], stack_pointer=stack_top,
            data_regions={addresses['gCamera']: global_word, addresses['gCameraList']: expected_slots,
                          addresses['sf_game_camera_control']: expected_control,
                          addresses['sf_joystick_control']: expected_joy, addresses['mJoyBtnInfo']: expected_bindings},
            hooks={apply_entry: apply}, registers_out=final)
        assert final[16:24] == [0]*8
        assert final[28] == image['gp'] and final[29] == stack_top
        ctypes.memmove(base, bytes(data), size)
        actual_control_input = control.copy()
        struct.pack_into('<I', actual_control_input, 0x80, guest_modes)
        actual_joy_input = joy.copy()
        struct.pack_into('<I', actual_joy_input, 8, guest_addresses['mJoyBtnInfo'] + old_mode*config_stride)
        for pointer in [pointers['camera_control'], guest_addresses['sf_game_camera_control']]:
            ctypes.memmove(pointer, bytes(actual_control_input), len(control))
        for pointer in [pointers['camera_list'], guest_addresses['gCameraList']]:
            ctypes.memmove(pointer, bytes(slots), len(slots))
        for pointer in [pointers['joystick_control'], guest_addresses['sf_joystick_control']]:
            ctypes.memmove(pointer, bytes(actual_joy_input), 12)
        ctypes.memmove(guest_addresses['mJoyBtnInfo'], bytes(bindings), table_size)
        ctypes.c_uint32.from_address(guest_addresses['gCamera']).value = owner
        native.sf_test_set_camera(owner)
        native.sf_test_set_joystick_table(guest_addresses['mJoyBtnInfo'])
        native.sf_test_configure_mode_dependencies(int(mutate), new_camera, new_camera_mode, apply_result, 0)
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            arguments = (ctypes.c_uint32 * len(args))(*args) if args else None
            output = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), len(args), arguments, ctypes.byref(output)) == 1
            actual = output.value
        else:
            actual = function(*args) & 0xffffffff
        assert actual == expected, (name, build_name, implementation, case)
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size]
        # Only PS1 pointers into the version-specific binding table need
        # translation; compare every other byte of both control views directly.
        expected_control_actual = expected_control.copy()
        expected_joy_actual = expected_joy.copy()
        for block, offset in [(expected_control_actual, 0x80), (expected_joy_actual, 8)]:
            pointer = struct.unpack_from('<I', block, offset)[0]
            if addresses['mJoyBtnInfo'] <= pointer < addresses['mJoyBtnInfo'] + table_size:
                struct.pack_into('<I', block, offset, guest_addresses['mJoyBtnInfo'] + pointer - addresses['mJoyBtnInfo'])
        actual_control = pointers['camera_control'] if implementation == 'native_layout' else guest_addresses['sf_game_camera_control']
        actual_joy = pointers['joystick_control'] if implementation == 'native_layout' else guest_addresses['sf_joystick_control']
        actual_slots = pointers['camera_list'] if implementation == 'native_layout' else guest_addresses['gCameraList']
        assert ctypes.string_at(actual_control, len(control)) == expected_control_actual
        assert ctypes.string_at(actual_joy, 12) == expected_joy_actual
        assert ctypes.string_at(actual_slots, len(slots)) == expected_slots
        assert ctypes.string_at(guest_addresses['mJoyBtnInfo'], table_size) == expected_bindings
        actual_camera = native.sf_test_get_camera() if implementation == 'native_layout' else ctypes.c_uint32.from_address(guest_addresses['gCamera']).value
        assert actual_camera == struct.unpack('<I', global_word)[0]
        assert native.sf_test_mode_event_count() == len(events)
        assert [tuple(native.sf_test_mode_event_field(i, f) for f in range(6)) for i in range(len(events))] == events


def test_versioned_binding_records_preserve_only_the_state_word(native, prototype_native, sandbox):
    """ROM-free contract for the changed stride, field offset and preserved data."""
    base, _ = sandbox
    table = base + 0x2000
    for library, stride, state_offset in [(native, 24, 0x10), (prototype_native, 28, 0x14)]:
        rng = random.Random(stride)
        before = bytearray(rng.randbytes(8 * 16 * stride))
        expected = before.copy()
        for i in range(16):
            source = i*stride + state_offset
            target = (16+i)*stride + state_offset
            expected[target:target+4] = before[source:source+4]
        ctypes.memmove(table, bytes(before), len(before))
        library.sf_test_set_joystick_table.argtypes, library.sf_test_set_joystick_table.restype = [ctypes.c_uint32], None
        library.sf_test_joystick_control_address.argtypes, library.sf_test_joystick_control_address.restype = [], ctypes.c_void_p
        control = library.sf_test_joystick_control_address()
        ctypes.memmove(control, struct.pack('<III', 0, 0xdeadbeef, 0), 12)
        library.sf_test_set_joystick_table(table)
        library.GameSysJoystickSetMode.argtypes, library.GameSysJoystickSetMode.restype = [ctypes.c_int32], ctypes.c_int32
        assert library.GameSysJoystickSetMode(1) == 0
        assert ctypes.string_at(table, len(before)) == expected
        assert ctypes.string_at(control, 12) == struct.pack('<III', 1, 0xdeadbeef, table + 16*stride)
