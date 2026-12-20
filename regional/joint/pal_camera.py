"""Prove the gCamera pointer and adjacent rectangle in each PAL joint link."""
import struct

from elf32 import read_elf
from italian_checks import check_call, check_named_call, original
from italian_data import compile_source
from italian_storage import startup
from main_data import extract, load_main_data
from native_link import Unit, address_pair, assemble_data, camera_word, signed_low
from pal_profiles import ITALIAN
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from regional_lib import ROOT, matching_config, read_json, sha

SNAP = 'GameCameraSetModeSnapToWall'
POINTER = 'D_8011844C'


def camera_access(raw, address, gp):
    load, delay, access = struct.unpack_from('<III', raw, 0x68)
    if (load >> 16 != 0x8f83 or gp + signed_low(load) != address or delay or access != 0x8c620000):
        raise ValueError('Unexpected indirect camera word load')


def setup_window(image, labels, gp):
    """Find the unique camera/view pair in the original GameCameraInit call.

    Not all PAL ledgers contain that caller. Verify its original argument
    setup and two outgoing calls without claiming any of its code.
    """
    camera = labels['gCamera']
    delta = camera - gp
    if not -32768 <= delta < 32768:
        raise ValueError('Camera is outside GP reach')
    needle = struct.pack('<I', 0x8f840000 | (delta & 0xffff))
    hits = []
    pos = image.find(needle, 0x800)
    while pos != -1:
        if not pos % 4 and pos + 88 <= len(image):
            words = struct.unpack_from('<22I', image, pos)
            if (words[1] >> 16 == 0x3c02 and words[2] >> 16 == 0x2442
                    and address_pair(*words[1:3]) == camera + 4 and words[3] == 0xafa20014):
                hits.append(pos)
        pos = image.find(needle, pos + 1)
    if len(hits) != 1:
        raise ValueError('Ambiguous camera and view operands')
    pos, = hits
    window = image[pos:pos + 88]
    words = struct.unpack('<22I', window)
    if (words[4:6] != (0x24020960, 0xafa2001c)
            or words[8] != 0xafa20020 or words[11:15] != (0xafa00018, 0xafa20024, 0xafa00028, 0xafa0002c)
            or words[16] != 0xafa30010 or words[19] != 0x00002821 or words[21] != 0x24060258):
        raise ValueError('Different camera argument setup')
    for index, reg, name in [(6, 2, 'SfGcData_80103B78'), (9, 2, 'SfGcData_80103C80'),
                             (17, 4, 'sf_game_camera_control')]:
        hi, lo = words[index:index + 2]
        if (hi >> 16 != 0x3c00 + reg or lo >> 16 != 0x2400 + 33 * reg
                or name in labels and address_pair(hi, lo) != labels[name]):
            raise ValueError('Unexpected camera setup reference: ' + name)
    if address_pair(*words[9:11]) - address_pair(*words[6:8]) != 0x108:
        raise ValueError('Camera parameter tables moved apart')
    check_call(window, 60, labels['CameraInit'])
    check_call(window, 80, labels['memset'])
    location = struct.unpack_from('<I', image, 24)[0] + pos - 0x800
    if 'GameCameraInit' in labels and location != labels['GameCameraInit'] + 0xc0:
        raise ValueError('Different camera initialization caller')
    if 'SfGcData_80115D88' in labels and labels['SfGcData_80115D88'] != camera + 4:
        raise ValueError('Conflicting camera view label')


def check_views(symbols, address, has_rectangle):
    expected = {('gCamera', address, 4)}
    if has_rectangle:
        expected.add(('SfGcData_80115D88', address + 4, 4))
    views = {(r['name'], int(r['address'], 16), r['size']) for r in symbols
             if int(r['address'], 16) < address + 12 and address < int(r['address'], 16) + r['size']}
    if views != expected:
        raise ValueError('Overlapping or missing camera view')


