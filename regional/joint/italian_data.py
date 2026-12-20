"""Small initialized-data provider set for the partial PAL MAIN links."""
from collections import defaultdict
from pathlib import Path
import struct
import subprocess
import sys

from regional_lib import ROOT, defines, read_json, sha
from elf32 import read_elf
from main_data import extract, load_main_data
from native_link import Unit, assemble_data
from port_regional import US_CONFIG, US_EXE
from italian_weapons import weapon_labels, confirm_slots
from pal_profiles import reviewed
from pal_settings import LOS

# US labels identify existing C definitions. Their numerical suffixes are
# never address bindings in the regional link.
OBJECTS = {
    'gWeaponInfo': ('gWeaponInfo', 0, 912),
    'D_8010B67C': ('gNullSequence', 0, 24),
    'hmdMin': ('SfHmdDefaultBoxMin', 0, 16),
    'hmdMax': ('SfHmdDefaultBoxMax', 0, 16),
    'D_8010E1EC': ('gEGSIdentityMatrix', 0, 16),
    'D_8010E1FC': ('gEGSIdentityMatrix', 16, 24),
    'D_80115CCC': ('gameObjectsInfo', 0, 4),
    'D_801165F8': ('sf_list_state', 0, 4),
    'D_801165FC': ('sf_list_state', 4, 4),
}

# Each site is the low relocation. The nine matrix halfword reads reach
# both label blocks, independently of the whole-matrix setter operands.
READERS = {
    'WeaponGetTip': [(96, 'gWeaponInfo', 0), (200, 'gWeaponInfo', 608)],
    'WeaponReplace': [(80, 'gWeaponInfo', 0)],
    'WeaponTaser': [(916, 'gWeaponInfo', 468), (1592, 'gWeaponInfo', 468)],
    'PlayerReinit': [(44, 'gWeaponInfo', 42), (68, 'gWeaponInfo', 426)],
    'CASGetAnimSequence': [(20, 'gNullSequence', 0)],
    'EGSAnimHMDCreate': [(124, 'SfHmdDefaultBoxMin', 0), (168, 'SfHmdDefaultBoxMax', 0)],
    'EGSFrameSetIdentityMatrix': [(12, 'gEGSIdentityMatrix', 0)],
    'EGSFrameSetIdentityRotationMatrix': [(12, 'gEGSIdentityMatrix', 0)],
    'EGSFrameGetRotationMatrix': [(40 + i * 16, 'gEGSIdentityMatrix', i * 2) for i in range(9)],
    'LevelGameObjectIsInvisibleClass': [(32, 'gameObjectsInfo', 0)],
    'LevelGetGameObjectMatrix': [(40, 'gameObjectsInfo', 0)],
    'EGSListAdd': [(0, 'sf_list_state', 0), (72, 'sf_list_state', 4)],
    'EGSListRemove': [(124, 'sf_list_state', 0), (128, 'sf_list_state', 4)],
}


# Each additional word requires an independently compiled load and store
# from distinct retained callers. Repeated zero initializers are not evidence.
WORDS = read_json(Path(__file__).with_name('italian_words.json'))


# These labels each have two complete
# access views with independent names for the load and the store.
ALIASES = {
    'D_80115CC0': (('D_80115CC0', 'LevelDoEOLMovie', 16, 7),
                   ('SfLevelObjectiveInstructionsCallback', 'LevelSetObjectiveInstructionsCallback', 4, 7)),
    'D_80115E40': (('SfCASPendingList', 'CASProcess', 8, 7),
                   ('mCASGobjList', 'SYSCasInit', 12, 7)),
    'D_80115E80': (('gSniperModeWords', 'ParticleInitLifeColor', 4, 6),
                   ('gSniperMode', 'ObjectAimModeEnter', 88, 7)),
    'D_80115F48': (('SfDirectionSprites', 'iDestroyDirectionSprites', 28, 7),
                   ('sf_ui_direction_first', 'iSetupDirectionSprites', 96, 7)),
    'D_80116058': (('SfCobjInfoUnusedListAddr', 'SfCobjRemoveGobjFromList', 116, 7),
                   ('mCobjInfoUnusedList', 'CobjInit', 28, 7)),
}


