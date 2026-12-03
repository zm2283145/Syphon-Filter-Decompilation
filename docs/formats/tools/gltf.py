"""Export Syphon Filter models to glTF 2.0 (.gltf + .bin + PNG textures). Stdlib only.

  char   HMD character -> skinned mesh with its part skeleton, plus animations
         (HAN / UPR / LWR blocks from PCHAN.HOG, a level HAN HOG, or loose files)
  model  GMD rigid object(s) (or EMD object models) -> one glTF each
  world  WLDEMD.HOG -> one glTF (one node per sector), or --obj for OBJ + MTL
  check  re-parse an exported .gltf and run sanity checks (bounds, NaN, skin, animations)

Textures need the level's VRAM: --vlf VLF.RFF [--vram VRAM.HOG] [--vram1 VRAM1.HOG]
[--common DIR | --tims HOG ...]: the HUD / effect TIM HOGs the game uploads over the VLF
pages; they carry the textures of the shared objects. SF1: the disc's COMMON folder
(INTRFACE.HOG, SPFX.HOG); SF2/SF3: the HOGs embedded in the executable, given as
SCUS_xxx.xx@0xOFFSET (`hog.py --scan` lists them). Multiplayer / mini-game characters bring
their own page: --model-tim MPLAYER/<NAME>1.HOG (AMODEL.TIM, uploaded to the page / CLUT the
HMD uses; no --vlf needed). Without any of these the export
has UVs but no images.

Usage:
  gltf.py char GABE.HMD --anims PCHAN.HOG [--only RN0.LWR,RN0.UPR] [--combine RN0.UPR+RN0.LWR]
          --vlf VLF.RFF --common COMMON -o out/GABE.gltf
  gltf.py char MODEL.HMD --anims SCUS_944.51@0xB3BF0 --vlf VLF.RFF --tims SCUS_944.51@0x15AC08
          --tims SCUS_944.51@0x180C18 -o out/model.gltf                     (SF2 example)
  gltf.py model BOMB.GMD COLT45.GMD --vlf VLF.RFF --common COMMON -o outdir
  gltf.py world WLDEMD.HOG --vlf VLF.RFF --vram VRAM.HOG --vram1 VRAM1.HOG -o out/PARK.gltf [--obj]
  gltf.py check out/GABE.gltf

Conventions (docs/formats/MODELS.md, ANIM.md, EMD.md): PS1 space is +Y down, characters face
+Z. The scene root node applies a 180-degree rotation about X ((x, y, z) -> (x, -y, -z), so
+Y is up) and --scale (default 1/115: Gabe is about 1.8 m). Joint rotations are the game's
R = Ry * Rx * Rz (angles 4096 = 360 degrees, sin/cos table at retail 0x801103F8). One
animation key per game frame, timed at --fps (default 30, an assumption). The hip height
of the root-motion prefix is put on the root joint; --root-motion also accumulates the
per-frame forward / sideways steps.
"""
import argparse
import hashlib
import json
import math
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import anim  # noqa: E402
import hog  # noqa: E402
import models  # noqa: E402
import psximg  # noqa: E402
import vram as vramtool  # noqa: E402

FLOAT, UBYTE, USHORT, UINT = 5126, 5121, 5123, 5125
NCOMP = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}
PACK = {FLOAT: 'f', UBYTE: 'B', USHORT: 'H', UINT: 'I'}


