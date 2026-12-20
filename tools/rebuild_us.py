"""Pack the US PS-X EXE from the switched GNU link and three original COMMON archives."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
from tempfile import TemporaryDirectory

import audit_native_link as audit
from elf32 import read_elf
from matching_config import ROOT, read_config
from native_link import HOG_INPUTS, hog_directory


VERSIONS = ('SCUS_942.40_MAIN', 'SCUS_942.40_REV1_MAIN')
LOAD, END = 0x80010000, 0x801c7000
# Only declared padding, the BSS/storage gap and final sector fill may
# come from the packer. No missing input may silently become a zero.
ZERO_SPANS = (
    (0x800d2be4, 0x800d2bf0),
    (0x8010fdaa, 0x8010fdb8), (0x80114bfa, 0x80114c08),
    (0x80115610, 0x80115618), (0x80115a60, 0x80115a68),
    (0x80116628, 0x80160000), (0x801c6d80, END),
)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def header(entry):
    """Build one PS-X EXE sector with the linked entry and the reviewed US stack."""
    raw = bytearray(2048)
    struct.pack_into('<8s8x4I', raw, 0, b'PS-X EXE', entry, 0, LOAD, END - LOAD)
    struct.pack_into('<I', raw, 0x30, 0x801ffff0)
    stamp = b'Sony Computer Entertainment Inc. for North America area'
    raw[0x4c:0x4c + len(stamp)] = stamp
    return bytes(raw)


def pack_spans(parts, lower, upper):
    """Require a complete partition, including explicit zero spans."""
    chunks = []
    cursor = lower
    for address, data in sorted(parts, key=lambda item: item[0]):
        if not data or address != cursor or cursor + len(data) > upper:
            raise ValueError(f'Invalid placement at {address:#x}, expected {cursor:#x}')
        chunks.append(data)
        cursor += len(data)
    if cursor != upper:
        raise ValueError(f'Incomplete image at {cursor:#x}')
    return b''.join(chunks)


def media_payload(name, directory, source, count, digest):
    """Use only member payloads. The two TIM archives have different on-disc timestamps."""
    _, _, _, offset = hog_directory(source, count, name != 'PCHAN')
    if len(directory) != offset or directory[4:] != source[4:offset]:
        raise ValueError('Linked and COMMON archive directories differ: ' + name)
    payload = source[offset:]
    if sha(directory + payload) != digest:
        raise ValueError('Unexpected rebuilt archive fingerprint: ' + name)
    return payload


def main_parts(elf, groups, entry):
    if elf['type'] != 2 or any(s['name'] and not s['section'] for s in elf['symbols']):
        raise ValueError('Unresolved or relocatable ELF')
    sections = elf['sections']
    labels = {sym['name']: sym for sym in elf['symbols'] if sym['binding']}
    start = labels['__SN_ENTRY_POINT']
    if (not 0 < start['section'] < len(sections) or start['value'] != entry
            or sections[start['section']]['address'] != entry or entry != 0x800e3da4
            or sections[start['section']]['flags'] & 6 != 6):
        raise ValueError('Entry does not identify linked SNMAIN code')
    parts, initialized = [], set()
    for index, sec in enumerate(sections):
        if not sec['flags'] & 2 or not sec['size'] or sec['type'] == 8:
            continue
        if audit.section_bank('PARK2-state', sec, groups) != 'MAIN':
            continue
        if sec['type'] != 1 or len(sec['data']) != sec['size']:
            raise ValueError('Invalid initialized section: ' + sec['name'])
        parts.append((sec['address'], sec['data']))
        initialized.add(index)
    directories = {}
    for name, addr, *_ in HOG_INPUTS:
        sym = labels['__sf_hog_' + name]
        index = sym['section']
        if index not in initialized or sym['value'] != addr or sections[index]['address'] != addr:
            raise ValueError('Wrong linked HOG owner: ' + name)
        directories[name] = sections[index]['data']
    return parts, directories


def disc_media(path):
    """Read only the three COMMON members from a private raw or cooked data track."""
    from inspect_psx_disc import Disc
    disc = Disc(path)
    try:
        files = {}
        wanted = {'COMMON/' + name + '.HOG': size for name, _, size, *_ in HOG_INPUTS}
        for row in disc.inventory():
            name = row['path']
            if name not in wanted:
                continue
            if row['is_directory'] or name in files or row['size'] != wanted[name]:
                raise ValueError('Invalid COMMON member: ' + name)
            files[name] = disc.read(row['lba'], row['size'])
        if files.keys() != wanted.keys():
            raise ValueError('Missing COMMON archive')
        return {Path(k).stem: v for k, v in files.items()}
    finally:
        disc.f.close()


def rebuild_exe(folder, archives):
    """This step reads the linked ELF, its bank inventory and COMMON files only."""
    path = folder / 'PARK2-state.elf'
    groups = audit.switched_sections(json.loads((folder / 'report.json').read_text()))
    entry, = struct.unpack_from('<I', path.read_bytes(), 24)
    parts, directories = main_parts(read_elf(path), groups, entry)
    for name, addr, size, count, digest in HOG_INPUTS:
        source = archives[name]
        if len(source) != size:
            raise ValueError('Unexpected COMMON archive size: ' + name)
        directory = directories[name]
        payload = media_payload(name, directory, source, count, digest)
        parts.append((addr + len(directory), payload))
    parts.extend((begin, bytes(end - begin)) for begin, end in ZERO_SPANS)
    return header(entry) + pack_spans(parts, LOAD, END)


def verify_exe(exe, config):
    """Compare the final file with each authenticated original, including the header."""
    if sha(exe) != config['original_executable_sha256']:
        raise ValueError('US executable fingerprint mismatch')
    registry = json.loads((ROOT / 'config/bytematch.json').read_text())
    for version in VERSIONS:
        if (ROOT / registry['input_executables'][version]).read_bytes() != exe:
            raise ValueError('Reconstructed executable differs from ' + version)


def write_files(exe, banks):
    mode = 'archive' if 'TCACHE' in banks else 'source' if banks else 'exe'
    output = ROOT / 'local/build/ps1/rebuilt' / mode
    if output.resolve() != output:
        raise ValueError('Output must stay in the private build directory')
    output.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output) as staging:
        files = {Path('SCUS_942.40'): exe}
        if banks:
            (output / 'BIN').mkdir(exist_ok=True)
            if (output / 'BIN').is_symlink():
                raise ValueError('Unexpected overlay output symlink')
            files.update({Path('BIN') / (key + '.OVL'): value for key, value in banks.items()})
        for name, payload in files.items():
            if name.is_absolute() or '..' in name.parts:
                raise ValueError('Invalid output path')
            temporary = Path(staging) / name.name
            temporary.write_bytes(payload)
            temporary.replace(output / name)
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', nargs='?', type=Path, default=ROOT / 'local/build/ps1/joint')
    media = parser.add_mutually_exclusive_group()
    media.add_argument('--disc', type=Path, help='Read COMMON archives directly from a US data track')
    media.add_argument('--common', type=Path, default=ROOT / 'local/assets/sf1-1.0/COMMON',
                        help='Directory containing INTRFACE.HOG, SPFX.HOG and PCHAN.HOG')
    overlay = parser.add_mutually_exclusive_group()
    overlay.add_argument('--source-overlays', action='store_true', help='Also verify 17 source-backed overlays')
    overlay.add_argument('--with-overlays', action='store_true',
                         help='Also verify all 18 overlays, reusing four unclassified bytes from TCACHE')
    parser.add_argument('--write', action='store_true', help='Write verified files to local/build/ps1/rebuilt')
    args = parser.parse_args()
    archives = disc_media(args.disc) if args.disc else {
        name: (args.common / (name + '.HOG')).read_bytes() for name, *_ in HOG_INPUTS}
    exe = rebuild_exe(args.folder, archives)
    config = read_config()
    verify_exe(exe, config)
    result = dict(verified=list(VERSIONS), executable_bytes=len(exe), sha256=sha(exe))
    banks = {}
    if args.with_overlays or args.source_overlays:
        from rebuild_overlays import rebuild_overlays
        discs = {v: audit.retail_inputs(config, v) for v in VERSIONS}
        banks = rebuild_overlays(args.folder, config, discs, source_only=args.source_overlays)
        omitted = {'MAIN'} if args.with_overlays else {'MAIN', 'TCACHE'}
        if len(banks) != (18 if args.with_overlays else 17) or any(
                set(banks) != original.keys() - omitted or any(banks[b] != original[b][1] for b in banks)
                for original in discs.values()):
            raise ValueError('US overlay inventory mismatch')
        result.update(overlays=len(banks), unclassified_tcache_bytes=4 if args.with_overlays else 0)
    if args.write:
        result['directory'] = str(write_files(exe, banks))
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
