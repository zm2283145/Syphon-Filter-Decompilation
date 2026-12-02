"""Source-authenticated selected MAIN frame production dispatcher/runtime fixture.

Only three declared callers are selected. Actual production token algorithms,
dispatcher and selected cases compile verbatim; platform calls, opaque matrix
providers, a single-thread native stack span and ordinary KSEG0 RAM are explicit
test boundaries. This is not a full port, SDK/GTE or memory-bus certificate.
"""
import argparse
import ctypes
import json
import os
from pathlib import Path
import re
import subprocess

from build_overlay_dispatch import (BOUNDARIES as OVERLAY_BOUNDARIES,
                                    HEADER as OVERLAY_HEADER, _compiler,
                                    definition, digest, switch_projection)

ROOT = Path(__file__).resolve().parents[1]
EXPECTED = {
    'EGSFrameGetLocalAxes': (0x800DCBBC, 0x800D67DC, 176, 5),
    'EGSFrameTransformPoint': (0x800DD8C0, 0x800D74E0, 144, 4),
    'EGSFrameTransformVector': (0x800DD950, 0x800D7570, 88, 4),
}
# Root supplies the canonical promoted paths before the execution gate.
OWNERS = {
    'EGSFrameGetLocalAxes': ('src/recovered/frame_local_axes.c', 'src/xport/recovered/frame_local_axes.c'),
    'EGSFrameTransformPoint': ('src/recovered/frame_transform_point.c', 'src/xport/recovered/frame_transform_point.c'),
    'EGSFrameTransformVector': ('src/recovered/frame_transform_vector.c', 'src/xport/recovered/frame_transform_vector.c'),
}
PUBLIC_HEADER = 'include/sf/frame_transform.h'
BODY_SHA256 = {
    'EGSFrameGetLocalAxes': 'a8b79d160dac6dd447bc9474c0bdf5ce346d022a1964365275aca4de2f8512e7',
    'sf_EGSFrameGetLocalAxes': 'd5d656d1788ec123035592d341cb9b54d033541f1690dfc4e501f2e4c12ea085',
    'EGSFrameTransformPoint': '2f68f8b944f01bc3e516cddc104e218898e7b34a1baca711cc9689ae7f82cbdf',
    'sf_EGSFrameTransformPoint': 'a128274825ea2ab6fdb84e7768ca6658756ab8e33cbe772d5183daffcfa6a09f',
    'EGSFrameTransformVector': '097dc785653756a23227b40363fd42e28c1b9be15366a19014f6228d0dcb86a4',
    'sf_EGSFrameTransformVector': '67dcabe9405aea249233b7fc3be87f132eb75d9a48e3ca05cea49ef60d8d9178',
}


