"""Partial PAL MAIN link evidence for regional objdiff reports.

Run python3 link/pal_evidence.py to validate without game inputs. To refresh
after building the five regional ledgers, pass --generate --sdk-dir PATH
on Linux with the US and PAL executables, INIT overlays and PsyQ 4.3 LIB.
--relink --sdk-dir PATH repeats the links and compares instead of writing.

Only whole ledger functions surviving provider closure can mark core units
complete. Initialized data describes a separate, explicitly limited scope.
It excludes alignment, startup-cleared storage and all unreviewed gaps.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PAL = tuple(f'SCES_019.{n}_MAIN' for n in (13, 10, 11, 12, 14))
# The remaining initializers use the US inventory source under PAL defines.
REGIONAL_SOURCES = {
    'gCamera': 'regional/joint/camera_view.c',
    'gMultiTextures': 'regional/joint/pal_textures.c',
    'D_80116060': 'regional/joint/pal_los.c',
}
COUNTS = ('functions', 'code', 'assembly_functions', 'assembly_bytes', 'sdk_functions',
          'sdk_bytes', 'data', 'storage_bytes')


def _read(path):
    return json.loads(path.read_bytes())


def _digest(value):
    return sha256(json.dumps(value, sort_keys=True, separators=(',', ':')).encode()).hexdigest()


def _file(path):
    return sha256(path.read_bytes().replace(b'\r\n', b'\n')).hexdigest()


def _inputs(root, version, rows):
    regional = root / 'regional'
    paths = [regional / name / (version + '.json') for name in ('functions', 'inventory')]
    paths += [p for p in (regional / 'joint').iterdir() if p.suffix in {'.py', '.c', '.json'}]
    paths += [root / row['source_path'] for row in rows]
    paths += [regional / 'overlays/evidence.json']
    files = {p.relative_to(root).as_posix(): _file(p) for p in set(paths)}
    return _digest(dict(files=files, initialized=rows))


def _profile(root, version):
    profile, = (v for v in _read(root / 'regional/versions.json')['versions'] if v['version'] == version)
    ledger = _read(root / 'regional/functions' / (version + '.json'))
    if ledger['version'] != version or ledger['executable_sha256'] != profile['executable_sha256']:
        raise ValueError('PAL ledger target mismatch')
    return profile, ledger


def initialized_ranges(version, root=ROOT):
    """Disjoint initialized sections, including unresolved gaps in each."""
    if version not in PAL:
        return {}
    _load(version, root)
    profile, _ = _profile(Path(root), version)
    lower, upper = _read(Path(root) / 'link/pal.json')['versions'][version]['evidence']['initialized_range']
    return _ranges(profile, lower, upper)


def _ranges(profile, lower, upper):
    start = int(profile['text_start'], 16)
    end = int(profile['text_end_exclusive'], 16)
    gp = int(profile['global_pointer'], 16)
    if not 0x80000000 <= lower < start < end <= gp < upper:
        raise ValueError('Invalid PAL initialized ranges')
    return {'.rdata': (lower, start), '.data': (end, gp), '.sdata': (gp, upper)}


def _data_rows(root, profile, evidence):
    inventory = _read(root / 'config/main_data.json')['objects']
    sources = {row['name']: row for row in inventory}
    lower, upper = evidence['initialized_range']
    ranges = _ranges(profile, lower, upper)
    if len(inventory) != len(sources):
        raise ValueError('Invalid PAL initialized inventory')
    rows = []
    seen = set()
    previous = lower
    for name, address, size, digest in evidence['initialized']:
        if name in seen or name not in sources or not re.fullmatch('[0-9a-f]{64}', digest):
            raise ValueError('Invalid PAL initialized provider: ' + name)
        seen.add(name)
        source = sources[name]
        section = source['section']
        path = REGIONAL_SOURCES.get(name, source['source_path'])
        if not (root / path).resolve().is_relative_to(root.resolve()) or not path.endswith('.c'):
            raise ValueError('Unsafe PAL initializer source')
        # The final 14 assembler alignment bytes of ratan_tbl are unowned.
        extent = source['size'] - (14 if name == 'ratan_tbl' else 0)
        if (type(address) is not int or type(size) is not int or size <= 0 or size != extent
                or section not in ranges or address < max(previous, ranges[section][0])
                or address + size > ranges[section][1]):
            raise ValueError('Invalid or overlapping initialized extent: ' + name)
        rows.append(dict(name=name, address=address, size=size, source_path=path,
                         section=section, target_sha256=digest))
        previous = address + size
    return tuple(rows)


def _check(root, version, evidence):
    profile, ledger = _profile(root, version)
    rows = _data_rows(root, profile, evidence)
    if (evidence['profile_sha256'] != _digest(profile)
            or evidence['inputs_sha256'] != _inputs(root, version, rows)
            or evidence['executable_sha256'] != profile['executable_sha256']):
        raise ValueError('Stale PAL link inputs: ' + version)
    for field in ('elf_sha256', 'map_sha256', 'report_sha256'):
        if not re.fullmatch('[0-9a-f]{64}', evidence[field]):
            raise ValueError('Invalid PAL link fingerprint: ' + field)
    sizes = {'core/' + row['name']: row['size'] for row in ledger['functions']}
    names = evidence['units']
    if (len(sizes) != ledger['verified_functions'] or sum(sizes.values()) != ledger['verified_bytes']
            or names != sorted(set(names)) or not set(names) <= sizes.keys()):
        raise ValueError('Duplicate or unverified PAL unit')
    stats = evidence['stats'].copy()
    if set(stats) != set(COUNTS) or any(type(n) is not int or n <= 0 for n in stats.values()):
        raise ValueError('Invalid PAL provider totals')
    stats.update(linked_units=len(names), linked_unit_bytes=sum(sizes[name] for name in names))
    if (stats['linked_units'] + stats['assembly_functions'] + stats['sdk_functions'] != stats['functions']
            or stats['linked_unit_bytes'] + stats['assembly_bytes'] + stats['sdk_bytes'] != stats['code']
            or sum(row['size'] for row in rows) != stats['data']):
        raise ValueError('Inconsistent PAL link totals')
    return frozenset(names), stats, rows


def _load(version, root):
    if version not in PAL:
        return frozenset(), {}, ()
    root = Path(root)
    document = _read(root / 'link/pal.json')
    if document['schema_version'] != 1 or set(document['versions']) != set(PAL):
        raise ValueError('Invalid PAL link coverage')
    record = document['versions'][version]
    if _digest(record['evidence']) != record['sha256']:
        raise ValueError('Changed PAL link evidence: ' + version)
    return _check(root, version, record['evidence'])


def linked_units(version, root=ROOT):
    """Fully linked C units already in the exact regional function ledger."""
    return _load(version, root)[0]


def link_stats(version, root=ROOT):
    """All linked provider totals, with the C subset also broken out."""
    return _load(version, root)[1]


def initialized_data(version, root=ROOT):
    """Return just the exact, non-overlapping initialized provider spans."""
    return _load(version, root)[2]


def _capture(root, profile, ledger, folder):
    """Record the output of a fresh joint_main, which authenticates every ELF section."""
    report = _read(folder / 'report.json')['MAIN']
    key = profile['version']
    image = (root / profile['executable']).read_bytes()
    if (report['version'] != key or report['executable_sha256'] != profile['executable_sha256']
            or sha256(image).hexdigest() != report['executable_sha256']):
        raise ValueError('Wrong joint link target')
    for suffix in ('elf', 'map'):
        if sha256((folder / ('MAIN.' + suffix)).read_bytes()).hexdigest() != report[suffix + '_sha256']:
            raise ValueError('Stale PAL link artifact: ' + suffix)
    load = int.from_bytes(image[0x18:0x1c], 'little')
    clear = int(report['clear_range'][0], 16)
    functions = {row['name']: row for row in ledger['functions']}
    initializers, names = [], []
    providers = report['providers']
    if len({p['name'] for p in providers}) != len(providers):
        raise ValueError('Duplicate joint provider')
    for row in providers:
        name, address, size = row['name'], int(row['address'], 16), row['size']
        offset = address - load + 0x800
        if offset < 0x800 or size <= 0 or offset + size > len(image):
            raise ValueError('PAL provider outside executable')
        digest = sha256(image[offset:offset + size]).hexdigest()
        if row['kind'] == 'code':
            item = functions[name]
            if (address, size, digest) != (int(item['address'], 16), item['size'], item['target_sha256']):
                raise ValueError('Incomplete ledger function: ' + name)
            names.append('core/' + name)
        elif row['kind'] == 'data':
            initializers.append([name, address, size, digest])
        elif row['kind'] not in ('assembly', 'sdk'):
            raise ValueError('Unknown joint provider kind')
    for kind in ('assembly', 'sdk'):
        group = [p for p in providers if p['kind'] == kind]
        if len(group) != report[kind + '_functions'] or sum(p['size'] for p in group) != report[kind + '_bytes']:
            raise ValueError('Inconsistent PAL non-C totals')
    if sum(row['size'] for row in report['storage']) != report['storage_bytes']:
        raise ValueError('Inconsistent PAL storage total')
    record = dict(profile_sha256=_digest(profile), executable_sha256=profile['executable_sha256'],
                  elf_sha256=report['elf_sha256'], map_sha256=report['map_sha256'],
                  report_sha256=_file(folder / 'report.json'), stats={k: report[k] for k in COUNTS},
                  units=sorted(names), initialized_range=[load, clear],
                  initialized=sorted(initializers, key=lambda row: row[1]))
    record['inputs_sha256'] = _inputs(root, key, _data_rows(root, profile, record))
    _check(root, key, record)
    return dict(evidence=record, sha256=_digest(record))


def _generate(sdk_dir):
    # Only the refresh path imports the matching environment and reads local inputs.
    sys.path[:0] = [str(ROOT / d) for d in ('regional/joint', 'regional/tools', 'tools')]
    from italian_main import BUILD, joint_main, ledger_for, load_versions

    versions = {}
    for version in PAL:
        profile, = load_versions([version])
        ledger = ledger_for(profile)
        folder = BUILD / version
        build = _read(folder / 'build.json')
        expected = [(f['name'], f['address'], f['size'], f['target_sha256']) for f in ledger['functions']]
        actual = [(f['name'], f['address'], f['size'], f['compiled_sha256']) for f in build['functions']]
        if build['version'] != version or actual != expected or not all(f['exact'] for f in build['functions']):
            raise ValueError('Rebuild the regional ledger first: ' + version)
        joint_main(profile, ledger, folder, sdk_dir, with_data=True, with_storage=True)
        versions[version] = _capture(ROOT, profile, ledger, folder / 'joint-sdk-data-storage')
    return dict(schema_version=1, versions=versions)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--generate', action='store_true')
    mode.add_argument('--relink', action='store_true')
    mode.add_argument('--verify', action='store_true', help='check saved evidence (default)')
    parser.add_argument('--sdk-dir', type=Path)
    args = parser.parse_args()
    if args.generate or args.relink:
        if not args.sdk_dir or not args.sdk_dir.is_dir():
            parser.error('Provide a local PsyQ 4.3 LIB directory with --sdk-dir')
        document = _generate(args.sdk_dir.resolve())
        path = ROOT / 'link/pal.json'
        if args.generate:
            path.write_text(json.dumps(document, indent=1) + '\n', encoding='utf-8', newline='\n')
        elif document != _read(path):
            raise ValueError('Fresh PAL link evidence differs')
    for version in PAL:
        print(version, link_stats(version))


if __name__ == '__main__':
    main()
