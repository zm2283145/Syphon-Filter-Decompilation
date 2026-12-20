"""Build a partial joint PAL MAIN ELF from fresh relocatable objects.

Run python3 regional/joint/italian_main.py in the matching Linux environment
with the selected PAL and US 1.0 disc inputs. Italy is the default.
Outputs stay under local/build/regional/<version>/joint/. With --sdk-dir, use PsyQ
4.3 LIB objects and write to joint-sdk/ instead. --with-data adds verified
initialized data labels and appends -data to the output directory name.
--with-storage adds authenticated BSS fields in a -storage output
directory. Combining --with-data and --with-storage also needs US 1.0 and
selected PAL BIN/INIT.OVL inputs. This adds no matching credit.
"""
import argparse
from pathlib import Path
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from regional_lib import BUILD, ROOT, ledger_for, load_versions, matching_config, read_json, sha, write_json
from bootstrap_matching import bootstrap
from elf32 import read_elf
from match_regional import build_version
from matching import ASM_FLAGS, asm_source_path, coverage, function_spans, source_bodies
from native_link import Unit, inspect, link
from native_priorities import rank
from native_sdk import assemble_text
from port_regional import US_CONFIG, US_EXE
from psyq_lib import parse_lib
from sdk_functions import load_sdk_functions
from italian_checks import check_call, check_named_call, original
from italian_rotation import rotation_unit, sdk_rotation
from italian_sections import SECTION_CALLS, confirm_interval, section_payload
from pal_profiles import ITALIAN as VERSION, PROFILES, reviewed

# These US assembly sources are self-contained. Require the exact same body in
# both originals AND a named regional R_MIPS_26 call from retained C. Several
# screen tests share identical code, so a unique byte search would be wrong.
ASSEMBLY_CALLS = {
    'EGSMathFIXMul': ('EGSMathFIX_VectorGetXZComponent', 28),
    'EGSMathFIXDiv': ('iCollisionPhysicsGetKineticFrictionForce', 112),
    'EGSMiscMemcpy': ('CopyMsgToSysQueue', 48),
    'EGSDisplayTransformWorldToScreen': ('ShadowUpdateObject', 292),
    'EGSFastCalculateZ': ('GTELOSLoop', 380),
    'EGSDisplayOnScreen': ('EGSAnimOnScreen', 48),
    'EGSDisplayTMDOnScreen': ('sub_800CDE88', 1792),
    'EGSDisplayGetSectorLightArray': ('EGSDisplayFindSectorWithLight', 56),
    'EGSDisplaySectorOnScreen': ('sub_800D3100', 1384),
    'LOSCalculateZ': ('LOSSortHits', 96),
    'LOSOnScreen': ('GobjLOSLoop', 404),
}


# Only entire unrelocated text sections with a single registered routine.
SDK_CALLS = {
    'EnterCriticalSection': ('PauseMusicUnderscore', 328),
    'ExitCriticalSection': ('PauseMusicUnderscore', 424),
    'GetTPage': ('EGSDisplayBuildPoly4FT', 132),
    'GsSortOt': ('SortHMDs', 3160),
    'MulMatrix0': ('EGSFrameGetRotationMatrix', 388),
    'ApplyMatrixLV': ('EGSGeometry_TransformVector', 16),
    'ApplyRotMatrix': ('ShadowCalculateFootprint', 904),
    'CompMatrixLV': ('EGSFrameGetMatrix', 228),
    'ApplyMatrixSV': ('EGSGeometry_GetBoxPoints', 96),
    'ScaleMatrix': ('EGSGeometry_GetBoxPoints', 288),
    'SetRotMatrix': ('ShadowCalculateFootprint', 712),
    'TransposeMatrix': ('EGSFrameGetRotationMatrix', 304),
    'strcat': ('EGSFileOpenPC', 44),
    'strcmp': ('EGSHogGetBlockByName', 120),
    'strcpy': ('SysLoadTextureCacheOverlay', 96),
    'strlen': ('PickupSetUseMsgText', 500),
    'strchr': ('EGSFileOpenPC', 56),
    'strrchr': ('EGSFileSearchCD', 48),
    'memcpy': ('InterfaceHealthMeterTexture', 72),
    'memset': ('CameraInit', 128),
    'rand': ('npcGrenadeLanded', 452),
    'srand': ('GameSysJoystick', 200),
    'printf': ('EGSDisplayMovieMalloc', 140),
}


