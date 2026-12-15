"""Parser for Sony/SN Systems PsyQ LIB archives and LNK object files (own code, no SDK tools run).
parse_lib(bytes) -> [Module(name, exports, obj)]; parse_obj(bytes) -> Obj with sections
{id: Section(name, data(bytearray), patches[(offset, type, expr)])}, symbols, xrefs.
Only the record types needed for code/data and relocations are decoded; debug records are skipped."""
import struct

class Section:
    def __init__(self, sid, name, group, align):
        self.id, self.name, self.group, self.align = sid, name, group, align
        self.data = bytearray(); self.patches = []; self.bss = 0

class Obj:
    def __init__(self):
        self.sections = {}; self.xdefs = {}; self.xrefs = {}; self.locals = []; self.files = {}
        self.common_sizes = {}

class Module:
    def __init__(self, name, exports, obj):
        self.name, self.exports, self.obj = name, exports, obj

def parse_lib(data):
    assert data[:4] == b'LIB\x01', 'not a PsyQ LIB'
    pos, mods = 4, []
    while pos < len(data):
        name = data[pos:pos + 8].decode('latin-1').rstrip()
        hdr, size = struct.unpack_from('<II', data, pos + 12)
        exports, p = [], pos + 20
        while data[p]:
            n = data[p]; exports.append(data[p + 1:p + 1 + n].decode('latin-1')); p += 1 + n
        obj = data[pos + hdr:pos + size]
        mods.append(Module(name, exports, parse_obj(obj)))
        pos += size
    return mods

def _expr(d, p):
    t = d[p]; p += 1
    if t == 0x00:
        return ('const', struct.unpack_from('<I', d, p)[0]), p + 4
    if t in (0x02, 0x04, 0x06, 0x0C, 0x16):
        return ({0x02: 'sym', 0x04: 'secbase', 0x06: 'bank', 0x0C: 'secstart', 0x16: 'secend'}[t],
                struct.unpack_from('<H', d, p)[0]), p + 2
    if 0x20 <= t <= 0x40 or t in (0x2C, 0x2E, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3A, 0x3C, 0x3E):
        a, p = _expr(d, p); b, p = _expr(d, p)
        return (('op', t), a, b), p
    raise ValueError(f'unknown expression type {t:#x} at {p - 1:#x}')

def parse_obj(d):
    assert d[:3] == b'LNK', 'not a LNK object'
    o, p, cur = Obj(), 4, None
    while p < len(d):
        r = d[p]; p += 1
        if r == 0:
            break
        elif r == 2:
            n = struct.unpack_from('<H', d, p)[0]; cur.data += d[p + 2:p + 2 + n]; p += 2 + n
        elif r == 6:
            cur = o.sections[struct.unpack_from('<H', d, p)[0]]; p += 2
        elif r == 8:
            cur.bss += struct.unpack_from('<I', d, p)[0]; p += 4
        elif r == 10:
            typ = d[p]; off = struct.unpack_from('<H', d, p + 1)[0]; e, p = _expr(d, p + 3)
            cur.patches.append((len(cur.data) - 0 if False else off, typ, e))
        elif r == 12:
            num, sec, off = struct.unpack_from('<HHI', d, p); n = d[p + 8]
            o.xdefs[num] = (d[p + 9:p + 9 + n].decode('latin-1'), sec, off); p += 9 + n
        elif r == 14:
            num = struct.unpack_from('<H', d, p)[0]; n = d[p + 2]
            o.xrefs[num] = d[p + 3:p + 3 + n].decode('latin-1'); p += 3 + n
        elif r == 16:
            sid, grp, align = struct.unpack_from('<HHB', d, p); n = d[p + 5]
            o.sections[sid] = Section(sid, d[p + 6:p + 6 + n].decode('latin-1'), grp, align); p += 6 + n
        elif r == 18:
            sec, off = struct.unpack_from('<HI', d, p); n = d[p + 6]
            o.locals.append((d[p + 7:p + 7 + n].decode('latin-1'), sec, off)); p += 7 + n
        elif r == 28:
            num = struct.unpack_from('<H', d, p)[0]; n = d[p + 2]
            o.files[num] = d[p + 3:p + 3 + n].decode('latin-1'); p += 3 + n
        elif r == 46:
            p += 1
        elif r == 48:
            num, sec, size = struct.unpack_from('<HHI', d, p); n = d[p + 8]
            o.common_sizes[num] = size
            o.xdefs[num] = (d[p + 9:p + 9 + n].decode('latin-1'), sec, None); p += 9 + n
        else:
            raise ValueError(f'unknown record {r:#x} at {p - 1:#x}')
    return o
