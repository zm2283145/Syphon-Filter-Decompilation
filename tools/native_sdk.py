"""Translate private PsyQ .text relocations for the joint GNU link, without retail operands."""
from collections import defaultdict
import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess

from matching import ASM_FLAGS
from psyq_lib import parse_lib
from sdk_functions import CDREAD_44, LIBCD_44_SHA256, KEEP


RELOC = {0x4a: 'R_MIPS_26', 0x52: 'R_MIPS_HI16', 0x54: 'R_MIPS_LO16'}

# US section placements reviewed against paired LNK references. These are
# constraints on existing native owners, never output section definitions.
PRIVATE_DATA = {
    ('LIBAPI', 'COUNTER'): 0x80115678, ('LIBAPI', 'PAD'): 0x80115c58,
    ('LIBC', 'SPRINTF'): 0x80114c08, ('LIBCD', 'EVENT'): 0x80114c28,
    ('LIBCD', 'SYS'): 0x80114c38, ('LIBCD', 'ISO9660'): 0x80114fd8,
    ('LIBCD', 'C_003'): 0x80115038, ('LIBCD', 'C_011'): 0x801150a8,
    ('LIBETC', 'VSYNC'): 0x8010e238, ('LIBETC', 'INTR_VB'): 0x8010f358,
    ('LIBETC', 'INTR_DMA'): 0x8010f388, ('LIBETC', 'VMODE'): 0x8010f3b8,
    ('LIBGPU', 'BREAK'): 0x8010f568, ('LIBGTE', 'MSC00'): 0x8010ff38,
    ('LIBGTE', 'MTX_006'): 0x801100e8, ('LIBMATH', 'FERR'): 0x80115b98,
    ('LIBPAD', 'PADMAIN'): 0x80115ba8, ('LIBPAD', 'PADPORTD'): 0x80115c48,
    ('LIBSND', 'VM_N2P'): 0x80115a68, ('LIBSND', 'VS_VTBP'): 0x80115b88,
    ('LIBSPU', 'SPU'): 0x801150f8, ('LIBSPU', 'S_INI'): 0x80115158,
    ('LIBSPU', 'S_N2P'): 0x80115698,
    ('LIBCD', 'BIOS'): 0x80114cb8, ('LIBCD', 'CDREAD'): 0x80114fe8,
    ('LIBETC', 'INTR'): 0x8010e258,
    ('LIBGPU', 'SYS'): 0x8010f3c8, ('LIBPAD', 'PADIF'): 0x80115c28,
}
PRIVATE_RDATA = {
    ('LIBC', 'SPRINTF'): 0x80013ddc, ('LIBCD', 'SYS'): 0x80013edc,
    ('LIBCD', 'ISO9660'): 0x8001414c, ('LIBETC', 'INTR'): 0x80013a0c,
    ('LIBETC', 'INTR_DMA'): 0x80013a7c, ('LIBGPU', 'SYS'): 0x80013aac,
    ('LIBGS', 'MATRIX'): 0x80013cfc, ('LIBGS', 'GS_123'): 0x80013d4c,
    ('LIBPAD', 'PADENTRY'): 0x8001455c, ('LIBSND', 'SSTICK'): 0x800144fc,
    ('LIBSPU', 'SPU'): 0x800143ac, ('LIBSPU', 'S_SCA'): 0x800144bc,
    ('LIBSPU', 'S_SVA'): 0x8001451c,
    ('LIBCD', 'BIOS'): 0x80013eec,
    ('LIBETC', 'VSYNC'): 0x800139fc, ('LIBCD', 'EVENT'): 0x80013ebc,
    ('LIBCD', 'CDREAD'): 0x8001433c,
    ('LIBGS', '2D_COM1'): 0x80013ccc, ('LIBGS', 'GS_108'): 0x80013d2c,
    ('LIBCD', 'C_011'): 0x8001438c, ('LIBSND', 'SSOPENP'): 0x800143fc,
    ('LIBSND', 'SEPINIT'): 0x8001442c, ('LIBSND', 'SSOPENQ'): 0x8001444c,
    ('LIBSND', 'SEQINIT'): 0x8001447c,
}
PRIVATE_BSS = {
    ('LIBAPI', 'PATCH'): 0x80127c88, ('LIBAPI', 'FIRST'): 0x80127c48,
    ('LIBAPI', 'PAD'): 0x80127c78, ('LIBAPI', 'CHCLRPAD'): 0x80127c98,
    ('LIBCD', 'BIOS'): 0x80125448, ('LIBCD', 'ISO9660'): 0x80125478,
    ('LIBCD', 'C_004'): 0x80127878, ('LIBCD', 'C_011'): 0x80127888,
    ('LIBGPU', 'SYS'): 0x801252c8, ('LIBGS', 'GS_001'): 0x80125418,
    ('LIBGTE', 'PATCHGTE'): 0x80125438, ('LIBPAD', 'PADMAIN'): 0x801279a8,
    ('LIBPAD', 'PADCMD'): 0x801279c8, ('LIBPAD', 'PADPORTD'): 0x801279d8,
    ('LIBSND', 'VM_INIT'): 0x80127898,
}

