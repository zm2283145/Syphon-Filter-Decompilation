"""Shared helpers for the SF1 regional builds (regional/).

Regional builds are tracked outside the US provenance digest (src/include/
config/tools). A regional report is bound only to the files in regional/ that
define it, plus a rebuild of the recorded C at the regional addresses, so US
work never invalidates it. Only tracked C that relinks byte-for-byte at the
regional address earns credit.
"""
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))

REGIONAL = ROOT / 'regional'
VERSIONS = REGIONAL / 'versions.json'
FUNCTIONS = REGIONAL / 'functions'
INVENTORY = REGIONAL / 'inventory'
PROGRESS = REGIONAL / 'progress'
SDK = REGIONAL / 'sdk'
TEXT_DATA = REGIONAL / 'text_data'
BUILD = ROOT / 'local/build/regional'
REGION_DEFINES = {'SF_VERSION_NTSC_J', 'SF_VERSION_PAL_E', 'SF_VERSION_PAL_F',
                  'SF_VERSION_PAL_G', 'SF_VERSION_PAL_I', 'SF_VERSION_PAL_S'}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def read_json(path):
    return json.loads(Path(path).read_text(encoding='utf-8'))


def write_json(path, value):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=1) + '\n', encoding='utf-8', newline='\n')


def load_versions(selected=None):
    config = read_json(VERSIONS)
    ids = [v['version'] for v in config['versions']]
    if len(ids) != len(set(ids)):
        raise ValueError('Duplicate regional version')
    if selected and set(selected) - set(ids):
        raise ValueError('Unknown regional version: ' + ', '.join(sorted(set(selected) - set(ids))))
    return [v for v in config['versions'] if not selected or v['version'] in selected]


def ledger_for(version):
    ledger = read_json(FUNCTIONS / (version['version'] + '.json'))
    if ledger['version'] != version['version'] or ledger['executable_sha256'] != version['executable_sha256']:
        raise ValueError(version['version'] + ': ledger belongs to a different executable')
    proof_manifests(version, ledger)
    return ledger


def proof_manifests(version, ledger):
    paths, proofs = [], {}
    for batch in ledger.get('catchup_rounds', []):
        for spec in batch.get('proof_manifests', []):
            relative = Path(spec['path'])
            if (relative.parts[:3] != ('regional', 'proofs', version['version'])
                    or len(relative.parts) != 4
                    or not re.fullmatch(r'round[0-9]+-[0-9]{3}\.json', relative.name)
                    or relative.stem.rsplit('-', 1)[0] != batch['round']):
                raise ValueError('Regional proof manifest lies outside its version')
            path = ROOT / relative
            if not path.resolve().is_relative_to((ROOT / 'regional/proofs').resolve()) or path in paths:
                raise ValueError('Regional proof manifest is duplicated or escapes its scope')
            raw = path.read_bytes().replace(b'\r\n', b'\n')
            if sha(raw) != spec['sha256']:
                raise ValueError('Regional proof manifest fingerprint differs')
            manifest = json.loads(raw)
            if (manifest['schema_version'] != 1 or manifest['version'] != version['version']
                    or manifest['executable_sha256'] != version['executable_sha256']
                    or manifest['published_us_pin'] != batch['published_us_pin']):
                raise ValueError('Regional proof manifest belongs to a different target or round')
            for row in manifest['functions']:
                if (row['proof']['published_us_pin'] != batch['published_us_pin']
                        or row['proof']['round'] != batch['round']):
                    raise ValueError('Regional proof manifest contains a proof for a different source or round')
                key = (spec['path'], row['name'])
                if key in proofs:
                    raise ValueError('Duplicate function in regional proof manifest')
                proofs[key] = row['proof']
            paths.append(path)
    referenced = set()
    for row in ledger['functions']:
        reference = row.get('counterpart_proof', {})
        if 'manifest' not in reference:
            continue
        key = (reference['manifest'], row['name'])
        proof = proofs.get(key)
        if (proof is None or proof['full_function_sha256'] != row['target_sha256']
                or sha((json.dumps(proof, sort_keys=True, separators=(',', ':')) + '\n').encode())
                != reference['sha256']):
            raise ValueError('Regional function lacks its complete fingerprinted counterpart proof')
        referenced.add(key)
    if referenced != set(proofs):
        raise ValueError('Regional proof manifest contains uncredited or unreferenced functions')
    return paths


def defines(version):
    define = version.get('preprocessor_define')
    if define is not None and define not in REGION_DEFINES:
        raise ValueError('Only named regional preprocessor switches are supported')
    return ['-DSF_PS1_MATCHING'] + (['-D' + define] if define else [])


