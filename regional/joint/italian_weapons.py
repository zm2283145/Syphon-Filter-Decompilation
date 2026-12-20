"""Prove the 26 weapon records and the distinct C labels they reference."""
import struct

from elf32 import read_elf
from main_data import extract
from italian_checks import original


def map_slots(before, after, symbols):
    if len(before) != 912 or len(after) != 912 or len(symbols) != 23:
        raise ValueError('Unexpected weapon table or pointer inventory')
    owners = {int(value, 16): name for name, value in symbols.items()}
    bindings, sites = {}, {}
    for off in range(0, 912, 4):
        left, = struct.unpack_from('<I', before, off)
        right, = struct.unpack_from('<I', after, off)
        if off < 26 * 32 and off % 32 == 0:
            name = owners.get(left)
            if name is None or right % 4 or bindings.setdefault(name, right) != right:
                raise ValueError('Unknown or inconsistent weapon label')
            sites[off] = name
        elif left != right:
            raise ValueError('Non-pointer weapon data differs')
    if bindings.keys() != symbols.keys() or len(set(bindings.values())) != len(bindings):
        raise ValueError('Incomplete or colliding weapon labels')
    return bindings, sites


def weapon_labels(sources, retail, image, address, us_views, regional_views):
    row = sources['gWeaponInfo']
    for views, start in ((us_views, int(row['address'], 16)), (regional_views, address)):
        for symbol, offset in [('gWeaponInfo', 0), ('sf_ui_weapon_view', 8), ('SfWeaponNextIDTable', 832),
                               ('SfWeaponPreviousIDTable', 860), ('SfParticleFloorCounts', 888)]:
            if int(views[symbol]['address'], 16) != start + offset:
                raise ValueError('Conflicting weapon subview: ' + symbol)
    before = original(retail, row)
    after = extract(image, address, row['size'])
    bindings, sites = map_slots(before, after, row['symbols'])
    sections = {'.rdata': [], '.sdata': []}
    for name, target in bindings.items():
        source = sources[name]
        label = original(retail, source)
        if (source['address'] != row['symbols'][name] or source['section'] not in sections
                or label != extract(image, target, len(label)) or not label.endswith(b'\0')
                or len(label) != (label.index(0) + 4) & ~3 or any(label[label.index(0):])):
            raise ValueError('Unverified weapon label: ' + name)
        sections[source['section']].append((target, len(label)))
    for key, count in [('.rdata', 18), ('.sdata', 5)]:
        spans = sorted(sections[key])
        if len(spans) != count or any(a + size != b for (a, size), (b, _) in zip(spans, spans[1:])):
            raise ValueError('Discontinuous weapon labels: ' + key)
    return bindings, sites


def confirm_slots(path, sites):
    obj = read_elf(path)
    payload, = (s['data'] for s in obj['sections'] if s['name'] == '.data')
    relocs, = (s['data'] for s in obj['sections'] if s['name'] == '.rel.data')
    witnessed = {}
    for off, info in struct.iter_unpack('<II', relocs):
        symbol = obj['symbols'][info >> 8]
        if (off in witnessed or info & 255 != 2 or symbol['section'] or symbol['value']
                or payload[off:off + 4] != bytes(4)):
            raise ValueError('Unexpected weapon pointer relocation')
        witnessed[off] = symbol['name']
    if witnessed != sites:
        raise ValueError('Weapon pointers do not match C labels')
