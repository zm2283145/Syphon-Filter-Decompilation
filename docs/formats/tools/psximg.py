"""Shared helpers: PS1 15-bit colour conversion, TIM parsing and a tiny PNG writer (stdlib only)."""
import struct
import zlib


def rgb555(c, stp_black_transparent=True):
    r = (c & 31) << 3
    g = ((c >> 5) & 31) << 3
    b = ((c >> 10) & 31) << 3
    a = 0 if (c == 0 and stp_black_transparent) else 255
    return r | r >> 5, g | g >> 5, b | b >> 5, a


def write_png(path, w, h, rgba_rows):
    """rgba_rows: list of h bytes objects, each w*4 bytes."""
    raw = b''.join(b'\0' + r for r in rgba_rows)

    def chunk(t, d):
        c = t + d
        return struct.pack('>I', len(d)) + c + struct.pack('>I', zlib.crc32(c) & 0xffffffff)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n')
        f.write(chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)))
        f.write(chunk(b'IDAT', zlib.compress(raw, 6)))
        f.write(chunk(b'IEND', b''))


def parse_tim(d, off=0):
    """Sony TIM. Returns dict(bpp, clut=(x,y,w,h,words), img=(x,y,w_halfwords,h,bytes))."""
    magic, flags = struct.unpack_from('<2I', d, off)
    if magic != 0x10:
        raise ValueError('not a TIM')
    pmode = flags & 7
    o = off + 8
    clut = None
    if flags & 8:
        ln, x, y, w, h = struct.unpack_from('<I4H', d, o)
        clut = (x, y, w, h, list(struct.unpack_from('<%dH' % (w * h), d, o + 12)))
        o += ln
    ln, x, y, w, h = struct.unpack_from('<I4H', d, o)
    img = (x, y, w, h, d[o + 12:o + 12 + w * h * 2])
    return {'pmode': pmode, 'bpp': {0: 4, 1: 8, 2: 16, 3: 24}.get(pmode, 0), 'clut': clut, 'img': img,
            'size': o + ln - off}


def tim_to_rgba(t, clut_row=0):
    x, y, w, h, pix = t['img']
    bpp = t['bpp']
    pal = None
    if t['clut']:
        cw = t['clut'][2]
        words = t['clut'][4]
        pal = [rgb555(c) for c in words[clut_row * cw:(clut_row + 1) * cw]]
    rows = []
    for j in range(h):
        line = pix[j * w * 2:(j + 1) * w * 2]
        out = bytearray()
        if bpp == 4:
            for b in line:
                for v in (b & 15, b >> 4):
                    out += bytes(pal[v] if pal and v < len(pal) else (v * 17, v * 17, v * 17, 255))
        elif bpp == 8:
            for v in line:
                out += bytes(pal[v] if pal and v < len(pal) else (v, v, v, 255))
        elif bpp == 16:
            for i in range(0, len(line), 2):
                out += bytes(rgb555(line[i] | line[i + 1] << 8))
        else:
            for i in range(0, len(line) - 2, 3):
                out += bytes((line[i], line[i + 1], line[i + 2], 255))
        rows.append(bytes(out))
    width = len(rows[0]) // 4 if rows else 0
    return width, h, rows
