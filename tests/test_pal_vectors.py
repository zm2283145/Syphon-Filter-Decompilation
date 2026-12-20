"""Fault checks for repeated and overlapping PAL vector constant pools."""
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'regional/joint'), str(ROOT / 'regional/tools'), str(ROOT / 'tools')]
import pal_vectors as vectors


def test_vector_operand_sign_extends_the_low_halfword():
    assert vectors.vector_operand(struct.pack('<II', 0x3c058012, 0x24a5fffc), 0) == 0x8011fffc


@pytest.mark.parametrize('fault', ['kind', 'offset', 'symbol', 'duplicate', 'size', 'register',
                                  'base', 'opcode', 'increment', 'addend'])
def test_both_vectors_require_complete_relocation_pairs(fault):
    sites = (('first', 0), ('second', 12))
    words = [0x3c050000, 0x24a50000, 0, 0x3c060000, 0x24c60010]
    refs = [(0, 5), (4, 6), (12, 5), (16, 6)]
    pool = bytes(32)
    symbol = {'section': 1, 'value': 0}

    def obj():
        return {'sections': [{'name': '.text', 'data': struct.pack('<5I', *words)},
                             {'name': '.rodata', 'data': pool},
                             {'name': '.rel.text', 'data': b''.join(struct.pack('<II', *r) for r in refs)}],
                'symbols': [symbol]}

    assert vectors.vector_references(obj(), sites) == pool
    if fault == 'kind':
        refs[-1] = (16, 5)
    elif fault == 'offset':
        refs[-2] = (8, 5)
    elif fault == 'symbol':
        symbol['value'] = 4
    elif fault == 'duplicate':
        refs.append(refs[0])
    elif fault == 'size':
        pool += bytes(4)
    else:
        if fault == 'register':
            words[0] ^= 1 << 16
        elif fault == 'base':
            words[0] ^= 1 << 21
        elif fault == 'opcode':
            words[1] ^= 1 << 26
        else:
            words[4] ^= 16 if fault == 'increment' else 4
    with pytest.raises(ValueError):
        vectors.vector_references(obj(), sites)


@pytest.mark.parametrize('fault', ['first', 'second', 'filename', 'view', 'length', 'neighbor', 'particle'])
def test_full_initializer_requires_the_adjacent_vector_and_boundaries(fault):
    raw = bytearray(0x900)
    start = 0x80010000
    struct.pack_into('<I', raw, 0x18, start)
    base = {'D_80011F30': start, 'D_80011F60': start + 48,
            'D_800122B4': start + 64, 'D_800122D4': start + 96}
    labels = {'SfVelocityResetTemplate': start, 'SfCollisionZeroQuad': start + 64}
    sizes = {'D_80011F30': 32, 'D_800122B4': 32}
    for at in [0x810, 0x850]:
        struct.pack_into('<4I', raw, at, 1, 1, 1, 0)
    raw[0x820:0x82c] = b's/particle.c'
    vectors.check_view(raw, base, labels, sizes)
    if fault == 'view':
        labels['SfVelocityResetTemplate'] += 16
    elif fault == 'length':
        sizes['D_800122B4'] = 16
    elif fault == 'neighbor':
        base['D_800122D4'] += 16
    elif fault == 'particle':
        base['D_80011F60'] += 4
    else:
        raw[{'first': 0x804, 'second': 0x854, 'filename': 0x82f}[fault]] ^= 1
    with pytest.raises(ValueError):
        vectors.check_view(raw, base, labels, sizes)
