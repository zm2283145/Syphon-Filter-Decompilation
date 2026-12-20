import struct

import pytest

import rebuild_us as pack


def test_header_serializes_the_linked_entry_without_retail_bytes():
    header = pack.header(0x800e3da4)
    assert len(header) == 2048 and header[:8] == b'PS-X EXE'
    assert struct.unpack_from('<4I', header, 0x10) == (0x800e3da4, 0, 0x80010000, 0x1b7000)
    assert struct.unpack_from('<2I', header, 0x30) == (0x801ffff0, 0)
    assert not any(header[0x84:])
    assert 2048 + pack.END - pack.LOAD == 1800192


def test_packer_cannot_supply_the_four_linked_array_tails():
    for lo, hi in [(0x8010fdaa, 0x8010fdb8), (0x80114bfa, 0x80114c08),
                   (0x80115610, 0x80115618), (0x80115a60, 0x80115a68)]:
        assert all(end <= lo or start >= hi for start, end in pack.ZERO_SPANS)


def test_packer_rejects_holes_overlaps_empty_and_truncated_inputs():
    assert pack.pack_spans([(6, b'b'), (4, b'a\x00')], 4, 7) == b'a\x00b'
    for parts in ([(4, b'a'), (6, b'b')], [(4, b'ab'), (5, b'c')],
                  [(4, b'a'), (5, b'')], [(4, b'abc!')], [(4, b'ab')]):
        with pytest.raises(ValueError):
            pack.pack_spans(parts, 4, 7)


def test_archive_uses_linked_stamp_and_requires_matching_layout_and_payload():
    source = struct.pack('<6I', 17, 1, 20, 24, 32, 0) + b'ONE.HAN\0' + bytes(range(16))
    directory = struct.pack('<I', 18) + source[4:32]
    digest = pack.sha(directory + source[32:])
    assert pack.media_payload('PCHAN', directory, source, 1, digest) == source[32:]
    with pytest.raises(ValueError, match='directories'):
        pack.media_payload('PCHAN', directory, source.replace(b'ONE', b'TWO'), 1, digest)
    with pytest.raises(ValueError, match='fingerprint'):
        pack.media_payload('PCHAN', directory, source[:-1] + b'x', 1, digest)
    with pytest.raises(ValueError, match='fingerprint'):
        pack.media_payload('PCHAN', source[:32], source, 1, digest)


def test_linked_archive_must_have_an_initialized_main_section(monkeypatch):
    monkeypatch.setattr(pack, 'HOG_INPUTS', [('PCHAN', 0x800982fc)])
    entry = 0x800e3da4
    code = dict(name='.u1', address=entry, type=1, flags=6, size=4, data=b'code')
    data = dict(name='.u2', address=0x800982fc, type=1, flags=2, size=4, data=b'data')
    symbols = [dict(name='__SN_ENTRY_POINT', section=1, value=entry, binding=1),
               dict(name='__sf_hog_PCHAN', section=2, value=0x800982fc, binding=1)]
    elf = dict(type=2, symbols=symbols, sections=[dict(flags=0), code, data])
    assert pack.main_parts(elf, {}, entry)[1] == {'PCHAN': b'data'}
    with pytest.raises(ValueError, match='SNMAIN'):
        pack.main_parts(elf, {}, entry + 4)
    data['type'] = 8
    with pytest.raises(ValueError, match='HOG owner'):
        pack.main_parts(elf, {}, entry)
    symbols[0]['section'] = 0
    with pytest.raises(ValueError, match='Unresolved'):
        pack.main_parts(elf, {}, entry)


def test_bad_rebuild_cannot_pass_original_comparison():
    with pytest.raises(ValueError, match='fingerprint'):
        pack.verify_exe(b'corrupt', {'original_executable_sha256': pack.sha(b'original')})


def test_private_outputs_keep_archival_overlay_separate(tmp_path, monkeypatch):
    monkeypatch.setattr(pack, 'ROOT', tmp_path)
    archive = pack.write_files(b'archive', {'TCACHE': b'cache'})
    source = pack.write_files(b'source', {'MOVIE': b'movie'})
    assert (archive / 'BIN/TCACHE.OVL').read_bytes() == b'cache'
    assert not (source / 'BIN/TCACHE.OVL').exists()
    assert (source / 'BIN/MOVIE.OVL').read_bytes() == b'movie'
    assert (source / 'SCUS_942.40').read_bytes() == b'source'
