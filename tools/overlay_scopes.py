"""Validate reviewed overlay partitions and genuine objdiff category accounting.

No discovery, code reconstruction or matching credit is inferred here. Every
enabled bank needs an authenticated code/data/unclassified file partition.
Unknown banks/programs remain pending and do not create empty categories.
"""
import copy
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re

from embedded_assets import core_code_size
from overlay_report_elf import placeholder_name, write_scope_elf
from verify_movie_sdk import link_movie, manifest as movie_manifest

ROOT = Path(__file__).resolve().parents[1]
HASH = re.compile(r'[0-9a-f]{64}\Z')


def integer(value):
    if type(value) is int:
        return value
    if isinstance(value, str):
        return int(value, 0)
    raise ValueError('Scope address/size must be an integer')


def _relative(value, label):
    if not isinstance(value, str) or '\\' in value or ':' in value:
        raise ValueError('Unsafe ' + label + ' path')
    path = PurePosixPath(value)
    if path.is_absolute() or '..' in path.parts or not path.parts:
        raise ValueError('Unsafe ' + label + ' path')
    return path


def _unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('Duplicate overlay scope key: ' + key)
        result[key] = value
    return result


def _fingerprint(value):
    if not isinstance(value, str) or not HASH.fullmatch(value):
        raise ValueError('Scope needs a lowercase SHA256 fingerprint')


def load_scopes(config, root=ROOT, authenticate=False):
    """Validate metadata without originals in CI; authenticate only generation."""
    root = Path(root).resolve()
    inventory = config.get('overlay_scope_inventory')
    if inventory is None:
        return []
    relative = _relative(inventory, 'scope inventory')
    path = root.joinpath(*relative.parts).resolve()
    if (relative.parts[0] not in {'config', 'regional'}
            or not path.is_relative_to((root / relative.parts[0]).resolve()) or path.suffix != '.json'):
        raise ValueError('Scope inventory must be JSON inside config/ or regional/')
    catalog = json.loads(path.read_text(encoding='utf-8-sig'), object_pairs_hook=_unique)
    if catalog.get('schema_version') != 1 or catalog.get('default_category') != 'core':
        raise ValueError('Unsupported overlay scope inventory or default category')
    versions = catalog.get('versions')
    if not isinstance(versions, dict) or config['version'] not in versions:
        raise ValueError('Enabled version has no overlay scope inventory')
    scopes = copy.deepcopy(versions[config['version']])
    if not isinstance(scopes, list):
        raise ValueError('Overlay scopes must be a list')
    banks, categories = set(), set()
    for scope in scopes:
        bank, category = scope.get('id'), scope.get('category_id')
        if (not isinstance(bank, str) or not re.fullmatch(r'[A-Z][A-Z0-9_]*', bank)
                or bank in banks or category != 'overlay_' + bank.lower()
                or category in categories):
            raise ValueError('Invalid or duplicate overlay/category identity')
        banks.add(bank)
        categories.add(category)
        if scope.get('scope_status') != 'root_reviewed_supported_native_partition':
            raise ValueError('Pending overlay scopes cannot create progress categories')
        if not isinstance(scope.get('name'), str) or not scope['name'].strip():
            raise ValueError('Overlay category needs a descriptive name')
        source = _relative(scope.get('source_path'), 'source owner')
        source_path = root.joinpath(*source.parts).resolve()
        if source.parts[0] != 'src' or not source_path.is_relative_to((root / 'src').resolve()) or not source_path.exists():
            raise ValueError('Overlay source owner must be an existing authored source path')
        original = _relative(scope.get('input'), 'overlay input')
        input_path = root.joinpath(*original.parts).resolve()
        if original.parts[0] != 'analysis' or not input_path.is_relative_to((root / 'analysis').resolve()) or input_path.suffix.upper() != '.OVL':
            raise ValueError('Overlay input must stay in local analysis/')
        size, load = integer(scope['file_size']), integer(scope['load_address'])
        if size <= 0 or load % 4 or not 0x80010000 <= load < load + size <= 0x80200000:
            raise ValueError('Invalid raw overlay file/load range')
        _fingerprint(scope['file_sha256'])
        claims = []
        for kind in ['code', 'data', 'unclassified']:
            ranges = scope.get(kind)
            if not isinstance(ranges, list):
                raise ValueError('Need explicit code/data/unclassified lists')
            for region in ranges:
                offset, count = integer(region['file_offset']), integer(region['size'])
                if count <= 0 or not 0 <= offset < offset + count <= size:
                    raise ValueError('Overlay range lies outside its file')
                if kind == 'code' and (offset % 4 or count % 4):
                    raise ValueError('Code ranges must be word aligned')
                if 'address' in region and integer(region['address']) != load + offset:
                    raise ValueError('Runtime address differs from load plus file offset')
                _fingerprint(region['sha256'])
                if not isinstance(region.get('kind'), str) or not region['kind']:
                    raise ValueError('Range classification needs an explicit reviewed role')
                claims.append((offset, offset + count))
        if not scope['code'] and not scope['data']:
            raise ValueError('An empty/unclassified bank cannot create a category')
        cursor = 0
        for start, end in sorted(claims):
            if start != cursor:
                raise ValueError('Overlay partition overlaps or omits an unclassified gap')
            cursor = end
        if cursor != size:
            raise ValueError('Overlay partition must classify or explicitly exclude every file byte')
        if authenticate:
            data = input_path.read_bytes()
            if len(data) != size or hashlib.sha256(data).hexdigest() != scope['file_sha256']:
                raise ValueError('Original overlay file fingerprint mismatch: ' + bank)
            if data.startswith(b'PS-X EXE'):
                raise ValueError('Expected a raw overlay, not an executable wrapper')
            for kind in ['code', 'data', 'unclassified']:
                for region in scope[kind]:
                    start, count = integer(region['file_offset']), integer(region['size'])
                    if hashlib.sha256(data[start:start + count]).hexdigest() != region['sha256']:
                        raise ValueError('Original overlay range fingerprint mismatch: ' + bank)
    if not isinstance(catalog.get('pending_overlays', []), list) or not isinstance(catalog.get('pending_program_categories', []), list):
        raise ValueError('Pending scope inventories must remain lists')
    pending = catalog.get('pending_overlays', []) + catalog.get('pending_program_categories', [])
    if any(not isinstance(row, dict) for row in pending):
        raise ValueError('Pending scopes must be metadata records')
    if any(row.get('id') in categories | {'core', 'overlays'} for row in pending):
        raise ValueError('A category cannot be both pending and supported')
    from overlay_data import apply_partition, load_overlay_data
    data_spec = load_overlay_data(config, scopes, root, authenticate=authenticate)
    for scope in scopes if data_spec is not None else []:
        if scope['id'] in data_spec['banks']:
            apply_partition(scope, data_spec['banks'][scope['id']],
                            [o for o in data_spec.get('objects', []) if o['bank'] == scope['id']])
    return scopes