def production_projection(root=ROOT):
    root = Path(root)
    pins, fragments, selected = [], [], []
    pinned = set()

    def read(path):
        raw = (root / path).read_bytes()
        if path not in pinned:
            pins.append(dict(path=path, sha256=digest(raw)))
            pinned.add(path)
        return raw.decode('utf-8-sig').replace('\r\n', '\n')

    def header_closure(path):
        text = read(path)
        for include in re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', text, re.M):
            candidates = [root / Path(path).parent / include,
                          root / 'tools/host_compat' / include, root / 'include' / include]
            found = next((p.resolve() for p in candidates if p.is_file()), None)
            if found is None or not found.is_relative_to(root):
                raise ValueError('Unpinned fixture header dependency: ' + include)
            relative = found.relative_to(root).as_posix()
            if relative not in pinned:
                header_closure(relative)

    manifest = json.loads(read('config/recovered_functions.json'))
    matching = json.loads(read('config/ps1_matching.json'))
    header_closure(PUBLIC_HEADER)
    read('tools/build_overlay_dispatch.py')
    for name, (address, prototype, extent, arity) in EXPECTED.items():
        rows = [f for f in manifest['functions'] if f['name'] == name]
        targets = [f for f in matching['functions'] if f['name'] == name]
        if (len(rows) != 1 or len(targets) != 1 or int(rows[0]['retail'], 16) != address or
                int(rows[0]['prototype'], 16) != prototype or rows[0]['size'] != extent or
                rows[0]['argument_count'] != arity or int(targets[0]['address'], 16) != address):
            raise ValueError('Unexpected canonical frame identity: ' + name)
        for index, path in enumerate(OWNERS[name]):
            body = definition(read(path), ('sf_' if index else '') + name)
            if digest(body.encode()) != BODY_SHA256[('sf_' if index else '') + name]:
                raise ValueError('Reviewed frame source changed: ' + name)
            selected.append(body)
            fragments.append(dict(path=path, name=('sf_' if index else '') + name,
                                  sha256=digest(body.encode())))
    targets = {v[0] for v in EXPECTED.values()}
    pages, owners = [], {a: [] for a in targets}
    fallback_owners = {a: [] for a in targets}
    core = 'src/xport/recovered/callbacks.c'
    projected, proof, cases = switch_projection(definition(read(core), 'sf_recovered_callbacks'), targets)
    if targets - cases.keys():
        raise ValueError('Every selected MAIN case must exist in the real core dispatcher')
    for address in targets:
        owners[address].append(core)
    proof.update(path=core, name='sf_recovered_callbacks')
    fragments.append(proof)
    pages.append(projected)
    for page in range(8):
        path = 'src/xport/game_callbacks_' + str(page) + '.c'
        projected, proof, cases = switch_projection(definition(read(path), 'sf_callbacks_page_' + str(page)), targets)
        for address in targets & cases.keys():
            fallback_owners[address].append(path)
        proof.update(path=path, name='sf_callbacks_page_' + str(page))
        fragments.append(proof)
        pages.append(projected)
    route = []
    dispatch = 'src/xport/game_callbacks.c'
    text = read(dispatch)
    actual_route = definition(text, 'sf_draft_call')
    if not re.search(r'recovered\s*=\s*sf_recovered_callbacks\(target,\s*argc,\s*args,\s*&result\);\s*if\s*\(recovered\s*>\s*0\)\s*return\s+result;\s*if\s*\(recovered\s*<\s*0\)\s*sf_callback_arity_error\(', actual_route):
        raise ValueError('Actual core handled/error precedence changed')
    if any(v != ['src/xport/game_callbacks_5.c'] for v in fallback_owners.values()):
        raise ValueError('Expected exactly the retained page5 fallback after core handling')
    for name in ['sf_callback_arity_error', 'sf_callback_image_error', 'sf_draft_call']:
        body = definition(text, name)
        route.append(body)
        fragments.append(dict(path=dispatch, name=name, sha256=digest(body.encode())))
    runtime = 'src/xport/game_draft_runtime.c'
    text = read(runtime)
    runtime_parts = []
    for name in ['sf_native_tags', 'sf_native_windows', 'sf_native_window_count', 'sf_native_lock']:
        found = re.findall(r'^static[^\n;]*\b' + name + r'\b[^;]*;', text, re.M)
        if len(found) != 1:
            raise ValueError('Expected unique production runtime declaration: ' + name)
        runtime_parts.append(found[0])
        fragments.append(dict(path=runtime, name=name, sha256=digest(found[0].encode())))
    for name in ['sf_native_pointer_readable', 'sf_draft_native_pointer',
                 'sf_draft_guest_ptr', 'sf_draft_guest_address']:
        body = definition(text, name)
        runtime_parts.append(body)
        fragments.append(dict(path=runtime, name=name, sha256=digest(body.encode())))
    source = '#include "fixture.h"\n\n' + '\n\n'.join(runtime_parts + selected + pages + route) + '\n'
    return source, dict(schema_version=1, scope='Three MAIN frame callers; selected real runtime/dispatch only',
                       source_pins=pins, fragments=fragments,
                       selected_targets=[hex(a) for a in sorted(targets)],
                       target_owners={hex(a): v for a, v in owners.items()},
                       later_fallback_owners={hex(a): v for a, v in fallback_owners.items()},
                       actual_sf_draft_call_source=dispatch, actual_runtime_bridge_source=runtime,
                       host_token_adapter_used=False, interface_calls_dependency_stub_used=False,
                       dependency_boundaries=['GetRotationMatrix', 'GetMatrix', 'ApplyMatrixLV'],
                       projection_sha256=digest(source.encode()))


