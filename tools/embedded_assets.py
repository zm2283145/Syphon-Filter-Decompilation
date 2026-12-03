"""Embedded non-code assets inside a configured main code scope (excluded from the denominator)."""
import hashlib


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


def core_code_size(config):
    """Main code denominator: the code scope minus documented embedded assets."""
    return config['text_size'] - sum(b - a for a, b in embedded_asset_ranges(config))


def verify_embedded_assets(config, extract):
    for row in config.get('embedded_assets', []):
        if hashlib.sha256(extract(_int(row['address']), _int(row['size']))).hexdigest() != row['sha256']:
            raise ValueError(f"Embedded asset fingerprint mismatch: {row['name']}")
