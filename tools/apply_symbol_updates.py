"""Incrementally apply newly corroborated names without rerunning migration."""
import argparse
import collections
import csv
import json
import re
from pathlib import Path

from organize_xport import functions, guest_symbol_name, replace_identifiers


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=Path('src/xport'))
    parser.add_argument('--matches', type=Path, default=Path('analysis/comparison/core_code_matches.csv'))
    parser.add_argument('--manifest', type=Path, default=Path('config/symbol_updates_batch2.json'))
    args = parser.parse_args()
    if args.manifest.exists():
        raise SystemExit('Update manifest exists; choose a new batch name rather than overwriting provenance')
    paths = sorted(p for p in args.source.rglob('*') if p.suffix in ('.c', '.h'))
    originals = {p: p.read_text() for p in paths}
    locations = collections.defaultdict(list)
    before = collections.Counter()
    for path, text in originals.items():
        if path.suffix != '.c':
            continue
        for function in functions(text):
            before[function['name']] += 1
            locations[function['name']].append(path.relative_to(args.source).as_posix())
    mapping, entries = {}, []
    matches = list(csv.DictReader(args.matches.open()))
    usable = [r for r in matches if r['retail_address'] and 'review' not in r['status']]
    if len(usable) != len({r['retail_address'] for r in usable}):
        raise ValueError('Resolve competing retail identities before renaming')
    for row in usable:
        if row['status'] != 'short_span_callee_corroborated_candidate':
            continue
        old = 'sub_' + row['retail_address'][2:]
        if old not in locations:
            continue
        original = row['names']
        if not re.fullmatch(r'[A-Za-z_]\w*', original):
            continue
        new = guest_symbol_name(original)
        if not re.fullmatch(r'[A-Za-z_]\w*', new) or new in locations or new in mapping.values():
            continue
        mapping[old] = new
        entries.append(dict(old_name=old, new_name=new, original_symbol=original,
                            prototype_address=row['prototype_address'], retail_address=row['retail_address'],
                            identity_evidence=row['status'], consistent_known_edges=int(row['consistent_known_edges']),
                            origin_files=locations[old], implementation_status='upstream draft; not behavior-verified'))
    changed = {}
    for path, text in originals.items():
        updated = replace_identifiers(text, mapping)
        if text != updated:
            changed[path] = updated
    expected = collections.Counter(mapping.get(name, name) for name in before.elements())
    actual = collections.Counter()
    for path, text in originals.items():
        if path.suffix == '.c':
            actual.update(f['name'] for f in functions(changed.get(path, text)))
    if expected != actual:
        raise ValueError('Update would change function definitions beyond identifier renames')
    for path, text in changed.items():
        path.write_text(text, newline='\n')
    result = dict(renamed_unique_addresses=len(entries), renamed_definition_count=sum(len(e['origin_files']) for e in entries),
                  changed_files=len(changed), function_definitions_preserved=True, entries=entries)
    args.manifest.write_text(json.dumps(result, indent=2) + '\n', newline='\n')
    print(json.dumps({k: v for k, v in result.items() if k != 'entries'}, indent=2))


if __name__ == '__main__':
    main()
