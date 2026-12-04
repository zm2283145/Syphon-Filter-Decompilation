"""PNG and WAV readers/writers and PS1 colour conversion shared by the codecs (stdlib only)."""
import struct
import zlib

# ------------------------------------------------------------------ PS1 15-bit colour
# Mapping used by every image codec (exact both ways for unedited data):
#   0x0000                -> (0,0,0,0)       fully transparent (the GPU skips it)
#   STP bit set           -> alpha 128       semi-transparent / "opaque black" 0x8000
#   otherwise             -> alpha 255
# Back: alpha < 64 -> 0x0000; 64..191 -> STP set; >= 192 -> STP clear, except that an
# opaque pure black (which would become 0x0000 = transparent) is written as 0x8000.


def c15_to_rgba(c):
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    a = 0 if c == 0 else (128 if c & 0x8000 else 255)
    return (r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2, a)


def rgba_to_c15(p):
    r, g, b = p[0] >> 3, p[1] >> 3, p[2] >> 3
    a = p[3] if len(p) > 3 else 255
    if a < 64:
        return 0
    c = r | g << 5 | b << 10
    if a < 192:
        return c | 0x8000
    return c if c else 0x8000


# ------------------------------------------------------------------ PNG

def _chunk(t, d):
    c = t + d
    return struct.pack('>I', len(d)) + c + struct.pack('>I', zlib.crc32(c) & 0xffffffff)


def write_png_rgba(path, w, h, pixels):
    """pixels: flat list of (r,g,b,a), row-major."""
    raw = bytearray()
    for j in range(h):
        raw.append(0)
        for p in pixels[j * w:(j + 1) * w]:
            raw += bytes(p[:4])
    _write(path, struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0), bytes(raw))


def write_png_indexed(path, w, h, indices, palette):
    """indices: flat list; palette: list of (r,g,b,a), at most 256 entries."""
    raw = bytearray()
    for j in range(h):
        raw.append(0)
        raw += bytes(indices[j * w:(j + 1) * w])
    plte = b''.join(bytes(p[:3]) for p in palette)
    trns = bytes(p[3] for p in palette)
    _write(path, struct.pack('>IIBBBBB', w, h, 8, 3, 0, 0, 0), bytes(raw),
           [(b'PLTE', plte), (b'tRNS', trns)])


def _write(path, ihdr, raw, extra=()):
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + _chunk(b'IHDR', ihdr))
        for t, d in extra:
            f.write(_chunk(t, d))
        f.write(_chunk(b'IDAT', zlib.compress(raw, 6)) + _chunk(b'IEND', b''))


