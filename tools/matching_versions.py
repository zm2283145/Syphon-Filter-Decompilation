"""Rebuild every configured PS1 version using shared C and isolated artifacts.

Game inputs must already exist locally. --verify needs no game inputs.
Outputs/logs are ignored; only the ordinary matching metadata is staged.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import json
from pathlib import Path
import subprocess
import sys

from bootstrap_matching import ROOT, bootstrap
from bytematch import source_digest
from matching import load_config


def requests(selected=None):
    registry = json.loads((ROOT / 'config/bytematch.json').read_text())
    # Regional builds are verified by regional/tools (regional/versions.json), not here.
    configured = [v for v in registry['versions'] if v in registry['matching_configs']]
    versions = configured if selected is None else selected
    if not versions or len(versions) != len(set(versions)) or set(versions) - set(configured):
        raise ValueError('Select unique configured versions')
    result = []
    for version in versions:
        config = registry['matching_configs'][version]
        if load_config(ROOT / config)['version'] != version:
            raise ValueError('Registry version differs from its matching configuration')
        executable = registry['input_executables'][version]
        path = (ROOT / executable).resolve()
        if not path.is_relative_to((ROOT / 'analysis').resolve()):
            raise ValueError('Default game input must stay inside ignored analysis/')
        result.append((version, config, executable))
    return result


def run_one(request, verify):
    version, config, executable = request
    log = ROOT / 'local/build/versions' / (version + '.log')
    log.parent.mkdir(parents=True, exist_ok=True)
    command = [sys.executable, 'tools/matching.py', '--config', config]
    command += ['--verify'] if verify else ['--exe', executable]
    with log.open('w', encoding='utf-8') as stream:
        result = subprocess.run(command, cwd=ROOT, stdout=stream, stderr=subprocess.STDOUT)
    return version, result.returncode, log


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', action='append', help='Repeat to select versions; defaults to all')
    parser.add_argument('--verify', action='store_true')
    parser.add_argument('--jobs', type=int, choices=range(1, 9), default=3)
    args = parser.parse_args()
    work = requests(args.version)
    if not args.verify:
        missing = [executable for _, _, executable in work if not (ROOT / executable).is_file()]
        if missing:
            raise SystemExit('Missing local inputs: ' + ', '.join(missing))
    # Install once before independent children read the same pinned tools.
    bootstrap()
    before = source_digest()
    failed = False
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(run_one, item, args.verify) for item in work]
        for future in as_completed(futures):
            version, status, log = future.result()
            failed |= status != 0
            print(f'{version}: {"FAILED" if status else "verified" if args.verify else "generated"}; {log.relative_to(ROOT)}', flush=True)
    if source_digest() != before:
        raise SystemExit('Source/configuration changed during multi-version build; regenerate all reports')
    raise SystemExit(1 if failed else 0)


if __name__ == '__main__':
    main()