def data_profile(profile):
    return (reviewed(OBJECTS, profile.omitted_objects), reviewed(WORDS, profile.omitted_words),
            reviewed(ALIASES, profile.omitted_aliases), reviewed(READERS, profile.omitted_readers))


def paired_words(registered, sources, us_globals, regional_globals):
    objects = {}
    for name, (load, store) in registered.items():
        symbols = {load[0], store[0]}
        row = sources[name]
        if (name in OBJECTS or name in WORDS or len(symbols) != 2 or load[1] == store[1]
                or row['section'] != '.sdata' or row['size'] != 4
                or int(row['address'], 16) != int(us_globals[load[0]]['address'], 16)):
            raise ValueError('Invalid paired word: ' + name)
        for views in (us_globals, regional_globals):
            address = int(views[load[0]]['address'], 16)
            overlaps = {key for key, value in views.items() if int(value['address'], 16) < address + 4
                        and address < int(value['address'], 16) + value['size']}
            if (address % 4 or overlaps != symbols or any(
                    views[s]['size'] != 4 or int(views[s]['address'], 16) != address for s in symbols)):
                raise ValueError('Unresolved paired word ownership: ' + name)
        objects[name] = (load[0], 0, 4)
    return objects


def direct_words(registered, sources, us_globals, regional_globals):
    addresses = set()
    objects = {}
    for name, witness in registered.items():
        symbol = witness['symbol']
        row = sources[name]
        us = us_globals[symbol]
        regional = regional_globals[symbol]
        address = int(regional['address'], 16)
        if (name in OBJECTS or row['section'] != '.sdata' or row['size'] != 4
                or int(row['address'], 16) != int(us['address'], 16)
                or us['size'] != 4 or regional['size'] != 4 or address % 4
                or address in addresses or witness['load'][0] == witness['store'][0]):
            raise ValueError('Unconfirmed initialized word: ' + name)
        for key, other in regional_globals.items():
            start = int(other['address'], 16)
            if key != symbol and start < address + 4 and address < start + other['size']:
                raise ValueError('Overlapping regional word: ' + name)
        addresses.add(address)
        objects[name] = (symbol, 0, 4)
    return objects


def operand(body, offset, kind, gp):
    low, = struct.unpack_from('<h', body, offset)
    if kind == 7:
        word, = struct.unpack_from('<I', body, offset)
        if (word >> 21) & 31 != 28:
            raise ValueError('Expected gp-relative data operand')
        return gp + low
    if kind == 6:
        high, = struct.unpack_from('<I', body, offset - 4)
        if high >> 26 != 15:
            raise ValueError('Expected LUI before low relocation')
        return ((high << 16) + low) & 0xffffffff
    raise ValueError('Unexpected data relocation')


