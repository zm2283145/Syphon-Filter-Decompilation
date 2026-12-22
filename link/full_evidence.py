"""Evidence of the whole-release link (link/full_link.py) for the published regional reports.

  python3 link/full_evidence.py                                    check the saved evidence; needs no game file
  python3 link/full_evidence.py --generate --sdk-dir D --common D  link every release again and save the result
  python3 link/full_evidence.py --relink   --sdk-dir D --common D  link again and compare with the saved result

The evidence is bound to every list that the link reads. If one of them changes, the check fails until the release is
linked again. Linked bytes are counted here only; matched bytes stay in the reports. COVERS says what a total holds.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PATH = 'link/regional_full.json'
COVERS = {
    'linked': 'All code of MAIN and of 17 overlays (C, hand-written assembly, PsyQ library), and their initialized data.',
    'media': 'PCHAN.HOG, a game file inside MAIN, supplied from the US 1.0 disc. No PAL disc has it as a file. Its '
             'SHA-256 equals that of the copy in the executable (regional/versions.json). It is in no code or data total.',
    'whole_executable': 'The complete executable file, rebuilt from the linked bytes, zeros, a generated header and three '
                        'supplied game archives. INTRFACE.HOG and SPFX.HOG come from the Japanese executable, because no '
                        'PAL disc has them as files; SPFX.HOG also equals the US 1.0 disc file except for its time '
                        'stamp. For Japan these two are its own bytes, so its comparison proves nothing about '
                        'INTRFACE.HOG. Supplied bytes are never matched or linked bytes.',
    'library_data': "Japan only: 16 zero bytes that PsyQ 4.5's LIBCARD END module keeps after its code. They are linked "
                    'from the archive and are in no code or data total.',
    'storage': 'Cleared memory that the linked code names. It has addresses and no contents, and is in no total.',
    'left_out': 'TCACHE.OVL. Nothing explains its bytes 4 to 7.',
}
FOLDERS = ('regional/functions', 'regional/sdk', 'regional/text_data', 'regional/data/matched',
           'regional/data/matched/overlays', 'regional/overlays/inventory', 'regional/overlays/movie_sdk')


def _read(path):
    return json.loads(Path(path).read_bytes())


def inputs(version, root=ROOT):
    """Digest of the release's own lists. Their fingerprints fix every linked byte."""
    root = Path(root)
    paths = [root / folder / (version + '.json') for folder in FOLDERS]
    paths += sorted((root / 'regional/overlays/banks' / version).glob('*.json'))
    profile = next(v for v in _read(root / 'regional/versions.json')['versions'] if v['version'] == version)
    digest = sha256(json.dumps(profile, sort_keys=True).encode())
    for path in paths:
        digest.update(path.relative_to(root).as_posix().encode() + b'\0'
                      + sha256(path.read_bytes().replace(b'\r\n', b'\n')).digest())
    return digest.hexdigest()


def inline_data(version, root=ROOT):
    """Bytes of the variables between routines, without the 12 bytes that count as padding."""
    rows = _read(Path(root) / 'regional/text_data' / (version + '.json'))['text_data']
    return sum(r['size'] for r in rows if not r['name'].startswith('SfPresumedPadding'))


def expected(version, root=ROOT):
    """Bytes per bank and kind that a complete link holds, from the same lists as the report."""
    root = Path(root)
    name = version + '.json'
    size = lambda rows: sum(r['size'] for r in rows)
    ledger = _read(root / 'regional/functions' / name)['functions']
    library = _read(root / 'regional/sdk' / name)
    banks = {'MAIN': dict(code=size(r for r in ledger if not r.get('asm_source')), assembly=size(r for r in ledger if r.get('asm_source')),
                          sdk=size(library['functions'] + library.get('regional_only_functions', [])),
                          data=size(_read(root / 'regional/data/matched' / name)['objects'])
                          + inline_data(version, root))}
    data = _read(root / 'regional/data/matched/overlays' / name)
    for bank in _read(root / 'regional/overlays/inventory' / name)['banks']:
        banks[bank['bank']] = dict(code=size(bank['functions']), data=size(o for o in data['objects'] if o['bank'] == bank['bank']))
    banks['MOVIE']['sdk'] = size(_read(root / 'regional/overlays/movie_sdk' / name)['modules'])
    return banks


def load(version, root=ROOT):
    """The checked record of a wholly linked release, or None."""
    path = Path(root) / PATH
    record = _read(path)['versions'].get(version) if path.is_file() else None
    if record is None:
        return None
    if record['inputs_sha256'] != inputs(version, root):
        raise ValueError('Stale whole-release link: ' + version)
    if not re.fullmatch('[0-9a-f]{64}', record['elf_sha256']):
        raise ValueError('Invalid link fingerprint: ' + version)
    whole = record['whole_executable']
    profile = next(v for v in _read(Path(root) / 'regional/versions.json')['versions'] if v['version'] == version)
    if (whole['sha256'] != profile['executable_sha256']
            or whole['bytes'] != sum(whole[k] for k in ('linked', 'supplied_game_data', 'zero', 'header'))
            or whole['linked'] != sum(expected(version, root)['MAIN'].values())):
        raise ValueError('Invalid whole executable: ' + version)
    if {b: {k: v[1] for k, v in kinds.items() if k not in ('storage', 'media', 'library_data')} for b, kinds in record['banks'].items()} != expected(version, root):
        raise ValueError('The link does not hold every matched byte: ' + version)
    return record


def stats(record):
    total = lambda kinds, banks: sum(record['banks'][b].get(k, (0, 0))[1] for b in banks for k in kinds)
    overlays = [b for b in record['banks'] if b != 'MAIN']
    return dict(main_linked_code=total(('code', 'assembly', 'sdk'), ['MAIN']), main_linked_data=total(('data',), ['MAIN']),
                overlay_linked_code=total(('code', 'sdk'), overlays), overlay_linked_data=total(('data',), overlays),
                supplied_media=total(('media',), ['MAIN']), whole_overlay_files=len(record['whole_files']),
                whole_executable=record['whole_executable']['bytes'],
                elf_sha256=record['elf_sha256'])


def generate(sdk_dir, common, keys):
    sys.path[:0] = [str(ROOT / d) for d in ('link', 'regional/tools', 'tools')]
    import full_link
    import regional_lib
    versions = {}
    for version in regional_lib.load_versions(keys):
        record = full_link.evidence(version, sdk_dir, common)
        versions[version['version']] = dict(inputs_sha256=inputs(version['version']), **record)
    return dict(schema_version=1, tool='link/full_link.py', covers=COVERS, versions=versions)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--generate', action='store_true')
    mode.add_argument('--relink', action='store_true')
    parser.add_argument('--sdk-dir', type=Path)
    parser.add_argument('--common', type=Path, help='folder with PCHAN.HOG and SPFX.HOG from the US 1.0 disc')
    args = parser.parse_args()
    keys = [f'SCES_019.{n}_MAIN' for n in (13, 10, 11, 12, 14)] + ['SLPS_022.16_MAIN']
    if args.generate or args.relink:
        document = generate(args.sdk_dir.resolve(), args.common.resolve(), keys)
        text = json.dumps(document, indent=1) + '\n'
        if args.generate:
            (ROOT / PATH).write_text(text, encoding='utf-8', newline='\n')
        elif json.loads(text) != _read(ROOT / PATH):
            raise ValueError('A fresh link differs from the saved evidence')
    for version in _read(ROOT / PATH)['versions']:
        print(version, stats(load(version)))


if __name__ == '__main__':
    main()