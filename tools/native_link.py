"""Joint US retail link. Run with python3 tools/native_link.py in the matching Linux environment.

Rebuild from source, then link MAIN and each resident bank separately. The
isolated links are not inputs. Only providers surviving transitive closure
and the final ELF comparison appear in local/build/ps1/joint/report.json.
Set SF_PSYQ_LIB to the 4.3 archive directory and optionally SF_PSYQ_LIB_44
for CDREAD and SF_PSYQ_LIB_42 for MOVIE's VLC_C (default: sibling SDKs).
SDK providers are code, not C recovery. Storage is never Data.
INIT-call.elf checks uncredited MAIN calls against the closed INIT set;
INIT-stream.elf checks TCACHE placement and terrain, while PARK-call.elf
checks the footstep callbacks. SUBWAY-init.elf verifies the Georgia Street
level load and terrain setup. MOVIE-call.elf checks controller init and
drawing with MOVIE resident. Each mission's briefing pointers are linked
only with their own bank. None of these extra images gives credit.
"""
from bisect import bisect_right
from collections import defaultdict
from dataclasses import dataclass, field, replace
from pathlib import Path
import os
import re
import struct
import subprocess

from elf32 import read_elf
from main_data import extract, load_main_data
import matching
from native_sdk import assemble_sdk, assemble_text, section_owners, translate
from overlay_data import load_overlay_data
from overlay_matching import load_matching
from overlay_scopes import integer, load_scopes


@dataclass
class Unit:
    bank: str
    row: dict
    path: Path
    code: bool
    bindings: dict
    table: dict | None = None
    padding: int = 0
    storage: bool = False
    widths: dict = field(default_factory=dict)
    peers: set = field(default_factory=set)
    numeric: dict = field(default_factory=dict)
    init_bounds: tuple[int, int] | None = None
    npc_boundary: int | None = None
    level_imports: dict = field(default_factory=dict)

    @property
    def start(self):
        return integer(self.row['address'])

    @property
    def section_size(self):
        """Bytes placed by GNU ld, including any proven input-section alignment."""
        return integer(self.row['size'])

    @property
    def size(self):
        """Addressable bytes. An import cannot resolve against trailing fill."""
        return self.section_size - self.padding

    @property
    def name(self):
        return self.row['name']


def overlay_storage_bounds(scope, entry, image):
    """Only the reviewed zero tail of this authenticated bank can back BSS."""
    excluded = entry.get('excluded', [])
    if not excluded:
        return None
    tail, = excluded
    start = integer(tail['file_offset'])
    end = start + integer(tail['size'])
    load = integer(scope['load_address'])
    if (load < BSS_END or not 0 <= start < end == len(image) or any(image[start:end])
            or matching.sha(image[start:end]) != tail['sha256']):
        raise ValueError('Invalid overlay storage tail: ' + scope['id'])
    return load + start, load + end


def inventory(config, build):
    image = (matching.ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40').read_bytes()
    if matching.sha(image) != config['original_executable_sha256']:
        raise ValueError('US executable fingerprint mismatch')
    scopes = load_scopes(config, authenticate=True)
    data = load_main_data(config, image=image)
    verify_clear(image, config)
    overlays = load_overlay_data(config, scopes, authenticate=True)
    originals = {s['id']: (integer(s['load_address']), (matching.ROOT / s['input']).read_bytes())
                 for s in scopes}
    scopes = [dict(s, storage_bounds=overlay_storage_bounds(
        s, overlays['banks'][s['id']], originals[s['id']][1])) for s in scopes]
    bindings = {r['name']: integer(r['address']) for key in ('functions', 'global_symbols', 'external_functions')
                for r in config.get(key, [])}
    units = [Unit('MAIN', f, build / f['name'] / 'function.o', True, bindings) for f in config['functions']]
    for bank in load_matching(config, authenticate=True):
        for f in bank['functions']:
            path = build / 'overlay-matching' / bank['id'] / f['name'] / 'native/function.o'
            refs = {r['name']: integer(r['address']) if not r.get('bank') else None
                    for key in ('global_symbols', 'external_functions') for r in f.get(key, [])}
            units.append(Unit(bank['id'], f, path, True, refs))
    for folder, spec in [('main_data', data), ('overlay_data', overlays)]:
        for row in spec['objects']:
            refs = {name: integer(addr) for name, addr in row.get('symbols', {}).items()}
            path = build / folder / Path(row['source_path']).stem / 'data.s'
            units.append(Unit(row.get('bank', 'MAIN'), row, path, False, refs))
    for row in matching.load_sdk_functions(config):
        units.append(Unit('MAIN', row, None, True, bindings))
    targets = {}
    for unit in units:
        if unit.bank == 'MAIN':
            raw = extract(image, unit.start, unit.size)
        else:
            base, bank = originals[unit.bank]
            offset = unit.start - base
            raw = bank[offset:offset + unit.size]
        if len(raw) != unit.size or matching.sha(raw) != unit.row['target_sha256']:
            raise ValueError('Retail span mismatch: ' + unit.name)
        targets[unit.bank, unit.name] = raw
        slot = unit.row.get('rodata')
        if unit.code and slot:
            address, size = integer(slot['address']), slot['size']
            regions = data['sections'] if unit.bank == 'MAIN' else overlays['banks'][unit.bank]['sections']
            if not any(integer(s['address']) <= address and address + size <= integer(s['address']) + s['size']
                       for s in regions if s['name'] == '.rdata'):
                continue
            if unit.bank == 'MAIN':
                raw = extract(image, address, size)
            else:
                raw = bank[address - base:address - base + size]
            if matching.sha(raw) != slot['target_sha256']:
                raise ValueError('Retail read-only span mismatch: ' + unit.name)
            targets[unit.bank, unit.name, 'table'] = raw
            unit.table = slot
    targets['MAIN', 'exe_start'] = image[0x10:0x1c]
    targets['MAIN', 'exe_stack'] = image[0x30:0x38]
    for name, addr, size, _, _ in HOG_INPUTS:
        targets['MAIN', name, 'archive'] = extract(image, addr, size)
    return units, targets, scopes


def verify_clear(image, config):
    """The authenticated startup routine clears [start,end) in four-byte steps."""
    entry = next(r for r in matching.load_sdk_functions(config) if r['name'] == '__SN_ENTRY_POINT')
    raw = extract(image, integer(entry['address']), entry['size'])
    if matching.sha(raw) != entry['target_sha256']:
        raise ValueError('Startup fingerprint mismatch')
    words = struct.unpack_from('<9I', raw)
    if ([w >> 16 for w in words[:4]] != [0x3c02, 0x2442, 0x3c03, 0x2463]
            or words[4:] != (0xac400000, 0x24420004, 0x0043082b, 0x1420fffc, 0)
            or [address_pair(words[i], words[i+1]) for i in (0, 2)] != [BSS_START, BSS_END]
            or [w >> 16 for w in struct.unpack_from('<II', raw, 31 * 4)] != [0x3c1c, 0x279c]
            or address_pair(*struct.unpack_from('<II', raw, 31 * 4)) != integer(config['global_pointer'])):
        raise ValueError('Unexpected US startup clear or GP')


BSS_START, BSS_END = 0x80116628, 0x8013d630
WIDTH = {32: 1, 33: 2, 35: 4, 36: 1, 37: 2, 40: 1, 41: 2, 43: 4}


def signed_low(word):
    return (word & 0x7fff) - (word & 0x8000)


def address_pair(hi, lo):
    return ((hi & 0xffff) << 16) + signed_low(lo)


# Reviewed US loops: HI/LO sites, displacement of the referenced field,
# counter instruction and its immediate, record count and stride. These are
# native access extents, not the sometimes shorter host compatibility views.
ARRAY_LOOPS = {
    'SetupSound': [('gVabBlock', 0x74, 0x78, 0, 0x9c, 16, 16, 4),
                   ('gEventQue', 0x48, 0x50, 2, 0x64, 8, 8, 28)],
    'GetUnusedEvent': [('gEventQue', 8, 12, 0, 0x50, 8, 8, 28)],
    # Reset walks backwards from 7*12. PlayXA writes three words per record.
    'ResetXARequestQueue': [('SfRecords_80122328', 4, 12, 0, 0, 84, 8, 12)],
    'PlayXA': [('SfRecords_80122328', 0xb0, 0xb4, 84, 0xac, 12, 8, 12)],
    'SoundSeqCallback': [('SfByte_80116860', 0x3c, 0x40, 7, 0x38, 7, 8, 1),
                         ('SfData_80121FE8', 0xa8, 0xac, 2, 0x128, 832, 16, 52)],
    'NPCInit': [('npcList', 8, 12, 0, 0x24, 6, 6, 4),
                ('SfBytes_8011678C', 0x14, 0x1c, 0, 0x24, 6, 6, 1)],
    'SysInitSound': [('SfSongHandles', 0x5c, 0x60, 12, 0x44, 3, 4, 4),
                     ('SfData_8011E8C8', 0x2a0, 0x2a8, 0, 0x2c8, 10, 10, 12)],
    'EGSDisplayQueueInterrupt': [('gDisplayInterruptArray', 0x24, 0x2c, 0, 0x20, 132, 12, 12)],
    'SavePlayerPreserve': [('gWeaponState', 0x6c, 0x70, 0, 0xa8, 26, 26, 4)],
    'TextInitialize': [('sf_text_string_records', 0x48, 0x4c, 0, 0x16c, 40, 40, 28)],
    'SysFlushMsgQueue': [('SfSysMessageQueue', 8, 0x10, 4, 0x24, 100, 100, 28),
                         ('SfSysMessageQueueNext', 0x14, 0x1c, 4, 0x24, 100, 100, 28)],
    # ParticleInit walks backwards from 159*104, storing state at +36;
    # ParticlePoolAllocate independently walks 160 records at that stride.
    'ParticleInit': [('SfParticlePool', 0x16c, 0x174, 36, 0x154, 16536, 160, 104)],
    # Each default loader copies nine full bindings. Extra slots are only
    # partially cleared; do not infer any other rows from the mode index.
    'JoystickLoadConfig2Defaults': [('mJoyBtnInfo', 0x14, 0x18, 768, 0x70, 9, 9, 24)],
    'JoystickLoadConfig6Defaults': [('mJoyBtnInfo', 0x14, 0x18, 2304, 0x70, 9, 9, 24)],
}


def field_accesses(raw, offset, base, relocations):
    """Follow a formed base through straight-line stores, loads and integer arithmetic."""
    if offset:
        prior, = struct.unpack_from('<I', raw, offset - 4)
        op = prior >> 26
        if (op in range(1, 8) or (op == 0 and prior & 63 in (8, 9))
                or (16 <= op <= 19 and prior >> 21 & 31 == 8)):
            return  # The address itself is formed in a delay slot.
    for site in range(offset + 4, len(raw) - 3, 4):
        word, = struct.unpack_from('<I', raw, site)
        op, src, dest = word >> 26, word >> 21 & 31, word >> 16 & 31
        if op in WIDTH:
            if src == base and site not in relocations:
                yield signed_low(word), WIDTH[op]
            if op >= 40:
                continue
        elif op == 0 and word & 63 in (0, 2, 3, 4, 6, 7, 33, 35, 36, 37, 38, 39, 42, 43):
            dest = word >> 11 & 31
        elif op not in (9, 10, 11, 12, 13, 14, 15):
            break
        if dest == base:
            break


# Positive delay-slot values observed on direct retail MAIN calls.
# A runtime action and an unobserved index establish no storage.
CAS_IMMEDIATE_ACTIONS = (1, 2, 4, 5, 7, 10, 11, 12, 13, 14, 20, 21, 32, 35, 37, 43, 44,
                         45, 46, 47, 48, 53, 54, 55, 56, 57, 58, 59, 61, 62, 63, 64, 70,
                         72, 76, 80, 81, 83, 85, 86, 87, 91, 92, 94, 98)


def cas_immediate_actions(unit, text, raw, relocations):
    if unit.bank != 'MAIN' or unit.bindings.get('CASRequestAction') != 0x80028f3c:
        return
    for site, ref in relocations.items():
        if (ref != ('CASRequestAction', 4) or site + 8 > unit.size or site + 4 in relocations):
            continue
        jal, delay = struct.unpack_from('<II', text, site)
        action = delay & 0xffff
        if (jal == 0x0c000000 and delay >> 16 == 0x2405 and action in CAS_IMMEDIATE_ACTIONS
                and struct.unpack_from('<II', raw, site) == (0x0c00a3cf, delay)):
            yield 0x80119440 + action, 1, ('MAIN', unit.name, site + 4, f'SfByte_80119440+{action}')


def check_cas_request_flags(targets):
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # Reject action zero before passing a1 to the bounded enqueue.
    check('CASRequestAction', 0x2c, 0x8c500034, 0, 0x8e020010, 0, 0x8c44000c, 0x10a00026, 0)
    check('CASRequestAction', 0x9c, 0x0c00a3c1, 0, 0x304200ff, 0x1040000c, 0x00002821)
    check('iCASRequest', 0, 0x90830000, 0x90820001, 0x306600ff, 0x00c2102b, 0x10400007, 0,
          0x24620001, 0x8c830004, 0xa0820000, 0x00061080, 0x00431021, 0xac450000)
    # CASProcess passes the queue at object->cas+12 to the copy routine.
    check('CASProcess', 0x24, 0x8e110000, 0x02002821, 0x8e220010, 0x8cb00008, 0x8c52000c, 0x0c0379b8)
    check('CASProcess', 0x74, 0x0c00a5ea, 0x02402821, 0x0c00a731, 0x02402021,
          0x3c058011, 0x24a5b5d0, 0x0c00a649, 0x02202021)
    finish = 'SfCASFinish_80029CC4'
    check(finish, 0x10, 0x90820000, 0, 0x18400026, 0x00003021, 0x3c088012, 0x25089440, 0x24070001,
          0x00002821, 0x8c820004, 0, 0x00a21021, 0x8c420000, 0, 0x00481821, 0x90620000, 0,
          0x1440000a, 0, 0xa0670000)
    check(finish, 0x5c, 0x8c820004, 0x3c038011, 0x8c63b5d4, 0x00a21021, 0x8c420000,
          0x00a31821, 0x0800a755, 0xac620000, 0x3c028011, 0x8c42b5d4, 0, 0x00a21021, 0xac400000)
    check(finish, 0x90, 0x8c820004, 0x24c60001, 0x00a21021, 0xac400000, 0x90820000, 0, 0x00c2102a,
          0x1440ffe0, 0x24a50004, 0xa0800000)
    # The notification path skips the duplicate sentinel before clearing
    # a flag at exactly the same byte index.
    notify = 'SfCASNotify_80029924'
    check(notify, 0x6c, 0x8d030004, 0x8fa80028, 0, 0x00081080, 0x00431021, 0x8c550000, 0, 0x12a000a8)
    check(notify, 0xb0, 0x3c018012, 0x00350821, 0xa0209440)


def observed_storage(unit, raw, gp, bank_bounds=None):
    """Witness only direct, in-bounds retail loads/stores, never guessed array sizes."""
    elf = read_elf(unit.path)
    text = next(s['data'] for s in elf['sections'] if s['name'] == '.text')
    relocations = {off: (elf['symbols'][info >> 8]['name'], info & 255)
                   for s in elf['sections'] if s['name'] == '.rel.text'
                   for off, info in struct.iter_unpack('<II', s['data'])}
    if unit.bank == 'MAIN':
        yield from cas_immediate_actions(unit, text, raw, relocations)
        for name, hi, lo, delta, limit, bound, count, stride in ARRAY_LOOPS.get(unit.name, []):
            high, = struct.unpack_from('<I', raw, hi)
            low, = struct.unpack_from('<I', raw, lo)
            counter, = struct.unpack_from('<I', raw, limit)
            base = address_pair(high, low) - delta
            start = base + (4 if unit.name == 'SysFlushMsgQueue' else 0)
            if name == 'mJoyBtnInfo':
                start += delta
            if (relocations.get(hi) != (name, 5) or relocations.get(lo) != (name, 6)
                    or high >> 26 != 15 or signed_low(counter) != bound or base != unit.bindings[name]
                    or not BSS_START <= start <= BSS_END - count * stride):
                raise ValueError('Unexpected indexed storage witness: ' + name)
            yield start, count * stride, (unit.bank, unit.name, lo, name)
        if unit.name == 'CobjInit':
            for site, name in [(0x44, 'gCobjDummySector_RotBox'), (0x70, 'gCobjDummySector_Gobj')]:
                hi, lo = struct.unpack_from('<II', raw, site)
                addr = address_pair(hi, lo)
                if (relocations.get(site) != (name, 5) or relocations.get(site + 4) != (name, 6)
                        or hi != 0x3c028013 or lo >> 16 != 0x2442 or addr != unit.bindings[name]
                        or struct.unpack_from('<I', raw, site - 4)[0] != 0x24100004
                        or struct.unpack_from('<II', raw, site + 8) != (0x24430038, 0xac400000)
                        or struct.unpack_from('<4I', raw, site + 24) != (
                            0xac600000, 0x2610ffff, 0x0601fffd, 0x2463fffc)):
                    raise ValueError('Unexpected dummy sector clear')
                yield addr, 4, (unit.bank, unit.name, site + 12, name)
                yield addr + 40, 20, (unit.bank, unit.name, site + 24, name)
        if unit.name in ('JoystickCopyConfig0To1', 'JoystickCopyConfig0To3', 'JoystickCopyConfig0To7'):
            yield from joystick_rows(unit, raw, relocations)
        if unit.name == 'GameCameraInit':
            # Each embedded frame starts with eight word stores. Neither
            # copy establishes the extent of the entire control block.
            name = 'sf_game_camera_control'
            stores = (20, 24, 28, 44, 48, 52, 64, 68)
            for site, delta in [(0x120, 16), (0x170, 52)]:
                hi, lo = struct.unpack_from('<II', raw, site)
                start = address_pair(hi, lo)
                if (relocations.get(site) != (name, 5) or relocations.get(site + 4) != (name, 6)
                        or hi != 0x3c068012 or lo >> 16 != 0x24c6 or start != unit.bindings[name] + delta
                        or any(struct.unpack_from('<I', raw, site + off)[0] & 0xffe0ffff != 0xacc00000 + i * 4
                               for i, off in enumerate(stores))):
                    raise ValueError('Unexpected camera frame initialization')
                yield start, 32, (unit.bank, unit.name, site + 4, name)
    for off, (name, kind) in relocations.items():
        base = unit.bindings.get(name)
        if not base or kind not in (6, 7):
            continue
        if BSS_START <= base < BSS_END:
            lower, upper = BSS_START, BSS_END
        elif unit.bank != 'MAIN' and bank_bounds and bank_bounds[0] <= base < bank_bounds[1]:
            lower, upper = bank_bounds
        else:
            continue
        word, = struct.unpack_from('<I', raw, off)
        src, = struct.unpack_from('<I', text, off)
        width = WIDTH.get(word >> 26)
        if word >> 16 != src >> 16:
            continue
        reg = word >> 21 & 31
        if kind == 7 and reg == 28:
            addr = gp + signed_low(word)
        elif kind == 6 and relocations.get(off - 4) == (name, 5):
            hi, = struct.unpack_from('<I', raw, off - 4)
            if not reg or hi >> 16 != (0x3c00 | reg):
                continue
            addr = address_pair(hi, word)
        else:
            continue
        if addr != base + signed_low(src):
            continue
        if word >> 26 == 9:
            dest = word >> 16 & 31
            if not dest:
                continue
            accesses = field_accesses(raw, off, dest, relocations)
        elif width:
            accesses = [(0, width)]
        else:
            continue
        for delta, size in accesses:
            field = addr + delta
            if field % size == 0 and lower <= field <= upper - size:
                yield field, size, (unit.bank, unit.name, off, name)


def joystick_rows(unit, raw, relocations):
    """A 16-iteration copy witnesses the source and destination, not the gap."""
    name = 'mJoyBtnInfo'
    row = int(unit.name[-1])
    hi, lo = struct.unpack_from('<II', raw, 4)
    dest = address_pair(hi, lo)
    source = dest - row * 384
    if (relocations.get(4) != (name, 5) or relocations.get(8) != (name, 6)
            or hi != 0x3c028013 or lo >> 16 != 0x2442 or source != unit.bindings[name]
            or not BSS_START <= source < dest <= BSS_END - 384
            or struct.unpack_from('<II', raw, 12) != (0x00403021, 0x24c80000 - row * 384)
            or struct.unpack_from('<12I', raw, 0x14) != (
                0x8ce20000, 0x8ce30004, 0x8ce40008, 0x8ce5000c, 0xacc20000, 0xacc30004,
                0xacc40008, 0xacc5000c, 0x8ce20010, 0x8ce30014, 0xacc20010, 0xacc30014)
            or struct.unpack_from('<5I', raw, 0x44) != (0x24c60018, 0x25080001, 0x29020010,
                                                        0x1440fff0, 0x24e70018)):
        raise ValueError('Unexpected joystick binding copy')
    for addr in (source, dest):
        yield addr, 384, (unit.bank, unit.name, 8, name)


def check_storage_words(targets, bank, name, offset, *words):
    raw = targets[bank, name]
    if offset + 4 * len(words) > len(raw) or struct.unpack_from(f'<{len(words)}I', raw, offset) != words:
        raise ValueError(f'Unexpected storage witness: {bank} {name}+{offset:#x}')


def sprite_storage(targets):
    """INIT passes five 12-byte descriptors to the resident texture loader."""
    def check(name, offset, *words):
        bank = 'INIT' if name == 'InitLoadHogTextures' else 'MAIN'
        check_storage_words(targets, bank, name, offset, *words)

    check('InitLoadHogTextures', 0xf4, 0x3c068011, 0x24c6c240, 0x0c00e78e, 0x24050005)
    check('SetupMultiTextures', 0x48, 0x02e09821, 0x86750000)
    check('SetupMultiTextures', 0x78, 0x90a20000, 0, 0x1040000f, 0, 0x8e460008, 0x03c02021,
          0x0c00e5c6, 0x00d13021)
    check('SetupMultiTextures', 0xc0, 0x26100001, 0x0215102a, 0x1440ffe6, 0x2631002c, 0x2673000c)
    check('SetupMultiTextures', 0xe4, 0x0262102a, 0x1440ffd8)
    check('SpriteInitTextureRam', 8, 0x00c08821, 0xafbf0018, 0x0c037f59)
    check('SpriteInitTextureRam', 0x30, 0x0c037749, 0x02202021)
    check('EGSTextureCreate', 0x44, 0xae000028)
    check('SpriteCreateFootFx', 0x10, 0x3c108012, 0x2610aad0)
    check('SpriteCreateFootFx', 0x20, 0x0c00e5c6, 0x02003021)
    check('SpriteCreateFootFx', 0x30, 0x0c00e5c6, 0x2606002c)
    # Entry zero is deliberately reserved: an empty name skips creation,
    # and the getter returns NULL for index zero. The next array begins
    # exactly six strides after the base used by both descriptor and getter.
    check('BulletTextureGet', 0x24, 0x10600009, 0x00031040, 0x00431021, 0x00021080,
          0x00431023, 0x00021080, 0x3c038012, 0x2463a9c8)
    check('BulletTextureGet', 0x4c, 0x00001021)
    check('D_8010C228', 0, 0x80115ee0)
    if targets['MAIN', 'D_80115EE0'][0]:
        raise ValueError('Expected empty sprite sentinel')
    yield from texture_rows(targets)
    yield 0x8011aad0, 88, ('MAIN', 'SpriteCreateFootFx', 0x34, 'sf_footfx_textures')
    # Temporary sprite slots and their lengths are cleared in parallel.
    check('SpriteInitTemporary', 0, 0x00002821, 0x2406ffff, 0x3c048012, 0x2484b260,
          0x00001821, 0x3c018012, 0x00230821, 0xac20ab50, 0xac860000, 0x24840004,
          0x24a50001, 0x28a2002a, 0x1440fff8, 0x2463002c)
    yield 0x8011ab50 - 40, 42 * 44, ('MAIN', 'SpriteInitTemporary', 0x1c, 'sf_sprite_temporary')
    yield 0x8011b260, 42 * 4, ('MAIN', 'SpriteInitTemporary', 0x20, 'sf_sprite_temporary_lengths')


def texture_rows(targets):
    table = targets['MAIN', 'gMultiTextures']
    end = 0x8011aad0
    for row in (0, 1, 2, 4, 3):
        count, names, addr = struct.unpack_from('<III', table, row * 12)
        if (count != (6, 16, 12, 16, 8)[row] or addr + 44 * count != end
                or (row == 0 and names != 0x8010c228)
                or len(targets['MAIN', f'D_{names:08X}']) != count * 4):
            raise ValueError('Unexpected multi-texture layout')
        yield addr, count * 44, ('MAIN', 'SetupMultiTextures', 0x94, f'gMultiTextures[{row}]')
        end = addr


def display_storage(targets):
    """Bound resident display arrays from their initialization loops and packet builders."""
    def check(name, offset, *words):
        bank = 'INIT' if name == 'InitStreaming' else 'MAIN'
        check_storage_words(targets, bank, name, offset, *words)

    check('InitStreaming', 0x3c, 0x0000a021, 0x3c168012, 0x26d67ca8, 0x2411001f,
          0x26c2001f, 0xa0400000, 0x2631ffff, 0x0621fffd, 0x2442ffff)
    check('InitStreaming', 0x13c, 0x26940020, 0x2a820040, 0x1440ffc0, 0x26d60020)
    yield 0x80127ca8, 64, ('INIT', 'InitStreaming', 0x50, 'gTexturePageMap')

    # The render counter wraps before the indexed word store.
    check('D_80116584', 0, 0)
    name = 'EGSDeviceRender'
    check(name, 4, 0x8f83091c, 0x27bdffe8, 0xafbf0014, 0xafb00010, 0x24420001,
          0xaf820914, 0x8f820918, 0x24630001, 0xaf83091c, 0x24420001, 0xaf820918,
          0x24020064, 0x14620002, 0, 0xaf80091c, 0x8f82091c, 0x8f830c34, 0x00021080,
          0x3c018012, 0x00220821, 0xac23269c)
    yield 0x8012269c, 100 * 4, ('MAIN', name, 0x54, 'gFrameTicks')

    # Each gamma OT has two caller-initialized words and three set by GsClearOt.
    name = 'EGSDisplayInit'
    check(name, 0x7c, 0x00009021, 0x24130002, 0x3c118013, 0x2631cd10, 0x00008021,
          0x3c018013, 0x00300821, 0xac33cd10, 0x0c037905, 0x24040010, 0x00002021,
          0x00002821, 0x3c018013, 0x00300821, 0xac22cd14, 0x0c03a711, 0x02203021,
          0x26310014, 0x26520001, 0x2a420002, 0x1440fff0, 0x26100014)
    check('GsClearOt', 0x10, 0xacc40008, 0x8cc40000, 0x8cc20004, 0x24030004,
          0xacc5000c, 0x8cc50000, 0x00831804, 0x00431021, 0x2442fffc, 0xacc20010)
    yield 0x8012cd10, 2 * 20, ('MAIN', name, 0x98, 'SfDisplayGammaOts')

    name = 'EGSDisplayFlashlightOffInterrupt'
    check(name, 8, 0x3c048013, 0x24845db8, 0x0c0335e4, 0)
    check('EGSDisplayFlashlightOff', 8, 0x00808021, 0xafbf0014, 0x8e050000)
    yield 0x80135db8, 4, ('MAIN', name, 0x10, 'SfInterruptFlashlight')

    name = 'TextInitialize'
    check(name, 0x17c, 0x3c048012, 0x2484f5f8, 0x0c021235, 0x24050078)
    check('TextSpriteInitialize', 8, 0x00809021, 0xafb1001c, 0x24b1ffff)
    check('TextSpriteInitialize', 0x30, 0x24900028, 0x24020008, 0xae540000)
    check('TextSpriteInitialize', 0x88, 0xae000000, 0x2610002c, 0x2631ffff, 0x2402ffff, 0x1622ffe6, 0x2652002c)
    yield 0x8011f5f8, 120 * 44, ('MAIN', name, 0x184, 'SfTextSprites')

    # Six ordinary windows and one special window. The eighth iteration
    # of TextActivateAllWindows skips the array and uses a different list.
    check(name, 0x40, 0x3c108012, 0x26100ef8)
    check(name, 0xd4, 0xac600009, 0xae000000)
    check(name, 0xec, 0x24630014, 0x2a220006, 0x1440fff2, 0x26100014)
    check('TextActivateAllWindows', 0x10, 0x3c158012, 0x26b50ef8)
    check('TextActivateAllWindows', 0x44, 0x2a820007, 0x1040000f)
    check('TextActivateAllWindows', 0x64, 0x8eb30010)
    check('TextActivateAllWindows', 0x180, 0x26b50014)
    yield 0x80120ef8, 7 * 20, ('MAIN', name, 0xf8, 'SfTextWindows')

    check(name, 0x18c, 0x00008821, 0x3c128012, 0x26520f84, 0x00008021, 0x02402021)
    check(name, 0x1b0, 0x0c032052)
    check(name, 0x1b8, 0x3c018012, 0x00300821, 0xac200f84, 0x26520018, 0x26310001,
          0x2a22000a, 0x1440fff2, 0x26100018)
    check('EGSDisplayBuildLineF', 0x20, 0xac870014)
    yield 0x80120f84, 10 * 24, ('MAIN', name, 0x1b0, 'SfTextLines')
    # BuildPoly4F also writes a trailing word at +32, past the four vertices.
    check(name, 0x1e0, 0x3c108012, 0x26101074, 0x02002021)
    check(name, 0x208, 0x0c031f3b, 0xafa20014, 0x24020003, 0xae000000)
    check('EGSDisplayBuildPoly4F', 0x2c, 0xac820020, 0xac830018, 0x03e00008, 0xac85001c)
    yield 0x80121074, 36, ('MAIN', name, 0x208, 'SfTextBackdropPoly')

    name = 'InterfaceSetup'
    check(name, 0x290, 0x3c108012, 0x2610bbd4, 0x02002021)
    check(name, 0x2b8, 0x0c031f2c, 0xafa20018)
    check(name, 0x2f0, 0xae000000)
    check('EGSDisplayBuildPoly3G', 0x2c, 0xac830020)
    yield 0x8011bbd4, 36, ('MAIN', name, 0x2b8, 'SfRadarCenterPoly')
    check(name, 0x2c0, 0x00009821, 0x24150002, 0x3c028012, 0x2442bbf8, 0x24520008,
          0x00408821, 0x0000a021)
    check(name, 0x300, 0x02202021)
    check(name, 0x318, 0x0c032052, 0x34e70400, 0xae350004, 0x26310018, 0x92420007, 0x26730001)
    check(name, 0x33c, 0x3c018012, 0x00340821, 0xac20bbf8, 0x2a620005, 0x1440ffec, 0x26940018)
    yield 0x8011bbf8, 5 * 24, ('MAIN', name, 0x318, 'SfRadarLinePolys')
    check(name, 0x834, 0x00009821, 0x3c028012, 0x2442c138, 0x24500008, 0x00409021,
          0x00008821, 0x02402021)
    check(name, 0x864, 0x0c032052, 0x34e70400, 0x26520018, 0x92020007, 0x26730001)
    check(name, 0x884, 0x3c018012, 0x00310821, 0xac20c138, 0x2a620024, 0x1440ffed, 0x26310018)
    yield 0x8011c138, 36 * 24, ('MAIN', name, 0x864, 'SfTargetCursorPolys')


def check_text_sprite_stride(targets):
    init = 'TextSpriteInitialize'
    check_storage_words(targets, 'MAIN', init, 8, 0x00809021, 0xafb1001c, 0x24b1ffff)
    check_storage_words(targets, 'MAIN', init, 0x30, 0x24900028, 0x24020008, 0xae540000)
    check_storage_words(targets, 'MAIN', init, 0x84, 0x0c0378c7, 0xae000000, 0x2610002c,
                        0x2631ffff, 0x2402ffff, 0x1622ffe6, 0x2652002c)


def check_quad_builder(targets):
    check_storage_words(targets, 'MAIN', 'EGSDisplayBuildPoly4F', 0, 0x3c020500, 0xac820008,
                        0x3c022800, 0x00a22825, 0xac800004, 0xac85000c, 0xac860010, 0xac870014,
                        0x8fa30010, 0x8fa50014, 0x24020004, 0xac820020, 0xac830018, 0x03e00008, 0xac85001c)


def hud_storage(targets):
    """Recover the HUD sprite and polygon arrays from startup calls and the builders."""
    setup = 'InterfaceSetup'

    def check(off, *words):
        check_storage_words(targets, 'MAIN', setup, off, *words)

    # Copy two 16-byte groups, then the three remaining words of sprite zero.
    check(0x17c, 0x3c158012, 0x26b5b360, 0x02a03821, 0x00403021, 0x24c80020,
          0x8cc20000, 0x8cc30004, 0x8cc40008, 0x8cc5000c, 0xace20000, 0xace30004, 0xace40008,
          0xace5000c, 0x24c60010, 0x14c8fff6, 0x24e70010, 0x8cc20000, 0x8cc30004, 0x8cc40008,
          0xace20000, 0xace30004, 0xace40008)
    yield 0x8011b360, 44, ('MAIN', setup, 0x1a0, 'SfInterfaceBackdrop')

    check(0x3dc, 0x00009821, 0x24140002, 0x3c028012, 0x2442bc70, 0x24510008, 0x00408021, 0x00009021)
    check(0x400, 0x02002021)
    check(0x418, 0x0c032052, 0x34e70400, 0xae140004, 0x26100018, 0x92220007, 0x26730001,
          0x34420002, 0xa2220007, 0x26310018, 0x3c018012, 0x00320821, 0xac20bc70,
          0x2a620004, 0x1440ffec, 0x26520018)
    check_storage_words(targets, 'MAIN', 'EGSDisplayBuildLineF', 0x18, 0xac860010, 0x03e00008, 0xac870014)
    yield 0x8011bc70, 4 * 24, ('MAIN', setup, 0x418, 'SfRadarLinePolysB')

    check(0x5a0, 0x00009821)
    check(0x6dc, 0x3c028012, 0x2442b4a0, 0x24550008, 0x0040a021, 0xa79002a8, 0xa79002aa, 0xa79002ac, 0x02802021)
    check(0x73c, 0x0c031f3b, 0xafa30014)
    check(0x75c, 0xae820004, 0x3c018012, 0x003e0821, 0xac20b4a0)
    check(0x804, 0x26b50024, 0x26940024, 0x27de0024, 0x8fa90058, 0x26730001,
          0x25290018, 0xafa90058, 0x8fa90060, 0x2a620004, 0x25290002, 0x1440ffb2, 0xafa90060)
    check_storage_words(targets, 'MAIN', 'EGSDisplayBuildPoly4F', 0x28, 0x24020004, 0xac820020)
    yield 0x8011b4a0, 4 * 36, ('MAIN', setup, 0x73c, 'SfInterfaceBoxPolys')

    check(0x1ec, 0x00009821)
    check(0x200, 0x00009021, 0x3c028012, 0x2442bb44, 0x24510008, 0x00408021)
    check(0x220, 0x02002021)
    check(0x240, 0x0c031f3b, 0xafb40014, 0x24020003, 0xae020004, 0x26100024, 0x92220007,
          0x26730001, 0x34420002, 0xa2220007, 0x26310024, 0x3c018012, 0x00320821, 0xac20bb44,
          0x2a620002, 0x1440ffe9, 0x26520024)
    check(0x354, 0x00009821)
    check(0x360, 0x3c028012, 0x2442bb8c, 0x24500008, 0x00409021, 0x00008821, 0x02402021)
    check(0x394, 0x0c031f3b, 0xafb40014, 0x26520024, 0x3c018012, 0x00310821, 0xac20bb8c,
          0x26310024, 0x92020007, 0x26730001, 0x34420002, 0xa2020007, 0x2a620002, 0x1440ffeb, 0x26100024)
    yield 0x8011bb44, 2 * 36, ('MAIN', setup, 0x240, 'SfRadarFramePolys')
    yield 0x8011bb8c, 2 * 36, ('MAIN', setup, 0x394, 'SfRadarBlipPolys')

    # TextSpriteInitialize writes the first and last word of each 44-byte sprite.
    check(0x650, 0x3c108012, 0x2610bed0, 0x02002021, 0xaf820a28, 0xaf820a2c, 0xaf800a20, 0x0c021235, 0x24050006)
    check(0x6b4, 0x3c048012, 0x2484bfd8, 0x3410ffff, 0xa79002ba, 0x0c021235, 0x24050008,
          0x3c048012, 0x2484b530, 0x0c021235, 0x24050013)
    check_text_sprite_stride(targets)
    yield 0x8011bed0, 6 * 44, ('MAIN', setup, 0x668, 'SfWeaponRoundsText')
    yield 0x8011bfd8, 8 * 44, ('MAIN', setup, 0x6c4, 'SfCountdownText')
    yield 0x8011b530, 19 * 44, ('MAIN', setup, 0x6d4, 'SfRadarTextSprites')


def movie_request_storage(targets):
    """The literal path prefix is written before the variable movie name."""
    if targets['MAIN', 'gNotKilledByFallingObject'][4:18] != b'\\CUT\\%s\0MOVIE\0':
        raise ValueError('Unexpected object movie format')
    check_sprintf_literal(targets)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x3c, 0xafa50254)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x794, 0xa0450000, 0x0803b454, 0x26520001)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x82c, 0x8fa30254, 0, 0x24620001, 0xafa20254,
                        0x80650001, 0, 0x14a0fe08, 0x24020025)
    name = 'ObjectDoMovieEx'
    check_storage_words(targets, 'MAIN', name, 0x20, 0x3c048012, 0x248494b0, 0x3c058011,
                        0x24a55e6c, 0xafbf001c, 0x0c03b249, 0x00403021)
    check_storage_words(targets, 'MAIN', name, 0x120, 0x3c048011, 0x24845e74, 0x3c068003,
                        0x24c6a254, 0x0c00573c, 0x2405000e)
    check_storage_words(targets, 'MAIN', 'iObjectDoMovieEx', 0x18, 0x0c005825, 0, 0x3c048012,
                        0x248494b0, 0x0c00595a, 0)
    yield 0x801194b0, 5, ('MAIN', name, 0x34, 'gObjectMovieInfo')


def stall_name_storage(targets):
    # The resident copy reaches the first byte even for an empty string.
    # The SDK's C25 stub forwards strcpy to BIOS A0:19. Do not assume
    # the buffer extends to the next observed variable at 0x8013c730.
    check_storage_words(targets, 'MAIN', 'SysStall', 0x74, 0x1240000f, 0x27a40010, 0x3c058011,
                        0x24a55ca0, 0x0c03b249, 0x02403021, 0x3c048014, 0x2484c720,
                        0x0c03b225, 0x27a50010)
    check_storage_words(targets, 'MAIN', 'strcpy', 0, 0x240a00a0, 0x01400008, 0x24090019, 0)
    check_storage_words(targets, 'MAIN', 'SysMovieTransitionTick', 0x58, 0x3c048014, 0x2484c720,
                        0x3c058014, 0x24a5d630, 0x0c005680, 0x00003021)
    yield 0x8013c720, 1, ('MAIN', 'SysStall', 0x94, 'SfData_8013C720')


def scope_storage(targets):
    # Setup writes the link separately from the polygon builder. The bars
    # end at the first arrow. The zoom bars start at index eight.
    setup = 'InterfaceSetup'
    check_storage_words(targets, 'MAIN', setup, 0x89c, 0x00009821, 0x3c118012, 0x2631c498,
                        0x00008021, 0x02202021, 0x3c050040, 0x34a5ff40, 0x00003021, 0x00003821,
                        0xafa00010, 0x0c031f3b, 0xafa00014, 0x26310024, 0x3c018012, 0x00300821,
                        0xac20c498, 0x26730001, 0x2a62001a, 0x1440fff1, 0x26100024)
    check_quad_builder(targets)
    check_storage_words(targets, 'MAIN', 'InterfaceSetSniperDoodads', 0x1e8, 0x3c048012, 0x2484c5b8)
    check_storage_words(targets, 'MAIN', 'InterfaceSetSniperDoodads', 0x218, 0x080112e3, 0xac88000c,
                        0xac85000c, 0x24e70001, 0x28e20008, 0x1440fff7, 0x24840024)
    yield 0x8011c498, 26 * 36, ('MAIN', setup, 0x8c4, 'SfSniperBarPolys')

    check_storage_words(targets, 'MAIN', setup, 0x8ec, 0x00009821, 0x3c118012, 0x2631c840,
                        0x00008021, 0x02202021, 0x3c050010, 0x34a56010, 0x00003021, 0x00003821,
                        0x0c031f10, 0xafa00010, 0x2631001c, 0x3c018012, 0x00300821, 0xac20c840,
                        0x26730001, 0x2a620002, 0x1440fff2, 0x2610001c)
    check_storage_words(targets, 'MAIN', 'EGSDisplayBuildPoly3F', 0, 0x3c020400, 0xac820008, 0x3c022000,
                        0xac800004, 0x8fa30010, 0x00a22825, 0xac85000c, 0xac860010, 0xac870014,
                        0x03e00008, 0xac830018)
    yield 0x8011c840, 2 * 28, ('MAIN', setup, 0x910, 'SfSniperArrowPolys')

    # The demo window passes its five sprites to both the initializer and
    # the text renderer. Check the same 44-byte stride as the HUD arrays.
    name = 'iSysDisplayWindows'
    check_storage_words(targets, 'MAIN', name, 0x48, 0x3c108012, 0x26108250, 0x02002021, 0xa3820021,
                        0x0c021235, 0x24050005, 0x02202821, 0x2406ffff, 0x93840021, 0x0c02160b, 0x02003821)
    check_text_sprite_stride(targets)
    yield 0x80118250, 5 * 44, ('MAIN', name, 0x58, 'SfData_80118250')


def interface_storage(targets):
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    name = 'SpriteSetupInterface'
    check(name, 0x10, 0x00008821, 0xafb40060, 0x0000a021)
    check(name, 0x68, 0x3c028012, 0x244295d8, 0x02828021, 0x02002821, 0x24060080,
          0x24070080, 0xafa00010, 0x0c037848, 0xafa00014)
    check(name, 0xbc, 0xa2020014)
    check(name, 0x104, 0x2694002c, 0x26310001, 0x2a220040, 0x1440ffc8, 0x26730004)
    check('SpriteGet', 0, 0x00041040, 0x00441021, 0x00021080, 0x00441023, 0x00021080,
          0x3c038012, 0x246395d8, 0x03e00008, 0x00431021)
    yield 0x801195d8, 64 * 44, ('MAIN', name, 0xbc, 'sf_sprite_templates')

    name = 'InterfaceHealthMeterTexture'
    check(name, 0x20, 0x3c108012, 0x2610bcd0)
    check(name, 0x50, 0x00002021, 0x24058000, 0x96030000, 0, 0x30627fff, 0x10400002,
          0x00651025, 0xa6020000, 0x24840001, 0x28820100, 0x1440fff7, 0x26100002)
    yield 0x8011bcd0, 256 * 2, ('MAIN', name, 0x58, 'SfHealthMeterClut')

    name = 'InterfaceForceOff'
    check(name, 0x54, 0x00002821, 0x3c060400, 0x34c60400, 0x3c048012, 0x2484b874, 0x00001821,
          0xac860014, 0x24840018, 0x3c018012, 0x00230821, 0xac26b884, 0x24a50001, 0x28a20006,
          0x1440fff8, 0x24630018)
    check('InterfaceSetup', 0x788, 0x02f21021, 0x00028040, 0x02028021, 0x001080c0,
          0x3c098012, 0x2529b874, 0x02098821, 0x02202021)
    check('InterfaceSetup', 0x7bc, 0x0c032052)
    yield 0x8011b874, 6 * 24, ('MAIN', name, 0x6c, 'SfRadarLinePolysC')


def strip_storage(targets):
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # Creation skips icon zero; the position update walks all 23 entries.
    name = 'InterfaceModeRadarAnimate'
    check(name, 0x6a4, 0x00008821, 0x3c108012, 0x2610b38c)
    check(name, 0x6c4, 0x02002021, 0x02402821, 0x0c00e62a, 0x02603021, 0x26310001,
          0x2a220017, 0x1440fff9, 0x2610000c)
    check('SpriteSetMultiXY', 4, 0x00803821, 0x84e20000, 0x00004021, 0x00a25823,
          0x84e20002, 0x8ce30004, 0, 0x18600010, 0x00c25023, 0x00004821, 0x8ce40008)
    yield 0x8011b38c, 23 * 12, ('MAIN', name, 0x6cc, 'SfWeaponIconMultis')

    name = 'InterfaceBuildWeaponStrip'
    check(name, 0x40, 0x00009021, 0x2415feda, 0x0000a021)
    check(name, 0x128, 0x3c108012, 0x2610c8f0, 0x02908021, 0x02002021, 0x01602821, 0x0c00e5de)
    check(name, 0x14c, 0x2694000c, 0x0c00e648, 0x26520001)
    check(name, 0x174, 0x2a420007, 0x1440ffb4)
    check('SpriteCreateMulti', 0x2c, 0xa6000002, 0xa6000000, 0xae110008, 0x12600016, 0xae130004)
    check('InterfaceDestroyWeaponStrip', 0x10, 0x3c108012, 0x2610c8f0)
    check('InterfaceDestroyWeaponStrip', 0x50, 0x2a420007, 0x1440fff3, 0x2610000c)
    yield 0x8011c8f0, 7 * 12, ('MAIN', name, 0x13c, 'sf_ui_groups')

    name = 'InterfaceWeaponSelect'
    check(name, 0x158, 0x3c128012, 0x2652c8c0, 0x02402021)
    check(name, 0x174, 0x0c032052, 0x34e700c8, 0x26530018, 0x02602021)
    check(name, 0x198, 0x0c032052)
    check(name, 0x1b0, 0x3c108012, 0x2610c878, 0x02002021)
    check(name, 0x1d8, 0x0c031f3b)
    check(name, 0x1f0, 0x26110024, 0x02202021)
    check(name, 0x214, 0x0c031f3b)
    yield 0x8011c8c0, 2 * 24, ('MAIN', name, 0x174, 'SfWeaponSelectLines')
    yield 0x8011c878, 2 * 36, ('MAIN', name, 0x1d8, 'SfWeaponSelectBoxes')


def scrim_rectangles(targets):
    name = 'GameCameraScrimInit'

    def check(offset, *words):
        check_storage_words(targets, 'INIT', name, offset, *words)

    check(0x84, 0x3c028013, 0x2442f950, 0x00409021)
    check(0xbc, 0xa6480000)
    check(0x184, 0x02602021, 0x02402821, 0x26520008, 0x26730020, 0x87a60020, 0x87a70022, 0x0c039ff1)
    check(0x1b0, 0x26100001, 0x2a020006, 0x1440fff2, 0x26310020)
    check(0x1c8, 0x3c058013, 0x24a5f980, 0x24100007)
    check(0x204, 0xa4a30000, 0x3c018013, 0xa422f982, 0x0c039ff1)
    check(0x220, 0x24030038)
    check(0x244, 0x3c018013, 0x00230821, 0xa422f950, 0x97a20022, 0x26100001,
          0x3c018013, 0x00230821, 0xa425f954, 0x3c018013, 0x00230821, 0xa424f956,
          0x3c018013, 0x00230821, 0xa422f952, 0x2a02000d, 0x1440ffec, 0x24630008)
    yield 0x8012f950, 13 * 8, ('INIT', name, 0x24c, 'sf_iscrim_rects_8012F950')


def target_record_size(targets):
    name = 'TargetInitGobj'
    check_storage_words(targets, 'MAIN', name, 0x10, 0x00a08021)
    check_storage_words(targets, 'MAIN', name, 0x24, 0x1600000b, 0xafbf0020, 0x0c037905,
                        0x240400d8, 0x00408021)
    check_storage_words(targets, 'MAIN', name, 0x54, 0xae500014)
    check_storage_words(targets, 'MAIN', name, 0x1bc, 0xae0000d4)
    check_storage_words(targets, 'MAIN', name, 0x1dc, 0xa6020000)
    return 216


def overlay_target_storage(targets):
    size = target_record_size(targets)
    for bank, caller, call, addr, kind, delay, symbol in (
            ('BASEEXT', 'ALERTLIGHTObjDispatch', 0x1e4, 0x8014b9d4, 12, 0xa2220022, 'sf_bxal_target_8014B9D4'),
            ('BASEEXT', 'SPOTLIGHTObjDispatch', 0x4f0, 0x8014b9d4, 12, 0xa2420022, 'sf_bxsp_target_8014B9D4'),
            ('MUSEUM', 'TGTMUSEUMObjDispatch', 0x1c0, 0x80147c58, 3, 0xa2020022, 'sf_mplane_target_80147C58'),
            ('MUSEUM2', 'TGTMUSEUM2ObjDispatch', 0x1b4, 0x80147c54, 10, 0xa2020022, 'sf_m2win_target_80147C54')):
        check_storage_words(targets, bank, caller, call - 20, 0x3c050000 | ((addr + 0x8000) >> 16),
                            0x24a50000 | (addr & 0xffff), 0x00003021, 0x00003821,
                            0x24020000 | kind, 0x0c00c9e1, delay)
        yield addr, size, (bank, caller, call, symbol)


def menu_file_and_labels(targets):
    # The six text IDs are contiguous, ending immediately before the menu stack.
    name = 'MenuClosePositionEditor'
    check_storage_words(targets, 'MENU', name, 0x28, 0x3c108014, 0x26106490, 0x0c031efe, 0x00008821,
                        0x96040000, 0x2405006e, 0x26100002, 0x26310001, 0x24060082, 0x0c021b91,
                        0x240700c8, 0x2a220006, 0x1440fff7, 0)
    yield 0x80146490, 12, ('MENU', name, 0x38, 'sf_menu_position_text_80146490')
    # MenuClose passes the address of a handle. EGSFileClose loads that
    # word through s0 and clears it after releasing the file.
    check_storage_words(targets, 'MENU', 'MenuClose', 0x2c0, 0x3c048014, 0x2484645c, 0x2402ffff,
                        0x3c018014, 0xa4225da8, 0x0c037cec, 0)
    check_storage_words(targets, 'MAIN', 'EGSFileClose', 8, 0x00808021, 0x12000005, 0xafbf0014, 0x8e040000,
                        0, 0x14800003)
    check_storage_words(targets, 'MAIN', 'EGSFileClose', 0x5c, 0x8e030000, 0x00001021, 0xac640004, 0xae000000)
    yield 0x8014645c, 4, ('MENU', 'MenuClose', 0x2d4, 'sf_menu_file_8014645C')


def menu_storage(targets):
    name = 'MenuBuildItems'
    check_storage_words(targets, 'MENU', name, 0x44, 0x3403ffff, 0x24110022, 0x3c028014,
                        0x2442644c, 0xa4430000, 0x2631ffff, 0x0621fffd, 0x2442fffe)
    yield 0x80146408, 35 * 2, ('MENU', name, 0x54, 'sf_mitems_ids_80146408')

    # The tenth source read reaches the separately witnessed word at 0x801464b0.
    name = 'MenuPushMenu'
    check_storage_words(targets, 'MENU', name, 0x1c, 0x00003021, 0x24c50001, 0x00051040,
                        0x3c018014, 0x00220821, 0x9024649c, 0x00061840, 0x3c018014, 0x00230821,
                        0xa024649c, 0x3c018014, 0x00220821, 0x9022649d, 0x00a03021,
                        0x3c018014, 0x00230821, 0xa022649d, 0x28c2000a, 0x1440ffee, 0)
    yield 0x8014649c, 10 * 2, ('MENU', name, 0x40, 'sf_menu_stack_8014649C')
    yield from menu_file_and_labels(targets)


def flashlight_storage(targets):
    check_storage_words(targets, 'MAIN', 'EGSDisplayFlashlightInit', 0, 0x3c0300ff, 0x3463ffff,
                        0x24020050, 0xac82000c, 0x2402000e, 0xac820010, 0x24020006, 0xac800000,
                        0xac800008, 0xac800004, 0xac820014, 0xac800018, 0x03e00008, 0xac83001c)
    for bank, name, addr, symbol in (
            ('CHOPPER', 'ChopperBeginAttackRun', 0x8014ba84, 'sf_chopper_light_8014BA84'),
            ('SUBWAY', 'SubwayFlashlightSetup', 0x80149a54, 'sf_subway_light_80149A54'),
            ('SUBWAY3', 'Subway3FlashlightInit', 0x80148c24, 'Subway3Flashlight')):
        if bank == 'CHOPPER':
            call = 0x4d0
            check_storage_words(targets, bank, name, call - 8, 0x3c108015, 0x2610ba84,
                                0x0c0335b6, 0x02002021)
        else:
            call = 0x3c
            check_storage_words(targets, bank, name, call - 20, 0x3c108015, 0x26100000 | (addr & 0xffff),
                                0xafb10014, 0x8fb10040, 0xafbf0028, 0x0c0335b6, 0x02002021)
        yield addr, 32, (bank, name, call, symbol)


def train_storage(targets):
    # The reset precedes the train scan. Only the first iteration is statically
    # located; the five-car stride is not proof of the number of cars or trains.
    check_storage_words(targets, 'SUBWAY3', 'iSubway3Init', 0x48, 0x0c051a52, 0xa1020000, 0x00002021,
                        0x3c038015, 0x24638cd0, 0x90620000, 0x24050018, 0x34420010,
                        0x304200df, 0x0c01af84, 0xa0620000)
    check_storage_words(targets, 'SUBWAY3', 'Subway3FlashlightInit', 0x58, 0x3c048015, 0x24848cd0,
                        0x90830000, 0x24020028, 0x3c018015, 0xac228c3c, 0x3c018015,
                        0xac348cac, 0x3c018015, 0xac358cb0, 0x306300ec, 0xa0830000)
    check_storage_words(targets, 'SUBWAY3', 'iSubway3Init', 0x1e0, 0x2402ffff, 0x14620005,
                        0x240501ae, 0x0c051a7e, 0x2631004c)
    check_storage_words(targets, 'SUBWAY', 'iSubwayInit', 0xe4, 0x0c051b3c, 0xafa20010)
    check_storage_words(targets, 'SUBWAY', 'SubwayFlashlightSetup', 0x58, 0x3c048015, 0x24849b00,
                        0x90830000, 0x24020028, 0x3c018015, 0xac229a6c, 0x3c018015,
                        0xac349adc, 0x3c018015, 0xac359ae0, 0x306300ec, 0xa0830000)
    check_storage_words(targets, 'SUBWAY', 'iSubwayInit', 0x420, 0x2402ffff, 0x14620005,
                        0x2402001d, 0x0c051b68, 0x2631004c)
    yield from first_train_fields(targets, 'SUBWAY3', 'Subway3BuildTrain', 0x8cd0, 0x8cb4, 0x8b84,
                                  0x8ccc, 'sf_subway3_car_ids', 'sf_subway3_car_pos', 'sf_subway3_car_counts')
    yield from first_train_fields(targets, 'SUBWAY', 'SubwayBuildTrain', 0x9b00, 0x9ae4, 0x99b4,
                                  0x9afc, 'sf_subway_group_ids', 'sf_subway_group_pos', 'sf_subway_group_count')


def first_train_fields(targets, bank, name, flags, ids, pos, count, id_label, pos_label, count_label):
    check_storage_words(targets, bank, name, 8, 0x00005021, 0x3c028015, 0x24420000 | flags, 0x00404821,
                        0x3c0f8015, 0x25ef0000 | ids, 0x3c0c8015, 0x258c0000 | pos, 0x91220000, 0x240e0007,
                        0x304200f3, 0xa1220000)
    check_storage_words(targets, bank, name, 0x60, 0x91230000, 0x95040002, 0x30630003,
                        0x00031080, 0x00431021, 0x00021040, 0x004f1021, 0x000a1840, 0x00621821,
                        0xa4640000, 0x91230000, 0x000a2100, 0x30630003, 0x00031080, 0x00431021,
                        0x8d030008, 0x00021100, 0x8c63000c, 0x00441021, 0x8c630014, 0x004c1021, 0xac430000)
    check_storage_words(targets, bank, name, 0xb8, 0x91230000, 0x00005821, 0x30630003,
                        0x00031080, 0x00431021, 0x8d030008, 0x00021100, 0x8c63000c, 0x00441021,
                        0x8c630018, 0x004c1021, 0xac430004, 0x91230000, 0x00003821, 0x30630003,
                        0x00031080, 0x00431021, 0x8d030008, 0x00021100, 0x8c63000c, 0x00441021,
                        0x8c63001c, 0x004c1021, 0xac430008)
    check_storage_words(targets, bank, name, 0x200, 0x316200ff, 0x1440ff96, 0x254a0001,
                        0x3c048015, 0x24840000 | flags, 0x90820000, 0, 0x30420003, 0x3c018015,
                        0x00220821, 0xa02a0000 | count, 0x90830000, 0, 0x30620003, 0x24420001,
                        0x30420003, 0x306300fc, 0x00621825, 0xa0830000)
    for low, size, site, label in ((ids, 2, 0x84, id_label), (pos, 12, 0xb4, pos_label),
                                   (count, 1, 0x228, count_label)):
        addr = 0x80140000 | low
        yield addr, size, (bank, name, site, f'{label}_{addr:08X}')


def enter_camera_storage(targets):
    # The allocator reads only its camera selector and the size exponent.
    check_storage_words(targets, 'INIT', 'ENTEROverlay', 0x34, 0x3c048013, 0x2484d78c, 0x0c032bb4, 0x24050190)
    check_storage_words(targets, 'MAIN', 'EGSDisplayCameraMalloc', 0x28, 0x90820009, 0, 0x00022840,
                        0x000210c0, 0x00451021, 0x00021880)
    check_storage_words(targets, 'MAIN', 'EGSDisplayCameraMalloc', 0x4c, 0x9093000a, 0x10400003)
    yield 0x8012d795, 2, ('INIT', 'ENTEROverlay', 0x3c, 'sf_enter_camera_8012D78C+9')


def subway_movie_storage(targets):
    """Only the explicit fields following the mutable filename are witnessed."""
    name = 'SubwayPrepareExitMovie'
    check_storage_words(targets, 'SUBWAY', name, 0x150,
                        0x3c058015, 0x8ca59858, 0x3c048015, 0x24849914, 0x3c018015, 0xac2099b0,
                        0x0c03b225, 0, 0x3c048014, 0x24846c10, 0x24020028, 0x3c018015, 0xa422999a,
                        0x24020140, 0x3c018015, 0xa4229994, 0x240200f0, 0x3c018015, 0xa4229996,
                        0x24020001, 0x3c068015, 0x24c68b5c, 0x3c018015, 0xa4209998, 0x3c018015,
                        0xa020999d, 0x3c018015, 0xac3099a0, 0x3c018015, 0xac3099a4, 0x3c018015,
                        0xa022999c, 0x0c00573c, 0x2405000e)
    for addr, size, off in ((0x80149994, 10, 0x18c), (0x801499a0, 8, 0x1bc)):
        yield addr, size, ('SUBWAY', name, off, 'sf_subway_movie_80149914+' + str(addr - 0x80149914))


def level_handler_storage(targets):
    """Check displaced references without claiming every car or segment."""
    # Train zero starts in the first row. The two handlers address car 2
    # as row * (5 halfwords) plus 4, independently from the moving index.
    for bank, name, off, load, low, alias in (
            ('SUBWAY', 'TRAINObjDispatch', 0x324, 0x92430001, 0x9ae4, 'sf_swtrain_cars_80149AE4'),
            ('SUBWAY3', 'TRAIN3ObjDispatch', 0x2c4, 0x92230001, 0x8cb4, 'sf_s3train_cars_80148CB4')):
        check_storage_words(targets, bank, name, off - 28, load, 0, 0x00031080, 0x00431021, 0x00021040,
                            0x3c018015, 0x00220821, 0x94230000 | (low + 4))
        yield 0x80140000 + low + 4, 2, (bank, name, off, alias + '+4')
    # The flame ring starts with zero index and zero byte offset. The
    # non-wrapping branch reads the next frame pointer at offset twelve.
    name = 'Park2UpdateFlameJets'
    check_storage_words(targets, 'PARK2', name, 0x20, 0x00009821)
    check_storage_words(targets, 'PARK2', name, 0x58, 0x0000b021)
    check_storage_words(targets, 'PARK2', name, 0xb8, 0x3c028015, 0x2442bd48, 0x02c28021, 0x96020006, 0x8e030000)
    check_storage_words(targets, 'PARK2', name, 0x2e4, 0x8e220000, 0, 0x10400083, 0x24020047,
                        0x1662001d, 0, 0x3c038015, 0x8c63bd48)
    check_storage_words(targets, 'PARK2', name, 0x36c, 0x3c028015, 0x2442bd54, 0x02c22021, 0x8c820000,
                        0, 0x8c420014)
    check_storage_words(targets, 'PARK2', name, 0x864, 0x26d6000c, 0x26730001, 0x2a620048,
                        0x1440fe04, 0x26b50030)
    yield 0x8014bd54, 4, ('PARK2', name, 0x378, 'mFlamethrowerJetPos+12')


def park2_normal_storage(targets):
    # The ring wraps to slot zero. Its 16-byte stride does not establish a fourth coordinate.
    name = 'Park2FireFlameSegment'
    check_storage_words(targets, 'PARK2', name, 0x8b0, 0x3c028015, 0x8c42a3e8, 0, 0x24420001,
                        0x3c018015, 0xac22a3e8, 0x28420048, 0x14400006, 0x02a01021, 0x3c018015, 0xac20a3e8)
    check_storage_words(targets, 'PARK2', name, 0x3b0, 0x3c038015, 0x8c63a3e8, 0x8c42000c,
                        0x3c058015, 0x8ca5a3fc, 0x8c42012c, 0x00031900, 0x3c018015, 0x00230821,
                        0xac22a6a4, 0x3c028015, 0x2442b8c8, 0x00621821, 0x8ca20014, 0x8fa40034,
                        0x8c420084, 0x00860018, 0xac620000, 0x8ca20014, 0, 0x8c420088, 0, 0xac620004,
                        0x8ca20014, 0, 0x8c42008c, 0x000427c3, 0xac620008)
    yield 0x8014b8c8, 12, ('PARK2', name, 0x3f4, 'sf_p2fs_normals_8014B8C8')


def title_poly_storage(targets):
    name = 'TitleSetupCardScreen'
    check_storage_words(targets, 'TITLE', name, 0xb0, 0x3c108015, 0x2610b064, 0x02002021,
                        0x3c0500b4, 0x34a56450, 0x00003021, 0x00003821, 0xafa00010,
                        0x0c031f3b, 0xafa00014, 0x3c048011, 0x8c846964, 0x3c028015, 0x9042b073,
                        0x24030001, 0x3c018015, 0xac23b068, 0x34420002, 0x3c018015, 0xa022b073,
                        0x0c031eec, 0x02002821)
    check_quad_builder(targets)
    check_storage_words(targets, 'MAIN', 'EGSDisplayAddPoly', 0x14, 0x1c400005, 0x00a08021,
                        0x0c037978, 0x24840098, 0x08031ef8, 0xae020000, 0xae000000)
    yield 0x8014b064, 36, ('TITLE', name, 0xd0, 'sf_title_poly_8014B064')


def title_mode_storage(targets):
    # Card setup clears depth. Push checks for ten entries before writing
    # both halfwords. Pop decrements the same index before reading the pair.
    check_storage_words(targets, 'TITLE', 'TitleSetupCardScreen', 0x60, 0x3c018015, 0xac20a8ec)
    push = 'TitleModePush'
    check_storage_words(targets, 'TITLE', push, 0, 0x3c028015, 0x8c42a8ec, 0x27bdffe8, 0xafb00010,
                        0x00808021, 0x2842000a, 0x14400007, 0xafbf0014, 0x24040001, 0x00002821,
                        0x3c068014, 0x24c66d04, 0x0c03770d, 0x240703bc)
    check_storage_words(targets, 'TITLE', push, 0x58, 0x3c058015, 0x8ca5a8b0, 0x24020003,
                        0x10a2000f, 0, 0x3c028015, 0x8c42a8ec, 0x3c048015, 0x8c84a8f0, 0x00021880,
                        0x24420001, 0x3c018015, 0x00230821, 0xa425b5d2, 0x3c018015, 0x00230821,
                        0xa424b5d0, 0x3c018015, 0xac22a8ec)
    check_storage_words(targets, 'TITLE', 'TitleModePop', 0x3c, 0x3c038015, 0x8c63a8ec, 0,
                        0x2463ffff, 0x00031080, 0x3c018015, 0x00220821, 0x8424b5d0, 0x3c018015,
                        0x00220821, 0x8425b5d2)
    yield 0x8014b5d0, 10 * 4, ('TITLE', push, 0x98, 'sf_title_mode_stack_8014B5D0')


def title_verify_storage(targets):
    # SaveGetMemoryCardBlock returns the same 256-byte transfer length
    # to the read and the comparison. No bytes after this block are implied.
    check_storage_words(targets, 'MAIN', 'SaveGetMemoryCardBlock', 0, 0x3c028012, 0x244217b8,
                        0xac820000, 0x24020100, 0x10c00005, 0xaca20000)
    name = 'TitleRunCardOp'
    check_storage_words(targets, 'TITLE', name, 0x190, 0x27a40018, 0x27a5001c, 0x0c024cab, 0x00003021,
                        0x8fa3001c, 0x3c028015, 0x8c42a808, 0, 0x00620018, 0x00002021, 0x3c058014,
                        0x24a56d10, 0x3c068015, 0x24c6b258, 0xafa30010, 0x00004812, 0x25270280,
                        0x0c050012, 0)
    check_storage_words(targets, 'TITLE', 'TitleExecute', 0x55c, 0x27a40018, 0x27a5001c, 0x0c024cab,
                        0x00003021, 0x8fa50018, 0x8fa6001c, 0x3c048015, 0x2484b258, 0x0c03b48d, 0)
    yield 0x8014b258, 256, ('TITLE', name, 0x1d4, 'sf_tirun_savebuf_8014B258')


def title_card_storage(targets):
    # Only the first initialized sprite word and the first line's color
    # are needed. The remaining record fields are not implied by stride.
    setup = 'TitleSetupCardScreen'
    check_storage_words(targets, 'TITLE', setup, 0xa0, 0x3c048015, 0x2484b088, 0x0c021235, 0x2405000a)
    check_storage_words(targets, 'MAIN', 'TextSpriteInitialize', 0x08, 0x00809021)
    check_storage_words(targets, 'MAIN', 'TextSpriteInitialize', 0x20, 0x10a0001f, 0xafb00018,
                        0x3c140100, 0x24131000, 0x24900028, 0x24020008, 0xae540000)
    yield 0x8014b088, 4, ('TITLE', setup, 0xa8, 'sf_title_static_sprites_8014B088')

    card = 'AnimateMemCardScreen'
    check_storage_words(targets, 'TITLE', card, 0x60, 0x3c158015, 0x26b5ad94)
    check_storage_words(targets, 'TITLE', card, 0x114, 0x02a02021, 0x3c050046, 0x34a51e28,
                        0x3207ffff, 0x00f43025, 0x0c032052, 0x00f23825, 0xaeb10004, 0x26b50018)
    check_storage_words(targets, 'MAIN', 'EGSDisplayBuildLineF', 0, 0x3c020300, 0xac820008,
                        0x3c024000, 0x00a22825, 0xac800004, 0xac85000c)
    check_storage_words(targets, 'TITLE', card, 0x344, 0x3c124046, 0x36521e28, 0x3c108015,
                        0x2610ad94, 0x00008821, 0x8e020000, 0, 0x14400007, 0)
    check_storage_words(targets, 'TITLE', card, 0x380, 0x3c018015, 0x00310821, 0xac32ada0)
    yield 0x8014ada0, 4, ('TITLE', card, 0x388, 'sf_tcard_lines_8014AD94')


def title_slot_storage(targets):
    # TitleBuildMenu initializes eight halfwords from element seven down to
    # zero. The next word is the new-menu flag, not part of this array.
    check_storage_words(targets, 'TITLE', 'TitleBuildMenu', 0x48,
                        0x24110007, 0x3403ffff, 0x3c028015, 0x2442b466,
                        0xa4430000, 0x2631ffff, 0x0621fffd, 0x2442fffe)
    yield 0x8014b458, 16, ('TITLE', 'TitleBuildMenu', 0x58, 'sf_title_strings_8014B458')

    # A3 starts one word before the levels. The increment at the loop
    # head precedes every load, including the first of the five slots.
    name = 'TitleBuildSlotMenu'
    check_storage_words(targets, 'TITLE', name, 0x1c, 0x00002821)
    check_storage_words(targets, 'TITLE', name, 0x3c,
                        0x3c078015, 0x24e7b46c, 0x3c068015, 0x24c6b458, 0x00001821,
                        0x2484000c, 0x24e70004, 0x24c60002, 0x2463000c,
                        0x3c018015, 0x00230821, 0xac2aa85c, 0x3c018015,
                        0x00230821, 0xac26a864, 0x8ce20000, 0, 0x18400005, 0x24a50001,
                        0x00021080, 0x00491021, 0x08052722, 0xac820000, 0xac880000,
                        0x28a20005, 0x1440ffec, 0x2484000c)
    yield 0x8014b470, 20, ('TITLE', name, 0x78, 'sf_title_slot_levels_8014B470')


def title_sprite_storage(targets):
    name = 'TitleLoadMenuSprites'
    check_storage_words(targets, 'TITLE', name, 0x7c, 0x00008821, 0x0000a021, 0x27b20018)
    check_storage_words(targets, 'TITLE', name, 0x11c, 0x27a40018, 0x3c108015, 0x2610b4f0,
                        0x02908021, 0x02002821, 0xafa00010, 0x0c037848, 0xafa00014, 0x02002021,
                        0x24050001, 0x2694002c, 0x26730004, 0x93a20048, 0x93a30049, 0x93a6004a,
                        0x26310001, 0xa0820014, 0xa0830015, 0x0c0378c7, 0xa0860016, 0x2a220004,
                        0x1440ffcc, 0)
    check_storage_words(targets, 'MAIN', 'EGSTextureCreateSprite', 0x20, 0x00a08821)
    check_storage_words(targets, 'MAIN', 'EGSTextureCreateSprite', 0x78, 0x00108600, 0xae300000)
    for index in range(4):
        yield 0x8014b4f0 + index * 44, 4, ('TITLE', name, 0x134, 'sf_tlspr_sprites_8014B4F0')


def shake_storage(targets):
    # A non-null a0 selects the caller's slot instead of the resident five-slot pool.
    name = 'GameCameraShakeStart'
    check_storage_words(targets, 'MAIN', name, 0x40, 0x10800003, 0x00008021, 0x080081f1, 0x00808021)
    check_storage_words(targets, 'MAIN', name, 0x90, 0x25080001, 0x29020005, 0x1440fff0, 0x24840044,
                        0x24020001, 0xa2020000, 0xae050004, 0xae090008)
    check_storage_words(targets, 'MAIN', name, 0xe0, 0x10c00014, 0x26040020, 0x8e020040)
    for bank, caller, call, addr, params, label in (
            ('SUBWAY', 'TRAINObjDispatch', 0x370, 0x80149a94, 0x98dc, 'sf_swtrain_shake_80149A94'),
            ('SUBWAY3', 'TRAIN3ObjDispatch', 0x310, 0x80148c64, 0x8b5c, 'sf_s3train_shake_80148C64')):
        check_storage_words(targets, bank, caller, call - 0x48, 0x3c048015, 0x24840000 | (addr & 0xffff),
                            0x00031080, 0x00431021, 0x00021080, 0x00431023, 0x3c038011, 0x8c635ccc,
                            0x00021080, 0x00431021, 0x8c420034, 0x2405ffff, 0x8c420008, 0x24060001,
                            0x8c42000c, 0x3c078015, 0x24e70000 | params, 0xafa00014, 0x0c0081c9, 0xafa20010)
        yield addr, 68, (bank, caller, call, label)
    for caller, call, addr, params, label in (
            ('CaveSiloCharge', 0xbc, 0x80149db0, 0x9d58, 'sf_cave_shake_80149DB0'),
            ('FALLINGObjDispatch', 0x41c, 0x80149df4, 0x9d68, 'sf_cvfall_shake_80149DF4')):
        check_storage_words(targets, 'CAVE', caller, call - 0x1c, 0x3c048015, 0x24840000 | (addr & 0xffff),
                            0x2405ffff, 0x24060001, 0x3c078015, 0x24e70000 | params,
                            0xafa00010, 0x0c0081c9, 0xafa00014)
        yield addr, 68, ('CAVE', caller, call, label)


def check_sprintf_literal(targets):
    check_storage_words(targets, 'MAIN', 'sprintf', 0x14, 0x0080a021)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x44, 0x80a50000, 0, 0x10a001ff, 0x00009021,
                        0x2417002d, 0x2416002b, 0x24150020, 0x24130030, 0x24020025, 0x14a201ca, 0x02921021)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x794, 0xa0450000)


def objective_text_storage(targets):
    # The helper forwards a0 and a1 unchanged. Each format begins with a
    # literal, so sprintf writes the first byte regardless of the counters.
    check_storage_words(targets, 'MAIN', 'StringObjectiveObjectsRemaining2', 0,
                        0x27bdffe0, 0x00c04021, 0x8fa60034, 0x8fa30030, 0x00e04821, 0xafbf0018,
                        0x10660002, 0x00c01021, 0x00c33023, 0x3c078011, 0x24e76140, 0x10c20002,
                        0x24020001, 0x01003821, 0x10c20005, 0, 0x3c028011, 0x24426378, 0x08022ec5,
                        0xafa20010, 0x3c028011, 0x24426140, 0xafa20010, 0x0c03b249, 0xafa90014)
    check_sprintf_literal(targets)
    for bank, name, addr, symbol, pointer, low, fmt in (
            ('BASEEXT', 'BaseextObjectivesRemainingA', 0x8014b954, 'BaseextRemainingTextA',
             'BaseextRemainingWordsA', 0xaeac, 0x80146d84),
            ('BASEEXT', 'BaseextObjectivesRemainingB', 0x8014b994, 'BaseextRemainingTextB',
             'BaseextRemainingWordsB', 0xaeb0, 0x80146dac),
            ('LEVSPEC', 'LevspecObjectiveCount1', 0x80147630, 'sf_levspec_text_80147630',
             'D_LEVSPEC_801475EC', 0x75ec, 0x80146a90),
            ('LEVSPEC', 'LevspecObjectiveCount2', 0x80147670, 'sf_levspec_text_80147670',
             'D_LEVSPEC_801475F0', 0x75f0, 0x80146ab8),
            ('PARK', 'ParkObjectivesRemaining', 0x80149da0, 'ParkRemainingText',
             'D_PARK_80148BC8', 0x8bc8, 0x8014693c)):
        check_storage_words(targets, bank, pointer, 0, fmt)
        if targets[bank, f'D_{bank}_{fmt:08X}'][:1] in (b'', b'\0', b'%'):
            raise ValueError('Missing objective literal: ' + name)
        high = (addr + 0x8000) >> 16
        if bank == 'PARK':
            call = 0x64
            check_storage_words(targets, bank, name, 8, 0x3c058015, 0x8ca50000 | low)
            check_storage_words(targets, bank, name, 0x58, 0x3c048015, 0x24849da0, 0xafa20010,
                                0x0c022eae, 0xafa30014)
        else:
            call = 0x3c
            check_storage_words(targets, bank, name, 4, 0x3c040000 | high, 0x24840000 | (addr & 0xffff))
            check_storage_words(targets, bank, name, 0x1c, 0x3c050000 | high, 0x8ca50000 | low)
            check_storage_words(targets, bank, name, call, 0x0c022eae, 0xafa30014)
        yield addr, 1, (bank, name, call, symbol)


def overlay_storage(targets, bounds):
    for evidence in (overlay_target_storage, menu_storage, train_storage, flashlight_storage,
                     subway_movie_storage, level_handler_storage, park2_normal_storage, title_poly_storage, title_mode_storage, title_card_storage, title_verify_storage,
                     title_slot_storage, title_sprite_storage, shake_storage,
                     objective_text_storage):
        for addr, size, proof in evidence(targets):
            bank = proof[0]
            if not bounds.get(bank) or not bounds[bank][0] <= addr <= bounds[bank][1] - size:
                raise ValueError('Storage outside zero tail: ' + bank)
            yield addr, size, proof


def target_storage(targets):
    # INIT passes the resident record instead of taking the allocation branch.
    caller = 'InitConfigureSwitchObject'
    check_storage_words(targets, 'INIT', caller, 0x4c, 0x3c058013, 0x24a5c8b0, 0x00003021,
                        0x0c00c9e1, 0x00003821)
    yield 0x8012c8b0, target_record_size(targets), ('INIT', caller, 0x58, 'sf_init_target_8012C8B0')

    name = 'TargetResetLevelState'
    check_storage_words(targets, 'MAIN', name, 0, 0x2404ffff, 0x24030038)
    check_storage_words(targets, 'MAIN', name, 0x14, 0x3c018013, 0x00230821, 0xa424c860,
                        0x2463fff8, 0x0461fffb, 0)
    check_storage_words(targets, 'MAIN', 'TargetSetCAS', 0x30, 0x3c038013, 0x2463c864,
                        0x2466fffc, 0xafbf001c, 0x84c40000)
    check_storage_words(targets, 'MAIN', 'TargetSetCAS', 0xe4, 0x24630008, 0x24a50001,
                        0x28a20008, 0x1440ffd3, 0x24c60008)
    check_storage_words(targets, 'MAIN', 'TargetSetCAS', 0x11c, 0x001110c0, 0x3c018013,
                        0x00220821, 0xa432c860, 0x3c018013, 0x00220821, 0xac23c864)
    yield 0x8012c860, 8 * 8, ('MAIN', name, 0x1c, 'SfTargetCasSlots')


def list_storage(targets):
    """Check both ends of the free list and the circular damage slot search."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    name = 'EGSListInit'
    check(name, 4, 0x00001821, 0x3c028012, 0x24422a94, 0x2445ffe8, 0x00402021,
          0x286227cc, 0x10400006, 0, 0x3c018012, 0x00230821, 0xac242a90)
    check(name, 0x38, 0x3c018012, 0x00230821, 0xac202a90, 0x10600006, 0,
          0x3c018012, 0x00230821, 0xac252a8c)
    check(name, 0x60, 0x3c018012, 0xac202a8c, 0x3c018012, 0x00230821, 0xac202a88,
          0x2463000c, 0x24a5000c, 0x286227d8, 0x1440ffe5, 0x2484000c, 0x3c028012,
          0x24422a88, 0xaf820990)
    yield 0x80122a88, 850 * 12, ('MAIN', name, 0x70, 'SfData_80122A88')

    name = 'iDamagePacketAlloc'
    check(name, 0, 0x24020010, 0x93830b78, 0x93850b7c, 0x14620014, 0x00003021,
          0x3c068012, 0x24c6e680, 0x24020010, 0x3c018012, 0xa022e69d)
    check(name, 0x3c, 0x3c028012, 0x2442e680, 0x93830b78, 0x00823021, 0xa3850b7c, 0xa0c3001d)
    check(name, 0x60, 0x00001821, 0x00052140, 0x24a50001, 0x28a20010, 0x14400003,
          0x24840020, 0x00002021, 0x00002821, 0x3c018012, 0x00240821, 0x9022e69c,
          0, 0x1040ffea, 0x24630001, 0x28620010, 0x1440fff3)
    yield 0x8011e680, 16 * 32, ('MAIN', name, 0x88, 'SfDamagePacketList')


def npc_generator_storage(targets):
    """Each of five rotating generator IDs saves three bytes for restoration."""
    # A live 36-byte runtime receives the index of its 76-byte level
    # record as a halfword at +2, with the runtime pointer at +52.
    check_storage_words(targets, 'INIT', 'InitCreateRuntimes', 0x64, 0x00009021, 0x00009821, 0x2690001c)
    check_storage_words(targets, 'INIT', 'InitCreateRuntimes', 0xb4, 0xa612ffe6)
    check_storage_words(targets, 'INIT', 'InitCreateRuntimes', 0xd0, 0x3c028011, 0x8c425ccc, 0xae00ffe8,
                        0xae000000, 0x26100024, 0x02621021, 0xac540034, 0x0805348d, 0x26940024)
    check_storage_words(targets, 'INIT', 'InitCreateRuntimes', 0x124, 0x26520001, 0x0242102a,
                        0x1440ffd0, 0x2673004c)
    name = 'NPCFindGobjIDForGenerator'
    check_storage_words(targets, 'MAIN', name, 0, 0x00002021, 0x87860c5c, 0x3c058011, 0x8ca55ccc,
                        0x97820e2a, 0, 0x24420001, 0xa7820e2a, 0x00021400, 0x00021403, 0x28420005,
                        0x14400002, 0, 0xa7800e2a, 0x87830e2a, 0, 0x00c31821, 0x00031080, 0x00431021,
                        0x00021080, 0x00431023, 0x00021080, 0x00451021, 0x8c430034, 0, 0x8c62001c,
                        0, 0x8c420020, 0, 0x30420200, 0x14400004, 0, 0x84620002, 0x08017ba7, 0,
                        0x24840001, 0x28820005, 0x1440ffde, 0x2402ffff)
    name = 'NPCGenerate'
    check_storage_words(targets, 'MAIN', name, 0x68, 0x0c017b80, 0, 0x00408821, 0x0620007f)
    check_storage_words(targets, 'MAIN', name, 0x20c, 0x87830c5c, 0x93820d20, 0x96c50002, 0xaf840c64,
                        0xaf840b40, 0x24420001, 0x02231823, 0xa3820d20, 0x00031040, 0x00431021,
                        0xa7850b3c, 0x3c018013, 0x00220821, 0xa035d688, 0x3c018013, 0x00220821,
                        0xa033d689, 0x3c018013, 0x00220821, 0xa030d68a)
    check_storage_words(targets, 'MAIN', 'NPCObjDispatch', 0x5d4, 0x87830c5c, 0, 0x00431023,
                        0x00022040, 0x00822021, 0x3c018013, 0x00240821, 0x9022d688, 0x3c018013,
                        0x00240821, 0x9023d689, 0x00021200, 0x00a22825, 0x00031c00, 0x3c018013,
                        0x00240821, 0x9022d68a)
    yield 0x8012d688, 5 * 3, ('MAIN', name, 0x240, 'SfData_8012D688')


def camera_request_storage(targets):
    """Three views pass explicit request slots outside the camera's four-slot pool."""
    def check(name, off, *words):
        check_storage_words(targets, 'MAIN', name, off, *words)

    name = 'GameCamDeathViewCASAnimCB'
    check(name, 0x238, 0x24110002, 0x24020060, 0x16020041, 0x24110009,
          0x24110002, 0x24020060, 0x1602000b, 0x24120001)
    check(name, 0x34c, 0x1220000d, 0x24040001, 0x02202821, 0x02603021, 0x27a20040,
          0xafa20010, 0x27a20050, 0xafa20014, 0x3c028012, 0x24428438, 0x00003821,
          0xafa20018, 0x0c007525, 0xafb2001c)
    check('GameCameraSetModeDeath', 0, 0x27bdffd0, 0x8fa20040, 0x8fa30044, 0x8fa80048,
          0x93a9004c, 0x308400ff, 0xafa4001c, 0x2404000c, 0xafbf0028, 0xafa20010,
          0xafa30014, 0xafa80018, 0x0c0074e1, 0xafa90020)
    check('GameCameraSetMode', 0, 0x27bdffb8, 0x93a30064)
    check('GameCameraSetMode', 0x28, 0x00a08821)
    check('GameCameraSetMode', 0x44, 0x24020002, 0x16220009, 0xa3a30020, 0x27a40020,
          0x02002821, 0x8fa70060, 0x0c008264, 0x02603021)
    # PlayerUseCAS passes a slot in a2. The type-119 camera path saves it
    # in t0 until the snap-to-wall request, with the position on the stack.
    check('PlayerUseCAS', 0x614, 0x02602021, 0x02002821, 0x3c068012, 0x24c693f0,
          0x00403821, 0x0c0093ff, 0)
    check('PlayerUseObjectLook', 0x14, 0x00c04021, 0x2402ffff, 0x10e2002b, 0xafbf0030,
          0x2402029a, 0x10e20028, 0x00071080, 0x00471021, 0x00021080, 0x00471023,
          0x3c058011, 0x8ca55ccc, 0x00021080, 0x00451021, 0x8c430000, 0, 0x00031080,
          0x00431021, 0x3c038011, 0x8c636b98, 0x00021080, 0x00431021, 0x84430000,
          0x24020077, 0x14620015, 0x24040001, 0x00071c00, 0x00031c03, 0x00031080,
          0x00431021, 0x00021080, 0x00431023, 0x00021080, 0x00451021, 0x8c430018,
          0x00002821, 0xafa30018, 0x8c43001c, 0x27a60018, 0xafa3001c, 0x8c420020,
          0x01003821, 0xafa20020, 0x24020001, 0x0c007319, 0xafa20010)
    # The taser passes its own slot directly in a3 with another non-null position.
    check('WeaponTaser', 0xa8c, 0x24040001, 0x02402821, 0x3c078012, 0x24e7c968,
          0x0c00742b, 0x27a60060)
    for wrapper, mode in (('GameCameraSetModeSnapToWall', 4), ('GameCameraSetModeFirstPerson', 10)):
        check(wrapper, 0, 0x27bdffc0, 0x8fa20050, 0xafb10034, 0x00a08821, 0xafb00030,
              0x00c08021, 0xa3a40010, 0x27a40010, 0x24050000 | mode, 0xafbf003c,
              0xafb20038, 0x0c008264, 0xa3a20028)
    check('SfGameCameraModeRequest', 0, 0x27bdffd8, 0xafb10014, 0x00808821,
          0xafb00010, 0x00a08021, 0xafb20018, 0x00c09021, 0xafbf0020, 0xafb3001c)
    check('GameCameraAddRequest', 0, 0x27bdffe0, 0xafb20018, 0x00809021,
          0xafb00010, 0x00a08021, 0xafb10014, 0x00008821, 0x12000029, 0xafbf001c)
    check('SfGameCameraModeRequest', 0x24, 0x92220000, 0, 0x1040000c, 0x00e09821,
          0x02002021, 0x02402821, 0x0c0082a3, 0x02603021)
    check('GameCameraAddRequest', 0x24, 0x10c00005, 0, 0x080082bd, 0x00c08821)
    check('GameCameraAddRequest', 0x68, 0x12200016, 0x02402021, 0x0c00823d, 0x02002821,
          0x14400012, 0, 0xae320000, 0x8e020000, 0x8e030004, 0x8e040008, 0x8e05000c,
          0xae220004, 0xae230008, 0xae24000c, 0xae250010)
    yield 0x80118438, 20, ('MAIN', name, 0x378, 'SfData_80118438')
    yield 0x801193f0, 20, ('MAIN', 'PlayerUseCAS', 0x628, 'SfData_801193F0')
    yield 0x8011c968, 20, ('MAIN', 'WeaponTaser', 0xa9c, 'SfTaserCameraSlot')


def cas_slot_storage(targets):
    # The clear writes the active byte and six words. Leave the two gaps
    # to independently witnessed accesses, even when a slot is copied.
    check_storage_words(targets, 'INIT', 'CASAnimInit', 8, 0x3c108013, 0x26109a90, 0x02002021,
                        0xafbf0014, 0x0c0543de, 0x2405009e)
    check_storage_words(targets, 'INIT', 'InitClearRecords', 4, 0x18a0000c, 0x00001821, 0xa0800000,
                        0xac80000c, 0xac800010, 0xac800004, 0xac800008, 0xac800018, 0xac80001c,
                        0x24630001, 0x0065102a, 0x1440fff6, 0x24840020)
    for index in range(158):
        base = 0x80129a90 + index * 32
        for field, width, store in ((0, 1, 0xc), (4, 16, 0x18), (24, 8, 0x20)):
            yield base + field, width, ('INIT', 'InitClearRecords', store, 'gCASAnimInfo')


def level_storage(targets):
    """Follow the fixed-size level read into the resident buffer."""
    name = 'LevelLoadData'
    check_storage_words(targets, 'INIT', name, 0x40, 0x27a40010, 0x3c058011, 0x24a56a60,
                        0x3c028013, 0x2442f148, 0x3c018011, 0xac226a60, 0x0c005614, 0x24060800)
    check_storage_words(targets, 'MAIN', 'SysLoadData', 0x10, 0x00a08821, 0xafb20060, 0x00c09021)
    check_storage_words(targets, 'MAIN', 'SysLoadData', 0xd8, 0x0641000d, 0)
    check_storage_words(targets, 'MAIN', 'SysLoadData', 0x110, 0x12400003, 0, 0x08005663, 0xafb2004c)
    check_storage_words(targets, 'MAIN', 'SysLoadData', 0x13c, 0x8e250000, 0, 0x14a00005, 0)
    check_storage_words(targets, 'MAIN', 'SysLoadData', 0x15c, 0x8fa40048, 0x8fa6004c, 0x0c037c66, 0x27a70050)
    yield 0x8012f148, 0x800, ('INIT', name, 0x5c, 'sf_init_levdata_8012F148')

    # The longest level name is eight bytes. The path and terminator fit
    # before the next known field, without claiming the remaining space.
    name = 'SetupTerrain'
    check_storage_words(targets, 'INIT', name, 8, 0x3c108013, 0x26108df8)
    check_storage_words(targets, 'INIT', name, 0x18, 0x3c028013, 0x84420c88)
    check_storage_words(targets, 'INIT', name, 0x34, 0x02002021, 0xa3a50060, 0x3c058015, 0x24a5c474)
    check_storage_words(targets, 'INIT', name, 0x70, 0x00021080, 0x3c018010, 0x00220821, 0x8c262d1c,
                        0x24630078, 0x3c018011, 0xac2f696c, 0x0c03b249, 0xafa30080, 0x27a40010,
                        0x0c037ad4, 0x02002821)
    if (not targets['INIT', 'D_INIT_8014C474'].startswith(b'\\%s\\WLDEMD.HOG;1\0')
            or not targets['MAIN', 'D_80010128'].startswith(b'TRANSTUN\0')
            or struct.unpack_from('<I', targets['MAIN', 'D_80102D1C'], 80)[0] != 0x80010128):
        raise ValueError('Unexpected terrain filename')
    yield 0x80128df8, 23, ('INIT', name, 0x8c, 'sf_iterr_filename_80128DF8')


def streaming_storage(targets):
    """INIT builds two banks of 33 sixteen-byte VRAM page records."""
    name = 'InitStreaming'

    def check(offset, *words):
        check_storage_words(targets, 'INIT', name, offset, *words)

    check(0x28, 0x0c0208d6, 0xafb00060, 0x3c1e8013, 0x27deff68, 0x0000b821, 0x0000a021)
    check(0xdc, 0x00008821, 0x3c028011, 0x9442606a, 0x3c138013, 0x2673dbb8, 0x24420001,
          0x3c018011, 0xa422606a, 0x0c03b6c9, 0x02e0a821, 0x24520001, 0x02402021,
          0x02b38021, 0x26050004, 0x0c03b688, 0xae000000, 0x26730010, 0xa2110009,
          0xa211000a, 0x26310001, 0x2a220021, 0x1440fff5, 0x26520010, 0x26f70210,
          0x26940020, 0x2a820040, 0x1440ffc0, 0x26d60020)
    yield 0x8012dbb8, 2 * 33 * 16, ('INIT', name, 0x118, 'gVRAMMap')

    # The last level's second bank needs 21 characters and the terminator.
    # Require the exact format, name pointer, suffix and call arguments.
    check(0x60, 0x3c078015, 0x24e7c0a8, 0x3c028013, 0x84420c88, 0x3c038010, 0x24632d1c,
          0x00021080, 0x12800003, 0x00431021, 0x3c078015, 0x24e7c470, 0x8c460000,
          0x3c058015, 0x24a5c45c, 0x0c03b249, 0x03c02021, 0x27a40010, 0x0c037ad4, 0x03c02821)
    names = targets['MAIN', 'D_80102D1C']
    if (len(names) != 84 or struct.unpack_from('<I', names, 80)[0] != 0x80010128
            or not targets['MAIN', 'D_80010128'].startswith(b'TRANSTUN\0')
            or not targets['INIT', 'D_INIT_8014C470'].startswith(b'1\0')
            or not targets['INIT', 'D_INIT_8014C45C'].startswith(b'\\%s\\VRAM%s.HOG;1\0')):
        raise ValueError('Unexpected INIT streaming filename')
    yield 0x8012ff68, 22, ('INIT', name, 0x98, 'sf_istream_name_8012FF68')


def stream_request_storage(targets):
    name = 'InitStreamRequests'
    check_storage_words(targets, 'MAIN', name, 0, 0x00002021, 0x2405ffff, 0x00001821)
    check_storage_words(targets, 'MAIN', name, 0x28, 0x3c018013, 0x00230821, 0xac25bd44,
                        0x3c018013, 0x00230821, 0xac24bd48, 0x24840001, 0x2882001e, 0x1440fff7, 0x24630024)
    check_storage_words(targets, 'MAIN', 'StreamRequest', 0xac, 0x00004021, 0x00001821,
                        0x3c018013, 0x00230821, 0x8c22bd44, 0, 0x1440ffda, 0x25080001,
                        0x2902001e, 0x1440fff8, 0x24630024)
    check_storage_words(targets, 'MAIN', 'StreamRequest', 0x30, 0x3c028013, 0x2442bd28,
                        0x00628021, 0xae040000)
    yield 0x8012bd28, 30 * 36, ('MAIN', name, 0x3c, 'SfStreamRequests')


def file_animation_storage(targets):
    """Bound file and animation storage from copies and slot walks."""
    for name, symbol, base, stride in [('FindFreeFile', 'gFileArray', 0x80125260, 20),
                                       ('FindFreeCallback', 'gCallbackArray', 0x801341e0, 16)]:
        hi, lo = base >> 16, base & 0xffff
        check_storage_words(targets, 'MAIN', name, 0x20, 0x24020000 + 4 * stride, 0x3c010000 | hi,
                            0x00220821, 0xac230004 + lo, 0x24420000 | (-stride & 0xffff),
                            0x0441fffb, 0x00002821)
        check_storage_words(targets, 'MAIN', name, 0x44, 0x3c040000 | hi, 0x24840000 | lo,
                            0x24830004, 0x8c620000)
        check_storage_words(targets, 'MAIN', name, 0x68, 0x24840000 + stride, 0x24a50001,
                            0x28a20005, 0x1440fff6, 0x24630000 + stride)
        yield base, 5 * stride, ('MAIN', name, 0x2c, symbol)

    # The count is in words. Exactly 25 whole groups bypass the remainder loop.
    check_storage_words(targets, 'MAIN', 'EGSFileOpenFog', 0x64, 0x3c108013, 0x26105be8,
                        0x02002021, 0x27a50010, 0x0c031b92, 0x24060064)
    check_storage_words(targets, 'MAIN', 'EGSMiscMemcpy', 0, 0x20c6fffc, 0x04c0000e, 0,
                        0x8ca90000, 0x8caa0004, 0x8cab0008, 0x8cac000c, 0xac890000, 0xac8a0004,
                        0xac8b0008, 0xac8c000c, 0x24840010, 0x14c0fff3, 0x24a50010, 0x03e00008,
                        0x00001021)
    yield 0x80135be8, 100 * 4, ('MAIN', 'EGSFileOpenFog', 0x74, 'fogHeader')

    name = 'EGSHAnimationInit'
    check_storage_words(targets, 'MAIN', name, 0, 0x240208bc, 0x3c018013, 0x00220821, 0xac20ae50,
                        0x2442ff54, 0x0441fffb, 0)
    check_storage_words(targets, 'MAIN', 'FindFreeHAnimation', 0, 0x00002021, 0x3c058013,
                        0x24a5ae50, 0x00001821, 0x3c018013, 0x00230821, 0x8c22ae50)
    check_storage_words(targets, 'MAIN', 'FindFreeHAnimation', 0x28, 0x24a500ac, 0x24840001,
                        0x2882000e, 0x1440fff6, 0x246300ac)
    yield 0x8012ae50, 14 * 172, ('MAIN', name, 0xc, 'gHAnimationArray')

    name = 'AnimateDeactivateAllSlots'
    check_storage_words(targets, 'MAIN', name, 0, 0x24020240, 0x3c018012, 0x00220821,
                        0xa020f359, 0x2442ffa0, 0x0441fffb, 0)
    check_storage_words(targets, 'MAIN', 'AnimateProcess', 0x18, 0x3c168012, 0x26d6f358,
                        0xafb40020, 0x26d4000c)
    check_storage_words(targets, 'MAIN', 'AnimateProcess', 0x44, 0x3c018012, 0x00300821, 0x9022f359)
    check_storage_words(targets, 'MAIN', 'AnimateProcess', 0x348, 0x26940060, 0x26100060, 0x3c028012,
                        0x2442f604, 0x0282102a, 0x1440ff39, 0x26730060)
    yield 0x8011f358, 7 * 96, ('MAIN', name, 0xc, 'SfAnimateSlots')


def indexed_fields(targets):
    """Witness individual indexed accesses without filling structure gaps."""
    name = 'PauseMusicUnderscore'
    check_storage_words(targets, 'MAIN', name, 0x5c, 0xaf80076c)
    check_storage_words(targets, 'MAIN', name, 0xd0, 0x8f83076c, 0xaf820768, 0x3c018013,
                        0x00230821, 0xa0300d08, 0x8f82076c, 0x87830764, 0x24420001, 0xaf82076c)
    check_storage_words(targets, 'MAIN', name, 0x148, 0x0c038fcd, 0x00008021, 0x8f82076c, 0,
                        0x18400012, 0, 0x87830764, 0x3c018013, 0x00300821, 0x90250d08)
    # The count comes from the MIDI descriptor. Only index zero is established.
    yield 0x80130d08, 1, ('MAIN', name, 0x16c, 'SfByte_80130D08')

    for name in ('iEGSDisplayToLetterbox', 'iEGSDisplayFromLetterbox'):
        check_storage_words(targets, 'MAIN', name, 0x10, 0x00004021, 0x00003821, 0x3c018013,
                            0x00270821, 0x8c24d6a4)
        check_storage_words(targets, 'MAIN', name, 0x98, 0x25080001, 0x29020003, 0x1440ffdd, 0x24e700f4)
    for i in range(3):
        yield 0x8012d6a4 + i * 244, 4, ('MAIN', name, 0x20, 'SfData_8012D698')


def sniper_window_storage(targets):
    """Trace both output pointers in the directional LOS request."""
    def check(name, off, *words):
        check_storage_words(targets, 'MAIN', name, off, *words)

    # sp+0x60 is the request. Its last pointer is set in the call delay slot.
    caller = 'SniperCheckLOS'
    check(caller, 0x320, 0x27a40060, 0x8c420000, 0x00031823, 0x84450010, 0x27a20040,
          0xafa20060, 0x27a20050, 0xafa20070, 0x24021900, 0xafa20078, 0x3c028011,
          0x2442665c, 0xafa2007c, 0x3c028012, 0x24429550, 0xafa30054, 0xafb10068,
          0xafa0006c, 0xafa50058, 0xafa20080, 0x3c028012, 0x24429560, 0xafa20084,
          0x3c028011, 0x24426660, 0xafa2008c, 0x3c028012, 0x244295c0, 0xafa00088,
          0x0c00e9ff, 0xafa20090)
    check('_LOSPointAlongDirection', 8, 0x00808021)
    check('_LOSPointAlongDirection', 0x90, 0x02002021, 0x00621821, 0x27a20010, 0xafa30018,
          0x0c00e8f2, 0xac820004)
    query = '_LOSPoint2Point'
    check(query, 8, 0x00808821)
    check(query, 0x34c, 0x8e22002c, 0, 0x10400031, 0x00001021, 0x8e220030, 0, 0x1040002c)
    check(query, 0x3b4, 0x3c028011, 0x8c426b84, 0x8e23002c, 0x0002102b, 0xa0620000)
    check(query, 0x3e8, 0x8e220030, 0x8c640000, 0x8c650004, 0x8c660008, 0x8c67000c,
          0xac440000, 0xac450004, 0xac460008, 0xac47000c, 0x8c640010, 0, 0xac440010)
    yield 0x80116660, 1, ('MAIN', caller, 0x394, 'SfData_80116660')
    yield 0x801195c0, 20, ('MAIN', caller, 0x394, 'SfSniperWindowInfo')


def los_hit_storage(targets):
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    check('GTELOSLoop', 0x4c, 0xaf800dd0)
    name = 'EGSDisplayLOSSectorPolys'
    check(name, 0x2a0, 0x3c188011, 0x27186a38, 0x8f0e0000, 0x3c0f8013, 0x25effc08,
          0x29c10014, 0x1020000c, 0x8e2c0000, 0x000e68c0)
    check(name, 0x2d8, 0x01ed7820, 0xadf10000, 0xadf20004, 0x25ce0001, 0xaf0e0000)
    check('GTELOSFinish', 0x50, 0x001410c0, 0x3c038013, 0x2463fc08, 0x00432821, 0x8cb00000)
    check('GTELOSFinish', 0xc0, 0x8ca30004)
    yield 0x8012fc08, 20 * 8, ('MAIN', name, 0x2dc, 'losSectorHitArray')

    # The last slot is written even though the counter stops advancing at 19.
    name = 'GTELOSFinish'
    check('GTELOSLoop', 0x18c, 0xaf800d44)
    check(name, 0x7c, 0x8f830d44)
    check(name, 0x8c, 0x00031080, 0x00431021, 0x00021100, 0x3c038013, 0x2463c170, 0x00438821)
    check(name, 0x1f8, 0x8f830d44, 0xae30004c, 0xae200008, 0x2c620013, 0x10400003,
          0xae20000c, 0x24620001, 0xaf820d44)
    check('LOSSortHits', 0x40, 0x3c108013, 0x2610c170, 0x8e040020)
    check('LOSSortHits', 0x188, 0x26310001, 0x0222102b, 0x1440ffad, 0x26100050)
    yield 0x8012c170, 20 * 80, ('MAIN', name, 0x1fc, 'losHitArray')


def sorted_hit_storage(targets):
    """The first sort comparison reads slots zero and one when at least two hits survived."""
    name = 'LOSSortHits'
    check_storage_words(targets, 'MAIN', name, 0x198, 0x3c038011, 0x8c636b74, 0, 0x2c620002,
                        0x14400020, 0x00604021, 0x1100001e, 0x250bffff, 0x3c0a8013, 0x254a0f10,
                        0x254c0004, 0x00008821, 0x11600016, 0x00004021, 0x01803821, 0x3c028011,
                        0x8c426b74, 0x01403021, 0x2449ffff, 0x8cc50000, 0x8ce40000, 0x8ca30004,
                        0x8c820004, 0, 0x0043102b, 0x10400004, 0, 0x25080001, 0xacc40000, 0xace50000)
    check_storage_words(targets, 'MAIN', 'NPCLosCheck', 0x1270, 0x00101080, 0x3c018013, 0x00220821, 0x8c350f14)
    yield 0x80130f14, 4, ('MAIN', name, 0x1e8, 'losHitsSorted')


def npc_screen_storage(targets):
    """NPC generation passes the first coordinate to the projector as a2."""
    caller, project = 'NPCGenerate', 'EGSDisplayTransformWorldPointToScreen'
    check_storage_words(targets, 'MAIN', caller, 0x144, 0x3c108012, 0x2610cf18, 0x8c450000, 0x0c032d09, 0x02003021)
    check_storage_words(targets, 'MAIN', project, 0x18, 0x00c08821)
    check_storage_words(targets, 'MAIN', project, 0x90, 0x8e240004, 0x8e250008, 0x0c031b64, 0xae220000)
    check_storage_words(targets, 'MAIN', project, 0xf4, 0x0c031b53, 0xafa40034, 0xae220004)
    check_storage_words(targets, 'MAIN', caller, 0x178, 0x8c42cf20)
    check_storage_words(targets, 'MAIN', caller, 0x188, 0x8e020000)
    # The third coordinate already has a separate storage witness.
    yield 0x8011cf18, 8, ('MAIN', caller, 0x150, 'SfData_8011CF18')


def hip_motion_storage(targets):
    name = 'CASGetHipMotion'
    check_storage_words(targets, 'MAIN', name, 0x15c, 0x00008021, 0x3c039249, 0x34632493, 0x26140001)
    check_storage_words(targets, 'MAIN', name, 0x190, 0x00109880)
    check_storage_words(targets, 'MAIN', name, 0x19c, 0x3c018012, 0x00330821, 0xa0229408)
    check_storage_words(targets, 'MAIN', name, 0x1d0, 0x3c018012, 0x00330821, 0xa0229409)
    check_storage_words(targets, 'MAIN', name, 0x1fc, 0x3c018012, 0x00330821, 0xa023940a,
                        0x02808021, 0x2a02000e, 0x1440ffd4)
    for i in range(14):
        yield 0x80119408 + i * 4, 3, ('MAIN', name, 0x1a4, 'SfCasHipTable')


def collision_box_storage(targets):
    """FriendlyInit builds ten boxes; registration fills their vertices and flags."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    name = 'FriendlyInit'
    check(name, 8, 0x00008821)
    check(name, 0x18, 0x3c128013, 0x2652ca90)
    check(name, 0x44, 0x00003021, 0x00115980, 0x2418002c, 0x00007021, 0x00002821)
    check(name, 0x180, 0x3c018013, 0x00230821, 0xac220260)
    check(name, 0x1d4, 0x2508002c, 0x3c038013, 0x24630238, 0x01e31821, 0x01431821,
          0x006d1821, 0x25ad002c, 0x3c028013, 0x2442d648, 0x02621021, 0x02021021)
    check(name, 0x210, 0x00240821, 0xac220244, 0x28a20002, 0x3c018013, 0x00240821,
          0xac230248, 0x1440ff93, 0x24e70010, 0x27180058, 0x24c60001, 0x28c20003,
          0x1440ff85, 0x25ce0058, 0x26100006, 0x27390108, 0x26310001, 0x2a22000a,
          0x1440ff7b, 0x258c0040)
    register = 'iCobjHandleCollisionBox_RegisterBox'
    check(register, 0x3a0, 0x3c108013, 0x2610ca90)
    check(register, 0x478, 0x01101821, 0xa4620000, 0x8fa200e4, 0, 0xa4620002,
          0x8fa200e8, 0x15f30011, 0xa4620004)
    check(register, 0x568, 0x24c60001, 0x28c20002, 0x1440ffc0, 0x25080008, 0x24e70001,
          0x28e20002, 0x1440ffb5, 0x256b0010, 0x25ef0001, 0x29e20002, 0x1440ffae, 0x26310020)
    check(register, 0x794, 0x3c1e8013, 0x27ded648, 0x00171040, 0x0057b021)
    check(register, 0x7cc, 0x3c058013, 0x24a50238, 0x02452821, 0x02852821, 0xa2000000,
          0x8fa40130, 0x0c01e47a, 0x00b12821, 0x2631002c, 0x26730001, 0x2a620002,
          0x1440fff4, 0x26100001, 0x26b50001, 0x2aa20003, 0x1440ffe7, 0x26520058)
    yield 0x8012ca90, 10 * 8 * 8, ('MAIN', register, 0x47c, 'mCollisionBoxVertices')
    yield 0x80130238, 10 * 6 * 44, ('MAIN', name, 0x188, 'mCollisionBoxFaces')
    yield 0x8012d648, 10 * 6, ('MAIN', register, 0x7dc, 'mCollisionBoxFaceFlags')


def reverse_matrix_storage(targets):
    """Both collision tests pass this output matrix to the first GTE pass."""
    name = 'GobjCollideLoop'
    for off in (0x690, 0x7e0):
        check_storage_words(targets, 'MAIN', name, off, 0x8e64000c, 0x3c058013, 0x24a5fce0, 0x0c01df6c, 0)
    check_storage_words(targets, 'MAIN', 'LOSSetupGTEBoth', 0x28, 0x0000c821)
    check_storage_words(targets, 'MAIN', 'LOSSetupGTEBoth', 0x168, 0x1720000d, 0,
                        0xacb00000, 0xacb10004, 0xacb20008, 0xacb3000c,
                        0xacb40010, 0xacb50014, 0xacb60018, 0xacb7001c)
    yield 0x8012fce0, 32, ('MAIN', name, 0x69c, 'SfLosReverseMatrix')


def fake_face_storage(targets):
    name = 'CollisionInitFakeFacePool'

    def check(offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    check(8, 0x00004821, 0x3c028013, 0x2442cd3c, 0x244b0528, 0x00402021, 0xac800008,
          0x00004021, 0x00093140)
    check(0x40, 0x24e70008, 0xaca2001c, 0x24a50004, 0x25080001, 0x29020004,
          0xa4600000, 0xa4600002, 0x1440fff5, 0xa4600004)
    check(0x88, 0x3c018013, 0x00290821, 0xa020d624, 0xac800000, 0xac800004,
          0x25290001, 0x2922001e, 0x1440ffdd, 0x2484002c)
    yield 0x8012cd3c, 30 * (44 + 4 * 8), ('MAIN', name, 0x44, 'SfData_8012CD3C')
    yield 0x8012d624, 30, ('MAIN', name, 0x90, 'SfData_8012D624')


def collision_parameters(targets):
    # The solver receives s0 as output and preserves it. After the call
    # the caller loads params[0] through s0 and params[1] by relocation.
    name = 'sub_8007159C'
    check_storage_words(targets, 'MAIN', name, 0x6fc, 0x3c108012, 0x2610e980, 0x3c018012,
                        0xac22e968, 0x0c036c91, 0x02002821, 0x3c048012, 0x8c84e984,
                        0x8e050000, 0x0c031b64)
    yield 0x8011e980, 4, ('MAIN', name, 0x71c, 'SfCollisionSolveParams_8011E980')


def sector_collision_storage(targets):
    """The reset and ranking loops both start at zero. The sector count varies by level."""
    update = 'TerrainUpdateActivation'
    check_storage_words(targets, 'MAIN', update, 0xfc, 0x8f820d48, 0, 0x18400009, 0x00008021,
                        0x3c018013, 0x00300821, 0xa020c7d8, 0x8f820d48, 0x26100001, 0x0202102a,
                        0x1440fff9, 0, 0x3c048013, 0x2484c7d8, 0x0c0320c7, 0)
    check_storage_words(targets, 'MAIN', 'EGSDisplayRegisterSectorFaceCollisionArray', 0, 0xaf840828)
    check_storage_words(targets, 'MAIN', update, 0x164, 0x8f820d48, 0, 0x18400018, 0x00008021,
                        0x00402021, 0x3c018013, 0x00300821, 0x9023c7d8)
    check_storage_words(targets, 'MAIN', update, 0x1c0, 0x26100001, 0x0204102a, 0x1440ffeb, 0)
    check_storage_words(targets, 'MAIN', 'CobjHandleHotBoxXZ', 0x28, 0x84620002, 0x3c018013, 0x00220821,
                        0x9022c7d8, 0, 0x0002102b, 0xa0c20000)
    yield 0x8012c7d8, 1, ('MAIN', update, 0x114, 'mFaceCollisionSectors')


def collision_info_storage(targets):
    """Only nodes 1 through 114 are inserted into the free list."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # CobjInit starts at the displaced address and passes a0 in the JAL
    # delay slot. The loop advances by twenty until the index reaches 115.
    check('CobjInit', 8, 0x24100001, 0xafb1001c, 0x3c118012, 0x2631e9ac, 0xafbf0020, 0xaf8003f0,
          0x3c058011, 0x24a56058, 0x0c01ceca, 0x02202021, 0x26100001, 0x2a020073, 0x1440fff9, 0x26310014)
    check('SfListPrependUnique', 0x30, 0x8ca30000, 0, 0xac830010, 0x0801cedc, 0xaca40000)

    # Allocation pops the link at +16, copies all five words and tags
    # byte 7. Removal tests the same tag before returning the node.
    check('SfCobjAddGobjToList', 0x60, 0x8f8403f0, 0, 0x8c820010, 0, 0xaf8203f0,
          0x8ce20000, 0x8ce30004, 0x8ce50008, 0x8ce6000c, 0xac820000, 0xac830004, 0xac850008, 0xac86000c,
          0x8ce20010, 0, 0xac820010, 0x24020001, 0x01002821, 0x0c01ceca, 0xa0820007)
    check('SfCobjRemoveGobjFromList', 0x64, 0x90c30007, 0x24020001, 0x14620005, 0,
          0x8f8203f0, 0xaf8603f0, 0x0801cf33, 0xacc20010)
    yield 0x8011e9ac, 114 * 20, ('MAIN', 'CobjInit', 0x10, 'mCobjInfoAllocation+20')


def terrain_face_storage(targets):
    """Prove the 150 linked face records initialized before the terrain pass."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # iEGSDisplaySort may finalize point sources before the terrain draw.
    # The initializer installs this particular list in gFaceCache and
    # passes the same address and count to the generic free-list loop.
    check('iEGSDisplaySort', 0x274, 0x0c03311f, 0, 0x02402021, 0x878607fa, 0x0c034c40, 0x03c02821)
    check('FinalizePointSources', 0x1e4, 0x0c0331c0, 0)
    name = 'EGSFastInitFaceList'
    check(name, 4, 0x3c048013, 0x24841218, 0xafbf0010, 0xaf840868, 0x0c03319e, 0x24050096)
    check('EGSFaceListInit', 4, 0x00052c00, 0x00052c03, 0x18a0000f, 0x00003021, 0x24a8ffff,
          0x00801821, 0x2407002c, 0x00c8102a, 0x10400003, 0x00871021, 0x080331ac, 0xac620004,
          0xac600004, 0x2463002c, 0x24c60001, 0x00c5102a, 0x1440fff6, 0x24e7002c)

    # A face is popped via its +4 link, then inserted at animation +40.
    # The shared prepend helper also updates the old head's +0 back link.
    check('sub_800D3100', 0x5b4, 0x0c035029, 0x02403821)
    draw = 'iegsDisplay_800D40A4'
    check(draw, 0x1328, 0x8c4d0008, 0x3c0f8011, 0x8def64d0, 0x25ae0028, 0x11e00060, 0x8dcb0000,
          0x4880d800, 0x8ded0004, 0xadcf0000, 0x3c018011, 0xac2d64d0, 0xadeb0004)
    check('AddFaceToFaceList', 0, 0xaca00000, 0x8c820008, 0, 0x8c420028, 0, 0xaca20004, 0x8c820008,
          0, 0xac450028, 0x8ca20004, 0, 0x10400002, 0, 0xac450000)

    # The four-vertex path writes the last pointer at +40. Its jump
    # rejoins the normal-vector writes also used for three vertices.
    check(draw, 0x1360, 0x05c00030, 0x240e0004, 0x240e0003, 0xadee0008)
    check(draw, 0x1424, 0xadee0008)
    check(draw, 0x1444, 0xadee001c)
    check(draw, 0x1458, 0xadee0020, 0x024b7021, 0xadee0028)
    check(draw, 0x1488, 0xadee0024, 0x222e0004, 0x240d0002, 0x08035517, 0xadee000c)
    check(draw, 0x13b8, 0x25ee0014, 0xadee0010)
    check(draw, 0x13d0, 0xa5eb0014)
    check(draw, 0x13e0, 0xa5eb0016)
    check(draw, 0x13f0, 0xa5ee0018, 0x00007012, 0xa5ee001a)
    # The count and stride end exactly at the independent sound table.
    check('SetupSound', 0x14, 0x3c048013, 0x24842be0)
    yield 0x80131218, 150 * 44, ('MAIN', name, 4, 'gFaceList')


def image_slot_storage(targets):
    """The backwards reset and forward infrared loops both touch five slots."""
    reset = 'InitImages'
    enable = 'EGSDisplayInfraredOn'
    check_storage_words(targets, 'MAIN', reset, 0, 0x24020110, 0x3c018013, 0x00220821, 0xac20dfdc,
                        0x2442ffbc, 0x0441fffb, 0, 0xaf8008d0)
    check_storage_words(targets, 'MAIN', enable, 0x6c, 0x00002021)
    check_storage_words(targets, 'MAIN', enable, 0x88, 0x00001821, 0xaf820ec0, 0x3c018013, 0x00230821,
                        0xac30dfe4, 0x26101f40, 0x3c018013, 0x00230821, 0xac20dfdc, 0x3c018013,
                        0x00230821, 0xac20e018, 0x24840001, 0x28820005, 0x1440fff3, 0x24630044, 0xaf8008d0)
    # The view starts four bytes before the first access. No claim on
    # that word, any unused fields or the dynamically allocated packets.
    for i in range(5):
        base = 0x8012dfd8 + 68 * i
        yield base + 4, 4, ('MAIN', reset, 0xc, 'gImages')
        yield base + 12, 4, ('MAIN', enable, 0x98, 'gImages')
        yield base + 64, 4, ('MAIN', enable, 0xb4, 'gImages')


def image_packet_storage(targets):
    """SortHMDs starts a slot at count zero. Only the first packet and depth are bounded here."""
    hmd = 'SortHMDs'
    draw = 'EGSDisplaySort'

    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # 68 * index. Reset gImagePtr at five, then save the slot address
    # in the local variable at sp+160 and clear this slot's packet count.
    check(hmd, 0x198, 0x8f8208d0, 0, 0x24430001, 0x00402021, 0x24020005, 0xaf8308d0, 0x14620002,
          0x00041100, 0xaf8008d0, 0x00441021, 0x00021080, 0x3c038013, 0x2463dfd8, 0x00431021,
          0xafa200a0, 0xac400040)
    check(hmd, 0x8c8, 0x8fb500a0, 0xafb30080, 0x8ea2000c, 0x8ea30040, 0x24421f40, 0xaf8208c4,
          0x14600008, 0, 0x8ea2000c, 0x8ea3000c, 0xaea20004, 0x3c018013, 0xac23c8a0, 0x0803425c, 0,
          0x8fb700a0, 0, 0x8ee20008, 0x3c018013, 0xac22c8a0)
    check(hmd, 0x918, 0x8fb300a0, 0, 0x8e620040, 0x3c038013, 0x8c63c8a0, 0x00021080, 0x00531021,
          0xac430010, 0x8e630040, 0, 0x24620001, 0x00031880, 0x00731821, 0xae620040, 0x00161400,
          0x00021483, 0xac620028)
    check(hmd, 0xb4c, 0x8fb300a0, 0x3c028013, 0x8c42c8a0, 0x8e630004, 0xae620008, 0x00431023, 0x28421f41)
    # The display path takes (gImagePtr + i) % 5 and reads the same
    # count, start, end and first packet fields.
    check(draw, 0xc4c, 0x3c026666, 0x3c038011, 0x8c636538, 0x34426667, 0x00741821, 0x00620018,
          0x000317c3, 0x00005810, 0x000b2043, 0x00822023, 0x00041080, 0x00441021, 0x00622023,
          0x00041100, 0x00441021, 0x00021080, 0x3c038013, 0x2463dfd8, 0x00439021, 0x8e420040,
          0x8e500004, 0x1040002e, 0, 0x1200002c, 0, 0x8e420008, 0, 0x12020028, 0x0202102a, 0x8e530010)
    check(draw, 0xd5c, 0x26940001, 0x2a820004, 0x1440ffb9, 0x27de0004)
    for slot in range(5):
        for offset, site in ((8, 0xb5c), (16, 0x934), (40, 0x958)):
            yield 0x8012dfd8 + slot * 68 + offset, 4, ('MAIN', hmd, site, 'gImages')

    # The point-source append counter is independent of the image ring.
    # The writer starts at zero. The final loop reads from the same base.
    check(hmd, 0x100, 0xaf8008e4)
    check(hmd, 0xbe0, 0x8f8308e4, 0, 0x24620001, 0x00031880, 0xaf8208e4, 0x3c018013, 0x00230821, 0xac34fca8)
    check(hmd, 0xc84, 0x8f8608e4, 0, 0x18c0001d, 0xafa00058, 0x3c058013, 0x24a5fca8)
    check(hmd, 0xcd0, 0x8ca40000, 0x8fb30058, 0x24630001, 0x3c018011, 0xac2364c4, 0x26730001,
          0xafb30058, 0x3c018013, 0x00220821, 0xac24fa60, 0x0266102a, 0x1440ffe7, 0x24a50004)
    yield 0x8012fca8, 4, ('MAIN', hmd, 0xbfc, 'SfData_8012FCA8')


def camera_fog_storage(targets):
    # Camera zero's fog parameter is passed by address. The SDK reads a
    # halfword, a word and three color bytes, leaving both gaps unclaimed.
    check_storage_words(targets, 'MAIN', 'EGSDisplaySort', 0x8b4, 0x3c048013, 0x2484d77c, 0x0c03a6f1, 0)
    name = 'GsSetFogParam'
    check_storage_words(targets, 'MAIN', name, 0, 0x27bdffe8, 0xafb00010, 0x00808021, 0xafbf0014,
                        0x86040000, 0x0c03ae2f, 0, 0x8e040004, 0x0c03ae32, 0,
                        0x92040008, 0x92050009, 0x9206000a, 0x0c03ae39, 0)
    for addr, size, site in ((0x8012d77c, 2, 0x10), (0x8012d780, 4, 0x1c), (0x8012d784, 3, 0x28)):
        yield addr, size, ('MAIN', name, site, 'gCameraArray')


def camera_flag_storage(targets):
    """Only source slot one uses anim rather than anim2 for its frame."""
    init, finish = 'InitPointSources', 'FinalizePointSources'
    check_storage_words(targets, 'MAIN', init, 0x140, 0x3c038013, 0x8c63d698, 0x24020002, 0xaf82085c,
                        0x3c028013, 0x24428dc0, 0x3c018013, 0xac24fa60, 0x3c018013, 0xac22fa6c,
                        0x3c018013, 0xac20fa8c, 0x3c018013, 0xa4208dd4, 0x3c018013, 0xac238dcc)
    check_storage_words(targets, 'MAIN', finish, 4, 0x8f82085c, 0x00004021, 0x1840006b, 0xafbf0028,
                        0x240a0001, 0x00004821, 0x3c028013, 0x2442fa38, 0x01222821, 0x8ca60028,
                        0x8ca40008, 0x110a0005, 0)
    check_storage_words(targets, 'MAIN', finish, 0x1a8, 0x8f82085c, 0x25080001, 0x0102102a,
                        0x1440ff99, 0x2529002c)
    # Index one loads the frame at +12, clears the model at +40 and
    # reads and writes the flag byte at +10. Byte eleven is untouched.
    check_storage_words(targets, 'MAIN', finish, 0x48, 0x8c82000c, 0x8c83000c, 0x24470014, 0x9082000a,
                        0xac800028, 0x34420002, 0x08033140, 0xa082000a)
    yield 0x80128dca, 1, ('MAIN', finish, 0x64, 'gCameraAnim+10')


def render_light_storage(targets):
    """Corroborate the display light writes against the object and SDK readers."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # The display loop starts at zero and writes all four words. The
    # object sorter starts at the same base and uses the same counter.
    # Neither loop gives an upper bound, so keep only the first entry.
    display = 'EGSDisplaySort'
    check(display, 0x288, 0xaf800df0)
    check(display, 0x31c, 0x3c058013, 0x24a5fd08, 0x8f840df0, 0x8e030008, 0x00043100,
          0x8c630014, 0x00c52821, 0xaca30000)
    check(display, 0x348, 0x24840001, 0xaf840df0, 0xaca30004)
    check(display, 0x364, 0xaca30004, 0xaca40008)
    check(display, 0x38c, 0x3c018013, 0x00260821, 0xac22fd14)
    objects = 'sub_800CDE88'
    check(objects, 0x4f4, 0x3c028011, 0x8c426a58, 0, 0x18400062, 0x00009021, 0x00121900,
          0x3c028013, 0x2442fd08, 0x00628021, 0x8609000c, 0x8e06000c)
    check(objects, 0x5c0, 0x8e020000)
    check(objects, 0x5d4, 0x8e030004)
    check(objects, 0x5e4, 0x8e020008)
    check(objects, 0x674, 0x3c028011, 0x8c426a58, 0x26520001, 0x0242102a, 0x1440ffa1, 0x00121900)
    yield 0x8012fd08, 16, ('MAIN', display, 0x31c, 'gFLArray')

    # OuterProduct12 writes three vector words. GsSetFlatLight reads
    # the three following color bytes. No instruction witnesses byte 15.
    check(display, 0x1dc, 0x3c118014, 0x2631c628, 0x84420010, 0x02203021, 0xafa0001c, 0x0c03ae9e)
    check(display, 0x20c, 0x24040001, 0x0c03a575, 0x02202821)
    check('SortHMDs', 0xa10, 0x3c058014, 0x24a5c628, 0x0c03a575, 0x24040001)
    check('OuterProduct12', 0x38, 0xe8d90000, 0xe8da0004, 0xe8db0008)
    check('GsSetFlatLight', 0x10, 0x00a08021)
    check('GsSetFlatLight', 0x24, 0x9212000c, 0x9213000d, 0x9214000e)
    yield 0x8013c628, 15, ('MAIN', display, 0x1dc, 'gPCGouraudLight')


def terrain_render_storage(targets):
    """Pair the terrain producer with the independent record walkers."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # Each queue slot is index * 16 + index * 4. At 95 the producer
    # takes the skip branch. The final word is a delay-slot store.
    draw = 'iegsDisplay_800D40A4'
    check('EGSDisplaySort', 0x164, 0xaf800ca0)
    check(draw, 0xf44, 0x3c088011, 0x8d086908, 0x3c0b8013, 0x256b8058, 0x3c0d8011, 0x81ad655d,
          0x2901005f, 0x1020ff45, 0x00085100, 0x11a00003, 0x016a5820, 0x2ac1001f, 0x1420ff40,
          0x00085080, 0x016a5820)
    check(draw, 0xf98, 0x25080001, 0x3c018011, 0xac286908, 0xad640000, 0xad670004)
    check(draw, 0xfb8, 0xad600008)
    check(draw, 0xfc8, 0xa56c0008, 0x01b66820, 0xa56d000a, 0x01d67020, 0xa56e000c, 0x01f67820,
          0xa56f000e, 0x08035347, 0xad740010)
    check('iSubdivideLoop', 0x3c, 0x3c108013, 0x26108058, 0x8f820834, 0x92030004)
    check('iSubdivideLoop', 0x78, 0x8e050010, 0x0c035673, 0x02002021, 0x8f820ca0, 0x26310001,
          0x0222102b, 0x1440ffec, 0x26100014)
    check('iegsDisplay_800D59CC', 0x14, 0x8c8a0000, 0x8c8b0004, 0x00a0a021)
    yield 0x80128058, 95 * 20, ('MAIN', draw, 0xf4c, 'gSubdividePolys')

    # InitPointSources reserves two slots, then copies two 16-byte
    # groups and three final words per source. Its count + 1 < 10
    # condition leaves the last slot available to SortHMDs.
    init = 'InitPointSources'
    check(init, 0x134, 0x3c058013, 0x24a5fa40, 0xaca40000)
    check(init, 0x148, 0x24020002, 0xaf82085c)
    check(init, 0x158, 0x3c018013, 0xac24fa60, 0x3c018013, 0xac22fa6c, 0x3c018013, 0xac20fa8c)
    check(init, 0x188, 0x24abfff8, 0x8f83085c, 0, 0x24690001, 0x2922000a, 0x1040002c)
    stride = (0x00031040, 0x00431021, 0x00021080, 0x00431023, 0x00021080)
    check(init, 0x1b8, *stride, 0x8c830014, 0x004b3821)
    check(init, 0x1e8, 0x24c80020, 0xaf89085c)
    check(init, 0x20c, 0xace20000, 0xace30004, 0xace40008, 0xace5000c, 0x24c60010,
          0x14c8fff6, 0x24e70010, 0x8cc20000, 0x8cc30004, 0x8cc40008, 0xace20000, 0xace30004, 0xace40008)
    check('SortHMDs', 0xc9c, 0x3c038011, 0x8c6364c4, 0, 0x2862000a, 0x10400015, *stride,
          0x3c018013, 0x00220821, 0xac20fa40)
    check('SortHMDs', 0xcd8, 0x24630001, 0x3c018011, 0xac2364c4)
    check('SortHMDs', 0xcec, 0x3c018013, 0x00220821, 0xac24fa60)
    check(draw, 0x190, 0x3c028013, 0x2442fa38, 0xafa2005c)
    check(draw, 0x1d4, 0x8fa2005c, 0x3c031f80, 0x844d0010, 0x844e0014, 0x84580016)
    check(draw, 0x494, 0x2508002c, 0x8d090004, 0x850d0010)
    yield 0x8012fa38, 10 * 44, ('MAIN', init, 0x188, 'gPointSourceArray')


def polygon_storage(targets):
    """Cross-check the display record loops against the packet writers."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    name = 'EGSDisplayRegisterDamage'
    check('InitDamagePolys', 0, 0x24020ce8, 0x3c018013, 0x00220821, 0xac20e150,
          0x2442ffc8, 0x0441fffb, 0, 0xaf80086c)
    check(name, 4, 0x8f83086c)
    check(name, 0x48, 0x24620001, 0xaf82086c, 0x000310c0, 0x00431023, 0x000210c0,
          0x3c038013, 0x2463e130, 0x00438821)
    check(name, 0x158, 0xae230034)
    check(name, 0x244, 0xa6220000)
    check('EGSDisplayRemoveDamage', 0, 0x00002821, 0x00001821, 0x3c018013, 0x00230821, 0x8c22e154)
    check('EGSDisplayRemoveDamage', 0x20, 0x3c018013, 0x00230821, 0xac20e150, 0x24a50001,
          0x28a2003c, 0x1440fff4, 0x24630038)
    yield 0x8012e130, 60 * 56, ('MAIN', name, 0x64, 'gDamagePolys')

    name = 'InterfaceSetup'
    check(name, 0x454, 0x00009821)
    check(name, 0x464, 0x3c028012, 0x2442ba0c, 0x24520008, 0x00408821, 0x0000a821,
          0x3c148012, 0x2694ba00, 0x00008021, 0x3c048012, 0x2484b904, 0x02042021)
    check(name, 0x4a8, 0x0c031f3b, 0xafb60014, 0x02202021)
    check(name, 0x4c8, 0x3c018012, 0x00300821, 0xac20b904, 0xa6820000)
    check(name, 0x4e8, 0x0c031fb8)
    check(name, 0x4f8, 0x26310030, 0x26940002, 0x26100024, 0x00131880, 0x92420007, 0x26730001)
    check(name, 0x51c, 0x3c018012, 0x00350821, 0xac20ba0c, 0x2a620006, 0x3c018012,
          0x00230821, 0xac20bb2c, 0x1440ffd2, 0x26b50030)
    check('EGSDisplayBuildPoly4F', 0x2c, 0xac820020)
    check('EGSDisplayBuildPoly4G', 0x38, 0xac82002c)
    yield 0x8011b904, 6 * 36, ('MAIN', name, 0x4d0, 'SfRadarNpcBlipPolys')
    yield 0x8011ba00, 6 * 2, ('MAIN', name, 0x4d4, 'SfRadarNpcIds')
    yield 0x8011ba0c, 6 * 48, ('MAIN', name, 0x524, 'SfRadarNpcArrowPolys')
    yield 0x8011bb2c, 6 * 4, ('MAIN', name, 0x534, 'SfRadarNpcWords')

    # The same BuildPoly4F writes through +32, beyond the four XY words.
    name = 'InterfaceViralRadarInit'
    check(name, 0x10, 0x3c108013, 0x26105df8, 0x02002021)
    check(name, 0x38, 0x0c031f3b, 0xafa20014, 0x02002821, 0x8f840d30, 0x24020002, 0xaca00000)
    yield 0x80135df8, 36, ('MAIN', name, 0x38, 'mBombPoly')

    name = 'iScrimRemoveVRAMScroll'
    check(name, 0x14, 0x3c108013, 0x26100d38, 0xafbf0020, 0x0c00610c, 0x00008821,
          0x8fa40010, 0x02002821, 0x26100020, 0x0c031efe, 0x26310001, 0x2a22000d, 0x1440fff9, 0)
    check('EGSDisplayDeletePoly', 8, 0x00a08021, 0x12000008, 0xafbf0014, 0x8e050000)
    check('GameCameraUpdateScrim', 0x17c, 0x00008021, 0x3c118013, 0x26310d38, 0x8fa40030,
          0x02202821, 0x26310020, 0x0c031eec, 0x26100001, 0x2a02000d, 0x1440fff9, 0)
    yield 0x80130d38, 13 * 32, ('MAIN', name, 0x34, 'mPMI')


def shadow_storage(targets):
    name = 'ShadowInit'
    check_storage_words(targets, 'MAIN', name, 8, 0x00008821, 0x00001821)
    check_storage_words(targets, 'MAIN', name, 0x28, 0x24100003, 0x24620090, 0x3c018013,
                        0x00220821, 0xac20b8a8, 0x2610ffff, 0x0601fffb, 0x2442ffd0,
                        0x26310001, 0x2a220006, 0x1440fff5, 0x246300c0, 0x00008821, 0x24121000,
                        0x3c148014, 0x2694c190, 0x00008021, 0x02809821)
    check_storage_words(targets, 'MAIN', name, 0x254, 0xa6620000, 0x26100001, 0x2a020010,
                        0x1440ff83, 0x26730002, 0x26310001, 0x2a220020, 0x1440ff7d, 0x26940020)
    check_storage_words(targets, 'MAIN', 'ShadowProcess', 4, 0x27a40010, 0x3c058014, 0x24a5c190,
                        0x24020300, 0xa7a20010, 0x240200a0, 0xa7a20012, 0x24020010, 0xa7a20014, 0x24020020)
    check_storage_words(targets, 'MAIN', 'ShadowProcess', 0x40, 0x0c0394ab, 0xa7a20016)
    for index in range(6 * 4):
        yield 0x8012b8a8 + index * 48, 4, ('MAIN', name, 0x38, 'mShadowPool')
    yield 0x8013c190, 32 * 16 * 2, ('MAIN', name, 0x254, 'mShadowTexture')


def actor_face_storage(targets):
    """The one-face fallback installs four vertex pointers and a separate flag."""
    name = 'sub_80097F98'

    def check(offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    check(0x60, 0x14400006, 0x00004021)
    check(0x7c, 0x3c0d8012, 0x25ad1fc4, 0x3c028012, 0x24421fb4, 0x244cffb8,
          0x00003021, 0x244affec, 0x00404821, 0x24020004, 0x3c018012, 0x00260821, 0xac221fa0)
    check(0xac, 0x00002821, 0x00083940, 0x01202021, 0x01a01821, 0x00e31021, 0xac820000,
          0x24840004, 0x24a50001, 0x28a20004, 0x1440fffa, 0x24630008)
    check(0xd8, 0x2542000c, 0x3c018012, 0x00260821, 0xac221fa8, 0x3c028011, 0x24426850,
          0x3c018012, 0x00260821, 0x8c231fa8, 0x01021021, 0x3c018012, 0x00260821, 0xac221fa4,
          0xa4600006, 0x3c018012, 0x00260821, 0x8c221fa4, 0, 0xa0400000)
    check(0x124, 0x2502ffff, 0x04400006, 0x00cc1021)
    check(0x144, 0x3c018012, 0x00260821, 0xac201f98, 0x25020001, 0x1c400009, 0)
    check(0x17c, 0x3c018012, 0x00260821, 0xac201f9c, 0x24c6002c, 0x254a002c,
          0x25080001, 0x1900ffc1, 0x2529002c)
    check(0x324, 0x3c028012, 0x8c421fa8, 0, 0xa4400000, 0x3c038012, 0x8c631fa8, 0x24021000,
          0xa4620002, 0x3c038012, 0x8c631fa8, 0x3c028012, 0x24421f98, 0xa4600004)
    yield 0x80121f98, 44, ('MAIN', name, 0x350, 'sf_actor_face_scratch')
    yield 0x80116850, 1, ('MAIN', name, 0xec, 'sf_actor_face_flags')
    # Each corner stores x, y, z. Leave the last two bytes of each vertex out.
    for i, (load, x) in enumerate(((0x1d0, 0x1fc), (0x234, 0x250), (0x288, 0x2a0), (0x2d8, 0x2f0))):
        slot = 0x1fb4 + 4 * i
        check(load, 0x3c038012, 0x8c630000 | slot)
        check(x, 0xa4620000)
        for axis in (1, 2):
            store = x + 24 * axis
            check(store - 12, 0x3c048012, 0x8c840000 | slot)
            check(store, 0xa4820000 | (axis * 2))
        yield 0x80121fc4 + i * 8, 6, ('MAIN', name, 0x80, 'sf_actor_face_vertices')


def string_init_storage(targets):
    """Two strided handle/pointer pairs and the first literal of each destination."""
    name = 'StringInitMessages'
    check_storage_words(targets, 'MAIN', name, 8, 0x3404ffff, 0x00001821, 0x3c018013, 0x00230821,
                        0xa4240cf8, 0x3c018013, 0x00230821, 0xac200cfc, 0x24630008, 0x28620010,
                        0x1440fff7, 0)
    for i in range(2):
        yield 0x80130cf8 + 8 * i, 2, ('MAIN', name, 0x18, 'mStringSubObjectiveInfo')
        yield 0x80130cfc + 8 * i, 4, ('MAIN', name, 0x24, 'mStringSubObjectiveInfo')
    check_sprintf_literal(targets)
    check_storage_words(targets, 'MAIN', name, 0x4c, 0x8f850568, 0x10430003, 0, 0x3c078011,
                        0x24e76378, 0x3c068011, 0x8cc6de84, 0x3c048013, 0x24840130, 0x0c03b249, 0,
                        0x8f850564, 0x8f8606e0, 0x3c048012, 0x24847d70, 0x0c03b249, 0)
    for pointer, fmt, destination, offset, symbol in (
            ('D_801161D0', 0x800128e8, 0x80130130, 0x6c, 'SfText_80130130'),
            ('D_801161CC', 0x800128d8, 0x80127d70, 0x84, 'gEliminateRhoemerMsg')):
        check_storage_words(targets, 'MAIN', pointer, 0, fmt)
        if targets['MAIN', f'D_{fmt:08X}'][:1] in (b'', b'\0', b'%'):
            raise ValueError('Expected a literal first character for ' + symbol)
        yield destination, 1, ('MAIN', name, offset, symbol)


def camera_backup_storage(targets):
    """Display scaling saves and restores two matrix/projection pairs."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    save = 'CameraSaveAndScaleDisplays'
    check(save, 8, 0x00008021, 0xafb10014, 0x3c118011, 0x26315d74, 0xafb20018, 0x3c128013, 0x26520158)
    check(save, 0x2c, 0x8e220000, 0, 0x1040000e, 0x00109880, 0x8c420000, 0x00002821, 0x8c440000,
          0x0c036ef5, 0x02403021)
    check(save, 0x60, 0x94420004, 0x3c018013, 0x00330821, 0xac22c9e8, 0x26310004, 0x26100001,
          0x2a020002, 0x1440ffeb, 0x26520020)
    restore = 'CameraUpdateBeforeDisplay'
    check(restore, 8, 0x00008821, 0xafb3001c, 0x3c138013, 0x2673c9e8, 0xafb00010, 0x3c108011,
          0x26105d74, 0xafb20018, 0x3c128013, 0x26520158)
    check(restore, 0x34, 0x8e020000, 0, 0x1040000c, 0x00002821, 0x8c420000, 0, 0x8c440000,
          0x0c037103, 0x02403021)
    check(restore, 0x64, 0x8e620000, 0, 0xa4620004, 0x26730004, 0x26100004, 0x26310001,
          0x2a220002, 0x1440ffec, 0x26520020)
    # Both frame helpers copy through the third argument, including word 7.
    check('EGSFrameGetMatrix', 0x14, 0x00c08021)
    check('EGSFrameGetMatrix', 0x88, 0xae020000, 0xae030004, 0xae040008, 0xae05000c)
    check('EGSFrameGetMatrix', 0xa8, 0xae020010, 0xae030014, 0xae040018)
    check('EGSFrameGetMatrix', 0xb8, 0xae05001c)
    check('EGSFrameSetMatrix', 0x10, 0x00c08821)
    check('EGSFrameSetMatrix', 0x84, 0x8e220000, 0x8e230004, 0x8e240008, 0x8e25000c)
    check('EGSFrameSetMatrix', 0xa4, 0x8e220010, 0x8e230014, 0x8e240018, 0x8e25001c)
    yield 0x80130158, 2 * 32, ('MAIN', save, 0x20, 'gCameraOriginalMatrices')
    yield 0x8012c9e8, 2 * 4, ('MAIN', save, 0x6c, 'gCameraOriginalProjections')


def electrocution_storage(targets):
    """Each affected bone has separate saved and current local matrices."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    save = 'iAnimateFrameSaveOffLocalMatrix'
    check(save, 0x18, 0xaca30000, 0xaca40004, 0xaca60008, 0xaca7000c)
    check(save, 0x38, 0xaca30010, 0xaca40014, 0xaca60018, 0xaca7001c)
    restore = 'iAnimateFrameRestoreLocalMatrix'
    check(restore, 0x10, 0x00a08821)
    check(restore, 0x20, 0x00c08021)
    check(restore, 0xdc, 0x8e220000)
    check(restore, 0x1e4, 0x8e25001c)
    # Current matrices use nine halfword stores and three word stores.
    # Nothing accesses the two padding bytes between the two arrays.
    for lane in range(9):
        check(restore, 0x150 + 12 * lane, 0xa6020000 | (2 * lane))
    for axis in range(3):
        check(restore, 0x280 + 12 * axis, 0xae020014 + 4 * axis)
    name = 'AnimateGobjElectrocute'
    for i, bone in enumerate((14, 6, 12)):
        saved = 0x8011f298 + 32 * i
        current = 0x8011f2f8 + 32 * i
        read = 0x7c + i * 0x28
        write = 0x608 + i * 0x24
        check(name, read, 0x3c058012, 0x24a50000 | (saved & 0xffff), 0x8c440000 | (bone * 4),
              0x3c068012, 0x24c60000 | (current & 0xffff), 0x0c01fb46, 0 if i else 0x00008021)
        check(name, write, 0x8c440000 | (bone * 4), 0x3c058012, 0x24a50000 | (saved & 0xffff),
              0x0c01fb16, 0)
        yield saved, 32, ('MAIN', name, read + 4, f'SfAnimateElecSaved{i}')
        witness = ('MAIN', name, read + 16, f'SfAnimateElecCurrent{i}')
        yield current, 18, witness
        yield current + 20, 12, witness


def exe_timer_storage(targets):
    """The initializer clears all three fields, including the final argument."""
    name = 'SysExeTickQueueInit'
    check_storage_words(targets, 'MAIN', name, 4, 0x00002021, 0x00001821,
                        0x3c018011, 0x00230821, 0xac206ba8, 0x3c018011, 0x00230821, 0xac206bac,
                        0x3c018011, 0x00230821, 0xac206bb0, 0x24840001, 0x28820010,
                        0x1440fff4, 0x2463000c)
    lookup = 'SysExeTickGetTimerTicks'
    check_storage_words(targets, 'MAIN', lookup, 0, 0x00002821, 0x3c038011, 0x24636ba8,
                        0x8c620000, 0, 0x14440004, 0, 0x8c620004)
    check_storage_words(targets, 'MAIN', lookup, 0x28, 0x24a50001, 0x28a20010, 0x1440fff6, 0x2463000c)
    yield 0x80116ba8, 16 * 12, ('MAIN', name, 0x14, 'SfSysExeTickQueue')


def display_ot_storage(targets):
    """Only the first pair of gOtbl headers is passed to GsClearOt by this loop."""
    name = 'EGSDisplayResetBuffers'
    check_storage_words(targets, 'MAIN', name, 0x2c, 0x00009821, 0x0c03a409, 0x00008021)
    check_storage_words(targets, 'MAIN', name, 0x50, 0x3c128014, 0x2652d560)
    check_storage_words(targets, 'MAIN', name, 0x70, 0x3c018014, 0x00300821, 0x8c22d560,
                        0, 0x10400004, 0x00002021, 0x00002821, 0x0c03a711, 0x02403021,
                        0x26520014, 0x26310014, 0x26730001, 0x2a620002, 0x1440ffee, 0x26100014)
    check_storage_words(targets, 'MAIN', 'GsClearOt', 0x10, 0xacc40008, 0x8cc40000, 0x8cc20004,
                        0x24030004, 0xacc5000c, 0x8cc50000, 0x00831804, 0x00431021,
                        0x2442fffc, 0xacc20010)
    yield 0x8013d560, 2 * 20, ('MAIN', name, 0x54, 'gOtbl')


def npc_slot_storage(targets):
    """Successful slot searches feed the same indexed records as NPCAllocSlot."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # NPCInit marks six entries free. NPCListAdd passes the selected index
    # to NPCInitSlot. The -1 fallback on exhaustion establishes no storage.
    check('NPCInit', 0, 0x00001821, 0x2405ffff, 0x3c048013, 0x2484f120, 0xac850000)
    check('NPCInit', 0x20, 0x24630001, 0x28620006, 0x1440fff9, 0x24840004)
    check('NPCListAdd', 0xc, 0x00001821, 0x3c068013, 0x24c6f120, 0x8cc20000, 0,
          0x04410003, 0, 0x08019653, 0x00602821, 0x24630001, 0x28620006, 0x1440fff7,
          0x24c60004, 0x84830002, 0x00051080, 0x3c018013, 0x00220821, 0xac23f120,
          0x0c01953d, 0)
    name = 'NPCInitSlot'
    check(name, 8, 0x00808821, 0xafb20070, 0x00a09021, 0x001228c0, 0x00b22823, 0x00052880,
          0x00b22823, 0x000528c0, 0x3c028012, 0x2442cf28, 0x00a22821, 0x24060002)
    check(name, 0x44, 0x24070002, 0x0c00c9e1, 0xa052004d)
    check('NPCAllocSlot', 0x6c, 0x000710c0, 0x00471023, 0x00021080, 0x00471023, 0x000210c0,
          0x3c038012, 0x2463cf28, 0x00431021, 0xad020014)
    yield 0x8011cf28, 6 * target_record_size(targets), ('MAIN', name, 0x2c, 'SfNpcTargetSlots')

    # Both routines use a 424-byte stride. MovementGobjInit consumes
    # gobj+12 or allocates 424 bytes, then clears its last word.
    check('NPCAllocSlot', 0x90, 0x00071040, 0x00471021, 0x00021080, 0x00471021, 0x00021080,
          0x00471021, 0x000210c0, 0x3c038012, 0x2463d438, 0x00431021, 0xad02000c)
    check(name, 0x50, 0x02202021, 0x00002821, 0x24020001, 0x00003021, 0x00003821,
          0x00128040, 0x8e230014, 0x02128021, 0xa4620002, 0x8e220014, 0x00108080)
    check(name, 0x84, 0x3c038012, 0x2463d438, 0xac4000b8, 0x02121021, 0x00021080,
          0x00521021, 0x000210c0, 0x00431021, 0xae22000c, 0x0c012221, 0xafa00010)
    check('MovementGobjInit', 0x38, 0x8e22000c, 0, 0x14400007, 0x2630000c,
          0x0c037905, 0x240401a8, 0x14400003, 0xae22000c)
    check('MovementGobjInit', 0xe8, 0x8e020000, 0x326300ff, 0xac4001a4)
    # MovementGobjReset passes the same record to MovementBasicInfoReset,
    # whose position copy starts at offset zero.
    check('MovementGobjInit', 0x10c, 0x02202021)
    check('MovementGobjInit', 0x134, 0x0c01218a, 0)
    check('MovementGobjReset', 8, 0x00809821)
    check('MovementGobjReset', 0x24, 0x8e64000c, 0, 0x10800083, 0x00809021)
    check('MovementGobjReset', 0x14c, 0x02402021)
    check('MovementGobjReset', 0x158, 0x27a50010)
    check('MovementGobjReset', 0x16c, 0x0c0120ae, 0xafa30018)
    check('MovementBasicInfoReset', 0, 0x00a03821, 0x10e00011, 0x00803021, 0x8ce20000,
          0x8ce30004, 0x8ce40008, 0x8ce5000c, 0xacc20000)
    yield 0x8011d438, 6 * 424, ('MAIN', name, 0x88, 'SfNpcMoveSlots')

    # The path pointer is installed before MovementGobjInitCAS, which
    # allocates 344 bytes when absent. Witness just the first word per slot.
    check(name, 0xb0, 0x02202021)
    check(name, 0xc4, 0x02128023, 0x00108080, 0x02128023, 0x001080c0, 0x3c028012,
          0x2442de28, 0x02028021, 0x8e23000c, 0x24020333, 0xac700198, 0xafa20010,
          0xafa20014, 0x0c012890, 0xafa00018)
    check('MovementGobjInitCAS', 0x24, 0x8c91000c)
    check('MovementGobjInitCAS', 0x34, 0x8e220198, 0, 0x14400007, 0x26300198,
          0x0c037905, 0x24040158, 0x14400003, 0xae220198, 0x0801294f, 0x00001021,
          0x8e020000, 0, 0xac520000)
    for slot in range(6):
        yield 0x8011de28 + 344 * slot, 4, ('MAIN', name, 0xd8, 'SfNpcPathCtrlSlots')
    check(name, 0x130, 0x00121880, 0x240200a0, 0x3c018012, 0x00230821, 0xac22e638)
    yield 0x8011e638, 6 * 4, ('MAIN', name, 0x140, 'SfNpcSlotTimers')


def hmd_ot_storage(targets):
    # HMDInitOT sets length and org on 24 records at a 20-byte stride, then
    # GsClearOt writes offset, point and tag, so each whole record is touched.
    name = 'HMDInitOT'
    check_storage_words(targets, 'MAIN', name, 0x18, 0x3c118013, 0x2631ee58, 0xafb00010,
                        0x00008021, 0xafbf0020, 0x3c018013, 0x00300821, 0xac33ee58)
    check_storage_words(targets, 'MAIN', name, 0x48, 0x3c018013, 0x00300821, 0xac22ee5c,
                        0x0c03a711, 0x02203021, 0x26310014, 0x26520001, 0x2a420018,
                        0x1440fff0, 0x26100014)
    check_storage_words(targets, 'MAIN', 'GsClearOt', 0x10, 0xacc40008)
    check_storage_words(targets, 'MAIN', 'GsClearOt', 0x20, 0xacc5000c)
    check_storage_words(targets, 'MAIN', 'GsClearOt', 0x34, 0xacc20010)
    yield 0x8012ee58, 24 * 20, ('MAIN', name, 0x34, 'hmdOtbl')


def fade_storage(targets):
    name = 'EGSDisplaySortFade'
    check_storage_words(targets, 'MAIN', name, 0x64, 0x24040001, 0x00008821, 0x00009021,
                        0xa3800885, 0xa7930872, 0x24050002, 0x00003021, 0x00003821, 0x3c108012,
                        0x261023e8, 0x02508021, 0x2652000c, 0x00114100, 0x26310001, 0x3c028012,
                        0x244223c8, 0x01024021, 0x24020003, 0xa1020003, 0x24020060, 0xa1020007,
                        0x91030007, 0x2402ff30, 0xa5020008, 0x2402ff78, 0xa502000a, 0x240201a0,
                        0xa502000c, 0x24020110, 0xa502000e, 0x34630002, 0x0c039fc5, 0xa1030007,
                        0x02002021, 0x00002821, 0x24060001, 0x3047ffff, 0x0c0397b5, 0xafa00010,
                        0x2a220002, 0x1440ffdc, 0x24040001)
    check_storage_words(targets, 'MAIN', 'SetDrawMode', 8, 0x00808021, 0x00a02021, 0x24020002,
                        0x00c02821, 0xafb10014, 0x8fb10030, 0x30e6ffff, 0xafbf0018, 0x0c0398e4,
                        0xa2020003, 0xae020004, 0x0c03993f, 0x02202021, 0xae020008)
    # Both packet tags are read and rewritten when spliced into the ordering table.
    check_storage_words(targets, 'MAIN', name, 0x1c8, 0x8e830000, 0x3c05ff00, 0xa2820004,
                        0xa2820005, 0xa2820006, 0x8ea20000, 0x00651824, 0x00441024, 0x00621825,
                        0xae830000, 0x8ea20000, 0x02841824, 0x00451024, 0x00431025, 0xaea20000,
                        0x8ec30000, 0x00441024, 0x00651824, 0x00621825, 0xaec30000)
    yield 0x801223c8, 2 * 16, ('MAIN', name, 0xac, 'SfFadeTiles')
    yield 0x801223e8, 2 * 12, ('MAIN', name, 0xf8, 'SfFadeModes')


def sequence_storage(targets):
    # Two sequence tables, each with sixteen 176-byte tracks. The last store
    # reaches the end of the stride; this is not the SDK's table of pointers.
    check_storage_words(targets, 'MAIN', 'SetupSound', 0x14, 0x3c048013, 0x24842be0, 0x24050002,
                        0xaf90079c, 0x0c03dd81, 0x24060010)
    name = 'SsSetTableSize'
    check_storage_words(targets, 'MAIN', name, 0, 0x00a04821, 0x3c018014, 0xa425c188, 0x00052c00,
                        0x00052c03, 0x3c018014, 0xa426c5aa, 0x18a00012, 0x00003821, 0x00061400,
                        0x00024403, 0x3c068014, 0x24c6b8c8, 0x00001821, 0x00031040, 0x00431021,
                        0x00021080, 0x00431023, 0x00021100, 0x00821021, 0xacc20000, 0x24c60004,
                        0x24e70001, 0x00e5102a, 0x1440fff5, 0x00681821)
    check_storage_words(targets, 'MAIN', name, 0xc4, 0x3c098014, 0x2529b8c8, 0x3c028014, 0x8442c5aa,
                        0, 0x18400047, 0x00003021, 0x01202821, 0x00002021)
    check_storage_words(targets, 'MAIN', name, 0x168, 0x8ca20000, 0, 0x00821021, 0xac4000ac)
    check_storage_words(targets, 'MAIN', name, 0x1cc, 0x24c60001, 0x00821021, 0xa448005c,
                        0x8ca30000, 0x3c028014, 0x8442c5aa, 0x00831821, 0x248400b0, 0x00c2102a,
                        0x1440ffbd, 0xa468005e, 0x3c028014, 0x8442c188, 0x24e70001, 0x00e2102a,
                        0x1440ffb0, 0x25290004)
    yield 0x80132be0, 2 * 16 * 176, ('MAIN', 'SetupSound', 0x24, 'SfData_80132BE0')


def animated_texture_storage(targets):
    # Only the first slot's coordinates follow from the initial head and counter.
    check_storage_words(targets, 'MAIN', 'D_801165E0', 0, 0)
    check_storage_words(targets, 'MAIN', 'D_801165E4', 0, 0)
    name = 'EGSTextureCreateAnimated'
    check_storage_words(targets, 'MAIN', name, 0x60, 0x8f910978, 0, 0x1220003a, 0)
    check_storage_words(targets, 'MAIN', name, 0x154, 0x9784097c, 0, 0x00041400, 0x00021403,
                        0x00021840, 0x00621821, 0x00031880, 0x3c028012, 0x24422830, 0x24840001,
                        0xa784097c, 0x00042400, 0x00042403, 0x28840032, 0x14800007, 0x00628021)
    check_storage_words(targets, 'MAIN', name, 0x1ac, 0x1200000b, 0x00001021, 0x96420000,
                        0, 0xa6020000, 0x96420002, 0xa2000004, 0xae000008, 0xaf900978, 0xa6020002)
    yield 0x80122830, 4, ('MAIN', name, 0x1bc, 'SfData_80122830')


def pad_packet_storage(targets):
    """Two direct input buffers, each with a header and four eight-byte packets."""
    poll = 'EGSDeviceControllerPoll'
    decode = 'EGSDeviceControllerDecodePacket'
    check_storage_words(targets, 'MAIN', 'EGSDeviceControllerInit', 0x10,
                        0x3c048012, 0x24842658, 0x0c040555, 0x24850022)
    check_storage_words(targets, 'MAIN', poll, 8, 0x00008021, 0xafb20018, 0x241200b4, 0xafb40020,
                        0x3c148012, 0x26942478, 0xafb3001c, 0x00009821, 0xafbe0030, 0x3c1e8012, 0x27de265a,
                        0xafb7002c, 0x27d70018, 0xafb60028, 0x269600b4, 0xafb50024, 0x03c0a821, 0xafb10014, 0x00008821)
    check_storage_words(targets, 'MAIN', poll, 0x58, 0x3c018012, 0x00310821, 0x90232659, 0x24020080,
                        0x1462001a, 0x02802021, 0x02a02821, 0x0c035ebb, 0x02003021)
    for offset, device, packet in ((0x7c, 60, 8), (0x9c, 120, 16)):
        check_storage_words(targets, 'MAIN', poll, offset, 0x3c078012, 0x24e72478, 0x24e40000 | device,
                            0x02642021, 0x27c50000 | packet, 0x02252821, 0x0c035ebb, 0x02003021)
    check_storage_words(targets, 'MAIN', poll, 0xbc, 0x02c02021, 0x02e02821, 0x0c035ebb, 0x02003021,
                        0x08036123, 0x265200f0, 0x3c058012, 0x24a52658, 0x02252821, 0x0c035ebb, 0x02003021)
    for slot in range(3):
        check_storage_words(targets, 'MAIN', poll, 0xe8 + slot * 12, 0x3c018012, 0x00320821, 0xa0202401 + slot * 60)
    check_storage_words(targets, 'MAIN', poll, 0x10c, 0x265200f0, 0x269400f0, 0x267300f0, 0x26f70022,
                        0x26d600f0, 0x26b50022, 0x26100001, 0x2a020002, 0x1440ffca, 0x26310022)
    check_storage_words(targets, 'MAIN', decode, 8, 0x00808021)
    check_storage_words(targets, 'MAIN', decode, 0x18, 0x90a40000, 0x240200ff, 0x308300ff, 0x14620006,
                        0x00c09021, 0x240200ff, 0xa2020000, 0xa2000001, 0x080360d8, 0xa6000004,
                        0xa2040000, 0x90a20001, 0xa2000002, 0x00021102, 0xa2020001, 0x90a20002, 0x90a30003)
    for i in range(4):
        check_storage_words(targets, 'MAIN', decode, 0x68 + 12 * i, 0x90a20004 + i)
    yield 0x80122658, 2 * 34, ('MAIN', poll, 0xd8, 'SfData_80122658')
    for slot in range(8):
        yield 0x80122479 + slot * 60, 1, ('MAIN', decode, 0x50, 'SfData_80122478+1')


def pad_clear_destinations(code, offset, addend):
    """The three stores index s2 = 180 + port * 240 on the direct-pad path."""
    if (offset not in (0xf0, 0xfc, 0x108) or addend != -119 + (offset - 0xf0) * 5
            or struct.unpack_from('<I', code, 0x10) != (0x241200b4,)
            or struct.unpack_from('<II', code, 0xcc) != (0x08000044, 0x265200f0)
            or struct.unpack_from('<III', code, offset - 8) != (0x3c010000, 0x00320821, 0xa0200000 | (addend & 0xffff))
            or struct.unpack_from('<I', code, 0x10c) != (0x265200f0,)
            or struct.unpack_from('<4I', code, 0x124) != (0x26100001, 0x2a020002, 0x1440ffca, 0x26310022)):
        raise ValueError('Unexpected direct-pad store')
    return 180 + addend, 420 + addend


def draw_area_storage(targets):
    """The first camera uses one three-word drawing-area command per buffer."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    # Camera numbering begins at zero. The display indices start at 0
    # and 1 and exchange values at the end of the sort.
    check('EGSDisplayInit', 0x64, 0xa78007e4)
    check('EGSCameraCreate', 0x1c, 0x978307e4)
    check('EGSCameraCreate', 0x4c, 0x24620001, 0x00608021, 0xa78207e4, 0x00101400, 0x00022c03,
          0x00051100, 0x00451023, 0x00021080, 0x00451021, 0x00021080, 0x3c038013, 0x2463d698, 0x00438821)
    check('EGSCameraCreate', 0xa8, 0xa2300009)
    check('D_8011645C', 0, 0)
    check('D_80116460', 0, 1)
    check('EGSDisplaySort', 0xbe8, 0x978207f8, 0x978307f6, 0x93ab0090, 0xa78207f6, 0xa78307f8)
    name = 'EGSDisplayDraw'
    check(name, 0x150, 0x3c028013, 0x2442d698, 0x02828821, 0x92220009, 0x978407f6, 0x00021040, 0x00822021)
    check(name, 0x230, 0x30420001, 0x1040007d, 0x00041400, 0x00021403, 0x00028040, 0x02028021,
          0x00108080, 0x3c028012, 0x24422400, 0x02028021, 0x8e25000c, 0x0c039771, 0x02002021,
          0x02002821, 0x8e420000, 0x24040004, 0x00442004, 0x8e420004, 0x2484fffc, 0x0c039fd5, 0x00442021)
    check('SetDrawArea', 8, 0x00808821)
    check('SetDrawArea', 0x14, 0x24020002, 0xafbf0018, 0xa2220003)
    check('SetDrawArea', 0x30, 0xae220004)
    check('SetDrawArea', 0x68, 0xae220008)
    check('AddPrim', 0xc, 0x8ca30000, 0x8c820000, 0x00671824, 0x00461024, 0x00621825, 0xaca30000)
    yield 0x80122400, 2 * 12, ('MAIN', name, 0x250, 'SfData_80122400')


def controller_storage(targets):
    name = 'EGSDeviceControllerGetStatus'
    check_storage_words(targets, 'MAIN', name, 4, 0x2c820008, 0x14400009, 0xafbf0010)
    check_storage_words(targets, 'MAIN', name, 0x30, 0x00041100, 0x00441023, 0x00021080,
                        0x3c018012, 0x00220821, 0x90232478, 0x00001021, 0xa0a30000)
    check_storage_words(targets, 'MAIN', 'EGSDeviceControllerRead', 4, 0x2ca20008, 0x14400009, 0xafbf0010)
    check_storage_words(targets, 'MAIN', 'EGSDeviceControllerRead', 0x30, 0x00051100, 0x00451023,
                        0x00021080, 0x3c038012, 0x24632478, 0x00431021, 0xac820000)
    for port in range(8):
        yield 0x80122478 + port * 60, 1, ('MAIN', name, 0x44, 'gControllerInfo')


def continue_storage(targets):
    """The save and restore loops share generator, alive-bit, object and weapon arrays."""
    name = 'iSaveCreateContinue'

    def check(off, *words):
        check_storage_words(targets, 'MAIN', name, off, *words)

    check_storage_words(targets, 'MAIN', 'SaveCreateContinue', 8,
                        0x3c048009, 0x24842834, 0x24050002, 0x0c0322a7, 0x3c06e0c0)
    # The two assertions limit object and generator counts to 640 and 100.
    check(0x60, 0x3c028011, 0x8c426a5c, 0, 0x28420280, 0x14400006)
    check(0x8c, 0x3c028011, 0x8c426a54, 0, 0x28420064, 0x14400006)
    check(0x430, 0x3c058011, 0x8ca56a54, 0, 0x18a0000d, 0x00008821, 0x3c048012, 0x24841978,
          0x3c038011, 0x8c636adc, 0, 0x94620000, 0x24630010, 0x26310001, 0xa4820000, 0x0225102a,
          0x1440fff9, 0x24840002)
    restore = 'SaveRestoreContinue'
    check_storage_words(targets, 'MAIN', restore, 0x244, 0x3c038012, 0x24631978, 0x94620000, 0x24630002,
                        0x26100001, 0xa4820000, 0x0205102a, 0x1440fffa, 0x24840010)
    # The first halfword has its own direct witness. Preserve that provider.
    yield 0x8012197a, 99 * 2, ('MAIN', name, 0x448, 'SfContinueData')

    # s4 is the first object record. The 640 bits start 80 bytes before it.
    check(0x270, 0x3c148012, 0x26941a90)
    check(0x2dc, 0x2686ffb0)
    check(0x2f8, 0x00051943, 0x30a5001f, 0x24040001, 0x00031880, 0x00661821, 0x8c620000,
          0x00a42004, 0x00441025, 0x08024ae6, 0xac620000)
    check_storage_words(targets, 'MAIN', restore, 0x12c, 0x3c058012, 0x24a51a40)
    check_storage_words(targets, 'MAIN', restore, 0x150, 0x00041143, 0x3084001f, 0x24030001, 0x00021080)
    yield 0x80121a40, 20 * 4, ('MAIN', restore, 0x130, 'SfContinueData')

    # Message 41 receives the two data fields of a bounded eight-byte record.
    check(0x280, 0x00151400, 0x00021403, 0x000220c0, 0x3c038011, 0x8c635ccc, 0x28420082,
          0x02631821, 0x8c700034, 0x14400007, 0x00949021)
    check(0x364, 0x24040029, 0x24050005, 0x3406fffe, 0x02203821, 0x26420004, 0xafa20010,
          0x26420002, 0xafa20014, 0xafa00018, 0x0c0054d9, 0xafa0001c)
    check(0x3cc, 0x3c028011, 0x8c426a5c, 0x26310001, 0x0222102a, 0x1440ffa8, 0x2673004c)
    check(0x400, 0x3c028012, 0x24421a90, 0x00621821, 0x84620000, 0, 0x10440006, 0, 0xa4640000,
          0x26310001, 0x2a220082, 0x1440fff8, 0x24630008)
    yield 0x80121a90, 130 * 8, ('MAIN', name, 0x274, 'SfContinueData')

    # The weapon loop takes 30 eight-byte records. The next saved word
    # at +0xf0 is independently loaded by SaveRestoreContinue.
    check(0x474, 0x3c108012, 0x26101ea0, 0x0c011e34, 0x02002021, 0x00008821, 0x261000f0)
    check_storage_words(targets, 'MAIN', 'WeaponGetSaveInfo', 8, 0x00809021)
    check_storage_words(targets, 'MAIN', 'WeaponGetSaveInfo', 0x88, 0x02402021)
    check_storage_words(targets, 'MAIN', 'WeaponGetSaveInfo', 0xf0, 0xa4830006, 0xa4800006, 0x24840008,
                        0x24a50024, 0x25080004, 0x26310001, 0x2a22001e, 0x1440ffe5)
    check_storage_words(targets, 'MAIN', restore, 0x274, 0x3c038012, 0x24631f90, 0x8c620000)
    yield 0x80121ea0, 30 * 8, ('MAIN', name, 0x478, 'SfContinueData')


def save_header_storage(targets):
    name = 'SaveBuildMemoryCardBlock'
    check_storage_words(targets, 'MAIN', name, 0x14, 0x00003021, 0x3c038011, 0x2463baf4,
                        0xafbf001c, 0xafb20018, 0x8c620000, 0x3c018012, 0x00260821, 0xa02217c3,
                        0x24c60001, 0x28c20008, 0x1440fff9, 0x24630004)
    yield 0x801217c3, 8, ('MAIN', name, 0x34, 'SfSaveBlockView')


def contact_message_storage(targets):
    """The longest mapped button and contact name determine the formatted span."""
    name = 'StringContactMeiXingMsg'
    check_storage_words(targets, 'MAIN', name, 8, 0x24050001, 0x00001821, 0x3c048011, 0x2484baf4,
                        0x8c820000, 0, 0x10450013, 0x00033080, 0x24630001, 0x2c620009, 0x1440fff9, 0x24840004)
    check_storage_words(targets, 'MAIN', name, 0x44, 0x8f850560, 0x2462fff6, 0x2c420002, 0x1440000c,
                        0x2462fff4, 0x2c420002, 0x14400009, 0, 0x8f8706bc, 0x08022f15, 0,
                        0x3c018011, 0x00260821, 0x8c26bb18, 0x08022f02, 0, 0x8f87055c,
                        0x3c048012, 0x248416d8, 0x0c03b249, 0, 0x3c048012, 0x248416d8, 0x0c021741, 0x24050064)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x14, 0x0080a021)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x84c, 0x02921021, 0xa0400000)
    check_storage_words(targets, 'MAIN', 'D_801161C8', 0, 0x800128c0)
    check_storage_words(targets, 'MAIN', 'D_801161C4', 0, 0x800128b4)
    check_storage_words(targets, 'MAIN', 'gMeiXingMsg', 0, 0x80012c70)
    buttons = range(0x80115ed8, 0x80115eb4, -4)
    check_storage_words(targets, 'MAIN', 'D_8010BB18', 0, *buttons)
    if (not targets['MAIN', 'D_800128C0'].startswith(b'Press %s to Contact %s\0')
            or any(targets['MAIN', f'D_{addr:08X}'].find(b'\0') != 9 for addr in (0x800128b4, 0x80012c70))
            or max(targets['MAIN', f'D_{addr:08X}'].index(b'\0') for addr in buttons) != 3):
        raise ValueError('Unexpected contact message format or length')
    yield 0x801216d8, 6 + 3 + 12 + 9 + 1, ('MAIN', name, 0x90, 'SfData_801216D8')


def message_storage(targets):
    """Only the longest witnessed %s%s result, not the gap to the next array."""
    name = 'UseMsgGetItemText'
    check_storage_words(targets, 'MAIN', name, 0xc, 0x00041080, 0xafbf0014, 0xafb00010,
                        0x3c018011, 0x00220821, 0x8c26de20, 0x24020012, 0x14820009, 0x24020013)
    check_storage_words(targets, 'MAIN', name, 0x50, 0x14820011, 0x00c01021, 0x3c078011, 0x24e76140,
                        0x3c108012, 0x26101718, 0x24030001, 0x3c028011, 0x9042c60e, 0x8f8504fc,
                        0x10430003, 0, 0x3c078011, 0x24e76378, 0x0c03b249, 0x02002021, 0x02003021)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x14, 0x0080a021)
    check_storage_words(targets, 'MAIN', 'sprintf', 0x84c, 0x02921021, 0xa0400000)
    check_storage_words(targets, 'MAIN', 'D_80116164', 0, 0x8011615c)
    check_storage_words(targets, 'MAIN', 'D_8010DE68', 4, 0x80012aac)
    if (not targets['MAIN', 'D_8011615C'].startswith(b'%s%s\0')
            or not targets['MAIN', 'D_80116378'].startswith(b's\0')
            or not targets['MAIN', 'D_80116140'].startswith(b'\0')
            or targets['MAIN', 'D_80012AAC'].find(b'\0') != 11):
        raise ValueError('Unexpected item message format or length')
    yield 0x80121718, 11 + 1 + 1, ('MAIN', name, 0x88, 'SfData_80121718')


def request_storage(targets):
    """Resident queues and parallel arrays, using the retail element counts."""
    def check(name, offset, *words):
        check_storage_words(targets, 'MAIN', name, offset, *words)

    name = 'GameSysRequestMove'
    check(name, 0, 0x8782004a)
    check(name, 0x10, 0x2842001e, 0x14400007)
    check(name, 0x2c, 0x0c03770d)
    check(name, 0x34, 0x9782004a, 0, 0x24430001, 0x00021400, 0x00021383,
          0xa783004a, 0x3c018012, 0x00220821, 0xac308330)
    check('GameSysClearMoveRequests', 0x40, 0x3c098012, 0x25298330, 0x00081400, 0x00021383,
          0x00491021, 0x8c430000)
    yield 0x80118330, 30 * 4, ('MAIN', name, 0x54, 'SfMoveRequests')

    name = 'PickupInitData'
    check(name, 8, 0x00002021)
    check(name, 0x14, 0x00001821, 0x3c018012, 0x00230821, 0xa4261758, 0x3c018012, 0x00230821,
          0xa425175c, 0x3c018012, 0x00230821, 0xa425175a, 0x24840001, 0x28820002, 0x1440fff4, 0x24630006)
    yield 0x80121758, 2 * 6, ('MAIN', name, 0x20, 'SfHalf_80121758')
    check(name, 0x50, 0x00001821)
    for off, store in [(0x5c, 0xa4241738), (0x68, 0xa020173a), (0x74, 0xa020173b),
                       (0x80, 0xa420173c), (0x8c, 0xa420173e)]:
        check(name, off - 8, 0x3c018012, 0x00230821, store)
    check(name, 0x90, 0x24630008, 0x28620020, 0x1440ffee)
    yield 0x80121738, 4 * 8, ('MAIN', name, 0x5c, 'SfHalf_80121738')
    check(name, 0xa0, 0x00002021)
    check(name, 0xb0, 0x3c038012, 0x24631764)
    check(name, 0xcc, 0xa4650000, 0x3c018012, 0x00240821, 0xa020179c, 0x24840001,
          0x2882001b, 0x1440fff9, 0x24630002)
    yield 0x80121764, 27 * 2, ('MAIN', name, 0xcc, 'pickup halfwords')
    yield 0x8012179c, 27, ('MAIN', name, 0xd8, 'pickup bytes')

    # The same 30 indices select two word arrays and a 36-byte frame.
    name = 'WeaponUpdate'
    check(name, 8, 0x0000a021)
    check(name, 0x10, 0x3c118013, 0x2631b828)
    check(name, 0x1c, 0x00009821, 0xafb20038, 0x00009021)
    check(name, 0x30, 0x8e230000, 0x3c018012, 0x00330821, 0x8c307ce8)
    check(name, 0x84, 0x3c028012, 0x2442c97c)
    check(name, 0x94, 0x02421021, 0xae02000c)
    check(name, 0x1b8, 0x26310004, 0x26730004, 0x26940001, 0x2a82001e, 0x1440ff99, 0x26520024)
    check('WeaponRestoreSaveInfo', 8, 0x0000a021, 0xafb3003c, 0x3c138013, 0x2673b828)
    check('WeaponRestoreSaveInfo', 0x24, 0x0000a821)
    check('WeaponRestoreSaveInfo', 0x50, 0x3c038012, 0x2463c97c, 0x86220000, 0x02a31821, 0xac620014)
    check('WeaponRestoreSaveInfo', 0x78, 0xac62001c)
    check('WeaponRestoreSaveInfo', 0x1c8, 0x2a82001e, 0x1440ff99, 0x26b50024)
    yield 0x8012b828, 30 * 4, ('MAIN', name, 0x30, 'SfWeaponPickupList')
    yield 0x80127ce8, 30 * 4, ('MAIN', name, 0x3c, 'SfWeaponPickupInfo')
    yield 0x8011c97c, 30 * 36, ('MAIN', name, 0x94, 'SfWeaponPickupFrames')

    name = 'ParticleNPCFireMove'
    check(name, 0x54, 0x3c058012, 0x24a5ce38)
    check(name, 0x68, 0xaca20000, 0xaca30004, 0xaca40008, 0x8e22000c, 0, 0xaca2000c)
    yield 0x8011ce38, 16, ('MAIN', name, 0x68, 'SfFireLightPos')


def player_storage(targets):
    """INIT fills resident buffers; no INIT text is imported into MAIN."""
    def check(bank, name, offset, *expected):
        check_storage_words(targets, bank, name, offset, *expected)

    # Three lists point at consecutive 144-byte hit records. Detector motion
    # follows the list at +368 and writes the vector at +88 in each record.
    name = 'InitPlayerCollision'
    check('INIT', name, 0x10, 0x00004821, 0x3c088013, 0x25080038, 0x3c078013, 0x24e75378,
          0x3c068013, 0x24c6fff8, 0x3c058013, 0x24a54b08, 0x3c048013, 0x2484ffb8, 0x3c038013, 0x24634298)
    check('INIT', name, 0x6c, 0xac830000, 0xacc50000, 0xad070000, 0x25080004, 0x24e70090,
          0x24c60004, 0x24a50090, 0x24840004, 0x25290001, 0x2922000f, 0x1440fff5, 0x24630090)
    check('MAIN', 'CollisionDetectorInitParams', 0x17c, 0x8e230038, 0x24020001, 0xae000174, 0xae030170)
    check('MAIN', 'CollisionGobjUpdatePushMotion', 0x80, 0x8e070170, 0x0c01cd39, 0x02003021)
    check('MAIN', 'CollisionPhysicsGobj_DetectorMotion', 0x50, 0x00e0b021)
    check('MAIN', 'CollisionPhysicsGobj_DetectorMotion', 0x284, 0x02c03821, 0x8ce20000)
    check('MAIN', 'CollisionPhysicsGobj_DetectorMotion', 0x29c, 0xac430058, 0xac44005c, 0xac450060, 0xac460064)
    for i in range(3):
        yield 0x8012ffb8 + 64 * i, 15 * 4, ('INIT', name, 0x6c + i * 4, 'hit list')
        yield 0x80134298 + 2160 * i, 15 * 144, ('INIT', name, 0x6c + i * 4, 'hit records')

    name = 'PlayerInit'
    check('INIT', name, 0xf4, 0x3c108013, 0x26105d88, 0x0c033582, 0x02002021)
    check('INIT', name, 0x118, 0x0c033587, 0x02002021, 0x02002021)
    check('INIT', name, 0x12c, 0x0c033589)
    check('MAIN', 'EGSDisplayPointSourceInit', 0, 0xac800000, 0xac800008, 0xac80000c, 0x03e00008, 0xa4800016)
    check('MAIN', 'EGSDisplayPointSourceFrame', 4, 0xac850004)
    check('MAIN', 'EGSDisplayPointSourceParams', 0, 0xa4850016, 0x03e00008, 0xac86000c)
    yield 0x80135d88, 16, ('INIT', name, 0xfc, 'point light')
    yield 0x80135d9e, 2, ('INIT', name, 0x12c, 'point light range')
    check('INIT', name, 0x78, 0x0000a021)
    check('INIT', name, 0x1f0, 0x00149080)
    check('INIT', name, 0x218, 0x3c108011, 0x26106a80, 0x02508021, 0x0c036d56, 0x02002021)
    check('INIT', name, 0x248, 0x8e050000)
    check('INIT', name, 0x2e4, 0x26940001)
    check('INIT', name, 0x31c, 0x2a820002, 0x1440ffaf)
    check('MAIN', 'EGSFrameCreate', 8, 0x00808021)
    check('MAIN', 'EGSFrameCreate', 0x20, 0xae060000)
    yield 0x80116a80, 8, ('INIT', name, 0x224, 'frame pointers')

    # LevelLoadHMD passes &out[base+i] for each non-null file.
    name = 'LoadPlayerAnimations'
    check('INIT', name, 0x10, 0x3c048011, 0x2484aa64, 0x3c058012, 0x24a57dc0, 0x08054e8e, 0x00003021)
    check('INIT', name, 0x28, 0x00002821, 0x3c078013, 0x24e70c88, 0x3c068011, 0x24c6acc0,
          0x3c048014, 0x2484c6b0, 0x84e30000, 0x00051080, 0x00031940, 0x00661821, 0x00431021,
          0x8c420000, 0, 0x14400003, 0, 0x08054e85, 0xac800000, 0xac820000, 0x24a50001,
          0x28a20008, 0x1440fff1, 0x24840004, 0x3c048014, 0x2484c6b0, 0x3c058012, 0x24a57dc0,
          0x24060096, 0x0c005c6a, 0)
    files = struct.unpack('<151I', targets['MAIN', 'sf_ianim_gabe_files_8010AA64'])
    rows = list(struct.iter_unpack('<8I', targets['MAIN', 'sf_ianim_addl_files_8010ACC0']))
    if not all(files[:-1]) or files[-1] or len(rows) != 21 or not all(rows[13]):
        raise ValueError('Unexpected animation file list')
    check('MAIN', 'LevelLoadHMD', 8, 0x00a0a021)
    check('MAIN', 'LevelLoadHMD', 0x10, 0x00c09821)
    check('MAIN', 'LevelLoadHMD', 0x38, 0x8c820000, 0, 0x1040000d, 0x00008821)
    check('MAIN', 'LevelLoadHMD', 0x50, 0x26100004, 0x02713021, 0x00063080, 0x02402021,
          0x0c037f59, 0x02863021, 0x8e020000, 0, 0x1440fff6, 0x26310001)
    check('MAIN', 'EGSHogGetBlockByName', 0x18, 0x00c0a021)
    check('MAIN', 'EGSHogGetBlockByName', 0x120, 0xae830000)
    # Level 13 fills all eight slots. The next loop test in LevelLoadHMD
    # reads the following word too, without a ninth copy from the level row.
    yield 0x80127dc0, (150 + 8) * 4, ('INIT', name, 0x90, 'animation outputs')
    yield 0x8013c6b0, 8 * 4, ('INIT', name, 0x70, 'level animation filenames')
    yield 0x8013c6d0, 4, ('MAIN', 'LevelLoadHMD', 0x68, 'next filename test')


def camera_word(targets, gp):
    """The initialized gCamera pointer is dereferenced as a word after the load delay."""
    name = 'GameCameraSetModeSnapToWall'
    load, delay, access = struct.unpack_from('<III', targets['MAIN', name], 0x68)
    addr, = struct.unpack_from('<I', targets['MAIN', 'gCamera'])
    if (load >> 16 != 0x8f83 or gp + signed_low(load) != 0x80115d84 or delay or access != 0x8c620000
            or addr % 4 or not BSS_START <= addr <= BSS_END - 4):
        raise ValueError('Unexpected camera pointer witness')
    return addr, ('MAIN', name, 0x70, 'gCamera')


def midi_storage(unit, targets):
    """Marker cases 12..15 select four macros; four runs of eight select MIDI registers."""
    raw = targets['MAIN', unit.name]
    table = targets['MAIN', unit.name, 'table']
    if (struct.unpack_from('<I', raw, 0x880)[0] != 0x2c620080
            or struct.unpack_from('<I', raw, 0xa50)[0] != 0x2463fff4
            or struct.unpack_from('<III', raw, 0xa54) != (0x00031080, 0x00431021, 0x00021080)):
        raise ValueError('Unexpected MIDI dispatch layout')
    for case, count, dest in [(12, 4, 0xa28), (16, 8, 0xaec), (24, 8, 0xc08),
                              (104, 8, 0x106c), (112, 8, 0x10c4)]:
        if struct.unpack_from(f'<{count}I', table, 64 + 4 * case) != (unit.start + dest,) * count:
            raise ValueError('Unexpected MIDI switch targets')
    for name, hi, delta, size in [('SfData_80134238', 0xa60, 0, 80), ('SfByte_80116868', 0xb4c, -16, 8)]:
        high, index, low = struct.unpack_from('<III', raw, hi)
        base = address_pair(high, low) - delta
        if (high >> 16 != 0x3c01 or index not in (0x00220821, 0x00300821)
                or base != unit.bindings[name] or not BSS_START <= base <= BSS_END - size):
            raise ValueError('Unexpected MIDI storage: ' + name)
        yield base, size, ('MAIN', unit.name, hi + 8, name)


def cd_result(units, targets):
    """Follow CheckStreamRequests' second argument through CdSync to its eight-byte copy."""
    code = {u.name: u for u in units if u.bank == 'MAIN' and u.code}
    high, low, call = struct.unpack_from('<III', targets['MAIN', 'CheckStreamRequests'], 0x33c)
    wrapper, = struct.unpack_from('<I', targets['MAIN', 'CdSync'], 8)
    sync = targets['MAIN', 'CD_sync']
    base = address_pair(high, low)
    if (high >> 16 != 0x3c05 or low >> 16 != 0x24a5
            or base != code['CheckStreamRequests'].bindings['cdResult'] or not BSS_START <= base <= BSS_END - 8
            or call != 0x0c000000 | ((code['CdSync'].start >> 2) & 0x3ffffff)
            or wrapper != 0x0c000000 | ((code['CD_sync'].start >> 2) & 0x3ffffff)
            or struct.unpack_from('<I', sync, 0x10)[0] != 0x00a0b821
            or struct.unpack_from('<I', sync, 0x210)[0] != 0x02e02821
            or struct.unpack_from('<8I', sync, 0x220) !=
            (0x24030007, 0x2407ffff, 0x90820000, 0x24840001, 0x2463ffff, 0xa0a20000, 0x1467fffb, 0x24a50001)):
        raise ValueError('Unexpected CD result copy')
    return base, ('MAIN', 'CD_sync', 0x234, 'cdResult')


def xa_header(units, targets):
    """CdGetSector forwards the destination and 16-word block count to DMA channel 3."""
    code = {u.name: u for u in units if u.bank == 'MAIN' and u.code}
    high, low, dest, _, call, count = struct.unpack_from('<6I', targets['MAIN', 'SfXAReadyCallback'], 0x190)
    wrapper, = struct.unpack_from('<I', targets['MAIN', 'CdGetSector'], 8)
    transfer = targets['MAIN', 'CD_getsector']
    base = address_pair(high, low)
    if (high >> 16 != 0x3c10 or low >> 16 != 0x2610 or dest != 0x02002021 or count != 0x24050010
            or base != code['SfXAReadyCallback'].bindings['SfXASectorHeader_80122388']
            or not BSS_START <= base <= BSS_END - 64
            or call != 0x0c000000 | ((code['CdGetSector'].start >> 2) & 0x3ffffff)
            or wrapper != 0x0c000000 | ((code['CD_getsector'].start >> 2) & 0x3ffffff)
            or address_pair(*struct.unpack_from('<II', transfer, 0x5c)) != 0x80114fc0
            or address_pair(*struct.unpack_from('<II', transfer, 0x70)) != 0x80114fc4
            or struct.unpack_from('<II', transfer, 0x68) != (0xac440000, 0x3c020001)
            or struct.unpack_from('<II', transfer, 0x78) != (0x00a22825, 0xac650000)
            or struct.unpack_from('<II', targets['MAIN', 'D_80114FA0'], 32) != (0x1f8010b0, 0x1f8010b4)):
        raise ValueError('Unexpected XA sector transfer')
    return base, ('MAIN', 'SfXAReadyCallback', 0x1a0, 'SfXASectorHeader_80122388')


def add_storage(units, targets, folder, gp, sdk, scopes):
    # Merge overlapping views, not gaps. A witnessed field is not evidence for
    # the rest of its containing structure or for initialized data credit.
    check_cas_request_flags(targets)
    camera, witness = camera_word(targets, gp)
    result, copy = cd_result(units, targets)
    header, transfer = xa_header(units, targets)
    spans = {(camera, 4): witness, (result, 8): copy, (header, 64): transfer}
    bounds = {s['id']: s['storage_bounds'] for s in scopes}
    bank_spans = defaultdict(dict)
    for addr, size, proof in overlay_storage(targets, bounds):
        bank_spans[proof[0]].setdefault((addr, size), proof)
    for evidence in (startup_storage, player_storage, streaming_storage, level_storage, npc_generator_storage, cas_slot_storage,
                     sprite_storage, display_storage, image_slot_storage, image_packet_storage,
                     request_storage,
                     message_storage, contact_message_storage,
                     polygon_storage, file_animation_storage, indexed_fields, hip_motion_storage,
                     collision_box_storage, collision_info_storage, sector_collision_storage,
                     fake_face_storage, collision_parameters,
                     reverse_matrix_storage, stream_request_storage, camera_request_storage,
                     los_hit_storage, sorted_hit_storage, enter_camera_storage, npc_screen_storage, sniper_window_storage, list_storage, target_storage,
                     scrim_rectangles, interface_storage, hud_storage,
                     scope_storage, stall_name_storage, movie_request_storage, strip_storage,
                     controller_storage, pad_packet_storage,
                     draw_area_storage, save_header_storage, continue_storage, shadow_storage, hmd_ot_storage, fade_storage,
                     sequence_storage, animated_texture_storage, terrain_face_storage,
                     terrain_render_storage, render_light_storage,
                     exe_timer_storage, display_ot_storage, npc_slot_storage,
                     camera_backup_storage, camera_flag_storage, camera_fog_storage, electrocution_storage,
                     actor_face_storage, string_init_storage):
        for addr, size, proof in evidence(targets):
            spans[addr, size] = proof
    sdk_bindings = {}
    for name, addr, size, proof in sdk:
        if size is not None:
            if size <= 0 or not BSS_START <= addr <= BSS_END - size:
                raise ValueError('SDK COMMON outside startup clear: ' + name)
            spans[addr, size] = proof
        elif not any(not u.code and u.bank == 'MAIN' and u.start <= addr < u.start + u.size for u in units):
            continue
        if sdk_bindings.setdefault(name, addr) != addr:
            raise ValueError('Inconsistent SDK placements: ' + name)
    for unit in units:
        if unit.row.get('library'):
            if any(unit.bindings.get(n, a) != a for n, a in sdk_bindings.items()):
                raise ValueError('Conflicting SDK storage binding')
            unit.bindings = {**unit.bindings, **sdk_bindings}
        elif unit.code:
            if unit.bank == 'MAIN' and unit.name == 'SoundSeqCallback':
                for addr, size, proof in midi_storage(unit, targets):
                    spans.setdefault((addr, size), proof)
            raw = targets[unit.bank, unit.name]
            for addr, size, proof in observed_storage(unit, raw, gp, bounds.get(unit.bank)):
                owner = spans if addr < BSS_END else bank_spans[unit.bank]
                owner.setdefault((addr, size), proof)
    emit_storage(units, folder, 'MAIN', spans)
    for bank, fields in bank_spans.items():
        emit_storage(units, folder, bank, fields)


def emit_storage(units, folder, bank, spans):
    end = 0
    for (addr, size), proof in sorted(spans.items(), key=lambda pair: (pair[0][0], -pair[0][1])):
        if addr < end:
            if addr + size > end:
                raise ValueError('Partially overlapping storage evidence')
            continue
        end = addr + size
        name = f'__sf_bss_{addr:08x}' if bank == 'MAIN' else f'__sf_bss_{bank}_{addr:08x}'
        path = folder / f'{len(units)}.o'
        asm = f'.bss\n.globl {name}\n.type {name},@object\n{name}:\n.space {size}\n.size {name},.-{name}\n'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', path], input=asm.encode(), check=True)
        row = dict(name=name, address=addr, size=size, witness=proof)
        units.append(Unit(bank, row, path, False, {}, storage=True))


def share_data_bindings(group):
    """Symbol declarations belong to the translation unit, not its first label."""
    bindings = {}
    for unit in group:
        for name, addr in unit.bindings.items():
            if bindings.setdefault(name, addr) != addr:
                raise ValueError('Conflicting native data binding: ' + name)
    for unit in group:
        unit.bindings = bindings.copy()


EDGE_GROUP_LABELS = {'D_8010D0AC', 'D_8010D118', 'D_8010D17C'}


def edge_limits(unit, asm):
    """The five 108-byte groups cross compiler label boundaries."""
    # FriendlyGobjSelectGroupEdge +0xb0/+0xc4 uses signed SLT on dotMin
    # and dotMax at +12/+16. Groups 1..4 use [-INT_MAX, -2048].
    offsets = [0x8010d038 + row * 108 + 12 - unit.start for row in range(1, 5)]
    limits = {off: 0x80000001 for off in offsets if 0 <= off < unit.size}
    asm, count = re.subn(r'(?m)^\s*\.word\s+D_80000001$', '\t.word -2147483647', asm)
    if not limits or count != len(limits):
        raise ValueError('Unexpected friendly edge limits: ' + unit.name)
    unit.numeric = limits
    return asm


def callback_offsets(init, raw):
    """Recover each callback list base from CASAnimInit's own relocation pair."""
    elf = read_elf(init.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = defaultdict(list)
    for off, info in struct.iter_unpack('<II', rel):
        name = elf['symbols'][info >> 8]['name']
        if name.startswith('sf_cas_cb_'):
            refs[name].append((off, info & 255))
    if len(refs) != 30:
        raise ValueError('Unexpected number of CAS callback lists')
    for name, entries in refs.items():
        off = entries[0][0]
        high, low = struct.unpack_from('<II', text, off)
        value = address_pair(*struct.unpack_from('<II', raw, off))
        if (entries != [(off, 5), (off + 4, 6)] or high & 0xffe0ffff != 0x3c000000
                or low & 0xfc00ffff != 0x24000000 or (high >> 16 & 31) != (low >> 21 & 31)
                or init.bindings[name] != value or name != f'sf_cas_cb_{value:08X}'):
            raise ValueError('Unexpected CAS callback relocation: ' + name)
        yield value


def split_callback_lists(units, targets, folder):
    """Preserve all compiler pairs, separating only independently referenced lists."""
    table, = (u for u in units if u.bank == 'MAIN' and u.name == 'D_80103F94')
    init, = (u for u in units if u.bank == 'INIT' and u.name == 'CASAnimInit')
    raw = targets['MAIN', table.name]
    starts = sorted(callback_offsets(init, targets['INIT', init.name]))
    head, label, tail = table.path.read_text().partition(table.name + ':\n')
    lines = tail.splitlines(keepends=True)
    if (not label or not starts or starts[0] != table.start or len(raw) != table.size or table.size != 704
            or len(lines) < 176 or any(not re.fullmatch(r'\s*\.word\s+-?\w+\s*', line) for line in lines[:176])):
        raise ValueError('Unexpected CAS callback layout')
    pieces = [head, label]
    path = folder / 'cas-callbacks.s'
    for base, end in zip(starts, starts[1:] + [table.start + table.size]):
        begin = base - table.start
        segment = raw[begin:end - table.start]
        if (len(segment) < 16 or len(segment) != end - base or len(segment) % 8
                or segment[-8:] != struct.pack('<iI', -1, 0)):
            raise ValueError('Unexpected CAS callback boundary')
        for offset, (frame, callback) in enumerate(struct.iter_unpack('<iI', segment[:-8])):
            token = lines[begin // 4 + 2 * offset + 1].split()[1]
            if frame < 0 or not callback or table.bindings.get(token) != callback:
                raise ValueError('Unexpected CAS frame callback')
        if begin:
            name = f'sf_cas_cb_{base:08X}'
            pieces.append(f'\t.globl\t{name}\n{name}:\n')
            row = dict(table.row, name=name, address=base, size=len(segment), target_sha256=matching.sha(segment))
            units.append(Unit('MAIN', row, path, False, table.bindings.copy()))
            targets['MAIN', name] = segment
        pieces.extend(lines[begin // 4:(end - table.start) // 4])
    path.write_text(''.join(pieces + lines[176:]))
    first = raw[:starts[1] - table.start]
    table.path = path
    table.row = dict(table.row, size=len(first), target_sha256=matching.sha(first))
    targets['MAIN', table.name] = first


def split_mode_flags(units, targets, folder):
    """Separate the indexed HUD visibility bytes from seven animation callbacks."""
    owner, = (u for u in units if u.bank == 'MAIN' and u.name == 'D_80011B8C')
    share_data_bindings([u for u in units if not u.code and u.path == owner.path])
    raw = targets['MAIN', owner.name]
    check_storage_words(targets, 'MAIN', 'InterfaceAnimate', 0x20, 0x24110001, 0x3c108001, 0x26101b8c)
    check_storage_words(targets, 'MAIN', 'InterfaceAnimate', 0x48, 0x8e020000, 0, 0x0040f809, 0x26100004,
                        0x02429025, 0x26310001, 0x2a220008, 0x1440fff1)
    for off in (8, 0x364, 0x508):
        check_storage_words(targets, 'MAIN', 'InterfaceMetersUpdate', off, 0x3c018001, 0x00220821, 0x90221ba8)
    head, label, tail = owner.path.read_text().partition(owner.name + ':\n')
    body, boundary, rest = tail.partition('\t.globl\tD_80011BB0\n')
    words = body.splitlines(keepends=True)
    if (not label or not boundary or len(words) != 9 or owner.start != 0x80011b8c
            or owner.size != len(raw) or len(raw) != 36 or not set(raw[28:]) <= {0, 1}):
        raise ValueError('Unexpected HUD callback extent')
    for i, (value,) in enumerate(struct.iter_unpack('<I', raw)):
        op, token = words[i].split()
        if op != '.word' or (owner.bindings.get(token) if i < 7 else int(token)) != value:
            raise ValueError('Unexpected HUD callback or mode flags')
    path = folder / 'hud-modes.s'
    name = 'SfInterfaceModeShown'
    path.write_text(head + label + ''.join(words[:7]) + f'\t.globl\t{name}\n{name}:\n'
                    + ''.join(words[7:]) + boundary + rest)
    for u in units:
        if u.path == owner.path and u is not owner:
            u.path = path
    owner.path = path
    owner.row = dict(owner.row, size=28, target_sha256=matching.sha(raw[:28]))
    row = dict(owner.row, name=name, address=0x80011ba8, size=8, target_sha256=matching.sha(raw[28:]))
    units.append(Unit('MAIN', row, path, False, owner.bindings.copy()))
    targets['MAIN', owner.name] = raw[:28]
    targets['MAIN', name] = raw[28:]


def title_card_palette(raw):
    """Check the SC header, 16 grayscale colors, three icon frames and the reserved tail."""
    if (len(raw) != 0x280 or raw[:4] != b'SC\x13\x01' or any(raw[0x200:])
            or any(not any(raw[start:start + 128]) for start in (0x80, 0x100, 0x180))):
        raise ValueError('Unexpected TITLE save header')
    levels = (24, 21, 19, 17, 15, 13, 11, 9, 8, 7, 6, 5, 4, 3, 1)
    palette = tuple(v | v << 5 | v << 10 for v in levels) + (0x8000,)
    if struct.unpack_from('<16H', raw, 0x60) != palette:
        raise ValueError('Unexpected TITLE icon palette')
    # The last two colors are one aligned word that resembles a RAM address.
    return {0x7c: palette[14] | palette[15] << 16}


def split_title_header(units, targets, folder):
    """Keep the complete card write and the four mode tables in disjoint inputs."""
    owner, = (u for u in units if u.bank == 'TITLE' and u.name == 'mFileHeader')
    share_data_bindings([u for u in units if not u.code and u.path == owner.path])
    raw = targets['TITLE', owner.name]
    check_storage_words(targets, 'TITLE', 'TitleCreateCardFileConfirm', 0x48, 0x02002821,
                        0x3c068014, 0x24c669a4, 0x24020280, 0x00003821, 0x3c018015, 0xac20a818,
                        0x0c05009a, 0xafa20010)
    for name, off, load in (('TitleReadPad', 0xe0, 0x8c266c24), ('TitleBuildMenu', 0x284, 0x8c226c40),
                            ('TitleBuildMenu', 0x254, 0x8c226c5c), ('TitleExecute', 0x208, 0x8c226c78)):
        check_storage_words(targets, 'TITLE', name, off, 0x00021080, 0x3c018014, 0x00220821, load)
    check_storage_words(targets, 'TITLE', 'TitleExecute', 0x22c, 0x3c028015, 0x8c42a8b0, 0, 0x2c420007)
    head, label, tail = owner.path.read_text().partition('mFileHeader:\n')
    body, boundary, rest = tail.partition('\t.globl\tD_TITLE_80146C94\n')
    words = body.splitlines(keepends=True)
    if (not label or not boundary or owner.start != 0x801469a4 or owner.size != len(raw)
            or len(raw) != 0x280 + 4 * 28 or len(words) != len(raw) // 4):
        raise ValueError('Unexpected TITLE card and mode layout')
    for i, (value,) in enumerate(struct.iter_unpack('<I', raw)):
        op, token = words[i].split()
        actual = int(token) & 0xffffffff if i < 160 or token == '0' else owner.bindings.get(token)
        if op != '.word' or actual != value:
            raise ValueError('Unexpected TITLE mode entry or card word')
    path = folder / 'title-card.s'
    chunks = [head, label, *words[:160]]
    for index in range(4):
        off = 0x280 + index * 28
        address = owner.start + off
        name = f'D_TITLE_{address:08X}'
        chunks.extend([f'\t.globl\t{name}\n{name}:\n', *words[off // 4:off // 4 + 7]])
        data = raw[off:off + 28]
        row = dict(owner.row, name=name, address=address, size=28, target_sha256=matching.sha(data))
        units.append(Unit('TITLE', row, path, False, owner.bindings.copy()))
        targets['TITLE', name] = data
    path.write_text(''.join(chunks + [boundary, rest]))
    for u in units:
        if u.path == owner.path and u is not owner:
            u.path = path
    owner.path = path
    header = raw[:0x280]
    owner.numeric = title_card_palette(header)
    owner.row = dict(owner.row, size=len(header), target_sha256=matching.sha(header))
    targets['TITLE', owner.name] = header


def split_level_names(units, targets, folder):
    """Separate INIT's overlay names from the following mission-local briefing pointers."""
    owner, = (u for u in units if u.bank == 'INIT' and u.name == 'D_INIT_801545F4')
    raw = targets['INIT', owner.name]
    check_storage_words(targets, 'INIT', 'ENTEROverlay', 0x54, 0x3c118013, 0x26310c88, 0x86220000,
                        0, 0x00021880, 0x3c018015, 0x00230821, 0x8c224648)
    check_storage_words(targets, 'INIT', 'ENTEROverlay', 0x198, 0x86220000, 0, 0x00021080,
                        0x3c018015, 0x00220821, 0x8c2645f4)
    check_storage_words(targets, 'INIT', 'LevelLoadData', 0x68, 0x86220000, 0, 0x00021080,
                        0x3c018015, 0x00220821, 0x8c2645f4)
    head, label, tail = owner.path.read_text().partition(owner.name + ':\n')
    body, boundary, rest = tail.partition('\t.globl\tD_INIT_8015469C\n')
    words = body.splitlines(keepends=True)
    if (not label or not boundary or len(words) != 42 or owner.start != 0x801545f4
            or owner.size != len(raw) or len(raw) != 42 * 4):
        raise ValueError('Unexpected INIT level tables')
    for index, (line, (address,)) in enumerate(zip(words, struct.iter_unpack('<I', raw))):
        expected = f'D_INIT_{address:08X}' if index < 21 else f'D_{address:08X}'
        if line.split() != ['.word', expected] or owner.bindings.get(expected) != address:
            raise ValueError('Unexpected INIT level pointer')
    path = folder / 'init-level-lists.s'
    name = 'sf_enter_briefings_80154648'
    path.write_text(head + label + ''.join(words[:21]) + f'\t.globl\t{name}\n{name}:\n'
                    + ''.join(words[21:]) + boundary + rest)
    for u in units:
        if u.path == owner.path and u is not owner:
            u.path = path
    owner.path = path
    owner.row = dict(owner.row, size=84, target_sha256=matching.sha(raw[:84]))
    row = dict(owner.row, name=name, address=0x80154648, target_sha256=matching.sha(raw[84:]))
    units.append(Unit('INIT', row, path, False, owner.bindings.copy()))
    targets['INIT', owner.name] = raw[:84]
    targets['INIT', name] = raw[84:]


def split_animation_lists(units, targets, folder):
    """Label two independently addressed tables in the compiler's gActionInfo block."""
    owner, = (u for u in units if u.bank == 'MAIN' and u.name == 'gActionInfo')
    raw = targets['MAIN', owner.name]
    if owner.start != 0x801097d4 or owner.size != len(raw) or len(raw) != 1507 * 4:
        raise ValueError('Unexpected animation data extent')
    source = owner.path.read_text()
    head, label, tail = source.partition('gActionInfo:\n')
    block, boundary, rest = tail.partition('\t.globl\tD_8010AF60\n')
    words = block.splitlines(keepends=True)
    if (not label or not boundary or len(words) != 1507 or
            any(not re.fullmatch(r'\s*\.word\s+\w+\s*', line) for line in words)):
        raise ValueError('Unexpected compiler animation data layout')
    # Preserve every emitted .word and its relocation. Check each filename
    # pointer before separating it from the unresolved action descriptors.
    for line, (value,) in zip(words[1188:], struct.iter_unpack('<I', raw[1188 * 4:])):
        token = line.split()[1]
        if (value and owner.bindings.get(token) != value) or (not value and token != '0'):
            raise ValueError('Unexpected animation filename reference')
    original = owner.path
    path = folder / 'animation-lists.s'
    for unit in units:
        if unit.path == original:
            unit.path = path
    pieces = [head, label, *words[:1188]]
    for name, base, count in [('sf_ianim_gabe_files_8010AA64', 0x8010aa64, 151),
                              ('sf_ianim_addl_files_8010ACC0', 0x8010acc0, 21 * 8)]:
        offset = base - owner.start
        pieces.append(f'\t.globl\t{name}\n{name}:\n')
        pieces.extend(words[offset // 4:offset // 4 + count])
        segment = raw[offset:offset + count * 4]
        row = dict(owner.row, name=name, address=base, size=len(segment), target_sha256=matching.sha(segment))
        units.append(Unit('MAIN', row, path, False, owner.bindings.copy()))
        targets['MAIN', name] = segment
    path.write_text(''.join(pieces) + boundary + rest)
    prefix = raw[:1188 * 4]
    owner.row = dict(owner.row, size=len(prefix), target_sha256=matching.sha(prefix))
    targets['MAIN', owner.name] = prefix


ACTION_MASKS = {98 * 44 + 16: 0x80000002, 99 * 44 + 20: 0x8000000c}


def action_masks(units, targets):
    """Check the table stride and actual flag operations before correcting two pointer-shaped constants."""
    owner, = (u for u in units if u.bank == 'MAIN' and u.name == 'gActionInfo')
    if owner.start != 0x801097d4 or owner.size != 108 * 44 or owner.code:
        raise ValueError('Unexpected CAS descriptor extent')
    check_storage_words(targets, 'MAIN', 'PlayerCASInit', 0x28, 0x3c058011, 0x24a597d4, 0x3c068013, 0x24c69a90,
                        0x0c00a22f, 0x24070014)
    check_storage_words(targets, 'MAIN', 'CASInit', 0x58, 0x8ca30018, 0, 0x84620000, 0, 0x04400003,
                        0x24630018, 0x0800a246, 0x24840001, 0xa4a4002a, 0x24c60001, 0x28c2006c, 0x1440fff3,
                        0x24a5002c)
    # s2 retains the set pointer. Its +16 field is ORed into the flags,
    # then its +20 field is complemented and ANDed with the result.
    check_storage_words(targets, 'MAIN', 'sub_800284C8', 0x10, 0x00a09021)
    check_storage_words(targets, 'MAIN', 'sub_800284C8', 0x174, 0x8e040010, 0x8e430010, 0x8c820000, 0,
                        0x00431025, 0xac820000, 0x8e040010, 0x8e420014, 0x8c830000, 0x00021027,
                        0x00621824, 0xac830000, 0x8e470024)
    check_storage_words(targets, 'MAIN', owner.name, 98 * 44, 6, 98, 0, 0, 0x80000002, 12, 0x80109624)
    check_storage_words(targets, 'MAIN', owner.name, 99 * 44, 0x10020, 99, 0, 0, 2, 0x8000000c, 0x80109774)
    head, label, tail = owner.path.read_text().partition('gActionInfo:\n')
    lines = tail.splitlines(keepends=True)
    for off, value in ACTION_MASKS.items():
        name = f'D_{value:08X}'
        if (not label or len(lines) < 1188 or lines[off // 4].split() != ['.word', name]
                or owner.bindings.get(name) != value):
            raise ValueError('Unexpected CAS mask declaration')
        lines[off // 4] = f'\t.word\t{value:#x}\n'
    # split_animation_lists produced this private copy of the compiler assembly.
    owner.path.write_text(head + label + ''.join(lines))
    owner.numeric = ACTION_MASKS.copy()


def assemble_data(units, folder):
    """Separate cc1 label blocks so an unresolved table cannot hide its neighbors."""
    groups = defaultdict(dict)
    for key, unit in enumerate(units):
        if not unit.code:
            groups[unit.path][unit.name] = key
    for path, names in groups.items():
        share_data_bindings([units[k] for k in names.values()])
        text = path.read_text()
        blocks = re.split(r'(?m)^\s*\.globl\s+(\w+)\s*$', text)[1:]
        if len(blocks) != 2 * len(names) or set(blocks[::2]) != names.keys():
            raise ValueError('Unexpected compiler data labels: ' + str(path))
        for name, body in zip(blocks[::2], blocks[1::2]):
            key = names[name]
            unit = units[key]
            label = name + ':'
            if body.count(label) != 1:
                raise ValueError('Missing compiler label: ' + name)
            unit.path = folder / f'{key}.o'
            asm = f'.data\n.globl {name}\n' + body[body.index(label):]
            if unit.bank == 'MAIN' and name in EDGE_GROUP_LABELS:
                asm = edge_limits(unit, asm)
            if unit.bank == 'MAIN' and name == 'D_80102F48':
                # GameCameraApplyMode reads angleMin and angleMax from
                # thirteen 168-byte views. The signed limits are not imports.
                asm, count = re.subn(r'(?m)^\s*\.word\s+D_80000001$', '\t.word -2147483647', asm)
                if unit.size != 13 * 168 or count != 26:
                    raise ValueError('Unexpected camera view declaration')
                unit.numeric = {row * 168 + field: 0x80000001 for row in range(13) for field in (140, 144)}
            if name in ('D_80115A80', 'D_801156B0'):
                # Both note-to-pitch tables begin with two unsigned halfwords.
                asm, count = re.subn(r'(?m)^\s*\.word\s+D_800E8000$', '\t.half 32768,32782', asm)
                if count != 1:
                    raise ValueError('Unexpected pitch declaration: ' + name)
            if name in ('D_8010F4A4', 'D_8010F4D8'):
                # VRAM-to-VRAM copy command in the second word of each GPU packet.
                asm, count = re.subn(r'(?m)^\s*\.word\s+D_80000000$', '\t.word 0x80 << 24', asm)
                if count != 1:
                    raise ValueError('Unexpected GPU command declaration: ' + name)
            subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', unit.path],
                           input=asm.encode(), check=True)
            if len(names) == 1:
                # The unpadded label establishes the array boundary. When the
                # catalog covers the aligned singleton section, link its actual
                # compiler object. Never synthesize fill or widen the array.
                emitted = next(s for s in read_elf(unit.path)['sections'] if s['name'] == '.data')
                size = emitted['size']
                if 0 < unit.size - size < 16 and unit.size == (size + 15) & ~15:
                    obj = path.with_suffix('.o')
                    original = read_elf(obj)
                    sections = [s for s in original['sections'] if s['size'] and s['flags'] & 2
                                and s['name'] not in ('.reginfo', '.MIPS.abiflags')]
                    if (len(sections) != 1 or sections[0]['name'] != '.data'
                            or sections[0]['alignment'] != 16
                            or sections[0]['data'] != emitted['data'] + bytes(unit.size - size)
                            or any(s['type'] in (4, 9) for s in original['sections'])
                            or [s['name'] for s in original['symbols'] if s['binding']] != [name]):
                        raise ValueError('Invalid aligned singleton: ' + name)
                    unit.padding = unit.size - size
                    unit.path = obj


def sector_counter_refs(source):
    # The two writable words follow the return delay slot inside the existing
    # assembly provider. Pair each LUI with its own load or store.
    for offset in (0x108, 0x10c):
        expr = f'EGSDisplaySectorOnScreen+{offset}'
        for op, reg in (('lw', '$t0'), ('sw', '$at')):
            pair = f'lui\t{reg}, 0x800d\n\t{op}\t$t0, {0x6b04 + offset}({reg})'
            if source.count(pair) != 1:
                raise ValueError('Unexpected sector counter reference: ' + expr)
            source = source.replace(pair, f'lui\t{reg}, %hi({expr})\n\t{op}\t$t0, %lo({expr})({reg})')
    return source


def protected_context_refs(name, source):
    """Pair the saved stack, return address and callback state with existing MAIN data."""
    clear = [('sw', '$zero', 26028), ('sw', '$zero', 26032), ('sw', '$zero', 26024)]
    if name == 'EGSDeviceProtectedCall':
        fields = [('lw', '$t0', 26008), ('sw', '$sp', 26028), ('sw', '$ra', 26032),
                  ('sw', '$t0', 26024), ('sb', '$a1', 26044), ('sw', '$a2', 26036), *clear]
    else:
        fields = [('lw', '$sp', 26028), *clear, ('sb', '$zero', 26042), ('sb', '$t0', 26043)]
    for op, reg, low in fields:
        base = reg if op == 'lw' else '$at'
        pair = f'lui\t{base}, 0x8011\n\t{op}\t{reg}, {low}({base})'
        if source.count(pair) != 1:
            raise ValueError('Unexpected protected context operand: ' + name)
        # The two return flags share a four-byte provider at 0x801165b8.
        expr = f'D_{0x80110000 + (low & ~3):08X}'
        if low & 3:
            expr += f'+{low & 3}'
        source = source.replace(pair, f'lui\t{base}, %hi({expr})\n\t{op}\t{reg}, %lo({expr})({base})')
    return source


def model_sort_refs(name, source):
    """Relocate the resident packet pointer and each renderer's reviewed address pairs."""
    if name == 'EGSDisplaySortGMD':
        packet = '$s3'
        fields = [('D_801164A0', 0x801164a0, '$t0', 'lw', '$t0'),
                  ('D_80116518', 0x80116518, '$t1', 'lw', '$t1'),
                  ('D_8011649C', 0x8011649c, '$at', 'sw', '$t0')]
    else:
        packet = '$s4'
        fields = [('D_8011652C', 0x8011652c, '$t2', 'lw', '$t2'),
                  ('D_80116530', 0x80116530, '$t3', 'lw', '$t3'),
                  ('D_8011644C+2', 0x8011644e, '$t0', 'lh', '$t0'),
                  ('D_8011651C', 0x8011651c, '$t0', 'lw', '$t0'),
                  ('GsLIGHTWSMATRIX', 0x8012db98, '$fp', 'addiu', '$fp'),
                  ('GsWSMATRIX', 0x80130cd8, '$fp', 'addiu', '$fp')]
        if name == 'EGSDisplaySortHMD':
            fields.extend(('gSortInfo', 0x800d304c, reg, 'lw', reg) for reg in ('$v1', '$t9'))
    fields.extend([('GsOUT_PACKET_P', 0x8012c8a0, packet, 'lw', packet),
                   ('GsOUT_PACKET_P', 0x8012c8a0, '$at', 'sw', packet)])
    return render_field_refs(name, source, fields)


def terrain_render_refs(name, source):
    """Only replace reviewed adjacent HI/LO pairs, with the original registers."""
    stop = ('D_8011649C', 0x8011649c, '$at', 'sw', '$t0')
    limit = ('D_801164A0', 0x801164a0, '$t0', 'lw', '$t0')
    packet = [('GsOUT_PACKET_P', 0x8012c8a0, '$s3', 'lw', '$s3'),
              ('GsOUT_PACKET_P', 0x8012c8a0, '$at', 'sw', '$s3')]
    if name == 'iegsDisplay_800D5B50':
        fields = [limit, ('D_8011649C', 0x8011649c, '$at', 'sw', '$s3')]
    elif name == 'iegsDisplay_800D59CC':
        fields = [*packet, stop]
    else:
        fields = [*packet, stop,
                  ('D_80116528', 0x80116528, '$t0', 'lw', '$t0'),
                  ('D_801164A0', 0x801164a0, '$t1', 'lw', '$t1'),
                  ('gGabeInCamera', 0x80116a14, '$t1', 'lb', '$t1'),
                  ('D_80116450', 0x80116450, '$t0', 'lw', '$t0'),
                  ('gPointSourceArray', 0x8012fa38, '$v0', 'addiu', '$v0'),
                  ('D_801164BC', 0x801164bc, '$s1', 'lh', '$s1'),
                  ('D_80116454', 0x80116454, '$t9', 'lw', '$t9'),
                  ('D_8011644C+2', 0x8011644e, '$t3', 'lh', '$t3'),
                  ('D_80116464', 0x80116464, '$t6', 'lw', '$t6'),
                  ('gCameraWSMatrix', 0x8013c688, '$t5', 'addiu', '$t5'),
                  ('gCollideXZ', 0x801164b8, '$t8', 'lw', '$t8'),
                  ('gFlashIntensity', 0x800d37f0, '$t3', 'lw', '$t3'),
                  ('gInfraredColor', 0x80116b28, '$t8', 'lw', '$t8'),
                  ('gSubdivideCount', 0x80116908, '$t0', 'lw', '$t0'),
                  ('gSubdividePolys', 0x80128058, '$t3', 'addiu', '$t3'),
                  ('D_8011655C+1', 0x8011655d, '$t5', 'lb', '$t5'),
                  ('gSubdivideCount', 0x80116908, '$at', 'sw', '$t0'),
                  ('gFineCollideXZ', 0x801164c0, '$t4', 'lw', '$t4'),
                  ('D_801164B4', 0x801164b4, '$t6', 'lw', '$t6'),
                  ('D_801164D0', 0x801164d0, '$t7', 'lw', '$t7'),
                  ('D_801164D0', 0x801164d0, '$at', 'sw', '$t5'),
                  ('D_80116490', 0x80116490, '$t1', 'lw', '$t1')]
    return render_field_refs(name, source, fields)


def render_field_refs(name, source, fields):
    for expr, addr, base, op, reg in fields:
        hi = (addr + 0x8000) >> 16
        lo = addr - (hi << 16)
        operand = f'{base}, {{}}' if op == 'addiu' else f'{{}}({base})'
        prefix = f'{op}\t{reg}, '
        pair = f'lui\t{base}, {hi:#x}\n\t' + prefix + operand.format(lo)
        if source.count(pair) != 1:
            raise ValueError(f'Unexpected model sort operand: {name} {expr}')
        source = source.replace(pair, f'lui\t{base}, %hi({expr})\n\t' + prefix + operand.format(f'%lo({expr})'))
    return source


def symbolic_source(name, source):
    """Return reviewed assembly with its data operands relocated against their native owners.

    Routines without reviewed operands are returned unchanged."""
    light = ('SfFlatLightOff', 'lui\t$a1, 0x800d', 'addiu\t$a1, $a1, 11220', 1)
    pairs = {
        'iegsDisplay_800D5B50': [],
        'iegsDisplay_800D59CC': [],
        'iegsDisplay_800D40A4': [],
        'EGSDisplaySortGMD': [],
        'EGSDisplaySortHMD': [],
        'EGSDisplaySortSmallHMD': [],
        'EGSEmergencyBreak': [('gEmergencyRA', 'lui\t$ra, 0x800c', 'lw\t$ra, 30680($ra)', 1)],
        'EGSDeviceProtectedCall': [],
        'EGSDeviceProtectReturn': [],
        'GTEMath_VectorNormal': [('SQRT+420', 'lui\t$at, 0x8011', 'lh\t$t5, -164($at)', 1)],
        'EGSRotMatYXZ': [('rcossin_tbl', 'lui\t$at, 0x8011', 'lw\t$t9, 1016($at)', 6)],
        'EGSDisplayFindHMDBoneNormalFacing': [light],
        'EGSDisplayFindAnimBoneVertexNearAndFacing': [light],
        'LOSSetupGTE': [('GsWSMATRIX', 'lui\t$fp, 0x8013', 'addiu\t$fp, $fp, 3288', 1)],
        'EGSDisplayLOSSectorPolys': [
            ('losSectorHitCount', 'lui\t$t8, 0x8011', 'addiu\t$t8, $t8, 27192', 1),
            ('losSectorHitArray', 'lui\t$t7, 0x8013', 'addiu\t$t7, $t7, -1016', 1),
        ],
    }
    if name not in pairs:
        return source
    if name == 'EGSDisplayLOSSectorPolys':
        source = sector_counter_refs(source)
    elif name in ('EGSDeviceProtectedCall', 'EGSDeviceProtectReturn'):
        source = protected_context_refs(name, source)
    elif name in ('EGSDisplaySortHMD', 'EGSDisplaySortSmallHMD', 'EGSDisplaySortGMD'):
        source = model_sort_refs(name, source)
    elif name in ('iegsDisplay_800D5B50', 'iegsDisplay_800D59CC', 'iegsDisplay_800D40A4'):
        source = terrain_render_refs(name, source)
    for expr, hi, low, count in pairs[name]:
        if source.count(hi) != count or source.count(low) != count:
            raise ValueError('Unexpected assembly reference layout: ' + name)
        source = source.replace(hi, hi.rsplit(',', 1)[0] + f', %hi({expr})')
        suffix = low[low.index('('):] if '(' in low else ''
        source = source.replace(low, low.rsplit(',', 1)[0] + f', %lo({expr})' + suffix)
    return source


def symbolic_assembly(units, folder):
    """Assemble reviewed assembly with its data operands relocated against their native owners."""
    for key, u in enumerate(units):
        if not u.row.get('asm_source'):
            continue
        original = (matching.ROOT / matching.asm_source_path(u.row)).read_text()
        source = symbolic_source(u.name, original)
        if source == original:
            continue
        u.path = folder / f'{key}.o'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', u.path],
                       input=(source.rstrip('\n') + '\n').encode(), check=True)


DIRECT_MEMORY = re.compile(r'(?m)^([ \t]*(lbu?|lhu?|lw|s[bhw])[ \t]+\$\d+,)(-214\d{7})[ \t]*$')


def symbolic_memory(source, owners):
    """Replace only explicit memory operands covered by a complete native field."""
    refs = {}

    def replace(match):
        addr = int(match[3]) & 0xffffffff
        width = {'b': 1, 'h': 2, 'w': 4}[match[2][1]]
        if addr % width or not any(lo <= addr and addr + width <= hi for lo, hi in owners):
            return match[0]
        name = f'__sf_mem_{addr:08x}'
        refs[name] = addr
        return match[1] + name

    return DIRECT_MEMORY.sub(replace, source), refs


def terrain_counter(source, bindings):
    # NPCInit resets this halfword directly. The generator uses the upper
    # half of a four-byte view whose lower half has no storage witness.
    field = 'SfHalf_801169BA'
    view = 'sf_npc_initialized_view'
    if (bindings[field] != bindings[view] + 2 or source.count(f'.extern\t{view}, 4') != 1
            or source.count(f'lhu\t$3,{view}+2') != 1 or source.count(f'sh\t$3,{view}+2') != 1):
        raise ValueError('Unexpected terrain counter view')
    return source.replace(f'.extern\t{view}, 4', f'.extern\t{field}, 2').replace(f'{view}+2', field)


CAMERA_FIELD_SITES = {'GameCamCollide': 0x2ec, 'EGSDisplayInit': 0xdc, 'EGSDisplayReinitCameras': 0x68}


def taser_light_ref(unit, source, targets, storage):
    """The taser hands only the second word to EGSDisplayPointSourceOff."""
    base = 'mPointSrcLights'
    expected = 'la\t$4,mPointSrcLights+4'
    word = storage.get(0x8011cdd8)
    if (unit.name != 'ParticleTaserRetract' or unit.bindings.get(base) != 0x8011cdd4
            or [line.strip() for line in source.splitlines() if base in line] != [expected]
            or not word or not word.storage or word.size != 4 or word.start != 0x8011cdd8
            or word.row.get('witness') != ('MAIN', unit.name, 0x18, base)):
        raise ValueError('Unexpected taser light field')
    check_storage_words(targets, 'MAIN', unit.name, 0x14, 0x3c048012, 0x2484cdd8, 0x8c830000,
                        0x24020003, 0xa7820e7e, 0x10600003, 0, 0x0c0335a3, 0)
    check_storage_words(targets, 'MAIN', 'EGSDisplayPointSourceOff', 8, 0x00808021, 0xafbf0014, 0x8e050000)
    check_storage_words(targets, 'MAIN', 'EGSDisplayPointSourceOff', 0x28, 0x0c0379b8, 0, 0xae000000)
    return source.replace(expected, 'la\t$4,' + word.name)


def collision_info_ref(unit, source, storage):
    """Relocate exactly the first live node without defining the unused view base."""
    base = 'mCobjInfoAllocation'
    expected = 'la\t$17,mCobjInfoAllocation+20'
    first = storage.get(0x8011e9ac)
    if (unit.name != 'CobjInit' or unit.bindings.get(base) != 0x8011e998
            or unit.bindings.get('SfCobjInfoUnusedListAddr') != 0x80116058
            or unit.bindings.get('mCobjInfoUnusedList') != 0x80116058
            or [line.strip() for line in source.splitlines() if base in line] != [expected]
            or not first or not first.storage or first.start != 0x8011e9ac or first.size != 114 * 20
            or first.row.get('witness') != ('MAIN', 'CobjInit', 0x10, 'mCobjInfoAllocation+20')):
        raise ValueError('Unexpected collision info allocation')
    return source.replace(expected, 'la\t$17,' + first.name)


def image_field_refs(unit, source, storage):
    """Relocate only proven indexed word stores, leaving any base pointer unresolved."""
    declaration = '.extern\tgImages, 340'
    if unit.name == 'InitImages':
        stores = [(4, '$0', '$2')]
    elif unit.name == 'EGSDisplayInfraredOn':
        stores = [(12, '$16', '$3'), (4, '$0', '$3'), (64, '$0', '$3')]
    else:
        raise ValueError('Unexpected image slot caller')
    refs = {}
    for offset, register, index in stores:
        address = 0x8012dfd8 + offset
        witness = ('InitImages', 0xc) if offset == 4 else ('EGSDisplayInfraredOn', 0x98 if offset == 12 else 0xb4)
        for i in range(5):
            owner = storage.get(address + 68 * i)
            if (not owner or not owner.storage or owner.size != 4 or owner.start != address + 68 * i
                    or owner.row.get('witness') != ('MAIN', *witness, 'gImages')):
                raise ValueError('Missing image slot field')
        before = f'sw\t{register},gImages+{offset}({index})'
        refs[before] = f'sw\t{register},{storage[address].name}({index})'
    lines = [line.strip() for line in source.splitlines() if 'gImages' in line]
    if unit.bindings.get('gImages') != 0x8012dfd8 or sorted(lines) != sorted([declaration, *refs]):
        raise ValueError('Unexpected image slot reference: ' + unit.name)
    for before, after in refs.items():
        source = source.replace(before, after)
    return source.replace(declaration, '')


CAS_FLAG_USES = {
    'SfCASFinish_80029CC4': ('la\t$8,SfByte_80119440', 0x24, (0x3c080000, 0x2508ffff)),
    'SfCASNotify_80029924': ('sb\t$0,SfByte_80119440($21)', 0xb8, (0x3c010000, 0x00350821, 0xa020ffff)),
}


def cas_pending_ref(unit, source, storage, keys):
    """Index from the first proven action while leaving entry zero unclaimed."""
    symbol = 'SfByte_80119440'
    operand = CAS_FLAG_USES[unit.name][0]
    if (unit.bindings.get(symbol) != 0x80119440
            or [line.strip() for line in source.splitlines() if symbol in line] != [operand]):
        raise ValueError('Unexpected pending CAS operand')
    required = {keys['CASRequestAction'], keys['iCASRequest']}
    for action in CAS_IMMEDIATE_ACTIONS:
        field = storage.get(0x80119440 + action)
        if (not field or field.bank != 'MAIN' or not field.storage or field.size != 1
                or field.start != 0x80119440 + action
                or field.row['witness'][3] != f'{symbol}+{action}'):
            raise ValueError('Missing pending CAS action')
        required.add(keys[field.name])
    unit.peers.update(required)
    return source.replace(symbol, storage[0x80119441].name + '-1')


def image_pointer_refs(unit, source, storage, keys):
    """Derive the address for slot indexing from the first start field."""
    load = 'la\t$3,gImages'
    if (unit.name not in ('SortHMDs', 'EGSDisplaySort') or unit.bindings.get('gImages') != 0x8012dfd8
            or [line.strip() for line in source.splitlines() if 'gImages' in line] != [load]):
        raise ValueError('Unexpected image pointer')
    required = set()
    offsets = [(4, 'InitImages', 0xc), (8, 'SortHMDs', 0xb5c), (16, 'SortHMDs', 0x934),
               (12, 'EGSDisplayInfraredOn', 0x98), (40, 'SortHMDs', 0x958), (64, 'EGSDisplayInfraredOn', 0xb4)]
    for slot in range(5):
        for offset, producer, site in offsets:
            addr = 0x8012dfd8 + slot * 68 + offset
            owner = storage.get(addr)
            if (not owner or owner.bank != 'MAIN' or not owner.storage or owner.start != addr or owner.size != 4
                    or owner.row.get('witness') != ('MAIN', producer, site, 'gImages')):
                raise ValueError('Missing indexed image member')
            required.add(keys[owner.name])
    unit.peers.update(required)
    return source.replace(load, 'la\t$3,' + storage[0x8012dfdc].name + '-4')


FRIENDLY_VIEWS = {
    'FriendlyPreparePlayerAndCameraFaceListsBeforeUse': (0x44, 'FriendlyGobjNegateFaceListYs', 0x0c022cde, 0x00002821),
    'FriendlyRevertPlayerAndCameraFaceListsAfterUse': (0x1c, 'FriendlyGobjUnNegateFaceListYs', 0x0c022ced, 0x24050001),
}


def camera_view_refs(unit, source, targets, storage, keys):
    """Express the pointer relative to its frame. No byte at the view origin is read or owned."""
    fields = (0x80128dcc, 0x80128dca, 0x80128dd4, 0x80128de0)
    frame, flag, reset, common = (storage.get(a) for a in fields)
    if (unit.bindings.get('gCameraAnim') != 0x80128dc0
            or any(not u or not u.storage or u.bank != 'MAIN' or u.start != addr
                   for addr, u in zip(fields, (frame, flag, reset, common)))
            or frame.size != 4 or frame.row.get('witness') != ('MAIN', 'InitPointSources', 0x17c, 'gCameraAnim')
            or flag.size != 1 or flag.row.get('witness') != ('MAIN', 'FinalizePointSources', 0x64, 'gCameraAnim+10')
            or reset.size != 2 or common.size != 20 or not isinstance(proof := common.row.get('witness'), dict)
            or proof.get('provider') != 'LIBSND.LIB:VM_G' or proof.get('symbol') != '_svm_rattr'):
        raise ValueError('Missing camera member owner')
    # A negative addend on LA forms the pointer. Only the consumer's
    # verified fields may use it. Keep every required owner in closure.
    if unit.name == 'InitPointSources':
        decl = '.extern\tgCameraAnim, 32'
        refs = {'la\t$2,gCameraAnim': 'la\t$2,' + frame.name + '-12',
                'sh\t$0,gCameraAnim+20': 'sh\t$0,' + reset.name,
                'sw\t$3,gCameraAnim+12': 'sw\t$3,' + frame.name}
        needs = (flag.name, common.name, 'FinalizePointSources')
    else:
        at, wrapper, jal, arg = FRIENDLY_VIEWS[unit.name]
        # The temporary object at sp+16 receives the pointer in its
        # +8 field. The scratchpad routine reads only its model at +40.
        check_storage_words(targets, 'MAIN', unit.name, at, 0x3c048013, 0x24848dc0, 0x3c038013, 0x8c638de8,
                            0x3c028000, 0x0043102b, 0x10400004, 0, 0xafa40018, jal, 0x27a40010)
        check_storage_words(targets, 'MAIN', wrapper, 8, 0x3c011f80, 0xac3d0000, 0x3c1d1f80,
                            0x37bd03e0, 0x0c021ff9, arg)
        check_storage_words(targets, 'MAIN', 'CollisionNegateYValues', 0, 0x8c820008, 0x30a500ff, 0x8c480028)
        decl = '.extern\tgCameraAnim, 44'
        refs = {'la\t$4,gCameraAnim': 'la\t$4,' + frame.name + '-12',
                'lw\t$3,gCameraAnim+40': 'lw\t$3,' + common.name + '+8'}
        needs = (wrapper, 'CollisionNegateYValues', 'InitPointSources')
    if sorted(line.strip() for line in source.splitlines() if 'gCameraAnim' in line) != sorted([decl, *refs]):
        raise ValueError('Unexpected camera pointer use')
    unit.peers.update(keys[n] for n in needs)
    for before, after in refs.items():
        source = source.replace(before, after)
    return source.replace(decl, '')


def camera_pointer_pair(name, content, offset):
    if name == 'InitPointSources':
        return offset == 0x154 and struct.unpack_from('<2I', content, 0x150) == (0x3c020000, 0x2442fff4)
    if name in FRIENDLY_VIEWS:
        at = FRIENDLY_VIEWS[name][0]
        return offset == at + 4 and struct.unpack_from('<2I', content, at) == (0x3c040000, 0x2484fff4)
    return False


def camera_field_refs(unit, source, targets, storage):
    """Use only the directly addressed camera fields, never the unowned view base."""
    # Retail clears and reads the model word in the middle of SDK COMMON.
    # Keep that storage's actual owner, including its other sixteen bytes.
    model = storage.get(0x80128de0)
    proof = model.row.get('witness') if model else None
    if (unit.bindings.get('gCameraAnim') != 0x80128dc0 or not isinstance(proof, dict)
            or proof.get('provider') != 'LIBSND.LIB:VM_G' or proof.get('symbol') != '_svm_rattr'
            or model.size != 20 or not model.storage):
        raise ValueError('Unexpected camera model owner')
    offset = CAMERA_FIELD_SITES[unit.name]
    declaration = '.extern\tgCameraAnim, 44'
    if unit.name == 'GameCamCollide':
        check_storage_words(targets, 'MAIN', unit.name, offset, 0x3c118013, 0x8e318de8)
        refs = {'lw\t$17,gCameraAnim+40': 'lw\t$17,' + model.name + '+8'}
    else:
        field = storage.get(0x80128dd4)
        if not field or not field.storage or field.size != 2:
            raise ValueError('Missing camera reset halfword')
        check_storage_words(targets, 'MAIN', 'InitPointSources', 0x170, 0x3c018013, 0xa4208dd4)
        check_storage_words(targets, 'MAIN', unit.name, offset, 0x3c018013, 0xa4208dd4, 0x3c018013, 0xac208de8)
        refs = {'sh\t$0,gCameraAnim+20': 'sh\t$0,' + field.name,
                'sw\t$0,gCameraAnim+40': 'sw\t$0,' + model.name + '+8'}
    # Never rewrite la, a different displacement, or any other use of this view.
    lines = [line.strip() for line in source.splitlines() if 'gCameraAnim' in line]
    if sorted(lines) != sorted([declaration, *refs]):
        raise ValueError('Unexpected camera field reference: ' + unit.name)
    for before, after in refs.items():
        source = source.replace(before, after)
    return source.replace(declaration, '')


def display_sort_refs(unit, source, targets, storage, keys):
    # The pointer compared against camera one is six bytes below its
    # observed flags. No field is accessed at the comparison address.
    compare = 'la\t$2,gCameraArray+244'
    flags = storage.get(0x8012d792)
    if (unit.name != 'EGSDisplaySort' or unit.bindings.get('gCameraArray') != 0x8012d698
            or [line.strip() for line in source.splitlines() if 'gCameraArray+244' in line] != [compare]
            or not flags or flags.size != 2 or flags.row['witness'][3] != 'gCameraArray'):
        raise ValueError('Unexpected camera comparison')
    check_storage_words(targets, 'MAIN', unit.name, 0x750, 0x3c028013, 0x2442d78c, 0x16020069, 0,
                        0x3c028013, 0x9442d792, 0, 0x30420004, 0x10400063)
    # Index modulo five, then stride by 68 and load the selected slot.
    check_storage_words(targets, 'MAIN', unit.name, 0xc4c, 0x3c026666, 0x3c038011, 0x8c636538,
                        0x34426667, 0x00741821, 0x00620018, 0x000317c3, 0x00005810, 0x000b2043,
                        0x00822023, 0x00041080, 0x00441021, 0x00622023, 0x00041100, 0x00441021,
                        0x00021080, 0x3c038013, 0x2463dfd8, 0x00439021, 0x8e420040, 0x8e500004)
    source = image_pointer_refs(unit, source, storage, keys)
    for address, size, witness in camera_fog_storage(targets):
        field = storage.get(address)
        if not field or field.size != size or field.row['witness'] != witness:
            raise ValueError('Missing fog parameter')
        unit.peers.add(keys[field.name])
    return source.replace(compare, 'la\t$2,' + flags.name + '-6')


def reassemble_memory(units, folder, config, targets):
    # Collect witnesses before this pass so a new alias cannot prove its own storage.
    main_keys = {u.name: k for k, u in enumerate(units) if u.bank == 'MAIN'}
    storage = {u.start: u for u in units if u.bank == 'MAIN' and u.storage}
    owners = defaultdict(list)
    for u in units:
        if not u.code:
            owners[u.bank].append((u.start, u.start + u.size))
    for k, unit in enumerate(units):
        display = unit.bank == 'MAIN' and unit.name == 'EGSDisplaySort'
        if (not unit.code or unit.row.get('library') or unit.row.get('asm_source')
                or (unit.row.get('rodata') and not display) or unit.row.get('rodata_slots')):
            continue
        source, refs = symbolic_memory(unit.path.with_suffix('.s').read_text(), owners[unit.bank])
        if unit.bank == 'MAIN' and unit.name == 'NPCInitTerrainGenerator':
            source = terrain_counter(source, unit.bindings)
        elif unit.bank == 'MAIN' and (unit.name in FRIENDLY_VIEWS or unit.name == 'InitPointSources'):
            source = camera_view_refs(unit, source, targets, storage, main_keys)
        elif unit.bank == 'MAIN' and unit.name in CAMERA_FIELD_SITES:
            source = camera_field_refs(unit, source, targets, storage)
        elif unit.bank == 'MAIN' and unit.name in CAS_FLAG_USES:
            source = cas_pending_ref(unit, source, storage, main_keys)
        elif display:
            source = display_sort_refs(unit, source, targets, storage, main_keys)
        elif unit.bank == 'MAIN' and unit.name == 'SortHMDs':
            source = image_pointer_refs(unit, source, storage, main_keys)
        elif unit.bank == 'MAIN' and unit.name in ('InitImages', 'EGSDisplayInfraredOn'):
            source = image_field_refs(unit, source, storage)
        elif unit.bank == 'MAIN' and unit.name == 'CobjInit':
            source = collision_info_ref(unit, source, storage)
        elif unit.bank == 'MAIN' and unit.name == 'ParticleTaserRetract':
            source = taser_light_ref(unit, source, targets, storage)
        elif not refs:
            continue
        unit.path = folder / f'{k}.o'
        unit.bindings = {**unit.bindings, **refs}
        subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + config['assembler_version'],
                        '--run-assembler', *unit.row.get('assembler_flags', []), '-o', matching.relative(unit.path)],
                       cwd=matching.ROOT, input=source.encode(), check=True)


def pool_literals(units, folder, targets, display_pass=False):
    """Route constant-pool relocations to the native data already owning every byte."""
    labels = {(u.bank, u.start): k for k, u in enumerate(units) if not u.code and not u.storage}
    kinds = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}
    for k, unit in enumerate(units):
        # Preserve the sorter's compiler input until the camera and image
        # fields can be bound. Reuse the same literal pooling on its result.
        if not unit.table or display_pass != (unit.bank == 'MAIN' and unit.name == 'EGSDisplaySort'):
            continue
        elf = read_elf(unit.path)
        sections = elf['sections']
        if any(s['type'] in (4, 9) and s['name'] not in ('.rel.text', '.rel.pdr') for s in sections):
            continue
        alloc = {s['name']: i for i, s in enumerate(sections) if s['size'] and s['flags'] & 2
                 and s['name'] not in ('.reginfo', '.MIPS.abiflags')}
        if set(alloc) != {'.text', '.rodata'}:
            continue
        pool = sections[alloc['.rodata']]['data']
        if pool != targets[unit.bank, unit.name, 'table']:
            continue
        start = integer(unit.table['address'])
        owner = next((idx for idx, u in enumerate(units) if u.bank == unit.bank and not u.code
                      and u.start <= start < u.start + u.size), None)
        if owner is None:
            continue
        owners = {owner}
        first = units[owner]
        end = first.start + first.size
        while end < start + len(pool) and (unit.bank, end) in labels:
            idx = labels[unit.bank, end]
            owners.add(idx)
            end += units[idx].size
        if end < start + len(pool):
            continue
        alias = f'__sf_pool_{start:08x}'
        relocs = []
        refs = [(off, info) for s in sections if s['name'] == '.rel.text'
                for off, info in struct.iter_unpack('<II', s['data'])]
        for off, info in refs:
            symbol = elf['symbols'][info >> 8]
            kind = info & 255
            if kind not in kinds or symbol['value']:
                break
            if symbol['section'] == alloc['.rodata'] and kind in (5, 6):
                name = alias
            elif symbol['section'] == alloc['.text'] and kind == 4:
                name = unit.name
            elif not symbol['section'] and re.fullmatch(r'[A-Za-z_]\w*', symbol['name']):
                name = symbol['name']
            else:
                break
            relocs.append(f'.reloc {unit.name}+{off},{kinds[kind]},{name}')
        else:
            if not any(r.endswith(',' + alias) for r in relocs):
                continue
            text = sections[alloc['.text']]['data']
            if not any(s['name'] == unit.name and s['type'] == 2 and s['section'] == alloc['.text']
                       and not s['value'] and s['size'] == unit.size for s in elf['symbols']):
                continue
            if not unit.size <= len(text) < unit.size + 16 or any(text[unit.size:]):
                continue
            assemble_text(folder, k, unit, text[:unit.size], relocs)
            unit.bindings = {**unit.bindings, alias: start}
            unit.peers.update(owners)
            unit.table = None


# Each switch is (bound instruction, entry count, branch over the
# indexed jump). The two-table layouts have one internal alignment
# word and a separate unowned tail. MainLoop starts with a filename.
MIXED_SWITCHES = {
    'TitleCardResult': (0x80148070, 448, 0x80146d24, ((0x60, 7, 0x10400011), (0xe4, 7, 0x1040002d))),
    'InterfaceModeMenuAnimate': (0x8004308c, 3964, 0x80011d50, ((0x4b4, 25, 0x1040007e), (0xb94, 25, 0x10400067))),
    'DOORObjDispatch': (0x8008edec, 2756, 0x80012eb0, ((0xb0, 41, 0x10400279), (0x56c, 121, 0x1040007a))),
    'MainLoop': (0x800145b4, 1416, 0x80010000, ((0xfc, 10, 0x104000bb),)),
}


def mixed_switch_entries(unit, elf, index, code_index):
    """Prove all local table reads and every byte between switch regions."""
    start, size, address, sites = MIXED_SWITCHES[unit.name]
    sections = elf['sections']
    table = sections[index]['data']
    code = sections[code_index]['data']
    bank = 'TITLE' if unit.name == 'TitleCardResult' else 'MAIN'
    if (unit.bank != bank or unit.start != start or unit.size != size or len(code) < size
            or integer(unit.table['address']) != address or len(table) != unit.table['size']):
        return None
    offsets, expected = [], []
    cursor = 0
    if unit.name == 'MainLoop':
        if (table[:24] != rb'\COMMON\%s.DEM;1'.ljust(24, b'\0')
                or struct.unpack_from('<2I', code, 0x2f8) != (0x3c050000, 0x24a50000)):
            return None
        cursor = 24
        expected.extend([(0x2f8, 5, 0), (0x2fc, 6, 0)])
    for at, count, branch in sites:
        aligned = (cursor + 7) & ~7
        if any(table[cursor:aligned]):
            return None
        if struct.unpack_from('<9I', code, at) != (0x2c620000 | count, branch, 0x00031080, 0x3c010000,
                                                  0x00220821, 0x8c220000 | aligned, 0, 0x00400008, 0):
            return None
        expected.extend([(at + 12, 5, 0), (at + 20, 6, 0)])
        cursor = aligned + 4 * count
        offsets.extend(range(aligned, cursor, 4))
    rels = [s for s in sections if s['name'] == '.rel.text' and s['type'] == 9]
    if cursor != len(table) or len(rels) != 1:
        return None
    refs = []
    for off, info in struct.iter_unpack('<II', rels[0]['data']):
        symbol = elf['symbols'][info >> 8]
        if symbol['section'] == index:
            refs.append((off, info & 255, symbol['value']))
    return offsets if sorted(refs) == sorted(expected) else None


def local_table(elf, index, code_index, size, unit=None):
    """Every switch entry must relocate to an instruction in its own function."""
    sections = elf['sections']
    rels = [s for s in sections if s['name'] == '.rel.rodata' and s['type'] == 9]
    if len(rels) != 1:
        return False
    table = sections[index]['data']
    entries = list(struct.iter_unpack('<II', rels[0]['data']))
    offsets = (mixed_switch_entries(unit, elf, index, code_index) if unit and unit.name in MIXED_SWITCHES
               else list(range(0, len(table), 4)))
    if [off for off, _ in entries] != offsets:
        return False
    for off, info in entries:
        symbol = elf['symbols'][info >> 8]
        dest = symbol['value'] + struct.unpack_from('<I', table, off)[0]
        if info & 255 != 2 or symbol['section'] != code_index or dest % 4 or dest >= size:
            return False
    return True


def switch_tail(source, size):
    """A single odd-length, bounded switch followed immediately by .text."""
    if size % 8 or size < 8 or source.count('.rdata') != 1:
        return False
    count = size // 4 - 1
    before, after = source.split('.rdata')
    rows = [line.strip() for line in after.splitlines() if line.strip()]
    return (len(rows) >= count + 3 and re.fullmatch(r'\.align\s+3', rows[0])
            and re.fullmatch(r'\$L\d+:', rows[1]) and rows[count + 2] == '.text'
            and all(re.fullmatch(r'\.word\s+\$L\d+', row) for row in rows[2:count + 2])
            and re.search(rf'\bsltu\s+\$\d+,\$\d+,{count}\s*$', before, re.M) is not None
            and re.search(r'\blw\s+\$\d+,' + re.escape(rows[1][:-1]) + r'\(\$\d+\)', before) is not None)


def divide_guard(content, offset):
    """The standard signed-division overflow check compares against INT_MIN."""
    if offset < 8 or offset + 16 > len(content):
        return False
    minus_one, divisor, high, dividend, delay, trap = struct.unpack_from('<6I', content, offset - 8)
    return (minus_one == 0x2401ffff and divisor & 0xfc1fffff == 0x14010004 and high == 0x3c018000
            and dividend & 0xfc1fffff == 0x14010002 and delay == 0 and trap == 0x0006000d)


def spu_allocation_flag(name, content, offset):
    """SPU heap entries use bit 31 as a free flag, not a RAM address."""
    uses = {
        ('_SpuIsInAllocateArea', 0x10): (0x3c088000, 0x34, 0x00681024),
        ('_SpuIsInAllocateArea_', 0x24): (0x3c088000, 0x40, 0x00681024),
        ('_spu_gcSPU', 0x14): (0x3c0c8000, 0x40, 0x004c1024),
        ('_spu_gcSPU', 0x288): (0x3c088000, 0x2b0, 0x00681024),
        ('SpuFree', 0x1c): (0x3c028000, 0x20, 0x00824025),
    }
    if (name, offset) not in uses:
        return False
    high, use, instruction = uses[name, offset]
    return (use + 4 <= len(content) and struct.unpack_from('<I', content, offset)[0] == high
            and struct.unpack_from('<I', content, use)[0] == instruction)


def midi_index(content, offset, bias):
    # The index comes from the switch case, or from a nonzero one-based
    # register number. The ELF addend stays intact; only the owner is unbiased.
    cases = {0xb54: (16, 16), 0xb74: (16, 16), 0xc38: (24, 2), 0xd00: (1, 2),
             0x109c: (104, 4), 0x10b8: (104, 4), 0x10f4: (112, 3), 0x110c: (112, 3)}
    if offset not in cases or offset + 4 > len(content):
        return False
    case, reg = cases[offset]
    high, index, access = struct.unpack_from('<III', content, offset - 8)
    return (bias == -case and high == 0x3c010000 and index == (0x00200821 | reg << 16)
            and access >> 26 in (36, 40) and (access >> 21 & 31) == 1 and signed_low(access) == bias
            and (case != 1 or struct.unpack_from('<I', content, 0xce4)[0] == 0x14400004))


def spu_queue_index(content, offset):
    # The SDK biases the queue by -196 halfwords before indexing by SPU
    # register number. The two callers supply 202..205 (bytes 12..19).
    shifts = {
        0x18: (0x2c, 0x00071040, 0x38, 0x00061040),
        0xa0: (0x98, 0x00061840, 0xa8, 0x00072040),
        0x15c: (0x154, 0x00061840, 0x170, 0x00072040),
        0x230: (0x228, 0x00071840, 0x234, 0x00061040),
    }
    if offset not in shifts:
        return False
    a, first, b, second = shifts[offset]
    return (b + 4 <= len(content) and struct.unpack_from('<I', content, offset)[0] in (0x2484fe78, 0x24a5fe78)
            and struct.unpack_from('<I', content, a)[0] == first
            and struct.unpack_from('<I', content, b)[0] == second)


def draw_packet_segment(unit, content, offset):
    """ContinueDraw combines the KSEG0 bit with a dynamic 24-bit packet link."""
    if (unit.name != 'ContinueDraw' or unit.row.get('library') != 'LIBGPU.LIB'
            or unit.row.get('module') != 'BREAK' or len(content) != 380 or offset not in (0x4c, 0x74)):
        return False
    # Mask each packet link, OR in bit 31, and follow it. The terminal
    # link is compared as 0x00ffffff before following another pointer.
    return (struct.unpack_from('<I', content, 0x1c)[0] == 0x3c0500ff
            and struct.unpack_from('<I', content, 0x28)[0] == 0x34a5ffff
            and struct.unpack_from('<26I', content, 0x48) == (
                0x8d020000, 0x3c038000, 0x00451024, 0x00431025, 0x8c420000, 0, 0x00451024,
                0x10450012, 0x01002021, 0x3c0300ff, 0x3463ffff, 0x3c058000, 0x00c03821,
                0x8c820000, 0x00803021, 0x00431024, 0x00452025, 0x8c820000, 0, 0x00431024,
                0x00451025, 0x8c420000, 0, 0x00431024, 0x1443fff3, 0))


def math_high_bit(name, content, offset):
    """LIBMATH uses bit 31 for double signs, shift carries and signed saturation."""
    def word(at):
        return struct.unpack_from('<I', content, at)[0]

    if name in ('_dbl_shift', '_dbl_shift_us'):
        return word(offset) == 0x3c078000 and (
            (offset == 0x1c and word(0x2c) == 0x00a71024) or
            (offset == 0x68 and word(0x84) == 0x00671025))
    if name == '__floatsidf':
        return offset == 0x38 and word(offset) == 0x3c138000 and word(0xc8) == 0x00738825
    if word(offset) != 0x3c028000:
        return False
    if name == '__fixdfsi':
        # Negative overflow returns INT_MIN in the jump delay slot.
        return ((offset == 0x34 and word(0x3c) == 0x02221024) or
                (offset == 0x6c and word(0x60) == 0x0621001f and word(0x64) == 0x3442ffff
                 and word(0x68) >> 26 == 2 and word(0xe0) == 0x8fbf0030))
    if name in ('__gedf2', '__gtdf2') and offset in (0x24, 0x38):
        at = 0x44 if name == '__gedf2' else 0x4c
        return word(at) == 0x01221824 and word(at + 4) == 0x00e21024
    if name == '__gtdf2' and offset in (0x74, 0xa4, 0xb8):
        branch = word(offset - 4)
        return (branch >> 26 in (4, 5) and offset + 4 * (branch & 0xffff) ==
                (0xc8 if offset == 0xb8 else 0xbc) and word(0xbc) == 0x01221024)
    return False


# Each entry pairs a reviewed high-bit producer with its consuming
# instructions. Branches matter: a delay-slot LUI can feed a distant test.
NUMERIC_USES = {
    # Projected Y coordinates occupy the upper halfword. Test each
    # XOR for a sign change and set the second split flag.
    'iegsCheckScreenSplit': {
        0x40: (0x3c0d8000, {0x44: 0x01096026, 0x48: 0x018d6024, 0x4c: 0x1580000a,
                            0x50: 0x010a6026, 0x54: 0x018d6024, 0x58: 0x15800007,
                            0x5c: 0x010b6026, 0x60: 0x15e00003, 0x64: 0x018d6024, 0x68: 0x15800003,
                            0x7c: 0x35ce0002}),
    },
    # Pack the color's high bit, then use the GTE leading-zero count
    # to clear one bit in the mask supplied to the next local call.
    'iegsDisplay_800D40A4': {
        0x574: (0x3c0c8000, {0x568: 0x01cc7025, 0x56c: 0x01cd7025, 0x570: 0x05e10002,
                             0x578: 0x01cc7025, 0x57c: 0xad400004, 0x580: 0xad4e0008}),
        0x1010: (0x3c0e8000, {0x1000: 0x488bf000, 0x100c: 0x4802f800, 0x1014: 0x004e7006,
                              0x1018: 0x01c07027, 0x101c: 0x016e5824, 0x1020: 0x488bd800}),
    },
    # The flashlight and flash effect set separate bits of s0.
    'sub_800D3100': {
        0x38c: (0x3c028000, {0x380: 0x8c420000, 0x388: 0x10400002, 0x390: 0x02028025,
                             0x398: 0x8c420000, 0x3a0: 0x18400002, 0x3a4: 0x3c024000, 0x3a8: 0x02028025}),
    },
    # High bits in the sector and quip state are set by a read/modify/write
    # sequence. Neither OR introduces a reference to another object.
    'ActivateSector': {
        0x9c: (0x3c058000, {0x90: 0x8e020010, 0x98: 0x8c430020, 0xa0: 0x00651825,
                            0xa4: 0x08000093, 0xa8: 0xac430020}),
    },
    'NPCPlayNextQuipXA': {0x88: (0x3c038000, {0x84: 0x8c820020, 0x8c: 0x00431025, 0x90: 0xac820020})},
    # Only the special color sets the angle flag in gFLArray.
    'EGSDisplaySort': {
        0x37c: (0x3c028000, {0x36c: 0x3044ffff, 0x370: 0x8e03001c, 0x374: 0x240200ff, 0x378: 0x14620003,
                             0x380: 0x080000e3, 0x384: 0x00821025, 0x388: 0x00801021, 0x394: 0xac22000c}),
    },
    # In the GMD renderer t9's sign selects the lighting path.
    'EGSDisplaySortGMD': {
        0x230: (0x3c198000, {0x224: 0x330a0010, 0x228: 0x11400088, 0x22c: 0,
                             0x26c: 0x0721000b, 0x270: 0, 0x274: 0x489ea000, 0x278: 0x489ea800, 0x27c: 0x489eb000}),
    },
    # Test and set the resolved bit in the bank's numSounds word.
    'SetupAllLoaded': {
        0x54: (0x3c028000, {0x50: 0x8c43000c, 0x58: 0x00621024, 0x5c: 0x1440002c, 0x64: 0x307500ff}),
        0x510: (0x3c048000, {0x50c: 0x8c43000c, 0x514: 0x00641825, 0x518: 0xac43000c}),
    },
    # HA stop notification, CAS event comparisons and sequence flags.
    'EGSDisplayHAStop': {0x4c: (0x3c058000, {0x34: 0x8e02001c, 0x44: 0x8e060024, 0x48: 0x0040f809})},
    'CASAnimEventCB': {
        0xdc: (0x3c028000, {0xe0: 0x8fa80010, 0xe8: 0x15020004}),
        0x13c: (0x3c028000, {0x138: 0x16e70031, 0x200: 0x16e20007}),
        0x150: (0x3c028000, {0x14c: 0x1443002c, 0x200: 0x16e20007}),
        0x2f4: (0x3c028000, {0x2f0: 0x1443001c, 0x364: 0x15020036}),
        0x360: (0x3c028000, {0x35c: 0x8fa80010, 0x364: 0x15020036}),
    },
    'CASStartSequence': {
        0x4a0: (0x3c028000, {0x49c: 0x10400032, 0x568: 0x02a2a825}),
        0x564: (0x3c028000, {0x568: 0x02a2a825}),
    },
    'iWeaponAllocateAnim': {0x28: (0x3c0a8000, {0x48: 0x004a1024})},
    'WeaponGetSaveInfo': {
        0x18: (0x3c148000, {0x3c: 0x00941024}),
        0x84: (0x3c098000, {0xac: 0x00691024}),
    },
    # A missing floor has height -INT_MAX.
    'FriendlyGobjGetReferenceY': {0x2fc: (0x3c028000, {0x300: 0x34420001, 0x304: 0x1122000a})},
    'FriendlyGobjProbeFloor': {0x130: (0x3c058000, {0x138: 0x34a50001, 0x14c: 0xac45012c})},
    'FriendlyGobjSelectGroupEdge': {0x64c: (0x3c038000, {0x664: 0x34630001, 0x670: 0xafa300a4})},
    'CollisionGobjClassifyLanding': {
        0xc8: (0x3c028000, {0xc4: 0x1100000e, 0xd8: 0x34420001, 0x100: 0x34420001, 0x104: 0x11220004}),
        0xfc: (0x3c028000, {0x100: 0x34420001, 0x104: 0x11220004}),
        0x278: (0x3c028000, {0x27c: 0x34420001, 0x280: 0x15220008}),
    },
    # Packed particle fade, color and sprite attributes.
    'ParticleFire': {0xcc: (0x3c048000, {0xd0: 0x00441025, 0xd4: 0x00621825, 0xdc: 0x00621825, 0xe0: 0xaca30000})},
    'ParticleFireShow': {
        0x170: (0x3c02801f, {0x16c: 0x0800005e, 0x178: 0x34427f7f, 0x17c: 0xae220000}),
        0x174: (0x3c028000, {0x178: 0x34427f7f, 0x17c: 0xae220000}),
    },
    'ParticleNPCFireShow': {0xb4: (0x3c028000, {0xb0: 0x16830003, 0xc0: 0x3442ff00, 0xc8: 0xae020000})},
    'ParticleFireWaveDeath': {0x214: (0x3c028000, {0x218: 0x3442ff00, 0x230: 0xad020000})},
    'ParticleTaserRandomizeColor': {0x10: (0x3c128000, {0x14: 0x3652ff00, 0x54: 0x00521025, 0x58: 0xae020000})},
    'ParticleExplosion': {
        0xf4: (0x3c028000, {0xf8: 0x34420f00, 0x100: 0xae020000}),
        0x3e4: (0x3c038000, {0x3e8: 0x346307ff, 0x404: 0xae030000}),
    },
    'ParticleUpdateExplosion': {
        0x1cc: (0x3c028000, {0x1d0: 0x10820002, 0x1d4: 0x2482ffff, 0x1d8: 0xae820000}),
        0x2d8: (0x3c028000, {0x2dc: 0xae820000}),
        0x3f8: (0x3c028000, {0x3fc: 0x8e830000, 0x404: 0x14620007}),
        0x8e0: (0x3c028000, {0x8e4: 0x00621825, 0x8e8: 0x00151600, 0x8f0: 0x00621825, 0x8f4: 0xae430000}),
    },
}


def state_sentinel(name, content, offset):
    """Check consumers of signed floor limits, target reset flags and particle colors."""
    def word(at):
        return struct.unpack_from('<I', content, at)[0]

    if name in FRIENDLY_VIEWS:
        # SLTU compares the model address with the KSEG0 floor.
        return offset == FRIENDLY_VIEWS[name][0] + 16 and struct.unpack_from('<4I', content, offset - 4) == (
            0x8c630008, 0x3c028000, 0x0043102b, 0x10400004)
    use = NUMERIC_USES.get(name, {}).get(offset)
    if use:
        producer, consumers = use
        return word(offset) == producer and all(word(at) == expected for at, expected in consumers.items())
    if name in ('TargetResetRecord', 'TargetInitGobj'):
        site, store, instruction = ((0x10, 0x28, 0xac8200a8) if name == 'TargetResetRecord'
                                    else (0x18c, 0x190, 0xae0200a8))
        return offset == site and word(site) == 0x3c028000 and word(store) == instruction
    if name == 'sub_80030FA4' and offset == 0x2d4:
        return word(offset) == 0x3c028000 and word(0x2e0) == 0x00821025 and word(0x2e4) == 0xaca200a8
    if name == 'TextActivateAllWindows' and offset == 0x2c:
        return word(offset) == 0x3c178000 and word(0x14c) == 0xae370028
    if name == 'ParticleSmokeFade' and offset == 0x3c:
        return struct.unpack_from('<III', content, offset) == (0x3c038000, 0x00431025, 0xae220000)
    if (name, offset) in (('ParticleFireFade', 0x54), ('ParticleNPCFireFade', 0x94)):
        return struct.unpack_from('<III', content, offset) == (0x3c028000, 0x02028025, 0xae300000)
    if name == 'ParticleNPCFireFade' and offset == 0x5c:
        return (word(offset) == 0x3c028000 and word(0x60) == 0x3442001f
                and word(0x64) >> 26 == 2 and word(0x68) == 0xae220000)
    if name == 'MovementGobjReset' and offset == 0x20c:
        return word(offset) == 0x3c038000 and word(0x210) == 0x34630001 and word(0x238) == 0xae43012c
    if name == 'MovementGobjInitCAS' and offset == 0x2dc:
        return word(offset) == 0x3c038000 and word(0x2e8) == 0x34630001 and word(0x2ec) == 0xac430130
    if name == 'InitPlayerCollision' and offset == 0xa8:
        return (struct.unpack_from('<4I', content, offset) == (0x3c168000, 0x36d60001, 0x3c117fff, 0x3631ffff)
                and all(word(at) == 0xafb60028 for at in (0xf8, 0x160, 0x1cc, 0x224)))
    return False


def movie_reset_bit(unit, content, offset, imports):
    """LIBPRESS writes bit 31 to MDEC control, not a pointer into MAIN."""
    if (unit.bank != 'MOVIE' or unit.row.get('module') != 'LIBPRESS'
            or unit.start != 0x8013ec6c or len(content) != 0x3f4
            or ('__sf_movie_80141a3c', 6, 0x144) not in imports):
        return False
    if offset == 0x3c:
        # The branch delay slot supplies v0 to the taken path's store.
        return (struct.unpack_from('<4I', content, 0x38) == (0x10a2001b, 0x3c028000, 0x0800003e, 0)
                and struct.unpack_from('<4I', content, 0xa8) == (0x3c030000, 0x8c630144, 0, 0xac620000))
    return (offset in (0x50, 0x394) and struct.unpack_from('<4I', content, offset - 8)
            == (0x3c030000, 0x8c630144, 0x3c028000, 0xac620000))


CAS_DONE_STORES = ((0x854, 118), (0x8dc, 74), (0xa28, 124), (0xab0, 104), (0xb4c, 81),
                   (0xb74, 82), (0xfe8, 123), (0x1554, 106), (0x159c, 107), (0x161c, 26),
                   (0x1c48, 129), (0x1cac, 51), (0x1cc8, 85))


def cas_done_event(unit, offset, code, elf):
    """Every use of bit 31 in a3 is a store to the +24 event-mask field."""
    if (unit.bank != 'INIT' or unit.name != 'CASAnimInit' or unit.start != 0x80150fbc
            or unit.size != 7580 or offset != 0x834 or unit.bindings.get('gCASAnimInfo') != 0x80129a90):
        return False
    uses = [(offset + i * 4, w) for i, (w,) in enumerate(struct.iter_unpack('<I', code[offset:unit.size]))
            if (w >> 21) & 31 == 7 or (w >> 16) & 31 == 7 or (not w >> 26 and (w >> 11) & 31 == 7)]
    stores = [(site, 0xac270000 | (32 * slot + 24)) for site, slot in CAS_DONE_STORES]
    if uses != [(offset, 0x3c078000), *stores]:
        return False
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = {site: (info & 255, elf['symbols'][info >> 8]['name'])
            for site, info in struct.iter_unpack('<II', rel)}
    return all(struct.unpack_from('<I', code, site - 4) == (0x3c010000,)
               and refs.get(site - 4) == (5, 'gCASAnimInfo') and refs.get(site) == (6, 'gCASAnimInfo')
               for site, _ in stores)


def inspect(unit, output, *, startup_stack=None):
    """Keep original relocations; remove only assembler tail alignment from private copies."""
    elf = read_elf(unit.path)
    if elf['type'] != 1:
        raise ValueError('Expected relocatable input: ' + unit.name)
    sections = elf['sections']
    allocated = [(i, s) for i, s in enumerate(sections) if s['flags'] & 2 and s['size']
                 and s['name'] not in ('.reginfo', '.MIPS.abiflags')]
    table_index = None
    if unit.table:
        tables = [(i, s) for i, s in allocated if s['name'] == '.rodata' and s['type'] == 1]
        pad = matching.unowned_alignment_pad(unit.table)
        if (len(tables) != 1 or tables[0][1]['size'] != unit.table['size'] + pad
                or any(tables[0][1]['data'][unit.table['size']:])):
            return 'unsupported read-only extent'
        tables[0][1]['data'] = tables[0][1]['data'][:unit.table['size']]
        table_index = tables[0][0]
        allocated.remove(tables[0])
    if len(allocated) != 1:
        return 'multiple or missing sections'
    index, section = allocated[0]
    if unit.table and not local_table(elf, table_index, index, unit.size, unit):
        table = sections[table_index]
        if (pad or table['data'][-4:] != bytes(4)
                or not switch_tail(unit.path.with_suffix('.s').read_text(), unit.table['size'])):
            return 'unsupported read-only relocations'
        table['data'] = table['data'][:-4]
        if not local_table(elf, table_index, index, unit.size, unit):
            return 'unsupported read-only relocations'
        unit.table = dict(unit.table, size=unit.table['size'] - 4, excluded_tail=4)
    if section['type'] != 1 or section['name'] not in (('.text',) if unit.code else ('.data', '.sdata', '.rdata', '.rodata')):
        return 'unsupported storage'
    content = section['data']
    if unit.bank == 'MAIN' and unit.name in EDGE_GROUP_LABELS:
        if any(off + 8 > len(content) or struct.unpack_from('<II', content, off) != (value, 0xfffff800)
               for off, value in unit.numeric.items()):
            raise ValueError('Unexpected paired friendly edge limits: ' + unit.name)
    if unit.name == 'D_80102F48' and unit.bank == 'MAIN':
        if any(struct.unpack_from('<I', content, off)[0] != value or
               struct.unpack_from('<I', content, off + 16)[0] != 0x7fffffff
               for off, value in unit.numeric.items()):
            raise ValueError('Unexpected paired camera limits')
    if not unit.size <= len(content) < unit.size + 16 or any(content[unit.size:]) or (
            not unit.code and len(content) != unit.section_size):
        return 'extent mismatch'
    labels = {s['name']: s for s in elf['symbols'] if s['section'] == index and s['binding'] == 1}
    symbol = labels.get(unit.name)
    if (not symbol or symbol['value'] or (unit.code and (symbol['type'] != 2 or symbol['size'] != unit.size))):
        return 'provider label mismatch'
    imports, relocated, calls = set(), set(), {}
    for rel in sections:
        if unit.table and rel['name'] == '.rel.rodata':
            continue
        if rel['type'] not in (4, 9) or rel['name'] == '.rel.pdr':
            continue
        if rel['name'] != '.rel' + section['name'] or rel['type'] != 9:
            return 'unsupported relocation section'
        for offset, info in struct.iter_unpack('<II', rel['data']):
            symbol = elf['symbols'][info >> 8]
            kind = info & 255
            if offset + 4 > unit.size or offset % 4 or kind not in ((4, 5, 6, 7) if unit.code else (2,)):
                return 'unsupported relocation'
            relocated.add(offset)
            word = struct.unpack_from('<I', content, offset)[0]
            if kind == 4:
                addend = (word & 0x3ffffff) << 2
                if not symbol['section'] and word == 0x0c000000:
                    calls[offset] = symbol['name']
            elif kind == 2:
                addend = word
            else:
                addend = struct.unpack_from('<h', content, offset)[0] << (16 if kind == 5 else 0)
            if not symbol['section']:
                # GsGetLw pops stack[depth - 1] only while depth is positive.
                if (unit.name == 'GsGetLw' and symbol['name'] == 'DSTACK' and kind == 6
                        and addend == -4 and offset == 0x228
                        and struct.unpack_from('<II', content, 0x21c) == (0x1a200020, 0x00111080)
                        and struct.unpack_from('<III', content, 0x228) == (0x2463fffc, 0x00438021, 0x8e050000)
                        and struct.unpack_from('<II', content, 0x294) == (0x2610fffc, 0x1e20ffe5)):
                    addend = 0
                    unit.widths['DSTACK', 0] = 128
                if (unit.name == '_SpuSetAnyVoice' and symbol['name'] == '_spu_RQ' and kind == 6
                        and addend == -392 and spu_queue_index(content, offset)):
                    addend = 12
                    unit.widths['_spu_RQ', addend] = 8
                if (unit.name == 'CdSearchFile' and symbol['name'] == '__sf_sdk_80125478'
                        and kind == 6 and offset == 0x870 and addend == 9216
                        and struct.unpack_from('<III', content, offset) == (0x24422400, 0x0202102b, 0x1440ffb2)):
                    # SLTU compares against the exclusive end; it needs the
                    # buffer provider, not a byte of the next allocation.
                    addend = 0
                if (unit.bank == 'TITLE' and unit.name == 'TitleBuildSlotMenu'
                        and symbol['name'] == 'sf_title_slot_levels_8014B470'
                        and kind == 6 and offset == 0x40 and addend == -4
                        and word == 0x24e7fffc and struct.unpack_from('<I', content, 0x54)[0] == 0x24e70004
                        and struct.unpack_from('<I', content, 0x78)[0] == 0x8ce20000):
                    # See title_slot_storage. Require the entire five-word
                    # provider and leave the compiler's -4 relocation intact.
                    addend = 0
                    unit.widths[symbol['name'], 0] = 20
                if (unit.name == 'SoundSeqCallback' and symbol['name'] == 'SfByte_80116868'
                        and kind == 6 and midi_index(content, offset, addend)):
                    addend = 0
                if (unit.name == 'CASGetHipMotion' and symbol['name'] == 'SfCasHipTable'
                        and kind == 6 and offset == 0x224 and addend == -4
                        and content[0x21c:0x230] == struct.pack(
                            '<5I', 0x00151880, 0x3c020000, 0x2442fffc, 0x08000098, 0x00621021)):
                    # Return base + 4 * (frame - 1); no load from base - 4.
                    addend = 0
                if (unit.name == 'AnimateProcess' and symbol['name'] == 'SfAnimateSlots'
                        and kind == 6 and offset == 0x354 and addend == 7 * 96 + 12
                        and content[offset:offset + 16] == struct.pack(
                            '<4I', 0x244202ac, 0x0282102a, 0x1440ff39, 0x26730060)):
                    # Only the comparison uses the end address plus 12. Keep
                    # the relocation intact; require the full slot pool.
                    addend = 0
                    unit.widths['SfAnimateSlots', 0] = 7 * 96
                if (unit.bank == 'MAIN' and unit.name == 'EGSDeviceControllerPoll' and kind == 6
                        and symbol['name'] == 'SfData_80122478' and offset in (0xf0, 0xfc, 0x108)):
                    # Keep the original LO16 addend and validate both indexed
                    # destinations. Neither store addresses the preceding array.
                    addend, second = pad_clear_destinations(content, offset, addend)
                    imports.add((symbol['name'], kind, second))
                if (unit.bank == 'MAIN' and unit.name == 'EGSDeviceControllerPoll'
                        and symbol['name'] == 'SfData_80122658' and kind == 6 and offset == 0xd8):
                    unit.widths[symbol['name'], 0] = 2 * 34
                if (unit.bank == 'MAIN' and symbol['name'] == '__sf_bss_80128dcc'
                        and kind == 6 and addend == -12 and camera_pointer_pair(unit.name, content, offset)):
                    # LA derives a pointer from the owned frame. The signed
                    # displacement remains in the assembler's relocation.
                    addend = 0
                    unit.widths[symbol['name'], 0] = 4
                if (unit.bank == 'MAIN' and kind == 6 and addend == -4 and symbol['name'] == '__sf_bss_8012dfdc'
                        and (unit.name, offset) in (('SortHMDs', 0x1c8), ('EGSDisplaySort', 0xc90))
                        and struct.unpack_from('<2I', content, offset - 4) == (0x3c030000, 0x2463fffc)):
                    # The relocation computes the address used for the stride,
                    # and each proven slot field must survive closure.
                    addend = 0
                    unit.widths[symbol['name'], 0] = 4
                if (unit.bank == 'MAIN' and unit.name == 'EGSDisplaySort' and kind == 6 and addend == -6
                        and offset == 0x754 and symbol['name'] == '__sf_bss_8012d792'
                        and struct.unpack_from('<3I', content, 0x750) == (0x3c020000, 0x2442fffa, 0x16020069)):
                    addend = 0
                    unit.widths[symbol['name'], 0] = 2
                if (unit.bank == 'MAIN' and unit.name in CAS_FLAG_USES and kind == 6 and addend == -1
                        and symbol['name'] == '__sf_bss_80119441'):
                    _, site, pattern = CAS_FLAG_USES[unit.name]
                    start = site + 4 - 4 * len(pattern)
                    if offset != site or struct.unpack_from(f'<{len(pattern)}I', content, start) != pattern:
                        return 'unexpected pending CAS access'
                    addend = 0
                imports.add((symbol['name'], kind, addend))
                if kind in (6, 7):
                    ref = symbol['name'], addend
                    unit.widths[ref] = max(unit.widths.get(ref, 1), WIDTH.get(word >> 26, 1))
            elif symbol['section'] == table_index:
                if kind not in (5, 6) or not 0 <= symbol['value'] + addend < unit.table['size']:
                    return 'invalid local table reference'
            elif symbol['section'] != index or not 0 <= symbol['value'] + addend < unit.size:
                return 'nonresident relocation'
    # A fixed RAM literal is not a dependency satisfied by the linker.
    for offset in range(0, unit.size - 3, 4):
        if offset in relocated:
            continue
        word = struct.unpack_from('<I', content, offset)[0]
        if unit.code:
            opcode = word >> 26
            # SNMAIN maps the stack to KSEG0 after subtracting eight from the RAM size.
            if (unit.name == '__SN_ENTRY_POINT' and unit.bank == 'MAIN' and unit.start == 0x800e3da4
                    and unit.size == 168 and offset == 0x34 and unit.row.get('module') == 'SNMAIN'
                    and [(site, info & 255, elf['symbols'][info >> 8]['name'])
                         for section in sections if section['name'] == '.rel.text'
                         for site, info in struct.iter_unpack('<II', section['data']) if 0x24 <= site < 0x3c]
                    == [(0x24, 5, '_ramsize'), (0x28, 6, '_ramsize')]
                    and struct.unpack_from('<6I', content, 0x24) ==
                    (0x3c020000, 0x8c420000, 0, 0x2042fff8, 0x3c088000, 0x0048e825)):
                continue
            # Only the switched startup proof accepts this original numeric
            # heap limit. The loader's initial stack lies in that last page.
            if (startup_stack == struct.pack('<II', 0x801ffff0, 0)
                    and unit.bank == 'MAIN' and unit.name == 'SysInit' and unit.start == 0x80014d6c
                    and unit.size == 560 and offset == 0x24 and calls.get(0x28) == 'EGSMemInit'
                    and struct.unpack_from('<III', content, 0x24) == (0x3c04801f, 0x0c000000, 0x3484f000)):
                continue
            if word == 0x3c018000 and divide_guard(content, offset):
                continue
            if opcode == 15 and word & 0xffff in (0x8000, 0x801f) and state_sentinel(unit.name, content, offset):
                continue
            if (unit.name == 'ParticleUpdateFireLight' and offset == 0xe8 and word == 0x3c028000
                    and struct.unpack_from('<I', content, 0xec)[0] == 0x00c23025
                    and calls.get(0x118) == 'EGSDisplayPointSourceParams'):
                continue
            # CollisionGobjBasicInit's floor argument is -INT_MAX.
            if (word == 0x3c058000 and (unit.name, offset) in (
                    ('MovementGobjTeleport', 0x74), ('CollisionGobjInit', 0x30), ('PlayerInit', 0x2bc),
                    ('NPCInitSlot', 0x110))
                    and struct.unpack_from('<I', content, offset + 4)[0] == 0x34a50001
                    and (calls.get(offset + 0x1c) == 'sf_iplinit_CollisionGobjBasicInit'
                         if unit.name == 'PlayerInit' else calls.get(offset + 0x18) == 'CollisionGobjBasicInit')):
                continue
            # Paired limits for the camera transition coordinates.
            if (unit.name == 'CameraSetMode' and offset == 0x60
                    and struct.unpack_from('<5I', content, offset) ==
                    (0x3c138000, 0x0000b021, 0x36730001, 0x3c127fff, 0x3652ffff)
                    and struct.unpack_from('<II', content, 0xe8) == (0xae1300bc, 0xae13009c)):
                continue
            if (opcode == 15 and word & 0xffff == 0x8000 and unit.row.get('library') == 'LIBMATH.LIB'
                    and math_high_bit(unit.name, content, offset)):
                continue
            if opcode == 15 and word & 0xffff == 0x8000 and draw_packet_segment(unit, content, offset):
                continue
            if (unit.name == 'SetDrawMove' and offset == 0x30 and word == 0x3c028000
                    and struct.unpack_from('<I', content, offset + 4)[0] == 0xad020008):
                continue
            if opcode == 15 and word & 0xffff == 0x8000 and spu_allocation_flag(unit.name, content, offset):
                continue
            if word == 0x3c078000 and cas_done_event(unit, offset, content, elf):
                continue
            if word == 0x3c028000 and movie_reset_bit(unit, content, offset, imports):
                continue
            # VSync masks the field bit of the XOR; VM_SEQ multiplies by a reciprocal.
            if (unit.name == 'VSync' and offset == 0x108 and word == 0x3c048000
                    and struct.unpack_from('<II', content, 0x114) == (0x02021026, 0x00441024)):
                continue
            if (unit.name == '_SsVmSetSeqVol' and offset == 0xc0 and word == 0x3c148002
                    and struct.unpack_from('<I', content, 0xc4)[0] == 0x36940009
                    and struct.unpack_from('<I', content, 0x4ac)[0] == 0x00540018):
                continue
            # DMA compares the masked interrupt flags; GPU packs bit 31 with RGB.
            if (unit.name == 'startIntrDMA' and offset == 0x140
                    and struct.unpack_from('<4I', content, offset - 8) ==
                    (0x3c03ff00, 0x00431024, 0x3c038000, 0x10430006)):
                continue
            if (unit.name == 'ClearImage2' and offset == 0x4c
                    and struct.unpack_from('<5I', content, offset - 8) ==
                    (0x321000ff, 0x00108200, 0x3c028000, 0x02028025, 0x02308825)):
                continue
            # The numerator is 2^31, consumed by DIVU before MFLO replaces t3.
            if (unit.name == 'EGSMathFIXDiv' and offset == 0x50 and word == 0x3c0b8000
                    and struct.unpack_from('<I', content, offset + 4)[0] == 0x0165001b):
                continue
            if (opcode in (2, 3) or (opcode == 15 and 0x8000 <= word & 0xffff <= 0x8020)
                    or ((opcode >= 32 or opcode in (8, 9, 13)) and (word >> 21) & 31 == 28)):
                return 'fixed address instruction'
        elif 0x80000000 <= word < 0x80200000 and unit.numeric.get(offset) != word:
            return 'possible fixed data pointer'
    obj = bytearray(unit.path.read_bytes())
    shoff = struct.unpack_from('<I', obj, 32)[0]
    stride = struct.unpack_from('<H', obj, 46)[0]
    if unit.code:
        struct.pack_into('<I', obj, shoff + index * stride + 20, unit.size)
    if unit.table:
        struct.pack_into('<I', obj, shoff + table_index * stride + 20, unit.table['size'])
    output.write_bytes(obj)
    return imports


CHOPPER_NPC = 'sf_chopper_npc_8014B9D8'


def bind_chopper_npc(units, imports, scopes, targets):
    """Place the NPC pointer exactly at the end of initialized CHOPPER data."""
    bounds, = (s['storage_bounds'] for s in scopes if s['id'] == 'CHOPPER')
    names = {units[k].name: k for k in imports if units[k].bank == 'CHOPPER'}
    key = names['ChopperObjectInit']
    last = names['D_CHOPPER_8014B9D0']
    caller, end = units[key], units[last]
    symbol = CHOPPER_NPC
    if (not bounds or bounds[0] != 0x8014b9d8 or end.code or end.storage or end.padding
            or end.size != 8 or end.start + end.size != bounds[0]
            or caller.bindings.get(symbol) != bounds[0]):
        raise ValueError('Invalid CHOPPER NPC boundary')
    elf = read_elf(caller.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    pairs = [(off, info & 255, struct.unpack_from('<I', code, off)[0])
             for off, info in struct.iter_unpack('<II', rel)
             if elf['symbols'][info >> 8]['name'] == symbol]
    refs = {(symbol, 5, 0), (symbol, 6, 0), (symbol, 6, 36), (symbol, 6, 56)}
    if (pairs != [(0x210, 5, 0x3c020000), (0x214, 6, 0x24420000),
                  (0x294, 5, 0x3c010000), (0x298, 6, 0xac220024),
                  (0x2a4, 5, 0x3c010000), (0x2a8, 6, 0xa42b0038)]
            or {r for r in imports[key] if r[0] == symbol} != refs):
        raise ValueError('Unexpected CHOPPER NPC relocation')
    check_storage_words(targets, 'CHOPPER', caller.name, 0x210, 0x3c028015, 0x2442b9d8, 0x3c018015,
                        0xac20bb44, 0x3c018015, 0xac20bb48, 0x3c018015, 0xac20bb4c, 0x3c018015,
                        0xac20bb74, 0x3c018015, 0xac20bb7c, 0xac82001c)
    required = {last}
    for displacement, site, width in ((36, 0x298, 4), (56, 0x2a8, 2)):
        address = bounds[0] + displacement
        matches = [k for k in names.values() if units[k].storage and units[k].start == address
                   and units[k].size == width and address + width <= bounds[1]
                   and units[k].row.get('witness') == ('CHOPPER', caller.name, site, symbol)]
        if len(matches) != 1:
            raise ValueError('Missing CHOPPER NPC field')
        required.add(matches[0])
    # Keep all three original relocation pairs. The pointer itself has no
    # storage claim. Only the timer word and rate halfword are accessed.
    caller.npc_boundary = last
    caller.peers.update(required)
    imports[key] -= refs


def bind_init_size(units, imports, scopes):
    """ClearHeapBelow subtracts the overlay length in words, not a RAM pointer."""
    scope, = (s for s in scopes if s['id'] == 'INIT')
    base, size = integer(scope['load_address']), integer(scope['file_size'])
    first, = (k for k in imports if units[k].bank == 'INIT' and units[k].start == base)
    last, = (k for k in imports if units[k].bank == 'INIT' and units[k].start + units[k].size == base + size)
    key, = (k for k in imports if units[k].bank == 'INIT' and units[k].name == 'ClearHeapBelow')
    caller = units[key]
    symbol = 'SfAbs_00009038'
    absolute, = caller.row['absolute_symbols']
    if (absolute['name'] != symbol or integer(absolute['value']) != size or
            any(units[k].code or units[k].storage for k in (first, last))):
        raise ValueError('Invalid INIT file boundaries')
    elf = read_elf(caller.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == symbol]
    if (refs != [(0x1c, 5), (0x20, 6)] or
            struct.unpack_from('<4I', code, 0x1c) != (0x3c020000, 0x24420000, 0x00021082, 0x00822023)):
        raise ValueError('Unexpected INIT length computation')
    # Retain both relocations. Their linker expression requires the real
    # boundary objects to survive closure and table pruning.
    imports[key].remove((symbol, 5, 0))
    imports[key].remove((symbol, 6, 0))
    caller.init_bounds = first, last
    caller.peers.update(caller.init_bounds)


def subway_objective_setter(unit, folder):
    """Disambiguate one overlay import from MAIN's adjacent movie setter."""
    old, new = 'LevelSetObjectiveInstructionsCallback', 'sub_8001747C'
    if unit.bindings.get(old) != 0x8001747c or new in unit.bindings:
        raise ValueError('Unexpected SUBWAY objective setter binding')
    elf = read_elf(unit.path)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == old]
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    if refs != [(8, 4)] or struct.unpack_from('<II', code, 8) != (0x0c000000, 0x00002021):
        raise ValueError('Unexpected SUBWAY objective setter call')
    path = folder / 'subway-objective.o'
    subprocess.run(['mipsel-linux-gnu-objcopy', '--redefine-sym', f'{old}={new}', unit.path, path], check=True)
    unit.path = path
    unit.bindings[new] = unit.bindings.pop(old)


LEVEL_CLASSES = {
    'BASEEXT': (('D_80149A64', 'SPOTLIGHTObjDispatch', (22,)),
                ('D_80149790', 'ALERTLIGHTObjDispatch', (110,))),
    'WHOUSE': (('D_80147E68', 'WhousePlatformObjDispatch', (23,)),),
    'MUSEUM': (('D_8014797C', 'TGTMUSEUMObjDispatch', (67,)),),
    'MUSEUM2': (('D_801478C8', 'TGTMUSEUM2ObjDispatch', (114,)),),
}


STATE_CLASSES = (
    ('CHOPPER', 'D_8014A738', 'CHOPPERObjDispatch', 3),
    ('CAVE', 'D_8014960C', 'FALLINGObjDispatch', 15),
    ('SUBWAY', 'D_80147144', 'TRAINObjDispatch', 30),
    ('SUBWAY3', 'D_80146F10', 'TRAIN3ObjDispatch', 31),
    ('PARK2', 'D_80147004', 'BOSSObjDispatch', 60),
    ('BASEEXT', 'D_8014A098', 'BaseextAlarmBoxObjDispatch', 125),
    *((bank, alias, name, slot) for bank, entries in LEVEL_CLASSES.items()
      for alias, name, slots in entries for slot in slots),
)


PARK_IMPORTS = {
    ('MenuApplyCheatCode', 'sf_subway_zoom_object_80149B04'): 'SUBWAY',
    ('MainLoop', 'MenuExecute'): 'MENU',
    ('MainLoop', 'SfOvlEntry_80149CF4'): 'TITLE',
    ('__sf_main_menu', 'MenuExecute'): 'MENU',
    ('PlayerFootCB', 'SfOvlEntry_80148804'): 'PARK',
    **{('D_801028A4', alias): bank for bank, alias, _, _ in STATE_CLASSES},
    ('SysSaveScreen', 'TitleSaveScreen'): 'TITLE',
    ('SfSysStateApply', 'SfStateOverlayBase_80146630'): 'TITLE',
    ('SysStreamTextureCacheOverlay', 'SfOverlayLoadBase'): 'TITLE',
    ('SysLoadOverlay', 'SfOverlayLoadBase'): 'TITLE',
    ('DamageGOBJ', 'SfOvlEntry_80146A5C'): 'PARK2',
    ('sub_800447E4', 'SfOvlEntry_80146DE8'): 'TITLE',
    ('NPCLosCheck', 'ChopperTargeting'): 'CHOPPER',
    ('NPCGenerate', 'chopperPos'): 'CHOPPER',
    ('TGTObjDispatch', 'SfOvlEntry_801468D8'): 'PARK2',
    ('TGTObjDispatch', 'SfOvlEntry_80146958'): 'PARK2',
    ('INTERACTObjDispatch', 'SfOvlEntry_80148BD4'): 'BASEEXT',
    ('INTERACTObjDispatch', 'SfOvlEntry_80148B58'): 'BASEEXT',
    ('INTERACTObjDispatch', 'SfOvlEntry_80148588'): 'CAVE',
    ('ParticleUpdate', 'SfOvlEntry_8014AB64'): 'BASEEXT',
    ('NPCIQEveryFrame', 'SfOvlEntry_8014AB64'): 'BASEEXT',
    ('ParticleUpdate', 'SfOvlEntry_8014AC70'): 'CHOPPER',
    ('NPCIQEveryFrame', 'SfOvlEntry_8014AC70'): 'CHOPPER',
    ('D_8010C83C', 'D_801480E4'): 'PARK',
    ('D_8010C83C', 'D_8014A5D0'): 'BASEEXT',
}


def provider_ranges(units, banks):
    """Reject overlaps within every physically co-resident image."""
    groups = defaultdict(list)
    for k, u in units.items():
        lo, hi = u.start, u.start + u.size
        if banks:
            if ('MENU' in banks and u.bank not in ('MENU', 'MOVIE')
                    and lo < 0x80146630 and hi > 0x8013d630):
                raise ValueError('Resident provider occupies the cache slot: ' + u.name)
            if u.bank == 'MENU' and u.bank in banks:
                if not 0x8013d630 <= lo < hi <= 0x80146630:
                    raise ValueError('Provider outside the menu slot: ' + u.name)
            elif u.bank in banks:
                if not 0x80146630 <= lo < hi <= 0x8014c0a8:
                    raise ValueError('Provider outside the level slot: ' + u.name)
            elif lo < 0x8014c0a8 and 0x80146630 < hi:
                raise ValueError('Resident provider occupies the level slot: ' + u.name)
        groups[u.bank if u.bank in banks else None].append((lo, hi, k))
    starts = {}
    for bank, spans in groups.items():
        spans.sort()
        if any(a[1] > b[0] for a, b in zip(spans, spans[1:])):
            raise ValueError('Overlapping providers')
        starts[bank] = [lo for lo, _, _ in spans]

    def owner_at(address, bank):
        if address is not None:
            group = bank if banks and 0x80146630 <= address < 0x8014c0a8 else None
            if bank == 'MENU' and 'MENU' in banks and 0x8013d630 <= address < 0x80146630:
                group = 'MENU'
            i = bisect_right(starts.get(group, ()), address) - 1
            if i >= 0 and address < groups[group][i][1]:
                return groups[group][i][2]
        return None
    return owner_at


def close(units, imports, trace=None, *, banks=()):
    """Resolve aliases only inside an actual input span, then prune missing providers to a fixed point."""
    labels = {}
    owner_at = provider_ranges(units, banks)
    for key, unit in units.items():
        if unit.name in labels:
            raise ValueError('Duplicate provider: ' + unit.name)
        labels[unit.name] = (key, unit.start)

    edges, missing, aliases = defaultdict(set), {}, {}

    def reject(key, name, address=None, displacement=0):
        missing[key] = name
        if trace is not None:
            trace['failures'][key].add((name, address, displacement))

    if trace is not None:
        trace.update(edges=edges, failures=defaultdict(set))
    for key, unit in units.items():
        if not unit.peers <= units.keys():
            reject(key, 'incomplete section')
        else:
            edges[key].update(unit.peers)
        for name, kind, addend in sorted(imports[key]):
            address = unit.bindings.get(name)
            peer = None
            if address is None and name in unit.bindings:
                if unit.bank not in ('MAIN', 'INIT') and unit.code and kind == 4 and not addend:
                    peer = next((r for r in unit.row.get('external_functions', ())
                                 if r['name'] == name and r.get('bank') == 'INIT'), None)
                if peer is None:
                    reject(key, name)
                    continue
                address = integer(peer['address'])
            scope = unit.bank if unit.bank in banks else (
                PARK_IMPORTS.get((unit.name, name)) if banks and unit.bank == 'MAIN' else None)
            if banks and unit.bank == 'INIT':
                scope = unit.level_imports.get(name)
            if unit.bank == 'MENU' and 'MENU' in banks and name == 'sf_subway_zoom_object_80149B04':
                scope = PARK_IMPORTS.get((unit.name, name))
            if name in labels:
                owner, value = labels[name]
                if unit.bank not in banks and units[owner].bank in banks and scope != units[owner].bank:
                    reject(key, name, address, addend)
                    continue
                if address is not None and address != value:
                    reject(key, name, address, addend)
                    continue
            else:
                owner = owner_at(address, scope)
                if owner is None:
                    reject(key, name, address, addend)
                    continue
                if aliases.setdefault(name, (owner, address)) != (owner, address):
                    raise ValueError('Conflicting alias: ' + name)
                value = address
            provider = units[owner]
            if unit.bank not in ('MAIN', 'INIT') and (provider.bank == 'INIT') != (peer is not None):
                reject(key, name, address)
                continue
            target = owner
            internal = unit.row.get('library') and owner in unit.peers
            if kind == 4 and (not provider.code or (value + addend != provider.start and not internal)):
                reject(key, name, value + addend)
                continue
            if not provider.start <= value + addend < provider.start + provider.size:
                # An array's reviewed labels can split its storage. Require actual
                # data at both ends of a displaced reference in the same bank.
                target = owner_at(value + addend, provider.bank)
                if (provider.code or target is None or units[target].code or
                        units[target].bank != provider.bank):
                    reject(key, name, value + addend)
                    continue
                edges[key].add(target)
            if units[target].storage and value + addend + unit.widths.get((name, addend), 1) > (
                    units[target].start + units[target].size):
                reject(key, name, value + addend)
                continue
            edges[key].add(owner)
    active = set(units) - missing.keys()
    while True:
        lost = {k for k in active if not edges[k] <= active}
        if not lost:
            break
        for key in lost:
            missing[key] = units[min(edges[key] - active)].name
        active -= lost
    used = {name for k in active for name, _, _ in imports[k]}
    return sorted(active), {n: v for n, v in aliases.items() if n in used}, missing


def check_map(text, units, keys):
    """Cross-check the actual GNU ld input contributions, independent of output labels."""
    entries = re.findall(r'^ +\.(text|data|rodata|bss)\s+(0x\w+)\s+(0x\w+)\s+(\d+)\.o$', text, re.M)
    actual = sorted((int(key), kind, int(addr, 16), int(size, 16))
                    for kind, addr, size, key in entries if int(size, 16))
    expected = sorted((key, 'bss' if units[key].storage else 'text' if units[key].code else 'data',
                       units[key].start, units[key].section_size)
                      for key in keys)
    expected.extend((k, 'rodata', integer(units[k].table['address']), units[k].table['size'])
                    for k in keys if units[k].table)
    if actual != sorted(expected):
        raise ValueError('Link map provider or extent mismatch')


def select_providers(units, imports, trace=None, *, banks=()):
    """Prefer a closed compiler switch table over a second data view of its words."""
    keys, aliases, missing = close(units, imports, trace, banks=banks)
    tables = {k: (integer(units[k].table['address']), units[k].table['size'])
              for k in keys if units[k].table}
    duplicates = {k for k in keys if not units[k].code and not units[k].storage
                  and any(units[k].start < addr + size and addr < units[k].start + units[k].size
                          for h, (addr, size) in tables.items() if not banks or units[h].bank == units[k].bank)}
    if banks:
        owned = defaultdict(list)
        for k, (lo, size) in tables.items():
            bank = units[k].bank
            if bank in banks:
                first, end = (0x8013d630, 0x80146630) if bank == 'MENU' else (0x80146630, 0x8014c0a8)
                if not first <= lo < lo + size <= end:
                    raise ValueError('Switched table outside level slot')
                owned[bank].append((lo, lo + size))
        for bank, spans in owned.items():
            spans.sort()
            if any(a[1] > b[0] for a, b in zip(spans, spans[1:])):
                raise ValueError('Overlapping switched tables')
    if duplicates:
        keys, aliases, missing = close({k: u for k, u in units.items() if k not in duplicates}, imports, trace, banks=banks)
        if not tables.keys() <= set(keys):
            raise ValueError('Switch table depends on overlapping data')
        missing.update(dict.fromkeys(duplicates, 'overlapping compiler table'))
    return keys, aliases, missing


STATE_HEADERS = {'TITLE': ('titleOverlayId', 21), 'PARK2': ('park2OverlayId', 17), 'CHOPPER': ('chopperOverlayId', 12),
                 'BASEEXT': ('baseextOverlayId', 9), 'PARK': ('parkOverlayId', 16), 'CAVE': ('caveOverlayId', 11),
                 'SUBWAY': ('subwayOverlayId', 13), 'SUBWAY3': ('subway3OverlayId', 15),
                 'WHOUSE': ('whouseOverlayId', 20), 'MUSEUM': ('museumOverlayId', 18),
                 'MUSEUM2': ('museum2OverlayId', 19), 'LEVSPEC': ('levspecOverlayId', 8),
                 'CATACOMB': ('catacombOverlayId', 10), 'SUBWAY2': ('subway2OverlayId', 14)}


def link(folder, bank, units, imports, targets, gp, trace=None, borrowed=(), packet_end=None, cache_bounds=None):
    parked = bank == 'PARK2-state'
    if parked:
        # TITLE owns the shared loader address. The other headers are
        # independent image markers, never providers for address aliases.
        headers = {}
        for owner, (name, value) in STATE_HEADERS.items():
            headers[owner], = (k for k, u in units.items() if u.bank == owner and u.name == name)
        low = {}
        if any(u.bank == 'MENU' for u in units.values()):
            for owner, name, value in (('MOVIE', 'movieOverlayId', 7), ('MENU', 'menuOverlayId', 6),
                                       ('TCACHE', 'tcacheOverlayId', 5)):
                low[owner], = (k for k, u in units.items() if u.bank == owner and u.name == name)
                u = units[low[owner]]
                if (u.start != 0x8013d630 or u.size != 4 or u.code or u.storage
                        or targets[owner, name] != struct.pack('<I', value)):
                    raise ValueError('Unexpected cache identifier')
        markers = set(headers.values()) - {headers['TITLE']}
        if low:
            if any(u.bank == 'TCACHE' and k != low['TCACHE'] for k, u in units.items()):
                raise ValueError('Unexpected texture cache input')
            markers.update(set(low.values()) - {low['MOVIE']})
        active = {k: u for k, u in units.items() if k not in markers}
        marker_names = {units[k].name for k in markers}
        if (any(imports[k] or units[k].peers for k in markers) or
                any(r[0] in marker_names for k in active for r in imports[k])):
            raise ValueError('Unexpected switched header dependencies')
        keys, aliases, missing = select_providers(active, imports, trace, banks=(*STATE_HEADERS, 'MENU') if low else STATE_HEADERS)
        keys.extend(sorted(markers))
        if trace is not None:
            trace['edges'].update({k: set() for k in markers})
        for owner, k in headers.items():
            _, value = STATE_HEADERS[owner]
            u = units[k]
            if (u.start != 0x80146630 or u.size != 4 or u.code or u.storage
                    or targets[u.bank, u.name] != struct.pack('<I', value)):
                raise ValueError('Unexpected overlay identifier')
    else:
        keys, aliases, missing = select_providers(units, imports, trace)
    if borrowed:
        # An excluded caller must not leave unused copies of INIT in the image.
        clients = [k for k in keys if units[k].bank == bank]
        needed = init_dependencies(units, clients, imports, set(borrowed), trace['edges'])
        unused = set(borrowed) - set(needed)
        keys = [k for k in keys if k not in unused]
        used = {name for k in keys for name, _, _ in imports[k]}
        aliases = {n: ref for n, ref in aliases.items() if n in used}
    if len(keys) < 2:
        raise ValueError('No joint link for ' + bank)
    lines = [f'_gp = {gp};', 'SECTIONS {']
    bounds = [units[k].init_bounds for k in keys if units[k].init_bounds]
    if bounds:
        (first, last), = bounds
        lines.append(f'SfAbs_00009038 = ADDR(.u{last}) + SIZEOF(.u{last}) - ADDR(.u{first});')
    if bank in ('STATE-call', 'MOVIE-state', 'TITLE-game', 'DOOR-post', 'PARK2-state') and (packet_end is None or cache_bounds is None):
        raise ValueError('Missing state boundaries')
    if packet_end is not None:
        if (bank not in ('INIT-call', 'STATE-call', 'MOVIE-state', 'TITLE-game', 'DOOR-post', 'PARK2-state') or not bounds or packet_end != last
                or units[first].start != 0x8014c0a8 or units[last].start + units[last].size != 0x801550e0):
            raise ValueError('Invalid INIT packet boundary')
    if cache_bounds is not None:
        cache, level = cache_bounds
        if (bank not in CACHE_HEADERS or cache not in keys or level not in keys
                or (units[cache].bank, units[cache].name) != cache_header(bank)
                or (units[level].bank, units[level].name) != CACHE_HEADERS[bank]
                or units[cache].start != BSS_END or units[level].start != BSS_END + 0x9000
                or any(units[k].storage or units[k].code for k in cache_bounds)):
            raise ValueError('Invalid texture cache boundaries')
        lines.append(f'_tcache_size = ADDR(.u{level}) - ADDR(.u{cache});')
        if bank == 'DISPLAY-call' or (parked and any(units[k].name == 'EGSDisplaySubdividePolys' for k in keys)):
            midpoint = units[cache].start + (units[level].start - units[cache].start) // 2
            # The packet workspace is transient. Each cache overlay uses the same RAM
            # in a different phase and cannot provide either packet pointer.
            if any(units[k].start <= midpoint < units[k].start + units[k].size for k in keys
                   if not parked or units[k].bank not in low):
                raise ValueError('Overlapping display packet midpoint')
            lines.append(f'SfSubdividePacketsB = ADDR(.u{cache}) + (_tcache_size / 2);')
    if parked and any(units[k].name == 'ENTEROverlay' for k in keys):
        camera, = (k for k in keys if units[k].bank == 'MAIN' and units[k].start == 0x8012d795
                   and units[k].size == 2 and units[k].storage)
        lines.append(f'sf_enter_camera_8012D78C = ADDR(.u{camera}) - 9;')
    startup = parked and any(units[k].name == '__SN_ENTRY_POINT' for k in keys)
    if startup:
        lines.insert(0, 'ENTRY(__SN_ENTRY_POINT)')
        bss, = (k for k in keys if units[k].storage and units[k].bank == 'MAIN' and units[k].start == 0x80116ba8)
        fields, = (units[k] for k in keys if units[k].bank == 'MAIN' and units[k].name == 'D_8010E214')
        size, = struct.unpack_from('<I', targets['MAIN', fields.name], 24)
        if size != 0x26a88 or units[bss].start + size != BSS_END:
            raise ValueError('Unexpected SDK BSS extent')
        lines.append(f'__sf_sn_bss_end = ADDR(.u{bss}) + {size};')
    endings = {packet_end: 'SfData_801550E0'} if packet_end is not None else {}
    for k in keys:
        marker = units[k].npc_boundary
        if marker is not None:
            if (bank not in ('CHOPPER', 'PARK2-state') or marker not in keys or units[marker].bank != 'CHOPPER'
                    or units[k].name != 'ChopperObjectInit' or units[k].bank != 'CHOPPER'):
                raise ValueError('Unexpected CHOPPER boundary owner')
            endings[marker] = CHOPPER_NPC
    assignments = defaultdict(list)
    for name, (key, address) in aliases.items():
        assignments[key].append(f'{name} = . + {address - units[key].start};')
    for key in sorted(keys, key=lambda k: units[k].start):
        u = units[key]
        at = f'AT({u.start:#x}) ' if parked and u.bank == 'INIT' else ''
        if parked and u.bank in headers:
            if not 0x80146630 <= u.start < u.start + u.size <= 0x8014c0a8:
                raise ValueError('Invalid bank extent: ' + u.name)
            if key in markers:
                continue
            if key == headers['TITLE']:
                lines.append('OVERLAY 0x80146630 : NOCROSSREFS AT(0x801c6d80) {')
                for h in headers.values():
                    lines.append(f'.u{h} {{ {" ".join(assignments[h])} {h}.o(.data) }}')
                lines.append('}')
                continue
            # Unique load addresses for the file images only. Runtime
            # references still use the original bank-relative addresses.
            base = 0x801c6d80 + 4 * len(headers) + tuple(headers).index(u.bank) * (0x8014c0a8 - 0x80146630)
            at = f'AT({base + u.start - 0x80146630:#x}) '
        if parked and u.bank in low:
            if not 0x8013d630 <= u.start < u.start + u.size <= 0x80146630:
                raise ValueError('Invalid cache extent: ' + u.name)
            if key in markers:
                continue
            cache_file = 0x801c6d80 + len(headers) * (4 + 0x8014c0a8 - 0x80146630)
            if key == low['MOVIE']:
                lines.append(f'OVERLAY 0x8013d630 : NOCROSSREFS AT({cache_file:#x}) {{')
                for h in low.values():
                    lines.append(f'.u{h} {{ {" ".join(assignments[h])} {h}.o(.data) }}')
                lines.append('}')
                continue
            base = cache_file + 4 * len(low) + tuple(low).index(u.bank) * 0x9000
            at = f'AT({base + u.start - 0x8013d630:#x}) '
        if u.table:
            load = ''
            if parked and u.bank in headers:
                address = integer(u.table['address'])
                load = f'AT({base + address - 0x80146630:#x}) '
            if parked and u.bank in low:
                address = integer(u.table['address'])
                if not 0x8013d630 <= address < address + u.table['size'] <= 0x80146630:
                    raise ValueError('Invalid cache table')
                load = f'AT({base + address - 0x8013d630:#x}) '
            prefix = ''
            if startup and u.name == 'MainLoop':
                # Both empty section lists precede the first read-only byte.
                for section in ('ctors', 'dtors'):
                    label = '__sf_sn_' + section
                    prefix += f'{label} = .; KEEP(*(.{section})) {label}_count = ABSOLUTE((. - {label}) / 4); '
            lines.append(f'.t{key} {u.table["address"]} : {load}SUBALIGN(4) {{ {prefix}{key}.o(.rodata) }}')
        inputs = '.bss' if u.storage else '.text .data .sdata .rodata .rdata'
        lines.append(f'.u{key} {u.start:#x} : {at}SUBALIGN(1) {{ {" ".join(assignments[key])} '
                     f'{key}.o({inputs})' + (f' {endings[key]} = .;' if key in endings else '') + ' }')
    lines.append('/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .gnu.attributes) } }')
    if parked:
        for region in (headers, low):
            exclusive = [(units[k].bank, f'.{kind}{k}') for k in keys if units[k].bank in region
                         for kind in ('ut' if units[k].table else 'u')]
            # One directed constraint per destination covers both directions
            # of every cross-bank pair without constructing a rule per pair.
            sources = {owner: ' '.join(b for other, b in exclusive if other != owner) for owner in region}
            for owner, label in exclusive:
                lines.append(f'NOCROSSREFS_TO({label} {sources[owner]})')
    (folder / (bank + '.ld')).write_text('\n'.join(lines) + '\n')
    subprocess.run(['mipsel-linux-gnu-ld', '--no-undefined', '-T', bank + '.ld', '-Map', bank + '.map',
                    '-o', bank + '.elf', *(f'{k}.o' for k in keys)], cwd=folder, check=True)
    check_map((folder / (bank + '.map')).read_text(), units, keys)
    elf = read_elf(folder / (bank + '.elf'))
    sections = {s['name']: (i, s) for i, s in enumerate(elf['sections']) if s['flags'] & 2 and s['size']}
    expected = {f'.u{k}' for k in keys} | {f'.t{k}' for k in keys if units[k].table}
    if (elf['type'] != 2 or set(sections) != expected
            or any(s['name'] and not s['section'] for s in elf['symbols'])):
        raise ValueError('Unexpected output sections: ' + bank)
    labels = {s['name']: s for s in elf['symbols'] if s['binding']}
    if bounds:
        size = labels['SfAbs_00009038']
        if size['section'] != 0xfff1 or size['value'] != units[last].start + units[last].size - units[first].start:
            raise ValueError('Invalid linked INIT length')
    for owner, symbol in endings.items():
        label = labels[symbol]
        if (label['section'] != sections[f'.u{owner}'][0] or label['size'] != 0
                or label['value'] != units[owner].start + units[owner].size):
            raise ValueError('Invalid linked boundary: ' + symbol)
    if cache_bounds is not None:
        size = labels['_tcache_size']
        if size['section'] != 0xfff1 or size['value'] != units[level].start - units[cache].start:
            raise ValueError('Invalid linked texture cache size')
    if parked and any(units[k].name == 'ENTEROverlay' for k in keys):
        pointer = labels['sf_enter_camera_8012D78C']
        if pointer['section'] != 0xfff1 or pointer['value'] != units[camera].start - 9:
            raise ValueError('Invalid camera selector address')
    if startup:
        entry = (folder / (bank + '.elf')).read_bytes()[24:28]
        if (entry != targets['MAIN', 'exe_start'][:4] or labels['__sf_sn_bss_end']['value'] != BSS_END
                or labels['__sf_sn_bss_end']['section'] != 0xfff1):
            raise ValueError('Invalid SDK entry or heap boundary')
        loop, = (k for k in keys if units[k].name == 'MainLoop')
        for label in ('__sf_sn_ctors', '__sf_sn_dtors'):
            count = labels[label + '_count']
            if (count['section'] != 0xfff1 or count['value'] != 0
                    or labels[label]['section'] != sections[f'.t{loop}'][0] or labels[label]['value'] != 0x80010000):
                raise ValueError('Invalid constructor or destructor range')
    for name, (owner, value) in aliases.items():
        if labels[name]['section'] != sections[f'.u{owner}'][0] or labels[name]['value'] != value:
            raise ValueError('Alias not backed by its provider: ' + name)
    for key in keys:
        u = units[key]
        if u.table:
            _, table = sections[f'.t{key}']
            raw = targets[u.bank, u.name, 'table']
            if u.table.get('excluded_tail'):
                if raw[-4:] != bytes(4):
                    raise ValueError('Nonzero retail switch tail: ' + u.name)
                raw = raw[:-4]
            if (table['type'] != 1 or table['address'] != integer(u.table['address'])
                    or table['data'] != raw):
                raise ValueError('Joint table mismatch: ' + u.name)
        index, section = sections[f'.u{key}']
        if (section['address'] != u.start or section['size'] != u.section_size or
                (u.storage and (section['type'] != 8 or section['flags'] & 7 != 3)) or
                (not u.storage and (section['type'] != 1 or section['data'] != targets[u.bank, u.name][:u.section_size]))):
            raise ValueError('Joint retail mismatch: ' + u.name)
        symbol = labels[u.name]
        if (symbol['section'] != index or symbol['value'] != u.start
                or (u.storage and (symbol['type'] != 1 or symbol['size'] != u.size))):
            raise ValueError('Wrong linked provider: ' + u.name)
    return keys, missing


# Reviewed MAIN relocation sites while INIT is resident. The delay slot is
# part of each check. Identical addresses in other overlays grant no credit.
INIT_CALLS = (
    ('PLAYERObjDispatch',   0x090, 'SfOvlEntry_80153D88',       0x27a50020, 'PlayerInit'),
    ('EFFECTSObjDispatch',  0x208, 'SfOvlEntry_8014F344',       0x00c02021, 'EFFECTSObjInit'),
    ('ROTATINGObjDispatch', 0x12c, 'SfOvlEntry_801502F0',       0x02002021, 'ROTATINGObjInit'),
    ('GENObjDispatch',      0x0b0, 'GENObjInit',                0x02002021, 'InitGENObjInit'),
    ('GLASSObjDispatch',    0x470, 'SfOvlEntry_8014F818',       0x02202821, 'GLASSObjInit'),
    ('LIGHTObjDispatch',    0xa48, 'SfOvlEntry_8014FD78',       0x02002821, 'LIGHTObjInit'),
    ('CAMERAObjDispatch',   0x7f8, 'SfOvlEntry_8015389C',       0x24050001, 'InitAttachObjectPath'),
    ('ObjectFireDispatch',  0x2b0, 'SfInitFireObject_8014F5CC', 0x02202821, 'FIREObjInit'),
    ('sub_80091D08',        0x58c, 'SfOvlEntry_80150E9C',       0x02202821, 'InitConfigureSwitchObject'),
    ('INTERACTObjDispatch', 0x694, 'SfOvlEntry_8014FA84',       0x02202821, 'INTERACTObjInit'),
    ('DOORObjDispatch',     0xa94, 'SfOvlEntry_8014F04C',       0x02802821, 'DOORObjInit'),
    ('TGTObjDispatch',      0xa08, 'SfOvlEntry_80150C64',       0x00052c03, 'TGTObjInit'),
    ('NPCObjDispatch',      0x088, 'SfOvlEntry_8014C94C',       0x00000000, 'LevelCreateGOBJ'),
    ('SWITCHObjDispatch',   0x820, 'SfOvlEntry_8015037C',       0x00052c03, 'SWITCHObjInit'),
    ('ELEVATORObjDispatch', 0x708, 'ELEVATORObjInit',           0x02402821, 'ELEVATORObjInit'),
    ('AUTOPICKUPObjDispatch', 0x468, 'SfOvlEntry_8014EDBC',     0x02002021, 'AUTOPICKUPObjInit'),
    ('NPCGenDispatch',      0x0bc, 'SfOvlEntry_8014C94C',       0x00042403, 'LevelCreateGOBJ'),
    ('LASERObjDispatch',    0x1cc, 'SfOvlEntry_8014FCA0',       0x02002021, 'LASERObjInit'),
    ('EFFECTS2ObjDispatch', 0x208, 'SfOvlEntry_8014F400',       0x02002021, 'InitResetObject'),
)


def overlay_call_bytes(caller, site, symbol, delay, provider, *, named=False):
    elf = read_elf(caller.path)
    text, = (s for s in elf['sections'] if s['name'] == '.text')
    rel, = (s for s in elf['sections'] if s['type'] == 9 and s['name'] == '.rel.text')
    refs = [(off, info & 255, elf['symbols'][info >> 8]) for off, info in struct.iter_unpack('<II', rel['data'])
            if site <= off < site + 8]
    code = text['data'][site:site + 8]
    matches = symbol == provider.name and symbol not in caller.bindings if named else caller.bindings.get(symbol) == provider.start
    if (elf['type'] != 1 or len(refs) != 1 or refs[0][:2] != (site, 4) or refs[0][2]['name'] != symbol
            or refs[0][2]['section'] or refs[0][2]['value'] or not matches
            or struct.unpack('<II', code) != (0x0c000000, delay)):
        raise ValueError('Unexpected MAIN to overlay call relocation')
    return code


# Only complete handlers from the active-bank link can back these class slots.
DISPATCH_CLASSES = (
    ('GENObjDispatch', 'GENObjDispatch', (17, 25, 78)),
    ('D_8002AB2C', 'SfNullObjDispatch', (41,)),
    ('EFFECTSObjDispatch', 'EFFECTSObjDispatch', (54, 83, 117)),
    ('D_8002CE64', 'ROTATINGObjDispatch', (63,)),
)


def word_relocations(table):
    elf = read_elf(table.path)
    data, = (s['data'] for s in elf['sections'] if s['name'] == '.data')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.data')
    refs = defaultdict(list)
    for off, info in struct.iter_unpack('<II', rel):
        symbol = elf['symbols'][info >> 8]
        refs[off].append((symbol['name'], info & 255, symbol['section'], symbol['value']))
    return data, refs


def word_probe(folder, key, table, label, offset, symbol):
    path = folder / f'{key}.o'
    slot = Unit(table.bank, dict(name=label, address=table.start + offset, size=4), path, False,
                {symbol: table.bindings[symbol]})
    asm = f'.data\n.globl {label}\n{label}:\n.word {symbol}\n'
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', path], input=asm.encode(), check=True)
    observed = inspect(slot, path)
    if observed != {(symbol, 2, 0)}:
        raise ValueError('Lost word relocation: ' + label)
    return slot, observed


QUEUED_CLASSES = (
    ('EFFECTS2ObjDispatch', 'EFFECTS2ObjDispatch', (47, 57, 91)),
    ('ObjectFireDispatch', 'ObjectFireDispatch', (16, 37, 39, 48, 90)),
)


def dispatch_inputs(folder, table, first, selected, imports, targets, *, classes=DISPATCH_CLASSES,
                    image='INIT-call.elf', bank='MAIN'):
    """Relink the original R_MIPS_32 words for classes with closed handlers."""
    data, refs = word_relocations(table)
    if table.start != 0x801028a4 or table.size != len(data) or len(data) != 128 * 4:
        raise ValueError('Unexpected object dispatch table')
    rows = []
    for alias, name, slots in classes:
        provider, = (k for k, u in selected.items() if u.bank == bank and u.code and u.name == name)
        if table.bindings.get(alias) != selected[provider].start:
            raise ValueError('Unexpected dispatch provider: ' + name)
        for number in slots:
            off = 4 * number
            if refs[off] != [(alias, 2, 0, 0)] or data[off:off + 4] != bytes(4):
                raise ValueError(f'Unexpected dispatch relocation at class {number}')
            key = first + len(rows)
            label = f'__sf_dispatch_class_{number}'
            selected[key], imports[key] = word_probe(folder, key, table, label, off, alias)
            targets['MAIN', label] = targets['MAIN', table.name][off:off + 4]
            rows.append(dict(class_id=number, handler=name, provider=f'{provider}.o', image=image))
    return rows


def call_probe(folder, key, label, caller, site, symbol, code, provider, selected, imports, targets):
    probe = Unit(caller.bank, dict(name=label, address=caller.start + site, size=8),
                 folder / f'{key}.o', True, {symbol: provider.start})
    assemble_text(folder, key, probe, code, [f'.reloc {probe.name},R_MIPS_26,{symbol}'])
    imports[key] = inspect(probe, probe.path)
    if imports[key] != {(symbol, 4, 0)}:
        raise ValueError('Lost INIT call relocation')
    selected[key] = probe
    targets[probe.bank, probe.name] = targets[caller.bank, caller.name][site:site + 8]


INIT_DISPLAY_CALLS = (
    (0x03c, 'EGSDisplayCameraMalloc', 0x24050190),
    (0x8a4, 'EGSMemAvail',           0x00000000),
    (0x8ac, 'EGSDisplayMalloc',      0x00402021),
)


def packet_refs(camera, refs):
    """Only the positive-size path loads the address just beyond INIT."""
    symbol = 'SfData_801550E0'
    elf = read_elf(camera.path)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text' and s['type'] == 9)
    positions = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
                 if elf['symbols'][info >> 8]['name'] == symbol]
    pair = {(symbol, 5, 0), (symbol, 6, 0)}
    if (camera.bindings.get(symbol) != 0x801550e0 or positions != [(0xd8, 5), (0xdc, 6)]
            or {r for r in refs if r[0] == symbol} != pair):
        raise ValueError('Unexpected camera packet relocations')
    # The original object keeps both relocations. Only this contextual link
    # resolves them through the final input section instead of a data owner.
    return refs - pair


def movie_calls(folder, units, keys, imports, targets, gp):
    """The movie player and memory-card entry points reside only in this bank."""
    selected = {k: units[k] for k in keys}
    if any(u.bank not in ('MAIN', 'MOVIE') for u in selected.values()):
        raise ValueError('Unexpected MOVIE resident')
    extra = ('EGSDeviceControllerInit', 'EGSDisplayDraw', 'EGSDeviceRender', 'EGSDisplayInit')
    added = {u.name: k for k, u in enumerate(units) if u.bank == 'MAIN' and u.code and u.name in extra}
    for name in extra:
        key = added[name]
        if key in selected:
            raise ValueError('Redundant MOVIE call proof: ' + name)
        selected[key] = units[key]
    calls = []
    for name, site, symbol, delay, callee in (
            ('EGSDeviceControllerInit', 8, 'MemCardInit', 0x00002021, 'MemCardInit'),
            ('EGSDisplayDraw', 0xc8, 'SfOvlEntry_8013E578', 0, 'MoviePlayNextFrame')):
        caller = units[added[name]]
        provider, = (k for k in keys if units[k].bank == 'MOVIE' and units[k].code and units[k].name == callee)
        overlay_call_bytes(caller, site, symbol, delay, units[provider])
        calls.append(dict(caller=name, address=hex(caller.start + site), callee=callee, provider=f'{provider}.o'))
    linked, missing = link(folder, 'MOVIE-call', selected, imports, targets, gp)
    if missing or set(linked) != selected.keys():
        raise ValueError('Incomplete MOVIE call proof: ' + str(missing))
    return dict(image='MOVIE-call.elf', calls=calls, functions=list(extra))


def enter_calls(folder, source, entries, first, providers, selected, imports, targets):
    if source.bank != 'INIT' or source.name != 'ENTEROverlay' or not source.code:
        raise ValueError('Expected INIT entry code')
    calls = []
    for key, (site, callee, delay) in enumerate(entries, first):
        symbol = 'sf_enter_' + callee
        provider = selected[providers[callee]]
        code = overlay_call_bytes(source, site, symbol, delay, provider)
        call_probe(folder, key, '__sf_enter_' + callee, source, site, symbol, code, provider, selected, imports, targets)
        calls.append(dict(address=hex(source.start + site), callee=callee))
    return calls


def display_inputs(folder, units, first, selected, imports, targets, display):
    """Verify both allocator paths while ENTEROverlay is resident."""
    (head, last), = (u.init_bounds for u in selected.values() if u.init_bounds)
    if any(selected[k].bank != 'INIT' or selected[k].code or selected[k].storage for k in (head, last)):
        raise ValueError('Expected linked INIT data boundaries')
    source, = (u for u in units if u.bank == 'INIT' and u.code and u.name == 'ENTEROverlay')
    providers = {u.name: k for k, u in enumerate(units) if u.bank == 'MAIN' and u.code}
    camera = providers['EGSDisplayCameraMalloc']
    alloc = providers['EGSDisplayMalloc']
    check_storage_words(targets, 'MAIN', units[camera].name, 0xd0, 0x1ac0000b, 0x00161980, 0x3c028015, 0x244250e0,
                        0x3c018011, 0xac2268bc, 0x00621021, 0xaf820c50, 0x00431021, 0xaf83083c, 0xaf830840, 0xaf820848)
    overlay_call_bytes(units[alloc], 0x74, units[camera].name, 0x00002821, units[camera])
    imports[camera] = packet_refs(units[camera], imports[camera])
    selected[camera] = replace(units[camera], peers=units[camera].peers | {head, last})
    selected[alloc] = units[alloc]
    calls = enter_calls(folder, source, INIT_DISPLAY_CALLS, first, providers, selected, imports, targets)
    display.update(image='INIT-call.elf', caller=source.name, calls=calls, boundary=selected[last].name,
                   packet_start=hex(selected[last].start + selected[last].size), bytes_per_buffer=400 * 64)
    return last


def init_calls(folder, units, keys, imports, targets, gp, entries=INIT_CALLS, table=None, display=None):
    """Link whole dispatchers when closed, otherwise prove only the reviewed call."""
    selected = {k: units[k] for k in keys}
    if any(u.bank not in ('MAIN', 'INIT') for u in selected.values()):
        raise ValueError('Expected closed INIT and MAIN providers only')
    imports, targets = imports.copy(), targets.copy()
    calls = []
    for key, (name, site, symbol, delay, callee) in enumerate(entries, len(units)):
        caller_key, = (k for k, u in enumerate(units) if u.bank == 'MAIN' and u.name == name and u.code)
        caller = units[caller_key]
        providers = [k for k in keys if units[k].bank == 'INIT' and units[k].name == callee and units[k].code]
        if len(providers) != 1:
            raise ValueError('Expected a closed INIT provider for ' + name)
        provider = providers[0]
        code = overlay_call_bytes(caller, site, symbol, delay, units[provider])
        address = caller.start + site
        whole = name in ('GENObjDispatch', 'ROTATINGObjDispatch', 'EFFECTSObjDispatch')
        if whole:
            if (symbol, 4, 0) not in imports[caller_key]:
                raise ValueError('Lost INIT entry call in ' + name)
            selected[caller_key] = caller
        else:
            call_probe(folder, key, '__sf_init_call_' + name, caller, site, symbol, code, units[provider],
                       selected, imports, targets)
        calls.append(dict(caller=name, address=hex(address), callee=callee, whole_caller=whole,
                          provider=f'{provider}.o', image='INIT-call.elf'))
    slots = dispatch_inputs(folder, table, len(units) + len(entries), selected, imports, targets) if table else []
    boundary = None
    if display is not None:
        first = len(units) + len(entries) + len(slots)
        boundary = display_inputs(folder, units, first, selected, imports, targets, display)
    linked, missing = link(folder, 'INIT-call', selected, imports, targets, gp, packet_end=boundary)
    if missing or set(linked) != selected.keys():
        raise ValueError('Incomplete INIT call proof: ' + str(missing))
    return calls, slots


def terrain_inputs(units, keys, imports, targets):
    """Only the active INIT function may back this protected callback comparison."""
    names = ('FlushStreamRequests', 'DeactivateSector', 'FindBadCacheEntries', 'AllocateFromTerrainCache')
    selected = []
    for name in names:
        key, = (k for k in imports if units[k].bank == 'MAIN' and units[k].code and units[k].name == name)
        selected.append(key)
    provider, = (units[k] for k in keys if units[k].bank == 'INIT' and units[k].code
                 and units[k].name == 'InitSetReadyFlag')
    caller = units[selected[0]]
    symbol = 'sf_stream_protected_callback'
    elf = read_elf(caller.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == symbol]
    if (provider.start != 0x80152d58 or caller.bindings.get(symbol) != provider.start
            or refs != [(0x64, 5), (0x68, 6)] or struct.unpack_from('<II', text, 0x64) != (0x3c020000, 0x24420000)
            or {r for r in imports[selected[0]] if r[0] == symbol} != {(symbol, 5, 0), (symbol, 6, 0)}):
        raise ValueError('Unexpected terrain callback reference')
    check_storage_words(targets, 'MAIN', caller.name, 0x60, 0x8c830010, 0x3c028015, 0x24422d58,
                        0x10620007, 0, 0x3c028008, 0x24420750, 0xac820010, 0x2402ffff, 0xac82001c, 0xaf800434)
    return selected


def park_calls(folder, units, keys, imports, targets, gp):
    """Prove both foot callbacks and their frame lists with PARK resident."""
    provider, = (k for k in keys if units[k].bank == 'PARK' and units[k].code and units[k].name == 'ParkPlayerSplash')
    names = ('PlayerFootCB', 'PlayerLeftFootCASAnimCB', 'PlayerRightFootCASAnimCB',
             'sf_cas_cb_80104104', 'sf_cas_cb_8010411C', 'sf_cas_cb_80104134')
    extra = []
    for name in names:
        key, = (k for k in imports if units[k].bank == 'MAIN' and units[k].name == name)
        extra.append(key)
    foot, left, right, *tables = extra
    overlay_call_bytes(units[foot], 0xe0, 'SfOvlEntry_80148804', 0x324400ff, units[provider])
    check_storage_words(targets, 'MAIN', 'PlayerFootCB', 0xd0, 0x8f830d98, 0x24020001, 0x14620029,
                        0x24020002, 0x0c052201, 0x324400ff)
    selected = {k: units[k] for k in [*keys, *extra]}
    trace = {}
    linked, missing = link(folder, 'PARK-call', selected, imports, targets, gp, trace=trace)
    edges = trace['edges']
    if (missing or set(linked) != selected.keys() or provider not in edges[foot]
            or any(foot not in edges[k] for k in (left, right))
            or any(edges[k] != {left, right} for k in tables)):
        raise ValueError('Incomplete PARK footstep proof: ' + str(missing))
    return dict(image='PARK-call.elf', provider=f'{provider}.o', callee=units[provider].name,
                callers=names[:3], tables=names[3:])


def stream_calls(folder, units, keys, imports, targets, gp, cache):
    """Prove the TCACHE placement separately, without resolving MAIN through an overlay."""
    request, = (k for k in imports if units[k].bank == 'MAIN' and units[k].name == 'InitStreamRequests')
    entry, = (k for k in imports if units[k].bank == 'INIT' and units[k].name == 'InitStreaming')
    header, = (k for k in cache if units[k].bank == 'TCACHE' and units[k].name == 'tcacheOverlayId')
    base = 'SfOverlayLoadBase'
    unit = units[request]
    elf = read_elf(unit.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == base]
    # These relocations only form the pointer stored to gTextureCache.
    # Other banks sharing the load address are not evidence for this placement.
    if (units[header].start != BSS_END or units[header].size != 4 or units[header].code
            or targets['TCACHE', 'tcacheOverlayId'] != struct.pack('<I', 5)
            or unit.bindings.get(base) != BSS_END or refs != [(0xc, 5), (0x10, 6)]
            or struct.unpack_from('<II', code, 0xc) != (0x3c020000, 0x24420000)
            or {r for r in imports[request] if r[0] == base} != {(base, 5, 0), (base, 6, 0)}
            or ('sf_istream_InitStreamRequests', 4, 0) not in imports[entry]):
        raise ValueError('Invalid streaming cache provider')
    check_storage_words(targets, 'MAIN', unit.name, 0xc, 0x3c028014, 0x2442d630, 0x3c018011, 0xac226aa4)
    selected = {k: units[k] for k in [*keys, request, entry, header]}
    trace = {}
    linked, missing = link(folder, 'INIT-stream', selected, imports, targets, gp, trace=trace)
    if (missing or set(linked) != selected.keys() or request not in trace['edges'][entry]
            or {k for k in linked if header in trace['edges'][k]} != {request}):
        raise ValueError('Incomplete streaming proof: ' + str(missing))
    return dict(image='INIT-stream.elf', caller=units[entry].name, callee=unit.name,
                cache=units[header].name, provider=f'{header}.o')


CACHE_HEADERS = {'SUBWAY-init': ('SUBWAY', 'subwayOverlayId'), 'STATE-call': ('TITLE', 'titleOverlayId'),
                 'MOVIE-state': ('TITLE', 'titleOverlayId'), 'TITLE-game': ('TITLE', 'titleOverlayId'),
                 'DISPLAY-call': ('TITLE', 'titleOverlayId'), 'DOOR-post': ('TITLE', 'titleOverlayId'),
                 'PARK2-state': ('TITLE', 'titleOverlayId')}


def cache_header(image):
    # MOVIE occupies the texture cache slot until the loader replaces it.
    # Both start at the bottom of the same capacity-limited window.
    return ('MOVIE', 'movieOverlayId') if image in ('MOVIE-state', 'TITLE-game', 'DISPLAY-call', 'DOOR-post', 'PARK2-state') else ('TCACHE', 'tcacheOverlayId')


def buffered_loader_imports(image, loader, imports, cache, level, boundary, targets):
    """Prove both ends of the buffered copy without allowing cross-bank data reads."""
    base = 'SfOverlayLoadBase'
    elf = read_elf(loader.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == base]
    if ((cache.bank, cache.name) != cache_header(image) or cache.start != BSS_END
            or (level.bank, level.name) != CACHE_HEADERS.get(image) or level.start != cache.start + 0x9000
            or boundary.bank != 'INIT' or boundary.name != 'D_INIT_8014C0A8' or boundary.start != 0x8014c0a8
            or any(u.code or u.storage for u in (cache, level, boundary))
            or loader.bindings.get(base) != cache.start or loader.bindings.get('sf_upstream_heap_boundary') != boundary.start
            or refs != [(0x88, 5), (0x8c, 6), (0xd8, 5), (0xdc, 6), (0x10c, 5), (0x110, 6)]
            or struct.unpack_from('<II', code, 0xd8) != (0x3c100001, 0x26109000)):
        raise ValueError('Unexpected overlay copy bounds: ' + image)
    check_storage_words(targets, 'MAIN', loader.name, 0xd0, 0x3c028015, 0x2442c0a8, 0x3c108014, 0x26106630,
                        0x00501023, 0x00403821, 0x8fa3004c, 0x2402fffc, 0x24630003, 0x00621824, 0x0067102b,
                        0x10400002, 0xafa3004c, 0x00603821, 0x02802021, 0x3c058014, 0x24a5d630, 0x00073082,
                        0x0c031b92, 0xafa7004c, 0x8fa4004c, 0x0c0378ed, 0x00902021)
    # HI16 +1 and signed LO16 -0x7000 form one displacement of 0x9000.
    # Model its endpoint with the actual level header in this link only.
    # The compiler's original relocations remain in the linker input.
    result = imports.copy()
    for kind, part in ((5, 0x10000), (6, -0x7000)):
        result.remove((base, kind, part))
    return result


def stream_capacity_imports(caller, refs, cache, level, targets):
    """Model the capacity argument as the distance between two bank headers."""
    size = '_tcache_size'
    start, end = 'SfOverlayLoadBase', 'SfStateOverlayBase_80146630'
    spec = dict(name=size, start=start, end=end)
    pair = {(size, 5, 0), (size, 6, 0)}
    elf = read_elf(caller.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    entries = [(off, info & 255, elf['symbols'][info >> 8]['name']) for off, info in struct.iter_unpack('<II', rel)
               if 0x64 <= off < 0x88 or elf['symbols'][info >> 8]['name'] == size]
    if (caller.row.get('linker_sizes') != [spec] or caller.bindings.get(size) is not None
            or caller.bindings.get(start) != cache.start or caller.bindings.get(end) != level.start
            or level.start - cache.start != 0x9000 or {r for r in refs if r[0] == size} != pair
            or entries != [(0x64, 5, start), (0x68, 6, start), (0x6c, 5, size), (0x70, 6, size),
                           (0x80, 4, 'StreamOverlay')]
            or struct.unpack_from('<4I', text, 0x64) != (0x3c050000, 0x24a50000, 0x3c060000, 0x24c60000)):
        raise ValueError('Unexpected streaming capacity')
    check_storage_words(targets, 'MAIN', caller.name, 0x64, 0x3c058014, 0x24a5d630, 0x3c060001, 0x24c69000,
                        0x92020000, 0x3c07ff00, 0xafb20010, 0x0c020983, 0x00473825)
    return refs - pair


# These links require both INIT's cancellation callback and the texture
# cache at the SUBWAY boundary. Keep these extra callers contextual.
SUBWAY_TERRAIN = {
    'ObjectReplaceSector': ('TerrainReplaceSector',),
    'TerrainReplaceSector': ('ActivateSector', 'DeactivateSector'),
    'ActivateSector': ('AllocateFromTerrainCache', 'SectorActivated', 'TerrainStreamCallback'),
    'FixupTerrain': ('SectorActivated', 'DeactivateCurrentTerrain'),
    'DeactivateCurrentTerrain': ('DeactivateSector',),
    'AllocateFromTerrainCache': ('FindBadCacheEntries',),
    'FindBadCacheEntries': ('DeactivateSector',),
    'DeactivateSector': ('FlushStreamRequests',),
    'FlushStreamRequests': ('InitSetReadyFlag',),
    'SectorActivated': ('StreamVramPage',),
    'StreamVramPage': ('SysLoadTextureCacheOverlay',),
    'SysStreamTextureCacheOverlay': ('StreamOverlay', 'tcacheOverlayId', 'subwayOverlayId'),
}


SUBWAY_ENTRY_CALLS = (
    (0x12c, 'LevelLoadData',      0),
    (0x158, 'InitStreamRequests', 0),
    (0x260, 'InitStreaming',      0),
    (0x604, 'SetupTerrain',       0x02002821),
    (0x634, 'FixupTerrain',       0),
)


def subway_probe_start(units):
    return len(units) + len(INIT_CALLS) + len(INIT_DISPLAY_CALLS) + sum(len(s) for _, _, s in DISPATCH_CLASSES)


def subway_load(folder, units, keys, imports, targets, gp, init, cache):
    """Link Georgia Street's level and terrain setup with INIT and the texture cache."""
    selected = {k: units[k] for k in [*keys, *init]}
    header, = (k for k in cache if units[k].bank == 'TCACHE' and units[k].name == 'tcacheOverlayId')
    selected[header] = units[header]
    level, = (k for k in keys if units[k].bank == 'SUBWAY' and units[k].name == 'subwayOverlayId')
    boundary, = (k for k in init if units[k].name == 'D_INIT_8014C0A8')
    extras = {}
    for bank, names in [('INIT', ('LevelLoadData', 'SetupTerrain', 'InitStreaming')),
                        ('MAIN', ('SysLoadOverlay', 'EGSMemInit', 'SysLoadTextureCacheOverlay',
                                  'TerrainStreamCallback', 'InitStreamRequests',
                                  'ObjectAimModeEnter', 'ObjectAimModeExit', *SUBWAY_TERRAIN))]:
        for name in names:
            key, = (k for k in imports if units[k].bank == bank and units[k].code and units[k].name == name)
            selected[key] = units[key]
            extras[name] = key
    loader = extras['SysLoadOverlay']
    local = imports.copy()
    local[loader] = buffered_loader_imports('SUBWAY-init', units[loader], imports[loader], units[header],
                                            units[level], units[boundary], targets)
    selected[loader] = replace(units[loader], peers=units[loader].peers | {level})
    stream = extras['SysStreamTextureCacheOverlay']
    local[stream] = stream_capacity_imports(units[stream], imports[stream], units[header], units[level], targets)
    selected[stream] = replace(units[stream], peers=units[stream].peers | {header, level})
    check_storage_words(targets, 'INIT', 'LevelLoadData', 0x90, 0x02002021, 0x3c058014,
                        0x24a56630, 0x0c005680, 0x24060001)
    source, = (u for u in units if u.bank == 'INIT' and u.name == 'ENTEROverlay')
    expected = targets.copy()
    calls = enter_calls(folder, source, SUBWAY_ENTRY_CALLS, subway_probe_start(units),
                        extras, selected, local, expected)
    trace = {}
    linked, missing = link(folder, 'SUBWAY-init', selected, local, expected, gp, trace=trace,
                           cache_bounds=(header, level))
    edges = trace['edges']
    if (missing or set(linked) != selected.keys() or not {level, header, boundary} <= edges[loader]
            or not {loader, level} <= edges[extras['LevelLoadData']]
            or extras['InitStreamRequests'] not in edges[extras['InitStreaming']]
            or header not in edges[extras['InitStreamRequests']]
            or not {extras['TerrainStreamCallback'], extras['SysLoadTextureCacheOverlay']} <= edges[extras['SetupTerrain']]):
        raise ValueError('Incomplete SUBWAY level proof: ' + str(missing))
    for name, deps in SUBWAY_TERRAIN.items():
        if not set(deps) <= {units[k].name for k in edges[extras[name]]}:
            raise ValueError('Incomplete terrain path: ' + name)
    return dict(image='SUBWAY-init.elf', functions=list(extras), cache=units[header].name,
                cache_size=units[level].start - units[header].start, caller=source.name, calls=calls,
                level=units[level].name, boundary=units[boundary].name)


def briefing_links(folder, units, imports, targets, gp, report):
    """Resolve all 21 INIT briefing pointers in separate resident mission images."""
    table, = (u for u in units if u.bank == 'INIT' and u.name == 'sf_enter_briefings_80154648')
    names = targets['INIT', 'D_INIT_801545F4']
    briefings = targets['INIT', table.name]
    data, refs = word_relocations(table)
    if table.start != 0x80154648 or len(data) != 84 or len(names) != 84 or len(briefings) != 84:
        raise ValueError('Unexpected INIT briefing extent')
    by_bank = defaultdict(list)
    for number in range(21):
        off = number * 4
        pointer, = struct.unpack_from('<I', names, off)
        name = targets['INIT', f'D_INIT_{pointer:08X}']
        bank, separator, _ = name.partition(b'\0')
        bank = bank.decode('ascii')
        addr, = struct.unpack_from('<I', briefings, off)
        alias = f'D_{addr:08X}'
        if (not separator or bank not in report or refs[off] != [(alias, 2, 0, 0)]
                or table.bindings.get(alias) != addr or data[off:off + 4] != bytes(4)):
            raise ValueError(f'Unexpected briefing reference at level {number}')
        by_bank[bank].append((number, alias, addr))

    # The other uncredited probes use object IDs immediately after the inventory.
    first = subway_probe_start(units) + len(SUBWAY_ENTRY_CALLS)
    rows = []
    for bank, entries in by_bank.items():
        available = {p['name']: int(p['object'].split('.')[0]) for p in report[bank]['providers']
                     if p['kind'] == 'data'}
        image = bank + '-briefing'
        selected, local, expected = {}, {}, {}
        for number, alias, addr in entries:
            owner = available[f'D_{bank}_{addr - 8:08X}']
            if units[owner].start != addr - 8 or units[owner].size != 28:
                raise ValueError('Unexpected briefing record: ' + bank)
            todo = [owner]
            while todo:
                k = todo.pop()
                if k in selected:
                    continue
                u = units[k]
                if u.bank != bank or u.code or u.storage:
                    raise ValueError('Wrong briefing provider: ' + u.name)
                selected[k], local[k] = u, imports[k]
                expected[bank, u.name] = targets[bank, u.name]
                todo.extend(available[name] for name, _, _ in imports[k])
            key = first + number
            label = f'__sf_briefing_level_{number}'
            selected[key], local[key] = word_probe(folder, key, table, label, number * 4, alias)
            expected['INIT', label] = briefings[number * 4:number * 4 + 4]
            rows.append(dict(level=number, bank=bank, image=image + '.elf',
                             record=units[owner].name, address=hex(addr)))
        linked, missing = link(folder, image, selected, local, expected, gp)
        if missing or set(linked) != selected.keys():
            raise ValueError('Incomplete briefing link: ' + bank)
    return sorted(rows, key=lambda r: r['level'])


def queued_post(priority, *args):
    return (0x24050000 | priority, *args, 0xafa00010, 0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)


# Some callers use the delay slot for move a3,a2 instead of the last store.
QUEUE_SELF = (0x24050004, 0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c, 0x0c000000, 0x00c03821)
TERRAIN_POST = (0x24040011, 0x00002821, 0x3406fffe, 0x3407fffe, 0xafa00010,
                0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)
QUEUE_SITES = {
    ('MAIN', 'GameReactivateTerrain'): (0x4c, TERRAIN_POST),
    ('MAIN', 'SysStopMovie'): (0x1c0, (
        0x14820008, 0x24050003, 0x3c040000, 0x24840000, 0x24050002, 0x0c000000,
        0x00003021, 0x08000073, 0x24040002, 0x3c060000, 0x8cc6000c, 0x3c070000,
        0x8ce70010, 0xafa00010, 0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)),
    ('MAIN', 'EFFECTS2ObjDispatch'): (0x1b4, QUEUE_SELF),
    ('MAIN', 'ObjectFireDispatch'): (0x268, (0x24050004, 0x3c070000, 0x8ce70000, 0x2406029a, 0xafa00010,
                                           0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c)),
    ('MAIN', 'PlayerConfirmOrders'): (0x50, QUEUE_SELF),
    ('MAIN', 'PlayerOpenDoorCASAnimCB'): (0x50, queued_post(4, 0x00063403)),
    ('MAIN', 'GameSysJoystick'): (0x414, QUEUE_SELF),
    ('MAIN', 'ParticleInit'): (0x238, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'ParticleUpdate'): (0x5b4, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'ObjectExplodeAndLaunch'): (0x25c, QUEUE_SELF),
    ('MAIN', 'ObjectExplodeTwoPart'): (0x3d8, QUEUE_SELF),
    ('BASEEXT', 'BaseextAlarmStart'): (0x60, QUEUE_SELF),
    ('CHOPPER', 'ChopperPostMessage'): (0x2c, QUEUE_SELF),
    ('CAVE', 'SiloMissileAction'): (0x14c, QUEUE_SELF),
    ('MAIN', 'iSndXACB'): (0x74, queued_post(4, 0x3406ffff)),
    ('MAIN', 'SysSoundPlayQueuedXA'): (0x44, queued_post(4, 0x3406ffff)),
    ('MAIN', 'TextExpirePersistentStrings'): (0x80, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'TextUpdate'): (0x134, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'InterfaceCountdownPause'): (0x40, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'InterfaceCountdownUpdate'): (0x88, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'InterfaceSetup'): (0xa0c, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('MAIN', 'InterfaceStartCountdown'): (0x84, queued_post(4, 0x3406fffe, 0x3407fffe)),
    ('SUBWAY', 'SubwayResetGroup'): (0x100, queued_post(4, 0x02203021, 0x00c03821)),
    ('SUBWAY3', 'Subway3TrainPlace'): (0x130, queued_post(4, 0x02203021, 0x00c03821)),
    ('WHOUSE', 'WhouseFenceShutdown'): (0x110, queued_post(4, 0x00063403, 0x02003821)),
    ('MAIN', 'GobjCollideLoop'): (0x954, queued_post(1)),
    ('MAIN', 'CobjHandleHotBox'): (0xd84, queued_post(1)),
    ('MAIN', 'CollisionDetectorCollideFaces'): (0xc64, (0x24050001, 0x85a60002, 0x02803821,
                                                       0xafa00010, 0xafa00014, 0xafa00018,
                                                       0xafa0001c, 0xafaa01e8, 0x0c000000, 0xafab01ec)),
    ('MAIN', 'iSwitchReactivate'): (0x58, queued_post(3)),
    ('MAIN', 'NPCOpenDoorMessage'): (0x80, queued_post(3)),
    ('MAIN', 'initPointAction'): (0x174, queued_post(3)),
    ('MAIN', 'NPCUpdateUseMsgRange'): (0x1dc, queued_post(4)),
    ('MAIN', 'NPCSwitch'): (0xe8, queued_post(3, 0x86060002, 0x02203821)),
    ('MAIN', 'NPCPutFireOnNPCMove'): (0xd4, queued_post(4, 0x3c070000, 0x8ce70000, 0x2406029a)),
    ('MAIN', 'NPCHazmatDone'): (0x16c, (0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c,
                                       0x00431021, 0x8c470030, 0x0c000000, 0x24050003)),
    ('MAIN', 'UseObject'): (0xe8, queued_post(3, 0x3c070000, 0x8ce70000, 0x02403021)),
    ('BASEEXT', 'BaseextProcessObjects'): (0x178, queued_post(2, 0x3406fffe, 0x02003821)),
    ('BASEEXT', 'iBaseextInit'): (0x368, queued_post(2, 0x3406fffe, 0x02403821)),
    ('LEVSPEC', 'LevspecObjectKilled'): (0x118, queued_post(3, 0x3c070000, 0x8ce70000, 0x02003021)),
    ('MUSEUM', 'MuseumReleaseMoverAndClearCallbacks'): (0x50, queued_post(1)),
    ('MUSEUM', 'MuseumSwitchUse'): (0xe4, queued_post(3)),
}


QUEUE_GROUPS = {
    ('MAIN', 'TerrainUpdateActivation'): (
        (0xa10, queued_post(2, 0x86070002, 0x3406fffe)),
        (0xd40, queued_post(1, 0x86470000, 0x3406fffe)),
        (0xd94, queued_post(4, 0x3406fffe))),
    ('WHOUSE', 'WhousePlatformObjDispatch'): ((0x40c, QUEUE_SELF), (0x464, QUEUE_SELF)),
    ('MUSEUM2', 'TGTMUSEUM2ObjDispatch'): ((0xfc, QUEUE_SELF),),
    ('BASEEXT', 'SPOTLIGHTObjDispatch'): ((0x224, QUEUE_SELF), (0x2ac, QUEUE_SELF)),
    ('CATACOMB', 'CatacombPostDoorMessages'): (
        (0x4c, queued_post(4)), (0x110, queued_post(4)), (0x13c, queued_post(3))),
    ('CAVE', 'CaveStartFallingChain'): (
        (0x58, QUEUE_SELF),
        (0xe0, (0x24050004, 0xae320004, 0x86660002, 0xafa00010, 0xafa00014, 0xafa00018,
                0xafa0001c, 0x24420001, 0x3c010000, 0xa4220000, 0x0c000000, 0x02003821))),
}

# These jumps enter a shared stack setup with a1 set in the delay slot.
QUEUE_JOIN = {('MAIN', 'INTERACTObjDispatch'): (0x2b0, 0x358, 4),
              ('MAIN', 'sub_8008DE28'): (0x18c, 0x258, 4),
              ('MAIN', 'sub_80091D08'): (0x228, 0x264, 4),
              ('MAIN', 'UseObject'): (0xb8, 0xdc, 3),
              ('MAIN', 'NPCUpdateUseMsgRange'): (0x18c, 0x1d0, 3)}


# Start, index adjustment, bounds branch, default case and nondefault slots.
# These additional sites need the complete object dispatcher. Keep them
# out of the queue-only candidate set even for calls with priorities 3/4.
OBJECT_CLASSES = (
    ('D_8008D990', 'AUTOPICKUPObjDispatch', (99,)),
    ('sub_8002134C', 'CAMERAObjDispatch', (8, 9)),
    ('sub_800912A4', 'SWITCHObjDispatch', (27, 28, 29, 36, 58, 65, 106, 121, 122, 123, 124)),
    ('sub_8008DE28', 'sub_8008DE28', (4, 5)),
    ('sub_80091D08', 'sub_80091D08', (46, 89)),
    ('sub_80090D88', 'sub_80090D88', (79, 80)),
)


PARK_ROOTS = (
    'ParticleUpdate',
    'InterfaceUpdate',
    'NPCRethinkNextPoint', 'MovementUpdateAfterDisplay', 'DamageGOBJHierarchy', 'DamageDestroyAssociatedObjects',
    'DamagePacketUpdate', 'LevelStartZoom', 'PlayerReinit', 'NPCDropGun', 'NPCDoShootingSchedule',
    'NPCPickNextPoint', 'ObjectBombDeath', 'ObjectExplodeTwoPart', 'SniperShoot', 'SaveReturnToSOL',
    'ObjectExplodeAndLaunch', 'PlayerReleaseGrenade', 'NPCRestore', 'iPlayerShoot', 'SaveRestoreContinue', 'SysExecute',
)


PARK_CLASSES = (
    ('sub_8002D58C', 'SPECIALObjDispatch', (14, 24, 34, 93, 95, 104, 105, 115, 116, 119, 127)),
    ('sub_80061874', 'NPCObjDispatch', (1, 2, 53, 76, 92, 101)),
    ('sub_8002EB38', 'TGTObjDispatch', (33, 44, 56, 61, 66, 69, 74, 75, 98, 102, 103)),
    ('sub_80090624', 'INTERACTObjDispatch', (26, 87, 88, 100, 108)),
    ('sub_8005EC90', 'NPCGenDispatch', (42,)),
    ('sub_8002C3E8', 'LIGHTObjDispatch', (19, 20, 21, 35, 40, 49, 51, 52, 70, 71, 72, 94, 107, 109, 111)),
    ('D_8002B820', 'LASERObjDispatch', (18,)),
    ('sub_8002B38C', 'GLASSObjDispatch', (32, 45, 55, 77, 81, 82, 85, 86, 112)),
)


PARK_SITES = {
    ('MAIN', 'MainLoop'): ((0x15c, queued_post(5, 0x3406fffe, 0x3407fffe)),),
    ('INIT', 'ENTEROverlay'): ((0x724, queued_post(5, 0x3406fffe, 0x3407fffe, 0x2402ffff,
                              0x3c010000, 0xa0200000, 0x3c010000, 0xa0200000, 0x3c010000, 0xac220000)),),
    ('INIT', 'LevelFindModels'): ((0x460, queued_post(5, 0x3406fffe, 0x00123c00, 0x00073c03)),),
    ('BASEEXT', 'BaseextCompleteObjectiveBit'): ((0xc0, queued_post(5, 0x2404001b, 0x3c060000, 0x8cc60000,
                                                                     0x3c070000, 0x8ce70000)),),
    ('CAVE', 'CaveUseLinkedTrigger'): ((0xec, queued_post(3)), (0x210, queued_post(3, 0x86070002, 0x02203021))),
    ('CAVE', 'CaveTimerCallback'): ((0x220, QUEUE_SELF), (0x298, queued_post(5))),
    ('CAVE', 'CaveSiloActivate'): ((0x44, queued_post(5, 0x00063400, 0x3c070000, 0x8ce70000, 0x00063403)),
                                   (0xbc, queued_post(5, 0x00103400, 0x3c070000, 0x8ce70000, 0x00063403))),
    ('CAVE', 'CaveUseSwitchPair'): ((0x1b4, (0x24050003, 0x02003021, 0xafa00010, 0xafa00014,
                                           0xafa00018, 0xafa0001c, 0x0c000000, 0)),),
    ('CHOPPER', 'CHOPPERObjDispatch'): ((0x14c, QUEUE_SELF),),
    ('CAVE', 'FALLINGObjDispatch'): ((0x344, QUEUE_SELF),),
    ('SUBWAY', 'TRAINObjDispatch'): ((0x6f0, QUEUE_SELF),),
    ('SUBWAY3', 'TRAIN3ObjDispatch'): ((0x734, QUEUE_SELF),),
    ('PARK2', 'Park2UpdateFlameJets'): (
        (0x650, queued_post(5, 0x2406029a, 0x3c070000, 0x8ce70000, 0x24170001)),
        (0x958, queued_post(5, 0x3c070000, 0x8ce70000, 0x2406029a))),
    ('MAIN', 'SPECIALObjDispatch'): ((0x7ec, queued_post(3, 0x02003021, 0x00c03821)),),
    ('INIT', 'InitLevelPlayerSetup'): ((0xd8, TERRAIN_POST),),
    ('BASEEXT', 'BaseextAlarmSwitch'): ((0x5c, QUEUE_SELF), (0xb8, (0x24050005, *QUEUE_SELF[1:]))),
    ('MAIN', 'INTERACTObjDispatch'): ((0x364, queued_post(3)),),
    ('MAIN', 'TGTObjDispatch'): ((0x3fc, QUEUE_SITES['MAIN', 'ObjectFireDispatch'][1]),
                                  (0x5f4, QUEUE_SELF), (0x660, QUEUE_SELF), (0x8b8, queued_post(4))),
    ('MAIN', 'InterfaceUpdate'): ((0x120, queued_post(4, 0x3406fffe, 0x3407fffe)),),
    ('MAIN', 'PLAYERObjDispatch'): (
        (0x1d0, (0x24050004, 0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c, 0x0c000000, 0x00c03821)),
        (0x560, (0x24050002, 0xa3800000, 0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c, 0x0c000000, 0x00c03821)),
        (0x828, (0x8e060004, 0x0c000000, 0x24050004)),
        (0x8a4, (0x8e060004, 0x0c000000, 0x24050004)),
        (0xd70, (0x24050004, 0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c, 0x0c000000, 0x00c03821))),

    ('MAIN', 'HotboxCallback'): ((0x400, (0x24050004, 0xafb10010, 0xafa00014, 0xafa00018,
                                          0xafa0001c, 0x8e270044, 0x3406fffe, 0x0c000000, 0)),),
    ('MAIN', 'ObjectSetStateAndRef'): ((0xcc, queued_post(5, 0x86460002, 0x02203821)),),
    ('MAIN', 'iPlayerShoot'): ((0x7d8, QUEUE_SELF),),
    ('MAIN', 'PlayerUseCAS'): ((0x2c0, queued_post(4, 0x93840000, 0x02003021)),
                               (0x430, queued_post(4, 0x00113400, 0x00063403))),
    ('MAIN', 'SaveRestoreContinue'): ((0x208, (0x24050005, 0x3406fffe, 0x02003821, 0x27a20020,
                                                0xafa20010, 0xafa20014, 0xafa00018, 0x0c000000, 0xafa0001c)),),
    ('MAIN', 'SysExecute'): ((0x8c, queued_post(5, 0x3406fffe, 0x3407fffe)),),
    ('MAIN', 'DamageGobjCAS2'): ((0xa78, (0x24050004, 0x00163c00, 0x97a80050, 0x00073c03,
                                       0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c,
                                       0x00083400, 0x0c000000, 0x00063403)),),
    ('MAIN', 'LIGHTObjDispatch'): ((0x950, QUEUE_SELF),),
    ('MAIN', 'GLASSObjDispatch'): ((0x210, queued_post(4)),),
}


DOOR_CLASSES = (
    ('DOORObjDispatch', 'DOORObjDispatch', (6, 7, 10, 59, 62, 73, 84, 96, 97, 113, 118, 126)),
    ('sub_8008FD64', 'ELEVATORObjDispatch', (11, 12, 13, 64, 120)),
)


DOOR_SITES = {
    ('MAIN', 'DOORObjDispatch'): ((0x1a0, queued_post(4)), (0x47c, queued_post(3)), (0x7ac, queued_post(3))),
    ('MAIN', 'DoorMoveUpdate'): ((0x668, QUEUE_SELF),),
    ('MAIN', 'ELEVATORObjDispatch'): ((0x198, queued_post(3)), (0x1c8, queued_post(3)),
                                     (0x4fc, queued_post(5)), (0x6f4, QUEUE_SELF)),
    ('MAIN', 'DoorLiftMoveUpdate'): (
        (0x104, QUEUE_SELF), (0x15c, queued_post(5)), (0x1b0, queued_post(5)), (0x1e8, queued_post(5)),
        (0x27c, queued_post(4, 0x86060002, 0x92020001, 0x00c03821, 0x30420080, 0x3442003c, 0xa2020001)),
        (0x3dc, QUEUE_SELF)),
}


def player_use_switches(caller, elf, code, rel, guarded):
    """Check the 32- and 17-entry action switches and both indexed table loads."""
    sections = elf['sections']
    table, = (i for i, s in enumerate(sections) if s['name'] == '.rodata')
    text, = (i for i, s in enumerate(sections) if s['name'] == '.text')
    first = {0: 0x80, 1: 0x470, 2: 0x440, 13: 0x3f4, 15: 0x468, 16: 0x3f4, 30: 0x3f4, 31: 0x440}
    slots = [first.get(i, 0x478) for i in range(32)]
    slots.extend([0x150, 0x188, 0x1c0, 0x1e8, 0x24c] + [0x2e8] * 10 + [0x284, 0x2d0])
    loads = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
             if elf['symbols'][info >> 8]['section'] == table and not elf['symbols'][info >> 8]['value']]
    raw = sections[table]['data']
    rows, = (s['data'] for s in sections if s['name'] == '.rel.rodata')
    entries = [(off, info & 255, elf['symbols'][info >> 8]['section'], elf['symbols'][info >> 8]['value'])
               for off, info in struct.iter_unpack('<II', rows)]
    guarded.extend(((0x44, 0x80), (0x128, 0x150)))
    if (caller.table['size'] != 196 or loads != [(0x68, 5), (0x70, 6), (0x138, 5), (0x140, 6)]
            or struct.unpack_from('<15I', code, 0x44) != (
                0x2684ffde, 0xafbf0034, 0xafb3002c, 0x00431021, 0x2c830020, 0x8c530034, 0x10600106, 0x00009021,
                0x00041080, 0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
            or struct.unpack_from('<10I', code, 0x128) != (
                0x2443ffec, 0x2c620011, 0x1040006d, 0x00031080, 0x3c010000, 0x00220821, 0x8c220080, 0, 0x00400008, 0)
            or raw[:196] != struct.pack('<49I', *slots) or any(raw[196:])
            or any(lo < slot < hi for slot in slots for lo, hi in guarded)
            or entries != [(off, 2, text, 0) for off in range(0, 196, 4)]):
        raise ValueError('Unexpected player use switches')
    return 0x78, 0x148


def restore_join(code, guarded):
    # Saved records and the empty fallback both post message 42. The
    # saved path jumps to the common stack tail with priority already set.
    if (struct.unpack_from('<2I', code, 0x18c) != (0x14500017, 0x2404002a)
            or struct.unpack_from('<2I', code, 0x1a0) != (0x14400009, 0x24050005)
            or struct.unpack_from('<11I', code, 0x1c0) != (
                0x2404002a, 0x24050005, 0x3406fffe, 0x26220004, 0x26230002, 0x86270000,
                0x26310008, 0x26730001, 0xafa20010, 0x08000081, 0xafa30014)):
        raise ValueError('Unexpected saved object post')
    guarded.extend(((0x18c, 0x194), (0x1a0, 0x1a8), (0x1c0, 0x1ec)))


def door_switches(caller, elf, code, rel, guarded):
    """Check both computed jumps in the same compiler table, including the alignment hole."""
    sections = elf['sections']
    table, = (i for i, s in enumerate(sections) if s['name'] == '.rodata')
    text, = (i for i, s in enumerate(sections) if s['name'] == '.text')
    cases = {0: 0xa90, 3: 0x144, 4: 0xf0, 8: 0xd4, 11: 0x370, 16: 0x3ec, 17: 0x434,
             18: 0x4a0, 19: 0x4fc, 22: 0x54c, 24: 0x170, 25: 0x7c8, 39: 0x7e4, 40: 0x878}
    messages = [cases.get(i, 0xa9c) for i in range(41)]
    models = [0x590 if i in (6, 10, 73, 96, 113, 118, 126) else 0x75c for i in range(6, 127)]
    models[62 - 6] = 0x6d0
    loads = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
             if elf['symbols'][info >> 8]['section'] == table and not elf['symbols'][info >> 8]['value']]
    raw = sections[table]['data']
    rows, = (s['data'] for s in sections if s['name'] == '.rel.rodata')
    entries = [(off, info & 255, elf['symbols'][info >> 8]['section'], elf['symbols'][info >> 8]['value'])
               for off, info in struct.iter_unpack('<II', rows)]
    for start, adjust, count, branch, disp in ((0xac, 0x2443fffe, 41, 0x10400279, 0),
                                               (0x568, 0x2683fffa, 121, 0x1040007a, 0xa8)):
        if struct.unpack_from('<10I', code, start) != (
                adjust, 0x2c620000 | count, branch, 0x00031080, 0x3c010000, 0x00220821, 0x8c220000 | disp,
                0, 0x00400008, 0):
            raise ValueError('Unexpected door switch index')
        guarded.append((start, start + 40))
    if (caller.table['size'] != 652 or loads != [(0xbc, 5), (0xc4, 6), (0x578, 5), (0x580, 6)]
            or raw[:652] != struct.pack('<163I', *messages, 0, *models) or any(raw[652:])
            or any(lo < slot < hi for slot in messages + models for lo, hi in guarded)
            or entries != [(off, 2, text, 0) for off in range(0, 652, 4) if off != 0xa4]):
        raise ValueError('Unexpected door switch table')
    return 0xcc, 0x588


OBJECT_SITES = {
    ('MAIN', 'SfCASApply_800297A8'): (
        (0x10c, (0x86a60002, 0x24050005, *QUEUE_SELF[1:])),),
    ('MAIN', 'SfCASNotify_80029924'): (
        (0x25c, (0x86e60002, 0x24050002, *QUEUE_SELF[1:])),
        (0x30c, (0x24050005, 0x86e60002, *QUEUE_SELF[1:]))),
    ('MAIN', 'iSaveCreateContinue'): ((0x388, (
        0x24050005, 0x3406fffe, 0x02203821, 0x26420004, 0xafa20010, 0x26420002,
        0xafa20014, 0xafa00018, 0x0c000000, 0xafa0001c)),),
    ('MAIN', 'AUTOPICKUPObjDispatch'): ((0x444, QUEUE_SELF),),
    ('MAIN', 'CAMERAObjDispatch'): ((0x634, QUEUE_SELF),),
    ('MAIN', 'SWITCHObjDispatch'): ((0x180, queued_post(3)), (0x1e8, queued_post(3)),
                                    (0x340, queued_post(3, 0x86260002, 0x02003821))),
    ('MAIN', 'sub_8008DE28'): ((0x264, queued_post(3)),),
    ('MAIN', 'sub_80091D08'): ((0x270, queued_post(3)),),
    ('MAIN', 'sub_80090D88'): ((0x2ec, queued_post(4)), (0x348, queued_post(4))),
    ('MAIN', 'PickupObjectTake'): ((0x4fc, queued_post(5, 0x3c010000, 0x00340821, 0x84260000, 0x02003821)),),
    ('MAIN', 'PickupResumeUseMessages'): ((0x48, queued_post(5, 0x00c03821)),),
    ('MAIN', 'PickupSuspendUseMessages'): ((0x5c, (0x24050005, 0xa6420000, 0x86260000, 0x26310006,
                                                   *QUEUE_SELF[1:])),),
    ('MAIN', 'KeyDroppedByNPC'): ((0x1e0, (0x24050005, *QUEUE_SELF[1:])),),
}


QUEUE_SWITCHES = {
    ('CHOPPER', 'CHOPPERObjDispatch'): (0x20, 0x2443fffe, 0x1040013c, 0x51c, {
        0: 0x500, 8: 0x48, 11: 0x164, 39: 0x328, 40: 0x3a4}),
    ('PARK2', 'BOSSObjDispatch'): (0x20, 0x2443fffe, 0x10400170, 0x5ec, {
        0: 0x2fc, 3: 0x5b8, 4: 0x4ec, 8: 0x48, 11: 0x460, 30: 0x460, 39: 0x610, 40: 0x610}),
    ('SUBWAY', 'TRAINObjDispatch'): (0xa8, 0x2443fffe, 0x104001ff, 0x8b0, {
        0: 0x838, 3: 0x770, 4: 0x700, 8: 0xd0, 16: 0x7e0, 24: 0x794, 39: 0x814, 40: 0x824}),
    ('MAIN', 'SPECIALObjDispatch'): (0x90, 0x2443fffe, 0x104001d6, 0x7f4,
                                      {0: 0x7b8, 16: 0xb8, 17: 0x5b4, 39: 0x714, 40: 0x724, 43: 0x688}),
    ('MAIN', 'TGTObjDispatch'): (0xa4, 0x2443fffe, 0x10400258, 0xa10,
                                {0: 0xa00, 3: 0x6ac, 4: 0x604, 8: 0xcc, 11: 0x76c, 24: 0x700, 40: 0x998}),
    ('MAIN', 'INTERACTObjDispatch'): (0xa0, 0x2443fffe, 0x1040017c, 0x69c,
                                     {0: 0x690, 3: 0x168, 4: 0x100, 8: 0xc8, 16: 0x1a0, 17: 0x2f4,
                                      18: 0x374, 34: 0x374, 37: 0x374, 39: 0x490, 40: 0x530}),
    ('MAIN', 'LIGHTObjDispatch'): (0xb0, 0x2443fffe, 0x10400265, 0xa50,
                                  {0: 0xa44, 3: 0x638, 4: 0x574, 8: 0xd8, 11: 0x810, 18: 0x690, 19: 0x690,
                                   24: 0x70c, 39: 0x748, 40: 0x77c}),
    ('MAIN', 'GLASSObjDispatch'): (0xa0, 0x2443fffe, 0x104000f3, 0x478,
                                  {0: 0x46c, 3: 0x16c, 4: 0xc8, 11: 0x380, 24: 0x1d0, 40: 0x358}),
    ('MAIN', 'ELEVATORObjDispatch'): (0xa0, 0x2443fffe, 0x10400199, 0x710,
                                      {0: 0x704, 3: 0x130, 4: 0x10c, 8: 0xc8, 16: 0x140, 17: 0x1a8, 18: 0x35c,
                                       24: 0x1e4, 25: 0x340, 33: 0x3ec, 37: 0x3ec, 39: 0x54c, 40: 0x5d0}),
    ('MAIN', 'SWITCHObjDispatch'): (0xa4, 0x2443fffe, 0x104001de, 0x828,
                                    {0: 0x818, 3: 0x100, 4: 0xcc, 8: 0x110, 11: 0x220, 16: 0x134,
                                     17: 0x19c, 18: 0x3a0, 19: 0x204, 25: 0x204, 37: 0x3a0, 39: 0x6c0, 40: 0x6e4}),
    ('MAIN', 'sub_8008DE28'): (0x98, 0x2443fffe, 0x104000d2, 0x3ec,
                              {0: 0x3e4, 3: 0x114, 4: 0xc0, 11: 0x1d4, 16: 0x14c, 17: 0x194, 18: 0x2a0,
                               19: 0x2bc, 25: 0x2a0, 37: 0x2bc, 39: 0x1b0, 40: 0x1c0, 43: 0x3a8}),
    ('MAIN', 'sub_80091D08'): (0xa0, 0x2443fffe, 0x1040013a, 0x594,
                              {0: 0x588, 3: 0x160, 4: 0xc8, 11: 0x280, 16: 0x1e0, 17: 0x230,
                               18: 0x2c4, 34: 0x350, 37: 0x350, 39: 0x4e0, 40: 0x510}),
    ('MAIN', 'initPointAction'): (0x1f0, 0x2483ffff, 0x104000ff, None,
                                  dict(enumerate((0x218, 0x2fc, 0x39c, 0x53c, 0x5e8, 0x5f8, 0x338)))),
    ('MAIN', 'EFFECTS2ObjDispatch'): (0x94, 0x2443fffe, 0x1040005c, 0x210,
                                     {0: 0x208, 3: 0x1c4, 4: 0x16c, 8: 0xbc, 39: 0x1e4, 40: 0x1f4}),
    ('MAIN', 'ObjectFireDispatch'): (0x98, 0x2443fffe, 0x10400085, 0x2b8,
                                    {0: 0x2ac, 3: 0x1bc, 4: 0xc0, 18: 0x290, 24: 0x214, 40: 0x278}),
}


# Bounds check, row load, default case and local case offsets in the active bank.
LEVEL_SWITCHES = {
    ('CAVE', 'FALLINGObjDispatch'): (0x3c, 41, 0x8c510034, 0x610, {
        0: 0x4f4, 3: 0x4dc, 4: 0x4a4, 8: 0x64, 16: 0x354, 18: 0x354, 24: 0x45c, 40: 0x5c8}),
    ('BASEEXT', 'BaseextAlarmBoxObjDispatch'): (0x38, 41, 0x8c500034, 0x218, {
        0: 0x190, 3: 0x98, 4: 0x60, 18: 0x148, 19: 0x148, 24: 0xc0, 40: 0x130}),
    ('SUBWAY3', 'TRAIN3ObjDispatch'): (0x48, 41, 0x8c510034, 0x8d0, {
        0: 0x848, 3: 0x7b4, 4: 0x744, 8: 0x70, 24: 0x7d8, 39: 0x824, 40: 0x834}),
    ('MAIN', 'AUTOPICKUPObjDispatch'): (0x40, 41, 0x8c500034, 0x470,
                                       {0: 0x468, 3: 0x454, 4: 0x404, 8: 0x68, 39: 0x188, 40: 0x2c4}),
    ('MAIN', 'sub_80090D88'): (0x40, 41, 0x8c510034, 0x480,
                              {0: 0x478, 3: 0xf8, 4: 0x68, 16: 0x170, 17: 0x308, 20: 0x358, 21: 0x358,
                               37: 0x358, 39: 0x3bc, 40: 0x3cc}),
    ('WHOUSE', 'WhousePlatformObjDispatch'): (0x3c, 25, 0x8c500034, 0x61c,
                                             {0: 0x554, 3: 0x544, 4: 0x4f4, 8: 0x64, 24: 0x41c}),
    ('MUSEUM2', 'TGTMUSEUM2ObjDispatch'): (0x38, 41, 0x8c500034, 0x218,
                                          {0: 0x190, 3: 0x10c, 4: 0xb4, 8: 0x60, 11: 0x150, 40: 0x128}),
    ('BASEEXT', 'SPOTLIGHTObjDispatch'): (0x40, 41, 0x8c520034, 0x618,
                                         {0: 0x4cc, 3: 0x2d0, 4: 0x234, 8: 0x68, 11: 0x33c, 18: 0x3c8, 40: 0x33c}),
    ('BASEEXT', 'ALERTLIGHTObjDispatch'): (0x3c, 41, 0x8c510034, 0x2bc,
                                          {0: 0x1c0, 3: 0xb0, 4: 0x64, 11: 0xf0, 18: 0x12c, 40: 0xf0}),
    ('MUSEUM', 'TGTMUSEUMObjDispatch'): (0x3c, 41, 0x8c500034, 0x26c,
                                         {0: 0x19c, 3: 0x98, 4: 0x64, 39: 0x138, 40: 0xb0}),
}


def queue_switch(caller, elf, code, rel, guarded):
    """Check every computed destination before accepting a queued call."""
    key = caller.bank, caller.name
    if key == ('INIT', 'InitLevelPlayerSetup'):
        start, count, default, cases = 0x8c, 15, 0xb4, {0: 0x48, 5: 0x48, 7: 0x48, 11: 0x48, 14: 0x48}
        prefix = (0, 0x2c62000f, 0x10400007, 0x00031080)
        loads = [(off, info & 255, elf['symbols'][info >> 8]['name'])
                 for off, info in struct.iter_unpack('<II', rel) if 0x84 <= off < 0x8c]
        level = 'sf_iplay_level_80130C88'
        if (loads != [(0x84, 5, level), (0x88, 6, level)] or caller.bindings.get(level) != 0x80130c88
                or struct.unpack_from('<II', code, 0x84) != (0x3c030000, 0x84630000)):
            raise ValueError('Unexpected player setup level load')
        guarded.append((0x84, 0xb4))
    elif key == ('MAIN', 'InterfaceUpdate'):
        start, count, default, cases = 0xb4, 10, 0xfc, {2: 0xdc, 3: 0xdc, 5: 0xec}
        prefix = (0, 0x2c62000a, 0x1040000f, 0x00031080)
        loads = [(info & 255, elf['symbols'][info >> 8]['name'])
                 for off, info in struct.iter_unpack('<II', rel) if off == 0xb0]
        if loads != [(7, 'SfInterfaceMode')] or struct.unpack_from('<I', code, 0xb0) != (0x8f830000,):
            raise ValueError('Unexpected interface mode load')
        guarded.append((0xb0, 0xdc))
    elif key in LEVEL_SWITCHES:
        start, count, load, default, cases = LEVEL_SWITCHES[key]
        branch = 0x10600000 | ((default - start - 12) // 4)
        prefix = (0x2c830000 | count, load, branch, 0x00041080)
        if struct.unpack_from('<II', code, start - 8) != (0x2484fffe, 0x00431021):
            raise ValueError('Unexpected level switch index: ' + caller.name)
        guarded.append((start - 8, start + 40))
    else:
        start, adjust, branch, default, cases = QUEUE_SWITCHES[key]
        wide = key in (('MAIN', 'sub_8008DE28'), ('MAIN', 'SPECIALObjDispatch'))
        count = 7 if default is None else 44 if wide else 41
        prefix = (adjust, 0x2c620000 | count, branch, 0x00031080)
    slots = [cases.get(i, default) for i in range(count)]
    sections = elf['sections']
    table, = (i for i, s in enumerate(sections) if s['name'] == '.rodata')
    text, = (i for i, s in enumerate(sections) if s['name'] == '.text')
    loads = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
             if elf['symbols'][info >> 8]['section'] == table and not elf['symbols'][info >> 8]['value']]
    dispatch = (*prefix, 0x3c010000, 0x00220821, 0x8c220000, 0, 0x00400008, 0)
    # The original compiler retains an unowned alignment word after the slots.
    raw = sections[table]['data']
    rows, = (s['data'] for s in sections if s['name'] == '.rel.rodata')
    entries = []
    for off, info in struct.iter_unpack('<II', rows):
        symbol = elf['symbols'][info >> 8]
        entries.append((off, info & 255, symbol['section'], symbol['value']))
    size = 4 * count
    guarded.append((start, start + 40))
    if (caller.table['size'] != size or loads != [(start + 16, 5), (start + 24, 6)]
            or struct.unpack_from('<10I', code, start) != dispatch
            or raw[:size] != struct.pack(f'<{count}I', *slots) or any(raw[size:])
            or any(lo < slot < hi for slot in slots for lo, hi in guarded)
            or entries != [(off, 2, text, 0) for off in range(0, size, 4)]):
        raise ValueError('Unexpected message caller switch: ' + caller.name)
    return start + 32


def main_loop_switch(caller, elf, code):
    """Verify all ten alternatives before accepting the indirect jump at +0x118."""
    text, = (i for i, sec in enumerate(elf['sections']) if sec['name'] == '.text')
    table, = (i for i, sec in enumerate(elf['sections']) if sec['name'] == '.rodata')
    raw = elf['sections'][table]['data']
    if (not local_table(elf, table, text, caller.size, caller)
            or struct.unpack_from('<10I', raw, 24) != (
                0x16c, 0x3f0, 0x3f0, 0x120, 0x1a0, 0x16c, 0x3f0, 0x1b0, 0x1fc, 0x3b8)
            or struct.unpack_from('<2I', code, 0x12c) != (0x14400005, 0x24040004)):
        raise ValueError('Unexpected MainLoop message switch')
    return (0x118,)


def queue_site(caller, post, refs, *, object_calls=False):
    """Check every call to the partial entry, including alternate paths into its setup."""
    key = caller.bank, caller.name
    if object_calls:
        sites = (OBJECT_SITES | DOOR_SITES | PARK_SITES)[key]
    else:
        sites = QUEUE_GROUPS[key] if key in QUEUE_GROUPS else (QUEUE_SITES[key],)
    elf = read_elf(caller.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    symbol, = (name for name, kind, delta in refs if kind == 4 and not delta
               and caller.bindings.get(name) == post.start)
    calls = [(offset, info & 255) for offset, info in struct.iter_unpack('<II', rel)
             if caller.bindings.get(elf['symbols'][info >> 8]['name']) == post.start]
    if calls != [(site, 4) for site, _ in sites]:
        raise ValueError('Unexpected queued post: ' + caller.name)
    priorities, guarded = [], []
    movie = key == ('MAIN', 'SysStopMovie')
    for site, pattern in sites:
        # The movie branch takes priority three from its delay slot.
        # Fallthrough loads two for a different interrupt and jumps past the post.
        terrain = pattern == TERRAIN_POST and (
            (key == ('MAIN', 'GameReactivateTerrain') and site == 0x4c)
            or (object_calls and key == ('INIT', 'InitLevelPlayerSetup') and site == 0xd8))
        if terrain:
            priority = 0
        elif movie:
            priority = pattern[1] & 0xffff
        else:
            priority, = (w & 0xffff for w in pattern if w >> 16 == 0x2405)
        if not terrain and not 1 <= priority <= (5 if object_calls else 4):
            raise ValueError('Unexpected queued priority: ' + caller.name)
        begin = site + 8 - 4 * len(pattern)
        if struct.unpack_from(f'<{len(pattern)}I', code, begin) != pattern:
            raise ValueError('Unexpected queued post: ' + caller.name)
        priorities.append(priority)
        guarded.append((begin, site + 8))
    door = key == ('MAIN', 'DOORObjDispatch')
    player_use = key == ('MAIN', 'PlayerUseCAS')
    restore = key == ('MAIN', 'SaveRestoreContinue')
    hotbox = key == ('MAIN', 'HotboxCallback')
    cave_switch = key == ('CAVE', 'CaveUseSwitchPair')
    if cave_switch:
        if struct.unpack_from('<7I', code, 0x118) != (
                0x24050003, 0xafa00010, 0xafa00014, 0xafa00018, 0xafa0001c, 0x0800006d, 0x00c03821):
            raise ValueError('Unexpected cave switch join')
        guarded.append((0x118, 0x134))
    if hotbox:
        if struct.unpack_from('<7I', code, 0xe8) != (
                0x24050004, 0x2406029a, 0xafa00010, 0xafa00014, 0xafa00018, 0x08000100, 0xafa0001c):
            raise ValueError('Unexpected hotbox post')
        guarded.append((0xe8, 0x104))
    if restore:
        restore_join(code, guarded)
    player_setup = key == ('INIT', 'InitLevelPlayerSetup')
    loop = key == ('MAIN', 'MainLoop')
    switch = (loop or door or player_use or player_setup or key in QUEUE_SWITCHES
              or key in LEVEL_SWITCHES or key == ('MAIN', 'InterfaceUpdate'))
    if player_setup and any(struct.unpack_from('<II', code, off) != (0x08000030, 0x24040011) for off in (0x50, 0x74)):
        raise ValueError('Unexpected player terrain post path')
    if bool(caller.table) != switch:
        raise ValueError('Unexpected message caller switch: ' + caller.name)
    if loop:
        computed = main_loop_switch(caller, elf, code)
    elif door:
        computed = door_switches(caller, elf, code, rel, guarded)
    elif key == ('MAIN', 'PLAYERObjDispatch'):
        computed = player_switch(code, rel, elf['symbols'], guarded)
    elif player_use:
        computed = player_use_switches(caller, elf, code, rel, guarded)
    else:
        computed = (queue_switch(caller, elf, code, rel, guarded),) if switch else ()
    join = QUEUE_JOIN.get(key)
    for i, (word,) in enumerate(struct.iter_unpack('<I', code[:caller.size])):
        op = word >> 26
        if op == 0 and word & 63 == 8 and word != 0x03e00008:
            if i * 4 in computed:
                continue
            raise ValueError('Unexpected computed message jump: ' + caller.name)
        if op in (1, 4, 5, 6, 7):
            target = i * 4 + 4 + 4 * signed_low(word)
        elif op == 2:
            sym, = (elf['symbols'][info >> 8] for off, info in struct.iter_unpack('<II', rel)
                    if off == i * 4 and info & 255 == 4)
            if not sym['section'] or sym['value'] or elf['sections'][sym['section']]['name'] != '.text':
                raise ValueError('Unexpected nonlocal message jump: ' + caller.name)
            target = (word & 0x3ffffff) * 4
            if join and (i * 4, target) == join[:2]:
                if struct.unpack_from('<I', code, i * 4 + 4) != (0x24050000 | join[2],):
                    raise ValueError('Unexpected queued delay slot: ' + caller.name)
                if join[2] != priorities[0]:
                    priorities.insert(0, join[2])
                join = None
                continue
        else:
            continue
        if player_setup and op == 2 and i * 4 in (0x50, 0x74) and target == 0xc0:
            continue
        if cave_switch and (i * 4, target) == (0x12c, 0x1b4):
            continue
        if hotbox and (i * 4, target) == (0xfc, 0x400):
            continue
        if restore and (i * 4, target) in ((0x1a0, 0x1c8), (0x1e4, 0x204)):
            continue
        if movie and (i * 4, target) == (0x180, 0x1a4):
            continue
        if any(begin < target < end for begin, end in guarded):
            raise ValueError('Branch bypasses message priority: ' + caller.name)
    if join:
        raise ValueError('Missing queued jump: ' + caller.name)
    return symbol, priorities[0] if len(priorities) == 1 else priorities


def queue_path(text):
    """The only edge into immediate dispatch is fallthrough when priority equals five."""
    transfers = {}
    for start, end in ((0, 0x128), (0x28c, 0x378)):
        for off in range(start, end, 4):
            word, = struct.unpack_from('<I', text, off)
            op = word >> 26
            if op in (1, 2, 3, 4, 5, 6, 7) or (op == 0 and word & 63 in (8, 9)):
                transfers[off] = word
    if transfers != {0x4c: 0x10a000bd, 0x68: 0x104000b6, 0x84: 0x16620011, 0xa8: 0x1040001b,
                     0xc4: 0x08000043, 0xcc: 0x16620013, 0xf4: 0x10400008, 0x110: 0x0040f809,
                     0x120: 0x1462005a, 0x298: 0x1840001d, 0x2c0: 0x1446000f, 0x2d8: 0x14530009,
                     0x2f0: 0x14510003, 0x2f8: 0x16270012, 0x308: 0x1440ffe9, 0x370: 0x03e00008}:
        raise ValueError('Unexpected queued message control flow')


def queue_parts(folder, post, first, imports, targets, level=False):
    """Keep the two compiler ranges for one reviewed form of dispatch."""
    if post.start != 0x80015364 or post.size != 0x378:
        raise ValueError('Unexpected message entry extent')
    name = post.name
    check_storage_words(targets, 'MAIN', name, 0x38, 0x00a0a021)
    check_storage_words(targets, 'MAIN', name, 0xcc, 0x16620013, 0x328300ff)
    check_storage_words(targets, 'MAIN', name, 0x110, 0x0040f809, 0x02e03821,
                        0x328300ff, 0x24020005, 0x1462005a, 0x3402ffff)
    check_storage_words(targets, 'MAIN', name, 0x310, 0x324200ff, 0xa6020000, 0x328200ff, 0x3c038011,
                        0x24630000 | (post.bindings['SfSysMessageQueue'] & 0xffff), 0xa6020002,
                        0xae130004, 0xae110008, 0xae15000c, 0x8c620000, 0, 0x24420001, 0xac620000)
    elf = read_elf(post.path)
    index, = (i for i, s in enumerate(elf['sections']) if s['name'] == '.text')
    text = elf['sections'][index]['data']
    queue_path(text)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    ranges = ((0, 0x128, '__sf_post_entry'), (0x28c, 0x378, '__sf_post_queue'))
    jumps = {0xc4: 0x10c}
    if level:
        ranges = ((0, 0x194, '__sf_level_entry'), (0x344, 0x378, '__sf_level_return'))
        jumps.update({0x150: 0x180, 0x18c: 0x344})
        check_storage_words(targets, 'MAIN', name, 0x24, 0xafb10044, 0x00e08821, 0xafb20048,
                            0x00809021, 0xafb40050, 0x00a0a021)
        check_storage_words(targets, 'MAIN', name, 0x128, 0x1622000b, 0x3402fffe, 0x324200ff,
                            0x00021840, 0x00621821, 0x00031880, 0xae15000c, 0x3c018010,
                            0x00230821, 0x8c222ae0, 0x08005539, 0, 0x1622000e, 0x3402fffd,
                            0x324300ff, 0x00031040, 0x00431021, 0x3c038013, 0x8c630c8c, 0x00021080,
                            0x00431021, 0x8c420004, 0, 0x0040f809, 0x02002021, 0x080055aa, 0)
    required = {off: (4, ranges[0][2] if dest < ranges[0][1] else ranges[1][2]) for off, dest in jumps.items()}
    for symbol, pairs in (
        ('SfSysMessageQueue', ((0x54, 0x58), (0x28c, 0x290), (0x2b0, 0x2b8), (0x2c8, 0x2d0),
                               (0x2e0, 0x2e8), (0x31c, 0x320))),
        ('SfSysGlobalMessageHandlers', ((0x98, 0xa0), (0xb8, 0xc0))),
        ('SfSysLevelMessageTable', ((0xdc, 0xe0),)),
    ):
        for hi, lo in pairs:
            required[hi], required[lo] = (5, symbol), (6, symbol)
    if level:
        required = {off: row for off, row in required.items() if off < 0x194}
        for hi, lo, symbol in ((0x144, 0x14c, 'SfSysGlobalMessageHandlers'),
                               (0x16c, 0x170, 'SfSysLevelMessageTable')):
            required[hi], required[lo] = (5, symbol), (6, symbol)
    parts = {}
    for key, (start, end, label) in enumerate(ranges, first):
        part = Unit('MAIN', dict(name=label, address=post.start + start, size=end - start),
                    folder / f'{key}.o', True, post.bindings.copy())
        body = bytearray(text[start:end])
        relocs = []
        for off, info in struct.iter_unpack('<II', rel):
            if not start <= off < end:
                continue
            sym, kind = elf['symbols'][info >> 8], info & 255
            if sym['section']:
                word, = struct.unpack_from('<I', text, off)
                if (sym['section'] != index or sym['value'] or off not in jumps or kind != 4
                        or word != 0x08000000 | (jumps[off] >> 2)):
                    raise ValueError('Unexpected local message jump')
                target = label
                if not start <= jumps[off] < end:
                    # The epilogue now has its own input. Rebase the original
                    # R_MIPS_26 addend from .text + 0x344 to that input + 0.
                    dest, _, target = ranges[1]
                    if jumps[off] != dest:
                        raise ValueError('Unexpected message return offset')
                    part.bindings[target] = post.start + dest
                    struct.pack_into('<I', body, off - start, word - (dest >> 2))
            else:
                target = sym['name']
            if required.pop(off, None) != (kind, target):
                raise ValueError('Unexpected queued relocation: ' + target)
            relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16'}[kind]
            relocs.append(f'.reloc {label}+{off - start},{relocation},{target}')
        assemble_text(folder, key, part, body, relocs)
        imports[key] = inspect(part, part.path)
        if not isinstance(imports[key], set):
            raise ValueError('Invalid message range: ' + str(imports[key]))
        parts[key] = part
        targets['MAIN', label] = targets['MAIN', name][start:end]
    if required:
        raise ValueError('Missing queued relocations')
    parts[first].peers.add(first + 1)
    return parts


LEVEL_POSTS = (
    ('MAIN', 'MainLoop', 0x144, 4, 'SysPostMessage'),
    ('MAIN', 'SysExecute', 0x70, 4, 'sub_80015364'),
    ('INIT', 'ENTEROverlay', 0x6ec, 1, 'sf_enter_SysPostMessage'),
)


def level_post_input(folder, key, caller, start, message, symbol, post, imports, targets):
    """Prove priority five and level recipient on each path into the direct call."""
    name, bank = caller.name, caller.bank
    words = [0x24040000 | message, 0x24050005, 0x3406fffe, 0x3407fffe]
    required = {}
    if name == 'MainLoop':
        # Taken branch with the message number in its delay slot.
        check_storage_words(targets, bank, name, 0xfc, 0x2c62000a, 0x104000bb, 0x00031080,
                            0x3c018001, 0x00220821, 0x8c220018, 0, 0x00400008, 0)
        check_storage_words(targets, bank, name, 0x12c, 0x14400005, 0x24040004,
                            0x0c0058a7, 0, 0x08005269, 0)
        words = words[1:]
        table = targets[bank, name, 'table']
        if len(table) != 64 or any(start <= value - caller.start < start + 32
                                   for value, in struct.iter_unpack('<I', table[24:])):
            raise ValueError('Unexpected immediate post switch')
    if name == 'ENTEROverlay':
        words.extend((0x2402ffff, 0x3c010000, 0xa0200000, 0x3c010000, 0xa0200000, 0x3c010000, 0xac220000))
        for off, field in ((0x700, 'sf_enter_alerted_80116A95'), (0x708, 'sf_enter_failed_80116B24'),
                           (0x710, 'sf_enter_word_80116B4C')):
            required[off], required[off + 4] = (5, field), (6, field)
    words.extend((0xafa00010, 0xafa00014, 0xafa00018, 0x0c000000, 0xafa0001c))
    end = start + len(words) * 4
    required[end - 8] = (4, symbol)
    elf = read_elf(caller.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    if caller.bindings.get(symbol) != post.start or code[start:end] != struct.pack(f'<{len(words)}I', *words):
        raise ValueError('Unexpected immediate post arguments: ' + name)
    for i, (word,) in enumerate(struct.iter_unpack('<I', targets[bank, name])):
        op, site = word >> 26, i * 4
        if op in (1, 4, 5, 6, 7):
            dest = site + 4 + 4 * signed_low(word)
        elif op == 2:
            dest = (0x80000000 | (word & 0x3ffffff) << 2) - caller.start
        elif op == 0 and word & 63 == 8 and word != 0x03e00008:
            if name == 'MainLoop' and site == 0x118 and word == 0x00400008:
                continue
            raise ValueError('Unexpected computed level jump: ' + name)
        else:
            continue
        if start <= dest < end and not (name == 'MainLoop' and site == 0x12c and dest == start):
            raise ValueError('Branch into immediate post: ' + name)
    label = '__sf_level_' + name
    part = Unit(bank, dict(name=label, address=caller.start + start, size=end - start),
                folder / f'{key}.o', True, caller.bindings)
    relocs = []
    for off, info in struct.iter_unpack('<II', rel):
        if start <= off < end:
            sym, kind = elf['symbols'][info >> 8], info & 255
            if sym['section'] or sym['value'] or required.pop(off, None) != (kind, sym['name']):
                raise ValueError('Unexpected immediate post relocation: ' + name)
            relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16'}[kind]
            relocs.append(f".reloc {label}+{off - start},{relocation},{sym['name']}")
    if required:
        raise ValueError('Missing immediate post relocation: ' + name)
    assemble_text(folder, key, part, code[start:end], relocs)
    imports[key] = inspect(part, part.path)
    if not isinstance(imports[key], set) or (symbol, 4, 0) not in imports[key]:
        raise ValueError('Invalid immediate post input: ' + name)
    targets[bank, label] = targets[bank, name][start:end]
    return part


def level_posts(folder, post, first, resident, units, imports, targets, gp):
    local, expected = imports.copy(), targets.copy()
    parts = queue_parts(folder, post, first, local, expected, level=True)
    pool = {k: u for k, u in resident.items() if u.storage or u.name == 'D_80102ACC'}
    roots, rows = [], []
    for key, (bank, name, start, message, symbol) in enumerate(LEVEL_POSTS, first + 2):
        caller, = (units[k] for k in imports if units[k].bank == bank and units[k].name == name)
        parts[key] = level_post_input(folder, key, caller, start, message, symbol, post, local, expected)
        roots.append(key)
        rows.append(dict(caller=name, site=hex(parts[key].start + parts[key].size - 8), message=message))
    pool.update(parts)
    linked, edges = queued_graph(folder, 'LEVEL-post', pool, local, expected, gp, first, dict.fromkeys(roots, 5), roots)
    if set(roots) != {k for k in linked if first in edges[k]} or first + 1 not in edges[first]:
        raise ValueError('Incomplete level message proof')
    return dict(image='LEVEL-post.elf', priority=5, recipient=0xfffe, calls=rows)


QUEUED_CAS_LISTS = (
    (26, 1, 0x15fc, 0x1634, 'sf_cas_cb_8010416C', 'sub_80021B68', 'GameCamDeathViewCASAnimCB'),
    (51, 25, 0x1c94, 0x1cb4, 'sf_cas_cb_8010415C', 'sub_80024F94', 'PlayerOpenDoorCASAnimCB'),
    (128, 50, 0x1d14, 0x1d24, 'sf_cas_cb_801041F4', 'D_8006CD78', 'SoundPlayXACASAnimCB'),
)


def queued_cas_inputs(init, selected, needed, edges, targets, entries=QUEUED_CAS_LISTS):
    """Trace INIT's callback field stores to complete lists and resident queued handlers."""
    elf = read_elf(init.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = defaultdict(list)
    for off, info in struct.iter_unpack('<II', rel):
        refs[off].append((elf['symbols'][info >> 8]['name'], info & 255))
    names = {u.name: key for key, u in selected.items() if u.bank == 'MAIN'}
    base = init.bindings['gCASAnimInfo']
    rows = {}
    for slot, frame, hi, store, name, symbol, handler in entries:
        key, callback = names[name], names[handler]
        table, function = selected[key], selected[callback]
        field = slot * 32 + 28
        data, words = word_relocations(table)
        if (init.bank != 'INIT' or init.name != 'CASAnimInit' or base != 0x80129a90
                or init.bindings.get(name) != table.start or table.size != 16 or table.code
                or struct.unpack_from('<II', text, hi) != (0x3c020000, 0x24420000)
                or any(w >> 26 not in (40, 43) and w != 0x3c010000
                       for w, in struct.iter_unpack('<I', text[hi + 8:store]))
                or refs[hi] != [(name, 5)] or refs[hi + 4] != [(name, 6)]
                or refs[store - 4] != [('gCASAnimInfo', 5)] or refs[store] != [('gCASAnimInfo', 6)]
                or struct.unpack_from('<II', text, store - 4) != (0x3c010000, 0xac220000 | field)
                or words != {4: [(symbol, 2, 0, 0)]} or data != struct.pack('<4i', frame, 0, -1, 0)
                or table.bindings.get(symbol) != function.start or not function.code
                or callback not in needed or edges[key] != {callback}):
            raise ValueError('Incomplete queued CAS list: ' + name)
        check_storage_words(targets, 'INIT', init.name, hi, 0x3c028010, 0x24420000 | (table.start & 0xffff))
        check_storage_words(targets, 'INIT', init.name, store - 4, 0x3c018013, 0xac220000 | ((base + field) & 0xffff))
        rows[key] = dict(slot=slot, frame=frame, callback=handler, table=name)
    return rows


INTERFACE_MODES = ('InterfaceModeRadarAnimate', 'InterfaceModeScopeAnimate',
                   'InterfaceModeNightvisionAnimate', 'InterfaceModeMenuAnimate',
                   'InterfaceModeInfraredAnimate', 'sub_80044780', 'sub_800447E4')


def check_interface_modes(table, handlers):
    data, refs = word_relocations(table)
    expected = {4 * i: [(name, 2, 0, 0)] for i, name in enumerate(INTERFACE_MODES)}
    if (table.start != 0x80011b8c or table.size != 28 or data != bytes(28) or refs != expected
            or any(table.bindings.get(name) != handlers[name].start or not handlers[name].code
                   or handlers[name].bank != 'MAIN' for name in INTERFACE_MODES)):
        raise ValueError('Unexpected interface mode table')


def queued_graph(folder, image, pool, imports, targets, gp, first, direct, roots, **bounds):
    """Retain only the requested dependency closure and recheck all partial-post callers."""
    trace = {}
    closed, _, _ = select_providers(pool, imports, trace)
    needed, todo = set(), list(roots)
    while todo:
        key = todo.pop()
        if key not in needed:
            needed.add(key)
            todo.extend(trace['edges'][key])
    if not needed <= set(closed):
        missing = [pool[k].name for k in sorted(needed - set(closed))]
        raise ValueError(f'Missing providers for {image}: {missing}')
    selected = {k: pool[k] for k in sorted(needed)}
    final = {}
    linked, missing = link(folder, image, selected, imports, targets, gp, trace=final, **bounds)
    edges = final['edges']
    callers = {k for k in linked if first in edges[k]}
    if (missing or set(linked) != needed or not callers or not callers <= direct.keys()
            or any(first + 1 in edges[k] for k in linked if k != first)):
        raise ValueError('Invalid queued proof: ' + image)
    return linked, edges


def interface_calls(folder, pool, imports, targets, gp, first, direct):
    """Check the seven animators with TITLE and INIT present at their disjoint addresses."""
    names = {u.name: k for k, u in pool.items()}
    table = 'D_80011B8C'
    required = {table, 'InterfaceAnimate', 'InterfaceForceOff', *INTERFACE_MODES,
                'InitAnimateModeSixScreen', 'AnimateMemCardScreen'}
    if len(names) != len(pool) or not required <= names.keys():
        raise ValueError('Missing or duplicated interface providers')
    check_interface_modes(pool[names[table]], {name: pool[names[name]] for name in INTERFACE_MODES})
    forwards = (('sub_80044780', 'INIT', 'InitAnimateModeSixScreen', 'SfOvlEntry_8014E1B8'),
                ('sub_800447E4', 'TITLE', 'AnimateMemCardScreen', 'SfOvlEntry_80146DE8'))
    for caller, bank, name, symbol in forwards:
        entry = pool[names[name]]
        if entry.bank != bank or not entry.code:
            raise ValueError('Unexpected interface bank: ' + name)
        overlay_call_bytes(pool[names[caller]], 0x38, symbol, 0x02002021, entry)
    linked, edges = queued_graph(folder, 'INTERFACE-call', pool, imports, targets, gp, first, direct,
                                 [names['InterfaceForceOff']])
    if not required <= {pool[k].name for k in linked}:
        raise ValueError('Missing interface dependencies')
    crossings = {(pool[k].name, pool[j].name) for k in linked if pool[k].bank == 'MAIN'
                 for j in edges[k] if pool[j].bank != 'MAIN'}
    if crossings != {(caller, name) for caller, _, name, _ in forwards}:
        raise ValueError('Invalid interface proof')
    return dict(image='INTERFACE-call.elf', modes=list(INTERFACE_MODES),
                functions=['InterfaceAnimate', 'InterfaceForceOff', *INTERFACE_MODES[-2:]],
                overlays={bank: name for _, bank, name, _ in forwards})


STATE_PATHS = {
    'SysUnhalt': ('UnpauseTerrainStream', 'SysStatePop'),
    'NPCCopKilledWashington': ('LevelMissionFailed', 'NPCHazmatStopAndDestroy'),
    'LevelFailIfNotEnding': ('LevelShowFailureAndRestart',),
    'LevelShowFailureAndRestart': ('LevelMissionCtrMsg', 'LevelRestartTimerCallback', 'LevelRequestRestart'),
    'SysStatePush': ('SfSysStateApply',),
    'SysStatePop': ('SfSysStateApply',),
    'SysSetState': ('SfSysStateApply',),
    'SfSysStateApply': ('titleOverlayId', 'SysLoadOverlay', 'SysLoadTextureCacheOverlay',
                        'EGSDisplayMalloc', 'SysStall', 'SysFinishStallCallback'),
    'SysMovieTransitionTick': ('SysLoadOverlay', 'tcacheOverlayId'),
    'SysFinishStallCallback': ('SysStatePop', 'InterfaceForceOff'),
    'SysStall': ('strcpy', 'SysStatePush', 'SysStreamTextureCacheOverlay'),
    'SysHalt': ('SysStatePush',),
    'LevelDoRestart': ('InterfaceForceOff', 'SysHalt'),
    'LevelRequestRestart': ('LevelDoRestart',),
    'LevelRestartTimerCallback': ('LevelRequestRestart',),
    'LevelMissionFailed': ('LevelRestartTimerCallback', 'SysPlayXA'),
    'SysLoadTextureCacheOverlay': ('SysLoadOverlay', 'tcacheOverlayId'),
    'SysStreamTextureCacheOverlay': ('StreamOverlay', 'tcacheOverlayId', 'titleOverlayId'),
    'SysLoadOverlay': ('tcacheOverlayId', 'titleOverlayId', 'D_INIT_8014C0A8'),
    'EGSDisplayMalloc': ('EGSDisplayCameraMalloc',),
    'EGSDisplayCameraMalloc': ('D_INIT_8014C0A8', 'D_INIT_80155098'),
}


def state_inputs(image, interface, candidates, imports, targets):
    pool = interface.copy()
    bank_id, header = cache_header(image)
    for bank, names in (('MAIN', STATE_PATHS), ('TITLE', ('titleOverlayId',)),
                        (bank_id, (header,)),
                        ('INIT', ('ClearHeapBelow', 'D_INIT_8014C0A8', 'D_INIT_80155098'))):
        pool.update((k, u) for k, u in candidates[bank].items() if u.name in names)
    keys = {u.name: k for k, u in pool.items()}
    cache, title = keys[header], keys['titleOverlayId']
    head, last = pool[keys['ClearHeapBelow']].init_bounds
    loader, stream = keys['SysLoadOverlay'], keys['SysStreamTextureCacheOverlay']
    camera = keys['EGSDisplayCameraMalloc']
    local = imports.copy()
    local[loader] = buffered_loader_imports(image, pool[loader], imports[loader], pool[cache],
                                            pool[title], pool[head], targets)
    local[stream] = stream_capacity_imports(pool[stream], imports[stream], pool[cache], pool[title], targets)
    local[camera] = packet_refs(pool[camera], imports[camera])
    for k, peers in ((loader, {title}), (stream, {cache, title}), (camera, {head, last})):
        pool[k] = replace(pool[k], peers=pool[k].peers | peers)
    copy = pool[keys['strcpy']]
    if copy.row.get('library') != 'LIBC.LIB' or copy.row.get('module') != 'C25':
        raise ValueError('Unexpected state copy provider')
    overlay_call_bytes(pool[keys['SysStall']], 0x94, 'strcpy', 0x27a50010, copy)
    if targets['MAIN', 'D_80010090'] != b'TITLE.OVL\0\0\0':
        raise ValueError('Unexpected state overlay name')
    check_storage_words(targets, 'MAIN', 'SfSysStateApply', 0xa4, 0x3c048001, 0x24840090,
                        0x3c058014, 0x24a56630, 0x0c005680, 0x24060001)
    return pool, keys, local, (cache, title), last


def message_row(folder, table, number, handler, key, pool, imports, targets):
    """Keep the original ID, handler relocation and null post callback for one active message."""
    symbol, owner = {4: ('D_80034C28', 'GameSysJoystick'),
                     17: ('GameReactivateTerrain', 'GameReactivateTerrain')}[number]
    data, refs = word_relocations(table)
    off = number * 12
    if (table.bank != 'MAIN' or table.name != 'D_80102AF4' or table.start != 0x80102af4 or table.size != 552
            or handler.bank != 'MAIN' or handler.name != owner or not handler.code
            or table.bindings.get(symbol) != handler.start
            or {pos: r for pos, r in refs.items() if off <= pos < off + 12} != {off + 4: [(symbol, 2, 0, 0)]}
            or struct.unpack_from('<III', data, off) != (number, 0, 0)):
        raise ValueError('Unexpected level message row')
    check_storage_words(targets, 'MAIN', table.name, off, number, handler.start, 0)
    check_storage_words(targets, 'MAIN', 'GameSysTableHook', 0, 0x3c028010, 0x24422af4, 0x3c018013, 0xac220c8c)
    check_storage_words(targets, 'MAIN', 'SysExecute', 0x244, 0x96030000, 0, 0x00031040, 0x00431021,
                        0x3c038013, 0x8c630c8c, 0x00021080, 0x00431021, 0x8c420004)
    label = f'__sf_level_row_{number}'
    path = folder / f'{key}.o'
    row = Unit('MAIN', dict(name=label, address=table.start + off, size=12), path, False, {symbol: handler.start})
    asm = f'.data\n.globl {label}\n{label}:\n.word {number},{symbol},0\n'
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', path], input=asm.encode(), check=True)
    imports[key] = inspect(row, path)
    if imports[key] != {(symbol, 2, 0)}:
        raise ValueError('Lost message callback relocation')
    pool[key] = row
    targets['MAIN', label] = targets['MAIN', table.name][off:off + 12]


def terrain_start(folder, caller, key, pool, imports, targets, first):
    """Only the common final post of InitLevelPlayerSetup belongs to this input."""
    symbol = 'sf_iplay_SysPostMessage'
    elf = read_elf(caller.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255, elf['symbols'][info >> 8]['name']) for off, info in struct.iter_unpack('<II', rel)
            if 0xbc <= off < 0xe0]
    if (caller.bank != 'INIT' or caller.name != 'InitLevelPlayerSetup' or caller.start != 0x801537ac
            or refs != [(0xd8, 4, symbol)] or struct.unpack_from('<9I', text, 0xbc) != TERRAIN_POST):
        raise ValueError('Unexpected start terrain message')
    # Both direct jumps enter at +0xc0 after loading message 17 in
    # the delay slot. The level switch reaches this jump or falls
    # through the same setup at +0xbc after restoring the player.
    check_storage_words(targets, 'INIT', caller.name, 0x48, 0x0c009f13, 0, 0x08054e1b, 0x24040011)
    check_storage_words(targets, 'INIT', caller.name, 0x74, 0x08054e1b, 0x24040011)
    check_storage_words(targets, 'INIT', caller.name, 0x84, 0x3c038013, 0x84630c88, 0, 0x2c62000f,
                        0x10400007, 0x00031080, 0x3c018015, 0x00220821, 0x8c22c4a0, 0,
                        0x00400008, 0, 0x0c0249a3, 0, 0x24040011)
    jump = targets['INIT', caller.name, 'table']
    if jump != b''.join(struct.pack('<I', caller.start + (0x48 if i in (0, 5, 7, 11, 14) else 0xb4))
                        for i in range(15)):
        raise ValueError('Unexpected player setup switch')
    overlay_call_bytes(caller, 0xd8, symbol, 0xafa0001c, pool[first])
    label = '__sf_start_terrain'
    part = Unit('INIT', dict(name=label, address=caller.start + 0xbc, size=36), folder / f'{key}.o',
                True, {symbol: pool[first].start})
    assemble_text(folder, key, part, text[0xbc:0xe0], [f'.reloc {label}+28,R_MIPS_26,{symbol}'])
    imports[key] = inspect(part, part.path)
    if imports[key] != {(symbol, 4, 0)}:
        raise ValueError('Lost start terrain relocation')
    pool[key] = part
    targets['INIT', label] = targets['INIT', caller.name][0xbc:0xe0]


TERRAIN_PATHS = ('GameReactivateTerrain', 'TerrainUpdateActivation', 'ActivateSector', 'DeactivateSector',
                 'FindBadCacheEntries', 'SectorActivated', 'TerrainStreamCallback', 'AllocateFromTerrainCache',
                 'FlushStreamRequests', 'StreamVramPage')


def state_calls(folder, interface, candidates, imports, targets, gp, first, direct, table, setup, key):
    """Resolve state transitions with the actual TITLE, TCACHE and INIT bounds."""
    pool, keys, local, (cache, title), last = state_inputs('STATE-call', interface, candidates, imports, targets)
    for bank, names in (('MAIN', TERRAIN_PATHS), ('INIT', ('InitSetReadyFlag',))):
        for k, u in candidates[bank].items():
            if u.name in names:
                pool[k] = u
                keys[u.name] = k
    targets, direct = targets.copy(), direct.copy()
    repeat = keys['GameReactivateTerrain']
    activate = keys['TerrainUpdateActivation']
    message_row(folder, table, 17, pool[repeat], key, pool, local, targets)
    terrain_start(folder, setup, key + 1, pool, local, targets, first)
    direct[key + 1] = 0
    overlay_call_bytes(pool[repeat], 0x18, 'TerrainUpdateActivation', 0x00002021, pool[activate])
    roots = [keys[name] for name in (*STATE_PATHS, 'ClearHeapBelow')] + [key, key + 1]
    linked, edges = queued_graph(folder, 'STATE-call', pool, local, targets, gp, first, direct, roots,
                                 cache_bounds=(cache, title), packet_end=last)
    external = {pool[j].name for k in linked if pool[k].bank == 'MAIN'
                for j in edges[k] if pool[j].bank != 'MAIN'}
    if (edges[key] != {repeat} or activate not in edges[repeat] or direct[repeat] != 0
            or direct[activate] != [2, 1, 4] or not {keys[n] for n in TERRAIN_PATHS} <= set(linked)):
        raise ValueError('Incomplete terrain activation path')
    if external != {'InitAnimateModeSixScreen', 'AnimateMemCardScreen', 'tcacheOverlayId', 'InitSetReadyFlag',
                    'titleOverlayId', 'D_INIT_8014C0A8', 'D_INIT_80155098'}:
        raise ValueError('Unexpected state overlay references')
    for name, deps in STATE_PATHS.items():
        if not set(deps) <= {pool[k].name for k in edges[keys[name]]}:
            raise ValueError('Incomplete state path: ' + name)
    return dict(image='STATE-call.elf', functions=list(STATE_PATHS), level=pool[title].name,
                activation=list(TERRAIN_PATHS), message=17, priority=0, posts=direct[activate],
                cache_size=pool[title].start - pool[cache].start, packet_start=hex(pool[last].start + pool[last].size))


CARD_CALLS = {
    'TitleSetupCardScreen': ((0x68, 'MemCardStart', 0),),
    'TitleCardShutdown': ((8, 'MemCardStop', 0),),
    'TitleRunCardOp': ((0x40, 'MemCardExist', 0x00002021), (0x50, 'MemCardAccept', 0x00002021),
                       (0xb8, 'MemCardWriteFile', 0xa5030000), (0x1d4, 'MemCardReadFile', 0)),
    'TitleFormatCardConfirm': ((0x14, 'MemCardSync', 0x00003021), (0x1c, 'MemCardFormat', 0x00002021)),
    'TitleWriteSaveSlot': ((0x4c, 'MemCardSync', 0x25100280), (0x6c, 'MemCardWriteFile', 0x02003821)),
    'TitleCreateCardFileConfirm': ((0x18, 'MemCardSync', 0x00003021), (0x30, 'MemCardCreateFile', 0x24060001),
                                   (0x64, 'MemCardWriteFile', 0xafa20010), (0xbc, 'MemCardSync', 0x00003021)),
}


TITLE_GAME_CARD_CALLS = {
    'TitleMainMenuSelect': ((0xf8, 'MemCardSync', 0x3021), (0x134, 'MemCardSync', 0x3021),
                            (0x168, 'MemCardGetDirentry', 0xafa20014), (0x22c, 'MemCardSync', 0x3021)),
    'TitleExecute': ((0x2a0, 'MemCardSync', 0x27a60014),),
}


def card_caller(unit, refs, providers, calls_by_name=CARD_CALLS):
    """Bind only reviewed, direct calls to the original MOVIE card routines."""
    bindings = unit.bindings.copy()
    externals = {r['name']: integer(r['address']) for r in unit.row.get('external_functions', ())
                 if r.get('bank') == 'MOVIE'}
    elf = read_elf(unit.path)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    sites = [(off, info & 255, elf['symbols'][info >> 8]['name']) for off, info in struct.iter_unpack('<II', rel)
             if elf['symbols'][info >> 8]['name'] in externals]
    calls = calls_by_name[unit.name]
    if unit.bank != 'TITLE' or [off for off, _, _ in sites] != [off for off, _, _ in calls]:
        raise ValueError('Unexpected card calls: ' + unit.name)
    for (off, kind, sym), (_, name, delay) in zip(sites, calls):
        entry = providers[name]
        if (kind != 4 or unit.bindings[sym] is not None or entry.bank != 'MOVIE' or not entry.code
                or entry.start != externals[sym] or (sym, kind, 0) not in refs):
            raise ValueError('Unexpected card provider: ' + name)
        bindings[sym] = entry.start
        overlay_call_bytes(replace(unit, bindings=bindings), off, sym, delay, entry)
    return replace(unit, bindings=bindings)


def title_card_inputs(interface, candidates, imports, calls=CARD_CALLS):
    """Link the card operations while MOVIE, TITLE and INIT occupy distinct bank ranges."""
    pool = {**interface, **candidates['TITLE'], **candidates['MOVIE']}
    providers = {u.name: u for u in candidates['MOVIE'].values() if u.code}
    title = {u.name: k for k, u in candidates['TITLE'].items()}
    for name in calls:
        k = title[name]
        pool[k] = card_caller(pool[k], imports[k], providers, calls)
    return pool, title


def title_card_calls(folder, interface, candidates, imports, targets, gp, first, direct):
    pool, title = title_card_inputs(interface, candidates, imports)
    functions = [*CARD_CALLS, 'TitleCardResult', 'TitleEnterMode8', 'TitleSetMode10', 'TitleQueueMode10',
                 'TitleSelectSlotMode', 'TitleOpenSaveScreen', 'TitleSelectCardAction']
    linked, edges = queued_graph(folder, 'CARD-call', pool, imports, targets, gp, first, direct,
                                 [title[name] for name in functions])
    actual = {(pool[k].name, pool[j].name) for k in linked if pool[k].bank == 'TITLE'
              for j in edges[k] if pool[j].bank == 'MOVIE'}
    expected = {(name, callee) for name, sites in CARD_CALLS.items() for _, callee, _ in sites}
    if actual != expected or title['mFileHeader'] not in edges[title['TitleCreateCardFileConfirm']]:
        raise ValueError('Invalid card dependency graph')
    return dict(image='CARD-call.elf', functions=functions, calls=sum(map(len, CARD_CALLS.values())))


MOVIE_STATE_PATHS = {
    'PlayerChangeSniperWpnCAS': ('SniperSetMode',),
    'DamageDeathCAS': ('SniperSetMode', 'EGSAnimShowDetailDef'),
    'SniperToggleMode': ('SniperSetMode',),
    'GameSysJoystick': ('EGSDeviceControllerRead', 'JoystickUpdateController', 'JoystickUpdateWeaponSelect',
                        'SysStopMovie', 'PlayerConfirmOrders', 'iJoystickFadeCB', '__sf_post_entry'),
    'iJoystickFadeCB': ('SysHalt', 'SysStatePop'),
    'ObjectDoMovieEx': ('iObjectDoMovieEx', 'SysStall', 'SniperSetMode', 'sprintf'),
    'iObjectDoMovieEx': ('InterfaceForceOff', 'SysStatePop', 'SysPlayMovie'),
    'SniperSetMode': ('ObjectAimModeEnter', 'ObjectAimModeExit', 'StreamWaitVramSwap'),
    'ObjectAimModeEnter': ('SysLoadTextureCacheOverlay',),
    'ObjectAimModeExit': ('ObjectAimModeEnter',),
    'StreamWaitVramSwap': ('SysStatePush',),
    'LevelPlaySOLMovie': ('SysPlayMovie',),
    'LevelEOLFadeDone': ('LevelEOLMovieWaitXA',),
    'LevelEOLMovieWaitXA': ('LevelDoEOLMovie',),
    'LevelDoEOLMovie': ('SysPlayMovie', 'SysStatePop'),
    'SysPlayMovie': ('MovieOpen', 'SysPlayMovieCB', 'SysStopMovie'),
    'SysPlayMovieCB': ('SysStatePush',),
    'SysStopMovie': ('MovieClose', 'SysStatePop', 'GameSysEOL', 'StreamVramPage', '__sf_post_entry'),
    'StreamVramPage': ('SysLoadTextureCacheOverlay',),
    'GameSysEOL': ('SysChangeLevel', 'SysSaveScreen', 'InterfaceForceOff'),
    'SysChangeLevel': ('SysHalt',),
    'SysSaveScreen': ('SysStatePush', 'TitleOpenSaveScreen'),
}
MOVIE_TITLE_PATHS = {
    'TitlePlayIntro': ('SysPlayMovie',),
    'TitleStopMovieSprites': ('SysStopMovie',),
    'TitleStartAttractMovie': ('SysPlayMovie',),
    'TitleAdvanceAttractMovie': ('SysPlayMovie', 'SysStopMovie', 'D_MOVIE_80141A20'),
    'TitleLoadWindow': ('SysPlayMovie',),
    'TitlePopModeUnlessBusy': ('D_MOVIE_80141A20',),
    'TitleUpdateCardMenuSprites': ('D_MOVIE_80141A20', 'D_MOVIE_80141A24'),
}


def movie_guard(loop, flag, stop):
    """Extract only MainLoop's flag test and fallthrough call from state three."""
    name = 'gMovieOpenFlag'
    elf = read_elf(loop.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255, elf['symbols'][info >> 8]['name']) for off, info in struct.iter_unpack('<II', rel)
            if 0x120 <= off < 0x13c]
    if (loop.bank != 'MAIN' or not loop.code or loop.name != 'MainLoop' or loop.start != 0x800145b4
            or flag.bank != 'MOVIE' or flag.name != 'D_MOVIE_80141A20' or flag.start != 0x80141a20
            or flag.code or flag.storage or flag.size != 4 or loop.bindings.get(name) != flag.start
            or stop.bank != 'MAIN' or stop.name != 'SysStopMovie' or not stop.code
            or refs != [(0x120, 5, name), (0x124, 6, name), (0x134, 4, stop.name)]
            or struct.unpack_from('<5I', text, 0x120) != (0x3c020000, 0x90420000, 0, 0x14400005, 0x24040004)):
        raise ValueError('Unexpected MainLoop movie flag')
    overlay_call_bytes(loop, 0x134, stop.name, 0, stop)
    return text[0x120:0x13c]


# Keep the two paths on either side of SysInit's mode-depth jump as
# separate inputs. Both use the original compiler pool and addends.
STARTUP_STEPS = (
    (0x80014d6c, 0xdc, '__sf_init_devices', (
        0x24040180, 0x240500f0, 0x0c000000, 0x00003021, 0x0c000000, 0, 0x0c000000, 0,
        0x3c040000, 0x24840000, 0x0c000000, 0x00002821, 0x0c000000, 0, 0x0c000000, 0), {
            0xe4: (4, 'EGSDeviceGraphicsInit'), 0xec: (4, 'EGSDeviceCounterInitSystemClock'),
            0xf4: (4, 'EGSDeviceCdInit'), 0xfc: (5, '__sf_pool_80010050'), 0x100: (6, '__sf_pool_80010050'),
            0x104: (4, 'SysLoadTextureCacheOverlay'), 0x10c: (4, 'EGSDeviceControllerInit'),
            0x114: (4, 'EGSDisplayInit')}),
    (0x80014d6c, 0x138, '__sf_init_systems', (
        0x0c000000, 0, 0x0c000000, 0, 0x0c000000, 0, 0x0c000000, 0, 0x0c000000, 0,
        0x0c000000, 0, 0x0c000000, 0, 0x3c040000, 0x2484000c, 0x3c050000, 0x24a50000,
        0x0c000000, 0x00003021, 0x0c000000, 0, 0x0c000000, 0, 0x0c000000, 0, 0x0c000000,
        0, 0x0c000000, 0, 0x24020ad4, 0x3c010000, 0x00220821, 0xa4200004, 0x2442ffe4,
        0x0441fffb, 0, 0x3c010000, 0xac200000, 0x0c000000, 0x323000ff), {
            0x138: (4, 'EGSDisplayInit'), 0x140: (4, 'EGSDisplayReinitCameras'),
            0x148: (4, 'EGSDeviceRender'), 0x150: (4, 'EGSDeviceRender'),
            0x158: (4, 'PauseTerrainStream'), 0x160: (4, 'UnpauseTerrainStream'), 0x168: (4, 'BreakDraw'),
            0x170: (5, '__sf_pool_80010050'), 0x174: (6, '__sf_pool_80010050'),
            0x178: (5, 'sf_upstream_heap_boundary'), 0x17c: (6, 'sf_upstream_heap_boundary'),
            0x180: (4, 'SysLoadOverlay'), 0x188: (4, 'SYSCasInit'), 0x190: (4, 'SYSCameraInit'),
            0x198: (4, 'SYSMovementInit'), 0x1a0: (4, 'SYSGameInit'), 0x1a8: (4, 'ShadowInit'),
            0x1b4: (5, 'SfSysMessageQueue'), 0x1bc: (6, 'SfSysMessageQueue'),
            0x1cc: (5, 'SfSysMessageQueue'), 0x1d0: (6, 'SfSysMessageQueue'), 0x1d4: (4, 'GameSysTableHook')}),
)


# Row four is already a separate input. Rows 1, 14 and 16 have open handlers.
MESSAGE_RANGES = ((0, 1), (2, 4), (5, 14), (15, 16), (17, 46))
MESSAGE_HANDLERS = {
    3: ('D_80016CE4', 'sub_80016CE4'), 15: ('InterfaceCountdownUpdate', 'InterfaceCountdownUpdate'),
    17: ('GameReactivateTerrain', 'GameReactivateTerrain'), 31: ('sub_80086830', 'TextUpdate'),
    33: ('D_80016BFC', 'GameSysEOL'),
}


def startup_rows(folder, table, first, pool, keys, imports, targets):
    """Keep ID, handler and post callback together, including verified empty records."""
    data, refs = word_relocations(table)
    if table.start != 0x80102af4 or table.size != 46 * 12 or table.name != 'D_80102AF4' or len(data) != table.size:
        raise ValueError('Unexpected level message table')
    for key, (lo, hi) in enumerate(MESSAGE_RANGES, first):
        bindings, body, expected = {}, [], {}
        for n in range(lo, hi):
            off = n * 12
            if struct.unpack_from('<III', data, off) != (n, 0, 0):
                raise ValueError('Unexpected message ID or pointer addend')
            alias, addr = '0', 0
            if n in MESSAGE_HANDLERS:
                alias, owner = MESSAGE_HANDLERS[n]
                handler = pool[keys[owner]]
                if handler.bank != 'MAIN' or not handler.code or table.bindings.get(alias) != handler.start:
                    raise ValueError('Unexpected level callback: ' + owner)
                bindings[alias] = addr = handler.start
                expected[off + 4] = [(alias, 2, 0, 0)]
            check_storage_words(targets, 'MAIN', table.name, off, n, addr, 0)
            body.append(f'.word {n},{alias},0')
        if {off: r for off, r in refs.items() if lo * 12 <= off < hi * 12} != expected:
            raise ValueError('Unexpected message range relocations')
        name = f'__sf_level_rows_{lo}'
        path = folder / f'{key}.o'
        part = Unit('MAIN', dict(name=name, address=table.start + 12 * lo, size=12 * (hi - lo)), path, False, bindings)
        asm = '\n'.join(['.data', '.globl ' + name, name + ':', *body, ''])
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-no-pad-sections', '-o', path],
                       input=asm.encode(), check=True)
        imports[key] = inspect(part, path)
        if imports[key] != {(symbol, 2, 0) for symbol in bindings}:
            raise ValueError('Lost level message relocation')
        pool[key] = part
        targets['MAIN', name] = targets['MAIN', table.name][lo * 12:hi * 12]


def movie_state_calls(folder, loop, interface, candidates, imports, targets, gp, first, direct, table, row, init):
    """Validate the movie slot before the state loader can replace it with TCACHE."""
    image = 'MOVIE-state'
    cards, title = title_card_inputs(interface, candidates, imports)
    pool, keys, local, bounds, last = state_inputs(image, cards, candidates, imports, targets)
    startup = {'EGSDisplayInit', 'EGSDeviceRender', 'EGSDeviceControllerInit', 'GameSysTableHook', 'EGSDisplayDraw'}
    for k, u in candidates['MAIN'].items():
        if u.name in MOVIE_STATE_PATHS or u.name in startup or u.name in TERRAIN_PATHS:
            pool[k] = u
            keys[u.name] = k
    for caller, site, symbol, delay, callee in (
            ('SysPlayMovie', 0x9c, 'MovieSetStreamBufferNumSectors', 0x24040019, 'MovieSetStreamBufferNumSectors'),
            ('SysPlayMovie', 0x180, 'MovieSetDoubleDecodeBuffers', 0x00002021, 'MovieSetDoubleDecodeBuffers'),
            ('SysPlayMovie', 0x1ec, 'MovieOpen', 0xafa20018, 'MovieOpen'),
            ('SysPlayMovieCB', 0x48, 'SysStatePush', 0x24040003, 'SysStatePush'),
            ('SysStopMovie', 0x6c, 'SfOvlEntry_8013E8F4', 0, 'MovieClose'),
            ('SysSaveScreen', 0x20, 'TitleSaveScreen', 0, 'TitleOpenSaveScreen'),
            ('EGSDisplayDraw', 0xc8, 'SfOvlEntry_8013E578', 0, 'MoviePlayNextFrame')):
        overlay_call_bytes(pool[keys[caller]], site, symbol, delay, pool[keys[callee]])
    check_storage_words(targets, 'MOVIE', 'MovieClose', 0, 0x3c028014, 0x90421a20)
    check_storage_words(targets, 'MOVIE', 'MovieClose', 0x44, 0x3c018014, 0xa0201a20)
    flag, stop = pool[keys['D_MOVIE_80141A20']], pool[keys['SysStopMovie']]
    code = movie_guard(loop, flag, stop)
    # The queue and level probes each reserve two entry ranges.
    k = first + 4 + len(LEVEL_POSTS)
    part = Unit('MAIN', dict(name='__sf_movie_guard', address=loop.start + 0x120, size=len(code)),
                folder / f'{k}.o', True, {'gMovieOpenFlag': flag.start, stop.name: stop.start})
    assemble_text(folder, k, part, code, [f'.reloc {part.name},R_MIPS_HI16,gMovieOpenFlag',
                                         f'.reloc {part.name}+4,R_MIPS_LO16,gMovieOpenFlag',
                                         f'.reloc {part.name}+20,R_MIPS_26,SysStopMovie'])
    local[k] = inspect(part, part.path)
    if local[k] != {('gMovieOpenFlag', 5, 0), ('gMovieOpenFlag', 6, 0), (stop.name, 4, 0)}:
        raise ValueError('Lost MainLoop movie relocations')
    pool[k] = part
    expected = targets.copy()
    expected['MAIN', part.name] = targets['MAIN', loop.name][0x120:0x13c]
    joystick = pool[keys['GameSysJoystick']]
    message_row(folder, table, 4, joystick, row, pool, local, expected)
    for site, name, delay in ((0x84, 'EGSDeviceControllerRead', 0x00002821),
                              (0x458, 'JoystickUpdateController', 0x02002021),
                              (0x6a4, 'JoystickUpdateWeaponSelect', 0x2604fffc)):
        overlay_call_bytes(joystick, site, name, delay, pool[keys[name]])
    ready, = (i for i, u in candidates['INIT'].items() if u.name == 'InitSetReadyFlag')
    pool[ready] = candidates['INIT'][ready]
    check_storage_words(expected, 'MAIN', 'SysInit', 0xd0, 0x323000ff, 0x24020001, 0x16020017)
    check_storage_words(expected, 'MAIN', 'SysInit', 0x11c, 0x8f82000c, 0, 0x10500012, 0, 0xaf90000c, 0x080053b7, 0)
    device, systems, rows = row + 2, row + 3, row + 4
    for i, step in enumerate(STARTUP_STEPS, device):
        pool[i] = frame_step(folder, i, init, local, expected, step)
    startup_rows(folder, table, rows, pool, keys, local, expected)
    roots = [row, k, *range(device, rows + len(MESSAGE_RANGES)), keys['ClearHeapBelow'],
             keys['EGSDisplayDraw'], keys['LevelPlaySOLMovie'], keys['LevelEOLFadeDone'],
             keys['ObjectDoMovieEx'], keys['PlayerChangeSniperWpnCAS'], keys['DamageDeathCAS'],
             keys['SniperToggleMode'], *(title[name] for name in MOVIE_TITLE_PATHS)]
    linked, edges = queued_graph(folder, image, pool, local, expected, gp, first, direct, roots,
                                 cache_bounds=bounds, packet_end=last)
    for name, deps in (MOVIE_STATE_PATHS | MOVIE_TITLE_PATHS).items():
        if keys[name] not in linked or not set(deps) <= {pool[j].name for j in edges[keys[name]]}:
            raise ValueError('Incomplete movie path: ' + name)
    hook = keys['GameSysTableHook']
    if (hook not in edges[systems] or not {rows, keys['D_80102ACC']} <= edges[hook]
            or not {keys[n] for n in startup} <= set(linked)
            or any(not {keys[name] for kind, name in step[4].values() if kind == 4} <= edges[i]
                   for i, step in enumerate(STARTUP_STEPS, device))
            or any(edges[i] != {keys[owner] for n, (_, owner) in MESSAGE_HANDLERS.items() if lo <= n < hi}
                   for i, (lo, hi) in enumerate(MESSAGE_RANGES, rows))):
        raise ValueError('Incomplete startup dependencies')
    if (edges[row] != {keys[joystick.name]} or direct[keys[joystick.name]] != 4
            or direct[keys[stop.name]] != 3 or edges[k] != {keys[flag.name], keys[stop.name]}
            or any(pool[j].bank not in ('MAIN', 'MOVIE', 'TITLE', 'INIT') for j in linked)):
        raise ValueError('Unexpected movie dependencies')
    return dict(image=image + '.elf', functions=list(MOVIE_STATE_PATHS), title=list(MOVIE_TITLE_PATHS),
                guard=hex(part.start), guard_size=part.size, flag=flag.name, priority=3, message=4,
                startup={hex(pool[i].start): pool[i].size for i in (device, systems)},
                level_rows=sorted([4, *(n for lo, hi in MESSAGE_RANGES for n in range(lo, hi))]))


MULTI_POSTS = {'CAVE': ('CavePostObjectMessage24', 0x14), 'LEVSPEC': ('LevspecStatusMessage', 0x2c)}


def multi_post_priority(helper, code):
    """The loop saves a2 in s4 and passes its low byte as a1 at every post."""
    if helper.start != 0x8002a890 or helper.size != len(code) or len(code) != 0x118:
        raise ValueError('Unexpected multi-post extent')
    words = struct.unpack('<70I', code)
    if (words[6] != 0x00c0a021 or words[0xbc // 4:0xdc // 4] != (
            0x328500ff, 0x00063403, 0x00073c03, 0xafa00010, 0xafa00014, 0xafa00018, 0x0c0054d9, 0xafa0001c)):
        raise ValueError('Unexpected forwarded priority')
    # Check both bypasses to +0xB4 and +0xB8, the loop back edge and the only return.
    controls = {0x70: 0x1062001c, 0x94: 0x10400007, 0xa4: 0x14620004, 0xd4: 0x0c0054d9,
                0xdc: 0x0800aa5f, 0xec: 0x1440ffd1, 0x110: 0x03e00008}
    for i, word in enumerate(words):
        op, off = word >> 26, i * 4
        if off in controls:
            if controls[off] != word:
                raise ValueError('Unexpected multi-post control flow')
            continue
        if op == 0 and word & 63 in (0, 3, 33, 35):
            dest = word >> 11 & 31
        elif op in (9, 12, 15, 35, 36):
            dest = word >> 16 & 31
        elif op == 43:
            continue
        else:
            raise ValueError('Unexpected multi-post instruction')
        if (off < 0x18 and dest == 6) or (off != 0x18 and off < 0xf4 and dest == 20):
            raise ValueError('Clobbered multi-post priority')


def multi_post_edge(caller, site, callee, delay, refs):
    """No additional call, data pointer or interior entry may reach this provider."""
    symbol, = (nm for nm, kind, delta in refs if kind == 4 and not delta and caller.bindings.get(nm) == callee.start)
    uses = {(nm, kind, delta) for nm, kind, delta in refs
            if callee.start <= (caller.bindings.get(nm) or 0) < callee.start + callee.size}
    elf = read_elf(caller.path)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    calls = [off for off, info in struct.iter_unpack('<II', rel)
             if elf['symbols'][info >> 8]['name'] == symbol]
    if uses != {(symbol, 4, 0)} or calls != [site]:
        raise ValueError('Unexpected multi-post references')
    overlay_call_bytes(caller, site, symbol, delay, callee)


# Each address is reused by other overlays. Only this bank and its named
# entry point can satisfy the original class relocation.
def level_dispatch(folder, resident, candidates, table, imports, targets, gp, first, direct, report):
    """Check each level's class words against the complete active handler and INIT."""
    cursor = first + 5 + len(LEVEL_POSTS) + sum(len(ids) for _, _, ids in QUEUED_CLASSES)
    for bank, classes in LEVEL_CLASSES.items():
        image = bank + '-dispatch'
        pool = {**resident, **candidates[bank], **candidates['INIT']}
        local, expected = imports.copy(), targets.copy()
        slots = dispatch_inputs(folder, table, cursor, pool, local, expected, classes=classes,
                                image=image + '.elf', bank=bank)
        roots = range(cursor, cursor + len(slots))
        cursor += len(slots)
        trace = {}
        closed, _, _ = select_providers(pool, local, trace)
        needed, todo = set(), list(roots)
        while todo:
            key = todo.pop()
            if key not in needed:
                needed.add(key)
                todo.extend(trace['edges'][key])
        if not needed <= set(closed):
            raise ValueError('Open level dispatch dependency: ' + bank)
        selected = {k: pool[k] for k in sorted(needed)}
        final = {}
        linked, missing = link(folder, image, selected, local, expected, gp, trace=final)
        edges = final['edges']
        callers = {k for k in linked if first in edges[k]}
        if (missing or set(linked) != needed or not callers <= direct.keys()
                or any(first + 1 in edges[k] for k in linked if k != first)):
            raise ValueError('Invalid level dispatch image: ' + bank)
        for root, slot in zip(roots, slots):
            handler, = edges[root]
            unit = selected[handler]
            if (unit.bank != bank or not unit.code or unit.name != slot['handler']
                    or not any(selected[k].bank == 'INIT' and selected[k].name == 'LevelCreateGOBJ'
                               for k in edges[handler])):
                raise ValueError('Invalid level class binding: ' + unit.name)
            if (bank, unit.name) in QUEUE_GROUPS:
                if handler not in callers:
                    raise ValueError('Missing queued level call: ' + unit.name)
            else:
                elf = read_elf(unit.path)
                code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
                rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
                queue_switch(unit, elf, code, rel, [])
        report[bank]['uncredited_dispatch'] = dict(image=image + '.elf', slots=slots,
                                                   priorities={pool[k].name: direct[k] for k in sorted(callers)})
    return cursor


TITLE_CALLBACKS = {
    'D_TITLE_80146C24': ('TitleMainMenuSelect', 'TitleMessageDone', 'TitleSelectCardAction',
                         'TitleAdvanceAttractMovie', 'TitleSelectSaveSlot', None, 'TitlePopMode'),
    'D_TITLE_80146C40': ('TitleMoveSaveSlot', 'TitleMoveMenuHighlight', 'TitleMoveMenuHighlight',
                         None, 'TitleSlotMenuSelect', None, None),
    'D_TITLE_80146C5C': ('TitlePlayIntro', 'TitleHighlightMenu', 'TitleHighlightMenu',
                         'TitleStartAttractMovie', 'TitleBuildSlotTimes', None, 'TitleLoadWindow'),
    'D_TITLE_80146C78': ('TitleUpdateCardMenuSprites', None, None, None, None, None, 'TitlePopModeUnlessBusy'),
}


def check_title_callbacks(table, handlers):
    """Preserve null entries and repeated callback words in each seven-mode array."""
    slots = TITLE_CALLBACKS[table.name]
    data, refs = word_relocations(table)
    if (table.bank != 'TITLE' or table.code or table.storage or table.start != int(table.name[-8:], 16)
            or table.size != 28 or data != bytes(28)
            or set(refs) != {4 * i for i, name in enumerate(slots) if name}):
        raise ValueError('Unexpected title table: ' + table.name)
    for index, name in enumerate(slots):
        if not name:
            continue
        entry = handlers[name]
        if len(refs[4 * index]) != 1:
            raise ValueError('Missing or repeated title callback relocation')
        symbol = refs[4 * index][0][0]
        if (entry.bank != 'TITLE' or not entry.code or entry.name != name
                or refs[4 * index] != [(symbol, 2, 0, 0)] or table.bindings.get(symbol) != entry.start):
            raise ValueError('Unexpected title callback: ' + name)


def check_new_game(targets):
    """Check the state-four menu, controller selection and level-zero transition."""
    if struct.unpack_from('<I', targets['MAIN', 'MainLoop', 'table'], 0x28) != (0x80014754,):
        raise ValueError('Unexpected title state entry')
    check_storage_words(targets, 'TITLE', 'TitleReadPad', 0xd4, 0x3c028015, 0x8c42a8b0, 0,
                        0x00021080, 0x3c018014, 0x00220821, 0x8c266c24, 0, 0x10c00016)
    check_storage_words(targets, 'TITLE', 'TitleReadPad', 0x11c, 0x3084001f, 0x24030001, 0x00021080, 0x00451021,
                        0x8c420000, 0x00831804, 0x00431024, 0x10400005, 0, 0x00c0f809, 0)
    check_storage_words(targets, 'TITLE', 'TitleMainMenuSelect', 0x54, 0x3c038015, 0x8c63a8f0,
                        0x24020001, 0x1062006a, 0x28620002, 0x10400005, 0, 0x10600007, 0)
    check_storage_words(targets, 'TITLE', 'TitleEnterMode8', 0x4, 0x10800006, 0xafbf0010, 0x0c051e9c,
                        0, 0x24020008, 0x3c018015, 0xac22a8b0)
    check_storage_words(targets, 'TITLE', 'TitleExecute', 0x80, 0x0c005825, 0, 0x3c038015, 0x8c63a8b0,
                        0x24020009, 0x1062000e, 0x2862000a, 0x10400005, 0x24020008, 0x10620029, 0)
    check_storage_words(targets, 'MAIN', 'SysChangeLevel', 8, 0x00808021, 0x2e020015, 0x14400002,
                        0xafbf0014, 0x00008021, 0x3c018011, 0xa02063b1, 0x0c005861, 0x24040004,
                        0x3c018013, 0xa4300c88)


def title_game_calls(folder, loop, interface, candidates, imports, targets, gp, first, direct, key):
    """Verify the full title code range with the original New Game selection."""
    calls = CARD_CALLS | TITLE_GAME_CARD_CALLS
    cards, title = title_card_inputs(interface, candidates, imports, calls)
    pool, keys, local, bounds, last = state_inputs('TITLE-game', cards, candidates, imports, targets)
    for k, u in candidates['MAIN'].items():
        if u.name in MOVIE_STATE_PATHS or u.name == 'SaveMemoryCardLoaded':
            pool[k] = u
            keys[u.name] = k
    handlers = {n: pool[k] for n, k in title.items() if pool[k].code}
    for name in TITLE_CALLBACKS:
        check_title_callbacks(pool[title[name]], handlers)
    check_new_game(targets)
    for caller, site, symbol, delay, callee in (
            ('TitleExecute', 0x244, 'sf_texec_TitleReadPad', 0, 'TitleReadPad'),
            ('TitleMainMenuSelect', 0x1fc, 'TitleEnterMode8', 0x24040001, 'TitleEnterMode8'),
            ('TitleExecute', 0x14c, 'sf_texec_SysChangeLevel', 0x00002021, 'SysChangeLevel')):
        overlay_call_bytes(pool[title[caller]], site, symbol, delay, pool[keys[callee]])
    entry = pool[title['TitleExecute']]
    symbol = 'SfOvlEntry_80149CF4'
    code = overlay_call_bytes(loop, 0x1a0, symbol, 0, entry)
    expected = targets.copy()
    call_probe(folder, key, '__sf_main_title', loop, 0x1a0, symbol, code, entry, pool, local, expected)
    # TitleShutdown is a separate entry, outside the TitleExecute closure.
    roots = [key, title['TitleShutdown'], keys['ClearHeapBelow']]
    linked, edges = queued_graph(folder, 'TITLE-game', pool, local, expected, gp, first, direct, roots,
                                 cache_bounds=bounds, packet_end=last)
    functions = sorted((pool[k] for k in linked if pool[k].bank == 'TITLE' and pool[k].code),
                       key=lambda u: u.start)
    end = 0x80146de8
    for u in functions:
        if u.start != end:
            raise ValueError('Gap or overlap in title code: ' + u.name)
        end += u.size
    if (len(functions) != 46 or end != 0x8014a47c or edges[key] != {title['TitleExecute']}
            or not {title[n] for n in TITLE_CALLBACKS} <= set(linked)):
        raise ValueError('Incomplete title code')
    return dict(image='TITLE-game.elf', functions=[u.name for u in functions], tables=list(TITLE_CALLBACKS),
                entry=hex(pool[key].start), code=end - 0x80146de8, mode=8, level=0)


# The executable carries these archives outside the compiled code/data scopes.
# Authenticate the complete media. Only rebuild the directory for this link.
HOG_INPUTS = (
    ('INTRFACE', 0x80160000, 0x27b00, 86, '7b7376d5ca94a85ca16631e5f1ea75330ac0c1e4e0b5b075354d2c82ef5de500'),
    ('SPFX', 0x80187b00, 0x3f280, 115, '29d21e14ba7634859840dd6c55ba67a8325a8d1acc43df31183a05635019f79c'),
    ('PCHAN', 0x800982fc, 157800, 151, 'e98a5798d9b798bf368ded5bd24dfd2b51026201362c07e3e51cfb93fc43f8e8'),
)


def hog_directory(raw, count, texture):
    """Check offsets against contiguous TIM blocks and the packed filename table."""
    stamp, n, index, names, data = struct.unpack_from('<5I', raw)
    if (n != count or index != 20 or names != index + 4 * count or not names < data < len(raw)
            or data % 4 or not raw[names:data].endswith(b'\0')):
        raise ValueError('Unexpected HOG header')
    files = raw[names:data].rstrip(b'\0').split(b'\0')
    pattern = rb'[A-Z0-9_]{1,8}\.' + (rb'TIM' if texture else rb'(?:HAN|UPR|LWR)')
    if (len(files) != count or len(set(files)) != count or any(not re.fullmatch(pattern, f) for f in files)
            or data != (names + count + sum(map(len, files)) + 3) & ~3):
        raise ValueError('Unexpected HOG names')
    offsets = struct.unpack_from(f'<{count}I', raw, index)
    if offsets[0]:
        raise ValueError('Unexpected HOG first offset')
    for start, end in zip(offsets, (*offsets[1:], len(raw) - data)):
        if start % 4 or not start < end <= len(raw) - data:
            raise ValueError('Unexpected HOG offsets')
        if texture:
            pos, limit = data + start, data + end
            if pos + 8 > limit or struct.unpack_from('<II', raw, pos) != (16, 9):
                raise ValueError('Unexpected TIM header')
            pos += 8
            for stride in (2, 4):  # CLUT halfwords, then four stored bytes per image unit in these archives
                if pos + 12 > limit:
                    raise ValueError('Truncated TIM block')
                size, _, _, width, height = struct.unpack_from('<I4H', raw, pos)
                if not width or not height or size != 12 + width * height * stride:
                    raise ValueError('Unexpected TIM dimensions')
                pos += size
            if pos != limit:
                raise ValueError('Unexpected TIM extent')
    return stamp, offsets, files, data


def hog_input(folder, key, name, address, raw, count, digest, targets):
    if matching.sha(raw) != digest:
        raise ValueError('HOG asset fingerprint mismatch: ' + name)
    stamp, offsets, files, size = hog_directory(raw, count, name != 'PCHAN')
    label = '__sf_hog_' + name
    asm = ['.data', f'.globl {label}', label + ':',
           f'.word {stamp}, {len(files)}, 20, 20 + 4 * {len(files)}, .Ldata - {label}',
           '.word ' + ','.join(map(str, offsets))]
    asm.extend(f'.asciz "{f.decode("ascii")}"' for f in files)
    asm.extend(('.balign 4, 0', '.Ldata:', ''))
    path = folder / f'{key}.o'
    # The PCHAN directory ends on a word boundary. The next byte is
    # already animation data and cannot be used as alignment padding.
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-no-pad-sections', '-o', path],
                   input='\n'.join(asm).encode(), check=True)
    unit = Unit('MAIN', dict(name=label, address=address, size=size), path, False, {})
    if inspect(unit, path) != set():
        raise ValueError('Invalid HOG directory object')
    targets['MAIN', label] = raw[:size]
    return unit


def enter_hog_calls(folder, key, enter, targets):
    """Preserve the two HOG loads, player-animation handle and sound initialization."""
    start, end = 0x90, 0xf4
    expected = {}
    for off, sym in ((0x90, 'sf_enter_hogtex_8014C290'), (0xa0, 'sf_enter_hogtex_8014C2A4'),
                     (0xb0, 'sf_enter_fakehanhog_80116900'), (0xb8, 'sf_enter_pchan_800982FC'),
                     (0xc4, 'sf_enter_gHanHogFile'), (0xec, 'sf_enter_startheap_80115CD0')):
        expected[off], expected[off + 4] = (5, sym), (6, sym)
    for off, sym in ((0x98, 'sf_enter_InitLoadHogTextures'), (0xa8, 'sf_enter_InitLoadHogTextures'),
                     (0xcc, 'sf_enter_LoadPlayerAnimations'), (0xd4, 'sf_enter_SetupSound'),
                     (0xdc, 'sf_enter_SysInitMenuSoundBank'), (0xe4, 'sf_enter_EGSMemGetHeap')):
        expected[off] = (4, sym)
    elf = read_elf(enter.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rows, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    code = text[start:end]
    if struct.unpack('<25I', code) != (
            0x3c040000, 0x24840000, 0x0c000000, 0, 0x3c040000, 0x24840000, 0x0c000000, 0,
            0x3c030000, 0x24630000, 0x3c020000, 0x24420000, 0xac620000, 0x3c010000, 0xac230000,
            0x0c000000, 0x24040001, 0x0c000000, 0x24040001, 0x0c000000, 0, 0x0c000000, 0, 0x3c010000, 0xac220000):
        raise ValueError('Unexpected ENTER archive setup')
    label = '__sf_enter_hogs'
    part = Unit('INIT', dict(name=label, address=enter.start + start, size=len(code)),
                folder / f'{key}.o', True, enter.bindings)
    relocs = []
    for off, info in struct.iter_unpack('<II', rows):
        if start <= off < end:
            sym, kind = elf['symbols'][info >> 8], info & 255
            if sym['section'] or sym['value'] or expected.pop(off, None) != (kind, sym['name']):
                raise ValueError('Unexpected ENTER archive relocation')
            relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16'}[kind]
            relocs.append(f".reloc {label}+{off - start},{relocation},{sym['name']}")
    if expected:
        raise ValueError('Missing ENTER archive relocation')
    assemble_text(folder, key, part, code, relocs)
    targets['INIT', label] = targets['INIT', enter.name][start:end]
    return part


def hog_link(folder, units, imports, targets, gp, report, first):
    """Resolve the real archive bases in a separate, uncredited INIT image."""
    keys = {int(row['object'].split('.')[0]) for bank in ('MAIN', 'INIT')
            for kind in ('providers', 'storage') for row in report[bank][kind]}
    loader, = (k for k in imports if units[k].bank == 'INIT' and units[k].name == 'InitLoadHogTextures')
    enter, = (u for u in units if u.bank == 'INIT' and u.name == 'ENTEROverlay')
    pool = {k: units[k] for k in keys | {loader}}
    local, expected = imports.copy(), targets.copy()
    check_storage_words(targets, 'INIT', 'InitLoadHogTextures', 0x20, 0x92830008, 0x24020049, 0x14620005, 0,
                        0x3c028016, 0x24420000, 0x080534af, 0xafa20060, 0x3c028018, 0x24427b00, 0xafa20060,
                        0x27b30060, 0x0c037f34, 0x02602021)
    if (targets['INIT', 'D_INIT_8014C290'] != b'\\COMMON\\INTRFACE\0\0\0\0'
            or targets['INIT', 'D_INIT_8014C2A4'] != b'\\COMMON\\SPFX\0\0\0\0'):
        raise ValueError('Unexpected texture archive names')
    for k, (name, addr, _, count, digest) in enumerate(HOG_INPUTS, first + 1):
        pool[k] = hog_input(folder, k, name, addr, targets['MAIN', name, 'archive'], count, digest, expected)
        local[k] = set()
    pool[first] = enter_hog_calls(folder, first, enter, expected)
    local[first] = inspect(pool[first], pool[first].path)
    if not isinstance(local[first], set):
        raise ValueError('Invalid ENTER archive input')
    trace = {}
    closed, _, _ = select_providers(pool, local, trace)
    needed, todo = set(), [first]
    while todo:
        k = todo.pop()
        if k not in needed:
            needed.add(k)
            todo.extend(trace['edges'][k])
    if not needed <= set(closed):
        raise ValueError('Open ENTER archive dependencies')
    final = {}
    linked, missing = link(folder, 'INIT-hogs', {k: pool[k] for k in sorted(needed)}, local, expected, gp, trace=final)
    edges = final['edges']
    if (missing or set(linked) != needed or not {first + 1, first + 2} <= edges[loader]
            or not {first + 3, loader} <= edges[first]
            or not {'LoadPlayerAnimations', 'SetupSound', 'SysInitMenuSoundBank', 'EGSMemGetHeap'}
            <= {pool[k].name for k in edges[first]}):
        raise ValueError('Invalid ENTER archive providers')
    return dict(image='INIT-hogs.elf', function=pool[loader].name, calls=6,
                directories={name: pool[k].size for k, (name, *_) in enumerate(HOG_INPUTS, first + 1)})


def split_packet_refs(unit, refs, cache, end, targets):
    """The two packet starts are one half-window apart and each uses 18,224 bytes."""
    first, second = 'SfOverlayLoadBase', 'SfSubdividePacketsB'
    pair = {(second, 5, 0), (second, 6, 0)}
    elf = read_elf(unit.path)
    code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    uses = [(off, info & 255, elf['symbols'][info >> 8]['name']) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] in (first, second)]
    if (unit.name != 'EGSDisplaySubdividePolys' or unit.bank != 'MAIN' or cache.start != BSS_END
            or (cache.bank, cache.name) != cache_header('DISPLAY-call')
            or (end.bank, end.name) != CACHE_HEADERS['DISPLAY-call']
            or end.start != cache.start + 0x9000 or unit.bindings.get(first) != cache.start
            or unit.bindings.get(second) != cache.start + (end.start - cache.start) // 2
            or {r for r in refs if r[0] == first} != {(first, 5, 0), (first, 6, 0)}
            or {r for r in refs if r[0] == second} != pair
            or uses != [(0x34, 5, first), (0x38, 6, first), (0x44, 5, second), (0x48, 6, second)]
            or struct.unpack_from('<7I', code, 0x34) != (0x3c030000, 0x24630000, 0x14400004, 0x24624730,
                                                         0x3c030000, 0x24630000, 0x24624730)):
        raise ValueError('Unexpected display packet pointers')
    check_storage_words(targets, 'MAIN', unit.name, 0x20, 0x30500001, 0x320200ff, 0x1040000c, 0,
                        0x878207f6, 0x3c038014, 0x2463d630, 0x14400004, 0x24624730, 0x3c038014,
                        0x24631e30, 0x24624730, 0x3c018013, 0xac23c8a0, 0xaf820838, 0x0c03255b,
                        0x24040001, 0x320200ff, 0x14400005, 0, 0x0c03255b, 0x00002021,
                        0x080325b5, 0, 0x3c018013, 0xac31c8a0)
    return refs - pair


def display_calls(folder, interface, candidates, imports, targets, gp, first, direct, loop, key):
    """Check the INIT load callback and guarded movie draw without owning temporary packets."""
    # The load callback also depends on INIT's counters and busy flag.
    pool = {**interface, **candidates['MOVIE'], **candidates['INIT']}
    main = ('EGSDisplaySort', 'EGSDisplaySubdividePolys', 'EGSDeviceRender', 'EGSDisplayDraw')
    for bank, names in (('MAIN', main), ('TITLE', ('titleOverlayId',))):
        pool.update((k, u) for k, u in candidates[bank].items() if u.name in names)
    keys = {u.name: k for k, u in pool.items()}
    cache, end = keys['movieOverlayId'], keys['titleOverlayId']
    sorter, split = keys['EGSDisplaySort'], keys['EGSDisplaySubdividePolys']
    fog = pool[keys['GsSetFogParam']]
    if (fog.row.get('library') != 'LIBGS.LIB' or fog.row.get('module') != 'GS_109'
            or pool[sorter].table or keys['D_800138B0'] not in pool[sorter].peers):
        raise ValueError('Missing fog or display literal provider')
    for caller, site, symbol, delay, callee in (
            ('LevelLoadCallback', 0x124, 'sf_llcb_EGSDisplaySort', 0x34a5ffff, 'EGSDisplaySort'),
            ('EGSDisplaySort', 0x8bc, 'GsSetFogParam', 0, 'GsSetFogParam'),
            ('EGSDisplaySort', 0x8f8, 'iEGSDisplaySort', 0x02a03021, 'iEGSDisplaySort'),
            ('EGSDisplaySort', 0xb64, 'EGSDisplaySubdividePolys', 0, 'EGSDisplaySubdividePolys'),
            ('EGSDisplaySort', 0xdc0, 'EGSDeviceRender', 0, 'EGSDeviceRender'),
            ('EGSDisplaySort', 0xe60, 'EGSDeviceRender', 0, 'EGSDeviceRender'),
            ('EGSDisplayDraw', 0xc8, 'SfOvlEntry_8013E578', 0, 'MoviePlayNextFrame')):
        overlay_call_bytes(pool[keys[caller]], site, symbol, delay, pool[keys[callee]])
    check_storage_words(targets, 'MAIN', 'EGSDisplayDraw', 0xb4, 0x9442d69e, 0, 0x30420002, 0x10400019,
                        0x0000b021, 0x0c04f95e, 0)
    local = imports.copy()
    local[split] = split_packet_refs(pool[split], imports[split], pool[cache], pool[end], targets)
    pool[split] = replace(pool[split], peers=pool[split].peers | {cache, end})
    root = keys['LevelLoadCallback']
    expected = targets.copy()
    code = overlay_call_bytes(loop, 0x4c8, 'EGSDisplaySort', 0, pool[sorter])
    call_probe(folder, key, '__sf_main_sort', loop, 0x4c8, 'EGSDisplaySort', code, pool[sorter], pool, local, expected)
    linked, edges = queued_graph(folder, 'DISPLAY-call', pool, local, expected, gp, first, direct,
                                 [root, key], cache_bounds=(cache, end))
    if (not {keys[n] for n in main} <= set(linked)
            or not {sorter, keys['InterfaceAnimate'], keys['TextUpdate']} <= edges[root]
            or not {keys['GsSetFogParam'], split, keys['iEGSDisplaySort']} <= edges[sorter]):
        raise ValueError('Missing display callback path')
    return dict(image='DISPLAY-call.elf', caller=pool[root].name, functions=list(main), main_call=hex(pool[key].start),
                midpoint=hex(pool[split].bindings['SfSubdividePacketsB']), bytes_per_buffer=18224)


# Name, exclusive end of the straight-line entry, next instruction, direct calls.
# Two pairs of levels reuse the same initializer. CaveLevelSetup already closes.
MISSION_ENTRIES = (
    ('iSubwayInit', 0x110, 0x1440002c, 6),
    ('iSubway2Init', 0x78, 0x14400003, 2),
    ('iSubway3Init', 0xcc, 0x10600006, 5),
    ('iParkInit', 0xa4, 0x14400013, 4),
    ('iPark2Init', 0x38, 0x10400011, 2),
    ('MuseumLevelInit', 0x64, 0x1440001a, 1),
    ('Museum2LevelInit', 0xe4, 0x1440001d, 7),
    ('iBaseextInit', 0xd8, 0x14400012, 3),
    ('BaseextBunkerInit', 0xd0, 0x14400010, 5),
    ('iChopperLevelInit', 0x214, 0x14400004, 3),
    ('iBaseext2Init', 0x20, 0x240400b4, 1),  # stop before the unresolved countdown callback
    ('iChurchInit', 0x94, 0x14400021, 1),
    ('iChurchInit', 0x94, 0x14400021, 1),
    ('iCatacombInit', 0x60, 0x1440000e, 1),
    ('iWhouseInit', 0x8c, 0x14400021, 2),
    ('iWhouse2Init', 0x70, 0x14400006, 2),
    ('WhouseLevelAlert', 0x44, 0x1440001d, 2),
    ('CaveLevelInit', 0x9c, 0x14400005, 2),
    ('CaveLevelSetup', None, None, None),
    ('iCaveInit', 0x70, 0x14400015, 1),
    ('iSubwayInit', 0x110, 0x1440002c, 6),
)


def mission_entry(folder, key, source, level, imports, targets):
    name, size, stop, count = MISSION_ENTRIES[level]
    raw = targets[source.bank, source.name]
    if source.name != name or not source.code or not size or len(raw) != source.size or size >= source.size:
        raise ValueError('Unexpected level initializer: ' + name)
    check_storage_words(targets, source.bank, name, size, stop)
    elf = read_elf(source.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rows, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    label = f'__sf_mission_entry_{level}'
    part = Unit(source.bank, dict(name=label, address=source.start, size=size,
                                  external_functions=source.row.get('external_functions', [])),
                folder / f'{key}.o', True, source.bindings)
    calls, relocs = set(), []
    for off, info in struct.iter_unpack('<II', rows):
        if off >= size:
            continue
        sym, kind = elf['symbols'][info >> 8], info & 255
        if sym['section'] or sym['value'] or kind not in (4, 5, 6, 7):
            raise ValueError('Unexpected mission entry reference: ' + name)
        if kind == 4:
            calls.add(off)
        relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}[kind]
        relocs.append(f".reloc {label}+{off},{relocation},{sym['name']}")
    if len(calls) != count:
        raise ValueError('Mission entry call count changed: ' + name)
    for i, (word,) in enumerate(struct.iter_unpack('<I', text[:size])):
        if i * 4 in calls:
            if word != 0x0c000000 or i * 4 + 8 > size:
                raise ValueError('Invalid mission call: ' + name)
        elif word >> 26 in (1, 2, 3, 4, 5, 6, 7) or (word >> 26 == 0 and word & 63 in (8, 9)):
            raise ValueError('Unexpected mission entry branch: ' + name)
    assemble_text(folder, key, part, text[:size], relocs)
    imports[key] = inspect(part, part.path)
    if not isinstance(imports[key], set):
        raise ValueError('Invalid mission entry: ' + name + ': ' + str(imports[key]))
    targets[part.bank, label] = raw[:size]
    return part


def mission_links(folder, units, resident, candidates, imports, targets, gp, first, direct, report, start):
    """Check the 21 original pointer relocations with the correct bank resident."""
    table, = (u for u in units if u.bank == 'INIT' and u.name == 'D_INIT_8014C128')
    data, refs = word_relocations(table)
    original = targets['INIT', table.name]
    levels = report['INIT']['uncredited_briefings']
    if (table.start != 0x8014c128 or table.size != 84 or data != bytes(84) or len(original) != 84
            or [r['level'] for r in levels] != list(range(21))):
        raise ValueError('Unexpected mission table')
    reset = 'InitResetLevelDispatch'
    check_storage_words(targets, 'INIT', reset, 0x40, 0x3c038013, 0x84630c88, 0x3c058011,
                        0x8ca56a88, 0x24020002, 0x3c018011, 0xa4226a20, 0x00031880,
                        0x3c018015, 0x00230821, 0x8c23c128)
    check_storage_words(targets, 'INIT', reset, 0xd0, 0x0060f809, 0x02002021)
    result = []
    for bank in sorted({row['bank'] for row in levels}):
        image = bank + '-mission'
        local, expected = imports.copy(), targets.copy()
        pool = {**resident, **candidates[bank]}
        slots, entries = {}, {}
        for row in levels:
            if row['bank'] != bank:
                continue
            n = row['level']
            off = 4 * n
            name, size, _, _ = MISSION_ENTRIES[n]
            addr, = struct.unpack_from('<I', original, off)
            symbol = f'D_{addr:08X}'
            source, = (k for k in candidates[bank] if units[k].name == name)
            if (refs[off] != [(symbol, 2, 0, 0)] or table.bindings.get(symbol) != addr
                    or not units[source].code or units[source].start != addr):
                raise ValueError('Wrong mission initializer: ' + name)
            if source not in entries:
                key = source
                if size is not None:
                    key = start + 21 + n
                    pool[key] = mission_entry(folder, key, pool.pop(source), n, local, expected)
                entries[source] = key
            key = start + n
            slots[key] = entries[source]
            label = f'__sf_mission_word_{n}'
            pool[key], local[key] = word_probe(folder, key, table, label, off, symbol)
            expected['INIT', label] = original[off:off + 4]
            result.append(dict(level=n, bank=bank, image=image + '.elf', initializer=name,
                               size=pool[slots[key]].size, complete=size is None))
        roots = list(slots)
        if bank == 'SUBWAY':
            # Only SUBWAY supplies the first word, so only this image can
            # satisfy the original indexed HI16/LO16 against the table base.
            key = start + 42
            reset_key, = (k for k in candidates['INIT'] if units[k].name == reset)
            pool[reset_key] = units[reset_key]
            enter, = (u for u in units if u.bank == 'INIT' and u.name == 'ENTEROverlay')
            enter_calls(folder, enter, [(0x768, reset, 0x02602021)], key, {reset: reset_key}, pool, local, expected)
            roots.append(key)
        linked, edges = queued_graph(folder, image, pool, local, expected, gp, first, direct, roots)
        if any(edges[slot] != {entry} for slot, entry in slots.items()):
            raise ValueError('Unresolved mission slot: ' + bank)
        for source, entry in entries.items():
            if source != entry and {k for k in linked if entry in edges[k]} != {k for k in slots if slots[k] == entry}:
                raise ValueError('Unexpected mission prefix user: ' + bank)
        if bank == 'SUBWAY':
            deps = {pool[k].name for k in edges[slots[start]]}
            if (start not in edges[reset_key] or edges[key] != {reset_key}
                    or not {'EGSDisplayInitTextureAnimation', 'npcSetLevelAlert', 'InterfaceViralRadarInit',
                            'SubwayFlashlightSetup', 'SaveObjectivesNTimersReinit'} <= deps):
                raise ValueError('Incomplete Georgia Street initialization')
    return sorted(result, key=lambda r: r['level'])


PLAYER_CASES = (
    0x8c, 0xdf4, 0xdf4, 0xdf4, 0xdf4, 0x710, 0x724, 0xdf4, 0x220, 0x570, 0xdf4,
    0x748, 0xdf4, 0xdf4, 0xdf4, 0xdf4, 0xdf4, 0xdf4, 0x6d8, 0x6d8, 0x6d8, 0x6d8,
    0x6d8, 0x6f8, 0x988, 0xdf4, 0xdf4, 0xdf4, 0x644, 0xdf4, 0x738, 0xdf4, 0xdf4,
    0x6d8, 0x6d8, 0xa3c, 0xadc, 0xdf4, 0xb48, 0xdf4, 0xdf4, 0xb8c, 0xd38,
)


def player_switch(code, rel, symbols, guarded):
    """The only computed jump selects message IDs 2 through 44."""
    instructions = (0x96030000, 0x8c42000c, 0x2463fffe, 0xafa00020, 0xafa20020, 0x2c62002b,
                    0x8e26000c, 0x10400361, 0x00031080, 0x3c010000, 0x00220821, 0x8c220000,
                    0, 0x00400008, 0)
    loads = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
             if symbols[info >> 8]['name'] == 'D_80010B58']
    guarded.append((0x50, 0x8c))
    if (loads != [(0x74, 5), (0x7c, 6)] or struct.unpack_from('<15I', code, 0x50) != instructions
            or any(begin < target < end for begin, end in guarded for target in PLAYER_CASES)):
        raise ValueError('Unexpected player dispatch switch')
    return (0x84,)


def player_slots(player, table, elf, targets):
    """Cross-check the two compiler slots against the separate MAIN data declarations."""
    sections = elf['sections']
    text, = (i for i, s in enumerate(sections) if s['name'] == '.text')
    literals, = (i for i, s in enumerate(sections) if s['name'] == '.rodata.sfslot0')
    switch, = (i for i, s in enumerate(sections) if s['name'] == '.rodata.sfslot1')
    slot, jump = player.row['rodata_slots']
    raw = sections[literals]['data']
    data, refs = word_relocations(table)
    rel, = (s['data'] for s in sections if s['name'] == '.rel.rodata.sfslot1')
    rows = [(off, info & 255, elf['symbols'][info >> 8]['section'], elf['symbols'][info >> 8]['value'])
            for off, info in struct.iter_unpack('<II', rel)]
    if (player.bank != 'MAIN' or player.name != 'PLAYERObjDispatch' or player.start != 0x8002337c
            or player.size != 3604 or table.bank != 'MAIN' or table.name != 'D_80010B58'
            or table.start != 0x80010b58 or table.size != 176 or data != bytes(176)
            or integer(slot['address']) != 0x80010b14 or slot['size'] != len(raw) or len(raw) != 48
            or matching.sha(raw) != slot['target_sha256']
            or raw != b''.join(targets['MAIN', f'D_{v:08X}'] for v in (0x80010b14, 0x80010b24, 0x80010b34))
            or integer(jump['address']) != table.start or jump['size'] != 172
            or matching.unowned_alignment_pad(jump) != 4
            or matching.sha(targets['MAIN', table.name][:172]) != jump['target_sha256']
            or rows != [(off, 2, text, 0) for off in range(0, 172, 4)]
            or sections[switch]['data'] != struct.pack('<44I', *PLAYER_CASES, 0)
            or set(refs) != set(range(0, 172, 4))):
        raise ValueError('Unexpected player dispatch data')
    for i, delta in enumerate(PLAYER_CASES):
        label = f'D_{player.start + delta:08X}'
        if refs[4 * i] != [(label, 2, 0, 0)] or table.bindings.get(label) != player.start + delta:
            raise ValueError('Unexpected player dispatch target')
    return text, literals, switch


def player_dispatch(folder, key, player, table, imports, targets):
    """Retain original text and REL addends. Give each local section a linked provider."""
    elf = read_elf(player.path)
    sections = elf['sections']
    text, literals, switch = player_slots(player, table, elf, targets)
    rel, = (s['data'] for s in sections if s['name'] == '.rel.text')
    code = sections[text]['data']
    if (not player.size <= len(code) < player.size + 16 or any(code[player.size:])
            or any(s['type'] in (4, 9) and s['name'] not in ('.rel.pdr', '.rel.rodata.sfslot1', '.rel.text')
                   for s in sections)
            or {i for i, s in enumerate(sections) if s['flags'] & 2 and s['size']
                and s['name'] not in ('.reginfo', '.MIPS.abiflags')} != {text, literals, switch}):
        raise ValueError('Unexpected player object layout')
    label = '__sf_player_constants'
    names = {text: player.name, literals: label, switch: table.name}
    relocs, loads = [], []
    for off, info in struct.iter_unpack('<II', rel):
        sym = elf['symbols'][info >> 8]
        index, kind = sym['section'], info & 255
        if (sym['value'] or (index and (index not in names or sym['type'] != 3))
                or (index == text and kind != 4) or (index in (literals, switch) and kind not in (5, 6))):
            raise ValueError('Unexpected player dispatcher relocation')
        if index in (literals, switch):
            loads.append((off, kind, index, struct.unpack_from('<H', code, off)[0]))
        relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}[kind]
        name = names[index] if index else sym['name']
        relocs.append(f'.reloc {player.name}+{off},{relocation},{name}')
    if loads != [(0x74, 5, switch, 0), (0x7c, 6, switch, 0), (0x1ec, 5, literals, 0), (0x1f0, 6, literals, 0),
                 (0xc14, 5, literals, 0), (0xc18, 6, literals, 16), (0xc40, 5, literals, 0), (0xc44, 6, literals, 32)]:
        raise ValueError('Unexpected player read-only references')
    entry = Unit('MAIN', player.row, None, True,
                 dict(player.bindings, __sf_player_constants=0x80010b14, D_80010B58=table.start))
    assemble_text(folder, key, entry, code[:player.size], relocs)
    imports[key] = inspect(entry, entry.path)
    row = dict(player.row['rodata_slots'][0], name=label)
    values = Unit('MAIN', row, folder / f'{key + 1}.o', False, {})
    payload = folder / f'{key + 1}.bin'
    targets['MAIN', label] = sections[literals]['data']
    payload.write_bytes(targets['MAIN', label])
    asm = f'.data\n.globl {label}\n{label}:\n.incbin "{payload.name}"\n'
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', values.path.name], cwd=folder,
                   input=asm.encode(), check=True)
    imports[key + 1] = inspect(values, values.path)
    if not isinstance(imports[key], set) or imports[key + 1] != set():
        raise ValueError('Invalid player dispatcher inputs')
    return entry, values


def player_message(folder, key, player, table, imports, targets):
    """Link message 2 only, using both compiled views of the switch's first word."""
    text_label, slot_label = '__sf_player_entry', '__sf_player_message2'
    size = 0x104
    elf = read_elf(player.path)
    sections = elf['sections']
    text_index, = (i for i, s in enumerate(sections) if s['name'] == '.text')
    ro_index, = (i for i, s in enumerate(sections) if s['name'] == '.rodata.sfslot1')
    switch = sections[ro_index]['data']
    raw = targets['MAIN', table.name]
    slot = player.row['rodata_slots'][1]
    data, refs = word_relocations(table)
    if (player.bank != 'MAIN' or player.start != 0x8002337c or player.size != 3604
            or table.bank != 'MAIN' or table.start != 0x80010b58 or table.size != 176
            or integer(slot['address']) != table.start or slot['size'] != 172
            or matching.sha(raw[:172]) != slot['target_sha256']
            or len(switch) != 176 or switch[172:] != bytes(4) or switch[:4] != struct.pack('<I', 0x8c)
            or refs[0] != [('D_80023408', 2, 0, 0)] or data[:4] != bytes(4)
            or table.bindings.get('D_80023408') != player.start + 0x8c):
        raise ValueError('Unexpected player switch input')
    rel, = (s['data'] for s in sections if s['name'] == '.rel.rodata.sfslot1')
    if [(info & 255, elf['symbols'][info >> 8]['section'], elf['symbols'][info >> 8]['value'])
            for off, info in struct.iter_unpack('<II', rel) if off == 0] != [(2, text_index, 0)]:
        raise ValueError('Unexpected player message 2 relocation')
    # Message 2 passes the 43-way bounds check with index zero. Keep both
    # level-9 and ordinary paths through TargetInitGobj, then stop before
    # the player-offset branch. Other message IDs are outside this check.
    check_storage_words(targets, 'MAIN', player.name, 0x50, 0x96030000, 0x8c42000c, 0x2463fffe,
                        0xafa00020, 0xafa20020, 0x2c62002b, 0x8e26000c, 0x10400361,
                        0x00031080, 0x3c018001, 0x00220821, 0x8c220b58, 0, 0x00400008, 0,
                        0x02202021, 0x0c054f62, 0x27a50020, 0x3c038013, 0x84630c88, 0x24020009,
                        0x14620004, 0x02202021, 0x00002821, 0x08008d0f, 0x24060003, 0x00002821,
                        0x24060001, 0x0c00c9e1, 0x24070001)
    check_storage_words(targets, 'MAIN', player.name, size, 0x10620018)
    code = sections[text_index]['data'][:size]
    rel, = (s['data'] for s in sections if s['name'] == '.rel.text')
    expected = {0x74: (5, ro_index, slot_label), 0x7c: (6, ro_index, slot_label),
                0x90: (4, 0, 'SfOvlEntry_80153D88'), 0xb0: (4, text_index, text_label),
                0xc0: (4, 0, 'TargetInitGobj'), 0x100: (7, 0, 'SfWord_80115E28')}
    for off, name in ((0x34, 'gameObjectsInfo'), (0x98, 'gSysInfo'),
                      (0xf0, 'gPlayerOffset'), (0xf8, 'SfByte_80116B7C')):
        expected[off], expected[off + 4] = (5, 0, name), (6, 0, name)
    relocs = []
    for off, info in struct.iter_unpack('<II', rel):
        if off >= size:
            continue
        symbol = elf['symbols'][info >> 8]
        kind, index, name = expected.pop(off, (None, None, None))
        if (info & 255 != kind or symbol['section'] != index or symbol['value']
                or (not index and symbol['name'] != name)
                or (index and symbol['type'] != 3)):
            raise ValueError('Unexpected player entry relocation')
        relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}[kind]
        relocs.append(f'.reloc {text_label}+{off},{relocation},{name}')
    if expected or struct.unpack_from('<I', code, 0xb0)[0] != 0x08000030:
        raise ValueError('Incomplete player entry')
    entry = Unit('MAIN', dict(name=text_label, address=player.start, size=size), None, True,
                 dict(player.bindings, __sf_player_message2=table.start))
    assemble_text(folder, key, entry, code, relocs)
    imports[key] = inspect(entry, entry.path)
    if not isinstance(imports[key], set):
        raise ValueError('Invalid player entry')
    word, imports[key + 1] = word_probe(folder, key + 1, table, slot_label, 0, 'D_80023408')
    targets['MAIN', text_label] = targets['MAIN', player.name][:size]
    targets['MAIN', slot_label] = raw[:4]
    return entry, word


def enter_object_setup(folder, key, enter, imports, targets):
    """Keep the continuous range from the Gabe sector read to level message 1."""
    start, end = 0x63c, 0x72c
    expected = {}
    for off, sym in ((0x63c, 'sf_enter_gLevData'), (0x64c, 'sf_enter_gGabeSector'),
                     (0x65c, 'sf_enter_gExeTick'), (0x68c, 'sf_enter_eolfade_80116B25'),
                     (0x694, 'sf_enter_eolstate_801168D8'), (0x6ac, 'gPlayerOffset'),
                     (0x6c8, 'sf_enter_gameObjectsInfo'), (0x700, 'sf_enter_alerted_80116A95'),
                     (0x708, 'sf_enter_failed_80116B24'), (0x710, 'sf_enter_word_80116B4C')):
        expected[off], expected[off + 4] = (5, sym), (6, sym)
    for off, name in ((0x654, 'CobjInit'), (0x664, 'SysExeTickQueueInit'), (0x66c, 'InitCreateRuntimes'),
                      (0x674, 'LevelFindModels'), (0x67c, 'LevelSetupLights'), (0x684, 'CollisionInit'),
                      (0x69c, 'AnimateInit'), (0x6a4, 'StringInitMessages'), (0x6dc, 'GameCameraActivateAndDisplay'),
                      (0x6e4, 'GameCameraRequestCutToBehind'), (0x724, 'SysPostMessage')):
        expected[off] = (4, 'sf_enter_' + name)
    check_storage_words(targets, 'INIT', enter.name, 0x6d8, 0x8c450034, 0x0c00806a, 0x24040001, 0x0c00807c, 0,
                        0x24040001, 0x24050005, 0x3406fffe, 0x3407fffe, 0x2402ffff,
                        0x3c018011, 0xa0206a95, 0x3c018011, 0xa0206b24, 0x3c018011, 0xac226b4c,
                        0xafa00010, 0xafa00014, 0xafa00018, 0x0c0054d9, 0xafa0001c)
    elf = read_elf(enter.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    label = '__sf_enter_objects'
    entry = Unit('INIT', dict(name=label, address=enter.start + start, size=end - start), None, True, enter.bindings)
    relocs = []
    for off, info in struct.iter_unpack('<II', rel):
        if not start <= off < end:
            continue
        sym, kind = elf['symbols'][info >> 8], info & 255
        if sym['section'] or sym['value'] or expected.pop(off, None) != (kind, sym['name']):
            raise ValueError('Unexpected object setup relocation')
        relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16'}[kind]
        relocs.append(f".reloc {label}+{off - start},{relocation},{sym['name']}")
    if expected:
        raise ValueError('Incomplete object setup')
    assemble_text(folder, key, entry, text[start:end], relocs)
    imports[key] = inspect(entry, entry.path)
    if not isinstance(imports[key], set):
        raise ValueError('Invalid object setup')
    targets['INIT', label] = targets['INIT', enter.name][start:end]
    return entry


def object_post_path(models, post, targets):
    """Check the counted object loop, priority-five selector and indirect class call."""
    if (models.bindings.get('SysPostMessage') != post.start or post.start != 0x80015364
            or post.bindings.get('gDispatchFunctions') != 0x801028a4):
        raise ValueError('Unexpected object post binding')
    check_storage_words(targets, 'INIT', models.name, 0x42c, 0x3c028011, 0x8c426a5c, 0, 0x18400014,
                        0x00009021, 0x24040002, 0x24050005, 0x3406fffe, 0x00123c00, 0x00073c03,
                        0xafa00010, 0xafa00014, 0xafa00018, 0x0c0054d9, 0xafa0001c, 0x26420001,
                        0x00409021, 0x00021400, 0x3c038011, 0x8c636a5c, 0x00021403, 0x0043102a,
                        0x1440ffef, 0x24040002)
    check_storage_words(targets, 'MAIN', post.name, 0x118, 0x328300ff, 0x24020005, 0x1462005a, 0x3402ffff,
                        0x1622000b, 0x3402fffe)
    check_storage_words(targets, 'MAIN', post.name, 0x158, 0x1622000e, 0x3402fffd)
    check_storage_words(targets, 'MAIN', post.name, 0x194, 0x16220014, 0x2402029a)
    # Recipient 666 uses a separate slot. For ordinary object IDs the
    # strides are 76 bytes per runtime, 20 per model and 4 per class.
    check_storage_words(targets, 'MAIN', post.name, 0x1e8, 0x3c048010, 0x248428a4, 0x12220015,
                        0x00111080, 0x00511021, 0x00021080, 0x00511023, 0x3c038011, 0x8c635ccc,
                        0x00021080, 0x00431021, 0x8c430000, 0, 0x00031080, 0x00431021,
                        0x3c038011, 0x8c636b98, 0x00021080, 0x00431021, 0x84420000, 0,
                        0x00021080, 0x0800556c, 0x00441021, 0x24820a68, 0x8c430000, 0x324200ff,
                        0xa7a20018, 0x328200ff, 0xa7a2001a, 0xafb3001c, 0xafb10020, 0xafb50024,
                        0xafb60028, 0xafb7002c, 0x10600033, 0xafbe0030, 0x0060f809, 0x27a40018)


OBJECTIVE_SCRIPTS = {
    'SUBWAY': ('SubwayCompleteObjective', 'SubwaySwitchObjectiveResult'),
    'SUBWAY2': ('Subway2CompleteObjective',),
    'BASEEXT': ('BaseextUseLevSpecObj', 'BaseextUseLight', 'BaseextCompleteObjective1'),
    'LEVSPEC': ('LevspecObjectHit', 'LevspecUpdateObjective'),
    'MUSEUM': ('MuseumUseLevSpecObj',),
    'PARK': ('ParkCompleteObjective1', 'ParkBombDefused', 'ParkMeixingContact'),
    'WHOUSE': ('WhouseCrateDestroyed',),
}


def objective_links(folder, units, imports, targets, gp, report, providers, post, complete, create, callers):
    """Use one active level at a time with the already checked MAIN and INIT checkpoint dependencies."""
    for bank, scripts in OBJECTIVE_SCRIPTS.items():
        image = bank + '-objectives'
        pool = {**providers, **{k: u for k, u in enumerate(units) if u.bank == bank and k in imports}}
        roots = {u.name: k for k, u in pool.items() if u.bank == bank and u.code and u.name in scripts}
        trace = {}
        closed, _, _ = select_providers(pool, imports, trace)
        needed, todo = set(), list(roots.values())
        while todo:
            k = todo.pop()
            if k not in needed:
                needed.add(k)
                todo.extend(trace['edges'][k])
        if (set(roots) != set(scripts) or not needed <= set(closed)
                or not {post, complete, create} <= needed):
            raise ValueError('Incomplete objective providers: ' + bank)
        final = {}
        linked, missing = link(folder, image, {k: pool[k] for k in sorted(needed)}, imports, targets, gp, trace=final)
        edges = final['edges']
        if (missing or set(linked) != needed or create not in edges[complete]
                or any(complete not in edges[k] for k in roots.values())
                or any(post in edges[k] for k in needed if k not in callers)
                or any(pool[k].bank == bank and not 0x8013d630 <= pool[k].start < pool[k].start + pool[k].size <= 0x8014c0a8
                       for k in needed)):
            raise ValueError('Unexpected objective dependencies: ' + bank)
        report[bank]['uncredited_objectives'] = dict(image=image + '.elf', functions=list(scripts))


FRAME_STEPS = {
    'SysExecute': (0x80014ff8, 0xa4, '__sf_execute_cas', (
        0x3c011f80, 0xac3d0000, 0x3c1d1f80, 0x37bd03e0, 0x0c000000, 0, 0x3c1d1f80,
        0x8fbd0000, 0x0c000000, 0, 0x0c000000, 0, 0x0c000000, 0), {
            0xb4: (4, 'GameSysProcessMoveRequests'), 0xc4: (4, 'GameSysClearMoveRequests'),
            0xcc: (4, 'FriendlyRevertPlayerAndCameraFaceListsAfterUse'), 0xd4: (4, 'CASProcess')}),
    'InterfaceUpdate': (0x8003fb0c, 0x24, '__sf_interface_weapons', (
        0x0c000000, 0, 0x8f830000, 0x24020001, 0x14620009, 0, 0x3c011f80, 0xac3d0000,
        0x3c1d1f80, 0x37bd03e0, 0x0c000000, 0, 0x3c1d1f80, 0x8fbd0000, 0x93820000,
        0, 0x10400008, 0, 0x3c020000, 0x8c420000, 0, 0x10400003, 0, 0x0c000000,
        0, 0x0c000000, 0), {
            0x24: (4, 'SniperUpdate'), 0x2c: (7, 'SfInterfaceMode'), 0x4c: (4, 'InterfaceUpdateTargetCursor'),
            0x5c: (7, 'sf_lower_radar_enabled_byte'), 0x6c: (5, 'SfRadarFramePolys'),
            0x70: (6, 'SfRadarFramePolys'), 0x80: (4, 'InterfaceRadarUpdate'), 0x88: (4, 'WeaponUpdate')}),
}


def frame_step(folder, key, caller, imports, targets, step=None):
    """Link the complete instruction range and every original relocation, including the HUD branches."""
    if step is not None and (step not in STARTUP_STEPS or caller.name != 'SysInit'):
        raise ValueError('Unexpected startup region')
    start, begin, label, words, refs = step if step is not None else FRAME_STEPS[caller.name]
    size = 4 * len(words)
    end = begin + size
    elf = read_elf(caller.path)
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    if (caller.bank != 'MAIN' or caller.start != start or end > caller.size
            or text[begin:end] != struct.pack(f'<{len(words)}I', *words)):
        raise ValueError('Unexpected frame instructions: ' + caller.name)
    relocations, bindings, remaining = [], {}, refs.copy()
    for off, info in struct.iter_unpack('<II', rel):
        if not begin <= off < end:
            continue
        symbol = elf['symbols'][info >> 8]
        name, kind = symbol['name'], info & 255
        if (symbol['section'] or symbol['value'] or name not in caller.bindings
                or remaining.pop(off, None) != (kind, name)):
            raise ValueError('Unexpected frame relocation: ' + caller.name)
        bindings[name] = caller.bindings[name]
        relocation = {4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}[kind]
        relocations.append(f'.reloc {label}+{off - begin},{relocation},{name}')
    if remaining:
        raise ValueError('Incomplete frame relocations: ' + caller.name)
    part = Unit('MAIN', dict(name=label, address=start + begin, size=size), None, True, bindings)
    assemble_text(folder, key, part, text[begin:end], relocations)
    imports[key] = inspect(part, part.path)
    addends = {0x174: 12, 0x1bc: 4} if caller.name == 'SysInit' else {}
    if imports[key] != {(name, kind, addends.get(off, 0)) for off, (kind, name) in refs.items()}:
        raise ValueError('Lost frame relocations: ' + caller.name)
    targets['MAIN', label] = targets['MAIN', caller.name][begin:end]
    return part


def object_link(folder, units, imports, targets, gp, report, first, direct, *, door_banks=None):
    """Separate the class-zero message-2 proof from unrestricted dispatch."""
    keys = {int(row['object'].split('.')[0]) for kind in ('providers', 'storage') for row in report['INIT'][kind]}
    # Main code can close over other post callers. Only the two original
    # data objects with partial views are replaced in this image.
    keys.update(k for k in imports if units[k].bank == 'MAIN' and units[k].name not in ('D_801028A4', 'D_80010B58'))
    names = {(u.bank, u.name): k for k, u in enumerate(units)}
    post = names['MAIN', 'sub_80015364']
    models = names['INIT', 'LevelFindModels']
    table = units[names['MAIN', 'D_801028A4']]
    player = units[names['MAIN', 'PLAYERObjDispatch']]
    switch = units[names['MAIN', 'D_80010B58']]
    enter = units[names['INIT', 'ENTEROverlay']]
    object_post_path(units[models], units[post], targets)
    doors = door_banks is not None
    classes = DOOR_CLASSES if doors else DISPATCH_CLASSES + QUEUED_CLASSES + OBJECT_CLASSES
    priorities = {}
    for caller in (DOOR_SITES if doors else OBJECT_SITES):
        k = names[caller]
        symbol, priorities[k] = queue_site(units[k], units[post], imports[k], object_calls=True)
        if {r for r in imports[k] if units[post].start <= (units[k].bindings.get(r[0]) or 0)
                < units[post].start + units[post].size} != {(symbol, 4, 0)}:
            raise ValueError('Unexpected object message reference')
    multi = names['MAIN', 'ObjectRefMultiSYSPOSTMSG0']
    forwards = {names['MAIN', 'SWITCHObjDispatch']: 0x60c, names['MAIN', 'sub_8008DE28']: 0x358}
    for k, offset in forwards.items():
        multi_post_edge(units[k], offset, units[multi], 0x24060003, imports[k])
    pool = {k: units[k] for k in keys | {models, post}}
    local, expected = imports.copy(), targets.copy()
    pool[first], pool[first + 1] = player_message(folder, first, player, switch, local, expected)
    bounds = {}
    if doors:
        # Exit callbacks reach the restart, save-screen and movie paths.
        # Keep those co-resident bank assumptions out of OBJECT-post.
        image = 'DOOR-post'
        pool.update((k, unit) for k, unit in door_banks['INIT'].items() if unit.name == 'InitAnimateModeSixScreen')
        pool, _ = title_card_inputs(pool, door_banks, local)
        pool, state, local, cache, last = state_inputs(image, pool, door_banks, local, expected)
        bounds.update(cache_bounds=cache, packet_end=last)
        root = state['ClearHeapBelow']
    else:
        image = 'OBJECT-post'
        pool[first + 2] = enter_object_setup(folder, first + 2, enter, local, expected)
        root = first + 2
        create, writer = names['MAIN', 'SaveCreateContinue'], names['MAIN', 'iSaveCreateContinue']
        # The live bitmap and array tails are indexed relative to earlier
        # fields. Keep each witnessed span in the writer's dependency set.
        storage = {u.start: k for k, u in pool.items() if u.storage}
        fields = {storage[addr] for addr in (0x80121978, 0x8012197a, 0x80121a40, 0x80121a90, 0x80121ea0, 0x80121f90)}
        pool[writer] = replace(pool[writer], peers=pool[writer].peers | fields)
    slots = dispatch_inputs(folder, table, first + 3, pool, local, expected,
                            classes=(('PLAYERObjDispatch', pool[first].name, (0,)),) + classes, image=image + '.elf')
    steps = {}
    if not doors:
        for k, name in enumerate(FRAME_STEPS, first + 3 + len(slots)):
            pool[k] = frame_step(folder, k, pool.pop(names['MAIN', name]), local, expected)
            steps[k] = name
    trace = {}
    closed, _, _ = select_providers(pool, local, trace)
    needed, todo = set(), [root, *steps, *range(first + 3, first + 3 + len(slots))]
    if not doors:
        complete = names['MAIN', 'LevelObjectiveComplete']
        drop, deactivate = names['MAIN', 'NPCDropPickupStuff'], names['MAIN', 'NPCDeactivate']
        todo.extend((complete, drop, deactivate))
    while todo:
        k = todo.pop()
        if k not in needed:
            needed.add(k)
            todo.extend(trace['edges'][k])
    if not needed <= set(closed):
        raise ValueError('Open object dispatch dependencies')
    final = {}
    linked, missing = link(folder, image, {k: pool[k] for k in sorted(needed)}, local, expected, gp, trace=final, **bounds)
    edges = final['edges']

    def users(provider):
        return {k for k in linked if provider in edges[k]}

    for k, name in steps.items():
        if not {target for kind, target in FRAME_STEPS[name][4].values() if kind == 4} <= {
                pool[t].name for t in edges[k] if pool[t].code}:
            raise ValueError('Incomplete frame step: ' + name)
    if steps:
        cas = names['MAIN', 'CASProcess']
        apply, notify = names['MAIN', 'SfCASApply_800297A8'], names['MAIN', 'SfCASNotify_80029924']
        if (not {apply, notify, names['MAIN', 'SfCASFinish_80029CC4']} <= edges[cas]
                or priorities[apply] != 5 or priorities[notify] != [2, 5]
                or names['MAIN', 'PickupObjectTake'] not in edges[names['MAIN', 'WeaponUpdate']]):
            raise ValueError('Incomplete CAS or weapon update')
    callers = users(post)
    if doors:
        for name, init, update in (('DOORObjDispatch', 'DOORObjInit', 'DoorMoveUpdate'),
                                   ('ELEVATORObjDispatch', 'ELEVATORObjInit', 'DoorLiftMoveUpdate')):
            if not {names['INIT', init], names['MAIN', update]} <= edges[names['MAIN', name]]:
                raise ValueError('Invalid door providers: ' + name)
        if (multi in callers or not {names['MAIN', name] for name in ('DoorCheckElevatorExit', 'LevelEOLFadeDone',
                'LevelDoRestart', 'SysStopMovie', 'SysSaveScreen')} <= needed):
            raise ValueError('Incomplete door exit dependencies')
    else:
        if (create not in edges[complete] or names['MAIN', 'LevelMissionCtrMsg'] not in edges[complete]
                or any(not {names['MAIN', 'KeyDroppedByNPC'], names['MAIN', 'WeaponDrop']} <= edges[k]
                       for k in (drop, deactivate))):
            raise ValueError('Incomplete objective or NPC drop path')
        if (not {writer, names['MAIN', 'EGSDisplayQueueInterrupt']} <= edges[create]
                or not fields | {post, names['MAIN', 'WeaponGetSaveInfo']} <= edges[writer]):
            raise ValueError('Incomplete checkpoint writer')
        if (not {post, models} <= edges[root] or post not in edges[models]
                or multi not in callers or direct.get(multi) != 3 or users(multi) != forwards.keys()):
            raise ValueError('Incomplete object setup')
        callers -= {models, root}
    if (missing or set(linked) != needed or not priorities.keys() <= callers <= direct.keys() | priorities.keys()
            or users(first + 3) != {post} or edges[first + 3] != {first} or users(first) != {first + 1, first + 3}
            or users(first + 1) != {first} or edges[first + 1] != {first}
            or not {names['INIT', 'PlayerInit'], names['MAIN', 'TargetInitGobj']} <= edges[first]):
        raise ValueError('Invalid object dispatch providers')
    if not doors:
        objective_links(folder, units, local, expected, gp, report, {k: pool[k] for k in sorted(closed)},
                        post, complete, create, users(post))
    return dict(image=image + '.elf', setup_size=0 if doors else pool[root].size, class_id=0, message=2, priority=5,
                player_entry_size=pool[first].size, complete_handlers=slots[1:],
                frame_steps={name: dict(address=hex(pool[k].start), size=pool[k].size) for k, name in steps.items()},
                calls={pool[k].name: priorities.get(k, direct.get(k)) for k in sorted(callers)})


def action_sequence(address, resident, targets):
    """Follow the CASInit halfword walk across contiguous providers until its negative sentinel."""
    peers = set()
    spans = {u.start: (k, u) for k, u in resident.items() if not u.code and not u.storage}
    start = next((base for base, (_, u) in spans.items() if base <= address < base + u.size), None)
    if start is None or (address - start) % 24:
        return None
    while start in spans:
        k, u = spans[start]
        peers.add(k)
        raw = targets['MAIN', u.name]
        while address + 2 <= start + u.size:
            if struct.unpack_from('<h', raw, address - start)[0] < 0:
                return peers
            address += 24
        if address != start + u.size:
            return None
        start = address
    return None


def action_link(folder, units, resident, imports, targets, gp, first, direct, start):
    """Keep the per-record proof separate until every callback chain closes."""
    table, = (u for u in units if u.bank == 'MAIN' and u.name == 'gActionInfo')
    data, refs = word_relocations(table)
    if (len(data) != 108 * 44 or table.numeric != ACTION_MASKS or len(refs) != 134
            or any(off % 44 not in (24, 28, 36) for off in refs)):
        raise ValueError('Unexpected action descriptor layout')
    pool, local, expected = resident.copy(), imports.copy(), targets.copy()
    required = {'CASInit', 'CASGetAnimSequence', 'CASRuleCheckFlags', 'CASSelectSequence', 'sub_800284C8'}
    roots = [k for k, u in resident.items() if u.name in required]
    if len(roots) != len(required):
        raise ValueError('Missing CAS descriptor consumers')
    records = []
    for number in range(108):
        off = number * 44
        body = [str(value) for value in struct.unpack_from('<11I', data, off)]
        # Retail repeats ID 105 in row 106. Do not renumber this row.
        if int(body[1]) != (105 if number == 106 else number):
            raise ValueError('Unexpected action number')
        peers, bindings, complete = set(), {}, True
        for field in (24, 28, 36):
            if body[field // 4] != '0':
                raise ValueError('Unexpected CAS pointer addend')
            if off + field not in refs:
                continue
            (name, kind, section, value), = refs[off + field]
            addr = table.bindings.get(name)
            if (kind, section, value) != (2, 0, 0) or not addr:
                raise ValueError('Unexpected CAS pointer relocation')
            bindings[name] = addr
            body[field // 4] = name
            if field == 24:
                providers = action_sequence(addr, resident, targets)
            else:
                providers = {k for k, u in resident.items() if u.start == addr and not u.storage
                             and u.code == (field == 28) and (u.code or u.size == 32)}
            if providers:
                peers.update(providers)
            else:
                complete = False
        if not complete:
            continue
        key, name = start + number, f'__sf_cas_action_{number}'
        path = folder / f'{key}.o'
        part = Unit('MAIN', dict(name=name, address=table.start + off, size=44), path, False, bindings, peers=peers,
                    numeric={i - off: v for i, v in ACTION_MASKS.items() if off <= i < off + 44})
        asm = f'.data\n.globl {name}\n{name}:\n.word ' + ', '.join(body) + '\n'
        subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-no-pad-sections', '-o', path],
                       input=asm.encode(), check=True)
        local[key] = inspect(part, path)
        if local[key] != {(symbol, 2, 0) for symbol in bindings}:
            raise ValueError('Lost CAS descriptor relocation')
        pool[key] = part
        expected['MAIN', name] = targets['MAIN', table.name][off:off + 44]
        roots.append(key)
        records.append(number)
    if not {2, 3, 66, 98, 99} <= set(records):
        raise ValueError('Missing queued or flagged actions')
    linked, edges = queued_graph(folder, 'CAS-actions', pool, local, expected, gp, first, direct, roots)
    rows = {start + i for i in records}
    if (not rows <= set(linked) or any(rows & edges[k] for k in linked)
            or {pool[k].name for k in linked if first in edges[k]} != {'TextExpirePersistentStrings', 'iSndXACB',
                                                                       'TextUpdate'}):
        raise ValueError('Invalid CAS descriptor dependencies')
    return dict(image='CAS-actions.elf', records=records, stride=44)


def verify_action_inputs(table, pool, targets):
    """Keep each action's sequence terminator, even across consecutive data labels."""
    raw, refs = word_relocations(table)
    if (table.start != 0x801097d4 or table.size != len(raw) or len(raw) != 108 * 44
            or len(refs) != 134 or table.numeric != ACTION_MASKS):
        raise ValueError('Unexpected player action table')
    resident = {k: u for k, u in pool.items() if u.bank == 'MAIN'}
    peers = set()
    for off, records in refs.items():
        (name, kind, section, value), = records
        address = table.bindings.get(name)
        if (kind != 2 or section or value or not address or raw[off:off + 4] != bytes(4)
                or off % 44 not in (24, 28, 36)):
            raise ValueError('Unexpected action input')
        if off % 44 == 24:
            owners = action_sequence(address, resident, targets)
        else:
            owners = {k for k, u in resident.items() if u.start == address and not u.storage
                      and u.code == (off % 44 == 28) and (u.code or u.size == 32)}
        if not owners:
            raise ValueError('Missing action input: ' + name)
        peers.update(owners)
    return peers


def execute_dispatch(targets):
    """Check the per-frame 28-byte queue walk and object/class selection."""
    name = 'SysExecute'
    check_storage_words(targets, 'MAIN', name, 0x70, 0x24040004, 0x24050005, 0x3406fffe, 0x3407fffe,
                        0xafa00010, 0xafa00014, 0xafa00018, 0x0c0054d9, 0xafa0001c)
    check_storage_words(targets, 'MAIN', name, 0x1c0, 0x3c108011, 0x2610775c, 0x0c0055b7, 0x02002821,
                        0x8e120000, 0, 0x1a400046, 0, 0x3c138010, 0x267328a4, 0x26140004, 0x02808021)
    check_storage_words(targets, 'MAIN', name, 0x270, 0x10620015, 0x00031080, 0x00431021, 0x00021080,
                        0x00431023, 0x3c038011, 0x8c635ccc, 0x00021080, 0x00431021, 0x8c430000, 0, 0x00031080,
                        0x00431021, 0x3c038011, 0x8c636b98, 0x00021080, 0x00431021, 0x84420000, 0, 0x00021080,
                        0x080054b1, 0x00531021, 0x26620a68, 0x8c420000, 0, 0x10400003, 0, 0x0040f809,
                        0x02002021, 0x26310001, 0x0232102a, 0x1440ffc0, 0x2610001c)


def park_damage_calls(units, targets, report):
    """The level-four guard is the only path to the PARK2 call in DamageGOBJ."""
    levels = report['INIT']['uncredited_briefings']
    if [r['level'] for r in levels if r['bank'] == 'PARK2'] != [4]:
        raise ValueError('Unexpected PARK2 level')
    caller = units['MAIN', 'DamageGOBJ']
    if caller.start != 0x80069cb0 or caller.size != 976:
        raise ValueError('Unexpected damage extent')
    check_storage_words(targets, 'MAIN', caller.name, 0x2c0, 0x3c038013, 0x84630c88, 0x24020004,
                        0x1462000b, 0x00008821, 0x8e020018, 0, 0x84430008, 0x24027fff, 0x14620005,
                        0, 0x8e020010, 0, 0x0002102b, 0x00408821)
    check_storage_words(targets, 'MAIN', caller.name, 0x39c, 0x0c01a489, 0x2405000e, 0x322200ff,
                        0x10400003, 0, 0x0c051a97, 0x02002021)
    # Reject any new incoming branch past the level check or any change
    # to the saved condition in s1 before its final branch.
    transfers = {}
    raw = targets['MAIN', caller.name]
    for i, (word,) in enumerate(struct.iter_unpack('<I', raw)):
        off, op = 4 * i, word >> 26
        if op in (1, 4, 5, 6, 7):
            dest = off + 4 + 4 * signed_low(word)
        elif op == 2:
            dest = ((word & 0x3ffffff) << 2) - (caller.start & 0xfffffff)
        elif not op and word & 63 in (8, 9) and word != 0x03e00008:
            raise ValueError('Unexpected indirect damage transfer')
        else:
            dest = None
        if dest is not None and 0x2c0 < dest < 0x3b8:
            transfers[off] = dest
        if 0x2fc <= off < 0x3b0 and ((not op and (word >> 11) & 31 == 17)
                                     or (op not in (1, 2, 3, 4, 5, 6, 7, 40, 41, 43) and (word >> 16) & 31 == 17)):
            raise ValueError('Unexpected damage guard write')
    if transfers != {0x2cc: 0x2fc, 0x2e4: 0x2fc, 0x320: 0x340, 0x334: 0x340,
                     0x358: 0x394, 0x370: 0x394, 0x378: 0x398}:
        raise ValueError('Unexpected damage guard branch')
    check_storage_words(targets, 'PARK2', 'Park2PlayEncounterLine', 8,
                        0x00802821, 0x3c048015, 0x24848e40, 0x0c01b344, 0)
    for client, site, symbol, delay, bank, provider in (
            (caller, 0x3b0, 'SfOvlEntry_80146A5C', 0x02002021, 'PARK2', 'Park2PlayEncounterLine'),
            (units['MAIN', 'sub_800447E4'], 0x38, 'SfOvlEntry_80146DE8', 0x02002021, 'TITLE', 'AnimateMemCardScreen')):
        overlay_call_bytes(client, site, symbol, delay, units[bank, provider])


def chopper_npc_calls(units, targets, report):
    """Only level nine can call CHOPPER targeting or sample chopperPos.y."""
    levels = report['INIT']['uncredited_briefings']
    if [r['level'] for r in levels if r['bank'] == 'CHOPPER'] != [9]:
        raise ValueError('Unexpected CHOPPER level')
    sight, spawn = units['MAIN', 'NPCLosCheck'], units['MAIN', 'NPCGenerate']
    check_storage_words(targets, 'MAIN', sight.name, 0x1a4,
                        0x3c038013, 0x84630c88, 0x00441021, 0x8c510034, 0x97820ca6, 0, 0xa7820d9e,
                        0x24020009, 0x14620055, 0x2402029a, 0x86230002, 0, 0x10620041, 0x00031080,
                        0x00431021, 0x00021080, 0x00431023, 0x00021080, 0x00441021, 0x8c430000, 0,
                        0x00031080, 0x00431021, 0x3c038011, 0x8c636b98, 0x00021080, 0x00431021,
                        0x84430000, 0x24020003, 0x14620030, 0x27a50030, 0x8e240014, 0, 0x8c900004,
                        0x248400d4, 0x0c0526b0, 0x001080c2)
    check_storage_words(targets, 'MAIN', spawn.name, 0xb4,
                        0x24040009, 0x00431021, 0x3c038013, 0x84630c88, 0x8c460000, 0x14640005,
                        0, 0x3c028015, 0x8c42bc04, 0x24120001, 0xa4c20002)
    for caller, start, end in ((sight, 0x1a4, 0x238), (spawn, 0xb4, 0xe0)):
        for i, (word,) in enumerate(struct.iter_unpack('<I', targets['MAIN', caller.name])):
            op = word >> 26
            if op in (1, 4, 5, 6, 7):
                dest = i * 4 + 4 + 4 * signed_low(word)
            elif op in (2, 3):
                dest = ((word & 0x3ffffff) << 2) - (caller.start & 0xfffffff)
            elif not op and word & 63 in (8, 9) and word != 0x03e00008:
                raise ValueError('Unexpected indirect CHOPPER transfer')
            else:
                continue
            if start < dest < end:
                raise ValueError('Bypassed CHOPPER level check')
    target = units['CHOPPER', 'ChopperTargeting']
    # This is a named external, unlike the anonymous, address-bound PARK2 call.
    if target.start != 0x80149ac0:
        raise ValueError('Unexpected CHOPPER targeting provider')
    overlay_call_bytes(sight, 0x230, 'ChopperTargeting', 0x001080c2, target, named=True)
    elf = read_elf(spawn.path)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == 'chopperPos']
    text, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
    if (refs != [(0xd0, 5), (0xd4, 6)] or spawn.bindings.get('chopperPos') != 0x8014bc00
            or struct.unpack_from('<II', text, 0xd0) != (0x3c020000, 0x8c420004)):
        raise ValueError('Unexpected chopper position reference')


def weather_and_actor_calls(units, targets, report):
    """Audit the original particle table, level tests, class gates and direct JALs."""
    levels = report['INIT']['uncredited_briefings']
    for bank, expected in (('PARK', [3]), ('BASEEXT', [7, 8, 10]), ('CHOPPER', [9]), ('CAVE', [17, 18, 19])):
        if [r['level'] for r in levels if r['bank'] == bank] != expected:
            raise ValueError('Unexpected actor overlay levels')
    weather = units['MAIN', 'D_8010C83C']
    data, refs = word_relocations(weather)
    for off, alias, bank, name in ((4, 'D_801480E4', 'PARK', 'ParkParticleDisplayRain'),
                                   (8, 'D_8014A5D0', 'BASEEXT', 'BaseextParticleUpdateSnow')):
        if (weather.start != 0x8010c83c or len(data) != 44 or data[off:off + 4] != bytes(4)
                or refs[off] != [(alias, 2, 0, 0)] or weather.bindings.get(alias) != units[bank, name].start):
            raise ValueError('Unexpected weather callback')
    check_storage_words(targets, 'MAIN', 'ssUpdateAndDisplay', 0x10, 0x8e03002c, 0x24020009, 0x10620007,
                        0x00031080, 0x3c018011, 0x00220821, 0x8c22c83c, 0, 0x0040f809, 0)
    check_storage_words(targets, 'MAIN', 'NPCIQEveryFrame', 0xdf4,
                        0x3c028011, 0x84426a9c, 0, 0x10400014, 0, 0x86640002)
    check_storage_words(targets, 'MAIN', 'ParticleUpdate', 0, 0x87820e34)
    check_storage_words(targets, 'MAIN', 'ParticleUpdate', 0x24, 0x1040002c, 0)
    for name, site, skip in (('NPCIQEveryFrame', 0xe3c, 0x08017b1b), ('ParticleUpdate', 0xc0, 0x0801580d)):
        check_storage_words(targets, 'MAIN', name, site - 48,
                            0x3c028011, 0x8c426a88, 0x00041880, 0x00431021, 0x3042001f, 0x1440000c,
                            0x24020009, 0x3c038013, 0x84630c88, 0, 0x10620005, 0, 0x0c052ad9, 0,
                            skip, 0, 0x0c052b1c, 0)
        overlay_call_bytes(units['MAIN', name], site, 'SfOvlEntry_8014AB64', 0, units['BASEEXT', 'BaseextParticleBreath'])
        overlay_call_bytes(units['MAIN', name], site + 16, 'SfOvlEntry_8014AC70', 0, units['CHOPPER', 'ChopperParticleBreath'])
    check_storage_words(targets, 'MAIN', 'TGTObjDispatch', 0x818, 0x10a20003, 0x24020038, 0x14a20007, 0x24020042, 0x8e460004,
                        0x02202021, 0x0c00b9bd, 0xa3a00058, 0x0800bd04, 0, 0x14a20021, 0x2404000d)
    check_storage_words(targets, 'MAIN', 'TGTObjDispatch', 0x95c, 0x00021403, 0x24030042, 0x1443002a,
                        0, 0x8e220018, 0, 0x84430008, 0x24027fff, 0x10620024, 0, 0x8e450004)
    check_storage_words(targets, 'MAIN', 'INTERACTObjDispatch', 0xc8, 0x8e02000c, 0, 0x10400172, 0x24020064,
                        0x16220005, 0, 0x0c0522f5, 0x02002021, 0x08024330, 0, 0x0c052162, 0x02002021)
    check_storage_words(targets, 'MAIN', 'INTERACTObjDispatch', 0x544, 0x1040003f, 0xa2030000, 0x24020064,
                        0x1622000f, 0x2402006c, 0x30620008, 0x10400019, 0, 0x0c008a65, 0x02002021,
                        0x8e03000c, 0x2442ffff, 0xac620164, 0x8e02000c, 0x02002021)
    for caller, site, symbol, delay, bank, provider in (
            ('TGTObjDispatch', 0x8c0, 'SfOvlEntry_801468D8', 0x02202021, 'PARK2', 'Park2SpawnObjectBlast'),
            ('TGTObjDispatch', 0x988, 'SfOvlEntry_80146958', 0x02202021, 'PARK2', 'Park2TriggerLinkedBlast'),
            ('INTERACTObjDispatch', 0xe0, 'SfOvlEntry_80148BD4', 0x02002021, 'BASEEXT', 'BaseextAlarmSwitch'),
            ('INTERACTObjDispatch', 0xf0, 'SfOvlEntry_80148588', 0x02002021, 'CAVE', 'SiloMissileAction'),
            ('INTERACTObjDispatch', 0x580, 'SfOvlEntry_80148B58', 0xac40016c, 'BASEEXT', 'BaseextAlarmStart')):
        overlay_call_bytes(units['MAIN', caller], site, symbol, delay, units[bank, provider])
    # No alternate branch may enter the middle of the level or class gates.
    for name, spans, allowed in (
            ('NPCIQEveryFrame', ((0xe0c, 0xe54),), {(0xe34, 0xe4c)}),
            ('ParticleUpdate', ((0x90, 0xd8),), {(0xb8, 0xd0)}),
            ('TGTObjDispatch', ((0x820, 0x8c8), (0x95c, 0x990)), {(0x818, 0x828), (0x820, 0x840)}),
            ('INTERACTObjDispatch', ((0xc8, 0xf8), (0x530, 0x588)), {(0xd8, 0xf0)})):
        caller = units['MAIN', name]
        seen = set()
        for i, (word,) in enumerate(struct.iter_unpack('<I', targets['MAIN', name])):
            op = word >> 26
            if op in (1, 4, 5, 6, 7):
                dest = i * 4 + 4 + 4 * signed_low(word)
            elif op in (2, 3):
                dest = ((word & 0x3ffffff) << 2) - (caller.start & 0xfffffff)
            else:
                continue
            if any(lo < dest < hi for lo, hi in spans):
                seen.add((i * 4, dest))
        if seen != allowed:
            raise ValueError('Bypassed actor gate: ' + name)


def complete_level_messages(table, owners, targets):
    """The intact message table must preserve all 46 records and the nine callbacks."""
    handlers = {n: (alias, 'MAIN', name) for n, (alias, name) in MESSAGE_HANDLERS.items()}
    handlers.update({1: ('D_801537AC', 'INIT', 'InitLevelPlayerSetup'),
                     4: ('D_80034C28', 'MAIN', 'GameSysJoystick'),
                     14: ('sub_8003FB0C', 'MAIN', 'InterfaceUpdate'),
                     16: ('sub_80055F5C', 'MAIN', 'ParticleUpdate')})
    data, refs = word_relocations(table)
    if (table.bank != 'MAIN' or table.start != 0x80102af4 or table.size != 552
            or table.name != 'D_80102AF4' or len(data) != table.size or len(handlers) != 9):
        raise ValueError('Unexpected complete level message table')
    expected = {}
    for n in range(46):
        off, addr = 12 * n, 0
        if struct.unpack_from('<III', data, off) != (n, 0, 0):
            raise ValueError('Unexpected complete message row')
        if n in handlers:
            alias, bank, name = handlers[n]
            client = owners[bank, name]
            if not client.code or client.bank != bank or client.name != name or table.bindings.get(alias) != client.start:
                raise ValueError('Unexpected message owner: ' + name)
            addr = client.start
            expected[off + 4] = [(alias, 2, 0, 0)]
        check_storage_words(targets, 'MAIN', table.name, off, n, addr, 0)
    if refs != expected:
        raise ValueError('Unexpected complete message relocations')
    return {n: name for n, (_, _, name) in sorted(handlers.items())}


def chopper_zero_vector(folder, key, table, handler, targets):
    """Keep the vector before the switch table. The four-byte gap has no consumer."""
    data, refs = word_relocations(table)
    if (table.bank != 'CHOPPER' or table.start != 0x801469c0 or table.size != 184 or data != bytes(184)
            or handler.bindings.get('sf_chupd_zero_801469C0') != table.start
            or set(refs) != set(range(20, 184, 4)) or targets[table.bank, table.name][:20] != data[:20]):
        raise ValueError('Unexpected chopper vector or switch boundary')
    check_storage_words(targets, 'CHOPPER', 'ChopperUpdateFlight', 0xc, 0x3c028014, 0x244269c0)
    check_storage_words(targets, 'CHOPPER', 'ChopperUpdateFlight', 0x38,
                        0x8c430000, 0x8c440004, 0x8c450008, 0x8c46000c,
                        0xafa30040, 0xafa40044, 0xafa50048, 0xafa6004c,
                        0x8c430000, 0x8c440004, 0x8c450008, 0x8c46000c)
    label = '__sf_chopper_zero'
    row = dict(name=label, address=table.start, size=16)
    vector = Unit('CHOPPER', row, folder / f'{key}.o', False, {})
    payload = folder / f'{key}.bin'
    payload.write_bytes(data[:16])
    asm = f'.data\n.globl {label}\n{label}:\n.incbin "{payload.name}"\n'
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-o', vector.path.name], cwd=folder,
                   input=asm.encode(), check=True)
    if inspect(vector, vector.path) != set():
        raise ValueError('Unexpected chopper vector relocations')
    return vector


def complete_class_table(table, providers, image):
    """Validate the original 512-byte input including its four null class slots."""
    rows = (('PLAYERObjDispatch', 'PLAYERObjDispatch', (0,)), *DISPATCH_CLASSES, *QUEUED_CLASSES,
            *OBJECT_CLASSES, *DOOR_CLASSES, *PARK_CLASSES)
    expected = [('MAIN', alias, name, number) for alias, name, ids in rows for number in ids]
    expected.extend(STATE_CLASSES)
    data, refs = word_relocations(table)
    occupied = set(range(128)) - {38, 43, 50, 68}
    if (table.bank != 'MAIN' or table.name != 'D_801028A4' or table.start != 0x801028a4 or table.size != 512
            or data != bytes(512) or set(refs) != {4 * n for n in occupied} or len(expected) != 124
            or {n for _, _, _, n in expected} != occupied):
        raise ValueError('Invalid class word layout')
    slots, handlers = [], set()
    lookup = {(u.bank, u.name): k for k, u in providers.items()}
    for bank, alias, name, number in sorted(expected, key=lambda row: row[3]):
        key = lookup[bank, name]
        u = providers[key]
        if (not u.code or table.bindings.get(alias) != u.start or refs[4 * number] != [(alias, 2, 0, 0)]):
            raise ValueError(f'Wrong class relocation at {number}')
        handlers.add(key)
        slots.append(dict(class_id=number, handler=name, provider=f'{key}.o', bank=bank, image=image))
    return slots, handlers


def cave_sector_name(folder, key, table, targets):
    """The sector name precedes the separate FALLING dispatcher switch table."""
    raw, refs = word_relocations(table)
    if (table.bank != 'CAVE' or table.name != 'D_CAVE_80146FB8' or table.start != 0x80146fb8
            or table.size != 168 or raw[:4] != bytes((67, 51, 0, 0)) or set(refs) != set(range(4, 168, 4))
            or targets[table.bank, table.name][:4] != raw[:4]):
        raise ValueError('Unexpected CAVE sector boundary')
    check_storage_words(targets, 'CAVE', 'CaveUseSwitchPair', 0xe8, 0x3c048014, 0x24846fb8, 0x0c020811, 0)
    check_storage_words(targets, 'CAVE', 'CaveHandleObjectTransition', 0x7c, 0x3c048014, 0x24846fb8)
    name = '__sf_cave_sector_name'
    item = Unit('CAVE', dict(name=name, address=table.start, size=4), folder / f'{key}.o', False, {})
    word, = struct.unpack_from('<I', raw)
    source = f'.data\n.globl {name}\n{name}:\n.word {word}\n'
    subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-no-pad-sections', '-o', item.path],
                   input=source.encode(), check=True)
    if inspect(item, item.path) != set():
        raise ValueError('Unexpected sector name references')
    targets['CAVE', name] = raw[:4]
    return item


def level_table_inputs(folder, key, names, pool, local, targets, levels):
    """Keep the original 21 initializer pointers and 21 briefing pointers in their own banks."""
    if [r['level'] for r in levels] != list(range(21)):
        raise ValueError('Incomplete resident level set')
    edges = set()
    for label in ('D_INIT_8014C128', 'sf_enter_briefings_80154648'):
        i = names['INIT', label]
        table = pool[i]
        briefing = label == 'sf_enter_briefings_80154648'
        data, refs = word_relocations(table)
        if (table.size != 84 or table.start != (0x80154648 if briefing else 0x8014c128)
                or data != bytes(84) or set(refs) != set(range(0, 84, 4))):
            raise ValueError('Unexpected level table')
        banks = {}
        for n, row in enumerate(levels):
            bank = row['bank']
            addr, = struct.unpack_from('<I', targets['INIT', label], n * 4)
            alias = f'D_{addr:08X}'
            name = row['record'] if briefing else MISSION_ENTRIES[n][0]
            owner = pool[names[bank, name]]
            if (refs[n * 4] != [(alias, 2, 0, 0)] or table.bindings.get(alias) != addr
                    or owner.start + (8 if briefing else 0) != addr or owner.code == briefing
                    or owner.bank != bank or banks.setdefault(alias, bank) != bank):
                raise ValueError('Wrong bank for level table: ' + alias)
            edges.add((label, name))
        if briefing:
            # LEVSPEC briefing 12 and the CATACOMB initializer for level
            # 13 share the same runtime address. Scope this one import.
            old, new = 'D_801475C4', '__sf_levspec_briefing_12'
            if banks.pop(old, None) != 'LEVSPEC' or refs[48] != [(old, 2, 0, 0)]:
                raise ValueError('Unexpected briefing collision')
            banks[new] = 'LEVSPEC'
            path = folder / f'{key}.o'
            subprocess.run(['mipsel-linux-gnu-objcopy', '--redefine-sym', old + '=' + new, table.path, path],
                           check=True)
            bindings = table.bindings.copy()
            bindings[new] = bindings.pop(old)
            table = replace(table, bindings=bindings, path=path)
            refs[48] = [(new, 2, 0, 0)]
            if word_relocations(table) != (data, refs):
                raise ValueError('Changed level relocation')
            del pool[i]
            i = key
            local[i] = inspect(table, path)
        if local[i] != {(name, 2, 0) for name in banks}:
            raise ValueError('Unscoped level import')
        pool[i] = replace(table, level_imports=banks)
    return edges


def enter_inputs(folder, key, units, names, pool, local, targets, bounds, levels):
    # The first two bytes touched are displaced from the camera base.
    enter = names['INIT', 'ENTEROverlay']
    camera, = (k for k, u in pool.items() if u.bank == 'MAIN' and u.storage and u.start == 0x8012d795 and u.size == 2)
    pointer = 'sf_enter_camera_8012D78C'
    caller = pool[enter]
    if (caller.bindings[pointer] != pool[camera].start - 9
            or {r for r in local[enter] if r[0] == pointer} != {(pointer, 5, 0), (pointer, 6, 0)}):
        raise ValueError('Unexpected camera argument')
    local[enter] = {r for r in local[enter] if r[0] != pointer}
    pool[enter] = replace(caller, peers=caller.peers | {camera})
    for name, alias, off in (('ENTEROverlay', 'sf_enter_ovlbase_80146630', 0x1c4),
                             ('LevelLoadData', 'sf_init_level_overlay_80146630', 0x94)):
        check_storage_words(targets, 'INIT', name, off, 0x3c058014, 0x24a56630, 0x0c005680, 0x24060001)
        k = names['INIT', name]
        pool[k] = replace(pool[k], level_imports={alias: 'TITLE'})
    split = names['MAIN', 'EGSDisplaySubdividePolys']
    local[split] = split_packet_refs(pool[split], local[split], pool[bounds[0]], pool[bounds[1]], targets)
    pool[split] = replace(pool[split], peers=pool[split].peers | set(bounds))
    start = units[names['MAIN', 'SysInit']]
    memory = pool[names['MAIN', 'EGSMemInit']]
    check_storage_words(targets, 'MAIN', 'SysInit', 0x24,
                        0x3c04801f, 0x0c000000 | ((memory.start >> 2) & 0x3ffffff), 0x3484f000)
    check_storage_words(targets, 'MAIN', 'EGSMemInit', 0, 0x00801021, 0x3c038015, 0x2463c0a8,
                        0xaf82098c, 0x00431023, 0xaf830980, 0x00431821, 0xaf830984, 0xaf830988)
    start = replace(start, path=folder / f'{key}.o', widths=start.widths.copy())
    start.path.write_bytes(units[names['MAIN', 'SysInit']].path.read_bytes())
    local[key] = inspect(start, start.path, startup_stack=targets['MAIN', 'exe_stack'])
    if not isinstance(local[key], set):
        raise ValueError('Open startup inputs')
    pool[key] = start
    overlay_call_bytes(start, 0x1e4, 'SfInitOvl_8014D7AC', 0x02002021, pool[enter])
    for k, (name, addr, _, count, digest) in enumerate(HOG_INPUTS, key + 1):
        pool[k] = hog_input(folder, k, name, addr, targets['MAIN', name, 'archive'], count, digest, targets)
        local[k] = set()
    source = pool.pop(names['CAVE', 'D_CAVE_80146FB8'])
    pool[key + 4] = cave_sector_name(folder, key + 4, source, targets)
    local[key + 4] = set()
    return level_table_inputs(folder, key + 5, names, pool, local, targets, levels)


SN_MAIN = ('__SN_ENTRY_POINT', '__main', '__do_global_dtors')
SN_LIBRARY_SHA = '1ef99108b065166613a4bf6c5b46a74bd0f584e8a570926e8e0c66497e64f547'


def startup_storage(targets):
    """SNMAIN saves the return address across InitHeap in its private small BSS word."""
    name = '__SN_ENTRY_POINT'
    check_storage_words(targets, 'MAIN', name, 0x74, 0x3c018011, 0xac3f68b0, 0x3c1c8011, 0x279c5c68,
                        0x03a0f021, 0x0c038fc9, 0x20840004, 0x3c1f8011, 0x8fff68b0, 0, 0x0c00515f, 0)
    yield 0x801168b0, 4, ('MAIN', name, 0x78, 'SNMAIN .sbss')


def startup_layout(fields, targets):
    """Verify the SDK data section descriptors and their three address relocations."""
    data, refs = word_relocations(fields)
    addresses = ('main', 'D_801028A4', 'D_80116BA8')
    if (fields.start != 0x8010e214 or fields.size != 32
            or refs != {4 + 8*i: [(symbol, 2, 0, 0)] for i, symbol in enumerate(addresses)}
            or struct.unpack('<8I', data) != (0, 0, 0xee328, 0, 0x133c4, 0, 0x26a88, 0x8000)
            or targets['MAIN', 'D_8010E1FC'][16:24] != bytes(8)):
        raise ValueError('Unexpected startup data descriptors')
    text, data_start, bss = (fields.bindings[s] for s in addresses)
    if (text != 0x8001457c or text + 0xee328 != data_start or data_start + 0x133c4 != 0x80115c68
            or bss + 0x26a88 != BSS_END):
        raise ValueError('Unexpected startup section limits')
    return fields.start - 8, fields.start + 28


def startup_patches(obj):
    """Translate only SNMAIN's verified LNK expressions into GNU relocations."""
    by_name = {section.name: section for section in obj.sections.values()}
    text, data, sbss = (by_name[n] for n in ('.text', '.data', '.sbss'))
    lists = [by_name[n] for n in ('.ctors', '.dtors')]
    if (len(text.data) != 384 or data.data != bytes(36) or sbss.bss != 4
            or any(sec.patches or sec.data or sec.bss for sec in lists)
            or {off: name for name, sid, off in obj.xdefs.values() if sid == text.id}
            != dict(zip((0, 168, 280), SN_MAIN))):
        raise ValueError('Unexpected SNMAIN sections')
    names = {('sym', k): v for k, v in obj.xrefs.items()}
    names['secstart', sbss.id] = '__sf_bss_80116628'
    names['secstart', by_name['.sdata'].id] = 'D_80115C68'
    names['secend', by_name['.bss'].id] = '__sf_sn_bss_end'
    names[('op', 44), ('secbase', sbss.id), ('const', 0)] = '__sf_bss_801168b0'
    for offset, symbol in [(0, '__sf_sn_once'), (4, '__heapbase'), (8, '__heapsize')]:
        names[('op', 44), ('secbase', data.id), ('const', offset)] = symbol
    for section in lists:
        start, end = ('secstart', section.id), ('secend', section.id)
        base = '__sf_sn_' + section.name[1:]
        names[start] = base
        names[('op', 50), ('const', 4), (('op', 46), start, end)] = base + '_count'
    types = {82: 'HI16', 84: 'LO16', 74: '26'}
    records = [(off, types[kind], names[expr]) for off, kind, expr in text.patches]
    if len(records) != 36 or len({off for off, _, _ in records}) != 36:
        raise ValueError('Incomplete SNMAIN relocation ledger')
    return text.data, records


def startup_inputs(folder, key, units, names, pool, local, targets, cache):
    """Link all three archive definitions together, using the retail entry and section bounds."""
    from psyq_lib import parse_lib
    archive = (Path(os.environ['SF_PSYQ_LIB']) / 'LIBSN.LIB').read_bytes()
    if matching.sha(archive) != SN_LIBRARY_SHA:
        raise ValueError('Wrong LIBSN archive')
    obj, = (m.obj for m in parse_lib(archive) if m.name == 'SNMAIN')
    text, patches = startup_patches(obj)
    fields = pool[names['MAIN', 'D_8010E214']]
    data, stack = startup_layout(fields, targets)
    bindings = {'__sf_sn_once': data, '__heapbase': data + 4, '__heapsize': data + 8, '_stacksize': stack}
    loop, main = names['MAIN', 'MainLoop'], names['MAIN', 'main']
    if (targets['MAIN', 'exe_start'] != struct.pack('<III', 0x800e3da4, 0, 0x80010000)
            or integer(pool[loop].table['address']) != 0x80010000 or pool[cache].start != BSS_END):
        raise ValueError('Unexpected PS-X EXE startup')
    group = set(range(key, key + len(SN_MAIN)))
    cursor = 0
    for k, name in enumerate(SN_MAIN, key):
        source = units[names['MAIN', name]]
        if (source.name != source.row['symbol'] or (source.row['library'], source.row['module']) != ('LIBSN.LIB', 'SNMAIN')
                or source.start != 0x800e3da4 + cursor or source.size != (168, 112, 104)[k - key]):
            raise ValueError('Unexpected SNMAIN object boundary')
        end = cursor + source.size
        relocs = [f'.reloc {name}+{off - cursor},R_MIPS_{kind},{symbol}' for off, kind, symbol in patches
                  if cursor <= off < end]
        unit = replace(source, bindings=source.bindings | bindings, widths={}, peers=group)
        assemble_text(folder, k, unit, text[cursor:end], relocs)
        refs = inspect(unit, unit.path)
        if not isinstance(refs, set):
            raise ValueError(f'Invalid SNMAIN relocations in {name}: {refs}')
        # These symbols are section expressions. Their defining inputs
        # must survive the provider closure and the final ELF checks.
        if k == key:
            expressions, owner = {'__sf_sn_bss_end'}, names['MAIN', '__sf_bss_80116ba8']
        else:
            label = '__sf_sn_ctors' if k == key + 1 else '__sf_sn_dtors'
            expressions, owner = {label, label + '_count'}, loop
        if {r for r in refs if r[0] in expressions} != {(s, t, 0) for s in expressions for t in (5, 6)}:
            raise ValueError('Missing SNMAIN section references')
        pool[k] = replace(unit, peers=group | {owner})
        local[k] = {r for r in refs if r[0] not in expressions}
        cursor = end
    overlay_call_bytes(pool[key], 0x88, 'InitHeap', 0x20840004, pool[names['MAIN', 'InitHeap']], named=True)
    overlay_call_bytes(pool[key], 0x9c, 'main', 0, pool[main])
    for offset, symbol, delay in ((8, '__main', 0), (0x10, 'ResetCallback', 0),
                                  (0x18, 'EGSDeviceSetVideoType', 0x2021), (0x20, 'MainLoop', 0)):
        target = key + 1 if symbol == '__main' else names['MAIN', symbol]
        overlay_call_bytes(pool[main], offset, symbol, delay, pool[target])
    return main


def menu_packet_guard(units, targets):
    """The MENU load clears the split-packet bit before the cache slot is reused."""
    apply = units['MAIN', 'SfSysStateApply']
    stall = units['MAIN', 'SysStall']
    split = units['MAIN', 'EGSDisplaySubdividePolys']
    state = targets['MAIN', apply.name, 'table']
    if (struct.unpack_from('<I', state, 7 * 4) != (apply.start + 0x118,)
            or any(u.bindings.get('SfStreamFlags') != 0x8012d97a for u in (apply, stall, split))):
        raise ValueError('Unexpected menu stream guard')
    check_storage_words(targets, 'MAIN', apply.name, 0x118, 0x10a0001d, 0, 0x3c048011, 0x24845ca8,
                        0x3c028013, 0x9442d97a, 0x3c068001, 0x24c65ca0, 0x3042fffe, 0x3c018013, 0xa422d97a)
    overlay_call_bytes(apply, 0x144, stall.name, 0x2405000e, stall)
    check_storage_words(targets, 'MAIN', stall.name, 0x5c, 0x3c028013, 0x9442d97a, 0,
                        0x3042fffe, 0x3c018013, 0xa422d97a)
    overlay_call_bytes(stall, 0xa4, 'SysStreamTextureCacheOverlay', 0x27a40010,
                       units['MAIN', 'SysStreamTextureCacheOverlay'])
    check_storage_words(targets, 'MAIN', split.name, 0, 0x3c028013, 0x9042d97a)
    check_storage_words(targets, 'MAIN', split.name, 0x20, 0x30500001, 0x320200ff, 0x1040000c, 0)


def menu_transition(units, targets):
    """Verify state seven's menu entry and the level-zero-only zoom field."""
    loop, menu = units['MAIN', 'MainLoop'], units['MENU', 'MenuExecute']
    if (loop.start != 0x800145b4 or menu.start != 0x80145acc or menu.size != 304
            or struct.unpack_from('<I', targets['MAIN', 'MainLoop', 'table'], 24 + 7 * 4) != (loop.start + 0x1b0,)):
        raise ValueError('Unexpected state seven entry')
    check_storage_words(targets, 'MAIN', 'MainLoop', 0xf0, 0x3c038011, 0x8c635c78, 0, 0x2c62000a, 0x104000bb,
                        0x00031080, 0x3c018001, 0x00220821, 0x8c220018, 0, 0x00400008, 0)
    check_storage_words(targets, 'MAIN', 'MainLoop', 0x1b0, 0x0c0516b3, 0, 0x3c108011, 0x8e105c78,
                        0x24020007, 0x12020009, 0, 0x3c018011, 0xac205c78, 0x0c0209c9, 0)
    cheat = units['MENU', 'MenuApplyCheatCode']
    symbol = 'sf_subway_zoom_object_80149B04'
    check_storage_words(targets, 'MENU', cheat.name, 0xd0, 0x3c028013, 0x84420c88, 0, 0x14400031, 0x240400b8,
                        0x3c038015, 0x8c639b04, 0x2402ffff, 0x10620023)
    elf = read_elf(cheat.path)
    rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
    refs = [(off, info & 255) for off, info in struct.iter_unpack('<II', rel)
            if elf['symbols'][info >> 8]['name'] == symbol]
    if (refs != [(0xe4, 5), (0xe8, 6)] or cheat.bindings.get(symbol) != 0x80149b04
            or units['SUBWAY', '__sf_bss_SUBWAY_80149b04'].size != 4):
        raise ValueError('Unexpected menu zoom field')
    for i, (word,) in enumerate(struct.iter_unpack('<I', targets['MENU', cheat.name])):
        op = word >> 26
        if op in (1, 4, 5, 6, 7):
            dest = i * 4 + 4 + 4 * signed_low(word)
        elif op in (2, 3):
            dest = ((word & 0x3ffffff) << 2) - (cheat.start & 0xfffffff)
        elif not op and word & 63 in (8, 9) and word != 0x03e00008:
            raise ValueError('Unexpected indirect menu transfer')
        else:
            continue
        if 0xd0 < dest < 0xec:
            raise ValueError('Bypassed menu zoom level check')
    return overlay_call_bytes(loop, 0x1b0, menu.name, 0, menu)


def mixed_data_words(source, index, code_tables):
    """Find explicit C words between compiler tables without clipping a relocated pointer."""
    lower, upper = source.start, source.start + source.size
    cursor = lower
    gaps = []
    for start, end in index:
        if end <= lower or upper <= start:
            continue
        if start < cursor and cursor != lower:
            raise ValueError('Overlapping mixed data views: ' + source.name)
        if start > cursor:
            gaps.append((cursor, start))
        cursor = min(end, upper)
    if cursor < upper:
        gaps.append((cursor, upper))
    if not gaps:
        return
    if not any(lo < upper and lower < hi for lo, hi in code_tables):
        raise ValueError('Unplaced data outside compiler tables: ' + source.name)
    raw, refs = word_relocations(source)
    if len(raw) != source.size:
        raise ValueError('Unexpected mixed data size: ' + source.name)
    for start, end in gaps:
        a, b = start - lower, end - lower
        if (a % 4 or b % 4 or any(off < b and a < off + 4 for off in refs)
                or not (a == 0 or any(hi == start for _, hi in index))
                or not (end == upper or any(lo == end for lo, _ in index))):
            raise ValueError('Unproven mixed data interval: ' + source.name)
        words = tuple(v for v, in struct.iter_unpack('<I', raw[a:b]))
        if words == (33,):
            if source.bank != 'SUBWAY' or start != 0x80146b68:
                raise ValueError('Unexpected train switch prefix')
        elif words != (0,) and not (source.bank == 'MAIN' and words in ((1, 1, 1, 0), (1, 1, 1, 0) * 2)):
            raise ValueError('Unexpected words between switches: ' + source.name)
        yield start, words


def residual_inputs(folder, key, units, selected, imports, targets):
    """Keep source data separate from the relocatable switches that supersede part of it."""
    occupied, tables = defaultdict(list), defaultdict(list)
    for u in selected.values():
        if not u.storage:
            occupied[u.bank].append((u.start, u.start + u.size))
        if u.table:
            lo = integer(u.table['address'])
            tables[u.bank].append((lo, lo + u.table['size']))
    for bank, spans in occupied.items():
        spans.extend(tables[bank])
        spans.sort()
    pieces = {}
    for source in units:
        if source.code or source.storage:
            continue
        for start, words in mixed_data_words(source, occupied[source.bank], tables[source.bank]):
            name = f'__sf_words_{source.bank}_{start:08x}'
            offset = start - source.start
            row = dict(name=name, address=start, size=len(words) * 4, source=source.name)
            u = Unit(source.bank, row, folder / f'{key}.o', False, {})
            asm = f'.data\n.globl {name}\n{name}:\n.word ' + ','.join(map(str, words)) + '\n'
            subprocess.run(['mipsel-linux-gnu-as', *matching.ASM_FLAGS, '-no-pad-sections', '-o', u.path],
                           input=asm.encode(), check=True)
            if inspect(u, u.path) != set():
                raise ValueError('Unexpected residual relocations')
            targets[u.bank, name] = targets[u.bank, source.name][offset:offset + u.size]
            pieces[key], imports[key] = u, set()
            key += 1
    return pieces


def tracked_inputs(units, pool, targets, *, sdk=False):
    """Only complete original function ranges qualify for the switched image."""
    rows = {}
    for u in units:
        if u.code and bool(u.row.get('library')) == sdk:
            key = u.bank, u.name
            if key in rows:
                raise ValueError('Duplicate tracked function: ' + u.name)
            rows[key] = u
    providers = {}
    for k, unit in pool.items():
        key = unit.bank, unit.name
        if key not in rows:
            continue
        source = rows[key]
        if (key in providers or not unit.code or unit.storage or unit.start != source.start
                or unit.size != source.row['size'] or len(targets[key]) != unit.size
                or matching.sha(targets[key]) != source.row['target_sha256']):
            raise ValueError('Wrong tracked provider: ' + unit.name)
        providers[key] = k
    if rows.keys() != providers.keys():
        raise ValueError('Missing tracked inputs: ' + str(sorted(rows.keys() - providers.keys())))
    return set(providers.values())


def park_damage_link(folder, units, imports, targets, gp, report, direct, start):
    """Resolve calls to interchangeable overlays without treating them as co-resident."""
    names = {(u.bank, u.name): k for k, u in enumerate(units)}
    by_name = {name: units[k] for name, k in names.items()}
    park_damage_calls(by_name, targets, report)
    chopper_npc_calls(by_name, targets, report)
    weather_and_actor_calls(by_name, targets, report)
    image = 'PARK2-state'
    execute_dispatch(targets)
    post = names['MAIN', 'sub_80015364']
    table = units[names['MAIN', 'D_801028A4']]
    player = units[names['MAIN', 'PLAYERObjDispatch']]
    switch = units[names['MAIN', 'D_80010B58']]
    # Only these roots and dependencies can occupy the reused address
    # range. Each bank keeps an independent, authenticated header.
    title = {'TitleSetupCardScreen', 'TitleModePush', 'TitleQueueCardOp', 'TitleOpenSaveScreen',
             'D_TITLE_80146D04', 'D_TITLE_8014A810', 'D_TITLE_8014A811', 'TitleShortA', 'TitleShortB',
             'D_TITLE_8014A818', 'mTitleMode', 'D_TITLE_8014A8EC', 'D_TITLE_8014A8F0', 'D_TITLE_8014A924',
             '__sf_bss_TITLE_8014b064', '__sf_bss_TITLE_8014b240', '__sf_bss_TITLE_8014b468',
             '__sf_bss_TITLE_8014b5a0', '__sf_bss_TITLE_8014b5d0',
             'AnimateMemCardScreen', 'titleOverlayId', 'D_TITLE_80146634', 'D_TITLE_80146998',
             'D_TITLE_80146C94', 'D_TITLE_8014A812', 'D_TITLE_8014A950', 'D_TITLE_8014AB24',
             '__sf_bss_TITLE_8014ad94', '__sf_bss_TITLE_8014ada0', '__sf_bss_TITLE_8014b088'}
    park = {'Park2PlayEncounterLine', 'D_PARK2_80148E40'}
    chopper = {'ChopperTargeting', 'D_CHOPPER_8014AFCC', 'D_CHOPPER_8014AFCD', 'D_CHOPPER_8014AFD8',
               'D_CHOPPER_8014AFD9', 'D_CHOPPER_8014AFDB', 'D_CHOPPER_8014AFDC'}
    chopper.update(f'__sf_bss_CHOPPER_8014{n:04x}' for n in
                   (0xba80, 0xbad4, 0xbb04, 0xbb08, 0xbb0c, 0xbb24, 0xbb28, 0xbb2c, 0xbb34, 0xbb84, 0xbc00, 0xbc04))
    park.update(('Park2SpawnObjectBlast', 'Park2TriggerLinkedBlast', 'D_PARK2_80148DA8', 'D_PARK2_80148DFC'))
    chopper.add('ChopperParticleBreath')
    snow = {'BaseextAlarmStart', 'BaseextAlarmSwitch', 'BaseextParticleBreath', 'BaseextParticleUpdateSnow',
            'BaseExtUpdateSineOffset', 'BaseExtUpdatePhaseVector'}
    snow.update(f'D_BASEEXT_{a:08X}' for a in range(0x8014b940, 0x8014b954, 4))
    rain = {'ParkPlayerSplash', 'D_PARK_801469C8', 'D_PARK_801469D8', 'ParkParticleDisplayRain', 'ParkUpdateSineOffset', 'ParkUpdatePhaseVector'}
    rain.update(f'D_PARK_{a:08X}' for a in range(0x80149d90, 0x80149da0, 4))
    cave = {'SiloMissileAction', 'D_CAVE_80146F70', 'D_CAVE_80146F74', 'D_CAVE_80146F78'}
    switched = {'TITLE': title, 'PARK2': park, 'CHOPPER': chopper, 'BASEEXT': snow, 'PARK': rain, 'CAVE': cave,
                'SUBWAY': {'__sf_bss_SUBWAY_80149b04'}, 'SUBWAY3': set(), 'WHOUSE': set(), 'MUSEUM': set(), 'MUSEUM2': set()}
    banks = defaultdict(dict)
    for k in imports:
        u = units[k]
        banks[u.bank][k] = u
    pool = {k: u for k, u in banks['MAIN'].items() if u.name not in
            ('D_80010B14', 'D_80010B24', 'D_80010B34')}
    pool.update(banks['INIT'])
    # Candidate spans remain separate per bank. Retain only transitive
    # dependencies of reviewed class words in the final linker input.
    for bank in STATE_HEADERS:
        if bank != 'TITLE':
            switched.setdefault(bank, set())
            pool.update((k, u) for k, u in banks[bank].items() if u.start != 0x80146630)
    for bank, rows in switched.items():
        for name in rows:
            k = names[bank, name]
            pool[k] = banks[bank][k]
    # The end-of-level path opens the save screen and starts the MOVIE card driver.
    cards = CARD_CALLS | TITLE_GAME_CARD_CALLS
    pool, title_keys = title_card_inputs(pool, banks, imports, cards)
    title_code = {n: pool[k] for n, k in title_keys.items() if pool[k].code}
    for name in TITLE_CALLBACKS:
        check_title_callbacks(pool[title_keys[name]], title_code)
    check_new_game(targets)
    pool, state, local, bounds, last = state_inputs(image, pool, banks, imports, targets)
    messages = names['MAIN', 'D_80102AF4']
    handlers = complete_level_messages(pool[messages], by_name, targets)
    hook = names['MAIN', 'GameSysTableHook']
    overlay_call_bytes(pool[names['MAIN', 'SysSaveScreen']], 0x20, 'TitleSaveScreen', 0,
                       pool[names['TITLE', 'TitleOpenSaveScreen']])
    actions = names['MAIN', 'gActionInfo']
    peers = verify_action_inputs(pool[actions], pool, targets)
    pool[actions] = replace(pool[actions], peers=pool[actions].peers | peers)
    restore = names['MAIN', 'SaveRestoreContinue']
    fields = {k for k, u in pool.items() if u.storage and 0x80121978 <= u.start <= 0x80121f90}
    if sum(pool[k].size for k in fields) != 1564:
        raise ValueError('Incomplete checkpoint storage')
    for k in (restore, names['MAIN', 'iSaveCreateContinue']):
        pool[k] = replace(pool[k], peers=pool[k].peers | fields)
    expected = targets.copy()
    pool[start], pool[start + 1] = player_dispatch(folder, start, player, switch, local, expected)
    table_key = names['MAIN', table.name]
    slots, class_providers = complete_class_table(table, pool, image + '.elf')
    for bank, _, name, _ in STATE_CLASSES:
        if (bank, name) not in PARK_SITES:
            handler = pool[names[bank, name]]
            elf = read_elf(handler.path)
            code, = (s['data'] for s in elf['sections'] if s['name'] == '.text')
            rel, = (s['data'] for s in elf['sections'] if s['name'] == '.rel.text')
            queue_switch(handler, elf, code, rel, [])
    vector_key = start + 2
    source = pool.pop(names['CHOPPER', 'D_CHOPPER_801469C0'])
    vector = chopper_zero_vector(folder, vector_key, source, pool[names['CHOPPER', 'ChopperUpdateFlight']], targets)
    pool[vector_key], local[vector_key] = vector, set()
    init = start + 3
    level_edges = enter_inputs(folder, init, units, names, pool, local, expected, bounds,
                               report['INIT']['uncredited_briefings'])
    expected[vector.bank, vector.name] = targets[source.bank, source.name][:vector.size]
    # State seven selects MENU. It shares the texture cache window with
    # MOVIE, independently from the higher level and TITLE window.
    loop_key = names['MAIN', 'MainLoop']
    loop = pool[loop_key]
    menu_transition(by_name, targets)
    menu_packet_guard(by_name, targets)
    entry = names['MENU', 'MenuExecute']
    pool.update(banks['MENU'])
    movie_guard(loop, pool[names['MOVIE', 'D_MOVIE_80141A20']], pool[names['MAIN', 'SysStopMovie']])
    calls = {0xb4: ('SysInit', init), 0x16c: ('SysExecute', names['MAIN', 'SysExecute']),
             0x1a0: ('SfOvlEntry_80149CF4', title_keys['TitleExecute']),
             0x4c8: ('EGSDisplaySort', names['MAIN', 'EGSDisplaySort'])}
    for offset, (symbol, target) in calls.items():
        overlay_call_bytes(loop, offset, symbol, 0, pool[target])
    sdk = start + 12
    main = startup_inputs(folder, sdk, units, names, pool, local, targets, bounds[0])
    priorities = {}
    for name in (*PARK_SITES, *OBJECT_SITES, *DOOR_SITES):
        k = start if name == ('MAIN', 'PLAYERObjDispatch') else names[name]
        symbol, priorities[k] = queue_site(pool[k], units[post], local[k], object_calls=True)
        if {r for r in local[k] if units[post].start <= (pool[k].bindings.get(r[0]) or 0)
                < units[post].start + units[post].size} != {(symbol, 4, 0)}:
            raise ValueError('Unexpected damage post reference')
    trace = {}
    closed, _, _ = select_providers(pool, local, trace, banks=(*STATE_HEADERS, 'MENU'))
    needed, todo = set(), [state['ClearHeapBelow'], table_key, loop_key]
    todo.extend(names['MAIN', n] for n in PARK_ROOTS)
    cas = names['INIT', 'CASAnimInit']
    check_storage_words(targets, 'MAIN', 'CASStartSequence', 0x520, 0x8fa80040, 0x00021140,
                        0x00481021, 0x8c420018, 0, 0x02a2a825)
    check_storage_words(targets, 'MAIN', 'CASStartSequence', 0x5e4, 0xaca2001c, 0xacb50020)
    overlay_call_bytes(pool[names['MAIN', 'PlayerFootCB']], 0xe0, 'SfOvlEntry_80148804', 0x324400ff,
                       pool[names['PARK', 'ParkPlayerSplash']])
    todo.extend((sdk, hook, cas, init, title_keys['TitleShutdown']))

    def include(roots):
        pending = list(roots)
        while pending:
            k = pending.pop()
            if k not in needed:
                needed.add(k)
                pending.extend(trace['edges'][k])

    include(todo)
    # Measure the reviewed paths first. An unused input cannot prove
    # that a call is reachable just because the linker can place it.
    paths = needed.copy()
    tracked = tracked_inputs(units, pool, targets)
    extra = tracked - paths
    include(extra)
    sdk_inputs = tracked_inputs(units, pool, targets, sdk=True)
    include(sdk_inputs)
    # Independently placed, non-overlapping data inputs. The earlier
    # selection already removed duplicate views of compiler switches.
    independent = {k for k in closed if k not in needed and not pool[k].code and not pool[k].storage}
    if any(not trace['edges'][k] <= needed | independent for k in independent):
        raise ValueError('Additional data requires an unreviewed dependency')
    include(independent)
    for k in independent:
        if pool[k].bank in switched:
            switched[pool[k].bank].add(pool[k].name)
    noop = names['MUSEUM', 'MuseumNoOp']
    doors = names['CATACOMB', 'CatacombPostDoorMessages']
    supplements = {noop, doors, names['INIT', 'InitClearObjectives'], names['MOVIE', 'MovieUnpause'],
                   names['MOVIE', 'MovieSetLoopFlag'], names['MOVIE', 'EGSMovieWaitTillFinishDrawFrame']}
    if ({k for k in extra if pool[k].bank != 'MAIN'} != supplements
            or pool[noop].start != 0x80147974 or local[noop]
            or targets['MUSEUM', 'MuseumNoOp'] != struct.pack('<II', 0x03e00008, 0)
            or direct.get(doors) != [4, 4, 3] or post not in trace['edges'][doors]):
        raise ValueError('Unexpected supplemental overlay entries')
    switched['MUSEUM'].add('MuseumNoOp')
    switched['CATACOMB'].add('CatacombPostDoorMessages')
    if not needed <= set(closed):
        raise ValueError('Open damage/chained overlay dependencies')
    if trace['edges'][table_key] != class_providers:
        raise ValueError('Incomplete object dispatch table')
    title_roots = [('TITLE', 'TitleExecute'), ('TITLE', 'TitleShutdown')]
    for bank, name in title_roots + [(bank, name) for bank, _, name, _ in STATE_CLASSES] + [
            (row['bank'], name) for row in report['INIT']['uncredited_briefings']
            for name in (row['record'], MISSION_ENTRIES[row['level']][0])]:
        provider = names[bank, name]
        pending, visited = [provider], set()
        while pending:
            k = pending.pop()
            if k not in visited and pool[k].bank == bank:
                switched[bank].add(pool[k].name)
                visited.add(k)
                pending.extend(trace['edges'][k])
    switched['CAVE'].add('__sf_cave_sector_name')
    for bank, (header, _) in STATE_HEADERS.items():
        if bank != 'TITLE':
            k = names[bank, header]
            pool[k] = banks[bank][k]
            needed.add(k)
    needed.add(names['MENU', 'menuOverlayId'])
    cache = names['TCACHE', 'tcacheOverlayId']
    pool[cache] = banks['TCACHE'][cache]
    needed.add(cache)
    pieces = residual_inputs(folder, sdk + len(SN_MAIN), units, {k: pool[k] for k in needed}, local, expected)
    for k, u in pieces.items():
        if u.bank in switched:
            switched[u.bank].add(u.name)
        pool[k] = u
        needed.add(k)
    final = {}
    linked, missing = link(folder, image, {k: pool[k] for k in sorted(needed)}, local, expected, gp,
                           trace=final, cache_bounds=bounds, packet_end=last)
    edges = final['edges']
    callers = {k for k in linked if post in edges[k]}
    crossings = {(pool[k].name, pool[h].name) for k in linked for h in edges[k]
                 if pool[h].bank in switched and pool[k].bank != pool[h].bank}
    multi = names['MAIN', 'ObjectRefMultiSYSPOSTMSG0']
    forwards = {names['MAIN', 'SWITCHObjDispatch']: 0x60c, names['MAIN', 'sub_8008DE28']: 0x358}
    forwards[names['CAVE', 'CaveTimerCallback']] = 0x160
    forwards.update({names[bank, name]: site for bank, (name, site) in MULTI_POSTS.items()})
    if (direct.get(multi) != 3 or multi not in callers
            or {k for k in linked if multi in edges[k]} != forwards.keys()):
        raise ValueError('Unexpected class forwarding path')
    for k, offset in forwards.items():
        multi_post_edge(pool[k], offset, pool[multi], 0x24060003, local[k])
    class_edges = {(table.name, name) for _, _, name, _ in STATE_CLASSES}
    level_edges.update({('ENTEROverlay', 'titleOverlayId'), ('LevelLoadData', 'titleOverlayId'),
                        ('EGSDisplaySubdividePolys', 'titleOverlayId')})
    menu_calls = {(k, h) for k in linked for h in edges[k] if pool[k].bank != 'MENU' and pool[h].bank == 'MENU'}
    if (menu_calls != {(loop_key, entry)} or priorities[loop_key] != 5
            or not {target for _, target in calls.values()} <= edges[loop_key]
            or len(title_code) != 46 or not {title_keys[n] for n in title_code} <= paths):
        raise ValueError('Incomplete MainLoop dispatch')
    if (not {main, names['MAIN', 'InitHeap']} <= edges[sdk]
            or edges[main] != {sdk + 1, names['MAIN', 'ResetCallback'], names['MAIN', 'EGSDeviceSetVideoType'], loop_key}):
        raise ValueError('Incomplete SDK entry path')
    level_edges.add(('MainLoop', 'TitleExecute'))
    if crossings != class_edges | level_edges | {('MenuApplyCheatCode', '__sf_bss_SUBWAY_80149b04'),
                     ('PlayerFootCB', 'ParkPlayerSplash'), ('SysSaveScreen', 'TitleOpenSaveScreen'), ('NPCIQEveryFrame', 'ChopperParticleBreath'), ('NPCIQEveryFrame', 'BaseextParticleBreath'),
                     ('ParticleUpdate', 'ChopperParticleBreath'), ('ParticleUpdate', 'BaseextParticleBreath'),
                     ('D_8010C83C', 'ParkParticleDisplayRain'), ('D_8010C83C', 'BaseextParticleUpdateSnow'),
                     ('TGTObjDispatch', 'Park2SpawnObjectBlast'), ('TGTObjDispatch', 'Park2TriggerLinkedBlast'),
                     ('INTERACTObjDispatch', 'BaseextAlarmStart'), ('INTERACTObjDispatch', 'BaseextAlarmSwitch'),
                     ('INTERACTObjDispatch', 'SiloMissileAction'),
                     ('NPCLosCheck', 'ChopperTargeting'), ('NPCGenerate', '__sf_bss_CHOPPER_8014bc00'),
                     ('NPCGenerate', '__sf_bss_CHOPPER_8014bc04'),
                     ('DamageGOBJ', 'Park2PlayEncounterLine'), ('sub_800447E4', 'AnimateMemCardScreen'),
                     ('SfSysStateApply', 'titleOverlayId'), ('SysStreamTextureCacheOverlay', 'titleOverlayId'),
                     ('SysLoadOverlay', 'titleOverlayId')}:
        raise ValueError('Unexpected damage overlay crossing')
    movie_calls = {(pool[k].name, pool[h].name) for k in linked for h in edges[k]
                   if pool[k].bank != 'MOVIE' and pool[h].bank == 'MOVIE'}
    card_edges = {(name, target) for name, rows in cards.items() for _, target, _ in rows}
    if movie_calls != card_edges | {('MainLoop', 'D_MOVIE_80141A20'), ('MainLoop', 'movieOverlayId'),
                       ('SysMovieTransitionTick', 'movieOverlayId'),
                       ('TitleAdvanceAttractMovie', 'D_MOVIE_80141A20'), ('TitleExecute', 'D_MOVIE_80141A20'),
                       ('TitlePopModeUnlessBusy', 'D_MOVIE_80141A20'), ('TitleUpdateCardMenuSprites', 'D_MOVIE_80141A20'),
                       ('TitleUpdateCardMenuSprites', 'D_MOVIE_80141A24'),
                       ('EGSDeviceControllerInit', 'MemCardInit'), ('InitStreamRequests', 'movieOverlayId'),
                       ('EGSDisplayDraw', 'MoviePlayNextFrame'), ('EGSDisplaySubdividePolys', 'movieOverlayId'),
                       ('SysLoadOverlay', 'movieOverlayId'), ('SysLoadTextureCacheOverlay', 'movieOverlayId'),
                       ('SysStreamTextureCacheOverlay', 'movieOverlayId'), ('SysPlayMovie', 'MovieOpen'),
                       ('SysPlayMovie', 'MovieSetDoubleDecodeBuffers'), ('SysPlayMovie', 'MovieSetStreamBufferNumSectors'),
                       ('SysStopMovie', 'MovieClose'), ('TitleSetupCardScreen', 'MemCardStart')}:
        raise ValueError('Unexpected switched MOVIE crossing')
    starts = set(callback_offsets(pool[cas], targets['INIT', 'CASAnimInit']))
    animation_lists = {pool[k].name for k in edges[cas] if pool[k].bank == 'MAIN' and pool[k].start in starts}
    if (len(animation_lists) != 30 or names['INIT', 'InitClearRecords'] not in edges[cas]
            or names['MAIN', 'CASStartSequence'] not in linked):
        raise ValueError('Incomplete animation initializer')
    if (messages not in edges[hook] or {pool[k].name for k in edges[messages]} != set(handlers.values())
            or not {names['MAIN', n] for n in ('ObjectTeleportPlayer', 'SaveCreateContinue', 'sub_80017698')}
            <= edges[names['MAIN', 'SPECIALObjDispatch']]):
        raise ValueError('Incomplete message or special object path')
    if (missing or set(linked) != needed or not priorities.keys() <= callers <= direct.keys() | priorities.keys()
            or {k for k in linked if start in edges[k]} != {names['MAIN', switch.name], table_key}
            or {k for k in linked if names['MAIN', switch.name] in edges[k]} != {start}
            or not {names['MAIN', 'PlayerCASInit'], names['MAIN', 'TargetInitGobj'], names['INIT', 'PlayerInit']}
            <= edges[start]
            or edges[table_key] != class_providers
            or {k for k in linked if table_key in edges[k]} != {post, names['MAIN', 'SysExecute'],
                                                               names['MAIN', 'D_8010E214']}
            or {k for k in linked if start + 1 in edges[k]} != {start}
            or not {names['MAIN', n] for n in ('NPCKill', 'DamageGobjCAS', 'DamageDeathCAS')} <= paths
            or not {names['INIT', n] for n in ('LIGHTObjInit', 'LASERObjInit', 'GLASSObjInit')} <= paths
            or any({pool[k].name for k in linked if pool[k].bank == bank} != rows | {STATE_HEADERS[bank][0]}
                   for bank, rows in switched.items())):
        raise ValueError('Invalid damage dispatch providers')
    for client, provider in (('NPCObjDispatch', 'NPCDoAction'), ('NPCDoAction', 'NPCIQEveryFrame'),
                             ('ParticleUpdate', 'ssUpdateAndDisplay'), ('ssUpdateAndDisplay', 'D_8010C83C')):
        if names['MAIN', provider] not in edges[names['MAIN', client]]:
            raise ValueError('Missing actor or weather dispatcher')
    if (not peers <= edges[actions] or actions not in edges[names['MAIN', 'PlayerCASInit']]
            or not {names['MAIN', 'PlayerCASInit'], names['INIT', 'LevelCreateGOBJ']}
            <= edges[names['MAIN', 'NPCGenDispatch']]
            or not {names['MAIN', n] for n in ('CASProcess', 'MovementUpdateBeforeDisplay',
                                               'MovementUpdateAfterDisplay', 'SysCopyMessageQueue')}
            <= edges[names['MAIN', 'SysExecute']]):
        raise ValueError('Incomplete player and execution paths')
    return dict(image=image + '.elf', level=4, entry=hex(pool[sdk].start), complete_handlers=slots, actions=108, roots=list(PARK_ROOTS),
                sdk_functions=len(sdk_inputs), supplemental_data=len(independent),
                mixed_words=sum(u.size // 4 for u in pieces.values()),
                tracked=len(tracked), path_functions=len(tracked & paths),
                supplemental=sorted(f'{pool[k].bank}.{pool[k].name}' for k in extra),
                level_handlers=handlers, animation_lists=sorted(animation_lists),
                initializer_count=21, briefing_count=21, startup=pool[init].size,
                class_table=f'.u{table_key}', null_slots=[38, 43, 50, 68],
                banks={b: [f'.{kind}{k}' for k in linked if pool[k].bank == b
                           for kind in ('ut' if pool[k].table else 'u')] for b in (*switched, 'MOVIE', 'MENU', 'TCACHE')},
                calls={pool[k].name: priorities.get(k, direct.get(k)) for k in sorted(callers)})


def queue_links(folder, units, imports, targets, gp, report):
    """Keep call-path evidence separate from all ordinary provider and byte counts."""
    post, = (u for u in units if u.bank == 'MAIN' and u.name == 'sub_80015364')
    first = subway_probe_start(units) + len(SUBWAY_ENTRY_CALLS) + 21
    local, expected = imports.copy(), targets.copy()
    parts = queue_parts(folder, post, first, local, expected)
    candidates, direct = defaultdict(dict), {}
    for k, refs in imports.items():
        unit = units[k]
        if unit is post:
            continue
        uses = {(n, kind, delta) for n, kind, delta in refs
                if post.start <= (unit.bindings.get(n) or 0) < post.start + post.size}
        if uses:
            if (unit.bank, unit.name) not in QUEUE_SITES and (unit.bank, unit.name) not in QUEUE_GROUPS:
                continue
            symbol, priority = queue_site(unit, post, uses)
            if uses != {(symbol, 4, 0)}:
                raise ValueError('Unexpected message import: ' + unit.name)
            direct[k] = priority
        candidates[unit.bank][k] = unit
    base = {**candidates['MAIN'], **parts}
    main, _, _ = select_providers(base, local)
    resident = {k: base[k] for k in main}
    report['MAIN']['uncredited_level_posts'] = level_posts(folder, post, first + 2, resident, units, imports, targets, gp)
    table, = (u for u in units if u.bank == 'MAIN' and u.name == 'D_801028A4')
    index = level_dispatch(folder, resident, candidates, table, local, expected, gp, first, direct, report)
    report['INIT']['uncredited_hogs'] = hog_link(folder, units, imports, targets, gp, report, index)
    play_key = index + 1 + len(HOG_INPUTS)
    title_key = play_key + 4 + len(STARTUP_STEPS) + len(MESSAGE_RANGES)
    report['INIT']['uncredited_missions'] = mission_links(folder, units, resident, candidates, local, expected, gp,
                                                          first, direct, report, title_key + 1)
    interface = resident.copy()
    multi, = (k for k in imports if units[k].bank == 'MAIN' and units[k].name == 'ObjectRefMultiSYSPOSTMSG0')
    helper = units[multi]
    multi_post_priority(helper, targets['MAIN', helper.name])
    multi_post_edge(helper, 0xd4, post, 0xafa0001c, imports[multi])
    direct[multi] = 3
    report['INIT']['uncredited_object_post'] = object_link(folder, units, imports, targets, gp, report,
                                                            title_key + 44, direct)
    door_key = title_key + 48 + len(FRAME_STEPS) + len(report['INIT']['uncredited_object_post']['complete_handlers'])
    report['INIT']['uncredited_doors'] = object_link(folder, units, imports, targets, gp, report,
                                                     door_key, direct, door_banks=candidates)
    action_key = door_key + 4 + len(report['INIT']['uncredited_doors']['complete_handlers'])
    report['MAIN']['uncredited_actions'] = action_link(folder, units, resident, local, expected, gp, first,
                                                       direct, action_key)
    report['MAIN']['uncredited_park_damage'] = park_damage_link(folder, units, imports, targets, gp,
                                                                 report, direct, action_key + 108)
    for bank in report:
        pool = resident if bank == 'MAIN' else {**resident, **candidates[bank]}
        if bank == 'INIT':
            handlers = {name for _, name, _ in QUEUED_CLASSES}
            pool.update((k, u) for k, u in candidates['MAIN'].items() if u.name in handlers)
        if bank in MULTI_POSTS:
            client, site = MULTI_POSTS[bank]
            caller, = (k for k in candidates[bank] if pool[k].name == client)
            multi_post_edge(pool[caller], site, helper, 0x24060003, imports[caller])
            pool[multi] = helper
        trace = {}
        closed, _, _ = select_providers(pool, local, trace)
        edges = trace['edges']
        wanted = [k for k in closed if pool[k].bank == bank and pool[k].code
                  and pool[k].name in report[bank]['excluded']]
        if bank == 'INIT':
            wanted.extend(k for k in closed if pool[k].bank == 'MAIN' and pool[k].name in handlers)
        needed = set()
        for root in wanted:
            seen, todo = set(), [root]
            while todo:
                k = todo.pop()
                if k not in seen:
                    seen.add(k)
                    todo.extend(edges[k])
            if first in seen:
                needed.update(seen)
        required = {
            'MAIN': {'SysPlayXA', 'iSndXACB', 'SysSoundPlayQueuedXA', 'TextUpdate', 'TextAddMarker',
                     'NPCSwitch', 'NPCOpenDoorMessage', 'GobjCollideLoop', 'CollisionDetectorCollideFaces',
                     'CobjHandleHotBox', 'UseObject', 'initPointAction', 'NPCUpdateUseMsgRange',
                     'InterfaceModeScopeAnimate', 'InterfaceModeNightvisionAnimate',
                     'InterfaceSetSniperDoodads', 'iSysDisplayWindows'},
            'CATACOMB': {'CatacombPostDoorMessages'},
            'CAVE': {'CaveStartFallingChain'},
            'INIT': {'LevelShowBriefing', 'InitAnimateModeSixScreen', 'ObjectFireDispatch', 'EFFECTS2ObjDispatch'},
            'TITLE': {'TitleModePush', 'TitleModePop', 'TitleSelectSaveSlot', 'TitleShowMessage',
                      'TitleMessageDone', 'TitlePopMode', 'AnimateMemCardScreen'},
            'BASEEXT': {'BaseextProcessObjects', 'BaseextLightCheck'},
            'MUSEUM': {'MuseumSwitchUse', 'MuseumReleaseMoverAndClearCallbacks'},
            'SUBWAY': {'SubwayResetGroup', 'SubwayParkTrains', 'SubwayWatchPlayer', 'SubwayTunnelZone'},
        }
        if not required.get(bank, set()) <= {pool[k].name for k in needed}:
            raise ValueError('Missing queued dependencies: ' + bank)
        if not needed:
            continue
        if bank == 'MAIN':
            init, = (u for u in units if u.bank == 'INIT' and u.name == 'CASAnimInit')
            callbacks = queued_cas_inputs(init, pool, needed, edges, expected)
            needed.update(callbacks)
        selected = {k: pool[k] for k in sorted(needed)}
        image = bank + '-queue'
        if bank == 'INIT':
            slots = dispatch_inputs(folder, table, first + 5 + len(LEVEL_POSTS), selected, local, expected,
                                    classes=QUEUED_CLASSES, image=image + '.elf')
            needed.update(selected)
        final = {}
        linked, missing = link(folder, image, selected, local, expected, gp, trace=final)
        callers = {k for k in linked if first in final['edges'][k]}
        if (missing or set(linked) != needed or not callers or not callers <= direct.keys()
                or any(first + 1 in final['edges'][k] for k in linked if k != first)):
            raise ValueError('Invalid queued proof: ' + bank)
        if bank in MULTI_POSTS:
            incoming = {k for k in linked if multi in final['edges'][k]}
            if incoming != {caller} or multi not in callers:
                raise ValueError('Unproven multi-post priority: ' + bank)
        priorities = {pool[k].name: direct[k] for k in sorted(callers)}
        report[bank]['uncredited_queue'] = dict(image=image + '.elf', priorities=priorities,
                                                functions=[pool[k].name for k in wanted if k in needed],
                                                callers=list(priorities))
        if bank == 'MAIN':
            report[bank]['uncredited_queue']['cas_callbacks'] = list(callbacks.values())
        elif bank in ('INIT', 'TITLE'):
            if bank == 'INIT':
                report[bank]['uncredited_queue']['dispatch_slots'] = slots
            interface.update((k, u) for k, u in selected.items() if k in pool)
    extra = {'D_80011B8C', 'InterfaceAnimate', 'InterfaceForceOff', *INTERFACE_MODES[-2:]}
    interface.update((k, u) for k, u in candidates['MAIN'].items() if u.name in extra)
    report['MAIN']['uncredited_interface'] = interface_calls(folder, interface, local, expected, gp, first, direct)
    messages, = (u for u in units if u.bank == 'MAIN' and u.name == 'D_80102AF4')
    setup, = (u for u in units if u.bank == 'INIT' and u.name == 'InitLevelPlayerSetup')
    report['MAIN']['uncredited_state'] = state_calls(
        folder, interface, candidates, local, expected, gp, first, direct, messages, setup, play_key)
    report['TITLE']['uncredited_card'] = title_card_calls(folder, interface, candidates, local, expected, gp, first, direct)
    loop, = (u for u in units if u.bank == 'MAIN' and u.name == 'MainLoop')
    report['TITLE']['uncredited_game'] = title_game_calls(
        folder, loop, interface, candidates, local, expected, gp, first, direct, title_key)
    report['INIT']['uncredited_sort'] = display_calls(
        folder, interface, candidates, local, expected, gp, first, direct, loop, play_key + 3)
    init, = (u for u in units if u.bank == 'MAIN' and u.name == 'SysInit')
    report['MAIN']['uncredited_movie'] = movie_state_calls(
        folder, loop, interface, candidates, local, expected, gp, first, direct, messages, play_key + 2, init)


def init_dependencies(units, own, imports, closed, edges):
    """Include only real, previously linked INIT objects behind reviewed entry calls."""
    entries = {units[k].start: k for k in closed if units[k].code}
    todo = []
    for k in own:
        for ref in units[k].row.get('external_functions', ()):
            if ref.get('bank') != 'INIT' or (ref['name'], 4, 0) not in imports[k]:
                continue
            entry = entries.get(integer(ref['address']))
            if entry is not None:
                todo.append(entry)
    needed = set()
    while todo:
        k = todo.pop()
        if k not in needed:
            needed.add(k)
            todo.extend(edges[k] & closed)
    return sorted(needed)


def movie_card_storage(obj, text, section, base, address, raw, load, bounds, module):
    """Corroborate a pinned card module's BSS with retail HI/LO pairs and the MOVIE zero tail."""
    from native_sdk import storage_references

    size = section.bss
    if (section.name != '.bss' or not size or section.data or section.patches or not bounds
            or not load <= bounds[0] <= address < address + size <= bounds[1] <= load + len(raw)
            or any(raw[address - load:address - load + size])):
        raise ValueError('Invalid MOVIE card BSS: ' + module)
    code = raw[base - load:base - load + len(text.data)]
    uses = [(actual, hi, lo, delta) for sym, actual, hi, lo, delta in storage_references(obj, text, code)
            if sym == section.id]
    if (len({hi for _, hi, _, _ in uses}) < 2
            or any(actual != address or not 0 <= delta < size for actual, _, _, delta in uses)):
        raise ValueError('Unconfirmed MOVIE card BSS: ' + module)
    return dict(provider=module, section='.bss', references=[(hi, lo, delta) for _, hi, lo, delta in uses])


def movie_card_tail(text, base, size, units, targets):
    """END's final 16 text-section bytes are two existing initialized MOVIE objects."""
    tail = text.data[size:]
    expr = {off: (kind, value) for off, kind, value in text.patches}
    if (base != 0x80141960 or size != 112 or tail != bytes(16)
            or any(off >= size for off in expr)):
        raise ValueError('Unexpected MOVIE END tail')
    owners = section_owners(units, targets, base + size, tail, 'MOVIE')
    if not owners or [start for start, _ in owners] != [base + 112, base + 124]:
        raise ValueError('Missing MOVIE END data')
    for (start, key), hi, length in zip(owners, (36, 44), (12, 4)):
        target = (('op', 0x2c), ('const', start - base), ('secbase', text.id))
        if (units[key].size != length or expr.get(hi) != (0x52, target)
                or expr.get(hi + 4) != (0x54, target)):
            raise ValueError('Unexpected MOVIE END reference')
    return [key for _, key in owners]


def check_movie_coverage(scope, units):
    """Every initialized MOVIE byte must have an actual linked owner of the right kind."""
    start = integer(scope['load_address'])
    code, = scope['code']
    first = start + integer(code['file_offset'])
    last = first + integer(code['size'])
    end, _ = scope['storage_bounds']
    cursor = start
    for u in sorted(units, key=lambda item: item.start):
        limit = u.start + u.size
        if (u.bank != 'MOVIE' or u.storage or u.start != cursor or u.size <= 0 or u.table
                or (not (first <= u.start < limit <= last) if u.code
                    else u.start < last and limit > first)):
            raise ValueError('Invalid linked MOVIE span: ' + u.name)
        cursor = limit
    if cursor != end:
        raise ValueError('Incomplete initialized MOVIE image')


def assemble_movie_sdk(config, scopes, units, targets, folder):
    """Translate whole archive modules; only the existing MOVIE C objects supply data."""
    import verify_movie_sdk as movie

    rows = {r['module']: r for r in movie.manifest(config)}
    if not rows:
        return
    scope, = (s for s in scopes if s['id'] == 'MOVIE')
    raw = (matching.ROOT / scope['input']).read_bytes()
    if matching.sha(raw) != movie.MOVIE_SHA256:
        raise ValueError('Wrong US MOVIE bank')
    load = integer(scope['load_address'])
    objects = movie.load_objects(Path(os.environ['SF_PSYQ_LIB']))
    references = set()
    for key in {caller for caller, _ in movie.SERVICE_CALLS.values()}:
        caller = objects[tuple(key.split(':'))]
        text, = (s for s in caller.sections.values() if s.name == '.text')
        references.update(movie.call_references(key, caller, text))
    services = [('LIBCARD', name, movie.IMPORTS[symbol], {}) for name, symbol in movie.CARD_SERVICES.items()]
    for archive, module, base, bindings in [*movie.MODULES, *services]:
        obj = objects[archive, module]
        if module in movie.CARD_SERVICES:
            movie.verify_service(raw, load, obj, module, references)
        text, = (s for s in obj.sections.values() if s.name == '.text')
        row = rows[archive + ':' + module]
        size = row['size']
        tail = []
        if archive == 'LIBCARD' and module == 'END':
            tail = movie_card_tail(text, base, size, units, targets)
        elif size != len(text.data):
            raise ValueError('Unexpected MOVIE SDK extent: ' + module)
        if (matching.sha(raw[base-load:base-load+size]) != row['target_sha256']
                or any(not 0 <= p < size for p, _, _ in text.patches)):
            raise ValueError('Invalid MOVIE SDK text: ' + module)
        if module == 'LIBPRESS':
            control = bindings['.data'] + 0x144 - load
            if struct.unpack_from('<I', raw, control)[0] != 0x1f801824:
                raise ValueError('Unexpected MDEC control pointer')
        private, refs, peers = {}, {}, set(tail)
        if archive == 'LIBCARD' and module == 'INIT':
            # INIT's unused initializer follows USERFUNC in the same retail data owner.
            data, = (s.data for s in obj.sections.values() if s.name == '.data')
            if len(data) != 16 or raw.count(data) != 1 or raw.find(data) + load != 0x801429fc:
                raise ValueError('Invalid MOVIE card initializer')
            bindings = {'.data': 0x801429fc}
        for name, address in bindings.items():
            section, = (s for s in obj.sections.values() if s.name == name)
            start = address - load
            if name == '.bss':
                witness = movie_card_storage(obj, text, section, base, address, raw, load,
                                             scope['storage_bounds'], archive + ':' + module)
                peers.add(len(units))
                emit_storage(units, folder, 'MOVIE', {(address, section.bss): witness})
            else:
                expected = raw[start:start+len(section.data)]
                if archive in ('LIBMCRD', 'LIBCARD') and movie.link(
                        obj, section, {'.text': base, **bindings}, {}) != expected:
                    raise ValueError('Invalid MOVIE card data: ' + module)
                owners = section_owners(units, targets, address, expected, 'MOVIE')
                if not owners:
                    raise ValueError('Incomplete MOVIE SDK data: ' + module)
                peers.update(i for _, i in owners)
            alias = f'__sf_movie_{address:08x}'
            private[section.id] = alias, 0
            refs[alias] = address
        exports = sorted((off, name) for name, sid, off in obj.xdefs.values() if sid == text.id)
        if archive == 'LIBCARD' and module == 'PATCH':
            # The copy routine references code before the first public entry.
            if (exports[0] != (152, '_patch_card') or exports[-1] != (412, '_copy_memcard_patch')
                    or (416, 0x52, ('secbase', text.id)) not in text.patches
                    or (420, 0x54, ('secbase', text.id)) not in text.patches):
                raise ValueError('Missing MOVIE card patch prefix')
            exports.insert(0, (0, '__sf_movie_card_patch_prefix'))
        if not exports or exports[0][0] != 0:
            raise ValueError('Missing MOVIE SDK entry: ' + module)
        group = []
        first = len(units)
        peers.update(range(first, first + len(exports)))
        for (off, name), end in zip(exports, [p for p, _ in exports[1:]] + [size]):
            if not off < end <= size or off % 4:
                raise ValueError('Invalid MOVIE SDK export: ' + name)
            entry = dict(name=name, address=base + off, size=end - off, library=archive, module=module)
            group.append(Unit('MOVIE', entry, None, True, refs, peers=peers.copy()))
            targets['MOVIE', name] = raw[base-load+off:base-load+end]
            entry['target_sha256'] = matching.sha(targets['MOVIE', name])
        for i, unit in enumerate(group, first):
            result = translate(obj, text, group + [units[k] for k in tail], unit, private)
            if result is None:
                raise ValueError('Unsupported MOVIE SDK relocation: ' + unit.name)
            assemble_text(folder, i, unit, *result)
        units.extend(group)


def joint_link(config, build, units, targets, scopes, prioritize=False):
    folder = build / 'joint'
    folder.mkdir(exist_ok=True)
    split_animation_lists(units, targets, folder)
    action_masks(units, targets)
    split_callback_lists(units, targets, folder)
    split_level_names(units, targets, folder)
    split_mode_flags(units, targets, folder)
    split_title_header(units, targets, folder)
    assemble_data(units, folder)
    symbolic_assembly(units, folder)
    pool_literals(units, folder, targets)
    excluded, peers, sdk = assemble_sdk(units, folder, targets)
    add_storage(units, targets, folder, integer(config['global_pointer']), sdk, scopes)
    reassemble_memory(units, folder, config, targets)
    pool_literals(units, folder, targets, display_pass=True)
    assemble_movie_sdk(config, scopes, units, targets, folder)
    imports, report = {}, {}
    for key, unit in enumerate(units):
        if key in excluded:
            continue
        unit.peers.update(peers.get(key, set()))
        if unit.bank == 'SUBWAY' and unit.name == 'SubwayObjectiveInstructions':
            subway_objective_setter(unit, folder)
        result = set() if unit.storage else inspect(unit, folder / f'{key}.o')
        if isinstance(result, str):
            excluded[key] = result
        else:
            imports[key] = result
    bind_init_size(units, imports, scopes)
    bind_chopper_npc(units, imports, scopes, targets)
    main, traces, init, cache = [], {}, set(), []
    for bank in ['MAIN', *(s['id'] for s in scopes)]:
        own = [k for k in imports if units[k].bank == bank]
        borrowed = init_dependencies(units, own, imports, init, traces['INIT']['edges']) if init else []
        trace = traces.setdefault(bank, {}) if prioritize or bank == 'INIT' or borrowed else None
        keys, missing = link(folder, bank, {k: units[k] for k in main + borrowed + own}, imports, targets,
                             config['global_pointer'], trace=trace, borrowed=borrowed)
        if any(k in missing for k in borrowed):
            raise ValueError('Lost co-resident INIT dependency: ' + bank)
        if bank == 'MAIN':
            main = keys
        elif bank == 'TCACHE':
            cache = keys
        elif bank == 'INIT':
            init = {k for k in keys if units[k].bank == 'INIT'}
        credited = [k for k in keys if units[k].bank == bank and not units[k].storage]
        selected = [units[k] for k in credited]
        if bank == 'MOVIE' and config.get('movie_sdk'):
            scope, = (s for s in scopes if s['id'] == bank)
            check_movie_coverage(scope, selected)
        excluded.update({k: 'missing provider: ' + n for k, n in missing.items()})
        tables = [dict(name=units[k].name + '.rodata', address=units[k].table['address'],
                       size=units[k].table['size'], object=f'{k}.o', kind='table')
                  for k in keys if units[k].bank == bank and units[k].table]
        totals = dict(functions=sum(u.code for u in selected), code=sum(u.size for u in selected if u.code),
                      data=sum(u.size for u in selected if not u.code) + sum(t['size'] for t in tables))
        print(bank, totals)
        report[bank] = dict(**totals, providers=[dict(name=units[k].name, address=hex(units[k].start),
                                                    size=units[k].size, object=f'{k}.o',
                                                    kind='sdk' if units[k].row.get('library') else
                                                    'assembly' if units[k].row.get('asm_source') else
                                                    'code' if units[k].code else 'data')
                                                for k in credited] + tables,
                            storage=[dict(units[k].row, object=f'{k}.o') for k in keys
                                     if units[k].bank == bank and units[k].storage],
                            linked_alignment={u.name: u.padding for u in selected if u.padding},
                            excluded_padding={u.name + '.rodata': 4 for u in selected
                                              if u.table and u.table.get('excluded_tail')},
                            excluded={units[k].name: v for k, v in excluded.items() if units[k].bank == bank})
        linked_init = [units[k].name for k in borrowed if k in keys]
        if linked_init:
            report[bank]['init_imports'] = linked_init
        if bank == 'INIT':
            table, = (u for u in units if u.bank == 'MAIN' and u.name == 'D_801028A4' and not u.code)
            display = {}
            calls, slots = init_calls(folder, units, keys, imports, targets, config['global_pointer'],
                                      table=table, display=display)
            report[bank]['uncredited_display'] = display
            report[bank]['uncredited_dispatch_slots'] = slots
            report[bank]['uncredited_call'] = calls[0]
            report[bank]['additional_uncredited_calls'] = calls[1:]
            terrain = terrain_inputs(units, keys, imports, targets)
            proof = stream_calls(folder, units, keys + terrain, imports, targets, config['global_pointer'], cache)
            report[bank]['uncredited_streaming'] = dict(proof, terrain=[units[k].name for k in terrain])
        elif bank == 'SUBWAY':
            report[bank]['uncredited_level_load'] = subway_load(
                folder, units, keys, imports, targets, config['global_pointer'], init, cache)
        elif bank == 'MOVIE' and config.get('movie_sdk'):
            report[bank]['uncredited_calls'] = movie_calls(folder, units, keys, imports, targets, config['global_pointer'])
        elif bank == 'PARK':
            report[bank]['uncredited_footsteps'] = park_calls(folder, units, keys, imports, targets,
                                                              config['global_pointer'])
    report['INIT']['uncredited_briefings'] = briefing_links(
        folder, units, imports, targets, config['global_pointer'], report)
    queue_links(folder, units, imports, targets, config['global_pointer'], report)
    matching.write_json(folder / 'report.json', report)
    if prioritize:
        from native_priorities import rank
        matching.write_json(folder / 'priorities.json', rank(units, imports, report, traces))


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--prioritize', action='store_true', help='write hypothetical closure groups to priorities.json')
    args = parser.parse_args()
    config = matching.load_config(matching.ROOT / 'config/ps1_matching.json')
    build = matching.build_directory(config)
    inputs = inventory(config, build)
    matching.compile_slots(config, use_cache=False)
    joint_link(config, build, *inputs, prioritize=args.prioritize)
