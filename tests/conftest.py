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
