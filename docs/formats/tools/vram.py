"""Rebuild the level VRAM image from VLF.RFF (resident pages) and VRAM.HOG / VRAM1.HOG pages.

Usage:
  python docs/formats/tools/vram.py --vlf VLF.RFF [--hog VRAM.HOG] --png out.png [--clut-y 480]
  python docs/formats/tools/vram.py --hog VRAM.HOG --list

The PNG shows VRAM 1024x512 as raw 16-bit colour. With --page8 P --clut-y Y [--clut-x X]
a single texture page (64 halfwords = 128 8-bit texels wide, 256 high) is rendered through
the 256-entry CLUT at (X, Y).
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import hog  # noqa: E402
import psximg  # noqa: E402

W, H = 1024, 512


def page_xy(i):
    p = i + 6 if (i & 15) < 6 else i
    return (p & 15) * 64, 256 if p >= 16 else 0


def blit(vram, x, y, w, h, data):
    for j in range(h):
        row = data[j * w * 2:(j + 1) * w * 2]
        if len(row) < w * 2:
            row = row + b'\0' * (w * 2 - len(row))
        o = ((y + j) * W + x) * 2
        vram[o:o + w * 2] = row


def load_vlf(vram, d):
    mask = struct.unpack_from('<I', d)[0]
    o = 4
    for i in range(32):
        if mask >> i & 1:
            x, y = page_xy(i)
            blit(vram, x, y, 64, 256, d[o:o + 32768])
            o += 32768
    blit(vram, 768, 480, 256, 32, d[o:o + 16384])
    return mask


def load_hog(vram, d, only=None):
    for nm, st, sz in hog.parse(d)[1]:
        if nm.startswith('TP'):
            i = int(nm[2:4])
            if only is None or i in only:
                x, y = i % 16 * 64, (i // 16) * 256
                blit(vram, x, y, 64, 256, d[st:st + sz])
        elif nm.startswith('ZCLUT'):
            blit(vram, 768, 480, 256, 32, d[st:st + sz])


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--vlf')
    ap.add_argument('--hog')
    ap.add_argument('--png')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--page8', type=int)
    ap.add_argument('--clut-x', type=int, default=768)
    ap.add_argument('--clut-y', type=int, default=480)
    a = ap.parse_args(argv)
    vram = bytearray(W * H * 2)
    if a.hog:
        d = open(a.hog, 'rb').read()
        if a.list:
            for nm, st, sz in hog.parse(d)[1]:
                nz = sum(1 for b in d[st:st + sz] if b)
                print(f'{nm:10s} {sz:6d} bytes, {nz * 100 // max(sz, 1):3d}% non-zero')
        load_hog(vram, d)
    if a.vlf:
        print('VLF page mask 0x%08x' % load_vlf(vram, open(a.vlf, 'rb').read()))
    if a.png:
        if a.page8 is not None:
            px, py = a.page8 % 16 * 64, (a.page8 // 16) * 256
            o = (a.clut_y * W + a.clut_x) * 2
            pal = [psximg.rgb555(c) for c in struct.unpack_from('<256H', vram, o)]
            rows = []
            for j in range(256):
                o = ((py + j) * W + px) * 2
                rows.append(b''.join(bytes(pal[v]) for v in vram[o:o + 128]))
            psximg.write_png(a.png, 128, 256, rows)
        else:
            rows = []
            for j in range(H):
                line = vram[j * W * 2:(j + 1) * W * 2]
                rows.append(b''.join(bytes(psximg.rgb555(line[i] | line[i + 1] << 8, False)) for i in range(0, W * 2, 2)))
            psximg.write_png(a.png, W, H, rows)


if __name__ == '__main__':
    main()
