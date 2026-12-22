"""Link a whole regional release: MAIN and its overlays, from compiled and library objects only.

Every matched routine and data object is an input section. Each symbol that an input refers to is defined inside the
input section that holds it, so the linker resolves every address between inputs; no input takes an address as a
number. Overlays share load addresses, so their symbols carry the bank's name and the sections may overlap.

Inputs, all rebuilt locally by the matching tools before this runs:
  C and hand-written assembly  the function.o files of match_regional.py and of the overlay rebuild
  PsyQ library code            the SDK archives; relocations are taken from the archive
  data                         data_report.compile_source on the matched data lists
  library data                 16 bytes that Japan's LIBCARD END module keeps after its code (movie_sdk.py names them)
  cleared memory               storage for the variables that the matched code names, without contents

The result is compared with the original byte by byte. An input whose references cannot all be resolved to another
input is left out and listed, and so is every input that needs it.
"""
import argparse
import bisect
from collections import defaultdict
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / d) for d in ('tools', 'regional/tools', 'regional/overlays', 'regional/data')]
import data_report
import movie_sdk
import psyq_lib
import regional_lib as rl
import reporting
import sdk_functions as sf
from elf32 import read_elf

H = lambda v: v if isinstance(v, int) else int(v, 16)
sha = lambda b: hashlib.sha256(b).hexdigest()
HI, LO, GP, J, WORD = 5, 6, 7, 4, 2
PSYQ = {0x4A: J, 0x52: HI, 0x54: LO, 0x10: WORD}


class Input:
    def __init__(self, bank, name, kind, address, data, size=None):
        self.bank, self.name, self.kind, self.address = bank, name, kind, address
        self.data = bytearray(data) if data is not None else None  # None: cleared memory
        self.size = len(data) if data is not None else size
        self.refs = []      # (offset, relocation type, value of the symbol, bank hint)
        self.labels = {0}   # offsets that something refers to
        self.exports = {}   # {offset: name} that a library archive exports

    @property
    def key(self):
        return f'{self.bank}.{self.name}'


def object_input(bank, row, path, kind, bindings, slots):
    """Text of one compiled routine. Section symbols stand for the routine and its own read-only data."""
    elf = read_elf(path)
    name, address, size = row['name'], H(row['address']), row['size']
    text = next(s for s in elf['sections'] if s['name'] == '.text')
    if any(s['size'] for s in elf['sections'] if s['name'] in ('.data', '.sdata', '.bss', '.sbss')) or any(text['data'][size:]):
        raise ValueError('Routine object holds more than its code: ' + name)
    item = Input(bank, name, kind, address, text['data'][:size])
    readonly = [s['name'] for s in elf['sections'] if s['name'].startswith(('.rodata', '.rdata')) and s['size']]
    if len(readonly) != len(slots):
        raise ValueError('Routine and ledger differ in read-only data: ' + name)
    own = dict(zip(sorted(readonly), slots))
    for s in elf['sections']:
        if s['name'] != '.rel.text':
            continue
        for at, info in struct.iter_unpack('<II', s['data']):
            symbol = elf['symbols'][info >> 8]
            label = symbol['name'] or elf['sections'][symbol['section']]['name']
            if at >= size:
                raise ValueError('Relocation after the end of ' + name)
            if label == '.text' or label == name:
                value = address
            elif label in own:
                value = own[label]
            elif symbol['section'] and symbol['section'] < 0xFF00:
                value = address + symbol['value'] if elf['sections'][symbol['section']] is text else own[elf['sections'][symbol['section']]['name']] + symbol['value']
            else:
                value = bindings[label]
            item.refs.append((at, info & 255, value, label))
    return item


def slots_of(row):
    return [H(s['address']) for s in row.get('rodata_slots') or ([row['rodata']] if 'rodata' in row else [])]


def library_input(bank, name, address, data, patches, start, image, load, kind='sdk'):
    """Library text [start, start + len(data)) of a module; the archive says where addresses go."""
    item = Input(bank, name, kind, address, data)
    item.terms = []
    at = lambda q: image[q - load:q - load + 4]
    word = lambda q: struct.unpack('<I', at(q))[0]
    fields = sorted((o - start, PSYQ[k], e) for o, k, e in patches if start <= o < start + len(data))
    highs = defaultdict(list)
    for o, k, e in fields:
        if k == LO:
            highs[repr(e)].append((o, word(address + o) & 0xFFFF))
    for o, k, e in fields:
        raw = word(address + o)
        if k == J:
            value = (address + o + 4) & 0xF0000000 | (raw & 0x3FFFFFF) << 2
            keep = 0xFC000000
        elif k == WORD:
            value, keep = raw, 0
        else:
            low = (raw & 0xFFFF) if k == LO else next((v for q, v in highs[repr(e)]), None)
            high = next((word(address + q) & 0xFFFF for q, t, x in fields if t == HI and repr(x) == repr(e)), None)
            if low is None or high is None:
                raise ValueError(f'{name}: half an address at +{o:#x}')
            value, keep = (high << 16) + (low - 0x10000 if low & 0x8000 else low) & 0xffffffff, 0xFFFF0000
        struct.pack_into('<I', item.data, o, struct.unpack_from('<I', item.data, o)[0] & keep)
        if e[0] == ('op', 0x2E):  # variable - constant: refer to the variable and keep the constant in the instruction
            if k not in (HI, LO) or e[1][0] != 'const' or not 0 < e[1][1] < 0x8000:
                raise ValueError(f'{name}: unsupported library expression at +{o:#x}')
            value = (value + e[1][1]) & 0xffffffff
            if k == LO:
                item.data[o:o + 2] = struct.pack('<H', -e[1][1] & 0xFFFF)
            e = e[2]
        item.refs.append((o, k, value, None))
        item.terms.append((e, value))
    return item


