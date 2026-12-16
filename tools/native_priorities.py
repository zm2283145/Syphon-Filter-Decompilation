"""Estimate blocker groups from the actual US joint link, never assign providers."""

from collections import defaultdict


def rank(units, imports, report, traces):
    """Use the final select_providers pass for each image, after table pruning."""
    blocked = {k for k, u in enumerate(units) if u.name in report[u.bank]['excluded']}
    edges, failures = defaultdict(set), defaultdict(set)
    names = {(u.bank, u.name): k for k, u in enumerate(units)}
    starts = {(u.bank, u.start): k for k, u in enumerate(units)}

    def label(k):
        return units[k].bank + ':' + units[k].name

    for bank, row in report.items():
        own = {k for k in imports if units[k].bank == bank}
        trace = traces[bank]
        for k in own & blocked:
            edges[k].update(trace['edges'][k] & blocked)
            if row['excluded'][units[k].name] == 'overlapping compiler table':
                failures[k].add(label(k) + ':overlapping compiler table')
            for name, addr, displacement in trace['failures'][k]:
                # A rejected MAIN export is absent from the overlay's real input set.
                # Follow only an exact candidate, never an arbitrary containing bank.
                source = units[k]
                dep = None
                # A name collision stops close() before it checks the addend.
                # Retain a known second dependency (e.g. tcOverlay + 40).
                if displacement and addr is not None:
                    target = starts.get((bank, addr + displacement), starts.get(('MAIN', addr + displacement)))
                    if target in blocked and target != k:
                        edges[k].add(target)
                if addr is not None and addr == source.bindings.get(name):
                    dep = starts.get((bank, addr), starts.get(('MAIN', addr)))
                elif name not in source.bindings:
                    dep = names.get((bank, name), names.get(('MAIN', name)))
                if dep in blocked and dep not in own and dep != k and name != 'incomplete section':
                    edges[k].add(dep)
                else:
                    target = hex(addr) if addr is not None else name
                    if name == 'incomplete section':
                        target = source.name + ':' + name
                    failures[k].add(bank + ':' + target)
    for k in blocked - imports.keys():
        failures[k].add(label(k) + ':' + report[units[k].bank]['excluded'][units[k].name])

    # Collapse mutually reachable nodes. Sets keep diamonds and cycles from
    # counting a caller more than once, even when several imports fail.
    reach = {}
    for k in blocked:
        seen, todo = set(), [k]
        while todo:
            p = todo.pop()
            if p not in seen:
                seen.add(p)
                todo.extend(edges[p])
        reach[k] = seen
    cycles, groups, consumers, dependents = set(), defaultdict(set), defaultdict(set), defaultdict(set)
    for k, seen in reach.items():
        cycle = frozenset(p for p in seen if k in reach[p])
        if len(cycle) > 1 or k in edges[k]:
            cycles.add(cycle)
        if not units[k].code or k not in imports:
            continue
        roots = frozenset(r for p in seen for r in failures[p])
        if not roots:
            raise ValueError('Missing exclusion evidence: ' + label(k))
        groups[roots].add(k)
        for p in seen - {k}:
            dependents[p].add(k)
        for root in roots:
            consumers[root].add(k)

    def size(keys):
        return sum(units[k].size for k in keys)

    def estimate(roots):
        unlocked = set().union(*(v for required, v in groups.items() if required <= roots))
        affected = set().union(*(consumers[r] for r in roots))
        return dict(roots=sorted(roots), code=size(unlocked), still_blocked=size(affected - unlocked),
                    functions=sorted(map(label, unlocked)))

    singles = [estimate({r}) for r in consumers]
    bundles = [estimate(r) for r in groups if len(r) > 1]
    shared = [dict(provider=label(k), functions=len(v), code=size(v))
              for k, v in dependents.items() if len(v) > 1]

    def order(row):
        return -row['code'], -row['still_blocked'], row['roots']

    return dict(hypothetical=True, singles=sorted(singles, key=order),
                bundles=sorted(bundles, key=lambda row: (len(row['roots']), order(row))),
                reach=sorted(shared, key=lambda row: (-row['code'], row['provider'])),
                cycles=sorted(sorted(map(label, cycle)) for cycle in cycles))
