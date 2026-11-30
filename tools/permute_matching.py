"""Bounded, local decomp-permuter suggestions; never promotes matching progress.

Linux/WSL only. Bootstrap is explicit; search imports a pinned ignored checkout.
The heuristic score is advisory. Every compiled candidate also passes the normal
pinned PS1 link/extraction/rodata pipeline and gets a separate raw-byte result.
"""
from pathlib import Path, PurePosixPath
import argparse
import hashlib
import importlib
import json
import math
import os
import shlex
import shutil
import signal
import statistics
import subprocess
import sys
import time
import urllib.request
import uuid
import zipfile

ROOT = next(p for p in Path(__file__).resolve().parents
            if (p / 'config/ps1_matching.json').is_file())
UPSTREAM_URL = 'https://github.com/simonlindholm/decomp-permuter.git'
UPSTREAM_COMMIT = '860b6d95b5350c2677c89b0c195c7bf3bb6bad0b'
TOML_WHEEL = 'toml-0.10.2-py2.py3-none-any.whl'
TOML_URL = ('https://files.pythonhosted.org/packages/44/6f/'
            '7120676b6d73228c96e17f1f794d8ab046fc910d781c8d151120c3f1569e/' + TOML_WHEEL)
TOML_SHA256 = '806143ae5bfb6a3c6e736a764057db0e6a0e05e338b5630894a5f779cabb4f9b'
COMPILERS = ('gcc-2.7.2-cdk', 'gcc-2.7.2-psx')
# No padding, fabricated accesses, external/prototype mutations or asm passes.
# Even these ordinary C transformations are NOT certified alias/overflow safe.
PASSES = frozenset({'perm_temp_for_expr', 'perm_expand_expr', 'perm_reorder_decls',
                    'perm_cast_simple', 'perm_randomize_internal_type',
                    'perm_split_assignment', 'perm_struct_ref',
                    'perm_compound_assignment', 'perm_remove_var'})


def digest(data):
    return hashlib.sha256(data).hexdigest()


def write_json(path, value):
    path = Path(path)
    temporary = path.with_name(path.name + '.' + str(os.getpid()) + '.tmp')
    temporary.write_text(json.dumps(value, indent=2) + '\n')
    temporary.replace(path)


def local_path(root, argument):
    root = Path(root).resolve()
    path = Path(argument)
    path = (root / path).resolve() if not path.is_absolute() else path.resolve()
    if not path.is_relative_to(root / 'local') or path == root / 'local':
        raise ValueError('Tool/output paths must stay inside this workspace local/')
    return path


def bounded_int(low, high):
    def parse(value):
        number = int(value)
        if not low <= number <= high:
            raise argparse.ArgumentTypeError(f'Expected {low}..{high}')
        return number
    return parse


def bounded_seconds(value):
    result = float(value)
    if not math.isfinite(result) or not 1 <= result <= 3600:
        raise argparse.ArgumentTypeError('Seconds must be finite, 1..3600')
    return result


def command(args, **kwargs):
    return subprocess.run(args, check=True, text=True, capture_output=True, timeout=90, **kwargs).stdout.strip()


def verify_checkout(tool_dir):
    checkout = Path(tool_dir) / 'upstream'
    if command(['git', '-C', str(checkout), 'rev-parse', 'HEAD']) != UPSTREAM_COMMIT:
        raise ValueError('Unexpected decomp-permuter commit; run explicit bootstrap')
    if command(['git', '-C', str(checkout), 'status', '--porcelain', '--untracked-files=no']):
        raise ValueError('Pinned decomp-permuter tracked files were modified')
    return checkout


