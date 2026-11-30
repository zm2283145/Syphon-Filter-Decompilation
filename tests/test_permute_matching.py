"""Synthetic-only adapter checks; never downloads or invokes real PS1 tools."""
from pathlib import Path
import hashlib
import importlib.util
import json
import signal
import subprocess
import sys
import time
import types
import zipfile

import pytest

HERE = Path(__file__).resolve().parent
ROOT = next(p for p in [HERE, *HERE.parents] if (p / 'config/ps1_matching.json').is_file())
TOOL = HERE / 'permute_matching.py'
if not TOOL.exists():
    TOOL = ROOT / 'tools/permute_matching.py'
spec = importlib.util.spec_from_file_location('permuter_adapter_tests', TOOL)
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)
sys.path.insert(0, str(ROOT / 'tools'))
from elf32 import write_text_elf, function_bytes
from probe_matching import compare_words


@pytest.mark.parametrize('arguments', [
    ['run', 'demo', '--iterations', '0'], ['run', 'demo', '--iterations', '10001'],
    ['run', 'demo', '--mutations', '0'], ['run', 'demo', '--mutations', '9'],
    ['run', 'demo', '--seconds', 'nan'], ['run', 'demo', '--seconds', 'inf'],
    ['run', 'demo', '--seconds', '0'], ['run', 'demo', '--seconds', '3601'],
    ['run', 'demo', '--seed', '-1'], ['run', 'demo', '--compiler', 'system-gcc'],
    ['run', 'demo', '--compiler-extra=-ffast-math'], ['run', 'demo', '--network'],
])
def test_cli_rejects_unbounded_or_unreviewed_requests(arguments):
    with pytest.raises(SystemExit):
        tool.parser().parse_args(arguments)


def test_cli_defaults_finite_local_and_no_bootstrap():
    args = tool.parser().parse_args(['run', 'demo'])
    assert args.iterations == 100 and args.seconds == 60 and args.mutations == 3
    assert args.mode == 'run'
    assert args.compiler == 'gcc-2.7.2-cdk'


@pytest.mark.parametrize('argument', ['src/generated', 'local/../src', '.', 'local'])
def test_tool_paths_fail_closed_outside_ignored_storage(tmp_path, argument):
    with pytest.raises(ValueError):
        tool.local_path(tmp_path, argument)


def test_tool_path_accepts_owned_local_storage(tmp_path):
    assert tool.local_path(tmp_path, 'local/toolchain/permuter') == tmp_path / 'local/toolchain/permuter'


def test_symlink_escape_is_rejected(tmp_path):
    (tmp_path / 'local').mkdir()
    try:
        (tmp_path / 'local/escape').symlink_to(tmp_path, target_is_directory=True)
    except OSError:
        pytest.skip('Host does not permit creating a directory symlink')
    with pytest.raises(ValueError):
        tool.local_path(tmp_path, 'local/escape/src')


def test_checkout_pin_and_dirty_source_fail_closed(monkeypatch, tmp_path):
    outputs = iter(['wrong-commit'])
    monkeypatch.setattr(tool, 'command', lambda *a, **kw: next(outputs))
    with pytest.raises(ValueError, match='commit'):
        tool.verify_checkout(tmp_path)
    outputs = iter([tool.UPSTREAM_COMMIT, ' M src/candidate.py'])
    with pytest.raises(ValueError, match='modified'):
        tool.verify_checkout(tmp_path)


def authored_wheel(tmp_path, monkeypatch, files):
    path = tmp_path / 'author-fixture.whl'
    with zipfile.ZipFile(path, 'w') as output:
        for name, text in files.items():
            output.writestr(name, text)
    monkeypatch.setattr(tool, 'TOML_SHA256', hashlib.sha256(path.read_bytes()).hexdigest())
    return path