# ------------------------------------------------------------------ VRAM / textures
class Vram:
    """1024x512 halfword VRAM image."""

    def __init__(self, src=None):
        self.m = bytearray(src.m) if src else bytearray(1024 * 512 * 2)
        self.vlf_mask = src.vlf_mask if src else 0

    def blit(self, x, y, w, h, data):
        vramtool.blit(self.m, x, y, w, h, data)

    def load_vlf(self, d):
        self.vlf_mask = vramtool.load_vlf(self.m, d)

    def load_tims(self, d):
        """Upload every TIM of a HOG (image and CLUT at their own VRAM position)."""
        for nm, st, sz in hog.parse(d)[1]:
            if d[st:st + 4] != b'\x10\0\0\0':
                continue
            t = psximg.parse_tim(d[st:st + sz])
            if t['clut']:
                x, y, w, h, words = t['clut']
                self.blit(x, y, w, h, struct.pack('<%dH' % len(words), *words))
            x, y, w, h, pix = t['img']
            self.blit(x, y, w, h, pix)

    def load_logical_page(self, blocks, n):
        """Stream logical page n (TPnn.BIN of a VRAM HOG) like StreamVramPage/VramSwap:
        pages 0-5 / 16-21 land on pages 6-11 / 22-27."""
        if n in blocks:
            x, y = vramtool.page_xy(n)
            self.blit(x, y, 64, 256, blocks[n])

    def hw(self, x, y):
        o = ((y & 511) * 1024 + (x & 1023)) * 2
        return self.m[o] | self.m[o + 1] << 8

    def texture(self, tpage, clut):
        """Render the 256x256-texel window addressed by GPU tpage/CLUT halfwords -> RGBA rows."""
        px, py, depth = (tpage & 15) * 64, (tpage >> 4 & 1) * 256, tpage >> 7 & 3
        cx, cy = (clut & 63) * 16, clut >> 6 & 511
        ncol = 16 if depth == 0 else 256
        pal = [psximg.rgb555(self.hw(cx + i, cy)) for i in range(ncol)] if depth < 2 else None
        rows = []
        for j in range(256):
            out = bytearray()
            y = py + j
            for u in range(256):
                if depth == 0:
                    v = self.hw(px + (u >> 2), y) >> ((u & 3) * 4) & 15
                    out += bytes(pal[v])
                elif depth == 1:
                    v = self.hw(px + (u >> 1), y) >> ((u & 1) * 8) & 255
                    out += bytes(pal[v])
                else:
                    out += bytes(psximg.rgb555(self.hw(px + u, y)))
            rows.append(bytes(out))
        return rows


def read_spec(spec):
    """'FILE' or 'FILE@0xOFFSET' (a HOG embedded in another file, e.g. the SF2/SF3 executable;
    find the offsets with `hog.py --scan`)."""
    path, _, off = spec.partition('@')
    d = open(path, 'rb').read()
    return d[int(off, 0):] if off else d


def hog_pages(path):
    """{logical page: 32 KB} from a VRAM.HOG / VRAM1.HOG."""
    if not path:
        return {}
    d = open(path, 'rb').read()
    return {int(nm[2:4]): d[st:st + sz] for nm, st, sz in hog.parse(d)[1] if nm.startswith('TP')}


def base_vram(a):
    """VLF resident pages + ZCLUT, then the common TIMs (loaded over the VLF in game)."""
    if not (a.vlf or a.tims or a.common):
        return None
    v = Vram()
    if a.vlf:
        v.load_vlf(open(a.vlf, 'rb').read())
    tims = list(a.tims or [])
    if a.common:
        tims += [os.path.join(a.common, nm) for nm in ('INTRFACE.HOG', 'SPFX.HOG')
                 if os.path.exists(os.path.join(a.common, nm))]
    for spec in tims:
        v.load_tims(read_spec(spec))
    return v


