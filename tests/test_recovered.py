"""Compare compiled authored C against actual local MIPS bytes; no ROM fixtures."""
import ctypes
import json
import os
from pathlib import Path
import random
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from build_host import build
from compare_builds import exe_info
from mips_leaf import execute

MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())


@pytest.fixture(scope='module')
def native():
    return ctypes.CDLL(str(build()))


@pytest.fixture(scope='module')
def sandbox():
    size = 0x4000
    if os.name == 'nt':
        api = ctypes.WinDLL('kernel32', use_last_error=True)
        api.VirtualAlloc.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_ulong, ctypes.c_ulong]
        api.VirtualAlloc.restype = ctypes.c_void_p
        api.VirtualFree.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_ulong]
        address = None
        for base in range(0x10000000, 0x20000000, 0x1000000):
            address = api.VirtualAlloc(base, size, 0x3000, 4)
            if address:
                break
        if not address:
            pytest.fail('Could not allocate a 32-bit-addressable test buffer')
        yield address, size
        assert api.VirtualFree(address, 0, 0x8000)
    else:
        import mmap
        api = ctypes.CDLL(None)
        api.mmap.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_long]
        api.mmap.restype = ctypes.c_void_p
        api.munmap.argtypes = [ctypes.c_void_p, ctypes.c_size_t]
        address = api.mmap(None, size, 3, mmap.MAP_PRIVATE | mmap.MAP_ANONYMOUS | 0x40, -1, 0)
        if not address or address >= 0x100000000:
            pytest.skip('Host requires a low-address mmap implementation for PS1 pointer tests')
        yield address, size
        assert api.munmap(address, size) == 0


