"""Compile the authored C for differential tests; not a PS1 game build."""
import os
import argparse
import json
import shutil
import subprocess
from pathlib import Path
from host_build_cache import LibraryCache, input_key
from frame_matrix_profiles import frame_matrix_profile
from overlay_inventory import load_inventory
import source_units

ROOT = Path(__file__).resolve().parents[1]

# Host test hooks that stay in place when the real body is matched (integrator, 2026-12-03).
# tools/host_compat/hog_sdk_dependencies.c owns sf_EGSFileOpen/Read/Close (hog hook kinds 6/4/5) and
# tools/host_compat/game_control_calls.c owns EGSDisplayAddAnim/sf_EGSDisplayAddAnim (game-control hook
# kind 5). The matched bodies are PS1 (ByteMatch) sources only: the host build drops them and never
# selects their sf_ guest wrappers, so every hog/game-control test keeps its hook.
HOST_TEST_HOOKS = frozenset({'EGSFileOpen', 'EGSFileRead', 'EGSFileClose', 'EGSDisplayAddAnim'})


def write_generated(path, text):
    # Avoid truncating identical generated inputs while another process reads
    # them, and keep warm builds from rewriting every selected translation unit.
    if path.exists() and path.read_text() == text:
        return
    temporary = path.with_name(path.name + f'.{os.getpid()}.tmp')
    temporary.write_text(text, newline='\n')
    temporary.replace(path)


def run_msvc_link(linker, arguments, directory, environment):
    response = directory / 'link.rsp'
    write_generated(response, '\n'.join(subprocess.list2cmdline([argument]) for argument in arguments) + '\n')
    subprocess.run([str(linker), '@' + str(response)], cwd=ROOT, env=environment, check=True)


def overlay_host_entries():
    """US overlay host selection stays separate from the core/prototype registry."""
    path = ROOT / 'config/overlay_matching.json'
    if not path.is_file():
        return []
    catalog = load_inventory('config/overlay_matching.json', ROOT)
    if catalog.get('schema_version') != 1:
        raise ValueError('Unsupported host overlay inventory')
    entries = []
    for bank in catalog['versions'].get('SCUS_942.40_MAIN', []):
        for entry in bank['functions']:
            if entry['guest_name'] != 'sf_' + entry['name']:
                raise ValueError('Unexpected overlay guest alias')
            for key, folder in [('native_source', 'src/overlays'), ('guest_source', 'src/xport')]:
                candidate = (ROOT / entry[key]).resolve()
                if not candidate.is_relative_to((ROOT / folder).resolve()) or not candidate.is_file():
                    raise ValueError('Overlay host source is outside its authored source folder')
            if entry.get('external_functions'):
                # Host bridge adapters for overlay callees are not reviewed yet;
                # such guests remain PS1-matching-only until an adapter exists.
                continue
            entries.append(entry)
    if len({entry['name'] for entry in entries}) != len(entries):
        raise ValueError('Duplicate overlay host function')
    return entries


def overlay_host_headers():
    path = ROOT / 'config/overlay_matching.json'
    if not path.is_file():
        return []
    catalog = load_inventory('config/overlay_matching.json', ROOT)
    return sorted({bank['header'].removeprefix('include/') for bank in catalog['versions'].get('SCUS_942.40_MAIN', [])})


def host_unused_input_scope(body, name):
    # Keep the accepted C's unused first ABI word unchanged. These host-only
    # diagnostics surround the function; they never enter PS1 compilation.
    if name != 'sf_NPCPathDeltaToAction':
        return body
    begin = ('#if defined(_MSC_VER)\n#pragma warning(push)\n#pragma warning(disable:4100)\n'
             '#elif defined(__GNUC__)\n#pragma GCC diagnostic push\n'
             '#pragma GCC diagnostic ignored "-Wunused-parameter"\n#endif\n')
    end = ('\n#if defined(_MSC_VER)\n#pragma warning(pop)\n'
           '#elif defined(__GNUC__)\n#pragma GCC diagnostic pop\n#endif')
    return begin + body + end


