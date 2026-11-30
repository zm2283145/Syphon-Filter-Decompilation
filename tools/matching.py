"""Build PS1 C slots, run real objdiff locally, and verify metadata in ROM-free CI.

This is an incremental fixed-address matching build, not a whole-game relink.
Original bytes/objects stay under ignored local/. Only hashes and the objdiff
progress report can be staged. Unrecovered ranges remain in the denominator.
"""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

from bootstrap_matching import ROOT, bootstrap, linux_run
from bytematch import source_digest, validate_report
from elf32 import function_bytes, read_elf, write_text_elf
from organize_xport import functions

BUILD = ROOT / 'local/build/ps1'


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=2) + '\n', newline='\n')


def relative(path):
    return path.relative_to(ROOT).as_posix()


def coverage(config):
    """Partition every scoped byte exactly once, including unknown code ranges."""
    start, end = int(config['text_start'], 16), int(config['text_end_exclusive'], 16)
    if end - start != config['text_size'] or start % 4 or end % 4:
        raise ValueError('Invalid main code boundaries')
    cursor, slots = start, []
    for item in sorted(config['functions'], key=lambda f: int(f['address'], 16)):
        address, size = int(item['address'], 16), item['size']
        if address < cursor or address + size > end or size <= 0 or size % 4 or address % 4:
            raise ValueError('Overlapping, unaligned or out-of-scope function')
        if cursor < address:
            slots.append(dict(name=f'__unrecovered_range_{cursor:08X}', address=cursor, size=address-cursor, recovered=False))
        slots.append(dict(item, address=address, recovered=True))
        cursor = address + size
    if cursor < end:
        slots.append(dict(name=f'__unrecovered_range_{cursor:08X}', address=cursor, size=end-cursor, recovered=False))
    return slots


def source_bodies():
    result = {}
    for path in sorted((ROOT / 'src/recovered').glob('*.c')):
        text = path.read_text()
        for fn in functions(text):
            name = fn['name']
            if name in result:
                raise ValueError(f'Duplicate C function: {name}')
            result[name] = (relative(path), text[fn['start']:fn['end']])
    return result


def compile_slots(config):
    """Linux worker: compile the tracked body verbatim with shared type headers."""
    bodies = source_bodies()
    rows = []
    for fn in config['functions']:
        name, address = fn['name'], int(fn['address'], 16)
        source_path, body = bodies[name]
        directory = BUILD / name
        directory.mkdir(parents=True, exist_ok=True)
        source, pp, asm, obj, elf, script = [directory / ('function.' + suffix) for suffix in ['c', 'i', 's', 'o', 'elf', 'ld']]
        source.write_text('#include "sf/recovered.h"\n' + body + '\n')
        subprocess.run(['cpp', '-P', '-DSF_PS1_MATCHING', '-nostdinc', '-Itools/ps1_compat', '-Iinclude', relative(source), '-o', relative(pp)], cwd=ROOT, check=True)
        subprocess.run(['local/toolchain/' + config['compiler'] + '/cc1', *config['compiler_flags'], relative(pp), '-o', relative(asm)], cwd=ROOT, check=True)
        with asm.open('rb') as input_file:
            subprocess.run(['python3', 'local/toolchain/maspsx/maspsx.py', '--aspsx-version=' + config['assembler_version'], '--run-assembler', '-o', relative(obj)], cwd=ROOT, stdin=input_file, check=True)
        # SUBALIGN is essential: original function starts need only 4-byte alignment.
        script.write_text(f'SECTIONS {{ .text 0x{address:08X} : SUBALIGN(4) {{ *(.text) }} /DISCARD/ : {{ *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.gnu.attributes) }} }}\n')
        subprocess.run(['mipsel-linux-gnu-ld', '-T', relative(script), '-e', name, '-o', relative(elf), relative(obj)], cwd=ROOT, check=True)
        symbols = [s for s in read_elf(elf)['symbols'] if s['name'] == name and s['type'] == 2]
        if len(symbols) != 1 or symbols[0]['value'] != address:
            raise ValueError(f'{name}: linker moved the function from its original address')
        code = function_bytes(elf, name)
        if not code:
            raise ValueError(f'{name}: empty compiled function')
        compiled_sha = sha(code)
        exact = len(code) == fn['size'] and compiled_sha == fn['target_sha256']
        rows.append(dict(name=name, source_path=source_path, address=fn['address'], target_size=fn['size'], compiled_size=len(code), compiled_sha256=compiled_sha, exact=exact))
        # Objdiff sees the full function symbol, without alignment padding.
        write_text_elf(directory / 'base.elf', code, address, name)
        print(f'{name}: {len(code)} bytes, {"EXACT" if exact else "nonmatching"}', flush=True)
    ledger = dict(version=config['version'], source_digest=source_digest(), functions=rows)
    write_json(BUILD / 'build.json', ledger)
    return ledger


