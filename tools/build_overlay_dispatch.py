"""Build a source-authenticated, selected MOVIE production-path test harness.

The dispatcher, selected guarded page cases, runtime pointer conversion and
native/guest leaves are verbatim authored production source. Projections are
valid only for the five declared US MOVIE targets. Platform APIs and a narrow
ordinary-RAM bus are explicit fixture boundaries. This is not a full port,
memory-bus, MMIO, fault or concurrency certificate. Generated C stays in local/.
"""
import argparse
import ctypes
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

from organize_xport import functions, masked_c

ROOT = Path(__file__).resolve().parents[1]
EXPECTED = {
    'MovieSetStreamBufferNumSectors': 0x8013E27C,
    'Movie_DecDCTBufSize': 0x8013EB28,
    'UserFuncComplete': 0x80140FC8,
    'funcEvSpError': 0x80140FF4,
    'funcEvSpErrorx': 0x80141044,
}
EFFECTS = [0x80141A14, 0x80020000, 0x801429EC, 0x80142B08, 0x80142B18]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def definition(text, name):
    rows = [f for f in functions(text) if f['name'] == name]
    if len(rows) != 1:
        raise ValueError('Expected unique production definition: ' + name)
    row = rows[0]
    return text[row['start']:row['end']]


def switch_projection(body, selected):
    """Prove literal switch/default paths; preserve selected fragments verbatim."""
    masked = masked_c(body)
    depth, levels = 0, []
    for char in masked:
        levels.append(depth)
        depth += (char == '{') - (char == '}')
    labels = [m for m in re.finditer(r'\b(case\s+(?:0x[0-9a-fA-F]+|[0-9]+)[uU]?|default)\s*:', masked)
              if levels[m.start()] == 2]
    if not labels or sum(m.group(1) == 'default' for m in labels) != 1 or labels[-1].group(1) != 'default':
        raise ValueError('Need one final effect-free switch default')
    prefix = body[:labels[0].start()]
    after_brace = masked_c(prefix)[masked_c(prefix).index('{') + 1:]
    if not re.fullmatch(r'\s*switch\s*\(\s*target\s*\)\s*\{\s*', after_brace):
        raise ValueError('Callback prefix must be literally switch(target) with no effects')
    default = body[labels[-1].start():]
    if not re.fullmatch(r'default\s*:\s*return\s+0\s*;\s*}\s*}\s*', masked_c(default)):
        raise ValueError('Callback default must only return0')
    # Any unsupported expression/nested case is rejected, rather than silently
    # omitted from ownership analysis.
    if len(re.findall(r'\bcase\b', masked)) != len(labels) - 1:
        raise ValueError('Unsupported nonliteral or nested callback case')
    cases = {}
    for left, right in zip(labels, labels[1:]):
        value = int(re.sub(r'[uU]$', '', left.group(1).split()[1]), 0)
        if value in cases:
            raise ValueError('Duplicate callback target')
        cases[value] = body[left.start():right.start()]
    chosen = [cases[value] for value in sorted(selected) if value in cases]
    return prefix + ''.join(chosen) + default, dict(
        whole_function_sha256=digest(body.encode()), prefix_sha256=digest(prefix.encode()),
        default_sha256=digest(default.encode()), case_count=len(cases),
        selected_fragments={hex(a): digest(cases[a].encode()) for a in selected if a in cases},
        omitted_case_targets_sha256=digest(json.dumps(sorted(set(cases) - set(selected))).encode()),
    ), cases


