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
        for entry in doc['entries']:
            row, fn = entry['row'], entry['function']
            assert row['load_address'] == bank['load_address'] == bank['loader']['value']
            assert int(row['address'], 16) == int(row['load_address'], 16) + row['file_offset']
            us = units[row['name']]
            assert us['address'] == row['us_address'] and us['size'] == row['size']
            for key in ('native_source', 'guest_source', 'native_body_sha256', 'guest_body_sha256', 'guest_name', 'compiler'):
                assert fn[key] == us[key]
            body = source_body(ROOT, fn['native_source'], fn['name'], 'src/overlays')
            assert digest(body.encode()) == fn['native_body_sha256']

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