def install_wheel(wheel, destination):
    """Install only the small pinned pure-Python package into ignored storage."""
    wheel, destination = Path(wheel), Path(destination)
    if digest(wheel.read_bytes()) != TOML_SHA256:
        raise ValueError('Pinned toml wheel fingerprint mismatch')
    files = {}
    with zipfile.ZipFile(wheel) as archive:
        for member in archive.infolist():
            name = PurePosixPath(member.filename)
            if (name.is_absolute() or '..' in name.parts or '\\' in member.filename
                    or member.file_size > 1_000_000):
                raise ValueError('Unexpected wheel path/size')
            if member.is_dir() or not member.filename.startswith('toml/'):
                continue
            target = destination / name
            target.parent.mkdir(parents=True, exist_ok=True)
            raw = archive.read(member)
            target.write_bytes(raw)
            files[name.as_posix()] = digest(raw)
    if not files or 'toml/__init__.py' not in files:
        raise ValueError('Pinned wheel lacks toml package')
    return files


def bootstrap(root, tool_dir):
    started = time.monotonic()
    directory = local_path(root, tool_dir)
    directory.mkdir(parents=True, exist_ok=True)
    checkout = directory / 'upstream'
    if not checkout.exists():
        command(['git', 'init', str(checkout)])
        command(['git', '-C', str(checkout), 'remote', 'add', 'origin', UPSTREAM_URL])
        command(['git', '-C', str(checkout), 'fetch', '--depth', '1', 'origin', UPSTREAM_COMMIT])
        command(['git', '-C', str(checkout), 'checkout', '--detach', 'FETCH_HEAD'])
    verify_checkout(directory)
    wheel = directory / TOML_WHEEL
    if not wheel.exists():
        with urllib.request.urlopen(TOML_URL, timeout=30) as response:
            raw = response.read(1_000_001)
        if len(raw) > 1_000_000:
            raise ValueError('Dependency download too large')
        wheel.write_bytes(raw)
    files = install_wheel(wheel, directory / 'python-deps')
    result = dict(upstream_commit=UPSTREAM_COMMIT, upstream_url=UPSTREAM_URL,
                  toml_version='0.10.2', wheel_sha256=TOML_SHA256, files=files,
                  elapsed_seconds=time.monotonic() - started)
    write_json(directory / 'bootstrap.json', result)
    return result


def verify_dependencies(tool_dir):
    checkout = verify_checkout(tool_dir)
    manifest = json.loads((Path(tool_dir) / 'bootstrap.json').read_text())
    if (manifest['upstream_commit'] != UPSTREAM_COMMIT or manifest['wheel_sha256'] != TOML_SHA256
            or manifest.get('toml_version') != '0.10.2'
            or not isinstance(manifest.get('files'), dict)
            or 'toml/__init__.py' not in manifest['files']):
        raise ValueError('Unexpected bootstrap manifest')
    for name, expected in manifest['files'].items():
        path = Path(tool_dir) / 'python-deps' / name
        if not path.resolve().is_relative_to((Path(tool_dir) / 'python-deps').resolve()):
            raise ValueError('Invalid dependency manifest path')
        if digest(path.read_bytes()) != expected:
            raise ValueError('Local dependency files changed')
    return checkout


def import_tools(root):
    sys.path.insert(0, str(Path(root) / 'tools'))
    return importlib.import_module('probe_matching')