def production_projection(root=ROOT):
    root = Path(root)
    pins, fragments, output = [], [], []

    def read(path):
        raw = (root / path).read_bytes()
        pins.append(dict(path=path, sha256=digest(raw)))
        return raw.decode('utf-8-sig').replace('\r\n', '\n')

    ledger = json.loads(read('config/overlay_matching.json'))
    units = ledger['versions']['SCUS_942.40_MAIN']
    movie = next(u for u in units if u['id'] == 'MOVIE')
    # Hash-pinned MOVIE rows: credited game functions plus the uncredited PsyQ library
    # routines (library_routines), whose bodies stay pinned for this production harness.
    pinned = movie['functions'] + movie.get('library_routines', [])
    manifest = {f['name']: int(f['address'], 16) for f in pinned}
    if any(manifest.get(name) != address for name, address in EXPECTED.items()):
        raise ValueError('Harness certifies the reviewed five MOVIE targets; all must stay in the manifest')
    # Later byte-exact MOVIE leaves are not production-dispatch certified here.
    rows = [f for f in pinned if f['name'] in EXPECTED]
    targets, owners = set(EXPECTED.values()), {a: [] for a in EXPECTED.values()}
    header = read(movie['header'])
    if digest((root / movie['header']).read_bytes()) != movie['header_sha256']:
        raise ValueError('MOVIE header fingerprint changed')
    macros = '\n'.join(re.findall(r'^#define SF_MOVIE_\w+[^\n]*', header, re.M))
    if len(macros.splitlines()) < 4:
        raise ValueError('Expected the four reviewed MOVIE address views')
    for field, namekey, hashkey in [('native_source', 'name', 'native_body_sha256'),
                                     ('guest_source', 'guest_name', 'guest_body_sha256')]:
        for path in sorted({f[field] for f in rows}):
            text = read(path)
            for row in rows:
                if row[field] != path:
                    continue
                body = definition(text, row[namekey])
                if digest(body.encode()) != row[hashkey]:
                    raise ValueError('MOVIE source body changed: ' + row[namekey])
                output.append(body)
                fragments.append(dict(path=path, name=row[namekey], sha256=digest(body.encode())))
    # A listed legacy one-argument entry remains callable by retained direct
    # callers. Select its precise owner, never the unrelated four-argument
    # definition with the same identifier in the unlisted batch38 source.
    legacy_path = 'src/xport/game_batch35.c'
    legacy = definition(read(legacy_path), 'sub_8013E27C')
    if not re.fullmatch(r'sint32\s+sub_8013E27C\s*\(\s*sint32\s+sectors\s*\)\s*\{\s*return\s+sf_MovieSetStreamBufferNumSectors\s*\(\s*sectors\s*\)\s*;\s*}', masked_c(legacy)):
        raise ValueError('Legacy MOVIE entry must remain a one-word forwarding adapter')
    output.append(legacy)
    fragments.append(dict(path=legacy_path, name='sub_8013E27C', sha256=digest(legacy.encode()),
                          scope='Legacy forwarding adapter only; no additional matching credit'))
    projected_pages, guarded = [], {}
    for page in range(8):
        path = 'src/xport/game_callbacks_' + str(page) + '.c'
        text = read(path)
        body = definition(text, 'sf_callbacks_page_' + str(page))
        projection, proof, cases = switch_projection(body, targets)
        for target in targets & cases.keys():
            owners[target].append(path)
            guarded[hex(target)] = [hex(int(a, 16)) for a in re.findall(r'r_u32\(0x([0-9a-fA-F]+)[uU]?\)', cases[target])]
        proof.update(path=path, name='sf_callbacks_page_' + str(page))
        fragments.append(proof)
        projected_pages.append(projection)
    core = 'src/xport/recovered/callbacks.c'
    projection, proof, cases = switch_projection(definition(read(core), 'sf_recovered_callbacks'), targets)
    if targets & cases.keys() or any(owner != ['src/xport/game_callbacks_6.c'] for owner in owners.values()):
        raise ValueError('MOVIE target must have exactly one page6 owner and no earlier core owner')
    proof.update(path=core, name='sf_recovered_callbacks')
    fragments.append(proof)
    projected_pages.insert(0, projection)
    dispatch = 'src/xport/game_callbacks.c'
    text = read(dispatch)
    route = []
    for name in ['sf_callback_arity_error', 'sf_callback_image_error', 'sf_draft_call']:
        body = definition(text, name)
        route.append(body)
        fragments.append(dict(path=dispatch, name=name, sha256=digest(body.encode())))
    runtime = 'src/xport/game_draft_runtime.c'
    text = read(runtime)
    declarations = []
    for name in ['sf_native_tags', 'sf_native_windows', 'sf_native_window_count', 'sf_native_lock']:
        found = re.findall(r'^static[^\n;]*\b' + name + r'\b[^;]*;', text, re.M)
        if len(found) != 1:
            raise ValueError('Expected exact runtime declaration: ' + name)
        declarations.append(found[0])
        fragments.append(dict(path=runtime, name=name, sha256=digest(found[0].encode())))
    for name in ['sf_native_pointer_readable', 'sf_draft_native_pointer',
                 'sf_draft_guest_ptr', 'sf_draft_guest_address']:
        body = definition(text, name)
        declarations.append(body)
        fragments.append(dict(path=runtime, name=name, sha256=digest(body.encode())))
    source = '#include "fixture.h"\n\n' + '\n\n'.join(declarations + output + projected_pages + route) + '\n'
    return source, macros, dict(
        schema_version=1, scope='Five US MOVIE selected paths only', source_pins=pins,
        fragments=fragments, selected_targets=[hex(a) for a in sorted(targets)],
        target_owners={hex(a): v for a, v in owners.items()},
        guarded_addresses=guarded, raw_input=movie['input'], raw_input_sha256=movie['file_sha256'],
        actual_sf_draft_call_source=dispatch, actual_page6_source='src/xport/game_callbacks_6.c',
        actual_runtime_bridge_source=runtime, interface_calls_dependency_stub_used=False,
        host_token_adapter_used=False, boundaries=[
            'SRW locks: single-threaded no-op host boundary; no concurrency certificate.',
            'VirtualQuery/readability/identity: only explicitly bound ordinary RAM and native host span.',
            'xport_guest_ptr: explicitly bound KSEG0 ordinary2MB RAM only; no MMIO/mirrors/fault certificate.',
            'fprintf records diagnostic format; abort invokes fatal observer and terminates subprocess.',
            'r_u32 image guards use ordinary-RAM lvalues through the actual runtime bridge.',
        ], projection_sha256=digest(source.encode()),
    )