def scope_provenance(config, root=ROOT):
    if config.get('overlay_scope_inventory') is None:
        return None
    scopes = load_scopes(config, root)
    inventory = Path(root) / config['overlay_scope_inventory']
    return dict(inventory=config['overlay_scope_inventory'],
                inventory_sha256=hashlib.sha256(inventory.read_bytes()).hexdigest(),
                original_overlays=[dict(id=s['id'], file_sha256=s['file_sha256'],
                                       code_bytes=sum(integer(r['size']) for r in s['code']),
                                       data_bytes=sum(integer(r['size']) for r in s['data']),
                                       excluded_bytes=sum(integer(r['size']) for r in s['unclassified']))
                                   for s in scopes])


ASM_CATEGORY = dict(id='main_asm', name='Main executable: hand-written assembly')


def progress_categories(scopes, data_spec=None, asm=False, movie_sdk=False):
    from main_data import categories as data_categories
    categories = [dict(id='core', name='Main executable')] + ([ASM_CATEGORY] if asm else [])
    if scopes:
        categories.append(dict(id='overlays', name='Supported overlays'))
        categories.extend(dict(id=scope['category_id'], name=scope['name']) for scope in scopes)
        if movie_sdk:
            categories.append(dict(id='overlay_sdk', name='Supported overlays: linked PsyQ SDK'))
    return categories + data_categories(data_spec)


