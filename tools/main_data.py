"""Main-executable data scope and SDK library category for ByteMatch accounting.

The retail PS-X EXE's initialized data (.rdata strings/jump tables/constants,
.data and .sdata) is partitioned into report units with an honest denominator.
Unmatched data units have no base object, so objdiff gives them zero credit.
A data object only earns credit when authored C, compiled with the pinned PS1
toolchain and linked at its original address, reproduces the original bytes.
Zero-initialized .sbss/.bss and linked asset hogs have no source-reconstructable
bytes and are excluded explicitly.

The SDK category marks main-core code that belongs to linked Sony PsyQ library
objects. It is a second category on existing core units, so core totals stay
unchanged; core units are only split at the SDK boundaries.
"""
import hashlib
import json
from pathlib import Path, PurePosixPath
import re

from embedded_assets import noncode_ranges

ROOT = Path(__file__).resolve().parents[1]
HASH = re.compile(r'[0-9a-f]{64}\Z')
NAME = re.compile(r'[A-Za-z_][A-Za-z_0-9]*\Z')
SECTIONS = {'.rdata': 'rodata', '.data': 'data', '.sdata': 'data'}
DATA_CATEGORY = dict(id='main_data', name='Main executable data')
# Main data units also belong to 'core' (the Main executable), so its default ByteMatch view carries the
# executable's Data measure beside its Code measure; objdiff keeps the two denominators separate.
DATA_UNIT_CATEGORIES = ['core', 'main_data']
SDK_CATEGORY = dict(id='sdk', name='Sony PsyQ SDK library code (main executable)')


def _int(value):
    if type(value) is int:
        return value
    if isinstance(value, str):
        return int(value, 0)
    raise ValueError('Main data address/size must be an integer')


def _fingerprint(value):
    if not isinstance(value, str) or not HASH.fullmatch(value):
        raise ValueError('Main data needs a lowercase SHA256 fingerprint')


def extract(image, address, size):
    load = int.from_bytes(image[0x18:0x1c], 'little')
    offset = 0x800 + address - load
    if offset < 0x800 or offset + size > len(image):
        raise ValueError('Data range outside the executable')
    return image[offset:offset + size]