HEADER = OVERLAY_HEADER.replace('__MOVIE_MACROS__', '').replace('SF_OVERLAY_DISPATCH_FIXTURE_H', 'SF_FRAME_DISPATCH_FIXTURE_H')
HEADER = HEADER.replace('void *sf_draft_guest_ptr(uint32);', 'SF_TEST_API void *sf_draft_guest_ptr(uint32);')
# Add production public type/access views after platform declarations.
HEADER = HEADER.rsplit('#endif', 1)[0] + '#include "sf/frame_transform.h"\n#endif\n'
BOUNDARIES = OVERLAY_BOUNDARIES.replace('sf_test_actual_movie_dispatch', 'sf_test_actual_frame_dispatch')
BOUNDARIES = BOUNDARIES.replace('static size_t native_size;', 'static size_t native_size;\nstatic uintptr_t stack_base;\nstatic size_t stack_size;')
BOUNDARIES = BOUNDARIES.replace('||contains(native_base,native_size,(uintptr_t)p,n)', '||contains(native_base,native_size,(uintptr_t)p,n)||contains(stack_base,stack_size,(uintptr_t)p,n)')
BOUNDARIES += r'''
/* Explicit current-thread stack validity boundary, not a production token mapper. */
SF_TEST_API uintptr_t sf_test_frame_stack_address(void) { uint32 local; return (uintptr_t)&local; }
SF_TEST_API void sf_test_frame_stack_span(uintptr_t base,size_t size) { stack_base=base;stack_size=size; }
typedef uint32 (*SfFrameProvider)(uint32,uintptr_t,uintptr_t,uintptr_t);
static SfFrameProvider frame_provider;
static uint32 provider_calls;
SF_TEST_API void sf_test_frame_provider(SfFrameProvider value) { frame_provider=value;provider_calls=0; }
SF_TEST_API uint32 sf_test_frame_provider_calls(void) { return provider_calls; }
static uint32 provider(uint32 kind,uintptr_t a,uintptr_t b,uintptr_t c) {
    ++provider_calls;
    if(!frame_provider) { sf_test_abort();return 0; }
    return frame_provider(kind,a,b,c);
}
int32_t EGSFrameGetRotationMatrix(SfMatrix32 *frame,SfMatrix32 *relative,SfMatrix32 *matrix)
{ return (int32_t)provider(1,(uintptr_t)frame,(uintptr_t)relative,(uintptr_t)matrix); }
sint32 sf_EGSFrameGetRotationMatrix(uint32 frame,uint32 relative,uint32 matrix)
{ return EGSFrameGetRotationMatrix(SF_DRAFT_PTR(SfMatrix32,frame),SF_DRAFT_PTR(SfMatrix32,relative),SF_DRAFT_PTR(SfMatrix32,matrix)); }
int32_t EGSFrameGetMatrix(SfAddress frame,SfAddress relative,uint32_t *matrix)
{ return (int32_t)provider(2,frame,relative,(uintptr_t)matrix); }
sint32 sf_EGSFrameGetMatrix(uint32 frame,uint32 relative,sint32 matrix)
{ return EGSFrameGetMatrix(frame,relative,SF_DRAFT_PTR(uint32,(uint32)matrix)); }
int32_t ApplyMatrixLV(SfMatrix32 *matrix,const SfVector3 *point,SfVector3 *output)
{ return (int32_t)provider(3,(uintptr_t)matrix,(uintptr_t)point,(uintptr_t)output); }
uint32 sf_ApplyMatrixLV(uint32 matrix,uint32 point,uint32 output)
{ return (uint32)ApplyMatrixLV(SF_DRAFT_PTR(SfMatrix32,matrix),SF_DRAFT_PTR(SfVector3,point),SF_DRAFT_PTR(SfVector3,output)); }
SF_TEST_API sint32 sf_test_frame_core_callback(uint32 target,uint32 argc,const uint32 *args,uint32 *result)
{ return sf_recovered_callbacks(target,argc,args,result); }
'''


