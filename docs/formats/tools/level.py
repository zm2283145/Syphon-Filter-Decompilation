"""Dump Syphon Filter level tables (<LEVEL>.BIN world bin, <LEVEL>.DAT levdata) and the
common table files (SF2/SF3 DISK*.INF, GLOBAL.DAT) to JSON - see docs/formats/LEVEL.md and
docs/formats/MISC.md.

Works for SF1, SF2 and SF3 (the layout variant is detected from the data):
  BIN  header, model-info records, the 0x4C-byte game-object records (with their paths),
       per-sector activation lists, NPC generators, hotbox bitfield (SF2/SF3).
  DAT  fixed levdata header, sector-visibility rows, and (SF2/SF3) the typed section
       stream parsed exactly like INIT.OVL iLevelLoadStringDatFile / iLoadCommonDatFile:
       briefing, objectives, sub-objectives, parameters, use / lock / object / NPC strings,
       texture animations, sound tables, IR model, movies, string tables, weapon table.
  INF  DISK1.INF / DISK2.INF / GLOBAL.DAT: the same section stream from offset 0.

Usage:
  python docs/formats/tools/level.py LEVEL.BIN [LEVEL.DAT] [-o out.json]
  python docs/formats/tools/level.py LEVEL.DAT            (DAT only)
  python docs/formats/tools/level.py DISK1.INF            (common table file)
  python docs/formats/tools/level.py --check FILE...      parse, report bytes left over
Output goes to stdout unless -o is given. Stdlib only.
"""
import argparse
import json
import os
import struct
import sys


def u8(d, o): return d[o]
def s16(d, o): return struct.unpack_from('<h', d, o)[0]
def u16(d, o): return struct.unpack_from('<H', d, o)[0]
def s32(d, o): return struct.unpack_from('<i', d, o)[0]
def u32(d, o): return struct.unpack_from('<I', d, o)[0]


def cstr(d, o):
    e = d.index(b'\0', o)
    return d[o:e].decode('latin1')


# --------------------------------------------------------------------------- BIN

def bin_layout(d):
    """'sf1' (0x2C-byte header) or 'sf2' (0x30-byte header + hotbox bitfield, SF2/SF3)."""
    w = struct.unpack_from('<12I', d, 0)
    if w[4] + w[3] * 0x14 == w[5] and w[4] < len(d):
        return 'sf1'
    if w[7] + w[3] * 0x14 == w[8] and w[7] < len(d):
        return 'sf2'
    raise ValueError('not a world BIN')


def parse_path(d, off):
    """Object path at a record's +0x2C.  Two shapes exist:
    points path  {u32 count; u32 0 (runtime point pointer); count x (s16 x,y,z; u16 0xCACA)}
                 read by PathGetNumPoints / PathGetPoint (moving props, cameras)
    node graph   12-byte nodes {s16 x,y,z; u8 b6, b7 (node flags, mostly 0); u8 link[3]
                 (0xFF = none); u8 0xCA}
                 read by npcMovementGobjSetPathEndPoints (node index * 12); links are
                 neighbour node indices, so the graph is walked from node 0."""
    n = u32(d, off)
    if 0 < n < 512 and u32(d, off + 4) == 0 and u16(d, off + 14) == 0xCACA:
        pts = [[s16(d, off + 8 + 8 * i), s16(d, off + 10 + 8 * i), s16(d, off + 12 + 8 * i)]
               for i in range(n)]
        return {'kind': 'points', 'points': pts}
    nodes = {}
    todo = [0]
    while todo and len(nodes) < 256:
        i = todo.pop()
        if i in nodes:
            continue
        o = off + 12 * i
        if o + 12 > len(d):
            break
        links = [x for x in d[o + 8:o + 11] if x != 0xFF]
        nodes[i] = {'pos': [s16(d, o), s16(d, o + 2), s16(d, o + 4)], 'links': links}
        if d[o + 6] or d[o + 7]:
            nodes[i]['b6'], nodes[i]['b7'] = d[o + 6], d[o + 7]
        todo.extend(links)
    return {'kind': 'nodes', 'nodes': [dict(index=i, **nodes[i]) for i in sorted(nodes)]}