def export_inputs(args, root=ROOT):
    """Use shared reviewed selection/pinning/hash checks before making output."""
    started = time.monotonic()
    root = Path(root).resolve()
    tools = local_path(root, args.tool_dir)
    verify_dependencies(tools)
    probe = import_tools(root)
    forwarded = [args.name, '--build', args.build, '--compiler', args.compiler]
    for name in ['config', 'candidate', 'header', 'out']:
        value = getattr(args, name, None)
        if value is not None:
            forwarded += ['--' + name, str(value)]
    request = probe.prepare(probe.parser().parse_args(forwarded), root=root)
    pin = probe.verify_pinned_tools(root, [args.compiler])
    support_tools = {}
    for executable in ['cpp', 'mipsel-linux-gnu-ld', 'mipsel-linux-gnu-objdump']:
        path = shutil.which(executable)
        if path is None:
            raise ValueError('Required local tool is missing: ' + executable)
        support_tools[executable] = dict(path=path, version=command([path, '--version']).splitlines()[0])
    directory = probe.output_directory(root, args.name, args.out)
    from elf32 import write_text_elf
    header = directory / 'context.h'
    header.write_bytes(request['header_bytes'])
    (directory / 'input.c').write_text('#include "context.h"\n' + request['source_body'] + '\n')
    preprocessing = ['cpp', '-P', *['-D' + d for d in request['defines']], '-nostdinc',
                     '-I' + str(root / 'tools/ps1_compat'), '-I' + str(root / 'include'),
                     '-I' + str(request['header_path'].parent), str(directory / 'input.c'),
                     '-o', str(directory / 'base.c')]
    command(preprocessing, cwd=root)
    (directory / 'function.ld').write_text(request['script'])
    write_text_elf(directory / 'target.o', request['target'], request['target_address'], function=args.name)
    trial = request['trials'][0]
    snapshot = dict(root=str(root), directory=str(directory), tool_dir=str(tools),
                    function=args.name, build=args.build, address=request['target_address'],
                    target_sha256=digest(request['target']), target_size=len(request['target']),
                    original_exe_sha256=request['image']['sha256'], original_exe=str(request['executable']),
                    config_sha256=request['config_sha256'], manifest_sha256=request['manifest_sha256'],
                    compiler=args.compiler, compiler_flags=request['baseline'] + trial['compiler_extra_flags'],
                    assembler_flags=trial['assembler_flags'], assembler_version=request['assembler_version'],
                    rodata=request['rodata'], toolchain=pin,
                    support_tools=support_tools,
                    preprocessed_sha256=digest((directory / 'base.c').read_bytes()),
                    linker_sha256=digest(request['script'].encode()),
                    iterations=args.iterations, seconds=args.seconds, mutations=args.mutations, seed=args.seed,
                    step_timeout=min(args.seconds, 20), setup_seconds=time.monotonic() - started)
    write_json(directory / 'request.json', snapshot)
    # Optional stock-upstream export interface; the public run remains bounded.
    compile_line = 'exec ' + ' '.join(shlex.quote(v) for v in [sys.executable, str(Path(__file__).resolve()),
                    '_compile', str(directory / 'request.json')]) + ' "$@"\n'
    (directory / 'compile.sh').write_text('#!/bin/sh\n' + compile_line)
    (directory / 'settings.toml').write_text('func_name = ' + json.dumps(args.name) + '\ncompiler_type = "gcc"\n'
        'objdump_command = "mipsel-linux-gnu-objdump -drz -m mips:3000"\n')
    (directory / 'tmp').mkdir()
    return snapshot


def classify(score, code, rodata):
    raw_exact = code['exact'] and (rodata is None or rodata['exact'])
    return dict(heuristic_score=score, raw_exact=raw_exact,
                status='raw_exact_candidate' if raw_exact else
                'heuristic_zero_not_raw_match' if score == 0 else 'nonmatching_candidate')


def verify_snapshot_tools(snapshot):
    actual = import_tools(snapshot['root']).verify_pinned_tools(Path(snapshot['root']), [snapshot['compiler']])
    if actual != snapshot['toolchain']:
        raise ValueError('Pinned tool fingerprints changed after export')


def stop_owned_group(process):
    try:
        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass


