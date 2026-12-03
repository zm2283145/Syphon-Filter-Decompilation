"""Syphon Filter sound banks -> WAV / MIDI / JSON - see docs/formats/AUDIO.md (SF1) and
docs/formats/SOUND.md (SF2/SF3).

Inputs are the members split out of SLF.RFF by rff.py (or BEEPSX.* / XLOAD.HOG members):
  SF1      NAME.VH  Eidetic-prefixed Sony VAB header  + NAME.VB body
           MI.MMD / midi section: Eidetic block around a Sony SEQ or SEP ('pQES')
  SF2/SF3  NAME.VH  989snd 'SBNK' bank header          + NAME.VB body
           MI.MMD / midi section: 989snd 'MMID' collection of 'MID ' streams

Usage:
  python docs/formats/tools/sound.py bank NAME.VH NAME.VB -o OUTDIR    WAV per sample + bank.json
  python docs/formats/tools/sound.py midi MI.MMD -o OUTDIR             standard MIDI files
  python docs/formats/tools/sound.py info NAME.VH|MI.MMD               JSON to stdout
WAV files carry a 'smpl' chunk (unity note = the tone's centre note, loop points from the
ADPCM loop flags). Sample rate: 44100 Hz shifted from the centre note to the tone's key
when the tone maps a single key (sound effects), otherwise 44100 Hz. Stdlib only.
"""
import argparse
import json
import os
import struct
import sys

FILT = [(0, 0), (60, 0), (115, -52), (98, -55), (122, -60)]


def adpcm_decode(vb, off, limit=None):
    """Decode SPU ADPCM from off until a block with the end flag (bit 0).
    Returns (pcm samples, loop_start sample or None, looped flag, bytes used)."""
    out = []
    s1 = s2 = 0
    loop = None
    looped = False
    o = off
    end = len(vb) if limit is None else min(len(vb), limit)
    while o + 16 <= end:
        hdr, fl = vb[o], vb[o + 1]
        sh, f = hdr & 0x0F, (hdr >> 4) & 0x07
        if f > 4:
            f = 0
        if sh > 12:
            sh = 9
        k0, k1 = FILT[f]
        if fl & 4 and loop is None:
            loop = len(out)
        for i in range(14):
            b = vb[o + 2 + i]
            for nib in (b & 0x0F, b >> 4):
                v = nib - 16 if nib & 8 else nib
                v = (v << 12) >> sh
                v += (s1 * k0 + s2 * k1 + 32) >> 6
                v = max(-32768, min(32767, v))
                s2, s1 = s1, v
                out.append(v)
        o += 16
        if fl & 1:
            looped = bool(fl & 2)
            break
    return out, loop, looped, o - off


def write_wav(path, pcm, rate, unity=60, fine=0, loop=None):
    data = struct.pack('<%dh' % len(pcm), *pcm)
    chunks = [b'fmt ' + struct.pack('<IHHIIHH', 16, 1, 1, rate, rate * 2, 2, 16),
              b'data' + struct.pack('<I', len(data)) + data]
    if loop is not None and loop < len(pcm):
        period = int(round(1e9 / rate))
        smpl = struct.pack('<9I', 0, 0, period, unity, 0, 0, 0, 1, 0)
        smpl += struct.pack('<6I', 0, 0, loop, len(pcm) - 1, 0, 0)
        chunks.append(b'smpl' + struct.pack('<I', len(smpl)) + smpl)
    body = b'WAVE' + b''.join(chunks)
    with open(path, 'wb') as f:
        f.write(b'RIFF' + struct.pack('<I', len(body)) + body)


def tone_rate(center, fine, lo, hi):
    if lo == hi:
        return int(round(44100 * 2 ** ((lo - center - fine / 128.0) / 12.0)))
    return 44100


# --------------------------------------------------------------------------- SF2/SF3 SBNK

