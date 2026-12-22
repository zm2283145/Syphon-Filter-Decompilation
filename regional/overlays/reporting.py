"""Canonical regional report adapter for independently qualified native subsets."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(Path(__file__).resolve().parent)]
from elf32 import function_bytes, write_text_elf
from matching_cache import tool_fingerprints
import overlay_matching as compiler
from track import EVIDENCE, MOVIE, SECTOR, OPEN, CLOSE, PAUSE, OUT, LOS, read_json, sha, tracking


BANKS = 'regional/overlays/banks'


def bank_files(version_id=None):
    folder = ROOT / BANKS
    if not folder.is_dir():
        return []
    return sorted((folder / version_id).glob('*.json')) if version_id else sorted(folder.glob('*/*.json'))


def inventory(version):
    """Every routine of the release's overlay banks (inventory.py), or None when it has no list yet."""
    path = ROOT / 'regional/overlays/inventory' / (version['version'] + '.json')
    if not path.is_file():
        return None
    doc = read_json(path)
    if doc['version'] != version['version']:
        raise ValueError('Regional overlay inventory belongs to another release')
    return [dict(f, bank=b['bank'], file_sha256=b['file_sha256']) for b in doc['banks'] for f in b['functions']]


def uncredited(version, entries):
    """Inventory routines without a verified match. They count in the total with no credit."""
    listed = inventory(version)
    if listed is None:
        return []
    places = {(f['bank'], f['address'].lower()): f for f in listed}
    for entry in entries:
        row = entry['row']
        place = places.pop((entry['bank'], row['address'].lower()), None)
        if (place is None or (place['name'], place['size'], place['target_sha256'])
                != (row['name'], row['size'], row['target_sha256'])):
            raise ValueError('Credited overlay routine is not in the release inventory: ' + row['name'])
    return list(places.values())