def selected_bridge_source(out, stubbed=(), real_root0=False, root0_gte_contract=False,
                           prototype=False, linear3_contract=False, value_root_contract=False,
                           trig_caller_contract=False):
    """Select exact guest bodies and explicit host-only numeric candidates.

    Host-only candidates override only their named legacy implementations.
    Explicit production-enabled behavior entries select their one canonical
    port body; this does not make them eligible for exact matching slots.
    """
    from organize_xport import functions
    manifest = json.loads((ROOT / 'config/recovered_functions.json').read_text())
    behavior = json.loads((ROOT / 'config/behavior_recovered_functions.json').read_text())
    overrides = {}
    production_behavior = {}
    for entry in behavior['functions']:
        required = entry.get('host_profile_required')
        if required not in (None, 'real_root0'):
            raise ValueError('Unknown host behavior profile: ' + str(required))
        enabled = entry.get('production_guest_enabled', False)
        if type(enabled) is not bool:
            raise ValueError('Production behavior flag must be a boolean')
        if enabled and (required or entry.get('matching') is not False or entry.get('matching_slot_eligible') is not False):
            raise ValueError('Production behavior requires an explicit nonmatching default-profile entry')
        if required and not real_root0:
            continue
        if enabled:
            path = (ROOT / entry['guest_candidate_source']).resolve()
            if not path.is_relative_to((ROOT / 'src/xport').resolve()) or not path.is_file():
                raise ValueError('Production behavior source must be an existing port source')
            production_behavior['sf_' + entry['name']] = path
            continue
        path = (entry['optional_gte_contract_candidate']
                if required and root0_gte_contract else entry['guest_candidate_source'])
        overrides['sf_' + entry['name']] = (ROOT / path).resolve()
    all_exact_names = {'sf_' + f['name'] for f in manifest['functions']}
    if all_exact_names & (overrides.keys() | production_behavior.keys()):
        raise ValueError('Exact and nonmatching classifications overlap')
    exact_names = set()
    for entry in manifest['functions']:
        enabled = entry.get('host_prototype_enabled', True)
        if type(enabled) is not bool:
            raise ValueError('Host prototype capability must be a boolean')
        if not enabled:
            if entry.get('prototype') is not None or entry.get('prototype_status') not in {
                    'unidentified_counterpart', 'changed_implementation', 'not_targeted'}:
                raise ValueError('Only explicitly scoped retail-only entries may omit a prototype host body')
            if prototype:
                continue
        exact_names.add('sf_' + entry['name'])
    overlay_owners = {entry['guest_name']: (ROOT / entry['guest_source']).resolve()
                      for entry in overlay_host_entries()} if not prototype else {}
    if overlay_owners.keys() & (all_exact_names | overrides.keys() | production_behavior.keys()):
        raise ValueError('Overlay and core host classifications overlap')
    requested = exact_names | overrides.keys() | production_behavior.keys() | overlay_owners.keys()
    requested -= {'sf_' + name for name in set(stubbed) | HOST_TEST_HOOKS}
    # The hog I/O harness intercepts guest frees. Its native counterpart still builds.
    requested.discard('sf_EGSMemFree')
    requested.add('sf_recovered_callbacks')
    # Verified callers reach the retail-only PlayingXA guest body (main-b) directly and through the
    # sub_800C60B4 host alias; link it in every mode, including the prototype build.
    if 'sf_PlayingXA' in all_exact_names:
        requested.add('sf_PlayingXA')
    if 'sf_SysSoundIsXAPlaying' in requested:
        # Reference-only existing getter, not another exact matching entry.
        requested.add('sub_800C60B4')
    # sub_80087FE4: callee of sf_CollisionNegateYValues and of the verified
    # FriendlyGobj(Un)NegateFaceListYs C bodies, which are linked in every host build.
    if 'sf_CollisionNegateYValues' in requested or {
            'sf_FriendlyGobjNegateFaceListYs', 'sf_FriendlyGobjUnNegateFaceListYs'} & all_exact_names:
        requested.add('sub_80087FE4')
    if 'sf_EGSMathINT_SolveLinear3VectorEquationForParameters' in requested and not linear3_contract:
        # Existing production backend and its local helpers, not exact solver C.
        requested.update({'sf_math_linear3_provider', 'sub_800DA628',
                          'sf_da628_magnitude', 'sf_da628_maximum', 'sf_da628_shift'})
    if {'sf_EGSMathFIX_ValueSquareRoot', 'sf_EGSMathINT_ValueSquareRoot'} & requested and not value_root_contract:
        requested.update({'sf_math_square_root12_provider', 'sf_math_square_root0_provider'})
    if {'sf_EGSMath_ValueArctan', 'sf_EGSMath_ValueSin', 'sf_EGSMath_ValueCos'} & requested and not trig_caller_contract:
        requested.update({'sf_math_arctan_provider', 'sf_math_sin_provider', 'sf_math_cos_provider'})
    selected = {}
    paths = sorted((ROOT / 'src/xport').rglob('*.c')) + sorted(set(overrides.values()))
    for path in paths:
        text = path.read_text()
        for fn in functions(text):
            name = fn['name']
            if name in overrides and path.resolve() != overrides[name]:
                continue
            if name not in requested:
                continue
            if name in production_behavior and path.resolve() != production_behavior[name]:
                raise ValueError('Unexpected production behavior owner: ' + name)
            if name in overlay_owners and path.resolve() != overlay_owners[name]:
                raise ValueError('Unexpected overlay guest owner: ' + name)
            if name in selected:
                raise ValueError(f'Duplicate verified implementation: {name}')
            selected[name] = host_unused_input_scope(text[fn['start']:fn['end']], name)
    if requested != selected.keys():
        raise ValueError(f'Missing verified implementations: {requested - selected.keys()}')
    target = out / 'selected_bridge.c'
    overlay_headers = ''.join('#include "' + h + '"\n' for h in overlay_host_headers()) if overlay_owners else ''
    overlay_headers += '#include "sf/frame_transform.h"\n'
    write_generated(target, '#include "game_draft.h"\n#include "sf/recovered.h"\n#include "sf/upstream_reuse_context.h"\n' + overlay_headers + '\n' + '\n\n'.join(selected.values()) + '\n')
    return target


