"""MAIN matching configuration: config/ps1_matching.json plus its split-out global symbol bindings.

config/ps1_matching.json names its data bindings through

    "global_symbols_inventory": "config/ps1_matching_globals.json"

and that file holds exactly ``{"global_symbols": [...]}`` (the rows formerly inline). Splitting the 350 KB binding
list out keeps the hand-maintained configuration well below check_repo's 1 MiB limit as rows are added.
``read_config`` returns the expanded configuration (``global_symbols`` inline), the shape every consumer reads;
configurations without the key (regional versions, small fixtures) are returned unchanged. ``save_config`` writes
an expanded configuration back in the split layout. Always read the MAIN configuration through ``read_config``
(or ``matching.load_config``): a plain ``json.loads`` of ps1_matching.json has no ``global_symbols``.
"""
import hashlib
import json
from pathlib import Path, PurePosixPath

ROOT = Path(__file__).resolve().parents[1]
GLOBALS_KEY = 'global_symbols_inventory'
GLOBALS_FILE = 'config/ps1_matching_globals.json'


def _root_of(path):
    path = Path(path).resolve()
    if path.parent.name != 'config':
        raise ValueError('A split matching configuration must live directly in config/')
    return path.parent.parent


def globals_path(path, value):
    """Resolved path of the globals file named by `value`, which must be a .json file inside config/."""
    if not isinstance(value, str) or '\\' in value or ':' in value:
        raise ValueError('Unsafe global symbol inventory path')
    relative = PurePosixPath(value)
    if relative.is_absolute() or '..' in relative.parts or relative.suffix != '.json' or relative.parts[:1] != ('config',):
        raise ValueError('Unsafe global symbol inventory path')
    root = _root_of(path)
    return root.joinpath(*relative.parts).resolve()


def expand(config, path):
    """Return `config` (read from `path`) with its global symbol inventory loaded inline."""
    if not isinstance(config, dict) or GLOBALS_KEY not in config:
        return config
    if 'global_symbols' in config:
        raise ValueError('Matching configuration has both inline global_symbols and ' + GLOBALS_KEY)
    data = json.loads(globals_path(path, config[GLOBALS_KEY]).read_text(encoding='utf-8'))
    if not isinstance(data, dict) or set(data) != {'global_symbols'} or not isinstance(data['global_symbols'], list):
        raise ValueError('Global symbol inventory must be {"global_symbols": [...]}')
    result = {}
    for key, value in config.items():
        if key == GLOBALS_KEY:
            result['global_symbols'] = data['global_symbols']
        result[key] = value
    return result


def read_config(path=ROOT / 'config/ps1_matching.json'):
    path = Path(path)
    return expand(json.loads(path.read_text(encoding='utf-8')), path)


def config_sha256(path=ROOT / 'config/ps1_matching.json'):
    """SHA256 of the configuration bytes; with a global symbol inventory, of both files (path and content)."""
    path = Path(path)
    data = path.read_bytes()
    config = json.loads(data)
    if not isinstance(config, dict) or GLOBALS_KEY not in config:
        return hashlib.sha256(data).hexdigest()
    digest = hashlib.sha256()
    for name, raw in [(path.name, data), (config[GLOBALS_KEY], globals_path(path, config[GLOBALS_KEY]).read_bytes())]:
        digest.update(name.encode() + b'\0' + hashlib.sha256(raw.replace(b'\r\n', b'\n')).digest())
    return digest.hexdigest()


def dump(value):
    return json.dumps(value, indent=2) + '\n'


def save_config(path, config, inventory=GLOBALS_FILE):
    """Write an expanded configuration as ps1_matching.json + its global symbol inventory (key order kept)."""
    path = Path(path)
    if 'global_symbols' not in config:
        raise ValueError('Expanded configuration expected')
    index = {}
    for key, value in config.items():
        if key == 'global_symbols':
            index[GLOBALS_KEY] = config.get(GLOBALS_KEY, inventory)
        elif key != GLOBALS_KEY:
            index[key] = value
    target = globals_path(path, index[GLOBALS_KEY])
    target.write_text(dump({'global_symbols': config['global_symbols']}), encoding='utf-8', newline='\n')
    path.write_text(dump(index), encoding='utf-8', newline='\n')


def main():
    import argparse
    parser = argparse.ArgumentParser(description='Split inline global_symbols of a MAIN matching configuration into its inventory file.')
    parser.add_argument('config', nargs='?', default='config/ps1_matching.json')
    args = parser.parse_args()
    path = ROOT / args.config
    save_config(path, read_config(path))


if __name__ == '__main__':
    main()