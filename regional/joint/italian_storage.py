"""BSS fields witnessed by original US and Italian code and the fresh ELF relocations."""
import struct

from regional_lib import ROOT, read_json
from elf32 import read_elf
from main_data import extract
from native_link import WIDTH, address_pair, emit_storage, field_accesses, signed_low, verify_clear
from port_regional import US_CONFIG, US_EXE
from italian_checks import original


def startup(image, gp):
    entry, = struct.unpack_from('<I', image, 16)
    words = struct.unpack('<33I', extract(image, entry, 132))
    start, end = address_pair(*words[:2]), address_pair(*words[2:4])
    if (tuple(w >> 16 for w in words[:4]) != (0x3c02, 0x2442, 0x3c03, 0x2463)
            or words[4:9] != (0xac400000, 0x24420004, 0x0043082b, 0x1420fffc, 0)
            or tuple(w >> 16 for w in words[31:33]) != (0x3c1c, 0x279c)
            or address_pair(*words[31:33]) != gp or start % 4 or end % 4
            or not 0x80010000 <= start < end <= 0x80200000):
        raise ValueError('Unexpected startup storage clear or global pointer')
    return start, end


def field_address(raw, offset, high_pair, gp):
    word, = struct.unpack_from('<I', raw, offset)
    register = word >> 21 & 31
    if high_pair:
        if offset < 4:
            return None
        high, = struct.unpack_from('<I', raw, offset - 4)
        if register and high >> 16 == (0x3c00 | register):
            return address_pair(high, word)
    elif register == 28:
        return gp + signed_low(word)
    return None


def accesses(raw, offset, relocations):
    word, = struct.unpack_from('<I', raw, offset)
    opcode = word >> 26
    if opcode in WIDTH:
        return {(0, WIDTH[opcode])}
    dest = word >> 16 & 31
    if opcode == 9 and dest:
        return set(field_accesses(raw, offset, dest, relocations))
    return set()


def witnessed(unit, counterpart, body, us_symbols, regional, us_gp, gp, us_range, bounds):
    elf = read_elf(unit.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    relocations = {}
    for section in elf['sections']:
        if section['name'] != '.rel.text':
            continue
        for off, info in struct.iter_unpack('<II', section['data']):
            if off in relocations:
                raise ValueError('Ambiguous relocation site: ' + unit.name)
            relocations[off] = (elf['symbols'][info >> 8]['name'], info & 255)
    for off, (symbol, kind) in relocations.items():
        if kind not in (6, 7) or symbol not in us_symbols or symbol not in regional:
            continue
        left, right = us_symbols[symbol], regional[symbol]
        if not (us_range[0] <= left < us_range[1] and bounds[0] <= right < bounds[1]):
            continue
        if kind == 6 and (off < 4 or relocations.get(off - 4) != (symbol, 5)):
            continue
        if kind == 6 and struct.unpack_from('<H', text, off - 4)[0]:
            continue
        src, = struct.unpack_from('<I', text, off)
        if any(struct.unpack_from('<I', buf, off)[0] >> 16 != src >> 16 for buf in (body, counterpart)):
            continue
        addend = signed_low(src)
        if (field_address(counterpart, off, kind == 6, us_gp) != left + addend
                or field_address(body, off, kind == 6, gp) != right + addend):
            continue
        observed = accesses(body, off, relocations) & accesses(counterpart, off, relocations)
        for displacement, size in sorted(observed):
            delta = addend + displacement
            if (not (left + delta) % size and not (right + delta) % size
                    and us_range[0] <= left + delta <= us_range[1] - size
                    and bounds[0] <= right + delta <= bounds[1] - size):
                yield (right + delta, size), (unit.bank, unit.name, off, symbol, delta)


def add_fields(units, providers, folder, image, version, ledger):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    verify_clear(retail, us)
    us_gp, gp = int(us['global_pointer'], 16), int(version['global_pointer'], 16)
    us_range, bounds = startup(retail, us_gp), startup(image, gp)
    us_functions = {r['name']: r for r in us['functions']}
    globals_ = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    us_symbols = {r['name']: int(r['address'], 16) for r in globals_}
    regional = {r['name']: int(r['address'], 16) for r in ledger['global_symbols']}
    spans = {}
    for name, unit in providers.items():
        source = us_functions.get(name)
        if not source or source['address'] != unit.row['us_address'] or source['size'] != unit.size:
            continue
        for span, proof in witnessed(unit, original(retail, source), original(image, unit.row),
                                     us_symbols, regional, us_gp, gp, us_range, bounds):
            spans.setdefault(span, proof)
    if not spans:
        raise ValueError('No verified Italian BSS fields')
    emit_storage(units, folder, 'MAIN', spans)
    return bounds