def sdk_functions(version, ledger=None):
    """PsyQ library routines credited at this build's addresses (regional/sdk/<VERSION>.json).

    Each row is a published US row of config/sdk_functions.json (same library, module,
    symbol, size and section partition) placed at its regional address. CI checks the
    manifest and its placement only; report_regional.py --generate links every row from
    the library objects against the regional image. Regional C and assembly keep their
    rows: an SDK row may not overlap one or reuse its name.

    regional_only_functions lists library modules that this release links and the US
    executable does not. They belong to this release's report alone: the US manifest may
    not name the same module, routine or symbol. local_entries keeps the starts of the
    library's own static routines inside a row, which the US row does not split either.
    """
    path = SDK / (version['version'] + '.json')
    if not path.is_file():
        return []
    manifest = read_json(path)
    if manifest.get('version') != version['version'] or manifest.get('target_executable_sha256') != version['executable_sha256']:
        raise ValueError(version['version'] + ': SDK manifest belongs to a different executable')
    ledger = ledger_for(version) if ledger is None else ledger
    us = {r['name']: r for r in read_json(ROOT / 'config/sdk_functions.json')['functions']}
    start, end = int(version['text_start'], 16), int(version['text_end_exclusive'], 16)
    taken = [(int(f['address'], 16), int(f['address'], 16) + f['size']) for f in ledger['functions']]
    names = {f['name'] for f in ledger['functions']}
    data = manifest.get('data_bindings', {})
    if not set(data) <= set(sdk_data_symbols()) or any(not 0x80000000 <= int(a, 16) < 0x80200000 for a in data.values()):
        raise ValueError(version['version'] + ': invalid SDK data binding')
    for symbol in ledger.get('global_symbols', []):
        if symbol['name'] in data and int(symbol['address'], 16) != int(data[symbol['name']], 16):
            raise ValueError(version['version'] + ': SDK data binding differs from the regional ledger')
    rows, cursor = [], start
    regional_only = regional_only_sdk(version, manifest, us)
    entries = {int(e['address'], 16) for e in read_json(INVENTORY / (version['version'] + '.json'))['entries']}
    for row in sorted(manifest['functions'] + regional_only, key=lambda r: int(r['address'], 16)):
        source = row if row.get('regional_only') else us.get(row['name'])
        address, size = int(row['address'], 16), row['size']
        keys = ('library', 'module', 'symbol', 'size', 'section_offset')
        if (source is None or (source is not row and row['us_address'] != source['address'])
                or any(not address < int(a, 16) < address + size or int(a, 16) in entries
                       for a in row.get('local_entries', []))
                or any(row.get(k) != source.get(k) for k in keys) or row['name'] in names
                or address < cursor or address + size > end or address % 4
                or any(a < address + size and address < b for a, b in taken)
                or not re.fullmatch('[0-9a-f]{64}', row['target_sha256'])):
            raise ValueError(f"{version['version']}: invalid regional SDK row {row['name']}")
        names.add(row['name'])
        cursor = address + size
        rows.append(dict(row, source_path=path.relative_to(ROOT).as_posix()))
    credited = {r['symbol'] for r in rows}
    symbols = {r['symbol'] for r in us.values()}
    for symbol, address in manifest.get('call_bindings', {}).items():
        target = int(address, 16)
        if symbol not in symbols or symbol in credited or target % 4 or not start <= target < end:
            raise ValueError(version['version'] + ': invalid SDK call binding ' + symbol)
    from sdk_functions import section_groups, validate_sections
    validate_sections(rows)
    for key, group in section_groups(rows).items():
        if len(group) != sum((r['library'], r['module']) == key for r in [*us.values(), *regional_only]):
            raise ValueError(version['version'] + ': partitioned SDK section is incomplete')
    return rows


def regional_only_sdk(version, manifest, us):
    """Library rows of modules that only this release links. None may appear in the US build."""
    rows = manifest.get('regional_only_functions', [])
    if rows and version.get('preprocessor_define') not in REGION_DEFINES:
        raise ValueError(version['version'] + ': regional-only rows need a named regional release')
    modules = {(r['library'], r['module']) for r in us.values()}
    names = {n for r in us.values() for n in (r['name'], r['symbol'])}
    names |= {f['name'] for f in read_json(ROOT / 'config/ps1_matching.json')['functions']}
    for row in rows:
        if (row.get('regional_only') is not True or 'us_address' in row or not row.get('release')
                or (row['library'], row['module']) in modules or {row['name'], row['symbol']} & names):
            raise ValueError(f"{version['version']}: invalid regional-only SDK row {row['name']}")
    return rows


def sdk_data_symbols():
    from sdk_functions import DATA_BINDINGS
    return DATA_BINDINGS