def scope(version, banks=True):
    tracked = tracking()
    region = next((r for r in tracked['regions'] if r['version'] == version['version']), None)
    if region is None:
        return None
    evidence = read_json(ROOT / EVIDENCE)
    row = next(r for r in evidence['counterparts'] if r['version'] == version['version'])
    functions = {f['name']: f for f in evidence.get('additional_functions', [])}
    entries = [dict(row=row, function=evidence['baseline']['function'])]
    entries += [dict(row=r, function=functions[r['name']]) for r in evidence.get('additional_counterparts', [])
                if r['version'] == version['version']]
    for entry in entries:
        entry.update(bank='INIT', header=evidence['baseline']['header'],
                     header_sha256=evidence['baseline']['header_sha256'])
    movie = read_json(ROOT / MOVIE)
    row_movie = next(r for r in movie['counterparts'] if r['version'] == version['version'])
    entries.append(dict(row=row_movie, bank='MOVIE', header=movie['baseline']['header'],
                        header_sha256=movie['baseline']['header_sha256'],
                        function=dict(movie['baseline']['function'], global_symbols=row_movie['global_symbols'])))
    sector = read_json(ROOT / SECTOR)
    row_sector = next(r for r in sector['counterparts'] if r['version'] == version['version'])
    entries.append(dict(row=row_sector, bank='MOVIE', header=sector['baseline']['header'],
                        header_sha256=sector['baseline']['header_sha256'],
                        function=sector['baseline']['function']))
    opened = read_json(ROOT / OPEN)
    row_open = next(r for r in opened['counterparts'] if r['version'] == version['version'])
    entries.append(dict(row=row_open, bank='MOVIE', header=opened['baseline']['header'],
                        header_sha256=opened['baseline']['header_sha256'],
                        function=dict(opened['baseline']['function'], global_symbols=row_open['global_symbols'],
                                      external_functions=row_open['external_functions'])))
    closed = read_json(ROOT / CLOSE)
    row_close = next(r for r in closed['counterparts'] if r['version'] == version['version'])
    entries.append(dict(row=row_close, bank='MOVIE', header=closed['baseline']['header'],
                        header_sha256=closed['baseline']['header_sha256'],
                        function=dict(closed['baseline']['function'], global_symbols=row_close['global_symbols'],
                                      external_functions=row_close['external_functions'])))
    paused = read_json(ROOT / PAUSE)
    row_pause = next(r for r in paused['counterparts'] if r['version'] == version['version'])
    entries.append(dict(row=row_pause, bank='MOVIE', header=paused['baseline']['header'],
                        header_sha256=paused['baseline']['header_sha256'],
                        function=dict(paused['baseline']['function'], global_symbols=row_pause['global_symbols'],
                                      external_functions=row_pause['external_functions'])))
    out = read_json(ROOT / OUT)
    row_out = next(r for r in out['counterparts'] if r['version'] == version['version'])
    entries.append(dict(row=row_out, bank='MOVIE', header=out['baseline']['header'],
                        header_sha256=out['baseline']['header_sha256'],
                        function=dict(out['baseline']['function'], global_symbols=row_out['global_symbols'],
                                      external_functions=row_out['external_functions'])))
    if version['build'] == 'pal-i':
        for entry in read_json(ROOT / LOS)['entries']:
            entries.append(dict(entry, bank=entry['row']['bank']))
    if banks:
        # US overlay C transferred bank by bank (regional/overlays/prove_banks.py): code only.
        transferred = []
        for path in bank_files(version['version']):
            doc = read_json(path)
            if doc['version'] != version['version'] or doc['bank'] != path.stem or any(e['bank'] != path.stem for e in doc['entries']):
                raise ValueError('Transferred regional overlay file names another bank or release: ' + path.name)
            transferred += doc['entries']
        seen = {(e['bank'], e['row']['name']) for e in entries}
        spans = {}
        for entry in entries + transferred:
            row = entry['row']
            spans.setdefault(entry['bank'], []).append((int(row['address'], 16), int(row['address'], 16) + row['size']))
        for entry in transferred:
            row = entry['row']
            if ((entry['bank'], row['name']) in seen or row['version'] != version['version']
                    or row['build'] != version['build'] or row['bank'] != entry['bank']
                    or entry['function']['address'] != row['address'] or entry['function']['size'] != row['size']
                    or entry['function']['target_sha256'] != row['target_sha256']
                    or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']):
                raise ValueError('Transferred regional overlay row is duplicated or inconsistent: ' + row['name'])
            seen.add((entry['bank'], row['name']))
        for bank, ranges in spans.items():
            ranges.sort()
            if any(a[1] > b[0] for a, b in zip(ranges, ranges[1:])):
                raise ValueError('Regional overlay credit overlaps in ' + bank)
        entries += transferred
    spec = dict(region=region, row=row, baseline=evidence['baseline'], entries=entries)
    listed = inventory(version) if banks else None
    if listed is not None:
        spec['uncredited'] = uncredited(version, entries)
        spec['total'] = {}
        for f in listed:
            spec['total'][f['bank']] = spec['total'].get(f['bank'], 0) + f['size']
        if set(spec['total']) != {e['bank'] for e in entries}:
            raise ValueError('A regional overlay bank has no verified routine')
    return spec


def categories(spec):
    if spec is None:
        return []
    result = [dict(id='overlays', name='Overlays: every listed routine; data not mapped' if 'total' in spec
                   else 'Overlays: known code only; other bytes unmapped')]
    for bank in dict.fromkeys(e['bank'] for e in spec['entries']):
        size = sum(e['row']['size'] for e in spec['entries'] if e['bank'] == bank)
        if 'total' in spec:
            label = f"{bank}: {size} of {spec['total'][bank]} code bytes; data not mapped"
        else:
            label = f'{bank}: {size}-byte native subset; rest unmapped'
        result.append(dict(id='overlay_' + bank.lower(), name=label))
    return result


def evidence_fingerprints():
    paths = (EVIDENCE, MOVIE, SECTOR, OPEN, CLOSE, PAUSE, OUT, LOS) + tuple(p.relative_to(ROOT).as_posix() for p in bank_files())
    return {path: sha((ROOT / path).read_bytes()) for path in paths}


def rebuild(version, build):
    spec = scope(version)
    if spec is None:
        return
    config = dict(version=version['version'], global_pointer=version['global_pointer'],
                  compiler=version['compiler'], compiler_flags=version['compiler_flags'],
                  assembler_version=version['assembler_version'],
                  preprocessor_defines=[version['preprocessor_define']] if version.get('preprocessor_define') else [])
    compilers = {e['function']['compiler'] for e in spec['entries']}
    pins = compiler._stable_tools(ROOT, compilers)
    compiler._authenticate_tools(ROOT, pins)
    tools = tool_fingerprints(ROOT, compilers)
    functions = []
    for entry in spec['entries']:
        row = entry['row']
        fn = dict(entry['function'], address=row['address'], target_sha256=row['target_sha256'])
        unit = dict(id=entry['bank'], header=entry['header'], header_sha256=entry['header_sha256'])
        domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=row['size'])])
        variants = {kind: compiler._compile_variant(config, unit, fn, kind, build, ROOT, tools, False, domain)
                    for kind in ('native', 'guest')}
        if not all(v['exact'] for v in variants.values()):
            raise ValueError('Regional whole native/guest C differs from its original fingerprint')
        functions.append(dict(bank=entry['bank'], name=row['name'], address=row['address'], variants=variants))
    from regional_lib import write_json
    write_json(build / 'overlay-build.json', dict(version=version['version'], evidence=evidence_fingerprints(),
                                                 functions=functions))
    size = sum(e['row']['size'] for e in spec['entries'])
    print(f"{version['version']}: fresh regional native+guest whole{size} exact (no cache)", flush=True)