# Only one archive member consumes each of these COMMONs. Cross-check its
# allocation record and the reviewed references within that member.
LOCAL_COMMON = {
    ('LIBDS.LIB', 'DSCB'): {'GlobalCallback': (0x80131008, 12, {0, 4, 8})},
    ('LIBGPU.LIB', 'BREAK'): {'_CntDrEnv': (0x80131018, 12, {0})},
    ('LIBGPU.LIB', 'SYS'): {'_que': (0x80135f08, 6144, {0, 4, 8, 12})},
    ('LIBSND.LIB', 'VM_F'): {'_svm_envx_ptr': (0x80135db4, 4, {0}),
                             '_svm_envx_hist': (0x8013d478, 64, {0})},
}

LOCAL_WORDS = {
    ('LIBSND.LIB', 'VM_F'): {'_autovol': (0x801311a8, 35), '_autopan': (0x80130f04, 35)},
    ('LIBGS.LIB', 'GS_104'): {'GsCLIP3near': (0x8013b8c4, 43), 'GsLIGHT_MODE': (0x8013b8c0, 43),
                              'GsCLIP3far': (0x80130ed8, 43)},
}


def check_draw_packet(raw, refs):
    """Verify ContinueDraw's header and both command words in the BREAK module."""
    sites = (0x104, 0x1b0, 0x1dc, 0x21c)
    if (len(raw) != 624 or refs != [(0x80131018, off, off + 4, 0) for off in sites]
            or struct.unpack_from('<3I', raw, 0x104) != (0x3c048013, 0x24841018, 0x24020002)
            or struct.unpack_from('<I', raw, 0x120)[0] != 0xa0820003
            or struct.unpack_from('<5I', raw, 0x128) != (0x3c03e100, 0xac800008, 0x304207ff, 0x00431025, 0xac820004)
            or struct.unpack_from('<4I', raw, 0x1b0) != (0x3c058013, 0x24a51018, 0x3c03ff00, 0x8ca20000)
            or struct.unpack_from('<I', raw, 0x1d0)[0] != 0xaca20000
            or struct.unpack_from('<4I', raw, 0x1dc) != (0x3c068013, 0x24c61018, 0x3c04ff00, 0x8cc30000)
            or struct.unpack_from('<I', raw, 0x1fc)[0] != 0xacc30000
            or struct.unpack_from('<3I', raw, 0x21c) != (0x3c028013, 0x24421018, 0x00441024)):
        raise ValueError('Unexpected ContinueDraw environment packet')


def local_word(obj, raw, name, reference, expected):
    """A word-sized COMMON read or written in full by its own declaring module."""
    addr, hi, lo, delta = reference
    num, = (i for i, (n, sid, off) in obj.xdefs.items()
            if n == name and obj.sections[sid].name == '.bss' and off is None)
    word, = struct.unpack_from('<I', raw, lo)
    if (obj.common_sizes[num] != 4 or addr % 4 or delta or lo != hi + 4
            or (addr, word >> 26) != expected):
        raise ValueError('Unverified SDK word: ' + name)


