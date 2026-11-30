"""Default host SDK dependency boundary; these tests recover no SDK algorithm.

Use the real shared native/prototype_native session fixtures. Child processes
load those already-built libraries directly and never invoke a build tool.
Original-versus-C HOG corpus tests live separately; nothing here duplicates that
ledger or imports private probe/build packages.
"""
from contextlib import contextmanager
import ctypes
import json
import os
from pathlib import Path
import random
import re
import struct
import subprocess
import sys

import pytest

ROOT = next(p for p in Path(__file__).resolve().parents
            if (p / 'config/ps1_matching.json').is_file())
U32 = ctypes.c_uint32
I32 = ctypes.c_int32
I8 = ctypes.c_int8
HOOK = ctypes.CFUNCTYPE(U32, U32, U32, U32, U32, U32)
KINDS = {
    1: ('sf_EGSMemMalloc', 'malloc', (I32,), U32),
    2: ('sf_EGSMemFree', 'free', (I32,), None),
    4: ('sf_EGSFileRead', 'file_read', (I32, I32, U32, U32), I32),
    5: ('sf_EGSFileClose', 'file_close', (I32,), I32),
    6: ('sf_EGSFileOpen', 'file_open', (I32, U32), I32),
    7: ('sf_EGSDebugAssert', 'assert', (I8, U32, U32, I32), None),
}
HOG_ENTRIES = {
    'EGSHogOpen_Common': 0x800DF83C,
    'EGSHogOpenWithBuffer': 0x800DFAE4,
    'EGSHogOpen': 0x800DFB74,
}


def api(lib, name, args=(), result=U32):
    function = getattr(lib, name)
    function.argtypes = list(args)
    function.restype = result
    return function


def library(request, prototype):
    # These are the actual canonical/default shared session fixtures. There is
    # no per-case build(), private service model, or alternate profile here.
    return request.getfixturevalue('prototype_native' if prototype else 'native')


def set_hook(lib, callback):
    api(lib, 'sf_test_hog_sdk_set_hook', [ctypes.c_void_p], None)(
        ctypes.cast(callback, ctypes.c_void_p) if callback is not None else None)


@contextmanager
def registered(lib, callback):
    set_hook(lib, callback)
    try:
        yield
    finally:
        # Keep callback alive until it has been removed from the shared DLL.
        set_hook(lib, None)


def invoke_hog(lib, name, implementation, arguments):
    if implementation == 'dispatch':
        words = (U32 * len(arguments))(*arguments)
        result = U32(0xDEADBEEF)
        dispatch = api(lib, 'sf_recovered_callbacks',
                       [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], I32)
        assert dispatch(HOG_ENTRIES[name], len(arguments), words,
                        ctypes.byref(result)) == 1
        return result.value
    argument_types = [U32] * len(arguments)
    if implementation == 'native':
        argument_types[2] = ctypes.c_void_p
        if name != 'EGSHogOpen_Common':
            argument_types[0] = ctypes.c_void_p
    return api(lib, ('sf_' if implementation == 'guest' else '') + name,
               argument_types)(*arguments)


