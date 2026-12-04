"""Host library cache invalidation, integrity and loaded-library isolation."""
from pathlib import Path
import os
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from host_build_cache import LibraryCache, input_key
from build_host import run_msvc_link, write_generated


def example(root):
    for directory in ['include/sf', 'tools/host_compat', 'src/recovered']:
        (root / directory).mkdir(parents=True)
    files = {'include/sf/recovered.h': 'typedef int Fixture;\n',
             'tools/host_compat/stdlib.h': 'void abort(void);\n',
             'tools/build_host.py': 'authored builder', 'tools/host_build_cache.py': 'authored cache',
             'src/recovered/example.c': 'int Example(void) { return 0; }',
             'compiler': 'authored compiler fixture', 'backend': 'authored backend fixture'}
    for name, text in files.items():
        (root / name).write_text(text)
    return dict(root=root, sources=['src/recovered/example.c'], defines=['PROFILE_A'],
                tool_files=[root / 'compiler', root / 'backend'], options=['-O2'], environment={})


@pytest.mark.parametrize('file', ['src/recovered/example.c', 'include/sf/recovered.h',
                                  'tools/host_compat/stdlib.h', 'tools/build_host.py',
                                  'tools/host_build_cache.py', 'compiler', 'backend'])
def test_every_compilation_input_change_invalidates_library(tmp_path, file):
    args = example(tmp_path)
    old = input_key(**args)
    (tmp_path / file).write_text('changed input')
    assert input_key(**args) != old


@pytest.mark.parametrize('change', [dict(defines=['PROFILE_B']), dict(options=['-O0']),
                                  dict(environment={'CL': '/DCHANGED'}), dict(environment={'CPATH': 'other headers'})])
def test_profiles_flags_and_implicit_compiler_environment_are_separate(tmp_path, change):
    args = example(tmp_path)
    before = input_key(**args)
    assert input_key(**dict(args, **change)) != before


def test_corrupt_library_is_not_reused_and_fresh_output_never_overwrites_cached_path(tmp_path):
    cache = LibraryCache(tmp_path, 'a'*64, 'library.so')
    assert not cache.reusable()
    with cache.locked():
        cache.target.write_bytes(b'authored library fixture')
        cache.remember()
    assert cache.reusable()
    forced = LibraryCache(tmp_path, 'a'*64, 'library.so', use_cache=False)
    assert forced.target != cache.target and not forced.reusable()
    assert LibraryCache(tmp_path, 'b'*64, 'library.so').target != cache.target
    cache.target.write_bytes(b'corrupt library')
    assert not cache.reusable()
    (cache.directory / 'build-cache.json').write_text('[]')
    assert not cache.reusable()


def test_dynamic_predefined_macros_disable_reuse(tmp_path):
    args = example(tmp_path)
    (tmp_path / 'src/recovered/example.c').write_text('const char *stamp=__TIME__;')
    assert input_key(**args) != input_key(**args)


def test_relative_transitive_address_headers_invalidate_library(tmp_path):
    args = example(tmp_path)
    (tmp_path / 'src/xport').mkdir()
    header = tmp_path / 'src/xport/recovered_addresses.h'
    header.write_text('#define ADDRESS 1\n')
    (tmp_path / 'tools/host_compat/game_draft.h').write_text('#include "../../src/xport/recovered_addresses.h"\n')
    before = input_key(**args)
    header.write_text('#define ADDRESS 2\n')
    assert input_key(**args) != before


def test_new_quote_include_shadow_is_detected(tmp_path):
    args = example(tmp_path)
    (tmp_path / 'src/recovered/example.c').write_text('#include "selected.h"\n')
    (tmp_path / 'include/selected.h').write_text('#define VALUE 1\n')
    before = input_key(**args)
    (tmp_path / 'src/recovered/selected.h').write_text('#define VALUE 2\n')
    assert input_key(**args) != before


def test_non_header_suffix_include_is_an_input(tmp_path):
    args = example(tmp_path)
    included = tmp_path / 'src/recovered/constants.inc'
    included.write_text('#define VALUE 1\n')
    (tmp_path / 'src/recovered/example.c').write_text('#include "constants.inc"\n')
    before = input_key(**args)
    included.write_text('#define VALUE 2\n')
    assert input_key(**args) != before


def test_private_builds_can_supply_their_actual_include_search_order(tmp_path):
    args = example(tmp_path)
    private = tmp_path / 'private'
    private.mkdir()
    header = private / 'selected.h'
    header.write_text('#define VALUE 1\n')
    (tmp_path / 'src/recovered/example.c').write_text('#include <selected.h>\n')
    args['include_dirs'] = [private, tmp_path/'include', tmp_path/'tools/host_compat']
    before = input_key(**args)
    header.write_text('#define VALUE 2\n')
    assert input_key(**args) != before


