"""Weapon subviews and packed PAL sound setting checks."""
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'regional/joint'), str(ROOT / 'regional/tools'), str(ROOT / 'tools')]
import pal_settings as settings


@pytest.mark.parametrize('fault', ['duplicate', 'missing', 'volume', 'channel', 'mode', 'stereo', 'reach'])
def test_unique_original_volume_and_stereo_arguments(fault):
    labels = {'SetMasterVolume': 0x80002000, 'SetStereoMode': 0x80004000, settings.VOLUME: 0x8011fff0}
    gp = 0x80120000
    raw = bytearray(struct.pack('<12I', 0x8385fff0, 0x0c000800, 0x2021, 0x8385fff1, 0x0c000800, 0x24040001,
                                0x8385fff2, 0x0c000800, 0x24040002, 0x9384fff3, 0x0c001000, 0))
    assert settings.sound_setup(raw, labels, gp) == 0
    if fault == 'duplicate':
        raw = raw * 2
    elif fault == 'reach':
        gp += 65536
    else:
        raw[4 * {'missing': 1, 'volume': 6, 'channel': 8, 'mode': 10, 'stereo': 9}[fault]] ^= 1
    with pytest.raises(ValueError):
        settings.sound_setup(raw, labels, gp)


@pytest.mark.parametrize('fault', ['size', 'index', 'overlap', 'extra', 'stereo', 'missing'])
def test_animation_index_shares_only_the_second_weapon_word(fault):
    fields = {settings.AVAILABLE: (0, 8), settings.INDEX: (4, 4), settings.VOLUME: (12, 1), settings.MUSIC: (14, 1)}

    def check():
        settings.verify_views([dict(name=k, address=hex(a), size=s) for k, (a, s) in fields.items()])

    check()
    fields.update({'SfByte_80116021': (13, 1), 'SfSoundStereoFlag': (15, 1)})
    check()
    if fault == 'missing':
        del fields[settings.MUSIC]
    else:
        key, pos, size = {'size': (settings.AVAILABLE, 0, 4), 'index': (settings.INDEX, 8, 4),
                          'overlap': ('misc', 6, 1), 'extra': ('misc', 12, 1),
                          'stereo': ('SfSoundStereoFlag', 16, 1)}[fault]
        fields[key] = pos, size
    with pytest.raises(ValueError):
        check()


@pytest.mark.parametrize('fault', ['relocation', 'opcode', 'register', 'index', 'offset', 'operand'])
def test_indexed_byte_load_uses_the_same_base_across_originals(fault):
    name, sites = settings.SITES['SysSoundGetMasterVolume']
    code = bytearray(struct.pack('<3I', 0x3c010000, 0x00240821, 0x80220000))
    refs = bytearray(struct.pack('<4I', 0, 5, 8, 6))
    elf = {'sections': [dict(name='.text', data=code), dict(name='.rel.text', data=refs)],
           'symbols': [dict(name=name)]}
    first = struct.pack('<3I', 0x3c018012, 0x00240821, 0x8022ffff)
    second = bytearray(struct.pack('<3I', 0x3c018012, 0x00240821, 0x80220008))
    bodies = [(first, 0x8011ffff, 0), (second, 0x80120008, 0)]
    settings.verify_access(elf, name, sites, bodies)
    buffer, at = {'relocation': (refs, 12), 'opcode': (code, 11), 'register': (second, 10),
                  'index': (second, 4), 'offset': (second, 8), 'operand': (code, 8)}[fault]
    buffer[at] ^= 1
    with pytest.raises(ValueError):
        settings.verify_access(elf, name, sites, bodies)
