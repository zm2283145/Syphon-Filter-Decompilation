import struct

import pytest

from audit_supplemental import calls, trace_paths


def test_supplemental_edges_require_exact_compiler_jal_and_linked_destination():
    text = dict(name='.text', data=struct.pack('<II', 0x0c000000, 0))
    reloc = dict(name='.rel.text', data=struct.pack('<II', 0, 4))
    source = dict(type=1, sections=[text, reloc], symbols=[dict(section=0, name='alias', value=0)])
    linked = struct.pack('<II', 0x0c004000, 0)
    dest = {'alias': ('MAIN.callback', 0x80010000)}
    assert list(calls(source, linked, dest)) == [(0, 'MAIN.callback')]
    with pytest.raises(ValueError, match='transfer'):
        list(calls(source, linked, {'alias': ('MAIN.callback', 0x80010004)}))
    for site, kind in ((0, 2), (1, 4), (4, 4)):
        reloc['data'] = struct.pack('<II', site, kind)
        with pytest.raises(ValueError, match='transfer'):
            list(calls(source, linked, dest))
    reloc['data'] = struct.pack('<II', 0, 4)
    for word in (0x0c000001, 0x08000000):
        text['data'] = struct.pack('<II', word, 0)
        with pytest.raises(ValueError, match='transfer'):
            list(calls(source, linked, dest))


def test_multiple_sites_cannot_inflate_supplemental_dependencies():
    sites = [('a', '0x100', 'b'), ('a', '0x110', 'b'), ('b', '0x200', 'c')]
    result = trace_paths({'a', 'b', 'c', 'd'}, sites)
    assert result['independent'] == ['a', 'd']
    assert result['dependencies'] == {'b': ['a', 'b'], 'c': ['a', 'b', 'c']}
    assert result['edges'] == 2
    with pytest.raises(ValueError, match='cycle'):
        trace_paths({'a', 'b', 'c'}, sites + [('c', '0x300', 'a')])
    with pytest.raises(ValueError, match='external'):
        trace_paths({'b', 'c'}, sites)