@pytest.mark.parametrize('prototype', [False, True])
@pytest.mark.parametrize('kind', list(KINDS))
@pytest.mark.parametrize('via_alias', [False, True])
def test_hog_sdk_full_words_and_no_fabricated_output(request, prototype, kind, via_alias):
    lib = library(request, prototype)
    canonical, alias, canonical_types, canonical_result = KINDS[kind]
    arity = len(canonical_types)
    output = (U32 * 16)(*[0xA55AC33C ^ i for i in range(16)])
    before = bytes(output)
    address = ctypes.addressof(output)
    token = api(lib, 'sf_draft_guest_address', [ctypes.c_void_p])(address)
    assert token and api(lib, 'sf_draft_guest_ptr', [U32], ctypes.c_void_p)(token) == address
    if address > 0xFFFFFFFF:
        assert 0xF0000000 <= token < 0xF0400000
    else:
        assert token == address
    events, reply = [], [0]

    @HOOK
    def observe(k, a, b, c, d):
        events.append((k, a, b, c, d))
        return reply[0]

    if via_alias:
        function = api(lib, 'sf_hog_open_' + alias + '_guest', [U32] * arity,
                       None if canonical_result is None else U32)
    else:
        function = api(lib, canonical, canonical_types, canonical_result)
    randomizer = random.Random((kind << 1) | via_alias)
    special = [0, 1, 0x7F, 0x80, 0xFF, 0x100, 0x7FFFFFFF,
               0x80000000, 0xFFFFFFFF, 0xF03FFFFF]
    with registered(lib, observe):
        for case in range(256):
            words = [special[(case + i) % len(special)] if case < 32
                     else randomizer.getrandbits(32) for i in range(arity)]
            if case % 3 == 0:
                if kind == 4:
                    words[3] = token
                elif kind == 6:
                    words[1] = token
                elif kind == 5:
                    words[0] = token
                elif kind == 7:
                    words[2] = token
            reply[0] = special[case % len(special)] if case < 32 else randomizer.getrandbits(32)
            result = function(*words)
            expected = words + [0] * (4 - arity)
            if kind == 7:
                expected[0] = I8(words[0]).value & 0xFFFFFFFF
            assert events[-1] == (kind, *expected)
            if canonical_result is not None:
                assert result & 0xFFFFFFFF == reply[0]
            assert bytes(output) == before
        assert api(lib, 'sf_test_hog_sdk_calls')() == 256
        assert api(lib, 'sf_test_hog_sdk_errors')() == 0


@pytest.mark.parametrize('prototype', [False, True])
def test_hog_sdk_only_provider_performs_output_mutation(request, prototype):
    lib = library(request, prototype)
    output = (U32 * 4)(1, 2, 3, 4)
    address = ctypes.addressof(output)
    token = api(lib, 'sf_draft_guest_address', [ctypes.c_void_p])(address)
    seen = []

    @HOOK
    def provide(kind, a, b, c, d):
        seen.append((kind, a, b, c, d))
        target = api(lib, 'sf_draft_guest_ptr', [U32], ctypes.c_void_p)(d)
        U32.from_address(target).value = 0xFEDCBA98
        return 0x87654321

    with registered(lib, provide):
        assert api(lib, 'sf_hog_open_file_read_guest', [U32] * 4)(
            0xFFFFFFFF, 0x80000000, 0xFFFFFFFE, token) == 0x87654321
        assert list(output) == [0xFEDCBA98, 2, 3, 4]
        assert seen == [(4, 0xFFFFFFFF, 0x80000000, 0xFFFFFFFE, token)]


@pytest.mark.parametrize('prototype', [False, True])
@pytest.mark.parametrize('implementation', ['native', 'guest', 'dispatch'])
@pytest.mark.parametrize('name', ['EGSHogOpen', 'EGSHogOpenWithBuffer'])
def test_default_hog_rejected_inputs_need_no_sdk(request, sandbox, prototype, implementation, name):
    lib = library(request, prototype)
    base, _ = sandbox
    set_hook(lib, None)
    invalid_name = 0x8010FF64 if prototype else 0x80116624
    output = base + 0x100
    U32.from_address(output).value = 0xA55AC33C
    for filename, result_pointer in [(0, output), (invalid_name, output), (base + 0x200, 0)]:
        arguments = [filename, 0xFFFFFFFF, result_pointer]
        if name == 'EGSHogOpenWithBuffer':
            arguments += [0xFFFFFFFF, 0xFFFFFFFF]
        assert invoke_hog(lib, name, implementation, arguments) == 1
        assert U32.from_address(output).value == 0xA55AC33C
    assert api(lib, 'sf_test_hog_sdk_calls')() == 0
    assert api(lib, 'sf_test_hog_sdk_errors')() == 0


