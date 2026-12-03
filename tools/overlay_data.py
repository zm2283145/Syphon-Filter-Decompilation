"""Overlay initialized-data partition and from-source matching for ByteMatch.

config/overlay_scopes.json owns the reviewed code partition of every raw
overlay. The overlay data inventory owns its data partition: the overlay id
word plus .rdata before the first code byte, .data after the last code byte,
and the zero BSS tail (stored in the file image, but uninitialized storage),
which is excluded from the denominator. Bytes that are neither scoped code,
inventoried data nor documented BSS stay unclassified (not yet reviewed code).

A data object only earns credit when authored C under src/data/overlay/,
compiled with the pinned PS1 toolchain and linked at its runtime address,
reproduces the original bytes (same rules as main executable data).
"""
import hashlib
import json
from pathlib import Path, PurePosixPath
import re

ROOT = Path(__file__).resolve().parents[1]
HASH = re.compile(r'[0-9a-f]{64}\Z')
NAME = re.compile(r'[A-Za-z_][A-Za-z_0-9]*\Z')
SECTIONS = {'.rdata': 'rodata', '.data': 'data'}


def _int(value):
    if type(value) is int:
        return value
    if isinstance(value, str):
        return int(value, 0)
    raise ValueError('Overlay data offset/size must be an integer')


def _fingerprint(value):
    if not isinstance(value, str) or not HASH.fullmatch(value):
        raise ValueError('Overlay data needs a lowercase SHA256 fingerprint')


def load_overlay_data(config, scopes, root=ROOT, authenticate=False):
    """Validate the inventory against the scoped code ranges (ROM-free); authenticate on request."""
    relative = config.get('overlay_data_inventory')
    if relative is None:
        return None
    if not isinstance(relative, str) or '\\' in relative or '..' in PurePosixPath(relative).parts:
        raise ValueError('Unsafe overlay data inventory path')
    root = Path(root).resolve()
    path = root.joinpath(*PurePosixPath(relative).parts).resolve()
    if not path.is_relative_to((root / 'config').resolve()) or path.suffix != '.json':
        raise ValueError('Overlay data inventory must be JSON inside config/')
    spec = json.loads(path.read_text(encoding='utf-8'))
    if spec.get('schema_version') != 1 or spec.get('version') != config['version']:
        raise ValueError('Overlay data inventory belongs to a different version')
    by_id = {s['id']: s for s in scopes}
    banks = spec.get('banks')
    if not isinstance(banks, dict) or set(banks) - set(by_id):
        raise ValueError('Overlay data bank without a scoped overlay')
    raw = {}
    for bank, entry in banks.items():
        scope = by_id[bank]
        size, load = _int(scope['file_size']), _int(scope['load_address'])
        if authenticate:
            raw[bank] = (root / scope['input']).read_bytes()
            if hashlib.sha256(raw[bank]).hexdigest() != scope['file_sha256']:
                raise ValueError('Original overlay file fingerprint mismatch: ' + bank)
        code = [(_int(r['file_offset']), _int(r['file_offset']) + _int(r['size'])) for r in scope['code']]
        claims, names = [], []
        for row in entry.get('sections', []):
            if row.get('name') not in SECTIONS or not isinstance(row.get('evidence'), str) or not row['evidence']:
                raise ValueError('Overlay data section needs a supported name and its evidence')
            names.append(row['name'])
            claims.append((_int(row['file_offset']), _int(row['file_offset']) + _int(row['size']), row))
        for row in entry.get('excluded', []):
            if not isinstance(row.get('reason'), str) or not row['reason']:
                raise ValueError('Excluded overlay ranges need a documented reason')
            claims.append((_int(row['file_offset']), _int(row['file_offset']) + _int(row['size']), row))
        if not entry.get('sections') or len(set(names)) != len(names):
            raise ValueError('Overlay data bank needs distinct sections')
        claims.sort(key=lambda c: c[0])
        for start, end, row in claims:
            if not 0 <= start < end <= size:
                raise ValueError('Overlay data range outside its file: ' + bank)
            if any(start < b and a < end for a, b in code):
                raise ValueError('Overlay data range overlaps scoped code: ' + bank)
            _fingerprint(row['sha256'])
            if authenticate and hashlib.sha256(raw[bank][start:end]).hexdigest() != row['sha256']:
                raise ValueError('Original overlay data fingerprint mismatch: ' + bank)
        if any(a[1] > b[0] for a, b in zip(claims, claims[1:])):
            raise ValueError('Overlay data ranges overlap: ' + bank)
    seen = set()
    for item in spec.get('objects', []):
        name, bank = item.get('name'), item.get('bank')
        if not isinstance(name, str) or not NAME.fullmatch(name) or name in seen or bank not in banks:
            raise ValueError('Invalid or duplicate overlay data object')
        seen.add(name)
        load = _int(by_id[bank]['load_address'])
        offset, size = _int(item['file_offset']), _int(item['size'])
        if _int(item['address']) != load + offset or size <= 0:
            raise ValueError('Overlay data object address differs from load plus file offset')
        section = next((s for s in banks[bank]['sections'] if s['name'] == item.get('section')), None)
        if section is None:
            raise ValueError('Overlay data object must name a tracked section')
        start = _int(section['file_offset'])
        if not start <= offset < offset + size <= start + _int(section['size']):
            raise ValueError('Overlay data object lies outside its section')
        _fingerprint(item['target_sha256'])
        source = PurePosixPath(item.get('source_path', ''))
        if (source.parts[:3] != ('src', 'data', 'overlay') or source.suffix != '.c' or '..' in source.parts
                or not (root / source).is_file()):
            raise ValueError('Overlay data source must be an existing file under src/data/overlay/')
        if authenticate and hashlib.sha256(raw[bank][offset:offset + size]).hexdigest() != item['target_sha256']:
            raise ValueError('Original overlay data object fingerprint mismatch: ' + name)
    for bank in banks:
        items = sorted((o for o in spec.get('objects', []) if o['bank'] == bank), key=lambda o: _int(o['file_offset']))
        if any(_int(a['file_offset']) + _int(a['size']) > _int(b['file_offset']) for a, b in zip(items, items[1:])):
            raise ValueError('Overlay data objects overlap: ' + bank)
    return spec