# ------------------------------------------------------------------ glTF builder
class Gltf:
    def __init__(self, out_path):
        self.out = out_path
        os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
        self.stem = os.path.splitext(os.path.basename(out_path))[0]
        self.j = {'asset': {'version': '2.0', 'generator': 'Syphon Filter decomp docs/formats/tools/gltf.py'},
                  'scene': 0, 'scenes': [{'nodes': []}], 'nodes': [], 'meshes': [], 'accessors': [],
                  'bufferViews': [], 'buffers': []}
        self.bin = bytearray()
        self.mats = {}
        self.texhash = {}

    def _list(self, key):
        return self.j.setdefault(key, [])

    def view(self, data, target=None):
        while len(self.bin) % 4:
            self.bin.append(0)
        bv = {'buffer': 0, 'byteOffset': len(self.bin), 'byteLength': len(data)}
        if target:
            bv['target'] = target
        self.bin += data
        self.j['bufferViews'].append(bv)
        return len(self.j['bufferViews']) - 1

    def acc(self, rows, typ, ctype=FLOAT, target=None, minmax=False, normalized=False):
        n = NCOMP[typ]
        flat = [x for r in rows for x in r] if n > 1 else list(rows)
        a = {'bufferView': self.view(struct.pack('<%d%s' % (len(flat), PACK[ctype]), *flat), target),
             'componentType': ctype, 'count': len(rows), 'type': typ}
        if normalized:
            a['normalized'] = True
        if minmax and rows:
            cols = [[r[i] for r in rows] for i in range(n)] if n > 1 else [list(rows)]
            a['min'] = [min(c) for c in cols]
            a['max'] = [max(c) for c in cols]
        self.j['accessors'].append(a)
        return len(self.j['accessors']) - 1

    def node(self, nd, parent=None):
        self.j['nodes'].append(nd)
        i = len(self.j['nodes']) - 1
        if parent is None:
            self.j['scenes'][0]['nodes'].append(i)
        else:
            self.j['nodes'][parent].setdefault('children', []).append(i)
        return i

    def material(self, vr, tpage, clut, label):
        """Material for a GPU tpage/CLUT pair as seen in VRAM image vr; identical texture
        images share one PNG and one material."""
        key = (id(vr), tpage, clut)
        if key in self.mats:
            return self.mats[key]
        h = None
        if vr is not None:
            rows = vr.texture(tpage, clut)
            h = hashlib.sha1(b''.join(rows)).hexdigest()
            if h not in self.texhash:
                png = '%s_tex%03d.png' % (self.stem, len(self.texhash))
                psximg.write_png(os.path.join(os.path.dirname(os.path.abspath(self.out)), png), 256, 256, rows)
                self._list('images').append({'uri': png})
                if 'samplers' not in self.j:
                    self.j['samplers'] = [{'magFilter': 9728, 'minFilter': 9728, 'wrapS': 33071, 'wrapT': 33071}]
                self._list('textures').append({'source': len(self.j['images']) - 1, 'sampler': 0})
                self.texhash[h] = len(self.j['textures']) - 1
        mkey = ('img', h) if h else ('tp', tpage, clut)
        if mkey not in self.mats:
            m = {'name': label, 'doubleSided': True,
                 'pbrMetallicRoughness': {'metallicFactor': 0.0, 'roughnessFactor': 1.0}}
            if h:
                m['pbrMetallicRoughness']['baseColorTexture'] = {'index': self.texhash[h]}
                m['alphaMode'] = 'MASK'
                m['alphaCutoff'] = 0.5
            self._list('materials').append(m)
            self.mats[mkey] = len(self.j['materials']) - 1
        self.mats[key] = self.mats[mkey]
        return self.mats[key]

    def mesh(self, name, prims):
        """prims: {material: {'pos': [...], 'uv': [...], 'col': [...]?, 'joint': [...]?}}"""
        out = []
        for mat, p in sorted(prims.items()):
            at = {'POSITION': self.acc(p['pos'], 'VEC3', target=34962, minmax=True),
                  'TEXCOORD_0': self.acc(p['uv'], 'VEC2', target=34962)}
            if p.get('col'):
                at['COLOR_0'] = self.acc(p['col'], 'VEC4', target=34962)
            if p.get('joint') is not None:
                at['JOINTS_0'] = self.acc([(j, 0, 0, 0) for j in p['joint']], 'VEC4', UBYTE, 34962)
                at['WEIGHTS_0'] = self.acc([(1.0, 0.0, 0.0, 0.0)] * len(p['joint']), 'VEC4', target=34962)
            out.append({'attributes': at, 'material': mat, 'mode': 4})
        self.j['meshes'].append({'name': name, 'primitives': out})
        return len(self.j['meshes']) - 1

    def save(self):
        d = os.path.dirname(os.path.abspath(self.out))
        os.makedirs(d, exist_ok=True)
        binname = self.stem + '.bin'
        with open(os.path.join(d, binname), 'wb') as f:
            f.write(self.bin)
        self.j['buffers'] = [{'uri': binname, 'byteLength': len(self.bin)}]
        for k in [k for k, v in self.j.items() if v == []]:
            del self.j[k]
        with open(self.out, 'w') as f:
            json.dump(self.j, f, indent=1)


def add_tri(prims, mat, pos, uv, col=None, joint=None):
    p = prims.setdefault(mat, {'pos': [], 'uv': [], 'col': [] if col else None, 'joint': [] if joint else None})
    p['pos'].extend(pos)
    p['uv'].extend((u / 256.0, v / 256.0) for u, v in uv)
    if col:
        p['col'].extend(col)
    if joint:
        p['joint'].extend(joint)


def faces_to_prims(g, vr, faces, verts, matkey, prims=None, colors=None, joints=None):
    """faces: (idx tuple, uv tuple, ...); matkey(face) -> (tpage, clut, label). Quads use the
    PS1 strip order (0-1-2, 1-3-2)."""
    prims = {} if prims is None else prims
    for f in faces:
        idx, uv = f[0], f[1]
        tp, cl, label = matkey(f)
        mat = g.material(vr, tp, cl, label)
        tris = ((0, 1, 2), (1, 3, 2)) if len(idx) == 4 else ((0, 1, 2),)
        for t in tris:
            add_tri(prims, mat, [verts[idx[k]] for k in t], [uv[k] for k in t],
                    [colors[idx[k]] for k in t] if colors else None,
                    [joints[idx[k]] for k in t] if joints else None)
    return prims


