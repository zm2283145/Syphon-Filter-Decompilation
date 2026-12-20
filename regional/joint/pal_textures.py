"""PAL sprite descriptors, name tables, compass marks and observed storage."""
import struct

from elf32 import read_elf
from italian_checks import check_call, check_named_call, original
from italian_data import compile_source
from italian_storage import startup
from italian_weapons import confirm_slots
from main_data import extract, load_main_data
from native_link import Unit, address_pair, assemble_data, sprite_storage
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from regional_lib import ROOT, matching_config, read_json, sha

TABLE = 'gMultiTextures'
COUNTS = (6, 16, 12, 16, 8)
ORDER = (0, 1, 2, 4, 3)
SOURCE = 'regional/joint/pal_textures.c'


def init_window(image, labels):
    """Confirm the five-descriptor count in its unique INIT call context."""
    call = labels['SetupMultiTextures']
    needle = struct.pack('<I', 0x0c000000 | (call & 0x0fffffff) >> 2)
    hits = []
    off = image.find(needle, 24)
    while off >= 0:
        if off % 4 == 0 and off + 24 <= len(image):
            hi, lo, _, count = struct.unpack_from('<4I', image, off - 8)
            if (hi >> 16 == 0x3c06 and lo >> 16 == 0x24c6 and count == 0x24050005
                    and address_pair(hi, lo) == labels[TABLE]):
                hits.append(off)
        off = image.find(needle, off + 1)
    if len(hits) != 1:
        raise ValueError('Missing or ambiguous INIT multi-texture setup')
    off, = hits
    for delta, symbol in [(-24, 'strcmp'), (0, 'SetupMultiTextures'),
                          (8, 'SpriteCreateFootFx'), (16, 'ObjectTextureAnimationsHack')]:
        check_call(image, off + delta, labels[symbol])
    if (struct.unpack_from('<3I', image, off - 20) != (0x02802021, 0x14400009, 0x02602021)
            or struct.unpack_from('<I', image, off + 12)[0] != 0x02602021
            or struct.unpack_from('<I', image, off + 20)[0] != 0):
        raise ValueError('Different INIT texture call context')
    return off