def load_main_data(config, root=ROOT, image=None):
    """Validate metadata ROM-free; with image, authenticate every range."""
    relative = config.get('main_data_inventory')
    if relative is None:
        if config.get('text_data'):
            raise ValueError('Data inside .text requires main data tracking')
        return None
    if not isinstance(relative, str) or '\\' in relative or '..' in PurePosixPath(relative).parts:
        raise ValueError('Unsafe main data inventory path')
    root = Path(root).resolve()
    path = root.joinpath(*PurePosixPath(relative).parts).resolve()
    if not path.is_relative_to((root / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('Main data inventory must be JSON inside config/')
    spec = json.loads(path.read_text(encoding='utf-8'))
    if spec.get('schema_version') != 1 or spec.get('version') != config['version']:
        raise ValueError('Main data inventory belongs to a different version')
    if spec.get('original_executable_sha256') != config['original_executable_sha256']:
        raise ValueError('Main data inventory belongs to a different executable')
    text = (int(config['text_start'], 16), int(config['text_end_exclusive'], 16))
    if 'text_data' in spec:
        raise ValueError('Declare data inside .text in the main code configuration')
    claims, names = [], set()
    if config.get('text_data'):
        noncode_ranges(config)
        spec['text_data'] = config['text_data']
        claims.extend((_int(row['address']), _int(row['address']) + _int(row['size']))
                      for row in spec['text_data'])
    for section in spec['sections']:
        name, address, size = section.get('name'), _int(section['address']), _int(section['size'])
        if name not in SECTIONS or name in names:
            raise ValueError('Unsupported or duplicate main data section')
        names.add(name)
        if size <= 0 or not 0x80010000 <= address < address + size <= 0x80200000:
            raise ValueError('Main data section lies outside PS1 RAM')
        if address < text[1] and text[0] < address + size:
            raise ValueError('Main data section overlaps scoped core code')
        _fingerprint(section['sha256'])
        claims.append((address, address + size))
    claims.sort()
    if any(a[1] > b[0] for a, b in zip(claims, claims[1:])):
        raise ValueError('Main data sections overlap')
    for row in spec.get('excluded', []):
        if not isinstance(row.get('reason'), str) or not row['reason']:
            raise ValueError('Excluded main ranges need a documented reason')
        start, end = _int(row['address']), _int(row['end_exclusive'])
        if any(start < e and s < end for s, e in claims):
            raise ValueError('Excluded range overlaps tracked main data')
    sections = {s['name']: s for s in spec['sections']}
    for item in spec.get('objects', []):
        address, size = _int(item['address']), _int(item['size'])
        section = sections.get(item.get('section'))
        if section is None or size <= 0:
            raise ValueError('Data object must name a tracked section')
        start = _int(section['address'])
        if not start <= address < address + size <= start + _int(section['size']):
            raise ValueError('Data object lies outside its section')
    for row in spec.get('text_data', []):
        if 'presumed_padding' in row:
            check_presumed_padding(row)
    # Inline slots already passed noncode_ranges; never infer a new extent from a source.
    for row in spec.get('text_data', []):
        if 'source_path' in row:
            spec.setdefault('objects', []).append(dict(
                name=row['name'], address=row['address'], size=row['size'], section='.text',
                target_sha256=row['sha256'], source_path=row['source_path']))
    seen, objects = set(), []
    for item in spec.get('objects', []):
        name = item.get('name')
        if not isinstance(name, str) or not NAME.fullmatch(name) or name in seen:
            raise ValueError('Invalid or duplicate main data object name')
        seen.add(name)
        _fingerprint(item['target_sha256'])
        source = PurePosixPath(item.get('source_path', ''))
        if (source.parts[:2] != ('src', 'data') or source.suffix != '.c' or '..' in source.parts
                or not (root / source).is_file()):
            raise ValueError('Data object source must be an existing file under src/data/')
        objects.append(item)
    objects.sort(key=lambda o: _int(o['address']))
    if any(_int(a['address']) + _int(a['size']) > _int(b['address']) for a, b in zip(objects, objects[1:])):
        raise ValueError('Data objects overlap')
    for row in spec.get('sdk_code_ranges', []):
        start, end = _int(row['start']), _int(row['end_exclusive'])
        if start % 4 or end % 4 or not text[0] <= start < end <= text[1]:
            raise ValueError('SDK code range must lie inside the scoped core code')
        if not isinstance(row.get('libraries'), list) or not row['libraries']:
            raise ValueError('SDK code range needs its identified libraries')
    if image is not None:
        if hashlib.sha256(image).hexdigest() != spec['original_executable_sha256']:
            raise ValueError('Supply the hash-checked retail PS-X executable')
        for row in spec['sections'] + objects + [r for r in spec.get('text_data', []) if 'source_path' not in r]:
            digest = row.get('sha256', row.get('target_sha256'))
            if hashlib.sha256(extract(image, _int(row['address']), _int(row['size']))).hexdigest() != digest:
                raise ValueError('Original main data fingerprint mismatch: ' + row['name'])
    return spec

def check_presumed_padding(row):
    """A text_data slot the owner chose to count as zero padding rather than data.

    This is an accounting assumption, not proof of original alignment. The slot stays a
    non-code range in .text and is still authenticated against retail, but it must be all
    zero, has no source and leaves the Data denominator; reports show it separately.
    """
    reason = row['presumed_padding']
    size = _int(row['size'])
    if (not isinstance(reason, str) or not reason.strip() or 'source_path' in row
            or size <= 0 or row['sha256'] != hashlib.sha256(bytes(size)).hexdigest()):
        raise ValueError('Presumed padding must be a reasoned all-zero slot without source')


def presumed_padding(spec):
    """Text slots excluded from Data as presumed zero padding: [(name, address, size)]."""
    return [(row['name'], _int(row['address']), _int(row['size']))
            for row in (spec or {}).get('text_data', []) if 'presumed_padding' in row]


def data_units(spec):
    """Partition every tracked section exactly once; one unit per data source file."""
    units = []
    for section in spec['sections']:
        start = _int(section['address'])
        end = start + _int(section['size'])
        tag, kind = section['name'].lstrip('.'), SECTIONS[section['name']]

        def gap(cursor, stop):
            return dict(name=f'main_data/{tag}_{cursor:08X}', section=section['name'], kind=kind,
                        address=cursor, size=stop - cursor, recovered=False, objects=[],
                        symbol=f'__unrecovered_{tag}_{cursor:08X}')
        groups = {}
        for item in spec.get('objects', []):
            if item['section'] == section['name']:
                groups.setdefault(item['source_path'], []).append(item)
        cursor = start
        for source, items in sorted(groups.items(), key=lambda g: min(_int(o['address']) for o in g[1])):
            items = sorted(items, key=lambda o: _int(o['address']))
            address = _int(items[0]['address'])
            if any(_int(a['address']) + _int(a['size']) != _int(b['address']) for a, b in zip(items, items[1:])):
                raise ValueError(f'{source}: data objects of one source must be contiguous')
            size = sum(_int(o['size']) for o in items)
            if address < cursor:
                raise ValueError(f'{source}: data sources overlap')
            if cursor < address:
                units.append(gap(cursor, address))
            stem = PurePosixPath(source).stem
            units.append(dict(name=f'main_data/{stem}', section=section['name'], kind=kind, address=address,
                              size=size, recovered=True, symbol=stem, source_path=source,
                              objects=[o['name'] for o in items]))
            cursor = address + size
        if cursor < end:
            units.append(gap(cursor, end))
    for row in spec.get('text_data', []):
        if 'presumed_padding' in row:
            continue
        address = _int(row['address'])
        source = row.get('source_path')
        unit = dict(name=f'main_data/text_data/{address:08X}', section='.data', kind='data',
                    address=address, size=_int(row['size']), recovered=bool(source),
                    objects=[row['name']] if source else [], symbol=row['name'])
        if source:
            unit['source_path'] = source
        units.append(unit)
    return units


def sdk_ranges(spec):
    return [(_int(r['start']), _int(r['end_exclusive'])) for r in (spec or {}).get('sdk_code_ranges', [])]


def core_split_points(spec):
    return sorted({a for r in sdk_ranges(spec) for a in r})


def core_unit_categories(spec, address, size):
    """A core unit is SDK when it lies entirely inside an SDK range."""
    for start, end in sdk_ranges(spec):
        if start <= address and address + size <= end:
            return ['core', 'sdk']
        if address < end and start < address + size:
            raise ValueError('Core unit straddles an SDK boundary')
    return ['core']


def categories(spec):
    if spec is None:
        return []
    return [DATA_CATEGORY] + ([SDK_CATEGORY] if sdk_ranges(spec) else [])


def write_data_elf(path, unit, content):
    from overlay_report_elf import write_scope_elf
    write_scope_elf(path, [(unit['section'], unit['address'], content, unit['kind'])], 'MAIN', [0])


def build_data_units(spec, image, build, root=ROOT, data_ledger=None):
    """Write original data targets (and verified compiled bases) under local/."""
    root, build = Path(root).resolve(), Path(build).resolve()
    if not build.is_relative_to((root / 'local').resolve()):
        raise ValueError('Original data objects must remain in ignored local/')
    rows = {r['name']: r for r in (data_ledger or {}).get('objects', [])}
    records = []
    for unit in data_units(spec):
        content = extract(image, unit['address'], unit['size'])
        target = build.joinpath(*PurePosixPath(unit['name']).parts).with_suffix('.target.elf')
        write_data_elf(target, unit, content)
        record = dict(name=unit['name'], target_path=target.relative_to(root).as_posix(),
                      metadata=dict(source_path=unit.get('source_path', 'src/xport'), complete=False,
                                    progress_categories=list(DATA_UNIT_CATEGORIES)))
        if unit['recovered']:
            compiled = b''
            for name in unit['objects']:
                row = rows.get(name)
                if not row or not row['exact']:
                    raise ValueError('Data object lacks a verified exact compiled match: ' + name)
                part = (root / row['compiled_artifact']).read_bytes()
                if hashlib.sha256(part).hexdigest() != row['compiled_sha256']:
                    raise ValueError('Compiled data artifact changed: ' + name)
                compiled += part
            if compiled != content:
                raise ValueError('Compiled data differs from the original: ' + unit['symbol'])
            base = target.with_name(target.name.replace('.target.elf', '.base.elf'))
            write_data_elf(base, unit, compiled)
            record['base_path'] = base.relative_to(root).as_posix()
        records.append(record)
    return records


def check_data_report(report, spec, data_ledger=None):
    """Validate main data units; return (total_data, matched_data, units)."""
    expected = {u['name']: u for u in data_units(spec)}
    rows = (data_ledger or {}).get('objects', [])
    targets = {o['name']: o['target_sha256'] for o in spec.get('objects', [])}
    if any(r['exact'] and r.get('compiled_sha256') != targets.get(r['name']) for r in rows):
        raise ValueError('Exact data ledger row differs from its original fingerprint')
    exact = {r['name'] for r in rows if r['exact']}
    inline = {r['name']: r for r in spec.get('text_data', []) if 'source_path' in r}
    for row in rows:
        slot = inline.get(row['name'])
        if slot and row['exact'] and (row.get('source_path') != slot['source_path']
                                      or row.get('compiled_address') != f"0x{_int(slot['address']):08X}"
                                      or row.get('compiled_size') != _int(slot['size'])):
            raise ValueError('Compiled inline data differs from its original placement')
    units = [u for u in report['units'] if u['name'].startswith('main_data/')]
    if len(units) != len(expected) or {u['name'] for u in units} != set(expected):
        raise ValueError('Objdiff main data coverage differs from the data inventory')
    total = matched = 0
    for unit in units:
        spec_unit = expected[unit['name']]
        measures = unit.get('measures', {})
        if (unit.get('metadata', {}).get('complete') is not False
                or unit['metadata'].get('progress_categories') != DATA_UNIT_CATEGORIES):
            raise ValueError('Main data unit has invalid completion/category metadata')
        if int(measures.get('total_data', 0)) != spec_unit['size'] or int(measures.get('total_code', 0)):
            raise ValueError('Objdiff main data denominator differs from the data inventory')
        if unit.get('functions'):
            raise ValueError('Main data units cannot invent code functions')
        credited = int(measures.get('matched_data', 0))
        verified = spec_unit['recovered'] and all(name in exact for name in spec_unit['objects'])
        want = spec_unit['size'] if verified else 0
        if credited != want:
            raise ValueError('Objdiff main data credit differs from verified compiled data')
        total += spec_unit['size']
        matched += credited
    return total, matched, units

def data_linker_script(config, spec, group, referenced=None):
    """Bind referenced originals; place the source's data section at its first object."""
    bindings, names = {}, {item['name'] for item in group}
    for row in config['functions'] + config.get('external_functions', []) + config.get('global_symbols', []):
        bindings.setdefault(row['name'], _int(row['address']))
    for item in group:
        for name, address in item.get('symbols', {}).items():
            if not NAME.fullmatch(name) or bindings.get(name, _int(address)) != _int(address):
                raise ValueError('Invalid or conflicting data object symbol binding')
            bindings[name] = _int(address)
    for other in spec.get('objects', []):
        bindings.setdefault(other['name'], _int(other['address']))
    for name in names:
        bindings.pop(name, None)
    if referenced is not None:
        # Only bind what the source mentions, so unrelated new bindings keep the cache valid.
        bindings = {name: address for name, address in bindings.items() if name in referenced}
    start = min(_int(item['address']) for item in group)
    assignments = '\n'.join(f'PROVIDE({name} = 0x{address:08X});' for name, address in sorted(bindings.items()))
    return (assignments + f'\nSECTIONS {{ .data 0x{start:08X} : SUBALIGN(1) '
            '{ *(.rdata) *(.rodata) *(.data) *(.sdata) } '
            '/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.gnu.attributes) } }\n')


def compile_data_objects(config, spec, build, defines, use_cache=True, folder='main_data'):
    """Linux worker: compile each data source once and compare every object's linked bytes."""
    import subprocess
    from elf32 import read_elf
    from matching_cache import cache_key, remember, reusable, tool_fingerprints
    tools = tool_fingerprints(ROOT, {item.get('compiler', config['compiler']) for item in spec.get('objects', [])})
    rows, groups = [], {}
    for item in spec.get('objects', []):
        groups.setdefault(item['source_path'], []).append(item)
    rel = lambda p: Path(p).resolve().relative_to(ROOT.resolve()).as_posix()
    for source_path, group in groups.items():
        group = sorted(group, key=lambda o: _int(o['address']))
        start = _int(group[0]['address'])
        stem = PurePosixPath(source_path).stem
        directory = Path(build) / folder / stem
        directory.mkdir(parents=True, exist_ok=True)
        pp, asm, obj, elf, script = [directory / ('data.' + s) for s in ['i', 's', 'o', 'elf', 'ld']]
        subprocess.run(['cpp', '-P', *defines, '-nostdinc', '-Itools/ps1_compat', '-Iinclude',
                        source_path, '-o', rel(pp)], cwd=ROOT, check=True)
        referenced = set(re.findall(r'[A-Za-z_][A-Za-z_0-9]*', pp.read_text()))
        script.write_text(data_linker_script(config, spec, group, referenced), newline='\n')
        compilers = {item.get('compiler', config['compiler']) for item in group}
        if len(compilers) != 1:
            raise ValueError(f'{source_path}: one data source needs one compiler')
        compiler = compilers.pop()
        # Same key scheme as function slots; the cache stores data.elf under the name function.elf.
        key = cache_key('data:' + source_path, pp.read_bytes(), script.read_text(), compiler, config['compiler_flags'],
                        config['assembler_version'], [], tools)
        cached = directory / 'function.elf'
        if use_cache and reusable(directory, key):
            elf.write_bytes(cached.read_bytes())
        else:
            subprocess.run(['local/toolchain/' + compiler + '/cc1', *config['compiler_flags'], rel(pp), '-o', rel(asm)],
                           cwd=ROOT, check=True)
            with asm.open('rb') as source:
                subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + config['assembler_version'],
                                '--run-assembler', '-o', rel(obj)], cwd=ROOT, stdin=source, check=True)
            subprocess.run(['mipsel-linux-gnu-ld', '-T', rel(script), '-o', rel(elf), rel(obj)], cwd=ROOT, check=True)
            cached.write_bytes(elf.read_bytes())
            remember(directory, key)
        linked = read_elf(elf)
        if any(s['size'] and s['flags'] & 4 for s in linked['sections']):
            raise ValueError(f'{source_path}: data sources must not compile code')
        allocated = [s for s in linked['sections'] if s['size'] and s['flags'] & 2]
        if len(allocated) != 1 or allocated[0]['name'] != '.data' or allocated[0]['address'] != start:
            raise ValueError(f'{source_path}: expected one allocated data section at its first object')
        section = allocated[0]
        # cc1 2.7.2 emits no .size for data, so an object extends to the next label.
        index = linked['sections'].index(section)
        labels = sorted((s['value'], s['name']) for s in linked['symbols']
                        if s['section'] == index and s['type'] in (0, 1) and s['name'])
        bounds = {name: (value, following - value) for (value, name), following in
                  zip(labels, [v for v, _ in labels[1:]] + [start + section['size']])}
        for item in group:
            name, address, size = item['name'], _int(item['address']), _int(item['size'])
            if name not in bounds:
                raise ValueError(f'{name}: expected one compiled data object label')
            value, length = bounds[name]
            # The assembler pads each section to 16 bytes; that zero tail is not the object.
            if item is group[-1] and size < length < size + 16 and value + length == start + section['size'] \
                    and not any(section['data'][value - start + size:value - start + length]):
                length = size
            data = section['data'][value - start:value - start + length]
            artifact = directory / (name + '.bin')
            artifact.write_bytes(data)
            digest = hashlib.sha256(data).hexdigest()
            exact = value == address and length == size == len(data) and digest == item['target_sha256']
            rows.append(dict(name=name, source_path=source_path, address=item['address'], target_size=size,
                             compiled_address=f'0x{value:08X}', compiled_size=length, compiled_sha256=digest,
                             exact=exact, compiled_artifact=rel(artifact)))
            print(f'{name}: {length} data bytes at 0x{value:08X}, {"EXACT" if exact else "nonmatching"}', flush=True)
    return dict(objects=rows)
