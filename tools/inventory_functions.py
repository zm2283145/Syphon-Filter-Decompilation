"""Build a provisional retail entry inventory from upstream and local research.

Output is authored address/evidence metadata, never original code or a map dump.
Entry-to-entry spans may include padding or still-unidentified functions. They
are a coverage inventory, not a proven whole-game function census.
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re

from organize_xport import TOKEN, functions

ROOT = Path(__file__).resolve().parents[1]
MARKER = re.compile(r'FUNCTION_MARKER\(0x([0-9A-Fa-f]+)u?,\s*"SCUS_942\.40"\)')
STUB = re.compile(r'^XPORT_LINK_STUB\((\w+),\s*0x([0-9A-Fa-f]+)u?,\s*"SCUS_942\.40"\)', re.M)


def imported_entries(root, start, end):
    entries = {}
    for path in sorted((root / 'src/xport').rglob('*.c')):
        text = path.read_text()
        clean = TOKEN.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m.group())
                          if m.group().startswith(('//', '/*')) else m.group(), text)
        found = []
        for fn in functions(text):
            marker = MARKER.search(clean[fn['start']:fn['end']])
            if marker:
                found.append((int(marker[1], 16), fn['name'], 'upstream_definition'))
        found.extend((int(m[2], 16), m[1], 'upstream_link_stub') for m in STUB.finditer(clean))
        for address, name, evidence in found:
            if start <= address < end:
                row = entries.setdefault(address, dict(names=set(), evidence=set()))
                row['names'].add(name.removeprefix('sf_'))
                row['evidence'].add(evidence)
    return entries


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--comparison', type=Path, default=ROOT / 'analysis/comparison')
    parser.add_argument('--exe', type=Path, default=ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    args = parser.parse_args()
    config = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    summary = json.loads((args.comparison / 'summary.json').read_text())
    canonical = config['original_executable_sha256']
    if summary['retail_exe_sha256'] != canonical or hashlib.sha256(args.exe.read_bytes()).hexdigest() != canonical:
        raise ValueError('Inventory requires the canonical retail executable and matching research')
    entries = imported_entries(ROOT, start, end)
    imported_count = len(entries)
    accepted = {'exact_unique', 'relocation_unique_candidate', 'relocation_edge_corroborated_candidate',
                'short_span_multi_caller_candidate', 'short_span_callee_corroborated_candidate'}
    for row in csv.DictReader((args.comparison / 'core_code_matches.csv').open()):
        if not row['retail_address'] or row['status'] not in accepted:
            continue
        address = int(row['retail_address'], 16)
        if not start <= address < end or address % 4:
            raise ValueError('Research entry lies outside main-core code')
        entry = entries.setdefault(address, dict(names=set(), evidence=set()))
        entry['evidence'].add('prototype_' + row['status'])
    result, names = [], set()
    for address, row in sorted(entries.items()):
        name = sorted(row['names'], key=lambda n: (n.startswith('sub_'), n))[0] if row['names'] else f'sub_{address:08X}'
        if name in names:
            name += f'_{address:08X}'
        names.add(name)
        result.append(dict(address=f'0x{address:08X}', name=name, evidence=sorted(row['evidence'])))
    out = dict(version=config['version'], original_executable_sha256=canonical,
               text_start=config['text_start'], text_end_exclusive=config['text_end_exclusive'],
               status='Provisional main-core entry spans; endpoints are not fully recovered function boundaries. Overlays excluded.',
               imported_entry_count=imported_count, prototype_candidate_only_count=len(entries)-imported_count,
               entries=result)
    target = ROOT / config['function_inventory']
    target.write_text(json.dumps(out, indent=2) + '\n', newline='\n')
    print(f'Wrote {len(entries)} provisional entries: {imported_count} upstream entries plus {len(entries)-imported_count} prototype-only candidates.')


if __name__ == '__main__':
    main()
