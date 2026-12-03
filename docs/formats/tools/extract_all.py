"""Extract everything from a Syphon Filter 1 / 2 / 3 disc image into an organised folder.

  python docs/formats/tools/extract_all.py "Syphon Filter (v1.0).bin" -o local/export
  python docs/formats/tools/extract_all.py local/assets/sf1 -o local/export      (already extracted disc)
  options: --levels PARK,PARK2   only these levels      --all-anims  animations on every character
           --no-world / --no-models / --no-sound / --no-png    skip a part

The game is detected from the executable name (SCUS_942.40 = SF1, SCUS_944.51 / 944.92 = SF2,
SCUS_946.40 = SF3). Output (everything converted with the other tools in this folder, stdlib only):

  disc/                         the ISO9660 files (when the input is an image)
  work/fogx, work/rffx          unpacked FOG / RFF containers (intermediate)
  common/png/<HOG>/             every TIM of the common HOGs (SF1 COMMON\\*.HOG; SF2/SF3 the HOGs
                                embedded in the executable, TITLE / XLOAD / MPLAYER HOGs)
  common/sound/<BANK>/          menu sound bank (BEEPSX) as WAV + JSON
  levels/<LEVEL>/world.gltf     textured world (one node per sector) + PNG pages
  levels/<LEVEL>/models/        GMD objects and object EMDs as glTF
  levels/<LEVEL>/characters/    HMD characters as skinned glTF; the player (GABE) carries every
                                player animation (all characters with --all-anims)
  levels/<LEVEL>/sound/, music/ sound banks as WAV + JSON, sequences as MIDI
  levels/<LEVEL>/png/menu/      MENU.HOG TIMs
  levels/<LEVEL>/level.json     BIN + DAT tables (level.py); SF1 also mission.json (ovltext.py)
  mplayer/<NAME>/               SF2/SF3 multiplayer / mini-game characters (glTF)
  extract_log.txt               one line per step, failures included (the run continues)

STR movies and XA audio are standard Sony formats and are left in disc/ (see README).
Nothing is written outside -o.
"""
import argparse
import glob
import io
import json
import os
import shutil
import sys
import traceback
from contextlib import redirect_stdout

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fog  # noqa: E402
import gltf  # noqa: E402
import hog  # noqa: E402
import level  # noqa: E402
import psxdisc  # noqa: E402
import rff  # noqa: E402
import sound  # noqa: E402
import tim  # noqa: E402

EXES = {'SCUS_942.40': 'SF1', 'SCUS_944.51': 'SF2', 'SCUS_944.92': 'SF2', 'SCUS_946.40': 'SF3', 'SCUS_946.41': 'SF3'}


class Run:
    def __init__(self, out):
        self.out = out
        os.makedirs(out, exist_ok=True)
        self.log = open(os.path.join(out, 'extract_log.txt'), 'a')
        self.fail = 0

    def step(self, label, fn, *a, **k):
        buf = io.StringIO()
        try:
            with redirect_stdout(buf):
                r = fn(*a, **k)
            self.log.write('ok    %s\n' % label)
            return r
        except SystemExit as e:
            if e.code in (0, None):
                self.log.write('ok    %s\n' % label)
                return None
            self.fail += 1
            self.log.write('FAIL  %s: exit %s\n' % (label, e.code))
        except Exception:
            self.fail += 1
            self.log.write('FAIL  %s: %s\n' % (label, traceback.format_exc().strip().splitlines()[-1]))
        finally:
            self.log.flush()
        return None


def find_ci(root, name):
    """Case-insensitive path lookup below root ('COMMON/PCHAN.HOG')."""
    cur = root
    for part in name.replace('\\', '/').split('/'):
        if not os.path.isdir(cur):
            return None
        m = [e for e in os.listdir(cur) if e.upper() == part.upper()]
        if not m:
            return None
        cur = os.path.join(cur, m[0])
    return cur


def blocks_by_ext(d):
    try:
        return [os.path.splitext(nm)[1].upper() for nm, _, _ in hog.parse(d)[1]]
    except ValueError:
        return []


def tim_hog_to_png(run, path_or_spec, outdir, label):
    d = gltf.read_spec(path_or_spec)
    if not hog.is_hog(d):
        return
    tmp = os.path.join(run.out, 'work', 'embedded', label + '.HOG')
    if '@' in path_or_spec:
        os.makedirs(os.path.dirname(tmp), exist_ok=True)
        st, bl = hog.parse(d)
        end = bl[-1][1] + bl[-1][2] if bl else len(d)
        with open(tmp, 'wb') as f:
            f.write(d[:end])
        path_or_spec = tmp
    run.step('png %s' % label, tim.main, [path_or_spec, '--png', outdir])