def test_pure_python_dependency_install_stays_local(tmp_path, monkeypatch):
    wheel = authored_wheel(tmp_path, monkeypatch, {'toml/__init__.py': '# Authored test fixture\n'})
    manifest = tool.install_wheel(wheel, tmp_path / 'owned')
    assert set(manifest) == {'toml/__init__.py'}
    assert (tmp_path / 'owned/toml/__init__.py').read_text() == '# Authored test fixture\n'


@pytest.mark.parametrize('name', ['../outside.py', '/outside.py', 'toml/../../outside.py'])
def test_wheel_path_escape_rejected(tmp_path, monkeypatch, name):
    wheel = authored_wheel(tmp_path, monkeypatch, {name: '# authored fixture'})
    with pytest.raises(ValueError, match='path'):
        tool.install_wheel(wheel, tmp_path / 'owned')
    assert not (tmp_path / 'outside.py').exists()


def test_dependency_bad_hash_never_extracts(tmp_path):
    wheel = tmp_path / 'bad.whl'
    wheel.write_bytes(b'authored unrelated bytes')
    with pytest.raises(ValueError, match='fingerprint'):
        tool.install_wheel(wheel, tmp_path / 'owned')
    assert not (tmp_path / 'owned').exists()


@pytest.mark.parametrize('code_exact,rodata,expected', [
    (False, None, False), (True, None, True),
    (True, {'exact': False}, False), (False, {'exact': True}, False),
    (True, {'exact': True}, True),
])
def test_heuristic_zero_never_substitutes_for_raw_bytes(code_exact, rodata, expected):
    result = tool.classify(0, {'exact': code_exact}, rodata)
    assert result['raw_exact'] is expected
    assert result['status'] == ('raw_exact_candidate' if expected else 'heuristic_zero_not_raw_match')


def test_weight_profile_excludes_padding_signature_and_fake_accesses():
    assert not tool.PASSES & {'perm_pad_var_decl', 'perm_add_self_assignment',
                             'perm_duplicate_assignment', 'perm_randomize_function_type',
                             'perm_randomize_external_type', 'perm_remove_ast'}
    assert tool.PASSES


@pytest.fixture
def synthetic_pipeline(tmp_path, monkeypatch):
    directory = tmp_path / 'local/probes/synthetic'
    directory.mkdir(parents=True)
    # Independent authored little-endian MIPS fixture: jr ra; nop.
    raw = (0x03E00008).to_bytes(4, 'little') + bytes(4)
    write_text_elf(directory / 'target.o', raw, 0x80010000, function='demo')
    spec = dict(root=str(ROOT), directory=str(directory), function='demo', target_sha256=tool.digest(raw),
                seconds=10, step_timeout=2, compiler='gcc-2.7.2-cdk', compiler_flags=['-O2'],
                assembler_flags=[], assembler_version='2.77', address=0x80010000, rodata=None)
    fake = types.SimpleNamespace(inspect_artifact=lambda *a: (raw, []), compare_words=compare_words,
                                 rodata_status=lambda *a: None)
    monkeypatch.setattr(tool, 'import_tools', lambda root: fake)
    pipeline = tool.Pipeline(spec)
    calls = []
    monkeypatch.setattr(pipeline, 'stage', lambda name, args, folder, input_path=None:
                        calls.append((name, args, input_path)) or 0.01)
    return pipeline, calls, raw


def test_pipeline_uses_pinned_compile_assemble_link_without_rewriting(synthetic_pipeline):
    pipeline, calls, raw = synthetic_pipeline
    result = pipeline.compile('unsigned demo(void) { return 0; }')
    assert [c[0] for c in calls] == ['compile', 'assemble', 'link']
    assert '/gcc-2.7.2-cdk/cc1' in calls[0][1][0].replace('\\', '/')
    assert calls[1][1][1].replace('\\', '/').endswith('tools/maspsx_adapter.py')
    assert calls[1][2].name == 'candidate.s'
    assert calls[2][1][0] == 'mipsel-linux-gnu-ld'
    assert function_bytes(result, 'demo') == raw
    assert pipeline.last['code']['exact'] is True
    assert pipeline.last['source_sha256'] == tool.digest(b'unsigned demo(void) { return 0; }')


