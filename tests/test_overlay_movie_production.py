"""Selected real MOVIE dispatcher/runtime paths; local originals stay private."""
import ctypes
import hashlib
import json
from pathlib import Path
import random
import subprocess
import sys
import uuid

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tests')]
from build_overlay_dispatch import EXPECTED, EFFECTS, bind_library, build, production_projection, switch_projection
from mips_leaf import execute

U32 = ctypes.c_uint32
CASES = [
    ('MovieSetStreamBufferNumSectors', 0x8013E27C, 16, 1, 0x80141A14, 'write', 4),
    ('Movie_DecDCTBufSize', 0x8013EB28, 12, 1, 0x80020000, 'read', 2),
    ('UserFuncComplete', 0x80140FC8, 16, 0, 0x801429EC, 'read', 4),
    ('funcEvSpError', 0x80140FF4, 20, 0, 0x80142B08, 'write', 4),
    ('funcEvSpErrorx', 0x80141044, 20, 0, 0x80142B18, 'write', 4),
]


def api(lib, name, args, result=U32):
    f = getattr(lib, name)
    f.argtypes, f.restype = args, result
    return f


@pytest.fixture(scope='module')
def overlay_movie_production():
    library, provenance = build()
    # Explicit bus storage: actual runtime algorithms convert guest addresses
    # into this live host RAM. No calls.c host-only token adapter is linked.
    ram = ctypes.create_string_buffer(0x200000)
    lib = bind_library(library, ram)
    return lib, provenance, ram, library


def test_callback_projection_single_owner_and_actual_runtime_sources():
    source, _, receipt = production_projection()
    assert set(receipt['selected_targets']) == {hex(a) for a in EXPECTED.values()}
    assert all(pages == ['src/xport/game_callbacks_6.c'] for pages in receipt['target_owners'].values())
    assert receipt['actual_sf_draft_call_source'] == 'src/xport/game_callbacks.c'
    assert receipt['actual_runtime_bridge_source'] == 'src/xport/game_draft_runtime.c'
    assert not receipt['host_token_adapter_used']
    assert not receipt['interface_calls_dependency_stub_used']
    assert len([f for f in receipt['fragments'] if f.get('name', '').startswith('sf_callbacks_page_')]) == 8
    assert 'sf_native_tags[10]' in source
    assert 'sf_draft_call(' in source


@pytest.mark.parametrize('body', [
    'int page(unsigned target) { effect(); switch(target) { default: return 0; } }',
    'int page(unsigned target) { switch(target) { default: effect(); return 0; } }',
    'int page(unsigned target) { switch(target) { case 1: return 1; case 1: return 1; default: return 0; } }',
    'int page(unsigned target) { switch(other) { default: return 0; } }',
])
def test_callback_projection_rejects_preemption_or_effectful_default(body):
    with pytest.raises(ValueError):
        switch_projection(body, {9})


def test_actual_runtime_guest_and_high_host_pointer_paths(overlay_movie_production):
    lib, receipt, ram, _ = overlay_movie_production
    assert receipt['actual_runtime_algorithms_compiled_verbatim']
    ptr = api(lib, 'sf_draft_guest_ptr', [U32], ctypes.c_void_p)
    encode = api(lib, 'sf_draft_guest_address', [ctypes.c_void_p])
    native_ptr = api(lib, 'sf_draft_native_pointer', [U32], ctypes.c_void_p)
    base = ctypes.addressof(ram)
    assert ptr(0) is None
    assert ptr(0x80141A14) == base + 0x141A14
    assert encode(base + 0x141A14) == 0x80141A14
    assert ptr(0x1F800000) is None  # explicitly outside this fixture's RAM boundary
    storage = (ctypes.c_uint16 * 2)(0x8000, 0xA55A)
    address = ctypes.addressof(storage)
    if address <= 0xFFFFFFFF:
        pytest.skip('High native pointer representation requires a pointer above4GiB')
    api(lib, 'sf_test_bind_native_span', [ctypes.c_void_p, ctypes.c_size_t], None)(address, ctypes.sizeof(storage))
    token = encode(address)
    assert token and ptr(token) == address and native_ptr(token) == address
    assert ptr(token + ctypes.sizeof(storage)) is None
    for name in ['Movie_DecDCTBufSize', 'sf_Movie_DecDCTBufSize']:
        assert api(lib, name, [U32])(token) == 0x8000
    assert list(storage) == [0x8000, 0xA55A]
    api(lib, 'sf_test_bind_native_span', [ctypes.c_void_p, ctypes.c_size_t], None)(None, 0)


def test_listed_legacy_movie_entry_forwards_one_fullword(overlay_movie_production):
    lib, _, ram, _ = overlay_movie_production
    legacy = api(lib, 'sub_8013E27C', [ctypes.c_int32], ctypes.c_int32)
    word = ctypes.c_uint32.from_buffer(ram, 0x141A14)
    for value in [-2147483648, -1, 0, 25, 2147483647]:
        word.value = 0xa5a5a5a5
        assert legacy(value) == 0
        assert word.value == value & 0xffffffff