def level_parts(run, game, a, root, L, fogdir, common):
    out = os.path.join(run.out, 'levels', L)
    rx = os.path.join(run.out, 'work', 'rffx')
    for r in ('DLF.RFF', 'SLF.RFF'):
        p = find_ci(fogdir, r)
        if p:
            run.step('%s %s split' % (L, r), rff.main, [p, '-x', rx])
    dlf = os.path.join(rx, L, 'DLF')
    vlf, vram0, vram1 = (find_ci(fogdir, n) for n in ('VLF.RFF', 'VRAM.HOG', 'VRAM1.HOG'))
    tex = (['--vlf', vlf] if vlf else []) + common['tims']
    if not a.no_world and find_ci(fogdir, 'WLDEMD.HOG'):
        run.step('%s world' % L, gltf.main, ['world', find_ci(fogdir, 'WLDEMD.HOG'), '-o', os.path.join(out, 'world.gltf')]
                 + tex + (['--vram', vram0] if vram0 else []) + (['--vram1', vram1] if vram1 else []))
    perm = os.path.join(dlf, 'perm')
    if not a.no_models and os.path.isdir(perm):
        objs = sorted(glob.glob(os.path.join(perm, '*.GMD')) + glob.glob(os.path.join(perm, '*.EMD')))
        if objs:
            run.step('%s models' % L, gltf.main, ['model'] + objs + ['-o', os.path.join(out, 'models')] + tex
                     + (['--vram', vram0] if vram0 else []))
        anims = list(common['anims'])
        for h in glob.glob(os.path.join(dlf, '*.hog')):
            if set(blocks_by_ext(open(h, 'rb').read())) & {'.HAN', '.UPR', '.LWR'}:
                anims += ['--anims', h]
        hmds = sorted(glob.glob(os.path.join(perm, '*.HMD')))
        npc = find_ci(fogdir, 'NPC.HOG')
        if npc:
            nd = os.path.join(run.out, 'work', 'npc', L)
            d = open(npc, 'rb').read()
            for nm, st, sz in hog.parse(d)[1]:
                sub = d[st:st + sz]
                if hog.is_hog(sub):
                    for n2, s2, z2 in hog.parse(sub)[1]:
                        if n2.upper().endswith('.HMD'):
                            os.makedirs(nd, exist_ok=True)
                            q = os.path.join(nd, n2)
                            with open(q, 'wb') as f:
                                f.write(sub[s2:s2 + z2])
                            hmds.append(q)
        for h in hmds:
            nm = os.path.splitext(os.path.basename(h))[0]
            use = anims if (a.all_anims or nm.upper() == 'GABE') else []
            run.step('%s character %s' % (L, nm), gltf.main, ['char', h, '-o', os.path.join(out, 'characters', nm + '.gltf')]
                     + use + tex)
    menu = find_ci(fogdir, 'MENU.HOG')
    if menu and not a.no_png:
        run.step('%s menu png' % L, tim.main, [menu, '--png', os.path.join(out, 'png', 'menu')])
    if not a.no_sound:
        slf = os.path.join(rx, L, 'SLF')
        for vh in glob.glob(os.path.join(slf, '*', '*.VH')):
            vb = glob.glob(os.path.join(slf, '*', os.path.splitext(os.path.basename(vh))[0] + '.VB'))
            if vb:
                bank = os.path.splitext(os.path.basename(vh))[0]
                run.step('%s sound %s' % (L, bank), sound.main, ['bank', vh, vb[0], '-o', os.path.join(out, 'sound', bank)])
        for m in glob.glob(os.path.join(slf, '*', '*.MMD')) + glob.glob(os.path.join(slf, 'midi*')):
            if os.path.isfile(m):
                run.step('%s music %s' % (L, os.path.basename(m)), sound.main, ['midi', m, '-o', os.path.join(out, 'music')])
    b, dat = find_ci(fogdir, L + '.BIN'), find_ci(fogdir, L + '.DAT')
    if b or dat:
        os.makedirs(out, exist_ok=True)
        run.step('%s level.json' % L, level.main, [x for x in (b, dat) if x] + ['-o', os.path.join(out, 'level.json')])
    ovl = os.path.join(dlf, 'overlay.ovl')
    if game == 'SF1' and os.path.exists(ovl):
        import ovltext
        os.makedirs(out, exist_ok=True)
        run.step('%s mission.json' % L, ovltext.main, [ovl, '--json', os.path.join(out, 'mission.json')])