def check_report(report, config, ledger):
    validate_report(report)
    expected = sum(f['target_size'] for f in ledger['functions'] if f['exact'])
    if int(report['measures']['total_code']) != config['text_size']:
        raise ValueError('Objdiff omitted scoped code from the denominator')
    if int(report['measures']['matched_code']) != expected:
        raise ValueError('Objdiff matching totals differ from independent raw-byte hashes')
    all_functions = [f for u in report['units'] for f in u.get('functions', [])]
    by_name = {f['name']: f for f in all_functions}
    slots = coverage(config)
    if len(all_functions) != len(slots) or set(by_name) != {s['name'] for s in slots}:
        raise ValueError('Objdiff function/range coverage differs from the scope manifest')
    exact_names = {f['name'] for f in ledger['functions'] if f['exact']}
    for slot in slots:
        fn = by_name[slot['name']]
        if int(fn['size']) != slot['size']:
            raise ValueError('Objdiff symbol size differs from the original slot')
        if (float(fn.get('fuzzy_match_percent', 0)) == 100) != (slot['name'] in exact_names):
            raise ValueError('Objdiff promoted a function without an exact byte match')


def generate(config, ledger, objdiff, executable):
    image = executable.read_bytes()
    if sha(image) != config['original_executable_sha256'] or image[:8] != b'PS-X EXE':
        raise ValueError('Supply the hash-checked retail PS-X executable')
    load = int.from_bytes(image[0x18:0x1c], 'little')
    def extract(address, size):
        offset = 0x800 + address - load
        if offset < 0x800 or offset + size > len(image):
            raise ValueError('Code range outside the executable')
        return image[offset:offset+size]
    if sha(extract(int(config['text_start'], 16), config['text_size'])) != config['text_sha256']:
        raise ValueError('Main code hash mismatch')
    units, rows = [], {f['name']: f for f in ledger['functions']}
    for slot in coverage(config):
        name, address = slot['name'], slot['address']
        code = extract(address, slot['size'])
        if slot['recovered'] and sha(code) != slot['target_sha256']:
            raise ValueError(f'Target fingerprint mismatch: {name}')
        target = BUILD / name / 'target.elf'
        write_text_elf(target, code, address, name)
        unit = dict(name='core/' + name, target_path=relative(target),
                    metadata=dict(source_path=rows[name]['source_path'] if slot['recovered'] else 'src/xport', complete=False))
        if slot['recovered']:
            unit['base_path'] = relative(BUILD / name / 'base.elf')
        units.append(unit)
    # This generated root config is ignored; it opens directly in the objdiff UI.
    write_json(ROOT / 'objdiff.json', dict(build_target=False, build_base=False, units=units))
    report_path = BUILD / 'report.json'
    subprocess.run([str(objdiff), 'report', 'generate', '-p', str(ROOT), '-o', str(report_path), '-f', 'json-pretty'], check=True, cwd=ROOT)
    report = json.loads(report_path.read_text())
    check_report(report, config, ledger)
    out = ROOT / 'config/progress' / config['version']
    write_json(out / 'build.json', ledger)
    # Stage the actual CLI output, never a hand-computed substitute.
    subprocess.run([sys.executable, 'tools/bytematch.py', '--version', config['version'], '--stage-report', str(report_path)], check=True, cwd=ROOT)
    print(f"Exact code: {report['measures']['matched_code']} / {config['text_size']} bytes; main core only.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', type=Path, default=ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    parser.add_argument('--verify', action='store_true', help='Rebuild C and verify committed fingerprints/report without game inputs')
    parser.add_argument('--compile-only', action='store_true', help=argparse.SUPPRESS)
    args = parser.parse_args()
    config = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    coverage(config)
    if args.compile_only:
        compile_slots(config)
        return
    objdiff = bootstrap()
    linux_run(['python3', 'tools/matching.py', '--compile-only'])
    ledger = json.loads((BUILD / 'build.json').read_text())
    if args.verify:
        directory = ROOT / 'config/progress' / config['version']
        expected = json.loads((directory / 'build.json').read_text())
        if ledger != expected:
            raise ValueError('Rebuilt C fingerprints or source digest changed; regenerate the local objdiff report')
        check_report(json.loads((directory / 'report.json').read_text()), config, ledger)
        subprocess.run([sys.executable, 'tools/bytematch.py', '--ci'], cwd=ROOT, check=True)
        print('ROM-free rebuild verified against the local objdiff report and original fingerprints.')
    else:
        generate(config, ledger, objdiff, args.exe)


if __name__ == '__main__':
    main()