def confirm_readers(version, image, us, retail, bindings, providers, sources, objects, words, aliases, readers):
    us_functions = {row['name']: row for row in us['functions']}
    us_base = {symbol: int(sources[name]['address'], 16) - addend
               for name, (symbol, addend, _) in objects.items()}
    for name, (symbol, addend, _) in objects.items():
        if us_base[symbol] + addend != int(sources[name]['address'], 16):
            raise ValueError('Discontinuous original labels: ' + name)
    accesses = {caller: [(*site, None, 7 if site[1] in ('gameObjectsInfo', 'sf_list_state') else 6)
                         for site in sites] for caller, sites in readers.items()}
    for witness in words.values():
        for kind, opcode in [('load', 35), ('store', 43)]:
            caller, off = witness[kind]
            accesses.setdefault(caller, []).append((off, witness['symbol'], 0, opcode, 7))
    for load, store in aliases.values():
        us_base[store[0]] = us_base[load[0]]
        for (symbol, caller, offset, kind), opcode in ((load, 35), (store, 43)):
            accesses.setdefault(caller, []).append((offset, symbol, 0, opcode, kind))
    for caller, sites in accesses.items():
        unit = providers[caller]
        source = us_functions[caller]
        body = extract(image, unit.start, unit.size)
        counterpart = extract(retail, int(source['address'], 16), source['size'])
        if (unit.row['us_address'] != source['address'] or sha(body) != unit.row['target_sha256']
                or sha(counterpart) != source['target_sha256']):
            raise ValueError('Incorrect original caller: ' + caller)
        for raw in (body, counterpart):
            if caller == 'WeaponGetTip' and (struct.unpack_from('<I', raw, 72)[0] != 0x2862001a
                                             or struct.unpack_from('<I', raw, 88)[0] != 0x00031940):
                raise ValueError('Unexpected weapon record count or stride')
            if caller == 'CASGetAnimSequence' and struct.unpack_from('<5I', raw, 32) != (
                    0x00041040, 0x00441021, 0x000210c0, 0x00e21021, 0x84430000):
                raise ValueError('Unexpected CAS sequence stride')
        elf = read_elf(unit.path)
        text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
        relocs = defaultdict(list)
        for s in elf['sections']:
            if s['name'] == '.rel.text':
                for off, info in struct.iter_unpack('<II', s['data']):
                    relocs[off].append((info & 255, elf['symbols'][info >> 8]['name']))
        for off, symbol, addend, opcode, kind in sites:
            if opcode and kind == 6:
                for raw in (text, body, counterpart):
                    high, low = struct.unpack_from('<II', raw, off - 4)
                    if not (high >> 16 & 31) or high >> 16 & 31 != low >> 21 & 31:
                        raise ValueError('Mismatched absolute word registers: ' + symbol)
            if opcode and any(struct.unpack_from('<I', raw, off)[0] >> 26 != opcode
                              for raw in (text, body, counterpart)):
                raise ValueError(f'Expected full-word access: {caller}+{off} -> {symbol}')
            if (relocs[off] != [(kind, symbol)] or (kind == 6 and relocs[off - 4] != [(5, symbol)])
                    or operand(text, off, kind, 0) != addend
                    or operand(body, off, kind, int(version['global_pointer'], 16)) != bindings[symbol] + addend
                    or operand(counterpart, off, kind, int(us['global_pointer'], 16)) != us_base[symbol] + addend):
                raise ValueError(f'Unconfirmed data operand: {caller}+{off} -> {symbol}')
    for raw, labels, cfg in ((retail, us_base, us), (image, bindings, version)):
        matrix = labels['gEGSIdentityMatrix']
        if 'hmdMin' in objects and (labels['SfHmdDefaultBoxMin'] != matrix - 32
                                    or labels['SfHmdDefaultBoxMax'] != matrix - 16):
            raise ValueError('HMD bounds do not precede the identity matrix')
        # The startup descriptors follow the two matrix label blocks.
        _, entry, _, end = struct.unpack('<4I', extract(raw, matrix + 40, 16))
        if entry != int(cfg['text_start'], 16) or end != int(cfg['text_end_exclusive'], 16):
            raise ValueError('Different startup descriptors after the matrix')


def compile_source(directory, path, compiler, us, version, standalone):
    stem = Path(path).stem
    pp, asm = [directory / (stem + suffix) for suffix in ('.i', '.s')]
    subprocess.run(['cpp', '-P', *defines(version), '-nostdinc', '-Itools/ps1_compat', '-Iinclude',
                    path, '-o', pp], cwd=ROOT, check=True)
    subprocess.run(['local/toolchain/' + compiler + '/cc1', *us['compiler_flags'], pp, '-o', asm],
                   cwd=ROOT, check=True)
    if standalone:
        # The native splitter verifies the original alignment of single-label sections.
        with asm.open('rb') as stream:
            subprocess.run([sys.executable, 'tools/maspsx_adapter.py',
                            '--aspsx-version=' + version['assembler_version'],
                            '--run-assembler', '-o', asm.with_suffix('.o')],
                           cwd=ROOT, stdin=stream, check=True)
    return asm


def flag_unit(folder, unit, us, version, image, address):
    source = 'regional/joint/pal_los.c'
    directory = folder / 'los-pal'
    directory.mkdir(exist_ok=True)
    asm = compile_source(directory, source, unit.row.get('compiler', us['compiler']), us, version, True)
    after = extract(image, address, 4)
    row = dict(unit.row, source_path=source, address=hex(address), target_sha256=sha(after))
    regional = Unit('MAIN', row, asm, False, {})
    assemble_data([regional], directory)
    for path, section, expected in ((unit.path, '.data', bytes([0, 1, 1, 0])),
                                     (asm.with_suffix('.o'), '.sdata', after), (regional.path, '.data', after)):
        sections = read_elf(path)['sections']
        content, = (s['data'] for s in sections if s['name'] == section)
        if (content != expected or unit.padding or regional.padding
                or any(s['name'] == '.rel' + section for s in sections)):
            raise ValueError('Unexpected compiled line-of-sight initializer')
    return regional


