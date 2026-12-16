"""Canonical regional report adapter for the independently qualified INIT subset."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(Path(__file__).resolve().parent)]
from elf32 import function_bytes, write_text_elf
from matching_cache import tool_fingerprints
import overlay_matching as compiler
from track import EVIDENCE, read_json, sha, tracking


def scope(version):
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
    return dict(region=region, row=row, baseline=evidence['baseline'], entries=entries)


def categories(spec):
    if spec is None:
        return []
    size = sum(e['row']['size'] for e in spec['entries'])
    return [dict(id='overlays', name='Overlays: known code only; other bytes unmapped'),
            dict(id='overlay_init', name=f'INIT: {size}-byte native subset; rest unmapped')]


def rebuild(version, build):
    spec = scope(version)
    if spec is None:
        return
    baseline = spec['baseline']
    config = dict(version=version['version'], global_pointer=version['global_pointer'],
                  compiler=version['compiler'], compiler_flags=version['compiler_flags'],
                  assembler_version=version['assembler_version'],
                  preprocessor_defines=[version['preprocessor_define']] if version.get('preprocessor_define') else [])
    compilers = {e['function']['compiler'] for e in spec['entries']}
    pins = compiler._stable_tools(ROOT, compilers)
    compiler._authenticate_tools(ROOT, pins)
    tools = tool_fingerprints(ROOT, compilers)
    unit = dict(id='INIT', header=baseline['header'], header_sha256=baseline['header_sha256'])
    functions = []
    for entry in spec['entries']:
        row = entry['row']
        fn = dict(entry['function'], address=row['address'])
        domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=row['size'])])
        variants = {kind: compiler._compile_variant(config, unit, fn, kind, build, ROOT, tools, False, domain)
                    for kind in ('native', 'guest')}
        if not all(v['exact'] for v in variants.values()):
            raise ValueError('Regional whole native/guest INIT C differs from its original fingerprint')
        functions.append(dict(name=row['name'], address=row['address'], variants=variants))
    from regional_lib import write_json
    write_json(build / 'overlay-build.json', dict(version=version['version'], evidence_sha256=sha((ROOT / EVIDENCE).read_bytes()),
                                                 functions=functions))
    size = sum(e['row']['size'] for e in spec['entries'])
    print(f"{version['version']}: fresh regional INIT native+guest whole{size} exact (no cache)", flush=True)


def rebuilt(version, build, artifacts=True):
    spec = scope(version)
    if spec is None:
        return None
    ledger = read_json(build / 'overlay-build.json')
    if (ledger['version'] != version['version'] or ledger['evidence_sha256'] != sha((ROOT / EVIDENCE).read_bytes())
            or [(f['name'], f['address']) for f in ledger['functions']]
            != [(e['row']['name'], e['row']['address']) for e in spec['entries']]):
        raise ValueError('Regional overlay build is missing or belongs to another scope')
    for entry, function in zip(spec['entries'], ledger['functions'], strict=True):
        row, fn = entry['row'], entry['function']
        if set(function['variants']) != {'native', 'guest'}:
            raise ValueError('Regional overlay report lacks both native and guest C')
        for kind, variant in function['variants'].items():
            if (not variant['exact'] or variant['compiled_size'] != row['size']
                    or variant['compiled_sha256'] != row['target_sha256']
                    or variant['body_sha256'] != fn[kind + '_body_sha256']
                    or variant['header_sha256'] != spec['baseline']['header_sha256']):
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
    row = spec['row']
    bank = ROOT / 'analysis' / spec['region']['build'] / 'extracted/BIN/INIT.OVL'
    raw = bank.read_bytes()
    if sha(raw) != row['file_sha256']:
        raise ValueError('Regional INIT original file changed before report generation')
    result = []
    for entry, function in zip(spec['entries'], ledger['functions'], strict=True):
        row = entry['row']
        code = raw[row['file_offset']:row['file_offset'] + row['size']]
        if sha(code) != row['target_sha256']:
            raise ValueError('Regional INIT original scoped code changed')
        target = build / 'overlays/INIT' / row['name'] / 'target.elf'
        target.parent.mkdir(parents=True, exist_ok=True)
        write_text_elf(target, code, int(row['address'], 16), row['name'])
        result.append(dict(name='overlays/INIT/' + row['name'], target_path=str(target.resolve()),
                           base_path=str((ROOT / function['variants']['native']['base_artifact']).resolve()),
                           metadata=dict(source_path=entry['function']['native_source'], complete=False,
                                         progress_categories=['overlays', 'overlay_init'])))
    return result


def check(version, report):
    spec = scope(version)
    overlay_units = [u for u in report['units'] if u['name'].startswith('overlays/')]
    overlay_categories = [c for c in report.get('categories', []) if c['id'] != 'core']
    if spec is None:
        if overlay_units or overlay_categories:
            raise ValueError('Unqualified regional overlay cannot acquire report credit')
        return None
    entries = spec['entries']
    if [u['name'] for u in overlay_units] != ['overlays/INIT/' + e['row']['name'] for e in entries]:
        raise ValueError('Regional overlay report scope differs from independent native evidence')
    if [{k: c[k] for k in ('id', 'name')} for c in overlay_categories] != categories(spec):
        raise ValueError('Regional overlay categories must label their partial known-code scope')
    for entry, unit in zip(entries, overlay_units, strict=True):
        row = entry['row']
        if (unit['metadata']['progress_categories'] != ['overlays', 'overlay_init']
            or unit['metadata']['source_path'] != entry['function']['native_source']
            or len(unit.get('functions', [])) != 1
            or unit['functions'][0]['name'] != row['name']
            or int(unit['functions'][0]['size']) != row['size']
            or [(s['name'], int(s['size'])) for s in unit.get('sections', [])] != [('.text', row['size'])]
            or float(unit['functions'][0].get('fuzzy_match_percent', 0)) != 100):
            raise ValueError('Regional report contains false overlay function credit')
        measures = unit['measures']
        if (int(measures['total_code']) != row['size'] or int(measures['matched_code']) != row['size']
                or int(measures.get('total_data', 0)) or int(measures.get('matched_data', 0))):
            raise ValueError('Regional overlay report denominator/credit differs from its bounded proof')
    size = sum(e['row']['size'] for e in entries)
    for category in overlay_categories:
        measures = category['measures']
        if (int(measures['total_code']) != size or int(measures['matched_code']) != size
                or int(measures['total_functions']) != len(entries) or int(measures['matched_functions']) != len(entries)
                or int(measures.get('total_data', 0)) or int(measures.get('matched_data', 0))):
            raise ValueError('Regional overlay report denominator/credit differs from its bounded proof')
    return dict(overlay_code_bytes=size, overlay_matched_bytes=size, overlay_matched_functions=len(entries),
                overlay_scope=f'INIT closed {size}-byte native subset only; all other file bytes unmapped',
                overlay_unmapped_file_bytes=sum(f['unmapped_file_bytes'] for f in spec['region']['files']),
                overlay_inventory_files=spec['region']['overlay_count'],
                overlay_unknown_data_and_padding=True)
