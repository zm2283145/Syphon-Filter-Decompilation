"""Fresh camera-word and ambient controls: host, guest, dispatch and originals."""
import ctypes
import itertools
from pathlib import Path
import struct

import pytest

from compare_builds import exe_info
from mips_leaf import execute

ROOT = Path(__file__).resolve().parents[1]
SLOTS = {
    'retail': (0x8012d698, 0x800d37f4, 0x800cacc8, 0x800cd7e8, 'retail-1.0',
               'bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e'),
    'prototype': (0x8012d840, 0x800cdaf8, 0x800c54f4, 0x800c7f58, 'prototype-1998-11-11',
                  'ef0a77527287f287140f99b67fbbd9b34aaf09b89832e2e4dd12b00ed779ad85'),
}
WORDS = [0, 1, 255, 256, 65535, 0x7fffffff, 0x80000000, 0xffffffff]


def setup(native, prototype_native, build):
    library = native if build == 'retail' else prototype_native
    for symbol in ['sf_test_reference_camera_address', 'sf_test_ambient_address']:
        function = getattr(library, symbol)
        function.argtypes, function.restype = [], ctypes.c_size_t
    library.EGSCameraGetFrame.argtypes = [ctypes.POINTER(ctypes.c_uint32)]
    library.EGSCameraGetFrame.restype = ctypes.c_int32
    library.EGSDisplaySetAmbientLight.argtypes = [ctypes.c_uint32] * 3
    library.EGSDisplaySetAmbientLight.restype = None
    library.sf_EGSCameraGetFrame.argtypes = [ctypes.c_uint32]
    library.sf_EGSCameraGetFrame.restype = ctypes.c_int32
    library.sf_EGSDisplaySetAmbientLight.argtypes = [ctypes.c_uint32] * 3
    library.sf_EGSDisplaySetAmbientLight.restype = None
    library.sf_recovered_callbacks.argtypes = [ctypes.c_uint32, ctypes.c_uint32,
        ctypes.POINTER(ctypes.c_uint32), ctypes.POINTER(ctypes.c_uint32)]
    library.sf_recovered_callbacks.restype = ctypes.c_int32
    return library


@pytest.mark.parametrize('build', SLOTS)
@pytest.mark.parametrize('implementation', ['native', 'guest', 'dispatch'])
def test_camera_word_alias_and_ambient_full_word_arithmetic(native, prototype_native, psx_globals, build, implementation):
    library = setup(native, prototype_native, build)
    camera, ambient, _, _, _, _ = SLOTS[build]
    actual_camera = library.sf_test_reference_camera_address() if implementation == 'native' else camera
    actual_ambient = library.sf_test_ambient_address() if implementation == 'native' else ambient
    for value, offset in itertools.product(WORDS, [None, 0, 0x9c]):
        initial = bytes(range(160))
        ctypes.memmove(actual_camera, initial, 160)
        ctypes.c_uint32.from_address(actual_camera).value = value
        output = 0x80010000 if offset is None else actual_camera + offset
        if implementation == 'native':
            assert library.EGSCameraGetFrame(ctypes.cast(output, ctypes.POINTER(ctypes.c_uint32))) == 0
        elif implementation == 'guest':
            assert library.sf_EGSCameraGetFrame(output) == 0
        else:
            arguments = (ctypes.c_uint32 * 1)(output)
            returned = ctypes.c_uint32(0xffffffff)
            assert library.sf_recovered_callbacks(0x800cacc8, 1, arguments, ctypes.byref(returned)) == 1
            assert returned.value == 0
        assert ctypes.c_uint32.from_address(output).value == value
        expected = bytearray(initial)
        struct.pack_into('<I', expected, 0, value)
        if offset is not None:
            struct.pack_into('<I', expected, offset, value)
        assert ctypes.string_at(actual_camera, 160) == bytes(expected)
    for red, green, blue in itertools.product(WORDS, repeat=3):
        if implementation == 'native':
            library.EGSDisplaySetAmbientLight(red, green, blue)
        elif implementation == 'guest':
            library.sf_EGSDisplaySetAmbientLight(red, green, blue)
        else:
            arguments = (ctypes.c_uint32 * 3)(red, green, blue)
            assert library.sf_recovered_callbacks(0x800cd7e8, 3, arguments, None) == 1
        assert ctypes.c_uint32.from_address(actual_ambient).value == ((blue << 16) + (green << 8) + red) & 0xffffffff


@pytest.mark.parametrize('build', SLOTS)
def test_original_control_contracts(native, prototype_native, psx_globals, build):
    library = setup(native, prototype_native, build)
    camera, ambient, getter, setter, directory, pin = SLOTS[build]
    path = ROOT / 'analysis' / directory / 'extracted' / 'SCUS_942.40'
    if not path.is_file():
        pytest.skip('Local original not supplied')
    image = exe_info(path)
    assert image['sha256'] == pin
    getter_code = image['data'][getter-image['load']:getter-image['load']+24]
    setter_code = image['data'][setter-image['load']:setter-image['load']+32]
    for value in WORDS:
        memory = bytearray(struct.pack('<I', value) + bytes(156))
        events = []
        result, after = execute(getter_code, getter, [camera+0x9c], bytearray(4), 0x10000000,
                               data_regions={camera: memory}, access_log=events)
        assert result == 0 and struct.unpack_from('<I', memory, 0x9c)[0] == value
        assert events == [('read', camera, 4), ('write', camera+0x9c, 4)]
    for values in itertools.product(WORDS, repeat=3):
        events = []
        ignored, after = execute(setter_code, setter, values, bytearray(4), ambient, access_log=events)
        assert after == struct.pack('<I', ((values[2] << 16) + (values[1] << 8) + values[0]) & 0xffffffff)
        assert events == [('write', ambient, 4)]


def test_new_dispatchers_reject_missing_arguments_without_effects(native, prototype_native, psx_globals):
    library = setup(native, prototype_native, 'retail')
    output = ctypes.c_uint32(0x12345678)
    for target, arity in [(0x800cacc8, 1), (0x800cd7e8, 3)]:
        assert library.sf_recovered_callbacks(target, arity, None, ctypes.byref(output)) == -arity
        assert output.value == 0x12345678
