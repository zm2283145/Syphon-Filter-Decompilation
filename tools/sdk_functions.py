"""Credit Sony PsyQ library routines in main .text from the original library objects.

config/sdk_functions.json lists each routine (library, module, symbol, retail address,
size, retail SHA-256). Locally, with the PsyQ Runtime Library 4.3 LIB files supplied
outside the repository (SF_PSYQ_LIB, default ../../sdk/4.3/LIB relative to the
worktree), each routine's .text is read from its LIB object (tools/psyq_lib.py) and
placed at its retail address: non-relocated bytes must equal retail, relocated words
must keep their instruction bits and calls to other listed routines must reach their
retail addresses; only relocation fields take the linked (retail) value. CI has no
SDK files and checks the manifest and its placement only. Nothing from the SDK is
committed. Adapted from the SF2 decomp's tools/match_sdk.py.
"""
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import struct

ROOT = Path(__file__).resolve().parents[1]
LOAD = 0x80010000
KEEP = {0x4A: 0xFC000000, 0x52: 0xFFFF0000, 0x54: 0xFFFF0000, 0x64: 0xFFFF0000, 0x10: 0}


def load_sdk_functions(config, root=ROOT):
    relative = config.get('sdk_function_manifest')
    if relative is None:
        return []
    path = Path(root).resolve().joinpath(*PurePosixPath(relative).parts)
    if not path.resolve().is_relative_to((Path(root) / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('SDK function manifest must be JSON inside config/')
    manifest = json.loads(path.read_text(encoding='utf-8'))
    if manifest.get('version') != config['version'] or manifest.get('target_executable_sha256') != config['original_executable_sha256']:
        raise ValueError('SDK manifest does not target the configured retail executable')
    from main_data import load_main_data, sdk_ranges
    ranges = sdk_ranges(load_main_data(config, root))
    names, cursor, rows = set(), 0, []
    for row in manifest['functions']:
        address, size = int(row['address'], 16), row['size']
        if (row['name'] in names or address < cursor or size <= 0 or (address | size) & 3
                or not any(low <= address and address + size <= high for low, high in ranges)
                or len(row['target_sha256']) != 64):
            raise ValueError(f"Invalid SDK routine entry: {row['name']}")
        names.add(row['name'])
        cursor = address + size
        rows.append(dict(row, source_path=relative))
    return rows


def library_routines(lib_dir):
    import psyq_lib
    table = {}
    for path in sorted(Path(lib_dir).iterdir()):
        if path.suffix.upper() != '.LIB':
            continue
        for module in psyq_lib.parse_lib(path.read_bytes()):
            for sid, section in module.obj.sections.items():
                if section.name != '.text':
                    continue
                symbols = [(off, name) for name, sec, off in list(module.obj.xdefs.values()) + module.obj.locals
                           if sec == sid and off is not None and off < len(section.data)]
                starts = sorted({off for off, _ in symbols} | {0})
                for off, name in symbols:
                    end = next((s for s in starts if s > off), len(section.data))
                    table[(path.name.upper(), module.name, name)] = (
                        bytes(section.data[off:end]),
                        [(o - off, t, e) for o, t, e in section.patches if off <= o < end],
                        module.obj.xrefs, module.obj.xdefs)
    return table


def link(row, routine, image, addresses):
    data, patches, xrefs, xdefs = routine
    address, size = int(row['address'], 16), row['size']
    retail = image[0x800 + address - LOAD:0x800 + address - LOAD + size]
    if len(data) != size:
        raise ValueError('library routine size differs')
    out, patched = bytearray(data), set()
    for offset, kind, expr in patches:
        keep = KEEP.get(kind)
        if keep is None:
            raise ValueError(f'unsupported relocation type {kind:#x}')
        lib_word = struct.unpack_from('<I', data, offset)[0]
        ret_word = struct.unpack_from('<I', retail, offset)[0]
        if (lib_word ^ ret_word) & keep:
            raise ValueError(f'instruction bits differ at +{offset:#x}')
        if kind == 0x4A and expr[0] == 'sym':
            name = xrefs.get(expr[1]) or (xdefs.get(expr[1]) or (None,))[0]
            if name in addresses and (((ret_word & 0x3FFFFFF) << 2) | 0x80000000) != addresses[name]:
                raise ValueError(f'call to {name} does not reach its retail address')
        out[offset:offset + 4] = retail[offset:offset + 4]
        patched.update(range(offset, offset + 4))
    if any(out[i] != retail[i] for i in range(size) if i not in patched):
        raise ValueError('non-relocated bytes differ from retail')
    return bytes(out)


def build_sdk_bases(rows, image, build, lib_dir=None):
    """Local only: link every listed routine from the library objects; write base ELFs."""
    from elf32 import write_text_elf
    lib_dir = Path(lib_dir or os.environ.get('SF_PSYQ_LIB', ROOT / '../../sdk/4.3/LIB'))
    table = library_routines(lib_dir)
    addresses = {row['symbol']: int(row['address'], 16) for row in rows}
    paths = {}
    for row in rows:
        linked = link(row, table[(row['library'].upper(), row['module'], row['symbol'])], image, addresses)
        if hashlib.sha256(linked).hexdigest() != row['target_sha256']:
            raise ValueError(f"{row['name']}: linked library bytes differ from retail")
        path = Path(build) / 'sdk' / row['name'] / 'base.elf'
        write_text_elf(path, linked, int(row['address'], 16), row['name'])
        paths[row['name']] = path
    return paths