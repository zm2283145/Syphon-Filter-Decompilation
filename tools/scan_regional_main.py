"""Find uncredited published MAIN C candidates, never linker bindings or credit.

Run from a checkout of the published US pin with --pin <full SHA> --analysis
<analysis directory> --build <local/build/regional directory>. Use --exclude
for pending regional work. Results stay under local/; no reports are changed.
"""
import argparse
import collections
from pathlib import Path
import struct
import subprocess
import sys

import scan_regional_matching as scan
from elf32 import function_bytes, read_elf
from matching_config import read_config

ROOT = scan.ROOT
sys.path.insert(0, str(ROOT / 'regional/tools'))
sys.path.insert(0, str(ROOT / 'regional/overlays'))
import regional_lib as regional
from movie_context import closure, compare_context


def addr(row):
    return int(row['address'], 16)


def span(row):
    return addr(row), addr(row) + row['size']


def image(path, config, fingerprint):
    im = scan.exe_info(path)
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    scan.require(im['sha256'] == fingerprint and im['gp'] == int(config['global_pointer'], 16)
                 and end - start == config['text_size']
                 and scan.sha(scan.block(im, start, end - start)) == config['text_sha256'],
                 f'Wrong executable, GP or MAIN scope: {path.name}')
    return im


def checked_rows(im, config, rows):
    result = {}
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    last = start
    for row in sorted(rows, key=addr):
        a, b = span(row)
        scan.require(last <= a < b <= end and (a | b) % 4 == 0 and row['name'] not in result
                     and scan.sha(scan.block(im, a, b - a)) == row['target_sha256'],
                     'Invalid or overlapping MAIN row: ' + row['name'])
        result[row['name']] = row
        last = b
    return result


def certified(us, source, build):
    scan.require(build['version'] == us['version'], 'Wrong US build')
    rows = checked_rows(source, us, us['functions'])
    result = {}
    for receipt in build['functions']:
        name = receipt['name']
        f = rows[name]
        if 'asm_source' in f or not receipt['exact']:
            continue
        scan.require(name not in result and receipt['source_path'].startswith('src/main/')
                     and receipt['source_path'].endswith('.c') and addr(receipt) == addr(f)
                     and receipt['target_size'] == receipt['compiled_size'] == f['size']
                     and receipt['compiled_sha256'] == f['target_sha256']
                     and receipt['compiler'] == f.get('compiler', us['compiler'])
                     and all(receipt[k] == f.get(k, []) for k in ('compiler_extra_flags', 'assembler_flags')),
                     'US build receipt mismatch: ' + name)
        result[name] = dict(f, compiler=receipt['compiler'], source_path=receipt['source_path'])
    return result


def caller_relocations(folder, row):
    """Use only named, zero-addend R_MIPS_26 calls in a full matched caller."""
    obj, linked = folder / 'function.o', folder / 'function.elf'
    digest = scan.sha(obj.read_bytes())
    scan.require(regional.read_json(folder / 'cache.json')['elf_sha256'] == digest
                 and scan.sha(function_bytes(linked, row['name'])) == row['target_sha256'],
                 'Caller artifact mismatch: ' + row['name'])
    elf, final = read_elf(obj), read_elf(linked)
    symbol, = [s for s in elf['symbols'] if s['name'] == row['name'] and s['type'] == 2]
    bound, = [s for s in final['symbols'] if s['name'] == row['name'] and s['type'] == 2]
    text = elf['sections'][symbol['section']]
    scan.require(elf['type'] == 1 and final['type'] == 2 and text['name'] == '.text'
                 and bound['value'] == addr(row) and symbol['size'] == row['size'],
                 'Wrong caller address or extent')
    calls = {}
    for section in elf['sections']:
        if section['name'] != '.rel.text' or section['type'] != 9:
            continue
        for off, info in struct.iter_unpack('<II', section['data']):
            offset = off - symbol['value']
            if info & 255 != 4 or not 0 <= offset < row['size'] or offset % 4:
                continue
            callee = elf['symbols'][info >> 8]
            if callee['section'] or struct.unpack_from('<I', text['data'], off)[0] != 0x0c000000:
                continue
            targets = [s['value'] for s in final['symbols'] if s['name'] == callee['name']]
            if len(targets) == 1:
                scan.require(offset not in calls, 'Duplicate call relocation')
                calls[offset] = (callee['name'], targets[0])
    return calls, digest, scan.sha(linked.read_bytes())