def init_caller(version, us_labels, labels):
    us = read_json(ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/INIT.json')
    row, = (r for r in us['functions'] if r['name'] == 'InitLoadHogTextures')
    raw = (ROOT / us['input']).read_bytes()
    start = int(row['address'], 16) - int(us['load_address'], 16)
    body = raw[start:start + row['size']]
    if (sha(raw) != us['file_sha256'] or sha(body) != row['target_sha256']
            or init_window(raw, us_labels) != start + 0xfc):
        raise ValueError('Unverified US texture caller')
    evidence = read_json(ROOT / 'regional/overlays/evidence.json')
    entry, = (r for r in evidence['counterparts'] if r['version'] == version['version'])
    regional = (ROOT / version['executable']).parent.joinpath('BIN', 'INIT.OVL').read_bytes()
    if (entry['bank'] != 'INIT' or sha(regional) != entry['file_sha256']
            or entry['executable_sha256'] != version['executable_sha256']):
        raise ValueError('Wrong regional INIT input')
    init_window(regional, labels)
    return body


def check_suffix(before, after):
    # BulletTextureGet indexes the 26 IDs. InterfacePlaceRadarHeading
    # walks two rectangles per direction and skips x == 0. Only the
    # twelve visible y coordinates shift by half the view height change.
    if (len(before) != 324 or len(after) != 324 or before[60:164] != after[60:164]
            or any(i >= 6 for i in struct.unpack_from('<26I', after, 60))
            or before[292:] != after[292:] or after[292:] != bytes([255]) * 32):
        raise ValueError('Unexpected bullet IDs or interface steps')
    for i in range(16):
        offset = 164 + i * 8
        x, y, w, h = struct.unpack_from('<4h', before, offset)
        if (i % 4 == 1) != (x == 0) or not x and (y or w or h):
            raise ValueError('Different compass mark presence')
        if struct.unpack_from('<4h', after, offset) != (x, y + (8 if x else 0), w, h):
            raise ValueError('Different compass mark geometry')


def texture_layout(sources, retail, image, us_labels, labels):
    table = sources[TABLE]
    before = original(retail, table)
    after = extract(image, labels[TABLE], 324)
    check_suffix(before, after)
    for symbols in (us_labels, labels):
        for name, offset in [('sf_bullet_texture_ids', 60), ('SfInterfaceModeSteps', 292)]:
            if symbols[name] != symbols[TABLE] + offset:
                raise ValueError('Incorrect multi-texture subview: ' + name)
    if (int(table['address'], 16) != us_labels[TABLE]
            or us_labels['SfCompassRects'] != us_labels[TABLE] + 164):
        raise ValueError('Wrong US multi-texture base')
    ptrs = {int(r['address'], 16): name for name, r in sources.items()}
    pointers = {int(addr, 16): name for name, addr in table['symbols'].items()}
    slots, targets, extras, strings, storage = {}, {}, {}, [], {}
    name_end = labels[TABLE]
    record_end = labels['sf_footfx_textures']
    for i in ORDER:
        offset = 12 * i
        count, up, ub = struct.unpack_from('<3I', before, offset)
        total, names, records = struct.unpack_from('<3I', after, offset)
        if (count != COUNTS[i] or total != count or names + count * 4 != name_end
                or records + count * 44 != record_end or records % 4):
            raise ValueError('Invalid multi-texture descriptor or extent')
        label, array = pointers[up], pointers[ub]
        if (label in labels or label in extras or array in labels and labels[array] != records
                or i == 0 and (array != 'sf_bullet_textures' or labels[array] != records)):
            raise ValueError('Conflicting texture set binding')
        slots[offset + 4], slots[offset + 8] = label, array
        targets[label], targets[array] = names, records
        storage[i] = records
        row = sources[label]
        if int(row['address'], 16) != up or row['size'] != 4 * count or row['section'] != '.data':
            raise ValueError('Wrong texture pointer table: ' + label)
        sites = {}
        for j in range(0, count * 4, 4):
            old, = struct.unpack_from('<I', original(retail, row), j)
            new, = struct.unpack('<I', extract(image, names + j, 4))
            key = ptrs[old]
            data = original(retail, sources[key])
            if (key in extras or key in labels or new % 4 or int(sources[key]['address'], 16) != old
                    or data != extract(image, new, len(data)) or not data.endswith(b'\0')
                    or len(data) != (data.index(0) + 4) & ~3 or any(data[data.index(0):])):
                raise ValueError('Wrong or duplicate sprite name: ' + key)
            if i == j == 0:
                if key != 'D_80115EE0' or sources[key]['section'] != '.sdata' or data != bytes(4):
                    raise ValueError('Missing empty sprite sentinel')
            else:
                if not data[0] or sources[key]['section'] != '.rdata':
                    raise ValueError('Invalid sprite name section')
                strings.append((new, len(data)))
            sites[j] = key
            extras[key] = (new, {})
        if len(set(sites.values())) != count:
            raise ValueError('Incomplete sprite name references')
        extras[label] = (names, sites)
        name_end, record_end = names, records
    strings.sort()
    if (len(strings) != 57 or strings[-1][0] + strings[-1][1] - strings[0][0] != 780
            or any(a + z != b for (a, z), (b, _) in zip(strings, strings[1:]))
            or len(extras) != 63 or len(slots) != 10 or targets.keys() != table['symbols'].keys()):
        raise ValueError('Incomplete sprite table or label inventory')
    return extras, slots, targets, storage


def texture_fields(folder, version, ledger, providers, image, sources, us, retail, us_labels, labels, records):
    # Re-link the same retained caller objects against both complete
    # originals before reusing the US stride and sentinel checks.
    original_code = {r['name']: r for r in us['functions']}
    regional = matching_config(version, ledger)
    evidence = {('INIT', 'InitLoadHogTextures'): init_caller(version, us_labels, labels)}
    for name in ('SetupMultiTextures', 'SpriteInitTextureRam', 'EGSTextureCreate',
                 'SpriteCreateFootFx', 'BulletTextureGet', 'SpriteInitTemporary'):
        unit = providers[name]
        row = original_code[name]
        if unit.row['us_address'] != row['address'] or unit.size != row['size']:
            raise ValueError('Different sprite storage caller: ' + name)
        evidence['MAIN', name] = verify_body(folder, unit, us, row, retail)
        verify_body(folder, unit, regional, unit.row, image)
    for name, site, symbol in [('SetupMultiTextures', 0x90, 'SpriteInitTextureRam'),
                               ('SpriteInitTextureRam', 0x30, 'EGSTextureCreate'),
                               ('SpriteCreateFootFx', 0x20, 'SpriteInitTextureRam'),
                               ('SpriteCreateFootFx', 0x30, 'SpriteInitTextureRam')]:
        check_named_call(read_elf(providers[name].path), site, symbol)
    for name in (TABLE, 'D_80115EE0', 'D_8010C228', 'D_8010C1E8', 'D_8010C1B8', 'D_8010C198', 'D_8010C158'):
        evidence['MAIN', name] = original(retail, sources[name])
    # Table rows are independent views. The foot FX and temporary
    # arrays have separate named references in the resident code.
    arrays = {f'{TABLE}[{i}]': pos for i, pos in records.items()}
    for name in ('sf_footfx_textures', 'sf_sprite_temporary', 'sf_sprite_temporary_lengths'):
        arrays[name] = labels[name]
    left = startup(retail, int(us['global_pointer'], 16))
    right = startup(image, int(version['global_pointer'], 16))
    for addr, size, proof in sprite_storage(evidence):
        name = proof[3]
        target = arrays.pop(name)
        if (name in us_labels and addr != us_labels[name] or target % 4
                or not left[0] <= addr <= left[1] - size or not right[0] <= target <= right[1] - size):
            raise ValueError('Unverified sprite storage range: ' + name)
        yield (target, size), (*proof, 0)
    if arrays:
        raise ValueError('Unverified sprite storage references')


def texture_provider(folder, version, ledger, labels, providers, image):
    us = read_json(US_CONFIG)
    us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    us_labels = {r['name']: int(r['address'], 16) for k in ('functions', 'external_functions', 'global_symbols')
                 for r in us[k]}
    retail = US_EXE.read_bytes()
    sources = {r['name']: r for r in load_main_data(us, image=retail)['objects']}
    extras, slots, targets, records = texture_layout(sources, retail, image, us_labels, labels)
    fields = list(texture_fields(folder, version, ledger, providers, image, sources, us, retail,
                                 us_labels, labels, records))
    source = sources[TABLE]
    for cfg, path, raw, address in [(us, source['source_path'], retail, us_labels[TABLE]),
                                    (version, SOURCE, image, labels[TABLE])]:
        directory = folder / ('sprites-us' if cfg is us else 'sprites-pal')
        directory.mkdir(exist_ok=True)
        asm = compile_source(directory, path, source.get('compiler', us['compiler']), us, cfg, True)
        unit = Unit('MAIN', source, asm, False, {})
        assemble_data([unit], directory)
        wanted = bytearray(extract(raw, address, 324))
        for pos in slots:
            struct.pack_into('<I', wanted, pos, 0)
        for obj, padding in ((asm.with_suffix('.o'), 12), (unit.path, 0)):
            confirm_slots(obj, slots)
            content, = (s['data'] for s in read_elf(obj)['sections'] if s['name'] == '.data')
            if content != wanted + bytes(padding):
                raise ValueError('Compiled sprite data or section alignment differs')
        if cfg is version:
            regional_object = unit.path
    table = dict(source, source_path=SOURCE, address=hex(labels[TABLE]),
                 target_sha256=sha(extract(image, labels[TABLE], 324)),
                 symbols={k: hex(v) for k, v in targets.items()})
    return Unit('MAIN', table, regional_object, False, targets), extras, fields
