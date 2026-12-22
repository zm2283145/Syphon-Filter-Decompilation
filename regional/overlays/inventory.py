"""List every function in a regional overlay bank: python3 regional/overlays/inventory.py --write [--version V]

The US overlay ledgers name every routine of each bank. A regional bank can move, resize, add or drop
routines, so its own total needs its own list. This tool reads the original OVL files locally:

1. Boundaries: walk the code from its first routine. A routine ends at the first `jr ra` (plus delay
   slot) that no earlier branch, jump or switch-table entry in it passes. `check_us` runs the same walk
   on the 17 US banks and must reproduce all 522 ledger boundaries, or nothing is written.
2. Code range: the first routine is the last stack-frame prologue before the first end found by the
   walk (or, for a US routine without a frame, the US size back from that end). The walk stops after
   as many routines as follow in US order; the bytes behind them must not continue the code.
3. Names: regional and US routines are aligned in order by the similarity of their instructions. A
   regional routine with no US partner is listed as region-only and stays in that release's total.

Sizes count code only. The remaining bytes of a bank are data and are not classified here."""
import argparse
import difflib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(Path(__file__).resolve().parent)]
import regional_lib as rl

OUTPUT = 'regional/overlays/inventory'
REGIONAL_ONLY = 'regional/overlays/regional_only.json'
US = ROOT / 'config/overlay_matching/SCUS_942.40_MAIN'
H = lambda s: int(s, 16)
BRANCHES = {1, 4, 5, 6, 7}


