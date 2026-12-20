"""Verify US objdiff unit coverage in the audited switched link.

    python link/us_evidence.py                    # ROM-free inventory check
    python link/us_evidence.py --joint DIR        # replay both retail checks
    python link/us_evidence.py --joint DIR --write

The source-only check binds the recorded evidence to both file inventories,
the reviewed ELF fingerprint and the exact code/data targets. Only the
private replay actually reads the linked image and original files.
"""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT / 'tools') not in sys.path:
    sys.path.insert(0, str(ROOT / 'tools'))

from main_data import data_units, load_main_data
from matching_config import read_config
from overlay_data import load_overlay_data
from overlay_inventory import load_inventory
from overlay_matching import split_range_units
from overlay_scopes import integer, load_scopes
from sdk_functions import load_sdk_functions
from verify_movie_sdk import manifest as movie_manifest

US = 'SCUS_942.40_MAIN'
REV1 = 'SCUS_942.40_REV1_MAIN'
IMAGE = 'PARK2-state.elf'
# Reviewed switched executable, independent of objdiff's report and generated JSON.
IMAGE_SHA256 = '5ca2dd66542b65ac173097daf9e605d0355eeb4f6a0ccb878d5d520f9fc4c63a'
# Included in the input sections, outside the addressable array ranges.
LINKED_ALIGNMENT = {'rsin_tbl': 14, 'ratan_tbl': 14, '_spu_rev_startaddr': 8, '_spu_rev_param': 8}


def _unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('Duplicate US evidence key: ' + key)
        result[key] = value
    return result


def _read(path):
    return json.loads(path.read_text(encoding='utf-8'), object_pairs_hook=_unique)


