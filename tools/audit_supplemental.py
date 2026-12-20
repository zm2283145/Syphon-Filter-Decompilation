"""Audit compiler call chains between supplemental US functions in the switched link."""
import argparse
from collections import defaultdict, deque
import json
from pathlib import Path
import re
import struct

import audit_native_link as audit
from elf32 import read_elf
from matching_config import ROOT, read_config


def calls(source, linked, destinations):
    """Check each incoming JAL against a zero-addend R_MIPS_26 and its final entry."""
    if source['type'] != 1:
        raise ValueError('Expected relocatable input')
    text, = (s['data'] for s in source['sections'] if s['name'] == '.text')
    if len(text) != len(linked):
        raise ValueError('Source extent mismatch')
    seen = set()
    for section in source['sections']:
        if section['name'] != '.rel.text':
            continue
        for off, info in struct.iter_unpack('<II', section['data']):
            symbol = source['symbols'][info >> 8]
            if symbol['section'] or symbol['name'] not in destinations:
                continue
            target, addr = destinations[symbol['name']]
            if (info & 255 != 4 or off % 4 or off in seen or off + 8 > len(text)
                    or symbol['value'] or struct.unpack_from('<I', text, off) != (0x0c000000,)
                    or struct.unpack_from('<I', linked, off) != (0x0c000000 | ((addr >> 2) & 0x3ffffff),)):
                raise ValueError('Unverified supplemental transfer: ' + target)
            seen.add(off)
            yield off, target


def trace_paths(supplemental, sites):
    """Trace descendants without promoting the independent callers to gameplay roots."""
    outgoing = defaultdict(set)
    destinations = set()
    for caller, _, target in sites:
        if caller not in supplemental or target not in supplemental:
            raise ValueError('Unexpected external call into supplemental inventory')
        outgoing[caller].add(target)
        destinations.add(target)
    roots = sorted(supplemental - destinations)
    paths = {name: [name] for name in roots}
    queue = deque(roots)
    while queue:
        caller = queue.popleft()
        for target in sorted(outgoing[caller]):
            if target not in paths:
                paths[target] = paths[caller] + [target]
                queue.append(target)
    if paths.keys() != supplemental:
        raise ValueError('Unrooted supplemental cycle')
    return dict(independent=roots, dependencies={n: paths[n] for n in sorted(destinations)},
                edges=sum(map(len, outgoing.values())), sites=sites)


def verify(folder, config):
    report = json.loads((folder / 'report.json').read_text())
    record = report['MAIN']['uncredited_park_damage']
    supplemental = set(record['supplemental'])
    groups = audit.switched_sections(report)
    image = 'PARK2-state'
    elf = read_elf(folder / (image + '.elf'))
    discs = {v: audit.retail_inputs(config, v) for v in ('SCUS_942.40_MAIN', 'SCUS_942.40_REV1_MAIN')}
    audit.check_image(image, elf, groups, discs)
    rows = {('MAIN', row['name']): row for row in config['functions']} | audit.overlay_rows(config)
    evidence = {key: [image + '.elf'] for key in audit.tracked_functions(elf, rows, image, groups)}
    audit.verify_switched(record, evidence, rows)
    sdk = {('MAIN', r['name']) for r in audit.load_sdk_functions(config)}
    sdk.update(('MOVIE', r['name']) for r in report['MOVIE']['providers'] if r['kind'] == 'sdk')
    sections = elf['sections']
    names, targets = {}, {}
    for sym in elf['symbols']:
        index = sym['section']
        if not sym['binding'] or not 0 < index < len(sections):
            continue
        sec = sections[index]
        if sec['flags'] & 6 != 6 or sym['value'] != sec['address']:
            continue
        bank = audit.section_bank(image, sec, groups)
        key = bank, sym['name']
        if key in evidence or key in sdk:
            name = '.'.join(key)
            names[index] = name
            if name in supplemental:
                targets[index] = name
    if set(targets.values()) != supplemental or len(names) != len(evidence) + len(sdk):
        raise ValueError('Incomplete supplemental symbol inventory')
    # Resolve aliases by physical bank and exact section, never by VMA alone.
    aliases = {s['name']: (targets[s['section']], s['value']) for s in elf['symbols']
               if s['binding'] and s['section'] in targets and s['value'] == sections[s['section']]['address']}
    sites = []
    for index, caller in names.items():
        sec = sections[index]
        match = re.fullmatch(r'\.u(\d+)', sec['name'])
        if not match:
            raise ValueError('Unexpected linked code section')
        source = read_elf(folder / (match[1] + '.o'))
        label = caller.split('.', 1)[1]
        symbol, = (s for s in source['symbols'] if s['binding'] and s['name'] == label)
        if (symbol['value'] or symbol['size'] != sec['size'] or not symbol['section']
                or source['sections'][symbol['section']]['name'] != '.text'):
            raise ValueError('Input does not own the linked code: ' + caller)
        for off, target in calls(source, sec['data'], aliases):
            sites.append((caller, hex(sec['address'] + off), target))
    return trace_paths(supplemental, sorted(sites))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path, nargs='?', default=ROOT / 'local/build/ps1/joint')
    args = parser.parse_args()
    result = verify(args.folder, read_config())
    (args.folder / 'supplemental.json').write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps({k: len(v) if k != 'edges' else v for k, v in result.items()}, indent=2))