def range_units(scopes):
    units = []
    for scope in scopes:
        for kind in ['code', 'data']:
            for index, region in enumerate(scope[kind]):
                units.append(dict(name=f'overlays/{scope["id"]}/{kind}_{index}', bank=scope['id'],
                                  category=scope['category_id'], kind=kind, index=index,
                                  source_path=scope['source_path'], file_offset=integer(region['file_offset']),
                                  address=integer(scope['load_address']) + integer(region['file_offset']),
                                  size=integer(region['size']), symbol=placeholder_name(scope['id'], kind, index),
                                  objects=region.get('objects', [])))
    return units


def overlay_categories(unit):
    categories = ['overlays', unit['category']]
    if unit.get('function', {}).get('sdk_module'):
        categories.append('overlay_sdk')
    return categories


def build_report_units(config, build, root=ROOT, overlay_ledger=None, overlay_data_ledger=None):
    """Create raw targets and independently compiled bases under local/."""
    from elf32 import write_text_elf
    from overlay_data import load_overlay_data, verified_objects
    from overlay_matching import load_matching, load_ledger, split_range_units
    root, build = Path(root).resolve(), Path(build).resolve()
    if not build.is_relative_to((root / 'local').resolve()):
        raise ValueError('Original overlay objects must remain in ignored local/')
    scopes = load_scopes(config, root, authenticate=True)
    matching = load_matching(config, root, authenticate=True)
    verified = load_ledger(config, root, overlay_ledger, authenticate_artifacts=True)
    matched = {(r['unit'], r['name']): r for r in verified['functions']} if verified else {}
    data_spec = load_overlay_data(config, scopes, root, authenticate=True)
    exact_data = verified_objects(data_spec, overlay_data_ledger) if data_spec is not None else {}
    objects, payloads = [], {}
    for scope in scopes:
        raw = (root / scope['input']).read_bytes()
        if hashlib.sha256(raw).hexdigest() != scope['file_sha256']:
            raise ValueError('Overlay changed during report generation')
        payloads[scope['id']] = raw
    sdk = movie_manifest(config)
    units = split_range_units(scopes, matching, sdk)
    if sdk:
        lib_dir = Path(os.environ.get('SF_PSYQ_LIB', root / '../../sdk/4.3/LIB'))
        linked = link_movie(config, payloads['MOVIE'], lib_dir, root)
    for unit in units:
        start, count = unit['file_offset'], unit['size']
        target = build.joinpath(*PurePosixPath(unit['name']).parts).with_suffix('.elf')
        if not target.resolve().is_relative_to((root / 'local').resolve()):
            raise ValueError('Overlay target object escapes ignored local/')
        section = '.text' if unit['kind'] == 'code' else '.data'
        content = payloads[unit['bank']][start:start + count]
        if unit['kind'] == 'data':
            write_scope_elf(target, [(section, unit['address'], content, 'data')], unit['bank'], [unit['index']])
        elif unit['recovered'] or '/unknown_' in unit['name']:
            write_text_elf(target, content, unit['address'], unit['symbol'])
        else:
            write_scope_elf(target, [(section, unit['address'], content, unit['kind'])], unit['bank'], [unit['index']])
        record = dict(name=unit['name'], target_path=target.relative_to(root).as_posix(),
                      metadata=dict(source_path=unit['source_path'], complete=False,
                                    progress_categories=overlay_categories(unit)))
        sdk_module = unit.get('function', {}).get('sdk_module')
        if sdk_module:
            compiled = linked[sdk_module]
            if compiled != content:
                raise ValueError('Linked MOVIE SDK base differs from target: ' + unit['name'])
            base = target.with_name(target.stem + '.base.elf')
            write_text_elf(base, compiled, unit['address'], unit['symbol'])
            record['base_path'] = base.relative_to(root).as_posix()
        elif unit['recovered'] and unit['kind'] == 'data':
            compiled = b''
            for name in unit['objects']:
                row = exact_data.get(name)
                if row is None:
                    raise ValueError('Overlay data object lacks a verified exact compiled match: ' + name)
                part = (root / row['compiled_artifact']).read_bytes()
                if hashlib.sha256(part).hexdigest() != row['compiled_sha256']:
                    raise ValueError('Compiled overlay data artifact changed: ' + name)
                compiled += part
            if compiled != content:
                raise ValueError('Compiled overlay data differs from the original: ' + unit['name'])
            base = target.with_name(target.stem + '.base.elf')
            write_scope_elf(base, [(section, unit['address'], compiled, 'data')], unit['bank'], [unit['index']])
            record['base_path'] = base.relative_to(root).as_posix()
        elif unit['recovered']:
            row = matched[(unit['bank'], unit['symbol'])]
            if hashlib.sha256(content).hexdigest() != row['target_sha256']:
                raise ValueError('Overlay report slot differs from authenticated compiled target')
            record['base_path'] = row['native']['base_artifact']
            if record['base_path'] == record['target_path']:
                raise ValueError('Original overlay target cannot be its compiled base')
        objects.append(record)
    return scopes, objects


