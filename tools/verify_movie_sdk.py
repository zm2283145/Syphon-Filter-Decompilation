"""Independently link US MOVIE's whole PsyQ 4.3 modules. No game C or Data credit."""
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
}

# Archive, object, .text base, other section bindings (not additional Data).
MODULES = (
    ('LIBPRESS', 'LIBPRESS', 0x8013E9D0, {'.rdata': 0x8013D640, '.data': 0x80141A3C}),
    ('LIBPRESS', 'BUILD', 0x8013F060, {'.data': 0x80141B8C}),
    ('LIBMCRD', 'LIBMCRD', 0x8013F4E0, {'.rdata': 0x8013D690, '.data': 0x801429CC, '.bss': 0x80142A24}),
    ('LIBCARD', 'CARD', 0x80140E90, {}),
    ('LIBMCRD', 'USERFUNC', 0x80140ED0, {'.rdata': 0x8013D810, '.data': 0x801429EC, '.bss': 0x80142A94}),
    ('LIBMCRD', 'BIOS', 0x80140FE0, {'.bss': 0x80142AE4}),
    ('LIBCARD', 'INIT', 0x80141690, {}),
    ('LIBCARD', 'PATCH', 0x80141790, {'.bss': 0x80142B24}),
    ('LIBCARD', 'END', 0x80141960, {'.bss': 0x80142B34}),
)

# Call destinations only. No credit for short wrappers or extra MAIN entries.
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


def verify_service(raw, base, obj, symbol, address, references):
    text, = (s for s in obj.sections.values() if s.name == '.text')
    offset = address - base
    if (symbol not in references or (symbol, text.id, 0) not in obj.xdefs.values()
            or text.patches or len(text.data) != 16 or offset < 0
            or raw[offset:offset + 16] != text.data or raw.count(text.data) != 1):
        raise ValueError(f'Unconfirmed MOVIE service binding: {symbol}')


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


def scoped_bytes(spans, code, functions):
    if library_rows(functions, spans):
        raise ValueError('MOVIE SDK overlaps game source')
    total = 0
    previous = 0
    for start, end, name in spans:
        if start < previous or end - start < MIN_MODULE:
            raise ValueError(f'Overlapping or short MOVIE module: {name}')
        total += max(0, min(end, code[1]) - max(start, code[0]))
        previous = end
    return total


def verify(lib_dir):
    config = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    scopes = json.loads((ROOT / 'config/overlay_scopes.json').read_text())['versions'][config['version']]
    scope = next(s for s in scopes if s['id'] == 'MOVIE')
    inventory = load_inventory(config['overlay_matching_inventory'], ROOT)
    movie = next(m for m in inventory['versions'][config['version']] if m['id'] == 'MOVIE')
    raw = (ROOT / scope['input']).read_bytes()
    if (hashlib.sha256(raw).hexdigest() != scope['file_sha256']
            or scope['file_sha256'] != movie['file_sha256']
            or int(scope['load_address'], 16) != int(movie['load_address'], 16)):
        raise ValueError('Wrong US MOVIE bank')
    base = int(scope['load_address'], 16)
    region, = scope['code']
    start = base + region['file_offset']
    symbols = dict(IMPORTS)
    for row in load_sdk_functions(config):
        address = int(row['address'], 16)
        if symbols.setdefault(row['symbol'], address) != address:
            raise ValueError(f"Conflicting MAIN binding: {row['symbol']}")
    objects = {}
    for archive, digest in ARCHIVES.items():
        data = (lib_dir / (archive + '.LIB')).read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f'Wrong PsyQ 4.3 archive: {archive}')
        for module in parse_lib(data):
            objects[archive, module.name] = module.obj
    for archive, name, address, _ in MODULES:
        obj = objects[archive, name]
        for symbol, sid, offset in obj.xdefs.values():
            if obj.sections[sid].name == '.text':
                if symbol in symbols:
                    raise ValueError(f'Duplicate SDK export: {symbol}')
                symbols[symbol] = address + offset

    spans = []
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
                references.update(obj.xrefs[e[1]] for _, kind, e in section.patches
                                  if kind == 0x4A and e[0] == 'sym')
                spans.append((address, address + len(linked), f'{archive}:{name}'))
    for module, symbol in CARD_SERVICES.items():
        verify_service(raw, base, objects['LIBCARD', module], symbol, symbols[symbol], references)
    if len(spans) != len(MODULES):
        raise ValueError('Incomplete MOVIE SDK module set')
    end = start + region['size']
    count = scoped_bytes(spans, (start, end), movie['functions'])
    cursor = start
    remaining = region['size'] - count
    for fn in sorted(movie['functions'], key=lambda f: int(f['address'], 16)):
        address = int(fn['address'], 16)
        if address < cursor or fn['size'] <= 0 or address + fn['size'] > end:
            raise ValueError(f"Invalid MOVIE source range: {fn['name']}")
        cursor = address + fn['size']
        remaining -= fn['size']
    return spans, count, remaining


if __name__ == '__main__':
    if not os.environ.get('SF_PSYQ_LIB'):
        raise SystemExit('Set SF_PSYQ_LIB to the PsyQ 4.3 LIB directory')
    spans, count, remaining = verify(Path(os.environ['SF_PSYQ_LIB']))
    for start, end, name in spans:
        print(f'{name}: {start:#010x}-{end:#010x} verified')
    print(f'US MOVIE: {count} supported Code bytes in linked SDK allocations (not game C)')
    print(f'{sum(end - start for start, end, _ in spans) - count} bytes outside Code; '
          f'{remaining} Code bytes outside SDK allocations and source inventory')