# ------------------------------------------------------------------ rotation math
def rot_yxz(a):
    """EGS rotation from angles (x, y, z), 4096 = 360 degrees: R = Ry * Rx * Rz (sub_800D1608)."""
    x, y, z = [v * math.pi / 2048.0 for v in a]
    sx, cx, sy, cy, sz, cz = math.sin(x), math.cos(x), math.sin(y), math.cos(y), math.sin(z), math.cos(z)
    return [[cy * cz + sy * sx * sz, sy * sx * cz - cy * sz, sy * cx],
            [sz * cx, cz * cx, -sx],
            [cy * sx * sz - sy * cz, sy * sz + cy * sx * cz, cy * cx]]


def quat(m):
    """Rotation matrix -> glTF quaternion (x, y, z, w)."""
    t = m[0][0] + m[1][1] + m[2][2]
    if t > 0:
        s = math.sqrt(t + 1.0) * 2
        q = ((m[2][1] - m[1][2]) / s, (m[0][2] - m[2][0]) / s, (m[1][0] - m[0][1]) / s, 0.25 * s)
    elif m[0][0] > m[1][1] and m[0][0] > m[2][2]:
        s = math.sqrt(1.0 + m[0][0] - m[1][1] - m[2][2]) * 2
        q = (0.25 * s, (m[0][1] + m[1][0]) / s, (m[0][2] + m[2][0]) / s, (m[2][1] - m[1][2]) / s)
    elif m[1][1] > m[2][2]:
        s = math.sqrt(1.0 + m[1][1] - m[0][0] - m[2][2]) * 2
        q = ((m[0][1] + m[1][0]) / s, 0.25 * s, (m[1][2] + m[2][1]) / s, (m[0][2] - m[2][0]) / s)
    else:
        s = math.sqrt(1.0 + m[2][2] - m[0][0] - m[1][1]) * 2
        q = ((m[0][2] + m[2][0]) / s, (m[1][2] + m[2][1]) / s, 0.25 * s, (m[1][0] - m[0][1]) / s)
    n = math.sqrt(sum(c * c for c in q))
    return tuple(c / n for c in q)


def root_node(g, name, scale):
    return g.node({'name': name, 'rotation': [1.0, 0.0, 0.0, 0.0], 'scale': [scale] * 3})


# ------------------------------------------------------------------ characters (HMD + HAN/UPR/LWR)
def hmd_tex(f):
    return f[2], f[3], 'tp%02d_clut%d_%d' % (f[2] & 0x1F, (f[3] & 63) * 16, f[3] >> 6)


def pose_lowest(P, fr, tb):
    """Largest engine Y (= lowest point, +Y down) of the posed mesh with the root at 0."""
    W = {}

    def w(i):
        if i not in W:
            ang, t = fr.get(i, ((0, 0, 0), None))
            R = rot_yxz(ang)
            t = tb[i] if t is None else t
            par = P[i]['parent']
            if not 0 <= par != i:
                W[i] = (R, (0.0, 0.0, 0.0))
            else:
                pr, pt = w(par)
                W[i] = ([[sum(pr[r][k] * R[k][c] for k in range(3)) for c in range(3)] for r in range(3)],
                        tuple(sum(pr[r][k] * t[k] for k in range(3)) + pt[r] for r in range(3)))
        return W[i]
    low = -1e9
    for i, p in enumerate(P):
        R, t = w(i)
        for v in p['verts']:
            low = max(low, R[1][0] * v[0] + R[1][1] * v[1] + R[1][2] * v[2] + t[1])
    return low


def anim_tracks(blob, P, root, hip, root_motion, ground=True):
    """Decode one HAN/UPR/LWR block into per-frame engine-space joint states.
    Returns (mask, [ {part: (angles, translation or None)} per displayed frame ]).
    The 0xFC frame is never displayed (EGSDisplayHAnimate loops / stops before it).
    Root (Hips) translation: hip height from the root-motion prefix (record tag % count:
    record 0 belongs to the last frame), else - with ground - the height that puts the lowest
    vertex of the posed mesh on y = 0 (heuristic), else the bind hip height."""
    nparts = len(P)
    r = anim.decode(blob, nparts)
    frames = [f for f in r['frames'] if f['tag'] != 0xFC]
    mask = 0
    for f in frames:
        mask |= f['mask']
    tb = [(p['t'][0], -p['t'][1], p['t'][2]) for p in P]
    tr0 = {}
    for f in frames:
        if f['tag'] == 1:
            tr0.update({p: k[1] for p, k in f['keys'].items() if k[1] is not None})
    state = {}
    out = []
    cx = cz = 0
    for i, f in enumerate(frames):
        for p, (ang, tr) in f['keys'].items():
            state[p] = ang
        fr = {}
        for p in state:
            fr[p] = (state[p], tr0.get(p))
        if root in state:
            if r['root']:
                dx, y, dz, _ = r['root'][f['tag'] % len(r['root'])]
                if root_motion:
                    cx, cz = cx + dx, cz + dz
                t = (cx, -y, cz)
            elif ground:
                t = (0, -round(pose_lowest(P, fr, tb)), 0)
            else:
                t = (0, -hip, 0)
            fr[root] = (state[root], t)
        out.append(fr)
    return mask, out


