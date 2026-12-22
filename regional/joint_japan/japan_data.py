"""Place published US initializers in the Japanese link by dual-linked references.

A US label qualifies only when all of these hold:
  - a ledger routine's one compiled object names a symbol inside the label and
    relinks to the complete original routine in BOTH executables, so the
    symbol has the same role in each;
  - every symbol bound inside the label moves by the same distance, and no
    other Japanese symbol lies inside the placed extent;
  - the label's complete US extent is byte-identical in Japan. Labels that
    hold pointers or lie in .text are left out;
  - the placed labels keep their US order in each section without overlap.
Names of qualifying labels are pinned in providers.json with their witness.
"""
from bisect import bisect_right
import struct

from elf32 import read_elf
from italian_checks import original
from main_data import extract, load_main_data
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from regional_lib import ROOT, matching_config, read_json


def named_operands(unit):
    elf = read_elf(unit.path)
    return {elf['symbols'][info >> 8]['name'] for s in elf['sections'] if s['name'] == '.rel.text'
            for _, info in struct.iter_unpack('<II', s['data']) if info & 255 in (5, 6, 7)}


class Placement:
    def __init__(self, folder, version, ledger, image, providers):
        self.folder, self.image, self.providers = folder, image, providers
        us = read_json(US_CONFIG)
        us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
        self.retail = US_EXE.read_bytes()
        self.data = {r['name']: r for r in load_main_data(us, image=self.retail)['objects']}
        self.functions = {r['name']: r for r in us['functions']}
        self.configs = us, matching_config(version, ledger)
        left, right = ({r['name']: int(r['address'], 16) for r in c['global_symbols']} for c in self.configs)
        self.bound = sorted((a, n) for n, a in right.items())
        rows = sorted((int(r['address'], 16), r['size'], n) for n, r in self.data.items())
        starts = [r[0] for r in rows]
        self.inside, self.shift = {}, {}
        for symbol in left.keys() & right.keys():
            k = bisect_right(starts, left[symbol]) - 1
            if k >= 0 and left[symbol] < rows[k][0] + rows[k][1]:
                name = rows[k][2]
                self.inside.setdefault(name, set()).add(symbol)
                self.shift.setdefault(name, set()).add(right[symbol] - left[symbol])

    def address(self, name):
        """The Japanese address, or None when a symbol, pointer or byte disagrees."""
        row = self.data[name]
        if row['section'] not in ('.rdata', '.data', '.sdata') or row.get('symbols') or len(self.shift.get(name, ())) != 1:
            return None
        address = int(row['address'], 16) + next(iter(self.shift[name]))
        first = bisect_right(self.bound, (address, ''))
        last = bisect_right(self.bound, (address + row['size'], ''))
        if {n for _, n in self.bound[first:last]} - self.inside[name]:
            return None
        same = extract(self.image, address, row['size']) == original(self.retail, row)
        return address if same else None

    def witness(self, name, caller):
        """Relink the caller's object in both executables; it must name a symbol in the label."""
        unit, source = self.providers[caller], self.functions[caller]
        if (source['address'] != unit.row['us_address'] or source['size'] != unit.size
                or not named_operands(unit) & self.inside[name]):
            raise ValueError(f'Invalid initializer witness: {name} <- {caller}')
        for config, row, raw in zip(self.configs, (source, unit.row), (self.retail, self.image)):
            verify_body(self.folder, unit, config, row, raw)


def placed_tables(folder, version, ledger, image, providers, pinned):
    place = Placement(folder, version, ledger, image, providers)
    result, sections = {}, {}
    for name, caller in pinned.items():
        address = place.address(name)
        if address is None:
            raise ValueError('Initializer no longer has one Japanese position: ' + name)
        place.witness(name, caller)
        row = place.data[name]
        result[name] = address, row['size']
        sections.setdefault(row['section'], []).append((int(row['address'], 16), address, row['size']))
    for rows in sections.values():
        rows.sort()
        if any(a + size > b for (_, a, size), (_, b, _) in zip(rows, rows[1:])):
            raise ValueError('Japanese initializers overlap or change order')
    return result
