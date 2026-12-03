import hashlib
import json
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from overlay_data import apply_partition, load_overlay_data, split_data_region  # noqa: E402

H = hashlib.sha256(b'').hexdigest()


def scope():
    return dict(id='BANK', load_address='0x80100000', file_size=40, input='analysis/x/BANK.OVL', file_sha256=H,
                code=[dict(file_offset=8, size=8, sha256=H, kind='c')],
                data=[dict(file_offset=0, size=4, sha256=H, kind='d')],
                unclassified=[dict(file_offset=4, size=4, sha256=H, kind='u'),
                              dict(file_offset=16, size=24, sha256=H, kind='u')])


def entry():
    return dict(sections=[dict(name='.rdata', file_offset=0, size=8, sha256=H, evidence='e'),
                          dict(name='.data', file_offset=20, size=12, sha256=H, evidence='e')],
                excluded=[dict(file_offset=32, size=8, sha256=H, reason='bss')])


def objects(root):
    (root / 'src/data/overlay').mkdir(parents=True)
    (root / 'src/data/overlay/bank_data.c').write_text('int x;\n')
    return [dict(name='A', bank='BANK', section='.data', file_offset=20, address='0x80100014', size=4,
                 target_sha256=H, source_path='src/data/overlay/bank_data.c'),
            dict(name='B', bank='BANK', section='.data', file_offset=24, address='0x80100018', size=4,
                 target_sha256=H, source_path='src/data/overlay/bank_data.c')]


def write(root, spec):
    (root / 'config').mkdir(exist_ok=True)
    (root / 'config/overlay_data.json').write_text(json.dumps(spec))
    return dict(version='V', overlay_data_inventory='config/overlay_data.json')


def test_partition_replaces_data_and_derives_unclassified(tmp_path):
    s = scope()
    apply_partition(s, entry(), objects(tmp_path))
    assert [(r['file_offset'], r['size']) for r in s['data']] == [(0, 8), (20, 12)]
    assert [(r['file_offset'], r['size'], r['kind']) for r in s['unclassified']] == [
        (16, 4, 'unreviewed_between_scoped_code_and_overlay_data'),
        (32, 8, 'overlay_bss_zero_storage_not_initialized_data')]
    region = dict(s['data'][1], name='overlays/BANK/data_1', bank='BANK', address=0x80100014, index=1)
    units = split_data_region(region)
    assert [(u['name'], u['size'], u['recovered']) for u in units] == [
        ('overlays/BANK/data_1/bank_data', 8, True), ('overlays/BANK/data_1/unknown_8010001C', 4, False)]


def test_inventory_rejects_code_overlap_and_bad_addresses(tmp_path):
    spec = dict(schema_version=1, version='V', banks={'BANK': entry()}, objects=objects(tmp_path))
    config = write(tmp_path, spec)
    assert load_overlay_data(config, [scope()], tmp_path)['objects'][0]['name'] == 'A'
    bad = json.loads(json.dumps(spec))
    bad['banks']['BANK']['sections'][0]['size'] = 12
    with pytest.raises(ValueError, match='overlaps scoped code'):
        load_overlay_data(write(tmp_path, bad), [scope()], tmp_path)
    bad = json.loads(json.dumps(spec))
    bad['objects'][0]['address'] = '0x80100010'
    with pytest.raises(ValueError, match='load plus file offset'):
        load_overlay_data(write(tmp_path, bad), [scope()], tmp_path)
    bad = json.loads(json.dumps(spec))
    bad['objects'][1]['name'] = 'A'
    with pytest.raises(ValueError, match='duplicate'):
        load_overlay_data(write(tmp_path, bad), [scope()], tmp_path)
    assert load_overlay_data(dict(version='V'), [scope()], tmp_path) is None