def words(raw):
    return struct.unpack('<%dI' % (len(raw) // 4), raw[:len(raw) // 4 * 4])


def signed(value):
    return value - 0x10000 if value & 0x8000 else value


def switch_targets(w, load, start, k):
    """Table entries of the `jr reg` at word k: lui/lw base and sltiu bound just before it."""
    reg = w[k] >> 21 & 31
    for z in range(k - 1, max(start, k - 12), -1):
        if w[z] >> 26 == 35 and w[z] >> 16 & 31 == reg:
            high = next((w[q] & 0xffff for q in range(z - 1, max(start, z - 8), -1) if w[q] >> 26 == 15), None)
            bound = next((w[q] & 0xffff for q in range(k - 1, max(start, k - 24), -1) if w[q] >> 26 == 11), None)
            if high is None or bound is None:
                return []
            table = ((high << 16) + signed(w[z] & 0xffff) - load) // 4
            return [(w[t] - load) // 4 for t in range(table, table + bound) if 0 <= t < len(w)]
    return []


def end_of(w, load, start):
    """Word index after the routine that starts at word index start, or None."""
    far = start
    for k in range(start, len(w)):
        op, targets = w[k] >> 26, []
        if op in BRANCHES:
            targets = [k + 1 + signed(w[k] & 0xffff)]
        elif op == 2:
            targets = [((0x80000000 | (w[k] & 0x3ffffff) << 2) - load) // 4]
        elif op == 0 and w[k] & 0x3f == 8:
            if w[k] >> 21 & 31 != 31:
                targets = switch_targets(w, load, start, k)
            elif far <= k + 1:
                return k + 2
        far = max([far] + [t for t in targets if start <= t < len(w)])
    return None


def us_bank(bank):
    unit = rl.read_json(US / (bank + '.json'))
    raw = (ROOT / unit['input']).read_bytes()
    if rl.sha(raw) != unit['file_sha256']:
        raise ValueError('US overlay changed: ' + bank)
    load = H(unit['load_address'])
    return load, words(raw), sorted((H(f['address']) - load, f['size'], f['name']) for f in unit['functions'])


def check_us(banks):
    total = 0
    for bank in banks:
        load, w, rows = us_bank(bank)
        for offset, size, name in rows:
            if end_of(w, load, offset // 4) != (offset + size) // 4:
                raise ValueError(f'The boundary walk differs from the US ledger: {bank} {name}')
            total += 1
    return total


def shape(w, offset, size):
    """Instruction words without the fields that move between releases."""
    out = []
    for x in w[offset // 4:(offset + size) // 4]:
        op = x >> 26
        out.append(op << 26 if op in (2, 3, 15) else x & 0xffff0000 if op in BRANCHES or op >= 8 else x)
    return out


def similarity(a, b):
    if not a or not b or max(len(a), len(b)) > 4 * min(len(a), len(b)) + 8:
        return 0.0
    return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


def align(us, regional):
    """Best order-preserving pairing: (us index or None) for each regional routine."""
    n, m = len(us), len(regional)
    score = [[0.0] * (m + 1) for _ in range(n + 1)]
    pair = {}
    for i in range(1, n + 1):
        for j in range(max(1, i - 6), min(m, i + 6) + 1):
            pair[i, j] = similarity(us[i - 1], regional[j - 1])
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            score[i][j] = max(score[i - 1][j], score[i][j - 1], score[i - 1][j - 1] + pair.get((i, j), -9))
    result, i, j = [None] * m, n, m
    while i and j:
        s = pair.get((i, j), -9)
        if s > 0.3 and abs(score[i][j] - score[i - 1][j - 1] - s) < 1e-9:
            result[j - 1], i, j = (i - 1, round(s, 3)), i - 1, j - 1
        elif score[i][j] == score[i - 1][j]:
            i -= 1
        else:
            j -= 1
    return result


def first_routine(w, load, us_load, us_words, us_rows):
    """Offset of the first routine: the walk from any point inside it finds the same end."""
    offset, size, _ = us_rows[0]
    framed = us_words[offset // 4] >> 16 == 0x27bd
    second = shape(us_words, us_rows[1][0], us_rows[1][1]) if len(us_rows) > 1 else None
    best = None
    for start in range(0, len(w)):  # every end of a routine whose successor looks like the second US routine
        if w[start] != 0x03e00008:
            continue
        end = start + 2
        while end < len(w) and w[end] == 0:
            end += 1
        stop = end_of(w, load, end) if end < len(w) else None
        if stop is None:
            continue
        value = similarity(second, shape(w, 4 * end, 4 * (stop - end)))
        if value > 0.6 and (best is None or value > best[0] + 0.05):
            best = value, start + 2
    if best is None:
        raise ValueError('The first routine was not found')
    end = best[1]
    if framed:
        # the closest prologue whose own walk ends here
        for k in range(end - 1, -1, -1):
            if w[k] >> 16 == 0x27bd and w[k] & 0x8000 and end_of(w, load, k) == end:
                return 4 * k
        raise ValueError('The first routine has no prologue')
    # No stack frame at the US entry: take the US size back from the end, or a frame that PAL added there.
    spots = [4 * end - size] + [4 * k for k in range(max(0, end - size // 2), end) if w[k] >> 16 == 0x27bd and w[k] & 0x8000]
    want = shape(us_words, offset, size)
    return max((s for s in spots if s >= 0 and end_of(w, load, s // 4) == end),
               key=lambda s: similarity(want, shape(w, s, 4 * end - s)))


def bank_inventory(version, bank, load):
    us_load, us_words, us_rows = us_bank(bank)
    raw = (ROOT / 'analysis' / version['build'] / f'extracted/BIN/{bank}.OVL').read_bytes()
    w = words(raw)
    start = first_routine(w, load, us_load, us_words, us_rows)
    # A release can have a routine of its own before the first US one: a prologue whose walk ends exactly there.
    for k in range(start // 4 - 1, -1, -1):
        if w[k] >> 16 == 0x27bd and w[k] & 0x8000 and end_of(w, load, k) == start // 4:
            start = 4 * k
            break
    us_shapes = [shape(us_words, o, s) for o, s, _ in us_rows]
    rows, i, limit = [], start // 4, len(us_rows) + 6
    while i < len(w) and len(rows) < limit:
        end = end_of(w, load, i)
        if end is None or end - i > 4000:
            break
        rows.append((4 * i, 4 * (end - i)))
        i = end
        while i < len(w) and w[i] == 0:
            i += 1
    pairs = align(us_shapes, [shape(w, o, s) for o, s in rows])
    last = max(k for k, p in enumerate(pairs) if p and p[0] == max(q[0] for q in pairs if q))
    rows, pairs = rows[:last + 1], pairs[:last + 1]
    functions = []
    for (offset, size), pair in zip(rows, pairs):
        row = dict(address='0x%08x' % (load + offset), file_offset=offset, size=size,
                   target_sha256=rl.sha(raw[offset:offset + size]))
        if pair:
            row.update(name=us_rows[pair[0]][2], us_size=us_rows[pair[0]][1], similarity=pair[1])
        else:
            known = [r for r in rl.read_json(ROOT / REGIONAL_ONLY)['routines'] if r['bank'] == bank
                     and version['version'] in r['versions'] and r['after'] == (functions[-1]['name'] if functions else None)]
            row.update(name=known[0]['name'] if known else f'{bank.capitalize()}Regional_{load + offset:08X}', region_only=True)
        functions.append(row)
    used = {p[0] for p in pairs if p}
    return dict(bank=bank, load_address='0x%08x' % load, file_sha256=rl.sha(raw), file_bytes=len(raw),
                code_start=start, code_end=rows[-1][0] + rows[-1][1], functions=functions,
                us_routines_absent=[us_rows[i][2] for i in range(len(us_rows)) if i not in used])


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--version', action='append')
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    from prove_banks import PAL, load_addresses
    banks = sorted(p.stem for p in US.glob('*.json'))
    print('US boundaries reproduced:', check_us(banks))
    for version in rl.load_versions(args.version or PAL):
        loads = load_addresses(version, banks)
        result = [bank_inventory(version, bank, loads[bank]) for bank in banks]
        for b in result:
            print(version['version'], b['bank'], len(b['functions']), sum(f['size'] for f in b['functions']),
                  'region-only', [(f['name'], f['size']) for f in b['functions'] if f.get('region_only')],
                  'absent', b['us_routines_absent'],
                  'weak', [(f['name'], f['similarity']) for f in b['functions'] if f.get('similarity', 1) < 0.6])
        print(version['version'], 'total', sum(len(b['functions']) for b in result),
              sum(f['size'] for b in result for f in b['functions']))
        if args.write:
            path = ROOT / OUTPUT / (version['version'] + '.json')
            path.parent.mkdir(exist_ok=True)
            path.write_text(json.dumps(dict(schema_version=1, version=version['version'], tool='regional/overlays/inventory.py',
                                            banks=result), indent=1) + '\n', newline='\n')


if __name__ == '__main__':
    main()