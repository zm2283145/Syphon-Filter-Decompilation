"""Overlay matching inventories: one index per version, one JSON file per overlay bank.

An inventory (the ``overlay_matching_inventory`` of a matching config) is an index

    {"schema_version": 1, "versions": {"<version>": ["config/overlay_matching/<version>/<ID>.json", ...]}}

whose list names one unit file per overlay bank, in unit order. Each unit file holds exactly the unit object
(``id``, ``input``, ``file_sha256``, ``load_address``, ``header``, ``header_sha256``, ``functions``, ...); its file
name is its ``id``. Splitting per bank keeps every hand-maintained file far below check_repo's 1 MiB limit as rows
are added. ``load_inventory`` returns the expanded catalog (units inline), the shape every consumer reads.
Inline unit objects are still accepted for small fixtures; the tracked inventories use unit files only
(tests/test_overlay_matching_inventories.py).
Regional inventories use the same schema and checks under regional/overlay_matching/.
"""
import hashlib
import json
from pathlib import Path, PurePosixPath

ROOT = Path(__file__).resolve().parents[1]
UNIT_FOLDER = 'config/overlay_matching'


def _unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('Duplicate overlay matching key: ' + key)
        result[key] = value
    return result


def _read_json(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'), object_pairs_hook=_unique)


def _config_path(root, value):
    if not isinstance(value, str) or '\\' in value or ':' in value:
        raise ValueError('Unsafe overlay matching path')
    relative = PurePosixPath(value)
    if relative.is_absolute() or '..' in relative.parts or not relative.parts or relative.suffix != '.json':
        raise ValueError('Unsafe overlay matching path')
    path = Path(root).joinpath(*relative.parts).resolve()
    if relative.parts[0] not in {'config', 'regional'} or not path.is_relative_to(
            (Path(root) / relative.parts[0]).resolve()):
        raise ValueError('Overlay matching path outside config or regional')
    return path


def unit_file(version, unit_id, prefix='config'):
    """Repository-relative path of the unit file of one bank of one version."""
    return f'{prefix}/overlay_matching/{version}/{unit_id}.json'


def _index(root, inventory):
    catalog = _read_json(_config_path(root, inventory))
    if catalog.get('schema_version') != 1 or not isinstance(catalog.get('versions'), dict):
        raise ValueError('Unsupported overlay matching inventory')
    return catalog


def unit_files(inventory, root=ROOT):
    """Repository-relative unit files named by an inventory index (inline fixture units are skipped)."""
    catalog = _index(root, inventory)
    return [entry for units in catalog['versions'].values() if isinstance(units, list)
            for entry in units if isinstance(entry, str)]


def load_inventory(inventory, root=ROOT):
    """Read an inventory index and return the catalog with every unit file expanded inline."""
    root = Path(root)
    catalog = _index(root, inventory)
    versions = {}
    for version, entries in catalog['versions'].items():
        if not isinstance(entries, list):
            versions[version] = entries
            continue
        units, seen = [], set()
        for entry in entries:
            if isinstance(entry, str):
                if entry in seen:
                    raise ValueError('Overlay matching unit file listed twice: ' + entry)
                seen.add(entry)
                unit = _read_json(_config_path(root, entry))
                folder = PurePosixPath(inventory).parts[0]
                if not isinstance(unit, dict) or entry != unit_file(version, unit.get('id'), folder):
                    raise ValueError('Overlay matching unit file must be ' + folder + '/overlay_matching/<version>/<id>.json: ' + entry)
                units.append(unit)
            else:
                units.append(entry)
        versions[version] = units
    return dict(catalog, versions=versions)


def inventory_digest(inventory, root=ROOT):
    """SHA256 over the index and, in order, every unit file it names (path and content)."""
    root = Path(root)
    digest = hashlib.sha256()
    for relative in [inventory, *unit_files(inventory, root)]:
        data = _config_path(root, relative).read_bytes().replace(b'\r\n', b'\n')
        digest.update(relative.encode() + b'\0' + hashlib.sha256(data).digest())
    return digest.hexdigest()


def dump(value):
    return json.dumps(value, indent=2, ensure_ascii=False) + '\n'


def save_inventory(inventory, catalog, root=ROOT):
    """Write an expanded catalog back as an index plus one unit file per bank (unit files of removed banks stay)."""
    root = Path(root)
    index = dict(catalog, versions={})
    for version, units in catalog['versions'].items():
        index['versions'][version] = []
        for unit in units:
            relative = unit_file(version, unit['id'], PurePosixPath(inventory).parts[0])
            path = _config_path(root, relative)
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(dump(unit), encoding='utf-8', newline='\n')
            index['versions'][version].append(relative)
    _config_path(root, inventory).write_text(dump(index), encoding='utf-8', newline='\n')


def main():
    import argparse
    parser = argparse.ArgumentParser(description='Split an inline overlay matching inventory into per-bank unit files.')
    parser.add_argument('inventory', help='repository-relative index path, e.g. config/overlay_matching.json')
    args = parser.parse_args()
    save_inventory(args.inventory, load_inventory(args.inventory, ROOT), ROOT)


if __name__ == '__main__':
    main()
