"""Minimal ELF32 little-endian MIPS helpers for local matching artifacts.

Game bytes are accepted only as inputs and written to ignored local outputs.
No third-party ELF Python dependency is needed.
"""
import struct
from pathlib import Path


def read_elf(path):
    data = Path(path).read_bytes()
    if data[:6] != b'\x7fELF\x01\x01':
        raise ValueError('Expected ELF32 little-endian object')
    header = struct.unpack_from('<HHIIIIIHHHHHH', data, 16)
    if header[1] != 8:
        raise ValueError('Expected a MIPS ELF object')
    shoff, shsize, count, strings_index = header[5], header[10], header[11], header[12]
    sections = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shsize) for i in range(count)]

    def blob(section):
        return data[section[4]:section[4] + section[5]]

    def string(table, offset):
        return table[offset:table.find(b'\0', offset)].decode('utf-8')

    section_names = blob(sections[strings_index])
    result = []
    for section in sections:
        result.append(dict(name=string(section_names, section[0]), type=section[1], flags=section[2], address=section[3],
                           data=blob(section), size=section[5], link=section[6], alignment=section[8], entry_size=section[9]))
    symbols = []
    for section in result:
        if section['type'] != 2:
            continue
        strings = result[section['link']]['data']
        for offset in range(0, section['size'], section['entry_size']):
            name, value, size, info, other, index = struct.unpack_from('<IIIBBH', section['data'], offset)
            symbols.append(dict(name=string(strings, name), value=value, size=size, type=info & 15, binding=info >> 4, section=index))
    return dict(type=header[0], sections=result, symbols=symbols)


def function_bytes(path, name):
    elf = read_elf(path)
    matches = [s for s in elf['symbols'] if s['name'] == name and s['type'] == 2]
    if len(matches) != 1:
        raise ValueError(f'Expected one ELF function {name}')
    symbol = matches[0]
    if not 0 < symbol['section'] < len(elf['sections']):
        raise ValueError(f'{name}: function must belong to a code section, not an absolute/undefined symbol')
    section = elf['sections'][symbol['section']]
    offset = symbol['value'] - section['address'] if elf['type'] == 2 else symbol['value']
    if not section['flags'] & 4 or offset < 0 or symbol['size'] <= 0 or offset + symbol['size'] > section['size']:
        raise ValueError(f'{name}: function bytes lie outside its code section')
    return section['data'][offset:offset + symbol['size']]


def write_text_elf(path, code, address, function=None, functions=None):
    """Wrap local code with one function or multiple (name, offset, size) entries."""
    if function is not None and functions is not None:
        raise ValueError('Choose one function or a symbol inventory')
    entries = [(function, 0, len(code))] if function else (functions or [])
    names = b'\0.text\0.symtab\0.strtab\0.shstrtab\0'
    strings = b'\0'
    symbols = bytes(16) + struct.pack('<IIIBBH', 0, address, 0, 3, 0, 1)
    seen, previous_end = set(), 0
    for name, offset, size in entries:
        if name in seen or offset < previous_end or size <= 0 or offset + size > len(code):
            raise ValueError('Duplicate, overlapping or out-of-range ELF symbols')
        symbols += struct.pack('<IIIBBH', len(strings), address + offset, size, 0x12, 0, 1)
        strings += name.encode('ascii') + b'\0'
        seen.add(name)
        previous_end = offset + size
    payloads = [bytes(), code, symbols, strings, names]
    offsets, data = [0], bytearray(bytes(52))
    for payload in payloads[1:]:
        while len(data) % 4:
            data.append(0)
        offsets.append(len(data))
        data.extend(payload)
    while len(data) % 4:
        data.append(0)
    shoff = len(data)
    sections = [bytes(40),
                struct.pack('<10I', 1, 1, 6, address, offsets[1], len(code), 0, 0, 4, 0),
                struct.pack('<10I', 7, 2, 0, 0, offsets[2], len(symbols), 3, 2, 4, 16),
                struct.pack('<10I', 15, 3, 0, 0, offsets[3], len(strings), 0, 0, 1, 0),
                struct.pack('<10I', 23, 3, 0, 0, offsets[4], len(names), 0, 0, 1, 0)]
    data.extend(b''.join(sections))
    ident = b'\x7fELF\x01\x01\x01' + bytes(9)
    data[:52] = ident + struct.pack('<HHIIIIIHHHHHH', 2, 8, 1, address, 0, shoff, 0x1001, 52, 0, 0, 40, 5, 4)
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_bytes(data)
