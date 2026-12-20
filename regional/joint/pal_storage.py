"""Transfer reviewed US storage extents via dual links of the same C objects."""
import struct
import subprocess

from elf32 import function_bytes, read_elf
from italian_checks import original
from matching import linker_script
from native_link import (Unit, collision_box_storage, collision_parameters, fake_face_storage,
                         file_animation_storage, joystick_rows, list_storage, los_hit_storage,
                         polygon_storage, stream_request_storage)
from regional_lib import matching_config


# Each tuple is a symbol and a HI16/LO16 pair used by the US witness.
# The indexed stores form the low half after the index addition.
SITES = {
    'sub_8007159C': [('SfCollisionSolveParams_8011E980', 0x6fc, 0x700),
                     ('SfCollisionSolveRows_8011E940', 0x704, 0x708),
                     ('SfCollisionSolveParams_8011E980', 0x714, 0x718)],
    'CollisionInitFakeFacePool': [('SfData_8012CD3C', 12, 16), ('SfData_8012D624', 0x88, 0x90)],
    'FriendlyInit': [('mCollisionBoxVertices', 0x18, 0x1c), ('mCollisionBoxFaces', 0x180, 0x188),
                     ('mCollisionBoxFaces', 0x1d8, 0x1dc), ('mCollisionBoxFaceFlags', 0x1f0, 0x1f4)],
    'iCobjHandleCollisionBox_RegisterBox': [('mCollisionBoxVertices', 0x3a0, 0x3a4),
                                           ('mCollisionBoxFaceFlags', 0x794, 0x798),
                                           ('mCollisionBoxFaces', 0x7cc, 0x7d0)],
    'EGSListInit': [('SfData_80122A88', 0x68, 0x70), ('SfData_80122A88', 0x88, 0x8c)],
    'iDamagePacketAlloc': [('SfDamagePacketList', 0x14, 0x18), ('SfDamagePacketList', 0x80, 0x88)],
    'InitStreamRequests': [('SfStreamRequests', 0x28, 0x30), ('SfStreamRequests', 0x34, 0x3c)],
    'StreamRequest': [('SfStreamRequests', 0x30, 0x34), ('SfStreamRequests', 0xb4, 0xbc)],
    'FindFreeFile': [('gFileArray', 0x24, 0x2c), ('gFileArray', 0x44, 0x48)],
    'FindFreeCallback': [('gCallbackArray', 0x24, 0x2c), ('gCallbackArray', 0x44, 0x48)],
    'EGSHAnimationInit': [('gHAnimationArray', 4, 0xc)],
    'FindFreeHAnimation': [('gHAnimationArray', 4, 8), ('gHAnimationArray', 0x10, 0x18)],
    'AnimateDeactivateAllSlots': [('SfAnimateSlots', 4, 0xc)],
    'AnimateProcess': [('SfAnimateSlots', 0x18, 0x1c), ('SfAnimateSlots', 0x44, 0x4c)],
    'GTELOSLoop': [('losHitArray', 0x3e4, 0x3e8)],
    'GTELOSFinish': [('losHitArray', 0x98, 0x9c)],
    'LOSSortHits': [('losHitArray', 0x40, 0x44)],
    'InitDamagePolys': [('gDamagePolys', 4, 0xc)],
    'EGSDisplayRegisterDamage': [('gDamagePolys', 0x5c, 0x60)],
    'EGSDisplayRemoveDamage': [('gDamagePolys', 8, 0x10), ('gDamagePolys', 0x20, 0x28)],
    'iScrimRemoveVRAMScroll': [('mPMI', 0x14, 0x18)],
    'GameCameraUpdateScrim': [('mPMI', 0x180, 0x184)],
    'EGSDisplayDeletePoly': [],  # Confirms that the scrim loop consumes each polygon record.
}
COPIES = ('JoystickCopyConfig0To1', 'JoystickCopyConfig0To3', 'JoystickCopyConfig0To7')
SITES.update({name: [('mJoyBtnInfo', 4, 8)] for name in COPIES})


def checked_sites(name, obj):
    relocations = {}
    for section in obj['sections']:
        if section['name'] != '.rel.text':
            continue
        for off, info in struct.iter_unpack('<II', section['data']):
            if off in relocations:
                raise ValueError('Duplicate field witness: ' + name)
            relocations[off] = obj['symbols'][info >> 8]['name'], info & 255
    for symbol, hi, lo in SITES[name]:
        if relocations.get(hi) != (symbol, 5) or relocations.get(lo) != (symbol, 6):
            raise ValueError('Unconfirmed storage reference: ' + symbol)
    if name == 'sub_8007159C' and relocations.get(0x70c) != ('EGSMathINT_SolveLinear2VectorEquationForParameters', 4):
        raise ValueError('Unexpected collision solver')
    return relocations


