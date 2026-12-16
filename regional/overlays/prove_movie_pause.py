"""Reproduce MoviePause108 from the independently proven MovieClose callers."""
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
from mips_leaf import execute
from movie_context import closure, compare_context

PAUSE = 'regional/overlays/pause.json'
CLOSE = 'regional/overlays/close.json'
CASES = [(0, 0, 0, 0), (0, 255, 0xffffffff, 0), (1, 1, 0, 0), (2, 255, 0x80000000, 0),
         (1, 0, 0, 0), (255, 0, 0xffffffff, 0), (2, 0, 0x80000000, 17)]


def effects(body, entry, gp, views, providers):
    fields = {g['name']: g for g in views}
    base = min(int(g['address'], 16) for g in views) - 16
    end = max(int(g['address'], 16) + g['size'] for g in views) + 16
    result = []
    for opened, paused, stream_end, opaque_return in CASES:
        memory = bytearray([0xa7] * (end - base))
        for name, value in [('sf_movie_open', opened), ('sf_movie_paused', paused), ('sf_movie_stream_end', stream_end)]:
            field = fields[name]
            offset = int(field['address'], 16) - base
            memory[offset:offset + field['size']] = value.to_bytes(field['size'], 'little')
        before, calls, hooks = bytes(memory), [], {}
        for provider in providers:
            name = provider['name']

            def hook(arguments, data, start, name=name):
                calls.append(dict(name=name, arguments=list(arguments[:3 if name == 'StSetMask' else 1])))
                return opaque_return

            hooks[int(provider['address'], 16)] = hook
        value, _ = execute(body, entry, [], bytearray(1024), 0x80020000, stack_pointer=0x80020100,
                           max_steps=256, global_pointer=gp, hooks=hooks, data_regions={base: memory})
        change = bool(opened and not paused)
        expected = [dict(name='StSetMask', arguments=[1, 0, stream_end]),
                    dict(name='EGSFileStreamPause', arguments=[1])] if change else []
        address = int(fields['sf_movie_paused']['address'], 16)
        require(value == (0 if opened else 0x1c) and calls == expected
                and memory[address - base] == (1 if change else paused),
                'MoviePause original return, provider order/arguments or paused-byte effect differs')
        require(all(a == b or base + i == address for i, (a, b) in enumerate(zip(before, memory))),
                'MoviePause changed another minimum RAM view or neighboring byte')
        result.append(dict(opened_flag=opened, paused_flag=paused, stream_end=stream_end,
                           opaque_provider_return=opaque_return, result=value, opaque_provider_calls=calls,
                           only_paused_byte_may_change=True, minimum_views_and_neighbors_preserved=True))
    return result


