"""Typed raw-overlay C matching, separate from MAIN and unknown scope markers.

Originals and compiler artifacts remain local. ROM-free validation checks the
tracked source/context/profile and the separately typed compiler ledger; local
generation additionally authenticates raw inputs and actual linked artifacts.
"""
import copy
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import subprocess
import tarfile

from embedded_assets import main_code_ranges, main_data_view
from elf32 import function_bytes, read_elf, write_text_elf
from organize_xport import functions
from overlay_scopes import load_scopes, integer
from overlay_inventory import inventory_digest, load_inventory

ROOT = Path(__file__).resolve().parents[1]
HASH = re.compile(r'[0-9a-f]{64}\Z')
IDENTIFIER = re.compile(r'[A-Za-z_][A-Za-z_0-9]*\Z')


# Reviewed overlay assembler profiles: none, or maspsx --expand-div (the
# divide-by-zero/overflow trap expansion MAIN already uses; retail decides).
REVIEWED_ASSEMBLER_FLAGS = ([], ['--expand-div'])
# Absolute (non-address) linker constants an overlay may name with `la`.
ABSOLUTE_SYMBOL_LIMIT = 0x00200000
JR_RA = 0x03E00008


def _check_cross_bank_call(call, target, own_id, bank, scopes, root, authenticate):
    """Validate a call from one overlay bank into an entry of a co-resident bank."""
    peer = scopes.get(call.get('bank'))
    evidence = call.get('identity_evidence')
    if peer is None or call['bank'] == own_id or not isinstance(evidence, str) or len(evidence.strip()) < 16:
        raise ValueError('Overlay cross-bank call needs a named peer bank and identity evidence')
    load = integer(peer['load_address'])
    if load < bank[1] and bank[0] < load + integer(peer['file_size']):
        raise ValueError('Overlay cross-bank call into an overlapping (not co-resident) bank')
    starts = [load + integer(r['file_offset']) for r in peer['code']]
    ranges = [(s, s + integer(r['size'])) for s, r in zip(starts, peer['code'])]
    if target % 4 or not any(a <= target < b for a, b in ranges):
        raise ValueError('Overlay cross-bank call outside the peer bank qualified code')
    if authenticate and target not in starts:
        raw = (Path(root) / peer['input']).read_bytes()
        offset = target - load
        if offset < 8 or int.from_bytes(raw[offset - 8:offset - 4], 'little') != JR_RA:
            raise ValueError('Overlay cross-bank call target is not a peer-bank function entry')


def digest(data):
    return hashlib.sha256(data).hexdigest()


def file_hash(path):
    return digest(Path(path).read_bytes())


def _unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('Duplicate overlay matching key: ' + key)
        result[key] = value
    return result


