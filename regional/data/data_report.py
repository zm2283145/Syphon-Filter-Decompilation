"""Verify and report matched data of a regional release. Needs no original file, except to write report targets.

regional/data/matched/<VERSION>.json (written by prove_data.py) lists the three initialized sections and every matched
object: its address, size, fingerprint, C source and the regional address of each symbol its pointers name. rebuild()
compiles those sources again without a cache, links each object with the listed addresses and compares the result.
regional/data/matched/overlays/<VERSION>.json does the same for the overlays, bank by bank.
Matched data is reported apart from matched code and is not link credit.
"""
import bisect
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools')]
import regional_lib as rl
from elf32 import read_elf

MATCHED = 'regional/data/matched'
OBJECTS = 'regional/data/objects'
CATEGORY = dict(id='main_data', name='Main executable data')
SECTIONS = {'.rdata': 'rodata', '.data': 'data', '.sdata': 'data'}
sha = lambda b: hashlib.sha256(b).hexdigest()
H = lambda v: v if isinstance(v, int) else int(v, 16)


def compile_source(version, source, build, overlay=False):
    """{object name: (section name, bytes, [(offset, symbol, addend)], is the section's last)}"""
    folder = build / Path(source).stem
    folder.mkdir(parents=True, exist_ok=True)
    rel = lambda p: p.relative_to(ROOT).as_posix()
    pp, asm, obj = (folder / ('data.' + s) for s in 'iso')
    subprocess.run(['cpp', '-P', *rl.defines(version), '-nostdinc', '-Itools/ps1_compat', '-Iinclude', source, '-o', rel(pp)],
                   cwd=ROOT, check=True)
    # Overlay data lies outside the gp window, so it is compiled with -G0 as in the US build.
    flags = ['-G0' if overlay and f.startswith('-G') else f for f in version['compiler_flags']]
    subprocess.run(['local/toolchain/' + version['compiler'] + '/cc1', *flags, rel(pp), '-o', rel(asm)],
                   cwd=ROOT, check=True)
    with asm.open('rb') as stream:
        subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + version['assembler_version'],
                        '--run-assembler', '-o', rel(obj)], cwd=ROOT, stdin=stream, check=True)
    elf = read_elf(obj)
    if any(s['size'] and s['flags'] & 4 for s in elf['sections']):
        raise ValueError(source + ': data sources must not compile code')
    found = {}
    for index, s in enumerate(elf['sections']):
        if not s['size'] or not s['flags'] & 2 or s['type'] != 1 or s['name'] in ('.reginfo', '.pdr'):
            continue
        labels = sorted((y['value'], y['name']) for y in elf['symbols']
                        if y['section'] == index and y['type'] in (0, 1) and y['name'])
        fields = []
        for r in elf['sections']:
            if r['name'] != '.rel' + s['name']:
                continue
            for at, info in struct.iter_unpack('<II', r['data']):
                y = elf['symbols'][info >> 8]
                addend, = struct.unpack_from('<I', s['data'], at)
                if info & 255 != 2:
                    raise ValueError(source + ': unsupported data relocation')
                name = y['name']
                if not name:  # section symbol: name the object that holds the target
                    j = bisect.bisect_right([v for v, _ in labels], addend) - 1
                    name, addend = labels[j][1], addend - labels[j][0]
                fields.append((at, name, addend))
        for (start, name), stop in zip(labels, [v for v, _ in labels[1:]] + [s['size']]):
            found[name] = (s['name'], bytes(s['data'][start:stop]),
                           [(at - start, n, a) for at, n, a in fields if start <= at < stop], stop == s['size'])
    return found


def link(text, fields, symbols):
    data = bytearray(text)
    for at, name, addend in fields:
        struct.pack_into('<I', data, at, (H(symbols[name]) + addend) & 0xffffffff)
    return bytes(data)


