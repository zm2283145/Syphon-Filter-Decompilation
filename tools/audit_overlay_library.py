"""Audit credited overlay rows against whole PsyQ library modules placed in each bank.

Library code can sit in an overlay under a game-side name. For every bank this finds each
PsyQ 4.3 LIB module whose whole .text (>= 64 bytes) is placed in the authenticated raw bank
(relocation-aware, as tools/sdk_functions.py: unrelocated words equal retail, relocated words
keep their instruction bits) and fails if any credited overlay matching row lies
inside such a placement (each version's rows are in the overlay_matching_inventory of its matching config).
Short single-routine modules (< 64 B, e.g. a generic call wrapper)
are not placement evidence. Rows recorded under a unit's library_routines are not credited.

Usage (local; needs the raw banks under analysis/ and SF_PSYQ_LIB):
    python tools/audit_overlay_library.py [--version SCUS_942.40_MAIN] [BANK ...]
"""
import argparse
import json
import os
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from overlay_inventory import load_inventory  # noqa: E402

KEEP = {0x4A: 0xFC000000, 0x52: 0xFFFF0000, 0x54: 0xFFFF0000, 0x64: 0xFFFF0000, 0x10: 0}
MIN_MODULE = 64


def words(data):
    return [struct.unpack_from('<I', data, i)[0] for i in range(0, len(data) // 4 * 4, 4)]


def library_sections(lib_dir):
    import psyq_lib
    out = []
    for path in sorted(Path(lib_dir).iterdir()):
        if path.suffix.upper() != '.LIB':
            continue
        for module in psyq_lib.parse_lib(path.read_bytes()):
            for sid, sec in module.obj.sections.items():
                if sec.name != '.text' or len(sec.data) < MIN_MODULE:
                    continue
                w = words(bytes(sec.data))
                mask = [0xFFFFFFFF] * len(w)
                for offset, kind, _ in sec.patches:
                    if offset // 4 < len(mask):
                        mask[offset // 4] &= KEEP.get(kind, 0)
                out.append((f'{path.name.upper()}:{module.name}', w, mask))
    return out


def placements(raw_words, load, sections):
    """Return [(start, end, module)] for every whole-module placement in the bank words."""
    first = {}
    for i, w in enumerate(raw_words):
        first.setdefault(w, []).append(i)
    found = []
    for name, w, mask in sections:
        if len(w) * 4 < MIN_MODULE:
            continue
        k = next((q for q in range(len(w)) if mask[q] == 0xFFFFFFFF), None)
        if k is None:
            continue
        for i in first.get(w[k], []):
            s = i - k
            if 0 <= s and s + len(w) <= len(raw_words) and all(
                    ((raw_words[s + q] ^ w[q]) & mask[q]) == 0 for q in range(len(w))):
                found.append((load + 4 * s, load + 4 * (s + len(w)), name))
    return sorted(found)


def library_rows(functions, found):
    """Credited rows lying wholly or partly inside a placed library module."""
    bad = []
    for fn in functions:
        a = int(fn['address'], 16)
        hit = [m for s, e, m in found if s < a + fn['size'] and a < e]
        if hit:
            bad.append((fn['name'], fn['address'], fn['size'], hit[0]))
    return bad


def matching_inventory(version):
    """The overlay matching inventory of a version: one file per version, named by its matching config."""
    for path in [ROOT / 'config/ps1_matching.json', *sorted((ROOT / 'config/versions').glob('*.json'))]:
        config = json.loads(path.read_text())
        if config.get('version') == version and config.get('overlay_matching_inventory'):
            return config['overlay_matching_inventory']
    sys.exit(f'{version} has no matching config with an overlay_matching_inventory')

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--version', default='SCUS_942.40_MAIN')
    parser.add_argument('banks', nargs='*')
    args = parser.parse_args()
    lib_dir = os.environ.get('SF_PSYQ_LIB')
    if not lib_dir or not Path(lib_dir).is_dir():
        sys.exit('SF_PSYQ_LIB must name the PsyQ 4.3 LIB directory')
    sections = library_sections(lib_dir)
    scopes = {s['id']: s for s in json.loads((ROOT / 'config/overlay_scopes.json').read_text())['versions'][args.version]}
    units = load_inventory(matching_inventory(args.version), ROOT)['versions'][args.version]
    failed = checked = 0
    for unit in units:
        if args.banks and unit['id'] not in args.banks:
            continue
        scope = scopes[unit['id']]
        found = placements(words((ROOT / scope['input']).read_bytes()), int(scope['load_address'], 16), sections)
        bad = library_rows(unit['functions'], found)
        checked += len(unit['functions'])
        for s, e, m in found:
            print(f"{unit['id']}: {m} placed at {s:#010x}-{e:#010x} ({e - s} B)")
        for name, address, size, module in bad:
            print(f"FAIL {unit['id']} {name} {address} {size} B lies in {module}")
        failed += len(bad)
    print(f'{checked} credited overlay rows checked; {failed} inside placed PsyQ library modules')
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()