def apply_partition(scope, entry, objects):
    """Replace a scope's data ranges with the inventoried sections; the remaining
    non-code bytes become excluded BSS or unclassified (unreviewed) ranges."""
    load, size = _int(scope['load_address']), _int(scope['file_size'])
    previous = {(_int(r['file_offset']), _int(r['size'])): r for r in scope['unclassified'] + scope['data']}
    data = []
    for row in sorted(entry['sections'], key=lambda r: _int(r['file_offset'])):
        start = _int(row['file_offset'])
        data.append(dict(file_offset=start, size=_int(row['size']), sha256=row['sha256'], address=hex(load + start),
                         kind='overlay_' + row['name'].lstrip('.'), section=row['name'],
                         objects=[o for o in objects if o['section'] == row['name']]))
    excluded = entry.get('excluded', [])
    claims = sorted([(_int(r['file_offset']), _int(r['file_offset']) + _int(r['size'])) for r in scope['code']]
                    + [(r['file_offset'], r['file_offset'] + r['size']) for r in data]
                    + [(_int(r['file_offset']), _int(r['file_offset']) + _int(r['size'])) for r in excluded])
    unclassified, cursor = [], 0

    def free(start, end):
        # A free piece equal to an earlier reviewed range keeps that record.
        if (start, end - start) in previous:
            unclassified.append(previous[(start, end - start)])
        else:
            unclassified.append(dict(file_offset=start, size=end - start, sha256=None, derived=True,
                                     kind='unreviewed_between_scoped_code_and_overlay_data'))
    for start, end in claims:
        if cursor < start:
            free(cursor, start)
        cursor = max(cursor, end)
    if cursor < size:
        free(cursor, size)
    for row in excluded:
        unclassified.append(dict(file_offset=_int(row['file_offset']), size=_int(row['size']), sha256=row['sha256'],
                                 kind='overlay_bss_zero_storage_not_initialized_data'))
    scope['data'] = data
    scope['unclassified'] = sorted(unclassified, key=lambda r: _int(r['file_offset']))


def split_data_region(region):
    """Partition one data section into per-source recovered units and gaps."""
    groups = {}
    for item in region.get('objects', []):
        groups.setdefault(item['source_path'], []).append(item)
    result, cursor = [], region['address']
    end = region['address'] + region['size']

    def gap(start, stop):
        result.append(dict(region, name=region['name'] + f'/unknown_{start:08X}', address=start,
                           file_offset=region['file_offset'] + start - region['address'], size=stop - start,
                           symbol=f'__unrecovered_data_range_{region["bank"]}_{start:08X}', recovered=False))
    for source, items in sorted(groups.items(), key=lambda g: min(_int(o['address']) for o in g[1])):
        items = sorted(items, key=lambda o: _int(o['address']))
        if any(_int(a['address']) + _int(a['size']) != _int(b['address']) for a, b in zip(items, items[1:])):
            raise ValueError(f'{source}: overlay data objects of one source must be contiguous')
        address = _int(items[0]['address'])
        if address < cursor:
            raise ValueError(f'{source}: overlay data sources overlap')
        if cursor < address:
            gap(cursor, address)
        stem = PurePosixPath(source).stem
        size = sum(_int(o['size']) for o in items)
        result.append(dict(region, name=region['name'] + '/' + stem, address=address,
                           file_offset=region['file_offset'] + address - region['address'], size=size,
                           symbol=stem, source_path=source, recovered=True, objects=[o['name'] for o in items]))
        cursor = address + size
    if cursor < end:
        gap(cursor, end)
    return result


def data_flags(config):
    """Overlay data is never gp-addressed (it lies outside the MAIN gp window), so it is
    compiled with -G0: small objects stay in .data/.rdata in source order."""
    return [('-G0' if flag.startswith('-G') else flag) for flag in config['compiler_flags']]


def compile_overlay_data(config, spec, build, defines, use_cache=True):
    from main_data import compile_data_objects
    flagged = dict(config, compiler_flags=data_flags(config))
    return compile_data_objects(flagged, spec, build, defines, use_cache=use_cache, folder='overlay_data')


def verified_objects(spec, ledger):
    """Ledger rows of the objects whose compiled bytes equal the original fingerprint."""
    rows = (ledger or {}).get('objects', [])
    targets = {o['name']: o['target_sha256'] for o in (spec or {}).get('objects', [])}
    if len(rows) != len(targets) or {r['name'] for r in rows} != set(targets):
        raise ValueError('Overlay data ledger coverage differs from the inventory')
    if any(r['exact'] and r.get('compiled_sha256') != targets.get(r['name']) for r in rows):
        raise ValueError('Exact overlay data ledger row differs from its original fingerprint')
    return {r['name']: r for r in rows if r['exact']}