"""ROM-free checks of the Japanese joint link evidence and its extra rules."""
import copy
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from link import jp_evidence as jp, pal_evidence as pal

LEDGER = json.loads((ROOT / 'regional/functions' / (jp.VERSION + '.json')).read_bytes())
PROVIDERS = json.loads((ROOT / 'regional/joint_japan/providers.json').read_bytes())


def record():
    return json.loads((ROOT / jp.EVIDENCE).read_bytes())


def test_only_whole_matched_c_rows_are_linked_units():
    names, stats = jp.linked_units(jp.VERSION), jp.link_stats(jp.VERSION)
    rows = {'core/' + r['name']: r for r in LEDGER['functions'] if not r.get('asm_source')}
    assert names <= rows.keys() and len(names) == stats['linked_units']
    assert sum(rows[n]['size'] for n in names) == stats['linked_unit_bytes']
    assert stats['functions'] == len(names) + stats['assembly_functions'] + stats['sdk_functions']
    assert stats['code'] == stats['linked_unit_bytes'] + stats['assembly_bytes'] + stats['sdk_bytes']


def test_initializers_use_us_sources_except_the_flags():
    rows = {r['name']: r for r in jp.initialized_data(jp.VERSION)}
    assert sum(r['size'] for r in rows.values()) == jp.link_stats(jp.VERSION)['data']
    assert rows['gCamera']['source_path'] == 'src/data/g_camera.c'
    assert rows['gMultiTextures']['source_path'] == 'src/data/g_multi_textures.c'
    assert {n for n, r in rows.items() if r['source_path'].startswith('regional/')} == {'D_80116060'}
    assert PROVIDERS['data'].keys() <= rows.keys()


def test_pinned_providers_are_credited_rows():
    assembly = {r['name'] for r in LEDGER['functions'] if r.get('asm_source')}
    library = {r['name'] for r in json.loads((ROOT / 'regional/sdk' / (jp.VERSION + '.json')).read_bytes())['functions']}
    code = {r['name'] for r in LEDGER['functions']} - assembly
    assert set(PROVIDERS['assembly']) <= assembly and set(PROVIDERS['sdk']) <= library
    assert set(PROVIDERS['data'].values()) <= code


def test_private_validator_leaves_pal_untouched():
    assert jp.base is not pal and jp.VERSION not in pal.PAL
    assert pal.REGIONAL_SOURCES['gCamera'] == 'regional/joint/camera_view.c'


def test_changed_snapshot_rejected(tmp_path):
    document = record()
    document['evidence']['units'].pop()
    (tmp_path / 'link').mkdir()
    (tmp_path / jp.EVIDENCE).write_text(json.dumps(document), encoding='utf-8')
    with pytest.raises(ValueError, match='Changed Japanese link evidence'):
        jp.linked_units(jp.VERSION, tmp_path)


@pytest.mark.parametrize('error', ['assembly', 'stats', 'inputs', 'overlap'])
def test_bad_claim_rejected(error):
    entry = copy.deepcopy(record()['evidence'])
    if error == 'assembly':
        entry['units'].append(entry['units'][-1])
    elif error == 'stats':
        entry['stats']['code'] += 4
    elif error == 'inputs':
        entry['inputs_sha256'] = '0' * 64
    else:
        entry['initialized'][1][1] = entry['initialized'][0][1]
    with pytest.raises(ValueError):
        jp.base._check(ROOT, jp.VERSION, entry)
