"""Conservative MIPS symbol-transfer research; all generated output stays local.

python tools/compare_builds.py --prototype analysis/prototype-1998-11-11 \
    --retail analysis/retail-1.0 --other-retail analysis/retail-1.1 \
    --out analysis/comparison

Map intervals are candidate code spans, not proven function boundaries.
Normalized matches are candidates; only byte identity is an exact match.
"""
import argparse
import collections
import csv
import hashlib
import json
import re
import struct
from pathlib import Path


def signed16(n):
    return (n & 0x7fff) - (n & 0x8000)


def words(data):
    return list(struct.unpack('<' + 'I' * (len(data) // 4), data[:len(data) // 4 * 4]))


def normalize(data, gp):
    """Keep opcodes/registers/constants/branches; mask calls and RAM relocations.

    Track recent LUI producers for low-half RAM references. Expiration limits
    cross-function leakage; do not infer types or replace ordinary constants.
    """
    source = words(data)
    result = source.copy()
    references = {}
    upper = {}
    memory_ops = set(range(0x20, 0x3b))
    for i, word in enumerate(source):
        op, rs, rt, imm = word >> 26, (word >> 21) & 31, (word >> 16) & 31, word & 0xffff
        upper = {r: value for r, value in upper.items() if i - value[1] <= 8}
        if op in (2, 3):
            result[i] = word & 0xfc000000
            references[i] = ('jump', 0x80000000 | ((word & 0x3ffffff) << 2))
        elif op == 15:
            if 0x8001 <= imm <= 0x8020:
                upper[rt] = (imm << 16, i)
                result[i] = word & 0xffff0000
            else:
                upper.pop(rt, None)
        elif (op in (8, 9, 13) or op in memory_ops) and rs in upper:
            hi, producer = upper[rs]
            address = hi | imm if op == 13 else (hi + signed16(imm)) & 0xffffffff
            if 0x80010000 <= address < 0x80200000:
                result[i] = word & 0xffff0000
                references[i] = ('absolute', address)
            if op in (8, 9, 13) or 0x20 <= op <= 0x27 or op in (0x30, 0x34, 0x37):
                upper.pop(rt, None)
        elif rs == 28 and (op in (8, 9) or op in memory_ops):
            result[i] = word & 0xffff0000
            references[i] = ('gp', (gp + signed16(imm)) & 0xffffffff)
            if 0x20 <= op <= 0x27:
                upper.pop(rt, None)
        else:
            # Invalidate registers written by common integer instructions.
            if op == 0:
                upper.pop((word >> 11) & 31, None)
            elif op in range(8, 15) or 0x20 <= op <= 0x27:
                upper.pop(rt, None)
    return struct.pack('<' + 'I' * len(result), *result), references


def exe_info(path):
    raw = path.read_bytes()
    if not raw.startswith(b'PS-X EXE'):
        raise ValueError(f'Not PS-X EXE: {path}')
    load, size = struct.unpack_from('<II', raw, 24)
    entry = struct.unpack_from('<I', raw, 16)[0]
    data = raw[2048:2048 + size]
    if len(data) != size:
        raise ValueError('Truncated executable')
    startup = words(data[entry - load:entry - load + 192])
    gp = None
    for hi, lo in zip(startup, startup[1:]):
        if hi >> 16 == 0x3c1c and lo >> 16 == 0x279c:
            gp = ((hi & 0xffff) << 16) + signed16(lo)
    if gp is None:
        raise ValueError('Could not establish GP from startup')
    return dict(raw=raw, data=data, load=load, entry=entry, gp=gp, sha256=hashlib.sha256(raw).hexdigest())


def csv_write(path, rows, fields):
    with path.open('w', newline='', encoding='utf-8') as f:
        writer = csv.DictWriter(f, fieldnames=fields, extrasaction='ignore')
        writer.writeheader()
        writer.writerows(rows)


def read_json(path):
    return json.loads(path.read_text())


def corroborate_short_spans(rows, source_refs, target_refs, target_load):
    """Resolve short shapes only with a unique, consistent known callee edge.

    Already claimed targets and incomplete/truncated candidate lists are never
    reused. Competing new identities for one target are all left unresolved.
    """
    promoted = 0
    for _ in range(3):
        mappings = {int(r['prototype_address'], 16): int(r['retail_address'], 16)
                    for r in rows if r['retail_address'] and 'review' not in r['status']}
        claimed = set(mappings.values())
        proposals = collections.defaultdict(list)
        for row in rows:
            if row['status'] != 'short_or_ambiguous':
                continue
            candidates = [int(a, 16) for a in row['candidate_addresses'].split(';') if a]
            if len(candidates) != row['normalized_hit_count']:
                continue
            viable = []
            for candidate in candidates:
                if candidate in claimed:
                    continue
                good, bad = 0, 0
                offset = candidate - target_load
                for delta in range(0, row['span_bytes'], 4):
                    sr = source_refs.get((row['source_offset'] + delta) // 4)
                    tr = target_refs.get((offset + delta) // 4)
                    if sr and tr and sr[0] == tr[0] == 'jump' and sr[1] in mappings:
                        if mappings[sr[1]] == tr[1]:
                            good += 1
                        else:
                            bad += 1
                if good >= 1 and not bad:
                    viable.append((candidate, offset))
            if len(viable) == 1:
                candidate, offset = viable[0]
                proposals[candidate].append((row, offset))
        changed = 0
        for candidate, choices in proposals.items():
            if len(choices) != 1:
                continue
            row, offset = choices[0]
            row['status'] = 'short_span_callee_corroborated_candidate'
            row['retail_address'] = f'0x{candidate:08X}'
            row['target_offset'] = offset
            changed += 1
        promoted += changed
        if not changed:
            break
    return promoted


def compare_inventories(a, b):
    left = {r['path']: r for r in read_json(a / 'inventory.json') if not r['is_directory'] and r.get('sha256')}
    right = {r['path']: r for r in read_json(b / 'inventory.json') if not r['is_directory'] and r.get('sha256')}
    common = sorted(left.keys() & right.keys())
    return dict(common_count=len(common), identical=[p for p in common if left[p]['sha256'] == right[p]['sha256']],
                changed=[p for p in common if left[p]['sha256'] != right[p]['sha256']],
                only_left=sorted(left.keys() - right.keys()), only_right=sorted(right.keys() - left.keys()))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--prototype', required=True, type=Path)
    ap.add_argument('--retail', required=True, type=Path)
    ap.add_argument('--other-retail', required=True, type=Path)
    ap.add_argument('--out', required=True, type=Path)
    args = ap.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    source = exe_info(args.prototype / 'extracted/SCUS_942.40')
    target = exe_info(args.retail / 'extracted/SCUS_942.40')
    other = exe_info(args.other_retail / 'extracted/SCUS_942.40')
    symbol_text = (args.prototype / 'extracted/SIPHON.MAP').read_text().split('Address  Names in address order')[0]
    symbols = [(int(a, 16), n) for a, n in re.findall(r'^\s*([0-9A-F]{8})\s+(\S+)\s*$', symbol_text, re.M)]
    section_row = next(r for r in csv.DictReader((args.prototype / 'sections.csv').open()) if r['name'] == '.text')
    start, stop = int(section_row['start'], 16), int(section_row['stop'], 16) + 1
    addresses = sorted({a for a, n in symbols if start <= a < stop} | {stop})
    by_address = collections.defaultdict(list)
    for a, name in symbols:
        by_address[a].append(name)
    source_norm, source_refs = normalize(source['data'], source['gp'])
    target_norm, target_refs = normalize(target['data'], target['gp'])
    # Index normalized 8-instruction anchors across the complete payload.
    index = collections.defaultdict(list)
    for pos in range(0, len(target_norm) - 31, 4):
        index[target_norm[pos:pos + 32]].append(pos)
    rows = []
    for address, end in zip(addresses, addresses[1:]):
        offset, size = address - source['load'], end - address
        original = source['data'][offset:offset + size]
        normalized = source_norm[offset:offset + size]
        names = [n for n in by_address[address] if not re.search(r'_(?:org|obj|size|orgend|objend)$', n)]
        if not names:
            continue
        if size >= 32:
            hits = [p for p in index.get(normalized[:32], []) if target_norm[p:p + size] == normalized]
        else:
            hits, pos = [], 0
            while (pos := target_norm.find(normalized, pos)) >= 0:
                if pos % 4 == 0:
                    hits.append(pos)
                pos += 1
        exact, exact_pos = [], 0
        while (exact_pos := target['data'].find(original, exact_pos)) >= 0:
            if exact_pos % 4 == 0:
                exact.append(exact_pos)
            exact_pos += 1
        sufficient = size >= 32 and len(set(words(normalized))) >= 6
        chosen = None
        if len(exact) == 1 and sufficient:
            status, chosen = 'exact_unique', exact[0]
        elif len(hits) == 1 and sufficient:
            status, chosen = 'relocation_unique_candidate', hits[0]
        elif hits:
            status = 'short_or_ambiguous'
        else:
            status = 'unmatched'
        rows.append(dict(prototype_address=f'0x{address:08X}', names=';'.join(names), span_bytes=size,
                         status=status, retail_address=f'0x{target["load"] + chosen:08X}' if chosen is not None else '',
                         exact_hit_count=len(exact), normalized_hit_count=len(hits),
                         candidate_addresses=';'.join(f'0x{target["load"] + p:08X}' for p in hits[:50]),
                         source_offset=offset, target_offset=chosen))
    # Resolve tiny/repeated spans only when multiple independently matched
    # callers point to the same one of their normalized candidate addresses.
    for _ in range(3):
        mappings = {int(r['prototype_address'], 16): int(r['retail_address'], 16) for r in rows if r['retail_address']}
        incoming = collections.defaultdict(lambda: collections.defaultdict(set))
        for row in rows:
            if row['target_offset'] is None:
                continue
            for delta in range(0, row['span_bytes'], 4):
                sr = source_refs.get((row['source_offset'] + delta) // 4)
                tr = target_refs.get((row['target_offset'] + delta) // 4)
                if sr and tr and sr[0] == tr[0] == 'jump':
                    incoming[sr[1]][tr[1]].add(row['prototype_address'])
        changed = False
        for row in rows:
            if row['status'] != 'short_or_ambiguous':
                continue
            votes = incoming.get(int(row['prototype_address'], 16), {})
            if len(votes) != 1:
                continue
            address, voters = next(iter(votes.items()))
            if len(voters) < 2 or f'0x{address:08X}' not in row['candidate_addresses'].split(';'):
                continue
            row['retail_address'] = f'0x{address:08X}'
            row['target_offset'] = address - target['load']
            row['status'] = 'short_span_multi_caller_candidate'
            changed = True
        if not changed:
            break
    mappings = {int(r['prototype_address'], 16): int(r['retail_address'], 16) for r in rows if r['retail_address']}
    # Compare cross-references at corresponding instruction positions. No vote
    # can prove a type or whole function; conflicts remain explicit.
    reference_votes = collections.defaultdict(lambda: collections.defaultdict(set))
    for row in rows:
        if row['target_offset'] is None:
            continue
        good, bad, unknown = 0, 0, 0
        for delta in range(0, row['span_bytes'], 4):
            si, ti = (row['source_offset'] + delta) // 4, (row['target_offset'] + delta) // 4
            sr, tr = source_refs.get(si), target_refs.get(ti)
            if sr and tr and sr[0] == tr[0]:
                kind, sa = sr
                ta = tr[1]
                if kind == 'jump':
                    if sa in mappings:
                        if mappings[sa] == ta:
                            good += 1
                        else:
                            bad += 1
                    else:
                        unknown += 1
                else:
                    reference_votes[sa][ta].add(row['prototype_address'])
        row.update(consistent_known_edges=good, conflicting_known_edges=bad, unknown_edges=unknown)
        if row['status'] == 'relocation_unique_candidate' and bad:
            row['status'] = 'relocation_conflict_review'
        elif row['status'] == 'relocation_unique_candidate' and good >= 2:
            row['status'] = 'relocation_edge_corroborated_candidate'
    # A unique target occurrence is not a one-to-one identity: different
    # prototype wrappers can have identical normalized bodies. Never silently
    # let the last dictionary entry choose a name for a shared target.
    targets = collections.defaultdict(list)
    for row in rows:
        if row['retail_address'] and 'conflict' not in row['status']:
            targets[row['retail_address']].append(row)
    for address, competitors in targets.items():
        if len(competitors) < 2:
            continue
        ordered = sorted(competitors, key=lambda r: (r['consistent_known_edges'], r['status'] == 'exact_unique'), reverse=True)
        winner = ordered[0] if ordered[0]['consistent_known_edges'] >= 2 and ordered[0]['consistent_known_edges'] > ordered[1]['consistent_known_edges'] else None
        for row in competitors:
            if row is winner:
                continue
            row['status'] = 'target_collision_review'
            row['retail_address'] = ''
            row['target_offset'] = None
    corroborate_short_spans(rows, source_refs, target_refs, target['load'])
    # Recompute edges and data votes after rejecting target-name collisions.
    mappings = {int(r['prototype_address'], 16): int(r['retail_address'], 16) for r in rows if r['retail_address'] and 'conflict' not in r['status']}
    reference_votes = collections.defaultdict(lambda: collections.defaultdict(set))
    for row in rows:
        if row['target_offset'] is None or 'conflict' in row['status']:
            continue
        good, bad, unknown = 0, 0, 0
        for delta in range(0, row['span_bytes'], 4):
            sr = source_refs.get((row['source_offset'] + delta) // 4)
            tr = target_refs.get((row['target_offset'] + delta) // 4)
            if sr and tr and sr[0] == tr[0]:
                if sr[0] == 'jump':
                    if sr[1] not in mappings:
                        unknown += 1
                    elif mappings[sr[1]] == tr[1]:
                        good += 1
                    else:
                        bad += 1
                else:
                    reference_votes[sr[1]][tr[1]].add(row['prototype_address'])
        row.update(consistent_known_edges=good, conflicting_known_edges=bad, unknown_edges=unknown)
        if row['status'].startswith('relocation_'):
            row['status'] = 'relocation_conflict_review' if bad else 'relocation_edge_corroborated_candidate' if good >= 2 else 'relocation_unique_candidate'
    data_rows = []
    for address, name in symbols:
        if start <= address < stop or not 0x80010000 <= address < 0x801377e0:
            continue
        votes = reference_votes.get(address, {})
        best = sorted(votes.items(), key=lambda v: (-len(v[1]), v[0]))
        if best:
            ta, voters = best[0]
            status = 'multi_function_reference_candidate' if len(best) == 1 and len(voters) >= 2 else 'single_reference_or_conflict_review'
            data_rows.append(dict(name=name, prototype_address=f'0x{address:08X}', retail_address=f'0x{ta:08X}',
                                  status=status, independent_span_votes=len(voters), competing_targets=len(best),
                                  evidence_spans=';'.join(sorted(voters))))
    fields = ['prototype_address', 'names', 'span_bytes', 'status', 'retail_address', 'exact_hit_count', 'normalized_hit_count',
              'consistent_known_edges', 'conflicting_known_edges', 'unknown_edges', 'candidate_addresses']
    csv_write(args.out / 'core_code_matches.csv', rows, fields)
    csv_write(args.out / 'data_reference_candidates.csv', data_rows,
              ['name', 'prototype_address', 'retail_address', 'status', 'independent_span_votes', 'competing_targets', 'evidence_spans'])
    # Unique exact code labels only. Relocation matches get a separate export
    # so a disassembler never silently imports unreviewed candidates as fact.
    for status, filename in [('exact_unique', 'retail_exact_code.sym')]:
        (args.out / filename).write_text(''.join(f'{r["retail_address"][2:]} {name}\n' for r in rows if r['status'] == status for name in r['names'].split(';')), encoding='ascii')
    overlay_rows = []
    pv = read_json(args.prototype / 'map_validation.json')
    # Report relocation-normalized equal spans only as file offsets. Prototype
    # flat map overlay ownership is ambiguous, and retail bases aren't assumed.
    for overlay in pv['overlays']:
        relative = overlay['path']
        retail_path = args.retail / 'extracted' / relative
        if not retail_path.exists():
            continue
        pd = (args.prototype / 'extracted' / relative).read_bytes()
        rd = retail_path.read_bytes()
        pn, _ = normalize(pd, source['gp'])
        rn, _ = normalize(rd, target['gp'])
        base = int(overlay['load_address'], 16)
        parts = [s for s in csv.DictReader((args.prototype / 'sections.csv').open()) if s['group'] == overlay['group'] and s['name'].endswith('.text')]
        if not parts:
            continue
        first, last = int(parts[0]['start'], 16), int(parts[0]['stop'], 16) + 1
        points = sorted({a for a, n in symbols if first <= a < last} | {first, last})
        for a, e in zip(points, points[1:]):
            off, size = a - base, e - a
            if size < 32 or len(set(words(pn[off:off + size]))) < 6:
                continue
            hits, pos = [], 0
            while (pos := rn.find(pn[off:off + size], pos)) >= 0:
                if pos % 4 == 0:
                    hits.append(pos)
                pos += 1
            if len(hits) == 1:
                overlay_rows.append(dict(binary=relative, prototype_address=f'0x{a:08X}', prototype_offset=f'0x{off:X}',
                                         retail_offset=f'0x{hits[0]:X}', span_bytes=size,
                                         names_at_prototype_address=';'.join(by_address[a]),
                                         status='overlay_span_candidate_ownership_unresolved'))
    csv_write(args.out / 'overlay_span_candidates.csv', overlay_rows,
              ['binary', 'prototype_address', 'prototype_offset', 'retail_offset', 'span_bytes', 'names_at_prototype_address', 'status'])
    counts = collections.Counter(r['status'] for r in rows)
    summary = dict(prototype_exe_sha256=source['sha256'], retail_exe_sha256=target['sha256'],
                   other_retail_exe_sha256=other['sha256'], retail_executables_identical=target['raw'] == other['raw'],
                   prototype_gp=f'0x{source["gp"]:08X}', retail_gp=f'0x{target["gp"]:08X}',
                   core_named_spans=len(rows), core_name_count=sum(len(r['names'].split(';')) for r in rows),
                   core_span_status_counts=dict(counts),
                   total_prototype_core_text_bytes=stop - start,
                   uniquely_exact_span_bytes=sum(r['span_bytes'] for r in rows if r['status'] == 'exact_unique'),
                   relocation_candidate_span_bytes=sum(r['span_bytes'] for r in rows if r['status'].startswith('relocation_') and 'conflict' not in r['status']),
                   multi_function_data_reference_candidate_count=sum(r['status'] == 'multi_function_reference_candidate' for r in data_rows),
                   overlay_unique_span_candidate_count=len(overlay_rows),
                   retail_file_comparison=compare_inventories(args.retail, args.other_retail),
                   prototype_retail_file_comparison=compare_inventories(args.prototype, args.retail),
                   limits=['Named map intervals are candidate spans, not proven function boundaries.',
                           'Normalized matches and reference votes are candidates, not source-level proof.',
                           'No fuzzy/partial matches are promoted and no whole-game completion percentage is inferred.',
                           'Overlay symbols are not assigned to one binary using a shared RAM address alone.'])
    (args.out / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in summary.items() if 'file_comparison' not in k and k != 'limits'}, indent=2))


if __name__ == '__main__':
    main()
