"""Minimal ISO9660 reader for PS1 disc images (raw 2352-byte or cooked 2048-byte sectors).

Usage:
  python docs/formats/tools/psxdisc.py IMAGE.bin list
  python docs/formats/tools/psxdisc.py IMAGE.bin extract OUTDIR [--raw-xa]

Game assets are written only where you point OUTDIR; keep it inside an ignored local/ folder.
Files flagged as Mode 2 Form 2 (XA audio / STR video) are extracted as 2336-byte raw
sectors (subheader + data) with --raw-xa, otherwise their 2048-byte user data is copied.
"""
import argparse
import os
import struct
import sys

SYNC = bytes([0] + [0xFF] * 10 + [0])


class Disc:
    def __init__(self, path):
        self.f = open(path, 'rb')
        head = self.f.read(16)
        self.raw = head[:12] == SYNC
        self.ssize = 2352 if self.raw else 2048
        self.f.seek(0, os.SEEK_END)
        self.nsectors = self.f.tell() // self.ssize

    def raw_sector(self, lba):
        self.f.seek(lba * self.ssize)
        return self.f.read(self.ssize)

    def sector(self, lba):
        """2048 bytes of Mode 2 Form 1 user data (or a cooked sector)."""
        s = self.raw_sector(lba)
        return s[24:24 + 2048] if self.raw else s

    def xa_sector(self, lba):
        """2336 bytes: 8-byte subheader + 2328 bytes (Form 2 payload incl. EDC)."""
        if not self.raw:
            raise ValueError('raw image needed for XA sectors')
        return self.raw_sector(lba)[16:]

    def read(self, lba, size):
        out = bytearray()
        n = (size + 2047) // 2048
        for i in range(n):
            out += self.sector(lba + i)
        return bytes(out[:size])

    # --- ISO9660 -------------------------------------------------------------
    def walk(self):
        pvd = self.sector(16)
        if pvd[1:6] != b'CD001':
            raise ValueError('no ISO9660 primary volume descriptor at LBA 16')
        root = pvd[156:156 + 34]
        yield from self._walk_dir(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')

    def _walk_dir(self, lba, size, prefix):
        data = self.read(lba, size)
        o = 0
        while o < len(data):
            ln = data[o]
            if ln == 0:
                o = (o // 2048 + 1) * 2048
                continue
            rec = data[o:o + ln]
            o += ln
            elba, esize = struct.unpack_from('<I', rec, 2)[0], struct.unpack_from('<I', rec, 10)[0]
            flags = rec[25]
            nlen = rec[32]
            name = rec[33:33 + nlen]
            if name in (b'\0', b'\1'):
                continue
            name = name.decode('ascii', 'replace').split(';')[0]
            # CD-XA system use area (after name, padded to even) holds attributes
            su = rec[33 + nlen + ((nlen + 1) & 1):]
            form2 = False
            if len(su) >= 14 and su[6:8] == b'XA':
                attr = struct.unpack_from('>H', su, 4)[0]
                form2 = bool(attr & 0x1000) or bool(attr & 0x4000)
            path = prefix + name
            if flags & 2:
                yield path, elba, esize, True, False
                yield from self._walk_dir(elba, esize, path + '/')
            else:
                yield path, elba, esize, False, form2


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('image')
    ap.add_argument('cmd', choices=['list', 'extract'])
    ap.add_argument('out', nargs='?')
    ap.add_argument('--raw-xa', action='store_true')
    ap.add_argument('--only', help='comma-separated path substrings to extract')
    a = ap.parse_args(argv)
    d = Disc(a.image)
    for path, lba, size, isdir, form2 in d.walk():
        if a.cmd == 'list':
            print(f'{path:24s} lba={lba:7d} size={size:10d} {"DIR" if isdir else ("FORM2" if form2 else "")}')
            continue
        if isdir or (a.only and not any(s in path for s in a.only.split(','))):
            continue
        dst = os.path.join(a.out, *path.split('/'))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, 'wb') as fo:
            if form2 and a.raw_xa and d.raw:
                for i in range((size + 2047) // 2048):
                    fo.write(d.xa_sector(lba + i))
            else:
                fo.write(d.read(lba, size))
        print('wrote', dst, file=sys.stderr)


if __name__ == '__main__':
    main()
