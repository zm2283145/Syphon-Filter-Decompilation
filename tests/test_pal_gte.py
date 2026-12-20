"""Check LOS setup assembly and the sixteen existing matrix words."""
from pathlib import Path
import struct
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'regional/joint'), str(ROOT / 'regional/tools'), str(ROOT / 'tools')]
import pal_gte as gte


@pytest.mark.parametrize('symbol', [gte.WORLD, gte.BACKUP])
@pytest.mark.parametrize('fault', ['hole', 'size', 'owner', 'caller', 'site', 'offset'])
def test_all_eight_words_are_independently_witnessed(symbol, fault):
    labels = {symbol: 0x80120200}
    units = []
    for offset in range(0, 32, 4):
        row = dict(name='field', size=4, address=labels[symbol] + offset,
                   witness=['MAIN', gte.CALLER, gte.WITNESSES[symbol], symbol, offset])
        units.append(gte.Unit('MAIN', row, None, False, {}, storage=True))
    assert gte.matrix_peers(units, labels, symbol) == set(range(8))
    if fault == 'hole':
        units.pop(3)
    elif fault == 'size':
        units[6].row['size'] = 2
    else:
        units[5].row['witness'][{'caller': 1, 'site': 2, 'owner': 3, 'offset': 4}[fault]] = None
    with pytest.raises(ValueError):
        gte.matrix_peers(units, labels, symbol)


@pytest.mark.parametrize('name,site', [(gte.SINGLE, 40), (gte.SINGLE, 44), (gte.SINGLE, 48),
                                      (gte.SINGLE, 340), (gte.BOTH, 48), (gte.BOTH, 52),
                                      (gte.BOTH, 344), (gte.BOTH, 404), (gte.BOTH, 408)])
def test_matrix_pass_cannot_change_loads_or_loop_target(name, site):
    labels = {gte.WORLD: 0x80130010, gte.BACKUP: 0x8012ffff}
    address = 0x80022000
    raw = bytearray(496)
    first = 48
    if name == gte.BOTH:
        first = 52
        struct.pack_into('<II', raw, 44, 0x3c1e8013, 0x27deffff)
        struct.pack_into('<III', raw, 400, 0x3c1e8013, 0x27de0010, 0x0800880d)
    else:
        struct.pack_into('<II', raw, 40, 0x3c1e8013, 0x27de0010)
    struct.pack_into('<5I', raw, first, 0x8fc80000, 0x8fc90004, 0x8fca0008, 0x8fcb000c, 0x8fcc0010)
    struct.pack_into('<3I', raw, first + 284, 0x8fc80014, 0x8fc90018, 0x8fca001c)
    gte.matrix_body(name, raw, address, labels)
    raw[site] ^= 1
    with pytest.raises(ValueError):
        gte.matrix_body(name, raw, address, labels)