def _canonical(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode()


def _digest(value):
    return hashlib.sha256(_canonical(value)).hexdigest()


def _identity(config, scopes, root):
    """Accept the alias only for an identical executable and all 18 actual files."""
    registry = _read(root / 'config/bytematch.json')['input_executables']
    entries = [v for v in _read(root / 'regional/versions.json')['versions'] if v['version'] == REV1]
    revision = load_scopes(dict(version=REV1, overlay_scope_inventory=config['overlay_scope_inventory']), root)

    def banks(inventory):
        return {b['id']: [integer(b['load_address']), b['file_sha256']] for b in inventory}

    if (config['version'] != US or len(entries) != 1 or entries[0].get('identity_alias_of') != US
            or entries[0]['executable_sha256'] != config['original_executable_sha256']
            or entries[0]['executable'] != registry[REV1] or registry[REV1] == registry[US]
            or len(scopes) != 18 or banks(scopes) != banks(revision)):
        raise ValueError('US executable or overlay identity mismatch')
    return {
        version: dict(executable=registry[version], executable_sha256=config['original_executable_sha256'],
                      banks_sha256=_digest(banks(inventory)),
                      paths_sha256=_digest({b['id']: b['input'] for b in inventory}))
        for version, inventory in [(US, scopes), (REV1, revision)]
    }


def _catalog(root):
    """Rebuild canonical bank, address, length and fingerprint tuples without a progress report."""
    from audit_native_link import coalesced
    config = read_config(root / 'config/ps1_matching.json')
    scopes = load_scopes(config, root)
    identity = _identity(config, scopes, root)
    main = load_main_data(config, root)
    data = load_overlay_data(config, scopes, root)
    overlays = load_inventory(config['overlay_matching_inventory'], root)['versions'][US]
    movie = movie_manifest(config)
    core = config['functions'] + load_sdk_functions(config, root)
    units = {}
    targets = []
    expected = defaultdict(list)

    def unit(name, bank, start, size):
        if name in units or size <= 0:
            raise ValueError('Duplicate or empty objdiff unit: ' + name)
        units[name] = (bank, integer(start), size)

    def target(bank, kind, row):
        name, start, size = row['name'], integer(row['address']), row['size']
        expected[bank].append((start, start + size))
        targets.append((bank, kind, name, start, size, row['target_sha256']))

    for row in core:
        unit('core/' + row['name'], 'MAIN', row['address'], row['size'])
        target('MAIN', 'code', row)
    for row in split_range_units(scopes, overlays, movie):
        unit(row['name'], row['bank'], row['address'], row['size'])
        if row['kind'] == 'code':
            target(row['bank'], 'code', row['function'])
    for row in data_units(main):
        unit(row['name'], 'MAIN', row['address'], row['size'])
    for row in main['objects'] + data['objects']:
        target(row.get('bank', 'MAIN'), 'data', row)
    binding = dict(versions=identity, targets_sha256=_digest(sorted(targets)), units_sha256=_digest(units),
                   linked_alignment=LINKED_ALIGNMENT)
    return units, {bank: coalesced(rows) for bank, rows in expected.items()}, binding


def _spans(units, ranges):
    """Intersect independently by physical bank. Different banks share virtual addresses."""
    from audit_native_link import coalesced
    spans = {}
    claimed = defaultdict(list)
    for name, (bank, start, size) in units.items():
        parts = []
        for lo, hi in ranges[bank]:
            a, b = max(start, lo), min(start + size, hi)
            if a < b:
                parts.append((a - start, b - a))
                claimed[bank].append((a, b))
        spans[name] = parts
    # Catch gaps, double counts, and any unreported bank provider.
    if {name: coalesced(rows) for name, rows in claimed.items()} != ranges:
        raise ValueError('US link evidence does not partition the reported units')
    return spans


def _manifest(binding, ranges, fingerprint):
    return dict(schema_version=1, image=IMAGE, image_sha256=fingerprint, **binding,
                ranges={bank: [[hex(a), hex(b)] for a, b in rows] for bank, rows in ranges.items()})


def _validated(root):
    root = Path(root).resolve()
    units, expected, binding = _catalog(root)
    evidence = _read(root / 'link/us.json')
    if _canonical(evidence) != _canonical(_manifest(binding, expected, IMAGE_SHA256)):
        raise ValueError('US switched link evidence is stale or invalid')
    return units, _spans(units, expected)


def linked_spans(version, root=ROOT):
    """Objdiff unit name -> [(relative offset, linked size), ...], only in the audited US scope."""
    return _validated(root)[1] if version in (US, REV1) else {}


def linked_units(version, root=ROOT):
    """Whole units only. Partial data coverage is available separately through linked_spans."""
    if version not in (US, REV1):
        return frozenset()
    units, spans = _validated(root)
    return frozenset(name for name, (_, _, size) in units.items() if spans[name] == [(0, size)])


def generate(folder):
    """Require a fresh audit of the ELF set, never a cached coverage.json."""
    from audit_native_link import (audit, audit_catalog, coalesced, overlay_rows, retail_inputs,
                                   revision_rows, section_bank, switched_sections)
    from elf32 import read_elf

    folder = Path(folder)
    config = read_config()
    discs = {v: retail_inputs(config, v) for v in (US, REV1)}
    overlays = overlay_rows(config)
    proof = audit(folder, config, discs, overlays, revision_rows(config))
    game = {('MAIN', f['name']): f for f in config['functions']} | overlays
    audit_catalog(folder, config, discs[US], game)
    if _read(folder / 'report.json')['MAIN']['linked_alignment'] != LINKED_ALIGNMENT:
        raise ValueError('Unexpected aligned array inventory')
    if proof['switched']['image'] != IMAGE:
        raise ValueError('Unexpected US switched image')
    path = folder / IMAGE
    fingerprint = hashlib.sha256(path.read_bytes()).hexdigest()
    if fingerprint != IMAGE_SHA256:
        raise ValueError('Review changed switched ELF before regenerating the evidence')
    owners = switched_sections(_read(folder / 'report.json'))
    actual = defaultdict(list)
    for sec in read_elf(path)['sections']:
        if sec['flags'] & 2 and sec['type'] == 1 and sec['size']:
            bank = section_bank(path.stem, sec, owners)
            actual[bank].append((sec['address'], sec['address'] + sec['size']))
    # Clip away the three embedded media directory extents outside objdiff scope.
    units, expected, binding = _catalog(ROOT)
    claimed = defaultdict(list)
    sections = {bank: coalesced(rows) for bank, rows in actual.items()}
    for bank, start, size in units.values():
        for lo, hi in sections[bank]:
            a, b = max(start, lo), min(start + size, hi)
            if a < b:
                claimed[bank].append((a, b))
    measured = {bank: coalesced(rows) for bank, rows in claimed.items()}
    if measured != expected:
        raise ValueError('Private link does not cover exactly the reviewed US scope')
    return _manifest(binding, measured, fingerprint)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--joint', type=Path)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    if args.write and not args.joint:
        parser.error('--write requires the private --joint audit')
    path = ROOT / 'link/us.json'
    if args.joint:
        generated = generate(args.joint)
        if args.write:
            path.write_text(json.dumps(generated, sort_keys=True, indent=2) + '\n', encoding='utf-8', newline='\n')
        elif _canonical(_read(path)) != _canonical(generated):
            raise ValueError('Private audit differs from the US link evidence')
    units, spans = _validated(ROOT)
    count = sum(spans[n] == [(0, row[2])] for n, row in units.items())
    size = sum(length for parts in spans.values() for _, length in parts)
    print(f'{US} and {REV1}: {count}/{len(units)} whole units, {size} linked bytes')


if __name__ == '__main__':
    main()
