"""LIBGTE square roots, vector normalization and the modulus constant pool."""
import struct
import subprocess

from regional_lib import ROOT, read_json, sha
from elf32 import read_elf
from main_data import extract, load_main_data
from matching import ASM_FLAGS, asm_source_path
from native_link import Unit, pool_literals, symbolic_assembly
from native_sdk import assemble_text, translate
from port_regional import US_CONFIG, US_EXE
from psyq_lib import parse_lib
from sdk_functions import load_sdk_functions
from italian_checks import check_call, check_named_call, original

CALLS = {
    'SquareRoot0': ('EGSMathINT_VectorGetXZComponent', 48),
    'SquareRoot12': ('EGSMathFIX_VectorGetXZComponent', 60),
    'GTEMath_VectorNormal': ('NPCPathDeltaToAction', 52),
    'LOSVectorNormal': ('LOSGeometry_GetIntersectLine2AnimFacePlane', 284),
}
NORMALS = ('GTEMath_VectorNormal', 'LOSVectorNormal')
MODULUS = 'EGSMath_VectorModulus'
POOL = 'D_8001392C'
INVERSE = ('D_8010FF5C', 'D_8010FFB4', 'D_8010FFC4', 'D_8010FFE0',
           'D_8011006C', 'D_80110090', 'D_801100D4')


def indexed_address(body, offset, normal=False):
    high, add, low = struct.unpack_from('<III', body, offset - 8)
    expected = (0x3c01, 0x002c0821, 0x842d) if normal else (0x3c0d, 0x01ac6821, 0x85ad)
    if (high >> 16, add, low >> 16) != expected:
        raise ValueError('Expected indexed signed halfword load')
    signed, = struct.unpack_from('<h', body, offset)
    return ((high << 16) + signed) & 0xffffffff


def check_pair(before, after, offset):
    if len(before) != len(after) or before[:offset] != after[:offset] or before[offset + 2:] != after[offset + 2:]:
        raise ValueError('Unexpected SDK instruction difference')


def modulus_pool(retail, image, unit, data, source):
    # Two adjacent all-zero vectors occur here. The named .rodata reference
    # in this function identifies the first, independently in each release.
    elf = read_elf(unit.path)
    sections = elf['sections']
    pair = [(off, info & 255, sections[elf['symbols'][info >> 8]['section']]['name'])
            for s in sections if s['name'] == '.rel.text'
            for off, info in struct.iter_unpack('<II', s['data']) if off in (20, 24)]
    if pair != [(20, 5, '.rodata'), (24, 6, '.rodata')]:
        raise ValueError('Missing paired modulus pool relocation')
    for raw, row in ((retail, source), (image, unit.row)):
        body = original(raw, row)
        high, low = struct.unpack_from('<II', body, 20)
        address = ((high << 16) + struct.unpack_from('<h', body, 24)[0]) & 0xffffffff
        slot = row['rodata']
        if (high >> 16 != 0x3c02 or low >> 16 != 0x2442 or address != int(slot['address'], 16)
                or slot['size'] != 16 or slot['target_sha256'] != data['target_sha256']
                or extract(raw, address, 16) != bytes(16)):
            raise ValueError('Incorrect vector modulus pool operand')
    if (source['address'] != unit.row['us_address'] or data['section'] != '.rdata'
            or int(data['address'], 16) != int(source['rodata']['address'], 16)
            or original(retail, data) != bytes(16)):
        raise ValueError('Wrong US modulus constant block')
    return int(unit.row['rodata']['address'], 16), 16


def tables_for(archives, retail, image, sources, us_base, base):
    # The reciprocal table starts 20 bytes into MSC02's private data, 420
    # bytes after SQRT. Its final C label also covers the start of MTX_006.
    for module, offset, size in [('SQRTBL', 0, 384), ('MSC02', 400, 416), ('MTX_006', 816, 784)]:
        obj = archives[module]
        section, = (s for s in obj.sections.values() if s.name == '.data')
        payload = bytes(section.data)
        if (len(payload) != size or section.patches or retail.count(payload) != 1 or image.count(payload) != 1
                or payload != extract(retail, us_base + offset, size) or payload != extract(image, base + offset, size)):
            raise ValueError('Unverified LIBGTE data section: ' + module)
        if module == 'SQRTBL' and list(obj.xdefs.values()) != [('SQRT', section.id, 0)]:
            raise ValueError('Wrong SQRT export')
    if sources['SQRT']['section'] != '.data' or sources['SQRT']['size'] != 384 or base % 4:
        raise ValueError('Wrong square-root table')
    tables = {'SQRT': (base, 384)}
    offset = 420
    for name in INVERSE:
        src = sources[name]
        if int(src['address'], 16) != us_base + offset or src['section'] != '.data':
            raise ValueError('Discontinuous inverse-root labels')
        tables[name] = base + offset, src['size']
        offset += src['size']
    if offset != 840:
        raise ValueError('Incomplete inverse-root labels')
    return tables


