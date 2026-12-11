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
    return dict(region=region, row=row, baseline=evidence['baseline'])


def categories(spec):
    if spec is None:
        return []
    return [dict(id='overlays', name='Overlays: known code only; other bytes unmapped'),
            dict(id='overlay_init', name='INIT: 68-byte native subset; rest unmapped')]


def rebuild(version, build):
    spec = scope(version)
    if spec is None:
        return
    row, baseline = spec['row'], spec['baseline']
    fn = dict(baseline['function'], address=row['address'])
    config = dict(version=version['version'], global_pointer=version['global_pointer'],
                  compiler=version['compiler'], compiler_flags=version['compiler_flags'],
                  assembler_version=version['assembler_version'],
                  preprocessor_defines=[version['preprocessor_define']] if version.get('preprocessor_define') else [])
    pins = compiler._stable_tools(ROOT, {fn['compiler']})
    compiler._authenticate_tools(ROOT, pins)
    tools = tool_fingerprints(ROOT, {fn['compiler']})
    unit = dict(id='INIT', header=baseline['header'], header_sha256=baseline['header_sha256'])
    domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=68)])
    variants = {kind: compiler._compile_variant(config, unit, fn, kind, build, ROOT, tools, False, domain)
                for kind in ('native', 'guest')}
    if not all(v['exact'] for v in variants.values()):
        raise ValueError('Regional whole native/guest INIT C differs from its original fingerprint')
    from regional_lib import write_json
    write_json(build / 'overlay-build.json', dict(version=version['version'], evidence_sha256=sha((ROOT / EVIDENCE).read_bytes()),
                                                 function=row['name'], address=row['address'], variants=variants))
    print(version['version'] + ': fresh regional INIT native+guest whole68 exact (no cache)', flush=True)


def rebuilt(version, build, artifacts=True):
    spec = scope(version)
    if spec is None:
        return None
    row, baseline = spec['row'], spec['baseline']
    ledger = read_json(build / 'overlay-build.json')
    if (ledger['version'] != version['version'] or ledger['function'] != row['name']
            or ledger['address'] != row['address'] or ledger['evidence_sha256'] != sha((ROOT / EVIDENCE).read_bytes())
            or set(ledger['variants']) != {'native', 'guest'}):
        raise ValueError('Regional overlay build is missing or belongs to another scope')
    for kind, variant in ledger['variants'].items():
        if (not variant['exact'] or variant['compiled_size'] != row['size']
                or variant['compiled_sha256'] != row['target_sha256']
                or variant['body_sha256'] != baseline['function'][kind + '_body_sha256']
                or variant['header_sha256'] != baseline['header_sha256']):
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
    code = raw[row['file_offset']:row['file_offset'] + row['size']]
    if sha(code) != row['target_sha256']:
        raise ValueError('Regional INIT original scoped code changed')
    target = build / 'overlays/INIT/InitClearRecords/target.elf'
    target.parent.mkdir(parents=True, exist_ok=True)
    write_text_elf(target, code, int(row['address'], 16), row['name'])
    return [dict(name='overlays/INIT/' + row['name'], target_path=str(target.resolve()),
                 base_path=str((ROOT / ledger['variants']['native']['base_artifact']).resolve()),
                 metadata=dict(source_path=spec['baseline']['function']['native_source'], complete=False,
                               progress_categories=['overlays', 'overlay_init']))]


def check(version, report):
    spec = scope(version)
    overlay_units = [u for u in report['units'] if u['name'].startswith('overlays/')]
    overlay_categories = [c for c in report.get('categories', []) if c['id'] != 'core']
    if spec is None:
        if overlay_units or overlay_categories:
            raise ValueError('Unqualified regional overlay cannot acquire report credit')
        return None
    row = spec['row']
    if len(overlay_units) != 1 or overlay_units[0]['name'] != 'overlays/INIT/' + row['name']:
        raise ValueError('Regional overlay report scope differs from independent native evidence')
    if [{k: c[k] for k in ('id', 'name')} for c in overlay_categories] != categories(spec):
        raise ValueError('Regional overlay categories must label their partial known-code scope')
    unit = overlay_units[0]
    if (unit['metadata']['progress_categories'] != ['overlays', 'overlay_init']
            or unit['metadata']['source_path'] != spec['baseline']['function']['native_source']
            or len(unit.get('functions', [])) != 1
            or unit['functions'][0]['name'] != row['name']
            or int(unit['functions'][0]['size']) != row['size']
            or [(s['name'], int(s['size'])) for s in unit.get('sections', [])] != [('.text', row['size'])]
            or float(unit['functions'][0].get('fuzzy_match_percent', 0)) != 100):
        raise ValueError('Regional report contains false overlay function credit')
    for measures in [unit['measures']] + [c['measures'] for c in overlay_categories]:
        if (int(measures['total_code']) != 68 or int(measures['matched_code']) != 68
                or int(measures.get('total_data', 0)) or int(measures.get('matched_data', 0))):
            raise ValueError('Regional overlay report denominator/credit differs from its bounded proof')
    return dict(overlay_code_bytes=68, overlay_matched_bytes=68, overlay_matched_functions=1,
                overlay_scope='INIT closed 68-byte native subset only; all other file bytes unmapped',
                overlay_unmapped_file_bytes=sum(f['unmapped_file_bytes'] for f in spec['region']['files']),
                overlay_inventory_files=spec['region']['overlay_count'],
                overlay_unknown_data_and_padding=True)
