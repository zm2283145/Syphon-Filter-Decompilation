"""Link the PsyQ library modules of each regional MOVIE bank from the SDK archives. No game C or data credit.

This is the regional counterpart of tools/verify_movie_sdk.py and uses the same pinned archives and modules.
Each module is located in the release's own file by its unrelocated text. Its section bases are read back from the
HI16/LO16 pairs of that text, imports come from the release's SDK manifest and from the other modules, and the whole
module is then linked and compared with the original, relocation fields included.

  python regional/overlays/movie_sdk.py --write      link and write regional/overlays/movie_sdk/<VERSION>.json
  python regional/overlays/movie_sdk.py --verify     link again and compare with the committed files

SF_PSYQ_LIB names the PsyQ 4.3 LIB folder; SF_PSYQ_LIB_42 the 4.2 one unless it is its sibling.
"""
import argparse
import os
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(Path(__file__).resolve().parent)]
import regional_lib as rl
import verify_movie_sdk as us
from track import sha

OUTPUT = 'regional/overlays/movie_sdk'
FIELD = {0x4A: 0xFC000000, 0x52: 0xFFFF0000, 0x54: 0xFFFF0000, 0x10: 0}
END = 'LIBCARD:END'  # its last 16 bytes are data that the archive keeps in .text, as in the US bank


def section(obj, name):
    return next((s for s in obj.sections.values() if s.name == name and s.data), None)


