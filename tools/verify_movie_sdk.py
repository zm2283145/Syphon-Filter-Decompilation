"""Independently link US MOVIE's whole PsyQ SDK modules. No game C or Data credit.

Most modules come from the PsyQ 4.3 libraries in SF_PSYQ_LIB. The MPEG VLC
decoder (VLC_C) is the PsyQ 4.2 build, which is 16 bytes larger than the 4.3
one, so it comes from the pinned 4.2 LIBPRESS.LIB in SF_PSYQ_LIB_42 (default:
the sibling 4.2/LIB directory). SDK archives are private inputs and are never
committed.
"""
import hashlib
import json
import os
from pathlib import Path
import struct

from audit_overlay_library import MIN_MODULE, ROOT, library_rows
from overlay_inventory import load_inventory
from psyq_lib import parse_lib
from sdk_functions import load_sdk_functions


ARCHIVES = {
    'LIBPRESS': 'ce8f46913cab0febbf1fbdf733f9ce257bab4d5571eff5ccee91e6cd3f7dfba5',
    'LIBMCRD': '1f685d332f37419689039969718798d761b50d63e6301b1b32e7e5fec4348abd',
    'LIBCARD': '15023bb311815e16a10aeb6378271a4ae1fe5d77b52693774fff2f44d07dfb05',
    # PsyQ 4.2 LIBPRESS.LIB (1998-01-21), from archive.org item psyq-420.7z.
    'LIBPRESS42': '318ecc3ce69cebdc934434335f7ad77f1763999b00270b8c1ea9f1f7dec792b4',
}
# Archive key -> (file name, SDK version directory).
ARCHIVE_FILES = {'LIBPRESS42': ('LIBPRESS.LIB', '4.2')}

# Archive, object, .text base, other section bindings (not additional Data).
MODULES = (
    ('LIBPRESS', 'LIBPRESS', 0x8013E9D0, {'.rdata': 0x8013D640, '.data': 0x80141A3C}),
    ('LIBPRESS', 'BUILD', 0x8013F060, {'.data': 0x80141B8C}),
    ('LIBPRESS42', 'VLC_C', 0x8013F150, {'.data': 0x8014299C}),
    ('LIBMCRD', 'LIBMCRD', 0x8013F4E0, {'.rdata': 0x8013D690, '.data': 0x801429CC, '.bss': 0x80142A24}),
    ('LIBCARD', 'CARD', 0x80140E90, {}),
    ('LIBMCRD', 'USERFUNC', 0x80140ED0, {'.rdata': 0x8013D810, '.data': 0x801429EC, '.bss': 0x80142A94}),
    ('LIBMCRD', 'BIOS', 0x80140FE0, {'.bss': 0x80142AE4}),
    ('LIBCARD', 'INIT', 0x80141690, {}),
    ('LIBCARD', 'PATCH', 0x80141790, {'.bss': 0x80142B24}),
    ('LIBCARD', 'END', 0x80141960, {'.bss': 0x80142B34}),
)

# Import bindings alone never establish credit.
IMPORTS = {
    'VSyncCallbacks': 0x800E4248, '_bu_init': 0x80102444, 'ReadInitPadFlag': 0x80102460,
    '_card_info': 0x80140E50, '_card_load': 0x80140E60, '_card_write': 0x80140E70,
    '_new_card': 0x80140E80, 'InitCARD2': 0x80141760, 'StartCARD2': 0x80141770,
    'StopCARD2': 0x80141780,
}
CARD_SERVICES = {
    'C171': '_card_info', 'C172': '_card_load', 'A78': '_card_write', 'A80': '_new_card',
    'A74': 'InitCARD2', 'A75': 'StartCARD2', 'A76': 'StopCARD2',
}
SERVICE_CALLS = {
    'C171': ('LIBMCRD:LIBMCRD', 428), 'C172': ('LIBMCRD:LIBMCRD', 1156),
    'A78': ('LIBMCRD:LIBMCRD', 6148), 'A80': ('LIBMCRD:LIBMCRD', 6132),
    'A74': ('LIBCARD:INIT', 52), 'A75': ('LIBCARD:INIT', 124), 'A76': ('LIBCARD:INIT', 172),
}

