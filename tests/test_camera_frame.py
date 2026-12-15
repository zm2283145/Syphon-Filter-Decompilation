"""Frame setters/resets with isolated contracts and real position child chains.

Setters execute actual reset instructions on the original-MIPS side. Native,
guest32 bridge and address-dispatch paths share the same adversarial cases.
Transform/orientation stay explicit hooks; the copy contract additionally
stubs position, while real chains execute position and fixed-point helpers.
"""
import ctypes
import json
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = next(p for p in Path(__file__).resolve().parents if (p / 'config/ps1_matching.json').exists())
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tests')]
from compare_builds import exe_info
from mips_leaf import execute

MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())
META = {
    'CameraSetLeadFrame': (0x80018804, 0x80018444, 136, 136, 'lead'),
    'CameraSetWatchFrame': (0x8001888c, 0x800184cc, 136, 136, 'watch'),
    'CameraUpdateLeadPosition': (0x80019d60, 0x800197d4, 92, 96, 'lead'),
    'CameraUpdateWatchPosition': (0x80019dbc, 0x80019834, 92, 96, 'watch'),
}


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', list(META))
@pytest.mark.parametrize('position_callee', ['contract', 'real'])
def test_camera_frame_against_original(request, sandbox, build_name, implementation, name, position_callee):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype = build_name.startswith('prototype')
    fixture = ('prototype_' if prototype else '') + ('frame_copy_contract_native' if position_callee == 'contract' else 'frame_contract_native')
    library = request.getfixturevalue(fixture)
    image = exe_info(path)
    assert image['sha256'] == MANIFEST['prototype_exe_sha256' if prototype else 'retail_exe_sha256']

    def original(symbol):
        if symbol in META:
            retail, proto, size, proto_size, _ = META[symbol]
            address, count = (proto, proto_size) if prototype else (retail, size)
        else:
            metadata = next(f for f in MANIFEST['functions'] if f['name'] == symbol)
            address = int(metadata['prototype' if prototype else 'retail'], 16)
            count = metadata.get('prototype_size', metadata['size']) if prototype else metadata['size']
        offset = address - image['load']
        return address, image['data'][offset:offset + count]

    entry, code = original(name)
    side = META[name][4]
    frame_offset, offset_offset = (0x98, 0x10c) if side == 'lead' else (0x124, 0x198)
    setter = name.startswith('CameraSet')
    reset_name = 'CameraUpdateLeadPosition' if side == 'lead' else 'CameraUpdateWatchPosition'
    reset_entry, reset_code = original(reset_name)
    regions = {reset_entry: reset_code} if setter else {}
    if position_callee == 'real':
        regions.update(dict(original(symbol) for symbol in ['CameraUpdatePositionState', 'EGSMath_VectorINTtoFIX']))
    transform_entry = 0x800d74e0 if prototype else 0x80019b94
    copy_entry = 0x8001967c if prototype else 0x80019a3c
    orientation_entry = 0x800d6350 if prototype else 0x800dc730
    base, size = sandbox
    camera, stack_top, observed_size = base + 0x100, base + size - 0x40, size - 0x100
    library.sf_test_frame_configure.argtypes = [ctypes.c_uint32] * 6
    library.sf_test_frame_configure.restype = None
    library.sf_test_frame_event_count.argtypes = []
    library.sf_test_frame_event_count.restype = ctypes.c_uint32
    library.sf_test_frame_event.argtypes = [ctypes.c_uint32] * 2
    library.sf_test_frame_event.restype = ctypes.c_size_t
    function = getattr(library, name if implementation == 'native_layout' else 'sf_' + name)
    function.argtypes = ([ctypes.c_void_p, ctypes.c_uint32, ctypes.c_void_p] if setter else [ctypes.c_void_p]) if implementation == 'native_layout' else [ctypes.c_uint32] * (3 if setter else 1)
    function.restype = None
    dispatcher = library.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    rng = random.Random(name + 'camera_frame')

    for case in range(512):
        data = bytearray(rng.randbytes(size))
        frame = [0, base + 0x2000, 0xffffffff, rng.getrandbits(32)][case % 4]
        owner = 0 if setter and case % 17 == 0 else camera
        offset = [0, base + 0x1000, camera + offset_offset, camera + offset_offset - 4,
                  camera + offset_offset + 4, camera + frame_offset, camera + frame_offset + 0x14][case % 7]
        struct.pack_into('<I', data, camera - base + frame_offset, frame)
        seed, mutations = rng.getrandbits(32), case % 8
        after_transform = [0, base + 0x2500, 0xffffffff][(case // 3) % 3]
        after_copy = [base + 0x2600, 0, 0x80000001][(case // 5) % 3]
        events = []

        def read4(memory, address):
            return struct.unpack_from('<4I', memory, address - base)

        def transform(arguments, memory, memory_base):
            source, supplied_frame = arguments[:2]
            destination = arguments[3] if prototype else arguments[2]
            values = read4(memory, source)
            events.append((4, source, supplied_frame, arguments[2], destination, *values) if prototype else
                          (1, source, supplied_frame, destination, 0, *values))
            struct.pack_into('<4I', memory, destination - base,
                             *[(value ^ seed ^ (0x1020304 * i) ^ supplied_frame) & 0xffffffff for i, value in enumerate(values)])
            if mutations & 1:
                struct.pack_into('<I', memory, camera - base + frame_offset, after_transform)
            return 0xdeadbeef

        def copy(arguments, memory, memory_base):
            destination, source, enabled = arguments[:3]
            values = read4(memory, source)
            events.append((2, destination, source, enabled, 0, *values))
            struct.pack_into('<4I', memory, destination - base, *values)
            if mutations & 2:
                struct.pack_into('<I', memory, camera - base + frame_offset, after_copy)
            return 0x13579bdf

        def orientation(arguments, memory, memory_base):
            supplied_frame, relative, destination = arguments[:3]
            events.append((3, supplied_frame, relative, destination, 0, 0, 0, 0, 0))
            struct.pack_into('<4I', memory, destination - base,
                             *[(0xa55a0000 ^ supplied_frame ^ seed ^ i) & 0xffffffff for i in range(4)])
            if mutations & 4:
                for i, state_offset in enumerate([0x14, 0x24, 0x44, 0x54]):
                    struct.pack_into('<4I', memory, camera - base + frame_offset + state_offset,
                                     *[seed ^ (i * 16 + j) for j in range(4)])
            return 0x2468ace0

        arguments = [owner, frame, offset] if setter else [camera]
        registers = []
        hooks = {transform_entry: transform, orientation_entry: orientation}
        if position_callee == 'contract':
            hooks[copy_entry] = copy
        _, expected_memory = execute(code, entry, arguments, data.copy(), base, max_steps=512,
            code_regions=regions, stack_pointer=stack_top, global_pointer=image['gp'],
            hooks=hooks, registers_out=registers)
        assert registers[16:24] == [0] * 8 and registers[30] == 0
        assert registers[29] == stack_top and registers[28] == image['gp']
        ctypes.memmove(base, bytes(data), size)
        library.sf_test_frame_configure(camera, frame_offset, after_transform, after_copy, seed, mutations)
        if implementation == 'xport_dispatch':
            argument_array = (ctypes.c_uint32 * len(arguments))(*arguments)
            result = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(META[name][0], len(arguments), argument_array, ctypes.byref(result)) == 1
            assert result.value == 0  # Defined dispatch convention for void calls.
        else:
            function(*arguments)
        assert ctypes.string_at(base, observed_size) == expected_memory[:observed_size], (name, build_name, implementation, case)
        assert library.sf_test_frame_event_count() == len(events)
        actual_events = [tuple(library.sf_test_frame_event(i, j) for j in range(9)) for i in range(len(events))]
        if events:
            temporary_index = 4 if prototype else 3
            assert len(events) == len(actual_events) == (3 if position_callee == 'contract' else 2)
            if position_callee == 'contract':
                assert actual_events[0][temporary_index] == actual_events[1][2]
                assert events[0][temporary_index] == events[1][2]
            if ctypes.sizeof(ctypes.c_void_p) > 4:
                assert actual_events[0][temporary_index] > 0xffffffff  # Live host local, not a truncated guest pointer.

        def normalized(event):
            event = list(event)
            if event[0] == 1:
                event[3] = 'temporary'
            elif event[0] == 4:
                event[4] = 'temporary'
            elif event[0] == 2:
                event[2] = 'temporary'
            return tuple(event)

        assert list(map(normalized, actual_events)) == list(map(normalized, events)), (name, build_name, implementation, case, 'events')


@pytest.mark.parametrize('prototype', [False, True])
@pytest.mark.parametrize('name', list(META))
def test_camera_frame_dispatch_rejects_short_arguments(frame_copy_contract_native, prototype_frame_copy_contract_native, prototype, name):
    library = prototype_frame_copy_contract_native if prototype else frame_copy_contract_native
    dispatcher = library.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    arity = 3 if name.startswith('CameraSet') else 1
    for count in range(arity):
        arguments = (ctypes.c_uint32 * max(count, 1))()
        result = ctypes.c_uint32(0xdeadbeef)
        assert dispatcher(META[name][0], count, arguments, ctypes.byref(result)) == -arity
        assert result.value == 0xdeadbeef
    result = ctypes.c_uint32(0xdeadbeef)
    assert dispatcher(META[name][0], arity, None, ctypes.byref(result)) == -arity
    assert result.value == 0xdeadbeef
