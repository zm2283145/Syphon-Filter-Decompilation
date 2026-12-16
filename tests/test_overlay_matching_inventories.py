"""Each matching configuration owns one overlay matching inventory that records only its own version.

The inventory is split per version (config/overlay_matching.json for US 1.0, config/overlay_matching_<config>.json
for the others), and each version index names one unit file per overlay bank
(config/overlay_matching/<version>/<ID>.json, tools/overlay_inventory.py), so no single source file approaches
check_repo's 1 MiB limit as rows are added.
"""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from overlay_inventory import UNIT_FOLDER, load_inventory, unit_file  # noqa: E402

# Headroom below check_repo's 1 MiB limit for any single index or unit file.
FILE_BUDGET = 768 * 1024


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


def test_overlay_inventories_name_one_unit_file_per_bank():
    named = set()
    for _, config in configs():
        inventory = config['overlay_matching_inventory']
        version = config['version']
        index = json.loads((ROOT / inventory).read_text())
        entries = index['versions'][version]
        # Tracked inventories hold no inline units: every entry is that version's unit file of one bank.
        assert entries and all(isinstance(entry, str) for entry in entries), inventory
        units = load_inventory(inventory, ROOT)['versions'][version]
        assert entries == [unit_file(version, unit['id']) for unit in units]
        assert not named & set(entries)
        named |= set(entries)
        for relative in [inventory, *entries]:
            assert (ROOT / relative).stat().st_size < FILE_BUDGET, relative
    on_disk = {str(p.relative_to(ROOT)).replace('\\', '/') for p in (ROOT / UNIT_FOLDER).rglob('*') if p.is_file()}
    assert on_disk == named, sorted(on_disk ^ named)


@pytest.mark.parametrize('prefix', ['config', 'regional'])
def test_unit_files_round_trip_and_must_be_named_by_id(tmp_path, prefix):
    from overlay_inventory import inventory_digest, save_inventory
    catalog = dict(schema_version=1, versions=dict(V=[dict(id='A', functions=[dict(name='f')]), dict(id='B', functions=[])]))
    inventory = prefix + '/inv.json'
    save_inventory(inventory, catalog, tmp_path)
    assert json.loads((tmp_path / inventory).read_text())['versions']['V'] == [
        prefix + '/overlay_matching/V/A.json', prefix + '/overlay_matching/V/B.json']
    assert load_inventory(inventory, tmp_path) == catalog
    before = inventory_digest(inventory, tmp_path)
    (tmp_path / prefix / 'overlay_matching/V/B.json').write_text(json.dumps(dict(id='B', functions=[dict(name='g')])))
    assert inventory_digest(inventory, tmp_path) != before
    (tmp_path / prefix / 'overlay_matching/V/B.json').write_text(json.dumps(dict(id='C', functions=[])))
    with pytest.raises(ValueError, match='must be'):
        load_inventory(inventory, tmp_path)


@pytest.mark.parametrize('inventory', ['local/inv.json', 'regional/../config/inv.json', '/regional/inv.json'])
def test_regional_overlay_inventory_keeps_path_guards(tmp_path, inventory):
    with pytest.raises(ValueError, match='[Uu]nsafe|outside'):
        load_inventory(inventory, tmp_path)


def test_regional_inventory_cannot_borrow_a_us_unit_file(tmp_path):
    from overlay_inventory import save_inventory
    catalog = dict(schema_version=1, versions=dict(V=[dict(id='A', functions=[])]))
    save_inventory('config/inv.json', catalog, tmp_path)
    (tmp_path / 'regional').mkdir()
    (tmp_path / 'regional/inv.json').write_text(json.dumps(
        dict(schema_version=1, versions=dict(V=['config/overlay_matching/V/A.json']))))
    with pytest.raises(ValueError, match='must be regional'):
        load_inventory('regional/inv.json', tmp_path)
