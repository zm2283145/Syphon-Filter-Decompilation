"""Reproduce the registered MovieOutCallback284, not SDK or hardware behavior."""
import argparse
import json
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(Path(__file__).resolve().parent)]
from prove_movie_close import require, sha, exe_info, function_bytes, read_config, tool_fingerprints, compiler
from regional_lib import ledger_for, load_versions
from movie_context import closure, compare_context
from movie_out_effects import effects, registration

OUT = 'regional/overlays/out.json'
OPEN = 'regional/overlays/open.json'
CONTEXTS = [
    ('DecDCToutCallback', 0x8013ec6c, 36, 'MOVIE'),
    ('DMACallback', 0x800e41e4, 48, 'MAIN'),
    ('ResetCallback', 0x800e4184, 48, 'MAIN'),
    ('reset_indirect_initializer', 0x800e4318, 216, 'MAIN'),
    ('DMA_initializer', 0x800e49b4, 76, 'MAIN'),
    ('DMA_callback_setter', 0x800e4b80, 172, 'MAIN'),
    ('DMA_interrupt_dispatch', 0x800e4a00, 384, 'MAIN'),
    ('DMA_clear_eight_slots', 0x800e4c2c, 36, 'MAIN'),
]


def research():
    unit = json.loads((ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json').read_bytes())
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieOutCallback')
    config = read_config(ROOT / 'config/ps1_matching.json')
    us = exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    bank = (ROOT / unit['input']).read_bytes()
    require(us['sha256'] == config['original_executable_sha256'] and sha(bank) == unit['file_sha256'],
            'MovieOutCallback original US executable or bank changed')
    source_entry, source_load = int(fn['address'], 16), int(unit['load_address'], 16)
    source = bank[source_entry-source_load:source_entry-source_load+284]
    graph = closure(source, source_entry)
    require(fn['size'] == 284 and sha(source) == fn['target_sha256']
            and graph['original_reachable_paths_closed'] and graph['checked_reachable_end_exclusive'] == 284
            and not graph['unknown_interior_offsets'], 'MovieOutCallback lacks its complete original closed284 root')
    normalized, source_refs = compare_context(source, source_entry, us['gp'], source, source_entry, us['gp'])
    source_contexts = {}
    for name, at, size, domain in CONTEXTS:
        body = bank[at-source_load:at-source_load+size] if domain == 'MOVIE' else us['data'][at-us['load']:at-us['load']+size]
        shape, refs = compare_context(body, at, us['gp'], body, at, us['gp'])
        source_contexts[name] = dict(name=name, source_address=hex(at), address=hex(at), bank=domain,
            checked_window_size=size, source_sha256=sha(body), target_sha256=sha(body), normalized_sha256=sha(shape),
            original_graph=closure(body, at), original_operand_pairs=refs, function_extent_certified=False, code_credit=0)
    source_row = dict(address=fn['address'], registration_contexts=list(source_contexts.values()),
                      dispatch_pointer_address='0x8010f338', dispatch_table_address='0x8010f318')
    source_effects = effects(source, source_entry, us['gp'], fn['global_symbols'], fn['external_functions'])
    source_registration = registration(source_row, us, bank, source_load)
    opened = json.loads((ROOT / OPEN).read_bytes())
    versions = {v['version']: v for v in load_versions()}
    original_word = lambda image, at: struct.unpack_from('<I', image['data'], at-image['load'])[0]
    rows = []
    for caller in opened['counterparts']:
        version = versions[caller['version']]
        image = exe_info(ROOT / version['executable'])
        start = int(version['text_start'], 16)
        require(image['sha256'] == version['executable_sha256'] and image['gp'] == int(version['global_pointer'], 16)
                and sha(image['data'][start-image['load']:start-image['load']+version['text_size']]) == version['text_sha256'],
                'MovieOutCallback regional full executable/core/GP changed')
        native_bank = (ROOT / 'analysis' / caller['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
        require(sha(native_bank) == caller['file_sha256'], 'MovieOutCallback regional whole bank changed')
        load = int(caller['load_address'], 16)
        incoming = [r for r in caller['original_operand_pairs'] if int(r['source_address'], 16) == source_entry]
        require(len(incoming) == 1 and incoming[0]['kind'] == 'absolute' and incoming[0]['offset'] == 512,
                'MovieOutCallback has no independently bound MovieOpen registration argument')
        entry = int(incoming[0]['target_address'], 16)
        caller_body = native_bank[caller['file_offset']:caller['file_offset']+596]
        folder = ROOT / 'local/build/regional' / caller['version'] / 'overlay-matching/MOVIE/MovieOpen/native'
        require(sha(caller_body) == caller['target_sha256'] and function_bytes(folder / 'function.elf', 'MovieOpen') == caller_body,
                'MovieOutCallback lacks its complete independently linked MovieOpen596 registration caller')
        relocs = subprocess.check_output(['mipsel-linux-gnu-objdump', '-r', str(folder / 'function.o')]).decode()
        callback_relocs = [(int(at, 16), kind) for at, kind in re.findall(
            r'^([0-9a-f]+)\s+(R_MIPS_\w+)\s+MovieOutCallback\s*$', relocs, re.MULTILINE)]
        provider_calls = [int(at, 16) for at in re.findall(
            r'^([0-9a-f]+)\s+R_MIPS_26\s+DecDCToutCallback\s*$', relocs, re.MULTILINE)]
        require(callback_relocs == [(508, 'R_MIPS_HI16'), (512, 'R_MIPS_LO16')] and provider_calls == [516]
                and (struct.unpack_from('<I', caller_body, 512)[0] >> 16 & 31) == 4,
                'MovieOutCallback registration argument lacks genuine named HI/LO and provider JAL relocations')
        body = native_bank[entry-load:entry-load+284]
        shape, refs = compare_context(source, source_entry, us['gp'], body, entry, image['gp'])
        require(len(body) == 284 and native_bank.count(body) == 1 and closure(body, entry) == graph,
                'MovieOutCallback original regional284 root is not unique and closed')
        mapping = {}
        for ref in refs:
            old, new = int(ref['source_address'], 16), int(ref['target_address'], 16)
            require(old not in mapping or mapping[old] == new, 'MovieOutCallback decoded RAM/callee roles conflict')
            mapping[old] = new
        views = [dict(g, address=hex(mapping[int(g['address'], 16)])) for g in fn['global_symbols']]
        for view, old_view in zip(views, fn['global_symbols'], strict=True):
            old, new = int(old_view['address'], 16), int(view['address'], 16)
            require(all(int(ref['target_address'], 16) == new+int(ref['source_address'], 16)-old for ref in refs
                        if old <= int(ref['source_address'], 16) < old+old_view['size']),
                    'MovieOutCallback minimum-view subfield operands conflict')
        providers = [dict(p, address=hex(mapping[int(p['address'], 16)])) for p in fn['external_functions']]
        known_views = {g['name']: g for g in caller['global_symbols']}
        require(all(g == known_views[g['name']] for g in views if g['name'] in known_views),
                'MovieOutCallback minimum RAM views differ from independent MovieOpen')
        sdk = next(c for c in caller['callee_contexts'] if c['name'] == 'DecDCToutCallback')
        addresses, complete_map, qualified = {'DecDCToutCallback': int(sdk['address'], 16)}, {}, []
        for name, old_entry, size, domain in CONTEXTS:
            if name == 'reset_indirect_initializer':
                pointer = complete_map[0x8010f338]
                table = original_word(image, pointer)
                require(original_word(image, table+4) == 0, 'MovieOutCallback original DMA dispatch table is not initially null')
                addresses[name] = original_word(image, table+12)
            elif name == 'ResetCallback':
                reset = next(c for c in caller['callee_contexts'] if c['name'] == 'DecDCTReset')
                addresses[name] = int(next(r['target_address'] for r in reset['original_operand_pairs']
                                          if int(r['source_address'], 16) == old_entry), 16)
            elif name not in addresses:
                addresses[name] = complete_map[old_entry]
            target = addresses[name]
            original = bank[old_entry-source_load:old_entry-source_load+size] if domain == 'MOVIE' else us['data'][old_entry-us['load']:old_entry-us['load']+size]
            native = native_bank[target-load:target-load+size] if domain == 'MOVIE' else image['data'][target-image['load']:target-image['load']+size]
            context_shape, pairs = compare_context(original, old_entry, us['gp'], native, target, image['gp'])
            require(closure(native, target) == source_contexts[name]['original_graph'],
                    'MovieOutCallback SDK context graph changed')
            for pair in pairs:
                old, new = int(pair['source_address'], 16), int(pair['target_address'], 16)
                require(old not in complete_map or complete_map[old] == new, 'MovieOutCallback SDK context roles conflict')
                complete_map[old] = new
            qualified.append(dict(source_contexts[name], address=hex(target), target_sha256=sha(native),
                                  normalized_sha256=sha(context_shape), original_operand_pairs=pairs))
        ledger, provider_status = ledger_for(version), []
        for provider, old in zip(providers, fn['external_functions'], strict=True):
            name, original_entry, target = provider['name'], int(old['address'], 16), int(provider['address'], 16)
            known = next((f for f in ledger['functions'] if f['name'] == name), None)
            if known:
                require(int(known['address'], 16) == target, 'MovieOutCallback existing MAIN provider binding changed')
                provider_status.append(dict(name=name, address=hex(target), kind='existing_MAIN_binding', code_credit=0))
                continue
            if name == 'DecDCTout':
                size = 148
                original, native = bank[original_entry-source_load:original_entry-source_load+size], native_bank[target-load:target-load+size]
            else:
                entries = json.loads((ROOT / config['function_inventory']).read_bytes())['entries']
                size = min(int(e['address'], 16) for e in entries if int(e['address'], 16) > original_entry)-original_entry
                original, native = us['data'][original_entry-us['load']:original_entry-us['load']+size], image['data'][target-image['load']:target-image['load']+size]
            _, pairs = compare_context(original, original_entry, us['gp'], native, target, image['gp'])
            require(closure(original, original_entry) == closure(native, target), 'MovieOutCallback opaque provider context changed')
            provider_status.append(dict(name=name, address=hex(target), kind='opaque_original_context', checked_window_size=size,
                source_sha256=sha(original), target_sha256=sha(native), original_operand_pairs=pairs,
                original_graph=closure(native, target), code_credit=0, function_extent_certified=False))
        neighbors = []
        for name, at in [('MovieStartDecode', entry-156), ('MovieReadFrame', entry+284)]:
            other = next(f for f in unit['functions'] if f['name'] == name)
            old, size = int(other['address'], 16), other['size']
            a, b = bank[old-source_load:old-source_load+size], native_bank[at-load:at-load+size]
            _, pairs = compare_context(a, old, us['gp'], b, at, image['gp'])
            neighbors.append(dict(name=name, address=hex(at), checked_window_size=size, source_sha256=sha(a),
                target_sha256=sha(b), original_operand_pairs=pairs, function_identity_and_extent_certified=False, code_credit=0))
        equal = sum(a == b for a, b in zip(source, body, strict=True))
        row = dict({k: caller[k] for k in ('version', 'build', 'executable_sha256', 'core_sha256', 'startup_gp',
                                          'file_sha256', 'file_size', 'load_address')},
            bank='MOVIE', name=fn['name'], address=hex(entry), file_offset=entry-load, size=284, target_sha256=sha(body),
            normalized_sha256=sha(shape), original_graph=graph, original_operand_pairs=refs, global_symbols=views,
            external_functions=providers, provider_contexts=provider_status, registration_contexts=qualified,
            dispatch_pointer_address=hex(complete_map[0x8010f338]), dispatch_table_address=hex(table),
            initial_DMA_slot=0, original_initializer_entry=hex(addresses['reset_indirect_initializer']),
            adjacent_contexts=neighbors, aligned_equal_code_bytes=equal, aligned_different_code_bytes=284-equal,
            caller=dict(name='MovieOpen', address=caller['address'], size=596, sha256=sha(caller_body),
                callback_named_relocations=[list(r) for r in callback_relocs], provider_named_JAL_offsets=provider_calls,
                object_sha256=sha((folder / 'function.o').read_bytes())),
            declared_forced_constraints=fn['forced_match'], progress_credit=0,
            scope='only_this_closed_284_byte_MOVIE_function_not_SDK_or_hardware')
        row['original_effects'] = effects(body, entry, image['gp'], views, providers)
        row['original_registration'] = registration(row, image, native_bank, load)
        require(row['original_effects'] == source_effects and row['original_registration'] == source_registration,
                'MovieOutCallback original regional ordered effects or registration differ')
        rows.append(row)
    return dict(schema_version=1, compiler_cache_enabled=False, movie_open_context_sha256=sha((ROOT / OPEN).read_bytes()),
        baseline=dict(function=fn, header=unit['header'], header_sha256=unit['header_sha256'], file_sha256=sha(bank),
            normalized_sha256=sha(normalized), source_graph=graph, source_operand_pairs=source_refs, source_effects=source_effects,
            source_registration=source_registration, registration_contexts=list(source_contexts.values())),
        counterparts=rows, limits=[
            'Only declared-forced MovieOutCallback284 gains regional C verification; zero unique C/Data.',
            'Runtime cases execute original initialization, eight-slot clear and returned DMA setter; other SDK calls stay opaque.',
            'MMIO checks cover word-write operands only, not hardware behavior, W1C or delivered interrupts.',
            'Dispatch and other context lengths are checked windows, not certified SDK function extents or implementation credit.',
            'Callback cases execute separately, with explicit opaque provider mutations and minimum typed RAM views.',
            'No allocation capacity, Data, whole overlay or native-image linkage is inferred.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['generate', 'verify-originals'])
    parser.add_argument('--us-pin', default='60573aa477ebdad4cda371e8539e40c91b1f8a4a')
    args = parser.parse_args()
    proof = research()
    if args.mode == 'verify-originals':
        saved = json.loads((ROOT / OUT).read_bytes())
        require(all(proof[k] == saved[k] for k in proof if k != 'counterparts')
                and len(proof['counterparts']) == len(saved['counterparts'])
                and all(all(row[k] == old[k] for k in row) for row, old in zip(proof['counterparts'], saved['counterparts'], strict=True)),
                'MovieOutCallback original source/image/registration/effect proof changed')
    else:
        require(re.fullmatch(r'[0-9a-f]{40}', args.us_pin) is not None, 'MovieOutCallback requires a pinned published US source')
        fn = proof['baseline']['function']
        compiler._authenticate_tools(ROOT, compiler._stable_tools(ROOT, {fn['compiler']}))
        tools = tool_fingerprints(ROOT, {fn['compiler']})
        versions = {v['version']: v for v in load_versions()}
        for row in proof['counterparts']:
            version = versions[row['version']]
            config = dict(version=version['version'], global_pointer=version['global_pointer'], compiler=version['compiler'],
                compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                preprocessor_defines=[version['preprocessor_define']])
            selected = dict(fn, address=row['address'], target_sha256=row['target_sha256'],
                            global_symbols=row['global_symbols'], external_functions=row['external_functions'])
            unit = dict(id='MOVIE', header=proof['baseline']['header'], header_sha256=proof['baseline']['header_sha256'])
            domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=284)])
            row['compiled'] = {kind: compiler._compile_variant(config, unit, selected, kind,
                ROOT / 'local/build/regional-movie-out-first' / row['version'], ROOT, tools, False, domain)
                for kind in ('native', 'guest')}
            require(all(c['exact'] and c['compiled_size'] == 284 for c in row['compiled'].values()),
                    'MovieOutCallback complete native/guest C does not match the independent original284 root')
            print(row['version'], 'registered MovieOutCallback284 native/guest exact; hardware/SDK/Data uncredited', flush=True)
        proof['published_us_commit'] = args.us_pin
        (ROOT / OUT).write_text(json.dumps(proof, indent=1)+'\n', encoding='utf-8', newline='\n')
    print('Six complete original callbacks verified; hardware delivery and publication remain separate.')


if __name__ == '__main__':
    main()
