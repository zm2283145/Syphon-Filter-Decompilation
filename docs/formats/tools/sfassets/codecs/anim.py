"""HAN / UPR / LWR character animations <-> JSON (+ glTF import) (docs/formats/ANIM.md).

decode writes '<name>.anim.json' - the sidecar is itself the editable form:
  root_motion : list of [dx, hip_y, dz, pad] records (index = frame tag mod count, so record 0
                belongs to the LAST displayed frame), or null when the block has no 0xEA prefix
  frames      : [{tag, b0, mask, keys: [[part, [ax, ay, az], enc, [tx, ty, tz] | null], ...]}, ...]
                angles are ABSOLUTE (4096 = 360 deg, R = Ry*Rx*Rz); enc is the stored key form
                ('d5', 'd7', 'd10' delta or 'abs'); translations are the stored s8 values
                (file convention +Y up). The last frame has tag 252 (0xFC, never displayed;
                only its 4-byte header is stored - the engine stops there).
Editing: change angles freely - the encoder recomputes deltas from the previous frame and
widens 'enc' when a delta no longer fits (d5 +-15, d7 +-63, d10 +-511, else abs). Add or remove
frames; with "renumber": true the tags are rewritten 1..n (+0xFC) and the root-motion record
count must equal the number of displayed frames (record list rotated as the game reads it).
glTF import: put the glTF path in "gltf" (+ "gltf_anim" name, "gltf_nodes" {part: node index})
- see from_gltf(); rotations are converted back to Ry*Rx*Rz angles, unchanged keys keep their
exact original values.
"""
import json
import math
import os
import struct

from . import write_sidecar, read_sidecar, side_path, generic_roundtrip

KIND = 'anim'
NPARTS = 16
ENC_RANGE = {'d5': 15, 'd7': 63, 'd10': 511}


def match(name, data, game):
    if isinstance(data, dict):
        return False
    u = name.upper()
    return u.endswith(('.HAN', '.UPR', '.LWR')) and len(data) >= 4


