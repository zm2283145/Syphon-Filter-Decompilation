"""Reproduce one complete MovieOpen root per release without qualifying providers."""
import argparse
import json
import struct
import subprocess

from prove_movie import ROOT, jal_sites, require
from prove_movie_sector import research as sector_research
from compare_builds import exe_info
from elf32 import function_bytes
from matching_config import read_config
from matching_cache import tool_fingerprints
from movie_context import closure, compare_context
from movie_effects import CASES, exercise
import overlay_matching as compiler
from regional_lib import ledger_for, load_versions
from track import OPEN, SECTOR, read_json, sha

NAME = 'MovieOpen'
ORDER = ['pal-i', 'pal-s', 'pal-f', 'pal-g', 'pal-e', 'ntsc-j']
SDK_MAIN = ['StSetRing', 'StClearRing', 'StSetStream']
SDK_LOCAL = ['DecDCTvlcBuild', 'DecDCTReset', 'DecDCToutCallback']


def candidate(route, version, unit, fn, us, source, source_graph, source_effects, entries):
    ledger = ledger_for(version)
    globals = {g['name']: g for g in ledger['global_symbols']}
    named = {f['name']: f for f in ledger['external_functions'] + ledger['functions']}
    image = exe_info(ROOT / version['executable'])
    start, end = (int(version[k], 16) - image['load'] for k in ('text_start', 'text_end_exclusive'))
    require(image['sha256'] == version['executable_sha256']
            and image['gp'] == int(version['global_pointer'], 16)
            and sha(image['data'][start:end]) == version['text_sha256'], 'Original EXE/core/startup GP changed')
    bank = (ROOT / 'analysis' / version['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
    require(sha(bank) == route['file_sha256'] and len(bank) == route['file_size'], 'Original MOVIE image changed')
    source_bank = (ROOT / unit['input']).read_bytes()
    require(sha(source_bank) == unit['file_sha256'], 'Original source MOVIE changed during regional verification')
    source_load, load = int(unit['load_address'], 16), int(route['load_address'], 16)
    entry = int(globals[NAME]['address'], 16)
    offset, source_offset = entry - load, int(fn['address'], 16) - source_load
    following = next(f for f in unit['functions'] if int(f['address'], 16) == int(fn['address'], 16) + 596)
    require(8 <= offset < offset + 596 + following['size'] <= len(bank), 'MovieOpen exceeds its actual image')
    body = bank[offset:offset + 596]
    shape, references = compare_context(source, int(fn['address'], 16), us['gp'], body, entry, image['gp'])
    graph = closure(body, entry)
    require(graph == source_graph and graph['original_reachable_paths_closed']
            and graph['checked_reachable_end_exclusive'] == 596
            and not graph['unknown_interior_offsets'], 'MovieOpen root is not wholly closed')
    require(bank[offset - 8:offset] == source_bank[source_offset - 8:source_offset],
            'MovieOpen preceding original return context changed')
    next_source = source_bank[source_offset + 596:source_offset + 596 + following['size']]
    next_body = bank[offset + 596:offset + 596 + following['size']]
    require(sha(next_source) == following['target_sha256'], 'Published following original context changed')
    compare_context(next_source, int(following['address'], 16), us['gp'], next_body, entry + 596, image['gp'])
    source_map = {}
    for ref in references:
        old, new = int(ref['source_address'], 16), int(ref['target_address'], 16)
        require(old not in source_map or source_map[old] == new, 'One source operand has conflicting native bindings')
        source_map[old] = new
    views = [dict(g, address=hex(source_map[int(g['address'], 16)])) for g in fn['global_symbols']]
    callees = [dict(g, address=hex(source_map[int(g['address'], 16)])) for g in fn['external_functions']]
    require(next(g['address'] for g in views if g['name'] == 'sf_movie_ring_sectors')
            == route['decoded_minimum_word_address'], 'MovieOpen and the verified sector setter bind different words')
    caller = next(f for f in ledger['functions'] if f['name'] == route['caller']['name'])
    caller_entry = int(caller['address'], 16)
    caller_body = image['data'][caller_entry - image['load']:caller_entry - image['load'] + caller['size']]
    require(sha(caller_body) == caller['target_sha256']
            and function_bytes(ROOT / 'local/build/regional' / version['version'] / caller['name'] / 'function.elf',
                               caller['name']) == caller_body, 'MovieOpen lacks its complete exact named C caller')
    incoming = jal_sites(caller_body, caller_entry, entry)
    require(len(incoming) == 1, 'MovieOpen lacks its unique actual named caller transfer')
    contexts, shared_ram = [], {}
    local_anchors = {int(f['address'], 16) for f in unit['functions']}
    local_anchors.update(int(g['address'], 16) for f in unit['functions'] for g in f.get('external_functions', [])
                         if source_load <= int(g['address'], 16) < source_load + len(source_bank))
    source_bindings = {c['name']: c for c in fn['external_functions']}
    for callee in callees:
        name, target = callee['name'], int(callee['address'], 16)
        old = int(source_bindings[name]['address'], 16)
        transfers = [r['offset'] for r in references if r['kind'] == 'jump'
                     and int(r['source_address'], 16) == old]
        if name in SDK_MAIN + SDK_LOCAL:
            require(len(transfers) == 1, 'SDK provider lacks its actual complete-root transfer')
            if name in SDK_MAIN:
                i = next(i for i, e in enumerate(entries) if int(e['address'], 16) == old)
                end = int(entries[i + 1]['address'], 16)
                original = us['data'][old - us['load']:end - us['load']]
                native = image['data'][target - image['load']:target - image['load'] + end - old]
            else:
                end = min(a for a in local_anchors if a > old)
                original = source_bank[old - source_load:end - source_load]
                native = bank[target - load:target - load + end - old]
            _, pairs = compare_context(original, old, us['gp'], native, target, image['gp'])
            a, b = closure(original, old), closure(native, target)
            require(a == b and a['original_reachable_paths_closed'], 'Original SDK reachable context changed')
            if name in SDK_MAIN:
                for ref in pairs:
                    if ref['kind'] != 'jump':
                        address, native_address = int(ref['source_address'], 16), int(ref['target_address'], 16)
                        require(address not in shared_ram or shared_ram[address] == native_address,
                                'Original SDK shared RAM bindings conflict')
                        shared_ram[address] = native_address
            contexts.append(dict(name=name, kind='opaque_SDK_context', address=hex(target), source_address=hex(old),
                                 checked_window_size=end - old, source_window_sha256=sha(original),
                                 target_window_sha256=sha(native), source_graph=a, native_graph=b,
                                 original_operand_pairs=pairs, genuine_root_call_offset=transfers[0],
                                 function_extent_certified=False, code_credit=0))
        elif source_load <= old < source_load + len(source_bank):
            published = next(f for f in unit['functions'] if f['name'] == name)
            original = source_bank[old - source_load:old - source_load + published['size']]
            native = bank[target - load:target - load + published['size']]
            require(sha(original) == published['target_sha256'], 'Original local provider fingerprint changed')
            compare_context(original, old, us['gp'], native, target, image['gp'])
            contexts.append(dict(name=name, kind='opaque_local_game_context', address=hex(target),
                                 checked_window_size=published['size'], source_window_sha256=sha(original),
                                 target_window_sha256=sha(native), function_extent_certified=False, code_credit=0))
        else:
            require(name in named and int(named[name]['address'], 16) == target,
                    'Original MAIN provider lacks an existing independent named binding')
            contexts.append(dict(name=name, kind='existing_MAIN_binding', address=hex(target), code_credit=0))
    color = dict(next(f for f in ledger['functions'] if f['name'] == 'EGSDeviceGraphicsGetColorMode'),
                 global_symbols=[globals['SfGraphicsColorMode']])
    effects = [exercise(c, body, entry, views, callees, image, color) for c in CASES]
    require(effects == source_effects, 'Original MovieOpen effects differ from US')
    return dict(version=version['version'], build=version['build'], executable_sha256=image['sha256'],
                core_sha256=version['text_sha256'], startup_gp=version['global_pointer'], bank='MOVIE', name=NAME,
                file_sha256=sha(bank), file_size=len(bank), load_address=hex(load), file_offset=offset,
                address=hex(entry), size=596, target_sha256=sha(body), normalized_sha256=sha(shape),
                aligned_equal_code_bytes=sum(a == b for a, b in zip(source, body)),
                aligned_different_code_bytes=sum(a != b for a, b in zip(source, body)),
                original_graph=graph, original_operand_pairs=references,
                preceding_return_sha256=sha(bank[offset - 8:offset]),
                following_context=dict(name=following['name'], address=hex(entry + 596), size=following['size'],
                                       sha256=sha(next_body), progress_credit=0,
                                       identity_status='source_named_window_context_only', function_extent_certified=False),
                caller=dict(name=caller['name'], address=caller['address'], size=caller['size'],
                            sha256=sha(caller_body), genuine_jal=hex(incoming[0])),
                global_symbols=views, external_functions=callees, callee_contexts=contexts,
                original_effects=effects, original_effect_cases=10, original_color20_executed=True,
                progress_credit=0, scope='only_this_closed_596_byte_MOVIE_function_not_whole_bank')


def research():
    route = sector_research()
    recorded = read_json(ROOT / SECTOR)
    require(all(route[k] == recorded[k] for k in ('baseline', 'movie_context_sha256'))
            and route['counterparts'] == [{k: v for k, v in r.items() if k != 'compiled'}
                                         for r in recorded['counterparts']], 'Original sector/MOVIE route changed')
    unit = read_json(ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == NAME)
    require(fn['size'] == 596 and not fn.get('forced_match') and not fn.get('rodata'),
            'Published MovieOpen root changed')
    config = read_config()
    us = exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    require(us['sha256'] == config['original_executable_sha256'], 'Original complete US executable changed')
    bank = (ROOT / unit['input']).read_bytes()
    require(sha(bank) == unit['file_sha256'], 'Original complete US MOVIE changed')
    offset = int(fn['address'], 16) - int(unit['load_address'], 16)
    source = bank[offset:offset + 596]
    require(len(source) == 596 and sha(source) == fn['target_sha256'], 'Original whole US MovieOpen changed')
    graph = closure(source, int(fn['address'], 16))
    shape, _ = compare_context(source, int(fn['address'], 16), us['gp'], source, int(fn['address'], 16), us['gp'])
    require(graph['original_reachable_paths_closed'] and graph['checked_reachable_end_exclusive'] == 596
            and not graph['unknown_interior_offsets'], 'Original whole US MovieOpen does not close')
    color = dict(next(f for f in config['functions'] if f['name'] == 'EGSDeviceGraphicsGetColorMode'),
                 global_symbols=[next(g for g in config['global_symbols'] if g['name'] == 'SfGraphicsColorMode')])
    effects = [exercise(c, source, int(fn['address'], 16), fn['global_symbols'], fn['external_functions'], us, color)
               for c in CASES]
    inventory = read_json(ROOT / config['function_inventory'])
    entries = sorted(inventory['entries'], key=lambda e: int(e['address'], 16))
    versions = {v['version']: v for v in load_versions()}
    rows = [candidate(r, versions[r['version']], unit, fn, us, source, graph, effects, entries)
            for r in sorted(route['counterparts'], key=lambda r: ORDER.index(r['build']))]
    return dict(schema_version=1, baseline=dict(function=fn, header=unit['header'],
                header_sha256=unit['header_sha256'], file_sha256=unit['file_sha256'],
                source_graph=graph, normalized_sha256=sha(shape), source_effects=effects),
                sector_context_sha256=sha((ROOT / SECTOR).read_bytes()), counterparts=rows,
                compiler_cache_enabled=False,
                limits=['Only the closed596 root has C scope; provider contexts and following152 are not new function credit.',
                        'File I/O, debug, SDK and local providers are opaque ABI seams; only previously certified color20 executes.',
                        'Minimum RAM field effects establish no initialized Data, original declaration or allocation capacity.',
                        'Unknown bank scope stays unmapped; per-release verification reuses published US C.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['generate', 'verify-originals'])
    parser.add_argument('--us-pin')
    args = parser.parse_args()
    proof = research()
    if args.mode == 'verify-originals':
        recorded = read_json(ROOT / OPEN)
        require(proof['baseline'] == recorded['baseline']
                and proof['sector_context_sha256'] == recorded['sector_context_sha256']
                and proof['counterparts'] == [{k: v for k, v in r.items() if k != 'compiled'}
                                             for r in recorded['counterparts']], 'Original MovieOpen proof changed')
    else:
        require(args.us_pin is not None and len(args.us_pin) == 40
                and all(c in '0123456789abcdef' for c in args.us_pin), 'MovieOpen requires an authenticated US pin')
        fn = proof['baseline']['function']
        compiler._authenticate_tools(ROOT, compiler._stable_tools(ROOT, {fn['compiler']}))
        tools = tool_fingerprints(ROOT, {fn['compiler']})
        versions = {v['version']: v for v in load_versions()}
        failed = []
        for row in proof['counterparts']:
            version = versions[row['version']]
            config = dict(version=row['version'], global_pointer=row['startup_gp'], compiler=version['compiler'],
                          compiler_flags=version['compiler_flags'], assembler_version=version['assembler_version'],
                          preprocessor_defines=[version['preprocessor_define']])
            selected = dict(fn, address=row['address'], target_sha256=row['target_sha256'],
                            global_symbols=row['global_symbols'], external_functions=row['external_functions'])
            unit = dict(id='MOVIE', header=proof['baseline']['header'], header_sha256=proof['baseline']['header_sha256'])
            domain = dict(load_address=row['load_address'], code=[dict(file_offset=row['file_offset'], size=596)])
            try:
                row['compiled'] = {kind: compiler._compile_variant(
                    config, unit, selected, kind, ROOT / 'local/build/regional-movie-open-first' / row['version'],
                    ROOT, tools, False, domain) for kind in ('native', 'guest')}
                require(all(v['exact'] and v['compiled_size'] == 596 for v in row['compiled'].values()),
                        'Complete canonical MovieOpen native/guest C differs')
            except (ValueError, subprocess.CalledProcessError) as error:
                failed.append(row['version'])
                print(row['version'], 'uncredited compiler failure:', error, flush=True)
        require(not failed, 'MovieOpen compiler failures remain uncredited: ' + ', '.join(failed))
        proof['published_us_commit'] = args.us_pin
        (ROOT / OPEN).write_text(json.dumps(proof, indent=1) + '\n', encoding='utf-8', newline='\n')
    print('Six complete MovieOpen596 original contexts verified; SDK/Data/unknown bank credit excluded.')


if __name__ == '__main__':
    main()