def parse_sbnk(vh):
    if vh[:4] != b'SBNK':
        raise ValueError('not an SBNK bank')
    nsnd, nprog, ntone, nsmp = struct.unpack_from('<4h', vh, 0x18)
    o_snd, o_prog, o_tone = struct.unpack_from('<3I', vh, 0x20)
    bank = {'format': 'SBNK', 'version': struct.unpack_from('>I', vh, 4)[0],
            'name': vh[0x0C:0x10].decode('latin1'), 'bank_num': vh[0x10],
            'volume': vh[0x12], 'num_samples': nsmp,
            'vb_size': struct.unpack_from('<I', vh, 0x30)[0], 'raw_34_40': vh[0x34:0x40].hex()}
    snds = []
    for i in range(nsnd):
        o = o_snd + 36 * i
        r = vh[o:o + 36]
        snds.append({'index': i, 'type': struct.unpack_from('<i', r, 0)[0],
                     'bank': r[4:8].decode('latin1', 'replace'), 'bank2': r[8:12].decode('latin1', 'replace'),
                     'b0c': r[0x0C], 'program': r[0x0D], 'note': r[0x0E], 'note_default': r[0x0F],
                     'fine': r[0x10], 'fine_default': r[0x11], 'volume': r[0x12], 'volume_default': r[0x13],
                     'pan': struct.unpack_from('<h', r, 0x14)[0], 'pan_default': struct.unpack_from('<h', r, 0x16)[0],
                     'b18': r[0x18], 'raw_19_24': r[0x19:0x24].hex()})
    progs = []
    for i in range(nprog):
        n, vol, pad, toff = struct.unpack_from('<BBHI', vh, o_prog + 8 * i)
        progs.append({'index': i, 'num_tones': n, 'volume': vol, 'raw2': pad,
                      'first_tone': (toff - o_tone) // 24})
    tones = []
    for i in range(ntone):
        o = o_tone + 24 * i
        (pri, vol, cn, cf, pan, lo, hi, pbl, pbh, a1, a2, fl, r10, vag) = struct.unpack_from('<BBBBhBBbbHHHII', vh, o)
        tones.append({'index': i, 'priority': pri, 'volume': vol, 'center_note': cn, 'center_fine': cf,
                      'pan': pan, 'key_lo': lo, 'key_hi': hi, 'pb_lo': pbl, 'pb_hi': pbh,
                      'adsr1': '0x%04x' % a1, 'adsr2': '0x%04x' % a2, 'flags': '0x%04x' % fl,
                      'raw10': r10, 'vag_offset': vag})
    bank.update(sounds=snds, programs=progs, tones=tones)
    return bank


# --------------------------------------------------------------------------- SF1 VAB

def parse_vab(vh):
    tag, evoff, vabid, nev = struct.unpack_from('<4sIiB', vh, 0)
    if vh[0x10:0x12] != b'\xee\xee' and vh[:4] != b'pBAV':
        raise ValueError('not an SF1 VAB header')
    ps, ts, vs = struct.unpack_from('<3H', vh, 0x12)
    bank = {'format': 'VAB', 'name': tag.decode('latin1', 'replace'), 'event_table': evoff,
            'vab_id': vabid, 'num_events': nev, 'programs_n': ps, 'tones_n': ts, 'vags_n': vs,
            'volume': vh[0x18], 'pan': vh[0x19]}
    progs = []
    for p in range(128):
        nt, pv, pr, pm, pp = struct.unpack_from('<5B', vh, 0x20 + 16 * p)
        if nt and len(progs) < ps:
            progs.append({'index': p, 'num_tones': nt, 'volume': pv, 'priority': pr, 'mode': pm, 'pan': pp})
    tones = []
    for pi, p in enumerate(progs):
        for t in range(p['num_tones']):
            o = 0x820 + pi * 512 + 32 * t
            (pri, mode, vol, pan, cn, cf, lo, hi) = struct.unpack_from('<8B', vh, o)
            a1, a2, prog, vag = struct.unpack_from('<HHhh', vh, o + 16)
            tones.append({'program': p['index'], 'tone': t, 'priority': pri, 'mode': mode, 'volume': vol,
                          'pan': pan, 'center_note': cn, 'center_fine': cf, 'key_lo': lo, 'key_hi': hi,
                          'pb_lo': vh[o + 12], 'pb_hi': vh[o + 13],
                          'adsr1': '0x%04x' % a1, 'adsr2': '0x%04x' % a2, 'vag': vag})
    vt = 0x820 + ps * 512
    sizes = [struct.unpack_from('<H', vh, vt + 2 * i)[0] * 8 for i in range(vs + 1)]
    offs, acc = [], 0
    for i in range(1, vs + 1):          # entry 0 is unused
        offs.append(acc)
        acc += sizes[i]
    bank['vag_offsets'] = offs
    bank['vag_sizes'] = sizes[1:vs + 1]
    events = []
    if 0 < evoff < len(vh):
        for i in range(nev):
            r = vh[evoff + 24 * i:evoff + 24 * i + 24]
            if len(r) < 24:
                break
            events.append({'index': i, 'type': struct.unpack_from('<H', r, 0)[0] & 0x1F,
                           'program': r[5], 'tone': r[7], 'note': r[8], 'volume': r[0x0C],
                           'pan': struct.unpack_from('<H', r, 0x0E)[0],
                           'raw': r.hex()})
    bank.update(programs=progs, tones=tones, events=events)
    return bank


def parse_bank(vh):
    return parse_sbnk(vh) if vh[:4] == b'SBNK' else parse_vab(vh)


def extract_bank(vh, vb, outdir):
    bank = parse_bank(vh)
    os.makedirs(outdir, exist_ok=True)
    name = bank['name'].strip('\0') or 'bank'
    samples = {}
    if bank['format'] == 'SBNK':
        for t in bank['tones']:
            samples.setdefault(t['vag_offset'], t)
        o = 0                       # unreferenced samples: split the body at end-flag blocks
        while o + 16 <= len(vb):
            if vb[o + 1] == 7 or (vb[o + 1] & 1 and not any(vb[o + 2:o + 16])):
                o += 16                 # silent end/loop terminator block between samples
                continue
            used = adpcm_decode(vb, o)[3]
            if any(vb[o:o + used]):
                samples.setdefault(o, {'center_note': 60, 'center_fine': 0, 'key_lo': 0, 'key_hi': 127,
                                       'unreferenced': True})
            o += used
    else:
        for i, off in enumerate(bank['vag_offsets']):
            t = next((x for x in bank['tones'] if x['vag'] == i + 1), None)
            samples.setdefault(off, t or {'center_note': 60, 'center_fine': 0, 'key_lo': 0, 'key_hi': 127})
    written = []
    for n, off in enumerate(sorted(samples)):
        t = samples[off]
        if off >= len(vb):
            continue
        pcm, loop, looped, used = adpcm_decode(vb, off)
        rate = tone_rate(t['center_note'], t['center_fine'], t['key_lo'], t['key_hi'])
        fn = '%s_%03d_%06x.wav' % (name, n, off)
        write_wav(os.path.join(outdir, fn), pcm, rate, t['center_note'], 0, loop if looped else None)
        written.append({'file': fn, 'vb_offset': off, 'bytes': used, 'samples': len(pcm),
                        'rate': rate, 'loop_start': loop if looped else None})
    bank['wav'] = written
    with open(os.path.join(outdir, name + '.json'), 'w') as f:
        json.dump(bank, f, indent=1)
    return bank


# --------------------------------------------------------------------------- MIDI

def track_len(d, o):
    """Length of an SMF-style event stream (delta + events, running status) up to FF 2F 00."""
    st = o
    run = 0
    while o < len(d):
        while d[o] & 0x80:      # delta time
            o += 1
        o += 1
        b = d[o]
        if b == 0xFF:
            t = d[o + 1]
            o += 2
            ln = 0
            while d[o] & 0x80:
                ln = (ln << 7) | (d[o] & 0x7F)
                o += 1
            ln = (ln << 7) | d[o]
            o += 1 + ln
            if t == 0x2F:
                return o - st
            continue
        if b in (0xF0, 0xF7):
            o += 1
            while d[o] != 0xF7:
                o += 1
            o += 1
            continue
        if b & 0x80:
            run = b
            o += 1
        o += 1 if (run & 0xF0) in (0xC0, 0xD0) else 2
    return o - st


def vlq(n):
    b = [n & 0x7F]
    n >>= 7
    while n:
        b.append(0x80 | (n & 0x7F))
        n >>= 7
    return bytes(reversed(b))


def reencode(d):
    """Copy an event stream into strict SMF form: SysEx 'F0 .. F7' (stored without a length
    byte by 989snd) gets its VLQ length, and the status byte is repeated after meta/SysEx
    events (which cancel running status in SMF)."""
    o, run, out, need = 0, 0, bytearray(), False
    while o < len(d):
        s = o
        while d[o] & 0x80:
            o += 1
        o += 1
        out += d[s:o]
        b = d[o]
        if b == 0xFF:
            s = o
            o += 2
            ln = 0
            while d[o] & 0x80:
                ln = (ln << 7) | (d[o] & 0x7F)
                o += 1
            ln = (ln << 7) | d[o]
            o += 1 + ln
            out += d[s:o]
            need = True
            if d[s + 1] == 0x2F:
                break
            continue
        if b in (0xF0, 0xF7):
            e = d.index(b'\xf7', o + 1)
            body = d[o + 1:e + 1]
            out += bytes([0xF0]) + vlq(len(body)) + body
            o = e + 1
            need = True
            continue
        if b & 0x80:
            run = b
            o += 1
            out.append(run)
        elif need:
            out.append(run)
        need = False
        n = 1 if (run & 0xF0) in (0xC0, 0xD0) else 2
        out += d[o:o + n]
        o += n
    return bytes(out)


def smf(division, events, tempo=None):
    trk = b''
    if tempo is not None:
        trk += b'\x00\xff\x51\x03' + struct.pack('>I', tempo)[1:]
    trk += reencode(events)
    if not trk.endswith(b'\xff\x2f\x00'):
        trk += b'\x00\xff\x2f\x00'
    return (b'MThd' + struct.pack('>IHHH', 6, 0, 1, division) +
            b'MTrk' + struct.pack('>I', len(trk)) + trk)


def parse_midi(d):
    """Returns (info, [(file name, SMF bytes)])."""
    out = []
    if d[:4] == b'MMID':
        cnt = d[7]
        info = {'format': 'MMID', 'name': d[8:12].decode('latin1'), 'streams': []}
        offs = struct.unpack_from('<%dI' % cnt, d, 0x10)
        for i, bo in enumerate(offs):
            blk = d[bo:]
            if blk[:4] != b'MID ':
                continue
            data = struct.unpack_from('<I', blk, 0x18)[0]
            tempo = struct.unpack_from('<I', blk, 0x2C)[0]
            ppq = struct.unpack_from('<I', blk, 0x38)[0]
            ln = track_len(blk, data)
            info['streams'].append({'index': i, 'offset': bo, 'bank': blk[0x10:0x14].decode('latin1'),
                                    'data_offset': data, 'tempo_us': tempo, 'ppq': ppq,
                                    'volume': blk[0x3C], 'events_bytes': ln})
            out.append(('%s_%d.mid' % (info['name'], i), smf(ppq or 480, blk[data:data + ln])))
        return info, out
    if d[0x10:0x14] == b'pQES':
        sep, nseq = struct.unpack_from('<hh', d, 4)
        q = d[0x10:]
        info = {'format': 'SEP' if sep else 'SEQ', 'name': d[0:4].decode('latin1'),
                'bank': d[8:12].decode('latin1'), 'sequences': []}
        if not sep:
            res = struct.unpack_from('>H', q, 8)[0]
            tempo = int.from_bytes(q[10:13], 'big')
            ln = track_len(q, 15)
            info['sequences'].append({'resolution': res, 'tempo_us': tempo, 'rhythm': q[13:15].hex(), 'bytes': ln})
            out.append(('%s.mid' % info['name'], smf(res, q[15:15 + ln], tempo)))
        else:
            o = 6
            for i in range(nseq):
                sid, res = struct.unpack_from('>HH', q, o)
                tempo = int.from_bytes(q[o + 4:o + 7], 'big')
                size = struct.unpack_from('>I', q, o + 9)[0]
                info['sequences'].append({'id': sid, 'resolution': res, 'tempo_us': tempo,
                                          'rhythm': q[o + 7:o + 9].hex(), 'bytes': size})
                out.append(('%s_%d.mid' % (info['name'], sid), smf(res, q[o + 13:o + 13 + size], tempo)))
                o += 13 + size
        return info, out
    raise ValueError('not an MMID / SEQ / SEP block')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['bank', 'midi', 'info'])
    ap.add_argument('files', nargs='+')
    ap.add_argument('-o', '--out', default='.')
    a = ap.parse_args(argv)
    if a.cmd == 'bank':
        vh = open(a.files[0], 'rb').read()
        vb = open(a.files[1], 'rb').read()
        b = extract_bank(vh, vb, a.out)
        print('%s: %s %s, %d samples written' % (a.files[0], b['format'], b['name'], len(b['wav'])))
    elif a.cmd == 'midi':
        for f in a.files:
            info, mids = parse_midi(open(f, 'rb').read())
            os.makedirs(a.out, exist_ok=True)
            for nm, blob in mids:
                with open(os.path.join(a.out, nm), 'wb') as fo:
                    fo.write(blob)
            print('%s: %s, %d MIDI files' % (f, info['format'], len(mids)))
    else:
        for f in a.files:
            d = open(f, 'rb').read()
            try:
                info = parse_bank(d)
            except ValueError:
                info = parse_midi(d)[0]
            json.dump(info, sys.stdout, indent=1)
            sys.stdout.write('\n')


if __name__ == '__main__':
    main()
