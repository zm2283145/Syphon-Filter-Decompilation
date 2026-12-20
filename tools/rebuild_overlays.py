"""Reconstruct private US overlay files from the switched ELF and declared storage."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path

from audit_native_link import retail_inputs, section_bank, switched_sections
from elf32 import read_elf
from matching_config import ROOT, read_config
from overlay_scopes import integer, load_scopes


def pack_bank(scope, sections, *, archive_gap=None):
    """Every byte requires a section, declared zero tail or explicit TCACHE exception."""
    bank = scope['id']
    base = integer(scope['load_address'])
    size = integer(scope['file_size'])
    out = bytearray()
    for sec in sorted(sections, key=lambda s: s['address']):
        if (sec['type'] != 1 or sec['address'] != base + len(out)
                or not 0 < sec['size'] == len(sec['data']) or len(out) + sec['size'] > size):
            raise ValueError('Missing or overlapping initialized section: ' + bank)
        out.extend(sec['data'])
    for excluded in scope['unclassified']:
        offset, count = integer(excluded['file_offset']), integer(excluded['size'])
        if offset != len(out) or not 0 < count <= size - offset:
            raise ValueError('Unexpected overlay boundary: ' + bank)
        if excluded['kind'] == 'overlay_bss_zero_storage_not_initialized_data' and offset + count == size:
            raw = bytes(count)
        elif ((bank, offset, count) == ('TCACHE', 4, 4)
              and excluded['kind'] == 'unclassified_nonzero_gap_no_initializer_or_code_claim'
              and archive_gap is not None and len(archive_gap) == 4):
            # This four-byte span has no source attribution and earns no link credit.
            raw = archive_gap
        else:
            raise ValueError('Unsupported or missing archival span: ' + bank)
        if hashlib.sha256(raw).hexdigest() != excluded['sha256']:
            raise ValueError('Bad storage or archival span: ' + bank)
        out.extend(raw)
    if len(out) != size or hashlib.sha256(out).hexdigest() != scope['file_sha256']:
        raise ValueError('Reconstructed overlay mismatch: ' + bank)
    return bytes(out)


def rebuild_overlays(folder, config, discs, *, source_only=False):
    """Return bank -> bytes after comparing the same reconstruction with both US revisions."""
    if set(discs) != {'SCUS_942.40_MAIN', 'SCUS_942.40_REV1_MAIN'}:
        raise ValueError('Both US disc inventories are required')
    report = json.loads((folder / 'report.json').read_text())
    switched = switched_sections(report)
    image = 'PARK2-state'
    elf = read_elf(folder / (image + '.elf'))
    if elf['type'] != 2 or any(s['name'] and not s['section'] for s in elf['symbols']):
        raise ValueError('Expected a fully linked switched ELF')
    sections = defaultdict(list)
    for sec in elf['sections']:
        if sec['flags'] & 2 and sec['size'] and sec['type'] != 8:
            bank = section_bank(image, sec, switched)
            if bank != 'MAIN':
                sections[bank].append(sec)
    scopes = load_scopes(config)
    if sections.keys() != {s['id'] for s in scopes}:
        raise ValueError('Incomplete switched overlay inventory')
    outputs = {}
    for scope in scopes:
        bank = scope['id']
        gap = None
        if bank == 'TCACHE':
            if source_only:
                continue
            gap = discs[config['version']][bank][1][4:8]
        candidate = pack_bank(scope, sections[bank], archive_gap=gap)
        for version, files in discs.items():
            if files[bank] != (integer(scope['load_address']), candidate):
                raise ValueError(f'{version} does not match reconstructed {bank}')
        outputs[bank] = candidate
    return outputs


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path, nargs='?', default=ROOT / 'local/build/ps1/joint')
    parser.add_argument('--source-only', action='store_true', help='omit TCACHE and use no archival bytes')
    parser.add_argument('--write', action='store_true', help='write verified files under local/rebuilt-overlays')
    args = parser.parse_args()
    config = read_config()
    discs = {v: retail_inputs(config, v) for v in ('SCUS_942.40_MAIN', 'SCUS_942.40_REV1_MAIN')}
    files = rebuild_overlays(args.folder, config, discs, source_only=args.source_only)
    dest = ROOT / 'local/rebuilt-overlays' / ('source' if args.source_only else 'archive') / 'BIN'
    if args.write:
        dest.mkdir(parents=True, exist_ok=True)
    for bank, data in sorted(files.items()):
        print(bank, len(data), hashlib.sha256(data).hexdigest())
        if args.write:
            (dest / (bank + '.OVL')).write_bytes(data)
    print('Verified both US revisions:', len(files), 'files,', sum(map(len, files.values())), 'bytes')
    print('TCACHE omitted' if args.source_only else 'Uncredited archival input: TCACHE +4..+7 (4 bytes)')
