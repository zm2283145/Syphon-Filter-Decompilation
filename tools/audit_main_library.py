"""Audit: no PsyQ library routine is credited as game C or game assembly in MAIN.

CI mode (no SDK needed) checks every config/ps1_matching.json `functions` row (game C and
authored assembly) against config/sdk_functions.json (routines credited in SDK scope) and the
PsyQ code ranges in config/main_data.json (`sdk_code_ranges`). A row fails when it
  * overlaps a routine credited in SDK scope,
  * has the name of a routine credited in SDK scope, or
  * lies inside a PsyQ code range without an ALLOWED entry that records the evidence.

Local mode (SF_PSYQ_LIB or --lib, plus the retail executable) also scans the retail bytes of
every row against the PsyQ 4.3 library objects, relocation fields masked as in
tools/sdk_functions.py:
  * a body equal to the start of a library routine of the same name fails;
  * a full body equal to library code of another name fails when it is 16 bytes or more, starts at
    the start of that library routine (any offset from 64 bytes up) and every call in the matched library code reaches the retail address of its SDK-scope callee
    (shorter or unverified matches are generic wrapper shapes such as jal + jr ra, not identity);
  * a library routine of 64 bytes or more found whole inside a row, with its calls verified the
    same way, fails;
  * every whole PsyQ module (64 bytes or more) placed in MAIN must lie inside a PsyQ code range.
Rows in ALLOWED are exempt and carry their evidence. Library routines belong in SDK scope
(config/sdk_functions.json, tools/sdk_functions.py).

Usage: python tools/audit_main_library.py [--lib DIR] [--image PATH]
"""
import argparse
import json
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
LOAD = 0x80010000
MIN_OTHER_NAME = 16
MIN_INSIDE = 64
ALLOWED = {
    'CDPosToLong': 'Game-side copy at 0x800C610C (prototype SIPHON.MAP name CDPosToLong, sound code) whose 128-byte '
                   'body equals LIBCD CdPosToInt / LIBDS DsPosToInt; the library routine itself is linked separately '
                   'at 0x800EDB24 inside the PsyQ block, and no PsyQ module is placed outside the PsyQ code range, '
                   'so this is a copy compiled with the game, not the library routine.',
}


def load(name):
    return json.loads((ROOT / 'config' / name).read_text(encoding='utf-8'))