def sdk_unit(folder, module, unit):
    text, = (s for s in module.sections.values() if s.name == '.text')
    if (unit.row['symbol'] != unit.name or list(module.xdefs.values()) != [(unit.name, text.id, 0)]
            or len(text.data) != unit.size or list(module.xrefs.values()) != ['SQRT']):
        raise ValueError('Incomplete square-root SDK routine')
    ref, = module.xrefs
    if text.patches != [(92, 0x52, ('sym', ref)), (100, 0x54, ('sym', ref))]:
        raise ValueError('Unexpected SQRT relocation pair')
    payload, relocs = translate(module, text, [unit], unit)
    assemble_text(folder, unit.name, unit, payload, relocs)


ARCTAN_JUMPS = {120: 180, 192: 336, 256: 316}


def arctan_table(raw, start):
    for off, dest in ARCTAN_JUMPS.items():
        word, = struct.unpack_from('<I', raw, off)
        if word >> 26 != 2 or 0x80000000 + ((word & 0x3ffffff) << 2) != start + dest:
            raise ValueError('Unexpected ratan2 jump')
    addresses = set()
    for off in (188, 324):
        high, add, low = struct.unpack_from('<III', raw, off - 8)
        if (high >> 16, add, low >> 16) != (0x3c03, 0x00621821, 0x8463):
            raise ValueError('Expected indexed arctangent halfword load')
        signed, = struct.unpack_from('<h', raw, off)
        addresses.add(((high << 16) + signed) & 0xffffffff)
    if len(addresses) != 1:
        raise ValueError('Inconsistent arctangent table loads')
    return addresses.pop()


def arctan_unit(folder, retail, image, bindings, providers, spans, functions, data, module):
    name, label = 'ratan2', 'ratan_tbl'
    source = functions[name]
    address = bindings[name]
    if (bindings['sf_math_arctan_provider'] != address or source['module'] != 'RATAN'
            or source['library'] != 'LIBGTE.LIB' or source['symbol'] != name
            or source['size'] != spans[address]['size']):
        raise ValueError('Wrong ratan2 extent or alias')
    for caller, offset, symbol in [('EGSGeometryFIX_VectorGetAngleFromXZPlane', 40, name),
                                   ('EGSMath_ValueArctan', 12, 'sf_math_arctan_provider')]:
        owner = providers[caller]
        if owner.row['us_address'] != functions[caller]['address']:
            raise ValueError('Unexpected ratan2 caller')
        check_named_call(read_elf(owner.path), offset, symbol)
        check_call(original(image, owner.row), offset, address)
        check_call(original(retail, functions[caller]), offset, int(source['address'], 16))
    text, = (s for s in module.sections.values() if s.name == '.text')
    section, = (s for s in module.sections.values() if s.name == '.data')
    payload = bytes(section.data)
    before = original(retail, source)
    after = extract(image, address, source['size'])
    table = arctan_table(after, address)
    if (module.xrefs or set(module.xdefs.values()) != {(name, text.id, 0), (label, section.id, 0)}
            or section.patches or len(text.data) != len(before) or len(text.patches) != 7
            or len(payload) != 2064 or payload[2050:] != bytes(14)
            or data['section'] != '.data' or table % 2 or payload != original(retail, data)
            or arctan_table(before, int(source['address'], 16)) != int(data['address'], 16)
            or extract(image, table, len(payload)) != payload
            or retail.count(payload) != 1 or image.count(payload) != 1):
        raise ValueError('Unexpected LIBGTE arctangent table or exports')
    for off in range(0, len(after), 4):
        if off not in ARCTAN_JUMPS and off not in (188, 324) and before[off:off + 4] != after[off:off + 4]:
            raise ValueError('Unexplained arctangent difference')
    row = dict(source, address=hex(address), target_sha256=sha(after))
    unit = Unit('MAIN', row, None, True, {**bindings, label: table})
    expected = [(off, 0x4a, (('op', 0x2c), ('const', dest), ('secbase', text.id)))
                for off, dest in ARCTAN_JUMPS.items()]
    expected.extend((off, kind, ('secbase', section.id)) for off, kind in
                    [(180, 0x52), (188, 0x54), (316, 0x52), (324, 0x54)])
    if text.patches != sorted(expected):
        raise ValueError('Unexpected arctangent relocations')
    body, relocs = translate(module, text, [unit], unit)
    assemble_text(folder, name, unit, body, relocs)
    return unit, (table, len(payload))