def _read(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'), object_pairs_hook=_unique)


def _hash(value):
    if not isinstance(value, str) or not HASH.fullmatch(value):
        raise ValueError('Overlay matching requires lowercase SHA256 fingerprints')


def _path(root, value, folder, suffix=None):
    if not isinstance(value, str) or '\\' in value or ':' in value:
        raise ValueError('Unsafe overlay matching path')
    relative = PurePosixPath(value)
    if relative.is_absolute() or '..' in relative.parts or not relative.parts:
        raise ValueError('Unsafe overlay matching path')
    path = root.joinpath(*relative.parts).resolve()
    if not path.is_relative_to((root / folder).resolve()) or (suffix and path.suffix != suffix):
        raise ValueError('Overlay matching path outside ' + folder)
    return path


def source_body(root, path, name, folder):
    """Use the same normalized UTF-8 body text as the compiler frontend."""
    path = _path(root, path, folder, '.c')
    text = path.read_text(encoding='utf-8-sig')
    selected = [f for f in functions(text) if f['name'] == name]
    if len(selected) != 1:
        raise ValueError('Expected one tracked overlay C definition: ' + name)
    f = selected[0]
    return text[f['start']:f['end']]


HELPER_KEYS = {'name', 'native_body_sha256', 'guest_body_sha256'}


def inline_helpers(root, fn, variant=None):
    """File-scope static inline helpers a row compiles in front of its body (prototype inline functions).

    Each helper is a hash-pinned `static inline` definition in the row's own native/guest source (guest name
    sf_<name>). The compiled object must still define only the row's function, so a helper emits no code of
    its own; it is audited together with the row. Returns the helper text for one variant."""
    helpers = fn.get('inline_helpers')
    if helpers is None:
        return ''
    if not isinstance(helpers, list) or not helpers or len(helpers) > 4:
        raise ValueError('Invalid overlay inline helper list')
    texts, seen = {'native': [], 'guest': []}, set()
    for h in helpers:
        if (not isinstance(h, dict) or set(h) != HELPER_KEYS or not isinstance(h['name'], str)
                or not IDENTIFIER.fullmatch(h['name']) or h['name'] in seen or h['name'] in (fn['name'], fn['guest_name'])):
            raise ValueError('Invalid overlay inline helper')
        seen.add(h['name'])
        for kind, symbol, folder in [('native', h['name'], 'src/recovered'), ('guest', 'sf_' + h['name'], 'src/xport')]:
            _hash(h[kind + '_body_sha256'])
            body = source_body(root, fn.get(kind + '_source'), symbol, folder)
            if not re.match(r'static\s+(?:__inline__|inline)\b', body.lstrip()):
                raise ValueError('Overlay inline helper must be a static inline definition: ' + symbol)
            if digest(body.encode()) != h[kind + '_body_sha256']:
                raise ValueError('Tracked overlay inline helper body changed: ' + symbol)
            texts[kind].append(body)
    return '' if variant is None else ''.join(t + '\n' for t in texts[variant])


def check_jump_table(slot, bank, load, address, size, data, original=None):
    """Validate a switch table view inside one already tracked overlay Data object."""
    from matching import unowned_alignment_pad
    keys = {'address', 'size', 'target_sha256'}
    if (not isinstance(slot, dict) or not keys <= set(slot) <= keys | {'unowned_alignment_pad', 'interior_alignment_pads'}
            or not isinstance(slot['address'], str) or type(slot['size']) is not int):
        raise ValueError('Invalid overlay jump table declaration')
    start, count = integer(slot['address']), slot['size']
    _hash(slot['target_sha256'])
    pad = unowned_alignment_pad(slot)
    if start % 4 or count < 4 or count % 4 or pad not in (0, 4):
        raise ValueError('Unaligned overlay jump table')
    gaps = interior_alignment_pads(slot)
    owners = [item for item in (data or {}).get('objects', [])
              if item['bank'] == bank and item['section'] == '.rdata'
              and integer(item['address']) <= start < start + count <= integer(item['address']) + integer(item['size'])]
    if len(owners) != 1:
        raise ValueError('Overlay jump table needs a single tracked read-only Data owner')
    if original is not None:
        off = start - load
        if off < 0 or off + count > len(original) or digest(original[off:off + count]) != slot['target_sha256']:
            raise ValueError('Original overlay jump table fingerprint mismatch')
        if any(original[off + g:off + g + 4] != bytes(4) for g in gaps):
            raise ValueError('Overlay interior alignment pad is not zero fill')
        check_destinations(original[off:off + count], address, size, gaps)
    return start, start + count


def interior_alignment_pads(slot):
    """Offsets of zero words between consecutive jump tables of one routine inside its slot.

    gcc 2.7.2 emits each switch table of a routine 8-byte aligned in the routine's one .rodata section; a
    7-entry table (28 bytes) is followed by a 4-byte zero word before the next table (TITLE 0x80148070).
    A reviewed slot may cover several tables and declare those words as "interior_alignment_pads":
    [{"offset": N, "reason": "..."}]: each a 4-byte zero word that ends on an 8-byte boundary of the slot,
    between two tables (never first or last). Pads are compiled and fingerprinted with the slot but are
    not jump targets."""
    pads = slot.get('interior_alignment_pads')
    if pads is None:
        return []
    if not isinstance(pads, list) or not pads or len(pads) > 8:
        raise ValueError('Invalid overlay interior alignment pads')
    offsets = []
    for pad in pads:
        if (not isinstance(pad, dict) or set(pad) != {'offset', 'reason'} or type(pad['offset']) is not int
                or not isinstance(pad['reason'], str) or len(pad['reason'].strip()) < 16):
            raise ValueError('Invalid overlay interior alignment pad')
        offset = pad['offset']
        if offset < 4 or offset % 4 or (offset + 4) % 8 or offset + 4 >= slot['size'] or offset in offsets:
            raise ValueError('Overlay interior alignment pad must be one word ending on an 8-byte boundary between tables')
        offsets.append(offset)
    return sorted(offsets)


def check_destinations(table, address, size, gaps=()):
    for offset in range(0, len(table), 4):
        if offset in gaps:
            continue
        target = int.from_bytes(table[offset:offset + 4], 'little')
        if target % 4 or not address <= target < address + size:
            raise ValueError('Overlay jump target outside its function')


def compiled_table(fn, sections):
    """Prove every allocated non-code byte in the linked function, including any padding."""
    from matching import rodata_status
    allocated = [s for s in sections if s['size'] and s.get('flags', 0) & 2 and not s['flags'] & 4]
    if 'rodata' not in fn:
        if allocated:
            raise ValueError('Overlay matching cannot silently omit allocated data')
        return None
    if len(allocated) != 1 or allocated[0]['name'] != '.rodata' or allocated[0]['flags'] & 1:
        raise ValueError('Overlay jump table must be the sole allocated read-only section')
    status = rodata_status(fn, sections)
    if not status['exact']:
        raise ValueError('Compiled overlay jump table differs from original')
    gaps = interior_alignment_pads(fn['rodata'])
    owned = allocated[0]['data'][:status['target_size']]
    if any(owned[g:g + 4] != bytes(4) for g in gaps):
        raise ValueError('Compiled overlay interior alignment pad is not zero fill')
    check_destinations(owned, integer(fn['address']), fn['size'], gaps)
    return status


def load_matching(config, root=ROOT, authenticate=False):
    """Load explicit C slots without promoting any normalized/native lead."""
    units, _ = _load_matching_with_scopes(config, root, authenticate)
    return units


def _load_matching_with_scopes(config, root, authenticate):
    """Return matching units together with the bank scopes used to validate them."""
    root = Path(root).resolve()
    inventory = config.get('overlay_matching_inventory')
    if inventory is None:
        return [], {}
    _path(root, inventory, 'config', '.json')
    catalog = load_inventory(inventory, root)
    units = copy.deepcopy(catalog['versions'].get(config['version']))
    if not isinstance(units, list) or not units:
        raise ValueError('Enabled overlay matching version needs explicit units')
    scopes = {s['id']: s for s in load_scopes(config, root, authenticate=authenticate)}
    _hash(config.get('original_executable_sha256'))
    gp = integer(config.get('global_pointer'))
    if gp % 4 or not 0x80000000 <= gp < 0x80200000:
        raise ValueError('Overlay matching needs the canonical MAIN GP')
    main_code = main_code_ranges(config)
    data = None
    seen_units = set()
    seen_names = {n for f in config.get('functions', []) for n in [f['name'], 'sf_' + f['name']]}
    seen_guest = set()
    for unit in units:
        if not isinstance(unit, dict) or unit.get('id') not in scopes or unit['id'] in seen_units:
            raise ValueError('Overlay matching needs a unique supported raw unit')
        seen_units.add(unit['id'])
        scope = scopes[unit['id']]
        for field in ['input', 'file_sha256']:
            if unit.get(field) != scope[field]:
                raise ValueError('Overlay matching raw identity differs from scope: ' + field)
        if integer(unit.get('load_address')) != integer(scope['load_address']):
            raise ValueError('Overlay matching raw identity differs from scope: load_address')
        header = _path(root, unit.get('header'), 'include', '.h')
        _hash(unit.get('header_sha256'))
        if file_hash(header) != unit['header_sha256']:
            raise ValueError('Overlay matching context header changed')
        rows = unit.get('functions')
        if not isinstance(rows, list) or not rows:
            raise ValueError('Overlay matching cannot create empty function units')
        load = integer(scope['load_address'])
        ranges = [(load + integer(r['file_offset']), load + integer(r['file_offset']) + integer(r['size']))
                  for r in scope['code']]
        claims = []
        tables = []
        original = (root / scope['input']).read_bytes() if authenticate else None
        for fn in rows:
            if not isinstance(fn, dict):
                raise ValueError('Invalid overlay matching function')
            name, guest = fn.get('name'), fn.get('guest_name')
            if (not isinstance(name, str) or not IDENTIFIER.fullmatch(name)
                    or name.startswith('__unrecovered_') or name in seen_names
                    or guest != 'sf_' + name or guest in seen_guest or guest in seen_names):
                raise ValueError('Conflicting overlay function/guest names')
            seen_names.add(name)
            seen_names.add(guest)
            seen_guest.add(guest)
            address, size = integer(fn['address']), integer(fn['size'])
            if address % 4 or size <= 0 or size % 4 or not any(a <= address < address + size <= b for a, b in ranges):
                raise ValueError('Overlay function outside one qualified code interval')
            if any(address < end and start < address + size for start, end in claims):
                raise ValueError('Overlapping overlay matching functions')
            claims.append((address, address + size))
            if 'rodata' in fn:
                if data is None:
                    from overlay_data import load_overlay_data
                    data = load_overlay_data(config, list(scopes.values()), root, authenticate=authenticate)
                start, stop = check_jump_table(fn['rodata'], unit['id'], load, address, size, data, original)
                if any(a < stop and start < b for a, b in tables):
                    raise ValueError('Overlapping overlay jump tables')
                tables.append((start, stop))
            for field in ['target_sha256', 'native_body_sha256', 'guest_body_sha256']:
                _hash(fn.get(field))
            for variant, symbol, folder in [('native', name, 'src/recovered'), ('guest', guest, 'src/xport')]:
                body = source_body(root, fn.get(variant + '_source'), symbol, folder)
                if digest(body.encode()) != fn[variant + '_body_sha256']:
                    raise ValueError('Tracked overlay ' + variant + ' body changed: ' + name)
            inline_helpers(root, fn)
            if fn.get('compiler') not in ('gcc-2.7.2-cdk', 'gcc-2.7.2-psx'):
                raise ValueError('Overlay matching requires the reviewed pinned CDK compiler')
            if fn.get('compiler_extra_flags') != [] or fn.get('assembler_flags') not in REVIEWED_ASSEMBLER_FLAGS:
                raise ValueError('Overlay first matching profile forbids unreviewed flag variants')
            globals_ = fn.get('global_symbols')
            if not isinstance(globals_, list):
                raise ValueError('Need explicit overlay global symbol list')
            names = {name, guest}
            for symbol in globals_:
                label = symbol.get('name')
                if not isinstance(label, str) or not IDENTIFIER.fullmatch(label) or label in names or label == '_gp':
                    raise ValueError('Conflicting overlay global symbol')
                names.add(label)
                a, n, width = integer(symbol['address']), integer(symbol['size']), symbol.get('access_width')
                if type(width) is not int or width not in (1, 2, 4) or a % width or n < width or not 0x80000000 <= a < a + n <= 0x80200000:
                    raise ValueError('Invalid overlay minimum RAM access view')
                if (any(a < end and start < a + n for start, end in ranges)
                        or not main_data_view(config, label, a, n)):
                    raise ValueError('Overlay RAM view intersects qualified code')
            externals = fn.get('external_functions', [])
            if not isinstance(externals, list):
                raise ValueError('Need explicit overlay external function list')
            for call in externals:
                label, target = call.get('name'), integer(call.get('address'))
                self_binding = label == name and target == address  # guest body naming its native twin
                if not isinstance(label, str) or not IDENTIFIER.fullmatch(label) or (label in names and not self_binding) or label == '_gp':
                    raise ValueError('Conflicting overlay external function')
                names.add(label)
                # Call targets are entry bindings only: permanent MAIN code,
                # another entry inside this same overlay bank image, or (with an
                # explicit "bank" and identity evidence) an entry inside the
                # qualified code of a co-resident bank whose load range does
                # not overlap this bank's.
                bank = (load, load + integer(scope['file_size']))
                peer = call.get('bank')
                if peer is not None:
                    _check_cross_bank_call(call, target, unit['id'], bank, scopes, root, authenticate)
                elif target % 4 or (target == address and not self_binding) or not any(a <= target < b for a, b in [bank, *main_code]):
                    raise ValueError('Overlay external function outside MAIN/same-bank code')
            absolutes = fn.get('absolute_symbols', [])
            if not isinstance(absolutes, list) or len(absolutes) > 4:
                raise ValueError('Need explicit overlay absolute symbol list')
            for symbol in absolutes:
                label, value = symbol.get('name'), integer(symbol.get('value'))
                if (not isinstance(label, str) or not IDENTIFIER.fullmatch(label) or label in names or label == '_gp'
                        or set(symbol) != {'name', 'value', 'identity_evidence'}
                        or not isinstance(symbol['identity_evidence'], str) or len(symbol['identity_evidence'].strip()) < 16):
                    raise ValueError('Conflicting overlay absolute symbol')
                names.add(label)
                # Link-time constants only (sizes/offsets): never a KSEG0/KSEG1 RAM or code address.
                if value % 4 or not 0 < value < ABSOLUTE_SYMBOL_LIMIT:
                    raise ValueError('Overlay absolute symbol outside the link-constant range')
            if authenticate and digest(original[address - load:address - load + size]) != fn['target_sha256']:
                raise ValueError('Original overlay whole-function fingerprint mismatch')
    return units, scopes


def matching_provenance(config, root=ROOT):
    if config.get('overlay_matching_inventory') is None:
        return None
    root = Path(root).resolve()
    units = load_matching(config, root)
    return dict(schema_version=1, inventory=config['overlay_matching_inventory'],
                inventory_sha256=inventory_digest(config['overlay_matching_inventory'], root),
                main_executable_sha256=config['original_executable_sha256'],
                global_pointer=config.get('global_pointer'),
                compiler_flags=config.get('compiler_flags'), assembler_version=config.get('assembler_version'),
                preprocessor_defines=config.get('preprocessor_defines', []), units=units)


def split_range_units(scopes, units, movie_sdk=()):
    """Known whole functions plus explicit unknown gaps; never padding credit."""
    from overlay_scopes import range_units
    originals = range_units(scopes)
    functions_by_unit = {u['id']: u['functions'] for u in units}
    if any('sdk_module' in fn for rows in functions_by_unit.values() for fn in rows):
        raise ValueError('Game source cannot claim an SDK module')
    if movie_sdk:
        from verify_movie_sdk import validate_scope
        scope, = (s for s in scopes if s['id'] == 'MOVIE')
        movie, = (u for u in units if u['id'] == 'MOVIE')
        validate_scope(movie_sdk, scope, movie)
        functions_by_unit['MOVIE'] = movie['functions'] + [
            dict(row, native_source='tools/verify_movie_sdk.py', sdk_module=row['module']) for row in movie_sdk]
    result = []
    for region in originals:
        if region['kind'] == 'data' and region.get('objects'):
            from overlay_data import split_data_region
            result.extend(split_data_region(region))
            continue
        rows = functions_by_unit.get(region['bank'], []) if region['kind'] == 'code' else []
        selected = sorted((f for f in rows if region['address'] <= integer(f['address']) < region['address'] + region['size']),
                          key=lambda f: integer(f['address']))
        if not selected:
            result.append(dict(region, recovered=False))
            continue
        cursor = region['address']
        for fn in selected:
            address = integer(fn['address'])
            if cursor < address:
                result.append(dict(region, name=region['name'] + '/unknown_' + f'{cursor:08X}',
                                   address=cursor, file_offset=region['file_offset'] + cursor - region['address'], size=address - cursor,
                                   symbol=f'__unrecovered_code_range_{region["bank"]}_{cursor:08X}', recovered=False))
            result.append(dict(region, name=region['name'] + '/' + fn['name'], address=address,
                               file_offset=region['file_offset'] + address - region['address'], size=fn['size'],
                               symbol=fn['name'], source_path=fn['native_source'], recovered=True, function=fn))
            cursor = address + fn['size']
        end = region['address'] + region['size']
        if cursor < end:
            result.append(dict(region, name=region['name'] + '/unknown_' + f'{cursor:08X}', address=cursor,
                               file_offset=region['file_offset'] + cursor - region['address'], size=end - cursor,
                               symbol=f'__unrecovered_code_range_{region["bank"]}_{cursor:08X}', recovered=False))
    return result


def _profile(config, fn):
    from matching import compiler_flags_for, preprocessor_defines
    return dict(compiler=fn['compiler'], compiler_flags=compiler_flags_for(config, fn),
                assembler_version=config['assembler_version'], assembler_flags=fn['assembler_flags'],
                defines=preprocessor_defines(config))


def _local_build(root, build):
    root, build = Path(root).resolve(), Path(build).resolve()
    if not build.is_relative_to((root / 'local').resolve()):
        raise ValueError('Overlay compiler artifacts must remain in ignored local/')
    return build


def _stable_tools(root, compiler_names):
    """Published provenance is reproducible across ROM-free Linux workers."""
    path = root / 'config/matching_toolchain.json'
    manifest = _read(path)
    compilers = {c['version']: c for c in [manifest['gcc'], *manifest.get('additional_compilers', [])]}
    if set(compiler_names) - compilers.keys():
        raise ValueError('Overlay compiler missing from pinned toolchain manifest')
    return dict(toolchain_manifest_sha256=file_hash(path),
                compiler_archives={n: compilers[n]['sha256'] for n in sorted(compiler_names)},
                maspsx_commit=manifest['maspsx']['commit'],
                worker={n: file_hash(root / 'tools' / n) for n in
                        ['overlay_matching.py', 'matching.py', 'matching_cache.py', 'elf32.py', 'maspsx_adapter.py']})


def _authenticate_tools(root, pins):
    # Do not download or alter pinned tools. Authentication is the same archive
    # relationship used by bootstrap_matching, repeated for this direct API.
    for name, expected in pins['compiler_archives'].items():
        archive = root / 'local/toolchain' / (name + '.tar.gz')
        if file_hash(archive) != expected:
            raise ValueError('Overlay compiler archive changed')
        with tarfile.open(archive) as tar:
            members = [m for m in tar.getmembers() if m.name.removeprefix('./') == 'cc1' and m.isfile()]
            if len(members) != 1 or digest(tar.extractfile(members[0]).read()) != file_hash(root / 'local/toolchain' / name / 'cc1'):
                raise ValueError('Overlay compiler differs from pinned archive')
    assembler = root / 'local/toolchain/maspsx'
    head = subprocess.check_output(['git', '-C', str(assembler), 'rev-parse', 'HEAD'], text=True).strip()
    dirty = subprocess.check_output(['git', '-C', str(assembler), 'status', '--porcelain'], text=True).strip()
    if head != pins['maspsx_commit'] or dirty:
        raise ValueError('Overlay assembler must be pinned and unmodified')


def _compile_variant(config, unit, fn, variant, build, root, tools, use_cache, scope):
    from matching import linker_script
    from matching_cache import cache_key, remember, reusable
    profile = _profile(config, fn)
    symbol = fn['name'] if variant == 'native' else fn['guest_name']
    path = fn[variant + '_source']
    body = source_body(root, path, symbol, 'src/recovered' if variant == 'native' else 'src/xport')
    directory = build / 'overlay-matching' / unit['id'] / fn['name'] / variant
    directory.mkdir(parents=True, exist_ok=True)
    source, pp, asm, obj, elf, script = [directory / ('function.' + suffix) for suffix in ['c', 'i', 's', 'o', 'elf', 'ld']]
    load, address = integer(scope['load_address']), integer(fn['address'])
    start, end = next((load + integer(r['file_offset']), load + integer(r['file_offset']) + integer(r['size']))
                      for r in scope['code'] if load + integer(r['file_offset']) <= address
                      < address + fn['size'] <= load + integer(r['file_offset']) + integer(r['size']))
    linker_config = dict(text_start=hex(start), text_end_exclusive=hex(end),
                         functions=[dict(name=symbol, address=fn['address'], size=fn['size'])],
                         global_symbols=fn['global_symbols'], global_pointer=config['global_pointer'])
    if 'rodata' in fn:
        linker_config['functions'][0]['rodata'] = fn['rodata']
    linker = ''.join(f'PROVIDE({c["name"]} = 0x{integer(c["address"]):08X});\n'
                     for c in fn.get('external_functions', []) if c['name'] != symbol)
    linker += ''.join(f'PROVIDE({c["name"]} = 0x{integer(c["value"]):08X});\n' for c in fn.get('absolute_symbols', []))
    linker += linker_script(linker_config, address)
    header = PurePosixPath(unit['header']).relative_to('include').as_posix()
    helpers = inline_helpers(root, fn, variant)
    source.write_text('#include "' + header + '"\n' + helpers + body + '\n', encoding='utf-8', newline='\n')
    relative = lambda p: p.relative_to(root).as_posix()
    subprocess.run(['cpp', '-P', *profile['defines'], '-nostdinc', '-Itools/ps1_compat', '-Iinclude',
                    relative(source), '-o', relative(pp)], cwd=root, check=True)
    script.write_text(linker, encoding='utf-8', newline='\n')
    key = cache_key(config['version'] + ':' + unit['id'] + ':' + variant + ':' + symbol,
                    pp.read_bytes(), linker, profile['compiler'], profile['compiler_flags'],
                    profile['assembler_version'], profile['assembler_flags'], tools)
    hit = use_cache and reusable(directory, key)
    if not hit:
        subprocess.run(['local/toolchain/' + profile['compiler'] + '/cc1', *profile['compiler_flags'],
                        relative(pp), '-o', relative(asm)], cwd=root, check=True)
        with asm.open('rb') as input_file:
            subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + profile['assembler_version'],
                            '--run-assembler', *profile['assembler_flags'], '-o', relative(obj)],
                           cwd=root, stdin=input_file, check=True)
        subprocess.run(['mipsel-linux-gnu-ld', '-T', relative(script), '-e', symbol,
                        '-o', relative(elf), relative(obj)], cwd=root, check=True)
    linked = read_elf(elf)
    symbols = [s for s in linked['symbols'] if s['name'] == symbol and s['type'] == 2]
    if len(symbols) != 1 or symbols[0]['value'] != address:
        raise ValueError('Overlay linker moved the whole function: ' + symbol)
    if 'inline_helpers' in fn and {s['name'] for s in linked['symbols'] if s['type'] == 2} != {symbol}:
        raise ValueError('Overlay inline helper emitted code of its own: ' + symbol)
    table = compiled_table(fn, linked['sections'])
    code = function_bytes(elf, symbol)
    if not code:
        raise ValueError('Empty overlay compiled function')
    if not hit:
        remember(directory, key)
    base = directory / 'base.elf'
    write_text_elf(base, code, address, symbol)
    result = dict(symbol=symbol, source=path, body_sha256=digest(body.encode()),
                  header=unit['header'], header_sha256=unit['header_sha256'], profile=profile,
                  compiled_size=len(code), compiled_sha256=digest(code),
                  exact=len(code) == fn['size'] and digest(code) == fn['target_sha256'],
                  preprocessed_sha256=file_hash(pp), linker_sha256=file_hash(script),
                  linked_artifact=relative(elf), linked_artifact_sha256=file_hash(elf),
                  base_artifact=relative(base), base_artifact_sha256=file_hash(base))
    if table is not None:
        result['rodata'] = table
    return result