def sdk_code_ranges(main_data):
    return [(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in main_data['sdk_code_ranges']]


def ci_errors(rows, sdk_rows, ranges, allowed=ALLOWED):
    errors = []
    sdk = [(int(r['address'], 16), int(r['address'], 16) + r['size'], r['name']) for r in sdk_rows]
    names = {r['name'] for r in sdk_rows} | {r.get('symbol') for r in sdk_rows}
    for row in rows:
        a = int(row['address'], 16)
        e = a + row['size']
        name = row['name']
        for s, t, n in sdk:
            if a < t and s < e:
                errors.append(f"{name} {row['address']}: overlaps SDK-scope routine {n}")
        if name in names:
            errors.append(f"{name} {row['address']}: has the name of an SDK-scope routine")
        if name not in allowed:
            for s, t in ranges:
                if a < t and s < e:
                    errors.append(f"{name} {row['address']}: inside the PsyQ code range 0x{s:08X}-0x{t:08X}")
    return errors


class Library:
    def __init__(self, lib_dir, addresses):
        import sdk_functions
        keep = sdk_functions.KEEP
        self.addresses = addresses
        self.routines = []
        for (lib, module, name), (data, patches, xrefs, xdefs) in sdk_functions.library_routines(lib_dir).items():
            n = len(data) // 4
            if n < 2:
                continue
            mask = [0xFFFFFFFF] * n
            calls = {}
            for off, kind, expr in patches:
                if off // 4 < n:
                    mask[off // 4] &= keep.get(kind, 0)
                    if kind == 0x4A:
                        target = None
                        if expr[0] == 'sym':
                            target = xrefs.get(expr[1]) or (xdefs.get(expr[1]) or (None,))[0]
                        calls[off // 4] = target
            self.routines.append((f'{lib}/{module}/{name}', name, struct.unpack_from(f'<{n}I', data), mask, calls))
        self.index = {}
        for ri, (_, _, words, mask, _) in enumerate(self.routines):
            for i, (w, m) in enumerate(zip(words, mask)):
                if m == 0xFFFFFFFF and w not in (0, 0x03E00008):
                    self.index.setdefault(w, []).append((ri, i))
        self.by_name = {}
        for ri, r in enumerate(self.routines):
            self.by_name.setdefault(r[1], []).append(ri)

    @staticmethod
    def _equal(words, lw, lm, start):
        return (start >= 0 and start + len(words) <= len(lw)
                and all(((lw[start + j] ^ w) & lm[start + j]) == 0 for j, w in enumerate(words)))

    def _calls_verified(self, words, calls, lo, hi, shift):
        """Every call in library words [lo, hi) reaches its SDK-scope callee; retail word = words[i - shift]."""
        for i, target in calls.items():
            if lo <= i < hi:
                address = self.addresses.get(target)
                if address is None or (((words[i - shift] & 0x3FFFFFF) << 2) | 0x80000000) != address:
                    return False
        return True

    def same_name(self, name, words):
        return [self.routines[ri][0] for ri in self.by_name.get(name, [])
                if self._equal(words, self.routines[ri][2], self.routines[ri][3], 0)]

    def other_name(self, name, words):
        hits = set()
        for k, w in enumerate(words):
            for ri, i in self.index.get(w, []):
                label, lname, lw, lm, calls = self.routines[ri]
                s = i - k
                if lname != name and (s == 0 or len(words) * 4 >= MIN_INSIDE) and self._equal(words, lw, lm, s) and self._calls_verified(
                        words, calls, s, s + len(words), s):
                    hits.add(f'{label}+0x{s * 4:X}')
        return sorted(hits)

    def inside(self, words):
        hits = set()
        for label, _, lw, lm, calls in self.routines:
            n = len(lw)
            if n * 4 < MIN_INSIDE or n > len(words):
                continue
            k = next((q for q in range(n) if lm[q] == 0xFFFFFFFF and lw[q] not in (0, 0x03E00008)), None)
            if k is None:
                continue
            for j in range(k, len(words) - n + k + 1):
                if words[j] == lw[k] and self._equal(words[j - k:j - k + n], lw, lm, 0) and self._calls_verified(
                        words, calls, 0, n, k - j):
                    hits.add(f'{label}@+0x{(j - k) * 4:X}')
        return sorted(hits)


def module_errors(lib_dir, image, ranges):
    import audit_overlay_library
    found = audit_overlay_library.placements(audit_overlay_library.words(image[0x800:]), LOAD,
                                             audit_overlay_library.library_sections(lib_dir))
    return [f'PsyQ module {m} placed at 0x{s:08X}-0x{e:08X} outside the PsyQ code ranges'
            for s, e, m in found if not any(lo <= s and e <= hi for lo, hi in ranges)], len(found)


def local_errors(lib_dir, image, rows, sdk_rows, ranges, allowed=ALLOWED):
    addresses = {r['symbol']: int(r['address'], 16) for r in sdk_rows}
    library = Library(lib_dir, addresses)
    errors, placed = module_errors(lib_dir, image, ranges)
    for row in rows:
        a, size, name = int(row['address'], 16), row['size'], row['name']
        o = 0x800 + a - LOAD
        words = struct.unpack_from(f'<{size // 4}I', image, o)
        same = library.same_name(name, words)
        if same:
            errors.append(f"{name} {row['address']}: equals library routine {same[0]}")
        if name in allowed:
            continue
        if size >= MIN_OTHER_NAME:
            other = library.other_name(name, words)
            if other:
                errors.append(f"{name} {row['address']}: {size}-byte body equals library code {other[0]}")
        if size >= MIN_INSIDE:
            inner = library.inside(words)
            if inner:
                errors.append(f"{name} {row['address']}: contains library routine {inner[0]}")
    return errors, placed


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--lib', default=os.environ.get('SF_PSYQ_LIB'))
    parser.add_argument('--image', default=str(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40'))
    args = parser.parse_args()
    rows = load('ps1_matching.json')['functions']
    sdk_rows = load('sdk_functions.json')['functions']
    ranges = sdk_code_ranges(load('main_data.json'))
    errors = ci_errors(rows, sdk_rows, ranges)
    scanned = placed = 0
    if args.lib and Path(args.lib).is_dir() and Path(args.image).is_file():
        more, placed = local_errors(args.lib, Path(args.image).read_bytes(), rows, sdk_rows, ranges)
        errors += more
        scanned = len(rows)
    for e in errors:
        print('LIBRARY AS GAME CODE:', e)
    print(json.dumps({'main_library_audit_errors': len(errors), 'rows': len(rows),
                      'byte_scanned_rows': scanned, 'placed_modules': placed}))
    if errors:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