def test_pipeline_rejects_target_change(synthetic_pipeline):
    pipeline, calls, raw = synthetic_pipeline
    target = pipeline.directory / 'target.o'
    write_text_elf(target, raw + bytes(4), pipeline.spec['address'], function='demo')
    with pytest.raises(ValueError, match='target changed'):
        tool.Pipeline(pipeline.spec)


def test_pipeline_compile_failure_is_not_a_candidate(synthetic_pipeline, monkeypatch):
    pipeline, calls, raw = synthetic_pipeline
    def fail(*a, **kw):
        raise subprocess.CalledProcessError(1, 'authored fake compiler')
    monkeypatch.setattr(pipeline, 'stage', fail)
    assert pipeline.compile('unsigned demo(void) { return 0; }') is None
    assert pipeline.last['status'] == 'failed' and pipeline.last['stage'] == 'compile'
    assert not pipeline.last['raw_exact']


def test_pipeline_unexpected_rodata_fails_closed(synthetic_pipeline, monkeypatch):
    pipeline, calls, raw = synthetic_pipeline
    def fail(*args):
        raise ValueError('Unexpected synthetic read-only data')
    monkeypatch.setattr(pipeline.probe, 'rodata_status', fail)
    assert pipeline.compile('unsigned demo(void) { return 0; }') is None
    assert pipeline.last['stage'] == 'rodata' and not pipeline.last['raw_exact']


def test_stateless_export_compiles_do_not_collide(synthetic_pipeline):
    pipeline, calls, raw = synthetic_pipeline
    first = tool.Pipeline(pipeline.spec, external=True)
    second = tool.Pipeline(pipeline.spec, external=True)
    assert first.trial_root != second.trial_root


def test_export_original_validation_precedes_outputs(tmp_path, monkeypatch):
    root = tmp_path
    (root / 'local').mkdir()
    monkeypatch.setattr(tool, 'verify_dependencies', lambda _: None)
    class Probe:
        def parser(self):
            return types.SimpleNamespace(parse_args=lambda argv: argv)
        def prepare(self, args, root):
            raise ValueError('Synthetic original checksum mismatch')
        def output_directory(self, *a):
            pytest.fail('Must not make output before original verification')
    monkeypatch.setattr(tool, 'import_tools', lambda _: Probe())
    args = tool.parser().parse_args(['export', 'demo'])
    with pytest.raises(ValueError, match='checksum'):
        tool.export_inputs(args, root)
    assert list((root / 'local').iterdir()) == []


def test_supervisor_hard_limit_kills_only_owned_job_group(tmp_path, monkeypatch):
    monkeypatch.setattr(tool.signal, 'SIGKILL', 9, raising=False)
    directory = tmp_path / 'owned'
    directory.mkdir()
    spec = dict(directory=str(directory), root=str(tmp_path), seconds=1)
    owned = types.SimpleNamespace(pid=123456)
    waits = 0
    def wait(timeout=None):
        nonlocal waits
        waits += 1
        if timeout is not None:
            raise subprocess.TimeoutExpired('owned worker', timeout)
        return -9
    owned.wait = wait
    starts, kills = [], []
    monkeypatch.setattr(tool.subprocess, 'Popen', lambda *a, **kw: starts.append((a, kw)) or owned)
    monkeypatch.setattr(tool.os, 'killpg', lambda *args: kills.append(args), raising=False)
    result = tool.supervise(spec)
    assert starts[0][1]['start_new_session'] is True
    assert starts[0][1]['env']['TMPDIR'] == str(directory / 'tmp')
    assert kills and all(k == (123456, signal.SIGKILL) for k in kills)
    assert waits == 2 and result['stop_reason'] == 'hard_wall_time_limit'
    assert not result['automatic_promotion']