def caller_index(source, target, us_rows, anchors, missing, build):
    wanted = {addr(us_rows[name]): name for name in missing}
    callers = collections.defaultdict(list)
    for name, row in anchors.items():
        us = us_rows[name]
        if us['size'] != row['size']:
            continue
        artifacts = None
        for offset in range(0, row['size'] - 4, 4):
            a, b = addr(us) + offset, addr(row) + offset
            x, y = scan.word(source, a), scan.word(target, b)
            if x >> 26 != 3 or y >> 26 != 3:
                continue
            dest = wanted.get(((a + 4) & 0xf0000000) | ((x & 0x3ffffff) << 2))
            if not dest:
                continue
            if artifacts is None:
                artifacts = caller_relocations(build / name, row)
            calls, obj_hash, elf_hash = artifacts
            address = ((b + 4) & 0xf0000000) | ((y & 0x3ffffff) << 2)
            if calls.get(offset) == (dest, address):
                callers[dest].append(dict(caller=name, us_site=hex(a), site=hex(b), address=hex(address),
                                          us_sha256=us['target_sha256'], target_sha256=row['target_sha256'],
                                          object_sha256=obj_hash, linked_sha256=elf_hash))
    return callers


def classify(row, windows, calls, previous, following, entries, occupied, external):
    """Both edges need support. Never break a tie by displacement or proximity."""
    a, b = span(row)
    size = b - a
    left, right = previous.get(a), following.get(b)
    edges = {span(left)[1]} if left else set()
    if right:
        edges.add(addr(right) - size)
    called = {addr(c) for c in calls}
    constraints = edges | called
    if external is not None:
        constraints.add(external)
    usable = []
    rejected = collections.Counter()
    for window in windows:
        p, q = addr(window), addr(window) + size
        if constraints - {p}:
            rejected['anchor_conflict'] += 1
        elif any(p < hi and q > lo for lo, hi in occupied):
            rejected['occupied'] += 1
        elif any(p < entry < q for entry in entries):
            rejected['interior_inventory_entry'] += 1
        else:
            usable.append(window)
    evidence = dict(callers=calls, previous=left, following=right, windows=usable,
                    normalized_hits=len(windows), rejected=dict(rejected),
                    external=hex(external) if external is not None else None)
    if len(constraints) > 1:
        return dict(evidence, status='conflict')
    if len(usable) > 1:
        return dict(evidence, status='ambiguous')
    if not usable:
        return dict(evidence, status='blocked' if windows else 'unmatched')
    p = addr(usable[0])
    evidence.update(entry_inventory=entries.get(p), next_inventory=entries.get(p + size))
    if not (called or left) or not right or p not in entries or p + size not in entries:
        return dict(evidence, status='unconfirmed')
    return dict(evidence, status='supported', candidate=hex(p))


def annotate(pairs, symbols, bindings, row, address, globals_, regional_globals):
    """Describe decoded references without manufacturing missing data bindings."""
    for pair in pairs:
        src, dst = (int(pair[k], 16) for k in ('source_address', 'target_address'))
        if pair['kind'] == 'jump' and addr(row) <= src < span(row)[1]:
            pair['role'] = 'internal'
            pair['binding'] = 'consistent' if src - addr(row) == dst - address else 'conflict'
            continue
        hits = symbols.get(src, [])
        jump = pair['kind'] == 'jump'
        pair['role'] = 'callee' if jump else 'address'
        if not hits and not jump:
            fields = [g for g in globals_ if addr(g) < src < span(g)[1]]
            pair['possible_subfields'] = [dict(name=g['name'], offset=src - addr(g)) for g in fields]
            if len(fields) == 1 and fields[0]['name'] in regional_globals:
                field = fields[0]
                other = regional_globals[field['name']]
                offset = src - addr(field)
                if offset < other['size'] and addr(other) + offset == dst:
                    pair.update(role='global_subfield', symbols=[field['name']], binding='consistent',
                                source_base=field['address'], target_base=other['address'], offset=offset)
                    continue
        if hits and all(key == 'global_symbols' for key, _ in hits):
            pair['role'] = 'global'
        names = [name for _, name in hits]
        pair['symbols'] = names
        if not hits or any(name not in bindings for name in names):
            pair['binding'] = 'unresolved'
        else:
            # Retain every alias; an address agreement cannot select a source name.
            data = pair['role'] == 'global'
            consistent = (all(bindings[name] == (key, dst) for key, name in hits)
                          and len({key for key, _ in hits}) == 1
                          and not (jump and data) and (pair['kind'] != 'gp' or data))
            pair['binding'] = 'consistent' if consistent else 'conflict'


