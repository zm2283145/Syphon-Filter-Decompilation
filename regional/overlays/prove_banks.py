"""Transfer verified US overlay C to the PAL releases: python3 regional/overlays/prove_banks.py --write

For every PAL release and US overlay bank (config/overlay_matching/SCUS_942.40_MAIN/<BANK>.json):

1. Load address: the regional value of the symbol that a credited PAL MAIN routine passes to
   SysLoadOverlay for the bank's US load address (level banks SfStateOverlayBase_80146630 in
   SfSysStateApply; INIT sf_upstream_heap_boundary and MENU/MOVIE SfOverlayLoadBase in
   SysLoadOverlay). Each routine is recompiled here at its ledger address and must equal its
   original bytes outside relocation fields before its relocation is read.
2. Location: the regional inventory (inventory.py) gives the address and size of each routine.
3. Bindings: compile the shared C with the release's own preprocessor switch and compare it with the
   original outside relocation fields. Every relocation is then read back from the original bytes.
   Own `j` targets and same-bank calls must agree with the inventory (an independent check of the load
   address), and switch tables are bound from their section relocation.
4. Credit: native and guest C are compiled fresh at the regional address with those bindings
   and both must equal the regional bytes; regional/overlays/reporting.py recompiles them again
   for every report. Routines already credited by another regional overlay proof are skipped.

Credit is code only: no overlay Data, file layout, whole-bank or link credit."""
import argparse, hashlib, json, struct, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(Path(__file__).resolve().parent)]
import overlay_matching as om
from matching import compiler_flags_for, source_bodies
from matching_cache import tool_fingerprints
from elf32 import read_elf
import regional_lib as rl
from audit_forced_matches import GRANDFATHERED, detect, select_build

INVENTORY = 'regional/overlays/inventory'  # <version>.json, written by inventory.py
OUTPUT = 'regional/overlays/banks'  # <version>/<BANK>.json, one bank per file
PAL = ['SCES_019.13_MAIN', 'SCES_019.10_MAIN', 'SCES_019.11_MAIN', 'SCES_019.12_MAIN', 'SCES_019.14_MAIN']
LOADERS = {0x80146630: ('SfStateOverlayBase_80146630', 'SfSysStateApply'),
           0x8014c0a8: ('sf_upstream_heap_boundary', 'SysLoadOverlay'),
           0x8013d630: ('SfOverlayLoadBase', 'SysLoadOverlay')}
H = lambda s: int(s, 16)
s16 = lambda v: v - 0x10000 if v & 0x8000 else v
word = lambda b, o: struct.unpack_from('<I', b, o)[0]
sha = lambda b: hashlib.sha256(b).hexdigest()


def relocs(path):
    elf = read_elf(path)
    text = next(s['data'] for s in elf['sections'] if s['name'] == '.text')
    name = lambda sy: sy['name'] or elf['sections'][sy['section']]['name']
    return text, [(o, t & 255, name(elf['symbols'][t >> 8])) for s in elf['sections'] if s['name'] == '.rel.text'
                  for o, t in struct.iter_unpack('<II', s['data'])]


def bindings(text, rels, target, gp, size):
    his, out = {}, {}
    for o, t, sym in rels:
        if o >= size:
            continue
        if t == 5:
            his[sym] = o
            continue
        if t == 6:
            hi = his[sym]
            value = ((word(target, hi) << 16) + s16(word(target, o) & 0xffff)
                     - ((word(text, hi) << 16) + s16(word(text, o) & 0xffff))) & 0xffffffff
        elif t == 7:
            value = (gp + s16(word(target, o) & 0xffff) - s16(word(text, o) & 0xffff)) & 0xffffffff
        elif t == 4:
            value = ((0x80000000 | ((word(target, o) & 0x3ffffff) << 2)) - ((word(text, o) & 0x3ffffff) << 2)) & 0xffffffff
        else:
            raise ValueError('Unsupported relocation type %d' % t)
        if out.setdefault(sym, value) != value:
            raise ValueError('Inconsistent regional binding for ' + sym)
    return out


