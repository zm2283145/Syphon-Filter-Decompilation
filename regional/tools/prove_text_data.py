"""Declare the data inside a regional MAIN .text: python3 regional/tools/prove_text_data.py --write --version V

The US build lists fourteen data and padding slots inside .text (text_data in
config/ps1_matching.json) and leaves them out of the code total. This tool finds the same slots
in a regional executable and writes regional/text_data/<VERSION>.json. A range of slots is
declared only when all of this holds; otherwise it stays in the code total as unmatched:

* it fills the space between the same two named routines as in the US executable;
* its bytes equal the US bytes, so every slot has the same content or padding;
* the routine before it ends in an unconditional jump, so nothing falls through into it;
* no jump, call or branch in MAIN or in any overlay file targets it;
* no aligned word in the executable or in any overlay file holds an address inside it.

No data credit is given. The originals are read locally; CI checks the committed rows."""
import argparse
import struct

from regional_lib import INVENTORY, ROOT, TEXT_DATA, ledger_for, load_versions, read_json, sdk_functions, sha, write_json

H = lambda s: int(s, 16)
LOAD = 0x80010000


def words(raw):
    return struct.unpack('<%dI' % (len(raw) // 4), raw[:len(raw) // 4 * 4])


def flow_target(address, word):
    op = word >> 26
    if op in (2, 3):
        return (address + 4) & 0xF0000000 | (word & 0x3FFFFFF) << 2
    if op in (1, 4, 5, 6, 7):
        low = word & 0xFFFF
        return address + 4 + 4 * (low - 0x10000 if low & 0x8000 else low)
    return None


def us_ranges(us):
    ranges = []
    for slot in sorted(us['text_data'], key=lambda r: H(r['address'])):
        if ranges and ranges[-1][-1]['end'] == H(slot['address']):
            ranges[-1].append(dict(slot, end=H(slot['address']) + slot['size']))
        else:
            ranges.append([dict(slot, end=H(slot['address']) + slot['size'])])
    return ranges


def prove(version):
    us = read_json(ROOT / 'config/ps1_matching.json')
    us_rows = us['functions'] + read_json(ROOT / 'config/sdk_functions.json')['functions']
    us_image = (ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40').read_bytes()
    image = (ROOT / version['executable']).read_bytes()
    if sha(us_image) != us['original_executable_sha256'] or sha(image) != version['executable_sha256']:
        raise ValueError('Supply the hash-checked executables')
    at = lambda data, a, n: data[0x800 + a - LOAD:0x800 + a - LOAD + n]
    ledger = ledger_for(version)
    rows = {f['name']: (H(f['address']), f['size']) for f in ledger['functions'] + sdk_functions(version, ledger)}
    text = H(version['text_start']), H(version['text_end_exclusive'])
    main = list(enumerate(words(image[0x800:])))
    flows = [(LOAD + 4 * i, flow_target(LOAD + 4 * i, w)) for i, w in main if text[0] <= LOAD + 4 * i < text[1]]
    pointers = [('MAIN', LOAD + 4 * i, w) for i, w in main]
    overlays = sorted((ROOT / 'analysis' / version['build'] / 'extracted/BIN').glob('*.OVL'))
    if not overlays:
        raise ValueError('Supply the regional overlay files')
    jumps = []
    for path in overlays:
        for i, w in enumerate(words(path.read_bytes())):
            pointers.append((path.name, 4 * i, w))
            if w >> 26 in (2, 3):
                jumps.append((path.name, 4 * i, 0x80000000 | (w & 0x3FFFFFF) << 2))
    declared, kept = [], []
    for slots in us_ranges(us):
        start, end = H(slots[0]['address']), slots[-1]['end']
        before = next(f['name'] for f in us_rows if H(f['address']) + f['size'] == start)
        after = next(f['name'] for f in us_rows if H(f['address']) == end)
        reasons = []
        if before not in rows or after not in rows:
            kept.append(dict(us_address=slots[0]['address'], reasons=['a neighbour is not credited']))
            continue
        a, z = sum(rows[before]), rows[after][0]
        if z - a != end - start or at(image, a, z - a) != at(us_image, start, end - start):
            reasons.append('content or size differs from the US range')
        last = struct.unpack('<I', at(image, a - 8, 4))[0]
        if last != 0x03E00008 and last >> 26 != 2:
            reasons.append('the routine before it does not end in a jump')
        hits = [hex(x) for x, d in flows if d is not None and a <= d < z and not a <= x < z]
        hits += [f'{name}+{o:#x}' for name, o, d in jumps if a <= d < z]
        hits += [f'pointer {name} {o:#x}' for name, o, w in pointers if a <= w < z]
        if hits:
            reasons.append('referenced by ' + ', '.join(hits[:5]))
        if reasons:
            kept.append(dict(us_address=slots[0]['address'], address='0x%08x' % a, size=z - a, reasons=reasons))
            continue
        for slot in slots:
            address = a + H(slot['address']) - start
            row = dict(name=slot['name'], us_address=slot['address'], address='0x%08x' % address, size=slot['size'],
                       sha256=sha(at(image, address, slot['size'])),
                       evidence=f'Same bytes and offset as the US slot, between {before} and {after}. No jump, call, '
                                f'branch or stored address in MAIN or {len(overlays)} overlay files points into the range.')
            if 'presumed_padding' in slot:
                row['presumed_padding'] = 'Counted as padding, as in the US configuration.'
            declared.append(row)
    return dict(schema_version=1, version=version['version'], target_executable_sha256=version['executable_sha256'],
                tool='regional/tools/prove_text_data.py', text_data=declared, still_counted_as_code=kept)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--version', action='append', required=True)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    for version in load_versions(args.version):
        result = prove(version)
        rows = result['text_data']
        print(version['version'], len(rows), 'slots', sum(r['size'] for r in rows), 'bytes; still counted as code:',
              result['still_counted_as_code'])
        if not args.write:
            continue
        write_json(TEXT_DATA / (version['version'] + '.json'), result)
        path = INVENTORY / (version['version'] + '.json')
        inventory = read_json(path)
        inside = lambda a: any(H(r['address']) <= a < H(r['address']) + r['size'] for r in rows)
        dropped = [e for e in inventory['entries'] if inside(H(e['address']))]
        if any(set(e['evidence']) - {'unidentified_boundary_after_shared_C_function'} for e in dropped):
            raise ValueError(f'Inventory entry with its own evidence inside a data range: {dropped}')
        inventory['entries'] = [e for e in inventory['entries'] if not inside(H(e['address']))]
        write_json(path, inventory)


if __name__ == '__main__':
    main()