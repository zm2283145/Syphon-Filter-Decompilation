"""Content-addressed host test libraries, including compiler and header inputs."""
import hashlib
from contextlib import contextmanager
import json
import os
from pathlib import Path
import platform
import re
import sys
import uuid
import time

COMMENT_OR_LITERAL = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\x27(?:\\.|[^\x27\\])*\x27', re.S)


def directive_lines(text):
    """Comments are whitespace before preprocessing directives are recognized."""
    def replace(match):
        token = match.group()
        if token.startswith(('//', '/*')):
            return ''.join('\n' if char == '\n' else ' ' for char in token)
        return token
    return COMMENT_OR_LITERAL.sub(replace, text).splitlines()


def fingerprint(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def input_key(root, sources, defines, tool_files, options, environment=None, include_dirs=None):
    environment = os.environ if environment is None else environment
    dynamic = False
    def source_hash(path):
        nonlocal dynamic
        data = path.read_bytes()
        # These predefined macros depend on time/file metadata beyond bytes.
        # Conservatively disable reuse even if they occur in an unused branch.
        dynamic |= any(token in data for token in [b'__DATE__', b'__TIME__', b'__TIMESTAMP__', b'__has_include', b'__has_embed', b'include_alias'])
        # Translation-phase spellings can hide directives or change tokens. A
        # fresh build is preferable to approximating their compiler semantics.
        dynamic |= bool(re.search(rb'\\\r?\n|%:|\?\?', data))
        # BOMs and non-ASCII header spellings depend on compiler encoding modes
        # (especially MSVC's default codepage). Leave their resolution to it.
        dynamic |= not data.isascii()
        return hashlib.sha256(data).hexdigest()
    headers = {}
    include_dirs = list(include_dirs) if include_dirs is not None else (
        [root/'tools/host_compat', root/'include'] if os.name == 'nt' else [root/'include', root/'tools/host_compat'])
    include_dirs = [Path(path) if Path(path).is_absolute() else root/path for path in include_dirs]
    dynamic |= bool(environment.get('CL') or environment.get('_CL_'))
    for name in (['INCLUDE'] if os.name == 'nt' else ['CPATH', 'C_INCLUDE_PATH']):
        if name in environment and '' in environment[name].split(os.pathsep):
            # GCC treats empty search components as cwd; other compilers have
            # different implicit-directory rules. Do not approximate either.
            dynamic = True
        include_dirs.extend((Path(value) if Path(value).is_absolute() else root/value)
                            for value in environment.get(name, '').split(os.pathsep) if value)
    pending = []
    for directory in ['include', 'tools/host_compat']:
        for path in sorted((root / directory).rglob('*.h')):
            pending.append((path.resolve(), ()))
    source_inputs = []
    source_paths = set()
    for argument in sources:
        path = Path(argument)
        if not path.is_absolute():
            path = root / path
        source_inputs.append(dict(argument=str(argument), sha256=source_hash(path)))
        source_paths.add(path.resolve())
        pending.append((path.resolve(), ()))
    visited = set()
    while pending:
        path, ancestors = pending.pop()
        context = (path, ancestors) if os.name == 'nt' else path
        if context in visited:
            continue
        visited.add(context)
        if path not in source_paths:
            label = path.relative_to(root.resolve()).as_posix() if path.is_relative_to(root.resolve()) else path.as_posix()
            headers[label] = source_hash(path)
        for line in directive_lines(path.read_text(encoding='utf-8-sig')):
            if re.match(r'^\s*#\s*(include_next|import|embed)\b', line):
                dynamic = True
            if not re.match(r'^\s*#\s*include\b', line):
                continue
            match = re.match(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]', line)
            if match is None:
                dynamic = True  # An unresolved macro include cannot be cached safely.
                continue
            name = match[2]
            # MSVC searches the active include stack before /I directories for
            # quoted includes, including each ancestor's directory.
            quote_dirs = [path.parent] + ([ancestor.parent for ancestor in ancestors] if os.name == 'nt' else [])
            candidates = ([directory / name for directory in quote_dirs] if match[1] == '"' else []) + [directory / name for directory in include_dirs]
            found = next((candidate.resolve() for candidate in candidates if candidate.is_file()), None)
            if found is None:
                dynamic = True  # System/implicit headers require a fresh compilation.
            else:
                if found in (path, *ancestors):
                    dynamic = True  # Include-guard/cyclic context needs the compiler.
                else:
                    pending.append((found, (path, *ancestors)))
    variables = ['INCLUDE', 'LIB', 'LIBPATH', 'CL', '_CL_', 'CPATH', 'C_INCLUDE_PATH',
                 'GCC_EXEC_PREFIX', 'COMPILER_PATH', 'LIBRARY_PATH', 'SOURCE_DATE_EPOCH', 'LANG', 'LC_ALL']
    payload = dict(schema=1, workspace=str(root.resolve()), platform=sys.platform,
                   machine=platform.machine(), defines=defines, options=options,
                   include_dirs=[str(path) for path in include_dirs],
                   sources=source_inputs, headers=headers,
                   tool_files={str(path): fingerprint(path) for path in tool_files},
                   worker={name: fingerprint(root / 'tools' / name) for name in ['build_host.py', 'host_build_cache.py']},
                   environment={name: environment.get(name) for name in variables})
    if dynamic:
        payload['dynamic_preprocessor_nonce'] = uuid.uuid4().hex
    return hashlib.sha256(json.dumps(payload, sort_keys=True, separators=(',', ':')).encode()).hexdigest()


class LibraryCache:
    def __init__(self, output, key, filename, use_cache=True):
        # A forced fresh build has a distinct output so an already-loaded DLL
        # never needs to be overwritten. Normal builds reuse only one input key.
        self.key = key
        self.use_cache = use_cache
        self.directory = output / ('cache' if use_cache else 'fresh') / (key if use_cache else key+'-'+uuid.uuid4().hex)
        self.target = self.directory / filename

    @contextmanager
    def locked(self):
        """The OS releases the lock on exit/crash; a stale file is harmless."""
        self.prepare()
        with (self.directory / 'build.lock').open('a+b') as handle:
            if handle.tell() == 0:
                handle.write(b'0')
                handle.flush()
            handle.seek(0)
            if os.name == 'nt':
                import msvcrt
                deadline = time.monotonic() + 180
                while True:
                    try:
                        msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                        break
                    except OSError:
                        if time.monotonic() >= deadline:
                            raise TimeoutError('Timed out waiting for this host library build')
                        time.sleep(0.1)
                try:
                    yield
                finally:
                    handle.seek(0)
                    msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)
            else:
                import fcntl
                fcntl.flock(handle.fileno(), fcntl.LOCK_EX)
                try:
                    yield
                finally:
                    fcntl.flock(handle.fileno(), fcntl.LOCK_UN)

    def reusable(self):
        if not self.use_cache:
            return False
        try:
            saved = json.loads((self.directory / 'build-cache.json').read_text())
            return (set(saved) == {'schema', 'key', 'artifact_sha256'} and saved['schema'] == 1
                    and saved['key'] == self.key and saved['artifact_sha256'] == fingerprint(self.target))
        except (OSError, ValueError, TypeError):
            return False

    def prepare(self):
        self.directory.mkdir(parents=True, exist_ok=True)

    def remember(self):
        saved = dict(schema=1, key=self.key, artifact_sha256=fingerprint(self.target))
        temporary = self.directory / 'build-cache.json.tmp'
        temporary.write_text(json.dumps(saved, sort_keys=True)+'\n', newline='\n')
        temporary.replace(self.directory / 'build-cache.json')