def masks(size, rels):
    m = [0xFFFFFFFF] * (size // 4)
    for o, t, _ in rels:
        if o < size:
            m[o // 4] &= 0xFC000000 if t == 4 else 0xFFFF0000
    return m


def main_value(version, ledger, routine, symbol, scratch):
    """The regional value of symbol in a credited MAIN routine, read from a fresh compile."""
    row = next(f for f in ledger['functions'] if f['name'] == routine)
    us = {f['name']: f for f in rl.read_json(ROOT / 'config/ps1_matching.json')['functions']}[routine]
    d = scratch / version['version'] / routine
    d.mkdir(parents=True, exist_ok=True)
    (d / 'f.c').write_text('#include "sf/recovered.h"\n' + source_bodies()[routine][1] + '\n')
    rel = lambda p: str(p.relative_to(ROOT))
    subprocess.run(['cpp', '-P', *rl.defines(version), '-nostdinc', '-Itools/ps1_compat', '-Iinclude', rel(d / 'f.c'),
                    '-o', rel(d / 'f.i')], cwd=ROOT, check=True)
    subprocess.run(['local/toolchain/' + us.get('compiler', version['compiler']) + '/cc1',
                    *compiler_flags_for(dict(compiler_flags=version['compiler_flags']), us), rel(d / 'f.i'),
                    '-o', rel(d / 'f.s')], cwd=ROOT, check=True)
    with (d / 'f.s').open('rb') as s:
        subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + version['assembler_version'],
                        '--run-assembler', *us.get('assembler_flags', []), '-o', rel(d / 'f.o')],
                       cwd=ROOT, stdin=s, check=True)
    text, rels = relocs(d / 'f.o')
    image = (ROOT / version['executable']).read_bytes()
    target = image[0x800 + H(row['address']) - 0x80010000:][:row['size']]
    if len(text) > row['size'] and not any(text[row['size']:]):
        text = text[:row['size']]  # trailing alignment the routine does not own
    if sha(target) != row['target_sha256'] or len(text) != row['size']:
        raise ValueError('Credited loader routine differs: ' + routine)
    m = masks(row['size'], rels)
    if any(word(text, 4 * i) & m[i] != word(target, 4 * i) & m[i] for i in range(len(m))):
        raise ValueError('Loader routine compile differs outside relocations: ' + routine)
    value = bindings(text, rels, target, H(version['global_pointer']), row['size'])[symbol]
    return value, dict(symbol=symbol, value='0x%08x' % value, routine=routine, address=row['address'],
                       size=row['size'], target_sha256=row['target_sha256'])

def load_addresses(version, banks, scratch=ROOT / 'local/build/regional-overlay-banks'):
    """Regional load address of each bank, from the credited MAIN loader routine."""
    ledger, values = rl.ledger_for(version), {}
    for bank in banks:
        key = LOADERS[H(rl.read_json(ROOT / f'config/overlay_matching/SCUS_942.40_MAIN/{bank}.json')['load_address'])]
        if key not in values:
            values[key] = main_value(version, ledger, key[1], key[0], scratch)[0]
    return {bank: values[LOADERS[H(rl.read_json(ROOT / f'config/overlay_matching/SCUS_942.40_MAIN/{bank}.json')['load_address'])]]
            for bank in banks}


PAD_REASON = 'The compiler rounds a table with an odd number of entries up to eight bytes. The zero word is not part of it.'


def compile_object(config, header, fn, kind, scratch, tools, domain):
    """Compile one variant and return its object, whether or not the provisional link fits."""
    path = scratch / 'overlay-matching' / header['id'] / fn['name'] / kind / 'function.o'
    path.unlink(missing_ok=True)
    try:
        om._compile_variant(config, header, fn, kind, scratch, ROOT, tools, False, domain)
    except (subprocess.CalledProcessError, ValueError):
        if not path.is_file():
            raise
    return path


def access(text, rels, symbol):
    """(size, width) of an object that the US row does not list, from the instructions that reach it."""
    widths = {32: 1, 36: 1, 40: 1, 33: 2, 37: 2, 41: 2, 35: 4, 43: 4}
    found = [widths[word(text, o) >> 26] for o, t, s in rels if s == symbol and t in (6, 7) and word(text, o) >> 26 in widths]
    return max(found, default=1)


