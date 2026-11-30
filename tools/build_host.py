"""Compile the authored C for differential tests; not a PS1 game build."""
import os
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def build():
    out = ROOT / 'local/build'
    out.mkdir(parents=True, exist_ok=True)
    if os.name == 'nt':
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
        # These leaf routines need no CRT. A tiny authored test-only header
        # set lets verification run even if the Windows SDK is not installed.
        objects = []
        for source in ['src/recovered/camera.c', 'src/recovered/texture.c', 'src/xport/recovered/camera.c', 'src/xport/recovered/texture.c']:
            obj = out / (source.replace('/', '_').replace('.c', '.obj'))
            subprocess.run([str(compiler), '/nologo', '/c', '/TC', '/std:c11', '/W4', '/WX', '/O2', '/GS-', '/Zl', '/DSF_HOST_TEST',
                            '/Itools/host_compat', '/Iinclude', source, '/Fo:' + str(obj)], cwd=ROOT, env=env, check=True)
            objects.append(str(obj))
        subprocess.run([str(compiler.parent / 'link.exe'), '/nologo', '/DLL', '/INCREMENTAL:NO', '/NODEFAULTLIB', '/NOENTRY',
                        '/OUT:' + str(out / 'sf_recovered.dll'), *objects], cwd=ROOT, env=env, check=True)
        return out / 'sf_recovered.dll'
    compiler = shutil.which('cc') or shutil.which('clang') or shutil.which('gcc')
    if compiler is None:
        raise RuntimeError('A C compiler is required for host tests')
    target = out / 'libsf_recovered.so'
    subprocess.run([compiler, '-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-fPIC', '-shared', '-Iinclude', '-Itools/host_compat', 'src/recovered/camera.c', 'src/recovered/texture.c', 'src/xport/recovered/camera.c', 'src/xport/recovered/texture.c', '-o', str(target)], cwd=ROOT, check=True)
    return target


if __name__ == '__main__':
    print(build())
