"""Parse SF1 model formats and export Wavefront OBJ (geometry + UVs; textures are VRAM pages).

  EMD  world sector (WLDEMD.HOG)            docs/formats/EMD.md
  GMD  rigid object model (DLF perm HOG)      docs/formats/MODELS.md
  HMD  hierarchical character model (DLF)     docs/formats/MODELS.md

Usage:
  python docs/formats/tools/models.py info FILE.EMD|FILE.GMD|FILE.HMD [...]
  python docs/formats/tools/models.py obj FILE... -o OUTDIR          one OBJ per input
  python docs/formats/tools/models.py obj --hog WLDEMD.HOG -o level.obj   whole level in one OBJ
UVs are written in texel units of the referenced 8-bit page (u/256, v/256) and every face
gets a material named tpXX_clutYY so the page / CLUT row can be resolved with vram.py.
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import hog  # noqa: E402


def s10(v):
    return v - 1024 if v & 512 else v


def s12(v):
    return v - 4096 if v & 2048 else v


# ---------------------------------------------------------------- EMD
def parse_emd(d):
    """Returns list of subsectors: dict(index, bbox, verts[(x,y,z,rgb555)], faces[(idx tuple, uv tuple, tpage, clut_row, flags)])."""
    subs = []
    o = 4
    offs = []
    while True:
        v = struct.unpack_from('<I', d, o)[0]
        if v == 0xFFFFFFFF:
            break
        offs.append(v)
        o += 4
    for s in offs:
        kind, index, npolys, nverts = struct.unpack_from('<4H', d, s)
        bbox = struct.unpack_from('<6h', d, s + 8)
        voff, size = struct.unpack_from('<2I', d, s + 0x24)
        verts = [struct.unpack_from('<3hH', d, s + voff + i * 8) for i in range(nverts)]
        faces = []
        for p in range(npolys):
            w0, w1, w2, w3 = struct.unpack_from('<4I', d, s + 0x2C + p * 16)
            quad = w0 >> 31
            tpage = (w1 >> 16) & 0xFF
            clut_row = (w0 >> 22) & 0x1F
            u0, v0 = w0 & 0xFF, (w0 >> 8) & 0xFF
            i0, i1, i2 = (w1 >> 24) // 3, ((w2 >> 16) & 0xFF) // 3, (w2 >> 24) // 3
            if quad:
                i3 = (w2 & 0xFF) // 3
                fl = (w2 >> 8) & 0xFF
                du = 0x0F if fl & 0x08 else 0x1F
                dv = 0x1F if fl & 0x01 else 0x3F
                if fl & 0x02:
                    uv = ((u0 + du, v0), (u0, v0), (u0 + du, v0 + dv), (u0, v0 + dv))
                else:
                    uv = ((u0, v0), (u0 + du, v0), (u0, v0 + dv), (u0 + du, v0 + dv))
                faces.append(((i0, i1, i2, i3), uv, tpage, clut_row, w3))
            else:
                uv = ((u0, v0), (w1 & 0xFF, (w1 >> 8) & 0xFF), (w2 & 0xFF, (w2 >> 8) & 0xFF))
                faces.append(((i0, i1, i2), uv, tpage, clut_row, w3))
        subs.append({'index': index, 'kind': kind, 'bbox': bbox, 'verts': verts, 'faces': faces})
    return subs


# ---------------------------------------------------------------- GMD
def parse_gmd(d):
    flags, npolys, voff, noff = struct.unpack_from('<I3H', d, 0)
    bbox = struct.unpack_from('<6h', d, 0x0A)
    faces = []
    maxv = 0
    packed = None
    for p in range(npolys):
        w0, w1, w2, w3 = struct.unpack_from('<4I', d, 0x18 + p * 16)
        packed = bool(w2 >> 31)
        idx = (w2 & 0xFF, (w2 >> 8) & 0xFF, (w2 >> 16) & 0xFF)
        maxv = max(maxv, *idx)
        uv = ((w0 & 0xFF, (w0 >> 8) & 0xFF), (w1 & 0xFF, (w1 >> 8) & 0xFF), ((w1 >> 16) & 0xFF, w1 >> 24))
        faces.append((idx, uv, (w0 >> 16) & 0xFF, (w0 >> 24) & 0x1F, (w2 >> 24) & 0x7F))
    verts = []
    for i in range(maxv + 1):
        if packed:
            v = struct.unpack_from('<I', d, voff + i * 4)[0]
            verts.append((s10(v & 1023), s10((v >> 10) & 1023), s12(v >> 20)))
        else:
            verts.append(struct.unpack_from('<3h', d, voff + i * 8))
    return {'flags': flags, 'bbox': bbox, 'verts': verts, 'faces': faces, 'packed': packed}


# ---------------------------------------------------------------- HMD
def parse_hmd(d):
    flags, nparts, polywords = struct.unpack_from('<3I', d, 0)
    bbox_off = struct.unpack_from('<I', d, 0x14)[0]
    name = d[0x1C:0x24].split(b'\0')[0].decode('latin1')
    stride = 8 if flags & 1 else 12
    o = 0x24 + polywords * 4
    parts = []
    for i in range(nparts):
        size, _, triplets, _ = struct.unpack_from('<4I', d, o)
        m = struct.unpack_from('<9h', d, o + 0x10)
        t = struct.unpack_from('<3h', d, o + 0x22)
        pname = d[o + 0x28:o + 0x34].split(b'\0')[0].decode('latin1')
        nv, nn = struct.unpack_from('<2H', d, o + 0x34)
        parent = struct.unpack_from('<h', d, o + 0x38)[0]
        verts = [struct.unpack_from('<3h', d, o + 0x44 + k * 8) for k in range(nv)]
        # file stores the matrix transposed (EGSAnimHMDLink): R[r][c] = m[c*3+r]
        R = [[m[c * 3 + r] / 4096.0 for c in range(3)] for r in range(3)]
        parts.append({'name': pname, 'parent': parent, 'R': R, 't': t, 'verts': verts, 'triplets': triplets})
        o += size
    faces = []
    for p in range(0, polywords * 4, 16):
        u0, v0, clut, u1, v1, tpage, u2, v2, a, b, c = struct.unpack_from('<BBHBBHBBHHH', d, 0x24 + p)
        faces.append(((a // stride, b // stride, c // stride), ((u0, v0), (u1, v1), (u2, v2)), tpage, clut))
    return {'name': name, 'flags': flags, 'parts': parts, 'faces': faces, 'bbox_off': bbox_off}


def hmd_world_verts(h):
    """Rest-pose positions. Verified visually on GABE/LEADMAN/TERRO: part vertices are local to
    the part's joint, and the joint offsets 't' are stored with Y and Z negated relative to the
    vertex space, accumulated up the parent chain. The per-part 3x3 matrices are NOT applied
    (applying them breaks the rest pose; they are presumably the animation reference frame)."""
    cache = {}

    def joint(i):
        if i in cache:
            return cache[i]
        p = h['parts'][i]
        t = (p['t'][0], -p['t'][1], -p['t'][2])
        if 0 <= p['parent'] != i:
            pt = joint(p['parent'])
            t = (t[0] + pt[0], t[1] + pt[1], t[2] + pt[2])
        cache[i] = t
        return t
    out = []
    for i, p in enumerate(h['parts']):
        t = joint(i)
        for v in p['verts']:
            out.append((v[0] + t[0], v[1] + t[1], v[2] + t[2]))
    return out

# ---------------------------------------------------------------- OBJ
class Obj:
    def __init__(self):
        self.v, self.vt, self.f = [], [], []

    def add(self, verts, faces, group, matfn):
        base = len(self.v)
        self.v.extend(verts)
        self.f.append('g %s' % group)
        cur = None
        for idx, uv, *rest in faces:
            mat = matfn(*rest)
            if mat != cur:
                self.f.append('usemtl %s' % mat)
                cur = mat
            t0 = len(self.vt)
            self.vt.extend(uv)
            if len(idx) == 4:  # PS1 quad order 0,1,2,3 = strip -> triangles 0-1-2, 1-3-2
                tris = ((0, 1, 2), (1, 3, 2))
            else:
                tris = ((0, 1, 2),)
            for tr in tris:
                self.f.append('f ' + ' '.join('%d/%d' % (base + idx[k] + 1, t0 + k + 1) for k in tr))

    def write(self, path):
        with open(path, 'w') as fo:
            for x, y, z in self.v:
                fo.write('v %g %g %g\n' % (x, -y, -z))  # PS1 is y-down
            for u, v in self.vt:
                fo.write('vt %g %g\n' % (u / 256.0, 1 - v / 256.0))
            fo.write('\n'.join(self.f) + '\n')


def emd_mat(tpage, clut_row, w3):
    return 'tp%02d_clut%02d' % (tpage & 0x1F, clut_row)


def load(path):
    return open(path, 'rb').read()


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['info', 'obj'])
    ap.add_argument('files', nargs='*')
    ap.add_argument('--hog')
    ap.add_argument('-o', '--out')
    a = ap.parse_args(argv)
    items = [(os.path.basename(f), load(f)) for f in a.files]
    if a.hog:
        d = load(a.hog)
        items += [(nm, d[s:s + z]) for nm, s, z in hog.parse(d)[1]]
    whole = Obj() if (a.hog and a.cmd == 'obj') else None
    for nm, d in items:
        ext = os.path.splitext(nm)[1].upper()
        obj = whole or Obj()
        if ext == '.EMD':
            subs = parse_emd(d)
            if a.cmd == 'info':
                print(f'{nm}: {len(subs)} subsectors, {sum(len(s["verts"]) for s in subs)} verts, {sum(len(s["faces"]) for s in subs)} faces')
            for s in subs:
                obj.add([v[:3] for v in s['verts']], s['faces'], '%s_%d' % (nm[:-4], s['index']), emd_mat)
        elif ext == '.GMD':
            g = parse_gmd(d)
            if a.cmd == 'info':
                print(f'{nm}: {len(g["verts"])} verts ({"packed" if g["packed"] else "svector"}), {len(g["faces"])} tris, bbox {g["bbox"]}')
            obj.add(g['verts'], g['faces'], nm[:-4], lambda tp, cr, fl: 'tp%02d_clut%02d' % (tp & 0x1F, cr))
        elif ext == '.HMD':
            h = parse_hmd(d)
            if a.cmd == 'info':
                print(f'{nm}: "{h["name"]}" flags {h["flags"]:#x} {len(h["parts"])} parts, {len(h["faces"])} tris')
                for i, p in enumerate(h['parts']):
                    print(f'   {i:2d} {p["name"]:12s} parent {p["parent"]:3d} verts {len(p["verts"]):3d} t={p["t"]}')
            obj.add(hmd_world_verts(h), h['faces'], nm[:-4],
                    lambda tp, cl: 'tp%02d_clut%02d' % (tp & 0x1F, (cl >> 6) - 480))
        else:
            continue
        if a.cmd == 'obj' and not whole:
            os.makedirs(a.out, exist_ok=True)
            obj.write(os.path.join(a.out, os.path.splitext(nm)[0] + '.obj'))
    if whole:
        os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
        whole.write(a.out)


if __name__ == '__main__':
    main()



