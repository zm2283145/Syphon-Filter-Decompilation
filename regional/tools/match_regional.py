"""Rebuild published SF1 C at each regional build's addresses.

  python regional/tools/match_regional.py --verify [--version V ...]

Every row of regional/functions/<VERSION>.json names tracked C in its game
module (src/main or src/overlays) and the regional address/size/fingerprint it must reproduce.
The same body, headers and compiler profile as the US match are compiled with
that build's preprocessor switch and linked at the regional address with the
recorded regional bindings. Any difference fails; nothing is promoted from
normalized similarity. Rebuilt results go to local/build/regional/<VERSION>/.
Local reuse caches checked objects; linking and byte validation always run.
"""
import argparse
import json
import re
import os
from pathlib import Path
import subprocess
import sys
import time
import struct

from regional_lib import BUILD, ROOT, defines, ledger_for, load_versions, matching_config, sha, write_json
from bootstrap_matching import bootstrap, linux_run
from elf32 import function_bytes, read_elf, write_text_elf
from native_link import symbolic_source
from matching import (ASM_FLAGS, asm_source_path, check_overlay_call_sites, compiler_flags_for, linker_script,
                      rodata_slots, rodata_status, source_bodies, split_rodata_asm)
from matching_cache import cache_key, remember, reusable, tool_fingerprints
from probe_matching import ABSOLUTE_EXTERNS_FLAG

ASSEMBLER_FLAGS = {'-G0', '-G8', '--dont-force-G0', '--expand-div', '--absolute-la'}


def us_asm_coordinates(fn):
    """The source auditor optionally reads the US disc. Give it US coordinates only."""
    if fn.get('original_inline_asm') != 'debug_assert_asm' and not fn.get('load_delay_sites'):
        return fn
    us = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    row, = (entry for entry in us['functions'] if entry['name'] == fn['name'])
    if row['address'] != fn['us_address'] or row['size'] != fn['size']:
        raise ValueError(fn['name'] + ': original ASM needs a same-size US counterpart')
    delta = int(row['address'], 16) - int(fn['address'], 16)
    ranges = [[hex(int(x, 16) + delta) for x in span] for span in fn['original_inline_asm_ranges']]
    result = dict(fn, address=row['address'], original_inline_asm_ranges=ranges)
    if fn.get('original_inline_asm') == 'debug_assert_asm':
        if (row.get('original_inline_asm') != 'debug_assert_asm'
                or ranges != [[x.lower() for x in span] for span in row['original_inline_asm_ranges']]):
            raise ValueError(fn['name'] + ': regional debug ASM ranges differ from the US declaration')
    if 'load_delay_sites' in fn:
        result['load_delay_sites'] = [hex(int(x, 16) + delta) for x in fn['load_delay_sites']]
    return result


def check_debug_ranges(fn, uses, code, ranges):
    """Check the linked conditional stack tests and break in source order, including delay slots."""
    from audit_forced_matches import is_break_word, is_sp_branch_word
    actual = []
    for start, end in ranges:
        off = start
        while off < end:
            word, = struct.unpack_from('<I', code, off)
            if is_break_word(word):
                actual.append('SF_BREAK')
                off += 4
                continue
            displacement, = struct.unpack_from('<h', code, off)
            target = off + 4 + 4 * displacement
            if (not is_sp_branch_word(word) or off + 8 > end or code[off + 4:off + 8] != bytes(4)
                    or not 0 <= target < len(code)):
                raise ValueError(fn['name'] + ': invalid regional stack test or delay slot')
            actual.append('SF_SP_TEST_BGEZ' if word >> 16 & 1 else 'SF_SP_TEST_BLTZ')
            off += 8
    if actual != [u.split('(')[0] for u in uses]:
        raise ValueError(fn['name'] + ': regional debug ASM differs from source')


def shared_restore(fn, code, ranges):
    """Recognize two exclusive scratch calls whose compiler joined both restores."""
    if len(ranges) != 3 or 'load_delay_asm' not in fn.get('forced_match', []):
        return False
    (first, a), (second, b), (restore, end) = ranges
    base = int(fn['address'], 16)
    if not (0 <= first < a < second < b < restore < end <= len(code) - 4
            and a + 16 <= second - 8 and b + 8 == restore
            and [int(x, 16) - base for x in fn['load_delay_sites']] == [end]):
        return False
    # Both enters are followed by jal + nop. The first returns to a local j + nop,
    # the second falls through. The path without a call skips the restore.
    call1, delay1, jump, delay2 = struct.unpack_from('<4I', code, a)
    call2, delay3 = struct.unpack_from('<2I', code, b)
    branch1, branch2 = first - 8, second - 8

    def bne_to(site, target):
        word, = struct.unpack_from('<I', code, site)
        displacement, = struct.unpack_from('<h', code, site)
        return word >> 26 == 5 and site + 4 + 4 * displacement == target

    return (call1 >> 26 == call2 >> 26 == 3 and delay1 == delay2 == delay3 == 0
            and jump >> 26 == 2 and ((base + a + 12) & 0xf0000000 | (jump & 0x3ffffff) << 2) == base + restore
            and branch1 >= 0 and bne_to(branch1, a + 16) and bne_to(branch2, end)
            and code[end:end + 4] == bytes(4))


