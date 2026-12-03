"""List / extract Syphon Filter level containers (FOG/*.FOG).

SF1 layout (see docs/formats/FOG.md):
  u32 magic 0x80000001, u32 total_sectors, u32 base_lba (0 on disc, runtime CD position),
  u32 pad, then 16 x {char name[16]; u32 start_sector; u32 sector_count} (unused = 0xCD fill)
SF2/SF3 use 28-byte entries (char name[20]); use --name-len 20.

Usage:
  python docs/formats/tools/fog.py FILE.FOG [FILE.FOG ...]           list
  python docs/formats/tools/fog.py FILE.FOG -x OUTDIR                 extract members to OUTDIR/<fog stem>/
  python docs/formats/tools/fog.py --disc IMAGE.bin -x OUTDIR         extract every FOG on the disc
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))


def parse(data, name_len=None):
    magic, total = struct.unpack_from('<2I', data, 0)
    if name_len is None:
        name_len = guess_name_len(data)
    esz = name_len + 8
    ents = []
    o = 16
    while o + esz <= min(len(data), 2048) and len(ents) < 64:
        raw = data[o:o + name_len]
        nm = raw.split(b'\0')[0]
        if not nm or nm[0] == 0xCD or not all(32 < c < 127 for c in nm):
            break
        st, ct = struct.unpack_from('<2I', data, o + name_len)
        ents.append((nm.decode('ascii'), st, ct))
        o += esz
    return magic, total, ents


def guess_name_len(data):
    # 24-byte entries: second name at 0x28; 28-byte entries: at 0x2c
    for nl in (16, 20):
        o = 16 + nl + 8
        c = data[o:o + 4]
        if all(32 < x < 127 for x in c):
            return nl
    return 16


def members(data, name_len=None):
    magic, total, ents = parse(data, name_len)
    for nm, st, ct in ents:
        if ct == 0:
            continue
        yield nm, data[st * 2048:(st + ct) * 2048]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='*')
    ap.add_argument('--disc')
    ap.add_argument('-x', '--extract')
    ap.add_argument('--name-len', type=int)
    a = ap.parse_args(argv)
    items = []
    if a.disc:
        from psxdisc import Disc
        d = Disc(a.disc)
        for path, lba, size, isdir, f2 in d.walk():
            if path.upper().endswith('.FOG') and lba > 0:
                items.append((os.path.basename(path), d.read(lba, size)))
    for f in a.files:
        items.append((os.path.basename(f), open(f, 'rb').read()))
    for fname, data in items:
        magic, total, ents = parse(data, a.name_len)
        print(f'{fname}: magic=0x{magic:08x} total_sectors={total} file_sectors={len(data) / 2048:.2f} entries={len(ents)}')
        for nm, st, ct in ents:
            print(f'  {nm:20s} start={st:5d} sectors={ct:4d}')
        if a.extract:
            od = os.path.join(a.extract, os.path.splitext(fname)[0])
            os.makedirs(od, exist_ok=True)
            for nm, blob in members(data, a.name_len):
                with open(os.path.join(od, nm), 'wb') as fo:
                    fo.write(blob)


if __name__ == '__main__':
    main()