class Pipeline:
    def __init__(self, snapshot, deadline=None, external=False):
        self.spec = snapshot
        self.root = Path(snapshot['root'])
        self.directory = Path(snapshot['directory'])
        self.probe = import_tools(self.root)
        from elf32 import function_bytes
        self.target = function_bytes(self.directory / 'target.o', snapshot['function'])
        if digest(self.target) != snapshot['target_sha256']:
            raise ValueError('Local target changed after export')
        self.deadline = deadline or time.monotonic() + snapshot['seconds']
        self.trial_root = self.directory / ('external-' + uuid.uuid4().hex if external else 'trials')
        self.compilations = 0
        self.last = None

    def stage(self, name, args, folder, input_path=None):
        remaining = self.deadline - time.monotonic()
        if remaining <= 0:
            raise TimeoutError('Search wall-time limit')
        started = time.monotonic()
        with (folder / (name + '.log')).open('wb') as log:
            source = Path(input_path).open('rb') if input_path else None
            try:
                subprocess.run(args, cwd=self.root, stdin=source, stdout=log, stderr=subprocess.STDOUT,
                               check=True, timeout=min(self.spec['step_timeout'], remaining))
            finally:
                if source is not None:
                    source.close()
        return time.monotonic() - started

    def compile(self, source, show_errors=False):
        """Duck-typed upstream Compiler API; one persistent Python process."""
        from elf32 import write_text_elf
        number = self.compilations
        self.compilations += 1
        folder = self.trial_root / f'{number:05d}'
        folder.mkdir(parents=True)
        source_path, assembly, obj, elf = [folder / ('candidate.' + x) for x in ['c', 's', 'o', 'elf']]
        source_path.write_text(source)
        started = time.monotonic()
        record = dict(trial=number, source_sha256=digest(source.encode()), status='failed', timings={})
        self.last = record
        stage = 'compile'
        try:
            # Input is already preprocessed and emitted by the pinned AST parser.
            record['timings'][stage] = self.stage(stage, [str(self.root / 'local/toolchain' /
                    self.spec['compiler'] / 'cc1'), *self.spec['compiler_flags'], str(source_path),
                    '-o', str(assembly)], folder)
            stage = 'assemble'
            record['timings'][stage] = self.stage(stage, [sys.executable, str(self.root / 'tools/maspsx_adapter.py'),
                    '--aspsx-version=' + self.spec['assembler_version'], '--run-assembler',
                    *self.spec['assembler_flags'], '-o', str(obj)], folder, assembly)
            stage = 'link'
            record['timings'][stage] = self.stage(stage, ['mipsel-linux-gnu-ld', '-T',
                    str(self.directory / 'function.ld'), '-e', self.spec['function'], '-o', str(elf), str(obj)], folder)
            stage = 'extract'
            raw, sections = self.probe.inspect_artifact(elf, self.spec['function'], self.spec['address'])
            record['code'] = self.probe.compare_words(self.target, raw)
            stage = 'rodata'
            record['rodata'] = self.probe.rodata_status({'rodata': self.spec['rodata']} if self.spec['rodata'] else {}, sections)
            # Metadata-only function container; raw compiler instructions are unchanged.
            scoring = folder / 'scoring.o'
            write_text_elf(scoring, raw, self.spec['address'], function=self.spec['function'])
            record['status'] = 'compiled'
            record['artifact'] = str(elf.relative_to(self.directory))
            record['scoring_object'] = str(scoring.relative_to(self.directory))
            return str(scoring)
        except (OSError, ValueError, subprocess.CalledProcessError, subprocess.TimeoutExpired, TimeoutError) as exc:
            record.update(stage=stage, error=str(exc), raw_exact=False)
            return None
        finally:
            record['compile_elapsed_seconds'] = time.monotonic() - started
            write_json(folder / 'compile.json', record)


