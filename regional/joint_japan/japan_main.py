"""Build a partial joint Japanese MAIN ELF with the shared regional linker.

Run python3 regional/joint_japan/japan_main.py --sdk-dir PATH in the matching
Linux environment with the Japanese and US 1.0 disc inputs. All three provider
groups are always linked: PsyQ 4.3 sections, initialized data and
startup-cleared storage. Output stays under
local/build/regional/SLPS_022.16_MAIN/joint-sdk-data-storage/.

The checks in regional/joint are reused unchanged. Japan keeps the US 240-line
display, so the camera rectangle and compass marks must equal the US bytes and
use the US sources instead of the PAL ones. The line-of-sight flags have the PAL
layout and get a Japanese source.
This directory is separate because link/pal.json fingerprints regional/joint.
"""
import argparse
import os
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / d) for d in ('regional/joint', 'regional/tools', 'tools')]
import italian_data
import italian_main
import italian_math
import japan_data
import pal_camera
import pal_profiles
import pal_settings
import pal_textures
import pal_vectors
from italian_data import compile_source
from italian_main import BUILD, bootstrap, build_version, joint_main, ledger_for, load_versions, source_bodies
from italian_checks import check_call, check_named_call, original
from italian_storage import startup
from elf32 import read_elf
from main_data import extract, load_main_data
from matching import ASM_FLAGS, asm_source_path
from native_link import Unit, assemble_data, camera_word
from native_sdk import assemble_text
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from psyq_lib import parse_lib
from regional_lib import matching_config, read_json, sdk_functions, sha

VERSION = 'SLPS_022.16_MAIN'
VIEW = (0, 0, 384, 240)
FLAGS = 'regional/joint_japan/los_flags.c'
# Import-free routines beyond the PAL set. Fixed lists: a lost provider fails the link.
PROVIDERS = read_json(Path(__file__).with_name('providers.json'))
_ledger_bindings = italian_main.bindings_for
_shared_units = italian_main.extra_units
_shared_calls = italian_main.ASSEMBLY_CALLS, italian_main.SDK_CALLS
_shared_pool = italian_math.literal_pool
_shared_settings = pal_settings.settings_tables


def bindings_for(ledger):
    """The Japanese ledger leaves credited SDK callees to the SDK manifest."""
    if ledger['version'] != VERSION:
        raise ValueError('Expected the Japanese ledger')
    version, = load_versions([VERSION])
    bindings = _ledger_bindings(ledger)
    for row in sdk_functions(version, ledger):
        address = int(row['address'], 16)
        if bindings.setdefault(row['name'], address) != address:
            raise ValueError('SDK manifest differs from the ledger: ' + row['name'])
    return bindings


def check_suffix(before, after):
    """Bullet IDs, compass rectangles and interface steps are the US bytes."""
    if len(before) != 324 or len(after) != 324 or before[60:] != after[60:]:
        raise ValueError('Japanese texture table differs from US')


def camera_storage(folder, version, ledger, bindings, providers, image):
    """pal_camera.camera_storage with the same 240-line view in both releases."""
    snap, init = providers[pal_camera.SNAP], providers['CameraInit']
    obj = read_elf(snap.path)
    refs = [(off, info & 255) for s in obj['sections'] if s['name'] == '.rel.text'
            for off, info in struct.iter_unpack('<II', s['data']) if obj['symbols'][info >> 8]['name'] == 'gCamera']
    if refs != [(0x68, 7)] or pal_camera.POINTER in bindings:
        raise ValueError('Unexpected camera pointer relocation')
    obj = read_elf(init.path)
    check_named_call(obj, 0x80, 'memset')
    check_named_call(obj, 0x104, 'EGSCameraCreate')
    us = read_json(US_CONFIG)
    us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    labels = {r['name']: int(r['address'], 16) for key in ('functions', 'external_functions', 'global_symbols')
              for r in us[key]}
    source = {r['name']: r for r in us['functions']}
    targets = []
    for cfg, raw, names, rows in ((us, US_EXE.read_bytes(), labels, source),
                                  (matching_config(version, ledger), image, bindings,
                                   {u.name: u.row for u in (snap, init)})):
        gp = int(cfg['global_pointer'], 16)
        caller = verify_body(folder, snap, cfg, rows[snap.name], raw)
        body = verify_body(folder, init, cfg, rows[init.name], raw)
        check_call(body, 0x80, names['memset'])
        check_call(body, 0x104, names['EGSCameraCreate'])
        if tuple(struct.unpack_from('<I', body, off)[0] for off in (0, 0x20, 0x84, 0xe8)) != (
                0x27bdff98, 0x8fb7007c, 0x24060d48, 0x02e03821):
            raise ValueError('Different camera view forwarding or clear size')
        address = names['gCamera']
        pal_camera.check_views(cfg['global_symbols'], address, True)
        pal_camera.camera_access(caller, address, gp)
        pal_camera.setup_window(raw, names, gp)
        data = extract(raw, address, 12)
        target, *view = struct.unpack('<I4h', data)
        start, end = startup(raw, gp)
        if (tuple(view) != VIEW or target % 4 or not start <= target <= end - 3400
                or target + 3400 != names['sf_game_camera_control']
                or cfg is us and camera_word({('MAIN', snap.name): caller, ('MAIN', 'gCamera'): data}, gp)[0] != target):
            raise ValueError('Unverified camera placement or display rectangle')
        targets.append(target)
    return targets[1], ((targets[1], 4), ('MAIN', snap.name, 0x70, pal_camera.POINTER, 0))


