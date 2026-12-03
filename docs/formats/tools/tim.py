"""Inspect / convert Sony TIM images, standalone or inside HOG archives.

Usage:
  python docs/formats/tools/tim.py FILE.TIM|FILE.HOG [...]            list (bpp, VRAM position, size)
  python docs/formats/tools/tim.py FILE.HOG --png OUTDIR [--clut N]   convert every TIM to PNG
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import hog  # noqa: E402
import psximg  # noqa: E402


def iter_tims(path):
    d = open(path, 'rb').read()
    if hog.is_hog(d):
        for nm, st, sz in hog.parse(d)[1]:
            if d[st:st + 4] == b'\x10\0\0\0':
                yield nm, d[st:st + sz]
    else:
        yield os.path.basename(path), d


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    ap.add_argument('--png')
    ap.add_argument('--clut', type=int, default=0)
    a = ap.parse_args(argv)
    for f in a.files:
        for nm, d in iter_tims(f):
            t = psximg.parse_tim(d)
            x, y, w, h, _ = t['img']
            c = t['clut']
            cs = 'clut@(%d,%d) %dx%d' % c[:4] if c else 'no clut'
            print(f'{nm:16s} {t["bpp"]:2d}bpp img@({x},{y}) {w}x{h} halfwords  {cs}')
            if a.png:
                os.makedirs(a.png, exist_ok=True)
                W, H, rows = psximg.tim_to_rgba(t, a.clut)
                psximg.write_png(os.path.join(a.png, os.path.splitext(nm)[0] + '.png'), W, H, rows)


if __name__ == '__main__':
    main()
