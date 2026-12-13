"""Locate published US C in a regional executable and record candidate ledger rows.

Local research step (needs the regional executables under analysis/):
  python regional/tools/port_regional.py --version SCES_019.10_MAIN   write candidates
  python regional/tools/match_regional.py --version SCES_019.10_MAIN  rebuild them
  python regional/tools/port_regional.py --version SCES_019.10_MAIN --prune   keep exact rows only

A US function is a candidate only when its complete body occurs at one aligned
regional address with the same length and differs at most in relocated fields
(or, for listed assertion-line variants, one immediate). Regional link bindings
are decoded from each relocation pair of the counterpart and must agree. None
of this earns credit: only the C rebuild in match_regional.py does.
"""
import argparse
import bisect
import collections
import difflib
import json
import struct
import subprocess

from regional_lib import BUILD, FUNCTIONS, INVENTORY, ROOT, load_versions, read_json, sha, write_json
from matching import source_bodies
from matching_config import read_config

US_CONFIG = ROOT / 'config/ps1_matching.json'
US_EXE = ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40'
# Bodies whose only regional difference is an assertion line selected by SF_INTRFACE_LINE.
LINE_VARIANTS = {'sub_80040328', 'iSetupDirectionSprites'}
H = lambda value: int(value, 16)


def s16(value):
    return value - 0x10000 if value & 0x8000 else value


def load_exe(path):
    data = path.read_bytes()
    return data, struct.unpack_from('<I', data, 0x18)[0]