def research():
    unit = json.loads((ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json').read_bytes())
    fn = next(f for f in unit['functions'] if f['name'] == 'MoviePause')
    config = read_config(ROOT / 'config/ps1_matching.json')
    us = exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    bank = (ROOT / unit['input']).read_bytes()
    require(us['sha256'] == config['original_executable_sha256'] and sha(bank) == unit['file_sha256'],
            'MoviePause original US executable or MOVIE bank changed')
    source_entry, source_load = int(fn['address'], 16), int(unit['load_address'], 16)
    source = bank[source_entry - source_load:source_entry - source_load + 108]
    require(fn['size'] == 108 and sha(source) == fn['target_sha256'], 'MoviePause complete original US108 root differs')
    graph = closure(source, source_entry)
    require(graph['original_reachable_paths_closed'] and graph['checked_reachable_end_exclusive'] == 108
            and not graph['unknown_interior_offsets'], 'MoviePause complete US108 original graph is not closed')
    sdk_address = int(next(c['address'] for c in fn['external_functions'] if c['name'] == 'StSetMask'), 16)
    sdk = us['data'][sdk_address - us['load']:sdk_address - us['load'] + 32]
    sdk_graph = closure(sdk, sdk_address)
    require(sdk_graph['original_reachable_paths_closed'] and sdk_graph['checked_reachable_end_exclusive'] == 28
            and sdk_graph['trailing_context_bytes_not_assigned_to_code'] == 4,
            'MoviePause SDK32 context lost its closed28 reachable window and unassigned4-byte context')
    sdk_normalized, _ = compare_context(sdk, sdk_address, us['gp'], sdk, sdk_address, us['gp'])
    normalized, _ = compare_context(source, source_entry, us['gp'], source, source_entry, us['gp'])
    closed = json.loads((ROOT / CLOSE).read_bytes())
    opened = json.loads((ROOT / 'regional/overlays/open.json').read_bytes())
    versions = {v['version']: v for v in load_versions()}
    source_effects = effects(source, source_entry, us['gp'], fn['global_symbols'], fn['external_functions'])
    rows = []
    for context in closed['counterparts']:
        version = versions[context['version']]
        image = exe_info(ROOT / version['executable'])
        start = int(version['text_start'], 16)
        require(image['sha256'] == version['executable_sha256'] and image['gp'] == int(version['global_pointer'], 16)
                and sha(image['data'][start - image['load']:start - image['load'] + version['text_size']])
                == version['text_sha256'], 'MoviePause original regional executable/core/GP changed')
        native_bank = (ROOT / 'analysis' / context['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
        require(sha(native_bank) == context['file_sha256'], 'MoviePause original regional bank changed')
        bound = next(c for c in context['external_functions'] if c['name'] == fn['name'])
        entry, load = int(bound['address'], 16), int(context['load_address'], 16)
        body = native_bank[entry - load:entry - load + 108]
        shape, refs = compare_context(source, source_entry, us['gp'], body, entry, image['gp'])
        require(len(body) == 108 and native_bank.count(body) == 1 and shape == normalized and closure(body, entry) == graph,
                'MoviePause original regional108 root is not unique, normalized-equal and closed')
        caller = native_bank[context['file_offset']:context['file_offset'] + 92]
        folder = ROOT / 'local/build/regional' / version['version'] / 'overlay-matching/MOVIE/MovieClose/native'
        require(sha(caller) == context['target_sha256'] and function_bytes(folder / 'function.elf', 'MovieClose') == caller,
                'MoviePause lacks the complete original and independently proven named C MovieClose caller')
        relocs = subprocess.check_output(['mipsel-linux-gnu-objdump', '-r', str(folder / 'function.o')]).decode()
        calls = [int(at, 16) for at in re.findall(r'^([0-9a-f]+)\s+R_MIPS_26\s+MoviePause\s*$', relocs, re.MULTILINE)]
        require(calls and all((struct.unpack_from('<I', caller, at)[0] >> 26 == 3 and
                              ((((int(context['address'], 16) + at + 4) & 0xf0000000) |
                                ((struct.unpack_from('<I', caller, at)[0] & 0x3ffffff) << 2)) == entry)) for at in calls),
                'MoviePause named object relocation lacks a genuine original MovieClose JAL')
        mapping = {}
        for ref in refs:
            old, new = int(ref['source_address'], 16), int(ref['target_address'], 16)
            require(old not in mapping or mapping[old] == new, 'MoviePause individually decoded original bindings conflict')
            mapping[old] = new
        views = [dict(g, address=hex(mapping[int(g['address'], 16)])) for g in fn['global_symbols']]
        known = next(r for r in opened['counterparts'] if r['version'] == context['version'])
        known_views = {g['name']: int(g['address'], 16) for g in known['global_symbols']}
        require(all(int(g['address'], 16) == known_views[g['name']] for g in views),
                'MoviePause minimum RAM views differ from independently qualified MovieOpen')
        providers = [dict(c, address=hex(mapping[int(c['address'], 16)])) for c in fn['external_functions']]
        target_sdk = int(providers[0]['address'], 16)
        sdk_body = image['data'][target_sdk - image['load']:target_sdk - image['load'] + 32]
        sdk_shape, sdk_refs = compare_context(sdk, sdk_address, us['gp'], sdk_body, target_sdk, image['gp'])
        require(sdk_shape == sdk_normalized and closure(sdk_body, target_sdk) == sdk_graph,
                'MoviePause original opaque SDK32 context differs beyond decoded GP/RAM roles')
        ledger = ledger_for(version)
        stream = next(f for f in ledger['functions'] if f['name'] == 'EGSFileStreamPause')
        require(int(stream['address'], 16) == int(providers[1]['address'], 16),
                'MoviePause stream provider is not its independently matched MAIN binding')
        neighbors = []
        for name, at in [('MovieWaitTillFinishDrawFrame', entry - 128), ('MovieUnpause', entry + 108)]:
            original = next(f for f in unit['functions'] if f['name'] == name)
            address, size = int(original['address'], 16), original['size']
            source_neighbor = bank[address - source_load:address - source_load + size]
            target_neighbor = native_bank[at - load:at - load + size]
            _, pairs = compare_context(source_neighbor, address, us['gp'], target_neighbor, at, image['gp'])
            neighbors.append(dict(name=name, address=hex(at), checked_window_size=size,
                                  source_sha256=sha(source_neighbor), target_sha256=sha(target_neighbor),
                                  original_operand_pairs=pairs, function_identity_and_extent_certified=False, code_credit=0))
        require(int(neighbors[1]['address'], 16) + 76 == int(context['address'], 16),
                'MoviePause closed108 end and following76 context no longer meet the independent MovieClose entry')
        native_effects = effects(body, entry, image['gp'], views, providers)
        require(native_effects == source_effects, 'MoviePause regional original effects differ')
        equal = sum(a == b for a, b in zip(source, body, strict=True))
        rows.append(dict(version=version['version'], build=version['build'], executable_sha256=image['sha256'],
                         core_sha256=version['text_sha256'], startup_gp=version['global_pointer'],
                         file_sha256=sha(native_bank), file_size=len(native_bank), load_address=hex(load), bank='MOVIE',
                         name=fn['name'], file_offset=entry - load, address=hex(entry), size=108,
                         target_sha256=sha(body), normalized_sha256=sha(shape), original_graph=graph,
                         original_operand_pairs=refs, global_symbols=views, external_functions=providers,
                         sdk_context=dict(name='StSetMask', address=hex(target_sdk), checked_window_size=32,
                                          source_sha256=sha(sdk), target_sha256=sha(sdk_body),
                                          normalized_sha256=sha(sdk_shape), original_graph=sdk_graph,
                                          original_operand_pairs=sdk_refs, function_extent_certified=False, code_credit=0),
                         main_provider=dict(name='EGSFileStreamPause', address=stream['address'],
                                            target_sha256=stream['target_sha256'], kind='existing_MAIN_binding', code_credit=0),
                         adjacent_contexts=neighbors, original_effects=native_effects, progress_credit=0,
                         scope='only_this_closed_108_byte_MOVIE_function_not_providers_or_whole_bank',
                         aligned_equal_code_bytes=equal, aligned_different_code_bytes=108 - equal,
                         caller=dict(name='MovieClose', address=context['address'], size=92, sha256=sha(caller),
                                     genuine_named_call_offsets=calls, object_sha256=sha((folder / 'function.o').read_bytes()))))
    return dict(schema_version=1, compiler_cache_enabled=False, movie_close_context_sha256=sha((ROOT / CLOSE).read_bytes()),
                baseline=dict(function=fn, header=unit['header'], header_sha256=unit['header_sha256'],
                              file_sha256=sha(bank), normalized_sha256=sha(normalized), source_graph=graph,
                              source_effects=source_effects, sdk_source_sha256=sha(sdk), sdk_source_graph=sdk_graph,
                              sdk_normalized_sha256=sha(sdk_normalized)), counterparts=rows,
                limits=['Only MoviePause108 has new C credit; both providers remain opaque ABI seams in original effect cases.',
                        'StSetMask checks32 original bytes with28 reachable and4 unassigned; no SDK function extent or code credit.',
                        'Adjacent128/76 source windows have no regional function-identity/extent or implementation credit.',
                        'Minimum RAM views, Data, allocation capacity and whole-overlay/native-image linkage remain separate.',
                        'Six independent release verifications reuse published US C; no unique reconstructed C is added.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['generate', 'verify-originals'])
    parser.add_argument('--us-pin', default='92a4b4939ba736988114693bd085208b28a06a00')
    args = parser.parse_args()
    proof = research()
    if args.mode == 'verify-originals':
        saved = json.loads((ROOT / PAUSE).read_bytes())
        require(all(proof[k] == saved[k] for k in proof if k != 'counterparts')
                and len(proof['counterparts']) == len(saved['counterparts'])
                and all(all(row[k] == old[k] for k in row)
                        for row, old in zip(proof['counterparts'], saved['counterparts'], strict=True)),
                'MoviePause original source/image/caller/binding/context/effect proof changed')
    else:
        require(re.fullmatch(r'[0-9a-f]{40}', args.us_pin) is not None, 'MoviePause requires a pinned published US source')
        fn = proof['baseline']['function']
        compiler._authenticate_tools(ROOT, compiler._stable_tools(ROOT, {fn['compiler']}))
        tools = tool_fingerprints(ROOT, {fn['compiler']})
        versions = {v['version']: v for v in load_versions()}
        for row in proof['counterparts']:
            version = versions[row['version']]
            config = dict(version=row['version'], global_pointer=row['startup_gp'], compiler=version['compiler'],
                          compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                          preprocessor_defines=[version['preprocessor_define']])
            selected = dict(fn, address=row['address'], target_sha256=row['target_sha256'],
                            global_symbols=row['global_symbols'], external_functions=row['external_functions'])
            unit = dict(id='MOVIE', header=proof['baseline']['header'], header_sha256=proof['baseline']['header_sha256'])
            domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=108)])
            row['compiled'] = {kind: compiler._compile_variant(config, unit, selected, kind,
                ROOT / 'local/build/regional-movie-pause-first' / row['version'], ROOT, tools, False, domain)
                for kind in ('native', 'guest')}
            require(all(c['exact'] and c['compiled_size'] == 108 for c in row['compiled'].values()),
                    'MoviePause complete native/guest C does not match its independent original108 root')
            print(row['version'], 'complete native/guest MoviePause108 exact; providers/Data uncredited', flush=True)
        proof['published_us_commit'] = args.us_pin
        (ROOT / PAUSE).write_text(json.dumps(proof, indent=1) + '\n', encoding='utf-8', newline='\n')
    print('Six complete original MoviePause108 roots verified; publication remains separate.')


if __name__ == '__main__':
    main()
