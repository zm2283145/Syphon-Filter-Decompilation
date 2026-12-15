"""Joint US retail link. Run with python3 tools/native_link.py in the matching Linux environment.

Rebuild from source, then link MAIN and each resident bank separately. The
isolated links are not inputs. Only providers surviving transitive closure
and the final ELF comparison appear in local/build/ps1/joint/report.json.
"""
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
import re
import struct
import subprocess

from elf32 import read_elf
from main_data import extract, load_main_data
import matching
from overlay_data import load_overlay_data
from overlay_matching import load_matching
from overlay_scopes import integer, load_scopes


@dataclass
class Unit:
    bank: str
    row: dict
    path: Path
    code: bool
    bindings: dict

    @property
    def start(self):
        return integer(self.row['address'])

    @property
    def size(self):
        return integer(self.row['size'])

    @property
    def name(self):
        return self.row['name']


def inventory(config, build):
    image = (matching.ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40').read_bytes()
    if matching.sha(image) != config['original_executable_sha256']:
        raise ValueError('US executable fingerprint mismatch')
    scopes = load_scopes(config, authenticate=True)
    data = load_main_data(config, image=image)
    overlays = load_overlay_data(config, scopes, authenticate=True)
    originals = {s['id']: (integer(s['load_address']), (matching.ROOT / s['input']).read_bytes())
                 for s in scopes}
    bindings = {r['name']: integer(r['address']) for key in ('functions', 'global_symbols', 'external_functions')
                for r in config.get(key, [])}
    units = [Unit('MAIN', f, build / f['name'] / 'function.o', True, bindings) for f in config['functions']]
    for bank in load_matching(config, authenticate=True):
        for f in bank['functions']:
            path = build / 'overlay-matching' / bank['id'] / f['name'] / 'native/function.o'
            refs = {r['name']: integer(r['address']) if not r.get('bank') else None
                    for key in ('global_symbols', 'external_functions') for r in f.get(key, [])}
            units.append(Unit(bank['id'], f, path, True, refs))
    for folder, spec in [('main_data', data), ('overlay_data', overlays)]:
        for row in spec['objects']:
            refs = {name: integer(addr) for name, addr in row.get('symbols', {}).items()}
            path = build / folder / Path(row['source_path']).stem / 'data.s'
            units.append(Unit(row.get('bank', 'MAIN'), row, path, False, refs))
    targets = {}
    for unit in units:
        if unit.bank == 'MAIN':
            raw = extract(image, unit.start, unit.size)
        else:
            base, bank = originals[unit.bank]
            offset = unit.start - base
            raw = bank[offset:offset + unit.size]
        if len(raw) != unit.size or matching.sha(raw) != unit.row['target_sha256']:
            raise ValueError('Retail span mismatch: ' + unit.name)
        targets[unit.bank, unit.name] = raw
    return units, targets, scopes


def assemble_data(units, folder):
    """Separate cc1 label blocks so an unresolved table cannot hide its neighbors."""
    groups = defaultdict(dict)
    for key, unit in enumerate(units):
        if not unit.code:
            groups[unit.path][unit.name] = key
    for path, names in groups.items():
        text = path.read_text()
        blocks = re.split(r'(?m)^\s*\.globl\s+(\w+)\s*$', text)[1:]
        if len(blocks) != 2 * len(names) or set(blocks[::2]) != names.keys():
            raise ValueError('Unexpected compiler data labels: ' + str(path))
        for name, body in zip(blocks[::2], blocks[1::2]):
            key = names[name]
            unit = units[key]
            label = name + ':'
            if body.count(label) != 1:
                raise ValueError('Missing compiler label: ' + name)
            unit.path = folder / f'{key}.o'
            asm = f'.data\n.globl {name}\n' + body[body.index(label):]
            subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', unit.path],
                           input=asm.encode(), check=True)