def model_page(vr, spec, tpage, clut):
    """MPLAYER / MINIGAME characters: AMODEL.TIM is one full 8-bit page (stored at (512, 0) /
    CLUT (768, 480)); the game puts it where the HMD polygons point (page 15 / CLUT row 30 for
    the SF2 multiplayer models), so upload it to the model's own tpage / CLUT."""
    d = read_spec(spec)
    if hog.is_hog(d):
        d = next(d[st:st + sz] for nm, st, sz in hog.parse(d)[1] if d[st:st + 4] == b'\x10\0\0\0')
    t = psximg.parse_tim(d)
    v = Vram(vr) if vr is not None else Vram()
    x, y, w, hh, pix = t['img']
    v.blit((tpage & 15) * 64, (tpage >> 4 & 1) * 256, w, hh, pix)
    if t['clut']:
        cx, cy, cw, ch, words = t['clut']
        v.blit((clut & 63) * 16, clut >> 6, cw, ch, struct.pack('<%dH' % len(words), *words))
    return v


def export_char(path, data, a, vr):
    h = models.parse_hmd(data)
    P = h['parts']
    n = len(P)
    root = [i for i, p in enumerate(P) if p['parent'] < 0][0]
    # Bind pose = all angles zero (the vertex space): joint offsets are stored with +Y up;
    # the game negates Y when it loads the same offsets from an animation's first frame.
    tb = [(p['t'][0], -p['t'][1], p['t'][2]) for p in P]
    tb[root] = (0, 0, 0)
    jw = [None] * n

    def world(i):
        if jw[i] is None:
            p = P[i]['parent']
            pw = world(p) if 0 <= p != i else (0, 0, 0)
            jw[i] = tuple(pw[k] + tb[i][k] for k in range(3))
        return jw[i]
    verts, vjoint = [], []
    for i, p in enumerate(P):
        w = world(i)
        for v in p['verts']:
            verts.append((v[0] + w[0], v[1] + w[1], v[2] + w[2]))
            vjoint.append(i)
    hip = max(v[1] for v in verts)          # lowest point -> ground at y = 0
    tb[root] = (0, -hip, 0)
    jw = [None] * n
    verts = [(v[0], v[1] - hip, v[2]) for v in verts]
    for i in range(n):
        world(i)
    g = Gltf(a.out)
    top = root_node(g, h['name'] or os.path.basename(path), a.scale)
    jn = [None] * n

    def mk(i):
        if jn[i] is None:
            par = P[i]['parent']
            pnode = mk(par) if 0 <= par != i else top
            jn[i] = g.node({'name': P[i]['name'], 'translation': list(map(float, tb[i]))}, pnode)
        return jn[i]
    for i in range(n):
        mk(i)
    if a.model_tim:
        vr = model_page(vr, a.model_tim, h['faces'][0][2], h['faces'][0][3])
    prims = faces_to_prims(g, vr, h['faces'], verts, hmd_tex, joints=vjoint)
    mesh = g.mesh(h['name'], prims)
    ibm = [(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, -jw[i][0], -jw[i][1], -jw[i][2], 1) for i in range(n)]
    g.j['skins'] = [{'name': h['name'] + '_skeleton', 'joints': jn, 'skeleton': jn[root],
                     'inverseBindMatrices': g.acc(ibm, 'MAT4')}]
    g.node({'name': h['name'] + '_mesh', 'mesh': mesh, 'skin': 0}, top)
    anims = load_anims(a)
    jobs = [(nm, [nm]) for nm in anims if not a.only or nm in a.only]
    for c in a.combine or []:
        jobs.append((c, c.split('+')))
    for name, parts in jobs:
        tracks = []
        for nm in parts:
            if nm not in anims:
                print('  missing animation', nm)
                continue
            tracks.append(anim_tracks(anims[nm], P, root, hip, a.root_motion, not a.no_ground))
        if tracks:
            add_animation(g, name, tracks, jn, a.fps)
    g.save()
    return {'parts': n, 'verts': len(verts), 'tris': len(h['faces']), 'anims': len(jobs), 'hip': hip}