@pytest.mark.parametrize('build_name', ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1'])
@pytest.mark.parametrize('function', MANIFEST['functions'], ids=lambda f: f['name'])
@pytest.mark.parametrize('implementation', ['native_layout', 'xport_bridge', 'xport_dispatch'])
def test_against_mips(native, sandbox, build_name, function, implementation):
    path = ROOT / 'analysis' / build_name / 'extracted/SCUS_942.40'
    if not path.exists():
        pytest.skip('Local game executable not supplied; see README')
    executable = exe_info(path)
    expected_hash = MANIFEST['prototype_exe_sha256'] if build_name.startswith('prototype') else MANIFEST['retail_exe_sha256']
    assert executable['sha256'] == expected_hash, 'Unrecognized build: do not test against guessed addresses'
    entry = int(function['prototype' if build_name.startswith('prototype') else 'retail'], 16)
    offset = entry - executable['load']
    code = executable['data'][offset:offset + function['size']]
    address, size = sandbox
    camera, display, output, vector, parent = [address + v for v in (0x100, 0x800, 0xc00, 0x1000, 0x1400)]
    c_function = getattr(native, ('sf_' if implementation != 'native_layout' else '') + function['name'])
    c_function.restype = ctypes.c_int32 if function['returns_value'] else None
    rng = random.Random(function['name'])
    for case in range(256 if function['name'] == 'PickupSetDataIDs' else 64):
        data = bytearray(rng.randbytes(size))
        struct.pack_into('<I', data, camera - address, display if case % 4 else 0)
        name = function['name']
        if name == 'CameraDisplay':
            modes = [0, 1, 2, 0xff, 0x100, 0x101, 0xffffffff, 0x80000001]
            args = [camera if case % 3 else 0, modes[case % len(modes)] if case < 32 else rng.getrandbits(32)]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
        elif name == 'CameraGetDisplay':
            args = [camera if case % 3 else 0, output if case % 5 else 0]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'CameraSetDisplayRegion':
            args = [camera if case % 3 else 0, rng.getrandbits(32) if case % 5 else 0]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
        elif name == 'CameraSetDisplayPriority':
            args = [camera if case % 3 else 0, rng.getrandbits(32)]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
        elif name.endswith('FrameOffset'):
            field = 0x10c if 'Lead' in name else 0x198
            # Exercise normal, identical and partially overlapping source data.
            source = vector if case % 3 == 0 else camera + field if case % 3 == 1 else camera + field - 4
            args = [camera, source]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'CameraSetParent':
            args = [camera if case % 3 else 0, parent if case % 5 else 0]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'EGSTextureSetSpriteDimensions':
            args = [camera if case % 3 else 0, rng.getrandbits(32), rng.getrandbits(32)]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_uint32]
        elif name == 'EGSTextureSetSpriteTransparency':
            modes = [0, 1, 2, 3, 4, 5, 0xffffffff, 0x80000004]
            args = [camera if case % 3 else 0, modes[case % len(modes)] if case < 16 else rng.getrandbits(32)]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
        elif name == 'EGSAnimGetFrame':
            args = [camera if case % 3 else 0, output]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name in ['EGSAnimGetBox', 'EGSAnimSetBox']:
            struct.pack_into('<I', data, camera - address + 0x10, display)
            other = vector if case % 4 == 0 else display + [0, -4, 4, 16][case % 4]
            args = [camera, rng.getrandbits(32), other]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_void_p]
        elif name == 'EGSFrameLinkParent':
            child, owner = camera, parent
            child_node, owner_node = display, vector
            if case % 5 == 1:
                owner = child
                owner_node = child_node
            elif case % 5 == 2:
                owner_node = child_node
            elif case % 5 == 3:
                child_node = owner
            elif case % 5 == 4:
                owner_node = child
            struct.pack_into('<I', data, child - address + 0x20, child_node)
            struct.pack_into('<I', data, owner - address + 0x20, owner_node)
            args = [child, owner]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'TextComputeChecksum':
            length = case if case < 32 else 255
            text = bytes(rng.randrange(1, 256) for _ in range(length)) + b'\0'
            data[vector-address:vector-address+len(text)] = text
            args = [vector]
            c_function.argtypes = [ctypes.c_void_p]
        elif name == 'PickupSetDataIDs':
            args = [(rng.getrandbits(24) << 8) | case, output, output if case % 3 == 0 else output + 2]
            c_function.argtypes = [ctypes.c_uint32, ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'GameCameraShakeModifyMagnitude':
            source = vector if case % 4 == 0 else camera + [0, 8, 12, 16][case % 4]
            args = [camera, source]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'PhysicsGobjBasicInit':
            physics = display
            parameter = rng.getrandbits(32)
            if case % 4 == 1:
                physics = 0
            elif case % 4 == 2:
                physics = camera + 0x0c - 0x104
                parameter = parent
            struct.pack_into('<I', data, camera-address+0x0c, physics)
            args = [camera if case % 5 else 0, parameter, rng.getrandbits(32)]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32,
                                   ctypes.c_uint32 if implementation == 'native_layout' else ctypes.c_int8]
        elif name == 'TargetClear':
            owner = camera if case % 3 == 0 else display if case % 3 == 1 else display - 0x10
            struct.pack_into('<I', data, owner-address+0x14, display)
            args = [owner]
            c_function.argtypes = [ctypes.c_void_p]
        elif name in ['EGSListCount', 'EGSListFind']:
            count = case % 9
            nodes = [display + i * 16 for i in range(count)]
            for i, node in enumerate(nodes):
                struct.pack_into('<I', data, node-address, 0x100 + i)
                struct.pack_into('<I', data, node-address+8, nodes[i+1] if i+1 < count else 0)
            head = nodes[0] if nodes else 0
            if name == 'EGSListCount':
                args = [head]
                c_function.argtypes = [ctypes.c_void_p]
            else:
                struct.pack_into('<I', data, output-address, head)
                wanted = nodes[-1] if nodes and case % 3 == 0 else 0
                value = 0x100 + count - 1 if nodes and case % 3 == 1 else 0xdeadbeef
                args = [output, wanted, value]
                c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint32]
        elif name == 'EGSMiscMemset':
            lengths = [0, 1, 2, 3, 4, 7, 8, 255, 256, 259]
            length = lengths[case % len(lengths)] if case < 32 else rng.randrange(260)
            args = [0 if case % 3 == 0 and length < 4 else vector, rng.getrandbits(32), length]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_uint32]
        elif name in ['EGSFileGetFileSize', 'EGSFileGetBufferSize']:
            lengths = [0, 1, 2047, 2048, 2049, 0x7fffffff, 0xfffff801, 0xffffffff]
            length = lengths[case % len(lengths)] if case < 32 else rng.getrandbits(32)
            flags = rng.getrandbits(31) | (0x80000000 if case % 2 else 0)
            struct.pack_into('<II', data, camera-address+4, length, flags)
            destination = [output, camera, camera+4, camera+8][case % 4]
            args = [camera if case % 5 else 0, destination if case % 7 else 0]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        elif name == 'EGSHogGetBlockCount':
            struct.pack_into('<I', data, camera-address, display if case % 3 else 0)
            struct.pack_into('<I', data, display-address+4, rng.getrandbits(32))
            args = [camera if case % 5 else 0]
            c_function.argtypes = [ctypes.c_void_p]
        elif name == 'EGSMath_VectorNegate':
            edges = [0, 1, 0xffffffff, 0x80000000, 0x7fffffff]
            for i in range(3):
                struct.pack_into('<I', data, vector-address+i*4, edges[(case+i) % len(edges)] if case < 32 else rng.getrandbits(32))
            args = [vector, [output, vector, vector+4, vector-4][case % 4]]
            c_function.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
        else:
            raise AssertionError(name)
        result, expected_memory = execute(code, entry, args, data.copy(), address,
                                          max_steps=4096 if name in ['TextComputeChecksum', 'EGSMiscMemset'] else 256)
        ctypes.memmove(address, bytes(data), size)
        if implementation == 'xport_dispatch':
            dispatcher = native.sf_recovered_callbacks
            dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
            dispatcher.restype = ctypes.c_int32
            argument_array = (ctypes.c_uint32 * len(args))(*args)
            return_value = ctypes.c_uint32(0xdeadbeef)
            assert dispatcher(int(function['retail'], 16), len(args), argument_array, ctypes.byref(return_value)) == 1
            actual = return_value.value
        else:
            actual = c_function(*args)
        if function['returns_value']:
            assert actual & 0xffffffff == result
        assert ctypes.string_at(address, size) == expected_memory, (name, build_name, case)


def test_dispatcher_rejects_short_arguments(native):
    dispatcher = native.sf_recovered_callbacks
    dispatcher.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    dispatcher.restype = ctypes.c_int32
    result = ctypes.c_uint32(0xdeadbeef)
    for function in MANIFEST['functions']:
        assert dispatcher(int(function['retail'], 16), 0, None, ctypes.byref(result)) < 0
        assert result.value == 0xdeadbeef
    assert dispatcher(0, 0, None, ctypes.byref(result)) == 0