def numeric_audio(units, targets, archives):
    """Check packed pitch halfwords and 68-byte reverb records against unpatched SDK data."""
    data = {u.name: u for u in units if u.bank == 'MAIN' and not u.code}
    for lib, module, label, start in [('LIBSND.LIB', 'VM_N2P', 'D_80115A80', 24),
                                      ('LIBSPU.LIB', 'S_N2P', 'D_801156B0', 24),
                                      ('LIBSPU.LIB', 'S_RMP2', '_spu_rev_param', 0)]:
        if label not in data:
            continue
        unit = data[label]
        obj, = (m.obj for path, mods in archives.items() if path.name == lib for m in mods if m.name == module)
        section, = (s for s in obj.sections.values() if s.name == '.data')
        if section.patches or section.data[start:start + unit.size] != targets['MAIN', label][:unit.size]:
            raise ValueError('Unverified SDK numeric data: ' + label)
        if start:
            text, = (s for s in obj.sections.values() if s.name == '.text')
            if not any(k == 0x54 and expr == (('op', 44), ('const', start), ('secbase', section.id))
                       and struct.unpack_from('<I', text.data, p)[0] >> 26 == 37 for p, k, expr in text.patches):
                raise ValueError('Missing pitch halfword load')
            unit.numeric = {0: 0x800e8000}
        else:
            unit.numeric = {i * 68 + 64: 0x80008000 for i in range(1, 10)}


def zero_buffer(units, targets, archives, group):
    """The SPU clear reads across both native labels in the original ZEROBUF member."""
    obj, = (m.obj for path, mods in archives.items() if path.name == 'LIBSPU.LIB'
            for m in mods if m.name == 'ZEROBUF')
    section, = (s for s in obj.sections.values() if s.name == '.data')
    if (('_spu_zerobuf', section.id, 0) not in obj.xdefs.values() or section.patches
            or section.data != bytes(1024)):
        raise ValueError('Unexpected SPU zero buffer')
    owners = section_owners(units, targets, 0x801151e8, section.data)
    if not owners:
        raise ValueError('Incomplete SPU zero buffer')
    for unit in group:
        unit.peers.update(i for _, i in owners)
        unit.bindings = {**unit.bindings, '_spu_zerobuf': 0x801151e8}


def section_owners(units, targets, base, expected, bank='MAIN'):
    owners = sorted((u.start, i) for i, u in enumerate(units) if not u.code and not u.storage and u.bank == bank
                    and u.start < base + len(expected) and u.start + u.size > base)
    cursor = base
    for start, index in owners:
        unit = units[index]
        end = min(start + unit.size, base + len(expected))
        if start > cursor:
            return None
        if targets[bank, unit.name][cursor-start:end-start] != expected[cursor-base:end-base]:
            raise ValueError('SDK data placement mismatch: ' + unit.name)
        cursor = end
    return owners if cursor == base + len(expected) else None


def private_section(section, text, group, units, targets, base, obj, first=0):
    """Resolve pointer words from archive expressions, then require all native owners."""
    expected = bytearray(section.data)
    entries = {}
    key = (Path(group[0].row['library']).stem, group[0].row['module'])
    for pos, kind, expr in section.patches:
        if kind != 0x10 or pos % 4 or not first <= pos <= len(expected) - 4 or pos in entries:
            return None
        offset = 0
        if expr[0] == ('op', 0x2c) and expr[1][0] == 'const':
            offset, expr = expr[1][1], expr[2]
        if expr[0] == 'secbase':
            target = obj.sections[expr[1]]
            if target.id == text.id:
                address = group[0].start
            elif target.id == section.id:
                if offset < first:
                    return None
                address = base
            elif target.name == '.rdata':
                address = PRIVATE_RDATA.get(key)
            elif target.name == '.bss':
                address = PRIVATE_BSS.get(key)
            else:
                return None
            if address is None or (target.id == text.id and offset % 4) or not 0 <= offset < (len(target.data) or target.bss):
                return None
            entries[pos] = address + offset
        elif expr[0] == 'sym' and not offset:
            name = obj.xrefs.get(expr[1])
            providers = [u for u in units if u.bank == 'MAIN' and u.code and u.name == name]
            if len(providers) != 1:
                return None
            entries[pos] = providers[0].start
        else:
            return None
        struct.pack_into('<I', expected, pos, entries[pos])
    owners = section_owners(units, targets, base + first, expected[first:])
    if not owners:
        return None
    for start, index in owners:
        unit = units[index]
        for pos, address in entries.items():
            if start <= base + pos <= start + unit.size - 4:
                name = f'D_{address:08X}'
                if unit.bindings.get(name, address) != address:
                    raise ValueError('Conflicting SDK table entry: ' + name)
                unit.bindings[name] = address
    return {i for _, i in owners}


