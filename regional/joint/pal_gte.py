"""Use the two complete matrices already witnessed by the collision loop."""
import struct
import subprocess

from elf32 import read_elf
from italian_checks import check_call, check_named_call, original
from main_data import extract
from matching import ASM_FLAGS, asm_source_path
from native_link import Unit, address_pair, symbolic_assembly
from pal_storage import verify_body
from port_regional import US_CONFIG, US_EXE
from regional_lib import ROOT, matching_config, read_json, sha

WORLD = 'GsWSMATRIX'
BACKUP = 'SfData_8012DB60'
SINGLE = 'LOSSetupGTE'
BOTH = 'LOSSetupGTEBoth'
OPERANDS = {SINGLE: ((40, WORLD),), BOTH: ((44, BACKUP), (400, WORLD))}
CALLS = {SINGLE: (1772, 2080), BOTH: (1692, 2028)}
CALLER = 'GobjCollideLoop'
WITNESSES = {WORLD: 1884, BACKUP: 1812}


def matrix_body(name, body, address, labels):
    for offset, symbol in OPERANDS[name]:
        hi, lo = struct.unpack_from('<II', body, offset)
        if hi >> 16 != 0x3c1e or lo >> 16 != 0x27de or address_pair(hi, lo) != labels[symbol]:
            raise ValueError('Wrong matrix address load: ' + symbol)
    # The second pass jumps to the first matrix load with a new fp.
    first = 48 if name == SINGLE else 52
    for i in range(8):
        site = first + (4 * i if i < 5 else 284 + 4 * (i - 5))
        word, = struct.unpack_from('<I', body, site)
        register = 8 + (i if i < 5 else i - 5)
        if word != (0x8fc00000 | register << 16 | (4 * i)):
            raise ValueError('Invalid matrix word load')
    if name == BOTH:
        jump, = struct.unpack_from('<I', body, 408)
        if jump >> 26 != 2 or 0x80000000 + ((jump & 0x3ffffff) << 2) != address + first:
            raise ValueError('Wrong matrix second pass')


def matrix_peers(units, labels, symbol):
    base = labels[symbol]
    words = {u.start - base: k for k, u in enumerate(units) if u.storage and base <= u.start < base + 32}
    if set(words) != set(range(0, 32, 4)):
        raise ValueError('Incomplete matrix storage: ' + symbol)
    for offset, k in words.items():
        u = units[k]
        proof = ('MAIN', CALLER, WITNESSES[symbol], symbol, offset)
        if u.size != 4 or tuple(u.row['witness']) != proof:
            raise ValueError('Wrong matrix word witness: ' + symbol)
    return set(words.values())


def matrix_units(folder, version, ledger, image, bindings, providers, spans, units):
    us = read_json(US_CONFIG)
    us['global_symbols'] = read_json(ROOT / us['global_symbols_inventory'])['global_symbols']
    retail = US_EXE.read_bytes()
    regional = matching_config(version, ledger)
    functions = {r['name']: r for r in us['functions']}
    labels = {r['name']: int(r['address'], 16) for r in us['global_symbols']}
    caller = providers[CALLER]
    source = functions[CALLER]
    if caller.row['us_address'] != source['address']:
        raise ValueError('Wrong collision caller')
    before = original(retail, source)
    after = original(image, caller.row)
    elf = read_elf(caller.path)
    directory = folder / 'los-matrices'
    directory.mkdir(exist_ok=True)
    for name, sites in CALLS.items():
        source = functions[name]
        start = bindings[name]
        if spans[start]['size'] != source['size'] or not source.get('asm_source'):
            raise ValueError('Different matrix setup interval')
        for offset in sites:
            check_named_call(elf, offset, name)
            check_call(before, offset, int(source['address'], 16))
            check_call(after, offset, start)
        row = dict(source, address=hex(start), target_sha256=sha(extract(image, start, source['size'])))
        unit = Unit('MAIN', row, directory / (name + '.o'), True, bindings)
        if name == SINGLE:
            symbolic_assembly([unit], directory)
        else:
            subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, '-o', unit.path, asm_source_path(source)],
                           cwd=ROOT, check=True)
        for config, raw, original_row, symbols in ((us, retail, source, labels), (regional, image, row, bindings)):
            body = verify_body(folder, unit, config, original_row, raw)
            matrix_body(name, body, int(original_row['address'], 16), symbols)
        imports = set()
        for _, symbol in OPERANDS[name]:
            unit.peers.update(matrix_peers(units, bindings, symbol))
            imports.update((symbol, kind, 0) for kind in (5, 6))
        yield unit, imports
