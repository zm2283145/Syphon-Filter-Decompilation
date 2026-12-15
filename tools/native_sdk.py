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


def operand(expr, obj, text, group):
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
        exports = [name for name, section, off in obj.xdefs.values() if section == sid and off == 0]
        if len(exports) == 1:
            return exports[0], addend
        # MSC02's private inverse-square-root table begins 20 bytes into
        # its .data. The native vector normalizer uses the same table.
        if (group[0].row['module'] == 'MSC02' and obj.sections[sid].name == '.data'
                and addend == 20 and len(obj.sections[sid].data) == 416):
            return 'D_8010FF5C', 0
    return None


def translate(obj, text, group, unit):
    start = unit.start - group[0].start
    payload = bytearray(text.data[start:start + unit.size])
    relocs = {}
    for pos, kind, expr in text.patches:
        if not start <= pos < start + unit.size:
            continue
        if pos % 4 or pos in relocs or kind not in RELOC:
            return None
        target = operand(expr, obj, text, group)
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
        if expr[0] != 'sym' or delta >= 0x8000:
            continue
        name = obj.xrefs.get(expr[1])
        if name is None:
            name = obj.xdefs[expr[1]][0]
        upper, lower = (struct.unpack_from('<I', raw, p)[0] for p in (hi, lo))
        base = lower >> 21 & 31
        if not base or upper >> 16 != (0x3c00 | base) or lower >> 26 not in (9, 32, 33, 35, 36, 37, 40, 41, 43):
            continue
        if any((struct.unpack_from('<I', text.data, p)[0] ^ w) & 0xffff0000
               for p, w in ((hi, upper), (lo, lower))):
            raise ValueError('SDK storage reference differs from archive: ' + name)
        address = ((upper & 0xffff) << 16) + (lower & 0x7fff) - (lower & 0x8000)
        yield name, address - delta, hi, lo, delta


def storage_proofs(archives, sites):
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
        if len(witnesses) < 2:
            continue
        library, module, size = definitions[name][0]
        yield name, addr, size, dict(provider=f'{library}:{module}', symbol=name, consumers=witnesses)


def assemble_sdk(units, folder, targets):
    groups = defaultdict(list)
    for key, unit in enumerate(units):
        if unit.row.get('library'):
            groups[unit.row['library'], unit.row['module']].append((key, unit))
    archives, excluded, peers = {}, {}, {}
    sites = defaultdict(lambda: defaultdict(dict))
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
        if key != CDREAD_44:
            raw = b''.join(targets[u.bank, u.name] for u in group)
            for name, addr, hi, lo, delta in storage_references(obj, text, raw):
                sites[name][addr].setdefault(f'{library}:{module}', (hi, lo, delta))
        for index, unit in members:
            # Inventory cuts can share branches or fall through to a peer.
            # Retain the complete archive section or none of it.
            peers[index] = {i for i, _ in members}
            result = translate(obj, text, group, unit)
            if result is None:
                excluded[index] = 'unsupported SDK relocation'
                continue
            assemble_text(folder, index, unit, *result)
    primary = {p: mods for p, mods in archives.items() if p.parent == Path(os.environ['SF_PSYQ_LIB'])}
    return excluded, peers, list(storage_proofs(primary, sites))