def library_storage(modules, archive=()):
    """Cleared memory that the archive itself defines: .bss sections and common variables, with the archive's sizes.

    modules is [(object, linked inputs)]; archive holds the other objects, of which only variables that the linked
    code names are taken (libsnd keeps some in a module without code). An address is what the linked references to the variable have."""
    sizes, values, blocks = {}, {}, {}
    for obj, inputs in modules:
        names = {n: x[0] for n, x in obj.xdefs.items()} | dict(obj.xrefs)
        for n, size in obj.common_sizes.items():
            sizes[names[n]] = max(size, sizes.get(names[n], 0))
        for item in inputs:
            for expr, value in item.terms:
                base = expr
                while base[0] == ('op', 0x2C):
                    left, right = base[1], base[2]
                    constant, base = (left, right) if left[0] == 'const' else (right, left)
                    if constant[0] != 'const':
                        raise ValueError('Unsupported library expression: ' + str(expr))
                    value = (value - constant[1]) & 0xffffffff
                if base[0] == 'secbase' and obj.sections[base[1]].bss:
                    section = obj.sections[base[1]]
                    if blocks.setdefault((id(obj), base[1]), (value, section.bss)) != (value, section.bss):
                        raise ValueError('Two addresses for one library section')
                elif base[0] == 'sym':
                    if values.setdefault(names[base[1]], value) != value:
                        raise ValueError('Two addresses for ' + names[base[1]])
    used = {id(obj) for obj, _ in modules}
    for obj in archive:
        for n, size in obj.common_sizes.items():
            name = obj.xdefs[n][0]
            if id(obj) not in used and name in values and name not in sizes:
                sizes[name] = size
    for obj, _ in modules:  # a variable inside a .bss section places the section
        for name, sid, offset in obj.xdefs.values():
            if offset is not None and obj.sections[sid].bss and name in values:
                block = values[name] - offset, obj.sections[sid].bss
                if blocks.setdefault((id(obj), sid), block) != block:
                    raise ValueError('Two addresses for the section of ' + name)
    found = set(blocks.values()) | {(values[n], s) for n, s in sizes.items() if n in values}
    return sorted(found)


def sdk_inputs(version, ledger, image, lib_dir):
    archives, modules = {}, {}
    rows = rl.sdk_functions(version, ledger)
    parts = {q['name']: q for q in rows}
    for row in rows:
        key = row['library'], row['module']
        folder = lib_dir
        if key == sf.CDREAD_44:
            folder = Path(os.environ.get('SF_PSYQ_LIB_44', lib_dir.parent.parent / '4.4/LIB'))
        if (folder, key[0]) not in archives:
            archives[folder, key[0]] = {m.name: m.obj for m in psyq_lib.parse_lib((folder / key[0]).read_bytes())}
        obj = archives[folder, key[0]][key[1]]
        text = next(s for s in obj.sections.values() if s.name == '.text' and s.data)
        names = [(n, o) for n, sid, o in list(obj.xdefs.values()) + obj.locals if sid == text.id]
        start = row['section_offset'] if 'section_offset' in row else next(o for n, o in names if n == row['symbol'])
        item = library_input('MAIN', row['name'], H(row['address']), text.data[start:start + row['size']], text.patches, start,
                             image[0x800:], 0x80010000)
        modules.setdefault((folder, key), (obj, []))[1].append(item)
    return [i for _, group in modules.values() for i in group], library_storage(
        list(modules.values()), [o for group in archives.values() for o in group.values()])


def data_inputs(bank, version, objects, build, overlay):
    """Matched data objects. A switch table comes from its routine's object file, as compiled."""
    compiled = {}
    for source in sorted({o['source_path'] for o in objects if 'function' not in o}):
        for name, row in data_report.compile_source(version, source, build, overlay).items():
            compiled[source, name] = row
    for o in objects:
        address = H(o['address'])
        if 'function' in o:
            yield o, None
            continue
        _, text, fields, _ = compiled[o['source_path'], o['name']]
        item = Input(bank, o['name'], 'data', address, text[:o['size']])
        item.refs = [(at, WORD, H(o['symbols'][name]), name) for at, name, _ in fields if at < o['size']]
        yield o, item


def table_input(bank, o, path, owner):
    """The read-only section of a routine's object file, which holds the switch table o."""
    elf = read_elf(path)
    sections = [s for s in elf['sections'] if s['name'].startswith(('.rodata', '.rdata')) and len(s['data']) >= o['size']]
    if len(sections) != 1:
        raise ValueError('No single table section for ' + o['name'])
    item = Input(bank, o['name'], 'data', H(o['address']), sections[0]['data'][:o['size']])
    for s in elf['sections']:
        if s['name'] == '.rel' + sections[0]['name']:
            for at, info in struct.iter_unpack('<II', s['data']):
                symbol = elf['symbols'][info >> 8]
                label = symbol['name'] or elf['sections'][symbol['section']]['name']
                if label not in ('.text', o['function']) or info & 255 != WORD:
                    raise ValueError('A switch table names something else: ' + o['name'])
                item.refs.append((at, WORD, owner, label))
    return item


