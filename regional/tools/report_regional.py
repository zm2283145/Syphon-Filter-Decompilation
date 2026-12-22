"""Generate (locally) or verify (CI) the per-build regional objdiff reports.

  python regional/tools/report_regional.py --generate --version V   needs the regional EXE
  python regional/tools/report_regional.py --verify [--version V]   ROM-free; after match_regional --verify

Reports live in regional/progress/<VERSION>/ with a provenance digest over the
regional inputs only (versions.json, the build's ledger/inventory, scoped
overlay evidence and these tools). US source work never stales a regional report; the
CI rebuild by match_regional.py is what proves the recorded C still matches.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

from regional_lib import (BUILD, PROGRESS, ROOT, digest, ledger_for, load_versions, matching_config, read_json,
                          sdk_functions, sha, text_data, write_json)
from bootstrap_matching import bootstrap
from bytematch import validate_report
from check_repo import size_limit
from compare_builds import exe_info
from elf32 import write_text_elf
from embedded_assets import core_code_size
from matching import coverage, function_spans
sys.path.insert(0, str(ROOT / 'regional/overlays'))
import reporting as overlays
sys.path.insert(0, str(ROOT / 'regional/data'))
import data_report


def relative(path):
    return path.relative_to(ROOT).as_posix()


def _compact_percentages(value):
    """Preserve all objdiff fields and values while spelling whole percentages as integers."""
    if isinstance(value, list):
        return [_compact_percentages(item) for item in value]
    if isinstance(value, dict):
        return {key: int(item) if (key.endswith('_percent') and isinstance(item, float)
                                   and 0 < item <= 100 and item.is_integer())
                else _compact_percentages(item) for key, item in value.items()}
    return value


def report_bytes(raw, version):
    raw = raw.replace(b'\r\n', b'\n')
    limit = size_limit(f'regional/progress/{version}/report.json')
    if len(raw) <= limit:
        return raw
    report = json.loads(raw)
    raw = (json.dumps(report, separators=(',', ':'), allow_nan=False) + '\n').encode()
    if len(raw) <= limit:
        return raw
    compact = _compact_percentages(report)
    raw = (json.dumps(compact, separators=(',', ':'), allow_nan=False) + '\n').encode()
    if len(raw) > limit:
        raise ValueError('Regional objdiff report exceeds the unchanged source-only size limit')
    if json.loads(raw) != report:
        raise ValueError('Regional objdiff report changed during numeric compaction')
    return raw


def summary(version, report, ledger):
    categories = [c for c in report.get('categories', []) if c['id'] == 'core']
    if len(categories) != 1:
        raise ValueError('Regional report must retain exactly one independent core category')
    measures = categories[0]['measures']
    sdk = sdk_functions(version, ledger)
    exact = {f['name'] for f in ledger['functions']} | {r['name'] for r in sdk}
    matched = int(measures.get('matched_code', 0))
    if matched != sum(f['size'] for f in ledger['functions']) + sum(r['size'] for r in sdk):
        raise ValueError(version['version'] + ': objdiff matched bytes differ from the regional ledger')
    config = matching_config(version, ledger, sdk)
    if int(measures['total_code']) != core_code_size(config):
        raise ValueError(version['version'] + ': objdiff denominator differs from the regional code scope')
    result = dict(version=version['version'], verified_us_commit=ledger.get('verified_us_commit'),
                main_code_bytes=int(measures['total_code']), main_matched_bytes=matched,
                matched_functions=len(exact), provisional_functions=int(measures.get('total_functions', 0)))
    hand = [f for f in ledger['functions'] if f.get('asm_source')]
    if hand:
        # Hand-written assembly is reported separately; it is never authored C.
        result.update(main_assembly_functions=len(hand), main_assembly_bytes=sum(f['size'] for f in hand))
    if sdk:
        # PsyQ library objects count in matched code and are also reported separately; never C.
        result.update(main_sdk_functions=len(sdk), main_sdk_bytes=sum(r['size'] for r in sdk))
    inline = text_data(version)
    if inline:
        # Data and padding inside .text, left out of main_code_bytes as in the US build. Never matched code.
        result.update(main_text_data_slots=len(inline), main_text_data_bytes_excluded=sum(r['size'] for r in inline))
    forced = [f for f in ledger['functions'] if f.get('forced_match')]
    if forced:
        labels = sorted({label for f in forced for label in f['forced_match']})
        result.update(main_forced_functions=len(forced), main_forced_bytes=sum(f['size'] for f in forced),
                      main_forced_labels={label: sum(label in f['forced_match'] for f in forced) for label in labels})
    only = [f for f in ledger['functions'] + sdk if f.get('regional_only')]
    if only:
        # Routines that the US executable does not have. Counted here and never in a US total.
        result.update(main_regional_only_functions=len(only), main_regional_only_bytes=sum(f['size'] for f in only))
    asm = [f for f in ledger['functions'] if f.get('original_inline_asm')]
    if asm:
        result.update(main_original_inline_asm_functions=len(asm), main_original_inline_asm_bytes=sum(
            int(b, 16) - int(a, 16) for f in asm for a, b in f['original_inline_asm_ranges']))
    data = data_report.check(version, report)  # reported apart from code
    if data:
        result.update(data)
    overlay = overlays.check(version, report)
    if (int(report['measures']['total_code']) != int(measures['total_code']) + (overlay or {}).get('overlay_code_bytes', 0)
            or int(report['measures'].get('matched_code', 0)) != matched + (overlay or {}).get('overlay_matched_bytes', 0)
            or int(report['measures'].get('total_data', 0)) != (data or {}).get('main_data_bytes', 0)
            + (overlay or {}).get('overlay_data_bytes', 0)
            or int(report['measures'].get('matched_data', 0)) != (data or {}).get('main_data_matched_bytes', 0)
            + (overlay or {}).get('overlay_data_matched_bytes', 0)):
        raise ValueError('Regional global totals do not equal the independent core, data and overlay categories')
    if overlay:
        result.update(overlay)
    return result


def generate(version, executable):
    ledger = ledger_for(version)
    config = matching_config(version, ledger)
    image = executable.read_bytes()
    if sha(image) != version['executable_sha256'] or image[:8] != b'PS-X EXE':
        raise ValueError('Supply the hash-checked regional PS-X executable')
    if exe_info(executable)['gp'] != int(version['global_pointer'], 16):
        raise ValueError('Regional global pointer differs from executable startup')
    load = int.from_bytes(image[0x18:0x1c], 'little')
    extract = lambda address, size: image[0x800 + address - load:0x800 + address - load + size]
    if sha(extract(int(version['text_start'], 16), version['text_size'])) != version['text_sha256']:
        raise ValueError('Regional code scope hash mismatch')
    built = read_json(BUILD / version['version'] / 'build.json')
    exact = {r['name'] for r in built['functions'] if r['exact']}
    missing = [f['name'] for f in ledger['functions'] if f['name'] not in exact]
    if missing:
        raise ValueError('Run match_regional.py first; not exact: ' + ', '.join(missing))
    build = BUILD / version['version']
    rows = {f['name']: f for f in ledger['functions']}
    sdk = sdk_functions(version, ledger)
    rows.update({r['name']: r for r in sdk})
    sdk_bases = build_sdk_bases(version, ledger, sdk, image, build) if sdk else {}
    spans = function_spans(config)
    units = []
    for slot in coverage(config):
        name, address = slot['name'], slot['address']
        code = extract(address, slot['size'])
        if slot['recovered'] and sha(code) != slot['target_sha256']:
            raise ValueError(f'Target fingerprint mismatch: {name}')
        target = build / name / 'target.elf'
        target.parent.mkdir(parents=True, exist_ok=True)
        entries = [(s['name'], s['address'] - address, s['size']) for s in spans
                   if address <= s['address'] < address + slot['size']]
        if sum(size for _, _, size in entries) != slot['size']:
            raise ValueError('Regional inventory left a hole in the scoped code')
        write_text_elf(target, code, address, functions=entries)
        unit = dict(name='core/' + name, target_path=str(target.resolve()),
                    metadata=dict(source_path=rows[name]['source_path'] if slot['recovered'] else 'src/xport',
                                  complete=False, progress_categories=['core']))
        if slot['recovered']:
            unit['base_path'] = str((sdk_bases[name] if name in sdk_bases else build / name / 'base.elf').resolve())
        units.append(unit)
    units.extend(data_report.units(version, build, image, data_report.rebuild(version, build)))
    overlays.rebuild(version, build)
    units.extend(overlays.units(version, build))
    units.extend(data_report.overlay_units(version, build, data_report.rebuild_overlays(version, build)))
    project = dict(build_target=False, build_base=False, units=units,
                   progress_categories=[dict(id='core', name='Main executable')]
                   + ([data_report.CATEGORY] if data_report.load(version) else []) + overlays.categories(overlays.scope(version)))
    write_json(build / 'objdiff.json', project)
    report_path = build / 'report.json'
    subprocess.run([str(bootstrap()), 'report', 'generate', '-p', str(build), '-o', str(report_path),
                    '-f', 'json-pretty'], check=True, cwd=ROOT)
    raw = report_bytes(report_path.read_bytes(), version['version'])
    report = json.loads(raw)
    validate_report(report, ROOT)
    result = summary(version, report, ledger)
    folder = PROGRESS / version['version']
    folder.mkdir(parents=True, exist_ok=True)
    (folder / 'report.json').write_bytes(raw)
    write_json(folder / 'build.json', result)
    write_json(folder / 'provenance.json', provenance(version, raw))
    print(f'{version["version"]}: {result["main_matched_bytes"]} / {result["main_code_bytes"]} exact bytes, '
          f'{result["matched_functions"]} functions (US commit {result["verified_us_commit"]})', flush=True)


def build_sdk_bases(version, ledger, rows, image, build, lib_dir=None):
    """Local only: link each regional SDK row from the PsyQ objects and write its base ELF.

    Calls and relocated operands are checked against every regional binding (SDK rows,
    the ledger's functions and externals, and the manifest's data operands); only
    relocation fields take the regional value, as in tools/sdk_functions.py.
    """
    import sdk_functions as sf
    from regional_lib import SDK
    lib_dir = Path(lib_dir or os.environ.get('SF_PSYQ_LIB', ROOT / '../../sdk/4.3/LIB'))
    if int.from_bytes(image[0x18:0x1c], 'little') != sf.LOAD:
        raise ValueError('Regional SDK linking expects the US load address')
    addresses = {}
    for key in ('functions', 'external_functions', 'global_symbols'):
        for row in ledger.get(key, []):
            addresses.setdefault(row['name'], int(row['address'], 16))
    manifest = read_json(SDK / (version['version'] + '.json'))
    # Data operands, uncredited library routines that credited rows call, and the credited rows.
    data = list(manifest.get('data_bindings', {}).items()) + list(manifest.get('call_bindings', {}).items())
    for name, value in data + [(r['symbol'], r['address']) for r in rows]:
        if addresses.setdefault(name, int(value, 16)) != int(value, 16):
            raise ValueError('Regional SDK binding differs from the ledger: ' + name)
    table = sf.library_routines(lib_dir)
    sections = sf.section_bases(rows, lib_dir, image, addresses)
    paths = {}
    for row in rows:
        if 'section_offset' in row:
            linked = sections[row['name']]
        else:
            linked = sf.link(row, table[(row['library'].upper(), row['module'], row['symbol'])], image, addresses)
        if sha(linked) != row['target_sha256']:
            raise ValueError(f"{row['name']}: linked library bytes differ from the regional executable")
        path = build / 'sdk' / row['name'] / 'base.elf'
        write_text_elf(path, linked, int(row['address'], 16), row['name'])
        paths[row['name']] = path
    return paths


def provenance(version, raw):
    return dict(report_sha256=sha(raw), regional_digest=digest(version['version']),
                executable_sha256=version['executable_sha256'], text_start=version['text_start'],
                text_end_exclusive=version['text_end_exclusive'], text_sha256=version['text_sha256'])


def verify(version):
    folder = PROGRESS / version['version']
    raw = (folder / 'report.json').read_bytes().replace(b'\r\n', b'\n')
    if read_json(folder / 'provenance.json') != provenance(version, raw):
        raise ValueError(version['version'] + ': regional report provenance is stale; regenerate it')
    ledger = ledger_for(version)
    report = json.loads(raw)
    available = validate_report(report, ROOT)
    result = summary(version, report, ledger)
    if result != read_json(folder / 'build.json'):
        raise ValueError(version['version'] + ': build summary differs')
    built = read_json(BUILD / version['version'] / 'build.json')
    if sorted((r['name'], r['compiled_sha256']) for r in built['functions'] if r['exact']) != sorted(
            (f['name'], f['target_sha256']) for f in ledger['functions']):
        raise ValueError(version['version'] + ': rebuilt code differs from the regional ledger')
    data_report.rebuild(version, BUILD / version['version'])
    overlays.rebuild(version, BUILD / version['version'])
    overlays.rebuilt(version, BUILD / version['version'])
    data_report.rebuild_overlays(version, BUILD / version['version'])
    out = ROOT / 'local/build/bytematch' / version['version']
    out.mkdir(parents=True, exist_ok=True)
    (out / 'report.json').write_bytes(raw)
    functional = [dict(name=f['name'], confidence='high') for f in ledger['functions'] if f['name'] in available]
    spec = overlays.scope(version)
    if spec is not None:
        for entry in spec['entries']:
            name = entry['row']['name']
            if name not in available:
                raise ValueError('Verified regional overlay lacks its report function: ' + name)
            functional.append(dict(name=name, confidence='high'))
    write_json(out / 'functional.json', dict(functions=functional))
    print(f'{version["version"]}: verified regional report, {result["main_matched_bytes"]} / '
          f'{result["main_code_bytes"]} exact bytes', flush=True)
    return out


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', action='append')
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--generate', action='store_true')
    mode.add_argument('--verify', action='store_true')
    parser.add_argument('--worker', action='store_true', help=argparse.SUPPRESS)
    args = parser.parse_args(argv)
    if os.name == 'nt' and not args.worker:
        from bootstrap_matching import linux_run
        command = ['python3', 'regional/tools/report_regional.py', '--worker',
                   '--generate' if args.generate else '--verify']
        command += [a for v in args.version or [] for a in ('--version', v)]
        linux_run(command)
        return
    for version in load_versions(args.version):
        if args.generate:
            generate(version, ROOT / version['executable'])
        else:
            verify(version)
    if args.verify and os.environ.get('GITHUB_OUTPUT'):
        with open(os.environ['GITHUB_OUTPUT'], 'a', encoding='utf-8') as stream:
            stream.write('ready=true\n')


if __name__ == '__main__':
    main()