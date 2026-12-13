"""Embedded non-code assets inside a configured main code scope (excluded from the denominator)."""
import hashlib
import re


def _int(value):
    return value if type(value) is int else int(value, 0)


def embedded_asset_ranges(config):
    """Sorted (start, end_exclusive) of documented embedded assets inside the code scope."""
    start, end = _int(config['text_start']), _int(config['text_end_exclusive'])
    ranges = []
    for row in config.get('embedded_assets', []):
        if not all(row.get(k) for k in ('name', 'address', 'size', 'sha256', 'evidence')):
            raise ValueError('Embedded asset exclusions need name, address, size, sha256 and evidence')
        a, size = _int(row['address']), _int(row['size'])
        if size <= 0 or a % 4 or size % 4 or not start <= a < a + size <= end:
            raise ValueError('Embedded asset range must be aligned and inside the code scope')
        ranges.append((a, a + size))
    ranges.sort()
    if any(b > c for (_, b), (c, _) in zip(ranges, ranges[1:])):
        raise ValueError('Embedded asset ranges overlap')
    return ranges


def noncode_ranges(config):
    """Return continuous non-code intervals, including tracked data inside .text."""
    ranges = embedded_asset_ranges(config)
    start, end = _int(config['text_start']), _int(config['text_end_exclusive'])
    names = set()
    for row in config.get('text_data', []):
        if not config.get('main_data_inventory'):
            raise ValueError('Data inside .text requires main data tracking')
        name = row.get('name')
        if (not isinstance(name, str) or not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', name)
                or name in names or not isinstance(row.get('sha256'), str)
                or not re.fullmatch(r'[0-9a-f]{64}', row['sha256'])
                or not isinstance(row.get('evidence'), str) or not row['evidence'].strip()):
            raise ValueError('Data inside .text needs a unique name, SHA256 and reference evidence')
        address, size = _int(row['address']), _int(row['size'])
        if size <= 0 or address % 4 or size % 4 or not start <= address < address + size <= end:
            raise ValueError('Data inside .text must be aligned and inside the code scope')
        names.add(name)
        ranges.append((address, address + size))
    merged = []
    for begin, stop in sorted(ranges):
        if merged and begin < merged[-1][1]:
            raise ValueError('Tracked non-code ranges overlap')
        if merged and begin == merged[-1][1]:
            merged[-1] = (merged[-1][0], stop)
        else:
            merged.append((begin, stop))
    return merged


def main_code_ranges(config):
    """MAIN call domains exclude both embedded assets and tracked inline Data."""
    cursor = _int(config['text_start'])
    spans = []
    for first, limit in noncode_ranges(config):
        if cursor < first:
            spans.append((cursor, first))
        cursor = limit
    end = _int(config['text_end_exclusive'])
    if cursor < end:
        spans.append((cursor, end))
    return spans


def main_data_view(config, name, start, size):
    """Inside MAIN text, require the exact name and extent of a tracked Data slot, or a view that lies
    wholly inside one documented embedded asset (asset data, never code: e.g. the address of the embedded
    PCHAN.HOG archive that INIT hands to the HOG reader)."""
    if start + size <= _int(config['text_start']) or start >= _int(config['text_end_exclusive']):
        return True
    if any(first <= start and start + size <= end for first, end in embedded_asset_ranges(config)):
        return True
    return any(row['name'] == name and _int(row['address']) == start and _int(row['size']) == size
               for row in config.get('text_data', []))


def core_code_size(config):
    """Main code denominator: the code scope minus assets and tracked inline data."""
    return config['text_size'] - sum(b - a for a, b in noncode_ranges(config))


def verify_embedded_assets(config, extract):
    for row in config.get('embedded_assets', []):
        if hashlib.sha256(extract(_int(row['address']), _int(row['size']))).hexdigest() != row['sha256']:
            raise ValueError(f"Embedded asset fingerprint mismatch: {row['name']}")
