"""Reproduce bounded published INIT counterparts; other regional overlay scopes stay unknown."""
import argparse
import json
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'tests'), str(Path(__file__).resolve().parent)]
from elf32 import function_bytes
from compare_builds import exe_info
from mips_leaf import execute
import overlay_matching as compiler
from track import INVENTORY, REGISTRY, authenticate, inventory_files, read_json, sha

PIN = '05855ca5757cfd64f982bba6b055ae10ee32094b'
LOCAL = ROOT / 'local/regions/verification/overlays-20261211'
EVIDENCE = ROOT / 'regional/overlays/evidence.json'
NAME = 'InitClearRecords'
BOX_CALLERS = {'ObjectMakeMinimumBox': ['GLASSObjInit', 'LIGHTObjInit', 'SWITCHObjInit'],
               'ObjectMakeMaximumBox': ['INTERACTObjInit', 'LIGHTObjInit']}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def words(raw):
    return list(struct.unpack('<' + str(len(raw) // 4) + 'I', raw))


def s16(value):
    return (value & 0x7fff) - (value & 0x8000)


def pair(high, low):
    require(high >> 26 == 15 and low >> 26 == 9
            and (high >> 16 & 31) == (low >> 21 & 31) == (low >> 16 & 31),
            'Expected actual adjacent LUI/ADDIU address pair')
    return ((high & 65535) << 16) + s16(low)


def context(raw, address, main_start, main_end):
    """Only direct MAIN jumps/calls and genuine adjacent RAM address pairs relocate."""
    data = words(raw)
    normalized, roles = data[:], []
    for index, word in enumerate(data):
        opcode = word >> 26
        if opcode in (2, 3):
            target = ((address + index * 4 + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
            require(main_start <= target < main_end, 'Reference transfer outside authenticated MAIN code')
            normalized[index] &= 0xfc000000
            if opcode == 2:
                require(address <= target < address + len(raw), 'Reference J is not an internal control-flow edge')
            roles.append(dict(offset=index * 4, kind='jal' if opcode == 3 else 'j', target=hex(target)))
        if opcode != 15 or index + 1 == len(data):
            continue
        low = data[index + 1]
        base = word >> 16 & 31
        if low >> 21 & 31 != base or low >> 26 not in (9, 0x28):
            continue
        target = ((word & 65535) << 16) + s16(low)
        require(0x80010000 <= target < 0x80200000, 'Reference address pair is not genuine RAM')
        normalized[index] &= 0xffff0000
        normalized[index + 1] &= 0xffff0000
        roles.append(dict(offset=index * 4, low_offset=(index + 1) * 4,
                          kind='RAM_address_pair', target=hex(target)))
    return struct.pack('<' + str(len(data)) + 'I', *normalized), roles


def internal_jumps(roles, address):
    return [(r['offset'], int(r['target'], 16) - address) for r in roles if r['kind'] == 'j']


def write(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=1) + '\n', encoding='utf-8', newline='\n')


def research():
    inventory = read_json(ROOT / INVENTORY)
    files = inventory_files(inventory)
    registry = read_json(ROOT / REGISTRY)
    us = read_json(ROOT / 'config/ps1_matching.json')
    unit = next(b for b in compiler.load_matching(us, ROOT, authenticate=True) if b['id'] == 'INIT')
    fn = next(f for f in unit['functions'] if f['name'] == NAME)
    require(fn['size'] == 68 and fn['global_symbols'] == [] and fn['external_functions'] == [],
            'Published bounded root changed')
    original = (ROOT / unit['input']).read_bytes()
    offset = int(fn['address'], 16) - int(unit['load_address'], 16)
    body = original[offset:offset + fn['size']]
    require(sha(body) == fn['target_sha256'], 'Published US root fingerprint differs')
    loader = next(f for f in us['functions'] if f['name'] == 'SysLoadOverlay')
    require(loader['size'] == 360, 'Published loader reference extent changed')
    us_exe = ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40'
    us_raw = us_exe.read_bytes()
    us_load = struct.unpack_from('<I', us_raw, 0x18)[0]
    start = int(loader['address'], 16)
    loader_bytes = us_raw[start - us_load + 0x800:start - us_load + 0x800 + loader['size']]
    require(sha(loader_bytes) == loader['target_sha256'], 'Published US loader fingerprint differs')
    loader_shape, us_roles = context(loader_bytes, start, int(us['text_start'], 16), int(us['text_end_exclusive'], 16))
    # This complete 36-byte following-entry context contains the genuine JAL and its count=158 delay slot.
    caller = original[offset + 68:offset + 104]
    caller_shape, _ = context(caller, int(fn['address'], 16) + 68, 0x80010000, 0x80200000)
    boundary = original[offset - 8:offset]
    require(words(boundary)[0] & 63 == 8 and (words(boundary)[0] >> 21 & 31) == 31,
            'US root lacks independently closed preceding return')
    rows, comparisons = [], []
    for version in [v for v in registry['versions'] if not v.get('identity_alias_of')]:
        build = version['build']
        directory = ROOT / 'analysis' / build / 'extracted'
        authenticate(build, directory, inventory)
        for path, target in sorted(files[build].items()):
            a = (ROOT / 'analysis/retail-1.0/extracted' / path).read_bytes()
            b = (directory / path).read_bytes()
            common = min(len(a), len(b))
            comparisons.append(dict(
                build=build, path=path, baseline_sha256=sha(a), target_sha256=sha(b),
                common_file_bytes=common, same_offset_equal_bytes=sum(x == y for x, y in zip(a, b)),
                same_offset_different_bytes=sum(x != y for x, y in zip(a, b)),
                baseline_only_tail_bytes=len(a) - common, target_only_tail_bytes=len(b) - common,
                baseline_observed_trailing_zero_bytes=len(a) - len(a.rstrip(b'\0')),
                target_observed_trailing_zero_bytes=len(b) - len(b.rstrip(b'\0'))))
        image = (ROOT / version['executable']).read_bytes()
        require(sha(image) == version['executable_sha256'] and image.startswith(b'PS-X EXE'),
                'Regional original executable identity mismatch')
        load = struct.unpack_from('<I', image, 0x18)[0]
        main_start, main_end = int(version['text_start'], 16), int(version['text_end_exclusive'], 16)
        require(sha(image[main_start - load + 0x800:main_end - load + 0x800]) == version['text_sha256']
                and exe_info(ROOT / version['executable'])['gp'] == int(version['global_pointer'], 16),
                'Regional core/startup GP authentication failed')
        literal = image.index(b'INIT.OVL\0')
        require(image.count(b'INIT.OVL\0') == 1, 'INIT native filename is ambiguous')
        literal_address = load + literal - 0x800
        setups = []
        for at in range(main_start - load + 0x800, main_end - load + 0x800 - 24, 4):
            w = words(image[at:at + 24])
            if w[0] >> 26 == 15 and w[0] >> 16 & 31 == 4 and w[1] >> 26 == 9:
                try:
                    value = pair(w[0], w[1])
                except ValueError:
                    continue
                if value == literal_address:
                    setups.append(at)
        require(len(setups) == 1, 'INIT filename-to-load setup is ambiguous')
        setup = setups[0]
        w = words(image[setup:setup + 24])
        destination = pair(w[2], w[3])
        require(w[2] >> 16 & 31 == 5 and w[4] >> 26 == 3
                and w[5] >> 26 == 0 and w[5] & 63 == 0x21
                and w[5] >> 11 & 31 == 6 and w[5] >> 16 & 31 == 0 and w[5] >> 21 & 31 == 0,
                'Native setup does not pass INIT destination with unbuffered a2=0')
        entry = ((load + setup - 0x800 + 20) & 0xf0000000) | ((w[4] & 0x3ffffff) << 2)
        require(main_start <= entry < entry + 360 <= main_end, 'Loader reference outside actual MAIN core')
        loader_at = entry - load + 0x800
        native_loader = image[loader_at:loader_at + 360]
        shape, relocations = context(native_loader, entry, main_start, main_end)
        require(shape == loader_shape and internal_jumps(relocations, entry) == internal_jumps(us_roles, start)
                and image[loader_at - 8:loader_at] == us_raw[start - us_load + 0x7f8:start - us_load + 0x800],
                'Complete regional loader/reference-entry boundary differs beyond genuine relocation fields')
        bank = (directory / 'BIN/INIT.OVL').read_bytes()
        candidates = [i for i in range(8, len(bank) - 104 + 1, 4) if bank[i:i + 68] == body]
        require(len(candidates) == 1, 'Whole 68-byte counterpart is absent or ambiguous')
        root = candidates[0]
        address = destination + root
        require(0x80010000 <= destination < destination + len(bank) <= 0x80200000,
                'Native overlay load range outside actual RAM')
        require(bank[root - 8:root] == boundary, 'Regional preceding return boundary differs')
        next_shape, _ = context(bank[root + 68:root + 104], address + 68, 0x80010000, 0x80200000)
        require(next_shape == caller_shape, 'Caller identity differs beyond its own actual RAM pair/JAL')
        call = words(bank[root + 92:root + 96])[0]
        require(call >> 26 == 3 and ((call & 0x3ffffff) << 2 | ((address + 96) & 0xf0000000)) == address,
                'Following native caller does not actually call the selected entry')
        incoming = [i for i in range(0, len(bank) - 3, 4)
                    if (word := struct.unpack_from('<I', bank, i)[0]) >> 26 == 3
                    and ((word & 0x3ffffff) << 2 | ((destination + i + 4) & 0xf0000000)) == address]
        require(incoming == [root + 92], 'INIT incoming target is ambiguous')
        # Opaque file-call hooks check the original loader's actual destination argument.
        calls = {o: ((words(native_loader)[o // 4] & 0x3ffffff) << 2) | ((entry + o + 4) & 0xf0000000)
                 for o in (0x30, 0x5c, 0x6c, 0x80, 0xa8, 0x134)}
        for size in (4, len(bank)):
            memory_base, sp = 0x80020000, 0x80020100
            memory = bytearray(1024)
            observed = []
            def file_size(args, memory, base):
                memory[args[1] - base:args[1] - base + 4] = size.to_bytes(4, 'little')
                return 0
            def file_read(args, memory, base):
                observed.append((args[1], args[2]))
                return 0
            hooks = {target: (lambda args, memory, base: 0) for target in calls.values()}
            hooks[calls[0x80]], hooks[calls[0xa8]] = file_size, file_read
            execute(native_loader, entry, [literal_address, destination, 0], memory, memory_base,
                    stack_pointer=sp, hooks=hooks, max_steps=256)
            require(observed == [(destination, size)], 'Original loader did not forward actual INIT destination')
        cases = 0
        for count in (-2147483648, -1, 0, 1, 2, 3, 158):
            initial = bytearray((i * 37 + 19) & 255 for i in range(32 * 158 + 64))
            expected = initial[:]
            for i in range(max(0, count)):
                for field, width in ((0, 1), (12, 4), (16, 4), (4, 4), (8, 4), (24, 4), (28, 4)):
                    at = 16 + i * 32 + field
                    expected[at:at + width] = bytes(width)
            execute(bank[root:root + 68], address, [0x80030010, count], initial, 0x80030000, max_steps=4096)
            require(initial == expected, 'Original clear-records effects differ from the bounded authored record view')
            cases += 1
        rows.append(dict(
            build=build, version=version['version'], executable_sha256=sha(image), core_sha256=version['text_sha256'],
            startup_gp=version['global_pointer'], bank='INIT', file_sha256=sha(bank), load_address=hex(destination),
            native_filename=dict(address=hex(literal_address), size=9, sha256=sha(b'INIT.OVL\0')),
            load_setup=dict(address=hex(load + setup - 0x800), size=24, sha256=sha(image[setup:setup + 24])),
            loader_reference=dict(address=hex(entry), size=360, sha256=sha(native_loader),
                                  normalized_sha256=sha(shape), actual_address_roles=relocations, original_effect_cases=2),
            name=NAME, file_offset=root, address=hex(address), size=68, target_sha256=sha(body),
            preceding_return_sha256=sha(boundary), caller_context=dict(
                address=hex(address + 68), size=36, sha256=sha(bank[root + 68:root + 104]),
                normalized_sha256=sha(next_shape), genuine_jal_address=hex(address + 92)),
            complete_body_candidates=1, actual_bank_jal_incoming_offsets=incoming, original_effect_cases=cases,
            scope='only_this_closed_68_byte_native_function_not_whole_INIT', progress_credit=0))
    result = dict(schema_version=1, published_us_commit=PIN, name=NAME, baseline=dict(
        unit=unit['id'], file_sha256=sha(original), load_address=unit['load_address'], function=fn,
        header=unit['header'], header_sha256=unit['header_sha256'], source_only_reference='config/overlay_matching.json'),
        file_comparisons=comparisons, counterparts=rows,
        limits=[
            'Only INIT InitClearRecords/68 is qualified in each regional image; all other bytes remain unmapped.',
            'MAIN360 and following caller36 are reference contexts, not additional reconstructed C, formal ABI or callee-algorithm credit.',
            'File-call hooks model opaque provider effects; two native loader executions per image establish the unbuffered destination route only.',
            'Seven bounded original-effect cases per image are not extra host-C proofs; record padding and word14 are preserved.',
            'Same-offset byte differences and observed zero suffixes are raw file observations, not code/data/padding classifications.',
            'Exact native/guest compiler proofs are proposed regional counterparts, not generated report progress or publication.',
        ])
    write(LOCAL / 'native.json', result)
    return result


def compile_rows():
    require(not (LOCAL / 'compiled.json').exists(),
            'First compiler receipt already exists; preserve it and use the canonical regional report verifier for a fresh rebuild')
    proof = research()
    config = read_json(ROOT / 'config/ps1_matching.json')
    unit = proof['baseline']
    fn = unit['function']
    pins = compiler._stable_tools(ROOT, {fn['compiler']})
    compiler._authenticate_tools(ROOT, pins)
    from matching_cache import tool_fingerprints
    tools = tool_fingerprints(ROOT, {fn['compiler']})
    for row in proof['counterparts']:
        configured = dict(config, version=row['version'], global_pointer=row['startup_gp'])
        selected = dict(fn, address=row['address'])
        scope = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=68)])
        build = ROOT / 'local/build/regional-overlays-20261211' / row['version']
        row['compiled'] = {
            kind: compiler._compile_variant(configured, dict(id='INIT', header=unit['header'],
                                            header_sha256=unit['header_sha256']), selected, kind,
                                            build, ROOT, tools, False, scope)
            for kind in ('native', 'guest')}
        for kind, result in row['compiled'].items():
            require(result['exact'] and function_bytes(ROOT / result['linked_artifact'], result['symbol'])
                    == (ROOT / 'analysis' / row['build'] / 'extracted/BIN/INIT.OVL').read_bytes()[
                        row['file_offset']:row['file_offset'] + 68], 'Complete linked C differs: ' + kind)
        print(row['version'], 'native+guest full68 exact; cache disabled', flush=True)
    proof['tools'] = pins
    proof['compiler_cache_enabled'] = False
    write(LOCAL / 'compiled.json', proof)


def research_boxes(proof):
    import scan_regional_matching as scan
    config = read_json(ROOT / 'config/ps1_matching.json')
    unit = next(b for b in compiler.load_matching(config, ROOT, authenticate=True) if b['id'] == 'INIT')
    published = {f['name']: f for f in unit['functions']}
    source = dict(load=int(unit['load_address'], 16), data=(ROOT / unit['input']).read_bytes(),
                  gp=exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')['gp'])
    require(sha(source['data']) == proof['baseline']['file_sha256']
            and unit['header_sha256'] == proof['baseline']['header_sha256'], 'Published INIT box context changed')
    rows = []
    for region in proof['counterparts']:
        raw = (ROOT / 'analysis' / region['build'] / 'extracted/BIN/INIT.OVL').read_bytes()
        require(sha(raw) == region['file_sha256'], 'Original INIT changed during box research')
        image = dict(load=int(region['load_address'], 16), data=raw, gp=int(region['startup_gp'], 16))
        coarse = scan.coarse(raw)
        for name, names in BOX_CALLERS.items():
            fn = published[name]
            require(fn['size'] == 188 and not fn['global_symbols'] and not fn['external_functions']
                    and not fn.get('forced_match') and not fn.get('rodata'), 'Published box is not ordinary dependency-free C')
            address = int(fn['address'], 16)
            body = scan.block(source, address, fn['size'])
            require(sha(body) == fn['target_sha256'], 'Published whole box body changed')
            hits = [i for i in range(8, len(raw) - fn['size'] + 1, 4) if raw[i:i + fn['size']] == body]
            require(len(hits) == 1, 'Whole box original is absent or ambiguous')
            offset, anchors = hits[0], []
            target = image['load'] + offset
            boundary = scan.block(source, address - 8, 8)
            require(words(boundary)[0] == 0x03e00008 and raw[offset - 8:offset] == boundary,
                    'Box preceding closed-return boundary changed')
            for caller_name in names:
                caller = published[caller_name]
                start = int(caller['address'], 16)
                original = scan.block(source, start, caller['size'])
                require(sha(original) == caller['target_sha256'], 'Complete published box caller changed')
                candidates = scan.candidates(source, image, coarse, start, caller['size'],
                                             image['load'] + 8, image['load'] + len(raw))
                require(len(candidates) == 1, 'Complete box caller context is absent or ambiguous')
                selected = candidates[0]
                entry = int(selected['address'], 16)
                native = scan.block(image, entry, caller['size'])
                source_shape, source_refs = scan.normalize(original, source['gp'])
                target_shape, target_refs = scan.normalize(native, image['gp'])
                require(source_shape == target_shape and set(source_refs) == set(target_refs)
                        and all(source_refs[k][0] == target_refs[k][0] for k in source_refs),
                        'Box caller differs beyond genuine same-kind references')
                require(all(target_refs[k][1] - entry == value - start for k, (kind, value) in source_refs.items()
                            if kind == 'jump' and start <= value < start + caller['size']),
                        'Box caller internal control-flow edge changed')
                transfers = []
                for i, word in enumerate(words(original)):
                    if word >> 26 != 3 or (((start + i * 4 + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)) != address:
                        continue
                    native_word = words(native)[i]
                    if native_word >> 26 == 3 and (((entry + i * 4 + 4) & 0xf0000000) | ((native_word & 0x3ffffff) << 2)) == target:
                        transfers.append(i * 4)
                require(len(transfers) == 1, 'Corresponding complete caller does not uniquely transfer to box entry')
                call = transfers[0]
                anchors.append(dict(name=caller_name, US_address=caller['address'], address=hex(entry),
                                    size=caller['size'], US_sha256=sha(original), target_sha256=sha(native),
                                    normalized_sha256=sha(source_shape), call_offset=call, callsite=hex(entry + call),
                                    genuine_jal_target=hex(target), unique_full_context=True,
                                    internal_control_flow_preserved=True,
                                    reference_pairs=scan.reference_pairs(source_refs, target_refs)))
            rows.append(dict(**{k: region[k] for k in ('build', 'version', 'executable_sha256', 'core_sha256',
                                                       'startup_gp', 'bank', 'file_sha256', 'load_address')},
                             name=name, file_offset=offset, address=hex(target), size=fn['size'],
                             target_sha256=sha(body), preceding_return_sha256=sha(boundary),
                             preceding_return_context_identical=True, complete_body_candidates=1,
                             complete_caller_anchors=anchors, progress_credit=0,
                             scope='only_this_closed_188_byte_native_function_not_whole_INIT'))
    return unit, rows


def compile_boxes(pin):
    require(pin is not None and len(pin) == 40 and all(c in '0123456789abcdef' for c in pin),
            'Catch-up requires the independently authenticated published US commit')
    recorded = read_json(EVIDENCE)
    fresh = research()
    require(fresh['file_comparisons'] == recorded['file_comparisons']
            and fresh['counterparts'] == [{k: v for k, v in row.items() if k != 'compiled'}
                                         for row in recorded['counterparts']], 'Original INIT loader/68 proof changed')
    unit, rows = research_boxes(fresh)
    functions = {f['name']: f for f in unit['functions']}
    versions = {v['version']: v for v in read_json(ROOT / REGISTRY)['versions']}
    from matching_cache import tool_fingerprints
    pins = compiler._stable_tools(ROOT, {functions[name]['compiler'] for name in BOX_CALLERS})
    compiler._authenticate_tools(ROOT, pins)
    tools = tool_fingerprints(ROOT, {functions[name]['compiler'] for name in BOX_CALLERS})
    for row in rows:
        version = versions[row['version']]
        configured = dict(version=row['version'], global_pointer=row['startup_gp'], compiler=version['compiler'],
                          compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                          preprocessor_defines=[version['preprocessor_define']])
        fn = dict(functions[row['name']], address=row['address'])
        domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=row['size'])])
        row['compiled'] = {kind: compiler._compile_variant(configured, unit, fn, kind,
                            ROOT / 'local/build/regional-overlay-boxes' / row['version'], ROOT, tools, False, domain)
                           for kind in ('native', 'guest')}
        for kind, result in row['compiled'].items():
            require(result['exact'] and sha(function_bytes(ROOT / result['linked_artifact'], result['symbol']))
                    == row['target_sha256'], 'Complete regional box C differs: ' + kind)
        print(row['version'], row['name'], 'whole188 native+guest exact; cache disabled', flush=True)
    recorded.update(schema_version=2, additional_published_us_commit=pin,
                    additional_functions=[functions[name] for name in BOX_CALLERS], additional_counterparts=rows)
    for limit in [
        'Twelve additional INIT box counterparts have independently unique complete published-C caller context, actual JAL entry and unchanged preceding-return boundaries.',
        'The existing independently verified INIT destination/loader and authenticated startup GP are reused, not inferred from a file address shift.',
        'Only 444 closed native code bytes per region are supported. Caller contexts are not code credit; all other file bytes remain unmapped.',
        'These twelve counterparts add 2256 per-region verification bytes and zero unique C; canonical reports and actual remote publication remain separate.',
    ]:
        if limit not in recorded['limits']:
            recorded['limits'].append(limit)
    write(EVIDENCE, recorded)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['research', 'compile', 'export', 'verify-originals', 'catchup-boxes'])
    parser.add_argument('--us-pin', help='independently authenticated published US commit for box catch-up')
    args = parser.parse_args()
    if args.mode == 'research':
        research()
    elif args.mode == 'compile':
        compile_rows()
    elif args.mode == 'export':
        proof = read_json(LOCAL / 'compiled.json')
        require(not EVIDENCE.exists() or read_json(EVIDENCE)['schema_version'] == 1,
                'Legacy export would discard additional box proofs; use catchup-boxes')
        native = research()
        require({k: v for k, v in proof.items() if k not in ('counterparts', 'tools', 'compiler_cache_enabled')}
                == {k: v for k, v in native.items() if k != 'counterparts'}, 'Research snapshot changed before export')
        for row, original in zip(proof['counterparts'], native['counterparts'], strict=True):
            require({k: v for k, v in row.items() if k != 'compiled'} == original, 'Native proof changed before export')
        write(EVIDENCE, proof)
    elif args.mode == 'catchup-boxes':
        compile_boxes(args.us_pin)
    else:
        fresh = research()
        recorded = read_json(EVIDENCE)
        require(fresh['file_comparisons'] == recorded['file_comparisons']
                and fresh['counterparts'] == [{k: v for k, v in row.items() if k != 'compiled'}
                                             for row in recorded['counterparts']], 'Original evidence no longer agrees')
        if recorded['schema_version'] == 2:
            _, boxes = research_boxes(fresh)
            require(boxes == [{k: v for k, v in row.items() if k != 'compiled'}
                              for row in recorded['additional_counterparts']], 'Original box evidence no longer agrees')
    print('Bounded overlay proof operation complete; no progress reports or core bindings changed.')


if __name__ == '__main__':
    main()
