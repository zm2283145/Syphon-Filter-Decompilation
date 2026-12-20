"""Paired assembly and LIBGTE rotation providers for Italian MAIN."""
import struct

from regional_lib import read_json, sha
from elf32 import read_elf
from main_data import extract, load_main_data
from native_link import Unit, symbolic_assembly
from native_sdk import assemble_text, translate
from port_regional import US_CONFIG, US_EXE
from psyq_lib import parse_lib
from sdk_functions import load_sdk_functions
from italian_checks import check_call, check_named_call, original

ROTATION_LOADS = (40, 80, 144, 184, 280, 332)


def rotation_table(body, *, sdk=False):
    """The six sign-specific indexed loads must address one table."""
    addresses = set()
    expected = (0x3c19, 0x0338c821, 0x8f39) if sdk else (0x3c01, 0x00380821, 0x8c39)
    for pos in ROTATION_LOADS:
        hi, add, lo = struct.unpack_from('<3I', body, pos - 8)
        if (hi >> 16, add, lo >> 16) != expected:
            raise ValueError('Expected indexed rotation table load')
        low, = struct.unpack_from('<h', body, pos)
        addresses.add(((hi << 16) + low) & 0xffffffff)
    if len(addresses) != 1:
        raise ValueError('Inconsistent rotation table addresses')
    return addresses.pop()


def check_rotation_code(before, after, us_address, address):
    if len(before) != 656 or len(after) != len(before):
        raise ValueError('Unexpected rotation code extent')
    # Each jump stays local. Compare every non-relocated instruction before
    # assembling the published source with native symbolic table operands.
    for off in range(0, len(before), 4):
        a, = struct.unpack_from('<I', before, off)
        b, = struct.unpack_from('<I', after, off)
        if off in (60, 164, 300):
            delta = 0x80000000 + ((a & 0x3ffffff) << 2) - us_address
            if (a >> 26 != 2 or b >> 26 != 2 or not 0 <= delta < len(before)
                    or 0x80000000 + ((b & 0x3ffffff) << 2) != address + delta):
                raise ValueError('Rotation jump no longer reaches the same local label')
        elif off not in ROTATION_LOADS and a != b:
            raise ValueError('Unexplained rotation instruction difference')


def rotation_unit(folder, image, bindings, providers, spans, sdk_dir):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    functions = {f['name']: f for f in us['functions']}
    name, caller, table = 'EGSRotMatYXZ', 'EGSDisplayHAnimate', 'rcossin_tbl'
    source, address = functions[name], bindings[name]
    unit = providers[caller]
    if unit.row['us_address'] != functions[caller]['address'] or spans[address]['size'] != source['size']:
        raise ValueError('Unexpected rotation provider or caller')
    for off in (632, 1452):
        check_named_call(read_elf(unit.path), off, name)
        check_call(original(image, unit.row), off, address)
        check_call(original(retail, functions[caller]), off, int(source['address'], 16))
    data, = (r for r in load_main_data(us)['objects'] if r['name'] == table)
    archives = parse_lib((sdk_dir / 'LIBGTE.LIB').read_bytes())
    module, = (m.obj for m in archives if m.name == 'CSTBL')
    section, = (s for s in module.sections.values() if s.name == '.data')
    payload = bytes(section.data)
    before = original(retail, source)
    after = extract(image, address, source['size'])
    table_address = rotation_table(after)
    if (list(module.xdefs.values()) != [(table, section.id, 0)] or section.patches
            or data['section'] != '.data' or len(payload) != 4096 * 4 or table_address % 4
            or rotation_table(before) != int(data['address'], 16)
            or payload != original(retail, data) or payload != extract(image, table_address, len(payload))
            or retail.count(payload) != 1 or image.count(payload) != 1):
        raise ValueError('Unconfirmed LIBGTE rotation table')
    check_rotation_code(before, after, int(source['address'], 16), address)
    row = dict(source, address=hex(address), target_sha256=sha(after))
    provider = Unit('MAIN', row, None, True, {**bindings, table: table_address})
    directory = folder / 'rotation'
    directory.mkdir(exist_ok=True)
    symbolic_assembly([provider], directory)
    return provider, {table: (table_address, len(payload))}


def sdk_rotation(folder, image, bindings, providers, spans, sdk_dir, table_address):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    name = 'RotMatrixYXZ'
    source, = (r for r in load_sdk_functions(us) if r['name'] == name)
    data, = (r for r in load_main_data(us)['objects'] if r['name'] == 'rcossin_tbl')
    address = bindings[name]
    if (source['module'] != 'FGO_02' or source['library'] != 'LIBGTE.LIB'
            or source['symbol'] != name or spans[address]['size'] != source['size']):
        raise ValueError('Unexpected SDK rotation provider')
    for caller, off in [('EGSGeometry_AngleToVectorYX', 52), ('EGSFrameSetRotationYXZ', 68)]:
        old, = (r for r in us['functions'] if r['name'] == caller)
        unit = providers[caller]
        if old['address'] != unit.row['us_address']:
            raise ValueError('Wrong rotation caller: ' + caller)
        check_named_call(read_elf(unit.path), off, name)
        check_call(original(image, unit.row), off, address)
        check_call(original(retail, old), off, int(source['address'], 16))
    before, after = original(retail, source), extract(image, address, source['size'])
    check_rotation_code(before, after, int(source['address'], 16), address)
    if (rotation_table(before, sdk=True) != int(data['address'], 16)
            or rotation_table(after, sdk=True) != table_address):
        raise ValueError('Different SDK and assembly rotation tables')
    archive = parse_lib((sdk_dir / source['library']).read_bytes())
    obj, = (m.obj for m in archive if m.name == source['module'])
    text, = (s for s in obj.sections.values() if s.name == '.text')
    if (list(obj.xdefs.values()) != [(name, text.id, 0)] or list(obj.xrefs.values()) != ['rcossin_tbl']
            or len(text.data) != len(before)):
        raise ValueError('Unexpected FGO_02 exports')
    ref, = obj.xrefs
    expected = [(off, 0x4a, (('op', 0x2c), ('const', dest), ('secbase', text.id)))
                for off, dest in [(60, 104), (164, 204), (300, 352)]]
    for off in ROTATION_LOADS:
        expected.extend([(off - 8, 0x52, ('sym', ref)), (off, 0x54, ('sym', ref))])
    if text.patches != sorted(expected):
        raise ValueError('Unexpected FGO_02 relocations')
    row = dict(source, address=hex(address), target_sha256=sha(after))
    result = Unit('MAIN', row, None, True, {**bindings, 'rcossin_tbl': table_address})
    payload, relocs = translate(obj, text, [result], result)
    assemble_text(folder, name, result, payload, relocs)
    return result
