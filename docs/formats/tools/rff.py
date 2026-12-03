"""Inspect / split the SF1 level resource images SLF.RFF, VLF.RFF and DLF.RFF (docs/formats/RFF.md).

Usage:
  python docs/formats/tools/rff.py PATH/DLF.RFF [-x OUTDIR]
  python docs/formats/tools/rff.py PATH/SLF.RFF [-x OUTDIR]
  python docs/formats/tools/rff.py PATH/VLF.RFF
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import hog  # noqa: E402

DLF_FIELDS = ['perm_hog', 'han_hog', 'han_hog_end', 'world_bin', 'levdata', 'overlay', 'overlay_size',
              'unk_1c', 'unk_20', 'unk_24', 'vram_mask', 'size']


def dlf_sections(d):
    h = dict(zip(DLF_FIELDS, struct.unpack_from('<12I', d, 0)))
    pre = d[0x34]
    h['preload'] = list(d[0x38:0x38 + pre]) if pre < 0x30 else []
    h['menu_hog_dir'] = struct.unpack_from('<I', d, 0x68)[0]
    if h['menu_hog_dir'] in (0, 0xCDCDCDCD):
        h['menu_hog_dir'] = None
    secs = [('header', 0, 0xB8),
            ('overlay.ovl', h['overlay'], h['overlay'] + h['overlay_size']),
            ('levdata.dat', h['levdata'], h['world_bin']),
            ('world.bin', h['world_bin'], h['perm_hog'])]
    # SF2/SF3: +0x6C offset / +0x70 size of the BNR (object code module) HOG
    bnr, bnr_size = struct.unpack_from('<2I', d, 0x6C)
    if bnr in (0, 0xCDCDCDCD) or bnr_size in (0, 0xCDCDCDCD) or bnr + bnr_size > len(d):
        bnr = None
    h['bnr_hog'] = bnr
    perm_end = h['menu_hog_dir'] or h['han_hog']
    secs.append(('perm.hog', h['perm_hog'], perm_end))
    if h['menu_hog_dir']:
        secs.append(('menudir.hog', h['menu_hog_dir'], bnr or h['han_hog']))
    if bnr:
        secs.append(('bnr.hog', bnr, bnr + bnr_size))
    if h['han_hog_end'] != h['han_hog']:
        secs.append(('levelhan.hog', h['han_hog'], h['han_hog_end']))
    secs.append(('terrain_cache.bin', h['han_hog_end'], min(h['size'], len(d))))
    return h, secs


def slf_sections(d):
    secs = []
    o = 0
    n = 0
    while o < len(d):
        try:
            stamp, blocks = hog.parse(d[o:])
        except ValueError:
            secs.append(('midi', o, len(d), []))
            break
        nxt = o + stamp * 4 if stamp else len(d)
        secs.append(('hog%d' % n, o, nxt, blocks))
        if not stamp or nxt <= o:
            break
        o = nxt
        n += 1
    return secs


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    ap.add_argument('-x', '--extract')
    a = ap.parse_args(argv)
    d = open(a.file, 'rb').read()
    kind = os.path.basename(a.file).upper()[:3]
    out = []
    if kind == 'DLF':
        h, secs = dlf_sections(d)
        for k, v in h.items():
            print(f'  {k:14s} {v if isinstance(v, list) else hex(v) if v is not None else None}')
        for nm, s, e in secs:
            print(f'  section {nm:18s} 0x{s:06x}-0x{e:06x} ({e - s} bytes)')
            out.append((nm, d[s:e]))
            if nm.endswith('.hog') and nm != 'menudir.hog':
                for bn, bs, bz in hog.parse(d[s:e])[1]:
                    bz = min(bz, e - s - bs)
                    print(f'      {bn:14s} +0x{bs:05x} {bz:7d}')
                    out.append((nm[:-4] + '/' + bn, d[s + bs:s + bs + bz]))
    elif kind == 'SLF':
        for nm, s, e, blocks in slf_sections(d):
            print(f'  section {nm:8s} 0x{s:06x}-0x{e:06x}')
            out.append((nm + '.bin', d[s:e]))
            for bn, bs, bz in blocks:
                bz = min(bz, e - s - bs)
                print(f'      {bn:14s} +0x{bs:05x} {bz:7d} {d[s + bs:s + bs + 8].hex()}')
                out.append((nm + '/' + bn, d[s + bs:s + bs + bz]))
    elif kind == 'VLF':
        m = struct.unpack_from('<I', d)[0]
        n = bin(m).count('1')
        print(f'  page mask 0x{m:08x}: {n} pages {[i for i in range(32) if m >> i & 1]}')
        print(f'  expected size {4 + n * 32768 + 16384}, file {len(d)}')
    if a.extract and out:
        od = os.path.join(a.extract, os.path.basename(os.path.dirname(os.path.abspath(a.file))), kind)
        for nm, blob in out:
            p = os.path.join(od, *nm.split('/'))
            os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, 'wb').write(blob)


if __name__ == '__main__':
    main()


