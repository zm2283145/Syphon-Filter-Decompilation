"""Local PS1 build reuse; clean verification never depends on this cache.

Keys cover actual preprocessed C, the linker script given by the caller, command
settings and tool contents. PS1 slots cache only the compiled object and always
relink it with the complete current linker script. Hits still pass the ordinary ELF/code/readonly-data validators.
Only ignored local build artifacts are retained; no game inputs are cached.
"""
import hashlib
import json
from pathlib import Path
import shutil
import sys

SCHEMA = 1


def fingerprint(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def tool_fingerprints(root, compiler_names):
    tools = {}
    for name in ['mipsel-linux-gnu-as', 'mipsel-linux-gnu-ld']:
        path = shutil.which(name)
        if path is None:
            raise RuntimeError(f'Missing matching tool: {name}')
        tools[name] = fingerprint(Path(path).resolve())
    assembler = root / 'local/toolchain/maspsx'
    modules = {p.relative_to(assembler).as_posix(): fingerprint(p)
               for p in sorted(assembler.rglob('*.py')) if '__pycache__' not in p.parts}
    if 'maspsx.py' not in modules:
        raise RuntimeError('Missing pinned assembler implementation')
    tools['maspsx'] = modules
    tools['python'] = dict(version=sys.version, executable=fingerprint(Path(sys.executable).resolve()))
    tools['worker'] = {name: fingerprint(root / 'tools' / name)
                       for name in ['matching.py', 'matching_cache.py', 'elf32.py', 'maspsx_adapter.py']}
    tools['compilers'] = {name: fingerprint(root / 'local/toolchain' / name / 'cc1')
                          for name in sorted(compiler_names)}
    return tools


def cache_key(name, preprocessed, script, compiler, compiler_flags,
              assembler_version, assembler_flags, tools):
    payload = dict(schema=SCHEMA, name=name,
                   preprocessed_sha256=hashlib.sha256(preprocessed).hexdigest(),
                   linker_script=script, compiler=compiler,
                   compiler_flags=compiler_flags, assembler_version=assembler_version,
                   assembler_flags=assembler_flags,
                   tools={key: value for key, value in tools.items() if key != 'compilers'},
                   compiler_sha256=tools['compilers'][compiler])
    return hashlib.sha256(json.dumps(payload, sort_keys=True, separators=(',', ':')).encode()).hexdigest()


def reusable(directory, key, artifact='function.elf'):
    """Reject stale/missing/corrupt artifacts instead of trusting saved status."""
    try:
        saved = json.loads((directory / 'cache.json').read_text())
        return (set(saved) == {'schema', 'key', 'elf_sha256'}
                and saved['schema'] == SCHEMA and saved['key'] == key
                and saved['elf_sha256'] == fingerprint(directory / artifact))
    except (OSError, ValueError, TypeError):
        return False


def remember(directory, key, artifact='function.elf'):
    # The marker is published after a successful build. No exact-match boolean
    # or report row is stored: those are recomputed from the current ELF.
    record = dict(schema=SCHEMA, key=key, elf_sha256=fingerprint(directory / artifact))
    temporary = directory / 'cache.json.tmp'
    temporary.write_text(json.dumps(record, sort_keys=True) + '\n', newline='\n')
    temporary.replace(directory / 'cache.json')
