"""Leaf-format codecs for Syphon Filter 1-3 assets (stdlib only).

Every codec module exposes
    KIND                       short format name
    match(name, data, game)    True when the bytes look like this format
    decode(data, game, outdir, name) -> sidecar path
        writes editable files in standard formats (PNG, WAV, MIDI, glTF, JSON) plus a JSON
        sidecar '<name>.<kind>.json' holding every field needed to rebuild the original
    encode(sidecar_path, game) -> bytes (or dict of bytes for paired files such as VH+VB)
    roundtrip_test(data, game) -> (ok, detail)
        decode to a temporary folder and encode again without edits; ok = exact bytes

game is 'sf1', 'sf2' or 'sf3'. Paired inputs (sound bank header + body) are passed as a
dict {'VH': bytes, 'VB': bytes}. Encoders read the edited standard files; where a lossy
step is involved (SPU ADPCM) the sidecar keeps the hash of the decoded data and the
original payload, and the original payload is reused while the decoded file is unchanged.
"""
import hashlib
import importlib
import json
import os
import shutil
import tempfile

GAMES = ('sf1', 'sf2', 'sf3')
MODULES = ['tim', 'vram', 'vag', 'vab', 'sbnk', 'midi', 'emd', 'gmd', 'hmd', 'anim',
           'leveldata', 'ovltext', 'text', 'dem']


def sha1(b):
    return hashlib.sha1(b).hexdigest()


def file_sha1(path):
    with open(path, 'rb') as f:
        return sha1(f.read())


def write_sidecar(outdir, name, kind, meta):
    os.makedirs(outdir, exist_ok=True)
    meta = dict(meta)
    meta['codec'] = kind
    path = os.path.join(outdir, '%s.%s.json' % (name, kind))
    with open(path, 'w') as f:
        json.dump(meta, f, indent=1)
    return path


def read_sidecar(path):
    with open(path) as f:
        meta = json.load(f)
    meta['_dir'] = os.path.dirname(os.path.abspath(path))
    return meta


def side_path(meta, fn):
    return os.path.join(meta['_dir'], fn)


def save_blob(outdir, fn, data):
    """Original payload kept beside the sidecar (only for lossy formats)."""
    with open(os.path.join(outdir, fn), 'wb') as f:
        f.write(data)


def load(name):
    return importlib.import_module(__name__ + '.' + name)


def all_codecs():
    out = []
    for m in MODULES:
        try:
            out.append(load(m))
        except ImportError:
            pass
    return out


def detect(name, data, game):
    for c in all_codecs():
        try:
            if c.match(name, data, game):
                return c
        except Exception:
            pass
    return None


def generic_roundtrip(mod, data, game, name='rt'):
    tmp = tempfile.mkdtemp(prefix='sfrt_')
    try:
        sc = mod.decode(data, game, tmp, name)
        out = mod.encode(sc, game)
        if isinstance(data, dict):
            bad = [k for k in data if out.get(k) != data[k]]
            return (not bad), ('differs: ' + ','.join(bad)) if bad else 'exact'
        if out == data:
            return True, 'exact'
        n = min(len(out), len(data))
        first = next((i for i in range(n) if out[i] != data[i]), n)
        return False, 'size %d vs %d, first diff 0x%x' % (len(out), len(data), first)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