def load(version):
    """The checked manifest, or None when the release has no matched data."""
    path = ROOT / MATCHED / (version['version'] + '.json')
    if not path.is_file():
        return None
    doc = rl.read_json(path)
    if doc['version'] != version['version'] or doc['executable_sha256'] != version['executable_sha256']:
        raise ValueError('Matched data belongs to another release')
    text, end, gp = (H(version[k]) for k in ('text_start', 'text_end_exclusive', 'global_pointer'))
    spans = {s['name']: (H(s['address']), H(s['address']) + s['size']) for s in doc['sections']}
    if (list(spans) != list(SECTIONS) or spans['.rdata'] != (0x80010000, text) or spans['.data'] != (end, gp)
            or spans['.sdata'][0] != gp or not gp < spans['.sdata'][1] < gp + 0x10000):
        raise ValueError('Matched data sections do not fit the release')
    names, bound, previous = set(), {}, 0
    slots = {(H(s['address']), s['size'], s['target_sha256'], f['name']) for f in rl.ledger_for(version)['functions']
             for s in f.get('rodata_slots') or ([f['rodata']] if 'rodata' in f else [])}
    for o in doc['objects']:
        address, size = H(o['address']), o['size']
        low, high = spans[o['section']]
        source = o['source_path']
        if (o['name'] in names or size <= 0 or not max(low, previous) <= address < address + size <= high
                or not re.fullmatch('[0-9a-f]{64}', o['target_sha256']) or '..' in source or not (ROOT / source).is_file()):
            raise ValueError('Matched data object is duplicated, overlapping or misplaced: ' + o['name'])
        if 'function' in o:  # a table that the credited routine compiles; match_regional.py verifies it with the code
            if (address, size, o['target_sha256'], o['function']) not in slots:
                raise ValueError('Switch table is not in the release ledger: ' + o['name'])
        elif not source.startswith('src/data/') or not source.endswith('.c'):
            raise ValueError('Data sources belong in src/data: ' + source)
        for name, value in o.get('symbols', {}).items():
            if bound.setdefault(name, H(value)) != H(value):
                raise ValueError('Two addresses for one data symbol: ' + name)
        names.add(o['name'])
        previous = address + size
    for o in doc['objects']:
        if bound.get(o['name'], H(o['address'])) != H(o['address']):
            raise ValueError('A pointer names another address for ' + o['name'])
    return doc


def link_objects(version, build, objects, tables, overlay=False):
    """Compile the sources of the listed objects again; every linked object must have its original fingerprint."""
    compiled, out = {}, {}
    for source in sorted({o['source_path'] for o in objects if 'function' not in o}):
        for name, row in compile_source(version, source, build, overlay).items():
            compiled[source, name] = row
    for o in objects:
        if 'function' in o:  # already compiled with its routine; take the table from that linked file
            sections = [s for s in read_elf(tables(o))['sections'] if s['address'] == H(o['address'])]
            data = bytes(sections[0]['data'][:o['size']]) if len(sections) == 1 else b''
        else:
            _, text, fields, _ = compiled[o['source_path'], o['name']]
            if len(text) < o['size'] or any(text[o['size']:]):
                raise ValueError('Regional data object has another size: ' + o['name'])
            data = link(text[:o['size']], [f for f in fields if f[0] < o['size']], o.get('symbols', {}))
        if sha(data) != o['target_sha256']:
            raise ValueError('Regional data differs from its original fingerprint: ' + o['name'])
        out[o['name']] = data
    return out


