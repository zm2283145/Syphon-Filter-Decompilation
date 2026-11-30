"""Enforce a source-only Git index, including files added with git add -f."""
import argparse
from pathlib import PurePosixPath
import subprocess

ROOT_FILES = {'.gitignore', '.gitattributes', 'README.md', 'LICENSE', 'pyproject.toml'}
DIRECTORIES = {'src', 'include', 'tools', 'tests', 'docs', 'config', '.github', '.githooks'}
EXTENSIONS = {'.c', '.h', '.py', '.md', '.toml', '.json', '.yml', '.yaml', '.sln', '.vcxproj', '.sh'}


def validate(path, content):
    p = PurePosixPath(path)
    if path not in ROOT_FILES:
        if not p.parts or p.parts[0] not in DIRECTORIES:
            return 'outside the authored source/documentation directories'
        if p.suffix.lower() not in EXTENSIONS and path != '.githooks/pre-commit':
            return 'extension is not permitted for source-only commits'
    if any(part in {'__pycache__', '.pytest_cache', 'extracted', 'iso', 'orig', 'analysis', 'local', 'reference'} for part in p.parts):
        return 'local inputs or generated game analysis cannot be committed'
    if len(content) > 1024 * 1024:
        return 'unexpectedly large source file (limit: 1 MiB)'
    if b'\0' in content:
        return 'binary content detected'
    try:
        content.decode('utf-8-sig')
    except UnicodeDecodeError:
        return 'file is not UTF-8 text'
    if content.startswith((b'PS-X EXE', b'\x7fELF', b'7z\xbc\xaf\x27\x1c', b'PK\x03\x04')):
        return 'game executable or archive signature detected'
    return None


def check(cwd=None):
    result = subprocess.run(['git', 'ls-files', '--stage', '-z'], cwd=cwd, check=True, capture_output=True)
    failures = []
    for record in result.stdout.split(b'\0'):
        if not record:
            continue
        meta, raw_path = record.split(b'\t', 1)
        mode, oid, stage = meta.decode().split()
        path = raw_path.decode('utf-8')
        if mode not in {'100644', '100755'} or stage != '0':
            failures.append((path, 'symlink, submodule or unmerged index entry is not allowed'))
            continue
        content = subprocess.check_output(['git', 'cat-file', 'blob', oid], cwd=cwd)
        error = validate(path, content)
        if error:
            failures.append((path, error))
    return failures


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--staged', action='store_true', help='check the complete Git index, which is also the next commit')
    ap.parse_args()
    errors = check()
    for path, error in errors:
        print(f'REJECT {path}: {error}')
    if errors:
        raise SystemExit(1)
    print('Source-only index check passed.')