def locate(raw, text):
    """File offset of the only copy of a module's text, compared outside its relocation fields."""
    masks = [0xFFFFFFFF] * (len(text.data) // 4)
    for offset, kind, _ in text.patches:
        masks[offset // 4] &= FIELD[kind]
    want = [w & m for (w,), m in zip(struct.iter_unpack('<I', bytes(text.data)), masks, strict=True)]
    words = [w for w, in struct.iter_unpack('<I', raw[:len(raw) // 4 * 4])]
    hits = [4 * i for i in range(len(words) - len(want) + 1)
            if all(words[i + k] & masks[k] == want[k] for k in range(len(want)))]
    if len(hits) != 1:
        raise ValueError(f'{len(hits)} copies of the module text')
    return hits[0]


def section_bases(raw, offset, obj, text):
    """Bases of the module's other sections, from the HI16/LO16 pairs in the original text."""
    def split(expr):
        if expr[0] == 'secbase':
            return expr[1], 0
        if expr[0] == ('op', 0x2C):
            terms = [expr[1], expr[2]]
            base = [t for t in terms if t[0] == 'secbase']
            const = [t for t in terms if t[0] == 'const']
            if len(base) == len(const) == 1:
                return base[0][1], const[0][1]
        return None
    halves, bases = {}, {}
    for at, kind, expr in text.patches:
        key = split(expr) if kind in (0x52, 0x54) else None
        if key is not None:
            halves.setdefault(key, {}).setdefault(kind, set()).add(struct.unpack_from('<H', raw, offset + at)[0])
    for (sid, addend), found in halves.items():
        name = obj.sections[sid].name
        if len(found) != 2 or any(len(v) != 1 for v in found.values()):
            continue  # no complete pair; the full link below still checks these fields
        high, low = found[0x52].copy().pop(), found[0x54].copy().pop()
        value = (high << 16) + (low - 0x10000 if low & 0x8000 else low) - addend
        if bases.setdefault(name, value) != value:
            raise ValueError('The original text gives two bases for ' + name)
    return bases


def prove(version, lib_dir):
    """(the proof document, {row name: linked code}) for one release."""
    key = version['version']
    bank = rl.read_json(ROOT / 'regional/overlays/inventory' / (key + '.json'))
    bank = next(b for b in bank['banks'] if b['bank'] == 'MOVIE')
    raw = (ROOT / 'analysis' / version['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
    if sha(raw) != bank['file_sha256']:
        raise ValueError('The MOVIE bank differs from the release inventory: ' + key)
    load = int(bank['load_address'], 16)
    objects = us.load_objects(lib_dir)
    symbols = {}
    manifest = rl.read_json(ROOT / 'regional/sdk' / (key + '.json'))
    for row in manifest['functions'] + manifest.get('regional_only_functions', []):
        if symbols.setdefault(row['symbol'], int(row['address'], 16)) != int(row['address'], 16):
            raise ValueError('Two addresses for the MAIN library routine ' + row['symbol'])
    main = dict(symbols)
    placed, texts, rows = {}, {}, []
    for archive, name, _, _ in us.MODULES:
        text = section(objects[archive, name], '.text')
        try:
            placed[archive, name] = locate(raw, text)
        except ValueError as error:
            raise ValueError(f'{key} {archive}:{name}: {error}') from None
    for module, symbol in us.CARD_SERVICES.items():
        text = section(objects['LIBCARD', module], '.text')
        if text.patches or len(text.data) != 16:
            raise ValueError('Unexpected BIOS call stub: ' + module)
        placed['LIBCARD', module] = locate(raw, text)
    for (archive, name), offset in placed.items():
        obj = objects[archive, name]
        for symbol, sid, inner in obj.xdefs.values():
            if obj.sections[sid].name == '.text':
                if symbol in symbols and symbol not in main:
                    raise ValueError('Duplicate library export: ' + symbol)
                symbols[symbol] = load + offset + inner
    imports, references = set(), set()
    for (archive, name), offset in placed.items():
        obj, module = objects[archive, name], f'{archive}:{name}'
        text = section(obj, '.text')
        bases = {'.text': load + offset, **section_bases(raw, offset, obj, text)}
        for part in ('.text', '.rdata'):
            s = section(obj, part)
            if s is None:
                continue
            if part not in bases:
                raise ValueError(f'{key} {module}: no base for {part}')
            linked, at = us.link(obj, s, bases, symbols), bases[part] - load
            if at < 0 or bytes(linked) != raw[at:at + len(linked)]:
                raise ValueError(f'{key} {module}: linked {part} differs from the original')
            if part == '.text':
                references |= us.call_references(module, obj, s)
                texts[module] = bytes(linked)
                imports |= {obj.xrefs[e[1]] for _, _, e in s.patches if e[0] == 'sym'}
        size = us.TEXT[module][0]
        if len(texts[module]) != size + (16 if module == END else 0):
            raise ValueError(f'{module}: wrong text size')
        rows.append(dict(name='PsyQ_' + module.replace(':', '_'), module=module, address='0x%08X' % (load + offset),
                         file_offset=offset, size=size, target_sha256=sha(raw[offset:offset + size]),
                         sections={k: '0x%08X' % v for k, v in sorted(bases.items()) if k != '.text'}))
    for module, call in us.SERVICE_CALLS.items():
        if (*call, us.CARD_SERVICES[module]) not in references:
            raise ValueError('No linked call confirms the BIOS stub ' + module)
    if texts.keys() != us.TEXT.keys():
        raise ValueError('Incomplete MOVIE library module set')
    rows.sort(key=lambda r: r['file_offset'])
    game = [(f['file_offset'], f['file_offset'] + f['size']) for f in bank['functions']]
    for i, row in enumerate(rows):
        start, end = row['file_offset'], row['file_offset'] + row['size']
        if (i and start < rows[i - 1]['file_offset'] + rows[i - 1]['size']) or any(a < end and start < b for a, b in game):
            raise ValueError('Library module overlaps other code: ' + row['module'])
    doc = dict(schema_version=1, tool='regional/overlays/movie_sdk.py', version=key, bank='MOVIE',
                file_sha256=bank['file_sha256'], load_address=bank['load_address'],
                archives={k: v for k, v in us.ARCHIVES.items()},
                main_imports={s: '0x%08X' % main[s] for s in sorted(imports) if s in main and symbols[s] == main[s]},
                code_bytes=sum(r['size'] for r in rows), modules=rows)
    return doc, {'PsyQ_' + k.replace(':', '_'): v[:us.TEXT[k][0]] for k, v in texts.items()}


def bases(version, build):
    """Local only: link the committed rows again and write each module as a base object for objdiff."""
    from elf32 import write_text_elf
    doc, linked = prove(version, Path(os.environ.get('SF_PSYQ_LIB', ROOT / '../../sdk/4.3/LIB')))
    if rl.read_json(ROOT / OUTPUT / (version['version'] + '.json')) != doc:
        raise ValueError('The committed MOVIE library proof is out of date: ' + version['version'])
    paths = {}
    for row in doc['modules']:
        paths[row['name']] = path = build / 'overlay-sdk' / row['name'] / 'base.elf'
        path.parent.mkdir(parents=True, exist_ok=True)
        write_text_elf(path, linked[row['name']], int(row['address'], 16), row['name'])
    return paths


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--write', action='store_true')
    parser.add_argument('--verify', action='store_true')
    parser.add_argument('--version', action='append')
    args = parser.parse_args()
    if not os.environ.get('SF_PSYQ_LIB'):
        raise SystemExit('Set SF_PSYQ_LIB to the PsyQ 4.3 LIB folder')
    keys = args.version or sorted(p.stem for p in (ROOT / 'regional/overlays/inventory').glob('*.json'))
    for version in rl.load_versions(keys):
        doc, _ = prove(version, Path(os.environ['SF_PSYQ_LIB']))
        path = ROOT / OUTPUT / (version['version'] + '.json')
        if args.write:
            path.parent.mkdir(parents=True, exist_ok=True)
            rl.write_json(path, doc)
        elif args.verify and rl.read_json(path) != doc:
            raise ValueError('The committed MOVIE library proof is out of date: ' + version['version'])
        print(version['version'], len(doc['modules']), 'modules', doc['code_bytes'], 'bytes linked and exact')


if __name__ == '__main__':
    main()