HEADER = r'''
#ifndef SF_OVERLAY_DISPATCH_FIXTURE_H
#define SF_OVERLAY_DISPATCH_FIXTURE_H
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef short sint16;
typedef unsigned int uint32;
typedef int sint32;
#ifdef _MSC_VER
typedef unsigned __int64 uintptr_t;
typedef unsigned __int64 size_t;
#define SF_TEST_API __declspec(dllexport)
#else
typedef __UINTPTR_TYPE__ uintptr_t;
typedef __SIZE_TYPE__ size_t;
#define SF_TEST_API
#endif
#define NULL ((void *)0)
typedef struct { uintptr_t opaque; } SRWLOCK;
#define SRWLOCK_INIT {0}
typedef struct { uint32 State; uint32 Protect; } MEMORY_BASIC_INFORMATION;
#define MEM_COMMIT 0x1000u
#define PAGE_NOACCESS 1u
#define PAGE_GUARD 0x100u
typedef enum { XPORT_MEMORY_DRAM, XPORT_MEMORY_SCRATCHPAD, XPORT_MEMORY_BIOS } XportMemoryRegion;
void AcquireSRWLockShared(SRWLOCK *);
void ReleaseSRWLockShared(SRWLOCK *);
void AcquireSRWLockExclusive(SRWLOCK *);
void ReleaseSRWLockExclusive(SRWLOCK *);
size_t VirtualQuery(const void *, MEMORY_BASIC_INFORMATION *, size_t);
sint32 xport_memory_readable(const void *, size_t);
sint32 xport_memory_pointer_identity(const void *, size_t, XportMemoryRegion *, uint32 *);
void *xport_guest_ptr(uint32, size_t);
void *sf_draft_guest_ptr(uint32);
void *sf_draft_native_pointer(uint32);
uint32 sf_draft_guest_address(const void *);
uint32 sf_draft_call(uint32, uint32, const uint32 *);
void sf_callback_arity_error(uint32,uint32,uint32);
void sf_callback_image_error(uint32,const char *);
int sf_test_diagnostic(void *, const char *, ...);
void sf_test_abort(void);
#define stderr ((void *)0)
#define fprintf sf_test_diagnostic
#define abort sf_test_abort
#define SF_DRAFT_PTR(type,address) ((type *)sf_draft_guest_ptr((uint32)(address)))
#define r_u32(address) (*SF_DRAFT_PTR(uint32,address))
/* MOVIE address macros below are selected verbatim from its authored header. */
__MOVIE_MACROS__
#endif
'''

