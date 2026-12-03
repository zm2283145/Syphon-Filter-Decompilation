"""Build reuse must preserve byte validation and clean verification."""
import copy
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import matching
from elf32 import write_text_elf
from matching_cache import cache_key, remember, reusable


def inputs():
    return dict(name='Example', preprocessed=b'int Example(void) { return 1; }',
                script='SECTIONS { .text 0x80010000 : { *(.text) } }',
                compiler='gcc-2.7.2-cdk', compiler_flags=['-O2'],
                assembler_version='2.77', assembler_flags=[],
                tools={'compilers': {'gcc-2.7.2-cdk': 'a'*64, 'gcc-2.7.2-psx': 'b'*64},
                       'maspsx': {'maspsx.py': 'c'*64}, 'mipsel-linux-gnu-as': 'd'*64,
                       'mipsel-linux-gnu-ld': 'e'*64, 'python': 'f'*64, 'worker': '0'*64})


@pytest.mark.parametrize('field,value', [
    ('name', 'Other'), ('preprocessed', b'int Example(void) { return 2; }'),
    ('script', 'new callee, data, address or GP binding'),
    ('compiler', 'gcc-2.7.2-psx'), ('compiler_flags', ['-O2', '-mmips-as']),
    ('assembler_version', '2.78'), ('assembler_flags', ['--expand-div']),
])
def test_semantic_build_inputs_invalidate_key(field, value):
    before = inputs()
    after = copy.deepcopy(before)
    after[field] = value
    assert cache_key(**before) != cache_key(**after)


@pytest.mark.parametrize('tool', ['maspsx', 'mipsel-linux-gnu-as', 'mipsel-linux-gnu-ld', 'python', 'worker'])
def test_tool_implementation_changes_invalidate_key(tool):
    before = inputs()
    after = copy.deepcopy(before)
    after['tools'][tool] = 'changed actual tool content'
    assert cache_key(**before) != cache_key(**after)


def test_selected_compiler_binary_change_invalidates_key():
    before = inputs()
    after = copy.deepcopy(before)
    after['tools']['compilers'][before['compiler']] = 'changed cc1'
    assert cache_key(**before) != cache_key(**after)


def test_cache_rejects_missing_stale_corrupt_and_forged_status(tmp_path):
    key = cache_key(**inputs())
    assert not reusable(tmp_path, key)
    write_text_elf(tmp_path / 'function.elf', b'authored fixture', 0x80010000, 'Example')
    remember(tmp_path, key)
    assert reusable(tmp_path, key)
    assert not reusable(tmp_path, 'wrong key')
    (tmp_path / 'function.elf').write_bytes(b'corrupt artifact')
    assert not reusable(tmp_path, key)
    (tmp_path / 'cache.json').write_text('{not json')
    assert not reusable(tmp_path, key)
    (tmp_path / 'cache.json').write_text(json.dumps(dict(schema=1, key=key, elf_sha256='0'*64, exact=True)))
    assert not reusable(tmp_path, key)


def test_warm_worker_skips_compiler_but_revalidates_current_target_and_clean_mode(tmp_path, monkeypatch):
    (tmp_path / 'config').mkdir()
    (tmp_path / 'config/matching_toolchain.json').write_text(json.dumps(dict(gcc=dict(version='gcc-2.7.2-cdk'))))
    build = tmp_path / 'local/build/ps1'
    monkeypatch.setattr(matching, 'ROOT', tmp_path)
    monkeypatch.setattr(matching, 'BUILD', build)
    body = {'value': 'int Example(void) { return 1; }'}
    monkeypatch.setattr(matching, 'source_bodies', lambda: {'Example': ('src/recovered/example.c', body['value'])})
    monkeypatch.setattr(matching, 'source_digest', lambda: 'fixture-source')
    monkeypatch.setattr(matching, 'tool_fingerprints', lambda *args: inputs()['tools'])
    code = b'authored fixture'
    config = dict(compiler='gcc-2.7.2-cdk', compiler_flags=['-O2'], assembler_version='2.77',
                  version='Fixture', text_start='0x80010000', text_end_exclusive='0x80011000',
                  functions=[dict(name='Example', address='0x80010000', size=len(code), target_sha256=matching.sha(code))])
    commands = []
    def run(command, **kwargs):
        commands.append(command)
        output = tmp_path / command[command.index('-o')+1]
        if command[0] == 'cpp':
            output.write_bytes((tmp_path / command[-3]).read_bytes())
        elif command[0] == 'mipsel-linux-gnu-ld':
            write_text_elf(output, code, 0x80010000, 'Example')
        else:
            output.write_bytes(b'authored intermediate')
    monkeypatch.setattr(matching.subprocess, 'run', run)
    initial = matching.compile_slots(config)
    assert len(commands) == 4  # cpp, cc1, assembler, linker
    commands.clear()
    assert matching.compile_slots(config) == initial
    # A hit skips compile+assemble but always relinks with the current script.
    assert [c[0] for c in commands] == ['cpp', 'mipsel-linux-gnu-ld']
    # A new unrelated binding is a link input only: no recompilation.
    config['external_functions'] = [dict(name='Unrelated', address='0x80010800')]
    commands.clear()
    assert matching.compile_slots(config) == initial
    assert [c[0] for c in commands] == ['cpp', 'mipsel-linux-gnu-ld']
    # A cache hit cannot preserve an old exact=true claim after target changes.
    config['functions'][0]['target_sha256'] = '0'*64
    commands.clear()
    assert not matching.compile_slots(config)['functions'][0]['exact']
    assert len(commands) == 2
    commands.clear()
    matching.compile_slots(config, use_cache=False)
    assert len(commands) == 4
    body['value'] = 'int Example(void) { return 2; }'
    commands.clear()
    matching.compile_slots(config)
    assert len(commands) == 4
    (matching.build_directory(config) / 'Example/function.elf').write_bytes(b'corrupt artifact')
    commands.clear()
    matching.compile_slots(config)
    assert len(commands) == 2  # the ELF is always relinked from the object
    (matching.build_directory(config) / 'Example/function.o').write_bytes(b'corrupt artifact')
    commands.clear()
    matching.compile_slots(config)
    assert len(commands) == 4


def test_verify_dispatches_forced_fresh_worker(monkeypatch):
    # Use current real metadata to reach verification without compiling tools.
    monkeypatch.setattr(sys, 'argv', ['matching.py', '--verify'])
    monkeypatch.setattr(matching, 'bootstrap', lambda: None)
    class ReachedWorker(Exception):
        pass
    def worker(command):
        assert '--compile-only' in command and '--no-cache' in command
        raise ReachedWorker
    monkeypatch.setattr(matching, 'linux_run', worker)
    with pytest.raises(ReachedWorker):
        matching.main()


def test_reviewed_extra_compiler_flags_only_apply_to_selected_function():
    config = dict(compiler_flags=['-O2', '-G8'])
    assert matching.compiler_flags_for(config, {}) == ['-O2', '-G8']
    assert matching.compiler_flags_for(config, dict(compiler_extra_flags=['-mmips-as'])) == ['-O2', '-G8', '-mmips-as']
    assert config['compiler_flags'] == ['-O2', '-G8']
    with pytest.raises(ValueError, match='Unsupported'):
        matching.compiler_flags_for(config, dict(compiler_extra_flags=['-O0']))