def compile_matching(config, build, root=ROOT, use_cache=True):
    """Compile tracked native AND guest C. Verification does not need originals."""
    units, scopes = _load_matching_with_scopes(config, root, authenticate=False)
    if not units:
        return None
    from bytematch import source_digest
    from matching_cache import tool_fingerprints
    root = Path(root).resolve()
    build = _local_build(root, build)
    compiler_names = {f['compiler'] for u in units for f in u['functions']}
    stable_tools = _stable_tools(root, compiler_names)
    _authenticate_tools(root, stable_tools)
    tools = tool_fingerprints(root, compiler_names)
    tools['overlay_worker'] = file_hash(root / 'tools/overlay_matching.py')
    # Each key already holds the full linker script text, so edits to matching.py (core slot
    # driver) need not invalidate every overlay object; the compile/assemble tools stay keyed.
    if isinstance(tools.get('worker'), dict):
        tools['worker'] = {k: v for k, v in tools['worker'].items() if k != 'matching.py'}
    # Variants build in independent directories: compile them SF_MATCHING_JOBS at a time
    # (default 3, keep <= 3), keeping the ledger in inventory order.
    import concurrent.futures
    import os
    tasks = [(unit, fn, kind) for unit in units for fn in unit['functions'] for kind in ['native', 'guest']]
    jobs = max(1, int(os.environ.get('SF_MATCHING_JOBS', '3')))

    def run(task):
        unit, fn, kind = task
        return _compile_variant(config, unit, fn, kind, build, root, tools, use_cache, scopes[unit['id']])

    if jobs == 1 or len(tasks) <= 2:
        built = [run(task) for task in tasks]
    else:
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            built = list(pool.map(run, tasks))
    results = iter(built)
    rows = []
    for unit in units:
        for fn in unit['functions']:
            variants = {kind: next(results) for kind in ['native', 'guest']}
            rows.append(dict(unit=unit['id'], name=fn['name'], address=fn['address'], size=fn['size'],
                             target_sha256=fn['target_sha256'], native=variants['native'], guest=variants['guest'],
                             exact=all(v['exact'] for v in variants.values())))
    ledger = dict(schema_version=1, version=config['version'], source_digest=source_digest(root),
                  build_directory=build.relative_to(root).as_posix(),
                  provenance=matching_provenance(config, root), tools=stable_tools, functions=rows,
                  complete=all(r['exact'] for r in rows))
    path = build / ('overlay-build.json' if ledger['complete'] else 'overlay-build.failed.json')
    path.write_text(json.dumps(ledger, indent=2) + '\n', encoding='utf-8', newline='\n')
    (build / 'overlay-build.environment.json').write_text(json.dumps(tools, indent=2) + '\n', encoding='utf-8', newline='\n')
    if not ledger['complete']:
        raise ValueError('Overlay native/guest C no longer matches; preserved failed ledger, no report promotion')
    return ledger


