"""Witness overlapping weapon views, sound settings and line-of-sight flags."""
import struct

from elf32 import read_elf
from main_data import extract, load_main_data
from native_link import address_pair
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from regional_lib import ROOT, matching_config, read_json

AVAILABLE = 'gWeaponsAvailable'
INDEX = 'mCurWeaponAnimIdx'
VOLUME = 'SfSoundMasterVolume'
MUSIC = 'SfByte_80116022'
LOS = 'D_80116060'
QUICK = 'SfLosQuickLength'
ANGLE = 'SfByte_80116062'
VRAM = 'gVramHogCount'
FIELDS = {'D_80115FBC': AVAILABLE, 'D_80115FC0': INDEX, 'D_80116020': VOLUME}

# Every instruction below is the unrelocated compiler word. The base
# register and addend are verified before checking both original targets.
SITES = {
    'SavePlayerPreserve': (AVAILABLE, ((0x58, 5, 0x3c030000), (0x5c, 6, 0x8c630000))),
    'SavePlayerRestore': (AVAILABLE, ((0x4c, 5, 0x3c010000), (0x50, 6, 0xac220000))),
    'iWeaponAllocateAnim': (INDEX, ((0, 7, 0x8f860000), (0x80, 7, 0x8f820000), (0xd0, 7, 0xaf830000))),
    'WeaponReplace': (INDEX, ((0x1d0, 7, 0x8f830000), (0x1fc, 7, 0xaf830000))),
    'SysSoundGetMasterVolume': (VOLUME, ((0, 5, 0x3c010000), (8, 6, 0x80220000))),
    'SysSoundSetMasterVolume': (VOLUME, ((8, 5, 0x3c010000), (16, 6, 0xa0250000))),
    'iLOSGeometry_IsIntersectPoint2CoplanarAnimFace': (QUICK, ((0x344, 7, 0x93840000),)),
    'LOSGeometry_GetIntersectLine2AnimFacePlane': (ANGLE, ((0x350, 7, 0x93820000),)),
    'SectorActivated': (VRAM, ((0x48, 7, 0x87820000),)),
    'sub_8006B90C': (MUSIC, ((0x348, 7, 0x93820000),)),
}


def sound_setup(raw, labels, gp):
    # Three signed byte loads with channel arguments 0, 1 and 2, then
    # the unsigned stereo flag. This window moves within the PAL caller.
    diff = labels[VOLUME] - gp
    if not -32768 <= diff <= 32764:
        raise ValueError('Sound settings outside GP reach')
    words = []
    for i, arg in enumerate((0x2021, 0x24040001, 0x24040002, 0)):
        target = labels['SetMasterVolume' if i < 3 else 'SetStereoMode']
        if target % 4 or target >> 28 != 8:
            raise ValueError('Invalid sound call address')
        words.extend([(0x83850000 if i < 3 else 0x93840000) | ((diff + i) & 65535),
                      0x0c000000 | ((target & 0x0fffffff) >> 2), arg])
    pattern = struct.pack('<12I', *words)
    site = raw.find(pattern)
    if site < 0 or site % 4 or raw.find(pattern, site + 1) >= 0:
        raise ValueError('Missing or ambiguous sound initialization sequence')
    return site


def verify_views(views):
    labels = {r['name']: int(r['address'], 16) for r in views}
    for base, extent, required, optional in [
        (AVAILABLE, 8, {AVAILABLE: (0, 8), INDEX: (4, 4)}, {}),
        (VOLUME, 4, {VOLUME: (0, 1), MUSIC: (2, 1)}, {'SfByte_80116021': (1, 1), 'SfSoundStereoFlag': (3, 1)}),
    ]:
        start = labels[base]
        spans = {r['name']: (labels[r['name']] - start, r['size']) for r in views
                 if labels[r['name']] < start + extent and start < labels[r['name']] + r['size']}
        expected = {**required, **{k: v for k, v in optional.items() if k in labels}}
        if start % 4 or spans != expected:
            raise ValueError('Unexpected settings field overlap: ' + base)
    return labels


