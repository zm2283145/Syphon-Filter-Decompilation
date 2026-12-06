"""Each matching configuration owns one overlay matching inventory that records only its own version.

The inventory is split per version (config/overlay_matching.json for US 1.0, config/overlay_matching_<config>.json
for the others) so no single source file approaches check_repo's 1 MiB limit as rows are added.
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def configs():
    for path in [ROOT / 'config/ps1_matching.json', *sorted((ROOT / 'config/versions').glob('*.json'))]:
        config = json.loads(path.read_text())
        if config.get('overlay_matching_inventory'):
            yield path, config


def test_each_overlay_inventory_belongs_to_exactly_one_version():
    seen = {}
    for path, config in configs():
        inventory = config['overlay_matching_inventory']
        assert inventory not in seen, (inventory, seen.get(inventory), path.name)
        seen[inventory] = path.name
        catalog = json.loads((ROOT / inventory).read_text())
        assert catalog['schema_version'] == 1
        assert list(catalog['versions']) == [config['version']], (inventory, list(catalog['versions']))
    tracked = {str(p.relative_to(ROOT)).replace('\\', '/') for p in (ROOT / 'config').glob('overlay_matching*.json')}
    assert tracked == set(seen), (tracked, seen)