def worker(snapshot):
    tools = Path(snapshot['tool_dir'])
    sys.path[:0] = [str(tools / 'python-deps'), str(tools / 'upstream')]
    from src.candidate import Candidate
    from src.helpers import get_default_randomization_weights
    from src.perm.perm import EvalState
    from src.scorer import Scorer
    verify_snapshot_tools(snapshot)
    started = time.monotonic()
    directory = Path(snapshot['directory'])
    pipeline = Pipeline(snapshot, started + snapshot['seconds'])
    scorer = Scorer(str(directory / 'target.o'), stack_differences=True, algorithm='difflib',
                    debug_mode=False, ign_branch_targets=False,
                    objdump_command='mipsel-linux-gnu-objdump -drz -m mips:3000')
    weights = {name: value if name in PASSES else 0 for name, value in get_default_randomization_weights('gcc').items()}
    source = (directory / 'base.c').read_text()
    if digest(source.encode()) != snapshot['preprocessed_sha256']:
        raise ValueError('Exported source changed')
    report = dict(schema_version=1, mode='local-suggestions-only', automatic_promotion=False,
                  function=snapshot['function'], compiler=snapshot['compiler'], build=snapshot['build'],
                  upstream_commit=UPSTREAM_COMMIT, randomization_passes=sorted(PASSES),
                  target_sha256=snapshot['target_sha256'], original_exe_sha256=snapshot['original_exe_sha256'],
                  limits={key: snapshot[key] for key in ['iterations', 'seconds', 'mutations', 'seed']},
                  setup_seconds=snapshot['setup_seconds'], trials=[])
    cache = {}
    for index in range(snapshot['iterations'] + 1):
        if time.monotonic() >= pipeline.deadline:
            break
        generated = source
        generation_start = time.monotonic()
        try:
            if index:
                candidate = Candidate.from_source(source, EvalState(), snapshot['function'], weights,
                                                  rng_seed=snapshot['seed'] + index - 1)
                for _ in range(snapshot['mutations']):
                    candidate.randomize_ast()
                generated = candidate.get_source()
            source_hash = digest(generated.encode())
            generation_seconds = time.monotonic() - generation_start
            if source_hash in cache:
                row = dict(index=index, seed=snapshot['seed'] + index - 1,
                           status='duplicate_source', duplicate_of=cache[source_hash], source_sha256=source_hash)
            else:
                obj = pipeline.compile(generated)
                row = dict(pipeline.last, index=index, seed=None if index == 0 else snapshot['seed'] + index - 1,
                           generation_seconds=generation_seconds)
                if obj:
                    score_start = time.monotonic()
                    score, normalized_hash = scorer.score(obj)
                    row.update(classify(score, row['code'], row['rodata']))
                    row.update(normalized_instruction_sha256=normalized_hash,
                               score_seconds=time.monotonic() - score_start)
                cache[source_hash] = index
        except (ValueError, TypeError, AssertionError) as exc:
            row = dict(index=index, status='generation_failed', error=str(exc))
        report['trials'].append(row)
        report['iterations_completed'] = index
        report['compilations'] = pipeline.compilations
        report['elapsed_seconds'] = time.monotonic() - started
        report['complete'] = False
        write_json(directory / 'results.json', report)
    report.update(complete=True, elapsed_seconds=time.monotonic() - started,
                  stop_reason='iteration_limit' if report.get('iterations_completed') == snapshot['iterations'] else 'wall_time_limit')
    valid = [r for r in report['trials'] if 'heuristic_score' in r]
    report['raw_exact_candidates'] = sum(r['raw_exact'] for r in valid)
    report['raw_exact_baseline'] = bool(valid and valid[0]['index'] == 0 and valid[0]['raw_exact'])
    # Report a metric, never select a source for integration on its basis.
    report['minimum_heuristic_score'] = min((r['heuristic_score'] for r in valid), default=None)
    compile_times = [r['compile_elapsed_seconds'] for r in report['trials'] if 'compile_elapsed_seconds' in r]
    report['median_compile_seconds'] = statistics.median(compile_times) if compile_times else None
    write_json(directory / 'results.json', report)
    return report