def bracket_groups(rows, entries):
    """Tile a whole inter-anchor gap; never promote a search hit to an anchor."""
    by_start = {addr(r['us']): r for r in rows}
    for first in rows:
        if not first['previous'] or first['following']:
            continue
        start = span(first['previous'])[1]
        a, p = addr(first['us']), start
        group = []
        while a in by_start:
            r = by_start[a]
            hit = next((w for w in r['windows'] if addr(w) == p), None)
            if not hit or r['status'] not in ('unconfirmed', 'ambiguous'):
                break
            group.append((r, hit))
            size = r['us']['size']
            a, p = a + size, p + size
            if r['following']:
                if addr(r['following']) != p or start not in entries or p not in entries:
                    break
                evidence = dict(previous=first['previous'], following=r['following'],
                                members=[dict(name=item['us']['name'], address=w['address'],
                                              size=item['us']['size'], target_sha256=w['target_sha256'])
                                         for item, w in group])
                hashes = collections.Counter(w['target_sha256'] for _, w in group)
                for item, w in group:
                    if hashes[w['target_sha256']] > 1:
                        item.update(status='ambiguous', group=evidence)
                        continue
                    item.update(group=evidence, candidate=w['address'], status='supported',
                                entry_inventory=entries.get(addr(w)),
                                next_inventory=entries.get(addr(w) + item['us']['size']))
                break


def check_window(source, target, result, symbols, bindings, globals_, regional_globals):
    f = result['us']
    hit = next(w for w in result['windows'] if w['address'] == result['candidate'])
    a, p = addr(f), addr(hit)
    original, code = scan.block(source, a, f['size']), scan.block(target, p, f['size'])
    reasons = [k for k in ('rodata', 'rodata_slots', 'original_inline_asm', 'srav_sites',
                           'load_delay_sites', 'gte_lzc_range', 'linker_sizes') if k in f]
    try:
        normalized, pairs = compare_context(original, a, source['gp'], code, p, target['gp'])
    except ValueError as error:
        reasons.append(str(error))
    else:
        hit['normalized_sha256'] = scan.sha(normalized)
        for pair in pairs:
            pair['instruction_offset'] = pair.pop('offset')
        hit['reference_pairs'] = pairs
    annotate(hit['reference_pairs'], symbols, bindings, f, p, globals_, regional_globals)
    reasons.extend(sorted({pair['binding'] for pair in hit['reference_pairs'] if pair['binding'] != 'consistent'}))
    graph = closure(code, p)
    hit['control'] = {k: v for k, v in graph.items() if k not in ('reachable_instruction_offsets', 'delay_slot_offsets')}
    if (not graph['original_reachable_paths_closed'] or graph['unknown_interior_offsets']
            or graph['trailing_context_bytes_not_assigned_to_code']):
        reasons.append('incomplete_control')
    if reasons:
        result.update(status='needs_review', reasons=reasons)