def check_original_asm(fn, body, code=None):
    from audit_forced_matches import bodies_in, check_original_inline_asm, inline_asm_uses, regional_nops
    variants = bodies_in([body]).get(fn['name'], [])
    if 'inline_nop' in fn.get('forced_match', []) or 'inline_nop_sites' in fn:
        sites = [int(a, 16) - int(fn['address'], 16) for a in fn.get('inline_nop_sites', [])]
        if (len(variants) != 1 or not sites or 'inline_nop' not in fn.get('forced_match', [])
                or sum(regional_nops(variants[0][0])[1].values()) != len(sites)
                or any(a % 4 or not 0 <= a < fn['size'] for a in sites)):
            raise ValueError(fn['name'] + ': inline_nop needs one listed site for each bare nop in the source')
        if code is not None and any(code[a:a + 4] != bytes(4) for a in sites):
            raise ValueError(fn['name'] + ': an inline_nop site is not a nop')
    uses = [u for source, _ in variants for u in inline_asm_uses(source)]
    if not any(k in fn for k in ('original_inline_asm', 'original_inline_asm_ranges')) and not any(
            u.startswith(('SF_SPAD_STACK_', 'SF_SP_TEST_', 'SF_BREAK(')) for u in uses):
        return
    errors = check_original_inline_asm(us_asm_coordinates(fn), variants, 'MAIN')
    if errors:
        raise ValueError('; '.join(errors))
    if code is None or 'original_inline_asm' not in fn:
        return
    first = int(fn['address'], 16)
    ranges = [(int(a, 16) - first, int(b, 16) - first) for a, b in fn['original_inline_asm_ranges']]
    if len(code) != fn['size']:
        raise ValueError(fn['name'] + ': regional original ASM needs the complete linked function')
    for site in fn.get('load_delay_sites', []):
        off = int(site, 16) - first
        if code[off:off + 4] != bytes(4):
            raise ValueError(fn['name'] + ': regional load delay is not a nop')
    if fn['original_inline_asm'] == 'debug_assert_asm':
        return check_debug_ranges(fn, uses, code, ranges)
    if fn['original_inline_asm'] != 'scratchpad_stack_switch':
        raise ValueError('Regional original ASM needs independently checked instruction ranges')
    enter = [(15, 0, 1, 0x1f80), (43, 1, 29, 0), (15, 0, 29, 0x1f80), (13, 29, 29, 0x3e0)]
    leave = [(15, 0, 29, 0x1f80), (35, 29, 29, 0)]
    patterns = {'SF_SPAD_STACK_ENTER': enter, 'SF_SPAD_STACK_LEAVE': leave,
                'SF_SPAD_STACK_LEAVE_WAIT': leave + [(0, 0, 0, 0)]}
    expected = [patterns[u.split('(')[0]] for u in uses if u.split('(')[0] in patterns]
    actual = [[(word >> 26, word >> 21 & 31, word >> 16 & 31, word & 65535)
               for word, in struct.iter_unpack('<I', code[a:b])] for a, b in ranges]
    if (expected == [enter, leave, enter, leave] and actual == [enter, enter, leave]
            and shared_restore(fn, code, ranges)):
        return
    if actual != expected:
        raise ValueError(fn['name'] + ': original ASM ranges differ from the declared stack switches')


def relative(path):
    return path.relative_to(ROOT).as_posix()


NATIVE_DATA = re.compile(r'%(hi|lo)\(D_([0-9A-F]{8})(?:\+(\d+))?\)')


