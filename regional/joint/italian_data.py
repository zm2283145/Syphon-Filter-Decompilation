"""Small initialized-data provider set for the partial Italian MAIN link."""
from collections import defaultdict
from pathlib import Path
import struct
import subprocess

from regional_lib import ROOT, defines, read_json, sha
from elf32 import read_elf
from main_data import extract, load_main_data
from native_link import Unit, assemble_data
from port_regional import US_CONFIG, US_EXE

# US labels identify existing C definitions. Their numerical suffixes are
# never address bindings in the Italian link.
OBJECTS = {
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
    'EGSAnimHMDCreate': [(124, 'SfHmdDefaultBoxMin', 0), (168, 'SfHmdDefaultBoxMax', 0)],
    'EGSFrameSetIdentityMatrix': [(12, 'gEGSIdentityMatrix', 0)],
    'EGSFrameSetIdentityRotationMatrix': [(12, 'gEGSIdentityMatrix', 0)],
    'EGSFrameGetRotationMatrix': [(40 + i * 16, 'gEGSIdentityMatrix', i * 2) for i in range(9)],
    'LevelGameObjectIsInvisibleClass': [(32, 'gameObjectsInfo', 0)],
    'LevelGetGameObjectMatrix': [(40, 'gameObjectsInfo', 0)],
    'EGSListAdd': [(0, 'sf_list_state', 0), (72, 'sf_list_state', 4)],
    'EGSListRemove': [(124, 'sf_list_state', 0), (128, 'sf_list_state', 4)],
}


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


def confirm_readers(version, image, us, retail, bindings, providers, sources):
    us_functions = {row['name']: row for row in us['functions']}
    us_base = {symbol: int(sources[name]['address'], 16) - addend
               for name, (symbol, addend, _) in OBJECTS.items()}
    for name, (symbol, addend, _) in OBJECTS.items():
        if us_base[symbol] + addend != int(sources[name]['address'], 16):
            raise ValueError('Discontinuous original labels: ' + name)
    for caller, sites in READERS.items():
        unit = providers[caller]
        source = us_functions[caller]
        body = extract(image, unit.start, unit.size)
        counterpart = extract(retail, int(source['address'], 16), source['size'])
        if (unit.row['us_address'] != source['address'] or sha(body) != unit.row['target_sha256']
                or sha(counterpart) != source['target_sha256']):
            raise ValueError('Incorrect original caller: ' + caller)
        elf = read_elf(unit.path)
        text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
        relocs = defaultdict(list)
        for s in elf['sections']:
            if s['name'] == '.rel.text':
                for off, info in struct.iter_unpack('<II', s['data']):
                    relocs[off].append((info & 255, elf['symbols'][info >> 8]['name']))
        for off, symbol, addend in sites:
            kind = 7 if symbol in ('gameObjectsInfo', 'sf_list_state') else 6
            if (relocs[off] != [(kind, symbol)] or (kind == 6 and relocs[off - 4] != [(5, symbol)])
                    or operand(text, off, kind, 0) != addend
                    or operand(body, off, kind, int(version['global_pointer'], 16)) != bindings[symbol] + addend
                    or operand(counterpart, off, kind, int(us['global_pointer'], 16)) != us_base[symbol] + addend):
                raise ValueError(f'Unconfirmed data operand: {caller}+{off} -> {symbol}')
    for raw, labels, cfg in ((retail, us_base, us), (image, bindings, version)):
        matrix = labels['gEGSIdentityMatrix']
        if labels['SfHmdDefaultBoxMin'] != matrix - 32 or labels['SfHmdDefaultBoxMax'] != matrix - 16:
            raise ValueError('HMD bounds do not precede the identity matrix')
        # The startup descriptors follow the two matrix label blocks.
        _, entry, _, end = struct.unpack('<4I', extract(raw, matrix + 40, 16))
        if entry != int(cfg['text_start'], 16) or end != int(cfg['text_end_exclusive'], 16):
            raise ValueError('Different startup descriptors after the matrix')


def data_units(folder, version, image, bindings, providers):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    spec = load_main_data(us, image=retail)
    sources = {r['name']: r for r in spec['objects']}
    confirm_readers(version, image, us, retail, bindings, providers, sources)
    directory = folder / 'data'
    directory.mkdir(exist_ok=True)
    units = []
    paths = sorted({sources[name]['source_path'] for name in OBJECTS})
    for path in paths:
        group = [r for r in spec['objects'] if r['source_path'] == path]
        compiler, = {r.get('compiler', us['compiler']) for r in group}
        stem = Path(path).stem
        pp, asm = [directory / (stem + suffix) for suffix in ('.i', '.s')]
        subprocess.run(['cpp', '-P', *defines(version), '-nostdinc', '-Itools/ps1_compat', '-Iinclude',
                        path, '-o', pp], cwd=ROOT, check=True)
        subprocess.run(['local/toolchain/' + compiler + '/cc1', *us['compiler_flags'], pp, '-o', asm],
                       cwd=ROOT, check=True)
        units.extend(Unit('MAIN', row, asm, False, {}) for row in group)
    # Split the complete set of compiler labels. Only the seven import-free
    # blocks below are offered to closure, never their neighboring definitions.
    assemble_data(units, directory)
    for unit in units:
        if unit.name not in OBJECTS:
            continue
        symbol, offset, size = OBJECTS[unit.name]
        address = bindings[symbol] + offset
        if (size != unit.size or unit.padding or unit.row['section'] not in ('.sdata', '.data')
                or extract(image, address, size) != extract(retail, unit.start, size)):
            raise ValueError('Unverified regional data span: ' + unit.name)
        yield Unit('MAIN', dict(unit.row, address=hex(address)), unit.path, False, {})