def sx(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


def parse(d):
    pos = 0
    root = None
    pre = None
    if d[0] == 0xEA:
        start = d[1] | d[2] << 8
        root = []
        o = 4
        while o + 4 <= start and not (d[o] == 0xEF and d[o + 1] == 0xEF):
            root.append([sx(d[o], 8), d[o + 1], sx(d[o + 2], 8), d[o + 3]])
            o += 4
        pre = {'b3': d[3], 'gap': d[o + 4:start].hex(), 'start2': (d[o + 2] << 8 | d[o + 3]) - start}
        pos = start
    frames = []
    rot = [[0, 0, 0] for _ in range(NPARTS)]
    while pos + 4 <= len(d):
        b0, tag = d[pos], d[pos + 1]
        if b0 & 0xF0 != 0xF0:
            break
        mask = d[pos + 2] << 8 | d[pos + 3]
        pos += 4
        keys = []
        if tag == 0xFC:                 # end marker: the engine never reads its keys
            frames.append({'tag': tag, 'b0': b0, 'mask': mask, 'keys': []})
            break
        for p in range(NPARTS):
            if not (mask >> p) & 1:
                continue
            c = d[pos]
            if not c & 0x80:
                b1 = d[pos + 1]
                dl, enc, n = (sx(c >> 2, 5), sx((c & 3) << 3 | b1 >> 5, 5), sx(b1, 5)), 'd5', 2
            elif c & 0x40:
                v = c << 24 | d[pos + 1] << 16 | d[pos + 2] << 8 | d[pos + 3]
                dl, enc, n = (sx(v >> 20, 10), sx(v >> 10, 10), sx(v, 10)), 'd10', 4
            elif not c & 0x20:
                v = c << 16 | d[pos + 1] << 8 | d[pos + 2]
                dl, enc, n = (sx(v >> 14, 7), sx(v >> 7, 7), sx(v, 7)), 'd7', 3
            else:
                dl, enc, n = (sx((c & 0x1F) << 8 | d[pos + 1], 13), sx(d[pos + 2] << 8 | d[pos + 3], 16),
                              sx(d[pos + 4] << 8 | d[pos + 5], 16)), 'abs', 6
            pos += n
            rot[p] = list(dl) if enc == 'abs' else [rot[p][i] + dl[i] for i in range(3)]
            tr = None
            if tag == 1 or p == 0:
                tr = [sx(d[pos], 8), sx(d[pos + 1], 8), sx(d[pos + 2], 8)]
                pos += 3
            keys.append([p, list(rot[p]), enc, tr])
        frames.append({'tag': tag, 'b0': b0, 'mask': mask, 'keys': keys})
        if tag == 0xFC:
            break
    return {'root_motion': root, 'prefix': pre, 'frames': frames, 'end': pos}


def _fits(enc, dl):
    r = ENC_RANGE.get(enc)
    return r is not None and all(-r - 1 <= v <= r for v in dl)


def _norm13(a):
    a = ((a + 4096) % 8192) - 4096          # 13-bit field: -4096..4095 (same angle mod 4096)
    return a


def build(m):
    out = bytearray()
    frames = m['frames']
    if m.get('renumber'):
        disp = [f for f in frames if f['tag'] != 0xFC]
        for i, f in enumerate(disp):
            f['tag'] = i + 1
    rm = m.get('root_motion')
    if rm is not None:
        pre = m.get('prefix') or {'b3': 0, 'gap': '', 'start2': 0}
        gap = bytes.fromhex(pre['gap'])
        start = 4 + 4 * len(rm) + 4 + len(gap)
        out += bytes([0xEA, start & 255, start >> 8, pre['b3']])
        for dx, y, dz, pad in rm:
            out += bytes([dx & 255, y & 255, dz & 255, pad & 255])
        s2 = start + pre['start2']
        out += bytes([0xEF, 0xEF, s2 >> 8 & 255, s2 & 255]) + gap
    prev = {}
    for f in frames:
        tag = f['tag']
        mask = 0
        for k in f['keys']:
            mask |= 1 << k[0]
        if tag == 0xFC:
            mask = f.get('mask', 0)
        elif f.get('mask') not in (None, mask):
            raise ValueError('frame tag %d: mask 0x%04x does not match its keys' % (tag, f['mask']))
        out += bytes([f.get('b0', 0xFA), tag, mask >> 8, mask & 255])
        for p, ang, enc, tr in sorted(f['keys'], key=lambda k: k[0]):
            ang = [int(v) for v in ang]
            pv = prev.get(p)
            dl = [ang[i] - pv[i] for i in range(3)] if pv is not None else None
            if enc != 'abs' and (dl is None or not _fits(enc, dl)):
                enc = next((e for e in ('d5', 'd7', 'd10') if dl is not None and _fits(e, dl)), 'abs')
            if enc == 'abs':
                x = _norm13(ang[0])
                y, z = [((v + 32768) % 65536) - 32768 for v in ang[1:]]
                ang = [x, y, z]
                out += bytes([0xA0 | (x >> 8 & 0x1F), x & 255, y >> 8 & 255, y & 255, z >> 8 & 255, z & 255])
            elif enc == 'd5':
                a, b, c = [v & 31 for v in dl]
                out += bytes([a << 2 | b >> 3, (b & 7) << 5 | c])
            elif enc == 'd7':
                v = 0x800000 | (dl[0] & 127) << 14 | (dl[1] & 127) << 7 | (dl[2] & 127)
                out += v.to_bytes(3, 'big')
            else:
                v = 0xC0000000 | (dl[0] & 1023) << 20 | (dl[1] & 1023) << 10 | (dl[2] & 1023)
                out += v.to_bytes(4, 'big')
            prev[p] = ang
            if tag == 1 or p == 0:
                t = tr if tr is not None else [0, 0, 0]
                out += bytes(v & 255 for v in t)
    tail = m.get('tail', '')
    if tail == 'pad4':
        out += b'\0' * (-len(out) % 4)
    else:
        out += bytes.fromhex(tail)
    return bytes(out)


def decode(data, game, outdir, name, gltf_hint=None):
    r = parse(data)
    tail = data[r['end']:]
    t = 'pad4' if not any(tail) and len(tail) < 4 and len(data) % 4 == 0 else tail.hex()
    meta = {'root_motion': r['root_motion'], 'prefix': r['prefix'], 'renumber': False,
            'frames': r['frames'], 'tail': t, 'gltf': None}
    return write_sidecar(outdir, name, KIND, meta)


def encode(sidecar, game):
    m = read_sidecar(sidecar)
    if m.get('gltf'):
        from_gltf(m, side_path(m, m['gltf']), m.get('gltf_anim'), m.get('gltf_nodes'))
    return build(m)


# ------------------------------------------------------------------ glTF import

def quat_to_angles(q):
    """glTF quaternion (x,y,z,w) -> EGS angles (4096 units) with R = Ry*Rx*Rz."""
    x, y, z, w = q
    m12 = 2 * (y * z - w * x)
    m02 = 2 * (x * z + w * y)
    m22 = 1 - 2 * (x * x + y * y)
    m10 = 2 * (x * y + w * z)
    m11 = 1 - 2 * (x * x + z * z)
    ax = math.asin(max(-1.0, min(1.0, -m12)))
    ay = math.atan2(m02, m22)
    az = math.atan2(m10, m11)
    k = 2048.0 / math.pi
    return [ax * k, ay * k, az * k]


def angles_to_quat(a):
    k = math.pi / 4096.0
    hx, hy, hz = a[0] * k, a[1] * k, a[2] * k
    qy = (0, math.sin(hy), 0, math.cos(hy))
    qx = (math.sin(hx), 0, 0, math.cos(hx))
    qz = (0, 0, math.sin(hz), math.cos(hz))

    def mul(p, q):
        x1, y1, z1, w1 = p
        x2, y2, z2, w2 = q
        return (w1 * x2 + x1 * w2 + y1 * z2 - z1 * y2, w1 * y2 - x1 * z2 + y1 * w2 + z1 * x2,
                w1 * z2 + x1 * y2 - y1 * x2 + z1 * w2, w1 * w2 - x1 * x2 - y1 * y2 - z1 * z2)
    return mul(mul(qy, qx), qz)


def _unwrap(target, near):
    """Closest integer angle to 'near' that is equivalent (mod 4096) to target."""
    v = target + round((near - target) / 4096.0) * 4096
    return int(round(v))


def _read_accessor(g, buf, i):
    acc = g['accessors'][i]
    bv = g['bufferViews'][acc['bufferView']]
    n = {'SCALAR': 1, 'VEC3': 3, 'VEC4': 4}[acc['type']]
    o = bv.get('byteOffset', 0) + acc.get('byteOffset', 0)
    vals = struct.unpack_from('<%df' % (n * acc['count']), buf, o)
    return [vals[k * n:(k + 1) * n] for k in range(acc['count'])]


def load_gltf(path):
    import base64
    if path.lower().endswith('.glb'):
        d = open(path, 'rb').read()
        jl = struct.unpack_from('<I', d, 12)[0]
        g = json.loads(d[20:20 + jl])
        buf = d[20 + jl + 8:]
        return g, buf
    g = json.load(open(path))
    uri = g['buffers'][0]['uri']
    if uri.startswith('data:'):
        buf = base64.b64decode(uri.split(',', 1)[1])
    else:
        buf = open(os.path.join(os.path.dirname(path), uri), 'rb').read()
    return g, buf


def from_gltf(m, path, anim_name=None, nodes=None, tol=0.5):
    """Replace the frames' angles with the rotations of a glTF animation (one key per game
    frame, as written by gltf.py). nodes maps part -> node index; default: nodes named
    like the HMD parts in order of their 'part' extra or 'J<part>' names. A changed key count
    changes the number of frames (the last displayed frame's keys are repeated for new frames).
    Angles whose quaternion is within tol units of the stored angle keep the stored value."""
    g, buf = load_gltf(path)
    anims = g.get('animations', [])
    an = next((a for a in anims if a.get('name') == anim_name), anims[0] if anims else None)
    if an is None:
        raise ValueError('no animation in ' + path)
    if nodes is None:
        nodes = {}
        for ni, nd in enumerate(g['nodes']):
            p = (nd.get('extras') or {}).get('part')
            if p is not None:
                nodes[int(p)] = ni
        if not nodes and g.get('skins'):
            nodes = {i: n for i, n in enumerate(g['skins'][0]['joints'])}
    inv = {int(v): int(k) for k, v in nodes.items()}
    rots = {}
    for ch in an['channels']:
        if ch['target']['path'] != 'rotation' or ch['target']['node'] not in inv:
            continue
        rots[inv[ch['target']['node']]] = _read_accessor(g, buf, an['samplers'][ch['sampler']]['output'])
    frames = m['frames']
    disp = [f for f in frames if f['tag'] != 0xFC]
    end = [f for f in frames if f['tag'] == 0xFC]
    nfr = max(len(v) for v in rots.values())
    while len(disp) < nfr:
        last = json.loads(json.dumps(disp[-1]))
        disp.append(last)
        m['renumber'] = True
    if len(disp) > nfr:
        disp = disp[:nfr]
        m['renumber'] = True
    state = {}
    for i, f in enumerate(disp):
        for k in f['keys']:
            p = k[0]
            if p in rots and i < len(rots[p]):
                q = rots[p][i]
                cur = k[1]
                cq = angles_to_quat(cur)
                if sum(a * b for a, b in zip(q, cq)) < 0:
                    q = [-v for v in q]
                if max(abs(a - b) for a, b in zip(q, cq)) * 4096 / math.pi > tol:
                    near = state.get(p, cur)
                    k[1] = [_unwrap(v, n) for v, n in zip(quat_to_angles(q), near)]
            state[p] = k[1]
    m['frames'] = disp + end
    if m.get('renumber') and m.get('root_motion') is not None and len(m['root_motion']) != len(disp):
        rm = m['root_motion']
        # record index = tag % n; rebuild in display order then rotate (record 0 = last frame)
        seq = [rm[(i + 1) % len(rm)] for i in range(len(rm))]
        seq = (seq + [seq[-1]] * len(disp))[:len(disp)]
        m['root_motion'] = [seq[-1]] + seq[:-1]
    return m


def roundtrip_test(data, game, name='rt.HAN'):
    import sys
    return generic_roundtrip(sys.modules[__name__], data, game, name)