def rebuilt(version, build, artifacts=True):
    spec = scope(version)
    if spec is None:
        return None
    ledger = read_json(build / 'overlay-build.json')
    if (ledger['version'] != version['version'] or ledger['evidence'] != evidence_fingerprints()
            or [(f['bank'], f['name'], f['address']) for f in ledger['functions']]
            != [(e['bank'], e['row']['name'], e['row']['address']) for e in spec['entries']]):
        raise ValueError('Regional overlay build is missing or belongs to another scope')
    for entry, function in zip(spec['entries'], ledger['functions'], strict=True):
        row, fn = entry['row'], entry['function']
        if set(function['variants']) != {'native', 'guest'}:
            raise ValueError('Regional overlay report lacks both native and guest C')
        for kind, variant in function['variants'].items():
            if (not variant['exact'] or variant['compiled_size'] != row['size']
                    or variant['compiled_sha256'] != row['target_sha256']
                    or variant['body_sha256'] != fn[kind + '_body_sha256']
                    or variant['header_sha256'] != entry['header_sha256']):
                raise ValueError('Regional overlay report lacks complete current native/guest C')
            if artifacts:
                for key in ('linked_artifact', 'base_artifact'):
                    path = (ROOT / variant[key]).resolve()
                    if not path.is_relative_to((ROOT / 'local').resolve()) or sha(path.read_bytes()) != variant[key + '_sha256']:
                        raise ValueError('Regional overlay compiler artifact changed')
                if sha(function_bytes(ROOT / variant['linked_artifact'], variant['symbol'])) != row['target_sha256']:
                    raise ValueError('Regional overlay linked function no longer matches')
    return spec, ledger


def units(version, build):
    checked = rebuilt(version, build)
    if checked is None:
        return []
    spec, ledger = checked
    result = []
    originals = {}
    for entry, function in zip(spec['entries'], ledger['functions'], strict=True):
        row = entry['row']
        bank = entry['bank']
        if bank not in originals:
            originals[bank] = (ROOT / 'analysis' / spec['region']['build'] / ('extracted/BIN/' + bank + '.OVL')).read_bytes()
        raw = originals[bank]
        if sha(raw) != row['file_sha256']:
            raise ValueError('Regional original overlay changed before report generation')
        code = raw[row['file_offset']:row['file_offset'] + row['size']]
        if sha(code) != row['target_sha256']:
            raise ValueError('Regional original scoped overlay code changed')
        target = build / 'overlays' / bank / row['name'] / 'target.elf'
        target.parent.mkdir(parents=True, exist_ok=True)
        write_text_elf(target, code, int(row['address'], 16), row['name'])
        result.append(dict(name='overlays/' + bank + '/' + row['name'], target_path=str(target.resolve()),
                           base_path=str((ROOT / function['variants']['native']['base_artifact']).resolve()),
                           metadata=dict(source_path=entry['function']['native_source'], complete=False,
                                         progress_categories=['overlays', 'overlay_' + bank.lower()])))
    for f in spec.get('uncredited', []):
        raw = originals[f['bank']]
        code = raw[f['file_offset']:f['file_offset'] + f['size']]
        if sha(raw) != f['file_sha256'] or sha(code) != f['target_sha256']:
            raise ValueError('Regional original overlay routine changed: ' + f['name'])
        target = build / 'overlays' / f['bank'] / f['name'] / 'target.elf'
        target.parent.mkdir(parents=True, exist_ok=True)
        write_text_elf(target, code, int(f['address'], 16), f['name'])
        result.append(dict(name='overlays/' + f['bank'] + '/' + f['name'], target_path=str(target.resolve()),
                           metadata=dict(source_path='src/xport', complete=False,
                                         progress_categories=['overlays', 'overlay_' + f['bank'].lower()])))
    return result


