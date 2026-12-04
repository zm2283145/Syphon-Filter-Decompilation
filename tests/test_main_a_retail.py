"""main-a retail reconstructions: manifest/slot consistency and original fingerprints."""
import ctypes
import hashlib, json
from pathlib import Path
import pytest

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = json.loads((ROOT / 'config/recovered_functions.json').read_text())
SLOTS = {r['name']: r for r in json.loads((ROOT / 'config/ps1_matching.json').read_text())['functions']}
ROWS = [f for f in MANIFEST['functions'] if f.get('test_kind') == 'main_a_retail']


@pytest.mark.parametrize('row', ROWS, ids=lambda r: r['name'])
def test_slot_matches_manifest(row):
    slot = SLOTS[row['name']]
    assert int(slot['address'], 16) == int(row['retail'], 16)
    assert slot['size'] == row['size']
    source = (ROOT / 'src/recovered/main_a_retail.c').read_text()
    guest = (ROOT / 'src/xport/recovered/main_a_retail.c').read_text()
    assert ' ' + row['name'] + '(' in source and ' sf_' + row['name'] + '(' in guest


@pytest.mark.parametrize('row', ROWS, ids=lambda r: r['name'])
def test_original_fingerprint(row):
    path = ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40'
    if not path.is_file():
        pytest.skip('Original executable not supplied locally')
    data = path.read_bytes()
    offset = int(row['retail'], 16) - 0x80010000 + 0x800
    assert hashlib.sha256(data[offset:offset + row['size']]).hexdigest() == SLOTS[row['name']]['target_sha256']


def test_recovered_us_callbacks_dispatch_and_preserve_results(native, guest_globals):
    dispatch = native.sf_recovered_callbacks
    word = ctypes.c_uint32
    dispatch.argtypes = [word, word, ctypes.POINTER(word), ctypes.POINTER(word)]
    dispatch.restype = ctypes.c_int32
    hook_type = ctypes.CFUNCTYPE(word, word, word, ctypes.POINTER(word))
    native.sf_test_actor_set_hook.argtypes = [hook_type]
    native.sf_test_actor_set_hook.restype = None
    calls = []
    replies = {}

    @hook_type
    def record(target, count, arguments):
        calls.append((target, tuple(arguments[i] for i in range(count))))
        return replies.get(target, 0)

    def invoke(address):
        result = word(0xdeadbeef)
        assert dispatch(address, 0, None, ctypes.byref(result)) == 1
        return result.value

    native.sf_test_actor_set_hook(record)
    try:
        radio = ctypes.c_uint8.from_address(0x80116944)
        pending = ctypes.c_uint8.from_address(0x80116A91)
        word.from_address(0x801162E8).value = 0x80125400
        radio.value = 1
        assert invoke(0x80017E18) == 0
        assert calls == [(0x80016834, (0x80017E18, 1, 0))]

        radio.value = 0
        for handle in (0xffff, 0x1234):
            calls.clear()
            replies[0x80085D04] = 0x56780000 | handle
            replies[0x800861AC] = 0x13579bdf
            pending.value = 1
            assert invoke(0x80017E18) == (handle if handle == 0xffff else 0x13579bdf)
            assert calls[0] == (0x80085D04, (0x80125400, 0))
            assert calls[1:] == ([] if handle == 0xffff else [(0x800861AC, (handle, 1))])
            assert pending.value == 0

        calls.clear()
        replies[0x80016184] = 0xa5a55a5a
        assert invoke(0x80034C00) == 0xa5a55a5a
        assert calls == [(0x80016094, ()), (0x80016184, (5,))]
        calls.clear()
        replies[0x800C8A9C] = 0x12345678
        assert invoke(0x8006CA48) == 0x12345678
        assert calls == [(0x800C8A9C, (0x8006C5F0, 0, 0))]

        ctypes.memset(0x80128DA8, 0x5a, 18)
        assert invoke(0x8006C5F0) == 0xffffffff
        assert ctypes.string_at(0x80128DA8, 18) == b'\x5a' * 4 + b'\xff' * 10 + b'\x5a' * 4
        ctypes.c_uint8.from_address(0x80115C89).value = 255
        calls.clear()
        assert invoke(0x80014CF0) == 255
        assert calls == []
    finally:
        native.sf_test_actor_set_hook(hook_type())
