"""Shared native DLL and low-address memory for original-MIPS comparisons."""
import ctypes
import os
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from build_host import build


@pytest.fixture(scope='session')
def native():
    return ctypes.CDLL(str(build()))


@pytest.fixture(scope='session')
def sdk_contract_native():
    return ctypes.CDLL(str(build(sdk_math_contract=True, stub_transform_point=True)))


@pytest.fixture(scope='session')
def prototype_sdk_contract_native():
    return ctypes.CDLL(str(build(prototype=True, sdk_math_contract=True, stub_transform_point=True)))


@pytest.fixture(scope='session')
def frame_contract_native():
    return ctypes.CDLL(str(build(stub_frame_sdk=True)))


@pytest.fixture(scope='session')
def prototype_frame_contract_native():
    return ctypes.CDLL(str(build(prototype=True, stub_frame_sdk=True)))


@pytest.fixture(scope='session')
def setters_math_contract_native():
    return ctypes.CDLL(str(build(stub_setter_math=True)))


@pytest.fixture(scope='session')
def orientation_contract_native():
    return ctypes.CDLL(str(build(stub_orientation_setters=True)))


@pytest.fixture(scope='session')
def angle_contract_native():
    return ctypes.CDLL(str(build(stub_magnitude=True)))


@pytest.fixture(scope='session')
def scalar_native():
    return ctypes.CDLL(str(build(scalar_traps=True)))


@pytest.fixture(scope='session')
def prototype_scalar_native():
    return ctypes.CDLL(str(build(prototype=True, scalar_traps=True)))


@pytest.fixture(scope='session')
def scalar_modulus_contract_native():
    return ctypes.CDLL(str(build(stub_modulus=True)))


@pytest.fixture(scope='session')
def scalar_mips():
    import mips_leaf
    return mips_leaf


@pytest.fixture(scope='session')
def caller_contract_native():
    """Explicitly stub activation/default mode in isolated caller comparisons."""
    return ctypes.CDLL(str(build(stub_activation=True)))


@pytest.fixture(scope='session')
def default_mode_contract_native():
    return ctypes.CDLL(str(build(stub_default_mode=True)))


@pytest.fixture(scope='session')
def prototype_native():
    return ctypes.CDLL(str(build(prototype=True)))


@pytest.fixture(scope='session')
def linear3_contract_native():
    return ctypes.CDLL(str(build(linear3_contract=True)))


@pytest.fixture(scope='session')
def prototype_linear3_contract_native():
    return ctypes.CDLL(str(build(prototype=True, linear3_contract=True)))


@pytest.fixture(scope='session')
def value_root_contract_native():
    return ctypes.CDLL(str(build(value_root_contract=True)))


@pytest.fixture(scope='session')
def prototype_value_root_contract_native():
    return ctypes.CDLL(str(build(prototype=True, value_root_contract=True)))


@pytest.fixture(scope='session')
def trig_caller_contract_native():
    return ctypes.CDLL(str(build(trig_caller_contract=True)))


@pytest.fixture(scope='session')
def prototype_trig_caller_contract_native():
    return ctypes.CDLL(str(build(prototype=True, trig_caller_contract=True)))


@pytest.fixture(scope='session')
def finish_contract_native():
    return ctypes.CDLL(str(build(stub_finish_mode=True)))


@pytest.fixture(scope='session')
def prototype_finish_contract_native():
    return ctypes.CDLL(str(build(prototype=True, stub_finish_mode=True)))


@pytest.fixture(scope='session')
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


@pytest.fixture(scope='session')
def psx_globals(guest_globals):
    if not any((ROOT / 'analysis' / name / 'extracted/SCUS_942.40').exists()
               for name in ['prototype-1998-11-11', 'retail-1.0', 'retail-1.1']):
        pytest.skip('Local original inputs not supplied for global-memory comparisons')
    return guest_globals


@pytest.fixture(scope='session')
def guest_globals():
    """Own a fresh, non-replacing host mapping for guest-addressed test globals.

    This contains authored test state only, never original game RAM/data.
    Native C globals use normal host storage; guest adapters use this mapping.
    """
    base, size = 0x80000000, 0x200000
    if os.name == 'nt':
        api = ctypes.WinDLL('kernel32', use_last_error=True)
        api.VirtualAlloc.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_ulong, ctypes.c_ulong]
        api.VirtualAlloc.restype = ctypes.c_void_p
        api.VirtualFree.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_ulong]
        api.VirtualFree.restype = ctypes.c_int
        address = api.VirtualAlloc(base, size, 0x3000, 4)
        if address != base:
            pytest.fail('Could not reserve fresh guest test RAM without replacing another mapping')
        yield base, size
        assert api.VirtualFree(address, 0, 0x8000)
    elif sys.platform.startswith('linux'):
        import mmap
        api = ctypes.CDLL(None)
        api.mmap.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_long]
        api.mmap.restype = ctypes.c_void_p
        api.munmap.argtypes = [ctypes.c_void_p, ctypes.c_size_t]
        api.munmap.restype = ctypes.c_int
        address = api.mmap(base, size, 3, mmap.MAP_PRIVATE | mmap.MAP_ANONYMOUS | 0x100000, -1, 0)
        if address != base:
            if address and address != ctypes.c_void_p(-1).value:
                api.munmap(address, size)
            pytest.fail('MAP_FIXED_NOREPLACE could not reserve fresh guest test RAM')
        yield base, size
        assert api.munmap(address, size) == 0
    else:
        pytest.skip('Guest-addressed globals currently require Windows or Linux')


