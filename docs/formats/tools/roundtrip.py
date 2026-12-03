"""Acceptance test for the sfassets codecs: decode -> encode (no edits) must give the original
bytes for every leaf file of every supported type.

Usage:
  python docs/formats/tools/roundtrip.py GAME SOURCE [SOURCE ...] [--md OUT.md] [--only tim,anim]
    GAME   sf1 | sf2 | sf3
    SOURCE a disc image (.bin), an extracted disc folder, or single files (FOG/HOG/RFF/leaf)
Walks FOG -> RFF (DLF sections / SLF banks / VLF) -> HOG members (recursively, incl. the HOGs
embedded in the executable), pairs sound bank VH+VB, and runs each codec's roundtrip_test.
Prints pass / fail counts per codec (and the first failures).
"""
import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fog  # noqa: E402
import hog  # noqa: E402
import rff  # noqa: E402
from sfassets import codecs  # noqa: E402


def hog_members(path, data, depth=0):
    try:
        _, blocks = hog.parse(data)
    except Exception:
        yield path, data
        return
    if not blocks:
        return
    for nm, st, sz in blocks:
        blob = data[st:st + max(0, sz)]
        p = path + '/' + nm
        if depth < 3 and nm.upper().endswith('.HOG'):
            yield from hog_members(p, blob, depth + 1)
        else:
            yield p, blob


def rff_members(path, name, d):
    kind = name.upper()[:3]
    if kind == 'DLF':
        h, secs = rff.dlf_sections(d)
        for nm, s, e in secs:
            if nm.endswith('.hog') and nm != 'menudir.hog':
                yield from hog_members(path + '/' + nm, d[s:e], 1)
            else:
                yield path + '/' + nm, d[s:e]
    elif kind == 'SLF':
        for nm, s, e, blocks in rff.slf_sections(d):
            if not blocks:
                yield path + '/' + nm + '.MMD', d[s:e]
            for bn, bs, bz in blocks:
                yield path + '/' + bn, d[s + bs:s + bs + min(bz, e - s - bs)]
    else:
        yield path, d


def leaves_of_file(path, name, data):
    u = name.upper()
    if u.endswith('.FOG'):
        for nm, blob in fog.members(data):
            yield from leaves_of_file(path + '/' + nm, nm, blob)
    elif u.endswith('.RFF'):
        yield from rff_members(path, name, data)
    elif u.endswith('.HOG') or u.endswith('.DUM'):
        if u.endswith('.DUM'):
            return
        yield from hog_members(path, data)
    elif u.startswith(('SCUS', 'SLUS')):
        yield path, data
        for off, bl in hog.scan(data):
            try:
                end = off + bl[-1][1] + bl[-1][2]
            except Exception:
                continue
            yield from hog_members('%s@0x%X' % (path, off), data[off:off + min(len(data) - off, end)])
    else:
        yield path, data


def walk_sources(sources):
    for src in sources:
        if os.path.isdir(src):
            for root, _, files in os.walk(src):
                for f in sorted(files):
                    u = f.upper()
                    if u.endswith(('.STR', '.XA', '.DAT')) and os.path.getsize(os.path.join(root, f)) > 4 << 20:
                        continue
                    p = os.path.join(root, f)
                    yield from leaves_of_file(os.path.relpath(p, src), f, open(p, 'rb').read())
        elif src.lower().endswith('.bin') and os.path.getsize(src) > 100 << 20:
            import psxdisc
            disc = psxdisc.Disc(src)
            for path, lba, size, isdir, form2 in disc.walk():
                if isdir or form2 or path.upper().endswith(('.STR', '.XA')) or size > 16 << 20:
                    continue
                yield from leaves_of_file(path, os.path.basename(path), disc.read(lba, size))
        else:
            yield from leaves_of_file(os.path.basename(src), os.path.basename(src), open(src, 'rb').read())


def pair_banks(items):
    """Group VH+VB with the same stem inside the same container into one dict item."""
    vh, vb, rest = {}, {}, []
    for p, d in items:
        u = p.upper()
        if u.endswith('.VH'):
            vh[p[:-3]] = d
        elif u.endswith('.VB'):
            vb[p[:-3]] = d
        else:
            rest.append((p, d))
    # SLF: VB and VH sit in different HOGs of the same SLF (hog0/hog1) - match by stem name
    by_stem = {}
    for k, d in vb.items():
        by_stem.setdefault((os.path.dirname(k), os.path.basename(k)), d)
    for k, d in vh.items():
        b = vb.get(k)
        if b is None:
            parent = os.path.dirname(k)
            b = next((v for (dn, bn), v in by_stem.items()
                      if bn == os.path.basename(k) and dn.split('/')[:-1] == parent.split('/')[:-1]), None)
        if b is None:
            b = next((v for (dn, bn), v in by_stem.items() if bn == os.path.basename(k)), None)
        rest.append((k + '.VH+VB', {'VH': d, 'VB': b} if b is not None else d))
    return rest


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('game', choices=codecs.GAMES)
    ap.add_argument('sources', nargs='+')
    ap.add_argument('--only')
    ap.add_argument('--md')
    ap.add_argument('--show', type=int, default=5)
    a = ap.parse_args(argv)
    only = set(a.only.split(',')) if a.only else None
    mods = [m for m in codecs.all_codecs() if not only or m.KIND in only]
    stats = {}
    seen = set()
    items = pair_banks(walk_sources(a.sources))
    for path, data in items:
        name = path.split('/')[-1]
        key = (name, codecs.sha1(b''.join(data.values()) if isinstance(data, dict) else data))
        if key in seen:
            continue
        seen.add(key)
        mod = None
        for m in mods:
            try:
                if m.match(name, data, a.game):
                    mod = m
                    break
            except Exception:
                pass
        if not mod:
            continue
        st = stats.setdefault(mod.KIND, {'pass': 0, 'fail': 0, 'err': 0, 'notes': []})
        try:
            ok, det = mod.roundtrip_test(data, a.game, name) if 'name' in mod.roundtrip_test.__code__.co_varnames \
                else mod.roundtrip_test(data, a.game)
        except Exception as e:  # noqa: BLE001
            ok, det = None, '%s: %s' % (type(e).__name__, e)
        if ok:
            st['pass'] += 1
        else:
            st['fail' if ok is False else 'err'] += 1
            if len(st['notes']) < a.show:
                st['notes'].append('%s: %s' % (path, det))
    lines = ['| codec | exact | differ | error |', '|---|---|---|---|']
    for k in sorted(stats):
        s = stats[k]
        lines.append('| %s | %d | %d | %d |' % (k, s['pass'], s['fail'], s['err']))
    print('\n'.join(lines))
    for k in sorted(stats):
        for n in stats[k]['notes']:
            print('  %s: %s' % (k, n))
    if a.md:
        with open(a.md, 'a') as f:
            f.write('\n### %s: %s\n\n' % (a.game, ', '.join(os.path.basename(s.rstrip('/\\')) for s in a.sources)))
            f.write('\n'.join(lines) + '\n')
            for k in sorted(stats):
                for n in stats[k]['notes']:
                    f.write('- %s: %s\n' % (k, n.replace('\\', '/')))


if __name__ == '__main__':
    main()
