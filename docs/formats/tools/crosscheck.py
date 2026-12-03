"""Cross-check the Python reference codecs against another implementation of the same sidecar
format (e.g. SFStudio's C# runner): Python decode -> other encode, other decode -> Python encode.

  python docs/formats/tools/crosscheck.py RUNNER.exe GAME SOURCE... [--every N]
RUNNER must accept 'decode CODEC GAME FILE OUTDIR STEM' and 'encode CODEC GAME DIR STEM OUTFILE'.
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import roundtrip  # noqa: E402
from sfassets import codecs  # noqa: E402


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('runner')
    ap.add_argument('game')
    ap.add_argument('sources', nargs='+')
    ap.add_argument('--every', type=int, default=1, help='check every Nth unique member')
    a = ap.parse_args(argv)
    seen, stats, n = set(), {}, 0
    for path, data in roundtrip.walk_sources(a.sources):
        name = path.split('/')[-1]
        m = codecs.detect(name, data, a.game)
        if not m or isinstance(data, dict):
            continue
        key = (name, codecs.sha1(data))
        if key in seen:
            continue
        seen.add(key)
        n += 1
        if n % a.every:
            continue
        t = tempfile.mkdtemp(prefix='sfx_')
        try:
            src = os.path.join(t, 'in.bin')
            open(src, 'wb').write(data)
            m.decode(data, a.game, os.path.join(t, 'py'), 'm')
            r1 = subprocess.run([a.runner, 'encode', m.KIND, a.game, os.path.join(t, 'py'), 'm', os.path.join(t, 'o1')],
                                capture_output=True, text=True)
            r2 = subprocess.run([a.runner, 'decode', m.KIND, a.game, src, os.path.join(t, 'cs'), 'm'], capture_output=True, text=True)
            o1 = open(os.path.join(t, 'o1'), 'rb').read() if r1.returncode == 0 else None
            o2 = m.encode(os.path.join(t, 'cs', 'm.%s.json' % m.KIND), a.game) if r2.returncode == 0 else None
            ok = o1 == data and o2 == data
            s = stats.setdefault(m.KIND, [0, 0])
            s[0 if ok else 1] += 1
            if not ok and s[1] <= 3:
                print('MISMATCH', m.KIND, path, (r1.stderr or r2.stderr)[:200], o1 == data, o2 == data)
        finally:
            shutil.rmtree(t, ignore_errors=True)
    for k, (ok, bad) in sorted(stats.items()):
        print('%s: %d both ways exact, %d mismatch' % (k, ok, bad))


if __name__ == '__main__':
    main()
