"""Read-only upstream C census; source presence is never matching progress.

Public API: git_source_snapshot(root, ref) -> {commit, files[path]: rawbytes};
source_definitions(path, rawbytes) -> records with decoded-text start/end offsets.
Decode snapshots with utf-8-sig and never newline-convert before using offsets.
No game executable, MAP, asset, compiler, linker or network access is required.
"""
import argparse
import collections
import hashlib
import json
from pathlib import Path, PurePosixPath
import posixpath
import re
import subprocess
import xml.etree.ElementTree as ET

from organize_xport import TOKEN, functions, masked_c

UPSTREAM_COMMIT = 'fd6cfe6512b384fba66d58790814fc4b544c28cb'
MAIN = 'SCUS_942.40'
MARKER = re.compile(r'\bFUNCTION_MARKER\s*\(\s*0x([0-9a-fA-F]+)[uU]?\s*,\s*"([^"\r\n]+)"\s*\)')
STUB = re.compile(r'^\s*XPORT_LINK_STUB\s*\(\s*(\w+)\s*,\s*0x([0-9a-fA-F]+)[uU]?\s*,\s*"([^"\r\n]+)"\s*\)', re.M)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def comments_removed(text):
    return TOKEN.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m.group())
                     if m.group().startswith(('//', '/*')) else m.group(), text)


def git_source_snapshot(root, ref=UPSTREAM_COMMIT):
    """Return exact Git C/header bytes in src/, without writing source files."""
    root = Path(root)
    commit = subprocess.check_output(['git', 'rev-parse', '--verify', '--end-of-options',
                                      ref + '^{commit}'], cwd=root).decode().strip()
    tree = subprocess.check_output(['git', 'ls-tree', '-r', '-z', commit, 'src'], cwd=root)
    blobs = []
    for row in filter(None, tree.split(b'\0')):
        metadata, raw_path = row.split(b'\t', 1)
        mode, kind, oid = metadata.decode().split()
        path = raw_path.decode('utf-8')
        p = PurePosixPath(path)
        if p.suffix.lower() not in {'.c', '.h'}:
            continue
        if (kind != 'blob' or mode not in {'100644', '100755'} or p.is_absolute()
                or '..' in p.parts or not p.parts or p.parts[0] != 'src'):
            raise ValueError('Expected ordinary source blob inside src/: ' + path)
        blobs.append((path, oid))
    if not blobs:
        return dict(commit=commit, files={})
    data = subprocess.run(['git', 'cat-file', '--batch'], cwd=root, check=True,
                          input=('\n'.join(oid for _, oid in blobs) + '\n').encode(),
                          stdout=subprocess.PIPE).stdout
    cursor, sources = 0, {}
    for path, oid in blobs:
        newline = data.index(b'\n', cursor)
        fields = data[cursor:newline].decode().split()
        if len(fields) != 3 or fields[:2] != [oid, 'blob']:
            raise ValueError('Unexpected Git object response for ' + path)
        size = int(fields[2])
        raw = data[newline + 1:newline + 1 + size]
        if len(raw) != size or data[newline + 1 + size:newline + 2 + size] != b'\n':
            raise ValueError('Truncated Git source blob: ' + path)
        raw.decode('utf-8-sig')
        if b'\0' in raw:
            raise ValueError('Source is not ordinary UTF-8 text: ' + path)
        sources[path] = raw
        cursor = newline + size + 2
    if cursor != len(data):
        raise ValueError('Trailing Git object response')
    return dict(commit=commit, files=sources)


def macro_ranges(text):
    """Ranges of continued #define directives, not expanded C definitions."""
    result, offset, begin = [], 0, None
    for line in masked_c(text).splitlines(keepends=True):
        if begin is None and re.match(r'^\s*#\s*define\b', line):
            begin = offset
        offset += len(line)
        if begin is not None and not line.rstrip('\r\n').endswith('\\'):
            result.append((begin, offset))
            begin = None
    if begin is not None:
        result.append((begin, offset))
    return result


