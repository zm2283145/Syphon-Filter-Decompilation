"""SDK library credit: manifest placement and relocation-aware linking from library bytes."""
import hashlib
import json
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from psyq_lib import Obj, Section
from sdk_functions import link, link_section, load_sdk_functions, validate_sections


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


def test_link_distinguishes_callback_addresses_with_identical_instruction_bits():
    row = dict(address='0x80010000', size=8)
    data = struct.pack('<II', 0x3C028013, 0x2442C8A0)
    routine = (data, [(0, 0x52, ('sym', 1)), (4, 0x54, ('sym', 1))], {1: 'callback'}, {})
    image = bytes(0x800) + data
    assert link(row, routine, image, {'callback': 0x8012C8A0}) == data
    for wrong in (0x8013C8A0, 0x8012C8A4):
        with pytest.raises(ValueError, match='address of callback'):
            link(row, routine, image, {'callback': wrong})


def test_section_checks_inventory_and_internal_calls_before_splitting():
    obj = Obj()
    text = obj.sections[2] = Section(2, '.text', 0, 4)
    text.data = bytearray(struct.pack('<4I', 0x0C000000, 0, 0x03E00008, 0))
    text.patches = [(0, 0x4A, (('op', 0x2C), ('const', 8), ('secbase', 2)))]
    obj.xdefs[1] = ('entry', 2, 8)
    rows = [dict(address='0x80010000', size=8, symbol='local'),
            dict(address='0x80010008', size=8, symbol='entry')]
    image = bytearray(0x800) + text.data
    struct.pack_into('<I', image, 0x800, 0x0C004002)
    assert link_section(rows, obj, image, {}) == image[0x800:]
    with pytest.raises(ValueError, match='Incomplete'):
        link_section(rows[:1], obj, image, {})
    with pytest.raises(ValueError, match='Misplaced'):
        link_section([dict(rows[0], size=16)], obj, image, {})
    image[0x800] ^= 1
    with pytest.raises(ValueError, match='Wrong SDK jump'):
        link_section(rows, obj, image, {})


def test_section_partition_cannot_skip_or_repeat_bytes():
    first = dict(library='TEST.LIB', module='ONE', address='0x80010000', size=8, section_offset=0)
    second = dict(first, address='0x80010008', section_offset=8)
    validate_sections([first, second])
    for bad in (dict(second, section_offset=0), dict(second, address='0x80010010')):
        with pytest.raises(ValueError, match='partition'):
            validate_sections([first, bad])