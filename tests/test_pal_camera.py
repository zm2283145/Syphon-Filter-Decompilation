"""Camera provider checks with artificial addresses and no disc inputs."""
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'regional/joint'), str(ROOT / 'regional/tools'), str(ROOT / 'tools')]
import pal_camera as camera


def test_loaded_pointer_needs_signed_gp_displacement_and_the_following_word_read():
    body = bytearray(116)
    struct.pack_into('<III', body, 0x68, 0x8f83fffc, 0, 0x8c620000)
    camera.camera_access(body, 0x80110000, 0x80110004)
    for site in (0x68, 0x6c, 0x70):
        body[site] ^= 4
        with pytest.raises(ValueError, match='indirect camera'):
            camera.camera_access(body, 0x80110000, 0x80110004)
        body[site] ^= 4


@pytest.mark.parametrize('fault', ['target', 'addend', 'width', 'height', 'offset', 'kind', 'padding'])
def test_complete_camera_label_and_single_pointer_relocation(fault):
    view = struct.pack('<4h', 0, 0, 384, 256)
    actual = struct.pack('<I', 0x80120000) + view
    label = {'name': camera.POINTER, 'value': 0, 'section': 0}
    data = {'name': '.data', 'data': bytearray(bytes(4) + view + bytes(4))}
    rel = {'name': '.rel.data', 'data': bytearray(struct.pack('<II', 0, 258))}
    obj = {'symbols': [{}, label], 'sections': [data, rel]}
    camera.check_label(obj, actual, 4)
    if fault == 'target':
        label['name'] = 'unexpected'
    elif fault in ('kind', 'offset'):
        rel['data'][4 if fault == 'kind' else 0] ^= 1
    else:
        data['data'][{'addend': 0, 'width': 8, 'height': 10, 'padding': 12}[fault]] ^= 1
    with pytest.raises(ValueError, match='camera label'):
        camera.check_label(obj, actual, 4)


def call(addr):
    return 0x0c000000 | (addr & 0x0fffffff) >> 2


@pytest.mark.parametrize('fault', ['duplicate', 'adjust', 'argument', 'camera_call', 'clear_call',
                                   'control', 'setup', 'view', 'table'])
def test_unique_view_operand_and_calls(fault):
    location = 0x80012000
    labels = {'gCamera': 0x80117ffc, 'sf_game_camera_control': 0x80120908,
              'GameCameraInit': location - 0xc0, 'CameraInit': 0x80012340,
              'memset': 0x80020020, 'SfGcData_80115D88': 0x80118000}
    image = bytearray(0x800)
    struct.pack_into('<I', image, 24, location)
    image.extend(struct.pack(
        '<22I', 0x8f84fffc, 0x3c028012, 0x24428000, 0xafa20014, 0x24020960, 0xafa2001c,
        0x3c028010, 0x24421000, 0xafa20020, 0x3c028010, 0x24421108, 0xafa00018, 0xafa20024,
        0xafa00028, 0xafa0002c, call(labels['CameraInit']), 0xafa30010, 0x3c048012, 0x24840908,
        0x00002821, call(labels['memset']), 0x24060258))
    camera.setup_window(image, labels, 0x80118000)
    if fault == 'duplicate':
        image.extend(image[0x800:])
    elif fault == 'view':
        labels['SfGcData_80115D88'] += 4
    elif fault == 'setup':
        labels['GameCameraInit'] -= 4
    else:
        site = {'adjust': 2, 'argument': 3, 'camera_call': 15, 'clear_call': 20, 'control': 18, 'table': 10}
        image[0x800 + 4 * site[fault]] ^= 4
    with pytest.raises(ValueError):
        camera.setup_window(image, labels, 0x80118000)


def test_only_reviewed_views_may_overlap_the_full_label():
    records = [{'name': 'gCamera', 'address': '0x80123410', 'size': 4}]
    camera.check_views(records, 0x80123410, False)
    records.append({'name': 'SfGcData_80115D88', 'address': '0x80123414', 'size': 4})
    camera.check_views(records, 0x80123410, True)
    with pytest.raises(ValueError):
        camera.check_views(records, 0x80123410, False)
    records.append({'name': 'other', 'address': '0x80123418', 'size': 4})
    with pytest.raises(ValueError):
        camera.check_views(records, 0x80123410, True)