class Map:
    """Inputs of one bank by address."""

    def __init__(self, items):
        self.items = sorted(items, key=lambda i: i.address)
        self.starts = [i.address for i in self.items]
        for a, b in zip(self.items, self.items[1:]):
            if a.address + a.size > b.address:
                raise ValueError(f'Inputs overlap: {a.key} {b.key}')

    def holding(self, value):
        i = bisect.bisect_right(self.starts, value) - 1
        return self.items[i] if i >= 0 and value < self.starts[i] + self.items[i].size else None


def storage(bank, views, low, high, taken):
    """Cleared memory: one block for each group of overlapping variables that the matched code names."""
    blocks = []
    for address, size in sorted(set(views)):
        if not low <= address < high or taken.holding(address):
            continue
        if blocks and address < blocks[-1][1]:
            blocks[-1][1] = max(blocks[-1][1], address + size)
        else:
            blocks.append([address, address + size])
    return [Input(bank, f'storage_{a:08X}', 'storage', a, None, min(b, high) - a) for a, b in blocks]


def write_object(path, items, targets):
    """One relocatable file with a section for every input and a symbol for every referred place."""
    names, name_at = bytearray(b'\0'), {}

    def string(s):
        if s not in name_at:
            name_at[s] = len(names)
            names.extend(s.encode() + b'\0')
        return name_at[s]
    symbols, index, headers, blobs = [bytes(16)], {}, [], []
    for n, item in enumerate(items, 1):
        for offset in sorted(item.labels):
            label = f'{item.key}+{offset:x}' if offset else item.key
            index[label] = len(symbols)
            symbols.append(struct.pack('<IIIBBH', string(label), offset, 0, 0x10, 0, n))
    outside = {t for item in items for t in targets[item.key] if t not in index}
    for label in sorted(outside):
        index[label] = len(symbols)
        symbols.append(struct.pack('<IIIBBH', string(label), 0, 0, 0x10, 0, 0))
    table, strtab = len(items) + 1, len(items) + 2
    section_names = bytearray(b'\0')

    def section(name, kind, flags, data, size, link=0, info=0, align=4, entry=0):
        at = len(section_names)
        section_names.extend(name.encode() + b'\0')
        headers.append([at, kind, flags, 0, 0, size, link, info, align, entry])
        blobs.append(data)
    for n, item in enumerate(items, 1):
        flags = 2 | (4 if item.kind in ('code', 'assembly', 'sdk') else 1)
        align = 4 if item.address % 4 == 0 else 1
        section(f'.in{n}', 8 if item.data is None else 1, flags, bytes(item.data or b''), item.size, align=align)
    section('.symtab', 2, 0, b''.join(symbols), 16 * len(symbols), strtab, 1, 4, 16)
    section('.strtab', 3, 0, bytes(names), len(names), align=1)
    for n, item in enumerate(items, 1):
        if item.refs:
            data = b''.join(struct.pack('<II', at, index[t] << 8 | k)
                            for (at, k, _, _), t in zip(item.refs, targets[item.key], strict=True))
            section(f'.rel.in{n}', 9, 0x40, data, len(data), table, n, 4, 8)
    section_names.extend(b'.shstrtab\0')
    headers.append([len(section_names) - 10, 3, 0, 0, 0, len(section_names), 0, 0, 1, 0])
    blobs.append(bytes(section_names))
    out = bytearray(52)
    for header, data in zip(headers, blobs, strict=True):
        out.extend(bytes(-len(out) % 4))
        header[4] = len(out)
        out.extend(data)
    out.extend(bytes(-len(out) % 4))
    shoff = len(out)
    out.extend(bytes(40) + b''.join(struct.pack('<10I', *h) for h in headers))
    out[:52] = b'\x7fELF\x01\x01\x01' + bytes(9) + struct.pack('<HHIIIIIHHHHHH', 1, 8, 1, 0, 0, shoff, 0x1000, 52, 0, 0, 40,
                                                                 len(headers) + 1, len(headers))
    path.write_bytes(out)

def number(name, value):
    """Hardware registers, the scratchpad and flag words are numbers in the source as well."""
    return value < 0x80010000 or value >= 0x80200000


def scripted(folder):
    """The symbol values that the matching build gave this routine."""
    text = (folder / 'function.ld').read_text()
    values = {n: int(v, 0) for n, v in re.findall(r'([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\b', text)}
    for name, a, b in re.findall(r'(\w+)\s*=\s*([A-Za-z_]\w*)\s*-\s*([A-Za-z_]\w*)', text):
        values[name] = values[a] - values[b]  # the texture cache's size, the distance between two load addresses
    return values


def text_slots(version, build):
    """Variables that the original keeps between routines, compiled from the US sources for them."""
    sources = {r['name']: r.get('source_path') for r in rl.read_json(ROOT / 'config/ps1_matching.json')['text_data']}
    out, compiled = [], {}
    for slot in rl.text_data(version):
        source = sources[slot['name']]
        if source is None:
            continue  # 12 bytes counted as padding
        if source not in compiled:
            compiled[source] = data_report.compile_source(version, source, build)
        _, text, fields, _ = compiled[source][slot['name']]
        if fields or sha(text[:slot['size']]) != slot['sha256']:
            raise ValueError('Data inside .text differs: ' + slot['name'])
        out.append(Input('MAIN', slot['name'], 'data', H(slot['address']), text[:slot['size']]))
    return out


