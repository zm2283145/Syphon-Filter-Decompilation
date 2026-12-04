"""Sony TIM <-> PNG (docs/formats/TIM.md).

decode: 4/8-bit TIMs -> indexed PNG (palette = CLUT row 'clut_row', tRNS = STP/transparency
mapping of mediaio.c15_to_rgba), 16-bit -> RGBA PNG, 24-bit -> RGB PNG. The sidecar keeps the
header flags, both VRAM rectangles, every CLUT row and any bytes after the image block.

encode: the image goes back at the same VRAM position and size (a size change is refused
unless the sidecar's 'allow_resize' is set - the game addresses textures by VRAM position).
For CLUT images:
  - indexed PNG with <= colour-count entries: its indices are used as is and its palette
    becomes the CLUT row (other rows are kept);
  - RGB(A) PNG, or a palette larger than the CLUT: colours already in the CLUT row map to
    their index; otherwise the image is quantised (median cut) to the CLUT's colour count
    (16 or 256) and the row is replaced.
Alpha: 0 = transparent (0x0000), ~128 = STP bit set (semi-transparent), 255 = opaque.
"""
import os
import struct

from . import mediaio as mio
from . import write_sidecar, read_sidecar, side_path, generic_roundtrip

KIND = 'tim'


def match(name, data, game):
    if isinstance(data, dict) or len(data) < 20 or data[:4] != b'\x10\0\0\0':
        return False
    try:
        t = parse(data)
        # flags hold only the pixel mode and CLUT bit; empty images are not textures
        # (level overlays also start with the word 0x10)
        return t['end'] <= len(data) and not t['flags'] & ~0xF and t['img']['w'] > 0 and t['img']['h'] > 0
    except Exception:
        return False


def parse(d):
    magic, flags = struct.unpack_from('<2I', d, 0)
    if magic != 0x10:
        raise ValueError('not a TIM')
    pmode = flags & 7
    if pmode > 3:
        raise ValueError('bad pmode')
    o = 8
    t = {'flags': flags, 'pmode': pmode, 'bpp': (4, 8, 16, 24)[pmode], 'clut': None}
    if flags & 8:
        ln, x, y, w, h = struct.unpack_from('<I4H', d, o)
        if w * h * 2 + 12 > len(d):
            raise ValueError('bad clut')
        t['clut'] = {'len': ln, 'x': x, 'y': y, 'w': w, 'h': h,
                     'words': list(struct.unpack_from('<%dH' % (w * h), d, o + 12))}
        o += ln
    ln, x, y, w, h = struct.unpack_from('<I4H', d, o)
    if o + 12 + w * h * 2 > len(d):
        raise ValueError('image truncated')
    t['img'] = {'len': ln, 'x': x, 'y': y, 'w': w, 'h': h}
    t['pix'] = d[o + 12:o + 12 + w * h * 2]
    t['end'] = o + 12 + w * h * 2
    t['blk_end'] = o + ln
    return t


def _indices(pix, bpp, w, h):
    if bpp == 8:
        return list(pix)
    out = []
    for b in pix:
        out += (b & 15, b >> 4)
    return out


def _pack_indices(idx, bpp):
    if bpp == 8:
        return bytes(idx)
    return bytes((idx[i] & 15) | (idx[i + 1] & 15) << 4 for i in range(0, len(idx), 2))


