"""Original requested-mode selection/default callers, including version changes.

The selector and default-mode wrapper run as real code. Only the two remaining
address-named apply/finish dependencies have explicit hooks and host stubs.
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
ENTRY_NAMES = ['GameCameraRequestModeBit', 'GameCameraSetModeDefault', 'GameCameraActivate', 'GameCameraActivateAndDisplay']


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', ENTRY_NAMES)
def test_requested_modes_and_real_default_chains(request, sandbox, psx_globals, build_name, implementation, name):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype = build_name.startswith('prototype')
    native = request.getfixturevalue('prototype_finish_contract_native' if prototype else 'finish_contract_native')
    image = exe_info(path)
    expected_hash = MANIFEST['prototype_exe_sha256'] if prototype else MANIFEST['retail_exe_sha256']
    assert image['sha256'] == expected_hash
    assert image['gp'] == int(MATCHING['prototype_global_pointer' if prototype else 'global_pointer'], 16)
    key, symbol_key = ('prototype', 'prototype') if prototype else ('retail', 'address')
    symbols = {s['name']: s for s in MATCHING['global_symbols']}
    addresses = {n: int(s[symbol_key], 16) for n, s in symbols.items() if s.get(symbol_key) is not None}
    guest_addresses = {n: int(s['address'], 16) for n, s in symbols.items()}
    externals = {f['name']: f for f in MATCHING['external_functions']}
    apply_entry = int(externals['GameCameraApplyMode'][symbol_key], 16)
    finish_entry = int(FUNCTIONS['GameCameraRequestJoystickMode'][key], 16)
    caller, entry = FUNCTIONS[name], int(FUNCTIONS[name][key], 16)

    def original(fn):
        offset = int(fn[key], 16) - image['load']
        return image['data'][offset:offset+fn['size']]

    regions = {int(FUNCTIONS[n][key], 16): original(FUNCTIONS[n])
               for n in ENTRY_NAMES + ['CameraActivate', 'CameraDisplay', 'GameCameraDisplay'] if n != name}
    base, size = sandbox
    camera, second_camera, display, second_display, table, output, unused = [base+o for o in [0x100, 0x400, 0x800, 0x1000, 0x2000, 0x2500, 0x2600]]
    stack_top, observable_size = base+size-16, size-0x100
    for helper in ['sf_test_camera_control_address', 'sf_test_camera_list_address']:
        getattr(native, helper).argtypes = []
        getattr(native, helper).restype = ctypes.c_void_p
    control_pointer, list_pointer = native.sf_test_camera_control_address(), native.sf_test_camera_list_address()
    native.sf_test_set_camera.argtypes = [ctypes.c_uint32]
    native.sf_test_set_camera.restype = None
    native.sf_test_get_camera.argtypes = []
    native.sf_test_get_camera.restype = ctypes.c_uint32
    native.sf_test_configure_mode_dependencies.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.c_int32, ctypes.c_uint32, ctypes.c_uint32]
    native.sf_test_configure_mode_dependencies.restype = None
    native.sf_test_mode_event_count.argtypes = []
    native.sf_test_mode_event_count.restype = ctypes.c_uint32
    native.sf_test_mode_event_field.argtypes = [ctypes.c_uint32, ctypes.c_uint32]
    native.sf_test_mode_event_field.restype = ctypes.c_uint32
    function = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    if name == 'GameCameraRequestModeBit':
        function.argtypes = ([ctypes.c_int32, ctypes.c_uint8, ctypes.c_void_p, ctypes.c_void_p]
                             if implementation == 'native_layout' else
                             [ctypes.c_int32, ctypes.c_int8, ctypes.c_int32, ctypes.c_uint32])
    elif name == 'GameCameraSetModeDefault':
        function.argtypes = [ctypes.c_uint8, ctypes.c_uint32, ctypes.c_int8]
    else:
        function.argtypes = [ctypes.c_uint8, ctypes.c_uint32]
    function.restype = ctypes.c_uint32
    rng = random.Random(name + 'real_default')
    modes = [0, 1, 2, 127, 128, 255, 256, 257, 0xffffffff, 0x80000001]
    priorities = [0, 1, 5, 12, 13, 20, 21, 31, 32, 33, 0x7fffffff, 0x80000000, 0xffffffff]
    masks = [0, 1, 2, 1 << 12, 1 << 13, 1 << 16, 1 << 20, 1 << 21, 1 << 31, 0x1fff, 0xffffffff]
    for case in range(256):
        data = bytearray(rng.randbytes(size))
        control = bytearray(rng.randbytes(symbols['sf_game_camera_control']['size']))
        mode = priorities[case % len(priorities)] if case < 192 else rng.getrandbits(32)
        enabled = modes[(case // len(priorities)) % len(modes)] if case < 192 else rng.getrandbits(32)
        option = [0, 1, 127, 128, 255, 256, 0xffffffff][case % 7]
        mask = masks[(case // 3) % len(masks)] if case < 192 else rng.getrandbits(32)
        owner = [camera, second_camera, 0][case % 3]
        object_arg = [0, 0, base+0x1800, 0xffffffff][case % 4]
        cached = base+0x1c00 if case % 5 else 0
        current_mode = [-1, 0, -1, 3][(case // 4) % 4]
        mutation_flags, new_camera, new_mode = case % 4, second_camera if case % 7 else 0, -7
        apply_result, finish_result = rng.getrandbits(32), rng.getrandbits(32)
        candidates = [0, camera, second_camera, 0xffffffff]
        slots = bytearray(struct.pack('<II', candidates[(case // 2) % 4], candidates[(case // 8) % 4]))
        for pointer, target in [(camera, display), (second_camera, second_display)]:
            struct.pack_into('<I', data, pointer-base, target if case % 4 else 0)
        for pointer in [display, second_display]:
            flags = (rng.getrandbits(16) & 0xfffe) | (0 if enabled & 255 == 1 else 1)
            struct.pack_into('<H', data, pointer-base+6, flags)
        struct.pack_into('<I', control, 0, cached)
        struct.pack_into('<i', control, 0x58, current_mode)
        struct.pack_into('<I', control, 0x64, mask)
        struct.pack_into('<I', control, 0x78, table)
        expected_control, expected_slots = control.copy(), slots.copy()
        global_word = bytearray(struct.pack('<I', owner))
        events = []

        def dependency(event, arguments):
            events.append((event, arguments[0], arguments[1] & 255, arguments[2] & 255 if event == 1 else 0,
                           struct.unpack_from('<I', expected_control, 0)[0], struct.unpack_from('<I', expected_control, 0x64)[0]))
            if mutation_flags & event:
                global_word[:] = struct.pack('<I', new_camera)
                struct.pack_into('<i', expected_control, 0x58, new_mode)
            return apply_result if event == 1 else finish_result

        context_offset = [None, 0, 0x64, 0x78][case % 4]
        original_output = output if context_offset is None else addresses['sf_game_camera_control'] + context_offset
        guest_output = output if context_offset is None else guest_addresses['sf_game_camera_control'] + context_offset
        native_output = output if context_offset is None else control_pointer + context_offset
        ignored_arg = unused if case % 2 else 0xdeadbeef
        args = ([mode, enabled, ignored_arg, original_output] if name == 'GameCameraRequestModeBit' else
                [enabled, object_arg, option] if name == 'GameCameraSetModeDefault' else [enabled, object_arg])
        final = []
        expected, expected_memory = execute(original(caller), entry, args, data.copy(), base,
            max_steps=768, code_regions=regions, global_pointer=image['gp'], stack_pointer=stack_top,
            data_regions={addresses['gCamera']: global_word, addresses['gCameraList']: expected_slots,
                          addresses['sf_game_camera_control']: expected_control},
            hooks={apply_entry: lambda a, m, b: dependency(1, a), finish_entry: lambda a, m, b: dependency(2, a)},
            registers_out=final)
        assert final[16:24] == [0]*8
        assert final[28] == image['gp'] and final[29] == stack_top
        ctypes.memmove(base, bytes(data), size)
        for pointer in [control_pointer, guest_addresses['sf_game_camera_control']]:
            ctypes.memmove(pointer, bytes(control), len(control))
        for pointer in [list_pointer, guest_addresses['gCameraList']]:
            ctypes.memmove(pointer, bytes(slots), len(slots))
        ctypes.c_uint32.from_address(guest_addresses['gCamera']).value = owner
        native.sf_test_set_camera(owner)
        native.sf_test_configure_mode_dependencies(mutation_flags, new_camera, new_mode, apply_result, finish_result)
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            guest_args = [mode, enabled, ignored_arg, guest_output] if name == 'GameCameraRequestModeBit' else args
            arguments = (ctypes.c_uint32 * len(args))(*guest_args)
            result = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), len(args), arguments, ctypes.byref(result)) == 1
            actual = result.value
        else:
            native_args = ([mode, enabled, ignored_arg, native_output if implementation == 'native_layout' else guest_output]
                           if name == 'GameCameraRequestModeBit' else args)
            actual = function(*native_args) & 0xffffffff
        assert actual == expected, (name, build_name, implementation, case)
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size]
        actual_control = control_pointer if implementation == 'native_layout' else guest_addresses['sf_game_camera_control']
        actual_slots = list_pointer if implementation == 'native_layout' else guest_addresses['gCameraList']
        assert ctypes.string_at(actual_control, len(control)) == expected_control
        assert ctypes.string_at(actual_slots, len(slots)) == expected_slots
        actual_camera = native.sf_test_get_camera() if implementation == 'native_layout' else ctypes.c_uint32.from_address(guest_addresses['gCamera']).value
        assert actual_camera == struct.unpack('<I', global_word)[0]
        assert native.sf_test_mode_event_count() == len(events)
        assert [tuple(native.sf_test_mode_event_field(i, f) for f in range(6)) for i in range(len(events))] == events


def test_host_local_pointer_tokens_round_trip_without_truncation(native):
    native.sf_draft_guest_address.argtypes = [ctypes.c_void_p]
    native.sf_draft_guest_address.restype = ctypes.c_uint32
    native.sf_draft_guest_ptr.argtypes = [ctypes.c_uint32]
    native.sf_draft_guest_ptr.restype = ctypes.c_void_p
    first, second = (ctypes.c_uint8 * 16)(), (ctypes.c_uint8 * 16)()
    a, b = native.sf_draft_guest_address(ctypes.addressof(first)), native.sf_draft_guest_address(ctypes.addressof(second))
    assert a and b and a != b
    assert native.sf_draft_guest_ptr(a) == ctypes.addressof(first)
    assert native.sf_draft_guest_ptr(b + 3) == ctypes.addressof(second) + 3


def test_prototype_and_retail_priority_limits_differ(native, prototype_native, sandbox):
    """ROM-free regression for the observed 20-versus-12 scan boundary."""
    base, _ = sandbox
    table = base + 0x2000
    ctypes.c_uint32.from_address(table).value = 0x13579bdf
    for library, expected in [(native, 1), (prototype_native, 0)]:
        library.sf_test_camera_control_address.argtypes = []
        library.sf_test_camera_control_address.restype = ctypes.c_void_p
        control = library.sf_test_camera_control_address()
        ctypes.c_uint32.from_address(control + 0x64).value = 1 << 16
        ctypes.c_uint32.from_address(control + 0x78).value = table
        library.GameCameraRequestModeBit.argtypes = [ctypes.c_int32, ctypes.c_uint8, ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint32)]
        library.GameCameraRequestModeBit.restype = ctypes.c_int32
        output = ctypes.c_uint32(0xdeadbeef)
        assert library.GameCameraRequestModeBit(0, 1, None, ctypes.byref(output)) == expected
        assert output.value == (0x13579bdf if expected else 0xdeadbeef)
        assert ctypes.c_uint32.from_address(control + 0x64).value == (1 << 16) | 1