@pytest.mark.parametrize('directive', [
    '/* prefix comment */ #include "local.inc"',
    '# /* directive comment */ include /* header comment */ "local.inc"',
    '#inc\\\nlude "local.inc"',
    '%:include "local.inc"',
    '??=include "local.inc"',
])
def test_alternative_include_spellings_cannot_hide_header_changes(tmp_path, directive):
    args = example(tmp_path)
    (tmp_path / 'src/recovered/example.c').write_text(directive+'\nint Example(void){return VALUE;}\n')
    header = tmp_path / 'src/recovered/local.inc'
    header.write_text('#define VALUE 1\n')
    before = input_key(**args)
    header.write_text('#define VALUE 2\n')
    assert input_key(**args) != before


def test_comment_markers_inside_string_do_not_hide_a_later_include(tmp_path):
    args = example(tmp_path)
    (tmp_path / 'src/recovered/example.c').write_text(
        'const char *text="/* literal */ // literal";\n#include "local.inc"\n')
    header = tmp_path / 'src/recovered/local.inc'
    header.write_text('#define VALUE 1\n')
    before = input_key(**args)
    assert input_key(**args) == before
    header.write_text('#define VALUE 2\n')
    assert input_key(**args) != before


def test_bom_or_non_ascii_include_spelling_disables_reuse(tmp_path):
    args = example(tmp_path)
    (tmp_path / 'src/recovered/example.c').write_bytes(b'\xef\xbb\xbf#include "local.inc"\n')
    (tmp_path / 'src/recovered/local.inc').write_text('#define VALUE 1\n')
    assert input_key(**args) != input_key(**args)


@pytest.mark.skipif(os.name == 'nt', reason='GCC implicit include search environment')
def test_empty_cpath_search_component_disables_reuse(tmp_path):
    args = example(tmp_path)
    args['environment'] = {'CPATH': os.pathsep+'fallback'}
    assert input_key(**args) != input_key(**args)


@pytest.mark.skipif(os.name != 'nt', reason='MSVC quote-include stack search')
def test_quote_include_tracks_ancestor_source_directory_before_fallback(tmp_path):
    args = example(tmp_path)
    source_dir = tmp_path / 'src/recovered'
    (source_dir / 'sub').mkdir()
    (source_dir / 'example.c').write_text('#include "sub/outer.h"\n')
    (source_dir / 'sub/outer.h').write_text('#include "pick.inc"\n')
    (tmp_path / 'include/pick.inc').write_text('#define VALUE 0\n')
    selected = source_dir / 'pick.inc'
    selected.write_text('#define VALUE 1\n')
    before = input_key(**args)
    assert input_key(**args) == before
    selected.write_text('#define VALUE 2\n')
    assert input_key(**args) != before


def test_lock_is_released_when_build_raises(tmp_path):
    cache = LibraryCache(tmp_path, 'a'*64, 'library.so')
    with pytest.raises(RuntimeError):
        with cache.locked():
            raise RuntimeError('authored failed build')
    with cache.locked():
        cache.target.write_bytes(b'next build')
        cache.remember()
    assert cache.reusable()


def test_unchanged_generated_translation_unit_is_not_rewritten(tmp_path):
    path = tmp_path / 'selected.c'
    write_generated(path, 'authored input\n')
    before = path.stat().st_mtime_ns
    write_generated(path, 'authored input\n')
    assert path.stat().st_mtime_ns == before
    write_generated(path, 'new authored input\n')
    assert path.read_text() == 'new authored input\n'


def test_msvc_link_uses_a_response_file_for_long_object_lists(tmp_path, monkeypatch):
    import subprocess
    import build_host

    objects = [str(tmp_path / ('long owned workspace ' * 5) / f'unit_{i}.obj') for i in range(300)]
    arguments = ['/nologo', '/DLL', '/OUT:' + str(tmp_path / 'authored library.dll'),
                 *objects, str(tmp_path / 'authored imports.lib')]
    assert len(subprocess.list2cmdline(arguments)) > 32767
    calls = []
    monkeypatch.setattr(build_host.subprocess, 'run', lambda args, **kwargs: calls.append((args, kwargs)))
    environment = {'PATH': 'pinned compiler'}
    run_msvc_link(tmp_path / 'link.exe', arguments, tmp_path, environment)
    command, options = calls[0]
    assert command == [str(tmp_path / 'link.exe'), '@' + str(tmp_path / 'link.rsp')]
    assert options == dict(cwd=build_host.ROOT, env=environment, check=True)
    assert (tmp_path / 'link.rsp').read_text().splitlines() == [
        subprocess.list2cmdline([argument]) for argument in arguments]