def text_data(version):
    """Data and padding inside .text (regional/text_data/<VERSION>.json, written by prove_text_data.py).

    Each row is a US text_data slot with the same content at its regional address. The slots leave
    the code total, as in the US build; they earn no data credit."""
    path = TEXT_DATA / (version['version'] + '.json')
    if not path.is_file():
        return []
    spec = read_json(path)
    if (spec.get('schema_version') != 1 or spec.get('version') != version['version']
            or spec.get('target_executable_sha256') != version['executable_sha256']):
        raise ValueError(version['version'] + ': text data belongs to a different executable')
    us = {r['name']: r for r in read_json(ROOT / 'config/ps1_matching.json')['text_data']}
    for row in spec['text_data']:
        slot = us.get(row['name'])
        if (slot is None or (row['us_address'], row['size'], row['sha256']) != (slot['address'], slot['size'], slot['sha256'])
                or ('presumed_padding' in row) != ('presumed_padding' in slot)):
            raise ValueError(f"{version['version']}: {row['name']} is not a US data slot inside .text")
    return spec['text_data']


def matching_config(version, ledger, sdk=None):
    """A tools/matching.py-shaped configuration for spans, coverage and linking."""
    config = dict(version=version['version'], original_executable_sha256=version['executable_sha256'],
                function_inventory=(INVENTORY / (version['version'] + '.json')).relative_to(ROOT).as_posix(),
                text_start=version['text_start'], text_end_exclusive=version['text_end_exclusive'],
                text_size=version['text_size'], text_sha256=version['text_sha256'],
                global_pointer=version['global_pointer'], compiler=version['compiler'],
                compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                functions=[{k: f[k] for k in ('name', 'address', 'size', 'target_sha256', 'rodata', 'rodata_slots',
                                              'asm_source',
                                              'compiler',
                                              'compiler_extra_flags', 'assembler_flags', 'forced_match',
                                              'linker_sizes', 'overlay_calls', 'original_inline_asm',
                                              'original_inline_asm_ranges') if k in f}
                           for f in ledger['functions']]
                          + [{k: r[k] for k in ('name', 'address', 'size', 'target_sha256')}
                             for r in (sdk_functions(version, ledger) if sdk is None else sdk)],
                external_functions=ledger.get('external_functions', []),
                global_symbols=ledger.get('global_symbols', []),
                # Both kinds are non-code ranges that leave the code total.
                embedded_assets=version.get('embedded_assets', []) + text_data(version))
    for key in ('overlay_matching_inventory', 'overlay_scope_inventory'):
        if key in version:
            config[key] = version[key]
    return config


def digest_inputs(version_id):
    paths = [VERSIONS, FUNCTIONS / (version_id + '.json'), INVENTORY / (version_id + '.json')]
    if (SDK / (version_id + '.json')).is_file():
        paths.append(SDK / (version_id + '.json'))
    if (TEXT_DATA / (version_id + '.json')).is_file():
        paths.append(TEXT_DATA / (version_id + '.json'))
    version = load_versions([version_id])[0]
    paths += proof_manifests(version, read_json(FUNCTIONS / (version_id + '.json')))
    for key in ('overlay_matching_inventory', 'overlay_scope_inventory'):
        if key in version:
            relative = Path(version[key])
            if (relative.parts[:1] != ('regional',) or '..' in relative.parts
                    or not (ROOT / relative).resolve().is_relative_to(REGIONAL.resolve())):
                raise ValueError('Regional overlay registry must stay inside regional/')
            paths.append(ROOT / relative)
    if 'overlay_matching_inventory' in version:
        from overlay_inventory import unit_files
        paths += [ROOT / p for p in unit_files(version['overlay_matching_inventory'], ROOT)]
        if any(not p.resolve().is_relative_to(REGIONAL.resolve()) for p in paths):
            raise ValueError('Regional overlay registry must stay inside regional/')
    paths += sorted((REGIONAL / 'overlays/banks' / version_id).glob('*.json'))  # transferred overlay C
    paths += sorted((REGIONAL / 'overlays/inventory').glob(version_id + '.json'))  # every overlay routine
    paths += sorted((REGIONAL / 'overlays/movie_sdk').glob(version_id + '.json'))  # PsyQ modules in MOVIE
    for folder in ('matched', 'matched/overlays', 'objects'):  # matched data
        paths += sorted((REGIONAL / 'data' / folder).glob(version_id + '.json'))
    paths += sorted((REGIONAL / 'data').glob('*.py'))
    return paths + sorted((REGIONAL / 'tools').glob('*.py')) + sorted(
        p for p in (REGIONAL / 'overlays').iterdir() if p.suffix in {'.py', '.json'} and p.is_file())


def digest(version_id):
    """Bind a report to the regional inputs that define it, not to unrelated US work."""
    h = hashlib.sha256()
    for path in digest_inputs(version_id):
        h.update(path.relative_to(ROOT).as_posix().encode() + b'\0'
                 + bytes.fromhex(sha(path.read_bytes().replace(b'\r\n', b'\n'))))
    return h.hexdigest()