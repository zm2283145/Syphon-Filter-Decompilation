"""Select function tests and known direct callers for an editing iteration.

This is a focused development check, not a replacement for batch/CI validation.
Candidate compiler comparisons are handled separately by probe_matching.py.
"""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

from organize_xport import TOKEN, functions

ROOT = Path(__file__).resolve().parents[1]


def call_graph(root):
    bodies = {}
    for path in sorted((root / 'src/recovered').glob('*.c')):
        text = path.read_text()
        for fn in functions(text):
            if fn['name'] in bodies:
                raise ValueError('Duplicate recovered body: '+fn['name'])
            bodies[fn['name']] = text[fn['start']:fn['end']]
    graph = {}
    for name, body in bodies.items():
        clean = TOKEN.sub(lambda match: ' ' if match.group().startswith(('//', '/*', '"', "'")) else match.group(), body)
        clean = clean[clean.index('{')+1:]
        graph[name] = set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', clean)) & bodies.keys()
    return graph


def affected_functions(graph, changed):
    missing = set(changed) - graph.keys()
    if missing:
        raise ValueError('No recovered body for: '+', '.join(sorted(missing)))
    affected = set(changed)
    while True:
        parents = {name for name, children in graph.items() if children & affected}
        if parents <= affected:
            return sorted(affected)
        affected |= parents


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--function', action='append', required=True, help='Changed recovered function; repeat for several')
    parser.add_argument('--run', action='store_true', help='Execute the focused pytest selection')
    args = parser.parse_args()
    try:
        affected = affected_functions(call_graph(ROOT), args.function)
    except ValueError as error:
        parser.error(str(error))
    command = [sys.executable, '-m', 'pytest', '-q', '-k', ' or '.join(affected)]
    print(json.dumps(dict(changed=args.function, affected=affected, command=command,
                         scope='Focused named-function tests plus known direct callers; full batch gate remains required.'), indent=2), flush=True)
    if args.run:
        subprocess.run(command, cwd=ROOT, check=True)


if __name__ == '__main__':
    main()
