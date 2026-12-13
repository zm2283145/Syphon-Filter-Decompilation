"""Audit and count forced C matches (owner decision 2026-12-13).

A forced match is a byte-exact C row that only matches with a construct that steers the compiler rather than
expressing the original program: register hints, empty asm barriers or keep-lives, shaping/dummy locals,
`volatile` on ordinary variables, duplicate externs/aliases used to steer, hand-computed offset arithmetic or
dummy call arguments. Such rows are allowed as a last resort, but they must say so:

* the ps1_matching.json or overlay_matching.json row carries "forced_match": [construct, ...] using the
  vocabulary below (`block_barrier` is an empty `do { } while (0)`, loop or block used as a scheduling
  barrier), and
* the source has a `FORCED:` comment in or immediately before the function.

This audit validates the field, requires the comment, fails when a row that is not grandfathered uses a
mechanically detectable construct (empty asm statement, register asm hint, `volatile`, empty
`do { } while (0)` or empty `for` loop) without declaring it, and prints clean/forced/asm totals for MAIN and the US 1.0 overlays. Rows credited
before the decision are listed in GRANDFATHERED and are not relabelled here. See docs/BYTEMATCH.md.

C with original inline asm (orchestrator ruling 2026-12-13): an overlay row whose original used inline asm for a few
instructions C cannot produce declares "original_inline_asm": <kind> with "original_inline_asm_ranges":
[["0xSTART", "0xEND"], ...] (retail addresses, end exclusive, inside the row). The only kind is
scratchpad_stack_switch: the body may emit instructions only through SF_SPAD_STACK_ENTER/LEAVE/LEAVE_WAIT
(include/sf/psx_inline.h). Any other instruction-emitting inline asm in an overlay row is an error. Such rows are
counted on their own line ("OVERLAY C original-inline-asm"), neither clean nor forced C nor asm routines.

Usage: python tools/audit_forced_matches.py [--list]
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from organize_xport import functions  # noqa: E402
from overlay_inventory import load_inventory  # noqa: E402

VOCABULARY = {'register_hint', 'asm_barrier', 'block_barrier', 'shaping_local', 'volatile', 'duplicate_alias',
              'offset_arithmetic', 'dummy_argument'}
DETECTORS = {
    'asm_barrier': re.compile(r'\b(?:__asm__|asm)\s*(?:__volatile__|volatile)?\s*\(\s*""\s*[:)]|\bSF_PS_BARRIER\b'),
    'register_hint': re.compile(r'\bregister\b[^;{}]*\b(?:__asm__|asm)\s*\(\s*"\$'),
    'volatile': re.compile(r'\bvolatile\b'),
    'block_barrier': re.compile(r'\bdo\s*\{\s*\}\s*while\s*\(\s*0\s*\)|\bfor\s*\([^()]*\)\s*;'),
}
# Instruction-emitting inline asm: an asm statement with a non-empty template, or a psx_inline.h macro.
INLINE_ASM = re.compile(r'(?:^|[;{}])\s*(?:__asm__|asm)\s*(?:__volatile__|volatile)?\s*\(\s*"[^"]'
                        r'|\bSF_SPAD_[A-Z0-9_]+\s*\(|\bSF_LOAD_DELAY\s*\(', re.M)
ORIGINAL_INLINE_ASM = {'scratchpad_stack_switch': re.compile(r'\bSF_SPAD_STACK_(?:ENTER|LEAVE|LEAVE_WAIT)\s*\(')}
# Credited rows whose bodies already tripped a detector when the forced_match field was introduced.
# They are not relabelled by this audit (owner decision 2026-12-13); see local survey notes in the PR.
COMMENTS = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
GRANDFATHERED = frozenset(json.loads((ROOT / 'config/forced_match_grandfathered.json').read_text())['rows'])


def detect(body):
    clean = COMMENTS.sub(' ', body)
    return sorted(name for name, rx in DETECTORS.items() if rx.search(clean))


def inline_asm_uses(body):
    clean = COMMENTS.sub(' ', body)
    return [m.group(0).strip(' \t\n;{}') for m in INLINE_ASM.finditer(clean)]


def check_original_inline_asm(row, variants):
    """Errors for an overlay row's instruction-emitting inline asm and its original_inline_asm declaration."""
    name, kind = row['name'], row.get('original_inline_asm')
    uses = [u for body, _ in variants for u in inline_asm_uses(body)]
    if kind is None:
        return [f'{name}: instruction-emitting inline asm {sorted(set(uses))} without original_inline_asm'] if uses else []
    if kind not in ORIGINAL_INLINE_ASM:
        return [f'{name}: original_inline_asm must be one of {sorted(ORIGINAL_INLINE_ASM)}']
    errors = []
    allowed = ORIGINAL_INLINE_ASM[kind]
    if not uses:
        errors.append(f'{name}: original_inline_asm declared but the source emits no inline asm')
    if any(not allowed.match(u) for u in uses):
        errors.append(f'{name}: original_inline_asm {kind} allows only SF_SPAD_STACK_ENTER/LEAVE/LEAVE_WAIT, found {sorted(set(uses))}')
    ranges = row.get('original_inline_asm_ranges')
    start, end = int(row['address'], 16), int(row['address'], 16) + row['size']
    try:
        spans = [(int(a, 16), int(b, 16)) for a, b in ranges]
    except (TypeError, ValueError):
        spans = None
    if not ranges or spans is None or any(a % 4 or b % 4 or not start <= a < b <= end for a, b in spans):
        errors.append(f'{name}: original_inline_asm_ranges must list word-aligned retail [start, end) spans inside the row')
    return errors


