"""Reproduce one already-published MOVIE root without qualifying the whole bank."""
import argparse
import json
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tests'), str(ROOT / 'regional/tools'),
               str(Path(__file__).resolve().parent)]
from compare_builds import exe_info, normalize
from elf32 import function_bytes
from matching_cache import tool_fingerprints
from mips_leaf import execute
import overlay_matching as compiler
from regional_lib import ledger_for, load_versions
from track import EVIDENCE, MOVIE, read_json, sha

NAME = 'MovieSetDoubleDecodeBuffers'


def require(condition, message):
    if not condition:
        raise ValueError(message)


def jal_sites(raw, entry, target):
    return [entry + i * 4 for i, word in enumerate(struct.unpack('<' + str(len(raw) // 4) + 'I', raw))
            if word >> 26 == 3
            and (((entry + i * 4 + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)) == target]


def research():
    unit = read_json(ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == NAME)
    require(fn['size'] == 36 and len(fn['global_symbols']) == 1 and not fn.get('external_functions')
            and not fn.get('forced_match') and not fn.get('rodata'), 'Published MOVIE root changed')
    source = (ROOT / unit['input']).read_bytes()
    require(sha(source) == unit['file_sha256'], 'Original US MOVIE fingerprint changed')
    offset = int(fn['address'], 16) - int(unit['load_address'], 16)
    usbody = source[offset:offset + fn['size']]
    require(sha(usbody) == fn['target_sha256'], 'Original whole US MOVIE root changed')
    source_gp = exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')['gp']
    shape, references = normalize(usbody, source_gp)
    require(len(references) == 1, 'MOVIE root does not have one decoded word reference')
    key = next(iter(references))
    require(references[key][1] == int(fn['global_symbols'][0]['address'], 16),
            'Original US word operand is not the published zero-addend symbol')
    inventory = read_json(ROOT / 'config/regional_overlay_inventory.json')
    original_loaders = {r['version']: r for r in read_json(ROOT / EVIDENCE)['counterparts']}
    rows = []
    for version in [v for v in load_versions() if not v.get('identity_alias_of')]:
        ledger = ledger_for(version)
        functions = {f['name']: f for f in ledger['functions']}
        globals = {f['name']: f for f in ledger['global_symbols']}
        symbols = {f['name']: f for f in ledger['external_functions'] + ledger['functions']}
        image = exe_info(ROOT / version['executable'])
        require(image['sha256'] == version['executable_sha256']
                and image['gp'] == int(version['global_pointer'], 16), 'MOVIE original EXE/startup GP changed')
        start, end = (int(version[k], 16) - image['load'] for k in ('text_start', 'text_end_exclusive'))
        require(sha(image['data'][start:end]) == version['text_sha256'], 'MOVIE original core changed')
        target = next(v for v in inventory['versions'] if v['id'] == version['build'])
        target = next(f for f in target['files'] if f['path'] == 'BIN/MOVIE.OVL')
        bank = (ROOT / 'analysis' / version['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
        require(len(bank) == target['size'] and sha(bank) == target['sha256'], 'Original regional MOVIE changed')
        caller, cache = functions['SysPlayMovie'], functions['SysLoadTextureCacheOverlay']
        entry, cache_entry = int(caller['address'], 16), int(cache['address'], 16)
        caller_body = image['data'][entry - image['load']:entry - image['load'] + caller['size']]
        cache_body = image['data'][cache_entry - image['load']:cache_entry - image['load'] + cache['size']]
        for f, body in ((caller, caller_body), (cache, cache_body)):
            require(sha(body) == f['target_sha256']
                    and function_bytes(ROOT / 'local/build/regional' / version['version'] / f['name'] / 'function.elf',
                                       f['name']) == body, 'MOVIE route lacks its complete exact core C artifact')
        filename = int(globals['SfData_80010050']['address'], 16)
        require(image['data'][filename - image['load']:filename - image['load'] + 10] == b'MOVIE.OVL\0',
                'MOVIE name does not match the original bound C operand')
        destination = int(globals['SfOverlayLoadBase']['address'], 16)
        loader = original_loaders[version['version']]['loader_reference']
        loader_entry = int(loader['address'], 16)
        seen = []
        def capture(args, memory, base):
            seen.append(tuple(args[:3]))
            return 0
        hooks = {int(symbols['strcmp']['address'], 16): lambda args, memory, base: 1,
                 int(symbols['strcpy']['address'], 16): lambda args, memory, base: args[0],
                 loader_entry: capture}
        execute(cache_body, cache_entry, [filename, 0], bytearray(1024), 0x80020000,
                stack_pointer=0x80020100, global_pointer=image['gp'], hooks=hooks)
        require(seen == [(filename, destination, 0)], 'Original cache loader does not pass the actual MOVIE destination')
        loader_body = image['data'][loader_entry - image['load']:loader_entry - image['load'] + 360]
        require(sha(loader_body) == loader['sha256'], 'Original MOVIE file loader changed')
        calls = {at: ((loader_entry + at + 4) & 0xf0000000)
                 | ((struct.unpack_from('<I', loader_body, at)[0] & 0x3ffffff) << 2)
                 for at in (0x30, 0x5c, 0x6c, 0x80, 0xa8, 0x134)}
        for size in (4, len(bank)):
            observed = []
            def file_size(args, memory, base):
                memory[args[1] - base:args[1] - base + 4] = size.to_bytes(4, 'little')
                return 0
            def file_read(args, memory, base):
                observed.append(tuple(args[1:3]))
                return 0
            hooks = {target: lambda args, memory, base: 0 for target in calls.values()}
            hooks[calls[0x80]], hooks[calls[0xa8]] = file_size, file_read
            execute(loader_body, loader_entry, [filename, destination, 0], bytearray(1024), 0x80020000,
                    stack_pointer=0x80020100, global_pointer=image['gp'], hooks=hooks)
            require(observed == [(destination, size)], 'Original MOVIE read route differs')
        address = int(globals[NAME]['address'], 16)
        at = address - destination
        require(0x80010000 <= destination < destination + len(bank) <= 0x80200000
                and 8 <= at < at + 52 <= len(bank), 'MOVIE entry/closed following context exceeds its actual image')
        body = bank[at:at + 36]
        native_shape, native_refs = normalize(body, image['gp'])
        require(native_shape == shape and set(native_refs) == set(references)
                and native_refs[key][0] == references[key][0], 'MOVIE root differs beyond its sole genuine RAM word')
        require(bank[at - 8:at] == source[offset - 8:offset]
                and bank[at - 8:at - 4] == struct.pack('<I', 0x03e00008), 'MOVIE preceding return boundary changed')
        incoming = jal_sites(caller_body, entry, address)
        next_address = int(globals['MovieSetStreamBufferNumSectors']['address'], 16)
        following = jal_sites(caller_body, entry, next_address)
        require(len(incoming) == len(following) == 1 and next_address == address + 36
                and normalize(bank[at + 36:at + 52], image['gp'])[0]
                == normalize(source[offset + 36:offset + 52], source_gp)[0], 'MOVIE exclusive next entry/caller changed')
        word_address = native_refs[key][1]
        for enable in (0, 1, 2, 255, 65537):
            memory = bytearray((i * 29 + 17) & 255 for i in range(64))
            expected = memory[:]
            expected[16:20] = (2 if enable & 255 == 1 else 1).to_bytes(4, 'little')
            result, _ = execute(body, address, [enable], memory, word_address - 16, global_pointer=image['gp'])
            require(result == 1 and memory == expected, 'Original MOVIE word effects/neighbor preservation changed')
        rows.append(dict(
            version=version['version'], build=version['build'], executable_sha256=image['sha256'],
            core_sha256=version['text_sha256'], startup_gp=version['global_pointer'], bank='MOVIE', name=NAME,
            file_sha256=sha(bank), file_size=len(bank), load_address=hex(destination), file_offset=at,
            address=hex(address), size=36, target_sha256=sha(body), normalized_sha256=sha(shape),
            aligned_equal_code_bytes=sum(a == b for a, b in zip(usbody, body)),
            aligned_different_code_bytes=sum(a != b for a, b in zip(usbody, body)),
            filename_address=hex(filename), cache_loader=dict(name=cache['name'], address=cache['address'],
                size=cache['size'], sha256=sha(cache_body), original_effect_cases=1),
            original_loader=dict(address=loader['address'], size=360, sha256=sha(loader_body), original_effect_cases=2),
            caller=dict(name=caller['name'], address=caller['address'], size=caller['size'], sha256=sha(caller_body),
                        genuine_jal=hex(incoming[0])),
            following_context=dict(name='MovieSetStreamBufferNumSectors', address=hex(next_address), size=16,
                                   sha256=sha(bank[at + 36:at + 52]), genuine_jal=hex(following[0])),
            preceding_return_sha256=sha(bank[at - 8:at]), global_symbols=[dict(fn['global_symbols'][0], address=hex(word_address))],
            original_effect_cases=5, progress_credit=0, scope='only_this_closed_36_byte_MOVIE_function_not_whole_bank'))
    return dict(schema_version=1, baseline=dict(function=fn, header=unit['header'], header_sha256=unit['header_sha256'],
                                               file_sha256=unit['file_sha256'], normalized_sha256=sha(shape)), counterparts=rows,
                compiler_cache_enabled=False,
                limits=['Existing complete core C/opaque provider hooks establish the native MOVIE route, not provider algorithm credit.',
                        'One decoded ordinary RAM word is a minimum view, not original declarations, Data credit or allocation capacity.',
                        'Following sector16 is entry/context evidence only; its address variants remain uncredited.',
                        'All other MOVIE bytes and other bank scope remain unknown; US acceptance is unchanged.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['generate', 'verify-originals'])
    parser.add_argument('--us-pin')
    args = parser.parse_args()
    proof = research()
    if args.mode == 'verify-originals':
        recorded = read_json(ROOT / MOVIE)
        require(proof['baseline'] == recorded['baseline']
                and proof['counterparts'] == [{k: v for k, v in r.items() if k != 'compiled'}
                                             for r in recorded['counterparts']], 'Original MOVIE proof changed')
    else:
        require(args.us_pin is not None and len(args.us_pin) == 40
                and all(c in '0123456789abcdef' for c in args.us_pin), 'MOVIE generation requires an authenticated US pin')
        fn = proof['baseline']['function']
        pins = compiler._stable_tools(ROOT, {fn['compiler']})
        compiler._authenticate_tools(ROOT, pins)
        tools = tool_fingerprints(ROOT, {fn['compiler']})
        for row in proof['counterparts']:
            version = next(v for v in load_versions() if v['version'] == row['version'])
            config = dict(version=row['version'], global_pointer=row['startup_gp'], compiler=version['compiler'],
                          compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                          preprocessor_defines=[version['preprocessor_define']])
            selected = dict(fn, address=row['address'], target_sha256=row['target_sha256'], global_symbols=row['global_symbols'])
            unit = dict(id='MOVIE', header=proof['baseline']['header'], header_sha256=proof['baseline']['header_sha256'])
            domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=36)])
            row['compiled'] = {kind: compiler._compile_variant(config, unit, selected, kind,
                               ROOT / 'local/build/regional-movie-first' / row['version'], ROOT, tools, False, domain)
                               for kind in ('native', 'guest')}
            require(all(v['exact'] and v['compiled_size'] == 36 for v in row['compiled'].values()),
                    'MOVIE complete native/guest C differs')
        proof['published_us_commit'] = args.us_pin
        (ROOT / MOVIE).write_text(json.dumps(proof, indent=1) + '\n', encoding='utf-8', newline='\n')
    print('Six closed MOVIE36 ' + ('original contexts' if args.mode == 'verify-originals' else 'original/native/guest proofs')
          + ' verified; whole-bank/data/sector credit remains excluded.')


if __name__ == '__main__':
    main()