@pytest.mark.parametrize('prototype', [False, True])
def test_hog_real_file_size_owner_never_calls_sdk_provider(request, sandbox, prototype):
    lib = library(request, prototype)
    base, _ = sandbox
    set_hook(lib, None)
    file, output = base + 0x100, base + 0x200
    for size, storage in [(0xFFFFFFFF, 0), (0x801, 0), (0x801, 0x80000000),
                          (0x7FFFFFFF, 0xFFFFFFFF)]:
        ctypes.memmove(file, struct.pack('<3I', 0, size, storage), 12)
        expected = size if storage & 0x80000000 else ((size + 0x7FF) & 0xFFFFFFFF) & 0xFFFFF800
        assert api(lib, 'sf_EGSFileGetBufferSize', [I32, U32], I32)(file, output) == 0
        assert U32.from_address(output).value == expected
        U32.from_address(output).value = 0xA55AC33C
        assert api(lib, 'sf_hog_open_file_size_guest', [U32, U32])(file, output) == 0
        assert U32.from_address(output).value == expected
    assert api(lib, 'sf_test_hog_sdk_calls')() == 0


TRAP_STAGES = ['sdk:' + str(k) for k in KINDS] + ['unregistered-again'] + [
    'hog:' + name + ':' + implementation
    for name in HOG_ENTRIES for implementation in ['native', 'guest', 'dispatch']]

# Intentionally standalone: the child imports no test module/build tool.
TRAP_CHILD = r'''
import ctypes, os, sys
if os.name == 'nt':
    ctypes.windll.kernel32.SetErrorMode(0x8003)
else:
    import resource
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
U32, I32, I8 = ctypes.c_uint32, ctypes.c_int32, ctypes.c_int8
def api(lib, name, arguments, result=U32):
    function = getattr(lib, name)
    function.argtypes, function.restype = arguments, result
    return function
lib, stage = ctypes.CDLL(sys.argv[1]), sys.argv[2]
storage = ctypes.create_string_buffer(128)
address = ctypes.addressof(storage)
token = api(lib, 'sf_draft_guest_address', [ctypes.c_void_p])(address)
print('provider-not-registered', flush=True)
if stage.startswith('sdk:') or stage == 'unregistered-again':
    kinds = {
        1: ('sf_EGSMemMalloc', [I32], U32),
        2: ('sf_EGSMemFree', [I32], None),
        4: ('sf_EGSFileRead', [I32, I32, U32, U32], I32),
        5: ('sf_EGSFileClose', [I32], I32),
        6: ('sf_EGSFileOpen', [I32, U32], I32),
        7: ('sf_EGSDebugAssert', [I8, U32, U32, I32], None),
    }
    kind = 1 if stage == 'unregistered-again' else int(stage.split(':')[1])
    if stage == 'unregistered-again':
        callback_type = ctypes.CFUNCTYPE(U32, U32, U32, U32, U32, U32)
        callback = callback_type(lambda *args: 0xA55AC33C)
        setter = api(lib, 'sf_test_hog_sdk_set_hook', [ctypes.c_void_p], None)
        setter(ctypes.cast(callback, ctypes.c_void_p))
        setter(None)
    name, arguments, result = kinds[kind]
    api(lib, name, arguments, result)(*([0] * len(arguments)))
else:
    _, name, implementation = stage.split(':')
    arguments = [token, 0xFFFFFFFF, token + 32]
    if name != 'EGSHogOpen':
        arguments += [0, 0xFFFFFFFF]
    if implementation == 'dispatch':
        targets = {'EGSHogOpen_Common': 0x800DF83C, 'EGSHogOpenWithBuffer': 0x800DFAE4,
                   'EGSHogOpen': 0x800DFB74}
        words = (U32 * len(arguments))(*arguments)
        result = U32(0xDEADBEEF)
        api(lib, 'sf_recovered_callbacks', [U32, U32, ctypes.POINTER(U32), ctypes.POINTER(U32)], I32)(
            targets[name], len(arguments), words, ctypes.byref(result))
    else:
        types = [U32] * len(arguments)
        if implementation == 'native':
            types[2], arguments[2] = ctypes.c_void_p, address + 32
            if name != 'EGSHogOpen_Common':
                types[0], arguments[0] = ctypes.c_void_p, address
        api(lib, ('sf_' if implementation == 'guest' else '') + name, types)(*arguments)
print('unexpected-return', flush=True)
'''