def source_definitions(path, raw):
    """Parse source records; hashes/offsets preserve exact decoded CRLF text.

    Marker image/address is explicit. An identifier address hint has NO image.
    Macro templates and preprocessor alternatives are not linked-function proof.
    The returned records contain no body text; use snapshot bytes plus offsets.
    """
    text = raw.decode('utf-8-sig')
    macros = macro_ranges(text)
    result = []
    for fn in functions(text):
        body = text[fn['start']:fn['end']]
        clean = comments_removed(body)
        markers = [dict(address=int(m[1], 16), image=m[2]) for m in MARKER.finditer(clean)]
        hint = re.fullmatch(r'sub_([0-9a-fA-F]{8})', fn['name'])
        scrubbed = masked_c(re.sub(MARKER.pattern + r'\s*;', '', clean))
        inner = scrubbed[scrubbed.index('{') + 1:scrubbed.rindex('}')]
        no_void = re.sub(r'\(\s*void\s*\)\s*\w+\s*;', '', inner)
        abort = r'abort\s*\(\s*\)\s*;\s*(?:return\s+(?:0[uU]?|1[uU]?|-1|NULL)\s*;\s*)?'
        abort_only = bool(re.fullmatch(r'\s*' + abort, no_void))
        diagnostic_abort = bool(re.fullmatch(r'\s*fprintf\s*\([^;{}]*\)\s*;\s*' + abort, no_void))
        result.append(dict(path=path, name=fn['name'], start=fn['start'], end=fn['end'],
                           line=text.count('\n', 0, fn['start']) + 1,
                           body_sha256=digest(body.encode()), markers=markers,
                           identifier_address_hint=int(hint[1], 16) if hint else None,
                           macro_template=any(a <= fn['start'] < b for a, b in macros),
                           explicit_abort_boundary=abort_only or (diagnostic_abort and 'Untranslated native boundary' in body),
                           contains_abort_call=bool(re.search(r'\babort\s*\(', inner)),
                           constant_return_only=bool(re.fullmatch(r'\s*return\s+(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\s*;\s*', inner)),
                           empty_body=not inner.strip()))
    return result


def census(snapshot, config, named_addresses=()):
    """Aggregate source evidence only. Configured spans are exclusions, not credit."""
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    spans = [(int(f['address'], 16), int(f['address'], 16) + int(f['size'])) for f in config['functions']]
    if not 0 <= start < end <= 0x100000000 or start % 4 or end % 4:
        raise ValueError('Invalid main-core text range')
    if any(not start <= a < b <= end or a % 4 or b % 4 for a, b in spans):
        raise ValueError('Invalid configured function span')
    if any(a[1] > b[0] for a, b in zip(sorted(spans), sorted(spans)[1:])):
        raise ValueError('Overlapping configured function spans')
    definitions, stubs = [], []
    c_files = []
    for path, raw in sorted(snapshot['files'].items()):
        if PurePosixPath(path).suffix.lower() != '.c':
            continue
        c_files.append(path)
        definitions.extend(source_definitions(path, raw))
        clean = comments_removed(raw.decode('utf-8-sig'))
        stubs.extend(dict(path=path, name=m[1], address=int(m[2], 16), image=m[3]) for m in STUB.finditer(clean))
    real = [d for d in definitions if not d['macro_template']]
    marked = [d for d in real if d['markers']]
    hinted = [d for d in real if not d['markers'] and d['identifier_address_hint'] is not None]
    keys, core, hint_core = collections.defaultdict(list), collections.defaultdict(list), collections.defaultdict(list)
    for d in marked:
        for marker in d['markers']:
            key = marker['image'], marker['address']
            keys[key].append(d)
            if key[0] == MAIN and start <= key[1] < end:
                core[key[1]].append(d)
    for d in hinted:
        if start <= d['identifier_address_hint'] < end:
            hint_core[d['identifier_address_hint']].append(d)
    addresses = set(core) | set(hint_core)
    excluded = {a for a in addresses if any(lo <= a < hi for lo, hi in spans)}
    remaining = addresses - excluded
    abort_only = {a for a in remaining if all(d['explicit_abort_boundary'] for d in core.get(a, []) + hint_core.get(a, []))}
    worklist = remaining - abort_only
    source_names = collections.Counter(d['name'] for d in real)
    dep = {a for image, a in keys if image == MAIN + '.DEP' and start <= a < end}
    named = set(named_addresses)
    count = lambda rows, field: dict(sorted(collections.Counter(r[field] for r in rows).items()))
    return dict(schema_version=1, upstream_commit=snapshot['commit'],
                source=dict(c_files=len(c_files), c_and_header_files=len(snapshot['files']),
                            parsed_definitions=len(definitions), macro_templates=len(definitions) - len(real),
                            c_definitions=len(real), marker_definitions=len(marked),
                            unique_image_address_keys=len(keys), unique_numeric_marker_addresses=len({a for _, a in keys}),
                            marker_keys_by_image=dict(sorted(collections.Counter(image for image, _ in keys).items())),
                            duplicate_image_address_keys=sum(len(ds) > 1 for ds in keys.values()),
                            duplicate_definition_excess=sum(len(ds) - 1 for ds in keys.values()),
                            repeated_identifiers=sum(n > 1 for n in source_names.values()),
                            marker_free_identifier_hints=len(hinted),
                            other_marker_free_definitions=len(real) - len(marked) - len(hinted)),
                placeholders=dict(link_stub_macros=len(stubs), link_stubs_by_image=count(stubs, 'image'),
                                  explicit_abort_boundaries=sum(d['explicit_abort_boundary'] for d in real),
                                  contains_abort_calls=sum(d['contains_abort_call'] for d in real),
                                  constant_return_only=sum(d['constant_return_only'] for d in real),
                                  empty_bodies=sum(d['empty_body'] for d in real),
                                  policy='Constant returns/empty bodies/ordinary abort guards are not automatically stubs; link macros and strict diagnostic-abort-only bodies are explicit placeholders.'),
                main_core_source_worklist=dict(text_start=hex(start), text_end_exclusive=hex(end),
                                               marker_addresses=len(core),
                                               identifier_hints_inside_numeric_bounds=len(hint_core),
                                               identifier_hint_scope='No image proof; kept separate from explicit main markers.',
                                               unique_marker_or_hint_addresses=len(addresses),
                                               configured_spans=len(spans), excluded_existing_addresses=len(excluded),
                                               remaining_addresses=len(remaining), remaining_explicit_abort_only=len(abort_only),
                                               remaining_non_abort_source_addresses=len(worklist),
                                               remaining_marked_main_addresses=len(worklist & set(core)),
                                               remaining_hint_only_addresses=len(worklist - set(core)),
                                               separate_DEP_context_addresses=len(dep),
                                               remaining_DEP_context_addresses=sum(not any(lo <= a < hi for lo, hi in spans) for a in dep),
                                               current_manifest_named_worklist_addresses=len(worklist & named),
                                               worklist_without_current_manifest_name=len(worklist - named)),
                verification=dict(source_presence_only=True, unchanged_upstream_compiled_count=None,
                                  behavior_verified_upstream_count=None, new_matching_credit=0,
                                  policy='Compiler/behavior results are separate measured artifacts. Unknown is not zero; this census never updates matching progress.'),
                limits=['Source preprocessor alternatives, unused files, native runtime/BIOS/SDK port replacements and overlays are source definitions, not linked PS1 functions.',
                        'Images remain distinct. A source marker or numeric identifier hint does not prove original entry/bounds/ABI/types/locals/source ownership.',
                        'No MAP gaps, source lengths or function counts are converted into verified bytes or a game completion percentage.',
                        'No original game binaries, maps, assets, initialization tables, compiler or network access are read here.',
                        'Current manifest naming associations are metadata only, not original-local-variable or original-folder recovery.'])