def regional_asm_source(name, source_path):
    """US assembly with the reviewed native-link data operands, named so each release binds them.

    The native link names some operands by their US address (D_XXXXXXXX). Each one held by a
    reviewed US data view is renamed to that view, which every release binds itself; an address
    outside every view keeps its D_ name and is bound as its own regional symbol."""
    views = json.loads((ROOT / 'config/ps1_matching_globals.json').read_text())['global_symbols']

    def view(match):
        address = int(match[2], 16) + int(match[3] or 0)
        owners = [g for g in views if int(g['address'], 16) <= address < int(g['address'], 16) + g['size']]
        exact = [g for g in owners if int(g['address'], 16) == address]
        if len(exact) == 1:
            owner = exact[0]
        elif len(owners) == 1:
            owner = owners[0]
        elif not owners:
            return match[0]
        else:
            raise ValueError(f'{name}: no single US data view holds {address:#x}')
        offset = address - int(owner['address'], 16)
        return f"%{match[1]}({owner['name']}{f'+{offset}' if offset else ''})"
    return NATIVE_DATA.sub(view, symbolic_source(name, (ROOT / source_path).read_text()))


def build_asm(version, config, fn, build):
    """US hand-written assembly at a regional address: the same source file, assembled as the US
    build does, linked with the regional bindings. Version symbols are passed with --defsym so
    regional .ifdef blocks never change the US object."""
    name, address = fn['name'], int(fn['address'], 16)
    source_path = asm_source_path(fn)
    if fn.get('source_path') != source_path or any(k in fn for k in ('rodata', 'rodata_slots', 'compiler')):
        raise ValueError(f'{version["version"]}: {name} is not a plain hand-written assembly row')
    us = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    row, = (r for r in us['functions'] if r['name'] == name)
    if row.get('asm_source') != source_path or row['address'] != fn['us_address'] or row['size'] != fn['size']:
        raise ValueError(f'{name}: regional assembly row must reuse the US hand-written assembly classification')
    directory = build / name
    directory.mkdir(parents=True, exist_ok=True)
    obj, elf, script = [directory / ('function.' + s) for s in ['o', 'elf', 'ld']]
    script.write_text(linker_script(config, address), encoding='utf-8', newline='\n')
    define = version.get('preprocessor_define')
    defsym = ['--defsym', define + '=1'] if define else []
    source = regional_asm_source(name, source_path)
    subprocess.run(['mipsel-linux-gnu-as', *ASM_FLAGS, *defsym, '-o', relative(obj)], cwd=ROOT, check=True,
                   input=(source.rstrip('\n') + '\n').encode())
    subprocess.run(['mipsel-linux-gnu-ld', '-T', relative(script), '-e', name, '-o', relative(elf), relative(obj)],
                   cwd=ROOT, check=True)
    linked = read_elf(elf)
    symbols = [s for s in linked['symbols'] if s['name'] == name and s['type'] == 2]
    if len(symbols) != 1 or symbols[0]['value'] != address:
        raise ValueError(f'{name}: linker moved the assembly routine from its regional address')
    if rodata_status(fn, linked['sections']):
        raise ValueError(f'{name}: assembly routines cannot carry read-only data slots')
    code = function_bytes(elf, name)
    exact = len(code) == fn['size'] and sha(code) == fn['target_sha256']
    write_text_elf(directory / 'base.elf', code, address, name)
    return dict(name=name, address=fn['address'], size=fn['size'], compiled_sha256=sha(code), exact=exact,
                hand_written_assembly=True), code


