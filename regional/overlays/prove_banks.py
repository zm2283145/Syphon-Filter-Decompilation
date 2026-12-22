"""Transfer verified US overlay C to the PAL releases: python3 regional/overlays/prove_banks.py --write

For every PAL release and US overlay bank (config/overlay_matching/SCUS_942.40_MAIN/<BANK>.json):

1. Load address: the regional value of the symbol that a credited PAL MAIN routine passes to
   SysLoadOverlay for the bank's US load address (level banks SfStateOverlayBase_80146630 in
   SfSysStateApply; INIT sf_upstream_heap_boundary and MENU/MOVIE SfOverlayLoadBase in
   SysLoadOverlay). Each routine is recompiled here at its ledger address and must equal its
   original bytes outside relocation fields before its relocation is read.
2. Location: compile the US native C at its US address, mask only its relocation fields and
   find the unique masked copy in the regional OVL file (a repeated body is taken only when one
   copy lies between its found US-order neighbours).
3. Bindings: every relocation is read back from the regional bytes. A routine's own `j`
   targets must equal its regional address (an independent check of the load address), and
   switch tables are bound from their section relocation.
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


def find(code, m, raw):
    n = len(m)
    want = [word(code, 4 * i) & m[i] for i in range(n)]
    first = next(i for i in range(n) if m[i] == 0xFFFFFFFF)
    return [off for off in range(0, len(raw) - 4 * n + 1, 4)
            if word(raw, off + 4 * first) == want[first]
            and all(word(raw, off + 4 * i) & m[i] == want[i] for i in range(n))]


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


def prove(keys, banks, scratch, log):
    us = rl.read_json(ROOT / 'config/ps1_matching.json')
    uconf = dict(version='SCUS_942.40_MAIN', global_pointer=us['global_pointer'], compiler=us['compiler'],
                 compiler_flags=us['compiler_flags'], assembler_version=us['assembler_version'], preprocessor_defines=[])
    import reporting
    result = {}
    for key in keys:
        version, = rl.load_versions([key])
        ledger = rl.ledger_for(version)
        spec = reporting.scope(version, banks=False)
        credited = {(e['bank'], e['row']['name']) for e in spec['entries']}
        pconf = dict(version=key, global_pointer=version['global_pointer'], compiler=version['compiler'],
                     compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                     preprocessor_defines=[version['preprocessor_define']])
        gp = H(version['global_pointer'])
        loads, entries, skipped, records = {}, [], [], []
        for bank in banks:
            unit = rl.read_json(ROOT / f'config/overlay_matching/SCUS_942.40_MAIN/{bank}.json')
            usraw = (ROOT / unit['input']).read_bytes()
            if sha(usraw) != unit['file_sha256']:
                raise ValueError('US overlay changed: ' + bank)
            usload = H(unit['load_address'])
            symbol, routine = LOADERS[usload]
            if (symbol, routine) not in loads:
                loads[symbol, routine] = main_value(version, ledger, routine, symbol, scratch)
            load, load_evidence = loads[symbol, routine]
            raw = (ROOT / 'analysis' / version['build'] / ('extracted/BIN/' + bank + '.OVL')).read_bytes()
            tools = tool_fingerprints(ROOT, {f['compiler'] for f in unit['functions']})
            header = dict(id=bank, header=unit['header'], header_sha256=unit['header_sha256'])
            found, multi = {}, {}
            for fn in unit['functions']:
                if (bank, fn['name']) in credited:
                    skipped.append(dict(bank=bank, name=fn['name'], reason='already credited by another regional proof'))
                    continue
                off = H(fn['address']) - usload
                built = om._compile_variant(uconf, header, fn, 'native', scratch / 'us', ROOT, tools, False,
                                            dict(load_address=unit['load_address'], code=[dict(file_offset=off, size=fn['size'])]))
                if not built['exact']:
                    raise ValueError('US overlay row no longer exact: ' + fn['name'])
                text, rels = relocs(scratch / 'us/overlay-matching' / bank / fn['name'] / 'native/function.o')
                guest = om._compile_variant(uconf, header, fn, 'guest', scratch / 'us', ROOT, tools, False,
                                            dict(load_address=unit['load_address'], code=[dict(file_offset=off, size=fn['size'])]))
                if not guest['exact']:
                    raise ValueError('US overlay guest row no longer exact: ' + fn['name'])
                gtext, grels = relocs(scratch / 'us/overlay-matching' / bank / fn['name'] / 'guest/function.o')
                hits = find(usraw[off:off + fn['size']], masks(fn['size'], rels), raw)
                if len(hits) == 1:
                    found[fn['name']] = dict(fn=fn, off=hits[0], text=text, rels=rels, gtext=gtext, grels=grels, located='unique_masked_copy')
                elif hits:
                    multi[fn['name']] = dict(fn=fn, hits=hits, text=text, rels=rels, gtext=gtext, grels=grels)
            order = sorted(unit['functions'], key=lambda f: H(f['address']))
            for name, e in multi.items():
                i = next(k for k, f in enumerate(order) if f['name'] == name)
                prev = next((found[f['name']] for f in reversed(order[:i]) if f['name'] in found), None)
                nxt = next((found[f['name']] for f in order[i + 1:] if f['name'] in found), None)
                lo = prev['off'] + prev['fn']['size'] if prev else 0
                hi = nxt['off'] if nxt else len(raw)
                ok = [h for h in e['hits'] if lo <= h and h + e['fn']['size'] <= hi]
                if len(ok) == 1:
                    found[name] = dict(e, off=ok[0], located='repeated_body_between_found_neighbours',
                                       copies=['0x%x' % h for h in e['hits']])
            calls = 0
            for name, e in found.items():
                target = raw[e['off']:e['off'] + e['fn']['size']]
                for o, t, sym in e['rels']:
                    if t == 4 and sym in found:
                        if 0x80000000 | ((word(target, o) & 0x3ffffff) << 2) != load + found[sym]['off']:
                            raise ValueError('Same-bank call disagrees with the loader address: ' + bank)
                        calls += 1
            rows = []
            for name, e in sorted(found.items(), key=lambda kv: kv[1]['off']):
                fn, off = e['fn'], e['off']
                address = load + off
                target = raw[off:off + fn['size']]
                try:
                    b = bindings(e['text'], e['rels'], target, gp, fn['size'])
                    for k, val in bindings(e['gtext'], e['grels'], target, gp, fn['size']).items():
                        if b.setdefault(k, val) != val:
                            raise ValueError('native and guest bindings disagree')
                except ValueError:
                    continue
                if b.pop('.text', address) != address:
                    raise ValueError('Own jump target disagrees with the loader address: ' + name)
                row_fn = dict(fn, address='0x%08x' % address, target_sha256=sha(target),
                              global_symbols=[dict(g, address='0x%08x' % b[g['name']]) for g in fn['global_symbols'] if g['name'] in b],
                              external_functions=[dict(x, address='0x%08x' % b[x['name']]) for x in fn.get('external_functions', []) if x['name'] in b])
                if 'rodata' in fn:
                    ro = b.get('.rodata', 0) - load
                    if '.rodata' not in b or not 0 <= ro <= len(raw) - fn['rodata']['size']:
                        continue
                    row_fn['rodata'] = dict(fn['rodata'], address='0x%08x' % b['.rodata'],
                                            target_sha256=sha(raw[ro:ro + fn['rodata']['size']]))
                elif '.rodata' in b:
                    continue
                domain = dict(load_address='0x%08x' % load, code=[dict(file_offset=off, size=fn['size'])])
                try:
                    exact = all(om._compile_variant(pconf, header, row_fn, kind, scratch / key, ROOT, tools, False, domain)['exact']
                                for kind in ('native', 'guest'))
                except (subprocess.CalledProcessError, ValueError):
                    exact = False  # a binding the regional bytes do not supply, or a link error: not credited
                if not exact:
                    continue
                row = dict(build=version['build'], version=key, bank=bank, name=name, address=row_fn['address'],
                           size=fn['size'], file_offset=off, file_sha256=sha(raw), target_sha256=sha(target),
                           load_address='0x%08x' % load, us_address=fn['address'], located=e['located'],
                           **({'copies': e['copies']} if 'copies' in e else {}))
                rows.append(dict(row=row, bank=bank, header=unit['header'], header_sha256=unit['header_sha256'], function=row_fn))
            entries += rows
            records.append(dict(bank=bank, load_address='0x%08x' % load, loader=load_evidence, same_bank_calls_checked=calls,
                                functions=len(rows), bytes=sum(r['row']['size'] for r in rows),
                                us_functions=len(unit['functions']), us_bytes=sum(f['size'] for f in unit['functions'])))
            print(key, bank, len(rows), '/', len(unit['functions']), sum(r['row']['size'] for r in rows), file=log, flush=True)
        result[key] = dict(banks=records, entries=entries, skipped=skipped,
                           functions=len(entries), bytes=sum(e['row']['size'] for e in entries))
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--write', action='store_true')
    parser.add_argument('--version', action='append')
    parser.add_argument('--bank', action='append')
    args = parser.parse_args()
    banks = args.bank or sorted(p.stem for p in (ROOT / 'config/overlay_matching/SCUS_942.40_MAIN').glob('*.json'))
    result = prove(args.version or PAL, banks, ROOT / 'local/build/regional-overlay-banks', sys.stdout)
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