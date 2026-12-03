"""Decode Eidetic HMD animations (*.HAN, *.UPR, *.LWR; PCHAN.HOG and level HAN HOGs).

Stream format (docs/formats/ANIM.md), decoded after EGSDisplayHAnimate:
  optional root-motion prefix:  0xEA, u16le data_offset, 4-byte records ..., 0xEF 0xEF, u16be data_offset
  frames: [0xF? tag maskHi maskLo] then for each of the 15 parts whose mask bit is set
          (bit 0 = part 0) a rotation key (2/3/4/6 bytes), plus a 3-byte translation
          for part 0 always and for every keyed part when tag == 1.
  tag 0xFC marks the end of the animation (loop point).

Usage:
  python docs/formats/tools/anim.py FILE.HAN|PCHAN.HOG [--frames] [--parts 15]
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import hog  # noqa: E402


def sx(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


def decode(d, nparts=15):
    pos = 0
    root = []
    if d[0] == 0xEA:
        start = d[1] | d[2] << 8
        o = 4
        while o + 4 <= start and not (d[o] == 0xEF and d[o + 1] == 0xEF):
            root.append((sx(d[o], 8), d[o + 1], sx(d[o + 2], 8), d[o + 3]))
            o += 4
        pos = start
    frames = []
    rot = [[0, 0, 0] for _ in range(nparts)]
    while pos + 4 <= len(d):
        b0, tag = d[pos], d[pos + 1]
        if b0 & 0xF0 != 0xF0:
            break
        mask = d[pos + 2] << 8 | d[pos + 3]
        pos += 4
        keys = {}
        for p in range(nparts):
            if not (mask >> p) & 1:
                continue
            c = d[pos]
            if not c & 0x80:              # 2 bytes: three 5-bit deltas
                b1 = d[pos + 1]
                dl = (sx(c >> 2, 5), sx((c & 3) << 3 | b1 >> 5, 5), sx(b1, 5))
                pos += 2
                absolute = False
            elif c & 0x40:                # 4 bytes: three 10-bit deltas
                v = c << 24 | d[pos + 1] << 16 | d[pos + 2] << 8 | d[pos + 3]
                dl = (sx(v >> 20, 10), sx(v >> 10, 10), sx(v, 10))
                pos += 4
                absolute = False
            elif not c & 0x20:            # 3 bytes: three 7-bit deltas
                v = c << 16 | d[pos + 1] << 8 | d[pos + 2]
                dl = (sx(v >> 14, 7), sx(v >> 7, 7), sx(v, 7))
                pos += 3
                absolute = False
            else:                         # 6 bytes: absolute 13-bit angles (big-endian)
                dl = (sx((c & 0x1F) << 8 | d[pos + 1], 13), sx(d[pos + 2] << 8 | d[pos + 3], 16),
                      sx(d[pos + 4] << 8 | d[pos + 5], 16))
                pos += 6
                absolute = True
            rot[p] = list(dl) if absolute else [(rot[p][i] + dl[i]) for i in range(3)]
            tr = None
            if tag == 1 or p == 0:
                tr = (sx(d[pos], 8), -sx(d[pos + 1], 8), sx(d[pos + 2], 8))
                pos += 3
            keys[p] = (tuple(rot[p]), tr)
        frames.append({'tag': tag, 'mask': mask, 'keys': keys})
        if tag == 0xFC:
            break
    return {'root': root, 'frames': frames, 'end': pos}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    ap.add_argument('--frames', action='store_true')
    ap.add_argument('--parts', type=int, default=15)
    a = ap.parse_args(argv)
    for f in a.files:
        d = open(f, 'rb').read()
        items = [(nm, d[s:s + z]) for nm, s, z in hog.parse(d)[1]] if hog.is_hog(d) else [(os.path.basename(f), d)]
        for nm, blob in items:
            try:
                r = decode(blob, a.parts)
            except IndexError:
                print(f'{nm:14s} DECODE OVERRUN')
                continue
            tags = sorted({fr['tag'] for fr in r['frames']})
            print(f'{nm:14s} {len(blob):6d} bytes  frames {len(r["frames"]):3d}  root-motion {len(r["root"]):3d}  '
                  f'consumed {r["end"]:6d}  mask {r["frames"][0]["mask"] if r["frames"] else 0:#06x}  tags {tags}')
            if a.frames:
                for i, fr in enumerate(r['frames']):
                    print(f'   {i:3d} tag {fr["tag"]:#04x} ' + ' '.join(f'{p}:{k[0]}' for p, k in fr['keys'].items()))


if __name__ == '__main__':
    main()