def decode(data, game, outdir, name):
    t = parse(data)
    im = t['img']
    os.makedirs(outdir, exist_ok=True)
    png = name + '.png'
    path = os.path.join(outdir, png)
    bpp = t['bpp']
    meta = {'flags': t['flags'], 'bpp': bpp, 'img': im, 'png': png, 'clut': None, 'clut_row': 0,
            'tail': data[t['end']:].hex(), 'allow_resize': False}
    if bpp in (4, 8):
        width = im['w'] * (4 if bpp == 4 else 2)
        idx = _indices(t['pix'], bpp, width, im['h'])
        n = 16 if bpp == 4 else 256
        c = t['clut']
        if c:
            meta['clut'] = c
            row = c['words'][:c['w']]
        else:
            row = [(i * 31 // (n - 1)) * 0x421 | 0x8000 for i in range(n)]
        row = (row + [0] * n)[:max(n, len(row))]
        mio.write_png_indexed(path, width, im['h'], idx, [mio.c15_to_rgba(v) for v in row[:256]])
    elif bpp == 16:
        width = im['w']
        words = struct.unpack('<%dH' % (len(t['pix']) // 2), t['pix'])
        mio.write_png_rgba(path, width, im['h'], [mio.c15_to_rgba(v) for v in words])
        if t['clut']:
            meta['clut'] = t['clut']
    else:
        rowb = im['w'] * 2
        width = rowb // 3
        pix = []
        pads = []
        for j in range(im['h']):
            r = t['pix'][j * rowb:(j + 1) * rowb]
            pix += [(r[i], r[i + 1], r[i + 2], 255) for i in range(0, width * 3, 3)]
            pads.append(r[width * 3:].hex())
        mio.write_png_rgba(path, width, im['h'], pix)
        meta['row_pad'] = pads
        if t['clut']:
            meta['clut'] = t['clut']
    return write_sidecar(outdir, name, KIND, meta)


def median_cut(colors, n):
    """colors: list of (r,g,b,a) (with repeats); returns <= n representative colours."""
    boxes = [list(colors)]
    while len(boxes) < n:
        best = None
        for bi, b in enumerate(boxes):
            if len(set(b)) < 2:
                continue
            rng = [max(c[k] for c in b) - min(c[k] for c in b) for k in range(4)]
            k = max(range(4), key=lambda i: rng[i])
            if best is None or rng[k] * len(b) > best[0]:
                best = (rng[k] * len(b), bi, k)
        if not best:
            break
        _, bi, k = best
        b = sorted(boxes.pop(bi), key=lambda c: c[k])
        m = len(b) // 2
        boxes += [b[:m], b[m:]]
    out = []
    for b in boxes:
        out.append(tuple(sum(c[k] for c in b) // len(b) for k in range(4)))
    return out


def nearest(p, pal):
    best, bi = None, 0
    for i, q in enumerate(pal):
        d = sum((p[k] - q[k]) ** 2 for k in range(3)) + 4 * (p[3] - q[3]) ** 2
        if best is None or d < best:
            best, bi = d, i
            if d == 0:
                break
    return bi


def quantise(pixels, n, row_words):
    """Map RGBA pixels onto an n-colour CLUT. Returns (indices, new row words)."""
    pal = [mio.c15_to_rgba(v) for v in row_words[:n]]
    exact = {}
    for i, p in enumerate(pal):
        exact.setdefault(p, i)
    # normalise pixels through the 15-bit mapping so equal PS1 colours compare equal
    norm = [mio.c15_to_rgba(mio.rgba_to_c15(p)) for p in pixels]
    if all(p in exact for p in norm):
        return [exact[p] for p in norm], list(row_words)
    reps = median_cut(norm, n)
    words = [mio.rgba_to_c15(c) for c in reps] + [0] * (n - len(reps))
    pal = [mio.c15_to_rgba(v) for v in words]
    cache = {}
    idx = []
    for p in norm:
        if p not in cache:
            cache[p] = nearest(p, pal[:len(reps)])
        idx.append(cache[p])
    return idx, words + list(row_words[n:])


def encode(sidecar, game):
    m = read_sidecar(sidecar)
    im = dict(m['img'])
    bpp = m['bpp']
    png = mio.read_png(side_path(m, m['png']))
    per = {4: 4, 8: 2, 16: 1}.get(bpp)
    if bpp == 24:
        wpx = im['w'] * 2 // 3
    else:
        wpx = im['w'] * per
    if (png['w'], png['h']) != (wpx, im['h']):
        if not m.get('allow_resize'):
            raise ValueError('%s: image is %dx%d, the TIM slot is %dx%d (set allow_resize in the sidecar '
                             'only if the game data that addresses it is changed too)'
                             % (m['png'], png['w'], png['h'], wpx, im['h']))
        if bpp == 24:
            raise ValueError('24-bit resize not supported')
        if png['w'] % per:
            raise ValueError('width must be a multiple of %d for %d-bit' % (per, bpp))
        im['w'] = png['w'] // per
        im['h'] = png['h']
        im['len'] = 12 + im['w'] * im['h'] * 2
    clut = m['clut']
    if bpp in (4, 8):
        n = 16 if bpp == 4 else 256
        row = m['clut_row']
        if clut:
            words = list(clut['words'])
            cw = clut['w']
            cur = words[row * cw:(row + 1) * cw]
        else:
            cw, cur, words = n, [], None
        if png['indices'] is not None and len(png['palette']) <= max(n, cw) and max(png['indices'] or [0]) < n:
            idx = png['indices']
            newrow = [mio.rgba_to_c15(p) for p in png['palette']]
            newrow = newrow + cur[len(newrow):]
        else:
            idx, newrow = quantise(png['pixels'], min(n, cw) if clut else n, cur)
        if words is not None:
            words[row * cw:(row + 1) * cw] = (newrow + [0] * cw)[:cw]
            clut = dict(clut, words=words)
        pix = _pack_indices(idx, bpp)
    elif bpp == 16:
        pix = struct.pack('<%dH' % len(png['pixels']), *[mio.rgba_to_c15(p) for p in png['pixels']])
    else:
        rowb = im['w'] * 2
        out = bytearray()
        for j in range(im['h']):
            for p in png['pixels'][j * wpx:(j + 1) * wpx]:
                out += bytes(p[:3])
            out += bytes.fromhex(m['row_pad'][j])
        pix = bytes(out[:rowb * im['h']])
    out = bytearray(struct.pack('<2I', 0x10, m['flags']))
    if m['flags'] & 8:
        c = clut
        blk = struct.pack('<I4H', c['len'], c['x'], c['y'], c['w'], c['h']) + \
            struct.pack('<%dH' % len(c['words']), *c['words'])
        out += blk + b'\0' * max(0, c['len'] - len(blk))
    out += struct.pack('<I4H', im['len'], im['x'], im['y'], im['w'], im['h']) + pix
    out += bytes.fromhex(m['tail'])
    return bytes(out)


def roundtrip_test(data, game):
    import sys
    return generic_roundtrip(sys.modules[__name__], data, game)
