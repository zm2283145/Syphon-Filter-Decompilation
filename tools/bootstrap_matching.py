"""Install pinned open-source matching tools under ignored local/toolchain.

Windows uses the existing Ubuntu-24.04 WSL distribution for GCC and binutils.
Linux runs them natively. Install cpp and binutils-mipsel-linux-gnu through the
distribution package manager first. No Sony SDK or game inputs are downloaded.
"""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import tarfile
import urllib.request

ROOT = Path(__file__).resolve().parents[1]


def linux_run(arguments, **kwargs):
    if os.name == 'nt':
        arguments = ['wsl', '-d', os.environ.get('SF_WSL_DISTRO', 'Ubuntu-24.04'), '--cd', str(ROOT), '--', *arguments]
    return subprocess.run(arguments, cwd=ROOT, check=True, **kwargs)


def download(path, url, sha256):
    if not path.exists():
        path.parent.mkdir(parents=True, exist_ok=True)
        urllib.request.urlretrieve(url, path)
    if hashlib.sha256(path.read_bytes()).hexdigest() != sha256:
        raise ValueError(f'Pinned download checksum mismatch: {path.name}')


def bootstrap():
    config = json.loads((ROOT / 'config/matching_toolchain.json').read_text())
    out = ROOT / 'local/toolchain'
    out.mkdir(parents=True, exist_ok=True)
    for gcc in [config['gcc'], *config.get('additional_compilers', [])]:
        archive = out / (gcc['version'] + '.tar.gz')
        download(archive, gcc['url'], gcc['sha256'])
        destination = out / gcc['version']
        if not (destination / 'cc1').exists():
            destination.mkdir(exist_ok=True)
            with tarfile.open(archive) as tar:
                tar.extractall(destination, filter='data')
        # Reject local compiler modifications as well as corrupted downloads.
        with tarfile.open(archive) as tar:
            member = next(m for m in tar.getmembers() if m.name.removeprefix('./') == 'cc1')
            if hashlib.sha256((destination / 'cc1').read_bytes()).digest() != hashlib.sha256(tar.extractfile(member).read()).digest():
                raise ValueError('GCC cc1 differs from its pinned archive')
        if os.name != 'nt':
            for path in destination.iterdir():
                if path.is_file():
                    path.chmod(path.stat().st_mode | 0o111)
    maspsx = out / 'maspsx'
    pinned = config['maspsx']
    if not maspsx.exists():
        subprocess.run(['git', 'clone', '--config', 'core.autocrlf=false', '--no-checkout', pinned['repository'], str(maspsx)], check=True)
        subprocess.run(['git', '-C', str(maspsx), 'checkout', '--detach', pinned['commit']], check=True)
    actual = subprocess.check_output(['git', '-C', str(maspsx), 'rev-parse', 'HEAD'], text=True).strip()
    if actual != pinned['commit'] or subprocess.check_output(['git', '-C', str(maspsx), 'status', '--porcelain'], text=True).strip():
        raise ValueError('maspsx must be the pinned, unmodified checkout')
    platform = 'windows' if os.name == 'nt' else 'linux'
    objdiff = out / ('objdiff-cli.exe' if os.name == 'nt' else 'objdiff-cli')
    download(objdiff, **config['objdiff'][platform])
    if os.name != 'nt':
        objdiff.chmod(objdiff.stat().st_mode | 0o111)
    linux_run(['python3', '-c', 'import shutil; assert all(shutil.which(n) for n in ["cpp", "mipsel-linux-gnu-as", "mipsel-linux-gnu-ld"])'])
    subprocess.run([str(objdiff), '--version'], cwd=ROOT, check=True)
    return objdiff


if __name__ == '__main__':
    bootstrap()