def sdk_payload(obj, row):
    """Use library bytes only. Never materialize code from a retail comparison span."""
    text, = (s for s in obj.sections.values() if s.name == '.text')
    name = row['name']
    if (row['symbol'] != name or (name, text.id, 0) not in obj.xdefs.values()
            or text.patches or len(text.data) != row['size'] or sha(text.data) != row['target_sha256']):
        raise ValueError('Expected one complete unrelocated SDK section: ' + name)
    return bytes(text.data)


def bindings_for(ledger):
    bindings = {}
    for key in ('functions', 'global_symbols', 'external_functions'):
        for row in ledger[key]:
            name, value = row['name'], int(row['address'], 16)
            if bindings.setdefault(name, value) != value:
                raise ValueError('Conflicting regional bindings: ' + name)
    return bindings


def extra_units(folder, image, bindings, providers, spans, sdk_dir, profile):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    if sha(retail) != us['original_executable_sha256']:
        raise ValueError('US retail fingerprint mismatch')
    by_name = {row['name']: row for row in us['functions']}
    calls = reviewed(ASSEMBLY_CALLS, profile.omitted_assembly)
    archives = {}
    if sdk_dir is not None:
        sdk = load_sdk_functions(us)
        for row in sdk:
            if row['name'] in SDK_CALLS:
                if sum(r['library'] == row['library'] and r['module'] == row['module'] for r in sdk) != 1:
                    raise ValueError('Partitioned SDK module: ' + row['module'])
                by_name[row['name']] = row
            elif row['name'] in SECTION_CALLS:
                by_name[row['name']] = row
        calls.update(reviewed(SDK_CALLS | SECTION_CALLS, profile.omitted_sdk))
    for name, (caller, offset) in calls.items():
        source = by_name[name]
        address = bindings[name]
        unit = providers[caller]
        if unit.row['us_address'] != by_name[caller]['address']:
            raise ValueError('Unexpected US caller: ' + caller)
        symbol = 'sf_hog_compare' if name == 'strcmp' else name
        if bindings[symbol] != address:
            raise ValueError('Regional symbol alias differs: ' + symbol)
        check_named_call(read_elf(unit.path), offset, symbol)
        check_call(original(image, unit.row), offset, address)
        check_call(original(retail, by_name[caller]), offset, int(source['address'], 16))
        row = dict(source, address=hex(address))
        if original(image, row) != original(retail, source):
            raise ValueError('Provider differs across releases: ' + name)
        if name in SECTION_CALLS:
            extent = spans[address]['size']
            confirm_interval(source, address, extent, sdk, retail, image)
        elif name == 'EGSMathFIXDiv':
            # The provisional interval also holds a complete unnamed routine.
            # Validate its entire extent in both images but do not import it.
            tail = by_name['unidentified_code_800C6E24']
            start = address + source['size']
            if (int(tail['address'], 16) != int(source['address'], 16) + source['size']
                    or start + tail['size'] != bindings['EGSMiscMemcpy']
                    or original(image, dict(tail, address=hex(start))) != original(retail, tail)):
                raise ValueError('Unexpected code following EGSMathFIXDiv')
            # Once the tail is its own (assembly) ledger row it has its own inventory entry.
            extent = source['size'] + (0 if start in spans else tail['size'])
        else:
            extent = source['size']
        if spans[address]['size'] != extent:
            raise ValueError('Provider extent differs from the PAL inventory: ' + name)
        if name in SDK_CALLS or name in SECTION_CALLS:
            library = source['library']
            if library not in archives:
                archives[library] = parse_lib((sdk_dir / library).read_bytes())
            obj, = (m.obj for m in archives[library] if m.name == source['module'])
            if name in SECTION_CALLS:
                payload = section_payload(obj, source, address, sdk, retail, image)
            else:
                payload = sdk_payload(obj, source)
            if image.count(payload) != 1 or retail.count(payload) != 1:
                raise ValueError('Ambiguous SDK section: ' + name)
            provider = Unit('MAIN', row, None, True, bindings)
            assemble_text(folder, name, provider, payload, [])
            yield provider
            continue
        path = folder / (name + '.o')
        subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, '-o', path, asm_source_path(source)],
                       cwd=ROOT, check=True)
        yield Unit('MAIN', row, path, True, bindings)


