from pathlib import Path
import sys

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from audit_text_padding import audit, text_overrun


def fake_elf(code, size, tail):
    section = dict(address=0x80010000, size=len(code) + len(tail), data=code + tail, flags=6)
    return dict(type=2, sections=[dict(address=0, size=0, data=b'', flags=0), section],
                symbols=[dict(name='Fn', type=2, section=1, value=0x80010000, size=size)])


def test_zero_alignment_fill_is_listed_but_accepted():
    code = bytes(range(1, 21))
    tail = text_overrun(fake_elf(code, 20, bytes(12)), 'Fn', 20)
    padded, bad = audit([('Fn', 20, tail), ('Exact', 16, b'')])
    assert padded == [('Fn', 20, 12)] and bad == []


def test_non_zero_fill_fails_the_audit():
    code = bytes(range(1, 21))
    tail = text_overrun(fake_elf(code, 20, b'\0\0\0\x01' + bytes(8)), 'Fn', 20)
    assert audit([('Fn', 20, tail)])[1] == ['Fn']


def test_symbol_must_span_the_credited_size():
    with pytest.raises(ValueError, match='credited size'):
        text_overrun(fake_elf(bytes(range(1, 21)), 16, bytes(12)), 'Fn', 20)