"""Actual movement leaves, including access order and overlapping controls.

Original instructions are loaded only from hash-checked local executables.
The independent sequential model checks original accesses, while native C,
guest adapters and address dispatch are each compared against original MIPS.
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


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
@pytest.mark.parametrize('name', ['CameraMoveReadValue', 'CameraMoveWriteValue'])
def test_movement_leaf_against_original(native, sandbox, build_name, implementation, name):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local original executable not supplied')
    image = exe_info(path)
    prototype = build_name.startswith('prototype')
    assert image['sha256'] == MANIFEST['prototype_exe_sha256' if prototype else 'retail_exe_sha256']
    metadata = FUNCTIONS[name]
    entry = int(metadata['prototype' if prototype else 'retail'], 16)
    offset = entry - image['load']
    code = image['data'][offset:offset + metadata['size']]
    base, size = sandbox
    fn = getattr(native, name if implementation == 'native_layout' else 'sf_' + name)
    fn.argtypes = ([ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint32, ctypes.c_void_p]
                   if implementation == 'native_layout' else [ctypes.c_uint32]*4)
    fn.restype = ctypes.c_uint32
    dispatcher = native.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    rng = random.Random(name)
    for case in range(3072):
        initial = bytearray(rng.randbytes(size))
        scratch = base + 0x1000
        offsets = [-16, -12, -8, -4, 0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 64]
        value = base + 0x2000 if case % 5 == 0 else scratch + offsets[case % len(offsets)]
        auxiliary = 0 if case % 4 == 0 else base + 0x2400 if case % 4 == 1 else scratch + offsets[(case // 4) % len(offsets)]
        mode = [0, 1, 2, 3, 0xffffffff, 0x80000000, 255, 256][(case // 19) % 8] if case < 2048 else rng.getrandbits(32)
        controls = [0, 1, 2, 255, 256, 0xffffffff]
        for i in range(3):
            struct.pack_into('<I', initial, scratch-base+0x1c+4*i, controls[(case // (6**i)) % 6])
        initial[scratch-base+0x2c] = [0, 1, 2, 255][(case // 3) % 4]
        args = [value, auxiliary, mode, scratch]
        accesses, registers = [], []
        expected, after = execute(code, entry, args, initial.copy(), base,
                                  max_steps=256, access_log=accesses, registers_out=registers)
        assert registers[16:24] == [0]*8 and registers[29] == 0 and registers[30] == 0
        ctypes.memmove(base, bytes(initial), size)
        if implementation == 'xport_dispatch':
            result = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(metadata['retail'], 16), 4, (ctypes.c_uint32*4)(*args), ctypes.byref(result)) == 1
            actual = result.value
        else:
            actual = fn(*args)
        assert actual == expected, (build_name, name, implementation, case)
        assert ctypes.string_at(base, size) == after, (build_name, name, implementation, case)

        # Model sequential reads, so aliases can change masks and enabled state
        # between primary and auxiliary stores. No original bytes are modeled.
        model, log = initial.copy(), []
        def read(address, width=4):
            log.append(('read', address, width))
            return int.from_bytes(model[address-base:address-base+width], 'little')
        def write(address, value, width=4):
            log.append(('write', address, width))
            model[address-base:address-base+width] = (value & ((1 << (8*width))-1)).to_bytes(width, 'little')
        if name == 'CameraMoveReadValue':
            if mode == 0:
                write(scratch+8, read(value))
            elif mode < 3:
                snapshot = [read(value+4*i) for i in range(4)]
                for i, value_word in enumerate(snapshot):
                    write(scratch+8+4*i, value_word)
            if mode < 3:
                write(scratch+0x18, value)
        elif mode == 0:
            write(value, read(scratch+8))
            if read(scratch+0x2c, 1) == 1 and auxiliary:
                write(auxiliary, read(scratch+8))
        elif mode < 3:
            for i in range(3):
                if read(scratch+0x1c+4*i) == 1:
                    write(value+4*i, read(scratch+8+4*i))
            if read(scratch+0x2c, 1) == 1 and auxiliary:
                for i in range(3):
                    if read(scratch+0x1c+4*i) == 1:
                        write(auxiliary+4*i, read(scratch+8+4*i))
        assert accesses == log, (build_name, name, case)
        assert model == after