def build_version(version, bodies, use_cache=True):
    ledger = ledger_for(version)
    config = matching_config(version, ledger)
    tools = tool_fingerprints(ROOT, {f.get('compiler', version['compiler']) for f in ledger['functions']
                                     if not f.get('asm_source')} | {version['compiler']})
    tools['regional_worker'] = sha(Path(__file__).read_bytes())
    build = BUILD / version['version']
    rows, rebuilt, started = [], 0, time.perf_counter()
    for fn in ledger['functions']:
        name, address = fn['name'], int(fn['address'], 16)
        if fn.get('asm_source'):
            row, code = build_asm(version, config, fn, build)
            rows.append(row)
            rebuilt += 1
            print(f'{version["version"]} {name}: {len(code)} bytes (assembly), {"EXACT" if row["exact"] else "NONMATCHING"}',
                  flush=True)
            continue
        compiler = fn.get('compiler', version['compiler'])
        assembler_flags = fn.get('assembler_flags', [])
        if any(flag not in ASSEMBLER_FLAGS and not ABSOLUTE_EXTERNS_FLAG.fullmatch(flag)
               for flag in assembler_flags):
            raise ValueError('Unsupported matching assembler flag')
        flags = compiler_flags_for(config, fn)
        if name not in bodies:
            raise ValueError(f'{version["version"]}: {name} has no tracked C body')
        source_path, body = bodies[name]
        if source_path != fn['source_path']:
            raise ValueError(f'{version["version"]}: {name} moved to {source_path}; update the regional ledger')
        check_original_asm(fn, body)
        directory = build / name
        directory.mkdir(parents=True, exist_ok=True)
        source, pp, asm, obj, elf, script = [directory / ('function.' + s) for s in ['c', 'i', 's', 'o', 'elf', 'ld']]
        source.write_text('#include "sf/recovered.h"\n' + body + '\n', encoding='utf-8', newline='\n')
        subprocess.run(['cpp', '-P', *defines(version), '-nostdinc', '-Itools/ps1_compat', '-Iinclude',
                        relative(source), '-o', relative(pp)], cwd=ROOT, check=True)
        script.write_text(linker_script(config, address), encoding='utf-8', newline='\n')
        # Cache only compile+assemble. Every run relinks the checked object with
        # the complete current bindings, just like the primary PS1 builder.
        # New regional symbols therefore leave unrelated objects reusable.
        # Different compiler-block groupings produce different section layouts.
        # Slot addresses and fingerprints are rechecked after every link.
        slots = rodata_slots(fn)
        layout = 'regional-object-only'
        if len(slots) > 1:
            layout += ';rodata-blocks=' + ','.join(str(slot.get('blocks', 1)) for slot in slots)
        key = cache_key(name, pp.read_bytes(), layout, compiler, flags,
                        version['assembler_version'], assembler_flags, tools)
        hit = use_cache and reusable(directory, key, 'function.o')
        if not hit:
            subprocess.run(['local/toolchain/' + compiler + '/cc1', *flags, relative(pp), '-o', relative(asm)],
                           cwd=ROOT, check=True)
            if len(slots) > 1:
                split = directory / 'function.slots.s'
                split.write_text(split_rodata_asm(asm.read_text(encoding='utf-8'), slots),
                                 encoding='utf-8', newline='\n')
                asm = split
            with asm.open('rb') as stream:
                subprocess.run(['python3', 'tools/maspsx_adapter.py', '--aspsx-version=' + version['assembler_version'],
                                '--run-assembler', *assembler_flags, '-o', relative(obj)], cwd=ROOT, stdin=stream, check=True)
            rebuilt += 1
        subprocess.run(['mipsel-linux-gnu-ld', '-T', relative(script), '-e', name, '-o', relative(elf), relative(obj)],
                       cwd=ROOT, check=True)
        linked = read_elf(elf)
        symbols = [s for s in linked['symbols'] if s['name'] == name and s['type'] == 2]
        if len(symbols) != 1 or symbols[0]['value'] != address:
            raise ValueError(f'{name}: linker moved the function from its regional address')
        code = function_bytes(elf, name)
        check_overlay_call_sites(config, fn, code)
        check_original_asm(fn, body, code)
        exact = len(code) == fn['size'] and sha(code) == fn['target_sha256']
        rodata = rodata_status(fn, linked['sections'])
        if exact and rodata and not rodata['exact']:
            exact = False
        if not hit:
            remember(directory, key, 'function.o')
        write_text_elf(directory / 'base.elf', code, address, name)
        rows.append(dict(name=name, address=fn['address'], size=fn['size'], compiled_sha256=sha(code), exact=exact))
        print(f'{version["version"]} {name}: {len(code)} bytes, {"EXACT" if exact else "NONMATCHING"}', flush=True)
    write_json(build / 'build.json', dict(version=version['version'], functions=rows))
    bad = [r['name'] for r in rows if not r['exact']]
    print(f'{version["version"]}: {len(rows) - len(bad)} / {len(rows)} exact, '
          f'{sum(r["size"] for r in rows if r["exact"])} bytes; {rebuilt} rebuilt in {time.perf_counter() - started:.1f}s',
          flush=True)
    return bad


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', action='append')
    parser.add_argument('--verify', action='store_true', help='Fresh rebuild without cache (CI)')
    parser.add_argument('--worker', action='store_true', help=argparse.SUPPRESS)
    args = parser.parse_args(argv)
    versions = load_versions(args.version)
    if not args.worker:
        bootstrap()
        if os.name == 'nt':
            command = ['python3', 'regional/tools/match_regional.py', '--worker']
            command += [a for v in args.version or [] for a in ('--version', v)]
            command += ['--verify'] if args.verify else []
            linux_run(command)
            return
    bodies = source_bodies()
    failed = {}
    for version in versions:
        bad = build_version(version, bodies, use_cache=not args.verify)
        if bad:
            failed[version['version']] = bad
    if failed:
        raise SystemExit('Regional rebuild differs: ' + json.dumps(failed))


if __name__ == '__main__':
    main()