def supervise(snapshot):
    directory = Path(snapshot['directory'])
    environment = dict(os.environ, TMPDIR=str(directory / 'tmp'), PYTHONDONTWRITEBYTECODE='1',
                       PYTHONHASHSEED='0')
    with (directory / 'worker.log').open('wb') as log:
        process = subprocess.Popen([sys.executable, str(Path(__file__).resolve()), '_worker',
                                    str(directory / 'request.json')], cwd=snapshot['root'], env=environment,
                                   stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
        try:
            status = process.wait(timeout=snapshot['seconds'] + 3)
        except subprocess.TimeoutExpired:
            stop_owned_group(process)
            process.wait()
            path = directory / 'results.json'
            report = json.loads(path.read_text()) if path.exists() else {'trials': []}
            report.update(complete=False, stop_reason='hard_wall_time_limit', automatic_promotion=False)
            write_json(path, report)
            return report
        except BaseException:
            stop_owned_group(process)
            process.wait()
            raise
        finally:
            # A timed-out assembler may have a descendant after its direct
            # parent was reaped; the dedicated job group belongs to this run.
            stop_owned_group(process)
    if status:
        raise ValueError('Permuter worker failed; inspect ' + str(directory / 'worker.log'))
    return json.loads((directory / 'results.json').read_text())


def parser():
    cli = argparse.ArgumentParser(description=__doc__)
    sub = cli.add_subparsers(dest='mode', required=True)
    for mode in ['bootstrap', 'export', 'run']:
        child = sub.add_parser(mode)
        child.add_argument('--tool-dir', type=Path, default=Path('local/toolchain/decomp-permuter'))
        if mode == 'bootstrap':
            continue
        child.add_argument('name')
        child.add_argument('--compiler', choices=COMPILERS, default=COMPILERS[0])
        child.add_argument('--build', choices=['retail-1.0', 'retail-1.1', 'prototype-1998-11-11'], default='retail-1.0')
        for flag in ['candidate', 'header', 'config']:
            child.add_argument('--' + flag, type=Path)
        child.add_argument('--out', help='Fresh run name under ignored local/probes')
        child.add_argument('--iterations', type=bounded_int(1, 10000), default=100)
        child.add_argument('--seconds', type=bounded_seconds, default=60)
        child.add_argument('--mutations', type=bounded_int(1, 8), default=3)
        child.add_argument('--seed', type=bounded_int(0, 2**63 - 10001), default=1)
    return cli


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if argv and argv[0] in ['_worker', '_compile']:
        snapshot = json.loads(Path(argv[1]).read_text())
        if argv[0] == '_worker':
            import_tools(snapshot['root'])
            worker(snapshot)
            return 0
        if len(argv) != 5 or argv[3] != '-o':
            raise ValueError('Expected compiler input.c -o output.o')
        directory = Path(snapshot['directory']).resolve()
        source, output = Path(argv[2]).resolve(), Path(argv[4]).resolve()
        if not source.is_relative_to(directory) or not output.is_relative_to(directory):
            raise ValueError('Compiler export only accepts files inside its ignored run directory')
        verify_snapshot_tools(snapshot)
        pipeline = Pipeline(snapshot, external=True)
        path = pipeline.compile(source.read_text())
        if path is None:
            return 1
        output.write_bytes(Path(path).read_bytes())
        return 0
    cli = parser()
    args = cli.parse_args(argv)
    if not sys.platform.startswith('linux'):
        cli.error('Use Linux/WSL; dependencies and all trials stay in ignored local storage')
    try:
        if args.mode == 'bootstrap':
            print(json.dumps(bootstrap(ROOT, args.tool_dir), indent=2))
        else:
            snapshot = export_inputs(args)
            if args.mode == 'export':
                print('Exported verified inputs: ' + snapshot['directory'])
            else:
                report = supervise(snapshot)
                print(json.dumps({key: report.get(key) for key in ['function', 'iterations_completed',
                      'compilations', 'elapsed_seconds', 'raw_exact_candidates', 'raw_exact_baseline',
                      'minimum_heuristic_score', 'stop_reason']}, indent=2))
                print('Review-only results: ' + snapshot['directory'] + '/results.json')
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        cli.error(str(exc))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
