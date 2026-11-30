"""Export the prototype's linker map and validate it against extracted binaries.

Usage: python tools/analyze_prototype_map.py analysis/prototype-1998-11-11
Capstone is optional and used only for annotated disassembly snippets.
"""
import argparse
import collections
import csv
import hashlib
import json
import posixpath
import re
import struct
from pathlib import Path


def csv_write(path, rows, fields):
    with path.open('w', newline='', encoding='utf-8') as f:
        writer = csv.DictWriter(f, fieldnames=fields, extrasaction='ignore')
        writer.writeheader()
        writer.writerows(rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('analysis', type=Path)
    args = ap.parse_args()
    out = args.analysis
    extracted = out / 'extracted'
    map_path = extracted / 'SIPHON.MAP'
    text = map_path.read_text(encoding='ascii')
    alpha, by_addr = text.split('Address  Names in address order')
    symbol_re = re.compile(r'^\s*([0-9A-F]{8})\s+(\S+)\s*$', re.M)
    symbols = symbol_re.findall(alpha)
    address_symbols = symbol_re.findall(by_addr)
    if len(symbols) != len(set(symbols)) or collections.Counter(symbols) != collections.Counter(address_symbols):
        raise ValueError('Map symbol listings disagree or contain duplicates')
    section_re = re.compile(r'^\s*([0-9A-F]{8})\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s+(\S+)\s+(\S+)\s*$', re.M)
    sections = []
    for start, stop, length, obj, group, name in section_re.findall(alpha):
        start, stop, length, obj = [int(v, 16) for v in [start, stop, length, obj]]
        if stop - start + 1 != length:
            raise ValueError(f'Section range mismatch: {name}')
        sections.append(dict(start=start, stop=stop, length=length, object_address=obj, group=group, name=name))
    exe = (extracted / 'SCUS_942.40').read_bytes()
    load, payload_size = struct.unpack_from('<II', exe, 0x18)
    entry = struct.unpack_from('<I', exe, 0x10)[0]
    names = {name: int(addr, 16) for addr, name in symbols}
    if names['__SN_ENTRY_POINT'] != entry:
        raise ValueError('Map entry symbol does not match PS-X EXE entry PC')
    text_sec = next(s for s in sections if s['name'] == '.text')
    if names['main'] != text_sec['start']:
        raise ValueError('main does not begin mapped core .text')
    # Validate direct JAL destinations in the first 56 bytes of main.
    main_offset = names['main'] - load + 2048
    calls = []
    for pos in range(main_offset, main_offset + 56, 4):
        word = struct.unpack_from('<I', exe, pos)[0]
        if word >> 26 == 3:
            pc = load + pos - 2048
            target = ((pc + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
            calls.append(dict(callsite=f'0x{pc:08X}', target=f'0x{target:08X}',
                              symbol=[n for a, n in symbols if int(a, 16) == target]))
    if names['MainLoop'] not in [int(c['target'], 16) for c in calls]:
        raise ValueError('main does not call mapped MainLoop')
    overlay_checks = []
    for path in sorted((extracted / 'BIN').glob('*.OVL')):
        group = path.stem.lower()
        parts = [s for s in sections if s['group'] == group]
        if not parts:
            raise ValueError(f'No map sections for {path.name}')
        base, end = min(s['start'] for s in parts), max(s['stop'] for s in parts) + 1
        data = path.read_bytes()
        if len(data) != end - base:
            raise ValueError(f'{path.name} length does not match map group')
        embedded = exe[base - load + 2048:end - load + 2048]
        overlay_checks.append(dict(path='BIN/' + path.name, group=group, load_address=f'0x{base:08X}',
                                   end_exclusive=f'0x{end:08X}', size=len(data), map_size=end - base,
                                   size_matches=True, first_word=struct.unpack_from('<I', data)[0],
                                   matches_initial_exe_bytes=embedded == data,
                                   sha256=hashlib.sha256(data).hexdigest()))
    table, core, core_text = [], [], []
    for addr, name in sorted(symbols, key=lambda x: (int(x[0], 16), x[1])):
        address = int(addr, 16)
        matches = [s for s in sections if s['start'] <= address <= s['stop']]
        groups = sorted({s['group'] for s in matches})
        row = dict(address=f'0x{address:08X}', name=name,
                   candidate_groups=';'.join(groups), candidate_sections=';'.join(s['name'] for s in matches),
                   attribution='overlapping_sections' if len(groups) > 1 else 'single_group' if groups else 'absolute_or_boundary')
        table.append(row)
        if matches and all(s['group'] in ('text', 'bss') for s in matches):
            core.append(row)
            if text_sec['start'] <= address <= text_sec['stop'] and not name.startswith('_'):
                core_text.append(row)
    csv_write(out / 'symbols.csv', table, ['address', 'name', 'candidate_groups', 'candidate_sections', 'attribution'])
    csv_write(out / 'core_text_symbols.csv', core_text, ['address', 'name'])
    # Simple address/name pairs. Core only: overlay addresses are reused by different binaries.
    (out / 'core_symbols.sym').write_text(''.join(f'{r["address"][2:]} {r["name"]}\n' for r in core), encoding='ascii')
    csv_write(out / 'sections.csv', [dict(s, start=f'0x{s["start"]:08X}', stop=f'0x{s["stop"]:08X}', object_address=f'0x{s["object_address"]:08X}') for s in sections],
              ['start', 'stop', 'length', 'object_address', 'group', 'name'])
    sources, interesting = [], []
    for path in [extracted / 'SCUS_942.40', *sorted((extracted / 'BIN').glob('*.OVL'))]:
        base = load if path.name == 'SCUS_942.40' else int(next(o['load_address'] for o in overlay_checks if o['path'] == 'BIN/' + path.name), 16)
        header_size = 2048 if path.name == 'SCUS_942.40' else 0
        string_rows = []
        for m in re.finditer(rb'[\x20-\x7e\t]{5,}', path.read_bytes()):
            value = m.group().decode('ascii')
            row = dict(binary=path.relative_to(extracted).as_posix(), file_offset=f'0x{m.start():X}',
                       address=f'0x{base + m.start() - header_size:08X}' if m.start() >= header_size else '', text=value)
            string_rows.append(row)
            if re.fullmatch(r'(?:s/|bin/)[\w./\\-]+\.(?:c|h)', value):
                sources.append(dict(row, normalized_path=posixpath.normpath(value.replace('\\', '/'))))
            if re.search(r'(?i)cheat|poly debug|debug display|assertion failed', value):
                interesting.append(row)
        if path.suffix == '.OVL':
            csv_write(out / 'strings' / (path.relative_to(extracted).as_posix().replace('/', '__') + '.csv'), string_rows,
                      ['binary', 'file_offset', 'address', 'text'])
    csv_write(out / 'source_paths.csv', sources, ['binary', 'file_offset', 'address', 'text', 'normalized_path'])
    normalized = sorted({r['normalized_path'] for r in sources})
    (out / 'source_tree.txt').write_text('Confirmed relative paths embedded in prototype binaries. Source contents were not recovered.\n\n' + '\n'.join(normalized) + '\n', encoding='utf-8')
    snippets = []
    try:
        from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
        md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
        for name, length in [('__SN_ENTRY_POINT', 168), ('main', 56), ('MainLoop', 64), ('EGSDebugInit', 12), ('EGSDebugPrinter', 72), ('EGSDebugAssert', 144), ('NPCDebugGetNoDamageFlag', 12), ('debug', 8)]:
            address = names[name]
            offset = address - load + 2048
            snippets.append(f'\n{name} @ 0x{address:08X}')
            for ins in md.disasm(exe[offset:offset + length], address):
                snippets.append(f'  {ins.address:08X}  {ins.bytes.hex():8}  {ins.mnemonic:10} {ins.op_str}')
        (out / 'validated_code_snippets.txt').write_text('\n'.join(snippets) + '\n', encoding='utf-8')
    except ImportError:
        pass
    menu = (extracted / 'BIN/MENU.OVL').read_bytes()
    menu_base = int(next(o['load_address'] for o in overlay_checks if o['group'] == 'menu'), 16)
    for row in interesting:
        if row['binary'] == 'BIN/MENU.OVL':
            pointer = struct.pack('<I', int(row['address'], 16))
            offsets = [i for i in range(0, len(menu) - 3, 4) if menu[i:i + 4] == pointer]
            row['aligned_pointer_references_in_same_overlay'] = [f'0x{menu_base + i:08X}' for i in offsets]
    result = dict(map_sha256=hashlib.sha256(map_path.read_bytes()).hexdigest(), unique_symbol_count=len(symbols),
                  alphabetical_listing_count=len(symbols), address_listing_count=len(address_symbols), listings_match=True,
                  section_count=len(sections), core_symbol_count=len(core), core_text_non_linker_symbol_count=len(core_text),
                  overlapping_group_symbol_count=sum(r['attribution'] == 'overlapping_sections' for r in table),
                  entry_symbol_matches_header=True, entry_pc=f'0x{entry:08X}', main_calls=calls,
                  overlays=overlay_checks, unique_source_path_count=len(normalized), source_paths=normalized,
                  interesting_strings=interesting,
                  cautions=['Map includes linker-generated labels, absolute constants, SDK functions and globals; not all entries are game functions.',
                            'Overlay attribution candidates are based only on section ranges. Shared addresses do not establish binary ownership.',
                            'Paths are retained strings, not original source contents. Exact function-to-file ownership is not present in the flat symbol listings.',
                            'Debug menu text and pointer references are static evidence; runtime reachability has not been tested.'])
    (out / 'map_validation.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in result.items() if k not in ('overlays', 'source_paths', 'cautions')}, indent=2))


if __name__ == '__main__':
    main()
