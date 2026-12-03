"""SF1 mission text from the level-spec overlays (<LEVEL>.OVL / LEVSPEC.OVL / DLF.RFF 'overlay').

SF1 keeps briefings and objectives as C data inside the level overlay (prototype SIPHON.MAP:
`parkBriefings`, `parkObjectives`, `LevelInitObjectives`), not in the level DAT. All level
overlays load at 0x80146630, so their string pointers are absolute. Two structures are found
by shape (docs/formats/LEVEL.md "SF1 mission text"):

  briefing   { char *city; char *site; char *date_time; s32 n; char **messages; }
             messages[0] = radio message shown during the level ("INCOMING FROM ..."),
             messages[1] = mission briefing
  objectives { s32 n_goals; char **goals; s32 n_rules; char **rules; }
             goals: primary objectives ("." / "" = filled in by code); rules: "Do not ..."
             conditions. The rules list is also matched on its own (it looks like a table with
             n_rules = 0); such duplicates are dropped.

Usage:
  python docs/formats/tools/ovltext.py BIN/PARK.OVL [...] [--base 0x80146630] [--json OUT.json]
"""
import argparse
import json
import re
import struct

TIME = re.compile(r'^\d\d/\d\d \d\d:\d\d\n?$')


def cstr(d, base, a):
    o = a - base
    if not 0 <= o < len(d):
        return None
    e = d.find(b'\0', o)
    s = d[o:e if e >= 0 else len(d)]
    if all(32 <= c < 127 or c in (9, 10) for c in s):
        return s.decode('latin1')
    return None


def scan(d, base=0x80146630):
    n = len(d) // 4
    W = struct.unpack_from('<%dI' % n, d, 0)

    def isp(w):
        return base <= w < base + len(d)

    def strs(p, k):
        i = (p - base) // 4
        if (p - base) % 4 or i + k > n:
            return None
        out = [cstr(d, base, W[i + j]) if isp(W[i + j]) else None for j in range(k)]
        return None if None in out else out
    briefings, objectives = [], []
    for i in range(n - 5):
        a, b, c, k, p = W[i:i + 5]
        if all(isp(x) for x in (a, b, c, p)) and 1 <= k <= 8:
            t = cstr(d, base, c)
            if t is None or not TIME.match(t):
                continue
            msgs = strs(p, k)
            if msgs:
                briefings.append({'offset': i * 4, 'city': cstr(d, base, a), 'site': cstr(d, base, b),
                                  'date_time': t.strip(), 'messages': msgs})
    rule_lists = set()
    for i in range(n - 4):
        k1, p1, k2, p2 = W[i:i + 4]
        if 1 <= k1 <= 16 and isp(p1) and 0 <= k2 <= 16 and (k2 == 0 or isp(p2)):
            g = strs(p1, k1)
            r = strs(p2, k2) if k2 else []
            if g is not None and r is not None:
                objectives.append({'offset': i * 4, 'goals': g, 'rules': r})
                if k2:
                    rule_lists.add(p2)
    objectives = [o for o in objectives if not (o['rules'] == [] and W[o['offset'] // 4 + 1] in rule_lists)]
    return {'briefings': briefings, 'objectives': objectives}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='+')
    ap.add_argument('--base', type=lambda s: int(s, 0), default=0x80146630)
    ap.add_argument('--json')
    a = ap.parse_args(argv)
    res = {}
    for f in a.files:
        r = scan(open(f, 'rb').read(), a.base)
        res[f] = r
        print('%s: %d briefings, %d objective tables' % (f, len(r['briefings']), len(r['objectives'])))
        for b in r['briefings']:
            print('  %s / %s  %s  (%d messages)' % (b['site'], b['city'], b['date_time'], len(b['messages'])))
        for o in r['objectives']:
            print('  goals: %s' % ' | '.join(o['goals']))
            if o['rules']:
                print('  rules: %s' % ' | '.join(o['rules']))
    if a.json:
        with open(a.json, 'w') as fo:
            json.dump(res, fo, indent=1)


if __name__ == '__main__':
    main()