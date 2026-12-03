"""List / extract Eidetic HOG archives (*.HOG, *.RFF sound banks, CUT/*.DUM) - see docs/formats/HOG.md.

Header (little-endian):
  +0x00 u32 stamp          build timestamp (time_t) in HOGs; other value in RFF banks
  +0x04 u32 count          number of blocks
  +0x08 u32 offsets_off    offset of u32 offsets[count] (always 0x14)
  +0x0C u32 names_off      offset of count NUL-terminated names, packed
  +0x10 u32 data_off       offset of block data (0x800 for streamed HOGs)
  offsets[i] are relative to data_off; size of block i = offsets[i+1]-offsets[i],
  the last block ends at end of file.

Usage:
  python docs/formats/tools/hog.py FILE.HOG [...]          list blocks
  python docs/formats/tools/hog.py FILE.HOG -x OUTDIR      extract blocks to OUTDIR/<file stem>/
  python docs/formats/tools/hog.py --scan SCUS_944.51      list HOGs embedded in a file (FILE@0xOFFSET)
"""
import argparse
import os
import struct


def parse(data):
    stamp, count, offs_off, names_off, data_off = struct.unpack_from('<5I', data, 0)
    if offs_off != 0x14 or count > 4096 or names_off > len(data) or data_off > len(data):
        raise ValueError('not a HOG')
    offs = list(struct.unpack_from('<%dI' % count, data, offs_off))
    names = []
    o = names_off
    for i in range(count):
        e = data.index(b'\0', o)
        names.append(data[o:e].decode('latin1'))
        o = e + 1
    blocks = []
    for i in range(count):
        start = data_off + offs[i]
        end = data_off + offs[i + 1] if i + 1 < count else len(data)
        blocks.append((names[i], start, end - start))
    return stamp, blocks


def scan(data):
    """Find HOG images embedded in a larger file (the SF2/SF3 executables link five):
    yields (offset, blocks)."""
    o = data.find(b'\x14\0\0\0', 8)
    while o != -1:
        s = o - 8
        if s % 4 == 0:
            try:
                _, bl = parse(data[s:])
                if 1 < len(bl) < 4096 and all(nm and nm.isprintable() for nm, _, _ in bl[:8]):
                    yield s, bl
            except (ValueError, struct.error, UnicodeDecodeError):
                pass
        o = data.find(b'\x14\0\0\0', o + 4)


def is_hog(data):
    try:
        parse(data)
        return True
    except Exception:
        return False


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    ap.add_argument('-x', '--extract')
    ap.add_argument('--scan', action='store_true', help='list HOGs embedded in the files (e.g. an executable)')
    a = ap.parse_args(argv)
    if a.scan:
        for f in a.files:
            data = open(f, 'rb').read()
            for off, bl in scan(data):
                print(f'{f}@0x{off:X}: {len(bl)} blocks, first {", ".join(nm for nm, _, _ in bl[:4])}')
        return
    for f in a.files:
        data = open(f, 'rb').read()
        stamp, blocks = parse(data)
        print(f'{f}: stamp=0x{stamp:08x} blocks={len(blocks)}')
        for i, (nm, st, sz) in enumerate(blocks):
            print(f'  {i:3d} {nm:24s} off=0x{st:07x} size={sz:8d} head={data[st:st+8].hex()}')
        if a.extract:
            od = os.path.join(a.extract, os.path.splitext(os.path.basename(f))[0])
            os.makedirs(od, exist_ok=True)
            seen = {}
            for i, (nm, st, sz) in enumerate(blocks):
                safe = nm.replace('\\', '_').replace('/', '_') or 'block%03d' % i
                if safe in seen:
                    safe = '%03d_%s' % (i, safe)
                seen[safe] = 1
                with open(os.path.join(od, safe), 'wb') as fo:
                    fo.write(data[st:st + sz])


if __name__ == '__main__':
    main()