def joint_main(version, ledger, build, sdk_dir=None, with_data=False, with_storage=False):
    if version['version'] != ledger['version'] or version['version'] not in PROFILES:
        raise ValueError('Expected a matching PAL version and C ledger')
    profile = PROFILES[version['version']]
    image = (ROOT / version['executable']).read_bytes()
    if sha(image) != version['executable_sha256']:
        raise ValueError('PAL retail fingerprint mismatch')
    config = matching_config(version, ledger)
    spans = {r['address']: r for r in function_spans(config)}
    total = sum(r['size'] for r in coverage(config))
    if total != version['text_size'] - sum(a['size'] for a in version['embedded_assets']):
        raise ValueError('PAL code scope differs')
    mode = 'joint-sdk' if sdk_dir is not None else 'joint'
    folder = build / (mode + ('-data' if with_data else '') + ('-storage' if with_storage else ''))
    folder.mkdir(exist_ok=True)
    bindings = bindings_for(ledger)
    # Hand-written assembly rows keep their reviewed assembly providers below; only C rows are C units.
    c_rows = [row for row in ledger['functions'] if not row.get('asm_source')]
    hand = [row for row in ledger['functions'] if row.get('asm_source')]
    units = [Unit('MAIN', row, build / row['name'] / 'function.o', True, bindings) for row in c_rows]
    providers = {u.name: u for u in units}
    if (len(providers) != len(units) or len(units) + len(hand) != ledger['verified_functions']
            or sum(u.size for u in units) + sum(r['size'] for r in hand) != ledger['verified_bytes']):
        raise ValueError('PAL C ledger differs')
    for unit in units:
        span = spans[unit.start]
        if span['name'] != unit.name or span['size'] != unit.size:
            raise ValueError('C extent differs from inventory: ' + unit.name)
    units.extend(extra_units(folder, image, bindings, providers, spans, sdk_dir, profile))
    selected_data = set()
    selected_asm = set(ASSEMBLY_CALLS) - profile.omitted_assembly
    selected_sdk = set(SDK_CALLS | SECTION_CALLS) - profile.omitted_sdk if sdk_dir is not None else set()
    expected_imports = {}
    tables, vectors = {}, {}
    if with_data and sdk_dir is not None:
        rotation, tables = rotation_unit(folder, image, bindings, providers, spans, sdk_dir)
        units.append(rotation)
        selected_asm.add(rotation.name)
        expected_imports[rotation.name] = {('rcossin_tbl', 5, 0), ('rcossin_tbl', 6, 0)}
        sdk_matrix = sdk_rotation(folder, image, bindings, providers, spans, sdk_dir, tables['rcossin_tbl'][0])
        units.append(sdk_matrix)
        selected_sdk.add(sdk_matrix.name)
        expected_imports[sdk_matrix.name] = expected_imports[rotation.name]
        from italian_math import math_units, literal_pool
        extras, more = math_units(folder, image, bindings, providers, spans, sdk_dir)
        tables.update(more)
        for unit in extras:
            units.append(unit)
            if unit.name == 'ratan2':
                selected_sdk.add(unit.name)
                expected_imports[unit.name] = {('ratan_tbl', 5, 0), ('ratan_tbl', 6, 0)}
            elif unit.row.get('library'):
                selected_sdk.add(unit.name)
                expected_imports[unit.name] = {('SQRT', 5, 0), ('SQRT', 6, 0)}
            else:
                selected_asm.add(unit.name)
                expected_imports[unit.name] = {('SQRT', 5, 0), ('SQRT', 6, 420)}
    if with_storage and tables:
        from pal_vectors import vector_tables, link_vectors
        constants, vectors = vector_tables(folder, version, ledger, image, bindings, providers, profile)
        if constants.keys() & tables.keys():
            raise ValueError('Vector and SDK providers overlap')
        tables.update(constants)
    sprites, sprite_fields = {}, []
    if with_data and with_storage:
        from pal_textures import texture_provider
        texture, sprites, sprite_fields = texture_provider(folder, version, ledger, bindings, providers, image)
        expected_imports[texture.name] = {(label, 2, 0) for label in texture.bindings}
        units.append(texture)
    if with_data:
        from italian_data import data_units, data_profile
        from pal_settings import settings_tables
        settings = settings_tables(folder, version, ledger, image, providers)
        if settings.keys() & tables.keys():
            raise ValueError('Settings and table providers overlap')
        objects, words, aliases, _ = data_profile(profile)
        selected_data = set(objects) | set(words) | set(aliases) | set(tables) | set(settings)
        data = list(data_units(folder, version, image, bindings, providers,
                               ledger['global_symbols'], {**tables, **settings}, profile, sprites))
        if sprites:
            selected_data.add(texture.name)
            selected_data.update(sprites)
            for name, (_, sites) in sprites.items():
                if sites:
                    expected_imports[name] = {(label, 2, 0) for label in sites.values()}
        weapons, = (unit for unit in data if unit.name == 'gWeaponInfo')
        selected_data.update(weapons.bindings)
        expected_imports[weapons.name] = {(label, 2, 0) for label in weapons.bindings}
        units.extend(data)
    if with_storage:
        from italian_storage import add_fields
        from pal_camera import camera_storage, camera_unit
        target, camera_field = camera_storage(folder, version, ledger, bindings, providers, image)
        if with_data:
            camera = camera_unit(folder, version, image, bindings['gCamera'], target)
            selected_data.add(camera.name)
            expected_imports[camera.name] = {(name, 2, 0) for name in camera.bindings}
            units.append(camera)
        bounds = add_fields(units, providers, folder, image, version, ledger, profile, camera_field, sprite_fields)
        from pal_gte import matrix_units
        for unit, references in matrix_units(folder, version, ledger, image, bindings, providers, spans, units):
            selected_asm.add(unit.name)
            expected_imports[unit.name] = references
            units.append(unit)
    targets, excluded, imports, trace = {}, {}, {}, {}
    pool_owners = set()
    if tables:
        literal_pool(units, folder, targets, image)
        pool_owners.add('EGSMath_VectorModulus')
    if vectors:
        link_vectors(units, folder, targets, image, vectors)
        pool_owners.update(vectors)
    for key, unit in enumerate(units):
        if unit.storage:
            imports[key] = set()
            continue
        targets['MAIN', unit.name] = original(image, unit.row)
        if ('rodata' in unit.row or 'rodata_slots' in unit.row) and unit.name not in pool_owners:
            excluded[key] = 'no verified regional .rdata section owner'
            continue
        result = inspect(unit, folder / f'{key}.o')
        if unit.name in expected_imports:
            if result != expected_imports[unit.name]:
                raise ValueError(f'Unexpected {unit.name} imports: {result}')
        elif (not unit.code or unit.row.get('asm_source') or unit.row.get('library')) and result:
            raise ValueError(f'{unit.name}: unsupported provider input {result}')
        if isinstance(result, str):
            excluded[key] = result
        else:
            imports[key] = result
    keys, missing = link(folder, 'MAIN', {k: units[k] for k in imports}, imports, targets,
                         version['global_pointer'], trace=trace)
    excluded.update({k: 'missing provider: ' + dep for k, dep in missing.items()})
    if set(keys) & excluded.keys() or len(keys) + len(excluded) != len(units):
        raise ValueError('Incomplete provider accounting')
    linked = [dict(name=units[k].name, address=hex(units[k].start), size=units[k].size,
                   object=f'{k}.o', kind='data' if not units[k].code else 'sdk' if units[k].row.get('library') else
                   'assembly' if units[k].row.get('asm_source') else 'code')
              for k in keys if not units[k].storage]
    if not pool_owners <= {r['name'] for r in linked if r['kind'] == 'code'}:
        raise ValueError('Constant pool owner lost during closure')
    if {r['name'] for r in linked if r['kind'] == 'assembly'} != selected_asm:
        raise ValueError('Assembly provider lost during closure')
    if {r['name'] for r in linked if r['kind'] == 'sdk'} != selected_sdk:
        raise ValueError('SDK provider lost during closure')
    if {r['name'] for r in linked if r['kind'] == 'data'} != selected_data:
        raise ValueError('Initialized data provider lost during closure')
    summary = dict(functions=sum(units[k].code for k in keys),
                   code=sum(units[k].size for k in keys if units[k].code),
                   data=sum(units[k].size for k in keys if not units[k].code and not units[k].storage),
                   assembly_functions=sum(r['kind'] == 'assembly' for r in linked),
                   assembly_bytes=sum(r['size'] for r in linked if r['kind'] == 'assembly'),
                   sdk_functions=sum(r['kind'] == 'sdk' for r in linked),
                   sdk_bytes=sum(r['size'] for r in linked if r['kind'] == 'sdk'),
                   functions_with_imports=sum(bool(imports[k]) for k in keys))
    storage = [dict(units[k].row, object=f'{k}.o') for k in keys if units[k].storage]
    if with_storage:
        if len(storage) != sum(u.storage for u in units):
            raise ValueError('Lost storage fields during closure')
        summary.update(clear_range=list(map(hex, bounds)), storage_bytes=sum(r['size'] for r in storage))
    report = dict(MAIN=dict(**summary, providers=linked, storage=storage,
                            excluded_padding={units[k].name: units[k].padding for k in keys if units[k].padding},
                            excluded={units[k].name: reason for k, reason in excluded.items()}))
    report['MAIN'].update(version=version['version'], executable_sha256=version['executable_sha256'],
                          map_sha256=sha((folder / 'MAIN.map').read_bytes()),
                          elf_sha256=sha((folder / 'MAIN.elf').read_bytes()))
    write_json(folder / 'report.json', report)
    write_json(folder / 'priorities.json', rank(units, imports, report, dict(MAIN=trace)))
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', choices=PROFILES, default=VERSION, help='PAL build (default: Italian)')
    parser.add_argument('--sdk-dir', type=Path, help='optional local PsyQ 4.3 LIB directory')
    parser.add_argument('--with-data', action='store_true', help='include verified initialized data labels')
    parser.add_argument('--with-storage', action='store_true', help='include witnessed startup-cleared fields')
    args = parser.parse_args()
    if args.sdk_dir is not None and not args.sdk_dir.is_dir():
        parser.error('--sdk-dir must name a local directory')
    bootstrap()
    version, = load_versions([args.version])
    ledger = ledger_for(version)
    if build_version(version, source_bodies(), use_cache=False):
        raise ValueError('PAL C rebuild differs')
    result = joint_main(version, ledger, BUILD / args.version, args.sdk_dir, args.with_data, args.with_storage)
    print(args.version, 'partial joint link', result)


if __name__ == '__main__':
    main()