# Supported text only. The final 16 bytes of END are verified but not Code.
MOVIE_SHA256 = 'cea353514219ffa9784215af6cb2cda7cbd3e0f9acc68ac1930a6b935aa531ab'
TEXT = {
    'LIBPRESS:LIBPRESS': (1680, 'eb6350a4d0bc263804a95a78f9051aa6f99789d8badfb1881002ea1a2eb3670c'),
    'LIBPRESS:BUILD': (240, '518dcb01899a77bad21906b97c5a43238421535e879c973119645fe243a1ea93'),
    'LIBPRESS42:VLC_C': (912, 'bd04b55126c201db97c93cf3aa8ed6529b8257d48d90efc26f1baaf76bd96292'),
    'LIBMCRD:LIBMCRD': (6512, 'c8a544ebc61dbd0354737486e19b7fd6c218d737e4335569487c4698a5816af9'),
    'LIBCARD:C171': (16, '11dcfe43209fc9bb5923bffe17270c11ea219ad0e3451eab2b6a33aa4ac963f7'),
    'LIBCARD:C172': (16, 'a08dc303c2f49e952b8fea94de48c9c9394ad5224d2bed02f3eca73eda4b7dba'),
    'LIBCARD:A78': (16, '200c4646072657a6bdc483f97e42a6060cfaf179a8cf487de3f834512a6a04d6'),
    'LIBCARD:A80': (16, '9899f3f1d62d45d7ff9083fb267aadebc5f91b0e45585f77c63c0354d134829d'),
    'LIBCARD:CARD': (64, '43b66c70b2cf08fb1c688e2ddcb6036f4d06b0a5ddbeaa7e154cfcd37a0685a0'),
    'LIBMCRD:USERFUNC': (272, 'd3db888d8b3464f3903f4f593dcb95bb329983e3247061818eabfc9c8eee221d'),
    'LIBMCRD:BIOS': (1712, '228119735901ccc47899e3d52dbb81dc24686d40bc473ecc9871ceac040f13ab'),
    'LIBCARD:INIT': (208, 'd0aa4ae96aa286d5b94f4624ac23ee55a8745ec03f3fc52142fd4eaae4fa3f39'),
    'LIBCARD:A74': (16, '7cfd68eefaba92fdc3389626a5aa4ef88237b50ad00d42c9a2ae8f28d70f1333'),
    'LIBCARD:A75': (16, '3201dbd265d1f569cf4baf14ae09238125f26cc61e03ebfe31e51f5faf83600d'),
    'LIBCARD:A76': (16, 'dc68b38cc61ea46be7fd2afa6debf2528cfbc6fd5b9ec83e656fe9279c58a244'),
    'LIBCARD:PATCH': (464, '61819d4384cbd886e4edc41ad996a1043a07e36135ae8a6d4bfd1dfed6c8ef87'),
    'LIBCARD:END': (112, '013837822ac990a073a84356a55ac29e4be2214939ece2d9d3a3739f5b74bc6d'),
}


def manifest(config):
    if 'movie_sdk' not in config:
        return []
    if config['movie_sdk'] is not True or config['version'] != 'SCUS_942.40_MAIN':
        raise ValueError('MOVIE SDK proof is US 1.0 only')
    addresses = {f'{lib}:{module}': address for lib, module, address, _ in MODULES}
    addresses.update({f'LIBCARD:{m}': IMPORTS[s] for m, s in CARD_SERVICES.items()})
    if addresses.keys() != TEXT.keys() or CARD_SERVICES.keys() != SERVICE_CALLS.keys():
        raise ValueError('Incomplete MOVIE SDK manifest')
    return [dict(name='PsyQ_' + key.replace(':', '_'), module=key, address=f'0x{addresses[key]:08X}',
                 size=size, target_sha256=digest) for key, (size, digest) in TEXT.items()]