def read_png(path):
    """Returns dict(w, h, indices or None, palette or None, pixels=[(r,g,b,a)...]).
    Supports every non-interlaced colour type / bit depth; 16-bit samples are reduced to 8."""
    d = open(path, 'rb').read()
    if d[:8] != b'\x89PNG\r\n\x1a\n':
        raise ValueError('%s: not a PNG' % path)
    o = 8
    idat = bytearray()
    plte = trns = None
    while o < len(d):
        ln, t = struct.unpack_from('>I4s', d, o)
        body = d[o + 8:o + 8 + ln]
        o += 12 + ln
        if t == b'IHDR':
            w, h, depth, ctype, _, _, lace = struct.unpack('>IIBBBBB', body)
        elif t == b'PLTE':
            plte = body
        elif t == b'tRNS':
            trns = body
        elif t == b'IDAT':
            idat += body
        elif t == b'IEND':
            break
    if lace:
        raise ValueError('%s: interlaced PNG not supported, save it non-interlaced' % path)
    chans = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    bpp_bits = chans * depth
    stride = (w * bpp_bits + 7) // 8
    bpp = max(1, bpp_bits // 8)
    raw = zlib.decompress(bytes(idat))
    rows = []
    prev = bytearray(stride)
    p = 0
    for _ in range(h):
        ft = raw[p]
        line = bytearray(raw[p + 1:p + 1 + stride])
        p += 1 + stride
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if ft == 1:
                line[i] = (line[i] + a) & 255
            elif ft == 2:
                line[i] = (line[i] + b) & 255
            elif ft == 3:
                line[i] = (line[i] + ((a + b) >> 1)) & 255
            elif ft == 4:
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(bytes(line))
        prev = line

    def samples(line):
        if depth == 8:
            return list(line)
        if depth == 16:
            return [line[i] for i in range(0, len(line), 2)]
        out = []
        per = 8 // depth
        mask = (1 << depth) - 1
        for b in line:
            for k in range(per):
                out.append((b >> (8 - depth * (k + 1))) & mask)
        return out

    res = {'w': w, 'h': h, 'indices': None, 'palette': None}
    pix = []
    if ctype == 3:
        pal = [tuple(plte[i:i + 3]) + ((trns[i // 3] if trns and i // 3 < len(trns) else 255),)
               for i in range(0, len(plte), 3)]
        idx = []
        for r in rows:
            idx += samples(r)[:w]
        res['indices'] = idx
        res['palette'] = pal
        pix = [pal[i] if i < len(pal) else (0, 0, 0, 255) for i in idx]
    else:
        scale = {1: 255, 2: 85, 4: 17}.get(depth, 1)
        key = None
        if trns and ctype in (0, 2):
            key = struct.unpack('>%dH' % (len(trns) // 2), trns)
        for r in rows:
            s = samples(r)
            for x in range(w):
                v = s[x * chans:(x + 1) * chans]
                if ctype == 0:
                    g = v[0] * scale
                    a = 0 if key and v[0] == (key[0] if depth < 16 else key[0] >> 8) else 255
                    pix.append((g, g, g, a))
                elif ctype == 4:
                    pix.append((v[0], v[0], v[0], v[1]))
                elif ctype == 2:
                    pix.append((v[0], v[1], v[2], 255))
                else:
                    pix.append(tuple(v))
    res['pixels'] = pix
    return res


# ------------------------------------------------------------------ WAV

def write_wav(path, pcm, rate, unity=60, loop=None, channels=1):
    data = struct.pack('<%dh' % len(pcm), *pcm)
    chunks = [b'fmt ' + struct.pack('<IHHIIHH', 16, 1, channels, rate, rate * 2 * channels, 2 * channels, 16),
              b'data' + struct.pack('<I', len(data)) + data]
    if loop is not None and loop < len(pcm):
        period = int(round(1e9 / max(rate, 1)))
        smpl = struct.pack('<9I', 0, 0, period, unity, 0, 0, 0, 1, 0)
        smpl += struct.pack('<6I', 0, 0, loop, len(pcm) // channels - 1, 0, 0)
        chunks.append(b'smpl' + struct.pack('<I', len(smpl)) + smpl)
    body = b'WAVE' + b''.join(chunks)
    with open(path, 'wb') as f:
        f.write(b'RIFF' + struct.pack('<I', len(body)) + body)


def read_wav(path):
    """Returns (mono pcm list of int16, rate, loop_start or None, unity note or None).
    Accepts 8/16/24/32-bit PCM and 32-bit float, any channel count (mixed down to mono)."""
    d = open(path, 'rb').read()
    if d[:4] != b'RIFF' or d[8:12] != b'WAVE':
        raise ValueError('%s: not a WAV' % path)
    o = 12
    fmt = data = None
    loop = unity = None
    while o + 8 <= len(d):
        t, ln = struct.unpack_from('<4sI', d, o)
        body = d[o + 8:o + 8 + ln]
        o += 8 + ln + (ln & 1)
        if t == b'fmt ':
            fmt = struct.unpack_from('<HHIIHH', body)
        elif t == b'data':
            data = body
        elif t == b'smpl' and len(body) >= 36:
            unity = struct.unpack_from('<I', body, 12)[0]
            if struct.unpack_from('<I', body, 28)[0] and len(body) >= 60:
                loop = struct.unpack_from('<I', body, 44)[0]
    tag, ch, rate, _, align, bits = fmt
    if tag == 0xFFFE:
        tag = 3 if bits == 32 and data and False else 1
    n = len(data) // align
    out = []
    w = bits // 8
    for i in range(n):
        acc = 0
        for c in range(ch):
            s = data[i * align + c * w:i * align + (c + 1) * w]
            if tag == 3:
                v = int(max(-1.0, min(1.0, struct.unpack('<f', s)[0])) * 32767)
            elif w == 1:
                v = (s[0] - 128) << 8
            else:
                v = int.from_bytes(s, 'little', signed=True) >> (bits - 16)
            acc += v
        out.append(max(-32768, min(32767, acc // ch)))
    return out, rate, loop, unity
