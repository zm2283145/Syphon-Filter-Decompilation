"""Apply local symbol research to an imported xport source tree, once.

This performs identifier-only renames, records confidence, and moves selected
functions into recovered source paths. It does not certify upstream C behavior.
"""
import argparse
import collections
import csv
import json
import re
from pathlib import Path
import xml.etree.ElementTree as ET

from compare_builds import exe_info, normalize

TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\x27(?:\\.|[^\x27\\])*\x27|[A-Za-z_]\w*', re.S)
FUNCTION = re.compile(r'^[ \t]*(?:(?:__declspec\([^)]*\)|[A-Za-z_]\w*)[ \t*]+)+(?P<name>[A-Za-z_]\w*)[ \t]*\([^;{}]*\)[ \t\r\n]*\{', re.M)


def masked_c(text):
    def replace(match):
        token = match.group()
        if token.startswith(('//', '/*', '"', "'")):
            return ''.join('\n' if c == '\n' else ' ' for c in token)
        return token
    return TOKEN.sub(replace, text)


def functions(text):
    mask = masked_c(text)
    depth, top_opens = 0, set()
    for m in re.finditer(r'[{}]', mask):
        if m.group() == '{':
            if depth == 0:
                top_opens.add(m.start())
            depth += 1
        else:
            depth -= 1
        if depth < 0:
            raise ValueError('Unbalanced source braces')
    if depth:
        raise ValueError('Unbalanced source braces')
    result = []
    for m in FUNCTION.finditer(mask):
        brace = m.end() - 1
        if brace not in top_opens:
            continue
        depth = 1
        for end in re.finditer(r'[{}]', mask[brace + 1:]):
            depth += 1 if end.group() == '{' else -1
            if depth == 0:
                result.append(dict(name=m['name'], start=m.start(), end=brace + 2 + end.start()))
                break
    return result


def replace_identifiers(text, mapping):
    return TOKEN.sub(lambda m: mapping.get(m.group(), m.group()), text)


def guest_symbol_name(original_name):
    """Prefix a complete MAP identifier; leading underscores distinguish entries."""
    if not isinstance(original_name, str) or not re.fullmatch(r'[A-Za-z_]\w*', original_name):
        raise ValueError('Expected one valid original C identifier')
    return 'sf_' + original_name