def math_units(folder, image, bindings, providers, spans, sdk_dir):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    functions = {r['name']: r for r in us['functions'] + load_sdk_functions(us)}
    sources = {r['name']: r for r in load_main_data(us, image=retail)['objects']}
    modules = parse_lib((sdk_dir / 'LIBGTE.LIB').read_bytes())
    archives = {}
    for key in ('SQRTBL', 'MSC01', 'MSC02', 'MSC09', 'MTX_006', 'RATAN'):
        archives[key], = (m.obj for m in modules if m.name == key)
    tables = {POOL: modulus_pool(retail, image, providers[MODULUS], sources[POOL], functions[MODULUS])}
    us_base = int(sources['SQRT']['address'], 16)
    base = indexed_address(extract(image, bindings['SquareRoot0'], functions['SquareRoot0']['size']), 100)
    tables.update(tables_for(archives, retail, image, sources, us_base, base))
    units = []
    for name, (caller, off) in CALLS.items():
        source, address = functions[name], bindings[name]
        owner = providers[caller]
        if owner.row['us_address'] != functions[caller]['address']:
            raise ValueError('Wrong math caller')
        check_named_call(read_elf(owner.path), off, name)
        check_call(original(image, owner.row), off, address)
        check_call(original(retail, functions[caller]), off, int(source['address'], 16))
        before = original(retail, source)
        after = extract(image, address, source['size'])
        row = dict(source, address=hex(address), target_sha256=sha(after))
        extent = source['size']
        if name in ('SquareRoot0', 'SquareRoot12'):
            check_pair(before, after, 100)
            if (indexed_address(before, 100) != us_base or indexed_address(after, 100) != base
                    or source['library'] != 'LIBGTE.LIB'):
                raise ValueError('Different SQRT operand or library')
        if name == 'SquareRoot0':
            # The coarse interval includes two more exports, never credited. Once the
            # inventory records their library boundaries, the interval ends at the first one.
            offset, split = extent, False
            for tail in ('InvSquareRoot', 'VectorNormalS'):
                other = functions[tail]
                if int(other['address'], 16) != int(source['address'], 16) + offset:
                    raise ValueError('Unexpected US square-root neighbors')
                left = original(retail, other)
                right = extract(image, address + offset, other['size'])
                if tail == 'InvSquareRoot':
                    check_pair(left, right, 108)
                    if indexed_address(left, 108) != us_base + 420 or indexed_address(right, 108) != base + 420:
                        raise ValueError('Different inverse square-root operand')
                elif left != right:
                    raise ValueError('Different VectorNormalS tail')
                split = split or address + offset in spans
                offset += other['size']
                extent += 0 if split else other['size']
        elif name in NORMALS:
            if indexed_address(before, 228, True) != us_base + 420 or indexed_address(after, 228, True) != base + 420:
                raise ValueError('Different GTEMath_VectorNormal operand')
            for raw, at in [(before, int(source['address'], 16)), (after, address)]:
                jump, = struct.unpack_from('<I', raw, 192)
                if jump >> 26 != 2 or 0x80000000 + ((jump & 0x3ffffff) << 2) != at + 212:
                    raise ValueError('Unexpected normalization jump')
            check_pair(before[:192] + before[196:], after[:192] + after[196:], 224)
        if spans[address]['size'] != extent:
            raise ValueError('Wrong math interval: ' + name)
        unit = Unit('MAIN', row, None, True, {**bindings, 'SQRT': base})
        if name == 'GTEMath_VectorNormal':
            directory = folder / 'normalize'
            directory.mkdir(exist_ok=True)
            symbolic_assembly([unit], directory)
        elif name == 'LOSVectorNormal':
            # This separate assembly source already uses %hi/%lo(SQRT+420).
            # Its absolute jump remains local to its own text section.
            unit.path = folder / (name + '.o')
            subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, '-o', unit.path, asm_source_path(source)],
                           cwd=ROOT, check=True)
        else:
            sdk_unit(folder, archives[source['module']], unit)
        units.append(unit)
    arctan, tables['ratan_tbl'] = arctan_unit(folder, retail, image, bindings, providers, spans, functions,
                                              sources['ratan_tbl'], archives['RATAN'])
    units.append(arctan)
    return units, tables


def literal_pool(units, folder, targets, image):
    names = {u.name: k for k, u in enumerate(units)}
    for name in NORMALS:
        units[names[name]].peers.update(names[key] for key in INVERSE)
    modulus = units[names[MODULUS]]
    modulus.table = modulus.row['rodata']
    targets['MAIN', MODULUS, 'table'] = extract(image, int(modulus.table['address'], 16), 16)
    directory = folder / 'pool'
    directory.mkdir(exist_ok=True)
    pool_literals(units, directory, targets)
    if modulus.table or modulus.peers != {names[POOL]}:
        raise ValueError('Unresolved vector modulus constant pool')