def camera_storage(folder, version, ledger, bindings, providers, image):
    us = read_json(US_CONFIG)
    us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    us_labels = {r['name']: int(r['address'], 16) for key in ('functions', 'external_functions', 'global_symbols')
                 for r in us[key]}
    retail = US_EXE.read_bytes()
    source = {r['name']: r for r in us['functions']}
    snap, init = providers[SNAP], providers['CameraInit']
    obj = read_elf(snap.path)
    refs = [(off, info & 255) for s in obj['sections'] if s['name'] == '.rel.text'
            for off, info in struct.iter_unpack('<II', s['data']) if obj['symbols'][info >> 8]['name'] == 'gCamera']
    if refs != [(0x68, 7)]:
        raise ValueError('Unexpected camera pointer relocation')
    obj = read_elf(init.path)
    check_named_call(obj, 0x80, 'memset')
    check_named_call(obj, 0x104, 'EGSCameraCreate')
    regional = matching_config(version, ledger)
    for cfg, raw, labels, height in [(us, retail, us_labels, 240), (regional, image, bindings, 256)]:
        gp = int(cfg['global_pointer'], 16)
        caller = verify_body(folder, snap, cfg, source[SNAP] if cfg is us else snap.row, raw)
        body = verify_body(folder, init, cfg, source[init.name] if cfg is us else init.row, raw)
        check_call(body, 0x80, labels['memset'])
        check_call(body, 0x104, labels['EGSCameraCreate'])
        # Sixth incoming argument at sp+104+20 feeds a3. The camera clear
        # length reaches the separate control block, but only a single
        # indirect word is witnessed by the snap-to-wall caller.
        if tuple(struct.unpack_from('<I', body, off)[0] for off in (0, 0x20, 0x84, 0xe8)) != (
                0x27bdff98, 0x8fb7007c, 0x24060d48, 0x02e03821):
            raise ValueError('Different camera view forwarding or clear size')
        address = labels['gCamera']
        # The rectangle view is allowed wherever the ledger binds it; setup_window
        # requires it to sit exactly one word after the camera pointer.
        check_views(cfg['global_symbols'], address,
                    cfg is us or version['version'] == ITALIAN or 'SfGcData_80115D88' in labels)
        camera_access(caller, address, gp)
        setup_window(raw, labels, gp)
        data = extract(raw, address, 12)
        target, x, y, w, h = struct.unpack('<I4h', data)
        start, end = startup(raw, gp)
        if ((x, y, w, h) != (0, 0, 384, height) or target % 4 or not start <= target <= end - 3400
                or target + 3400 != labels['sf_game_camera_control']):
            raise ValueError('Unverified camera placement or display rectangle')
        if cfg is regional:
            pal_target = target
        else:
            old, _ = camera_word({('MAIN', SNAP): caller, ('MAIN', 'gCamera'): data}, gp)
            if old != target:
                raise ValueError('Different US camera target')
    if POINTER in bindings:
        raise ValueError('Camera target already bound')
    return pal_target, ((pal_target, 4), ('MAIN', SNAP, 0x70, POINTER, 0))


def check_label(obj, original_data, padding):
    data, = (s['data'] for s in obj['sections'] if s['name'] == '.data')
    rel, = (s['data'] for s in obj['sections'] if s['name'] == '.rel.data')
    off, info = struct.unpack('<II', rel)
    symbol = obj['symbols'][info >> 8]
    if (off != 0 or info & 255 != 2 or symbol['name'] != POINTER or symbol['value'] or symbol['section']
            or len(original_data) != 12 or data != bytes(4) + original_data[4:] + bytes(padding)):
        raise ValueError('Unexpected camera label, view or relocation')


def camera_unit(folder, version, image, address, target):
    us = read_json(US_CONFIG)
    retail = US_EXE.read_bytes()
    row, = (r for r in load_main_data(us, image=retail)['objects'] if r['name'] == 'gCamera')
    before = original(retail, row)
    after = extract(image, address, 12)
    if (row['size'] != 12 or row['section'] != '.sdata' or set(row['symbols']) != {POINTER}
            or struct.unpack_from('<I', before)[0] != int(row['symbols'][POINTER], 16)
            or struct.unpack_from('<I', after)[0] != target):
        raise ValueError('Unverified camera data extent or pointer')
    src = 'regional/joint/camera_view.c'
    for cfg, path, data in [(us, row['source_path'], before), (version, src, after)]:
        directory = folder / ('camera-us' if cfg is us else 'camera-pal')
        directory.mkdir(exist_ok=True)
        asm = compile_source(directory, path, row.get('compiler', us['compiler']), us, cfg, True)
        check_label(read_elf(asm.with_suffix('.o')), data, 4)
        unit = Unit('MAIN', row, asm, False, {})
        assemble_data([unit], directory)
        check_label(read_elf(unit.path), data, 0)
        if cfg is version:
            pal_object = unit.path
    regional = dict(row, source_path=src, address=hex(address), target_sha256=sha(after), symbols={POINTER: hex(target)})
    return Unit('MAIN', regional, pal_object, False, {POINTER: target})