def inferred_source(name):
    rules = [
        (r'^(?:Player|PLAYERObj)', 's/player.c'),
        (r'^NPC', 's/npc.c'),
        (r'^CAS', 's/cas.c'),
        (r'^Weapon', 's/weapon.c'),
        (r'^Particle', 's/particle.c'),
        (r'^Path', 's/path.c'),
        (r'^Terrain', 's/terrain.c'),
        (r'^EGSDevice', 's/egsdev.c'),
        (r'^EGSMem', 's/egsmem.c'),
        (r'^EGSTexture', 's/egstex.c'),
        (r'^EGSFile', 's/egsfile.c'),
        (r'^EGSHog', 's/egshog.c'),
    ]
    return next((path for pattern, path in rules if re.search(pattern, name)), None)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source', type=Path, default=Path('src/xport'))
    ap.add_argument('--prototype', type=Path, default=Path('analysis/prototype-1998-11-11'))
    ap.add_argument('--comparison', type=Path, default=Path('analysis/comparison'))
    ap.add_argument('--manifest', type=Path, default=Path('config/source_migration.json'))
    args = ap.parse_args()
    if args.manifest.exists():
        raise SystemExit('Migration manifest exists; refusing to repeat a one-time source migration')
    originals = {p: p.read_text(encoding='utf-8-sig') for p in sorted(args.source.rglob('*')) if p.suffix in ('.c', '.h')}
    all_functions = {p: functions(text) for p, text in originals.items() if p.suffix == '.c'}
    definition_counts = collections.Counter(f['name'] for fs in all_functions.values() for f in fs)
    code_rows = list(csv.DictReader((args.comparison / 'core_code_matches.csv').open()))
    usable_rows = [r for r in code_rows if r['retail_address'] and 'conflict' not in r['status'] and 'review' not in r['status']]
    if len({r['retail_address'] for r in usable_rows}) != len(usable_rows):
        raise ValueError('Multiple prototype identities share one retail target; resolve collisions before renaming')
    by_retail = {int(r['retail_address'], 16): r for r in usable_rows}
    mapping, entries = {}, []
    for address, row in sorted(by_retail.items()):
        original = f'sub_{address:08X}'
        if original not in definition_counts:
            continue
        names = row['names'].split(';')
        original_name = next((n for n in names if re.fullmatch(r'[A-Za-z_]\w*', n) and not n.startswith('_')), names[0])
        # A project prefix avoids collisions with SDK/libc and independent C tests.
        if not re.fullmatch(r'[A-Za-z_]\w*', original_name):
            continue
        renamed = guest_symbol_name(original_name)
        if not re.fullmatch(r'[A-Za-z_]\w*', renamed) or renamed in definition_counts or renamed in mapping.values():
            continue
        mapping[original] = renamed
        entries.append(dict(old_name=original, new_name=renamed, original_symbol=original_name,
                            prototype_address=row['prototype_address'], retail_address=row['retail_address'],
                            identity_evidence=row['status'], span_bytes=int(row['span_bytes']),
                            source_path=None, source_attribution='unresolved', origin_files=[], moved_definitions=0))
    info_by_old = {r['old_name']: r for r in entries}
    prototype = exe_info(args.prototype / 'extracted/SCUS_942.40')
    _, references = normalize(prototype['data'], prototype['gp'])
    paths = {int(r['address'], 16): r['normalized_path'] for r in csv.DictReader((args.prototype / 'source_paths.csv').open()) if r['binary'] == 'SCUS_942.40'}
    for entry in entries:
        offset = int(entry['prototype_address'], 16) - prototype['load']
        source_paths = {paths[ref[1]] for i in range(offset // 4, (offset + entry['span_bytes']) // 4) if (ref := references.get(i)) and ref[1] in paths}
        if len(source_paths) == 1:
            entry['source_path'] = next(iter(source_paths))
            entry['source_attribution'] = 'direct_compiled_path_reference'
        elif (path := inferred_source(entry['original_symbol'])):
            entry['source_path'] = path
            entry['source_attribution'] = 'name_prefix_inference'
    # Name data addresses with consistent references from at least two code spans.
    data_rows = list(csv.DictReader((args.comparison / 'data_reference_candidates.csv').open()))
    address_names = {}
    for row in sorted(data_rows, key=lambda r: (not r['name'].startswith('g'), r['name'].startswith('_'), r['name'])):
        if row['status'] != 'multi_function_reference_candidate' or not re.fullmatch(r'[A-Za-z_]\w*', row['name']):
            continue
        address_names.setdefault(int(row['retail_address'], 16), 'SF_ADDR_' + row['name'])
    macros = ['#ifndef SF_SYMBOL_ADDRESSES_H', '#define SF_SYMBOL_ADDRESSES_H', '',
              '/* Candidate identities from consistent cross-build references.',
              ' * Addresses are for the shared supplied retail executable only. */']
    for address, name in sorted(address_names.items()):
        macros.append(f'#define {name} 0x{address:08X}u')
    macros.extend(['', '#endif', ''])
    (args.source / 'symbol_addresses.h').write_text('\n'.join(macros), encoding='utf-8')

    def replace_source(text):
        text = replace_identifiers(text, mapping)
        text = re.sub(r'#include "\.\./\.\./xport/src/([^"/]+)"', r'#include "\1"', text)
        # Replace literal tokens outside comments/strings. Reuse the lexer to
        # protect those regions before matching address literals.
        mask = masked_c(text)
        replacements = []
        for match in re.finditer(r'\b0x([0-9a-fA-F]{8})[uU]?\b', mask):
            if int(match[1], 16) in address_names:
                replacements.append((match.start(), match.end(), address_names[int(match[1], 16)]))
        for start, stop, value in reversed(replacements):
            text = text[:start] + value + text[stop:]
        return text

    modules = collections.defaultdict(list)
    preambles = collections.defaultdict(set)
    before_definitions = collections.Counter(mapping.get(name, name) for name in definition_counts.elements())
    for path, text in originals.items():
        replacements = []
        fs = all_functions.get(path, [])
        preamble = text[:fs[0]['start']] if fs else ''
        # Keep functions with file-level definitions or conditionals in their
        # original translation unit. No declaration/context is guessed away.
        movable_file = path.name.startswith('game_batch') and '{' not in masked_c(preamble) and not re.search(r'^\s*#\s*(?:if|define)', masked_c(preamble), re.M)
        for f in fs:
            entry = info_by_old.get(f['name'])
            if not entry:
                continue
            entry['origin_files'].append(path.relative_to(args.source).as_posix())
            if not movable_file or not entry['source_path']:
                continue
            destination = entry['source_path']
            body = replace_source(text[f['start']:f['end']])
            comment = f'/* {entry["original_symbol"]}: {entry["identity_evidence"]}; file: {entry["source_attribution"]}.\n * Moved from {path.name}; upstream implementation remains unverified. */\n'
            modules[destination].append(comment + body)
            preambles[destination].add(replace_source(preamble).strip())
            replacements.append((f['start'], f['end'], f'/* {entry["new_name"]} moved to {destination}. */'))
            entry['moved_definitions'] += 1
        for start, end, value in reversed(replacements):
            text = text[:start] + value + text[end:]
        text = replace_source(text)
        if path.suffix == '.c':
            text = '#include "symbol_addresses.h"\n' + text
        path.write_text(text, encoding='utf-8', newline='\n')
    for relative, bodies in modules.items():
        path = args.source / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        header = '/* Recovered source layout; see config/source_migration.json for evidence. */\n#include "symbol_addresses.h"\n'
        path.write_text(header + '\n\n'.join(sorted(preambles[relative])) + '\n\n' + '\n\n'.join(bodies) + '\n', encoding='utf-8')
    # Keep every confirmed source path visible without manufacturing source.
    confirmed_paths = sorted({r['normalized_path'] for r in csv.DictReader((args.prototype / 'source_paths.csv').open())})
    for relative in confirmed_paths:
        path = args.source / relative
        if path.exists():
            continue
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(f'/* Confirmed original relative source path: {relative}.\n * No functions have been assigned to this translation unit yet.\n * Source contents have not been recovered; existing drafts remain in their\n * current files until attribution is supported. This file is not compiled. */\n', encoding='utf-8')
    project_path = args.source / 'platform/win/SF.vcxproj'
    ns = {'m': 'http://schemas.microsoft.com/developer/msbuild/2003'}
    ET.register_namespace('', ns['m'])
    tree = ET.parse(project_path)
    root = tree.getroot()
    for parent in root.iter():
        for child in list(parent):
            if child.tag.split('}')[-1] in {'ResourceCompile', 'Image'}:
                parent.remove(child)
    for node in root.iter():
        if node.text and 'xport\\src' in node.text:
            node.text = node.text.replace('$(ProjectDir)..\\..\\..\\..\\xport\\src', '$(ProjectDir)..\\..\\..\\..\\local\\xport\\src')
        if node.get('Include', '').startswith('..\\..\\..\\..\\xport\\src'):
            node.set('Include', node.get('Include').replace('..\\..\\..\\..\\xport\\src', '..\\..\\..\\..\\local\\xport\\src'))
    group = ET.SubElement(root, '{' + ns['m'] + '}ItemGroup')
    for relative in sorted(modules):
        ET.SubElement(group, '{' + ns['m'] + '}ClCompile', Include='..\\..\\' + relative.replace('/', '\\'))
    ET.indent(tree, space='  ')
    tree.write(project_path, encoding='utf-8', xml_declaration=True)
    after_definitions = collections.Counter(f['name'] for path in args.source.rglob('*.c') for f in functions(path.read_text(encoding='utf-8-sig')))
    if before_definitions != after_definitions:
        raise ValueError(f'Function definitions changed during move: missing={before_definitions - after_definitions}, extra={after_definitions - before_definitions}')
    manifest = dict(upstream_commit='fd6cfe6512b384fba66d58790814fc4b544c28cb',
                    renamed_unique_addresses=len(entries), renamed_definition_count=sum(len(e['origin_files']) for e in entries),
                    moved_definition_count=sum(e['moved_definitions'] for e in entries),
                    populated_original_modules=sorted(modules), confirmed_original_paths=confirmed_paths,
                    named_data_addresses=len(address_names), function_definitions_preserved=True,
                    attribution_counts=dict(collections.Counter(e['source_attribution'] for e in entries)), entries=entries)
    args.manifest.parent.mkdir(parents=True, exist_ok=True)
    args.manifest.write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in manifest.items() if k not in ('entries', 'confirmed_original_paths')}, indent=2))


if __name__ == '__main__':
    main()