def parse_bin(d):
    lay = bin_layout(d)
    w = struct.unpack_from('<12I', d, 0)
    h = {'layout': lay, 'version': '0x%08x' % w[0], 'num_sectors': w[1],
         'num_objects': w[2], 'num_model_infos': w[3]}
    if lay == 'sf1':
        mi_off, go_off, act_off = w[4], w[5], w[6]
        h['player_object'] = w[7]
        ngen, gen_off, genact_off = w[8], w[9], w[10]
        nhot, path_area = 0, 0x2C
    else:
        ngen, nhot = w[4], w[5]
        h['player_object'] = w[6]
        mi_off, go_off, act_off, gen_off, genact_off = w[7], w[8], w[9], w[10], w[11]
        path_area = 0x30 + (nhot + 31) // 32 * 4
        h['hotbox_count'] = nhot
        h['hotbox_on_bits'] = d[0x30:path_area].hex()
    h['num_generators'] = ngen
    h['offsets'] = {'model_info': mi_off, 'objects': go_off, 'object_activation': act_off,
                    'generators': gen_off if ngen else 0, 'generator_activation': genact_off,
                    'path_area': path_area}
    out = {'header': h}
    mis = []
    for i in range(w[3]):
        o = mi_off + 0x14 * i
        cls, fl, n1, r1, n2, r2 = struct.unpack_from('<HHIIII', d, o)
        mis.append({'index': i, 'class': cls, 'flags': fl,
                    'model': cstr(d, n1) if n1 else '', 'model2': cstr(d, n2) if n2 else ''})
    out['model_info'] = mis
    objs, paths = [], {}
    for i in range(w[2]):
        o = go_off + 0x4C * i
        r = d[o:o + 0x4C]
        mi = u32(r, 0)
        m = list(struct.unpack_from('<9h', r, 4))
        pth = u32(r, 0x2C)
        ob = {'index': i, 'model_info': mi,
              'class': mis[mi]['class'] if mi < len(mis) else None,
              'model': mis[mi]['model'] if mi < len(mis) else None,
              'matrix': [m[0:3], m[3:6], m[6:9]],
              'pos': list(struct.unpack_from('<3i', r, 0x18)),
              'flags': '0x%08x' % u32(r, 0x24),
              'path_speed': s16(r, 0x28),
              'path': pth,
              'ref_id': s32(r, 0x30),
              'params': r[0x38:0x4C].hex(),
              'hp': u16(r, 0x3E), 'max_hp': u16(r, 0x40),
              'subtype': s16(r, 0x4A)}
        if lay == 'sf1':
            del ob['subtype']          # SF1: +0x48 u16 0, +0x4A 0xCACA pad
        if u16(r, 0x2A):
            ob['raw_2a'] = u16(r, 0x2A)
        if pth and pth not in paths:
            try:
                paths[pth] = parse_path(d, pth)
            except Exception as e:  # pragma: no cover - defensive
                paths[pth] = {'error': str(e)}
        objs.append(ob)
    out['objects'] = objs
    out['paths'] = {str(k): v for k, v in sorted(paths.items())}

    def sector_lists(off):
        res = []
        for s in range(w[1]):
            c, lo = struct.unpack_from('<2I', d, off + 8 * s)
            res.append([u32(d, lo + 4 * k) for k in range(c)] if c else [])
        return res
    out['object_activation'] = sector_lists(act_off)
    out['generator_activation'] = sector_lists(genact_off)
    gens = []
    for g in range(ngen):
        o = gen_off + 0x10 * g
        cnt, ncls = d[o + 4], d[o + 5]
        lp, cp = u32(d, o + 8), u32(d, o + 12)
        gens.append({'index': g, 'head': d[o:o + 4].hex(), 'extra': d[o + 6:o + 8].hex(),
                     'spawn_offsets': [u32(d, lp + 4 * k) for k in range(cnt)],
                     'model_infos': list(d[cp:cp + ncls])})
    out['generators'] = gens
    for g in gens:
        for so in g['spawn_offsets']:
            if so and str(so) not in out['paths']:
                out['paths'][str(so)] = parse_path(d, so)
    out['paths'] = dict(sorted(out['paths'].items(), key=lambda kv: int(kv[0])))
    return out


