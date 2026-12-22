"""ROM-free checks of the transferred PAL overlay rows (regional/overlays/banks.json)."""
import copy
import importlib.util
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(ROOT / 'regional/overlays')]
import regional_lib
import reporting
from overlay_matching import source_body
from matching import sha as digest

FILES = {}
for path in reporting.bank_files():
    FILES.setdefault(path.parent.name, []).append(reporting.read_json(path))
PAL = [v for v in regional_lib.load_versions() if v['version'] in FILES]


def us_unit(bank):
    return reporting.read_json(ROOT / f'config/overlay_matching/SCUS_942.40_MAIN/{bank}.json')


@pytest.mark.parametrize('version', PAL, ids=lambda v: v['version'])
def test_transferred_rows_are_us_source_at_the_loader_address(version):
    for doc in FILES[version['version']]:
        bank = doc['evidence']
        assert bank['functions'] == len(doc['entries'])
        assert bank['bytes'] == sum(e['row']['size'] for e in doc['entries'])
        units = {f['name']: f for f in us_unit(doc['bank'])['functions']}
        only = {r['name']: r for r in regional_only() if r['bank'] == doc['bank'] and version['version'] in r['versions']}
        for entry in doc['entries']:
            row, fn = entry['row'], entry['function']
            assert row['load_address'] == bank['load_address'] == bank['loader']['value']
            assert int(row['address'], 16) == int(row['load_address'], 16) + row['file_offset']
            if row.get('regional_only'):
                assert row['name'] not in units and 'us_address' not in row
                source, keys = only[row['name']], ('native_source', 'guest_source', 'guest_name', 'compiler')
            else:
                source = units[row['name']]
                assert source['address'] == row['us_address']
                keys = ('native_source', 'guest_source', 'native_body_sha256', 'guest_body_sha256', 'guest_name', 'compiler')
            for key in keys:
                assert fn[key] == source[key]
            body = source_body(ROOT, fn['native_source'], fn['name'], 'src/overlays')
            assert digest(body.encode()) == fn['native_body_sha256']

def regional_only():
    return reporting.read_json(ROOT / 'regional/overlays/regional_only.json')['routines']


def test_regional_only_routines_stay_out_of_the_us_banks():
    for routine in regional_only():
        assert not any(v.startswith('SCUS_') for v in routine['versions'])
        for path in (ROOT / 'config/overlay_matching').glob('*/*.json'):
            assert routine['name'] not in {f['name'] for f in reporting.read_json(path)['functions']}


@pytest.mark.parametrize('version', PAL, ids=lambda v: v['version'])
def test_inventory_lists_each_bank_once_in_order(version):
    path = ROOT / 'regional/overlays/inventory' / (version['version'] + '.json')
    banks = reporting.read_json(path)['banks']
    assert sorted(b['bank'] for b in banks) == sorted(p.stem for p in (ROOT / 'config/overlay_matching/SCUS_942.40_MAIN').glob('*.json'))
    only = {(r['bank'], r['name']) for r in regional_only() if version['version'] in r['versions']}
    for bank in banks:
        us = {f['name'] for f in us_unit(bank['bank'])['functions']}
        cursor = bank['code_start']
        for f in bank['functions']:
            assert f['file_offset'] >= cursor and f['size'] > 0 and f['size'] % 4 == 0
            assert int(f['address'], 16) == int(bank['load_address'], 16) + f['file_offset']
            assert bool(f.get('region_only')) == (f['name'] not in us)
            if f.get('region_only'):  # named once its source exists, otherwise by address
                assert (bank['bank'], f['name']) in only or f['name'].endswith('Regional_' + f['address'][2:].upper())
            cursor = f['file_offset'] + f['size']
        assert cursor == bank['code_end'] <= bank['file_bytes']
        assert len({f['name'] for f in bank['functions']}) == len(bank['functions'])
    spec = reporting.scope(version)
    assert len(spec['entries']) + len(spec['uncredited']) == sum(len(b['functions']) for b in banks)


def test_an_unlisted_or_changed_routine_cannot_be_credited(monkeypatch):
    version = PAL[0]
    listed = reporting.inventory(version)
    credited = reporting.scope(version)['entries'][0]
    index = next(i for i, f in enumerate(listed)
                 if (f['bank'], f['name']) == (credited['bank'], credited['row']['name']))
    listed[index] = dict(listed[index], size=listed[index]['size'] + 4)
    monkeypatch.setattr(reporting, 'inventory', lambda v: listed)
    with pytest.raises(ValueError, match='not in the release inventory'):
        reporting.scope(version)


@pytest.mark.parametrize('version', PAL, ids=lambda v: v['version'])
def test_scope_adds_each_transferred_row_once(version):
    base = reporting.scope(version, banks=False)['entries']
    full = reporting.scope(version)['entries']
    assert len(full) == len(base) + sum(len(d['entries']) for d in FILES[version['version']])
    names = [(e['bank'], e['row']['name']) for e in full]
    assert len(names) == len(set(names))


def test_scope_rejects_a_duplicated_or_moved_row(monkeypatch):
    version = PAL[0]
    path = reporting.bank_files(version['version'])[0]
    doc = copy.deepcopy(reporting.read_json(path))
    entries = doc['entries']
    entries.append(copy.deepcopy(entries[0]))
    original = reporting.read_json
    monkeypatch.setattr(reporting, 'read_json', lambda p: doc if Path(p) == path else original(p))
    with pytest.raises(ValueError, match='duplicated or inconsistent'):
        reporting.scope(version)
    entries.pop()
    entries[0]['row']['file_offset'] += 4
    with pytest.raises(ValueError, match='duplicated or inconsistent'):
        reporting.scope(version)