"""Audit the US joint ELFs against both retail inputs, without awarding matching credit."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import struct

from elf32 import read_elf
from matching_config import ROOT, read_config
from overlay_matching import load_matching
from overlay_scopes import integer, load_scopes


def retail_inputs(config, version):
    """Authenticate executable and individual overlay files from the selected disc."""
    registry = json.loads((ROOT / 'config/bytematch.json').read_text())
    path = ROOT / registry['input_executables'][version]
    exe = path.read_bytes()
    # Both US revisions have the same executable fingerprint.
    if hashlib.sha256(exe).hexdigest() != config['original_executable_sha256']:
        raise ValueError('Unexpected US executable: ' + version)
    base, = struct.unpack_from('<I', exe, 0x18)
    banks = {'MAIN': (base, exe[0x800:])}
    inventory = dict(version=version, overlay_scope_inventory=config['overlay_scope_inventory'])
    for scope in load_scopes(inventory, authenticate=True):
        banks[scope['id']] = integer(scope['load_address']), (ROOT / scope['input']).read_bytes()
    return banks


def probes(row):
    if isinstance(row, list):
        for item in row:
            yield from probes(item)
    elif isinstance(row, dict):
        if 'image' in row:
            yield row['image']
        for item in row.values():
            yield from probes(item)


def switched_sections(report):
    owners = {}
    for bank, labels in report['MAIN']['uncredited_park_damage']['banks'].items():
        for name in labels:
            if name in owners or bank not in report:
                raise ValueError('Ambiguous switched section: ' + name)
            owners[name] = bank
    return owners


def section_bank(image, section, switched):
    """Select the active file before looking at the bytes. INIT may reside above a level."""
    addr = section['address']
    if addr < 0x8013d630:
        return 'MAIN'
    if addr >= 0x80160000 and image in ('PARK2-state', 'INIT-hogs'):
        return 'MAIN'
    if addr >= 0x8014c0a8:
        return 'INIT'
    if image == 'PARK2-state':
        return switched[section['name']]
    if image in ('STATE-call', 'SUBWAY-init', 'INIT-call', 'INIT-stream'):
        if addr < 0x80146630:
            return 'TCACHE'
        return 'SUBWAY' if image == 'SUBWAY-init' else 'TITLE'
    if image in ('CARD-call', 'MOVIE-state', 'TITLE-game', 'DISPLAY-call', 'DOOR-post'):
        return 'MOVIE' if addr < 0x80146630 else 'TITLE'
    if image == 'INTERFACE-call':
        return 'TITLE'
    return image.split('-', 1)[0]


def check_image(image, elf, switched, discs):
    if elf['type'] != 2 or any(s['name'] and not s['section'] for s in elf['symbols']):
        raise ValueError('Incomplete executable: ' + image)
    initialized = own = 0
    for sec in elf['sections']:
        if not sec['flags'] & 2 or not sec['size'] or sec['type'] == 8:
            continue
        bank = section_bank(image, sec, switched)
        for version, inputs in discs.items():
            base, data = inputs[bank]
            offset = sec['address'] - base
            if (sec['type'] != 1 or len(sec['data']) != sec['size'] or offset < 0
                    or sec['data'] != data[offset:offset + sec['size']]):
                raise ValueError(f"{version} {image} {bank} {sec['name']} mismatch at {sec['address']:#x}")
        initialized += 1
        if bank == image:
            own += sec['size']
    if not initialized:
        raise ValueError('Missing initialized sections: ' + image)
    return initialized, own


def overlay_rows(config):
    return {(bank['id'], row['name']): row for bank in load_matching(config, authenticate=True)
            for row in bank['functions']}


def revision_rows(config):
    # The supplemental inventory tracks a subset. Do not silently extend
    # that inventory when extra bodies match the Rev 1 disc.
    other = dict(config, version='SCUS_942.40_REV1_MAIN',
                 overlay_matching_inventory='config/overlay_matching_ntsc-u-v1.1.json')
    other.pop('overlay_data_inventory', None)
    return overlay_rows(other)


def tracked_functions(elf, rows, image, switched):
    """A partial body, local label or pointer into another provider cannot count."""
    for sym in elf['symbols']:
        name = sym['name']
        if not sym['binding'] or not 0 < sym['section'] < len(elf['sections']):
            continue
        sec = elf['sections'][sym['section']]
        if sec['type'] != 1 or sec['flags'] & 6 != 6:
            continue
        key = section_bank(image, sec, switched), name
        if key not in rows:
            continue
        row = rows[key]
        if (sec['size'] != row['size']
                or sym['value'] != sec['address'] or sym['value'] != integer(row['address'])):
            continue
        if hashlib.sha256(sec['data']).hexdigest() != row['target_sha256']:
            raise ValueError('Unexpected body for ' + name)
        yield key


def summarize(rows, ordinary, seen):
    def totals(group):
        return dict(functions=len(group), size=sum(rows[key]['size'] for key in group))

    missing = rows.keys() - seen
    return dict(tracked=totals(rows), ordinary=totals(rows.keys() & ordinary),
                contextual=totals(rows.keys() & (seen - ordinary)), remaining=totals(missing),
                missing=sorted(f'{bank}.{name}' for bank, name in missing))


def verify_switched(record, evidence, rows):
    """Each body must exist in this one file regardless of copies in other probes."""
    supplemental = record['supplemental']
    image = record['image']
    seen = {f'{b}.{n}' for (b, n), files in evidence.items() if image in files}
    if (image != 'PARK2-state.elf' or record['tracked'] != len(rows)
            or seen != {f'{b}.{n}' for b, n in rows}
            or len(set(supplemental)) != len(supplemental) or not set(supplemental) <= seen
            or not 0 < record['path_functions'] == len(seen) - len(supplemental)):
        raise ValueError('Switched function inventory mismatch')
    return dict(image=image, tracked=len(seen), path_functions=record['path_functions'],
                supplemental=len(supplemental))


def audit(folder, config, discs, overlays, revision):
    report = json.loads((folder / 'report.json').read_text())
    if not discs or any(banks.keys() != report.keys() for banks in discs.values()):
        raise ValueError('Unexpected bank inventory')
    names = {b + '.elf' for b in report} | set(probes(report))
    paths = sorted(folder.glob('*.elf'))
    if set(report) & {Path(name).stem for name in probes(report)} or {p.name for p in paths} != names:
        raise ValueError('Missing or stale joint ELF')
    main = {('MAIN', row['name']): row for row in config['functions']}
    rows = main | overlays
    for key, other in revision.items():
        if key not in overlays or any(overlays[key][k] != other[k] for k in ('address', 'size', 'target_sha256')):
            raise ValueError('Revision inventory differs: ' + key[1])
    groups = switched_sections(report)
    evidence = defaultdict(list)
    initialized = ordinary_bytes = 0
    for path in paths:
        elf = read_elf(path)
        count, own = check_image(path.stem, elf, groups, discs)
        initialized += count
        if path.stem in report:
            totals = report[path.stem]
            if own != totals['code'] + totals['data']:
                raise ValueError('Ordinary byte count mismatch: ' + path.name)
            ordinary_bytes += own
        for key in tracked_functions(elf, rows, path.stem, groups):
            evidence[key].append(path.name)
    ordinary = {key for key, images in evidence.items() if key[0] + '.elf' in images}
    reported = {(b, r['name']) for b, result in report.items() for r in result['providers']
                if r['kind'] in ('code', 'assembly')}
    if reported != ordinary or any(n not in report[b]['excluded'] for b, n in rows.keys() - ordinary):
        raise ValueError('Tracked provider mismatch')
    switched = verify_switched(report['MAIN']['uncredited_park_damage'], evidence, rows)
    return dict(versions=list(discs), images=len(paths), initialized_sections=initialized, switched=switched,
                ordinary_bytes=ordinary_bytes, main=summarize(main, ordinary, evidence.keys()),
                overlays=summarize(overlays, ordinary, evidence.keys()),
                rev1_overlays=summarize(revision, ordinary, evidence.keys()),
                evidence={f'{b}.{n}': paths for (b, n), paths in sorted(evidence.items())})


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path, nargs='?', default=ROOT / 'local/build/ps1/joint')
    args = parser.parse_args()
    config = read_config()
    discs = {v: retail_inputs(config, v) for v in ('SCUS_942.40_MAIN', 'SCUS_942.40_REV1_MAIN')}
    result = audit(args.folder, config, discs, overlay_rows(config), revision_rows(config))
    (args.folder / 'coverage.json').write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps({k: v for k, v in result.items() if k != 'evidence'}, indent=2))
