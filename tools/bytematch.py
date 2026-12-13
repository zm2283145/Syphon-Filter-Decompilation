"""Prepare genuine objdiff metadata for ByteMatch; never invent matching totals.

--ci publishes nothing when a real report is unavailable. --stage-report accepts
an objdiff report from a local matching build, without uploading its game inputs.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import shutil

ROOT = Path(__file__).resolve().parents[1]


def source_digest(root=ROOT):
    digest = hashlib.sha256()
    paths = []
    for folder in ['src', 'include', 'config', 'tools']:
        paths.extend(p for p in (root / folder).rglob('*') if p.is_file()
                     and not {'progress', '__pycache__'} & set(p.relative_to(root).parts)
                     and p.suffix != '.pyc')
    for path in sorted(paths):
        relative = path.relative_to(root).as_posix()
        data = path.read_bytes().replace(b'\r\n', b'\n')
        digest.update(relative.encode() + b'\0' + hashlib.sha256(data).digest())
    return digest.hexdigest()


def validate_report(report, root=ROOT):
    if not isinstance(report, dict) or not isinstance(report.get('version'), int) or report['version'] < 1:
        raise ValueError('Expected a versioned objdiff JSON report')
    measures = report.get('measures', {})
    total = int(measures.get('total_code', 0))
    matched = int(measures.get('matched_code', 0))
    if total <= 0 or not 0 <= matched <= total:
        raise ValueError('Missing or invalid objdiff code totals')
    units = report.get('units')
    if not isinstance(units, list) or not units:
        raise ValueError('A report must contain actual objdiff units')
    functions = set()
    for unit in units:
        if not isinstance(unit, dict) or not unit.get('name'):
            raise ValueError('Every unit must have a name')
        source = unit.get('metadata', {}).get('source_path')
        if not source:
            raise ValueError(f'Missing source_path for {unit["name"]}')
        relative = PurePosixPath(source.replace('\\', '/'))
        candidate = root.joinpath(*relative.parts)
        if relative.is_absolute() or '..' in relative.parts or not candidate.resolve().is_relative_to(root.resolve()) or not candidate.exists():
            raise ValueError('Report source_path must identify source inside this repository')
        for function in unit.get('functions', []):
            if isinstance(function, dict) and function.get('name'):
                functions.add(function['name'])

    def check_metadata_only(value):
        if isinstance(value, dict):
            for key, child in value.items():
                if key.lower() in {'instructions', 'raw_bytes', 'binary', 'source_code', 'base64'}:
                    raise ValueError('Reports must contain progress metadata, not game code or binary payloads')
                check_metadata_only(child)
        elif isinstance(value, list):
            for child in value:
                check_metadata_only(child)
    check_metadata_only(report)
    return functions


def functional_list(manifest, available=None):
    result = []
    for function in manifest['functions']:
        alternatives = ['sf_' + function['name'], function['name'], 'sub_' + function['retail'][2:]]
        name = next((n for n in alternatives if available is None or n in available), None)
        if name:
            result.append(dict(name=name, confidence='high'))
    return {'functions': result}


def validate_version_report(version, report, root=ROOT):
    """Use the same scope/raw-C checks for direct staging and CI preparation."""
    available = validate_report(report, root)
    registry_path = root / 'config/bytematch.json'
    if not registry_path.exists():
        return available
    registry = json.loads(registry_path.read_text())
    if version not in registry.get('matching_configs', {}):
        return available
    path = (root / registry['matching_configs'][version]).resolve()
    if not path.is_relative_to((root / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('Registered matching configuration must stay inside config/')
    from matching_config import read_config
    config = read_config(path)
    directory = root / 'config/progress' / version
    ledger = json.loads((directory / 'build.json').read_text())
    if config['version'] != version or ledger['version'] != version or ledger['source_digest'] != source_digest(root):
        raise ValueError('Matching ledger belongs to a different version or source')
    # Lazy import keeps matching.py and this report adapter independently usable.
    from matching import check_report
    check_report(report, config, ledger, root)
    # US-only behavior checks cannot certify an unmatched regional function.
    exact = {f['name'] for f in ledger['functions'] if f['exact']}
    if config.get('overlay_matching_inventory') is not None:
        from overlay_matching import load_ledger
        overlay = load_ledger(config, root, ledger.get('overlay_matching'))
        exact.update(f['name'] for f in overlay['functions'])
    return available & exact


def prepare(version, root=ROOT):
    directory = root / 'config/progress' / version
    report_path = directory / 'report.json'
    if not report_path.exists():
        return None
    provenance_path = directory / 'provenance.json'
    if not provenance_path.exists():
        raise ValueError('Report provenance is missing; use --stage-report')
    raw = report_path.read_bytes()
    provenance = json.loads(provenance_path.read_text())
    if provenance.get('report_sha256') != hashlib.sha256(raw).hexdigest():
        raise ValueError('Report changed after staging')
    if provenance.get('source_digest') != source_digest(root):
        raise ValueError('Source changed since the report was staged; regenerate the matching report')
    scoped = version_scope_provenance(version, root)
    if scoped is not None and provenance.get('overlay_scopes') != scoped:
        raise ValueError('Overlay scope provenance changed; regenerate the matching report')
    if provenance.get('overlay_matching') != version_matching_provenance(version, root):
        raise ValueError('Overlay compiler provenance changed; regenerate the matching report')
    available = validate_version_report(version, json.loads(raw), root)
    manifest = json.loads((root / 'config/recovered_functions.json').read_text())
    config = _version_config(version, root)
    if config and config.get('overlay_matching_inventory') is not None:
        from overlay_matching import load_matching
        manifest = dict(manifest, functions=list(manifest['functions']) +
                        [dict(name=f['name'], retail=f['address'])
                         for unit in load_matching(config, root) for f in unit['functions']])
    out = root / 'local/build/bytematch' / version
    out.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(report_path, out / 'report.json')
    (out / 'functional.json').write_text(json.dumps(functional_list(manifest, available), indent=2) + '\n', newline='\n')
    return out


def version_scope_provenance(version, root=ROOT):
    registry = root / 'config/bytematch.json'
    if not registry.exists():
        return None
    config_path = json.loads(registry.read_text()).get('matching_configs', {}).get(version)
    if config_path is None:
        return None
    path = (root / config_path).resolve()
    if not path.is_relative_to((root / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('Registered matching configuration must stay inside config/')
    from overlay_scopes import scope_provenance
    from matching_config import read_config
    return scope_provenance(read_config(path), root)


def _version_config(version, root):
    path = root / 'config/bytematch.json'
    if not path.exists():
        return None
    relative = json.loads(path.read_text()).get('matching_configs', {}).get(version)
    if relative is None:
        return None
    path = (root / relative).resolve()
    if not path.is_relative_to((root / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('Registered matching configuration must stay inside config/')
    from matching_config import read_config
    return read_config(path)


def version_matching_provenance(version, root=ROOT):
    config = _version_config(version, root)
    if not config or config.get('overlay_matching_inventory') is None:
        return None
    from overlay_matching import load_ledger, matching_provenance
    ledger = json.loads((root / 'config/progress' / version / 'build.json').read_text())
    overlay = load_ledger(config, root, ledger.get('overlay_matching'))
    canonical = json.dumps(overlay, sort_keys=True, separators=(',', ':')).encode()
    return dict(manifest=matching_provenance(config, root), compiler_ledger_sha256=hashlib.sha256(canonical).hexdigest())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ci', action='store_true')
    parser.add_argument('--version', default='SCUS_942.40_MAIN')
    parser.add_argument('--stage-report', type=Path)
    parser.add_argument('--functional-out', type=Path)
    args = parser.parse_args()
    config = json.loads((ROOT / 'config/bytematch.json').read_text())
    if args.version not in config['versions']:
        raise SystemExit('Version is not configured for this project')
    if args.functional_out:
        prepared = prepare(args.version)
        if prepared is None:
            raise SystemExit('A current verified version report is required for a functional list')
        args.functional_out.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(prepared / 'functional.json', args.functional_out)
        print('Wrote the verified version-specific functional C list; this is not a matching report.')
        return
    if args.stage_report:
        raw = args.stage_report.read_bytes()
        validate_version_report(args.version, json.loads(raw))
        out = ROOT / 'config/progress' / args.version
        out.mkdir(parents=True, exist_ok=True)
        (out / 'report.json').write_bytes(raw)
        provenance = dict(report_sha256=hashlib.sha256(raw).hexdigest(), source_digest=source_digest(),
                          origin='objdiff report supplied from a local matching build')
        if scoped := version_scope_provenance(args.version):
            provenance['overlay_scopes'] = scoped
        if matching := version_matching_provenance(args.version):
            provenance['overlay_matching'] = matching
        (out / 'provenance.json').write_text(json.dumps(provenance, indent=2) + '\n', newline='\n')
    out = prepare(args.version)
    ready = out is not None
    message = f'ByteMatch artifact ready: {out}' if ready else 'ByteMatch: waiting for a genuine PS1 objdiff matching report; no progress artifact generated.'
    print(message)
    if args.ci:
        if os.environ.get('GITHUB_OUTPUT'):
            with open(os.environ['GITHUB_OUTPUT'], 'a', encoding='utf-8') as f:
                f.write(f'ready={str(ready).lower()}\n')
        if os.environ.get('GITHUB_STEP_SUMMARY'):
            with open(os.environ['GITHUB_STEP_SUMMARY'], 'a', encoding='utf-8') as f:
                f.write(message + '\n')


if __name__ == '__main__':
    main()
