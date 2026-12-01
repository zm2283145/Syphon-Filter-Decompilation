"""Losslessly format the inline regional ledger under the source-only size cap."""
import argparse
import json
from pathlib import Path

from check_repo import validate

ROOT = Path(__file__).resolve().parents[1]
LEDGER_PATH = 'config/regional_shared_source.json'


def _unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('Duplicate regional evidence key: ' + key)
        result[key] = value
    return result


def load_evidence(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'),
                      object_pairs_hook=_unique_object)


def encode_evidence(evidence):
    content = (json.dumps(evidence, ensure_ascii=True, allow_nan=False,
                          separators=(',', ':')) + '\n').encode('utf-8')
    if error := validate(LEDGER_PATH, content):
        raise ValueError(error)
    return content


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    path = ROOT / LEDGER_PATH
    content = encode_evidence(load_evidence(path))
    if args.check:
        if path.read_bytes() != content:
            parser.error('Regional evidence is not compact canonical JSON')
    else:
        path.write_bytes(content)
    print(f'Source-safe compact regional evidence: {len(content)} bytes')


if __name__ == '__main__':
    main()