def storage_start(key, bank):
    """Where the cleared memory of a release's overlay starts, from the variables that its matched code names.

    The US file says which variables are cleared memory. The first of them, or else the last initialized one, gives
    the place in this release. The two must agree, and no variable may be on the wrong side. Needs no game file."""
    name = bank + '.json'
    unit = rl.read_json(ROOT / 'config/overlay_matching/SCUS_942.40_MAIN' / name)
    layout = rl.read_json(ROOT / 'config/overlay_data.json')['banks'][bank]
    section = next(s for s in layout['sections'] if s['name'] == '.data')
    stop = H(section['address']) + section['size']
    us_end = stop + sum(e['size'] for e in layout.get('excluded', []))
    info = next(b for b in rl.read_json(ROOT / 'regional/overlays/inventory' / (key + '.json'))['banks'] if b['bank'] == bank)
    low, end = H(info['load_address']), H(info['load_address']) + info['file_bytes']
    named = lambda rows: {(f['name'], g['name']): H(g['address']) for f in rows for g in f.get('global_symbols', [])}
    us = named(unit['functions'])
    here = named(e['function'] for e in rl.read_json(ROOT / 'regional/overlays/banks' / key / name)['entries'])
    pairs = sorted({(us[k], here[k]) for k in us.keys() & here.keys() if H(unit['load_address']) <= us[k] < us_end and low <= here[k] < end})
    data, cleared = [p for p in pairs if p[0] < stop], [p for p in pairs if p[0] >= stop]
    library = ROOT / 'regional/overlays/movie_sdk' / (key + '.json')
    parts = [m['sections'] for m in rl.read_json(library)['modules']] if bank == 'MOVIE' and library.is_file() else []
    if cleared:
        start = cleared[0][1] - (cleared[0][0] - stop)
        if not parts and data and data[-1][1] + stop - data[-1][0] != start:
            raise ValueError(f'{key} {bank}: the variables give two starts of the cleared memory')
    else:
        start = data[-1][1] + stop - data[-1][0]
    if (not low < start <= end or any(p[1] >= start for p in data) or any(p[1] < start for p in cleared)
            or any(H(p['.data']) >= start for p in parts if '.data' in p) or any(H(p['.bss']) < start for p in parts if '.bss' in p)):
        raise ValueError(f'{key} {bank}: a variable lies on the wrong side of the cleared memory')
    return start


def load_overlays(version):
    """The checked overlay manifest, or None when the release has no matched overlay data."""
    path = ROOT / MATCHED / 'overlays' / (version['version'] + '.json')
    if not path.is_file():
        return None
    doc = rl.read_json(path)
    inventory = {b['bank']: b for b in rl.read_json(ROOT / 'regional/overlays/inventory' / (version['version'] + '.json'))['banks']}
    if doc['version'] != version['version'] or [b['bank'] for b in doc['banks']] != sorted({b['bank'] for b in doc['banks']}):
        raise ValueError('Matched overlay data belongs to another release')
    for bank in doc['banks']:
        name, info = bank['bank'], inventory[bank['bank']]
        load_address, code = H(info['load_address']), (info['code_start'], info['code_end'])
        if bank['file_sha256'] != info['file_sha256'] or H(bank['load_address']) != load_address or bank['file_bytes'] != info['file_bytes']:
            raise ValueError('Matched overlay data belongs to another file: ' + name)
        if load_address + bank['file_bytes'] - bank['zero_tail'] != storage_start(version['version'], name):
            raise ValueError('Cleared memory is counted as overlay data, or data as cleared memory: ' + name)
        spans = {}
        for s in bank['sections']:
            low = H(s['address']) - load_address
            if (s['name'] not in ('.rdata', '.data') or s['name'] in spans or s['size'] <= 0 or low < 0
                    or low < code[1] and code[0] < low + s['size'] or low + s['size'] > bank['file_bytes'] - bank['zero_tail']):
                raise ValueError('Overlay data section overlaps code or leaves the file: ' + name)
            spans[s['name']] = (H(s['address']), H(s['address']) + s['size'])
        slots = set()
        for path in (ROOT / 'regional/overlays/banks' / version['version']).glob(name + '.json'):
            for e in rl.read_json(path)['entries']:
                if 'rodata' in e['function']:
                    s = e['function']['rodata']
                    slots.add((H(s['address']), s['size'], s['target_sha256'], e['function']['name']))
        names, previous = set(), 0
        for o in [o for o in doc['objects'] if o['bank'] == name]:
            address, size, source = H(o['address']), o['size'], o['source_path']
            low, high = spans[o['section']]
            if (o['name'] in names or size <= 0 or not max(low, previous) <= address < address + size <= high
                    or not re.fullmatch('[0-9a-f]{64}', o['target_sha256']) or '..' in source or not (ROOT / source).is_file()
                    or ('function' in o and (address, size, o['target_sha256'], o['function']) not in slots)
                    or ('function' not in o and not (source.startswith('src/data/') and source.endswith('.c')))):
                raise ValueError(f"Matched overlay data object is duplicated, overlapping or misplaced: {name} {o['name']}")
            names.add(o['name'])
            previous = address + size
    if {o['bank'] for o in doc['objects']} - {b['bank'] for b in doc['banks']}:
        raise ValueError('Matched overlay data names an unlisted bank')
    return doc


