"""Enforce a source-only Git index, including files added with git add -f."""
import argparse
import io
from pathlib import PurePosixPath
import subprocess

ROOT_FILES = {'.gitignore', '.gitattributes', 'README.md', 'LICENSE', 'pyproject.toml'}
DIRECTORIES = {'src', 'include', 'tools', 'link', 'tests', 'docs', 'config', 'regional', '.github', '.githooks'}
EXTENSIONS = {'.c', '.h', '.py', '.md', '.toml', '.json', '.yml', '.yaml', '.sln', '.vcxproj', '.sh'}


def validate_path(path):
    p = PurePosixPath(path)
    if path not in ROOT_FILES:
        if not p.parts or p.parts[0] not in DIRECTORIES:
            return 'outside the authored source/documentation directories'
        # Hand-written assembly routines (user decision 2026-12-03) live only in src/asm/.
        asm_source = p.suffix.lower() == '.s' and p.parts[:2] == ('src', 'asm') and len(p.parts) == 3
        if p.suffix.lower() not in EXTENSIONS and path != '.githooks/pre-commit' and not asm_source:
            return 'extension is not permitted for source-only commits'
    if any(part in {'__pycache__', '.pytest_cache', 'extracted', 'iso', 'orig', 'analysis', 'local', 'reference'} for part in p.parts):
        return 'local inputs or generated game analysis cannot be committed'
    return None


def size_limit(path):
    # The staged objdiff report, build ledger and ByteMatch provenance (generated, one row per function/data
    # object) may exceed 1 MiB.
    p = PurePosixPath(path)
    if len(p.parts) == 4 and p.parts[:2] == ('config', 'progress') and p.name in {'report.json', 'build.json', 'provenance.json'}:
        return 8 * 1024 * 1024
    # User decision 2026-12-20: generated regional objdiff reports get the same allowance.
    # Regional ledgers, inventories, proofs and other progress files keep 1 MiB.
    if len(p.parts) == 4 and p.parts[:2] == ('regional', 'progress') and p.name == 'report.json':
        return 8 * 1024 * 1024
    return 1024 * 1024


def validate(path, content):
    if error := validate_path(path):
        return error
    if len(content) > size_limit(path):
        return 'unexpectedly large source file (limit: 1 MiB; 8 MiB for staged progress reports)'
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
    entries = []
    for record in result.stdout.split(b'\0'):
        if not record:
            continue
        meta, raw_path = record.split(b'\t', 1)
        mode, oid, stage = meta.decode().split()
        path = raw_path.decode('utf-8')
        if mode not in {'100644', '100755'} or stage != '0':
            error = 'symlink, submodule or unmerged index entry is not allowed'
        else:
            error = validate_path(path)
        entries.append((path, oid, error))
    # One Git metadata request, rather than a new Git process for each file.
    # Reject forbidden paths/large blobs before requesting any file contents.
    oids = list(dict.fromkeys(oid for _, oid, error in entries if error is None))
    info = {}
    if oids:
        result = subprocess.run(['git', 'cat-file', '--batch-check'], cwd=cwd, check=True,
                                input=''.join(oid+'\n' for oid in oids).encode(), capture_output=True)
        for expected, line in zip(oids, result.stdout.splitlines(), strict=True):
            fields = line.decode().split()
            if len(fields) != 3 or fields[0] != expected or fields[1] != 'blob':
                info[expected] = 'indexed object is missing or is not a blob'
            elif int(fields[2]) > max(size_limit(path) for path, oid, error in entries if oid == expected and error is None):
                info[expected] = 'unexpectedly large source file (limit: 1 MiB; 8 MiB for staged progress reports)'
            else:
                info[expected] = None
    requested = [oid for oid in oids if info[oid] is None]
    errors = {}
    paths = {oid: path for path, oid, error in entries if error is None}
    # Bound each response to at most 64 MiB after the size checks above.
    for start in range(0, len(requested), 64):
        group = requested[start:start+64]
        result = subprocess.run(['git', 'cat-file', '--batch'], cwd=cwd, check=True,
                                input=''.join(oid+'\n' for oid in group).encode(), capture_output=True)
        stream = io.BytesIO(result.stdout)
        for oid in group:
            header = stream.readline().decode().split()
            if len(header) != 3 or header[:2] != [oid, 'blob']:
                raise ValueError('Invalid Git batch blob response')
            size = int(header[2])
            content = stream.read(size)
            if size > size_limit(paths[oid]) or len(content) != size or stream.read(1) != b'\n':
                raise ValueError('Invalid Git batch blob size')
            errors[oid] = validate(paths[oid], content)
        if stream.read():
            raise ValueError('Unexpected trailing Git batch data')
    failures = []
    for path, oid, path_error in entries:
        error = path_error or info.get(oid) or errors.get(oid)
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