# --------------------------------------------------------------------------- DAT sections

class Cur:
    """The engine's reader: {s16 count; u8 *p; u8 is_level_file} (iLevelDatGetShort/Long)."""

    def __init__(self, d, p):
        self.d, self.p = d, p

    def skipfe(self):
        while self.d[self.p] == 0xFE:
            self.p += 1

    def b(self):
        v = self.d[self.p]
        self.p += 1
        return v

    def h(self):
        v = s16(self.d, self.p)
        self.p += 2
        return v

    def w(self):
        v = u32(self.d, self.p)
        self.p += 4
        return v

    def s(self):
        e = self.d.index(b'\0', self.p)
        v = self.d[self.p:e].decode('latin1')
        self.p = e + 1
        return v


def _weapon(c):
    # iCmnFileWeaponTable: fills the 0x24-byte weapon record (name ptr +0x00, desc count +0x08,
    # desc start +0x0A, packed parameters +0x0C..+0x23); field names follow the record offset.
    e = {'id': c.h(), 'desc_start': c.h()}
    e['b0c'], e['b0d'], e['b0e'] = c.b(), c.b(), c.b()
    e['w0c_bits24_26'] = c.b()
    e['w10_bit6'] = c.b()
    e['w10_bits8_13'] = c.b()
    e['b12'], e['b13'] = c.b(), c.b()
    e['h14_x32'] = c.h()
    e['h16'] = c.h()
    e['w18_bits0_5'] = c.w()
    e['w18_bits6_15'] = c.w()
    e['w18_bits16_25'] = c.w()
    e['w18_bits26_30'] = c.w()
    e['w10_bits0_2'] = c.b()
    e['w10_bits3_5'] = c.b()
    e['w0c_bits27_29'] = c.b()
    e['b1c'], e['b1d'], e['b1e'], e['b1f'] = c.b(), c.b(), c.b(), c.b()
    e['w20'] = c.b() | c.b() << 8 | c.b() << 16
    e['prev'], e['next'] = c.b(), c.b()          # WeaponSetPreviousNextIDs(i, prev, next)
    e['name'] = c.s()
    n = c.b()
    if (e['desc_start'] & 0xFFFF) != 0xFFFF:
        e['desc'] = [c.s() for _ in range(n)]
    else:
        e['desc_skipped'] = c.s()
    return e


def _texanim(c):
    e = {'a': c.h(), 'b': c.h(), 'c': c.b(), 'd': c.b()}
    n = c.h()
    pairs = [[c.h(), c.h()] for _ in range(16)]
    bs = [c.b() for _ in range(16)]
    e['frames'] = [{'xy': pairs[i], 'v': bs[i]} for i in range(min(n, 16))]
    return e


