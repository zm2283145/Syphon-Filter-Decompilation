"""Public caller bodies, real CAS lookup, opaque request contracts and originals."""
import ctypes
from functools import lru_cache
import hashlib
import json
from pathlib import Path
import struct

import pytest

from compare_builds import exe_info
from mips_leaf import execute
from test_level_object_matrix import high_output_window

ROOT = Path(__file__).resolve().parents[1]
CONFIG = json.loads((ROOT / 'config/ps1_matching.json').read_text())
FUNCTIONS = {row['name']: row for row in CONFIG['functions']}
MANIFEST = {row['name']: row for row in json.loads(
    (ROOT / 'config/recovered_functions.json').read_text())['functions']}
WORDS = [0, 1, 255, 256, 65535, 0x7fffffff, 0x80000000, 0xffffffff]
MODES = [0, 1, 2, 3, 0x10000, 0x80000000, 0xffffffff]
SLOTS = {
    'retail': (0x80115d84, 0x8013c730, 0x80115e80, 0x80115f17, 0x80115ccc),
    'prototype': (0x8010f710, 0x801368e0, 0x8010f7f8, 0x8010f887, 0x8010f660),
}
REQUESTS = {
    'PlayerRightFootCASAnimCB': (0, 4, 'sf_lower_player_foot_request'),
    'PlayerLeftFootCASAnimCB': (0, 4, 'sf_lower_player_foot_request'),
    'iElectronicStopShockSnd': (1, 2, 'sf_lower_stop_song_request'),
    'SniperToggleMode': (2, 1, 'sf_lower_sniper_mode_request'),
    'InterfaceRadarTurnOff': (3, 0, 'sf_lower_radar_remove_request'),
    'InterfaceRadarTurnOn': (4, 0, 'sf_lower_radar_add_request'),
    'GSAddAnim': (5, 2, 'EGSDisplayAddAnim'),
}
HOOK = ctypes.CFUNCTYPE(ctypes.c_uint32, *([ctypes.c_uint32] * 5))


