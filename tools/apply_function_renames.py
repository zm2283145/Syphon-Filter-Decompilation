"""Apply a reviewed function-rename manifest across SF1 source and metadata.

A rename changes only the identifier. The manifest
(config/function_name_updates_batchN.json) records each old name, new name, retail
address and the evidence for the name. This tool replaces whole identifiers in
C source, headers, assembly, tool and test code and JSON metadata, then
confirms that no old name remains. Reports, inventories and provenance must be regenerated afterwards by
their own tools; dated history (handoff docs, reconstruction batches and
earlier manifests) keeps the names it recorded.
"""
import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIRS = ('src', 'include', 'tools', 'tests', 'regional')
SOURCE_SUFFIXES = {'.c', '.h', '.s', '.inc', '.py'}
METADATA_DIRS = ('config', 'regional')
# Records of earlier work keep the names they used at the time.
HISTORY = re.compile(r'(^|/)(reconstruction_batch[^/]*|symbol_updates_batch\d+|function_name_updates_batch\d+|source_migration)\.json$')


def load_mapping(manifest):
    entries = json.loads(manifest.read_text(encoding='utf-8'))['entries']
    mapping = {}
    for row in entries:
        old, new = row['old_name'], row['new_name']
        if not re.fullmatch(r'(sub|func)_8[0-9A-F]{7}', old) or old[-8:] != row['retail_address'][2:].upper():
            raise ValueError(f'{old}: old name must be the placeholder for its retail address')
        if not re.fullmatch(r'[A-Za-z_]\w*', new) or re.match(r'(sub|func|sf|D)_', new):
            raise ValueError(f'{new}: not a descriptive C identifier')
        if old in mapping or new in mapping.values():
            raise ValueError(f'{old} -> {new}: duplicate rename')
        mapping[old] = new
    return mapping


def candidate_files(root):
    for folder in SOURCE_DIRS:
        for path in sorted((root / folder).rglob('*')):
            if path.is_file() and path.suffix in SOURCE_SUFFIXES:
                yield path
    for folder in METADATA_DIRS:
        for path in sorted((root / folder).rglob('*.json')):
            if not HISTORY.search(path.relative_to(root).as_posix()):
                yield path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest', type=Path)
    parser.add_argument('--check', action='store_true', help='only report files that still use an old name')
    args = parser.parse_args()
    mapping = load_mapping(args.manifest)
    # An old name may also be embedded in an alias of the same function, such
    # as the host guest sf_<name> or an overlay bridge sf_park_<name>.
    old_pattern = re.compile(r'(?<![A-Za-z0-9])(' + '|'.join(map(re.escape, mapping)) + r')(?![A-Za-z0-9])')
    stale, changed = [], 0
    for path in candidate_files(ROOT):
        text = path.read_text(encoding='utf-8')
        if not old_pattern.search(text):
            continue
        if args.check:
            stale.append(path.relative_to(ROOT).as_posix())
            continue
        path.write_bytes(old_pattern.sub(lambda m: mapping[m[1]], text).encode('utf-8'))
        changed += 1
    if args.check:
        if stale:
            raise SystemExit('Old names remain in: ' + ', '.join(stale))
        print(f'{len(mapping)} renames applied; no old name remains')
    else:
        print(f'{len(mapping)} renames applied to {changed} files')


if __name__ == '__main__':
    main()
