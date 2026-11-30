"""Read-only ISO9660 / raw PS1 disc triage. Python standard library only.

Writes inventories, executable copies, strings, and heuristic debug candidates.
Run: python tools/inspect_psx_disc.py IMAGE.bin --out analysis/prototype
"""
import argparse
import csv
import hashlib
import json
import math
import re
import struct
from pathlib import Path


def u32(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


class Disc:
    def __init__(self, path):
        self.path = path
        self.f = path.open('rb')
        self.f.seek(16 * 2048)
        cooked = self.f.read(7)
        self.sector_size, self.user_offset = (2048, 0) if cooked[1:6] == b'CD001' else (2352, 24)
        self.f.seek(0)
        self.first_sector = self.f.read(self.sector_size)
        if self.sector_size == 2352:
            if self.first_sector[:12] != b'\x00' + b'\xff' * 10 + b'\x00':
                raise ValueError('Not a supported raw CD image')
            mode = self.first_sector[15]
            if mode == 1:
                self.user_offset = 16
            elif mode != 2:
                raise ValueError(f'Unsupported sector mode {mode}')
        self.pvd = self.read(16, 2048)
        if self.pvd[:7] != b'\x01CD001\x01':
            raise ValueError('No ISO9660 primary volume descriptor at LBA 16')

    def read(self, lba, size):
        if self.sector_size == 2048:
            self.f.seek(lba * 2048)
            return self.f.read(size)
        self.f.seek(lba * self.sector_size)
        sectors = self.f.read(math.ceil(size / 2048) * self.sector_size)
        return b''.join(sectors[i + self.user_offset:i + self.user_offset + 2048]
                        for i in range(0, len(sectors), self.sector_size))[:size]

    def record(self, data, offset, parent):
        n = data[offset]
        rec = data[offset:offset + n]
        name = rec[33:33 + rec[32]]
        if name in (b'\0', b'\1'):
            return None
        name = name.decode('ascii', 'backslashreplace').split(';')[0]
        date = rec[18:25]
        return dict(path=parent + name, lba=u32(rec, 2), size=u32(rec, 10),
                    flags=rec[25], is_directory=bool(rec[25] & 2),
                    iso_recorded_time=f'{1900 + date[0]:04}-{date[1]:02}-{date[2]:02}T{date[3]:02}:{date[4]:02}:{date[5]:02}',
                    iso_gmt_offset_quarters=struct.unpack('b', date[6:7])[0])

    def inventory(self):
        root = self.pvd[156:190]
        rows, seen = [], set()

        def visit(lba, size, parent):
            if lba in seen:
                return
            seen.add(lba)
            data = self.read(lba, size)
            offset = 0
            while offset < len(data):
                n = data[offset]
                if not n:
                    offset = (offset // 2048 + 1) * 2048
                    continue
                if n < 34 or offset + n > len(data):
                    raise ValueError(f'Malformed directory at LBA {lba}, offset {offset}')
                row = self.record(data, offset, parent)
                offset += n
                if row:
                    rows.append(row)
                    if row['is_directory']:
                        visit(row['lba'], row['size'], row['path'] + '/')

        visit(u32(root, 2), u32(root, 10), '')
        return rows


STRINGS = re.compile(rb'[\x20-\x7e\t]{5,}')
PATTERNS = {
    'source_path': re.compile(r'(?i)(?:[a-z]:[\\/]|[\\/])[^\r\n]*?\.(?:c|cpp|cc|h|hpp|s|asm)\b|\b[\w.-]+\.(?:c|cpp|h|asm)\b'),
    'diagnostic': re.compile(r'(?i)assert|debug|fatal|warning|error|exception|overflow|failed|failure|illegal|not found|out of memory|bad alloc'),
    'build_tool': re.compile(r'(?i)psy-?q|psygnosis|sn systems|gcc|gnu |compiler|linker|build|Nov 11|1998|version|release|copyright'),
    'debug_ui': re.compile(r'(?i)cheat|level select|mission select|invincib|infinite|free camera|wireframe|show collision|no.?clip|test menu|debug menu'),
    'symbol_hint': re.compile(r'(?i)\.sym\b|\.map\b|\.obj\b|\.elf\b|\.stab\b|\.mdebug\b|\.debug\b|\.text\b|\.bss\b'),
}


def write_csv(path, rows, fields):
    with path.open('w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=fields, extrasaction='ignore')
        w.writeheader()
        w.writerows(rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('image', type=Path)
    ap.add_argument('--out', type=Path, required=True)
    args = ap.parse_args()
    out = args.out
    out.mkdir(parents=True, exist_ok=True)
    disc = Disc(args.image)
    rows = disc.inventory()
    candidates, exes, magic_hits, warnings = [], [], [], []
    strings_dir = out / 'strings'
    strings_dir.mkdir(exist_ok=True)
    for row in rows:
        if row['is_directory']:
            continue
        if row['lba'] < 16:
            row['extent_status'] = 'reserved_sector_extent_not_validated'
            warnings.append(f'{row["path"]}: directory extent points to reserved LBA {row["lba"]}; not treated as real file contents')
            continue
        row['extent_status'] = 'read'
        data = disc.read(row['lba'], row['size'])
        if len(data) != row['size']:
            raise ValueError(f'Truncated file {row["path"]}')
        row['sha256'] = hashlib.sha256(data).hexdigest()
        row['first_16_hex'] = data[:16].hex()
        is_exe = data.startswith(b'PS-X EXE')
        exe = None
        if is_exe:
            declared = u32(data, 0x1c)
            exe = dict(path=row['path'], entry_pc=f'0x{u32(data, 0x10):08X}',
                       initial_gp=f'0x{u32(data, 0x14):08X}', load_address=f'0x{u32(data, 0x18):08X}',
                       payload_size=declared, payload_end=f'0x{u32(data, 0x18) + declared:08X}',
                       bss_address=f'0x{u32(data, 0x28):08X}', bss_size=u32(data, 0x2c),
                       stack_base=f'0x{u32(data, 0x30):08X}', stack_offset=u32(data, 0x34),
                       file_size=len(data), trailer_size=max(0, len(data) - 2048 - declared),
                       trailer_nonzero_bytes=sum(x != 0 for x in data[2048 + declared:]),
                       header_text=data[0x4c:0x200].split(b'\0')[0].decode('ascii', 'backslashreplace'))
            exes.append(exe)
            target = out / 'extracted' / row['path']
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        elif row['path'].upper().endswith(('.CNF', '.TXT', '.SYM', '.MAP', '.OVL', '.BAK')):
            target = out / 'extracted' / row['path']
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        for sig, label in [(b'\x7fELF', 'ELF'), (b'PS-X EXE', 'PS-X EXE'), (b'LNK\x02', 'PsyQ LNK v2'), (b'MND\x01', 'MND v1 candidate')]:
            start = 0
            while (pos := data.find(sig, start)) >= 0:
                magic_hits.append(dict(path=row['path'], file_offset=f'0x{pos:X}', kind=label))
                start = pos + len(sig)
        all_strings = []
        for m in STRINGS.finditer(data):
            s = m.group().decode('ascii')
            item = dict(path=row['path'], file_offset=f'0x{m.start():X}',
                        disc_user_offset=f'0x{row["lba"] * 2048 + m.start():X}',
                        ram_address=(f'0x{int(exe["load_address"], 16) + m.start() - 2048:08X}'
                                     if exe and 2048 <= m.start() < 2048 + exe['payload_size'] else ''),
                        text=s)
            if is_exe:
                all_strings.append(item)
            categories = [label for label, pat in PATTERNS.items() if pat.search(s)]
            if categories:
                candidates.append(dict(item, categories=';'.join(categories)))
        if is_exe:
            write_csv(strings_dir / (row['path'].replace('/', '__') + '.csv'), all_strings,
                      ['path', 'file_offset', 'disc_user_offset', 'ram_address', 'text'])
    # Whole-image signature scan also covers padding, unreferenced sectors and raw XA data.
    raw_hits = []
    signatures = [(b'PS-X EXE', 'PS-X EXE'), (b'\x7fELF\x01\x01', 'ELF32 little-endian'),
                  (b'LNK\x02', 'PsyQ LNK v2'), (b'MND\x01', 'MND v1 candidate'),
                  (b'.mdebug\0', 'MIPS debug section name'), (b'.debug_info\0', 'DWARF section name')]
    with args.image.open('rb') as f:
        base, overlap = 0, b''
        while chunk := f.read(8 * 1024 * 1024):
            combined = overlap + chunk
            for sig, label in signatures:
                start = 0
                while (pos := combined.find(sig, start)) >= 0:
                    absolute = base - len(overlap) + pos
                    if absolute + len(sig) > base:
                        lba, within = divmod(absolute, disc.sector_size)
                        owners = [r['path'] for r in rows if not r['is_directory'] and r['lba'] >= 16 and r['lba'] <= lba < r['lba'] + math.ceil(r['size'] / 2048)]
                        raw_hits.append(dict(raw_offset=f'0x{absolute:X}', lba=lba, sector_offset=within, kind=label, owners=owners))
                    start = pos + len(sig)
            overlap = combined[-32:]
            base += len(chunk)
    with args.image.open('rb') as f:
        image_hash = hashlib.file_digest(f, 'sha256').hexdigest()
    summary = dict(image=str(args.image.resolve()), size=args.image.stat().st_size,
                   sha256=image_hash, sector_size=disc.sector_size, user_offset=disc.user_offset,
                   volume_identifier=disc.pvd[40:72].decode('ascii').strip(),
                   volume_space_blocks=u32(disc.pvd, 80),
                   pvd_creation_time=disc.pvd[813:830].hex(),
                   pvd_application=disc.pvd[574:702].decode('ascii', 'backslashreplace').strip(),
                   directory_count=sum(r['is_directory'] for r in rows),
                   file_count=sum(not r['is_directory'] for r in rows), executables=exes,
                   named_debug_files=[r['path'] for r in rows if r['path'].lower().endswith(('.sym', '.map', '.elf', '.o', '.obj', '.c', '.h', '.s', '.asm', '.lib'))],
                   file_magic_hits=magic_hits, raw_signature_hits=raw_hits,
                   candidate_count=len(candidates), warnings=warnings)
    (out / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
    (out / 'inventory.json').write_text(json.dumps(rows, indent=2) + '\n', encoding='utf-8')
    write_csv(out / 'inventory.csv', rows, ['path', 'lba', 'size', 'is_directory', 'flags', 'iso_recorded_time', 'iso_gmt_offset_quarters', 'extent_status', 'sha256', 'first_16_hex'])
    write_csv(out / 'debug_candidates.csv', candidates, ['path', 'file_offset', 'disc_user_offset', 'ram_address', 'categories', 'text'])
    print(json.dumps(summary, indent=2))


if __name__ == '__main__':
    main()