@pytest.mark.parametrize('case', CASES, ids=lambda c: c[0])
@pytest.mark.parametrize('path', ['native', 'guest', 'production_dispatch'])
def test_MOVIE_original_full_RAM_and_selected_real_route(overlay_movie_production, case, path):
    lib, provenance, host, _ = overlay_movie_production
    original = ROOT / provenance['raw_input']
    if not original.is_file():
        pytest.skip('Local original MOVIE overlay not supplied')
    raw = original.read_bytes()
    assert hashlib.sha256(raw).hexdigest() == provenance['raw_input_sha256']
    name, entry, extent, argc, address, kind, width = case
    code = raw[entry - 0x8013D630:entry - 0x8013D630 + extent]
    function = api(lib, ('sf_' if path == 'guest' else '') + name, [U32] * argc) if path != 'production_dispatch' else None
    dispatch = api(lib, 'sf_test_actual_movie_dispatch', [U32, U32, ctypes.POINTER(U32)])
    rng = random.Random('MOVIE selected production route ' + name)
    values = [0, 1, 2, 255, 256, 65535, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF] + [rng.getrandbits(32) for _ in range(128)]
    for value in values:
        ram = bytearray([0xA5]) * 0x200000
        ram[0x13D630:0x13D630 + len(raw)] = raw
        import struct
        struct.pack_into('<I', ram, address - 0x80000000, value)
        args = [] if not argc else [value if name == 'MovieSetStreamBufferNumSectors' else address]
        before = bytes(ram)
        access = []
        returned, _ = execute(code, entry, args, bytearray(0x200), 0x0F000000,
                              stack_pointer=0x0F0001C0, global_pointer=0x80115C68,
                              data_regions={0x80000000: ram}, access_log=access)
        assert access == [(kind, address, width)]
        ctypes.memmove(ctypes.addressof(host), before, len(ram))
        observed = function(*args) if function else dispatch(entry, len(args), (U32 * len(args))(*args) if args else None)
        assert observed == returned
        assert bytes(host) == ram


def failure(overlay_movie_production, case):
    _, _, _, library = overlay_movie_production
    output = library.parent / ('fatal-' + uuid.uuid4().hex + '.json')
    result = subprocess.run([sys.executable, str(ROOT / 'tools/build_overlay_dispatch.py'),
                             '--failure', case, '--output', str(output)], cwd=ROOT,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=30)
    assert result.returncode == 86, result.stdout
    receipt = json.loads(output.read_text())
    assert receipt['terminated'] and receipt['rejected_before_guest_effects']
    assert receipt['watched_guest_accesses'] == 0
    return receipt


@pytest.mark.parametrize('name', EXPECTED)
def test_no_resident_image_real_error_before_leaf_access(overlay_movie_production, name):
    record = failure(overlay_movie_production, 'absent:' + name)
    assert 'no resident' in record['diagnostic_format']


@pytest.mark.parametrize('name', ['MovieSetStreamBufferNumSectors', 'Movie_DecDCTBufSize'])
def test_arity_rejected_before_image_guard_and_guest_effect(overlay_movie_production, name):
    record = failure(overlay_movie_production, 'arity:' + name)
    assert 'requires at least' in record['diagnostic_format']


def test_wrong_resident_image_and_every_actual_guard_word(overlay_movie_production):
    _, provenance, _, _ = overlay_movie_production
    if not (ROOT / provenance['raw_input']).is_file() or not (ROOT / 'analysis/retail-1.0/extracted/BIN/PARK.OVL').is_file():
        pytest.skip('Local MOVIE/PARK originals not supplied')
    for name, target in EXPECTED.items():
        assert 'no resident' in failure(overlay_movie_production, 'wrong:' + name)['diagnostic_format']
        guards = provenance['guarded_addresses'][hex(target)]
        assert guards
        for guard in guards:
            assert 'no resident' in failure(overlay_movie_production, 'modified:' + name + ':' + guard)['diagnostic_format']


def test_MOVIE_typed_matching_manifest_scope():
    ledger = json.loads((ROOT / 'config/overlay_matching.json').read_text())
    movie = next(row for row in ledger['versions']['SCUS_942.40_MAIN'] if row['id'] == 'MOVIE')
    # The dispatcher-certified production paths are a subset of the hash-pinned manifest:
    # credited game functions plus uncredited PsyQ library routines.
    pinned = movie['functions'] + movie['library_routines']
    manifest = {f['name']: int(f['address'], 16) for f in pinned}
    assert all(manifest.get(name) == address for name, address in EXPECTED.items())
    assert sum(f['size'] for f in pinned if f['name'] in EXPECTED) == 84
    # Library code placed whole in MOVIE.OVL is never credited as game C.
    library = {f['name'] for f in movie['library_routines']}
    assert {'Movie_DecDCTBufSize', 'UserFuncComplete', 'funcEvSpError', 'funcEvSpErrorx'} <= library
    assert not library & {f['name'] for f in movie['functions']}
    assert all(f['library']['archive'] in {'LIBPRESS.LIB', 'LIBMCRD.LIB', 'LIBCARD.LIB'} for f in movie['library_routines'])