def camera_unit(folder, version, image, address, target):
    """Compile the published US label once for Japan and check it in both images."""
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    row, = (r for r in load_main_data(us, image=retail)['objects'] if r['name'] == 'gCamera')
    before, after = original(retail, row), extract(image, address, 12)
    if (row['size'] != 12 or row['section'] != '.sdata' or set(row['symbols']) != {pal_camera.POINTER}
            or before[4:] != after[4:] or struct.unpack_from('<I', after)[0] != target):
        raise ValueError('Unverified camera data extent or pointer')
    directory = folder / 'camera-japan'
    directory.mkdir(exist_ok=True)
    asm = compile_source(directory, row['source_path'], row.get('compiler', us['compiler']), us, version, True)
    pal_camera.check_label(read_elf(asm.with_suffix('.o')), after, 4)
    unit = Unit('MAIN', row, asm, False, {})
    assemble_data([unit], directory)
    pal_camera.check_label(read_elf(unit.path), after, 0)
    regional = dict(row, address=hex(address), target_sha256=sha(after), symbols={pal_camera.POINTER: hex(target)})
    return Unit('MAIN', regional, unit.path, False, {pal_camera.POINTER: target})


def sdk_section(obj, row, image):
    """The routine's bytes from a complete unrelocated library section found at its address."""
    text, = (s for s in obj.sections.values() if s.name == '.text' and s.data)
    full = bytes(text.data)
    offset = row.get('section_offset') or 0
    payload = full[offset:offset + row['size']]
    if (text.patches or obj.xrefs or sha(payload) != row['target_sha256']
            or extract(image, int(row['address'], 16) - offset, len(full)) != full):
        raise ValueError('Unconfirmed unrelocated SDK section: ' + row['name'])
    return payload


def extra_units(folder, image, bindings, providers, spans, sdk_dir, profile):
    """The reviewed PAL providers, then import-free routines the Japanese ledger credits."""
    italian_main.ASSEMBLY_CALLS, italian_main.SDK_CALLS = _shared_calls
    yield from _shared_units(folder, image, bindings, providers, spans, sdk_dir, profile)
    version, = load_versions([VERSION])
    ledger = ledger_for(version)
    assembly = {r['name']: r for r in ledger['functions'] if r.get('asm_source')}
    library = {r['name']: r for r in sdk_functions(version, ledger)}
    archives = {}
    for kind, rows in (('assembly', assembly), ('sdk', library)):
        for name in PROVIDERS[kind]:
            row = rows[name]
            if spans[int(row['address'], 16)]['size'] != row['size']:
                raise ValueError('Provider extent differs from the inventory: ' + name)
            unit = Unit('MAIN', row, folder / (name + '.o'), True, bindings)
            if kind == 'assembly':
                subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, '-o', unit.path, asm_source_path(row)],
                               cwd=ROOT, check=True)
            else:
                if row['library'] not in archives:
                    archives[row['library']] = parse_lib((sdk_dir / row['library']).read_bytes())
                obj, = (m.obj for m in archives[row['library']] if m.name == row['module'])
                assemble_text(folder, name, unit, sdk_section(obj, row, image), [])
            yield unit
    # joint_main reads these after its extra units and requires every name to survive closure.
    italian_main.ASSEMBLY_CALLS, italian_main.SDK_CALLS = (
        calls | dict.fromkeys(PROVIDERS[kind]) for calls, kind in zip(_shared_calls, ('assembly', 'sdk')))


