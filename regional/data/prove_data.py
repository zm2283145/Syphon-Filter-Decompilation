"""Match initialized data of each regional release from the shared C sources. No code credit.

This covers MAIN (.rdata, .data, .sdata) and, with --bank, one overlay (.rdata, .data).

The release compiles the same src/data files as the US build, with its own preprocessor switch. For every object:

1. Compile: the source goes through the pinned compiler and assembler. An object runs from its label to the next.
2. Location: the address comes from the release's own symbols, from a pointer to the object in a located one, or
   from the neighbours when the object follows (or precedes) a located one directly. The bytes outside pointer
   fields must be equal there.
3. Pointers: each pointer field is read back from the original and must name the right thing: a located data object,
   a credited routine, a known global, or a code label inside the matching routine. One unexplained pointer
   leaves the whole object without credit.
4. The object is then linked with those values and compared whole.

Text and tables that only some releases have are C as well, in src/data/regional; regional/data/objects/<VERSION>.json
gives their addresses. Switch tables come from the credited routine that owns them, as match_regional.py compiled it.

Everything else in the three sections stays in the total without credit.

  python regional/data/prove_data.py --version V [--write] [--why]
"""
import argparse
import bisect
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(ROOT / 'regional/overlays')]
import regional_lib as rl
sys.path.insert(0, str(Path(__file__).resolve().parent))
from data_report import H, MATCHED, OBJECTS, compile_source, sha, storage_start

ADDRESS = re.compile(r'(?:\w*_)?([89A-Fa-f][0-9A-Fa-f]{7})\Z')

# The shared sources write these numbers as pointers. The value is the same in every release, although the code moved.
NOT_POINTERS = {'D_800E8000': 'first word of the two libsnd tables D_801156B0 and D_80115A80'}

def ranges(version):
    """The release's initialized sections. The end of .sdata is the start of the memory that startup clears."""
    text, end, gp = (H(version[k]) for k in ('text_start', 'text_end_exclusive', 'global_pointer'))
    pal = rl.read_json(ROOT / 'link/pal.json')['versions']
    linked = pal[version['version']] if version['version'] in pal else rl.read_json(ROOT / 'link/jp.json')
    if linked is not pal.get(version['version']) and linked['version'] != version['version']:
        raise ValueError('No link evidence for ' + version['version'])
    top = linked['evidence']['initialized_range'][1]
    return {'.rdata': (0x80010000, text), '.data': (end, gp), '.sdata': (gp, top)}


