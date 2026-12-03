"""main-a retail reconstructions: manifest/slot consistency and original fingerprints."""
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