def bodies_in(paths):
    found = {}
    for path in paths:
        text = path.read_text(encoding='utf-8')
        previous = 0
        for fn in sorted(functions(text), key=lambda item: item['start']):
            # The lead is the text between the previous function and this one (its header comment).
            found.setdefault(fn['name'], []).append((text[fn['start']:fn['end']], text[previous:fn['start']]))
            previous = fn['end']
    return found


def audit(root=ROOT):
    errors, totals, forced_rows = [], {}, []
    main = json.loads((root / 'config/ps1_matching.json').read_text(encoding='utf-8'))
    main_bodies = bodies_in(sorted((root / 'src/recovered').glob('*.c')))
    groups = [('MAIN', row, main_bodies.get(row['name'], [])) for row in main['functions'] if 'asm_source' not in row]
    for row in main['functions']:
        if 'asm_source' in row:
            t = totals.setdefault('MAIN asm', [0, 0]); t[0] += 1; t[1] += row['size']
    overlay = load_inventory('config/overlay_matching.json', root)
    cache = {}
    for units in overlay['versions'].values():
        for unit in units:
            for row in unit['functions']:
                src = root / row['native_source']
                if src not in cache:
                    cache[src] = bodies_in([src])
                groups.append(('OVERLAY', row, cache[src].get(row['name'], [])))
    for scope, row, variants in groups:
        name, flag = row['name'], row.get('forced_match')
        found = sorted({c for body, _ in variants for c in detect(body)})
        if scope == 'OVERLAY':
            errors.extend(check_original_inline_asm(row, variants))
        elif 'original_inline_asm' in row:
            errors.append(f'{name}: original_inline_asm is reviewed for overlay rows only')
        if flag is not None:
            if not isinstance(flag, list) or not flag or len(set(flag)) != len(flag) or not set(flag) <= VOCABULARY:
                errors.append(f'{name}: forced_match must be a non-empty list drawn from {sorted(VOCABULARY)}')
                continue
            if not any('FORCED:' in body or 'FORCED:' in lead for body, lead in variants):
                errors.append(f'{name}: forced row without a FORCED: source comment')
            if set(found) - set(flag):
                errors.append(f'{name}: forced_match omits detected constructs {sorted(set(found) - set(flag))}')
            forced_rows.append((scope, name, row['size'], flag))
        elif found and name not in GRANDFATHERED:
            errors.append(f'{name}: uses {found} without a forced_match flag')
        if flag is not None:
            key = f'{scope} C forced'
        elif row.get('original_inline_asm') is not None:
            key = f'{scope} C original-inline-asm'
        else:
            key = f'{scope} C clean'
        t = totals.setdefault(key, [0, 0]); t[0] += 1; t[1] += row['size']
    return errors, totals, forced_rows


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--list', action='store_true', help='list every forced row')
    args = parser.parse_args()
    errors, totals, forced_rows = audit()
    if args.list:
        for scope, name, size, flag in forced_rows:
            print(f'{scope} {name} {size} B forced: {", ".join(flag)}')
    for key in sorted(totals):
        print(f'{key}: {totals[key][0]} rows, {totals[key][1]} bytes')
    for error in errors:
        print('ERROR', error)
    print(f'{len(forced_rows)} forced rows; {len(errors)} errors')
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