def build(root=ROOT, *, prototype=False):
    root = Path(root).resolve()
    source, receipt = production_projection(root)
    compiler, env = _compiler()
    version = subprocess.run(compiler + ([] if os.name == 'nt' else ['--version']), stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, text=True, env=env).stdout
    environment = {k: env.get(k) for k in ['CL', '_CL_', 'INCLUDE', 'CPATH', 'C_INCLUDE_PATH', 'LIB', 'LIBPATH']}
    key = digest((source + HEADER + BOUNDARIES + version + Path(__file__).read_text() +
                  json.dumps(receipt['source_pins'], sort_keys=True) + json.dumps(environment, sort_keys=True) + str(prototype)).encode())
    folder = root / 'local/build/frame_dispatch' / ('windows' if os.name == 'nt' else 'linux') / key
    folder.mkdir(parents=True, exist_ok=True)
    library = folder / ('frame_dispatch.dll' if os.name == 'nt' else 'frame_dispatch.so')
    generated = {'fixture.h': HEADER, 'production_projection.c': source, 'boundaries.c': BOUNDARIES}
    receipt_path = folder / 'receipt.json'
    if library.is_file() and receipt_path.is_file():
        cached = json.loads(receipt_path.read_text())
        if digest(library.read_bytes()) == cached['library_sha256'] and all((folder / p).is_file() and (folder / p).read_text() == v for p, v in generated.items()):
            return library, cached
    for path, value in generated.items():
        (folder / path).write_text(value, encoding='utf-8', newline='\n')
    includes = [folder, root / 'tools/host_compat', root / 'include']
    defines = ['SF_HOST_TEST'] + (['SF_PROTOTYPE_19981111'] if prototype else [])
    sources = [folder / 'production_projection.c', folder / 'boundaries.c']
    logs = []
    if os.name == 'nt':
        objects = []
        for i, path in enumerate(sources):
            obj = folder / (str(i) + '.obj')
            objects.append(obj)
            command = compiler + ['/nologo', '/c', '/TC', '/std:c11', '/W3', '/O2', '/GS-', '/Zl',
                                  *('/I' + str(p) for p in includes), *('/D' + d for d in defines), str(path), '/Fo:' + str(obj)]
            result = subprocess.run(command, cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            logs.append(result.stdout)
            if result.returncode:
                (folder / 'build.log').write_text('\n'.join(logs))
                raise RuntimeError(result.stdout)
        exports = [*EXPECTED, *('sf_' + n for n in EXPECTED), 'sf_draft_guest_ptr', 'sf_draft_guest_address', 'sf_draft_native_pointer']
        command = [str(Path(compiler[0]).parent / 'link.exe'), '/nologo', '/DLL', '/INCREMENTAL:NO', '/NODEFAULTLIB', '/NOENTRY',
                   '/OUT:' + str(library), *('/EXPORT:' + n for n in exports), *(str(p) for p in objects)]
    else:
        command = compiler + ['-shared', '-fPIC', '-std=c11', '-O2', *('-I' + str(p) for p in includes),
                              *('-D' + d for d in defines), *(str(p) for p in sources), '-o', str(library)]
    result = subprocess.run(command, cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    logs.append(result.stdout)
    (folder / 'build.log').write_text('\n'.join(logs))
    if result.returncode:
        raise RuntimeError(result.stdout)
    receipt.update(platform='windows' if os.name == 'nt' else 'linux', prototype=prototype,
                   library_sha256=digest(library.read_bytes()), compiler=compiler[0], compiler_version_sha256=digest(version.encode()),
                   generated_header_sha256=digest(HEADER.encode()), boundary_source_sha256=digest(BOUNDARIES.encode()),
                   actual_runtime_algorithms_compiled_verbatim=True, actual_pointer_bridge_verified=False,
                   limits=['Execution tests separately qualify selected paths; source provenance is not execution credit.',
                           'Single-thread stack/native-span and KSEG0 ordinary RAM validity boundaries only.',
                           'Opaque matrix providers, no SDK/GTE mathematics, MMIO, fault or concurrency certificate.'])
    receipt_path.write_text(json.dumps(receipt, indent=2) + '\n')
    return library, receipt


def bind_library(path, ram):
    lib = ctypes.CDLL(str(path))
    lib.sf_test_bind_ram.argtypes = [ctypes.c_void_p]
    lib.sf_test_bind_ram(ctypes.addressof(ram))
    lib.sf_test_frame_stack_address.restype = ctypes.c_size_t
    anchor = lib.sf_test_frame_stack_address()
    lib.sf_test_frame_stack_span.argtypes = [ctypes.c_size_t, ctypes.c_size_t]
    lib.sf_test_frame_stack_span(anchor - 0x100000, 0x200000)
    return lib


def failure_check(case, output, root=ROOT):
    """Actual fatal route in a child process, before providers or RAM effects."""
    name, length = case.split(':')
    if name not in EXPECTED:
        raise ValueError('Unreviewed frame target')
    required = EXPECTED[name][3]
    null = length == 'null'
    argc = required if null else int(length)
    if not null and not 0 <= argc < required:
        raise ValueError('Failure case must have short arity or null arguments')
    path, _ = build(root)
    ram = ctypes.create_string_buffer(0x200000)
    lib = bind_library(path, ram)
    before = bytes(ram)
    output = Path(output).resolve()
    if not output.is_relative_to((Path(root) / 'local').resolve()):
        raise ValueError('Failure evidence must stay in ignored local/')
    lib.sf_test_frame_provider_calls.restype = ctypes.c_uint32
    lib.sf_test_last_diagnostic.restype = ctypes.c_char_p
    @ctypes.CFUNCTYPE(None)
    def fatal():
        record = dict(case=case, terminated=True, provider_calls=lib.sf_test_frame_provider_calls(),
                      RAM_unchanged=bytes(ram) == before,
                      diagnostic=lib.sf_test_last_diagnostic().decode() if lib.sf_test_last_diagnostic() else None)
        record['rejected_before_helpers_and_RAM'] = not record['provider_calls'] and record['RAM_unchanged']
        output.write_text(json.dumps(record, indent=2) + '\n')
        os._exit(86)
    lib.sf_test_bind_fatal_observer.argtypes = [ctypes.c_void_p]
    lib.sf_test_bind_fatal_observer(ctypes.cast(fatal, ctypes.c_void_p))
    call = lib.sf_test_actual_frame_dispatch
    call.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32)]
    call.restype = ctypes.c_uint32
    args = (ctypes.c_uint32 * required)()
    call(EXPECTED[name][0], argc, None if null else args)
    output.write_text(json.dumps(dict(case=case, terminated=False)) + '\n')
    return 1


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--prototype', action='store_true')
    parser.add_argument('--failure')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    if args.failure:
        if args.output is None:
            parser.error('--failure requires --output')
        raise SystemExit(failure_check(args.failure, args.output))
    path, provenance = build(prototype=args.prototype)
    print(json.dumps(dict(library=str(path), receipt=provenance), indent=2))