class Bank:
    """One overlay of the release, seen in memory at its load address on top of MAIN."""

    def __init__(self, version, name):
        key = version['version']
        self.name, self.key = name, key
        inventory = rl.read_json(ROOT / 'regional/overlays/inventory' / (key + '.json'))['banks']
        self.info = next(b for b in inventory if b['bank'] == name)
        self.load = H(self.info['load_address'])
        self.raw = (ROOT / 'analysis' / version['build'] / f'extracted/BIN/{name}.OVL').read_bytes()
        if sha(self.raw) != self.info['file_sha256']:
            raise ValueError('The overlay differs from the release inventory: ' + name)
        self.unit = rl.read_json(ROOT / 'config/overlay_matching/SCUS_942.40_MAIN' / (name + '.json'))
        self.us_load = H(self.unit['load_address'])
        self.us_raw = (ROOT / self.unit['input']).read_bytes()
        data = rl.read_json(ROOT / 'config/overlay_data.json')
        self.us = data['banks'][name]
        self.objects = {o['name']: o for o in data['objects'] if o['bank'] == name}
        path = ROOT / 'regional/overlays/banks' / key / (name + '.json')
        self.rows = [e['function'] for e in rl.read_json(path)['entries']] if path.is_file() else []
        import reporting  # MOVIE and INIT rows with their own proofs
        self.rows += [dict(e['function'], address=e['row']['address'], size=e['row']['size'])
                      for e in reporting.scope(version, banks=False)['entries'] if e['bank'] == name]
        library = ROOT / 'regional/overlays/movie_sdk' / (key + '.json')
        self.library = rl.read_json(library)['modules'] if name == 'MOVIE' and library.is_file() else []

    def library_us(self):
        if self.name != 'MOVIE':
            return {}
        import verify_movie_sdk as sdk
        return {f'{lib}:{module}': (address, sdk.TEXT[f'{lib}:{module}'][0]) for lib, module, address, _ in sdk.MODULES}

    def ranges(self):
        """Initialized bytes before and after the code. The rest of the file is cleared memory."""
        end = max([self.info['code_end']] + [m['file_offset'] + m['size'] for m in self.library])
        us_end = max([H(f['address']) - self.us_load + f['size'] for f in self.unit['functions']]
                     + [address - self.us_load + size for address, size in self.library_us().values()])
        stop = storage_start(self.key, self.name) - self.load
        if any(self.raw[stop:]):
            raise ValueError('The cleared memory of the overlay is not zero in the file: ' + self.name)
        data = next((s for s in self.us['sections'] if s['name'] == '.data'), None)
        start = data['file_offset'] - us_end + end if data else stop
        return {'.rdata': (self.load, self.load + self.info['code_start']), '.data': (self.load + start, self.load + stop)}

    @staticmethod
    def memory(image, raw, load):
        """The executable's file image with the overlay copied to its load address."""
        image = bytearray(image) + bytes(max(0, 0x800 + 0x1F0000 - len(image)))
        at = 0x800 + load - 0x80010000
        image[at:at + len(raw)] = raw
        return bytes(image)

    def add_names(self, places, version):
        """Give the bank's own routines and symbols precedence over MAIN's."""
        places.image = self.memory(places.image, self.raw, self.load)
        places.us_image = self.memory(places.us_image, self.us_raw, self.us_load)
        us = {f['name']: f for f in self.unit['functions']}
        for f in self.info['functions']:
            places.named[f['name']], places.size[f['name']] = H(f['address']), f['size']
        for f in us.values():
            places.us_code.append((H(f['address']), f['size'], f['name']))
            places.us_named[f['name']] = H(f['address'])
        for m in self.library:
            places.named[m['name']], places.size[m['name']] = H(m['address']), m['size']
            if m['module'] in self.library_us():
                places.us_code.append((self.library_us()[m['module']][0], m['size'], m['name']))
        places.us_code.sort()
        pairs = {}
        for row in self.rows:
            other = us.get(row['name'])
            if other is None:
                continue
            pairs.setdefault(H(other['address']), set()).add(H(row['address']))
            if 'rodata' in row and 'rodata' in other:
                pairs.setdefault(H(other['rodata']['address']), set()).add(H(row['rodata']['address']))
            for kind in ('global_symbols', 'external_functions'):
                here = {g['name']: H(g['address']) for g in row.get(kind, [])}
                for g in other.get(kind, []):
                    if g['name'] in here:
                        pairs.setdefault(H(g['address']), set()).add(here[g['name']])
        places.at_us.update({u: next(iter(v)) for u, v in pairs.items() if len(v) == 1})
        for u in [u for u, v in pairs.items() if len(v) > 1]:
            places.at_us.pop(u, None)
        for o in rl.read_json(ROOT / MATCHED / (version['version'] + '.json'))['objects']:
            places.main_data[o['name']] = H(o['address'])  # MAIN data that the overlay points to
        places.us_objects = sorted(places.us_objects + [(H(o['address']), o['size'], o['name']) for o in self.objects.values()])
        places.us_named.update({n: H(o['address']) for n, o in self.objects.items()})
        # INIT names data of the level overlays, which are matched first and share a load address.
        path = ROOT / MATCHED / 'overlays' / (version['version'] + '.json')
        for o in rl.read_json(path)['objects'] if path.is_file() else []:
            if o['bank'] != self.name:
                places.named.setdefault(o['name'], H(o['address']))
        for o in self.objects.values():
            for n, a in o.get('symbols', {}).items():
                places.us_named.setdefault(n, H(a))
        places.globals = sorted((u, a) for u, a in places.at_us.items() if u >= 0x80103000)