BOUNDARIES = r'''
#include "fixture.h"
static uintptr_t ram_base, native_base;
static size_t native_size;
static uint32 watch_address, watch_size, watch_accesses;
static const char *diagnostic;
static void (*fatal_observer)(void);
SF_TEST_API void sf_test_bind_ram(void *ram) { ram_base=(uintptr_t)ram; }
SF_TEST_API void sf_test_bind_native_span(void *base,size_t size) { native_base=(uintptr_t)base;native_size=size; }
SF_TEST_API void sf_test_watch(uint32 address,uint32 size) { watch_address=address;watch_size=size;watch_accesses=0;diagnostic=NULL; }
SF_TEST_API uint32 sf_test_watched_accesses(void) { return watch_accesses; }
SF_TEST_API const char *sf_test_last_diagnostic(void) { return diagnostic; }
SF_TEST_API void sf_test_bind_fatal_observer(void (*observer)(void)) { fatal_observer=observer; }
static sint32 contains(uintptr_t base,size_t size,uintptr_t p,size_t width) { return base && p>=base && width<=size && p-base<=size-width; }
void *xport_guest_ptr(uint32 address,size_t width) {
    if (watch_size && address<(uintptr_t)watch_address+watch_size && watch_address<(uintptr_t)address+width) ++watch_accesses;
    if (!ram_base || address<0x80000000u || width>0x200000u || address-0x80000000u>0x200000u-width) return NULL;
    return (void *)(ram_base+address-0x80000000u);
}
sint32 xport_memory_readable(const void *p,size_t n) { return contains(ram_base,0x200000u,(uintptr_t)p,n)||contains(native_base,native_size,(uintptr_t)p,n); }
sint32 xport_memory_pointer_identity(const void *p,size_t n,XportMemoryRegion *region,uint32 *offset) {
    if (!contains(ram_base,0x200000u,(uintptr_t)p,n)) return 0;
    *region=XPORT_MEMORY_DRAM;*offset=(uint32)((uintptr_t)p-ram_base);return 1;
}
size_t VirtualQuery(const void *p,MEMORY_BASIC_INFORMATION *info,size_t n) {
    if (n!=sizeof(*info)||!xport_memory_readable(p,1u)) return 0;
    info->State=MEM_COMMIT;info->Protect=4u;return sizeof(*info);
}
void AcquireSRWLockShared(SRWLOCK *p) { (void)p; }
void ReleaseSRWLockShared(SRWLOCK *p) { (void)p; }
void AcquireSRWLockExclusive(SRWLOCK *p) { (void)p; }
void ReleaseSRWLockExclusive(SRWLOCK *p) { (void)p; }
int sf_test_diagnostic(void *stream,const char *format,...) { (void)stream;diagnostic=format;return 0; }
#ifdef _MSC_VER
void __fastfail(unsigned int);
#pragma intrinsic(__fastfail)
#endif
void sf_test_abort(void) {
    if (fatal_observer) fatal_observer();
#ifdef _MSC_VER
    __fastfail(7u);
#else
    __builtin_trap();
#endif
}
SF_TEST_API uint32 sf_test_actual_movie_dispatch(uint32 target,uint32 argc,const uint32 *args) { return sf_draft_call(target,argc,args); }
'''


def _compiler():
    if os.name != 'nt':
        return ['gcc'], dict(os.environ)
    vswhere = Path(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)')) / 'Microsoft Visual Studio/Installer/vswhere.exe'
    install = subprocess.check_output([str(vswhere), '-latest', '-products', '*', '-requires',
                                      'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath'], text=True).strip()
    versions = sorted((Path(install) / 'VC/Tools/MSVC').iterdir(), key=lambda p: [int(v) for v in p.name.split('.')])
    compiler = versions[-1] / 'bin/Hostx64/x64/cl.exe'
    env = dict(os.environ)
    env['PATH'] = str(compiler.parent) + os.pathsep + env.get('PATH', '')
    return [str(compiler)], env