@pytest.fixture(scope="session")
def move_contract_native():
    """Three explicitly stubbed movement leaves isolate dispatcher contracts."""
    return ctypes.CDLL(str(build(stub_move_leaves=True)))


@pytest.fixture(scope="session")
def frame_copy_contract_native():
    """Explicit position-copy stub retains frame caller mutation contracts."""
    return ctypes.CDLL(str(build(stub_frame_copy=True)))


@pytest.fixture(scope="session")
def prototype_frame_copy_contract_native():
    return ctypes.CDLL(str(build(prototype=True, stub_frame_copy=True)))

@pytest.fixture(scope='session')
def numeric_native():return ctypes.CDLL(str(build(numeric_traps=True)))
@pytest.fixture(scope='session')
def vector_math_contract_native():return ctypes.CDLL(str(build(numeric_contract=True)))
@pytest.fixture(scope='session')
def xz_contract_native(vector_math_contract_native):return vector_math_contract_native
@pytest.fixture(scope='session')
def numeric_mips():
    import mips_leaf
    return mips_leaf
@pytest.fixture(scope='session')
def vector_math_mips(numeric_mips):return numeric_mips

@pytest.fixture(scope='session')
def real_sprite_xy_native():return ctypes.CDLL(str(build(real_sprite_xy=True)))

@pytest.fixture(scope='session')
def prototype_real_sprite_xy_native():return ctypes.CDLL(str(build(prototype=True,real_sprite_xy=True)))

# Snippet: root builder flags must be integrated first; existing fixtures stay.
@pytest.fixture(scope='session',params=['software','gte_contract'])
def root0_native(request):
    return request.param,ctypes.CDLL(str(build(real_root0=True,numeric_traps=True,
        root0_gte_contract=request.param=='gte_contract')))
@pytest.fixture(scope='session')
def root0_gte_native():
    return ctypes.CDLL(str(build(real_root0=True,numeric_traps=True,root0_gte_contract=True)))
@pytest.fixture(scope='session')
def root0_original():
    import mips_leaf
    from root0_mips_observer import build_observer
    return build_observer((ROOT/'tests/mips_leaf.py').read_text(),mips_leaf.MipsArithmeticOverflow)

@pytest.fixture(scope='session')
def axes_contract_native():
    return ctypes.CDLL(str(build(stub_axes_rotation=True)))

@pytest.fixture(scope='session')
def prototype_axes_contract_native():
    return ctypes.CDLL(str(build(prototype=True,stub_axes_rotation=True)))

@pytest.fixture(scope='session')
def stream_contract_native():
    return ctypes.CDLL(str(build(stub_stream_remove=True)))

@pytest.fixture(scope='session')
def prototype_stream_contract_native():
    return ctypes.CDLL(str(build(prototype=True,stub_stream_remove=True)))

@pytest.fixture(scope='session')
def real_stream_native(native):
    return native

@pytest.fixture(scope='session')
def prototype_real_stream_native(prototype_native):
    return prototype_native

@pytest.fixture(scope='session')
def frame_positions_contract_native():
    return ctypes.CDLL(str(build(stub_frame_positions=True)))

@pytest.fixture(scope='session')
def prototype_frame_positions_contract_native():
    return ctypes.CDLL(str(build(prototype=True,stub_frame_positions=True)))

@pytest.fixture(scope='session')
def real_texture_hog_native(native):return native

@pytest.fixture(scope='session')
def prototype_real_texture_hog_native(prototype_native):return prototype_native

@pytest.fixture(scope='session')
def texture_hog_contract_native():
    return ctypes.CDLL(str(build(stub_texture_hog=True)))

@pytest.fixture(scope='session')
def prototype_texture_hog_contract_native():
    return ctypes.CDLL(str(build(prototype=True,stub_texture_hog=True)))


@pytest.fixture(scope="session")
def get_matrix_contract_native():
    return ctypes.CDLL(str(build(get_matrix_contract=True)))

@pytest.fixture(scope="session")
def prototype_get_matrix_contract_native():
    return ctypes.CDLL(str(build(prototype=True, get_matrix_contract=True)))


@pytest.fixture(scope='session')
def hog_open_contract_native():
    return ctypes.CDLL(str(build(hog_open_contract=True)))


@pytest.fixture(scope='session')
def prototype_hog_open_contract_native():
    return ctypes.CDLL(str(build(prototype=True, hog_open_contract=True)))


@pytest.fixture(scope='session')
def hog_open_real_size_native():
    return ctypes.CDLL(str(build(hog_open_contract=True, hog_open_real_size=True)))


@pytest.fixture(scope='session')
def prototype_hog_open_real_size_native():
    return ctypes.CDLL(str(build(prototype=True, hog_open_contract=True, hog_open_real_size=True)))


@pytest.fixture(scope='session')
def hog_close_contract_native(hog_open_contract_native):
    return hog_open_contract_native


@pytest.fixture(scope='session')
def prototype_hog_close_contract_native(prototype_hog_open_contract_native):
    return prototype_hog_open_contract_native
