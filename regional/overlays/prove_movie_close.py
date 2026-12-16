"""Reproduce only MovieClose92 from the independently proven MovieOpen callers."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'regional/tools'), str(Path(__file__).resolve().parent)]
from prove_init import require
from compare_builds import exe_info
from elf32 import function_bytes
from matching_config import read_config
from matching_cache import tool_fingerprints
from regional_lib import ledger_for, load_versions
from mips_leaf import execute
from movie_context import closure, compare_context
import overlay_matching as compiler

CLOSE = 'regional/overlays/close.json'
OPEN = 'regional/overlays/open.json'
sha = lambda data: hashlib.sha256(data).hexdigest()


def effects(body, entry, views, callees, gp):
    fields = {g['name']: g for g in views}
    result = []
    cases = [(0, 0, 0), (0, 0x12345678, 0), (1, 0, 0), (2, 0x12345678, 0),
             (255, 0x87654321, 0), (1, 0x12345678, 17)]
    arities = dict(MoviePause=0, StUnSetRing=0, DecDCTReset=1, DecDCToutCallback=1, EGSFileClose=1)
    for flag, file_value, provider_result in cases:
        buffers = {int(g['address'], 16) - 16: bytearray([0xa7] * (g['size'] + 32)) for g in views}
        file, opened = fields['sf_movie_file'], fields['sf_movie_open']
        file_address, open_address = int(file['address'], 16), int(opened['address'], 16)
        buffers[file_address - 16][16:20] = file_value.to_bytes(4, 'little')
        buffers[open_address - 16][16] = flag
        before = {a: bytes(data) for a, data in buffers.items()}
        calls, hooks = [], {}
        for callee in callees:
            name = callee['name']

            def hook(arguments, memory, base, name=name):
                args = list(arguments[:arities[name]])
                if name == 'EGSFileClose':
                    require(args == [file_address], 'MovieClose file-pointer argument differs')
                    args = ['sf_movie_file']
                calls.append(dict(name=name, arguments=args))
                return provider_result

            hooks[int(callee['address'], 16)] = hook
        value, _ = execute(body, entry, [], bytearray(1024), 0x80020000, stack_pointer=0x80020100,
                           max_steps=256, global_pointer=gp, hooks=hooks, data_regions=buffers)
        expected = [dict(name=name, arguments=args) for name, args in [
            ('MoviePause', []), ('StUnSetRing', []), ('DecDCTReset', [0]),
            ('DecDCToutCallback', [0]), ('EGSFileClose', ['sf_movie_file'])]] if flag else []
        require(value == 0 and calls == expected and buffers[open_address - 16][16] == 0,
                'MovieClose original return, call order or open-byte effects differ')
        require(all(old == new or start + i == open_address for start, data in buffers.items()
                    for i, (old, new) in enumerate(zip(before[start], data))),
                'MovieClose modified the file word or neighboring minimum-view bytes')
        result.append(dict(opened_flag=flag, file_value=file_value, opaque_provider_result=provider_result,
                           result=value, opaque_provider_calls=calls, only_open_byte_cleared=True,
                           file_word_and_neighbors_preserved=True))
    return result


def research():
    unit = json.loads((ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json').read_bytes())
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieClose')
    config = read_config(ROOT / 'config/ps1_matching.json')
    us = exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    source_bank = (ROOT / unit['input']).read_bytes()
    require(us['sha256'] == config['original_executable_sha256'] and sha(source_bank) == unit['file_sha256'],
            'MovieClose original US image or bank changed')
    source_load, source_entry = int(unit['load_address'], 16), int(fn['address'], 16)
    source = source_bank[source_entry - source_load:source_entry - source_load + 92]
    require(fn['size'] == 92 and sha(source) == fn['target_sha256'], 'MovieClose complete US92 root differs')
    graph = closure(source, source_entry)
    require(graph['original_reachable_paths_closed'] and graph['checked_reachable_end_exclusive'] == 92
            and not graph['unknown_interior_offsets'], 'MovieClose original US root is not closed')
    opened = json.loads((ROOT / OPEN).read_bytes())
    versions = {v['version']: v for v in load_versions()}
    entries = sorted(json.loads((ROOT / config['function_inventory']).read_bytes())['entries'],
                     key=lambda entry: int(entry['address'], 16))
    source_effects = effects(source, source_entry, fn['global_symbols'], fn['external_functions'], us['gp'])
    normalized, _ = compare_context(source, source_entry, us['gp'], source, source_entry, us['gp'])
    rows = []
    for context in opened['counterparts']:
        version = versions[context['version']]
        ledger = ledger_for(version)
        image = exe_info(ROOT / version['executable'])
        start = int(version['text_start'], 16)
        require(image['sha256'] == version['executable_sha256']
                and image['gp'] == int(version['global_pointer'], 16)
                and sha(image['data'][start - image['load']:start - image['load'] + version['text_size']])
                == version['text_sha256'], 'MovieClose original regional executable/core/GP changed')
        bank = (ROOT / 'analysis' / context['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
        require(sha(bank) == context['file_sha256'], 'MovieClose original regional MOVIE changed')
        entry = int(next(c['address'] for c in context['external_functions'] if c['name'] == fn['name']), 16)
        load, offset = int(context['load_address'], 16), entry - int(context['load_address'], 16)
        body = bank[offset:offset + 92]
        require(len(body) == 92 and bank.count(body) == 1, 'MovieClose complete original root is not unique')
        shape, refs = compare_context(source, source_entry, us['gp'], body, entry, image['gp'])
        require(shape == normalized and closure(body, entry) == graph, 'MovieClose native original graph differs')
        caller = bank[context['file_offset']:context['file_offset'] + context['size']]
        folder = ROOT / 'local/build/regional' / version['version'] / 'overlay-matching/MOVIE/MovieOpen/native'
        require(sha(caller) == context['target_sha256']
                and function_bytes(folder / 'function.elf', 'MovieOpen') == caller,
                'MovieClose lacks the complete original and already-proven named C MovieOpen caller')
        relocs = subprocess.check_output(['mipsel-linux-gnu-objdump', '-r', str(folder / 'function.o')]).decode()
        calls = [int(at, 16) for at in re.findall(
            r'^([0-9a-f]+)\s+R_MIPS_26\s+MovieClose\s*$', relocs, re.MULTILINE)]
        require(calls and all((struct.unpack_from('<I', caller, at)[0] >> 26 == 3 and
                              ((((int(context['address'], 16) + at + 4) & 0xf0000000) |
                                ((struct.unpack_from('<I', caller, at)[0] & 0x3ffffff) << 2)) == entry))
                             for at in calls), 'MovieClose named object relocation lacks a genuine original JAL')
        mapping = {}
        for ref in refs:
            old, new = int(ref['source_address'], 16), int(ref['target_address'], 16)
            require(old not in mapping or mapping[old] == new, 'MovieClose original operand bindings conflict')
            mapping[old] = new
        views = [dict(g, address=hex(mapping[int(g['address'], 16)])) for g in fn['global_symbols']]
        known_views = {g['name']: int(g['address'], 16) for g in context['global_symbols']}
        require(all(int(g['address'], 16) == known_views[g['name']] for g in views),
                'MovieClose individually decoded file/open views differ from MovieOpen')
        callees = [dict(c, address=hex(mapping[int(c['address'], 16)])) for c in fn['external_functions']]
        providers = []
        for provider, old in zip(callees, fn['external_functions'], strict=True):
            name, target, old_address = provider['name'], int(provider['address'], 16), int(old['address'], 16)
            if name in ('DecDCTReset', 'DecDCToutCallback'):
                existing = next(c for c in context['callee_contexts'] if c['name'] == name)
                require(int(existing['address'], 16) == target, 'MovieClose SDK binding differs from MovieOpen')
                size = existing['checked_window_size']
            elif name == 'MoviePause':
                size = next(f['size'] for f in unit['functions'] if f['name'] == name)
            elif name == 'StUnSetRing':
                i = next(i for i, e in enumerate(entries) if int(e['address'], 16) == old_address)
                size = int(entries[i + 1]['address'], 16) - old_address
            else:
                known = next(f for f in ledger['functions'] if f['name'] == name)
                require(int(known['address'], 16) == target, 'MovieClose MAIN binding differs from exact ledger')
                providers.append(dict(name=name, address=hex(target), kind='existing_MAIN_binding', code_credit=0))
                continue
            local = source_load <= old_address < source_load + len(source_bank)
            original = (source_bank[old_address - source_load:old_address - source_load + size] if local
                        else us['data'][old_address - us['load']:old_address - us['load'] + size])
            native = (bank[target - load:target - load + size] if local
                      else image['data'][target - image['load']:target - image['load'] + size])
            _, pairs = compare_context(original, old_address, us['gp'], native, target, image['gp'])
            require(closure(original, old_address) == closure(native, target),
                    'MovieClose opaque original provider graph differs')
            providers.append(dict(name=name, address=hex(target), kind='opaque_original_provider_context',
                                  checked_window_size=size, source_sha256=sha(original), target_sha256=sha(native),
                                  original_operand_pairs=pairs, original_graph=closure(native, target),
                                  function_extent_certified=False, code_credit=0))
        neighbors = []
        for name, at in [('MovieUnpause', entry - 76), ('EGSMovieWaitTillFinishDrawFrame', entry + 92)]:
            neighbor = next(f for f in unit['functions'] if f['name'] == name)
            old, size = int(neighbor['address'], 16), neighbor['size']
            original = source_bank[old - source_load:old - source_load + size]
            native = bank[at - load:at - load + size]
            _, pairs = compare_context(original, old, us['gp'], native, at, image['gp'])
            neighbors.append(dict(name=name, address=hex(at), checked_window_size=size,
                                  source_sha256=sha(original), target_sha256=sha(native), original_operand_pairs=pairs,
                                  function_identity_and_extent_certified=False, code_credit=0))
        original_effects = effects(body, entry, views, callees, image['gp'])
        require(original_effects == source_effects, 'MovieClose regional original effects differ')
        equal = sum(a == b for a, b in zip(source, body, strict=True))
        rows.append(dict(version=version['version'], build=version['build'], executable_sha256=image['sha256'],
                         core_sha256=version['text_sha256'], startup_gp=version['global_pointer'],
                         file_sha256=sha(bank), file_size=len(bank), load_address=hex(load), bank='MOVIE',
                         name=fn['name'], file_offset=offset, address=hex(entry), size=92, target_sha256=sha(body),
                         normalized_sha256=sha(shape), original_graph=graph, original_operand_pairs=refs,
                         global_symbols=views, external_functions=callees, callee_contexts=providers,
                         adjacent_contexts=neighbors, original_effects=original_effects, progress_credit=0,
                         scope='only_this_closed_92_byte_MOVIE_function_not_providers_or_whole_bank',
                         aligned_equal_code_bytes=equal, aligned_different_code_bytes=92 - equal,
                         caller=dict(name='MovieOpen', address=context['address'], size=596,
                                     sha256=context['target_sha256'], genuine_named_call_offsets=calls,
                                     object_sha256=sha((folder / 'function.o').read_bytes()))))
    return dict(schema_version=1, compiler_cache_enabled=False, movie_open_context_sha256=sha((ROOT / OPEN).read_bytes()),
                baseline=dict(function=fn, header=unit['header'], header_sha256=unit['header_sha256'],
                              file_sha256=sha(source_bank), normalized_sha256=sha(normalized), source_graph=graph,
                              source_effects=source_effects), counterparts=rows,
                limits=['Only the closed92 root has native/guest C credit; provider implementations, neighboring function '
                        'identities/extents, Data, allocation capacity and whole-overlay linkage remain uncredited.',
                        'Original effects execute MovieClose only; all five providers remain explicit opaque ABI seams.',
                        'No new unique C: six independent release verifications reuse published certified US C.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['generate', 'verify-originals'])
    parser.add_argument('--us-pin', default='92a4b4939ba736988114693bd085208b28a06a00')
    args = parser.parse_args()
    proof = research()
    if args.mode == 'verify-originals':
        existing = json.loads((ROOT / CLOSE).read_bytes())
        require(all(proof[k] == existing[k] for k in proof if k != 'counterparts')
                and len(proof['counterparts']) == len(existing['counterparts'])
                and all(all(row[k] == saved[k] for k in row)
                        for row, saved in zip(proof['counterparts'], existing['counterparts'], strict=True)),
                'MovieClose original proof no longer matches its current complete source/image/bindings/effects')
    else:
        require(re.fullmatch(r'[0-9a-f]{40}', args.us_pin) is not None, 'MovieClose needs a pinned published US source')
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
            domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=92)])
            row['compiled'] = {kind: compiler._compile_variant(
                config, unit, selected, kind, ROOT / 'local/build/regional-movie-close-first' / row['version'],
                ROOT, tools, False, domain) for kind in ('native', 'guest')}
            require(all(v['exact'] and v['compiled_size'] == 92 for v in row['compiled'].values()),
                    'MovieClose complete native/guest C does not match the independent original92 root')
            print(row['version'], 'complete native/guest MovieClose92 exact; no provider/Data credit', flush=True)
        proof['published_us_commit'] = args.us_pin
        (ROOT / CLOSE).write_text(json.dumps(proof, indent=1) + '\n', encoding='utf-8', newline='\n')
    print('Six complete MovieClose92 originals verified; publication is separate.')


if __name__ == '__main__':
    main()