def build(root=ROOT):
    root = Path(root).resolve()
    source, macros, receipt = production_projection(root)
    header = HEADER.replace('__MOVIE_MACROS__', macros)
    compiler, env = _compiler()
    version = subprocess.run(compiler + ([] if os.name == 'nt' else ['--version']),
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, env=env).stdout
    environment = {k: env.get(k) for k in ['CL', '_CL_', 'INCLUDE', 'CPATH', 'C_INCLUDE_PATH', 'LIB', 'LIBPATH']}
    key = digest((source + header + BOUNDARIES + version + Path(__file__).read_text()
                  + json.dumps(receipt['source_pins'], sort_keys=True) + json.dumps(environment, sort_keys=True)).encode())
    folder = root / 'local/build/overlay_dispatch' / ('windows' if os.name == 'nt' else 'linux') / key
    folder.mkdir(parents=True, exist_ok=True)
    library = folder / ('overlay_dispatch.dll' if os.name == 'nt' else 'overlay_dispatch.so')
    receipt_path = folder / 'receipt.json'
    if library.is_file() and receipt_path.is_file():
        cached = json.loads(receipt_path.read_text())
        expected_sources = {'production_projection.c': source, 'fixture.h': header, 'boundaries.c': BOUNDARIES}
        if (digest(library.read_bytes()) == cached['library_sha256'] and
                all((folder / n).is_file() and (folder / n).read_text() == value for n, value in expected_sources.items())):
            return library, cached
    for name, value in [('fixture.h', header), ('production_projection.c', source), ('boundaries.c', BOUNDARIES)]:
        (folder / name).write_text(value, encoding='utf-8', newline='\n')
    sources = [folder / n for n in ['production_projection.c', 'boundaries.c']]
    logs = []
    if os.name == 'nt':
        objects = []
        for i, path in enumerate(sources):
            obj = folder / (str(i) + '.obj')
            objects.append(obj)
            command = compiler + ['/nologo', '/c', '/TC', '/std:c11', '/W3', '/O2', '/GS-', '/Zl', '/I' + str(folder), str(path), '/Fo:' + str(obj)]
            result = subprocess.run(command, cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            logs.append(result.stdout)
            if result.returncode:
                (folder / 'build.log').write_text('\n'.join(logs))
                raise RuntimeError(result.stdout)
        exports = [*EXPECTED, *('sf_' + n for n in EXPECTED), 'sub_8013E27C', 'sf_draft_guest_ptr', 'sf_draft_guest_address', 'sf_draft_native_pointer']
        command = [str(Path(compiler[0]).parent / 'link.exe'), '/nologo', '/DLL', '/INCREMENTAL:NO', '/NODEFAULTLIB', '/NOENTRY',
                   '/OUT:' + str(library), *('/EXPORT:' + n for n in exports), *(str(p) for p in objects)]
    else:
        command = compiler + ['-shared', '-fPIC', '-std=c11', '-O2', '-I' + str(folder), *(str(p) for p in sources), '-o', str(library)]
    result = subprocess.run(command, cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    logs.append(result.stdout)
    (folder / 'build.log').write_text('\n'.join(logs))
    if result.returncode:
        raise RuntimeError(result.stdout)
    receipt.update(platform='windows' if os.name == 'nt' else 'linux', library_sha256=digest(library.read_bytes()),
                   generated_source_sha256=digest(source.encode()), generated_header_sha256=digest(header.encode()),
                   boundary_source_sha256=digest(BOUNDARIES.encode()), compiler=compiler[0], compiler_version_sha256=digest(version.encode()),
                   actual_runtime_algorithms_compiled_verbatim=True, actual_pointer_bridge_verified=False,
                   limits=['Built source provenance only; execution tests separately certify selected paths.',
                           'US five MOVIE targets only. No source/selection/dispatch claim for other targets, regions, MMIO, invalid memory or concurrency.'])
    receipt_path.write_text(json.dumps(receipt, indent=2) + '\n')
    return library, receipt


def bind_library(path, ram):
    lib = ctypes.CDLL(str(path))
    f = lib.sf_test_bind_ram
    f.argtypes = [ctypes.c_void_p]
    f(ctypes.addressof(ram))
    return lib


def failure_check(case, output, root=ROOT):
    """Child process: actual error functions must reach a terminating boundary."""
    library, provenance = build(root)
    ram = ctypes.create_string_buffer(0x200000)
    lib = bind_library(library, ram)
    kind, name, *extra = case.split(':')
    if name not in EXPECTED:
        raise ValueError('Failure check outside certified selected targets')
    target = EXPECTED[name]
    raw_path = Path(root) / 'analysis/retail-1.0/extracted/BIN/MOVIE.OVL'
    if kind in {'modified', 'wrong'}:
        if not raw_path.is_file():
            raise ValueError('Local original needed for resident-image failure check')
        raw = raw_path.read_bytes()
        if digest(raw) != provenance['raw_input_sha256']:
            raise ValueError('Original MOVIE fingerprint mismatch')
        if kind == 'wrong':
            raw = (Path(root) / 'analysis/retail-1.0/extracted/BIN/PARK.OVL').read_bytes()
            catalog = json.loads((Path(root) / 'config/overlay_scopes.json').read_text())
            park = next(s for s in catalog['versions']['SCUS_942.40_MAIN'] if s['id'] == 'PARK')
            if digest(raw) != park['file_sha256']:
                raise ValueError('Wrong-image PARK fingerprint mismatch')
        ctypes.memmove(ctypes.addressof(ram) + 0x13D630, raw, len(raw))
        if kind == 'modified':
            address = int(extra[0], 0) if extra else target
            if hex(address) not in provenance['guarded_addresses'][hex(target)]:
                raise ValueError('Modification must name an actual selected guard word')
            ctypes.c_ubyte.from_buffer(ram, address - 0x80000000).value ^= 1
    watch = EFFECTS[list(EXPECTED).index(name)]
    lib.sf_test_watch.argtypes = [ctypes.c_uint32, ctypes.c_uint32]
    lib.sf_test_watch(watch, 4)
    before = bytes(ram)
    lib.sf_test_watched_accesses.restype = ctypes.c_uint32
    lib.sf_test_last_diagnostic.restype = ctypes.c_char_p
    output = Path(output).resolve()
    if not output.is_relative_to((Path(root) / 'local').resolve()):
        raise ValueError('Failure evidence must stay in ignored local/')

    @ctypes.CFUNCTYPE(None)
    def fatal():
        diagnostic = lib.sf_test_last_diagnostic()
        record = dict(case=case, terminated=True, diagnostic_format=diagnostic.decode() if diagnostic else None,
                      RAM_unchanged=bytes(ram) == before, watched_guest_accesses=lib.sf_test_watched_accesses())
        record['rejected_before_guest_effects'] = record['RAM_unchanged'] and record['watched_guest_accesses'] == 0
        output.write_text(json.dumps(record, indent=2) + '\n')
        os._exit(86)

    lib.sf_test_bind_fatal_observer.argtypes = [ctypes.c_void_p]
    lib.sf_test_bind_fatal_observer(ctypes.cast(fatal, ctypes.c_void_p))
    call = lib.sf_test_actual_movie_dispatch
    call.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32)]
    call.restype = ctypes.c_uint32
    argc = int(name in {'MovieSetStreamBufferNumSectors', 'Movie_DecDCTBufSize'})
    args = (ctypes.c_uint32 * 1)(0x80020000 if name == 'Movie_DecDCTBufSize' else 7)
    if kind == 'arity':
        argc, args = 0, None
    call(target, argc, args if argc else None)
    output.write_text(json.dumps(dict(case=case, terminated=False, rejected_before_guest_effects=False)) + '\n')
    return 1


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--failure')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    if args.failure:
        if args.output is None:
            parser.error('--failure requires --output')
        raise SystemExit(failure_check(args.failure, args.output))
    path, provenance = build()
    print(json.dumps(dict(library=str(path), receipt=provenance), indent=2))
