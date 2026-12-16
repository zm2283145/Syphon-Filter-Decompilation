"""Documented embedded assets (not code) are excluded from the main code denominator."""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from embedded_assets import core_code_size, embedded_asset_ranges, main_data_view, noncode_ranges
import matching


def fixture(**extra):
    config = dict(text_start='0x80010000', text_end_exclusive='0x80010100', text_size=256)
    config.update(extra)
    return config


def asset(address, size):
    return dict(name='X.HOG', address=address, size=size, sha256='0' * 64, evidence='fixture')


def test_assets_reduce_the_denominator_and_must_stay_inside_scope():
    assert core_code_size(fixture()) == 256
    assert core_code_size(fixture(embedded_assets=[asset('0x80010040', 64)])) == 192
    with pytest.raises(ValueError):
        embedded_asset_ranges(fixture(embedded_assets=[asset('0x800100C0', 128)]))
    with pytest.raises(ValueError):
        embedded_asset_ranges(fixture(embedded_assets=[asset('0x80010040', 64), asset('0x80010060', 16)]))
    with pytest.raises(ValueError):
        embedded_asset_ranges(fixture(embedded_assets=[dict(asset('0x80010040', 64), evidence='')]))


def test_retail_pchan_and_inline_data_are_excluded_from_core_coverage():
    config = matching.load_config(ROOT / 'config/ps1_matching.json')
    assert embedded_asset_ranges(config) == [(0x800982FC, 0x800BEB64)]
    assert core_code_size(config) == 975656 - 157800 - 12 - 8 - 16 - 12 - 84 == 817724
    slots = matching.coverage(config)
    spans = matching.function_spans(config)
    assert sum(s['size'] for s in slots) == sum(s['size'] for s in spans) == 817724
    for item in slots + spans:
        for first, end in noncode_ranges(config):
            assert item['address'] + item['size'] <= first or item['address'] >= end
    assert any(s['address'] == 0x800BEB64 for s in spans)
    for name, address in [('gEmergencyRA', 0x800C77D8), ('gSortInfo', 0x800D304C)]:
        assert main_data_view(config, name, address, 4)
        assert not main_data_view(config, name, address, 8)
        assert any(s['address'] == address + 4 for s in spans)
    assert (0x800D37A8, 0x800D37FC) in noncode_ranges(config)
    assert any(s['address'] == 0x800D37FC for s in spans)


def test_main_text_views_need_a_data_slot_or_an_embedded_asset():
    slot = dict(name='gWord', address='0x80010020', size=4, sha256='0' * 64, evidence='fixture')
    config = fixture(embedded_assets=[asset('0x80010040', 64)], text_data=[slot], main_data_inventory='x')
    assert main_data_view(config, 'gOutside', 0x80010100, 4)
    assert main_data_view(config, 'gWord', 0x80010020, 4)
    assert not main_data_view(config, 'gOther', 0x80010020, 4)
    assert not main_data_view(config, 'gWord', 0x80010020, 2)
    # A view of the embedded asset (any name) stays wholly inside it; code is never viewable.
    assert main_data_view(config, 'SfAssetHog', 0x80010040, 4)
    assert main_data_view(config, 'SfAssetTail', 0x8001007C, 4)
    assert not main_data_view(config, 'SfAssetPast', 0x8001007C, 8)
    assert not main_data_view(config, 'gCode', 0x80010010, 4)


def test_retail_pchan_hog_address_is_a_data_view():
    config = matching.load_config(ROOT / 'config/ps1_matching.json')
    assert main_data_view(config, 'SfPchanHog', 0x800982FC, 4)
    assert main_data_view(config, 'gAmbientLight', 0x800D37F4, 4)
    assert not main_data_view(config, 'SfBeforeHog', 0x800982F8, 8)