def operand(expr, obj, text, group, private=None):
    """Return the defining label and offset, not an address from the executable."""
    addend = 0
    if expr[0] == ('op', 0x2c):
        left, right = expr[1:]
        if right[0] == 'const':
            left, right = right, left
        if left[0] != 'const':
            return None
        addend, expr = left[1], right
    elif expr[0] == ('op', 0x2e) and expr[1][0] == 'const' and expr[2][0] == 'sym':
        addend, expr = -expr[1][1], expr[2]
    if expr[0] == 'sym':
        if expr[1] in obj.xrefs:
            return obj.xrefs[expr[1]], addend
        name, sid, off = obj.xdefs[expr[1]]
        if off is None or sid != text.id:
            return name, addend
        addend += off
    elif expr[0] == 'secbase':
        sid = expr[1]
    else:
        return None
    if sid == text.id:
        for unit in group:
            delta = group[0].start + addend - unit.start
            if 0 <= delta < unit.size:
                return unit.name, delta
    else:
        if private and sid in private:
            alias, first = private[sid]
            # ISO9660 compares its cursor with the end of the buffer, without
            # accessing that address. Keep the one-past addend on the ELF pair.
            if (alias == '__sf_sdk_80125478' and addend == obj.sections[sid].bss == 9216
                    and group[0].row['module'] == 'ISO9660'
                    and struct.unpack_from('<II', text.data, 0x874) == (0x0202102b, 0x1440ffb2)):
                return alias, addend
            if first <= addend < (len(obj.sections[sid].data) or obj.sections[sid].bss):
                return alias, addend - first
            return None
        exports = [name for name, section, off in obj.xdefs.values() if section == sid and off == 0]
        if len(exports) == 1:
            return exports[0], addend
        # MSC02's private inverse-square-root table begins 20 bytes into
        # its .data. The native vector normalizer uses the same table.
        if (group[0].row['module'] == 'MSC02' and obj.sections[sid].name == '.data'
                and addend == 20 and len(obj.sections[sid].data) == 416):
            return 'D_8010FF5C', 0
    return None


def translate(obj, text, group, unit, private=None):
    start = unit.start - group[0].start
    payload = bytearray(text.data[start:start + unit.size])
    relocs = {}
    for pos, kind, expr in text.patches:
        if not start <= pos < start + unit.size:
            continue
        if pos % 4 or pos in relocs or kind not in RELOC:
            return None
        target = operand(expr, obj, text, group, private)
        if target is None:
            return None
        name, delta = target
        if not re.fullmatch(r'[A-Za-z_]\w*', name) or not -0x8000 <= delta < 0x8000:
            return None
        offset = pos - start
        word, = struct.unpack_from('<I', payload, offset)
        if kind == 0x4a and (delta < 0 or delta % 4 or word >> 26 not in (2, 3)):
            return None
        # LNK stores a section-relative operand. ELF REL carries only the
        # addend relative to the referenced symbol in that same field.
        encoded = delta >> 2 if kind == 0x4a else 0 if kind == 0x52 else delta & 0xffff
        struct.pack_into('<I', payload, offset, (word & KEEP[kind]) | encoded)
        relocs[pos] = f'.reloc {unit.name}+{offset},{RELOC[kind]},{name}'
    return payload, list(relocs.values())


def assemble_text(folder, index, unit, payload, relocs):
    """Keep a private input's text and emit explicit ELF REL records around it."""
    data = folder / f'{index}.bin'
    data.write_bytes(payload)
    unit.path = folder / f'{index}.o'
    asm = ['.text', f'.globl {unit.name}', f'.ent {unit.name}', f'{unit.name}:',
           f'.incbin "{data.name}"', *relocs, f'.end {unit.name}']
    subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, '-o', unit.path.name],
                   cwd=folder, input=('\n'.join(asm) + '\n').encode(), check=True)