# type -> (prototype handler name, entry reader); readers run after the 0xFE skip
SECTIONS = {
    1: ('iLevFileTextures', _texanim),
    2: ('iLevFileBriefing', lambda c: {'location': c.s(), 'title': c.s(), 'time': c.s(),
                                       'pages': [c.s() for _ in range(c.b())]}),
    3: ('iLevFileObjectives', lambda c: {'index': c.b(), 'active': c.b(), 'b2': c.b(), 'b3': c.b(),
                                         'b4': c.b(), 'b5': c.b(), 'object': c.h(), 'h8': c.h(),
                                         'text': c.s()}),
    4: ('iLevFileSubobjectives', lambda c: {'objective': c.b(), 'b1': c.b(), 'b2': c.b(),
                                            'strings': [c.s() for _ in range(5)]}),
    5: ('iLevFileParameters', lambda c: {'index': c.b(), 'active': c.b(), 'object': c.h(),
                                         'h4': c.h(), 'b6': c.b(), 'text': c.s()}),
    6: ('iLevFileUseStrings', lambda c: {'use_kind': c.h(), 'object_class': c.h(), 'subtype': c.h(),
                                         'use': c.s(), 'action': c.s()}),
    7: ('iLevFileLockStrings', lambda c: {'object_class': c.h(), 'subtype': c.h(), 'text': c.s()}),
    8: ('iLevFileNpcStrings', lambda c: {'object_class': c.h(), 'subtype': c.h(), 'kind': c.b(),
                                         'text': c.s()}),
    9: ('iLevFileFootSounds', lambda c: {'sound': c.h(), 'surface': c.b()}),
    10: ('iLevFileInitSounds', lambda c: {'sound': c.h(), 'b2': c.b(), 'b3': c.b()}),
    11: ('iLevFileSOLMSounds', lambda c: {'sound': c.h(), 'b2': c.b(), 'b3': c.b()}),
    12: ('iLevFileEOLMSounds', lambda c: {'sound': c.h(), 'b2': c.b()}),
    13: ('iLevFileIRModel', lambda c: {'model': c.s()}),
    14: ('iCmnFileStringTable', lambda c: {'id': c.h(), 'text': c.s()}),
    15: ('iCmnFileWeaponTable', _weapon),
    16: ('iCmnFileLevelBitfields', None),
    17: ('iLevFileAmbientObjectSounds', lambda c: {'object_class': c.h(), 'sound': c.h(),
                                                  'b4': c.b(), 'b5': c.b()}),
    18: ('iLevFileObjectStrings', lambda c: {'object_class': c.h(), 'subtype': c.h(), 'text': c.s()}),
    19: ('iLevFileMovies', lambda c: {'id': c.h(), 'name': c.s()}),
    20: ('iCmnFileItemStringTable', lambda c: {'id': c.h(), 'name': c.s(), 'taken': c.s(),
                                              'ammo_taken': c.s(), 'ammo_max': c.s()}),
    21: ('iLevFileUseObjectSounds', lambda c: {'object_class': c.h(), 'h2': c.h(), 'sound': c.h(),
                                              'b6': c.b(), 'b7': c.b()}),
    22: ('iLevFileMovieData', lambda c: {'movie': c.b(), 'b1': c.b(), 'b2': c.b()}),
}


def parse_sections(d, p):
    c = Cur(d, p)
    nsec = c.h()
    out = []
    for _ in range(nsec):
        c.skipfe()
        start = c.p
        typ, cnt = c.h(), c.h()
        name, rd = SECTIONS.get(typ, ('unknown', None))
        sec = {'type': typ, 'handler': name, 'count': cnt, 'offset': start}
        if typ == 16:
            sec['entries'] = [{'bits0': '0x%08x' % c.w(), 'bits1': '0x%08x' % c.w()}]
        elif typ == 13 and cnt != 1:
            sec['entries'] = []
        elif rd is None:
            raise ValueError('unknown section type %d at 0x%x' % (typ, start))
        else:
            ents = []
            for _ in range(cnt):
                c.skipfe()
                ents.append(rd(c))
            sec['entries'] = ents
        out.append(sec)
    return out, c.p


def dat_layout(d):
    # SF1: 0x800 levdata, 15-byte visibility rows, no section stream.
    # SF2/SF3: 16-byte rows; stream at align4(0x90 + 16*n) + 0x40.
    n = u32(d, 0x88)
    if 0 < n < 256:
        p = (0x90 + 16 * n) // 4 * 4 + 0x40
        if p + 2 < len(d) and 0 < s16(d, p) < 32 and d[p + 2] == 0xFE:
            return 'sf2'
    return 'sf1'