def load_anims(a):
    """{block name: bytes} from --anims (HOGs or loose HAN/UPR/LWR files)."""
    out = {}
    for f in a.anims or []:
        d = read_spec(f)
        if hog.is_hog(d):
            for nm, st, sz in hog.parse(d)[1]:
                if os.path.splitext(nm)[1].upper() in ('.HAN', '.UPR', '.LWR'):
                    out[nm] = d[st:st + sz]
        else:
            out[os.path.basename(f)] = d
    return out


def add_animation(g, name, tracks, jn, fps):
    nfr = max(len(fr) for _, fr in tracks)
    if nfr == 0:
        return
    times = g.acc([i / float(fps) for i in range(nfr)], 'SCALAR', minmax=True)
    per = {}
    for _, frames in tracks:
        for i in range(nfr):
            fr = frames[i % len(frames)]
            for p, (ang, t) in fr.items():
                per.setdefault(p, [[None] * nfr, [None] * nfr])
                per[p][0][i] = ang
                per[p][1][i] = t
    samplers, channels = [], []
    for p in sorted(per):
        rots, trs = per[p]
        last = None
        q = []
        for ang in rots:
            ang = ang if ang is not None else (0, 0, 0)
            c = quat(rot_yxz(ang))
            if last is not None and sum(x * y for x, y in zip(c, last)) < 0:
                c = tuple(-x for x in c)
            q.append(c)
            last = c
        samplers.append({'input': times, 'output': g.acc(q, 'VEC4'), 'interpolation': 'LINEAR'})
        channels.append({'sampler': len(samplers) - 1, 'target': {'node': jn[p], 'path': 'rotation'}})
        if all(t is not None for t in trs):
            samplers.append({'input': times, 'output': g.acc([tuple(map(float, t)) for t in trs], 'VEC3'),
                             'interpolation': 'LINEAR'})
            channels.append({'sampler': len(samplers) - 1, 'target': {'node': jn[p], 'path': 'translation'}})
    g._list('animations').append({'name': name, 'samplers': samplers, 'channels': channels})


# ------------------------------------------------------------------ rigid models (GMD)
def gmd_tex(f):
    return emd_tex(f)


def export_gmd(path, data, out, a, vr):
    """GMD rigid model, or an EMD object model (SF2/SF3 perm HOGs hold some, e.g. CHAIR.EMD)."""
    g = Gltf(out)
    top = root_node(g, os.path.basename(path), a.scale)
    if path.upper().endswith('.EMD'):
        vr = sector_vram(vr, {0: hog_pages(a.vram), 1: hog_pages(a.vram1)}, data)
        prims = {}
        m = {'verts': [], 'faces': []}
        for sub in models.parse_emd(data):
            verts = [v[:3] for v in sub['verts']]
            faces_to_prims(g, vr, sub['faces'], verts, emd_tex, prims, colors=[c555(v[3]) for v in sub['verts']])
            m['verts'] += verts
            m['faces'] += sub['faces']
    else:
        m = models.parse_gmd(data)
        prims = faces_to_prims(g, vr, m['faces'], m['verts'], gmd_tex)
    g.node({'name': os.path.splitext(os.path.basename(path))[0], 'mesh': g.mesh(os.path.basename(path), prims)}, top)
    g.save()
    return {'verts': len(m['verts']), 'tris': len(m['faces'])}


# ------------------------------------------------------------------ world (WLDEMD.HOG)
def emd_tex(f):
    """EMD/GMD texture byte = low byte of the GPU tpage halfword (bit 7 = 8-bit colour);
    pages 0-5 / 16-21 are remapped to 6-11 / 22-27 like the streamed VRAM pages."""
    tp = f[2]
    if (tp & 0xF) < 6:
        tp += 6
    return tp, (480 + f[3]) << 6 | 48, 'tp%02d_clut%d' % (tp & 0x1F, f[3])


def sector_vram(base, sets, emd):
    """VRAM as seen while this sector is active: the VLF image plus every page of the sector's
    page mask (+0x88) that the VLF does not hold, streamed from VRAM.HOG or VRAM1.HOG (byte 0
    high nibble) - SectorActivated / StreamVramPage / VramSwap."""
    if base is None:
        return None
    mask = struct.unpack_from('<I', emd, 0x88)[0]
    need = mask & ~base.vlf_mask
    if not need:
        return base
    v = Vram(base)
    blocks = sets.get(emd[0] >> 4, {})
    for n in range(32):
        if need >> n & 1:
            v.load_logical_page(blocks, n)
    return v