class Places:
    """Regional addresses of things that a pointer may name."""

    def __init__(self, version):
        us = rl.read_json(ROOT / 'config/ps1_matching.json')
        ledger, key = rl.ledger_for(version), version['version']
        self.image = (ROOT / version['executable']).read_bytes()
        self.us_image = (ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40').read_bytes()
        rows = [(f['name'], H(f['address']), f['size']) for f in ledger['functions'] + rl.sdk_functions(version, ledger)]
        self.size = {n: s for n, _, s in rows}
        self.named = {n: a for n, a, _ in rows}
        for f in ledger.get('external_functions', []) + ledger['global_symbols']:
            self.named.setdefault(f['name'], H(f['address']))
        for name, address in rl.read_json(ROOT / 'regional/sdk' / (key + '.json')).get('data_bindings', {}).items():
            self.named.setdefault(name, H(address))
        uf = us['functions'] + rl.read_json(ROOT / 'config/sdk_functions.json')['functions']
        self.us_code = sorted({(H(f['address']), f['size'], f['name']) for f in uf})
        self.us_named = {f['name']: H(f['address']) for f in us.get('external_functions', [])}
        self.us_named.update({g['name']: H(g['address']) for g in rl.read_json(ROOT / 'config/ps1_matching_globals.json')['global_symbols']})
        self.data, self.main_data = {}, {}  # US object name -> regional address
        self.us_objects = sorted((H(o['address']), o['size'], o['name']) for o in rl.read_json(ROOT / 'config/main_data.json')['objects'])
        self.us_named.update({n: a for a, _, n in self.us_objects})
        self.us_named.update({n: a for a, _, n in self.us_code})
        for o in rl.read_json(ROOT / 'config/main_data.json')['objects']:
            for n, a in o.get('symbols', {}).items():
                self.us_named.setdefault(n, H(a))
        # Shared C may call one address by several names, so the release's symbols are also indexed by US address.
        pairs = {}
        for n, a in self.named.items():
            if self.us_named.get(n, 0) >= 0x80010000:
                pairs.setdefault(self.us_named[n], set()).add(a)
        rodata = {f['name']: f['rodata'] for f in us['functions'] if 'rodata' in f}
        for f in ledger['functions']:
            if 'rodata' in f and f['name'] in rodata:
                pairs.setdefault(H(rodata[f['name']]['address']), set()).add(H(f['rodata']['address']))
        self.at_us = {u: next(iter(v)) for u, v in pairs.items() if len(v) == 1}
        # Overlay routines share load addresses, so one US address may name a routine in several banks.
        self.overlay, folder = {}, ROOT / 'config/overlay_matching/SCUS_942.40_MAIN'
        for bank in rl.read_json(ROOT / 'regional/overlays/inventory' / (key + '.json'))['banks']:
            here = {f['name']: H(f['address']) for f in bank['functions']}
            for f in rl.read_json(folder / (bank['bank'] + '.json'))['functions']:
                self.overlay.setdefault(H(f['address']), set()).add(here.get(f['name']))
        self.globals = sorted((u, a) for u, a in self.at_us.items() if u >= 0x80103000)

    def word(self, image, address):
        return struct.unpack_from('<I', image, 0x800 + address - 0x80010000)[0]

    def code_label(self, label, value):
        """A switch or callback label inside a routine: same routine, same instructions from there on."""
        i = bisect.bisect_right(self.us_code, (label, 1 << 40, '')) - 1
        if i < 0:
            return None
        start, size, name = self.us_code[i]
        if not label < start + size or name not in self.size:
            return None
        base = self.named[name]
        if not base <= value < base + self.size[name]:
            return None
        if size == self.size[name]:
            return 'label' if value - base == label - start else None
        opcode = lambda image, a: self.word(image, a) >> 26  # a resized routine: compare the first instructions
        n = min(4, (start + size - label) // 4, (base + self.size[name] - value) // 4)
        return 'label_resized' if n and all(opcode(self.us_image, label + 4 * k) == opcode(self.image, value + 4 * k) for k in range(n)) else None

    def explains(self, name, value):
        """How the symbol name may have this regional value, or None."""
        for known in (self.data, self.main_data):
            if name in known:
                return 'data' if known[name] == value else None
        if name in self.named:
            return 'symbol' if self.named[name] == value else None
        us = self.us_named.get(name)
        if us is None:
            m = ADDRESS.match(name)
            us = int(m.group(1), 16) if m else None
        if us is None:
            return None
        if us < 0x80010000 or name in NOT_POINTERS:  # below the executable: a flag word written as a pointer
            return 'constant' if value == us else None
        if us in self.at_us:
            return 'symbol' if self.at_us[us] == value else None
        i = bisect.bisect_right(self.us_code, (us, 1 << 40, '')) - 1
        if i >= 0 and us < self.us_code[i][0] + self.us_code[i][1] or 0x8001457C <= us < 0x801028A4:
            return self.code_label(us, value)
        if value in self.overlay.get(us, ()):
            return 'overlay_routine'
        i = bisect.bisect_right(self.us_objects, (us, 1 << 40, '')) - 1
        if i >= 0:
            start, size, owner = self.us_objects[i]
            place = self.data.get(owner, self.main_data.get(owner))
            if us <= start + size and place is not None:  # inside, or one past, a located object
                return 'inside' if value - place == us - start else None
        if us >= 0x80116628:  # cleared memory: between, and at the same distance from, two known globals
            j = bisect.bisect_right(self.globals, (us, 1 << 40))
            if 0 < j < len(self.globals):
                (a, ra), (b, rb) = self.globals[j - 1], self.globals[j]
                if value - ra == us - a and rb - value == b - us:
                    return 'between_globals'
        return None


def locate(parts, places, objects, compiled):
    """{name: regional address} for objects whose bytes outside pointers are found at one justified place."""
    image = places.image
    us = {n: H(o['address']) for n, o in objects.items()}

    def fits(name, address):
        low, high = parts[objects[name]['section']]
        text, fields = compiled[name]
        if not low <= address or address + len(text) > high or (address - us[name]) % 4:
            return False
        raw, want = bytearray(image[0x800 + address - 0x80010000:][:len(text)]), bytearray(text)
        for at, symbol, addend in fields:
            value, = struct.unpack_from('<I', raw, at)
            if not 0x80010000 <= value < 0x80200000 and places.explains(symbol, value - addend) != 'constant':
                return False
            raw[at:at + 4] = want[at:at + 4] = bytes(4)
        return raw == want

    found, how = {}, {}
    order = sorted(objects, key=us.get)
    for name in order:
        at = places.at_us.get(us[name], places.named.get(name))
        if name in compiled and at is not None and fits(name, at):
            found[name], how[name] = at, 'release symbol'

    def spread():
        changed = True
        while changed:
            changed = False
            for a, b in zip(order, order[1:]):  # neighbours, with the same alignment gap as the US pair
                if a not in compiled or b not in compiled or objects[a]['section'] != objects[b]['section']:
                    continue
                gap = us[b] - us[a] - objects[a]['size']
                for new, old, address in ((b, a, found.get(a, 0) + len(compiled[a][0]) + gap),
                                          (a, b, found.get(b, 0) - gap - len(compiled[a][0]))):
                    if old in found and new not in found and us[new] not in places.at_us and fits(new, address):
                        found[new], how[new], changed = address, 'next to ' + old, True
    def follow():
        changed = True
        while changed:
            changed, claims = False, {}
            for name, address in found.items():
                for at, symbol, addend in compiled[name][1]:
                    if symbol in objects and symbol not in found:
                        value, = struct.unpack_from('<I', image, 0x800 + address + at - 0x80010000)
                        claims.setdefault(symbol, {}).setdefault((value - addend) & 0xffffffff, name)
            for name, values in claims.items():
                if len(values) == 1 and name in compiled and us[name] not in places.at_us:
                    (address, by), = values.items()
                    if fits(name, address):
                        found[name], how[name], changed = address, 'pointer in ' + by, True
            spread()
    follow()
    for name in order:  # the only copy of a pointer-free object in its section, not the tail of a longer text
        if name not in found and name in compiled:
            text, fields = compiled[name]
            low, high = parts[objects[name]['section']]
            raw = image[0x800 + low - 0x80010000:0x800 + high - 0x80010000]
            at = raw.find(text)
            if not fields and len(text) >= 8 and any(text) and at >= 0 and at % 4 == 0 and raw.find(text, at + 1) < 0 and not raw[at - 1:at].strip(b'\0'):
                found[name], how[name] = low + at, 'only copy'
    spread()
    follow()
    strong = lambda n: how[n] == 'release symbol' or how[n].startswith('pointer in ')
    while True:  # two claims on the same bytes: only a release symbol or a pointer outranks the other one
        spans = sorted((a, a + len(compiled[n][0]), n) for n, a in found.items())
        clashes = [(x[2], y[2]) for x, y in zip(spans, spans[1:]) if x[1] > y[0]]
        drop = {n for pair in clashes for n in pair if not strong(n)}
        # Two release symbols: the second one's start is a fact, so the first object is shorter in this release.
        drop |= {x for x, y in clashes if strong(x) and strong(y)}
        if not drop:
            return found, how
        for n in drop:
            del found[n], how[n]


def switch_tables(functions, places):
    """Read-only data that a credited routine compiles itself; match_regional.py verifies code and table together."""
    rows = []
    for f in functions:
        for slot in f.get('rodata_slots') or ([f['rodata']] if 'rodata' in f else []):
            address, size = H(slot['address']), slot['size']
            if sha(places.image[0x800 + address - 0x80010000:][:size]) != slot['target_sha256']:
                raise ValueError('Switch table differs from the ledger: ' + f['name'])
            rows.append(dict(name=f['name'] + '_rodata_%08X' % address, section='.rdata', address='0x%08X' % address, size=size,
                             target_sha256=slot['target_sha256'], source_path=f.get('source_path') or f['native_source'], function=f['name']))
    return rows


def regional_objects(version, build, bank=None):
    """(manifest rows, compiled objects) of the sources that only some releases have."""
    path = ROOT / OBJECTS / (version['version'] + '.json')
    listed = rl.read_json(path)['objects'] if path.is_file() else []
    listed = [o for o in listed if o.get('bank') == (bank.name if bank else None)]
    out = {}
    for source in sorted({o['source_path'] for o in listed}):
        if not source.startswith('src/data/regional/'):
            raise ValueError('Regional data sources belong in src/data/regional: ' + source)
        out.update(compile_source(version, source, build / 'regional', overlay=bank is not None))
    return listed, out


def prove(version, build, why=False, bank=None):
    if bank is None:
        objects = {o['name']: o for o in rl.read_json(ROOT / 'config/main_data.json')['objects'] if o['section'] != '.text'}
    else:
        objects = dict(bank.objects)
    groups, compiled = {}, {}
    for o in objects.values():
        groups.setdefault(o['source_path'], []).append(o)
    for source, items in sorted(groups.items()):
        out = compile_source(version, source, build, overlay=bank is not None)
        for o in items:
            if o['name'] not in out:
                continue  # this release's branch leaves the object out
            _, text, fields, last = out[o['name']]
            if last and len(text) > o['size'] and len(text) - o['size'] < 16 and not any(text[o['size']:]):
                text = text[:o['size']]  # the assembler pads a section to 16 bytes
            compiled[o['name']] = (text, fields)
    places = Places(version)
    if bank is not None:
        bank.add_names(places, version)
    found, how = locate(bank.ranges() if bank else ranges(version), places, objects, compiled)
    spans = sorted((a, a + len(compiled[n][0]), n) for n, a in found.items())
    for x, y in zip(spans, spans[1:]):
        if x[1] > y[0]:
            raise ValueError(f'Data objects overlap: {x[2]} {y[2]}')
    places.data = dict(found)
    rows, waiting = [], []
    own, extra = regional_objects(version, build, bank)
    memory = [(0x80010000, 0x801C8000)]
    for o in own:
        found.pop(o['name'], None)  # this release's own version of an object
        if o['name'] not in extra or places.named.get(o['name'], H(o['address'])) != H(o['address']):
            raise ValueError('Regional data object is missing or misplaced: ' + o['name'])
        low, high = (bank.ranges() if bank else ranges(version))[o['section']]
        if not low <= H(o['address']) < H(o['address']) + o['size'] <= high:
            raise ValueError('Regional data object lies outside its section: ' + o['name'])
        _, text, fields, _ = extra[o['name']]
        if len(text) < o['size'] or any(text[o['size']:]):
            raise ValueError('Regional data object has another size: ' + o['name'])
        named = {at for at, _, _ in fields}
        for at in range(0, o['size'] // 4 * 4, 4):
            value, = struct.unpack_from('<I', text, at)
            if at not in named and any(low <= value < high for low, high in memory):
                raise ValueError(f"{o['name']}: the source writes an address as a number at +{at:#x}")
        compiled[o['name']], objects[o['name']] = (text[:o['size']], fields), o
        places.data[o['name']] = H(o['address'])
    for name, address in sorted({**found, **{o['name']: H(o['address']) for o in own}}.items(), key=lambda q: q[1]):
        text, fields = compiled[name]
        linked, bad, symbols = bytearray(text), [], {}
        for at, symbol, addend in fields:
            value = (places.word(places.image, address + at) - addend) & 0xffffffff
            if places.explains(symbol, value) is None:
                bad.append((at, symbol, hex(value)))
            struct.pack_into('<I', linked, at, (value + addend) & 0xffffffff)
            symbols[symbol] = '0x%08X' % value
        target = places.image[0x800 + address - 0x80010000:][:len(text)]
        if bad or bytes(linked) != target:
            waiting.append((name, len(text), 'pointers ' + str(bad[:4]) + ' %d' % len(bad)))
            continue
        rows.append(dict(name=name, section=objects[name]['section'], address='0x%08X' % address, size=len(text),
                         target_sha256=sha(target), source_path=objects[name]['source_path'], **({'symbols': symbols} if symbols else {})))
    waiting += [(n, objects[n]['size'], 'not located' if n in compiled else 'not in this release') for n in objects if n not in found and objects[n] not in own]
    # Several routines may share one constant, and most tables are data objects of the shared sources already.
    # The routine's own table replaces smaller objects that lie wholly inside it.
    end = lambda q: H(q['address']) + q['size']
    for slot in switch_tables(bank.rows if bank else rl.ledger_for(version)['functions'], places):
        inside = [q for q in rows if H(slot['address']) < end(q) and H(q['address']) < end(slot)]
        if (sum(q['size'] for q in inside) < slot['size']
                and all(H(slot['address']) <= H(q['address']) and end(q) <= end(slot) for q in inside)):
            rows = [q for q in rows if q not in inside] + [slot]
    rows.sort(key=lambda q: H(q['address']))
    if any(H(a['address']) + a['size'] > H(b['address']) for a, b in zip(rows, rows[1:])):
        raise ValueError('Matched data overlaps: ' + str([(a['name'], b['name'], a['address'], a['size'], b['address']) for a, b in zip(rows, rows[1:])
                                                          if H(a['address']) + a['size'] > H(b['address'])]))
    if why:
        for w in sorted(waiting, key=lambda q: H(objects[q[0]]['address'])):
            print('WHY', objects[w[0]]['section'], objects[w[0]]['address'], *w, how.get(w[0], ''))
    return rows, waiting


def write_bank(version, bank, rows):
    """Replace this bank's part of regional/data/matched/overlays/<VERSION>.json."""
    path = ROOT / MATCHED / 'overlays' / (version['version'] + '.json')
    old = rl.read_json(path) if path.is_file() else dict(banks=[], objects=[])
    sections = [dict(name=part, address='0x%08X' % low, size=high - low, sha256=sha(bank.raw[low - bank.load:high - bank.load]))
                for part, (low, high) in bank.ranges().items() if high > low]
    banks = [b for b in old['banks'] if b['bank'] != bank.name] + [dict(
        bank=bank.name, load_address=bank.info['load_address'], file_sha256=bank.info['file_sha256'],
        file_bytes=len(bank.raw), zero_tail=len(bank.raw) - (bank.ranges()['.data'][1] - bank.load), sections=sections)]
    objects = [o for o in old['objects'] if o['bank'] != bank.name] + [dict(bank=bank.name, **r) for r in rows]
    head = dict(schema_version=1, tool='regional/data/prove_data.py', version=version['version'],
                banks=sorted(banks, key=lambda b: b['bank']))
    objects.sort(key=lambda o: (o['bank'], H(o['address'])))
    path.parent.mkdir(parents=True, exist_ok=True)
    lines = ',\n'.join(' ' + json.dumps(row, separators=(',', ':')) for row in objects)
    path.write_text(json.dumps(head, indent=1)[:-2] + ',\n "objects": [\n' + lines + '\n]}\n', encoding='utf-8', newline='\n')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--version', action='append', required=True)
    parser.add_argument('--write', action='store_true', help='write regional/data/matched/<VERSION>.json')
    parser.add_argument('--bank', action='append', help='overlay banks instead of MAIN')
    parser.add_argument('--why', action='store_true', help='list the objects without a match and the reason')
    args = parser.parse_args()
    for version in rl.load_versions(args.version):
        for name in args.bank or []:
            bank = Bank(version, name)
            rows, waiting = prove(version, ROOT / 'local/build/regional-data' / version['version'] / name, args.why, bank)
            if args.write:
                write_bank(version, bank, rows)
            for part, (low, high) in bank.ranges().items():
                mine = [r['size'] for r in rows if r['section'] == part]
                print(version['version'], name, part, hex(low), hex(high), sum(mine), 'of', high - low, 'matched;', len(mine), 'objects')
        if args.bank:
            continue
        rows, waiting = prove(version, ROOT / 'local/build/regional-data' / version['version'], args.why)
        if args.write:
            image = (ROOT / version['executable']).read_bytes()
            sections = [dict(name=part, address='0x%08X' % low, size=high - low, sha256=sha(image[0x800 + low - 0x80010000:][:high - low]))
                        for part, (low, high) in ranges(version).items()]
            head = dict(schema_version=1, tool='regional/data/prove_data.py', version=version['version'],
                        executable_sha256=version['executable_sha256'], sections=sections)
            path = ROOT / MATCHED / (version['version'] + '.json')
            path.parent.mkdir(parents=True, exist_ok=True)
            lines = ',\n'.join(' ' + json.dumps(row, separators=(',', ':')) for row in rows)
            path.write_text(json.dumps(head, indent=1)[:-2] + ',\n "objects": [\n' + lines + '\n]}\n', encoding='utf-8', newline='\n')
        for part, (low, high) in ranges(version).items():
            mine = [r['size'] for r in rows if r['section'] == part]
            print(version['version'], part, hex(low), hex(high), sum(mine), 'of', high - low, 'matched;', len(mine), 'objects')


if __name__ == '__main__':
    main()