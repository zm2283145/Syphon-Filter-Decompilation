"""Original movement command routing, jump table and O32 five-argument calls.

Only the three leaf movement dependencies are explicit test stubs. The caller,
dispatcher and read/write wrappers execute their real original instructions.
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
NAMES = ['CameraAccessMoveInfo', 'CameraMoveChannelAccess', 'sub_80018BCC', 'CameraMoveAccessValue']


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', NAMES)
def test_movement_commands_against_original(move_contract_native, sandbox, build_name, implementation, name):
    native = move_contract_native
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype = build_name.startswith('prototype')
    image = exe_info(path)
    assert image['sha256'] == MANIFEST['prototype_exe_sha256' if prototype else 'retail_exe_sha256']
    key, symbol_key = ('prototype', 'prototype') if prototype else ('retail', 'address')
    caller, entry = FUNCTIONS[name], int(FUNCTIONS[name][key], 16)
    dependency_names = ['CameraMoveReadValue', 'CameraMoveWriteValue', 'sub_80018C6C']
    bindings = {f['name']: f for f in MATCHING['external_functions']}
    bindings.update({f['name']: dict(f, prototype=FUNCTIONS[f['name']]['prototype'])
                     for f in MATCHING['functions'] if f['name'] in dependency_names})
    dependencies = {name: int(bindings[name][symbol_key], 16)
                    for name in dependency_names}
    table_address = 0x8001019c if prototype else 0x80010178
    table_offset = table_address - image['load']
    table = image['data'][table_offset:table_offset+32]

    def original(fn):
        offset = int(fn[key], 16) - image['load']
        return image['data'][offset:offset+fn['size']]

    regions = {int(FUNCTIONS[n][key], 16): original(FUNCTIONS[n]) for n in NAMES if n != name}
    base, size = sandbox
    camera = base + 0x100
    direct_channel, value, auxiliary, normal_scratch = [base+o for o in [0x1800, 0x2500, 0x2600, 0x2700]]
    stack_top, observable_size = base+size-0x40, size-0x100
    native.sf_test_configure_move_callees.argtypes = [ctypes.c_uint32]*5
    native.sf_test_configure_move_callees.restype = None
    native.sf_test_move_event_count.argtypes, native.sf_test_move_event_count.restype = [], ctypes.c_uint32
    native.sf_test_move_event_arg.argtypes, native.sf_test_move_event_arg.restype = [ctypes.c_uint32, ctypes.c_uint32], ctypes.c_uint32
    function = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    if implementation == 'native_layout':
        function.argtypes = ([ctypes.c_void_p, ctypes.c_int32, ctypes.c_int32, ctypes.c_int32]
                             if name == 'CameraAccessMoveInfo' else
                             [ctypes.c_int32, ctypes.c_void_p, ctypes.c_int32, ctypes.c_void_p]
                             if name == 'CameraMoveChannelAccess' else
                             [ctypes.c_int32, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint32, ctypes.c_void_p])
    else:
        function.argtypes = ([ctypes.c_int32]*4 if name == 'CameraAccessMoveInfo' else
                             [ctypes.c_int32, ctypes.c_uint32, ctypes.c_int32, ctypes.c_uint32]
                             if name == 'CameraMoveChannelAccess' else
                             [ctypes.c_int32, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32])
    function.restype = ctypes.c_uint32
    rng = random.Random(name + 'movement_commands')
    commands = [0, 1, 2, 255, 256, 257, 0xffffffff, 0x80000001]
    results = [0, 1, 2, 255, 256, 257, 0xffffffff, 0x80000001]
    for case in range(256):
        data = bytearray(rng.randbytes(size))
        command = commands[(case // 8) % len(commands)] if case < 192 else rng.getrandbits(32)
        operation = case % 8 if case < 192 else [8, 9, 0xffffffff, rng.getrandbits(32)][case % 4]
        index = (case // 8) % 9
        owner = camera
        channel = camera + 432 + 324*index if name == 'CameraAccessMoveInfo' else direct_channel
        if name == 'CameraAccessMoveInfo' and case >= 192 and case % 7 == 0:
            owner = (0 - (324*index + 432)) & 0xffffffff
            channel = 0  # Original guard checks this computed pointer.
        if channel:
            data[channel-base] = 1 if case < 64 else [0, 1, 1, 2, 255][(case // 16) % 5]
            word = rng.getrandbits(32)
            struct.pack_into('<I', data, channel-base+4, word)
        else:
            word = rng.getrandbits(32)
        scratch = normal_scratch if case % 3 else direct_channel + 0x10
        aux = auxiliary if case % 2 else 0
        read_result = results[case % len(results)] if case < 192 else rng.getrandbits(32)
        write_result, other_result = rng.getrandbits(32), rng.getrandbits(32)
        seed, mutate = rng.getrandbits(32), case % 3 != 1
        configured_results = {1: read_result, 2: write_result, 3: other_result}
        events = []

        def mutation(memory, value_address, auxiliary_address, scratch_address):
            if mutate:
                if value_address:
                    at = value_address-base
                    struct.pack_into('<I', memory, at, struct.unpack_from('<I', memory, at)[0] ^ seed)
                if auxiliary_address:
                    at = auxiliary_address-base+4
                    struct.pack_into('<I', memory, at, (struct.unpack_from('<I', memory, at)[0] + seed) & 0xffffffff)
                if scratch_address:
                    at = scratch_address-base+0x10
                    struct.pack_into('<I', memory, at, struct.unpack_from('<I', memory, at)[0] ^ 0x13579bdf ^ seed)
                    memory[scratch_address-base+0x2c] = seed & 255

        def dependency(kind, arguments, memory):
            if kind == 3:
                events.append((3, arguments[0], arguments[1], arguments[2], 0))
                mutation(memory, arguments[1]+0xc, 0, arguments[2])
            else:
                events.append((kind, *arguments[:4]))
                mutation(memory, arguments[0], arguments[1], arguments[3])
            return configured_results[kind]

        hooks = {dependencies['CameraMoveReadValue']: lambda a, m, b: dependency(1, a, m),
                 dependencies['CameraMoveWriteValue']: lambda a, m, b: dependency(2, a, m),
                 dependencies['sub_80018C6C']: lambda a, m, b: dependency(3, a, m)}
        args = ([owner, command, index, operation] if name == 'CameraAccessMoveInfo' else
                [command, channel, operation, scratch] if name == 'CameraMoveChannelAccess' else
                [command, value, aux, word, scratch])
        final = []
        expected, expected_memory = execute(original(caller), entry, args, data.copy(), base,
            max_steps=512, code_regions=regions, data_regions={table_address: table},
            stack_pointer=stack_top, global_pointer=image['gp'], hooks=hooks, registers_out=final)
        assert final[16:24] == [0]*8 and final[30] == 0
        assert final[29] == stack_top and final[28] == image['gp']
        ctypes.memmove(base, bytes(data), size)
        native.sf_test_configure_move_callees(read_result, write_result, other_result, seed, int(mutate))
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            arguments = (ctypes.c_uint32 * len(args))(*args)
            output = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(caller['retail'], 16), len(args), arguments, ctypes.byref(output)) == 1
            actual = output.value
        else:
            actual = function(*args) & 0xffffffff
        assert actual == expected, (name, build_name, implementation, case)
        assert ctypes.string_at(base, observable_size) == expected_memory[:observable_size]
        assert native.sf_test_move_event_count() == len(events)
        assert [tuple(native.sf_test_move_event_arg(i, f) for f in range(5)) for i in range(len(events))] == events


def test_native_five_argument_wrapper_preserves_pointer_and_return_byte(move_contract_native, sandbox):
    native = move_contract_native
    base, _ = sandbox
    native.sf_test_configure_move_callees.argtypes = [ctypes.c_uint32]*5
    native.sf_test_move_event_arg.argtypes = [ctypes.c_uint32, ctypes.c_uint32]
    native.sf_test_move_event_arg.restype = ctypes.c_uint32
    native.CameraMoveAccessValue.argtypes = [ctypes.c_int32, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint32, ctypes.c_void_p]
    native.CameraMoveAccessValue.restype = ctypes.c_uint32
    native.sf_test_configure_move_callees(0xffffff01, 0, 0, 0, 0)
    assert native.CameraMoveAccessValue(0, base+0x100, base+0x200, 0x87654321, base+0x300) == 1
    assert tuple(native.sf_test_move_event_arg(0, i) for i in range(5)) == (1, base+0x100, base+0x200, 0x87654321, base+0x300)
    dispatcher = native.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    for target in [0x80018bcc, 0x80018c0c]:
        short_args = (ctypes.c_uint32 * 4)(0, base+0x100, base+0x200, 0x87654321)
        output = ctypes.c_uint32(0xdeadbeef)
        assert dispatcher(target, 4, short_args, ctypes.byref(output)) == -5
        assert output.value == 0xdeadbeef
