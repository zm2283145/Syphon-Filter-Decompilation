"""Production project ownership, independent of isolated host selections.

This checks explicit source-list linkage inputs, not a whole-port build or
preprocessor/platform certificate. Unlisted drafts cannot supply a definition.
"""
from collections import defaultdict
import json
from pathlib import Path
import sys
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from organize_xport import functions
from overlay_inventory import load_inventory


def test_every_verified_guest_has_one_unconditional_project_source_owner():
    project = ROOT / 'src/xport/platform/win/SF.vcxproj'
    owners = defaultdict(list)
    ns = {'m': 'http://schemas.microsoft.com/developer/msbuild/2003'}
    for item in ET.fromstring(project.read_bytes()).findall('.//m:ClCompile', ns):
        include = item.get('Include')
        if include is None:
            continue
        path = (project.parent / include.replace('\\', '/')).resolve()
        if not path.is_relative_to(ROOT / 'src/xport') or not path.is_file():
            continue
        for function in functions(path.read_text(encoding='utf-8-sig')):
            owners[function['name']].append((path, item))
    manifest = json.loads((ROOT / 'config/recovered_functions.json').read_text())
    expected = {'sf_' + function['name'] for function in manifest['functions']}
    # One overlay matching inventory per version (config/overlay_matching*.json).
    # Each is an index naming per-bank unit files (tools/overlay_inventory.py).
    inventories = [load_inventory(path.relative_to(ROOT).as_posix(), ROOT)
                   for path in sorted((ROOT / 'config').glob('overlay_matching*.json'))]
    overlay_paths = {}
    for units in (units for overlays in inventories for units in overlays['versions'].values()):
        for unit in units:
            for function in unit['functions']:
                name = function['guest_name']
                expected.add(name)
                path = (ROOT / function['guest_source']).resolve()
                assert name not in overlay_paths or overlay_paths[name] == path
                overlay_paths[name] = path
    for name in sorted(expected):
        assert len(owners[name]) == 1, (name, [str(p.relative_to(ROOT)) for p, _ in owners[name]])
        path, item = owners[name][0]
        assert item.get('Condition') is None, name
        assert not item.findall('m:ExcludedFromBuild', ns), name
        if name in overlay_paths:
            assert path == overlay_paths[name], name
