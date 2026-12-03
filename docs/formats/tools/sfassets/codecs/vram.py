"""Level texture memory: VLF.RFF (resident pages + CLUT strip), VRAM.HOG members TPnn.BIN
(one raw texture page) and ZCLUT.BIN (CLUT strip) <-> PNG (docs/formats/VRAM.md).

A page is 64 x 256 halfwords. It is written as a 128 x 256 indexed PNG (8-bit texels) whose
palette is the CLUT row named in the sidecar ('clut_row', default 0, CLUT strip at
(768, 480)); indices are what the GPU reads, so any palette-preserving editor keeps them
exactly. Set 'texel_bits': 4 in the sidecar before decoding to get a 256 x 256 4-bit view
(index = nibble, palette = first 16 entries of the row). The CLUT strip is a 256 x 32 RGBA
PNG (STP mapping as in mediaio).

Adding a texture: a page area that no polygon samples can be reused. Use
'python -m sfassets.codecs.vram free LEVELDIR' (see docs/formats/VRAM.md, 'Adding textures')
to list unsampled rectangles per page; draw into that area of the page PNG and point the
model's UVs / tpage / CLUT at it (models codecs keep tpage and CLUT words editable).
"""
import os
import struct

from . import mediaio as mio
from . import write_sidecar, read_sidecar, side_path, generic_roundtrip

KIND = 'vram'
PAGE = 32768
CLUT = 16384


def match(name, data, game):
    if isinstance(data, dict):
        return False
    u = name.upper()
    if u.startswith('TP') and u.endswith('.BIN') and len(data) == PAGE:
        return True
    if u.startswith('ZCLUT') and len(data) == CLUT:
        return True
    if u.startswith('VLF') and len(data) >= 4 + CLUT:
        n = bin(struct.unpack_from('<I', data)[0]).count('1')
        return len(data) >= 4 + n * PAGE + CLUT
    return False


def page_xy(i):
    """VLF bit i -> VRAM x, y (pages 0-5 / 16-21 are alternates placed at +6)."""
    p = i + 6 if (i & 15) < 6 else i
    return (p & 15) * 64, 256 if p >= 16 else 0


def _write_page(path, blob, pal_words, bits=8):
    if bits == 4:
        idx = []
        for b in blob:
            idx += (b & 15, b >> 4)
        mio.write_png_indexed(path, 256, 256, idx, [mio.c15_to_rgba(v) for v in pal_words[:16]])
    else:
        mio.write_png_indexed(path, 128, 256, list(blob), [mio.c15_to_rgba(v) for v in pal_words[:256]])


def _read_page(path, bits=8):
    png = mio.read_png(path)
    w = 256 if bits == 4 else 128
    if (png['w'], png['h']) != (w, 256):
        raise ValueError('%s: a page is %dx256' % (path, w))
    if png['indices'] is None:
        raise ValueError('%s: keep the page PNG indexed (palette mode); pages are shared by '
                         'many CLUTs so colours cannot be mapped back' % path)
    idx = png['indices']
    if bits == 4:
        return bytes((idx[i] & 15) | (idx[i + 1] & 15) << 4 for i in range(0, len(idx), 2))
    return bytes(idx)


def _clut_png(path, blob):
    words = struct.unpack('<%dH' % (len(blob) // 2), blob)
    mio.write_png_rgba(path, 256, len(words) // 256, [mio.c15_to_rgba(v) for v in words])


def _clut_read(path):
    png = mio.read_png(path)
    return struct.pack('<%dH' % len(png['pixels']), *[mio.rgba_to_c15(p) for p in png['pixels']])


def decode(data, game, outdir, name, clut=None, clut_row=0, bits=8):
    os.makedirs(outdir, exist_ok=True)
    u = name.upper()
    meta = {'clut_row': clut_row, 'texel_bits': bits}
    if len(data) == PAGE and not u.startswith('VLF'):
        meta['type'] = 'page'
        pal = struct.unpack_from('<256H', clut, clut_row * 512) if clut else [i * 0x421 // 8 for i in range(256)]
        meta['png'] = name + '.png'
        _write_page(os.path.join(outdir, meta['png']), data, pal, bits)
    elif len(data) == CLUT and not u.startswith('VLF'):
        meta['type'] = 'clut'
        meta['png'] = name + '.png'
        _clut_png(os.path.join(outdir, meta['png']), data)
    else:
        meta['type'] = 'vlf'
        mask = struct.unpack_from('<I', data)[0]
        pages = [i for i in range(32) if mask >> i & 1]
        o = 4 + len(pages) * PAGE
        cl = data[o:o + CLUT]
        meta.update(mask=mask, clut_png=name + '_ZCLUT.png', tail=data[o + CLUT:].hex(), pages=[])
        _clut_png(os.path.join(outdir, meta['clut_png']), cl)
        pal = struct.unpack_from('<256H', cl, clut_row * 512)
        for k, i in enumerate(pages):
            x, y = page_xy(i)
            fn = '%s_P%02d.png' % (name, i)
            _write_page(os.path.join(outdir, fn), data[4 + k * PAGE:4 + (k + 1) * PAGE], pal, bits)
            meta['pages'].append({'bit': i, 'vram_x': x, 'vram_y': y, 'png': fn})
    return write_sidecar(outdir, name, KIND, meta)


def encode(sidecar, game):
    m = read_sidecar(sidecar)
    bits = m.get('texel_bits', 8)
    if m['type'] == 'page':
        return _read_page(side_path(m, m['png']), bits)
    if m['type'] == 'clut':
        return _clut_read(side_path(m, m['png']))
    out = bytearray(struct.pack('<I', m['mask']))
    for p in m['pages']:
        out += _read_page(side_path(m, p['png']), bits)
    out += _clut_read(side_path(m, m['clut_png']))
    out += bytes.fromhex(m['tail'])
    return bytes(out)


def roundtrip_test(data, game, name='TP06.BIN'):
    import sys
    return generic_roundtrip(sys.modules[__name__], data, game, name)