def storage_references(obj, text, raw):
    """Undo the LNK field displacement before comparing independent references."""
    patches = sorted(text.patches)
    for (hi, kind, expr), (lo, other, second) in zip(patches, patches[1:]):
        if (kind, other) != (0x52, 0x54) or expr != second:
            continue
        delta = 0
        if expr[0] == ('op', 0x2c) and expr[1][0] == 'const':
            delta, expr = expr[1][1], expr[2]
        if expr[0] not in ('sym', 'secbase') or delta >= 0x8000:
            continue
        name = expr[1] if expr[0] == 'secbase' else obj.xrefs.get(expr[1])
        if name is None:
            name = obj.xdefs[expr[1]][0]
        upper, lower = (struct.unpack_from('<I', raw, p)[0] for p in (hi, lo))
        base = lower >> 21 & 31
        if not base or upper >> 16 != (0x3c00 | base) or lower >> 26 not in (9, 32, 33, 35, 36, 37, 40, 41, 43):
            continue
        if any((struct.unpack_from('<I', text.data, p)[0] ^ w) & 0xffff0000
               for p, w in ((hi, upper), (lo, lower))):
            raise ValueError(f'SDK storage reference differs from archive: {name}')
        address = ((upper & 0xffff) << 16) + (lower & 0x7fff) - (lower & 0x8000)
        yield name, address - delta, hi, lo, delta


def external_common(key, raw, references):
    """Corroborate single-consumer COMMONs with the actual reads and writes."""
    if key == ('LIBCD.LIB', 'C_011'):
        for name, addr in [('StRingBase', 0x8013c640), ('StEmu_Idx', 0x80131214)]:
            refs = references[name]
            if (all(a == addr and not delta and lo == hi + 4 for a, hi, lo, delta in refs)
                    and {struct.unpack_from('<I', raw, lo)[0] >> 26 for _, _, lo, _ in refs} == {35, 43}):
                yield name, ('LIBCD.LIB', 'CDROM', 4), addr, refs
    elif key == ('LIBGS.LIB', 'GS_132'):
        # GsSetView2 fills GsWSMATRIX then copies all eight words to the original.
        for name, addr, hi, base, stores in [
                ('GsWSMATRIX', 0x80130cd8, 8, 17, (0xd0, 0xd4, 0xd8, 0xdc, 0xf0, 0xf4, 0xf8, 0xfc)),
                ('GsWSMATRIX_ORG', 0x8012c9c8, 0x100, 5, (0x114, 0x118, 0x11c, 0x12c, 0x130, 0x134, 0x140, 0x144))]:
            refs = references[name]
            if (refs == [(addr, hi, hi + 4, 0)]
                    and struct.unpack_from('<I', raw, hi + 4)[0] >> 16 == 0x2400 | base << 5 | base
                    and all(struct.unpack_from('<I', raw, off)[0] & 0xffe0ffff == 0xac000000 | base << 21 | i * 4
                            for i, off in enumerate(stores))):
                yield name, ('LIBGS.LIB', 'GS_123', 32), addr, refs
    elif key == ('LIBGS.LIB', 'GS_133'):
        refs = references['DSTACK']
        addr = 0x8013b840
        if (refs == [(addr, 0x1c, 0x20, 0), (addr, 0x104, 0x108, 0)]
                and struct.unpack_from('<III', raw, 0x30) == (0x00111080, 0x00461021, 0xac470000)
                and struct.unpack_from('<I', raw, 0x108)[0] == 0x8c42b840):
            yield 'DSTACK', ('LIBGS.LIB', 'MATRIX', 128), addr, refs


def storage_proofs(archives, sites, external=None):
    """Require a real archive definition and agreement across distinct modules."""
    definitions = defaultdict(list)
    for path, modules in archives.items():
        for module in modules:
            obj = module.obj
            for num, (name, sid, off) in obj.xdefs.items():
                section = obj.sections[sid]
                if section.name in ('.bss', '.sbss') and num in obj.common_sizes:
                    definitions[name].append((path.name, module.name, obj.common_sizes[num]))
                elif section.name in ('.sdata', '.data', '.rdata') and off is not None and off < len(section.data):
                    definitions[name].append((path.name, module.name, None))
    for name, locations in sites.items():
        if len(locations) != 1 or len(definitions[name]) != 1:
            continue
        addr, witnesses = next(iter(locations.items()))
        library, module, size = definitions[name][0]
        if len(witnesses) < 2:
            if not external or name not in external:
                continue
            consumer, declaration, expected, refs = external[name]
            if declaration != definitions[name][0] or addr != expected or set(witnesses) != {consumer}:
                continue
            witnesses = {consumer: refs}
        yield name, addr, size, dict(provider=f'{library}:{module}', symbol=name, consumers=witnesses)


