"""Matched MAIN data of the regional releases: complete lists, no double credit and no original bytes as addresses."""
import copy
from pathlib import Path
import re
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / d) for d in ('tools', 'regional/tools', 'regional/data')]
import data_report
import regional_lib

VERSIONS = [v for v in regional_lib.load_versions() if (ROOT / data_report.MATCHED / (v['version'] + '.json')).is_file()]
version = pytest.mark.parametrize('version', VERSIONS, ids=lambda v: v['version'])


@version
def test_units_cover_every_section_once(version):
    doc = data_report.load(version)
    units = data_report.layout(doc)
    for section in doc['sections']:
        cursor = data_report.H(section['address'])
        for name, part, address, size, objects in units:
            if part == section['name']:
                assert address == cursor and size > 0
                assert sum(o['size'] for o in objects) in (0, size)
                cursor += size
        assert cursor == data_report.H(section['address']) + section['size']
    summary = regional_lib.read_json(ROOT / 'regional/progress' / version['version'] / 'build.json')
    assert summary['main_data_matched_bytes'] == sum(o['size'] for o in doc['objects'])
    assert summary['main_data_bytes'] == sum(s['size'] for s in doc['sections'])


@version
def test_regional_sources_name_their_pointers(version):
    end = data_report.H(version['global_pointer']) + 0x10000
    for source in {o['source_path'] for o in data_report.load(version)['objects']}:
        if source.startswith('src/data/regional/'):
            text = re.sub(r'/\*.*?\*/', '', (ROOT / source).read_text(encoding='utf-8'), flags=re.S)
            assert not [w for w in re.findall(r'0x[0-9a-f]{8}\b', text) if 0x80010000 <= int(w, 16) < end], source


def test_us_builds_do_not_use_regional_data():
    for path in (ROOT / 'config').glob('*.json'):
        assert 'src/data/regional/' not in path.read_text(encoding='utf-8'), path.name


@pytest.mark.parametrize('damage', [
    lambda d: d['objects'].insert(1, d['objects'][0]),
    lambda d: d['objects'][3].update(size=d['objects'][3]['size'] + 4),
    lambda d: d['objects'][0].update(address='0x80020000'),
    lambda d: d['objects'][0].update(source_path='src/main/main.c', function='main'),
    lambda d: d['objects'][-1].update(source_path='src/main/main.c'),
    lambda d: d['sections'][0].update(size=d['sections'][0]['size'] - 4),
    lambda d: d.update(executable_sha256='0' * 64),
    lambda d: d['objects'][-1].update(symbols={d['objects'][0]['name']: '0x80010004'}),
])
def test_a_damaged_list_is_rejected(monkeypatch, damage):
    version, read = next(v for v in VERSIONS if v['build'] == 'pal-i'), regional_lib.read_json

    def changed(path):
        doc = read(path)
        if 'matched' in str(path):
            doc = copy.deepcopy(doc)
            damage(doc)
        return doc
    monkeypatch.setattr(regional_lib, 'read_json', changed)
    with pytest.raises(ValueError):
        data_report.load(version)


def report_fixture():
    version = next(v for v in VERSIONS if v['build'] == 'pal-i')
    return version, regional_lib.read_json(ROOT / 'regional/progress' / version['version'] / 'report.json')


def data_units(report):
    return [u for u in report['units'] if u['name'].startswith('main_data/')]


@pytest.mark.parametrize('damage', [
    lambda r: data_units(r)[0]['measures'].update(matched_data='4'),
    lambda r: data_units(r)[0]['measures'].update(total_code='4'),
    lambda r: data_units(r)[0].update(functions=[dict(name='x', size='4')]),
    lambda r: r['units'].remove(data_units(r)[0]),
    lambda r: next(c for c in r['categories'] if c['id'] == 'main_data')['measures'].update(matched_data='4'),
])
def test_false_data_credit_is_rejected(damage):
    version, report = report_fixture()
    assert data_report.check(version, report)['main_data_matched_bytes'] > 0
    damage(report)
    with pytest.raises(ValueError):
        data_report.check(version, report)