def verify_service(raw, base, obj, module, references):
    if module not in CARD_SERVICES:
        raise ValueError(f'Unapproved MOVIE service: {module}')
    symbol = CARD_SERVICES[module]
    address = IMPORTS[symbol]
    text, = (s for s in obj.sections.values() if s.name == '.text')
    offset = address - base
    if ((*SERVICE_CALLS[module], symbol) not in references or (symbol, text.id, 0) not in obj.xdefs.values()
            or text.patches or len(text.data) != 16 or offset < 0
            or raw.find(text.data) != offset or raw.rfind(text.data) != offset):
        raise ValueError(f'Unconfirmed MOVIE service binding: {symbol}')
    return bytes(text.data)


def resolve(expr, obj, bases, symbols):
    kind, value, *rest = expr
    if kind == 'const':
        return value
    if kind == 'secbase':
        return bases[obj.sections[value].name]
    if kind == 'sym':
        return symbols[obj.xrefs[value]]
    if kind == ('op', 0x2C):
        return resolve(value, obj, bases, symbols) + resolve(rest[0], obj, bases, symbols)
    raise ValueError(f'Unsupported MOVIE relocation expression: {expr}')


def link(obj, section, bases, symbols):
    out = bytearray(section.data)
    seen = set()
    for offset, kind, expr in section.patches:
        if offset % 4 or not 0 <= offset <= len(out) - 4 or offset in seen:
            raise ValueError(f'Invalid MOVIE patch offset {offset:#x}')
        seen.add(offset)
        word, = struct.unpack_from('<I', out, offset)
        value = resolve(expr, obj, bases, symbols)
        if kind == 0x4A:
            pc = bases[section.name] + offset + 4
            if value & 3 or (value ^ pc) >> 28 or word >> 26 not in (2, 3):
                raise ValueError(f'Invalid MOVIE jump at {pc - 4:#x}')
            word = (word & 0xFC000000) | ((value >> 2) & 0x03FFFFFF)
        elif kind in (0x52, 0x54):
            # HI16 compensates for the sign extension of the low immediate.
            immediate = (value + 0x8000) >> 16 if kind == 0x52 else value
            word = (word & 0xFFFF0000) | (immediate & 0xFFFF)
        elif kind == 0x10:
            word = value
        else:
            raise ValueError(f'Unsupported MOVIE relocation {kind:#x}')
        struct.pack_into('<I', out, offset, word)
    return out


def service_spans():
    return {(IMPORTS[s], IMPORTS[s] + 16, 'LIBCARD:' + m) for m, s in CARD_SERVICES.items()}


def scoped_bytes(spans, code, functions):
    if library_rows(functions, spans):
        raise ValueError('MOVIE SDK overlaps game source')
    total = 0
    previous = 0
    for start, end, name in spans:
        if start < previous or (end - start < MIN_MODULE and (start, end, name) not in service_spans()):
            raise ValueError(f'Overlapping or short MOVIE module: {name}')
        total += max(0, min(end, code[1]) - max(start, code[0]))
        previous = end
    return total


def archive_path(archive, lib_dir):
    if archive not in ARCHIVE_FILES:
        return lib_dir / (archive + '.LIB')
    name, version = ARCHIVE_FILES[archive]
    directory = os.environ.get('SF_PSYQ_LIB_' + version.replace('.', ''))
    return Path(directory or lib_dir.parent.parent / version / 'LIB') / name


def load_objects(lib_dir):
    objects = {}
    for archive, digest in ARCHIVES.items():
        data = archive_path(archive, lib_dir).read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f'Wrong PsyQ archive: {archive}')
        for module in parse_lib(data):
            objects[archive, module.name] = module.obj
    return objects


def call_references(key, obj, text):
    return {(key, off, obj.xrefs[e[1]]) for off, kind, e in text.patches
            if kind == 0x4A and e[0] == 'sym'}


