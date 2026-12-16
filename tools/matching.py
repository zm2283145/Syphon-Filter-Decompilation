"""Build PS1 C slots, run real objdiff locally, and verify metadata in ROM-free CI.

This is an incremental fixed-address matching build, not a whole-game relink.
Original bytes/objects stay under ignored local/. Only hashes and the objdiff
progress report can be staged. Unrecovered ranges remain in the denominator.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import time

from bootstrap_matching import ROOT, bootstrap, linux_run
from bytematch import source_digest, validate_report
from matching_config import read_config
from compare_builds import exe_info
from elf32 import function_bytes, read_elf, write_text_elf
from organize_xport import functions
from overlay_scopes import build_report_units, check_scoped_report, progress_categories
from main_data import build_data_units, core_split_points, core_unit_categories, load_main_data
from sdk_functions import build_sdk_bases, load_sdk_functions
from verify_movie_sdk import manifest as movie_manifest
from embedded_assets import core_code_size, embedded_asset_ranges, noncode_ranges, verify_embedded_assets
from matching_cache import cache_key, remember, reusable, tool_fingerprints

BUILD = ROOT / 'local/build/ps1'
REGION_DEFINES = {'SF_VERSION_NTSC_J', 'SF_VERSION_PAL_E', 'SF_VERSION_PAL_F',
                  'SF_VERSION_PAL_G', 'SF_VERSION_PAL_I', 'SF_VERSION_PAL_S'}


def load_config(path):
    path = Path(path).resolve()
    if not path.is_relative_to((ROOT / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('Matching configuration must be JSON inside config/')
    config = read_config(path)
    if not isinstance(config.get('version'), str) or not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]*', config['version']):
        raise ValueError('Invalid matching version identifier')
    return config


def build_directory(config):
    # Preserve the original workspace for its existing UI and local cache.
    return BUILD if config['version'] == 'SCUS_942.40_MAIN' else BUILD / config['version']


def preprocessor_defines(config):
    defines = config.get('preprocessor_defines', [])
    if (not isinstance(defines, list)
            or any(not isinstance(d, str) or d not in REGION_DEFINES for d in defines)
            or len(defines) > 1
            or len(defines) != len(set(defines))):
        raise ValueError('Only named regional preprocessor switches are supported')
    return ['-DSF_PS1_MATCHING', *('-D' + d for d in defines)]


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=2) + '\n', newline='\n')


def relative(path):
    return path.relative_to(ROOT).as_posix()


def coverage(config):
    """Partition every scoped byte exactly once, including unknown code ranges."""
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    if end - start != config['text_size'] or start % 4 or end % 4:
        raise ValueError('Invalid main code boundaries')
    cursor, slots = start, []
    # Category boundaries (SDK library code) split unknown ranges, never functions.
    noncode = noncode_ranges(config)
    splits = sorted({a for a in core_split_points(load_main_data(config)) if start < a < end}
                    | {a for r in noncode for a in r if start < a < end})

    def unknown(begin, stop):
        for point in [p for p in splits if begin < p < stop] + [stop]:
            # These ranges are assets or are counted separately in main data.
            if not any(a <= begin and point <= b for a, b in noncode):
                slots.append(dict(name=f'__unrecovered_range_{begin:08X}', address=begin, size=point-begin, recovered=False))
            begin = point
    for item in sorted(config['functions'] + load_sdk_functions(config), key=lambda f: int(f['address'], 16)):
        address, size = int(item['address'], 16), item['size']
        if address < cursor or address + size > end or size <= 0 or size % 4 or address % 4:
            raise ValueError('Overlapping, unaligned or out-of-scope function')
        if any(address < p < address + size for p in splits) or any(a < address + size and address < b for a, b in noncode):
            raise ValueError('A reconstructed function straddles a category boundary or non-code data')
        if cursor < address:
            unknown(cursor, address)
        slots.append(dict(item, address=address, recovered=True))
        cursor = address + size
    if cursor < end:
        unknown(cursor, end)
    return slots


def source_bodies():
    import source_units
    return {name: (module, body) for name, (module, _, body) in source_units.function_sources(ROOT).items()}


ASM_FLAGS = ['-march=r3000', '-mabi=32', '-EL', '-no-pad-sections']


def asm_source_path(fn):
    """Hand-written assembly routines live one per file under src/asm/ and define the routine globally."""
    path = fn['asm_source']
    if not re.fullmatch(r'src/asm/[a-z0-9_]+\.s', path) or not (ROOT / path).is_file():
        raise ValueError(f'{fn["name"]}: invalid hand-written assembly source')
    if fn.get('compiler') or fn.get('compiler_extra_flags') or fn.get('assembler_flags') or fn.get('rodata') or fn.get('rodata_slots'):
        raise ValueError(f'{fn["name"]}: assembly routines take no compiler settings')
    if not re.search(r'^\s*\.globl\s+' + re.escape(fn['name']) + r'\s*$', (ROOT / path).read_text(), re.M):
        raise ValueError(f'{fn["name"]}: assembly source does not define the routine')
    return path


def asm_names(config):
    return {fn['name'] for fn in config['functions'] if fn.get('asm_source')}


def function_spans(config, root=None):
    """Use evidenced entries, with provisional next-entry ends for unknown C."""
    root = ROOT if root is None else root
    inventory = json.loads((root / config['function_inventory']).read_text())
    for key in ['version', 'original_executable_sha256', 'text_start', 'text_end_exclusive']:
        if inventory[key] != config[key]:
            raise ValueError('Function inventory belongs to a different code scope')
    entries = inventory['entries']
    addresses = [int(e['address'], 16) for e in entries]
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    noncode = noncode_ranges(config)
    first_code = noncode[0][1] if noncode and noncode[0][0] == start else start
    if not addresses or addresses[0] != first_code or addresses != sorted(set(addresses)) or any(a % 4 or not start <= a < end for a in addresses):
        raise ValueError('Function inventory must start at the core boundary and have unique aligned entries')
    recovered = {int(f['address'], 16): f for f in config['functions'] + load_sdk_functions(config, root)}
    if recovered.keys() - set(addresses):
        raise ValueError('Function inventory omitted reconstructed entries')
    if any(a <= x < b for x in addresses for a, b in noncode):
        raise ValueError('Function inventory places an entry inside non-code data')
    # A data reference alone cannot establish a function start at the next word.
    asset_ends = {stop for _, stop in embedded_asset_ranges(config)}
    if any(stop not in asset_ends and stop < end and stop not in addresses for _, stop in noncode):
        raise ValueError('Inventory must identify the code entry following data inside .text')
    # Code resumes after each embedded asset: a provisional entry at its end unless one exists.
    resumes = {b: dict(name=f'sub_{b:08X}') for _, b in noncode if b < end and b not in addresses}
    merged = sorted([(a, e) for a, e in zip(addresses, entries)] + list(resumes.items()), key=lambda item: item[0])
    addresses, entries = [a for a, _ in merged], [e for _, e in merged]
    spans, names = [], set()
    for entry, address, following in zip(entries, addresses, addresses[1:] + [end]):
        following = min([following] + [a for a, _ in noncode if address < a < following])
        size = following - address
        fn = recovered.get(address)
        if fn and fn['size'] != size:
            raise ValueError('Provisional entry boundaries conflict with a reconstructed function')
        name = fn['name'] if fn else entry['name']
        if name in names:
            raise ValueError('Function inventory contains duplicate names')
        names.add(name)
        spans.append(dict(name=name, address=address, size=size, recovered=fn is not None))
    return spans


def linker_script(config, address):
    """Bind named originals without replacing code with assembly/data.

    Optional global access_width declares a reviewed data access, not a C type.
    Unspecified globals retain the existing word-alignment requirement.
    """
    bindings = {}
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    for fn in config['functions'] + config.get('external_functions', []):
        name, target = fn['name'], int(fn['address'], 16)
        if not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*', name) or target % 4 or not start <= target < end:
            raise ValueError('Invalid original function binding')
        if name in bindings and bindings[name] != target:
            raise ValueError('Conflicting original function bindings')
        bindings[name] = target
    # Never provide the function being linked: GNU ld may otherwise turn its
    # entry symbol into SHN_ABS instead of retaining its .text ownership.
    assignments = '\n'.join(f'PROVIDE({name} = 0x{target:08X});' for name, target in sorted(bindings.items()) if target != address)
    for symbol in config.get('global_symbols', []):
        name, target, size = symbol['name'], int(symbol['address'], 16), symbol['size']
        if not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*', name) or name == '_gp' or name in bindings:
            raise ValueError('Conflicting or invalid original global binding')
        width = symbol.get('access_width', 4)
        if ('access_width' in symbol
                and (type(width) is not int or width not in {1, 2, 4} or size < width)):
            raise ValueError('Invalid original global access width')
        if target % width or size <= 0 or not 0x80000000 <= target < target + size <= 0x80200000:
            raise ValueError('Original global binding lies outside PS1 RAM')
        bindings[name] = target
        assignments += f'\nPROVIDE({name} = 0x{target:08X});'
    if config.get('global_pointer'):
        gp = int(config['global_pointer'], 16)
        if gp % 4 or not 0x80000000 <= gp < 0x80200000:
            raise ValueError('Invalid original global pointer')
        assignments += f'\n_gp = 0x{gp:08X};'
    function = next((fn for fn in config['functions'] if int(fn['address'], 16) == address), {})
    # A linker-defined size is the distance between two validated RAM labels.
    # It has no storage and must never be treated as a global access or a Data slot.
    if 'linker_sizes' in function:
        global_names = {s['name'] for s in config.get('global_symbols', [])}
        sizes = function['linker_sizes']
        if not isinstance(sizes, list):
            raise ValueError('Expected a list of linker sizes')
        for span in sizes:
            if not isinstance(span, dict) or set(span) != {'name', 'start', 'end'}:
                raise ValueError('Invalid linker size binding')
            name, first, limit = span['name'], span['start'], span['end']
            if (not all(isinstance(item, str) for item in (name, first, limit))
                    or not re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*', name)
                    or name == '_gp' or name in bindings
                    or first not in global_names or limit not in global_names
                    or bindings[first] >= bindings[limit]):
                raise ValueError('Invalid linker size binding')
            bindings[name] = bindings[limit] - bindings[first]
            assignments += f'\nPROVIDE({name} = {limit} - {first});'
    slots = rodata_slots(function)
    for name, target, _ in overlay_call_bindings(config, function):
        if name in bindings or name == '_gp':
            raise ValueError('Overlay call binding conflicts with an original binding')
        bindings[name] = target
        assignments += f'\nPROVIDE({name} = 0x{target:08X});'
    section = ''
    for rodata in slots:
        target, size = int(rodata['address'], 16), rodata['size']
        if target % 4 or size <= 0 or size % 4 or not 0x80000000 <= target < target + size <= 0x80200000:
            raise ValueError('Invalid original read-only data slot')
        if target < end and start < target + size:
            raise ValueError('Original read-only data slot overlaps scoped code')
        if not re.fullmatch(r'[0-9a-f]{64}', rodata['target_sha256']):
            raise ValueError('Read-only data slot needs an original fingerprint')
    if len(slots) == 1:
        section = f'.rodata 0x{int(slots[0]["address"], 16):08X} : SUBALIGN(4) {{ *(.rodata) *(.rodata.*) *(.rdata) *(.rdata.*) }} '
    else:
        # One output section per slot; split_rodata_asm puts each compiler block in its slot's input section.
        section = ''.join(f'.rodata.slot{k} 0x{int(s["address"], 16):08X} : SUBALIGN(4) {{ *({RODATA_SLOT_SECTION}{k}) }} '
                          for k, s in enumerate(slots))
    return assignments + f'\nSECTIONS {{ {section}.text 0x{address:08X} : SUBALIGN(4) {{ *(.text) }} /DISCARD/ : {{ *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.gnu.attributes) }} }}\n'


RODATA_SLOT_SECTION = '.rodata.sfslot'


def overlay_call_bindings(config, function, root=None):
    """Calls from one MAIN C row into a reviewed overlay entry: [(name, target, call_sites)].

    The binding is emitted only in this row's own linker script, so no other unit can
    link against it. The entry must be an overlay matching row of the named bank (its
    address and retail fingerprint come from that row), it must lie inside that bank and
    outside MAIN text, and every declared call site must be a word inside this row.
    After linking, build_one requires the jal sites to the entry to equal those sites.
    """
    calls = function.get('overlay_calls')
    if calls is None:
        return []
    from overlay_inventory import load_inventory
    from overlay_scopes import integer, load_scopes
    root = Path(root or ROOT)
    if not isinstance(calls, list) or not calls or not config.get('overlay_matching_inventory'):
        raise ValueError('Invalid overlay call binding')
    units = {u['id']: u for u in load_inventory(config['overlay_matching_inventory'], root)['versions'][config['version']]}
    scopes = {s['id']: s for s in load_scopes(config, root)}
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    first = int(function['address'], 16)
    limit = first + function['size']
    result, names = [], set()
    for call in calls:
        if not isinstance(call, dict) or set(call) != {'name', 'bank', 'call_sites'}:
            raise ValueError('Invalid overlay call binding')
        name, bank, sites = call['name'], call['bank'], call['call_sites']
        unit, scope = units.get(bank), scopes.get(bank)
        rows = [r for r in (unit or {}).get('functions', []) if r.get('name') == name]
        if (not isinstance(name, str) or name in names or unit is None or scope is None or len(rows) != 1
                or not isinstance(sites, list) or not sites or len(set(sites)) != len(sites)
                or not all(isinstance(s, str) and re.fullmatch(r'0x[0-9A-Fa-f]{8}', s) for s in sites)):
            raise ValueError('Overlay call binding needs a unique reviewed overlay entry and call sites')
        target = integer(rows[0]['address'])
        load = integer(scope['load_address'])
        if (target % 4 or start <= target < end or not load <= target < load + integer(scope['file_size'])
                or not re.fullmatch(r'[0-9a-f]{64}', rows[0].get('target_sha256', ''))):
            raise ValueError('Overlay call target lies outside its reviewed bank')
        addresses = sorted(int(s, 16) for s in sites)
        if any(a % 4 or not first <= a < limit for a in addresses):
            raise ValueError('Overlay call site lies outside the calling function')
        names.add(name)
        result.append((name, target, addresses))
    return result


def check_overlay_call_sites(config, function, code):
    """Each overlay entry may be reached only by jal at the declared call sites."""
    address = int(function['address'], 16)
    for name, target, sites in overlay_call_bindings(config, function):
        jal = 0x0C000000 | ((target >> 2) & 0x03FFFFFF)
        found = [address + k for k in range(0, len(code) - 3, 4)
                 if int.from_bytes(code[k:k + 4], 'little') == jal]
        if found != sites:
            raise ValueError(f'{function["name"]}: calls to {name} differ from the declared call sites')


def rodata_slots(function):
    """The original read-only data slots of a C row, in address order.

    "rodata" declares one slot. "rodata_slots" declares two or more when the compiler's read-only output is
    split in retail by another routine's data (e.g. a function's string/vector literals before a foreign
    constant and its jump table after it). Each slot takes the next "blocks" (default 1) read-only blocks
    the compiler emits for the function, in emission order; every slot is fingerprinted on its own and may
    carry its own reviewed unowned_alignment_pad.
    """
    if 'rodata_slots' not in function:
        return [function['rodata']] if function.get('rodata') else []
    slots = function['rodata_slots']
    if 'rodata' in function or not isinstance(slots, list) or len(slots) < 2 or not all(isinstance(s, dict) for s in slots):
        raise ValueError('rodata_slots must list two or more slots and replaces rodata')
    previous = 0
    for slot in slots:
        if not set(slot) <= {'address', 'size', 'target_sha256', 'blocks', 'unowned_alignment_pad'}:
            raise ValueError('Unsupported read-only data slot field')
        blocks = slot.get('blocks', 1)
        if type(blocks) is not int or blocks < 1:
            raise ValueError('A read-only data slot takes a positive number of compiler blocks')
        if type(slot.get('size')) is not int or not isinstance(slot.get('address'), str):
            raise ValueError('Invalid original read-only data slot')
        target = int(slot['address'], 16)
        if target < previous:
            raise ValueError('Read-only data slots must be ordered and must not overlap')
        previous = target + slot['size'] + unowned_alignment_pad(slot)
    return slots


def split_rodata_asm(text, slots):
    """Route the compiler's read-only blocks (each `.rdata` switch) to the row's slots, in emission order."""
    owners = [k for k, slot in enumerate(slots) for _ in range(slot.get('blocks', 1))]
    lines, index = text.split('\n'), 0
    for i, line in enumerate(lines):
        directive = line.strip()
        if directive.startswith(('.section', '.rodata', '.rdata')) and ('rodata' in directive or 'rdata' in directive):
            if directive != '.rdata':
                raise ValueError(f'Unsupported read-only section directive: {directive}')
            if index >= len(owners):
                raise ValueError('The compiler emitted more read-only blocks than rodata_slots declare')
            lines[i] = f'\t.section\t{RODATA_SLOT_SECTION}{owners[index]},"a"'
            index += 1
    if index != len(owners):
        raise ValueError(f'The compiler emitted {index} read-only blocks; rodata_slots declare {len(owners)}')
    return '\n'.join(lines)


def rodata_status(function, sections):
    """Check compiler-generated constants/tables, never supplied original bytes."""
    actual = [s for s in sections if s['name'].startswith(('.rodata', '.rdata')) and s['size']]
    if any(s['size'] and s.get('flags', 0) & 2 and not s['flags'] & 5 and s not in actual for s in sections):
        raise ValueError('Unsupported allocated read-only section in matching function')
    slots = rodata_slots(function)
    if not slots:
        if actual:
            raise ValueError('Generated read-only data requires an explicit original slot and fingerprint')
        return None
    if len(slots) > 1:
        if len(actual) > len(slots):
            raise ValueError('Generated read-only data must occupy the declared output sections')
        found = {s['address']: s for s in actual}
        statuses = [slot_status(slot, found.get(int(slot['address'], 16), dict(address=0, size=0, data=b'')))
                    for slot in slots]
        return dict(slots=statuses, exact=len(actual) == len(slots) and all(s['exact'] for s in statuses))
    if len(actual) > 1:
        raise ValueError('Generated read-only data must occupy one declared output section')
    return slot_status(slots[0], actual[0] if actual else dict(address=0, size=0, data=b''))


def slot_status(expected, section):
    pad = unowned_alignment_pad(expected)
    data = section['data']
    owned, tail = data[:expected['size']], data[expected['size']:]
    # Without a reviewed pad flag the whole emitted section must be the slot.
    fingerprint = sha(owned if pad else data)
    exact = (section['address'] == int(expected['address'], 16) and section['size'] == expected['size'] + pad == len(data)
             and tail == bytes(pad) and fingerprint == expected['target_sha256'])
    status = dict(address=expected['address'], target_size=expected['size'],
                  compiled_address=f'0x{section["address"]:08X}', compiled_size=section['size'],
                  compiled_sha256=fingerprint, exact=exact)
    if pad:
        status['unowned_alignment_pad'] = pad
    return status


def unowned_alignment_pad(slot):
    """Bytes of compiler alignment zero-fill after a read-only slot that the slot does not own.

    gcc 2.7.2 rounds a jump table's .rodata up to 8 bytes; an odd-entry table (41 entries = 164 bytes)
    is emitted as 168 although retail places the next item at +164. A reviewed slot may declare
    "unowned_alignment_pad": {"bytes": N, "reason": "..."}; only then may the emitted section exceed the
    slot, by exactly N zero bytes that complete 8-byte alignment. Credit stays with the slot's own bytes.
    """
    pad = slot.get('unowned_alignment_pad')
    if pad is None:
        return 0
    if (not isinstance(pad, dict) or set(pad) != {'bytes', 'reason'} or type(pad['bytes']) is not int
            or not 1 <= pad['bytes'] <= 7 or (slot['size'] + pad['bytes']) % 8
            or not isinstance(pad['reason'], str) or not pad['reason'].strip()):
        raise ValueError('Unowned alignment pad must be a reasoned 1-7 byte completion of 8-byte alignment')
    return pad['bytes']


def compiler_flags_for(config, function):
    extra = function.get('compiler_extra_flags', [])
    if (not isinstance(extra, list) or any(not isinstance(flag, str) or flag not in {'-mmips-as', '-fno-schedule-insns', '-G8', '-G16'} for flag in extra)
            or len(extra) != len(set(extra))):
        raise ValueError('Unsupported matching compiler flag')
    return [*config['compiler_flags'], *extra]


def compile_slots(config, use_cache=True):
    """Linux worker: compile the tracked body verbatim with shared type headers."""
    build = build_directory(config)
    defines = preprocessor_defines(config)
    bodies = source_bodies()
    toolchain = json.loads((ROOT / 'config/matching_toolchain.json').read_text())
    compilers = {c['version'] for c in [toolchain['gcc'], *toolchain.get('additional_compilers', [])]}
    requested = {fn.get('compiler', config['compiler']) for fn in config['functions'] if not fn.get('asm_source')}
    if requested - compilers:
        raise ValueError('Matching compiler must identify a pinned toolchain')
    tools = tool_fingerprints(ROOT, requested)
    started = time.perf_counter()

    def build_asm(fn):
        # Hand-written assembly routine: GNU as (R3000, no reordering in the source), same link and checks as C.
        name, address = fn['name'], int(fn['address'], 16)
        source_path = asm_source_path(fn)
        directory = build / name
        directory.mkdir(parents=True, exist_ok=True)
        obj, elf, script = [directory / ('function.' + suffix) for suffix in ['o', 'elf', 'ld']]
        script.write_text(linker_script(config, address), newline='\n')
        key = cache_key(name, (ROOT / source_path).read_bytes(), 'asm-object', 'gnu-as', ASM_FLAGS, '', [],
                        dict(tools, compilers={'gnu-as': tools['mipsel-linux-gnu-as']}))
        hit = use_cache and reusable(directory, key, 'function.o')
        if not hit:
            subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, '-o', relative(obj), source_path], cwd=ROOT, check=True)
        subprocess.run(['mipsel-linux-gnu-ld', '-T', relative(script), '-e', name, '-o', relative(elf), relative(obj)], cwd=ROOT, check=True)
        linked = read_elf(elf)
        symbols = [s for s in linked['symbols'] if s['name'] == name and s['type'] == 2]
        if len(symbols) != 1 or symbols[0]['value'] != address:
            raise ValueError(f'{name}: linker moved the assembly routine from its original address')
        code = function_bytes(elf, name)
        compiled_sha = sha(code)
        exact = len(code) == fn['size'] and compiled_sha == fn['target_sha256']
        if rodata_status(fn, linked['sections']):
            raise ValueError(f'{name}: assembly routines cannot carry read-only data slots')
        if not hit:
            remember(directory, key, 'function.o')
        row = dict(name=name, source_path=source_path, compiler='gnu-as', compiler_extra_flags=[], assembler_flags=ASM_FLAGS,
                   address=fn['address'], target_size=fn['size'], compiled_size=len(code), compiled_sha256=compiled_sha,
                   exact=exact, hand_written_assembly=True)
        write_text_elf(directory / 'base.elf', code, address, name)
        return row, hit, f'{name}: {len(code)} bytes (assembly), {"EXACT" if exact else "nonmatching"}{" (cached)" if hit else ""}'

    def build_one(fn):
        if fn.get('asm_source'):
            return build_asm(fn)
        name, address = fn['name'], int(fn['address'], 16)
        compiler = fn.get('compiler', config['compiler'])
        if compiler not in compilers:
            raise ValueError('Matching compiler must identify a pinned toolchain')
        assembler_flags = fn.get('assembler_flags', [])
        if (not isinstance(assembler_flags, list) or any(not isinstance(flag, str) or (flag not in {'-G0', '-G8', '--dont-force-G0', '--expand-div', '--absolute-la'} and not re.fullmatch(r'--absolute-externs=[A-Za-z_][A-Za-z_0-9]*(?:,[A-Za-z_][A-Za-z_0-9]*)*', flag)) for flag in assembler_flags)):
            raise ValueError('Unsupported matching assembler flag')
        compiler_flags = compiler_flags_for(config, fn)
        source_path, body = bodies[name]
        directory = build / name
        directory.mkdir(parents=True, exist_ok=True)
        source, pp, asm, obj, elf, script = [directory / ('function.' + suffix) for suffix in ['c', 'i', 's', 'o', 'elf', 'ld']]
        source.write_text('#include "sf/recovered.h"\n' + body + '\n')
        subprocess.run(['cpp', '-P', *defines, '-nostdinc', '-Itools/ps1_compat', '-Iinclude', relative(source), '-o', relative(pp)], cwd=ROOT, check=True)
        # SUBALIGN is essential: original function starts need only 4-byte alignment.
        script.write_text(linker_script(config, address), newline='\n')
        # The cache covers only compile+assemble (function.o). The object is
        # always relinked with the complete current linker script, so config
        # bindings never invalidate unrelated slots and never go stale.
        slots = rodata_slots(fn)
        split = 'object-only' if len(slots) < 2 else 'object-only;rodata-blocks=' + ','.join(str(s.get('blocks', 1)) for s in slots)
        key = cache_key(name, pp.read_bytes(), split, compiler, compiler_flags,
                        config['assembler_version'], assembler_flags, tools)
        hit = use_cache and reusable(directory, key, 'function.o')
        if not hit:
            subprocess.run(['local/toolchain/' + compiler + '/cc1', *compiler_flags, relative(pp), '-o', relative(asm)], cwd=ROOT, check=True)
            if len(slots) > 1:
                asm = directory / 'function.slots.s'
                asm.write_text(split_rodata_asm((directory / 'function.s').read_text(), slots), newline='\n')
            with asm.open('rb') as input_file:
                subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + config['assembler_version'], '--run-assembler', *assembler_flags, '-o', relative(obj)], cwd=ROOT, stdin=input_file, check=True)
        subprocess.run(['mipsel-linux-gnu-ld', '-T', relative(script), '-e', name, '-o', relative(elf), relative(obj)], cwd=ROOT, check=True)
        linked = read_elf(elf)
        symbols = [s for s in linked['symbols'] if s['name'] == name and s['type'] == 2]
        if len(symbols) != 1 or symbols[0]['value'] != address:
            raise ValueError(f'{name}: linker moved the function from its original address')
        code = function_bytes(elf, name)
        if not code:
            raise ValueError(f'{name}: empty compiled function')
        compiled_sha = sha(code)
        check_overlay_call_sites(config, fn, code)
        exact = len(code) == fn['size'] and compiled_sha == fn['target_sha256']
        rodata = rodata_status(fn, linked['sections'])
        if exact and rodata and not rodata['exact']:
            raise ValueError(f'{name}: code matches but compiler-generated read-only data differs')
        if not hit:
            remember(directory, key, 'function.o')
        row = dict(name=name, source_path=source_path, compiler=compiler, compiler_extra_flags=fn.get('compiler_extra_flags', []), assembler_flags=assembler_flags, address=fn['address'], target_size=fn['size'], compiled_size=len(code), compiled_sha256=compiled_sha, exact=exact)
        if rodata:
            row['rodata'] = rodata
        # Objdiff sees the full function symbol, without alignment padding.
        write_text_elf(directory / 'base.elf', code, address, name)
        return row, hit, f'{name}: {len(code)} bytes, {"EXACT" if exact else "nonmatching"}{" (cached)" if hit else ""}'

    # Independent slots (one directory each); results keep config order.
    import concurrent.futures
    import os
    jobs = max(1, int(os.environ.get('SF_MATCHING_JOBS', '3')))
    rows, rebuilt, reused = [], 0, 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        for row, hit, line in pool.map(build_one, config['functions']):
            rows.append(row)
            if hit:
                reused += 1
            else:
                rebuilt += 1
            print(line, flush=True)
    ledger = dict(version=config['version'], source_digest=source_digest(), functions=rows)
    from overlay_matching import compile_matching
    overlay = compile_matching(config, build, use_cache=use_cache)
    if overlay is not None:
        ledger['overlay_matching'] = overlay
    movie_sdk = movie_manifest(config)
    if movie_sdk:
        ledger['movie_sdk'] = movie_sdk
    sdk = load_sdk_functions(config)
    if sdk:
        # Library-object credit is verified locally against the SDK files (generate);
        # CI re-derives these rows from the committed manifest only.
        ledger['sdk_functions'] = [dict(name=r['name'], library=r['library'], module=r['module'], address=r['address'],
                                        target_size=r['size'], target_sha256=r['target_sha256']) for r in sdk]
    data_spec = load_main_data(config)
    if data_spec is not None and data_spec.get('objects'):
        from main_data import compile_data_objects
        ledger['main_data'] = compile_data_objects(config, data_spec, build, defines, use_cache=use_cache)
    from overlay_data import compile_overlay_data, load_overlay_data
    from overlay_scopes import load_scopes
    overlay_data_spec = load_overlay_data(config, load_scopes(config))
    if overlay_data_spec is not None and overlay_data_spec.get('objects'):
        ledger['overlay_data'] = compile_overlay_data(config, overlay_data_spec, build, defines, use_cache=use_cache)
    write_json(build / 'build.json', ledger)
    print(f'PS1 build: {rebuilt} rebuilt, {reused} cached, {time.perf_counter()-started:.2f}s.', flush=True)
    return ledger


def check_report(report, config, ledger, root=None):
    root = ROOT if root is None else root
    validate_report(report, root)
    functions = {f['name']: f for f in config['functions']}
    for row in ledger['functions']:
        specs = rodata_slots(functions[row['name']])
        if specs and row['exact']:
            data = row.get('rodata', {})
            statuses = data.get('slots', []) if len(specs) > 1 else [data]
            if (len(statuses) != len(specs) or not data.get('exact')
                    or any(not status.get('exact') or status.get('compiled_size') != spec['size'] + unowned_alignment_pad(spec)
                           or status.get('compiled_sha256') != spec['target_sha256']
                           or int(status.get('compiled_address', '0'), 16) != int(spec['address'], 16)
                           for spec, status in zip(specs, statuses))):
                raise ValueError('Matching code lacks verified compiler-generated read-only data')
    if ledger.get('movie_sdk', []) != movie_manifest(config):
        raise ValueError('MOVIE SDK ledger differs from the committed manifest')
    sdk_rows = ledger.get('sdk_functions', [])
    manifest = load_sdk_functions(config, root)
    if [(r['name'], r['address'], r['target_size'], r['target_sha256']) for r in sdk_rows] != \
            [(r['name'], r['address'], r['size'], r['target_sha256']) for r in manifest]:
        raise ValueError('SDK library ledger differs from the committed manifest')
    expected = sum(f['target_size'] for f in ledger['functions'] if f['exact']) + sum(r['target_size'] for r in sdk_rows)
    core_units = [u for u in report['units'] if not u['name'].startswith(('overlays/', 'main_data/'))]
    all_functions = [f for u in core_units for f in u.get('functions', [])]
    by_name = {f['name']: f for f in all_functions}
    slots = function_spans(config, root)
    if len(all_functions) != len(slots) or set(by_name) != {s['name'] for s in slots}:
        raise ValueError('Objdiff function/range coverage differs from the scope manifest')
    exact_names = {f['name'] for f in ledger['functions'] if f['exact']} | {r['name'] for r in sdk_rows}
    check_scoped_report(report, config, root, core_units, slots, exact_names, expected,
                        overlay_ledger=ledger.get('overlay_matching'), data_ledger=ledger.get('main_data'),
                        overlay_data_ledger=ledger.get('overlay_data'))
    for slot in slots:
        fn = by_name[slot['name']]
        if int(fn['size']) != slot['size']:
            raise ValueError('Objdiff symbol size differs from the original slot')
        if (float(fn.get('fuzzy_match_percent', 0)) == 100) != (slot['name'] in exact_names):
            raise ValueError('Objdiff promoted a function without an exact byte match')


def generate(config, ledger, objdiff, executable):
    build = build_directory(config)
    image = executable.read_bytes()
    if sha(image) != config['original_executable_sha256'] or image[:8] != b'PS-X EXE':
        raise ValueError('Supply the hash-checked retail PS-X executable')
    if config.get('global_pointer') and exe_info(executable)['gp'] != int(config['global_pointer'], 16):
        raise ValueError('Matching global pointer differs from executable startup')
    load = int.from_bytes(image[0x18:0x1c], 'little')
    def extract(address, size):
        offset = 0x800 + address - load
        if offset < 0x800 or offset + size > len(image):
            raise ValueError('Code range outside the executable')
        return image[offset:offset+size]
    if sha(extract(int(config['text_start'], 16), config['text_size'])) != config['text_sha256']:
        raise ValueError('Main code hash mismatch')
    verify_embedded_assets(config, extract)
    for fn in config['functions']:
        for spec in rodata_slots(fn):
            if sha(extract(int(spec['address'], 16), spec['size'])) != spec['target_sha256']:
                raise ValueError(f'Original read-only data fingerprint mismatch: {fn["name"]}')
    units, rows = [], {f['name']: f for f in ledger['functions']}
    sdk = {r['name']: r for r in load_sdk_functions(config)}
    sdk_bases = build_sdk_bases(list(sdk.values()), image, build) if sdk else {}
    spans = function_spans(config)
    data_spec = load_main_data(config, image=image)
    for slot in coverage(config):
        name, address = slot['name'], slot['address']
        code = extract(address, slot['size'])
        if slot['recovered'] and sha(code) != slot['target_sha256']:
            raise ValueError(f'Target fingerprint mismatch: {name}')
        target = build / name / 'target.elf'
        entries = [(s['name'], s['address'] - address, s['size']) for s in spans
                   if address <= s['address'] < address + slot['size']]
        if sum(size for _, _, size in entries) != slot['size']:
            raise ValueError('Function inventory left a hole in the scoped code')
        write_text_elf(target, code, address, functions=entries)
        source_path = (sdk[name]['source_path'] if name in sdk else rows[name]['source_path']) if slot['recovered'] else 'src/xport'
        unit = dict(name='core/' + name, target_path=relative(target),
                    metadata=dict(source_path=source_path, complete=False,
                                  progress_categories=core_unit_categories(data_spec, address, slot['size'])
                                  + (['main_asm'] if name in asm_names(config) else [])))
        if slot['recovered']:
            unit['base_path'] = relative(sdk_bases[name] if name in sdk else build / name / 'base.elf')
        units.append(unit)
    overlay_scopes, overlay_units = build_report_units(config, build, overlay_ledger=ledger.get('overlay_matching'),
                                                       overlay_data_ledger=ledger.get('overlay_data'))
    units.extend(overlay_units)
    if data_spec is not None:
        units.extend(build_data_units(data_spec, image, build / 'main_data', ROOT, ledger.get('main_data')))
    # This generated root config is ignored; it opens directly in the objdiff UI.
    project = dict(build_target=False, build_base=False, units=units,
                   progress_categories=progress_categories(overlay_scopes, data_spec, asm=bool(asm_names(config)),
                                                           movie_sdk=bool(ledger.get('movie_sdk'))))
    if config['version'] == 'SCUS_942.40_MAIN':
        write_json(ROOT / 'objdiff.json', project)
    # Each version owns its project file as well as its linked objects.
    project['units'] = [dict(unit, **{key: str((ROOT / unit[key]).resolve())
                       for key in ['target_path', 'base_path'] if key in unit}) for unit in units]
    write_json(build / 'objdiff.json', project)
    report_path = build / 'report.json'
    subprocess.run([str(objdiff), 'report', 'generate', '-p', str(build), '-o', str(report_path), '-f', 'json-pretty'], check=True, cwd=ROOT)
    report = json.loads(report_path.read_text())
    check_report(report, config, ledger)
    out = ROOT / 'config/progress' / config['version']
    write_json(out / 'build.json', ledger)
    # Stage the actual CLI output, never a hand-computed substitute.
    subprocess.run([sys.executable, 'tools/bytematch.py', '--version', config['version'], '--stage-report', str(report_path)], check=True, cwd=ROOT)
    core_matched = sum(row['target_size'] for row in ledger['functions'] if row['exact'])
    core_matched += sum(row['target_size'] for row in ledger.get('sdk_functions', []))
    overlay_matched = sum(row['size'] for row in ledger.get('overlay_matching', {}).get('functions', []))
    overlay_sdk = sum(row['size'] for row in ledger.get('movie_sdk', []))
    print(f"Exact main code: {core_matched} / {core_code_size(config)} bytes; "
          f"exact overlay code: {overlay_matched + overlay_sdk} bytes "
          f"({overlay_matched} game, {overlay_sdk} SDK).")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--config', type=Path, default=ROOT / 'config/ps1_matching.json')
    parser.add_argument('--exe', type=Path, default=ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    parser.add_argument('--verify', action='store_true', help='Rebuild C and verify committed fingerprints/report without game inputs')
    parser.add_argument('--compile-only', action='store_true', help=argparse.SUPPRESS)
    parser.add_argument('--no-cache', action='store_true', help='Force a fresh compile; verification always uses this mode')
    args = parser.parse_args()
    config = load_config(args.config)
    coverage(config)
    if args.compile_only:
        compile_slots(config, use_cache=not (args.no_cache or args.verify))
        return
    objdiff = bootstrap()
    worker = ['python3', 'tools/matching.py', '--config', relative(args.config.resolve()), '--compile-only']
    if args.no_cache or args.verify:
        worker.append('--no-cache')
    linux_run(worker)
    ledger = json.loads((build_directory(config) / 'build.json').read_text())
    if args.verify:
        directory = ROOT / 'config/progress' / config['version']
        expected = json.loads((directory / 'build.json').read_text())
        if ledger != expected:
            raise ValueError('Rebuilt C fingerprints or source digest changed; regenerate the local objdiff report')
        check_report(json.loads((directory / 'report.json').read_text()), config, ledger)
        subprocess.run([sys.executable, 'tools/bytematch.py', '--version', config['version'], '--ci'], cwd=ROOT, check=True)
        print('ROM-free rebuild verified against the local objdiff report and original fingerprints.')
    else:
        generate(config, ledger, objdiff, args.exe)


if __name__ == '__main__':
    main()