def build(stub_activation=False, stub_default_mode=False, prototype=False,
          stub_finish_mode=False, stub_move_leaves=False, stub_frame_copy=False,
          use_cache=True, stub_frame_sdk=False, stub_setter_math=False,
          stub_orientation_setters=False, scalar_traps=False, stub_modulus=False,
          stub_magnitude=False, numeric_contract=False, numeric_traps=False,
          real_sprite_xy=False, real_root0=False, root0_gte_contract=False,
          stub_axes_rotation=False, stub_stream_remove=False,
          stub_frame_positions=False, stub_texture_hog=False,
          stub_get_matrix=False, sdk_math_contract=False, get_matrix_contract=False,
          hog_open_contract=False, hog_open_real_size=False, linear3_contract=False,
          value_root_contract=False, trig_caller_contract=False,
          stub_transform_point=False):
    """Default uses real recovered callees; optional DLL isolates caller contracts.

    Optional variants remove explicitly selected native/guest definitions so
    helpers can supply arbitrary ABI responses and mutations. Prototype mode
    selects the observed older priority limit; retail remains the default.
    stub_move_leaves isolates the dispatcher by replacing the two recovered
    read/write leaves and orientation dispatcher; normal builds retain them.
    stub_frame_sdk isolates old frame caller contracts from real SDK matrix
    dereferences; stub_frame_copy additionally replaces the position update.
    stub_orientation_setters retains the earlier movement-caller contracts;
    stub_setter_math isolates the new setters from scalar/angle numerics.
    scalar_traps alone installs an armed, non-returning abort interception;
    normal profiles fail fast on unexpected arithmetic traps. stub_modulus
    retains the separate scalar caller's arbitrary-output dependency contract.
    real_sprite_xy composes MultiCreate with the recovered coordinate helper;
    normal profiles retain the independent arbitrary-output caller contract.
    linear3_contract replaces only the new transpose caller's provider boundary;
    normal profiles retain the unchanged nonmatching production US solver.
    value_root_contract replaces only the two value-wrapper SDK boundaries;
    normal profiles keep the existing production adapters and host SDK selections.
    trig_caller_contract replaces only the three trigonometric caller adapters;
    normal profiles keep the existing SDK/host boundaries, not algorithm proof.
    real_root0 opts into the separate nonmatching numerical candidate and its
    armed test boundary; root0_gte_contract selects its observed port-API variant.
    stub_axes_rotation isolates axis getters from the real matrix caller.
    stub_transform_point retains the explicit arbitrary Point provider for
    existing SetPosition caller tests; normal builds select the recovered caller.
    stub_frame_positions retains arbitrary Get/SetPosition responses for Move
    caller tests; normal builds retain the recovered position implementations.
    stub_stream_remove replaces only stream dependency adapters with explicit
    mutation contracts; the canonical list implementation remains available.
    stub_texture_hog intercepts only the texture-facing archive adapter; both
    canonical archive lookups remain real in every profile.
    Retained production bodies are unchanged. Its output is kept separate from
    the normal library, including on Windows where loaded DLLs cannot be relinked.
    """
    from organize_xport import functions
    if hog_open_real_size and not hog_open_contract:
        raise ValueError('Real-size Hog contract requires hog_open_contract')
    if stub_setter_math:
        stub_get_matrix = True
    matrix_profile = frame_matrix_profile(caller_contract=stub_get_matrix, sdk_math_contract=sdk_math_contract, getter_math_contract=get_matrix_contract)
    if root0_gte_contract and not real_root0:
        raise ValueError('GTE Root0 contract requires real_root0')
    if real_root0 and numeric_contract:
        raise ValueError('Real Root0 and arbitrary vector contracts are separate profiles')
    if real_root0:
        numeric_traps = True
    if stub_activation:
        stub_default_mode = True
    stubbed = ({'CameraActivate'} if stub_activation else set()) | ({'GameCameraSetModeDefault'} if stub_default_mode else set()) | ({'GameCameraRequestJoystickMode'} if stub_finish_mode else set())
    stubbed |= set(matrix_profile['stubbed'])
    if stub_move_leaves:
        stubbed |= {'CameraMoveReadValue', 'CameraMoveWriteValue', 'sub_80018C6C'}
    if stub_frame_copy:
        stubbed.add('CameraUpdatePositionState')
        stub_frame_sdk = True
    if stub_frame_sdk:
        stubbed |= {'EGSFrameGetOrientation', 'CameraTransformPointLevel'}
    if stub_transform_point or stub_frame_sdk:
        stubbed.add('EGSFrameTransformPoint')
    if stub_setter_math:
        stubbed |= {'CameraWrapAngle', 'CameraUnwrapAngleNear', 'EGSGeometryFIX_VectorGetAngleFromXZPlane', 'EGSGeometry_VectorGetXZAngleFromZAxis'}
    if stub_orientation_setters:
        stubbed |= {'CameraMoveSetVectorClamped', 'CameraMoveSetAngleClamped', 'CameraMoveSetAngleFromDirection'}
    if stub_frame_positions:
        stubbed |= {'EGSFrameGetPosition','EGSFrameSetPosition'}
    if stub_axes_rotation:
        stubbed.add('EGSFrameGetRotationMatrix')
    if stub_modulus:
        stubbed.add('EGSMath_ValueModulus')
        scalar_traps = True
    if not real_root0:
        stubbed.add('SquareRoot0')
    if stub_magnitude:
        stubbed.add('EGSMathFIX_VectorGetXZComponent')
    if numeric_contract:
        stubbed |= {'EGSMathFIXMul', 'SquareRoot12'}
    variant = '_'.join(part for part in [
        'trig_caller_contract' if trig_caller_contract else '',
        'value_root_contract' if value_root_contract else '',
        'linear3_contract' if linear3_contract else '',
        'hog_open_real_size' if hog_open_real_size else 'hog_open_contract' if hog_open_contract else '',
        matrix_profile['suffix'],
        'real_root0_gte' if root0_gte_contract else 'real_root0' if real_root0 else '',
        'magnitude_contract' if stub_magnitude else '',
        'vector_contract' if numeric_contract else '',
        'numeric_traps' if numeric_traps else '',
        'real_sprite_xy' if real_sprite_xy else '',
        'axes_rotation_contract' if stub_axes_rotation else '',
        'transform_point_contract' if stub_transform_point else '',
        'stream_remove_contract' if stub_stream_remove else '',
        'frame_positions_contract' if stub_frame_positions else '',
        'texture_hog_contract' if stub_texture_hog else '',
        'prototype' if prototype else '',
        'caller_contract' if stub_activation else 'default_mode_contract' if stub_default_mode else '',
        'finish_contract' if stub_finish_mode else '',
        'move_contract' if stub_move_leaves else '',
        'frame_copy_contract' if stub_frame_copy else 'frame_contract' if stub_frame_sdk else '',
        'setters_math_contract' if stub_setter_math else '',
        'orientation_contract' if stub_orientation_setters else '',
        'scalar_traps' if scalar_traps else '',
        'modulus_contract' if stub_modulus else '',
    ] if part)
    if prototype and (stub_activation or stub_default_mode):
        raise ValueError('Prototype activation/default-mode contract builds are unsupported')
    out = ROOT / 'local/build' / variant
    out.mkdir(parents=True, exist_ok=True)
    bridge = selected_bridge_source(out, stubbed, real_root0, root0_gte_contract,
                                    prototype=prototype, linear3_contract=linear3_contract,
                                    value_root_contract=value_root_contract,
                                    trig_caller_contract=trig_caller_contract)
    sources, removed = [], []
    # Each compiler unit is rebuilt from its module parts (tools/source_units.py) and compiled whole.
    # Prototype builds leave out the units that define retail overlay host functions.
    owners = source_units.function_sources(ROOT)
    retail_overlay_units = {owners[entry['name']][1] for entry in overlay_host_entries()}
    (out / 'units').mkdir(exist_ok=True)
    for stem, text in sorted(source_units.units(ROOT).items()):
        if prototype and stem in retail_overlay_units:
            continue
        for fn in reversed([f for f in functions(text) if f['name'] in stubbed or f['name'] in HOST_TEST_HOOKS]):
            text = text[:fn['start']] + text[fn['end']:]
            if fn['name'] in stubbed:
                removed.append(fn['name'])
        target = out / 'units' / (stem + '.c')
        write_generated(target, text)
        sources.append(str(target))
    if sorted(removed) != sorted(stubbed):
        raise ValueError('Contract build must replace exactly the selected recovered bodies')
    sources += [str(bridge), 'tools/host_compat/calls.c', 'tools/host_compat/camera_move_calls.c', 'tools/host_compat/camera_frame_calls.c']
    if stub_orientation_setters:
        sources.append('tools/host_compat/camera_orientation_calls.c')
    sources += ['tools/host_compat/'+name for name in ['setter_math_calls.c', 'setter_math_guest_calls.c', 'angle_math_calls.c', 'angle_math_guest_calls.c']]
    sources += ['tools/host_compat/'+name for name in ['sdk_get_position_calls.c', 'sdk_rotation_calls.c', 'sdk_math_guest_calls.c', 'sdk_contract_support.c']]
    sources += matrix_profile['sources']
    sources.append('tools/host_compat/interface_calls.c')
    sources.append('tools/host_compat/reference_calls.c')
    sources.append('tools/host_compat/game_control_calls.c')
    sources.append('src/xport/recovered/game_control_dependencies.c')
    if linear3_contract:
        sources.append('tools/host_compat/math_linear3_contract.c')
    if value_root_contract:
        sources.append('tools/host_compat/math_square_root_contract.c')
    if trig_caller_contract:
        sources.append('tools/host_compat/math_trig_contract.c')
    sources.append('tools/host_compat/collision_box_calls.c')
    sources.append('tools/host_compat/particle_state.c')
    sources.append('tools/host_compat/npc_pointer.c')
    sources += ['tools/host_compat/hog_calls.c','src/xport/recovered/hog_dependencies.c']
    sources += ['tools/host_compat/hog_sdk_dependencies.c',
                'tools/host_compat/hog_open_forwarding.c',
                'tools/host_compat/hog_close_forwarding.c']
    if hog_open_contract:
        sources += ['tools/host_compat/hog_open_contract.c',
                    'tools/host_compat/hog_close_contract.c']
    else:
        sources += ['src/xport/recovered/hog_open_dependencies.c',
                    'src/xport/recovered/hog_close_dependencies.c']
    sources += ['tools/host_compat/creation_calls.c','tools/host_compat/creation_forwarding.c','src/xport/recovered/creation_dependencies.c']
    sources += ['tools/host_compat/stream_calls.c', 'src/xport/recovered/stream_dependencies.c']
    if stub_axes_rotation:
        sources.append('tools/host_compat/axes_contract.c')
    if stub_frame_positions:
        sources.append('tools/host_compat/frame_positions_contract.c')
    sources += ['tools/host_compat/sprite_globals.c', 'tools/host_compat/multi_calls.c', 'tools/host_compat/list_calls.c', 'tools/host_compat/list_followup_calls.c', 'tools/host_compat/texture_calls.c', 'tools/host_compat/list_remove_calls.c', 'src/xport/recovered/list_remove_compat.c']
    sources.append('tools/host_compat/transform_calls.c')
    sources.append('tools/host_compat/main_b_calls.c')
    sources.append('src/xport/recovered/npc_delta_dependencies.c')
    if not real_root0:
        sources.append('src/xport/recovered/vector_dependencies.c')
    else:
        sources.append('tools/host_compat/root0_trace.c')
    sources += ['tools/host_compat/numeric_view.c',
                'tools/host_compat/numeric_trace.c', 'tools/host_compat/vector_math_calls.c',
                'tools/host_compat/vector_math_guest_calls.c']
    sources.append('tools/host_compat/numeric_catcher.c' if numeric_traps else 'tools/host_compat/numeric_abort.c')
    sources.append('tools/host_compat/scalar_trap_calls.c' if scalar_traps else 'tools/host_compat/scalar_abort.c')
    if stub_modulus:
        sources.append('tools/host_compat/modulus_contract_calls.c')
    if not stub_frame_sdk:
        sources.append('tools/host_compat/sdk_set_position_calls.c')
    defines = (['SF_CALLER_CONTRACT_TEST'] if stub_activation else []) + (['SF_DEFAULT_MODE_CONTRACT_TEST'] if stub_default_mode else []) + (['SF_PROTOTYPE_19981111'] if prototype else []) + (['SF_FINISH_MODE_CONTRACT_TEST'] if stub_finish_mode else [])
    defines += matrix_profile['defines']
    if hog_open_real_size:
        defines.append('SF_HOG_OPEN_REAL_SIZE')
    defines.append('abort=sf_scalar_test_abort')
    if os.name != 'nt':
        defines.append('SF_HOST_TEST')
    if stub_magnitude:
        defines.append('SF_MAGNITUDE_CONTRACT_TEST')
    if numeric_contract:
        defines.append('SF_VECTOR_MATH_CONTRACT_TEST')
    if stub_texture_hog:
        defines.append('SF_TEXTURE_HOG_CONTRACT_TEST')
    if stub_stream_remove:
        defines.append('SF_STREAM_REMOVE_CONTRACT_TEST')
    if real_sprite_xy:
        defines.append('SF_REAL_SPRITE_XY_TEST')
    if real_root0:
        defines.append('SF_ROOT0_CONTRACT_TEST')
    if stub_move_leaves:
        defines.append('SF_MOVE_CONTRACT_TEST')
    if stub_frame_copy:
        defines.append('SF_FRAME_COPY_CONTRACT_TEST')
    if stub_frame_sdk:
        defines.append('SF_FRAME_SDK_CONTRACT_TEST')
    if 'EGSFrameTransformPoint' not in stubbed:
        defines.append('SF_REAL_FRAME_TRANSFORM_POINT')
    if stub_setter_math:
        defines.append('SF_SETTER_MATH_CONTRACT_TEST')
    if os.name == 'nt':
        sources.append('tools/host_compat/memory.c')
        vswhere = Path(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)')) / 'Microsoft Visual Studio/Installer/vswhere.exe'
        if not vswhere.exists():
            raise RuntimeError('MSVC Build Tools with C compiler are required for Windows host tests')
        install = subprocess.check_output([str(vswhere), '-latest', '-products', '*', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath'], text=True).strip()
        if not install:
            raise RuntimeError('No MSVC installation with the C toolchain found')
        versions = sorted((Path(install) / 'VC/Tools/MSVC').iterdir(), key=lambda p: [int(v) for v in p.name.split('.')])
        compiler = versions[-1] / 'bin/Hostx64/x64/cl.exe'
        env = dict(os.environ)
        env['PATH'] = str(compiler.parent) + os.pathsep + env.get('PATH', '')
        compile_options = ['/nologo', '/c', '/TC', '/std:c11', '/W4', '/WX', '/O2', '/GS-', '/Zl', '/DSF_HOST_TEST']
        link_options = ['/nologo', '/DLL', '/INCREMENTAL:NO', '/NODEFAULTLIB', '/NOENTRY']
        tool_files = [compiler, compiler.parent / 'link.exe', compiler.parent / 'c1.dll', compiler.parent / 'c2.dll']
        runtime = versions[-1] / 'lib/x64/vcruntime.lib'
        if scalar_traps or numeric_traps:
            tool_files += [compiler.parent / 'lib.exe', runtime]
        key = input_key(ROOT, sources, defines, tool_files, dict(compile=compile_options, link=link_options), env)
        cache = LibraryCache(out, key, 'sf_recovered.dll', use_cache)
        with cache.locked():
            if cache.reusable():
                return cache.target
            # Authored test headers/runtime helpers let these selected routines
            # run without the CRT or Windows SDK. Unknown callees stay explicit.
            objects = []
            for index, source in enumerate(sources):
                obj = cache.directory / f'verified_{index}.obj'
                subprocess.run([str(compiler), *compile_options,
                                *['/D' + name for name in defines],
                                '/Itools/host_compat', '/Iinclude', source, '/Fo:' + str(obj)], cwd=ROOT, env=env, check=True)
                objects.append(str(obj))
            libraries = []
            if scalar_traps or numeric_traps:
                # Only the explicit scalar trap test profile needs SEH. The
                # declaration/import library is authored; no SDK is required.
                definition = cache.directory / 'kernel32_test.def'
                write_generated(definition, 'LIBRARY KERNEL32.dll\nEXPORTS\nRaiseException\n')
                imports = cache.directory / 'kernel32_test.lib'
                subprocess.run([str(compiler.parent / 'lib.exe'), '/nologo', '/machine:x64',
                                '/def:'+str(definition), '/out:'+str(imports)], cwd=ROOT, env=env, check=True)
                libraries = [str(runtime), str(imports)]
            run_msvc_link(compiler.parent / 'link.exe',
                          [*link_options, '/OUT:' + str(cache.target), *objects, *libraries],
                          cache.directory, env)
            cache.remember()
        return cache.target
    compiler = shutil.which('cc') or shutil.which('clang') or shutil.which('gcc')
    if compiler is None:
        raise RuntimeError('A C compiler is required for host tests')
    options = ['-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-fPIC', '-shared', '-Iinclude', '-Itools/host_compat']
    tool_files = [Path(compiler).resolve()]
    # GCC's driver and actual frontend/linker can be updated independently.
    for name in ['cc1', 'as', 'collect2', 'ld']:
        found = subprocess.check_output([compiler, '-print-prog-name='+name], text=True).strip()
        path = Path(found) if Path(found).is_absolute() else Path(shutil.which(found) or found)
        if path.is_file():
            tool_files.append(path.resolve())
    key = input_key(ROOT, sources, defines, tool_files, options)
    cache = LibraryCache(out, key, 'libsf_recovered.so', use_cache)
    with cache.locked():
        if cache.reusable():
            return cache.target
        subprocess.run([compiler, *options, *['-D' + name for name in defines], *sources, '-o', str(cache.target)], cwd=ROOT, check=True)
        cache.remember()
    return cache.target


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--no-cache', action='store_true', help='Build a fresh isolated host test library')
    args = parser.parse_args()
    print(build(use_cache=not args.no_cache))