def common_parts(run, game, root, a):
    c = {'tims': [], 'anims': []}
    png = os.path.join(run.out, 'common', 'png')
    if game == 'SF1':
        for nm in ('INTRFACE.HOG', 'SPFX.HOG'):
            p = find_ci(root, 'COMMON/' + nm)
            if p:
                c['tims'] += ['--tims', p]
        p = find_ci(root, 'COMMON/PCHAN.HOG')
        if p:
            c['anims'] = ['--anims', p]
        hogs = glob.glob(os.path.join(find_ci(root, 'COMMON') or root, '*.HOG'))
        bank = (find_ci(root, 'COMMON/BEEPSX.VH'), find_ci(root, 'COMMON/BEEPSX.VB'))
    else:
        exe = [find_ci(root, n) for n in EXES if find_ci(root, n)][0]
        d = open(exe, 'rb').read()
        hogs = []
        for off, bl in hog.scan(d):
            ext = set(os.path.splitext(nm)[1].upper() for nm, _, _ in bl)
            spec = '%s@0x%X' % (exe, off)
            if ext & {'.HAN', '.UPR', '.LWR'}:
                c['anims'] = ['--anims', spec]
            elif ext == {'.TIM'} and len(bl) >= 40:
                c['tims'] += ['--tims', spec]
            if '.TIM' in ext:
                hogs.append(spec)
        hogs += [p for p in glob.glob(os.path.join(root, '*.HOG')) + glob.glob(os.path.join(root, '*', '*.HOG'))
                 if not os.path.basename(p).upper().startswith(('MOVIE', 'XLOAD'))
                 and os.path.basename(os.path.dirname(p)).upper() not in ('FOG', 'FOG2')]
        xl = os.path.join(run.out, 'work', 'xload')
        x = find_ci(root, 'XLOAD.HOG')
        if x:
            run.step('XLOAD split', hog.main, [x, '-x', xl])
        bank = (find_ci(xl, 'XLOAD/BEEPSX.VH'), find_ci(xl, 'XLOAD/BEEPSX.VB'))
    if not a.no_png:
        for h in hogs:
            label = os.path.basename(h.split('@')[0]) + ('@' + h.split('@')[1] if '@' in h else '')
            tim_hog_to_png(run, h, os.path.join(png, label.replace('@', '_')), label.replace('@', '_'))
    if not a.no_sound and all(bank):
        run.step('BEEPSX bank', sound.main, ['bank', bank[0], bank[1], '-o', os.path.join(run.out, 'common', 'sound', 'BEEPSX')])
    return c


def mplayer_parts(run, root, a):
    for h in glob.glob(os.path.join(root, '*', '*1.HOG')) + glob.glob(os.path.join(root, 'MINIGAME', '*.HOG')):
        d = open(h, 'rb').read()
        if not hog.is_hog(d) or '.HMD' not in blocks_by_ext(d):
            continue
        nm = os.path.splitext(os.path.basename(h))[0]
        wd = os.path.join(run.out, 'work', 'mplayer')
        run.step('split %s' % nm, hog.main, [h, '-x', wd])
        for m in sorted(glob.glob(os.path.join(wd, nm, '*.HMD'))):
            if os.path.getsize(m) > 0x40:
                run.step('mplayer %s %s' % (nm, os.path.basename(m)), gltf.main,
                         ['char', m, '--model-tim', h, '-o', os.path.join(run.out, 'mplayer', nm, os.path.splitext(os.path.basename(m))[0] + '.gltf')])


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('source', help='disc image (.bin/.iso) or an already extracted disc folder')
    ap.add_argument('-o', '--out', required=True)
    ap.add_argument('--levels', type=lambda s: [x.upper() for x in s.split(',')])
    ap.add_argument('--all-anims', action='store_true')
    for k in ('world', 'models', 'sound', 'png'):
        ap.add_argument('--no-' + k, action='store_true')
    a = ap.parse_args(argv)
    run = Run(a.out)
    root = a.source
    if os.path.isfile(a.source):
        root = os.path.join(a.out, 'disc')
        if not os.path.isdir(root):
            run.step('disc extract', psxdisc.main, [a.source, 'extract', root])
    game = next((g for n, g in EXES.items() if find_ci(root, n)), None)
    if not game:
        print('no Syphon Filter executable found in', root)
        return 1
    print('%s detected in %s' % (game, root))
    common = common_parts(run, game, root, a)
    fogs = sorted(set(glob.glob(os.path.join(root, '*', '*.FOG')) + glob.glob(os.path.join(root, '*.FOG'))))
    fx = os.path.join(a.out, 'work', 'fogx')
    for f in fogs:
        L = os.path.splitext(os.path.basename(f))[0].upper()
        if a.levels and L not in a.levels:
            continue
        print('level', L)
        run.step('%s fog' % L, fog.main, [f, '-x', fx])
        fd = find_ci(fx, L)
        if fd:
            level_parts(run, game, a, root, L, fd, common)
    if game != 'SF1':
        mplayer_parts(run, root, a)
    print('done: %d step(s) failed - see %s' % (run.fail, os.path.join(a.out, 'extract_log.txt')))
    return 0


if __name__ == '__main__':
    sys.exit(main())