import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

import matching  # noqa: E402
import matching_config  # noqa: E402


def test_tracked_main_configuration_keeps_global_symbols_in_their_inventory():
    raw = json.loads((ROOT / 'config/ps1_matching.json').read_text(encoding='utf-8'))
    assert 'global_symbols' not in raw
    assert raw[matching_config.GLOBALS_KEY] == matching_config.GLOBALS_FILE
    config = matching_config.read_config(ROOT / 'config/ps1_matching.json')
    assert config['global_symbols'] and all('name' in g and 'address' in g for g in config['global_symbols'])
    assert matching.load_config(ROOT / 'config/ps1_matching.json')['global_symbols'] == config['global_symbols']
    for name in ['config/ps1_matching.json', matching_config.GLOBALS_FILE]:
        assert (ROOT / name).stat().st_size < 1024 * 1024


def fixture(root, **extra):
    (root / 'config').mkdir()
    config = dict(version='V', functions=[dict(name='f', address='0x80010000', size=8)], **extra)
    return config


def test_save_and_read_round_trip(tmp_path):
    config = fixture(tmp_path, global_symbols=[dict(name='gX', address='0x80100000', size=4)], text_data=[])
    path = tmp_path / 'config/ps1_matching.json'
    matching_config.save_config(path, config)
    raw = json.loads(path.read_text())
    assert list(raw) == ['version', 'functions', matching_config.GLOBALS_KEY, 'text_data']
    assert json.loads((tmp_path / matching_config.GLOBALS_FILE).read_text()) == {'global_symbols': config['global_symbols']}
    loaded = matching_config.read_config(path)
    assert loaded.pop(matching_config.GLOBALS_KEY) == matching_config.GLOBALS_FILE
    assert loaded == config and list(loaded) == list(config)
    digest = matching_config.config_sha256(path)
    (tmp_path / matching_config.GLOBALS_FILE).write_text(json.dumps({'global_symbols': []}))
    assert matching_config.config_sha256(path) != digest


def test_configurations_without_an_inventory_are_unchanged(tmp_path):
    config = fixture(tmp_path, global_symbols=[])
    path = tmp_path / 'config/fixture.json'
    path.write_text(json.dumps(config))
    assert matching_config.read_config(path) == config


@pytest.mark.parametrize('value', ['../x.json', 'config/../x.json', '/abs.json', 'config/x.txt', 'other/x.json', 'config\\x.json', 3])
def test_inventory_path_must_stay_inside_config(tmp_path, value):
    path = tmp_path / 'config/ps1_matching.json'
    path.parent.mkdir()
    path.write_text(json.dumps({'version': 'V', matching_config.GLOBALS_KEY: value}))
    with pytest.raises(ValueError):
        matching_config.read_config(path)


def test_inline_and_split_globals_together_are_rejected(tmp_path):
    path = tmp_path / 'config/ps1_matching.json'
    path.parent.mkdir()
    (tmp_path / matching_config.GLOBALS_FILE).write_text(json.dumps({'global_symbols': []}))
    path.write_text(json.dumps({'version': 'V', 'global_symbols': [], matching_config.GLOBALS_KEY: matching_config.GLOBALS_FILE}))
    with pytest.raises(ValueError, match='both'):
        matching_config.read_config(path)
    path.write_text(json.dumps({'version': 'V', matching_config.GLOBALS_KEY: matching_config.GLOBALS_FILE}))
    (tmp_path / matching_config.GLOBALS_FILE).write_text(json.dumps({'global_symbols': [], 'extra': 1}))
    with pytest.raises(ValueError):
        matching_config.read_config(path)