def parse_dat(d):
    lay = dat_layout(d)
    n = u32(d, 0x88)
    rowlen = 15 if lay == 'sf1' else 16
    hdr = {'layout': lay,
           'b00': d[0], 'fog_param': d[1], 'fog_distance': s16(d, 2),
           'player_anim_sets': list(d[8:11]), 'terrain_mode': d[0x0B],
           'raw_00_4c': d[0:0x4C].hex(),
           'target_h4c': s16(d, 0x4C), 'collide_x': s16(d, 0x4E), 'collide_z': s16(d, 0x50),
           'npc_activation_h52': s16(d, 0x52), 'scrim_h54': s16(d, 0x54),
           'raw_56_88': d[0x56:0x88].hex(),
           'num_sectors': n, 'h8c': u32(d, 0x8C)}
    rows = []
    for s in range(n):
        r = d[0x90 + rowlen * s:0x90 + rowlen * (s + 1)]
        lst, near = [], True
        far = []
        for x in r:
            if x == 0xFF:
                break
            if x == 0xFE:
                near = False
                continue
            (lst if near else far).append(x)
        rows.append({'near': lst, 'far': far} if far else {'near': lst})
    out = {'header': hdr, 'sector_visibility': rows}
    if lay == 'sf2':
        b2 = (0x90 + 16 * n) // 4 * 4
        out['levdata2'] = d[b2:b2 + 0x40].hex()
        secs, end = parse_sections(d, b2 + 0x40)
        out['sections'] = secs
        out['stream_end'] = end
        out['tail_ok'] = all(x in (0xCD, 0, 0xFE) for x in d[end:])
    return out


def parse_inf(d):
    secs, end = parse_sections(d, 0)
    return {'sections': secs, 'stream_end': end, 'size': len(d)}


def detect(d, name):
    up = name.upper()
    if up.endswith('.INF') or up.endswith('GLOBAL.DAT'):
        return 'inf'
    if up.endswith('.DAT'):
        return 'dat'
    try:
        bin_layout(d)
        return 'bin'
    except Exception:
        return 'dat'


def dump(path):
    d = open(path, 'rb').read()
    k = detect(d, path)
    if k == 'bin':
        return {'file': os.path.basename(path), 'bin': parse_bin(d)}
    if k == 'inf':
        return {'file': os.path.basename(path), 'inf': parse_inf(d)}
    return {'file': os.path.basename(path), 'dat': parse_dat(d)}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    ap.add_argument('-o', '--out')
    ap.add_argument('--check', action='store_true', help='only parse and summarise')
    a = ap.parse_args(argv)
    res = []
    for f in a.files:
        try:
            r = dump(f)
        except Exception as e:
            print('%s: ERROR %s' % (f, e), file=sys.stderr)
            if not a.check:
                raise
            continue
        if a.check:
            if 'bin' in r:
                b = r['bin']
                print('%s: BIN %s objects=%d models=%d paths=%d generators=%d' % (
                    f, b['header']['layout'], len(b['objects']), len(b['model_info']),
                    len(b['paths']), len(b['generators'])))
            elif 'dat' in r:
                dd = r['dat']
                extra = ''
                if 'sections' in dd:
                    extra = ' sections=%s end=0x%x tail_ok=%s' % (
                        ','.join('%d:%d' % (s['type'], s['count']) for s in dd['sections']),
                        dd['stream_end'], dd['tail_ok'])
                print('%s: DAT %s sectors=%d%s' % (f, dd['header']['layout'], dd['header']['num_sectors'], extra))
            else:
                ii = r['inf']
                print('%s: INF sections=%s end=0x%x size=0x%x' % (
                    f, ','.join('%d:%d' % (s['type'], s['count']) for s in ii['sections']),
                    ii['stream_end'], ii['size']))
        res.append(r)
    if a.check:
        return
    js = json.dumps(res[0] if len(res) == 1 else res, indent=1)
    if a.out:
        open(a.out, 'w', encoding='utf-8').write(js)
    else:
        sys.stdout.write(js + '\n')


if __name__ == '__main__':
    main()