def current_named_addresses(root):
    """Addresses with a historical/current naming association; no source proof."""
    paths = [root / 'config/source_migration.json'] + sorted((root / 'config').glob('symbol_updates_batch*.json'))
    return {int(r['retail_address'], 16) for path in paths if path.is_file()
            for r in json.loads(path.read_text()).get('entries', [])}


def git_project_sources(root, commit, source_paths):
    """Read project XML source-list metadata only; never evaluate MSBuild."""
    path = 'src/platform/win/SF.vcxproj'
    result = subprocess.run(['git', 'show', commit + ':' + path], cwd=root,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if result.returncode:
        return dict(available=False, path=path, scope='Project metadata unavailable for this source commit.')
    document = ET.fromstring(result.stdout)
    ns = {'m': 'http://schemas.microsoft.com/developer/msbuild/2003'}
    items = []
    for element in document.findall('.//m:ClCompile', ns):
        include = element.get('Include')
        if include is None:
            continue
        resolved = posixpath.normpath(posixpath.join(posixpath.dirname(path), include.replace('\\', '/')))
        items.append(dict(path=resolved, condition=element.get('Condition'),
                          exclusions=[dict(condition=e.get('Condition'), value=e.text)
                                      for e in element.findall('m:ExcludedFromBuild', ns)]))
    listed = {item['path'] for item in items}
    c_paths = {p for p in source_paths if PurePosixPath(p).suffix.lower() == '.c'}
    return dict(available=True, path=path, sha256=digest(result.stdout),
                compile_entries=len(items), snapshot_C_files_listed=len(c_paths & listed),
                unlisted_C_paths=sorted(c_paths - listed), source_items=items,
                scope='XML list only; no MSBuild condition/property/preprocessor/link/reachability evaluation or game behavior verification.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument('--upstream-ref', default=UPSTREAM_COMMIT)
    parser.add_argument('--config', type=Path)
    parser.add_argument('--out', type=Path, help='Optional authored JSON report; default is stdout only')
    args = parser.parse_args()
    config_path = args.config or args.root / 'config/ps1_matching.json'
    raw_config = config_path.read_bytes()
    snapshot = git_source_snapshot(args.root, args.upstream_ref)
    report = census(snapshot, json.loads(raw_config), current_named_addresses(args.root))
    project = git_project_sources(args.root, snapshot['commit'], snapshot['files'])
    # Full source items are available through the API; keep the public report compact.
    report['upstream_project'] = {k: v for k, v in project.items() if k != 'source_items'}
    report['configured_spans_sha256'] = digest(raw_config)
    text = json.dumps(report, indent=2) + '\n'
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(text, encoding='utf-8', newline='\n')
    else:
        print(text, end='')


if __name__ == '__main__':
    main()
