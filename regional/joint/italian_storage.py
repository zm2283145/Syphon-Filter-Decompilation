"""BSS fields witnessed by original US and Italian code and the fresh ELF relocations."""
import struct

from regional_lib import ROOT, read_json
from elf32 import read_elf
from main_data import extract
from native_link import ARRAY_LOOPS, WIDTH, address_pair, emit_storage, field_accesses, signed_low, verify_clear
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


# Only loops with independently retained Italian counterparts and the
# same indexing logic are eligible. Reuse the published US site review.
ARRAY_CALLERS = {
    'SetupSound', 'GetUnusedEvent', 'ResetXARequestQueue', 'PlayXA', 'SoundSeqCallback',
    'NPCInit', 'SysInitSound', 'EGSDisplayQueueInterrupt', 'SavePlayerPreserve',
    'SysFlushMsgQueue', 'ParticleInit', 'JoystickLoadConfig2Defaults', 'JoystickLoadConfig6Defaults',
}


def array_fields(name, counterpart, body, text, relocations, us_symbols, regional, us_range, bounds):
    differences = {off for off in range(0, len(body), 4)
                   if off not in relocations and body[off:off + 4] != counterpart[off:off + 4]}
    if name == 'SysInitSound':
        # Assertion source lines are the sole non-relocated regional difference.
        if (relocations.get(0xa8) != ('EGSDebugAssert', 4)
                or struct.unpack_from('<I', counterpart, 0xac)[0] != 0x240701c1
                or struct.unpack_from('<I', body, 0xac)[0] != 0x240701c6):
            raise ValueError('Different sound assertion')
        differences.discard(0xac)
    if differences or len(body) != len(counterpart):
        raise ValueError('Different array loop instructions: ' + name)
    for symbol, hi, lo, delta, limit, bound, count, stride in ARRAY_LOOPS[name]:
        high, = struct.unpack_from('<I', text, hi)
        low, = struct.unpack_from('<I', text, lo)
        counter, = struct.unpack_from('<I', text, limit)
        if (relocations.get(hi) != (symbol, 5) or relocations.get(lo) != (symbol, 6)
                or limit in relocations or high >> 26 != 15 or address_pair(high, low) != delta
                or high >> 16 & 31 != low >> 21 & 31 or signed_low(counter) != bound):
            raise ValueError('Unexpected array operands: ' + symbol)
        # The message loop starts after its header. The joystick loaders
        # cover nine records each at distinct offsets into the same array.
        offset = 4 if name == 'SysFlushMsgQueue' else delta if symbol == 'mJoyBtnInfo' else 0
        size = count * stride
        for raw, labels, (start, end) in ((counterpart, us_symbols, us_range), (body, regional, bounds)):
            a, = struct.unpack_from('<I', raw, hi)
            b, = struct.unpack_from('<I', raw, lo)
            if (a >> 16 != high >> 16 or b >> 16 != low >> 16 or address_pair(a, b) != labels[symbol] + delta
                    or struct.unpack_from('<I', raw, limit)[0] != counter
                    or not start <= labels[symbol] + offset <= end - size):
                raise ValueError('Unverified array extent: ' + symbol)
        yield (regional[symbol] + offset, size), ('MAIN', name, lo, symbol, offset)


def witnessed(unit, counterpart, body, us_symbols, regional, us_gp, gp, us_range, bounds, arrays=ARRAY_CALLERS):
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
    if unit.name in arrays:
        yield from array_fields(unit.name, counterpart, body, text, relocations,
                                us_symbols, regional, us_range, bounds)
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


def add_fields(units, providers, folder, image, version, ledger, profile, camera_field, sprite_fields):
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
    verified = set()
    arrays = ARRAY_CALLERS - profile.omitted_arrays
    for name, unit in providers.items():
        source = us_functions.get(name)
        if not source or source['address'] != unit.row['us_address'] or source['size'] != unit.size:
            continue
        for span, proof in witnessed(unit, original(retail, source), original(image, unit.row),
                                     us_symbols, regional, us_gp, gp, us_range, bounds, arrays):
            spans.setdefault(span, proof)
        verified.add(name)
    if not arrays <= verified:
        raise ValueError('Missing reviewed array caller')
    if not spans:
        raise ValueError('No verified PAL BSS fields')
    from pal_storage import reviewed_fields
    for span, proof in reviewed_fields(folder, providers, us, globals_, retail, version, ledger, image, us_range, bounds):
        spans.setdefault(span, proof)
    for span, proof in sprite_fields:
        spans.setdefault(span, proof)
    span, proof = camera_field
    if any(a < span[0] + span[1] and span[0] < a + z for a, z in spans):
        raise ValueError('Camera pointer overlaps another storage provider')
    spans[span] = proof
    emit_storage(units, folder, 'MAIN', spans)
    return bounds