def inspect(unit, output):
    """Keep original relocations; remove only assembler tail alignment from private copies."""
    elf = read_elf(unit.path)
    if elf['type'] != 1:
        raise ValueError('Expected relocatable input: ' + unit.name)
    sections = elf['sections']
    allocated = [(i, s) for i, s in enumerate(sections) if s['flags'] & 2 and s['size']
                 and s['name'] not in ('.reginfo', '.MIPS.abiflags')]
    if len(allocated) != 1:
        return 'multiple or missing sections'
    index, section = allocated[0]
    if section['type'] != 1 or section['name'] not in (('.text',) if unit.code else ('.data', '.sdata', '.rdata', '.rodata')):
        return 'unsupported storage'
    content = section['data']
    if not unit.size <= len(content) < unit.size + 16 or any(content[unit.size:]) or (
            not unit.code and len(content) != unit.size):
        return 'extent mismatch'
    labels = {s['name']: s for s in elf['symbols'] if s['section'] == index and s['binding'] == 1}
    symbol = labels.get(unit.name)
    if (not symbol or symbol['value'] or (unit.code and (symbol['type'] != 2 or symbol['size'] != unit.size))):
        return 'provider label mismatch'
    imports, relocated = set(), set()
    for rel in sections:
        if rel['type'] not in (4, 9) or rel['name'] == '.rel.pdr':
            continue
        if rel['name'] != '.rel' + section['name'] or rel['type'] != 9:
            return 'unsupported relocation section'
        for offset, info in struct.iter_unpack('<II', rel['data']):
            symbol = elf['symbols'][info >> 8]
            kind = info & 255
            if offset + 4 > unit.size or offset % 4 or kind not in ((4, 5, 6, 7) if unit.code else (2,)):
                return 'unsupported relocation'
            relocated.add(offset)
            word = struct.unpack_from('<I', content, offset)[0]
            if kind == 4:
                addend = (word & 0x3ffffff) << 2
            elif kind == 2:
                addend = word
            else:
                addend = struct.unpack_from('<h', content, offset)[0] << (16 if kind == 5 else 0)
            if not symbol['section']:
                imports.add((symbol['name'], kind, addend))
            elif symbol['section'] != index or not 0 <= symbol['value'] + addend < unit.size:
                return 'nonresident relocation'
    # A fixed RAM literal is not a dependency satisfied by the linker.
    for offset in range(0, unit.size - 3, 4):
        if offset in relocated:
            continue
        word = struct.unpack_from('<I', content, offset)[0]
        if unit.code:
            opcode = word >> 26
            if (opcode in (2, 3) or (opcode == 15 and 0x8000 <= word & 0xffff <= 0x8020)
                    or ((opcode >= 32 or opcode in (8, 9, 13)) and (word >> 21) & 31 == 28)):
                return 'fixed address instruction'
        elif 0x80000000 <= word < 0x80200000:
            return 'possible fixed data pointer'
    obj = bytearray(unit.path.read_bytes())
    shoff = struct.unpack_from('<I', obj, 32)[0]
    stride = struct.unpack_from('<H', obj, 46)[0]
    struct.pack_into('<I', obj, shoff + index * stride + 20, unit.size)
    output.write_bytes(obj)
    return imports


def close(units, imports):
    """Resolve aliases only inside an actual input span, then prune missing providers to a fixed point."""
    labels = {}
    spans = []
    for key, unit in units.items():
        if unit.name in labels:
            raise ValueError('Duplicate provider: ' + unit.name)
        labels[unit.name] = (key, unit.start)
        spans.append((unit.start, unit.start + unit.size, key))
    spans.sort()
    if any(a[1] > b[0] for a, b in zip(spans, spans[1:])):
        raise ValueError('Overlapping providers')
    edges, missing, aliases = defaultdict(set), {}, {}
    for key, unit in units.items():
        for name, kind, addend in sorted(imports[key]):
            address = unit.bindings.get(name)
            if address is None and name in unit.bindings:
                missing[key] = name
                continue
            if name in labels:
                owner, value = labels[name]
                if address is not None and address != value:
                    missing[key] = name
                    continue
            else:
                owner = next((k for lo, hi, k in spans if address is not None and lo <= address < hi), None)
                if owner is None:
                    missing[key] = name
                    continue
                if aliases.setdefault(name, (owner, address)) != (owner, address):
                    raise ValueError('Conflicting alias: ' + name)
                value = address
            provider = units[owner]
            if (not provider.start <= value + addend < provider.start + provider.size
                    or (kind == 4 and (not provider.code or value + addend != provider.start))):
                missing[key] = name
                continue
            edges[key].add(owner)
    active = set(units) - missing.keys()
    while True:
        lost = {k for k in active if not edges[k] <= active}
        if not lost:
            break
        for key in lost:
            missing[key] = units[min(edges[key] - active)].name
        active -= lost
    used = {name for k in active for name, _, _ in imports[k]}
    return sorted(active), {n: v for n, v in aliases.items() if n in used}, missing