@pytest.fixture(params=SLOTS)
def controls(request, native, prototype_native, guest_globals):
    build = request.param
    library = native if build == 'retail' else prototype_native
    library.sf_test_control_set_hook.argtypes = [HOOK]
    library.sf_test_control_set_hook.restype = None
    library.sf_test_control_state_address.argtypes = [ctypes.c_uint32]
    library.sf_test_control_state_address.restype = ctypes.c_size_t
    library.sf_recovered_callbacks.argtypes = [ctypes.c_uint32, ctypes.c_uint32,
        ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    library.sf_recovered_callbacks.restype = ctypes.c_int32
    saved = []
    for field in range(3):
        address = library.sf_test_control_state_address(field)
        view = (ctypes.c_uint32 if field < 2 else ctypes.c_void_p).from_address(address)
        saved.append((view, view.value))
    for name in REQUESTS:
        argc = MANIFEST[name]['argument_count']
        for prefix in ['', 'sf_']:
            function = getattr(library, prefix + name)
            function.argtypes = [ctypes.c_uint32] * argc
            function.restype = ctypes.c_int32
    library.CASGetCurrentAnim.argtypes = [ctypes.c_int32, ctypes.c_void_p, ctypes.c_void_p]
    library.CASGetCurrentAnim.restype = None
    library.sf_CASGetCurrentAnim.argtypes = [ctypes.c_int32, ctypes.c_uint32, ctypes.c_uint32]
    library.sf_CASGetCurrentAnim.restype = None
    yield library, build
    library.sf_test_control_set_hook(HOOK())
    for view, value in saved:
        view.value = value


def invoke(library, implementation, name, arguments, discard=False):
    if implementation == 'dispatch':
        output = ctypes.c_uint32(0xdeadbeef)
        args = (ctypes.c_uint32 * len(arguments))(*arguments) if arguments else None
        assert library.sf_recovered_callbacks(int(FUNCTIONS[name]['address'], 0),
            len(arguments), args, None if discard else ctypes.byref(output)) == 1
        if not MANIFEST[name]['returns_value'] and not discard:
            assert output.value == 0  # Authored void-dispatch convention, not original V0.
        return None if discard else output.value
    result = getattr(library, ('sf_' if implementation == 'guest' else '') + name)(*arguments)
    return result & 0xffffffff if MANIFEST[name]['returns_value'] else None


@lru_cache(maxsize=None)
def image(build):
    directory = 'retail-1.0' if build == 'retail' else 'prototype-1998-11-11'
    path = ROOT / 'analysis' / directory / 'extracted/SCUS_942.40'
    if not path.is_file():
        pytest.skip('Local original not supplied')
    result = exe_info(path)
    pin = ('bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'
           if build == 'retail' else
           'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85')
    assert result['sha256'] == pin
    return result


def original(build, name):
    data = image(build)
    row = FUNCTIONS[name]
    entry = int(row['address' if build == 'retail' else 'prototype'], 0)
    code = data['data'][entry-data['load']:entry-data['load']+row['size']]
    pin = row['target_sha256' if build == 'retail' else 'prototype_target_sha256']
    assert len(code) == row['size'] and hashlib.sha256(code).hexdigest() == pin
    return data, entry, code


def native_addresses(library, build, implementation):
    camera, secondary, mode, radar, objects = SLOTS[build]
    if implementation == 'native':
        secondary = library.sf_test_control_state_address(0)
        mode = library.sf_test_control_state_address(1)
    return camera, secondary, mode, radar, objects


@pytest.mark.parametrize('name', REQUESTS)
@pytest.mark.parametrize('implementation', ['native', 'guest', 'dispatch'])
@pytest.mark.parametrize('with_original', [False, True], ids=['contract', 'original'])
def test_request_order_full_words_and_mutations(controls, sandbox, name, implementation, with_original):
    library, build = controls
    original_data = original(build, name) if with_original else None
    base, size = sandbox
    camera, secondary, mode, radar, _ = SLOTS[build]
    _, host_secondary, host_mode, host_radar, _ = native_addresses(library, build, implementation)
    native_camera = ctypes.create_string_buffer(32)
    assert ctypes.addressof(native_camera) > 0xffffffff
    kind, count, provider = REQUESTS[name]
    binding = next(row for row in CONFIG['external_functions'] + CONFIG['functions'] if row['name'] == provider)
    target = int(binding['address' if build == 'retail' else 'prototype'], 0)
    first_words = [0, 1, 0x7fff, 0x8000, 0xffff, 0x7fff0001, 0x8000ffff, 0xffffffff]
    for case in range(64):
        initial = bytearray((index * 29 + case) & 255 for index in range(size))
        struct.pack_into('<I', initial, 0x600, WORDS[case % len(WORDS)])
        expected = initial.copy()
        regions = {camera: bytearray(struct.pack('<I', base+0x600)),
                   secondary: bytearray(struct.pack('<I', WORDS[(case+3) % len(WORDS)])),
                   mode: bytearray(struct.pack('<I', MODES[case % len(MODES)])),
                   radar: bytearray([ [0, 1, 2, 127, 128, 255][case % 6] ])}

        def read(address, width):
            return int.from_bytes(regions[address][:width], 'little')

        def boundary(arguments, heap, addresses, read_state, write_state, trace):
            cam, mode_word, radar_byte = addresses
            trace.append((kind, tuple(arguments[:count]), read_state(cam, 4),
                          read_state(mode_word, 4), read_state(radar_byte, 1)))
            write_state(cam, 4, WORDS[(case+5) % len(WORDS)])
            write_state(mode_word, 4, MODES[(case // len(MODES)) % len(MODES)])
            write_state(radar_byte, 1, (case*53+7) & 255)
            struct.pack_into('<I', heap, 0x200, WORDS[(case+len(trace)) % len(WORDS)])
            return WORDS[(case*3+len(trace)) % len(WORDS)]

        def write_model(address, width, value):
            regions[address][:width] = value.to_bytes(width, 'little')

        trace = []
        def model_request(arguments):
            return boundary(arguments, expected, (secondary, mode, radar), read, write_model, trace)

        arguments = []
        if kind == 0:
            arguments = [first_words[case % len(first_words)], WORDS[(case+1) % 8], WORDS[(case+2) % 8]]
            first = ctypes.c_int16(arguments[0]).value & 0xffffffff
            result = model_request([first, *arguments[1:], int(name == 'PlayerRightFootCASAnimCB')])
        elif kind == 1:
            arguments = [WORDS[case % 8]]
            result = model_request([1, arguments[0]])
        elif kind == 2:
            result = model_request([int(read(mode, 4) == 0)]) & 255
        elif kind in (3, 4):
            result = read(radar, 1)
            if bool(result) == (kind == 3):
                write_model(radar, 1, int(kind == 4))
                result = model_request([])
        else:
            arguments = [WORDS[(case+2) % 8]]
            captured = read(secondary, 4)
            model_request([struct.unpack_from('<I', initial, 0x600)[0], arguments[0]])
            result = model_request([captured, arguments[0]]) if read(mode, 4) == 2 else 2
        expected_regions = {address: bytes(data) for address, data in regions.items()}
        expected_trace = trace.copy()

        if original_data:
            data, entry, code = original_data
            regions[camera][:] = struct.pack('<I', base+0x600)
            regions[secondary][:] = struct.pack('<I', WORDS[(case+3) % 8])
            regions[mode][:] = struct.pack('<I', MODES[case % len(MODES)])
            regions[radar][:] = bytes([[0, 1, 2, 127, 128, 255][case % 6]])
            trace.clear()
            registers = []
            def original_request(args, heap, unused_base):
                return boundary(args, heap, (secondary, mode, radar), read, write_model, trace)
            returned, after = execute(code, entry, arguments, initial.copy(), base,
                hooks={target: original_request}, data_regions=regions, global_pointer=data['gp'],
                stack_pointer=base+size-16, registers_out=registers)
            assert returned == result and after[:-0x100] == expected[:-0x100]
            assert trace == expected_trace and {a: bytes(v) for a, v in regions.items()} == expected_regions
            assert registers[16:24] == [0]*8 and registers[28:31] == [data['gp'], base+size-16, 0]

        ctypes.memmove(base, bytes(initial), size)
        ctypes.c_uint32.from_address(camera).value = base+0x600
        ctypes.c_uint32.from_address(host_secondary).value = WORDS[(case+3) % 8]
        ctypes.c_uint32.from_address(host_mode).value = MODES[case % len(MODES)]
        ctypes.c_uint8.from_address(host_radar).value = [0, 1, 2, 127, 128, 255][case % 6]
        ctypes.c_uint32.from_buffer(native_camera).value = struct.unpack_from('<I', initial, 0x600)[0]
        camera_pointer = ctypes.c_void_p.from_address(library.sf_test_control_state_address(2))
        camera_pointer.value = ctypes.addressof(native_camera)
        host_trace, host_kinds = [], []
        def read_host(address, width):
            return int.from_bytes(ctypes.string_at(address, width), 'little')
        def write_host(address, width, value):
            ctypes.memmove(address, value.to_bytes(width, 'little'), width)
        @HOOK
        def callback(actual_kind, a0, a1, a2, a3):
            host_kinds.append(actual_kind)
            return boundary((a0, a1, a2, a3), (ctypes.c_ubyte * size).from_address(base),
                (host_secondary, host_mode, host_radar), read_host, write_host, host_trace)
        library.sf_test_control_set_hook(callback)
        discard = implementation == 'dispatch' and case % 5 == 0
        actual = invoke(library, implementation, name, arguments, discard)
        if not discard:
            assert actual == result, (build, name, implementation, case)
        assert host_kinds == [kind]*len(expected_trace) and host_trace == expected_trace
        assert ctypes.string_at(base, size)[:-0x100] == expected[:-0x100]
        assert read_host(host_secondary, 4) == int.from_bytes(expected_regions[secondary], 'little')
        assert read_host(host_mode, 4) == int.from_bytes(expected_regions[mode], 'little')
        assert read_host(host_radar, 1) == expected_regions[radar][0]
        assert camera_pointer.value == ctypes.addressof(native_camera)


def cas_state(base, size, case):
    heap = bytearray((index*13+case) & 255 for index in range(size))
    records, state, hmd = base+0x800, base+0x1000, base+0x1100
    index = case % 7 - 3
    struct.pack_into('<I', heap, records-base+76*index+0x34, state)
    struct.pack_into('<I', heap, state-base+8, hmd)
    struct.pack_into('<I', heap, hmd-base+32, base+0x1200)
    count = case % 4
    for node in range(count+1):
        address, payload = base+0x1200+32*node, base+0x1400+128*node
        struct.pack_into('<I', heap, address-base, payload)
        struct.pack_into('<I', heap, address-base+8, address+32 if node < count else 0)
        struct.pack_into('<I', heap, payload-base+40, node+1 if node < count else 0)
    struct.pack_into('<H', heap, payload-base+4, [0, 1, 0x7fff, 0x8000, 0xffff, 0x8001][case % 6])
    struct.pack_into('<I', heap, payload-base+20, WORDS[(case // 6) % 8])
    destinations = [base+0x2000, payload+20, payload+4, records+76*index+0x34, state+8, hmd+32]
    animation = destinations[(case // 4) % len(destinations)]
    frame = [base+0x2040, animation, payload+4, payload+20][case % 4]
    return heap, records, index, state, payload, animation, frame


@pytest.mark.parametrize('implementation', ['native', 'guest', 'dispatch'])
@pytest.mark.parametrize('with_original', [False, True], ids=['contract', 'original'])
def test_cas_real_lookup_alias_order_and_signed_halfword(controls, sandbox, implementation, with_original):
    library, build = controls
    base, size = sandbox
    original_data = original(build, 'CASGetCurrentAnim') if with_original else None
    provider = MANIFEST['EGSDisplayGetHAWithType']
    target = int(provider['retail' if build == 'retail' else 'prototype'], 0)
    object_word = SLOTS[build][4]
    for case in range(144):
        heap, records, index, _, payload, animation, frame = cas_state(base, size, case)
        expected = heap.copy()
        struct.pack_into('<I', expected, animation-base, struct.unpack_from('<h', expected, payload-base+4)[0] & 0xffffffff)
        struct.pack_into('<I', expected, frame-base, struct.unpack_from('<I', expected, payload-base+20)[0])
        if original_data:
            data, entry, code = original_data
            provider_code = data['data'][target-data['load']:target-data['load']+provider['size']]
            slot = bytearray(struct.pack('<I', records))
            registers, trace = [], []
            _, after = execute(code, entry, [index, animation, frame], heap.copy(), base,
                code_regions={target: provider_code}, data_regions={object_word: slot},
                global_pointer=data['gp'], stack_pointer=base+size-16,
                registers_out=registers, call_trace=trace)
            assert after[:-0x100] == expected[:-0x100] and slot == struct.pack('<I', records)
            assert len(trace) == 1 and trace[0][0] == target and trace[0][1][1] == 0
            assert registers[16:24] == [0]*8 and registers[28:31] == [data['gp'], base+size-16, 0]
        ctypes.memmove(base, bytes(heap), size)
        ctypes.c_uint32.from_address(object_word).value = records
        invoke(library, implementation, 'CASGetCurrentAnim', [index, animation, frame], case % 5 == 0)
        assert ctypes.string_at(base, size)[:-0x100] == expected[:-0x100], (build, implementation, case)
        assert ctypes.c_uint32.from_address(object_word).value == records


def test_cas_keeps_high_native_pointers_and_full_signed_index(controls, sandbox):
    library, build = controls
    _, size = sandbox
    memory, view, _, _, _ = high_output_window(library)
    translate = library.sf_draft_guest_address
    translate.argtypes, translate.restype = [ctypes.c_void_p], ctypes.c_uint32
    for offset in range(0, 0x10001, 0x1000):
        address = ctypes.addressof(view)+offset
        token = translate(address)
        if 0xf0000000 <= token < 0xf0400000 and (token & 0xffff)+size <= 0x10000:
            break
    else:
        pytest.fail('Authored CAS state does not fit a complete retained native window')
    animation, frame = ctypes.c_int32(), ctypes.c_uint32()
    assert min(address, ctypes.addressof(animation), ctypes.addressof(frame)) > 0xffffffff
    for case, index in enumerate([-3, -1, 0, 1, 3, 32768, 65536]):
        heap, records, selected, _, payload, _, _ = cas_state(token, size, case)
        ctypes.memmove(address, bytes(heap), size)
        ctypes.c_uint32.from_address(SLOTS[build][4]).value = (records+76*selected-76*index) & 0xffffffff
        library.CASGetCurrentAnim(index, ctypes.byref(animation), ctypes.byref(frame))
        assert animation.value == struct.unpack_from('<h', heap, payload-token+4)[0]
        assert frame.value == struct.unpack_from('<I', heap, payload-token+20)[0]


def test_new_dispatch_guards_leave_state_untouched(controls):
    library, _ = controls
    result = ctypes.c_uint32(0xdeadbeef)
    for name in [*REQUESTS, 'CASGetCurrentAnim']:
        argc = MANIFEST[name]['argument_count']
        if argc:
            assert library.sf_recovered_callbacks(int(FUNCTIONS[name]['address'], 0),
                argc, None, ctypes.byref(result)) == -argc
            assert library.sf_recovered_callbacks(int(FUNCTIONS[name]['address'], 0),
                0, None, ctypes.byref(result)) == -argc
            assert result.value == 0xdeadbeef