def test_unlisted_data_cannot_get_credit(monkeypatch):
    version, report = report_fixture()
    monkeypatch.setattr(data_report, 'load', lambda v: None)
    with pytest.raises(ValueError, match='Unlisted'):
        data_report.check(version, report)

def test_overlay_sections_are_covered_once_and_stay_clear_of_code():
    for version in VERSIONS:
        doc = data_report.load_overlays(version)
        units = data_report.overlay_layout(doc)
        for bank in doc['banks']:
            for section in bank['sections']:
                mine = [u for u in units.values() if u[0] == bank['bank'] and u[1] == section['name']]
                assert sum(u[3] for u in mine) == section['size']
        summary = regional_lib.read_json(ROOT / 'regional/progress' / version['version'] / 'build.json')
        assert summary['overlay_data_matched_bytes'] == sum(o['size'] for o in doc['objects'])
        assert summary['overlay_code_bytes'] + summary['overlay_data_bytes'] + summary['overlay_zero_tail_bytes'] \
            + summary['overlay_unmapped_file_bytes'] == data_total(version)


@version
def test_cleared_memory_is_not_overlay_data(version):
    # The boundary comes from the variables that the release's own code names, not from the length of the US file.
    doc = data_report.load_overlays(version)
    for bank in doc['banks']:
        name = bank['bank']
        start = data_report.storage_start(version['version'], name)
        assert max(data_report.H(o['address']) + o['size'] for o in doc['objects'] if o['bank'] == name) <= start
        assert start == data_report.H(bank['load_address']) + bank['file_bytes'] - bank['zero_tail']


@pytest.mark.parametrize('build', ['pal-e', 'pal-f', 'ntsc-j'])
@pytest.mark.parametrize('bank', ['BASEEXT', 'LEVSPEC', 'PARK', 'TITLE', 'MOVIE'])
@pytest.mark.parametrize('step', [4, -4])
def test_a_counted_cleared_variable_is_rejected(monkeypatch, build, bank, step):
    version, read = next(v for v in VERSIONS if v['build'] == build), regional_lib.read_json

    def changed(path):
        doc = read(path)
        if 'matched' in str(path):
            doc = copy.deepcopy(doc)
            row = next(b for b in doc['banks'] if b['bank'] == bank)
            row['zero_tail'] -= step
            next(s for s in row['sections'] if s['name'] == '.data')['size'] += step
        return doc
    monkeypatch.setattr(regional_lib, 'read_json', changed)
    with pytest.raises(ValueError, match='Cleared memory'):
        data_report.load_overlays(version)


def data_total(version):
    sys.path.insert(0, str(ROOT / 'regional/overlays'))
    import reporting
    return reporting.scope(version)['region']['total_file_bytes']


@pytest.mark.parametrize('damage', [
    lambda d: d['objects'][0].update(bank='NOBANK'),
    lambda d: d['objects'][1].update(address=d['objects'][0]['address']),
    lambda d: d['banks'][0].update(file_sha256='0' * 64),
    lambda d: d['banks'][0]['sections'][0].update(size=d['banks'][0]['sections'][0]['size'] + 64),
    lambda d: d['objects'][0].update(source_path='src/overlays/init.c'),
])
def test_a_damaged_overlay_list_is_rejected(monkeypatch, damage):
    version, read = next(v for v in VERSIONS if v['build'] == 'pal-i'), regional_lib.read_json

    def changed(path):
        doc = read(path)
        if 'matched' in str(path):
            doc = copy.deepcopy(doc)
            damage(doc)
        return doc
    monkeypatch.setattr(regional_lib, 'read_json', changed)
    with pytest.raises((ValueError, KeyError)):
        data_report.load_overlays(version)


def test_false_overlay_data_credit_is_rejected():
    version, report = report_fixture()
    data_report.check_overlays(version, report)
    unit = next(u for u in report['units'] if u['name'].startswith('overlay_data/'))
    unit['measures'].update(matched_data='4')
    with pytest.raises(ValueError, match='credit differs'):
        data_report.check_overlays(version, report)