def search(us, source, certified_rows, version, target, ledger, inventory, build, exclude):
    regional_rows = checked_rows(target, version, ledger['functions'])
    anchors = {n: {k: f[k] for k in ('name', 'us_address', 'address', 'size', 'target_sha256')}
               for n, f in regional_rows.items() if n in certified_rows
               and int(f['us_address'], 16) == addr(certified_rows[n])}
    existing = {int(f['us_address'], 16) for f in regional_rows.values() if not f.get('regional_only')}
    missing = {n: f for n, f in certified_rows.items() if n not in regional_rows
               and addr(f) not in existing and n not in exclude}
    previous = {span(certified_rows[n])[1]: f for n, f in anchors.items()}
    following = {addr(certified_rows[n]): f for n, f in anchors.items()}
    calls = caller_index(source, target, certified_rows, anchors, missing, build)
    entries = {addr(e): e['evidence'] for e in inventory['entries']}
    start, end = int(version['text_start'], 16), int(version['text_end_exclusive'], 16)
    occupied = [span(f) for f in ledger['functions'] + version['embedded_assets']]
    symbols = collections.defaultdict(list)
    bindings = {}
    for key in ('functions', 'external_functions', 'global_symbols'):
        role = 'global_symbols' if key == 'global_symbols' else 'functions'
        for f in us[key]:
            symbol = role, f['name']
            if symbol not in symbols[addr(f)]:
                symbols[addr(f)].append(symbol)
        for f in ledger[key]:
            binding = role, addr(f)
            scan.require(bindings.setdefault(f['name'], binding) == binding, 'Contradictory regional symbol')
    coarse = scan.coarse(target['data'])
    rows = []
    for name, f in missing.items():
        hits = scan.candidates(source, target, coarse, addr(f), f['size'], start, end)
        external = bindings[name][1] if name in bindings else None
        result = classify(f, hits, calls[name], previous, following, entries, occupied, external)
        rows.append(dict(us=f, **result))
    bracket_groups(rows, entries)
    selected = [r for r in rows if 'candidate' in r]
    regional_globals = {g['name']: g for g in ledger['global_symbols']}
    for r in selected:
        check_window(source, target, r, symbols, bindings, us['global_symbols'], regional_globals)
        p = int(r['candidate'], 16)
        if any(other is not r and int(other['candidate'], 16) < p + r['us']['size']
               and int(other['candidate'], 16) + other['us']['size'] > p for other in selected):
            r['status'] = 'ambiguous'
    incomplete = {member['name'] for r in rows if 'group' in r and r['status'] != 'supported'
                  for member in r['group']['members']}
    for r in selected:
        if r['status'] == 'ambiguous':
            del r['candidate']
        elif r['us']['name'] in incomplete and r['status'] == 'supported':
            r.update(status='needs_review', reasons=['incomplete_group'])
    return dict(version=version, excluded=sorted(exclude), functions=rows, searched=len(rows),
                counts=dict(collections.Counter(r['status'] for r in rows)), matching_credit=0)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pin', required=True)
    parser.add_argument('--analysis', type=Path, default=ROOT / 'analysis')
    parser.add_argument('--build', type=Path, default=regional.BUILD)
    parser.add_argument('--out', type=Path, default=Path('local/main-scan'))
    parser.add_argument('--exclude', action='append', default=[])
    parser.add_argument('--version', action='append')
    args = parser.parse_args(argv)
    pin = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
    scan.require(pin == args.pin, 'Checkout differs from requested published US pin')
    subprocess.run(['git', 'diff', '--quiet', pin, '--', 'config', 'src', 'include', 'regional'],
                   cwd=ROOT, check=True)
    us = read_config(ROOT / 'config/ps1_matching.json')
    source = image(args.analysis / 'retail-1.0/extracted/SCUS_942.40', us, us['original_executable_sha256'])
    rows = certified(us, source, regional.read_json(ROOT / 'config/progress' / us['version'] / 'build.json'))
    scan.OUTPUT = scan.confined_output(ROOT, args.out)
    scan.OUTPUT.mkdir(parents=True, exist_ok=True)
    order = ['pal-i', 'pal-s', 'pal-f', 'pal-g', 'pal-e', 'ntsc-j']
    versions = [v for v in regional.load_versions(args.version) if not v.get('identity_alias_of')]
    scan.require(versions, 'A non-alias regional version is required')
    leads = []
    for v in sorted(versions, key=lambda item: order.index(item['build'])):
        name = v['version']
        ledger = regional.ledger_for(v)
        provenance = regional.read_json(regional.PROGRESS / name / 'provenance.json')
        report = (regional.PROGRESS / name / 'report.json').read_bytes().replace(b'\r\n', b'\n')
        scan.require(regional.digest(name) == provenance['regional_digest']
                     and scan.sha(report) == provenance['report_sha256']
                     and all(v[key] == provenance[key] for key in (
                         'executable_sha256', 'text_start', 'text_end_exclusive', 'text_sha256')),
                     'Stale regional report or digest')
        target = image(args.analysis / Path(v['executable']).relative_to('analysis'), v, v['executable_sha256'])
        inventory = regional.read_json(regional.INVENTORY / (name + '.json'))
        result = search(us, source, rows, v, target, ledger, inventory, args.build / name, set(args.exclude))
        result.update(published_us_pin=pin, us_executable_sha256=source['sha256'],
                      regional_digest=provenance['regional_digest'], defines=regional.defines(v))
        scan.save(name + '.json', result)
        leads.append(dict(result, functions=[dict(r, windows=[w for w in r['windows'] if w['address'] == r['candidate']])
                                             for r in result['functions'] if r['status'] == 'supported']))
        print(name, result['searched'], result['counts'], flush=True)
    scan.save('anchored.json', leads)


if __name__ == '__main__':
    main()