def body_words(data):
    return list(struct.unpack_from('<%dI' % ((len(data) - 0x800) // 4), data, 0x800))

def normalize(ws):
    out = []
    lui = {}  # reg -> index of lui
    for i, w in enumerate(ws):
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        n = w
        if op in (2, 3):
            n = w & 0xFC000000
        elif op == 0x0F:
            n = w & 0xFFFF0000; lui[rt] = i
        elif op in (0x09, 0x0D, 0x0A, 0x0B, 0x08) or 0x20 <= op <= 0x2E or 0x30 <= op <= 0x3E:
            if rs == 28 or (rs in lui and i - lui[rs] <= 24):
                n = w & 0xFFFF0000
        # forget lui tracking for rt overwritten by non-lui
        if op != 0x0F:
            if op == 0 and (w & 0x3F) not in (8, 9, 0x18, 0x19, 0x1A, 0x1B):
                rd = (w >> 11) & 31
                if (w & 0x3F) in (0x21, 0x20) and (rs in lui or rt in lui): lui[rd] = i
                else: lui.pop(rd, None)
            elif op not in (2, 3, 4, 5, 6, 7, 1) and not (0x28 <= op <= 0x2E) and not (0x38 <= op <= 0x3E):
                if op in (0x09,) and rs == rt: pass
                else: lui.pop(rt, None)
        out.append(n)
    return out
def align(a, b, k=8, maxprod=4e8):
    """return list of (i,j) matched index pairs, monotonic, on normalized seqs."""
    def grams(s):
        d = collections.defaultdict(list)
        h = [tuple(s[i:i+k]) for i in range(len(s)-k+1)]
        for i, g in enumerate(h): d[g].append(i)
        return d
    ga, gb = grams(a), grams(b)
    anchors = [(ga[g][0], gb[g][0]) for g in ga if len(ga[g]) == 1 and len(gb.get(g, ())) == 1 and any(x for x in g)]
    anchors.sort()
    # LIS on j
    import bisect
    tails = []; tails_idx = []; prev = [-1]*len(anchors)
    for idx, (i, j) in enumerate(anchors):
        p = bisect.bisect_left(tails, j)
        if p == len(tails): tails.append(j); tails_idx.append(idx)
        else: tails[p] = j; tails_idx[p] = idx
        prev[idx] = tails_idx[p-1] if p else -1
    chain = []
    idx = tails_idx[-1] if tails_idx else -1
    while idx >= 0: chain.append(anchors[idx]); idx = prev[idx]
    chain.reverse()
    pairs = {}
    # expand anchors
    for i, j in chain:
        for d in range(k): pairs[i+d] = j+d
    # fill gaps via difflib between consecutive matched blocks
    mi = sorted(pairs)
    res = []
    bounds = [(-1, -1)] + [(i, pairs[i]) for i in mi] + [(len(a), len(b))]
    out = dict(pairs)
    for (i0, j0), (i1, j1) in zip(bounds, bounds[1:]):
        if i1 - i0 > 1 and j1 - j0 > 1:
            sa, sb = a[i0+1:i1], b[j0+1:j1]
            if len(sa) * len(sb) > maxprod:
                continue
            sm = difflib.SequenceMatcher(None, sa, sb, autojunk=False)
            for blk in sm.get_matching_blocks():
                for d in range(blk.size): out[i0+1+blk.a+d] = j0+1+blk.b+d
    return out

def immmask(w):
    op = w >> 26
    if op in (2, 3): return w & 0xFC000000
    if op == 0: return w
    if op in (1, 4, 5, 6, 7): return w  # branches keep offsets
    return w & 0xFFFF0000
def classify_pair(a, b):
    """a,b raw word lists of equal length"""
    if a == b: return "identical", []
    na, nb = normalize(a), normalize(b)
    if na == nb: return "relocated", []
    diffs = [q for q in range(len(a)) if na[q] != nb[q]]
    if all(immmask(a[q]) == immmask(b[q]) for q in diffs):
        return "imm_only", diffs
    return None, diffs



def relocs(ws, base, gp):
    """(word index, kind, target) for J/JAL, GP-relative and HI/LO address pairs."""
    out, hi = [], {}
    for i, w in enumerate(ws):
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        pc = base + 4 * i
        if op in (2, 3):
            out.append((i, 'jal' if op == 3 else 'j', (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)))
        elif op == 0x0F:
            hi[rt] = (imm << 16) & 0xFFFFFFFF
        elif op in (0x09, 0x0D) or 0x20 <= op <= 0x2E or 0x30 <= op <= 0x3E:
            if rs == 28:
                out.append((i, 'gp', (gp + s16(imm)) & 0xFFFFFFFF))
            elif rs in hi:
                target = (hi[rs] | imm) if op == 0x0D else (hi[rs] + s16(imm)) & 0xFFFFFFFF
                out.append((i, 'lo', target))
            if op in (0x09, 0x0D) or 0x20 <= op <= 0x27:
                if rt != rs or op != 0x09:
                    hi.pop(rt, None)
        elif op == 0:
            funct, rd = w & 0x3F, (w >> 11) & 31
            if funct in (0x20, 0x21) and (rs in hi) != (rt in hi):
                hi[rd] = hi.get(rs, hi.get(rt))
            elif funct not in (8, 9, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D):
                hi.pop(rd, None)
    return out


def us_commit():
    return subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=ROOT, capture_output=True, text=True,
                          check=True).stdout.strip()


def identity(version, us, bodies):
    """Byte-identical executable: the US rows, bindings and inventory carry over unchanged."""
    if version['executable_sha256'] != us['original_executable_sha256']:
        raise ValueError('Identity alias needs the same executable')
    rows = [dict(name=f['name'], source_path=bodies[f['name']][0], us_address=f['address'],
                 **{k: f[k] for k in ('address', 'size', 'target_sha256', 'rodata', 'compiler',
                                      'compiler_extra_flags', 'assembler_flags') if k in f})
            for f in us['functions'] if f['name'] in bodies]
    inventory = read_json(ROOT / us['function_inventory'])
    inventory = dict(inventory, version=version['version'])
    keep = lambda items, keys: [{k: x[k] for k in keys if k in x} for x in items]
    return (rows, keep(us.get('external_functions', []), ('name', 'address')),
            keep(us.get('global_symbols', []), ('name', 'address', 'size', 'access_width')), inventory)


def port(version, us, bodies):
    usb, ust = load_exe(US_EXE)
    rb, rt = load_exe(ROOT / version['executable'])
    if sha(rb) != version['executable_sha256']:
        raise ValueError('Regional executable fingerprint mismatch')
    uw, rw = body_words(usb), body_words(rb)
    mapping = align(normalize(uw), normalize(rw))
    ugp, rgp = H(us['global_pointer']), H(version['global_pointer'])
    start, end = H(version['text_start']), H(version['text_end_exclusive'])
    symbols = ([('func', f['name'], H(f['address']), f['size']) for f in us['functions']]
               + [('ext', f['name'], H(f['address']), f.get('size', 4)) for f in us.get('external_functions', [])]
               + [('data', g['name'], H(g['address']), g['size']) for g in us.get('global_symbols', [])])
    globals_ = {g['name']: g for g in us.get('global_symbols', [])}
    bindings, rows, report = {}, [], collections.Counter()
    for f in us['functions']:
        name, a, size = f['name'], H(f['address']), f['size']
        if name not in bodies:
            report['no_body'] += 1
            continue
        q, n = (a - ust) // 4, size // 4
        first = next((i for i in range(q, q + n) if i in mapping), None)
        if first is None:
            report['absent'] += 1
            continue
        r0 = mapping[first] - (first - q)
        if r0 < 0 or r0 + n > len(rw):
            report['absent'] += 1
            continue
        kind, diffs = classify_pair(uw[q:q + n], rw[r0:r0 + n])
        if kind == 'imm_only' and name in LINE_VARIANTS:
            kind = 'line_variant'
        if kind not in ('identical', 'relocated', 'line_variant'):
            report['differs'] += 1
            continue
        R = rt + 4 * r0
        regional = {(i, k): t for i, k, t in relocs(rw[r0:r0 + n], R, rgp)}
        local, problem = {}, None
        for i, k, t in relocs(uw[q:q + n], a, ugp):
            if k == 'j' and a <= t < a + size:
                continue
            target = regional.get((i, k))
            if target is None:
                problem = 'relocation pair missing'
                break
            if f.get('rodata') and t == H(f['rodata']['address']):
                local['__rodata__'] = ('rodata', target)
                continue
            hits = [s for s in symbols if s[2] <= t < s[2] + max(s[3], 1) and s[1] != name]
            exact = [s for s in hits if s[2] == t]
            for sym_kind, sym, base, _ in exact or hits:
                value = target - (t - base)
                if local.get(sym, (sym_kind, value))[1] != value or bindings.get(sym, (sym_kind, value))[1] != value:
                    problem = 'inconsistent binding ' + sym
                if sym_kind in ('func', 'ext') and not start <= value < end:
                    problem = 'callee outside the regional code scope ' + sym
                if sym_kind == 'data' and value % globals_[sym].get('access_width', 4):
                    problem = 'misaligned data binding ' + sym
                local[sym] = (sym_kind, value)
        if f.get('rodata') and '__rodata__' not in local:
            problem = 'read-only data slot not located'
        if problem:
            report['blocked'] += 1
            print(version['version'], name, problem)
            continue
        row = dict(name=name, source_path=bodies[name][0], us_address=f['address'], address='0x%08X' % R, size=size,
                   target_sha256=sha(rb[0x800 + 4 * r0:0x800 + 4 * r0 + size]))
        for key in ('compiler', 'compiler_extra_flags', 'assembler_flags'):
            if key in f:
                row[key] = f[key]
        if f.get('rodata'):
            ro = f['rodata']
            ra = local.pop('__rodata__')[1]
            row['rodata'] = dict(address='0x%08X' % ra, size=ro['size'],
                                 target_sha256=sha(rb[0x800 + ra - rt:0x800 + ra - rt + ro['size']]))
        bindings.update(local)
        rows.append(row)
        report[kind] += 1
    names = {r['name'] for r in rows}
    externals = [dict(name=s, address='0x%08X' % v) for s, (k, v) in sorted(bindings.items())
                 if k in ('func', 'ext') and s not in names]
    data = []
    for s, (k, v) in sorted(bindings.items()):
        if k == 'data':
            g = {key: globals_[s][key] for key in ('size', 'access_width') if key in globals_[s]}
            data.append(dict(name=s, address='0x%08X' % v, **g))
    # Inventory: provisional regional entries plus every candidate's start and end.
    base = read_json(ROOT / version['seed_inventory'])
    entries = {H(e['address']): dict(e) for e in base['entries']}
    for row in rows:
        R, E = H(row['address']), H(row['address']) + row['size']
        for inner in [x for x in entries if R < x < E]:
            del entries[inner]
        for other in [x for x, e in entries.items() if e['name'] == row['name'] and x != R]:
            entries[other]['name'] = 'sub_%08X' % other
        entry = entries.setdefault(R, dict(address='0x%08X' % R, evidence=[]))
        entry['name'] = row['name']
        entry['evidence'] = sorted(set(entry.get('evidence', [])) | {'regional_counterpart_of_published_us_c'})
        if E < end and E not in entries:
            entries[E] = dict(address='0x%08X' % E, name='unidentified_code_%08X' % E,
                              evidence=['unidentified_boundary_after_shared_C_function'])
    inventory = dict(version=version['version'], original_executable_sha256=version['executable_sha256'],
                     text_start=version['text_start'], text_end_exclusive=version['text_end_exclusive'],
                     status='Provisional regional spans; not a final function census.',
                     entries=[entries[k] for k in sorted(entries)])
    print(version['version'], dict(report))
    return rows, externals, data, inventory


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', action='append')
    parser.add_argument('--prune', action='store_true', help='Keep only rows match_regional.py rebuilt exactly')
    args = parser.parse_args(argv)
    us = read_config(US_CONFIG)
    bodies = source_bodies()
    for version in load_versions(args.version):
        path = FUNCTIONS / (version['version'] + '.json')
        if args.prune:
            ledger = read_json(path)
            built = {r['name']: r for r in read_json(BUILD / version['version'] / 'build.json')['functions']}
            kept = [f for f in ledger['functions'] if built.get(f['name'], {}).get('exact')]
            dropped = [f['name'] for f in ledger['functions'] if f not in kept]
            ledger['functions'] = kept
            ledger['verified_functions'], ledger['verified_bytes'] = len(kept), sum(f['size'] for f in kept)
            write_json(path, ledger)
            print(version['version'], 'kept', len(kept), 'dropped', dropped)
            continue
        if version.get('identity_alias_of') == us['version']:
            rows, externals, data, inventory = identity(version, us, bodies)
        else:
            rows, externals, data, inventory = port(version, us, bodies)
        write_json(INVENTORY / (version['version'] + '.json'), inventory)
        write_json(path, dict(version=version['version'], executable_sha256=version['executable_sha256'],
                              verified_us_commit=us_commit(), functions=rows, external_functions=externals,
                              global_symbols=data, verified_functions=len(rows),
                              verified_bytes=sum(r['size'] for r in rows)))


if __name__ == '__main__':
    main()