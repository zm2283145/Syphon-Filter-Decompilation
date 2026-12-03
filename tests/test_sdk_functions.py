"""SDK library credit: manifest placement and relocation-aware linking from library bytes."""
import hashlib
import json
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from sdk_functions import link, load_sdk_functions


def test_committed_manifest_lies_in_sdk_ranges():
    config = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    rows = load_sdk_functions(config)
    assert rows and all(r['source_path'] == 'config/sdk_functions.json' for r in rows)
    spans = [(int(r['address'], 16), r['size']) for r in rows]
    assert all(a + s <= b for (a, s), (b, _) in zip(spans, spans[1:]))


def test_link_takes_only_relocation_fields_from_retail():
    image = bytearray(0x800 + 16)
    words = [0x0C000000 | 0x123, 0x3C028011, 0x24420004, 0x03E00008]
    struct.pack_into('<4I', image, 0x800, *words)
    library = struct.pack('<4I', 0x0C000000, 0x3C020000, 0x24420004, 0x03E00008)
    row = dict(address='0x80010000', size=16)
    routine = (library, [(0, 0x4A, ('sym', 1)), (4, 0x52, ('sym', 2))], {1: 'callee'}, {})
    assert link(row, routine, bytes(image), {}) == bytes(image[0x800:])
    with pytest.raises(ValueError, match='reach'):
        link(row, routine, bytes(image), {'callee': 0x80000000})
    changed = library[:8] + struct.pack('<I', 0x24420008) + library[12:]
    with pytest.raises(ValueError, match='non-relocated'):
        link(row, (changed,) + routine[1:], bytes(image), {})