def named_memory(items):
    """Cleared memory that only a matched table describes."""
    words = lambda i: struct.unpack(f'<{i.size // 4}I', bytes(i.data[:i.size // 4 * 4]))
    out = []
    for item in items:
        if item.name == 'gMultiTextures':  # five rows: number of entries, table, 44-byte entries
            values = {at: v for at, _, v, _ in item.refs}
            out += [(values[12 * k + 8], 44 * words(item)[3 * k]) for k in range(5)]
        elif item.name == 'gCamera':  # the first word is read through this pointer (pal_camera.py)
            out += [(v, 4) for at, _, v, _ in item.refs if at == 0]
    return out


def media(version, common=None):
    """PCHAN.HOG is a game file that the original build put between two routines. It is not source and gets no credit."""
    out = []
    for asset in version['embedded_assets']:
        if asset['name'].startswith('PCHAN.HOG'):
            if common is None:  # the release's own copy, for a build without another disc
                at = 0x800 + H(asset['address']) - 0x80010000
                data = (ROOT / version['executable']).read_bytes()[at:at + asset['size']]
            else:
                data = (common / 'PCHAN.HOG').read_bytes()
            if sha(data) != asset['sha256'] or len(data) != asset['size']:
                raise ValueError('Another PCHAN.HOG')
            out.append(Input('MAIN', 'PCHAN_HOG', 'media', H(asset['address']), data))
    return out


def gather(version, lib_dir, common=None):
    key = version['version']
    build = rl.BUILD / key
    ledger = rl.ledger_for(version)
    exe = (ROOT / version['executable']).read_bytes()
    bindings = {}
    config = rl.matching_config(version, ledger)
    for row in config['functions'] + config.get('external_functions', []) + config['global_symbols']:
        bindings[row['name']] = H(row['address'])
    items, views = defaultdict(list), defaultdict(list)
    for row in ledger['functions']:
        kind = 'assembly' if row.get('asm_source') else 'code'
        items['MAIN'].append(object_input('MAIN', row, build / row['name'] / 'function.o', kind, scripted(build / row['name']), slots_of(row)))
    code, memory = sdk_inputs(version, ledger, exe, lib_dir)
    items['MAIN'] += code
    views['MAIN'] += memory
    items['MAIN'] += text_slots(version, build / 'link')
    main = data_report.load(version)
    rows = {f['name']: f for f in ledger['functions']}
    for o, item in data_inputs('MAIN', version, main['objects'], build / 'link', False):
        items['MAIN'].append(item or table_input('MAIN', o, build / o['function'] / 'function.o', H(rows[o['function']]['address'])))
    views['MAIN'] += named_memory(items['MAIN'])
    items['MAIN'] += media(version, common)
    for g in ledger['global_symbols']:
        views['MAIN'].append((H(g['address']), g['size']))
    # Overlays
    spec = reporting.scope(version)
    linked = {(f['bank'], f['name']): ROOT / f['variants']['native']['linked_artifact']
              for f in rl.read_json(build / 'overlay-build.json')['functions']}
    raws, loads = {'MAIN': exe[0x800:]}, {'MAIN': 0x80010000}
    data = data_report.load_overlays(version)
    for bank in data['banks']:
        name, load = bank['bank'], H(bank['load_address'])
        raws[name] = (ROOT / 'analysis' / version['build'] / f'extracted/BIN/{name}.OVL').read_bytes()
        loads[name] = load
        functions = {}
        for e in spec['entries']:
            if e['bank'] != name:
                continue
            row = dict(e['function'], address=e['row']['address'], size=e['row']['size'])
            functions[row['name']] = row
            named = {g['name']: H(g['address']) for k in ('global_symbols', 'external_functions') for g in row.get(k, [])}
            named.update({a['name']: H(a['value']) for a in row.get('absolute_symbols', [])})
            path = linked[name, row['name']].with_name('function.o')
            items[name].append(object_input(name, row, path, 'code', scripted(path.parent), slots_of(row)))
            for g in row.get('global_symbols', []):
                views[name].append((H(g['address']), g['size']))
        for o, item in data_inputs(name, version, [o for o in data['objects'] if o['bank'] == name], build / 'link' / name, True):
            items[name].append(item or table_input(name, o, linked[name, o['function']].with_name('function.o'), H(functions[o['function']]['address'])))
    objects, used = movie_sdk.load_objects(key, lib_dir)[1], {}
    for r in spec['sdk']:
        archive, module = r['module'].split(':')
        text = next(s for s in objects[archive, module].sections.values() if s.name == '.text')
        item = library_input('MOVIE', r['name'], H(r['address']), text.data[:r['size']], text.patches, 0,
                             raws['MOVIE'], loads['MOVIE'])
        item.exports = {o: n for n, sid, o in objects[archive, module].xdefs.values() if sid == text.id and o is not None}
        items['MOVIE'].append(item)
        used.setdefault((archive, module), (objects[archive, module], []))[1].append(item)
    views['MOVIE'] += library_storage(list(used.values()))
    for r in rl.read_json(ROOT / 'regional/overlays/movie_sdk' / (key + '.json')).get('module_data', []):
        archive, module = r['module'].split(':')
        text = next(s for s in objects[archive, module].sections.values() if s.name == '.text')
        items['MOVIE'].append(Input('MOVIE', r['name'], 'library_data', H(r['address']), text.data[-r['size']:]))
    return items, views, raws, loads


class Owners:
    """Which overlay a reference into the shared overlay memory means.

    Several overlays load at one address, so an address alone proves nothing. A name does: in the US build the same name
    has an address too, and the input that holds it there must be the input of the same name here, at the same offset.
    Library modules go by the names that their archive exports, and the 21 level initializers by the reviewed US list
    (native_link.MISSION_ENTRIES). Where two overlays are left, or cleared memory without a US name, the reviewed owners
    of the US link decide (native_link.PARK_IMPORTS)."""

    def __init__(self):
        from native_link import MISSION_ENTRIES, PARK_IMPORTS
        self.reviewed, self.entries = PARK_IMPORTS, [e[0] for e in MISSION_ENTRIES]
        self.held, self.rows, self.names = {}, {}, {}
        for path in sorted((ROOT / 'config/overlay_matching/SCUS_942.40_MAIN').glob('*.json')):
            unit = rl.read_json(path)
            self.held[unit['id']] = [(H(f['address']), f['size'], f['name']) for f in unit['functions']]
            for f in unit['functions']:
                self.rows[unit['id'], f['name']] = {g['name']: H(g['address']) for k in ('global_symbols', 'external_functions')
                                                    for g in f.get(k, [])}
        data = rl.read_json(ROOT / 'config/overlay_data.json')['objects']
        for o in data:
            self.held.setdefault(o['bank'], []).append((H(o['address']), o['size'], o['name']))
        us = rl.read_json(ROOT / 'config/ps1_matching.json')
        for g in us.get('external_functions', []) + rl.read_json(ROOT / 'config/ps1_matching_globals.json')['global_symbols']:
            self.names[g['name']] = H(g['address'])
        for o in rl.read_json(ROOT / 'config/main_data.json')['objects'] + data:
            self.names.update({n: H(a) for n, a in o.get('symbols', {}).items()})

    def us_address(self, item, label):
        found = self.rows.get((item.bank, item.name), {}).get(label, self.names.get(label))
        if found is None and re.fullmatch(r'\w*_8[0-9A-F]{7}', label or '') and not label.startswith('SfPal'):
            found = int(label[-8:], 16)
        return found

    def choose(self, item, label, value, maps, at, kind):
        """(bank, how it is known); raises when nothing proves one owner."""
        places = {b: maps[b].holding(value) for b in maps if b not in ('MAIN', item.bank) and maps[b].holding(value)}
        if item.key == 'INIT.D_INIT_8014C128':  # one initializer for each of the 21 levels, named in the US link
            exact = [b for b, p in places.items() if p.name == self.entries[at // 4] and p.address == value]
            if len(exact) == 1:
                return exact[0], 'level initializer'
        exact = [b for b, p in places.items() if p.name == label]
        if len(exact) == 1:
            return exact[0], 'own name'
        library = [b for b, p in places.items() if p.kind == 'sdk' and value - p.address in p.exports
                   and (label or '').endswith(p.exports[value - p.address])]
        if len(library) == 1:
            return library[0], 'library name'
        address, same = self.us_address(item, label), []
        for b, p in places.items():
            for start, size, name in self.held.get(b, []) if address is not None else []:
                if start <= address < start + size and name == p.name and address - start == value - p.address:
                    same.append(b)
        owner = self.reviewed.get((item.name, label))
        if owner in same or not same and owner in places and places[owner].kind == 'storage':
            return owner, 'reviewed owner'
        if len(same) == 1:
            return same[0], 'US name'
        starts = [b for b, p in places.items() if p.kind in ('code', 'assembly') and p.address == value
                  or value - p.address in p.exports]
        if kind == 4 and len(starts) == 1:  # a call goes to the start of a routine
            return starts[0], 'only routine that starts there'
        raise ValueError(f'{item.key}: no single owner for {label} at {value:#x} (US {address and hex(address)}): '
                         f'{ {b: p.key for b, p in places.items()} }, same name {same}, reviewed {owner}')


def in_file(items, load, raw):
    """Inputs that lie in the overlay's file. Japan's INIT file ends with some of its cleared memory."""
    return [i for i in items if i.address + i.size <= load + len(raw)]


def resolve(version, items, views, raws, loads):
    """Attach every reference to the input that holds its target. Returns (targets, left out, notes)."""
    top = min(loads[b] for b in loads if b != 'MAIN')
    cleared = data_report.H(data_report.load(version)['sections'][2]['address']) + data_report.load(version)['sections'][2]['size']
    maps = {bank: Map(group) for bank, group in items.items()}
    for bank in items:
        for other, value in ((b, v) for b in items for v in views[b]):
            if bank == 'MAIN' and cleared <= value[0] < top:
                views['cleared MAIN'].append(value)
    items['MAIN'] += storage('MAIN', views['cleared MAIN'], cleared, top, maps['MAIN'])
    for bank in list(items):
        if bank != 'MAIN':
            items[bank] += storage(bank, views[bank], loads[bank], 0x801C8000, maps[bank])
    maps = {bank: Map(group) for bank, group in items.items()}
    targets, missing, numbers = {}, {}, {}
    init = in_file(items['INIT'], loads['INIT'], raws['INIT'])
    extent = max(i.address + i.size for i in init) - min(i.address for i in init)
    # A name for the start of overlay memory means the memory, whichever overlay is there.
    low, level = min(loads[b] for b in loads if b != 'MAIN'), loads['TITLE']
    slots, used, owners, proof, unproven = {low: 'slot_low', level: 'slot_level', loads['INIT']: 'slot_init'}, {}, Owners(), {}, []
    sizes = {('_tcache_size', level - low): 'slot_low_size', ('SfAbs_00009038', extent): 'init_size'}
    for bank, group in items.items():
        for item in group:
            found = []
            for at, kind, value, label in item.refs:
                if (label, value) in sizes:
                    found.append(sizes[label, value])
                    continue
                place = maps[bank].holding(value)
                if place is None and value < top:
                    place = maps['MAIN'].holding(value)
                if place is None and value >= top and not number(label, value):  # another overlay
                    if value == low + (level - low) // 2 and label == 'SfSubdividePacketsB':
                        found.append('slot_low_middle')  # packet workspace between the two slots, held by no overlay
                        continue
                    named = any(p and p.name == label for p in (maps[b].holding(value) for b in maps if b != 'MAIN'))
                    if value in slots and not named and (label or item.name == '__SN_ENTRY_POINT'):  # which clears up to there
                        used.setdefault(slots[value], (value, set()))[1].add(label or item.name)
                        found.append(slots[value])
                        continue
                    if any(maps[b].holding(value) for b in maps if b != 'MAIN'):
                        try:
                            owner, how = owners.choose(item, label, value, maps, at, kind)
                        except ValueError as error:
                            unproven.append(str(error))
                            found.append(None)
                            continue
                        place = maps[owner].holding(value)
                        proof[how] = proof.get(how, 0) + 1
                if place is None and value == loads['INIT'] + len(raws['INIT']):  # Japan's INIT file ends with cleared memory
                    place = next((i for i in maps['INIT'].items if i.address + i.size == value), None)
                if place is None:  # the end of an overlay, where the heap starts
                    place = next((i for b in sorted(maps) for i in maps[b].items if b != 'MAIN'
                                  and i.kind == 'data' and i.address + i.size == value == max(
                                      q.address + q.size for q in maps[b].items if q.kind != 'storage')), None)
                if place is None:
                    if number(label, value):
                        numbers[label or hex(value)] = value
                        found.append(f'number_{value:08X}')
                        continue
                    missing.setdefault(item.key, []).append(f'{label} {value:#x}')
                    found.append(None)
                    continue
                offset = value - place.address
                place.labels.add(offset)
                found.append(f'{place.key}+{offset:x}' if offset else place.key)
            targets[item.key] = found
    out = {k: 'no input holds ' + ', '.join(sorted(set(v))[:4]) for k, v in missing.items()}
    changed = True
    while changed:  # an input that needs a missing one is missing too
        changed = False
        for bank, group in items.items():
            for item in group:
                if item.key not in out:
                    lost = next((t for t in targets[item.key] if t and t.split('+')[0] in out), None)
                    if lost:
                        out[item.key], changed = 'needs ' + lost.split('+')[0], True
    if unproven:
        raise ValueError('References without a proven overlay:\n' + '\n'.join(unproven))
    return targets, missing, out, dict(slots=used, owners=proof), numbers


def link(version, lib_dir, common=None):
    folder = rl.BUILD / version['version'] / 'full-link'
    folder.mkdir(parents=True, exist_ok=True)
    items, views, raws, loads = gather(version, lib_dir, common)
    targets, missing, out, shared, numbers = resolve(version, items, views, raws, loads)
    kept = {bank: [i for i in group if i.key not in out] for bank, group in items.items()}
    at = {a: s for s, (a, _) in shared['slots'].items()}
    slots = {b: at[loads[b]] for b in kept if b != 'MAIN' and loads[b] in at}
    script = [f'{name} = {value:#x};' for name, value in sorted((f'number_{v:08X}', v) for v in set(numbers.values()))]
    script += [f"_gp = {version['global_pointer']};", 'SECTIONS {']
    for bank, group in kept.items():
        write_object(folder / (bank + '.o'), group, targets)
        for n, item in enumerate(group, 1):
            script.append(f' .{bank}.{n} {item.address:#x} : SUBALIGN(1) {{ {bank}.o(.in{n}) }}')
    script.append('}')
    inside = in_file(kept['INIT'], loads['INIT'], raws['INIT'])
    init = sorted((i.address, n, i.size) for n, i in enumerate(kept['INIT'], 1) if i in inside)
    script += ['slot_low_size = slot_level - slot_low;', 'slot_low_middle = slot_low + slot_low_size / 2;',
               f'init_size = ADDR(.INIT.{init[-1][1]}) + SIZEOF(.INIT.{init[-1][1]}) - ADDR(.INIT.{init[0][1]});']
    for slot in sorted(set(slots.values())):  # defined by the first overlay there; the others must start at the same place
        first = [f'ADDR(.{b}.{1 + min(range(len(kept[b])), key=lambda n: kept[b][n].address)})' for b in slots if slots[b] == slot]
        script.append(f'{slot} = {first[0]};')
        script += [f'ASSERT({slot} == {other}, "overlays of {slot} start at different places")' for other in first[1:]]
    (folder / 'link.ld').write_text('\n'.join(script) + '\n')
    run = subprocess.run(['mipsel-linux-gnu-ld', '--no-check-sections', '-nostdlib', '-e', '0', '-G', '0', '-T', 'link.ld', '-Map', 'link.map',
                          '-o', 'full.elf', *[b + '.o' for b in kept]], cwd=folder, capture_output=True, text=True)
    print(run.stderr[-3000:])
    run.check_returncode()
    elf = read_elf(folder / 'full.elf')
    sections = {s['name']: s for s in elf['sections']}
    summary, wrong = {}, []
    for bank, group in kept.items():
        counts = defaultdict(lambda: [0, 0])
        for n, item in enumerate(group, 1):
            s = sections[f'.{bank}.{n}']
            if s['address'] != item.address or s['size'] != item.size:
                raise ValueError('The linker moved ' + item.key)
            at = item.address - loads[bank]
            if item.data is not None and s['data'] != raws[bank][at:at + item.size]:
                wrong.append(item.key)
                continue
            counts[item.kind][0] += 1
            counts[item.kind][1] += item.size
        summary[bank] = {k: tuple(v) for k, v in counts.items()}
    return items, kept, summary, wrong, missing, out, shared, numbers


ARCHIVES = 0x80160000   # INTRFACE.HOG and then SPFX.HOG, in every release
INTRFACE_SIZE, SPFX_SIZE = 186652, 258688


AREA = {'ntsc-j': 'Japan'}  # the other releases say Europe


def header(entry, size, area):
    """The PS-X EXE header, from the linked entry point and the size of the program."""
    out = bytearray(0x800)
    out[:8] = b'PS-X EXE'
    struct.pack_into('<4I', out, 0x10, entry, 0, 0x80010000, size)
    struct.pack_into('<I', out, 0x30, 0x801FFFF0)  # initial stack pointer
    marker = f'Sony Computer Entertainment Inc. for {area} area'.encode()
    out[0x4C:0x4C + len(marker)] = marker
    return bytes(out)


def archives(common):
    """INTRFACE.HOG and SPFX.HOG as supplied game data. No PAL disc has either as a file.

    Both come from the Japanese executable, which holds the same archives, so that a PAL executable is never compared
    with its own bytes. For Japan itself the comparison says nothing about INTRFACE.HOG. SPFX.HOG is also
    compared with the file on the US 1.0 disc: only its time stamp differs."""
    from native_link import hog_directory
    japan = next(v for v in rl.load_versions() if v['build'] == 'ntsc-j')
    exe = (ROOT / japan['executable']).read_bytes()
    if sha(exe) != japan['executable_sha256']:
        raise ValueError('Another Japanese executable')
    at = 0x800 + ARCHIVES - 0x80010000
    first, second = exe[at:at + INTRFACE_SIZE], exe[at + INTRFACE_SIZE:at + INTRFACE_SIZE + SPFX_SIZE]
    _, count, index, names, data = struct.unpack_from('<5I', first)  # hog_directory rejects its FONTC.TIM
    if (count, index, names) != (104, 20, 20 + 4 * 104) or first[names:data].rstrip(b'\0').count(b'\0') != count - 1:
        raise ValueError('INTRFACE.HOG is not where it was expected')
    hog_directory(second, 115, True)
    if second[4:] != (common / 'SPFX.HOG').read_bytes()[4:]:
        raise ValueError('SPFX.HOG differs from the US disc')
    return {'INTRFACE.HOG': first, 'SPFX.HOG': second}


def own_archives(version):
    """INTRFACE.HOG and SPFX.HOG from the release's own executable, for a build without another disc."""
    exe = (ROOT / version['executable']).read_bytes()
    if sha(exe) != version['executable_sha256']:
        raise ValueError('Another executable: ' + version['version'])
    at = 0x800 + ARCHIVES - 0x80010000
    return {'INTRFACE.HOG': exe[at:at + INTRFACE_SIZE], 'SPFX.HOG': exe[at + INTRFACE_SIZE:at + INTRFACE_SIZE + SPFX_SIZE]}


def rebuild(version, items, sections, supplied):
    """Put the executable together from linked bytes, supplied archives and zeros. Returns (file, bytes by origin).

    With archives from the release's own executable the comparison says nothing about those archives."""
    original = (ROOT / version['executable']).read_bytes()  # its length only, until the comparison
    size = len(original) - 0x800
    out, origin = bytearray(size), bytearray(size)
    parts = [(i.address, sections[f'.MAIN.{n}']['data'], 2 if i.kind == 'media' else 1)
             for n, i in enumerate(items['MAIN'], 1) if i.data is not None]
    address = ARCHIVES
    for data in supplied.values():
        parts.append((address, data, 2))
        address += len(data)
    for address, data, kind in parts:
        at = address - 0x80010000
        if any(origin[at:at + len(data)]) or at + len(data) > size:
            raise ValueError(f'Parts of the executable overlap at {address:#x}')
        out[at:at + len(data)], origin[at:at + len(data)] = data, bytes([kind]) * len(data)
    entry = next(i.address for i in items['MAIN'] if i.name == '__SN_ENTRY_POINT')
    file = header(entry, size, AREA.get(version['build'], 'Europe')) + bytes(out)
    if file != original or sha(file) != version['executable_sha256']:
        raise ValueError('The rebuilt executable differs: ' + version['version'])
    return file, dict(sha256=sha(file), bytes=len(file), linked=origin.count(1), supplied_game_data=origin.count(2),
                zero=origin.count(0), header=0x800)


def whole_files(folder, items, raws, loads):
    """Overlay files made of linked bytes and zeros only that equal the original file."""
    sections = {s['name']: s for s in read_elf(folder / 'full.elf')['sections']}
    result = []
    for bank, group in items.items():
        if bank == 'MAIN':
            continue
        out = bytearray(len(raws[bank]))
        for n, item in enumerate(group, 1):
            if item.data is not None:
                at = item.address - loads[bank]
                out[at:at + item.size] = sections[f'.{bank}.{n}']['data']
        if bytes(out) == raws[bank]:
            result.append(bank)
    return sorted(result)


def evidence(version, lib_dir, common):
    """Link the release and describe the result; every input must be linked and equal to the original."""
    items, kept, summary, wrong, missing, out, shared, numbers = link(version, lib_dir, common)
    if wrong or missing or out:
        raise ValueError(f"{version['version']}: {len(wrong)} linked inputs differ, {len(out)} are left out")
    folder = rl.BUILD / version['version'] / 'full-link'
    raws, loads = {}, {}
    for bank in data_report.load_overlays(version)['banks']:
        raws[bank['bank']] = (ROOT / 'analysis' / version['build'] / f"extracted/BIN/{bank['bank']}.OVL").read_bytes()
        loads[bank['bank']] = H(bank['load_address'])
    main = [i for i in items['MAIN'] if i.data is not None]
    rest = bytearray((ROOT / version['executable']).read_bytes()[0x800:])
    for item in main:
        rest[item.address - 0x80010000:item.address - 0x80010000 + item.size] = bytes(item.size)
    end = max(i.address + i.size for i in main) - 0x80010000
    if any(rest[:end]):
        raise ValueError('Bytes between the linked inputs of MAIN are not zero')
    return dict(executable_sha256=version['executable_sha256'], elf_sha256=sha((folder / 'full.elf').read_bytes()),
                banks={b: {k: list(v) for k, v in sorted(kinds.items())} for b, kinds in summary.items()},
                numbers={k: hex(v) for k, v in sorted(numbers.items())}, overlay_references=dict(
                    slots={k: dict(address=hex(a), names=sorted(n))
                           for k, (a, n) in sorted(shared['slots'].items())}, owners=dict(sorted(shared['owners'].items()))),
                whole_files=whole_files(folder, items, raws, loads),
                whole_executable=rebuild(version, items, {s['name']: s for s in read_elf(folder / 'full.elf')['sections']},
                                         archives(common))[1],
                main_zero_bytes_between_inputs=end - sum(i.size for i in main))


def build(version, lib_dir, common, output):
    """Write the executable and the overlay files of a release that the link rebuilds."""
    items, _, _, wrong, missing, out, _, _ = link(version, lib_dir, common)
    if wrong or missing or out:
        raise ValueError('The link is not complete: ' + version['version'])
    folder = rl.BUILD / version['version'] / 'full-link'
    sections = {s['name']: s for s in read_elf(folder / 'full.elf')['sections']}
    file, origin = rebuild(version, items, sections, archives(common) if common else own_archives(version))
    raws, loads = {}, {}
    for bank in data_report.load_overlays(version)['banks']:
        raws[bank['bank']] = (ROOT / 'analysis' / version['build'] / f"extracted/BIN/{bank['bank']}.OVL").read_bytes()
        loads[bank['bank']] = H(bank['load_address'])
    (output / 'BIN').mkdir(parents=True, exist_ok=True)
    (output / Path(version['executable']).name).write_bytes(file)
    for bank in whole_files(folder, items, raws, loads):  # equal to the originals, as just compared
        (output / 'BIN' / (bank + '.OVL')).write_bytes(raws[bank])
    print(f"{version['version']}: {origin}")
    print('Supplied game data (PCHAN.HOG, INTRFACE.HOG, SPFX.HOG) comes from',
          'other discs' if common else "this release's own executable", '- it is not matched or linked source.')
    print('TCACHE.OVL is not rebuilt.')


def main():
    parser = argparse.ArgumentParser(description='Rebuild a regional executable and its overlays from source and supplied game data.')
    parser.add_argument('--version', required=True)
    parser.add_argument('--sdk-dir', type=Path, required=True)
    parser.add_argument('--common', type=Path, help='take the archives from the US disc files in this folder and from the '
                        "Japanese executable; without it they come from the release's own executable")
    parser.add_argument('--output', type=Path, default=ROOT / 'local/build/rebuilt')
    args = parser.parse_args()
    if not args.output.resolve().is_relative_to((ROOT / 'local').resolve()):
        raise SystemExit('Rebuilt game files must stay in the ignored local/ folder')
    version, = rl.load_versions([args.version])
    build(version, args.sdk_dir.resolve(), args.common and args.common.resolve(), args.output / args.version)


if __name__ == '__main__':
    main()