@pytest.mark.parametrize('prototype', [False, True])
@pytest.mark.parametrize('stage', TRAP_STAGES)
def test_hog_missing_default_sdk_provider_is_nonreturning(request, prototype, stage):
    # Shared session fixtures build once per profile. Child processes reuse
    # that exact artifact path; no library compilation or cache scan per case.
    lib = library(request, prototype)
    target = Path(lib._name).resolve()
    assert target.is_file()
    result = subprocess.run([sys.executable, '-c', TRAP_CHILD, str(target), stage],
                            cwd=ROOT, text=True, capture_output=True,
                            **({'creationflags': 0x08000000} if os.name == 'nt' else {}))
    assert 'provider-not-registered' in result.stdout, (result.stdout, result.stderr)
    assert 'unexpected-return' not in result.stdout, (result.stdout, result.stderr)
    assert result.returncode == (0xC0000409 if os.name == 'nt' else -4), (
        result.returncode, result.stderr)


def scalar_declarations(path):
    aliases = {'uint32': 'uint32_t', 'sint32': 'int32_t', 'sint8': 'int8_t'}
    pattern = r'\b(uint32_t|int32_t|int8_t|uint32|sint32|sint8|void)\s+(sf_\w+)\s*\(([^;{}]*)\)\s*;'
    found = {}
    for result, name, parameters in re.findall(pattern, path.read_text()):
        if name not in {item[0] for item in KINDS.values()}:
            continue
        arguments = []
        for parameter in parameters.split(','):
            token = parameter.strip().split()[0]
            arguments.append(aliases.get(token, token))
        found[name] = (aliases.get(result, result), tuple(arguments))
    return found


def test_hog_six_canonical_scalar_abis_remain_exact():
    expected = {
        'sf_EGSMemMalloc': ('uint32_t', ('int32_t',)),
        'sf_EGSMemFree': ('void', ('int32_t',)),
        'sf_EGSFileRead': ('int32_t', ('int32_t', 'int32_t', 'uint32_t', 'uint32_t')),
        'sf_EGSFileClose': ('int32_t', ('int32_t',)),
        'sf_EGSFileOpen': ('int32_t', ('int32_t', 'uint32_t')),
        'sf_EGSDebugAssert': ('void', ('int8_t', 'uint32_t', 'uint32_t', 'int32_t')),
    }
    assert scalar_declarations(ROOT / 'src/xport/game_draft_signatures.h') == expected
    assert scalar_declarations(ROOT / 'tools/host_compat/hog_sdk_dependencies.h') == expected
    source = (ROOT / 'tools/host_compat/hog_sdk_dependencies.c').read_text()
    assert 'sf_EGSFileGetBufferSize' not in source
    assert 'sf_draft_call' not in source
    assert 'SF_DRAFT_PTR' not in source


def test_hog_assert_aliases_are_identity_only():
    def records(value):
        if isinstance(value, dict):
            if 'name' in value and 'address' in value:
                yield value
            for item in value.values():
                yield from records(item)
        elif isinstance(value, list):
            for item in value:
                yield from records(item)
    configuration = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    found = {r['name']: r for r in records(configuration)
             if r['name'] in ['sf_ui_assert', 'sf_list_add_assert']}
    assert set(found) == {'sf_ui_assert', 'sf_list_add_assert'}
    for item in found.values():
        assert int(item['address'], 16) == 0x800DDC34
        assert int(item['prototype'], 16) == 0x800D7854
    source = (ROOT / 'tools/host_compat/hog_sdk_dependencies.c').read_text()
    assert 'sf_ui_assert' not in source and 'sf_list_add_assert' not in source