def load_ledger(config, root=ROOT, ledger=None, authenticate_artifacts=False):
    """Reject stale/forged fields before report counting, without ROMs in CI."""
    units = load_matching(config, root)
    if not units:
        if ledger is not None:
            raise ValueError('Unexpected overlay matching ledger without configured functions')
        return None
    from bytematch import source_digest
    root = Path(root).resolve()
    if ledger is None:
        raise ValueError('Configured overlay functions require their compiler ledger')
    if (not isinstance(ledger, dict) or ledger.get('schema_version') != 1
            or ledger.get('version') != config['version'] or ledger.get('complete') is not True
            or ledger.get('source_digest') != source_digest(root)
            or ledger.get('provenance') != matching_provenance(config, root)):
        raise ValueError('Overlay compiler ledger has stale source/profile/raw provenance')
    rows = ledger.get('functions')
    expected = {(u['id'], f['name']): (u, f) for u in units for f in u['functions']}
    if not isinstance(rows, list) or len(rows) != len(expected):
        raise ValueError('Overlay ledger function coverage differs from manifest')
    tools = ledger.get('tools')
    if tools != _stable_tools(root, {f['compiler'] for u in units for f in u['functions']}):
        raise ValueError('Overlay compiler worker fingerprint changed')
    build = _path(root, ledger.get('build_directory'), 'local')
    seen = set()
    for row in rows:
        key = (row.get('unit'), row.get('name'))
        if key not in expected or key in seen:
            raise ValueError('Duplicate/unknown overlay ledger function')
        seen.add(key)
        unit, fn = expected[key]
        if any(row.get(k) != fn[k] for k in ['name', 'address', 'size', 'target_sha256']) or row.get('exact') is not True:
            raise ValueError('Overlay ledger target fingerprint/extent differs')
        for kind in ['native', 'guest']:
            v = row.get(kind)
            symbol = fn['name'] if kind == 'native' else fn['guest_name']
            if (not isinstance(v, dict) or v.get('symbol') != symbol or v.get('source') != fn[kind + '_source']
                    or v.get('body_sha256') != fn[kind + '_body_sha256'] or v.get('header') != unit['header']
                    or v.get('header_sha256') != unit['header_sha256'] or v.get('profile') != _profile(config, fn)
                    or v.get('compiled_size') != fn['size'] or v.get('compiled_sha256') != fn['target_sha256']
                    or v.get('exact') is not True):
                raise ValueError('Overlay native/guest compiled hash or source/profile differs')
            for field in ['preprocessed_sha256', 'linker_sha256', 'linked_artifact_sha256', 'base_artifact_sha256']:
                _hash(v.get(field))
            if 'rodata' in fn:
                from matching import unowned_alignment_pad
                slot = fn['rodata']
                pad = unowned_alignment_pad(slot)
                table = dict(address=slot['address'], target_size=slot['size'],
                             compiled_address=f"0x{integer(slot['address']):08X}",
                             compiled_size=slot['size'] + pad, compiled_sha256=slot['target_sha256'], exact=True)
                if pad:
                    table['unowned_alignment_pad'] = pad
                if v.get('rodata') != table:
                    raise ValueError('Overlay jump table proof differs from manifest')
            elif 'rodata' in v:
                raise ValueError('Undeclared overlay jump table proof')
            linked = _path(root, v.get('linked_artifact'), 'local', '.elf')
            base = _path(root, v.get('base_artifact'), 'local', '.elf')
            expected_directory = build / 'overlay-matching' / unit['id'] / fn['name'] / kind
            if (linked == base or linked.name != 'function.elf' or base.name != 'base.elf'
                    or linked.parent != expected_directory or base.parent != expected_directory):
                raise ValueError('Overlay base must identify its independent compiler artifact')
            if authenticate_artifacts:
                if (file_hash(linked.with_suffix('.i')) != v['preprocessed_sha256']
                        or file_hash(linked.with_suffix('.ld')) != v['linker_sha256']):
                    raise ValueError('Overlay preprocessed C or linker script changed')
                if file_hash(linked) != v['linked_artifact_sha256'] or file_hash(base) != v['base_artifact_sha256']:
                    raise ValueError('Overlay compiler artifact changed')
                for p in [linked, base]:
                    e = read_elf(p)
                    if p == linked and compiled_table(fn, e['sections']) != v.get('rodata'):
                        raise ValueError('Overlay artifact jump table differs')
                    symbols = [s for s in e['symbols'] if s['name'] == symbol and s['type'] == 2]
                    if len(symbols) != 1 or symbols[0]['value'] != integer(fn['address']):
                        raise ValueError('Overlay artifact symbol moved')
                    c = function_bytes(p, symbol)
                    if len(c) != fn['size'] or digest(c) != fn['target_sha256']:
                        raise ValueError('Overlay compiler artifact code differs')
    return ledger