def c555(c):
    return tuple(min(1.0, ((c >> s) & 31) * 8 / 128.0) for s in (0, 5, 10)) + (1.0,)


def export_world(path, a, base):
    d = open(path, 'rb').read()
    sets = {0: hog_pages(a.vram), 1: hog_pages(a.vram1)}
    g = Gltf(a.out)
    top = root_node(g, os.path.basename(path), a.scale)
    obj = [] if a.obj else None
    stats = {'sectors': 0, 'tris': 0, 'verts': 0}
    for nm, st, sz in hog.parse(d)[1]:
        if not nm.upper().endswith('.EMD'):
            continue
        emd = d[st:st + sz]
        vr = sector_vram(base, sets, emd)
        prims = {}
        for s in models.parse_emd(emd):
            verts = [v[:3] for v in s['verts']]
            cols = [c555(v[3]) for v in s['verts']]
            faces_to_prims(g, vr, s['faces'], verts, emd_tex, prims, colors=cols)
            stats['verts'] += len(verts)
            stats['tris'] += sum(2 if len(f[0]) == 4 else 1 for f in s['faces'])
        stats['sectors'] += 1
        if obj is not None:
            obj.append((os.path.splitext(nm)[0], prims))
        else:
            g.node({'name': os.path.splitext(nm)[0], 'mesh': g.mesh(nm, prims)}, top)
    if obj is not None:
        write_obj(g, obj, a)
    else:
        g.save()
    stats['textures'] = len(g.texhash)
    stats['materials'] = len(g.j.get('materials', []))
    stats['gltf_meshes'] = len(g.j.get('meshes', []))
    return stats


def write_obj(g, groups, a):
    """OBJ + MTL (PS1 space converted to +Y up, scaled), materials point at the PNG pages."""
    base = os.path.splitext(a.out)[0]
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    mats = g.j.get('materials', [])
    with open(base + '.mtl', 'w') as f:
        for i, m in enumerate(mats):
            f.write('newmtl m%03d_%s\nKd 1 1 1\nd 1\nillum 1\n' % (i, m['name']))
            t = m['pbrMetallicRoughness'].get('baseColorTexture')
            if t:
                f.write('map_Kd %s\nmap_d %s\n' % ((g.j['images'][g.j['textures'][t['index']]['source']]['uri'],) * 2))
    s = a.scale
    with open(base + '.obj', 'w') as f:
        f.write('mtllib %s.mtl\n' % os.path.basename(base))
        nv = 0
        for name, prims in groups:
            f.write('o %s\n' % name)
            for mat, p in sorted(prims.items()):
                f.write('usemtl m%03d_%s\n' % (mat, mats[mat]['name']))
                for (x, y, z), col in zip(p['pos'], p['col'] or [None] * len(p['pos'])):
                    if col:
                        f.write('v %g %g %g %.3f %.3f %.3f\n' % (x * s, -y * s, -z * s, col[0], col[1], col[2]))
                    else:
                        f.write('v %g %g %g\n' % (x * s, -y * s, -z * s))
                for u, v in p['uv']:
                    f.write('vt %g %g\n' % (u, 1 - v))
                for k in range(0, len(p['pos']), 3):
                    f.write('f %d/%d %d/%d %d/%d\n' % tuple(x for i in range(3) for x in (nv + k + i + 1,) * 2))
                nv += len(p['pos'])


