"""Audit per-function .text alignment fill in the local matching build.

The pinned assembler pads each compiled C function's .text section to 16 bytes, while retail packs
functions at 4-byte alignment. tools/matching.py compares and credits only the function symbol's own
bytes (the row's size); the fill after it is a build artifact of every row and is never credited.
This audit lists every credited row whose linked .text is longer than its size and fails if any of
those extra bytes is not zero, so the rule cannot hide real code. See docs/BYTEMATCH.md.

Usage (after tools/matching.py has built local/build/ps1): python tools/audit_text_padding.py [--list]
"""
import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))


def text_overrun(elf, name, size):
    """Return the bytes of the function's code section after its own `size` bytes."""
    symbols = [s for s in elf['symbols'] if s['name'] == name and s['type'] == 2]
    if len(symbols) != 1:
        raise ValueError(f'{name}: expected one function symbol')
    section = elf['sections'][symbols[0]['section']]
    offset = symbols[0]['value'] - section['address'] if elf['type'] == 2 else symbols[0]['value']
    if symbols[0]['size'] != size or offset < 0 or offset + size > section['size']:
        raise ValueError(f'{name}: function symbol does not span its credited size')
    return bytes(section['data'][offset + size:])


def audit(rows):
    """rows: iterable of (name, size, overrun bytes). Returns (padded rows, violations)."""
    padded, bad = [], []
    for name, size, tail in rows:
        if tail:
            padded.append((name, size, len(tail)))
            if any(tail):
                bad.append(name)
    return padded, bad


def build_rows(config, build):
    from elf32 import read_elf
    for fn in config['functions']:
        if fn.get('asm_source'):
            continue
        elf = build / fn['name'] / 'function.elf'
        if not elf.exists():
            raise FileNotFoundError(f'{elf}: run tools/matching.py first')
        yield fn['name'], fn['size'], text_overrun(read_elf(elf), fn['name'], fn['size'])


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--config', default='config/ps1_matching.json')
    parser.add_argument('--list', action='store_true', help='print every padded row')
    args = parser.parse_args()
    config = json.loads((ROOT / args.config).read_text())
    from matching import build_directory
    build = build_directory(config)
    padded, bad = audit(build_rows(config, build))
    if args.list:
        for name, size, extra in padded:
            print(f'{name}\t{size}\t+{extra}')
    total = sum(1 for f in config['functions'] if not f.get('asm_source'))
    print(f'{len(padded)} of {total} C rows have per-function .text alignment fill past their size; '
          f'{len(bad)} with non-zero fill')
    if bad:
        print('NON-ZERO FILL: ' + ', '.join(bad))
        sys.exit(1)


if __name__ == '__main__':
    main()