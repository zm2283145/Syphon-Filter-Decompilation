"""Synthetic INIT call, table and compass tests for the PAL joint linker."""
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'regional/joint'), str(ROOT / 'regional/tools'), str(ROOT / 'tools')]
import pal_textures as textures


def call(address):
    return 0x0c000000 | (address & 0x0fffffff) >> 2


@pytest.mark.parametrize('fault', ['extra', 'count', 'setup', 'argument', 'previous', 'foot', 'animation'])
def test_unique_texture_load_requires_all_calls_and_the_five_row_count(fault):
    labels = {'gMultiTextures': 0x8011ffff, 'SetupMultiTextures': 0x80022020,
              'strcmp': 0x80031234, 'SpriteCreateFootFx': 0x80023020,
              'ObjectTextureAnimationsHack': 0x80023458}
    image = bytearray(struct.pack('<12I', call(labels['strcmp']), 0x02802021, 0x14400009, 0x02602021,
                                  0x3c068012, 0x24c6ffff, call(labels['SetupMultiTextures']), 0x24050005,
                                  call(labels['SpriteCreateFootFx']), 0x02602021,
                                  call(labels['ObjectTextureAnimationsHack']), 0))
    assert textures.init_window(image, labels) == 24
    if fault == 'extra':
        image = image * 2
    else:
        slot = {'count': 7, 'setup': 6, 'argument': 5, 'previous': 0, 'foot': 8, 'animation': 10}[fault]
        image[4 * slot] ^= 4
    with pytest.raises(ValueError):
        textures.init_window(image, labels)


@pytest.mark.parametrize('fault', ['id', 'range', 'origin', 'step', 'blank', 'vertical', 'size', 'extent'])
def test_compass_shift_excludes_the_four_absent_marks(fault):
    source = bytearray(324)
    source[292:] = bytes([255]) * 32
    target = source.copy()
    for i in range(16):
        if i % 4 != 1:
            for data, y in [(source, 40), (target, 48)]:
                struct.pack_into('<4h', data, 164 + 8 * i, -64, y, 5, -3)
    textures.check_suffix(source, target)
    if fault == 'extent':
        target.pop()
    elif fault == 'range':
        source[60] = target[60] = 6
    else:
        target[{'id': 60, 'origin': 164, 'step': 292, 'blank': 174, 'vertical': 166, 'size': 168}[fault]] ^= 1
    with pytest.raises(ValueError):
        textures.check_suffix(source, target)