# ------------------------------------------------------------------ check
def check(path):
    """Re-parse a .gltf: accessor ranges inside the buffer, no NaN/Inf, POSITION bounds match the
    data, skin joint count, animation channel targets and key counts, images present."""
    j = json.load(open(path))
    d = os.path.dirname(os.path.abspath(path))
    buf = open(os.path.join(d, j['buffers'][0]['uri']), 'rb').read()
    assert len(buf) == j['buffers'][0]['byteLength'], 'buffer length'
    errs = []
    vals = []
    for i, a in enumerate(j['accessors']):
        bv = j['bufferViews'][a['bufferView']]
        n = NCOMP[a['type']] * a['count']
        size = struct.calcsize('<%d%s' % (n, PACK[a['componentType']]))
        if bv['byteOffset'] + size > len(buf) or size > bv['byteLength']:
            errs.append('accessor %d out of range' % i)
            vals.append([])
            continue
        v = struct.unpack_from('<%d%s' % (n, PACK[a['componentType']]), buf, bv['byteOffset'])
        if any(isinstance(x, float) and (math.isnan(x) or math.isinf(x)) for x in v):
            errs.append('accessor %d has NaN/Inf' % i)
        if 'min' in a:
            k = NCOMP[a['type']]
            cols = [v[c::k] for c in range(k)]
            if any(abs(min(c) - m) > 1e-3 for c, m in zip(cols, a['min'])):
                errs.append('accessor %d min mismatch' % i)
            if any(abs(max(c) - m) > 1e-3 for c, m in zip(cols, a['max'])):
                errs.append('accessor %d max mismatch' % i)
        vals.append(v)
    lo, hi = [1e30] * 3, [-1e30] * 3
    ntri = 0
    for m in j['meshes']:
        for p in m['primitives']:
            a = j['accessors'][p['attributes']['POSITION']]
            ntri += a['count'] // 3
            lo = [min(x, y) for x, y in zip(lo, a['min'])]
            hi = [max(x, y) for x, y in zip(hi, a['max'])]
            for k, ai in p['attributes'].items():
                if j['accessors'][ai]['count'] != a['count']:
                    errs.append('attribute %s count mismatch' % k)
            if 'JOINTS_0' in p['attributes']:
                nj = len(j['skins'][0]['joints'])
                if max(vals[p['attributes']['JOINTS_0']]) >= nj:
                    errs.append('joint index out of range')
    rep = {'meshes': len(j['meshes']), 'triangles': ntri, 'bbox': [lo, hi],
           'materials': len(j.get('materials', [])), 'images': len(j.get('images', []))}
    for im in j.get('images', []):
        if not os.path.exists(os.path.join(d, im['uri'])):
            errs.append('missing image ' + im['uri'])
    if 'skins' in j:
        s = j['skins'][0]
        rep['bones'] = len(s['joints'])
        if j['accessors'][s['inverseBindMatrices']]['count'] != len(s['joints']):
            errs.append('inverseBindMatrices count')
    if 'animations' in j:
        rep['animations'] = len(j['animations'])
        for an in j['animations']:
            for ch in an['channels']:
                sm = an['samplers'][ch['sampler']]
                if j['accessors'][sm['input']]['count'] != j['accessors'][sm['output']]['count']:
                    errs.append('animation %s key count mismatch' % an['name'])
                if ch['target']['node'] not in s['joints']:
                    errs.append('animation %s targets a non-joint' % an['name'])
    rep['errors'] = errs
    return rep



# ------------------------------------------------------------------ main
def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['char', 'model', 'world', 'check'])
    ap.add_argument('files', nargs='+')
    ap.add_argument('-o', '--out')
    ap.add_argument('--anims', action='append', help='HOG or loose HAN/UPR/LWR file (repeatable)')
    ap.add_argument('--only', type=lambda s: s.split(','), help='comma list of animation blocks to export')
    ap.add_argument('--combine', action='append', help='play blocks together, e.g. RN0.UPR+RN0.LWR')
    ap.add_argument('--root-motion', action='store_true', help='accumulate the per-frame steps of the root-motion prefix')
    ap.add_argument('--no-ground', action='store_true', help='no ground heuristic for animations without root-motion prefix')
    ap.add_argument('--fps', type=float, default=30.0)
    ap.add_argument('--scale', type=float, default=1 / 115.0)
    ap.add_argument('--vlf')
    ap.add_argument('--vram')
    ap.add_argument('--vram1')
    ap.add_argument('--common', help='SF1 COMMON folder (INTRFACE.HOG + SPFX.HOG are uploaded after the VLF)')
    ap.add_argument('--model-tim', help='MPLAYER/MINIGAME: TIM (or the character HOG) holding the model page AMODEL.TIM')
    ap.add_argument('--tims', action='append', help='TIM HOG uploaded after the VLF, FILE or FILE@0xOFFSET (repeatable)')
    ap.add_argument('--obj', action='store_true', help='world: write OBJ + MTL instead of glTF')
    a = ap.parse_args(argv)
    if a.cmd == 'check':
        bad = 0
        for f in a.files:
            r = check(f)
            bad += bool(r['errors'])
            print(f, json.dumps(r))
        return 1 if bad else 0
    base = base_vram(a)
    if a.cmd == 'char':
        f = a.files[0]
        print(f, export_char(f, open(f, 'rb').read(), a, base))
    elif a.cmd == 'model':
        outdir = a.out
        for f in a.files:
            o = os.path.join(outdir, os.path.splitext(os.path.basename(f))[0] + '.gltf')
            print(f, export_gmd(f, open(f, 'rb').read(), o, a, base))
    else:
        print(a.files[0], export_world(a.files[0], a, base))
    return 0


if __name__ == '__main__':
    sys.exit(main())