def rebuild_overlays(version, build):
    """{(bank, object name): linked bytes}. Run after the overlay code, which supplies the switch tables."""
    doc, out = load_overlays(version), {}
    if doc is None:
        return out
    ledger = rl.read_json(build / 'overlay-build.json')['functions']
    linked = {(f['bank'], f['name']): ROOT / f['variants']['native']['linked_artifact'] for f in ledger}
    for bank in doc['banks']:
        name = bank['bank']
        objects = [o for o in doc['objects'] if o['bank'] == name]
        for key, data in link_objects(version, build / 'overlay_data' / name, objects, lambda o: linked[name, o['function']], True).items():
            out[name, key] = data
    print(f"{version['version']}: {len(doc['objects'])} overlay data objects exact, {sum(o['size'] for o in doc['objects'])} of "
          f"{sum(s['size'] for b in doc['banks'] for s in b['sections'])} bytes (no cache)", flush=True)
    return out


def overlay_layout(doc):
    """{unit name: (bank, section, address, size, objects)}"""
    return {f"overlay_data/{bank['bank']}/{name.split('/')[1]}": (bank['bank'], section, address, size, objects)
            for bank in doc['banks'] for name, section, address, size, objects in layout(
                dict(sections=bank['sections'], objects=[o for o in doc['objects'] if o['bank'] == bank['bank']]))}


def overlay_units(version, build, linked):
    from overlay_report_elf import write_scope_elf
    doc, result = load_overlays(version), []
    for name, (bank, section, address, size, objects) in (overlay_layout(doc) if doc else {}).items():
        info = next(b for b in doc['banks'] if b['bank'] == bank)
        raw = (ROOT / 'analysis' / version['build'] / f'extracted/BIN/{bank}.OVL').read_bytes()
        if sha(raw) != info['file_sha256']:
            raise ValueError('Regional original overlay changed: ' + bank)
        at = address - H(info['load_address'])
        path = build / (name + '.target.elf')
        path.parent.mkdir(parents=True, exist_ok=True)
        write_scope_elf(path, [(section, address, raw[at:at + size], SECTIONS[section])], bank, [0])
        unit = dict(name=name, target_path=str(path.resolve()),
                    metadata=dict(source_path='src/data' if objects else 'src/xport', complete=False,
                                  progress_categories=['overlays', 'overlay_' + bank.lower()]))
        if objects:
            base = build / (name + '.base.elf')
            write_scope_elf(base, [(section, address, b''.join(linked[bank, o['name']] for o in objects), SECTIONS[section])], bank, [0])
            unit['base_path'] = str(base.resolve())
        result.append(unit)
    return result


def check_overlays(version, report):
    """{bank: (total, matched)} data bytes, after comparing the report's overlay data units with the manifest."""
    doc = load_overlays(version)
    units = [u for u in report['units'] if u['name'].startswith('overlay_data/')]
    expected = overlay_layout(doc) if doc else {}
    if [u['name'] for u in units] != list(expected):
        raise ValueError('Regional overlay data units differ from the matched data list')
    totals = {}
    for unit in units:
        bank, _, _, size, objects = expected[unit['name']]
        m, credit = unit['measures'], size if objects else 0
        if (unit['metadata']['progress_categories'] != ['overlays', 'overlay_' + bank.lower()] or unit.get('functions')
                or int(m.get('total_data', 0)) != size or int(m.get('matched_data', 0)) != credit or int(m.get('total_code', 0))):
            raise ValueError('Regional overlay data credit differs from the matched data list: ' + unit['name'])
        total, matched = totals.get(bank, (0, 0))
        totals[bank] = total + size, matched + credit
    return totals


def overlay_summary(version):
    """Report fields; the zero tail of a file is cleared memory, neither code nor data."""
    doc = load_overlays(version)
    if doc is None:
        return {}
    return dict(overlay_data_bytes=sum(s['size'] for b in doc['banks'] for s in b['sections']),
                overlay_data_matched_bytes=sum(o['size'] for o in doc['objects']), overlay_data_objects=len(doc['objects']),
                overlay_zero_tail_bytes=sum(b['zero_tail'] for b in doc['banks']))


