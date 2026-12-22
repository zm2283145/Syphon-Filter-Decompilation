"""Partial Japanese MAIN link evidence for the regional objdiff report.

Run python3 link/jp_evidence.py to validate without game inputs. To refresh
after building the Japanese ledger, pass --generate --sdk-dir PATH on Linux with
the US and Japanese executables, INIT overlays and PsyQ 4.3 LIB. --relink
--sdk-dir PATH repeats the link and compares instead of writing.

The record has the pal_evidence.py format and passes the same checks, in a
separate file so neither release set can make the other stale.
"""
import argparse
import importlib.util
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
VERSION = 'SLPS_022.16_MAIN'
EVIDENCE = 'link/jp.json'

# A private instance of the PAL validator with Japanese sources and inputs.
_spec = importlib.util.spec_from_file_location('sf_jp_link_base', Path(__file__).with_name('pal_evidence.py'))
base = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(base)
base.PAL = (VERSION,)
base.REGIONAL_SOURCES = {'D_80116060': 'regional/joint_japan/los_flags.c'}
_shared_inputs = base._inputs


def _inputs(root, version, rows):
    own = [p for p in (root / 'regional/joint_japan').iterdir() if p.suffix in {'.py', '.c', '.json'}]
    own.append(root / 'regional/sdk' / (version + '.json'))
    files = {p.relative_to(root).as_posix(): base._file(p) for p in own}
    return base._digest(dict(shared=_shared_inputs(root, version, rows), japan=files))


base._inputs = _inputs


def _load(root):
    root = Path(root)
    document = base._read(root / EVIDENCE)
    if document['schema_version'] != 1 or document['version'] != VERSION:
        raise ValueError('Invalid Japanese link coverage')
    if base._digest(document['evidence']) != document['sha256']:
        raise ValueError('Changed Japanese link evidence')
    return document['evidence'], base._check(root, VERSION, document['evidence'])


def linked_units(version, root=ROOT):
    """Fully linked C units already in the exact Japanese function ledger."""
    return _load(root)[1][0] if version == VERSION else frozenset()


def link_stats(version, root=ROOT):
    """All linked provider totals, with the C subset also broken out."""
    return _load(root)[1][1] if version == VERSION else {}


def initialized_data(version, root=ROOT):
    """Just the exact, non-overlapping initialized provider spans."""
    return _load(root)[1][2] if version == VERSION else ()


def initialized_ranges(version, root=ROOT):
    """Disjoint initialized sections, including unresolved gaps in each."""
    if version != VERSION:
        return {}
    evidence, _ = _load(root)
    profile, _ = base._profile(Path(root), version)
    return base._ranges(profile, *evidence['initialized_range'])


def _generate(sdk_dir):
    sys.path.insert(0, str(ROOT / 'regional/joint_japan'))
    from japan_main import BUILD, ledger_for, link_japan, load_versions

    profile, = load_versions([VERSION])
    ledger = ledger_for(profile)
    build = base._read(BUILD / VERSION / 'build.json')
    expected = [(f['name'], f['address'], f['size'], f['target_sha256']) for f in ledger['functions']]
    actual = [(f['name'], f['address'], f['size'], f['compiled_sha256']) for f in build['functions']]
    if build['version'] != VERSION or actual != expected or not all(f['exact'] for f in build['functions']):
        raise ValueError('Rebuild the Japanese ledger first')
    _, folder = link_japan(sdk_dir)
    return dict(schema_version=1, version=VERSION, **base._capture(ROOT, profile, ledger, folder))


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
        path = ROOT / EVIDENCE
        if args.generate:
            path.write_text(json.dumps(document, indent=1) + '\n', encoding='utf-8', newline='\n')
        elif document != base._read(path):
            raise ValueError('Fresh Japanese link evidence differs')
    print(VERSION, link_stats(VERSION))


if __name__ == '__main__':
    main()