def assemble_sdk(units, folder, targets):
    groups = defaultdict(list)
    external = {}
    for key, unit in enumerate(units):
        if unit.row.get('library'):
            groups[unit.row['library'], unit.row['module']].append((key, unit))
    archives, excluded, peers = {}, {}, {}
    sites = defaultdict(lambda: defaultdict(dict))
    allocations = []
    for key, members in groups.items():
        library, module = key
        directory = Path(os.environ['SF_PSYQ_LIB'])
        if key == CDREAD_44:
            directory = Path(os.environ.get('SF_PSYQ_LIB_44', directory.parent.parent / '4.4/LIB'))
        path = directory / library
        if path not in archives:
            archive = path.read_bytes()
            if key == CDREAD_44 and hashlib.sha256(archive).hexdigest() != LIBCD_44_SHA256:
                raise ValueError('Wrong PsyQ 4.4 LIBCD archive')
            archives[path] = parse_lib(archive)
        obj, = (m.obj for m in archives[path] if m.name == module)
        text, = (s for s in obj.sections.values() if s.name == '.text')
        group = [u for _, u in members]
        cursor = 0
        labels = {(off, name) for name, sid, off in [*obj.xdefs.values(), *obj.locals] if sid == text.id}
        for unit in group:
            row = unit.row
            if (unit.start != group[0].start + cursor or row['name'] != row['symbol']
                    or not re.fullmatch(r'[A-Za-z_]\w*', unit.name)
                    or (cursor, unit.name) not in labels and row.get('section_offset') != cursor):
                raise ValueError('Invalid SDK section provider: ' + unit.name)
            cursor += unit.size
        if cursor != len(text.data) or any(not 0 <= p < cursor for p, _, _ in text.patches):
            raise ValueError('Incomplete SDK text: ' + module)
        private = {}
        if key != CDREAD_44:
            raw = b''.join(targets[u.bank, u.name] for u in group)
            if key == ('LIBSPU.LIB', 'S_SAV'):
                for caller, reg in [('SpuSetNoiseVoice', 202), ('SpuSetReverbVoice', 204)]:
                    low, call, high = struct.unpack_from('<III', targets['MAIN', caller], 8)
                    if (low != 0x24060000 | reg or high != 0x24070000 | (reg + 1)
                            or call != 0x0c000000 | ((group[0].start >> 2) & 0x3ffffff)):
                        raise ValueError('Unexpected SPU voice register pair: ' + caller)
            local = defaultdict(list)
            common = defaultdict(list)
            for name, addr, hi, lo, delta in storage_references(obj, text, raw):
                if isinstance(name, int):
                    local[name].append((addr, hi, lo, delta))
                else:
                    sites[name][addr].setdefault(f'{library}:{module}', (hi, lo, delta))
                    common[name].append((addr, hi, lo, delta))
                    if name in LOCAL_WORDS.get(key, {}):
                        ref = (addr, hi, lo, delta)
                        local_word(obj, raw, name, ref, LOCAL_WORDS[key][name])
                        proof = dict(provider=f'{library}:{module}', symbol=name, reference=ref)
                        allocations.append((name, addr, 4, proof))
                    if key == ('LIBSPU.LIB', 'S_CRWA') and name == '_spu_zerobuf':
                        if addr != 0x801151e8:
                            raise ValueError('Wrong SPU zero buffer reference')
                        zero_buffer(units, targets, archives, group)
            for name, declaration, addr, refs in external_common(key, raw, common):
                external[name] = f'{library}:{module}', declaration, addr, refs
            for name in LOCAL_COMMON.get(key, {}):
                refs = common[name]
                address, size, fields = LOCAL_COMMON[key][name]
                if key == ('LIBGPU.LIB', 'BREAK') and name == '_CntDrEnv':
                    check_draw_packet(raw, refs)
                num, = (i for i, (n, sid, off) in obj.xdefs.items()
                        if n == name and obj.sections[sid].name == '.bss' and off is None)
                if (obj.common_sizes[num] != size or {r[0] for r in refs} != {address}
                        or len(refs) < 3 or not fields <= {r[3] for r in refs}):
                    raise ValueError('Unexpected SDK allocation: ' + name)
                allocations.append((name, address, size,
                                    dict(provider=f'{library}:{module}', symbol=name, references=refs)))
            for sid, refs in local.items():
                section = obj.sections[sid]
                base = PRIVATE_BSS.get((path.stem, module))
                if section.name != '.bss' or base is None:
                    continue
                if any(addr != base for addr, _, _, _ in refs):
                    raise ValueError('SDK BSS placement mismatch: ' + module)
                # ISO9660 also forms a one-past pointer. It proves no storage.
                refs = [ref for ref in refs if ref[3] < section.bss]
                if key == ('LIBSND.LIB', 'VM_INIT'):
                    # SpuInitMalloc(32, .bss+8) uses eight-byte entries;
                    # the 272-byte section fits exactly between C_011 and PADMAIN.
                    malloc = next(u for u in units if u.bank == 'MAIN' and u.name == 'SpuInitMalloc')
                    call, count = struct.unpack_from('<II', raw, 0x3c)
                    if (refs != [(base, 0x2c, 0x30, 8)] or section.bss != 272 or count != 0x24040020
                            or call != 0x0c000000 | ((malloc.start >> 2) & 0x3ffffff)
                            or base + section.bss != PRIVATE_BSS['LIBPAD', 'PADMAIN']
                            or not any(a + size == base for _, a, size, _ in allocations if size)):
                        raise ValueError('Unexpected VM heap placement')
                elif len(refs) < 2:
                    continue
                alias = f'__sf_sdk_{base:08x}'
                private[sid] = alias, 0
                proof = dict(provider=f'{library}:{module}', section='.bss', references=refs)
                allocations.append((alias, base, section.bss, proof))
        for section in obj.sections.values():
            placements = {'.data': PRIVATE_DATA, '.rdata': PRIVATE_RDATA}.get(section.name, {})
            base = placements.get((path.stem, module))
            if base is None:
                continue
            # BIOS's first two unexported words differ between builds. Only
            # bind the suffix from CD_cbsync; no SDK operand may use the prefix.
            first = 0
            if key == ('LIBCD.LIB', 'BIOS') and section.name == '.data':
                first = 8
                if ('CD_cbsync', section.id, first) not in obj.xdefs.values():
                    raise ValueError('Missing LIBCD export boundary')
            owners = private_section(section, text, group, units, targets, base, obj, first)
            if not owners:
                continue
            if key == ('LIBGPU.LIB', 'SYS') and section.name == '.data':
                # MoveImage submits 20 bytes from .data+0xe8; ClearOTag
                # chains an equivalent four-word command at .data+0x110.
                for i in owners:
                    unit = units[i]
                    if unit.name not in ('D_8010F4A4', 'D_8010F4D8'):
                        continue
                    pos = 0xec if unit.name == 'D_8010F4A4' else 0x114
                    if (any(p == pos for p, _, _ in section.patches)
                            or struct.unpack_from('<I', section.data, pos)[0] != 0x80000000):
                        raise ValueError('Unexpected relocated GPU command')
                    unit.numeric = {base + pos - unit.start: 0x80000000}
            alias = f'__sf_sdk_{base + first:08x}'
            private[section.id] = alias, first
            for name, sid, offset in obj.xdefs.values():
                if sid == section.id and offset is not None and first <= offset < len(section.data):
                    allocations.append((name, base + offset, None, None))
            for unit in group:
                unit.peers.update(owners)
                unit.bindings = {**unit.bindings, alias: base + first}
        for index, unit in members:
            # Inventory cuts can share branches or fall through to a peer.
            # Retain the complete archive section or none of it.
            peers[index] = {i for i, _ in members}
            result = translate(obj, text, group, unit, private)
            if result is None:
                excluded[index] = 'unsupported SDK relocation'
                continue
            assemble_text(folder, index, unit, *result)
    primary = {p: mods for p, mods in archives.items() if p.parent == Path(os.environ['SF_PSYQ_LIB'])}
    numeric_audio(units, targets, primary)
    return excluded, peers, allocations + list(storage_proofs(primary, sites, external))