def check_scoped_report(report, config, root, core_units, core_slots, exact_names, expected_matched, overlay_ledger=None,
                        data_ledger=None, overlay_data_ledger=None):
    """Validate core counts and supported overlay Code/Data independently."""
    from overlay_matching import load_matching, load_ledger, split_range_units
    from main_data import check_data_report, core_unit_categories, load_main_data
    scopes = load_scopes(config, root)
    data_spec = load_main_data(config, root)
    data_total, data_matched, data_units = (check_data_report(report, data_spec, data_ledger)
                                            if data_spec is not None else (0, 0, []))
    from overlay_data import load_overlay_data, verified_objects
    overlay_data_spec = load_overlay_data(config, scopes, root)
    exact_data = verified_objects(overlay_data_spec, overlay_data_ledger) if overlay_data_spec is not None else {}
    matching = load_matching(config, root)
    verified = load_ledger(config, root, overlay_ledger)
    sdk = movie_manifest(config)
    expected = {unit['name']: unit for unit in split_range_units(scopes, matching, sdk)}
    overlay_data_matched = 0
    overlay_matched = sum(r['size'] for r in verified['functions']) if verified else 0
    overlay_matched_functions = len(verified['functions']) if verified else 0
    overlay_matched += sum(row['size'] for row in sdk)
    overlay_matched_functions += len(sdk)
    extra = [unit for unit in report['units'] if unit['name'].startswith('overlays/')]
    if len(core_units) + len(extra) + len(data_units) != len(report['units']):
        raise ValueError('Objdiff report has units outside the core, overlay and main data scopes')
    if len(extra) != len(expected) or {unit['name'] for unit in extra} != set(expected):
        raise ValueError('Objdiff overlay range coverage differs from reviewed scope inventory')
    for unit in extra:
        spec = expected[unit['name']]
        measures = unit.get('measures', {})
        if (unit.get('metadata', {}).get('complete') is not False
                or unit['metadata'].get('source_path') != spec['source_path']
                or unit['metadata'].get('progress_categories') != overlay_categories(spec)):
            raise ValueError('Unknown overlay unit has invalid completion/category metadata')
        code, data = (spec['size'], 0) if spec['kind'] == 'code' else (0, spec['size'])
        if int(measures.get('total_code', 0)) != code or int(measures.get('total_data', 0)) != data:
            raise ValueError('Objdiff overlay Code/Data denominator differs from supported range')
        if int(measures.get('total_units', 0)) != 1:
            raise ValueError('Objdiff overlay range must remain one actual unit')
        matched_code, matched_functions = (code, 1) if spec['recovered'] and code else (0, 0)
        matched_data = data if (spec['recovered'] and data and spec['objects']
                                and all(name in exact_data for name in spec['objects'])) else 0
        overlay_data_matched += matched_data
        if (int(measures.get('matched_code', 0)) != matched_code
                or int(measures.get('matched_functions', 0)) != matched_functions
                or int(measures.get('matched_data', 0)) != matched_data
                or any(float(measures.get(key, 0)) != 0 for key in ['complete_code', 'complete_data'])):
            raise ValueError('Objdiff promoted an unverified overlay range or omitted compiled matching')
        sections = unit.get('sections', [])
        if len(sections) != 1 or sections[0]['name'] != ('.text' if code else '.data') or int(sections[0]['size']) != spec['size']:
            raise ValueError('Objdiff overlay section differs from its supported range')
        functions = unit.get('functions', [])
        if code:
            if len(functions) != 1 or functions[0]['name'] != spec['symbol'] or int(functions[0]['size']) != code or int(functions[0].get('address', '0')) != 0:
                raise ValueError('Objdiff overlay placeholder differs from provisional code range')
            expected_fuzzy = 100 if spec['recovered'] else 0
            if float(functions[0].get('fuzzy_match_percent', 0)) != expected_fuzzy:
                raise ValueError('Objdiff promoted an unknown overlay code placeholder or rejected exact C')
        elif functions:
            raise ValueError('Data-only overlay range cannot invent code functions')
        if int(measures.get('total_functions', 0)) != (1 if code else 0):
            raise ValueError('Objdiff overlay placeholder counter differs from supported ranges')
    overlay_code = sum(r['size'] for r in expected.values() if r['kind'] == 'code')
    overlay_data = sum(r['size'] for r in expected.values() if r['kind'] == 'data')
    placeholder_count = sum(r['kind'] == 'code' for r in expected.values())
    measures = report['measures']
    if int(measures.get('total_code', 0)) != core_code_size(config) + overlay_code or int(measures.get('total_data', 0)) != overlay_data + data_total:
        raise ValueError('Objdiff omitted scoped Code/Data from the denominator')
    if (int(measures.get('matched_code', 0)) != expected_matched + overlay_matched
            or int(measures.get('matched_data', 0)) != data_matched + overlay_data_matched):
        raise ValueError('Objdiff matching totals differ from independent raw-byte hashes')
    if int(measures.get('complete_data', 0)) != 0 or ('total_units' in measures and int(measures['total_units']) != len(report['units'])):
        raise ValueError('Objdiff completion/unit counters differ from actual scoped units')
    if int(measures.get('total_functions', 0)) != len(core_slots) + placeholder_count or int(measures.get('matched_functions', 0)) != len(exact_names) + overlay_matched_functions:
        raise ValueError('Objdiff function counters differ from core entries and provisional overlay spans')
    if not scopes and data_spec is None and not report.get('categories'):
        return  # Legacy synthetic configurations remain usable without categories.
    categories = report.get('categories', [])
    asm = {fn['name'] for fn in config['functions'] if fn.get('asm_source')}
    identities = progress_categories(scopes, data_spec, asm=bool(asm), movie_sdk=bool(sdk))
    if len(categories) != len(identities) or {c['id'] for c in categories} != {c['id'] for c in identities}:
        raise ValueError('Objdiff categories differ from supported nonempty scopes')
    sizes = {s['name']: s['size'] for s in core_slots}
    for unit in core_units:
        functions = unit.get('functions', [])
        expected_categories = ['core']
        if data_spec is not None and functions:
            first = next(slot for slot in core_slots if slot['name'] == functions[0]['name'])
            expected_categories = core_unit_categories(data_spec, first['address'],
                                                       sum(sizes[f['name']] for f in functions))
        if len(functions) == 1 and functions[0]['name'] in asm:
            expected_categories = expected_categories + ['main_asm']
        if unit.get('metadata', {}).get('progress_categories') != expected_categories:
            raise ValueError('Core unit missing its independent core category or SDK category')
    for identity in identities:
        category = next(c for c in categories if c['id'] == identity['id'])
        if category.get('name') != identity['name']:
            raise ValueError('Objdiff category name differs from supported scope')
        selected = (core_units + data_units if identity['id'] == 'core' else data_units if identity['id'] == 'main_data'
                    else [u for u in core_units if 'sdk' in u['metadata']['progress_categories']] if identity['id'] == 'sdk'
                    else [u for u in core_units if 'main_asm' in u['metadata']['progress_categories']] if identity['id'] == 'main_asm'
                    else [u for u in extra if identity['id'] in u['metadata']['progress_categories']])
        expected_measures = dict(total_code=0, total_data=0, matched_code=0, matched_data=0, total_functions=0, matched_functions=0, total_units=len(selected))
        for unit in selected:
            for key in expected_measures:
                if key != 'total_units':
                    expected_measures[key] += int(unit.get('measures', {}).get(key, 0))
        if identity['id'] == 'core':
            expected_measures.update(total_code=core_code_size(config), total_data=data_total,
                                     matched_code=expected_matched, matched_data=data_matched,
                                     total_functions=len(core_slots), matched_functions=len(exact_names))
        actual = category.get('measures', {})
        if any(int(actual.get(key, 0)) != value for key, value in expected_measures.items()):
            raise ValueError('Objdiff category accounting differs from its actual units')
