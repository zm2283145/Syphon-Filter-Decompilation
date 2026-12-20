import hashlib
import json

import pytest

import rebuild_overlays as rebuild


def sha(data):
    return hashlib.sha256(data).hexdigest()


def section(address, data):
    return dict(address=address, size=len(data), flags=2, type=1, data=data)


def scope(bank, body, tail, *, gap=b''):
    parts = []
    if gap:
        parts.append(dict(file_offset=len(body), size=len(gap), sha256=sha(gap),
                          kind='unclassified_nonzero_gap_no_initializer_or_code_claim'))
    if tail:
        parts.append(dict(file_offset=len(body) + len(gap), size=tail, sha256=sha(bytes(tail)),
                          kind='overlay_bss_zero_storage_not_initialized_data'))
    raw = body + gap + bytes(tail)
    return dict(id=bank, load_address=0x80146630, file_size=len(raw), file_sha256=sha(raw), unclassified=parts)


def test_bank_has_no_implicit_padding_or_overlap():
    start = 0x80146630
    manifest = scope('TITLE', b'ABCD', 4)
    parts = [section(start + 2, b'CD'), section(start, b'AB')]
    assert rebuild.pack_bank(manifest, parts) == b'ABCD' + bytes(4)
    for address in (start + 1, start + 3):
        with pytest.raises(ValueError, match='section'):
            rebuild.pack_bank(manifest, [parts[1], section(address, b'CD')])
    with pytest.raises(ValueError, match='boundary'):
        rebuild.pack_bank(manifest, parts[1:])
    with pytest.raises(ValueError, match='mismatch'):
        rebuild.pack_bank(manifest, [section(start, b'ABCE')])
    manifest['unclassified'][0]['sha256'] = sha(b'ABCD')
    with pytest.raises(ValueError, match='storage'):
        rebuild.pack_bank(manifest, parts)


def test_archival_bytes_are_limited_to_the_tcache_gap():
    manifest = scope('TCACHE', b'head', 4, gap=b'hole')
    parts = [section(0x80146630, b'head')]
    assert rebuild.pack_bank(manifest, parts, archive_gap=b'hole') == b'headhole' + bytes(4)
    with pytest.raises(ValueError, match='archival'):
        rebuild.pack_bank(manifest, parts)
    with pytest.raises(ValueError, match='archival'):
        rebuild.pack_bank(manifest, parts, archive_gap=bytes(4))
    with pytest.raises(ValueError, match='archival'):
        rebuild.pack_bank(manifest | {'id': 'MENU'}, parts, archive_gap=b'hole')
    with pytest.raises(ValueError, match='archival'):
        rebuild.pack_bank(scope('TCACHE', b'xx', 0, gap=b'hole'), [section(0x80146630, b'xx')], archive_gap=b'hole')


def test_same_address_sections_follow_their_files_and_both_revisions(tmp_path, monkeypatch):
    start = 0x80146630
    banks = {'TITLE': ['.u1'], 'PARK': ['.u2']}
    report = {'MAIN': {'uncredited_park_damage': {'banks': banks}}, 'PARK': {}, 'TITLE': {}}
    (tmp_path / 'report.json').write_text(json.dumps(report))
    elf = dict(type=2, symbols=[], sections=[section(start, b'ONE') | {'name': '.u1'},
                                            section(start, b'TWO') | {'name': '.u2'}])
    monkeypatch.setattr(rebuild, 'read_elf', lambda p: elf)
    monkeypatch.setattr(rebuild, 'load_scopes', lambda c: [scope('TITLE', b'ONE', 0), scope('PARK', b'TWO', 0)])
    files = {'TITLE': (start, b'ONE'), 'PARK': (start, b'TWO')}
    copies = {'SCUS_942.40_MAIN': files, 'SCUS_942.40_REV1_MAIN': files.copy()}
    assert rebuild.rebuild_overlays(tmp_path, {}, copies) == {'TITLE': b'ONE', 'PARK': b'TWO'}
    copies['SCUS_942.40_REV1_MAIN']['PARK'] = (start, b'ONE')
    with pytest.raises(ValueError, match='REV1_MAIN'):
        rebuild.rebuild_overlays(tmp_path, {}, copies)
