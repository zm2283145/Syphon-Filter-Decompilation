"""PsyQ modules in the regional MOVIE banks: complete, in place and never game C."""
import copy
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(ROOT / 'regional/overlays')]
import regional_lib
import reporting

PAL = [v for v in regional_lib.load_versions() if v['build'].startswith('pal-')]
JAPAN = [v for v in regional_lib.load_versions() if v['build'] == 'ntsc-j']
MODULES = {'ntsc-j': (20, 16160)}  # PsyQ 4.5 memory card libraries; the other releases link 4.3


@pytest.mark.parametrize('version', PAL + JAPAN, ids=lambda v: v['version'])
def test_every_module_is_listed_once_and_counted_apart_from_c(version):
    spec = reporting.scope(version)
    count, size = MODULES.get(version['build'], (17, 12288))
    assert (len(spec['sdk']), sum(r['size'] for r in spec['sdk'])) == (count, size)
    assert not {r['name'] for r in spec['sdk']} & {e['row']['name'] for e in spec['entries']}
    report = regional_lib.read_json(ROOT / 'regional/progress' / version['version'] / 'build.json')
    assert (report['overlay_sdk_modules'], report['overlay_sdk_bytes']) == (count, size)
    game = sum(e['row']['size'] for e in spec['entries'])
    assert report['overlay_matched_bytes'] == game + size
    listed = sum(f['size'] for f in reporting.inventory(version))
    assert report['overlay_code_bytes'] == listed + size


@pytest.mark.parametrize('damage', [
    lambda d: d['modules'].pop(),
    lambda d: d['modules'][0].update(size=d['modules'][0]['size'] + 4),
    lambda d: d['modules'][0].update(address='0x80140000'),
    lambda d: d['modules'][1].update(file_offset=d['modules'][0]['file_offset'],
                                     address=d['modules'][0]['address']),
    lambda d: d.update(version='SLPS_022.16_MAIN'),
    lambda d: d.update(file_sha256='0' * 64),
])
def test_a_damaged_module_list_is_rejected(monkeypatch, damage):
    version, read = PAL[0], reporting.read_json

    def changed(path):
        doc = copy.deepcopy(read(path))
        if 'movie_sdk' in str(path):
            damage(doc)
        return doc
    monkeypatch.setattr(reporting, 'read_json', changed)
    with pytest.raises(ValueError, match='MOVIE library'):
        reporting.scope(version)