def prove(keys, banks, scratch, log, why=False):
    us = rl.read_json(ROOT / 'config/ps1_matching.json')
    import reporting
    result = {}
    for key in keys:
        version, = rl.load_versions([key])
        spec = reporting.scope(version, banks=False)
        credited = {(e['bank'], e['row']['name']) for e in spec['entries']}
        config = dict(version=key, global_pointer=version['global_pointer'], compiler=version['compiler'],
                      compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                      preprocessor_defines=[version['preprocessor_define']])
        gp = H(version['global_pointer'])
        inventory = {b['bank']: b for b in rl.read_json(ROOT / INVENTORY / (key + '.json'))['banks']}
        ledger = rl.ledger_for(version)
        loads, entries, skipped, records = {}, [], [], []
        for bank in banks:
            unit = rl.read_json(ROOT / f'config/overlay_matching/SCUS_942.40_MAIN/{bank}.json')
            symbol, routine = LOADERS[H(unit['load_address'])]
            if (symbol, routine) not in loads:
                loads[symbol, routine] = main_value(version, ledger, routine, symbol, scratch)
            load, load_evidence = loads[symbol, routine]
            raw = (ROOT / 'analysis' / version['build'] / ('extracted/BIN/' + bank + '.OVL')).read_bytes()
            listed = inventory[bank]
            if H(listed['load_address']) != load or listed['file_sha256'] != sha(raw):
                raise ValueError('The overlay inventory belongs to another file: ' + bank)
            places = {f['name']: f for f in listed['functions']}
            tools = tool_fingerprints(ROOT, {f['compiler'] for f in unit['functions']})
            header = dict(id=bank, header=unit['header'], header_sha256=unit['header_sha256'])
            rows, calls, starts = [], 0, {f['name']: H(f['address']) for f in listed['functions']}

            def miss(name, reason):
                if why:
                    print('WHY', key, bank, name, reason, file=log, flush=True)
            extra = []
            for r in rl.read_json(ROOT / 'regional/overlays/regional_only.json')['routines']:
                if r['bank'] == bank and key in r['versions']:
                    fn = {k: v for k, v in r.items() if k not in ('bank', 'after', 'versions')}
                    for kind, symbol_, folder in (('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')):
                        fn[kind + '_body_sha256'] = om.digest(om.source_body(ROOT, fn[kind + '_source'], symbol_, folder).encode())
                    extra.append(fn)
            for fn in sorted(unit['functions'], key=lambda f: H(f['address'])) + extra:
                name = fn['name']
                if (bank, name) in credited:
                    skipped.append(dict(bank=bank, name=name, reason='already credited by another regional proof'))
                    continue
                if name not in places:
                    miss(name, 'no regional routine')
                    continue
                place = places[name]
                off, size, address = place['file_offset'], place['size'], H(place['address'])
                target = raw[off:off + size]
                domain = dict(load_address='0x%08x' % load, code=[dict(file_offset=off, size=size)])
                draft = dict(fn, address=place['address'], size=size, target_sha256=sha(target))
                bound, widths, objects = {}, {}, {}
                try:
                    for kind in ('native', 'guest'):
                        path = compile_object(config, header, draft, kind, scratch / key, tools, domain)
                        text, rels = relocs(path)
                        objects[kind] = rels
                        if not 0 <= len(text) - size < 16 or any(text[size:]):  # section alignment only
                            raise ValueError(f'{kind} is {len(text)} bytes, the original is {size}')
                        text = text[:size]
                        m = masks(size, rels)
                        differ = [4 * i for i in range(len(m)) if (word(text, 4 * i) ^ word(target, 4 * i)) & m[i]]
                        if differ:
                            raise ValueError(f'{kind} differs in {len(differ)} words, first +{differ[0]:#x}')
                        for k, value in bindings(text, rels, target, gp, size).items():
                            if bound.setdefault(k, value) != value:
                                raise ValueError('native and guest bindings disagree on ' + k)
                            widths.setdefault(k, access(text, rels, k))
                    own = [k for k in (name, fn['guest_name']) if k in bound]  # the routine passes its own address on
                    if {bound.pop(k, address) for k in ('.text', name, fn['guest_name'])} != {address}:
                        raise ValueError('its own jump target disagrees with the loader address')
                    called = {s for r in objects.values() for _, t, s in r if t == 4}
                    for k in (called & set(starts)) - {name}:
                        if bound[k] != starts[k]:
                            raise ValueError('a same-bank call disagrees with the inventory: ' + k)
                        calls += 1
                except (subprocess.CalledProcessError, ValueError) as error:
                    miss(name, str(error)[-160:])
                    continue
                table = bound.pop('.rodata', None)
                views = [dict(g, address='0x%08x' % bound[g['name']]) for g in fn['global_symbols'] if g['name'] in bound]
                routines = [dict(x, address='0x%08x' % bound[x['name']]) for x in fn.get('external_functions', []) if x['name'] in bound]
                absolute = [dict(a, value='0x%08x' % bound[a['name']]) for a in fn.get('absolute_symbols', []) if a['name'] in bound]
                routines = [x for x in routines if x['name'] not in own] + [dict(name=k, address=place['address']) for k in own]
                known = {g['name'] for g in views + routines + absolute}
                for k in sorted(set(bound) - known):
                    if k in called:
                        routines.append(dict(name=k, address='0x%08x' % bound[k]))
                    else:
                        views.append(dict(name=k, address='0x%08x' % bound[k], size=widths[k], access_width=widths[k]))
                row_fn = dict(draft, global_symbols=views)
                body = om.source_body(ROOT, fn['native_source'], name, 'src/overlays')
                used = set() if name in GRANDFATHERED else set(detect(select_build(body, version['preprocessor_define'])))
                labels = sorted(used | set(fn.get('forced_match', [])))
                if labels:
                    row_fn['forced_match'] = labels
                row_fn.pop('rodata', None)
                if 'external_functions' in fn or routines:
                    row_fn['external_functions'] = routines
                if 'absolute_symbols' in fn:
                    row_fn['absolute_symbols'] = absolute
                if table is not None:
                    elf = read_elf(scratch / key / 'overlay-matching' / bank / name / 'native/function.o')
                    data = next(s['data'] for s in elf['sections'] if s['name'] == '.rodata')
                    # A switch table is relocated in full; the zero word after an odd one is section alignment.
                    length = sum(len(s['data']) // 2 for s in elf['sections'] if s['name'] == '.rel.rodata')
                    if not 0 <= len(data) - length < 8 or any(data[length:]):
                        length = fn.get('rodata', {}).get('size', len(data))  # two tables with a pad between them
                    if not 0 <= len(data) - length < 8 or any(data[length:]):
                        length = len(data)
                    first = table - load
                    if not 0 <= first <= len(raw) - length:
                        miss(name, 'its read-only data lies outside the bank')
                        continue
                    row_fn['rodata'] = dict(fn.get('rodata', {}), address='0x%08x' % table, size=length, target_sha256=sha(raw[first:first + length]))
                    row_fn['rodata'].pop('unowned_alignment_pad', None)
                    if len(data) > length:
                        row_fn['rodata']['unowned_alignment_pad'] = dict(bytes=len(data) - length, reason=PAD_REASON)
                try:
                    exact = {kind: om._compile_variant(config, header, row_fn, kind, scratch / key, ROOT, tools, False, domain)['exact']
                             for kind in ('native', 'guest')}
                except (subprocess.CalledProcessError, ValueError) as error:
                    miss(name, 'link: ' + str(error)[-160:] + ' ' + str(sorted(set(bound) - known)))
                    continue
                if not all(exact.values()):
                    miss(name, f'linked code differs: {exact}')
                    continue
                row = dict(build=version['build'], version=key, bank=bank, name=name, address=row_fn['address'],
                           size=size, file_offset=off, file_sha256=sha(raw), target_sha256=sha(target),
                           load_address='0x%08x' % load, located='regional_inventory',
                           **({'us_address': fn['address']} if 'address' in fn else {'regional_only': True}))
                rows.append(dict(row=row, bank=bank, header=unit['header'], header_sha256=unit['header_sha256'], function=row_fn))
            entries += rows
            records.append(dict(bank=bank, load_address='0x%08x' % load, loader=load_evidence, same_bank_calls_checked=calls,
                                functions=len(rows), bytes=sum(r['row']['size'] for r in rows),
                                bank_functions=len(listed['functions']), bank_bytes=sum(f['size'] for f in listed['functions'])))
            print(key, bank, len(rows), '/', len(listed['functions']), sum(r['row']['size'] for r in rows), file=log, flush=True)
        result[key] = dict(banks=records, entries=entries, skipped=skipped,
                           functions=len(entries), bytes=sum(e['row']['size'] for e in entries))
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--write', action='store_true')
    parser.add_argument('--why', action='store_true', help='say why each routine is not credited')
    parser.add_argument('--version', action='append')
    parser.add_argument('--bank', action='append')
    args = parser.parse_args()
    banks = args.bank or sorted(p.stem for p in (ROOT / 'config/overlay_matching/SCUS_942.40_MAIN').glob('*.json'))
    result = prove(args.version or PAL, banks, ROOT / 'local/build/regional-overlay-banks', sys.stdout, args.why)
    for key, value in result.items():
        print(key, value['functions'], 'functions', value['bytes'], 'bytes')
    if args.write:
        for key, value in result.items():
            folder = ROOT / OUTPUT / key
            folder.mkdir(parents=True, exist_ok=True)
            for record in value['banks']:
                bank = record['bank']
                path = folder / (bank + '.json')
                rows = [e for e in value['entries'] if e['bank'] == bank]
                if not rows:
                    if path.exists():
                        path.unlink()
                    continue
                rl.write_json(path, dict(schema_version=1, tool='regional/overlays/prove_banks.py', version=key, bank=bank,
                                         evidence=record, skipped=[s for s in value['skipped'] if s['bank'] == bank],
                                         entries=rows))

if __name__ == '__main__':
    main()