def check_map(text, units, keys):
    """Cross-check the actual GNU ld input contributions, independent of output labels."""
    entries = re.findall(r'^ +\.(text|data)\s+(0x\w+)\s+(0x\w+)\s+(\d+)\.o$', text, re.M)
    actual = sorted((int(key), kind, int(addr, 16), int(size, 16))
                    for kind, addr, size, key in entries if int(size, 16))
    expected = sorted((key, 'text' if units[key].code else 'data', units[key].start, units[key].size)
                      for key in keys)
    if actual != expected:
        raise ValueError('Link map provider or extent mismatch')


def link(folder, bank, units, imports, targets, gp):
    keys, aliases, missing = close(units, imports)
    if len(keys) < 2:
        raise ValueError('No joint link for ' + bank)
    lines = [f'_gp = {gp};', 'SECTIONS {']
    assignments = defaultdict(list)
    for name, (key, address) in aliases.items():
        assignments[key].append(f'{name} = . + {address - units[key].start};')
    for key in sorted(keys, key=lambda k: units[k].start):
        u = units[key]
        lines.append(f'.u{key} {u.start:#x} : SUBALIGN(1) {{ {" ".join(assignments[key])} '
                     f'{key}.o(.text .data .sdata .rodata .rdata) }}')
    lines.append('/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .gnu.attributes) } }')
    (folder / (bank + '.ld')).write_text('\n'.join(lines) + '\n')
    subprocess.run(['mipsel-linux-gnu-ld', '--no-undefined', '-T', bank + '.ld', '-Map', bank + '.map',
                    '-o', bank + '.elf', *(f'{k}.o' for k in keys)], cwd=folder, check=True)
    check_map((folder / (bank + '.map')).read_text(), units, keys)
    elf = read_elf(folder / (bank + '.elf'))
    sections = {s['name']: (i, s) for i, s in enumerate(elf['sections']) if s['flags'] & 2 and s['size']}
    if (elf['type'] != 2 or set(sections) != {f'.u{k}' for k in keys}
            or any(s['name'] and not s['section'] for s in elf['symbols'])):
        raise ValueError('Unexpected output sections: ' + bank)
    labels = {s['name']: s for s in elf['symbols'] if s['binding']}
    for name, (owner, value) in aliases.items():
        if labels[name]['section'] != sections[f'.u{owner}'][0] or labels[name]['value'] != value:
            raise ValueError('Alias not backed by its provider: ' + name)
    for key in keys:
        u = units[key]
        index, section = sections[f'.u{key}']
        if (section['type'] != 1 or section['address'] != u.start or section['size'] != u.size
                or section['data'] != targets[u.bank, u.name]):
            raise ValueError('Joint retail mismatch: ' + u.name)
        symbol = labels[u.name]
        if symbol['section'] != index or symbol['value'] != u.start:
            raise ValueError('Wrong linked provider: ' + u.name)
    return keys, missing


def joint_link(config, build, units, targets, scopes):
    folder = build / 'joint'
    folder.mkdir(exist_ok=True)
    assemble_data(units, folder)
    imports, excluded, report = {}, {}, {}
    for key, unit in enumerate(units):
        result = inspect(unit, folder / f'{key}.o')
        if isinstance(result, str):
            excluded[key] = result
        else:
            imports[key] = result
    main = []
    for bank in ['MAIN', *(s['id'] for s in scopes)]:
        own = [k for k in imports if units[k].bank == bank]
        keys, missing = link(folder, bank, {k: units[k] for k in main + own}, imports, targets,
                             config['global_pointer'])
        if bank == 'MAIN':
            main = keys
        selected = [units[k] for k in keys if units[k].bank == bank]
        excluded.update({k: 'missing provider: ' + n for k, n in missing.items()})
        totals = dict(functions=sum(u.code for u in selected), code=sum(u.size for u in selected if u.code),
                      data=sum(u.size for u in selected if not u.code))
        print(bank, totals)
        report[bank] = dict(**totals, providers=[dict(name=units[k].name, address=hex(units[k].start),
                                                    size=units[k].size, object=f'{k}.o',
                                                    kind='assembly' if units[k].row.get('asm_source') else
                                                    'code' if units[k].code else 'data')
                                                for k in keys if units[k].bank == bank],
                            excluded={units[k].name: v for k, v in excluded.items() if units[k].bank == bank})
    matching.write_json(folder / 'report.json', report)


if __name__ == '__main__':
    config = matching.load_config(matching.ROOT / 'config/ps1_matching.json')
    build = matching.build_directory(config)
    inputs = inventory(config, build)
    matching.compile_slots(config, use_cache=False)
    joint_link(config, build, *inputs)
