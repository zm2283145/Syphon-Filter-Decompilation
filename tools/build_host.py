"""Compile the authored C for differential tests; not a PS1 game build."""
import os
import json
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def selected_bridge_source(out, stubbed=()):
    """Compile the actual verified production bodies without unfinished drafts.

    Selection is by function name; bodies are copied verbatim from tracked C.
    The generated test translation unit stays in ignored local/build/.
    """
    from organize_xport import functions
    manifest = json.loads((ROOT / 'config/recovered_functions.json').read_text())
    requested = {'sf_' + f['name'] for f in manifest['functions']}
    requested -= {'sf_' + name for name in stubbed}
    requested.add('sf_recovered_callbacks')
    selected = {}
    for path in sorted((ROOT / 'src/xport').rglob('*.c')):
        text = path.read_text()
        for function in functions(text):
            name = function['name']
            if name not in requested:
                continue
            if name in selected:
                raise ValueError(f'Duplicate verified implementation: {name}')
            selected[name] = text[function['start']:function['end']]
    if requested != selected.keys():
        raise ValueError(f'Missing verified implementations: {requested - selected.keys()}')
    target = out / 'selected_bridge.c'
    target.write_text('#include "game_draft.h"\n\n' + '\n\n'.join(selected.values()) + '\n', newline='\n')
    return target


def build(stub_activation=False, stub_default_mode=False, prototype=False, stub_finish_mode=False, stub_move_leaves=False):
    """Default uses real recovered callees; optional DLL isolates caller contracts.

    Optional variants remove explicitly selected native/guest definitions so
    helpers can supply arbitrary ABI responses and mutations. Prototype mode
    selects the observed older priority limit; retail remains the default.
    stub_move_leaves isolates the dispatcher by replacing the two recovered
    read/write leaves and orientation dispatcher; normal builds retain them.
    Retained production bodies are unchanged. Its output is kept separate from
    the normal library, including on Windows where loaded DLLs cannot be relinked.
    """
    from organize_xport import functions
    if stub_activation:
        stub_default_mode = True
    stubbed = ({'CameraActivate'} if stub_activation else set()) | ({'GameCameraSetModeDefault'} if stub_default_mode else set()) | ({'sub_8001C838'} if stub_finish_mode else set())
    if stub_move_leaves:
        stubbed |= {'sub_80018CFC', 'sub_80018D68', 'sub_80018C6C'}
    variant = '_'.join(part for part in ['prototype' if prototype else '', 'caller_contract' if stub_activation else 'default_mode_contract' if stub_default_mode else '', 'finish_contract' if stub_finish_mode else '', 'move_contract' if stub_move_leaves else ''] if part)
    if prototype and (stub_activation or stub_default_mode):
        raise ValueError('Prototype contract builds currently support only the finish dependency')
    out = ROOT / 'local/build' / variant
    out.mkdir(parents=True, exist_ok=True)
    bridge = selected_bridge_source(out, stubbed)
    sources, removed = [], []
    for path in sorted((ROOT / 'src/recovered').glob('*.c')):
        text = path.read_text()
        excluded = [f for f in functions(text) if f['name'] in stubbed]
        if excluded:
            for fn in reversed(excluded):
                text = text[:fn['start']] + text[fn['end']:]
                removed.append(fn['name'])
            target = out / path.name
            target.write_text(text, newline='\n')
            sources.append(str(target))
        else:
            sources.append(str(path.relative_to(ROOT)))
    if sorted(removed) != sorted(stubbed):
        raise ValueError('Contract build must replace exactly the selected recovered bodies')
    sources += [str(bridge), 'tools/host_compat/calls.c', 'tools/host_compat/camera_move_calls.c', 'tools/host_compat/camera_orientation_calls.c', 'tools/host_compat/camera_frame_calls.c']
    defines = (['SF_CALLER_CONTRACT_TEST'] if stub_activation else []) + (['SF_DEFAULT_MODE_CONTRACT_TEST'] if stub_default_mode else []) + (['SF_PROTOTYPE_19981111'] if prototype else []) + (['SF_FINISH_MODE_CONTRACT_TEST'] if stub_finish_mode else [])
    if stub_move_leaves:
        defines.append('SF_MOVE_CONTRACT_TEST')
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
        # Authored test headers/runtime helpers let these selected routines
        # run without the CRT or Windows SDK. Unknown callees stay explicit.
        objects = []
        for index, source in enumerate(sources):
            obj = out / f'verified_{index}.obj'
            subprocess.run([str(compiler), '/nologo', '/c', '/TC', '/std:c11', '/W4', '/WX', '/O2', '/GS-', '/Zl', '/DSF_HOST_TEST',
                            *['/D' + name for name in defines],
                            '/Itools/host_compat', '/Iinclude', source, '/Fo:' + str(obj)], cwd=ROOT, env=env, check=True)
            objects.append(str(obj))
        subprocess.run([str(compiler.parent / 'link.exe'), '/nologo', '/DLL', '/INCREMENTAL:NO', '/NODEFAULTLIB', '/NOENTRY',
                        '/OUT:' + str(out / 'sf_recovered.dll'), *objects], cwd=ROOT, env=env, check=True)
        return out / 'sf_recovered.dll'
    compiler = shutil.which('cc') or shutil.which('clang') or shutil.which('gcc')
    if compiler is None:
        raise RuntimeError('A C compiler is required for host tests')
    target = out / 'libsf_recovered.so'
    subprocess.run([compiler, '-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-fPIC', '-shared', '-Iinclude', '-Itools/host_compat',
                    *['-D' + name for name in defines], *sources, '-o', str(target)], cwd=ROOT, check=True)
    return target


if __name__ == '__main__':
    print(build())