def test_public_search_never_bootstraps_implicitly(monkeypatch):
    monkeypatch.setattr(tool.sys, 'platform', 'linux')
    monkeypatch.setattr(tool, 'bootstrap', lambda *a: pytest.fail('Run must never install/download'))
    monkeypatch.setattr(tool, 'export_inputs', lambda *a: (_ for _ in ()).throw(ValueError('Run bootstrap explicitly')))
    with pytest.raises(SystemExit):
        tool.main(['run', 'demo'])


def test_changed_pinned_tools_fail_before_search(monkeypatch):
    probe = types.SimpleNamespace(verify_pinned_tools=lambda *a: {'compiler': 'changed'})
    monkeypatch.setattr(tool, 'import_tools', lambda root: probe)
    with pytest.raises(ValueError, match='fingerprints changed'):
        tool.verify_snapshot_tools(dict(root=str(ROOT), compiler='gcc-2.7.2-cdk',
                                        toolchain={'compiler': 'reviewed'}))


def test_finite_worker_and_zero_score_stays_review_only(tmp_path, monkeypatch):
    """Authored mock AST/compiler pipeline; no upstream or PS1 installation."""
    directory = tmp_path / 'owned'
    directory.mkdir()
    source = 'unsigned demo(void) { return 0; }'
    (directory / 'base.c').write_text(source)
    modules = {name: types.ModuleType(name) for name in
               ['src', 'src.candidate', 'src.helpers', 'src.perm', 'src.perm.perm', 'src.scorer']}
    modules['src'].__path__ = []
    modules['src.perm'].__path__ = []
    seen_weights = []
    class Candidate:
        @staticmethod
        def from_source(source, state, name, weights, rng_seed):
            seen_weights.append(weights)
            return types.SimpleNamespace(randomize_ast=lambda: None,
                get_source=lambda: f'unsigned demo(void) {{ return {rng_seed}; }}')
    modules['src.candidate'].Candidate = Candidate
    modules['src.helpers'].get_default_randomization_weights = lambda _: {
        'perm_temp_for_expr': 100, 'perm_pad_var_decl': 1}
    modules['src.perm.perm'].EvalState = type('EvalState', (), {})
    modules['src.scorer'].Scorer = lambda *a, **kw: types.SimpleNamespace(score=lambda obj: (0, 'normalized'))
    for name, module in modules.items():
        monkeypatch.setitem(sys.modules, name, module)
    class Pipeline:
        def __init__(self, spec, deadline):
            self.deadline = deadline
            self.compilations = 0
        def compile(self, source):
            self.compilations += 1
            self.last = dict(status='compiled', source_sha256=tool.digest(source.encode()),
                             code={'exact': False}, rodata=None, compile_elapsed_seconds=0.001)
            return 'synthetic-object'
    monkeypatch.setattr(tool, 'Pipeline', Pipeline)
    monkeypatch.setattr(tool, 'verify_snapshot_tools', lambda _: None)
    result = tool.worker(dict(directory=str(directory), root=str(ROOT), tool_dir=str(tmp_path),
                             function='demo', compiler='gcc-2.7.2-cdk', build='retail-1.0',
                             seconds=10, iterations=3, mutations=1, seed=123,
                             setup_seconds=0, preprocessed_sha256=tool.digest(source.encode()),
                             target_sha256='synthetic', original_exe_sha256='synthetic'))
    assert result['complete'] and result['stop_reason'] == 'iteration_limit'
    assert result['iterations_completed'] == 3 and result['compilations'] == 4
    assert not result['automatic_promotion'] and result['raw_exact_candidates'] == 0
    assert all(row['status'] == 'heuristic_zero_not_raw_match' for row in result['trials'])
    assert all(weights['perm_pad_var_decl'] == 0 for weights in seen_weights)
