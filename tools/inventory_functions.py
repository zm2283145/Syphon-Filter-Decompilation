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

from embedded_assets import noncode_ranges
from organize_xport import TOKEN, functions, masked_c

ROOT = Path(__file__).resolve().parents[1]
MARKER = re.compile(r'FUNCTION_MARKER\(0x([0-9A-Fa-f]+)u?,\s*"SCUS_942\.40"\)')
STUB = re.compile(r'^XPORT_LINK_STUB\((\w+),\s*0x([0-9A-Fa-f]+)u?,\s*"SCUS_942\.40"\)', re.M)
ALL_MARKERS = re.compile(r'FUNCTION_MARKER\s*\(\s*0x([0-9A-Fa-f]+)[uU]?\s*,\s*"([^"\r\n]+)"\s*\)')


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
                found.append((int(marker[1], 16), fn['name'], 'source_definition'))
        found.extend((int(m[2], 16), m[1], 'source_link_stub') for m in STUB.finditer(clean))
        for address, name, evidence in found:
            if start <= address < end:
                row = entries.setdefault(address, dict(names=set(), evidence=set()))
                row['names'].add(name.removeprefix('sf_'))
                row['evidence'].add(evidence)
    return entries


def add_defined_manifest_names(root, entries):
    """Name existing entries only; no marker/source-entry or matching credit."""
    paths = [root / 'config/source_migration.json']
    paths += sorted((p for p in (root / 'config').glob('symbol_updates_batch*.json')
                     if re.fullmatch(r'symbol_updates_batch\d+\.json', p.name)),
                    key=lambda p: int(re.fullmatch(r'symbol_updates_batch(\d+)\.json', p.name)[1]))
    latest = {}
    for path in paths:
        if not path.is_file():
            continue
        for row in json.loads(path.read_text()).get('entries', []):
            address = int(row['retail_address'], 16)
            name = row.get('current_name', row['new_name'])
            if address in entries and re.fullmatch(r'[A-Za-z_]\w*', name):
                latest[address] = name
    definitions = {}
    for path in sorted((root / 'src/xport').rglob('*.c')):
        text = path.read_text()
        clean = TOKEN.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m.group())
                          if m.group().startswith(('//', '/*')) else m.group(), text)
        for fn in functions(text):
            body = clean[fn['start']:fn['end']]
            parsed = list(ALL_MARKERS.finditer(body))
            markers = {(int(m[1], 16), m[2]) for m in parsed}
            if len(re.findall(r'\bFUNCTION_MARKER\s*\(', masked_c(body))) != len(parsed):
                markers.add((None, 'unparsed_marker_context'))
            definitions.setdefault(fn['name'], []).append(markers)
    changed = []
    for address, name in sorted(latest.items()):
        owners = definitions.get(name, [])
        # Metadata alone cannot create or name a missing/currently different body.
        if not owners or any(markers and markers != {(address, 'SCUS_942.40')} for markers in owners):
            continue
        label = name.removeprefix('sf_')
        if label not in entries[address]['names']:
            entries[address]['names'].add(label)
            entries[address]['evidence'].add('defined_function_name_from_manifest')
            changed.append(address)
    return changed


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
    excluded = noncode_ranges(config)

    def in_data(address):
        return any(a <= address < b for a, b in excluded)

    if any(in_data(a) for a in entries):
        raise ValueError('Imported function lies in documented non-code data')
    imported_count = len(entries)
    accepted = {'exact_unique', 'relocation_unique_candidate', 'relocation_edge_corroborated_candidate',
                'short_span_multi_caller_candidate', 'short_span_callee_corroborated_candidate'}
    for row in csv.DictReader((args.comparison / 'core_code_matches.csv').open()):
        if not row['retail_address'] or row['status'] not in accepted:
            continue
        address = int(row['retail_address'], 16)
        if not start <= address < end or address % 4:
            raise ValueError('Research entry lies outside main-core code')
        # A byte-identical prototype data label can look like a matching function.
        if in_data(address):
            continue
        entry = entries.setdefault(address, dict(names=set(), evidence=set()))
        entry['evidence'].add('prototype_' + row['status'])
    # Native/runtime definitions can lack a FUNCTION_MARKER. Reviewed naming
    # manifests may label an already inventoried address, but never create one.
    add_defined_manifest_names(ROOT, entries)
    # A newly reconstructed function can end before the next known entry.
    # Preserve the remaining code separately rather than inflating that
    # function's size. Such a boundary is not claimed to be a proven entry.
    reconstructed_only = set()
    for fn in config['functions']:
        address = int(fn['address'], 16)
        if address not in entries:
            entries[address] = dict(names={fn['name']}, evidence={'reconstructed_function_start'})
            reconstructed_only.add(address)
    boundaries = set()
    for fn in config['functions']:
        address = int(fn['address'], 16)
        after = address + fn['size']
        if after < end and after not in entries and not in_data(after):
            entries[after] = dict(names={f'unidentified_code_{after:08X}'}, evidence={'unidentified_code_after_reconstructed_function'})
            boundaries.add(after)
    result, names = [], set()
    for address, row in sorted(entries.items()):
        name = sorted(row['names'], key=lambda n: (n.startswith('sub_'), n))[0] if row['names'] else f'sub_{address:08X}'
        if name in names:
            name += f'_{address:08X}'
        names.add(name)
        result.append(dict(address=f'0x{address:08X}', name=name, evidence=sorted(row['evidence'])))
    out = dict(version=config['version'], original_executable_sha256=canonical,
               text_start=config['text_start'], text_end_exclusive=config['text_end_exclusive'],
               status='Provisional main-core code spans; includes evidenced entries and explicitly unidentified boundaries after reconstructed functions. Overlays excluded.',
               source_entry_count=imported_count, prototype_candidate_only_count=len(entries)-imported_count-len(boundaries)-len(reconstructed_only),
               reconstructed_only_count=len(reconstructed_only),
               unidentified_boundary_count=len(boundaries),
               entries=result)
    target = ROOT / config['function_inventory']
    target.write_text(json.dumps(out, indent=2) + '\n', newline='\n')
    print(f'Wrote {len(entries)} provisional code spans: {imported_count} source entries, {out["prototype_candidate_only_count"]} prototype-only candidates, {len(reconstructed_only)} reconstructed-only entries, {len(boundaries)} unidentified boundaries.')


if __name__ == '__main__':
    main()