def verify_body(folder, unit, config, row, image):
    # Re-link the fresh PAL object at each original address. Comparing
    # both complete functions checks all the non-relocated loop instructions,
    # as well as every referenced field displacement and call target.
    actual = original(image, row)
    script = folder / 'witness.ld'
    output = folder / 'witness.elf'
    script.write_text(linker_script(config, int(row['address'], 16)))
    subprocess.run(['mipsel-linux-gnu-ld', '-T', script, '-e', unit.name, '-o', output, unit.path], check=True)
    if function_bytes(output, unit.name) != actual:
        raise ValueError('Different compiled storage witness: ' + unit.name)
    return actual


def transfer(proof, us_symbols, regional, us_range, bounds):
    address, size, (bank, name, off, symbol) = proof
    delta = address - us_symbols[symbol]
    start = regional[symbol] + delta
    if (name not in SITES or bank != 'MAIN' or not any(s == symbol for s, _, _ in SITES[name])
            or delta < 0 or size <= 0 or not us_range[0] <= address <= us_range[1] - size
            or not bounds[0] <= start <= bounds[1] - size or (address - start) % 4):
        raise ValueError('Unverified storage extent: ' + symbol)
    return (start, size), (bank, name, off, symbol, delta)


# The US checks group several independent arrays. Evaluate the whole US
# check, but transfer only arrays with all their PAL readers verified above.
# In particular losHitArray is distinct from losSectorHitArray. The latter
# requires a sector polygon writer outside the PAL C ledger.
ARRAY_PROOFS = {
    list_storage: {'SfData_80122A88', 'SfDamagePacketList'},
    stream_request_storage: {'SfStreamRequests'},
    file_animation_storage: {'gFileArray', 'gCallbackArray', 'gHAnimationArray', 'SfAnimateSlots'},
    los_hit_storage: {'losHitArray'},
    polygon_storage: {'gDamagePolys', 'mPMI'},
}
US_ONLY = ('EGSFileOpenFog', 'EGSMiscMemcpy', 'EGSDisplayLOSSectorPolys', 'InterfaceSetup',
           'InterfaceViralRadarInit', 'EGSDisplayBuildPoly4F', 'EGSDisplayBuildPoly4G')


def array_proofs(targets, globals_, ledger):
    us = {row['name']: row for row in globals_}
    pal = {row['name']: row for row in ledger['global_symbols']}
    for check, expected in ARRAY_PROOFS.items():
        remaining = expected.copy()
        for proof in check(targets):
            address, size, (_, name, _, symbol) = proof
            if symbol not in expected:
                continue
            if (symbol not in remaining or name not in SITES or address != int(us[symbol]['address'], 16)
                    or size != us[symbol]['size'] or size != pal[symbol]['size']):
                raise ValueError('Different PAL array extent: ' + symbol)
            remaining.remove(symbol)
            yield proof
        if remaining:
            raise ValueError('Missing PAL array proof: ' + ', '.join(sorted(remaining)))


def reviewed_fields(folder, providers, us, globals_, retail, version, ledger, image, us_range, bounds):
    source = {r['name']: r for r in us['functions']}
    left = {r['name']: int(r['address'], 16) for r in globals_}
    right = {r['name']: int(r['address'], 16) for r in ledger['global_symbols']}
    regional = matching_config(version, ledger)
    targets = {}
    evidence = []
    for name in SITES:
        unit = providers[name]
        row = source[name]
        if row['address'] != unit.row['us_address'] or unit.size != row['size']:
            raise ValueError('Wrong storage counterpart: ' + name)
        refs = checked_sites(name, read_elf(unit.path))
        body = verify_body(folder, unit, dict(us, global_symbols=globals_), row, retail)
        verify_body(folder, unit, regional, unit.row, image)
        targets['MAIN', name] = body
        if name in COPIES:
            witness = Unit('MAIN', row, unit.path, True, left)
            evidence.extend(joystick_rows(witness, body, refs))
    for check in (collision_parameters, fake_face_storage, collision_box_storage):
        evidence.extend(check(targets))
    for name in US_ONLY:
        targets['MAIN', name] = original(retail, source[name])
    evidence.extend(array_proofs(targets, globals_, ledger))
    for proof in evidence:
        yield transfer(proof, left, right, us_range, bounds)
