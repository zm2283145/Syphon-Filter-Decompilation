"""Native, guest bridge and retail-address dispatch against original instructions.

Uses the shared native/prototype_native/sandbox fixtures after integration.
The private sibling conftest provides isolated candidate libraries for rehearsal.
No original instructions or fixtures are embedded.
"""
import ctypes
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = next(p for p in Path(__file__).resolve().parents
            if (p / 'config/recovered_functions.json').is_file())
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tests'))
from compare_builds import exe_info
from mips_leaf import execute

ENTRIES = {
    'CameraUpdatePositionState': dict(retail=0x80019a3c, prototype=0x8001967c, size=344, argc=3),
    'EGSMath_VectorINTtoFIX': dict(retail=0x800d94c8, prototype=0x800d3084, size=56, argc=2),
}
HASHES = {
    'prototype-1998-11-11': 'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85',
    'retail-1.0': 'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
    'retail-1.1': 'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e',
}


@pytest.mark.parametrize('build_name', list(HASHES))
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', list(ENTRIES))
def test_position_against_original(request, sandbox, build_name, implementation, name):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    prototype = build_name.startswith('prototype')
    library = request.getfixturevalue('prototype_native' if prototype else 'native')
    image = exe_info(path)
    assert image['sha256'] == HASHES[build_name]
    key = 'prototype' if prototype else 'retail'
    metadata = ENTRIES[name]
    entry = metadata[key]
    code = image['data'][entry-image['load']:entry-image['load']+metadata['size']]
    helper = ENTRIES['EGSMath_VectorINTtoFIX'][key]
    helper_code = image['data'][helper-image['load']:helper-image['load']+56]
    regions = {helper: helper_code} if name == 'CameraUpdatePositionState' else {}
    fn = getattr(library, name if implementation == 'native_layout' else 'sf_' + name)
    fn.argtypes = ([ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint8]
                   if name == 'CameraUpdatePositionState' else [ctypes.c_void_p]*2)
    if implementation != 'native_layout':
        fn.argtypes = [ctypes.c_uint32]*metadata['argc']
    returns_value = name != 'CameraUpdatePositionState' or implementation != 'native_layout'
    fn.restype = ctypes.c_uint32 if returns_value else None
    dispatcher = library.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32,
                          ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    base, size = sandbox
    state = base + 0x1000
    stack = base + size - 0x40
    rng = random.Random(name + 'position_integration')
    flags = [0, 1, 2, 127, 128, 255, 256, 257, 0xffffffff, 0x80000000, 0x10000, 0xffffff00]
    values = [0, 1, 0xffffffff, 0x80000000, 0x7fffffff, 0xfffff000, 0x100000, 0x7ffff000]
    count = 4096 if name == 'CameraUpdatePositionState' else 2048
    for case in range(count):
        initial = bytearray(rng.randbytes(size))
        offsets = list(range(-32, 65, 4))
        input_pointer = base + 0x2000 if case % 5 == 0 else state + offsets[case % len(offsets)]
        flag = flags[(case // len(offsets)) % len(flags)] if case < 3072 else rng.getrandbits(32)
        if case % 3 == 0:
            for i in range(12):
                struct.pack_into('<I', initial, state-base+4*i, values[(case//3+i) % len(values)])
        if name == 'CameraUpdatePositionState':
            args = [state, input_pointer, flag]
            stack_pointer = stack
        else:
            input_pointer = state
            output = base + 0x2000 if case % 5 == 0 else input_pointer + 4*((case % 13)-6)
            args = [input_pointer, output]
            stack_pointer = 0
        accesses, registers = [], []
        expected, after = execute(code, entry, args, initial.copy(), base,
                                  max_steps=256, code_regions=regions,
                                  stack_pointer=stack_pointer, access_log=accesses,
                                  registers_out=registers)
        assert registers[16:24] == [0]*8 and registers[29] == stack_pointer and registers[30] == 0
        ctypes.memmove(base, bytes(initial), size)
        if implementation == 'xport_dispatch':
            result = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(metadata['retail'], len(args),
                              (ctypes.c_uint32*len(args))(*args), ctypes.byref(result)) == 1
            actual = result.value
        else:
            actual = fn(*args)
        detail = (name, build_name, implementation, case, args)
        if returns_value:
            assert actual == expected, detail
        actual_memory = ctypes.string_at(base, size)
        if name == 'CameraUpdatePositionState':
            # Original snapshots/saved registers reside on its private stack.
            # Native C has a separate host stack; compare all caller memory.
            left, right = stack-base-56, stack-base
            assert actual_memory[:left] == after[:left] and actual_memory[right:] == after[right:], detail
        else:
            assert actual_memory == after, detail

        model, log = initial.copy(), []
        def read(address, width=4):
            log.append(('read', address, width))
            return int.from_bytes(model[address-base:address-base+width], 'little')
        def write(address, value, width=4):
            log.append(('write', address, width))
            model[address-base:address-base+width] = (value & ((1 << (8*width))-1)).to_bytes(width, 'little')
        if name == 'EGSMath_VectorINTtoFIX':
            # Deliberately sequential: output=input+4 overwrites a later input
            # before it is read. Snapshotting all XYZ here would be incorrect.
            for i in range(3):
                write(output+4*i, read(input_pointer+4*i) << 12)
            assert expected == 0, detail
        elif (flag & 255) == 0:
            old_x = read(state)
            old_velocity_x = read(state+16)
            incoming_x = read(input_pointer)
            write(state, incoming_x)
            velocity = ((incoming_x-old_x) << 12) & 0xffffffff
            write(state+16, velocity)
            result = (velocity-old_velocity_x) & 0xffffffff
            write(state+32, result)
            assert expected == result, detail
        else:
            old = [read(state+4*i) for i in range(4)]
            old_velocity = [read(state+16+4*i) for i in range(4)]
            incoming = [read(input_pointer+4*i) for i in range(4)]
            for i, value in enumerate(incoming):
                write(state+4*i, value)
            for i in range(3):
                write(state+16+4*i, read(state+4*i)-old[i])
            for i in range(3):
                write(state+16+4*i, read(state+16+4*i) << 12)
            for i in range(3):
                result = (read(state+16+4*i)-old_velocity[i]) & 0xffffffff
                write(state+32+4*i, result)
            assert expected == result, detail
        if name == 'CameraUpdatePositionState':
            observed = [access for access in accesses if not stack-56 <= access[1] < stack]
            left, right = stack-base-56, stack-base
            assert model[:left] == after[:left] and model[right:] == after[right:], detail
        else:
            observed = accesses
            assert model == after, detail
        assert observed == log, detail


@pytest.mark.parametrize('fixture', ['native', 'prototype_native'])
@pytest.mark.parametrize('name', list(ENTRIES))
def test_position_dispatch_requires_original_arity(request, fixture, name):
    library = request.getfixturevalue(fixture)
    dispatcher = library.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32,
                          ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    metadata = ENTRIES[name]
    result = ctypes.c_uint32(0xdeadbeef)
    args = (ctypes.c_uint32*3)(0, 0, 0)
    for count in range(metadata['argc']):
        assert dispatcher(metadata['retail'], count, args, ctypes.byref(result)) == -metadata['argc']
        assert result.value == 0xdeadbeef
    assert dispatcher(metadata['retail'], metadata['argc'], None, ctypes.byref(result)) == -metadata['argc']
    assert result.value == 0xdeadbeef
