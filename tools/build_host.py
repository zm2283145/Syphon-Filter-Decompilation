"""Compile the authored C for differential tests; not a PS1 game build."""
import os
import json
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def selected_bridge_source(out, stub_activation=False):
    """Compile the actual verified production bodies without unfinished drafts.

    Selection is by function name; bodies are copied verbatim from tracked C.
    The generated test translation unit stays in ignored local/build/.
    """
    from organize_xport import functions
    manifest = json.loads((ROOT / 'config/recovered_functions.json').read_text())
    requested = {'sf_' + f['name'] for f in manifest['functions']}
    if stub_activation:
        requested.discard('sf_CameraActivate')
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


def build(stub_activation=False):
    """Default uses real recovered callees; optional DLL isolates caller contracts.

    The optional variant removes only CameraActivate's native/guest definitions
    so the explicit helper can supply arbitrary ABI responses and mutations.
    Retained production bodies are unchanged. Its output is kept separate from
    the normal library, including on Windows where loaded DLLs cannot be relinked.
    """
    from organize_xport import functions
    out = ROOT / ('local/build/caller_contract' if stub_activation else 'local/build')
    out.mkdir(parents=True, exist_ok=True)
    bridge = selected_bridge_source(out, stub_activation)
    sources, removed = [], 0
    for path in sorted((ROOT / 'src/recovered').glob('*.c')):
        text = path.read_text()
        excluded = [f for f in functions(text) if stub_activation and f['name'] == 'CameraActivate']
        if excluded:
            for fn in reversed(excluded):
                text = text[:fn['start']] + text[fn['end']:]
                removed += 1
            target = out / path.name
            target.write_text(text, newline='\n')
            sources.append(str(target))
        else:
            sources.append(str(path.relative_to(ROOT)))
    if stub_activation and removed != 1:
        raise ValueError('Caller-contract build must replace exactly one recovered activation body')
    sources += [str(bridge), 'tools/host_compat/calls.c']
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
                            *(['/DSF_CALLER_CONTRACT_TEST'] if stub_activation else []),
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
                    *(['-DSF_CALLER_CONTRACT_TEST'] if stub_activation else []), *sources, '-o', str(target)], cwd=ROOT, check=True)
    return target


if __name__ == '__main__':
    print(build())
