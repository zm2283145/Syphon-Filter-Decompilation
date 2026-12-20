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


def matching_config(version, ledger):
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
                           for f in ledger['functions']],
                external_functions=ledger.get('external_functions', []),
                global_symbols=ledger.get('global_symbols', []),
                embedded_assets=version.get('embedded_assets', []))
    for key in ('overlay_matching_inventory', 'overlay_scope_inventory'):
        if key in version:
            config[key] = version[key]
    return config


def digest_inputs(version_id):
    paths = [VERSIONS, FUNCTIONS / (version_id + '.json'), INVENTORY / (version_id + '.json')]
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
    return paths + sorted((REGIONAL / 'tools').glob('*.py')) + sorted(
        p for p in (REGIONAL / 'overlays').iterdir() if p.suffix in {'.py', '.json'} and p.is_file())


def digest(version_id):
    """Bind a report to the regional inputs that define it, not to unrelated US work."""
    h = hashlib.sha256()
    for path in digest_inputs(version_id):
        h.update(path.relative_to(ROOT).as_posix().encode() + b'\0'
                 + bytes.fromhex(sha(path.read_bytes().replace(b'\r\n', b'\n'))))
    return h.hexdigest()