def verify_access(elf, symbol, sites, originals):
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    refs = [(off, info & 255) for s in elf['sections'] if s['name'] == '.rel.text'
            for off, info in struct.iter_unpack('<II', s['data'])
            if elf['symbols'][info >> 8]['name'] == symbol]
    if refs != [(off, kind) for off, kind, _ in sites]:
        raise ValueError('Missing or extra settings relocation: ' + symbol)
    for off, kind, expected in sites:
        if struct.unpack_from('<I', text, off)[0] != expected:
            raise ValueError('Unexpected settings instruction')
        for body, address, gp in originals:
            word, = struct.unpack_from('<I', body, off)
            if word >> 16 != expected >> 16:
                raise ValueError('Unexpected original settings access')
            if kind == 5:
                continue
            if kind == 6:
                hi, = struct.unpack_from('<I', body, sites[0][0])
                if symbol == VOLUME and struct.unpack_from('<I', body, off - 4)[0] != 0x00240821:
                    raise ValueError('Missing volume index')
                target = address_pair(hi, word)
            else:
                target = gp + struct.unpack_from('<h', body, off)[0]
            if target != address:
                raise ValueError('Wrong settings destination: ' + symbol)


def flag_address(raw, labels, views, us):
    start = labels[QUICK] - int(us)
    spans = {r['name']: (labels[r['name']] - start, r['size']) for r in views
             if labels[r['name']] < start + 4 and start < labels[r['name']] + r['size']}
    if (start % 4 or spans != {QUICK: (int(us), 1), ANGLE: (1 + int(us), 1)}
            or int.from_bytes(extract(raw, start - 4, 4), 'little') != labels['D_80128040']
            or labels[VRAM] != start + (10 if us else 4)
            or labels['gSHCount'] != start + (12 if us else 8)
            or extract(raw, start, 4) != bytes([0, 1, 1, 0] if us else [1, 1, 0, 0])):
        raise ValueError('Unexpected line-of-sight flags or neighbors')
    return start


def settings_tables(folder, version, ledger, image, providers):
    us = read_json(US_CONFIG)
    us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    retail = US_EXE.read_bytes()
    data = {r['name']: r for r in load_main_data(us, image=retail)['objects']}
    functions = {r['name']: r for r in us['functions']}
    regional = matching_config(version, ledger)
    inputs, flags = [], []
    for config, raw in ((us, retail), (regional, image)):
        labels = verify_views(config['global_symbols'])
        labels.update({r['name']: int(r['address'], 16) for k in ('functions', 'external_functions')
                       for r in config[k]})
        gp = int(config['global_pointer'], 16)
        site = sound_setup(raw, labels, gp)
        pc = struct.unpack_from('<I', raw, 0x18)[0] + site - 0x800
        if (not int(config['text_start'], 16) <= pc <= int(config['text_end_exclusive'], 16) - 48
                or 'SysInitSound' in labels and pc != labels['SysInitSound'] + 0x2dc):
            raise ValueError('Wrong sound initialization site')
        inputs.append((config, raw, labels, gp))
        flags.append(flag_address(raw, labels, config['global_symbols'], config is us))
    for name, (symbol, sites) in SITES.items():
        unit = providers[name]
        source = functions[name]
        if source['address'] != unit.row['us_address'] or unit.size != source['size']:
            raise ValueError('Different settings caller: ' + name)
        originals = [(verify_body(folder, unit, cfg, source if cfg is us else unit.row, raw), labels[symbol], gp)
                     for cfg, raw, labels, gp in inputs]
        verify_access(read_elf(unit.path), symbol, sites, originals)
    source = data[LOS]
    if (int(source['address'], 16) != flags[0] or source['section'] != '.sdata'
            or source['size'] != 4 or source.get('symbols')):
        raise ValueError('Different US line-of-sight flag label')
    result = {LOS: (flags[1], 4)}
    for name, symbol in FIELDS.items():
        row = data[name]
        before, after = (labels[symbol] for _, _, labels, _ in inputs)
        if (row['size'] != 4 or row['section'] != '.sdata' or row.get('symbols')
                or int(row['address'], 16) != before or extract(retail, before, 4) != extract(image, after, 4)):
            raise ValueError('Different initialized settings word: ' + name)
        result[name] = (after, 4)
    return result