def rebuild(version, build):
    """Compile every data source again and return {object name: linked bytes}; every object must match."""
    doc = load(version)
    if doc is None:
        return {}
    out = link_objects(version, build / 'main_data', doc['objects'], lambda o: build / o['function'] / 'function.elf')
    print(f"{version['version']}: {len(doc['objects'])} data objects exact, {sum(o['size'] for o in doc['objects'])} of "
          f"{sum(s['size'] for s in doc['sections'])} bytes (no cache)", flush=True)
    return out


def layout(doc):
    """Partition each section into matched runs and gaps: (unit name, section, address, size, objects)."""
    result = []
    for s in doc['sections']:
        low, runs = H(s['address']), []
        cursor = low
        for o in [o for o in doc['objects'] if o['section'] == s['name']]:
            address = H(o['address'])
            if address != cursor:
                runs.append([cursor, address, []])
            if runs and runs[-1][2] and runs[-1][1] == address:
                runs[-1][1] = address + o['size']
                runs[-1][2].append(o)
            else:
                runs.append([address, address + o['size'], [o]])
            cursor = address + o['size']
        if cursor < low + s['size']:
            runs.append([cursor, low + s['size'], []])
        result += [(f"main_data/{s['name'][1:]}_{a:08X}", s['name'], a, b - a, objects) for a, b, objects in runs]
    return result


def units(version, build, image, linked):
    from overlay_report_elf import write_scope_elf
    doc, result = load(version), []
    if doc is None:
        return result
    for name, section, address, size, objects in layout(doc):
        target = image[0x800 + address - 0x80010000:][:size]
        path = build / (name + '.target.elf')
        path.parent.mkdir(parents=True, exist_ok=True)
        write_scope_elf(path, [(section, address, target, SECTIONS[section])], 'MAIN', [0])
        unit = dict(name=name, target_path=str(path.resolve()),
                    metadata=dict(source_path='src/data' if objects else 'src/xport', complete=False,
                                  progress_categories=['core', CATEGORY['id']]))
        if objects:
            data = b''.join(linked[o['name']] for o in objects)
            base = build / (name + '.base.elf')
            write_scope_elf(base, [(section, address, data, SECTIONS[section])], 'MAIN', [0])
            unit['base_path'] = str(base.resolve())
        result.append(unit)
    return result


def check(version, report):
    """Compare the report's data units with the manifest; return the summary fields."""
    doc = load(version)
    units = [u for u in report['units'] if u['name'].startswith('main_data/')]
    listed = [c for c in report.get('categories', []) if c['id'] == CATEGORY['id']]
    if doc is None:
        if units or listed:
            raise ValueError('Unlisted regional data cannot acquire report credit')
        return None
    expected = layout(doc)
    if [u['name'] for u in units] != [e[0] for e in expected] or len(listed) != 1 or listed[0]['name'] != CATEGORY['name']:
        raise ValueError('Regional data units differ from the matched data list')
    total = matched = 0
    for unit, (name, _, _, size, objects) in zip(units, expected, strict=True):
        m = unit['measures']
        if (unit['metadata']['progress_categories'] != ['core', CATEGORY['id']] or unit.get('functions')
                or int(m.get('total_data', 0)) != size or int(m.get('matched_data', 0)) != (size if objects else 0)
                or int(m.get('total_code', 0))):
            raise ValueError('Regional data credit differs from the matched data list: ' + name)
        total, matched = total + size, matched + (size if objects else 0)
    if [int(listed[0]['measures'].get(k, 0)) for k in ('total_data', 'matched_data', 'total_code')] != [total, matched, 0]:
        raise ValueError('Regional data totals differ from the matched data list')
    own = [o for o in doc['objects'] if o['source_path'].startswith('src/data/regional/')]
    return dict(main_data_bytes=total, main_data_matched_bytes=matched, main_data_objects=len(doc['objects']),
                main_data_regional_source_objects=len(own), main_data_regional_source_bytes=sum(o['size'] for o in own))