def link_movie(config, raw, lib_dir, root=ROOT):
    if hashlib.sha256(raw).hexdigest() != MOVIE_SHA256:
        raise ValueError('Wrong US MOVIE bank')
    base = 0x8013D630
    symbols = dict(IMPORTS)
    for row in load_sdk_functions(config, root):
        address = int(row['address'], 16)
        if symbols.setdefault(row['symbol'], address) != address:
            raise ValueError(f"Conflicting MAIN binding: {row['symbol']}")
    objects = load_objects(lib_dir)
    for archive, name, address, _ in MODULES:
        obj = objects[archive, name]
        for symbol, sid, offset in obj.xdefs.values():
            if obj.sections[sid].name == '.text':
                if symbol in symbols:
                    raise ValueError(f'Duplicate SDK export: {symbol}')
                symbols[symbol] = address + offset

    texts = {}
    references = set()
    for archive, name, address, bindings in MODULES:
        obj = objects[archive, name]
        bases = {'.text': address, **bindings}
        for section in obj.sections.values():
            if section.name not in ('.text', '.rdata') or not section.data:
                continue
            linked = link(obj, section, bases, symbols)
            offset = bases[section.name] - base
            if offset < 0 or linked != raw[offset:offset + len(linked)]:
                raise ValueError(f'Linked {archive}:{name} {section.name} differs from US MOVIE')
            if section.name == '.text':
                key = f'{archive}:{name}'
                references.update(call_references(key, obj, section))
                texts[key] = linked
    for module in CARD_SERVICES:
        texts['LIBCARD:' + module] = verify_service(raw, base, objects['LIBCARD', module], module, references)
    if texts.keys() != TEXT.keys():
        raise ValueError('Incomplete MOVIE SDK module set')
    for key, (size, digest) in TEXT.items():
        if (len(texts[key]) != size + (16 if key == 'LIBCARD:END' else 0)
                or hashlib.sha256(texts[key][:size]).hexdigest() != digest):
            raise ValueError(f'Wrong linked MOVIE extent: {key}')
        texts[key] = texts[key][:size]
    return texts


def validate_scope(rows, scope, movie):
    if (scope['id'] != 'MOVIE' or movie['id'] != 'MOVIE'
            or scope['file_sha256'] != MOVIE_SHA256 or movie['file_sha256'] != MOVIE_SHA256
            or int(scope['load_address'], 16) != 0x8013D630 or int(movie['load_address'], 16) != 0x8013D630):
        raise ValueError('Wrong US MOVIE bank')
    region, = scope['code']
    start = 0x8013D630 + region['file_offset']
    end = start + region['size']
    spans = [(int(r['address'], 16), int(r['address'], 16) + r['size'], r['module']) for r in rows]
    count = scoped_bytes(spans, (start, end), movie['functions'])
    if (start, end) != (0x8013D830, 0x801419D0) or count != 12288 or not service_spans().issubset(spans):
        raise ValueError('Wrong MOVIE SDK coverage')
    cursor = start
    remaining = region['size'] - count
    for fn in sorted(movie['functions'], key=lambda f: int(f['address'], 16)):
        address = int(fn['address'], 16)
        if address < cursor or fn['size'] <= 0 or address + fn['size'] > end:
            raise ValueError(f"Invalid MOVIE source range: {fn['name']}")
        cursor = address + fn['size']
        remaining -= fn['size']
    if remaining:
        raise ValueError('Unexpected MOVIE gap')
    return spans, count, remaining


if __name__ == '__main__':
    if not os.environ.get('SF_PSYQ_LIB'):
        raise SystemExit('Set SF_PSYQ_LIB to the PsyQ 4.3 LIB directory '
                         '(and SF_PSYQ_LIB_42 unless 4.2/LIB is its sibling)')
    config = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    scopes = json.loads((ROOT / 'config/overlay_scopes.json').read_text())['versions'][config['version']]
    scope = next(s for s in scopes if s['id'] == 'MOVIE')
    inventory = load_inventory(config['overlay_matching_inventory'], ROOT)
    movie = next(m for m in inventory['versions'][config['version']] if m['id'] == 'MOVIE')
    spans, count, remaining = validate_scope(manifest(config), scope, movie)
    link_movie(config, (ROOT / scope['input']).read_bytes(), Path(os.environ['SF_PSYQ_LIB']))
    for start, end, name in spans:
        print(f'{name}: {start:#010x}-{end:#010x} verified')
    print(f'US MOVIE: {count} supported Code bytes in linked SDK allocations (not game C)')
    print('16 END bytes outside Code; '
          f'{remaining} Code bytes outside SDK allocations and source inventory')
