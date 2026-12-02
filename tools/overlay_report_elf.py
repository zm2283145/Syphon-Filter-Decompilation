"""Wrap authenticated overlay ranges in local section-relative report objects.

Payloads remain unchanged. Placeholder symbols describe measured ranges, not
recovered original functions or objects. Runtime addresses belong to the scope
manifest; objdiff requires section-relative symbols for correct data measures.
"""
import re
import struct
from pathlib import Path


def placeholder_name(bank, kind, index):
    if not isinstance(bank, str) or not re.fullmatch(r'[A-Z][A-Z0-9_]*', bank):
        raise ValueError('Invalid overlay bank identifier')
    if kind not in {'code', 'data', 'rodata'} or type(index) is not int or index < 0:
        raise ValueError('Invalid overlay range identity')
    return f'__unrecovered_{"code" if kind == "code" else "data"}_range_{bank}_{index}'


def write_scope_elf(path, segments, bank, range_indices=None):
    """Write (section_name, runtime_address, bytes, kind) ranges; no base C."""
    if not segments:
        raise ValueError('An empty scope cannot form a progress category')
    indices = list(range(len(segments))) if range_indices is None else range_indices
    if len(indices) != len(segments) or len(set(indices)) != len(indices):
        raise ValueError('Invalid or duplicate range indices')
    section_names = b'\0'
    name_offsets = {}
    for name in [s[0] for s in segments] + ['.symtab', '.strtab', '.shstrtab']:
        if (not isinstance(name, str) or not re.fullmatch(r'\.[A-Za-z0-9_.]+', name)
                or name in name_offsets):
            raise ValueError('Invalid or duplicate section name')
        name_offsets[name] = len(section_names)
        section_names += name.encode('ascii') + b'\0'
    claims, symbols, strings = [], bytes(16), b'\0'
    for number, ((name, address, content, kind), index) in enumerate(zip(segments, indices), 1):
        label = placeholder_name(bank, kind, index)
        if not isinstance(content, bytes) or not content:
            raise ValueError('Need a nonempty independently typed segment')
        if type(address) is not int or not 0x80010000 <= address < address + len(content) <= 0x80200000:
            raise ValueError('Segment outside supported PS1 RAM')
        if kind == 'code' and (address % 4 or len(content) % 4):
            raise ValueError('Code range must be word aligned')
        if any(address < end and start < address + len(content) for start, end in claims):
            raise ValueError('Overlapping ranges')
        claims.append((address, address + len(content)))
        symbols += struct.pack('<IIIBBH', len(strings), 0, len(content),
                               0x12 if kind == 'code' else 0x11, 0, number)
        strings += label.encode('ascii') + b'\0'
    payloads = [(name, data) for name, _, data, _ in segments]
    payloads += [('.symtab', symbols), ('.strtab', strings), ('.shstrtab', section_names)]
    data, offsets = bytearray(52), {}
    for name, content in payloads:
        while len(data) % 4:
            data.append(0)
        offsets[name] = len(data)
        data.extend(content)
    while len(data) % 4:
        data.append(0)
    shoff, sections = len(data), [bytes(40)]
    for name, _, content, kind in segments:
        flags = 6 if kind == 'code' else 2 if kind == 'rodata' else 3
        sections.append(struct.pack('<10I', name_offsets[name], 1, flags, 0,
                                    offsets[name], len(content), 0, 0,
                                    4 if kind == 'code' else 1, 0))
    count = len(segments)
    sections += [
        struct.pack('<10I', name_offsets['.symtab'], 2, 0, 0, offsets['.symtab'], len(symbols), count + 2, 1, 4, 16),
        struct.pack('<10I', name_offsets['.strtab'], 3, 0, 0, offsets['.strtab'], len(strings), 0, 0, 1, 0),
        struct.pack('<10I', name_offsets['.shstrtab'], 3, 0, 0, offsets['.shstrtab'], len(section_names), 0, 0, 1, 0),
    ]
    data.extend(b''.join(sections))
    data[:52] = b'\x7fELF\x01\x01\x01' + bytes(9) + struct.pack(
        '<HHIIIIIHHHHHH', 1, 8, 1, 0, 0, shoff, 0x1001,
        52, 0, 0, 40, len(sections), len(sections) - 1)
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
