"""Cross-check vector literal addresses and link the original C data owners."""
import struct

from elf32 import read_elf
from italian_checks import original
from main_data import extract, load_main_data
from native_link import address_pair, pool_literals
from pal_profiles import reviewed
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from regional_lib import ROOT, matching_config, read_json, sha

# Caller, then the original C initializer and the LUI instruction for
# each 16-byte vector. Fuse and snow share one of their two constants.
VECTORS = {
    'CameraTransformPointLevel': (('D_80010168', 0x1c),),
    'MovementIntegrateVelocity': (('D_80011F30', 0x10),),
    'CollisionDetectorInitParams': (('D_800122B4', 0x24),),
    'CobjContactNormalPush': (('D_800122D4', 0x30),),
    'ParticleSparkSphere': (('D_80011F60', 0x10),),
    'ParticleFuse': (('D_80011F60', 0x0c), ('D_80011F70', 0x38)),
    'ParticleHitSnow': (('D_80011F70', 0x2c), ('D_80011F80', 0x58)),
    'iParticleExplosion': (('D_80011F60', 0x44),),
    'EGSGeometryFIX_VectorProjectOnPlaneAlongY': (('D_800139EC', 0x24),),
}
VIEWS = {'D_80011F30': 'SfVelocityResetTemplate', 'D_800122B4': 'SfCollisionZeroQuad'}


def vector_operand(body, site):
    hi, lo = struct.unpack_from('<II', body, site)
    reg = (hi >> 16) & 31
    if (hi & 0xffe00000 != 0x3c000000 or reg not in (5, 6, 7)
            or lo >> 16 != 0x2400 + reg * 33):
        raise ValueError('Expected LUI and ADDIU into one vector argument register')
    return address_pair(hi, lo)


def vector_references(elf, sites):
    sections = elf['sections']
    pool, = (i for i, s in enumerate(sections) if s['name'] == '.rodata')
    text, = (s['data'] for s in sections if s['name'] == '.text')
    refs = [(off, info & 255, elf['symbols'][info >> 8]['value'])
            for s in sections if s['name'] == '.rel.text'
            for off, info in struct.iter_unpack('<II', s['data'])
            if elf['symbols'][info >> 8]['section'] == pool]
    expected = [(off, kind, 0) for _, site in sites for off, kind in ((site, 5), (site + 4, 6))]
    if (refs != expected or len(sections[pool]['data']) != 16 * len(sites)
            or any(vector_operand(text, site) != 16 * i for i, (_, site) in enumerate(sites))):
        raise ValueError('Wrong vector relocation, length or addend')
    return sections[pool]['data']


def check_view(image, base, labels, sizes):
    # The two named views cover only the first vector of each 32-byte
    # C label. Bound the second vector by the adjacent particle filename
    # and independently referenced particle and collision constants.
    for name, view in VIEWS.items():
        start = base[name]
        if (labels[view] != start or extract(image, start, 32) != struct.pack('<8I', 0, 0, 0, 0, 1, 1, 1, 0)
                or sizes[name] != 32):
            raise ValueError('Different reset vector or adjacent unit vector')
    velocity = base['D_80011F30']
    if (base['D_800122D4'] != base['D_800122B4'] + 32 or base['D_80011F60'] != velocity + 48
            or extract(image, velocity + 32, 16) != b's/particle.c'.ljust(16, b'\0')):
        raise ValueError('Missing neighboring vector or source file')


def vector_tables(folder, version, ledger, image, bindings, providers, profile):
    us = read_json(US_CONFIG)
    us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    us_symbols = {r['name']: int(r['address'], 16) for r in us['global_symbols']}
    retail = US_EXE.read_bytes()
    data = {r['name']: r for r in load_main_data(us, image=retail)['objects']}
    functions = {r['name']: r for r in us['functions']}
    regional = matching_config(version, ledger)
    selected = reviewed(VECTORS, profile.omitted_vectors)
    # The first particle constant still bounds the velocity initializer
    # in builds lacking the particle storage witnesses.
    witnesses = {**selected, 'ParticleSparkSphere': VECTORS['ParticleSparkSphere']}
    before, after, sizes = {}, {}, {}
    for name, sites in witnesses.items():
        unit = providers[name]
        source = functions[name]
        if source['address'] != unit.row['us_address'] or unit.size != source['size']:
            raise ValueError('Different vector caller extent: ' + name)
        pool = vector_references(read_elf(unit.path), sites)
        for config, row, raw, mapped in ((us, source, retail, before), (regional, unit.row, image, after)):
            body = verify_body(folder, unit, config, row, raw)
            slot = row['rodata']
            start = int(slot['address'], 16)
            if (start % 4 or slot['size'] != len(pool) or slot['target_sha256'] != sha(pool)
                    or extract(raw, start, len(pool)) != pool):
                raise ValueError('Wrong original vector block: ' + name)
            for i, (label, site) in enumerate(sites):
                pos = start + 16 * i
                if mapped.setdefault(label, pos) != pos or vector_operand(body, site) != pos:
                    raise ValueError('Ambiguous or incorrect vector operand: ' + label)
    for label, address in before.items():
        row = data[label]
        size = sizes[label] = row['size']
        if (size != (32 if label in VIEWS else 16) or row['section'] != '.rdata' or row.get('symbols')
                or int(row['address'], 16) != address or original(retail, row) != extract(image, after[label], size)):
            raise ValueError('Unverified vector initializer: ' + label)
    check_view(retail, before, us_symbols, sizes)
    check_view(image, after, bindings, sizes)
    return {key: (after[key], sizes[key]) for sites in selected.values() for key, _ in sites}, selected


def link_vectors(units, folder, targets, image, callers):
    names = {u.name: k for k, u in enumerate(units)}
    for name in callers:
        unit = units[names[name]]
        unit.table = unit.row['rodata']
        targets['MAIN', name, 'table'] = extract(image, int(unit.table['address'], 16), unit.table['size'])
    pool_literals(units, folder / 'pool', targets)
    for name, sites in callers.items():
        unit = units[names[name]]
        if unit.table or unit.peers != {names[label] for label, _ in sites}:
            raise ValueError('Vector constant pool lost an owner: ' + name)