def data_units(folder, version, image, bindings, providers, globals_, tables, profile, sprites):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    spec = load_main_data(us, image=retail)
    sources = {r['name']: r for r in spec['objects']}
    us_symbols = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    us_views = {r['name']: r for r in us_symbols}
    regional_views = {r['name']: r for r in globals_}
    objects, words, aliases, readers = data_profile(profile)
    objects.update(direct_words(words, sources, us_views, regional_views))
    objects.update(paired_words(aliases, sources, us_views, regional_views))
    confirm_readers(version, image, us, retail, bindings, providers, sources, objects, words, aliases, readers)
    for name, (address, size) in tables.items():
        # A ledger binding of the same label (an assembly row's operand) must agree exactly.
        if name in objects or bindings.get(name, address) != address or sources[name]['size'] != size:
            raise ValueError('Conflicting initialized table: ' + name)
        objects[name] = (name, 0, size)
        bindings = {**bindings, name: address}
    labels, sites = weapon_labels(sources, retail, image, bindings['gWeaponInfo'], us_views, regional_views)
    for name, address in labels.items():
        if name in objects or name in bindings:
            raise ValueError('Conflicting weapon label: ' + name)
        objects[name] = (name, 0, sources[name]['size'])
    bindings = {**bindings, **labels}
    for name, (address, _) in sprites.items():
        if name in objects or name in bindings:
            raise ValueError('Conflicting texture provider: ' + name)
        objects[name] = (name, 0, sources[name]['size'])
    bindings = {**bindings, **{name: address for name, (address, _) in sprites.items()}}
    directory = folder / 'data'
    directory.mkdir(exist_ok=True)
    units = []
    paths = sorted({sources[name]['source_path'] for name in objects})
    for path in paths:
        group = [r for r in spec['objects'] if r['source_path'] == path]
        compiler, = {r.get('compiler', us['compiler']) for r in group}
        asm = compile_source(directory, path, compiler, us, version, len(group) == 1)
        units.extend(Unit('MAIN', row, asm, False, {}) for row in group)
    # Split the complete set of compiler labels. Only the reviewed
    # blocks below are offered to closure, never their neighboring definitions.
    assemble_data(units, directory)
    for unit in units:
        if unit.name not in objects:
            continue
        symbol, offset, size = objects[unit.name]
        address = bindings[symbol] + offset
        if unit.name == LOS:
            yield flag_unit(folder, unit, us, version, image, address)
            continue
        if unit.name in sprites and sprites[unit.name][1]:
            references = sprites[unit.name][1]
            if unit.padding or size != unit.size or size != 4 * len(references) or unit.row['section'] != '.data':
                raise ValueError('Incorrect texture pointer array: ' + unit.name)
            confirm_slots(unit.path, references)
            imports = {key: bindings[key] for key in references.values()}
            row = dict(unit.row, address=hex(address), target_sha256=sha(extract(image, address, size)),
                       symbols={key: hex(pos) for key, pos in imports.items()})
            yield Unit('MAIN', row, unit.path, False, imports)
            continue
        if unit.name == 'gWeaponInfo':
            if unit.padding or size != unit.size or unit.row['section'] != '.data':
                raise ValueError('Incorrect weapon table size')
            confirm_slots(unit.path, sites)
            row = dict(unit.row, address=hex(address), target_sha256=sha(extract(image, address, size)))
            yield Unit('MAIN', row, unit.path, False, labels)
            continue
        # The assembler rounds the SDK table section to 16 bytes. Only
        # the 1,025 actual C elements own storage in the joint link.
        pad = 14 if unit.name == 'ratan_tbl' else 0
        if (unit.padding != pad or size != unit.size + pad
                or unit.row['section'] not in ('.sdata', '.data', '.rdata')
                or extract(image, address, size) != extract(retail, unit.start, size)):
            raise ValueError('Unverified regional data span: ' + unit.name)
        yield Unit('MAIN', dict(unit.row, address=hex(address)), unit.path, False, {}, padding=pad)