def check(version, report):
    spec = scope(version)
    overlay_units = [u for u in report['units'] if u['name'].startswith('overlays/')]
    overlay_categories = [c for c in report.get('categories', []) if c['id'] != 'core']
    if spec is None:
        if overlay_units or overlay_categories:
            raise ValueError('Unqualified regional overlay cannot acquire report credit')
        return None
    entries, open_rows = spec['entries'], spec.get('uncredited', [])
    if [u['name'] for u in overlay_units] != ['overlays/' + e['bank'] + '/' + e['row']['name'] for e in entries] + [
            'overlays/' + f['bank'] + '/' + f['name'] for f in open_rows]:
        raise ValueError('Regional overlay report scope differs from independent native evidence')
    if [{k: c[k] for k in ('id', 'name')} for c in overlay_categories] != categories(spec):
        raise ValueError('Regional overlay categories must label their partial known-code scope')
    for f, unit in zip(open_rows, overlay_units[len(entries):], strict=True):
        measures = unit['measures']
        if (unit['metadata']['progress_categories'] != ['overlays', 'overlay_' + f['bank'].lower()]
                or [(g['name'], int(g['size'])) for g in unit.get('functions', [])] != [(f['name'], f['size'])]
                or int(measures['total_code']) != f['size'] or int(measures.get('matched_code', 0))
                or int(measures.get('matched_functions', 0)) or int(measures.get('total_data', 0))):
            raise ValueError('An unmatched overlay routine carries credit: ' + f['name'])
    for entry, unit in zip(entries, overlay_units[:len(entries)], strict=True):
        row = entry['row']
        if (unit['metadata']['progress_categories'] != ['overlays', 'overlay_' + entry['bank'].lower()]
            or unit['metadata']['source_path'] != entry['function']['native_source']
            or len(unit.get('functions', [])) != 1
            or unit['functions'][0]['name'] != row['name']
            or int(unit['functions'][0]['size']) != row['size']
            or [(s['name'], int(s['size'])) for s in unit.get('sections', [])] != [('.text', row['size'])]
            or float(unit['functions'][0].get('fuzzy_match_percent', 0)) != 100):
            raise ValueError('Regional report contains false overlay function credit')
        measures = unit['measures']
        if (int(measures['total_code']) != row['size'] or int(measures['matched_code']) != row['size']
                or int(measures['total_functions']) != 1 or int(measures['matched_functions']) != 1
                or int(measures.get('total_data', 0)) or int(measures.get('matched_data', 0))):
            raise ValueError('Regional overlay report denominator/credit differs from its bounded proof')
    size = sum(e['row']['size'] for e in entries)
    for category in overlay_categories:
        measures = category['measures']
        included = entries if category['id'] == 'overlays' else [
            e for e in entries if category['id'] == 'overlay_' + e['bank'].lower()]
        waiting = [f for f in open_rows if category['id'] in ('overlays', 'overlay_' + f['bank'].lower())]
        expected_size = sum(e['row']['size'] for e in included)
        if (int(measures['total_code']) != expected_size + sum(f['size'] for f in waiting)
                or int(measures['matched_code']) != expected_size
                or int(measures['total_functions']) != len(included) + len(waiting)
                or int(measures['matched_functions']) != len(included)
                or int(measures.get('total_data', 0)) or int(measures.get('matched_data', 0))):
            raise ValueError('Regional overlay report denominator/credit differs from its bounded proof')
    description = '; '.join(c['name'] for c in categories(spec)[1:])
    totals = {}
    if 'total' in spec:
        only = [e['row'] for e in entries if e['row'].get('regional_only')]
        totals = dict(overlay_functions=len(entries) + len(open_rows))
        if only:
            totals.update(overlay_regional_only_functions=len(only), overlay_regional_only_bytes=sum(r['size'] for r in only))
    return dict(overlay_code_bytes=size + sum(f['size'] for f in open_rows), overlay_matched_bytes=size,
                overlay_matched_functions=len(entries), **totals,
                overlay_scope=description + ('' if 'total' in spec else '; all other file bytes unmapped'),
                # File bytes outside the listed code: data, padding and any library code not listed yet.
                overlay_unmapped_file_bytes=spec['region']['total_file_bytes'] - (
                    sum(spec['total'].values()) if 'total' in spec else size),
                overlay_inventory_files=spec['region']['overlay_count'],
                overlay_unknown_data_and_padding=True)