def literal_pool(units, folder, targets, image):
    """Also link each compiled switch table that refers only to its own function.

    The table is the compiler's .rodata for a credited ledger row, at the slot
    that row proves. inspect() rejects a table with any other reference.
    """
    _shared_pool(units, folder, targets, image)
    for unit in units:
        slot = unit.row.get('rodata')
        if not unit.code or unit.name in pal_vectors.VECTORS or unit.name == italian_math.MODULUS or not slot:
            continue
        table = extract(image, int(slot['address'], 16), slot['size'])
        if sha(table) != slot['target_sha256']:
            raise ValueError('Wrong original read-only table: ' + unit.name)
        unit.table = slot
        unit.row = {k: v for k, v in unit.row.items() if k != 'rodata'}
        targets['MAIN', unit.name, 'table'] = table


def settings_tables(folder, version, ledger, image, providers):
    """The reviewed settings words, then the pinned dual-linked initializers."""
    result = _shared_settings(folder, version, ledger, image, providers)
    placed = japan_data.placed_tables(folder, version, ledger, image, providers, PROVIDERS['data'])
    if result.keys() & placed.keys():
        raise ValueError('Duplicate initialized provider')
    return result | placed


def flag_unit(folder, unit, us, version, image, address):
    """pal_settings proves the flag positions. The Japanese source supplies the word."""
    directory = folder / 'los-japan'
    directory.mkdir(exist_ok=True)
    asm = compile_source(directory, FLAGS, unit.row.get('compiler', us['compiler']), us, version, True)
    after = extract(image, address, 4)
    row = dict(unit.row, source_path=FLAGS, address=hex(address), target_sha256=sha(after))
    result = Unit('MAIN', row, asm, False, {})
    assemble_data([result], directory)
    for path, section in ((asm.with_suffix('.o'), '.sdata'), (result.path, '.data')):
        sections = read_elf(path)['sections']
        content, = (s['data'] for s in sections if s['name'] == section)
        if content != after or result.padding or any(s['name'] == '.rel' + section for s in sections):
            raise ValueError('Unexpected compiled line-of-sight initializer')
    return result


def configure():
    """Select the Japanese rules in this process. No witness is omitted."""
    pal_profiles.PROFILES[VERSION] = pal_profiles.Profile()
    italian_main.bindings_for = bindings_for
    italian_main.extra_units = extra_units
    italian_math.literal_pool = literal_pool
    pal_settings.settings_tables = settings_tables
    italian_data.flag_unit = flag_unit
    pal_textures.check_suffix = check_suffix
    pal_textures.SOURCE = 'src/data/g_multi_textures.c'
    pal_camera.camera_storage = camera_storage
    pal_camera.camera_unit = camera_unit


def link_japan(sdk_dir):
    """Link providers from the current regional build. Returns totals and the output folder."""
    configure()
    version, = load_versions([VERSION])
    ledger = ledger_for(version)
    # The compiler stores its input path in the ELF. Relative paths keep the
    # fingerprint the same in every checkout.
    os.chdir(ROOT)
    build = (BUILD / VERSION).relative_to(ROOT)
    result = joint_main(version, ledger, build, sdk_dir, with_data=True, with_storage=True)
    return result, BUILD / VERSION / 'joint-sdk-data-storage'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sdk-dir', type=Path, required=True, help='local PsyQ 4.3 LIB directory')
    args = parser.parse_args()
    if not args.sdk_dir.is_dir():
        parser.error('--sdk-dir must name a local directory')
    bootstrap()
    version, = load_versions([VERSION])
    if build_version(version, source_bodies(), use_cache=False):
        raise ValueError('Japanese ledger rebuild differs')
    print(VERSION, 'partial joint link', link_japan(args.sdk_dir.resolve())[0])


if __name__ == '__main__':
    main()
