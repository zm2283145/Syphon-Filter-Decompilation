"""Track regional overlay file differences without inferring code or C credit."""
import argparse
from collections import Counter, defaultdict
import hashlib
import itertools
import json
from pathlib import Path, PurePosixPath
import re

ROOT = Path(__file__).resolve().parents[2]
INVENTORY = 'config/regional_overlay_inventory.json'
REGISTRY = 'regional/versions.json'
OUTPUT = 'regional/overlays/tracking.json'
EVIDENCE = 'regional/overlays/evidence.json'
MOVIE = 'regional/overlays/movie.json'
SECTOR = 'regional/overlays/sector.json'
OPEN = 'regional/overlays/open.json'
BASELINE = 'retail-1.0'
HASH = re.compile(r'[0-9a-f]{64}\Z')
FILE = re.compile(r'BIN/[A-Z][A-Z0-9_]*\.OVL\Z')


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def read_json(path):
    def unique(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError('Duplicate overlay inventory key: ' + key)
            result[key] = value
        return result
    return json.loads(Path(path).read_text(encoding='utf-8-sig'), object_pairs_hook=unique)


def inventory_files(inventory):
    """Recheck recorded whole-file identities, aliases and pairwise counts."""
    if inventory['schema_version'] != 1 or inventory['baseline'] != BASELINE:
        raise ValueError('Unsupported overlay file inventory')
    versions = {}
    classes = defaultdict(lambda: defaultdict(list))
    for version in inventory['versions']:
        name, files = version['id'], {}
        if name in versions:
            raise ValueError('Duplicate overlay inventory version')
        for row in version['files']:
            path, size, fingerprint = row['path'], row['size'], row['sha256']
            if (not FILE.fullmatch(path) or path in files or type(size) is not int or size <= 0
                    or not HASH.fullmatch(fingerprint)
                    or row.get('inventory_hash_checked') is not True
                    or row.get('inventory_size_checked') is not True):
                raise ValueError('Invalid or unauthenticated overlay inventory record')
            files[path] = row
            classes[path][(size, fingerprint)].append(name)
        if version['overlay_count'] != len(files) or version['overlay_total_file_bytes'] != sum(r['size'] for r in files.values()):
            raise ValueError('Overlay inventory totals differ from its files')
        versions[name] = files
    expected_classes = [
        dict(path=path, distinct_contents=len(groups),
             groups=[dict(size=size, sha256=fingerprint, versions=names)
                     for (size, fingerprint), names in sorted(groups.items())])
        for path, groups in sorted(classes.items())]
    if inventory['content_classes'] != expected_classes:
        raise ValueError('Overlay content classes differ from recorded file identities')
    pairs = []
    for left, right in itertools.combinations(versions, 2):
        counts = Counter()
        for path in versions[left].keys() | versions[right].keys():
            a, b = versions[left].get(path), versions[right].get(path)
            status = ('only_right' if a is None else 'only_left' if b is None else
                      'identical' if (a['size'], a['sha256']) == (b['size'], b['sha256']) else 'changed')
            counts[status] += 1
        pairs.append(dict(left=left, right=right, counts=dict(counts)))
    if inventory['pairwise_counts'] != pairs:
        raise ValueError('Overlay pairwise counts differ from recorded file identities')
    return versions


def load_evidence(root, files, versions):
    evidence = read_json(root / EVIDENCE)
    if evidence['schema_version'] not in (1, 2) or evidence['name'] != 'InitClearRecords' or evidence['compiler_cache_enabled'] is not False:
        raise ValueError('Unsupported bounded regional overlay evidence')
    expected = {(v['build'], path) for v in versions for path in files[v['build']]}
    observed = {}
    for row in evidence['file_comparisons']:
        key = row['build'], row['path']
        if key not in expected or key in observed:
            raise ValueError('Overlay byte observations have duplicate or unexpected inputs')
        a, b = files[BASELINE][row['path']], files[row['build']][row['path']]
        common = min(a['size'], b['size'])
        if (row['baseline_sha256'] != a['sha256'] or row['target_sha256'] != b['sha256']
                or any(type(v) is not int or v < 0 for k, v in row.items() if k.endswith('_bytes'))
                or row['common_file_bytes'] != common
                or row['same_offset_equal_bytes'] + row['same_offset_different_bytes'] != common
                or row['baseline_only_tail_bytes'] != a['size'] - common
                or row['target_only_tail_bytes'] != b['size'] - common
                or row['baseline_observed_trailing_zero_bytes'] > a['size']
                or row['target_observed_trailing_zero_bytes'] > b['size']):
            raise ValueError('Overlay byte observations disagree with their whole-file identities/extent')
        observed[key] = row
    if set(observed) != expected:
        raise ValueError('Overlay byte observations omit a regional input')
    baseline = evidence['baseline']
    fn = baseline['function']
    if fn['name'] != evidence['name'] or fn['size'] != 68 or fn['global_symbols'] or fn['external_functions']:
        raise ValueError('Bounded counterpart does not name the reviewed dependency-free US root')
    import sys
    sys.path.insert(0, str(root / 'tools'))
    from overlay_matching import source_body
    if sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']:
        raise ValueError('Bounded overlay context header changed')
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('Bounded overlay source body changed')
    scopes = {}
    by_build = {v['build']: v for v in versions}
    for row in evidence['counterparts']:
        version = by_build.get(row['build'])
        if version is None or row['build'] in scopes:
            raise ValueError('Duplicate or unknown regional native scope')
        if (row['version'] != version['version'] or row['executable_sha256'] != version['executable_sha256']
                or row['core_sha256'] != version['text_sha256'] or row['startup_gp'] != version['global_pointer']
                or row['bank'] != 'INIT' or row['name'] != fn['name'] or row['size'] != 68
                or row['target_sha256'] != fn['target_sha256']
                or row['file_sha256'] != files[row['build']]['BIN/INIT.OVL']['sha256']
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 8 <= row['file_offset'] < row['file_offset'] + 104 <= files[row['build']]['BIN/INIT.OVL']['size']
                or row['complete_body_candidates'] != 1 or row['original_effect_cases'] != 7
                or row['loader_reference']['size'] != 360 or row['loader_reference']['original_effect_cases'] != 2
                or row['caller_context']['size'] != 36
                or row['actual_bank_jal_incoming_offsets'] != [row['file_offset'] + 92]
                or row['progress_credit'] != 0 or set(row['compiled']) != {'native', 'guest'}):
            raise ValueError('Bounded native overlay scope lost its independent image/entry/context proof')
        for kind, result in row['compiled'].items():
            if (result['exact'] is not True or result['compiled_size'] != 68
                    or result['compiled_sha256'] != fn['target_sha256']
                    or result['body_sha256'] != fn[kind + '_body_sha256']
                    or result['header_sha256'] != baseline['header_sha256']
                    or result['profile']['compiler'] != fn['compiler']
                    or result['source'] != fn[kind + '_source']
                    or result['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])):
                raise ValueError('Whole native/guest compiler proof differs from its published source/target')
        scopes[row['build']] = row
    if set(scopes) != set(by_build):
        raise ValueError('Bounded native scope omits a regional image')
    additional = additional_evidence(root, files, versions, evidence, scopes)
    return evidence, observed, {build: [row] + additional[build] for build, row in scopes.items()}


def additional_evidence(root, files, versions, evidence, original):
    result = {v['build']: [] for v in versions}
    if evidence['schema_version'] == 1:
        if evidence.get('additional_functions') or evidence.get('additional_counterparts'):
            raise ValueError('Additional overlay proof requires its versioned evidence')
        return result
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/INIT.json')
    published = {f['name']: f for f in unit['functions']}
    functions = {f['name']: f for f in evidence['additional_functions']}
    callers = {'ObjectMakeMinimumBox': ['GLASSObjInit', 'LIGHTObjInit', 'SWITCHObjInit'],
               'ObjectMakeMaximumBox': ['INTERACTObjInit', 'LIGHTObjInit']}
    if (set(functions) != set(callers) or len(evidence['additional_functions']) != 2
            or not re.fullmatch(r'[0-9a-f]{40}', evidence['additional_published_us_commit'])
            or unit['file_sha256'] != evidence['baseline']['file_sha256']
            or unit['header'] != evidence['baseline']['header']
            or unit['header_sha256'] != evidence['baseline']['header_sha256']):
        raise ValueError('Additional overlay proof differs from its published INIT context')
    from overlay_matching import source_body
    for name, fn in functions.items():
        if (fn != published[name] or fn['size'] != 188 or fn['global_symbols'] or fn['external_functions']
                or fn.get('forced_match') or fn.get('rodata')):
            raise ValueError('Additional overlay root is not the complete published dependency-free C')
        for kind, symbol, folder in [('native', name, 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
            if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
                raise ValueError('Additional overlay source body changed')
    by_build = {v['build']: v for v in versions}
    for row in evidence['additional_counterparts']:
        version = by_build.get(row['build'])
        fn = functions.get(row['name'])
        if version is None or fn is None:
            raise ValueError('Additional overlay scope has an unknown build or function')
        old = original[row['build']]
        if (any(row[k] != old[k] for k in ('version', 'executable_sha256', 'core_sha256', 'startup_gp',
                                           'bank', 'file_sha256', 'load_address'))
                or row['size'] != fn['size'] or row['target_sha256'] != fn['target_sha256']
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or type(row['file_offset']) is not int or row['file_offset'] % 4
                or not 8 <= row['file_offset'] < row['file_offset'] + row['size'] <= files[row['build']]['BIN/INIT.OVL']['size']
                or row['complete_body_candidates'] != 1 or row['progress_credit'] != 0
                or row['preceding_return_context_identical'] is not True
                or not HASH.fullmatch(row['preceding_return_sha256'])
                or set(row['compiled']) != {'native', 'guest'}):
            raise ValueError('Additional native overlay scope lost its image/entry/boundary proof')
        anchors = row['complete_caller_anchors']
        if [a['name'] for a in anchors] != callers[row['name']]:
            raise ValueError('Additional overlay scope lacks its complete independent callers')
        for anchor in anchors:
            caller = published[anchor['name']]
            if (anchor['US_address'] != caller['address'] or anchor['US_sha256'] != caller['target_sha256']
                    or anchor['size'] != caller['size'] or not HASH.fullmatch(anchor['target_sha256'])
                    or anchor['unique_full_context'] is not True or anchor['internal_control_flow_preserved'] is not True
                    or type(anchor['call_offset']) is not int or anchor['call_offset'] % 4
                    or not 0 <= anchor['call_offset'] < caller['size']
                    or int(anchor['callsite'], 16) != int(anchor['address'], 16) + anchor['call_offset']
                    or anchor['genuine_jal_target'] != row['address']
                    or not int(row['load_address'], 16) + 8 <= int(anchor['address'], 16)
                    < int(anchor['address'], 16) + caller['size'] <= int(row['load_address'], 16) + files[row['build']]['BIN/INIT.OVL']['size']):
                raise ValueError('Additional overlay caller lost its complete published source/transfer identity')
            if sha(source_body(root, caller['native_source'], caller['name'], 'src/overlays').encode()) != caller['native_body_sha256']:
                raise ValueError('Additional overlay published caller C changed')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != fn['size']
                    or compiled['compiled_sha256'] != fn['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != unit['header_sha256']
                    or compiled['profile']['compiler'] != fn['compiler']
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])):
                raise ValueError('Additional overlay whole native/guest compiler proof differs')
        for other in [old] + result[row['build']]:
            if (row['name'] == other['name'] or max(row['file_offset'], other['file_offset'])
                    < min(row['file_offset'] + row['size'], other['file_offset'] + other['size'])):
                raise ValueError('Additional overlay code scopes duplicate or overlap')
        result[row['build']].append(row)
    if any({row['name'] for row in rows} != set(functions) for rows in result.values()):
        raise ValueError('Additional overlay proof omits a regional counterpart')
    return result


def movie_evidence(root, files, versions):
    proof = read_json(root / MOVIE)
    baseline = proof['baseline']
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieSetDoubleDecodeBuffers')
    if (proof['schema_version'] != 1 or proof['compiler_cache_enabled'] is not False
            or not re.fullmatch(r'[0-9a-f]{40}', proof['published_us_commit'])
            or baseline['function'] != fn or fn['size'] != 36 or len(fn['global_symbols']) != 1
            or fn.get('external_functions') or fn.get('forced_match') or fn.get('rodata')
            or baseline['file_sha256'] != files[BASELINE]['BIN/MOVIE.OVL']['sha256']
            or any(baseline[k] != unit[k] for k in ('header', 'header_sha256'))
            or sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']):
        raise ValueError('MOVIE evidence differs from its bounded published source/context')
    from overlay_matching import source_body
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('MOVIE source body changed')
    registry = {v['build']: v for v in versions}
    result = {}
    original_loaders = {r['version']: r for r in read_json(root / EVIDENCE)['counterparts']}
    for row in proof['counterparts']:
        version = registry.get(row['build'])
        if version is None or row['build'] in result:
            raise ValueError('Duplicate or unknown MOVIE image')
        if (row['version'] != version['version'] or row['executable_sha256'] != version['executable_sha256']
                or row['core_sha256'] != version['text_sha256'] or row['startup_gp'] != version['global_pointer']
                or row['name'] != fn['name'] or row['bank'] != 'MOVIE' or row['size'] != 36
                or row['file_sha256'] != files[row['build']]['BIN/MOVIE.OVL']['sha256']
                or row['file_size'] != files[row['build']]['BIN/MOVIE.OVL']['size']
                or not HASH.fullmatch(row['target_sha256']) or row['normalized_sha256'] != baseline['normalized_sha256']
                or type(row['file_offset']) is not int or row['file_offset'] % 4
                or not 8 <= row['file_offset'] < row['file_offset'] + 52 <= row['file_size']
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 0x80010000 <= int(row['load_address'], 16)
                < int(row['load_address'], 16) + row['file_size'] <= 0x80200000
                or row['original_effect_cases'] != 5 or row['progress_credit'] != 0
                or not HASH.fullmatch(row['preceding_return_sha256'])
                or any(type(row[k]) is not int or not 0 <= row[k] <= 36
                       for k in ('aligned_equal_code_bytes', 'aligned_different_code_bytes'))
                or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != 36):
            raise ValueError('MOVIE scope lost its independent image/entry/closed boundary')
        ledger = read_json(root / 'regional/functions' / (row['version'] + '.json'))
        functions = {f['name']: f for f in ledger['functions']}
        globals = {f['name']: f for f in ledger['global_symbols']}
        if (row['address'] != globals[fn['name']]['address']
                or row['load_address'] != globals['SfOverlayLoadBase']['address']
                or row['filename_address'] != globals['SfData_80010050']['address']):
            raise ValueError('MOVIE native route does not use its existing exact core bindings')
        for key, name in [('caller', 'SysPlayMovie'), ('cache_loader', 'SysLoadTextureCacheOverlay')]:
            context, core = row[key], functions[name]
            if (context['name'] != name or context['address'] != core['address']
                    or context['size'] != core['size'] or context['sha256'] != core['target_sha256']):
                raise ValueError('MOVIE route lacks its complete published-C caller context')
        call = int(row['caller']['genuine_jal'], 16)
        if not int(row['caller']['address'], 16) <= call < int(row['caller']['address'], 16) + row['caller']['size'] or call % 4:
            raise ValueError('MOVIE native caller transfer lies outside its complete C context')
        loader = original_loaders[row['version']]['loader_reference']
        if (row['cache_loader']['original_effect_cases'] != 1 or row['original_loader']['original_effect_cases'] != 2
                or any(row['original_loader'][k] != loader[k] for k in ('address', 'size', 'sha256'))):
            raise ValueError('MOVIE native destination/loader effects are missing')
        following = row['following_context']
        if (following['name'] != 'MovieSetStreamBufferNumSectors' or following['size'] != 16
                or following['address'] != globals[following['name']]['address']
                or int(following['address'], 16) != int(row['address'], 16) + 36
                or not HASH.fullmatch(following['sha256'])
                or int(following['genuine_jal'], 16) % 4
                or not int(row['caller']['address'], 16) <= int(following['genuine_jal'], 16)
                < int(row['caller']['address'], 16) + row['caller']['size']):
            raise ValueError('MOVIE exclusive next entry/context is unproven')
        word = row['global_symbols']
        if (len(word) != 1 or {k: v for k, v in word[0].items() if k != 'address'}
                != {k: v for k, v in fn['global_symbols'][0].items() if k != 'address'}
                or word[0]['size'] != 4 or int(word[0]['address'], 16) % 4
                or not 0x80010000 <= int(word[0]['address'], 16) <= 0x801ffffc):
            raise ValueError('MOVIE binding is not its decoded minimum RAM word view')
        if set(row['compiled']) != {'native', 'guest'}:
            raise ValueError('MOVIE lacks both complete C variants')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != 36
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != baseline['header_sha256']
                    or compiled['profile']['compiler'] != fn['compiler']
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])):
                raise ValueError('MOVIE complete canonical native/guest C proof differs')
        result[row['build']] = row
    if set(result) != set(registry):
        raise ValueError('MOVIE proof omits a regional image')
    return proof, result


def sector_evidence(root, files, versions, movie_scopes):
    proof = read_json(root / SECTOR)
    baseline = proof['baseline']
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieSetStreamBufferNumSectors')
    if (proof['schema_version'] != 1 or proof['compiler_cache_enabled'] is not False
            or not re.fullmatch(r'[0-9a-f]{40}', proof['published_us_commit'])
            or baseline['function'] != fn or fn['size'] != 16
            or any(fn.get(k) for k in ('global_symbols', 'external_functions', 'rodata', 'forced_match'))
            or baseline['file_sha256'] != files[BASELINE]['BIN/MOVIE.OVL']['sha256']
            or any(baseline[k] != unit[k] for k in ('header', 'header_sha256'))
            or sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']
            or proof['movie_context_sha256'] != sha((root / MOVIE).read_bytes())
            or not HASH.fullmatch(baseline['normalized_sha256'])):
        raise ValueError('Sector evidence differs from its canonical source or original MOVIE context')
    from overlay_matching import _profile, source_body
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('Sector canonical source body changed')
    registry = {v['build']: v for v in versions}
    result = {}
    for row in proof['counterparts']:
        version = registry.get(row['build'])
        if version is None or row['build'] in result:
            raise ValueError('Duplicate or unknown sector image')
        context = movie_scopes[row['build']]
        following = context['following_context']
        if (any(row[k] != context[k] for k in ('version', 'build', 'executable_sha256', 'core_sha256',
                                              'startup_gp', 'file_sha256', 'file_size', 'load_address'))
                or row['name'] != fn['name'] or row['bank'] != 'MOVIE' or row['size'] != 16
                or row['address'] != following['address'] or row['target_sha256'] != following['sha256']
                or row['file_offset'] != context['file_offset'] + 36
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 0 <= row['file_offset'] < row['file_offset'] + 16 <= row['file_size']
                or row['normalized_sha256'] != baseline['normalized_sha256']
                or row['original_effect_cases'] != 4 or row['progress_credit'] != 0
                or row['closed_return_offset'] != 8 or row['complete_delay_slot'] is not True
                or row['scope'] != 'only_this_closed_16_byte_MOVIE_function_not_whole_bank'
                or any(type(row[k]) is not int or not 0 <= row[k] <= 16
                       for k in ('aligned_equal_code_bytes', 'aligned_different_code_bytes'))
                or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != 16):
            raise ValueError('Sector scope lost its independent image/entry/closed return')
        expected = dict(context['caller'], genuine_jal=following['genuine_jal'])
        if row['caller'] != expected or row['preceding_context'] != dict(
                name=context['name'], address=context['address'], size=36,
                target_sha256=context['target_sha256']):
            raise ValueError('Sector lacks its actual complete named C caller and preceding root')
        word = int(row['decoded_minimum_word_address'], 16)
        if word % 4 or not 0x80010000 <= word <= 0x801ffffc:
            raise ValueError('Sector decoded binding is not one aligned minimum RAM word')
        if set(row['compiled']) != {'native', 'guest'}:
            raise ValueError('Sector lacks both complete C variants')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != 16
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != baseline['header_sha256']
                    or compiled['profile'] != _profile(
                        dict(version, preprocessor_defines=[version['preprocessor_define']]), fn)
                    or compiled['header'] != baseline['header']
                    or any(not HASH.fullmatch(compiled[k]) for k in (
                        'linked_artifact_sha256', 'base_artifact_sha256',
                        'preprocessed_sha256', 'linker_sha256'))
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])):
                raise ValueError('Sector complete canonical native/guest C proof differs')
        result[row['build']] = row
    if set(result) != set(registry):
        raise ValueError('Sector proof omits a regional image')
    return proof, result


def open_evidence(root, files, versions, sector_scopes):
    proof = read_json(root / OPEN)
    baseline = proof['baseline']
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieOpen')
    graph = baseline['source_graph']
    if (proof['schema_version'] != 1 or proof['compiler_cache_enabled'] is not False
            or not re.fullmatch(r'[0-9a-f]{40}', proof['published_us_commit'])
            or baseline['function'] != fn or fn['size'] != 596 or fn.get('forced_match') or fn.get('rodata')
            or baseline['file_sha256'] != files[BASELINE]['BIN/MOVIE.OVL']['sha256']
            or any(baseline[k] != unit[k] for k in ('header', 'header_sha256'))
            or sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']
            or proof['sector_context_sha256'] != sha((root / SECTOR).read_bytes())
            or graph['original_reachable_paths_closed'] is not True
            or graph['checked_reachable_end_exclusive'] != 596
            or any(graph[k] for k in ('unknown_transfers', 'external_tail_transfers', 'unknown_interior_offsets',
                                      'trailing_context_bytes_not_assigned_to_code'))
            or not HASH.fullmatch(baseline['normalized_sha256'])
            or len(baseline['source_effects']) != 10):
        raise ValueError('MovieOpen evidence differs from its complete canonical source/closed original root')
    from overlay_matching import _profile, source_body
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('MovieOpen canonical source body changed')
    registry = {v['build']: v for v in versions}
    source_callees = {c['name']: c for c in fn['external_functions']}
    result = {}
    for row in proof['counterparts']:
        version = registry.get(row['build'])
        if version is None or row['build'] in result:
            raise ValueError('Duplicate or unknown MovieOpen image')
        context = sector_scopes[row['build']]
        if (any(row[k] != context[k] for k in ('version', 'build', 'executable_sha256', 'core_sha256',
                                              'startup_gp', 'file_sha256', 'file_size', 'load_address'))
                or row['name'] != fn['name'] or row['bank'] != 'MOVIE' or row['size'] != 596
                or row['file_offset'] != context['file_offset'] + 16
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not row['file_offset'] < row['file_offset'] + 596 <= row['file_size']
                or not HASH.fullmatch(row['target_sha256']) or row['normalized_sha256'] != baseline['normalized_sha256']
                or not HASH.fullmatch(row['preceding_return_sha256'])
                or row['original_graph'] != graph or row['original_effect_cases'] != 10
                or row['original_effects'] != baseline['source_effects']
                or row['original_color20_executed'] is not True or row['progress_credit'] != 0
                or row['scope'] != 'only_this_closed_596_byte_MOVIE_function_not_whole_bank'
                or any(type(row[k]) is not int or not 0 <= row[k] <= 596
                       for k in ('aligned_equal_code_bytes', 'aligned_different_code_bytes'))
                or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != 596):
            raise ValueError('MovieOpen scope lost its independent image/entry/complete original effects')
        ledger = read_json(root / 'regional/functions' / (row['version'] + '.json'))
        globals = {g['name']: g for g in ledger['global_symbols']}
        core = next(f for f in ledger['functions'] if f['name'] == row['caller']['name'])
        if (row['address'] != globals['MovieOpen']['address']
                or row['caller']['name'] != context['caller']['name']
                or any(row['caller'][k] != core[k] for k in ('address', 'size'))
                or row['caller']['sha256'] != core['target_sha256']
                or int(row['caller']['genuine_jal'], 16) % 4
                or not int(core['address'], 16) <= int(row['caller']['genuine_jal'], 16) < int(core['address'], 16) + core['size']):
            raise ValueError('MovieOpen lacks its actual complete named C caller')
        following = next(f for f in unit['functions'] if int(f['address'], 16) == int(fn['address'], 16) + 596)
        if (any(row['following_context'][k] != following[k] for k in ('name', 'size'))
                or int(row['following_context']['address'], 16) != int(row['address'], 16) + 596
                or not HASH.fullmatch(row['following_context']['sha256']) or row['following_context']['progress_credit'] != 0
                or row['following_context']['identity_status'] != 'source_named_window_context_only'
                or row['following_context']['function_extent_certified'] is not False):
            raise ValueError('MovieOpen following context was expanded or credited')
        views = row['global_symbols']
        if (len(views) != len(fn['global_symbols'])
                or [{k: v for k, v in g.items() if k != 'address'} for g in views]
                != [{k: v for k, v in g.items() if k != 'address'} for g in fn['global_symbols']]
                or any(int(g['address'], 16) % g['access_width']
                       or not 0x80010000 <= int(g['address'], 16) <= 0x80200000 - g['size'] for g in views)
                or next(g['address'] for g in views if g['name'] == 'sf_movie_ring_sectors')
                != context['decoded_minimum_word_address']):
            raise ValueError('MovieOpen RAM views differ from decoded fields and the existing sector word')
        for old, view in zip(fn['global_symbols'], views, strict=True):
            if not any(int(r['source_address'], 16) == int(old['address'], 16)
                       and r['target_address'] == view['address'] for r in row['original_operand_pairs']):
                raise ValueError('MovieOpen RAM view lacks its individually decoded source operand')
        callees = row['external_functions']
        providers = row['callee_contexts']
        if ([c['name'] for c in callees] != list(source_callees)
                or [c['name'] for c in providers] != list(source_callees)):
            raise ValueError('MovieOpen omits a complete original provider binding')
        for callee, provider in zip(callees, providers, strict=True):
            if (int(provider['address'], 16) != int(callee['address'], 16) or provider['code_credit'] != 0
                    or not any(int(r['source_address'], 16) == int(source_callees[callee['name']]['address'], 16)
                               and r['target_address'] == callee['address'] for r in row['original_operand_pairs'])):
                raise ValueError('MovieOpen provider lacks its actual operand or gained false code credit')
            name = callee['name']
            if name in {'StSetRing', 'StClearRing', 'StSetStream', 'DecDCTvlcBuild', 'DecDCTReset', 'DecDCToutCallback'}:
                if provider['kind'] != 'opaque_SDK_context':
                    raise ValueError('MovieOpen SDK provider was reclassified as a qualified binding')
            elif int(unit['load_address'], 16) <= int(source_callees[name]['address'], 16) < int(unit['load_address'], 16) + files[BASELINE]['BIN/MOVIE.OVL']['size']:
                published = next(f for f in unit['functions'] if f['name'] == name)
                if (provider['kind'] != 'opaque_local_game_context' or provider['function_extent_certified'] is not False
                        or provider['checked_window_size'] != published['size']
                        or provider['source_window_sha256'] != published['target_sha256']
                        or not HASH.fullmatch(provider['target_window_sha256'])):
                    raise ValueError('MovieOpen local provider context gained unsupported scope')
            else:
                named = {f['name']: f for f in ledger['external_functions'] + ledger['functions']}
                if (provider['kind'] != 'existing_MAIN_binding' or name not in named
                        or int(provider['address'], 16) != int(named[name]['address'], 16)):
                    raise ValueError('MovieOpen MAIN provider lacks its existing original binding')
            if provider['kind'] == 'opaque_SDK_context':
                a = provider['source_graph']
                if (provider['native_graph'] != a or a['original_reachable_paths_closed'] is not True
                        or any(a[k] for k in ('unknown_transfers', 'external_tail_transfers'))
                        or a['checked_reachable_end_exclusive'] + a['trailing_context_bytes_not_assigned_to_code']
                        != provider['checked_window_size'] or provider['function_extent_certified'] is not False
                        or not HASH.fullmatch(provider['source_window_sha256']) or not HASH.fullmatch(provider['target_window_sha256'])
                        or not any(r['offset'] == provider['genuine_root_call_offset'] and r['kind'] == 'jump'
                                   and r['target_address'] == provider['address'] for r in row['original_operand_pairs'])):
                    raise ValueError('MovieOpen SDK context lost its original control graph or gained extent credit')
        if sum(c['kind'] == 'opaque_SDK_context' for c in providers) != 6:
            raise ValueError('MovieOpen lacks all six opaque original SDK contexts')
        if set(row['compiled']) != {'native', 'guest'}:
            raise ValueError('MovieOpen lacks both complete C variants')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != 596
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != baseline['header_sha256'] or compiled['header'] != baseline['header']
                    or compiled['profile'] != _profile(dict(version, preprocessor_defines=[version['preprocessor_define']]), fn)
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])
                    or any(not HASH.fullmatch(compiled[k]) for k in ('linked_artifact_sha256', 'base_artifact_sha256',
                                                                    'preprocessed_sha256', 'linker_sha256'))):
                raise ValueError('MovieOpen complete canonical native/guest C proof differs')
        result[row['build']] = row
    if set(result) != set(registry):
        raise ValueError('MovieOpen proof omits a regional image')
    return proof, result


CLOSE = 'regional/overlays/close.json'


def close_evidence(root, files, versions, open_scopes):
    proof = read_json(root / CLOSE)
    baseline = proof['baseline']
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieClose')
    graph = baseline['source_graph']
    if (proof['schema_version'] != 1 or proof['compiler_cache_enabled'] is not False
            or not re.fullmatch(r'[0-9a-f]{40}', proof['published_us_commit'])
            or proof['movie_open_context_sha256'] != sha((root / OPEN).read_bytes())
            or baseline['function'] != fn or fn['size'] != 92 or fn.get('forced_match') or fn.get('rodata')
            or baseline['file_sha256'] != files[BASELINE]['BIN/MOVIE.OVL']['sha256']
            or any(baseline[k] != unit[k] for k in ('header', 'header_sha256'))
            or sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']
            or graph['original_reachable_paths_closed'] is not True
            or graph['checked_reachable_end_exclusive'] != 92 or graph['return_offsets'] != [84]
            or any(graph[k] for k in ('unknown_transfers', 'external_tail_transfers', 'unknown_interior_offsets',
                                      'trailing_context_bytes_not_assigned_to_code'))
            or not HASH.fullmatch(baseline['normalized_sha256'])):
        raise ValueError('MovieClose evidence differs from its complete canonical source/closed original root')
    from overlay_matching import _profile, source_body
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('MovieClose canonical source body changed')
    expected_effects = []
    for flag, file_value, provider_result in [(0, 0, 0), (0, 0x12345678, 0), (1, 0, 0),
                                            (2, 0x12345678, 0), (255, 0x87654321, 0), (1, 0x12345678, 17)]:
        calls = [dict(name=name, arguments=args) for name, args in [
            ('MoviePause', []), ('StUnSetRing', []), ('DecDCTReset', [0]),
            ('DecDCToutCallback', [0]), ('EGSFileClose', ['sf_movie_file'])]] if flag else []
        expected_effects.append(dict(opened_flag=flag, file_value=file_value, opaque_provider_result=provider_result,
                                    result=0, opaque_provider_calls=calls, only_open_byte_cleared=True,
                                    file_word_and_neighbors_preserved=True))
    if baseline['source_effects'] != expected_effects:
        raise ValueError('MovieClose original effects omit a case or weaken provider order/arguments/neighbor checks')
    registry = {v['build']: v for v in versions}
    result = {}
    for row in proof['counterparts']:
        version = registry.get(row['build'])
        if version is None or row['build'] in result:
            raise ValueError('Duplicate or unknown MovieClose image')
        context = open_scopes[row['build']]
        bound = next(c for c in context['external_functions'] if c['name'] == fn['name'])
        if (any(row[k] != context[k] for k in ('version', 'build', 'executable_sha256', 'core_sha256',
                                              'startup_gp', 'file_sha256', 'file_size', 'load_address'))
                or row['bank'] != 'MOVIE' or row['name'] != fn['name'] or row['size'] != 92
                or int(row['address'], 16) != int(bound['address'], 16)
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 0 <= row['file_offset'] < row['file_offset'] + 92 <= row['file_size']
                or not HASH.fullmatch(row['target_sha256']) or row['normalized_sha256'] != baseline['normalized_sha256']
                or row['original_graph'] != graph or row['original_effects'] != expected_effects
                or row['progress_credit'] != 0
                or row['scope'] != 'only_this_closed_92_byte_MOVIE_function_not_providers_or_whole_bank'
                or any(type(row[k]) is not int or not 0 <= row[k] <= 92
                       for k in ('aligned_equal_code_bytes', 'aligned_different_code_bytes'))
                or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != 92):
            raise ValueError('MovieClose lacks its independently bound complete original effects and closed92 scope')
        calls = [ref['offset'] for ref in context['original_operand_pairs']
                 if ref['kind'] == 'jump' and int(ref['source_address'], 16) == int(fn['address'], 16)]
        caller = row['caller']
        if (not calls or any(caller[k] != context[k] for k in ('name', 'address', 'size'))
                or caller['sha256'] != context['target_sha256'] or caller['genuine_named_call_offsets'] != calls
                or not HASH.fullmatch(caller['object_sha256'])):
            raise ValueError('MovieClose lacks its complete named MovieOpen C caller and genuine original JALs')
        mapping = {}
        for ref in row['original_operand_pairs']:
            old, new = int(ref['source_address'], 16), int(ref['target_address'], 16)
            if (ref['kind'] not in ('absolute', 'indexed_absolute', 'gp', 'jump')
                    or type(ref['offset']) is not int or ref['offset'] % 4 or not 0 <= ref['offset'] < 92
                    or not 0x80010000 <= old < 0x80200000 or not 0x80010000 <= new < 0x80200000
                    or old in mapping and mapping[old] != new):
                raise ValueError('MovieClose decoded source operand is invalid or inconsistent')
            mapping[old] = new
        for field, expected in [('global_symbols', fn['global_symbols']), ('external_functions', fn['external_functions'])]:
            if len(row[field]) != len(expected):
                raise ValueError('MovieClose minimum RAM views or provider bindings are incomplete')
            for item, source in zip(row[field], expected, strict=True):
                address = int(item['address'], 16)
                if (any(item.get(k) != value for k, value in source.items() if k != 'address')
                        or mapping.get(int(source['address'], 16)) != address
                        or field == 'global_symbols' and address % source['access_width']):
                    raise ValueError('MovieClose RAM/provider binding differs from an individually decoded source operand')
                if field == 'global_symbols':
                    view = next(g for g in context['global_symbols'] if g['name'] == item['name'])
                    if item != view:
                        raise ValueError('MovieClose minimum RAM view differs from the independently proven MovieOpen view')
        providers = row['callee_contexts']
        if [c['name'] for c in providers] != [c['name'] for c in fn['external_functions']]:
            raise ValueError('MovieClose opaque provider contexts are incomplete')
        ledger = read_json(root / 'regional/functions' / (version['version'] + '.json'))
        for provider, binding in zip(providers, row['external_functions'], strict=True):
            name = provider['name']
            if int(provider['address'], 16) != int(binding['address'], 16) or provider['code_credit'] != 0:
                raise ValueError('MovieClose provider context grants false code credit or uses another binding')
            if name == 'EGSFileClose':
                known = next(f for f in ledger['functions'] if f['name'] == name)
                if provider['kind'] != 'existing_MAIN_binding' or int(provider['address'], 16) != int(known['address'], 16):
                    raise ValueError('MovieClose MAIN provider is not its independently matched ledger binding')
                continue
            if (provider['kind'] != 'opaque_original_provider_context' or provider['function_extent_certified'] is not False
                    or not HASH.fullmatch(provider['source_sha256']) or not HASH.fullmatch(provider['target_sha256'])
                    or provider['original_graph']['original_reachable_paths_closed'] is not True):
                raise ValueError('MovieClose opaque SDK/local context claims an implementation or function extent')
            if name in ('DecDCTReset', 'DecDCToutCallback'):
                sdk = next(c for c in context['callee_contexts'] if c['name'] == name)
                if (provider['checked_window_size'] != sdk['checked_window_size']
                        or provider['source_sha256'] != sdk['source_window_sha256']
                        or provider['target_sha256'] != sdk['target_window_sha256']
                        or provider['original_graph'] != sdk['native_graph']
                        or provider['original_operand_pairs'] != sdk['original_operand_pairs']):
                    raise ValueError('MovieClose SDK context differs from the already-proven MovieOpen context')
            elif name == 'MoviePause':
                original = next(f for f in unit['functions'] if f['name'] == name)
                if provider['checked_window_size'] != original['size'] or provider['source_sha256'] != original['target_sha256']:
                    raise ValueError('MovieClose local provider is not its complete original source context')
            elif provider['checked_window_size'] != 128:
                raise ValueError('MovieClose StUnSetRing checked original context differs')
        neighbors = row['adjacent_contexts']
        if [n['name'] for n in neighbors] != ['MovieUnpause', 'EGSMovieWaitTillFinishDrawFrame']:
            raise ValueError('MovieClose original neighboring contexts are incomplete')
        for neighbor, at in zip(neighbors, [int(row['address'], 16) - 76, int(row['address'], 16) + 92], strict=True):
            original = next(f for f in unit['functions'] if f['name'] == neighbor['name'])
            if (int(neighbor['address'], 16) != at or neighbor['checked_window_size'] != original['size']
                    or neighbor['source_sha256'] != original['target_sha256'] or not HASH.fullmatch(neighbor['target_sha256'])
                    or neighbor['function_identity_and_extent_certified'] is not False or neighbor['code_credit'] != 0):
                raise ValueError('MovieClose adjacent context grants unsupported identity, extent or code credit')
        if set(row['compiled']) != {'native', 'guest'}:
            raise ValueError('MovieClose lacks both complete C variants')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != 92
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != baseline['header_sha256'] or compiled['header'] != baseline['header']
                    or compiled['profile'] != _profile(dict(version, preprocessor_defines=[version['preprocessor_define']]), fn)
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])
                    or any(not HASH.fullmatch(compiled[k]) for k in ('linked_artifact_sha256', 'base_artifact_sha256',
                                                                    'preprocessed_sha256', 'linker_sha256'))):
                raise ValueError('MovieClose complete canonical native/guest C proof differs')
        result[row['build']] = row
    if set(result) != set(registry):
        raise ValueError('MovieClose proof omits a regional image')
    return proof, result


PAUSE = 'regional/overlays/pause.json'
OUT = 'regional/overlays/out.json'


def pause_evidence(root, files, versions, open_scopes, close_scopes):
    proof = read_json(root / PAUSE)
    baseline = proof['baseline']
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == 'MoviePause')
    graph, sdk_graph = baseline['source_graph'], baseline['sdk_source_graph']
    if (proof['schema_version'] != 1 or proof['compiler_cache_enabled'] is not False
            or not re.fullmatch(r'[0-9a-f]{40}', proof['published_us_commit'])
            or proof['movie_close_context_sha256'] != sha((root / CLOSE).read_bytes())
            or baseline['function'] != fn or fn['size'] != 108 or fn.get('forced_match') or fn.get('rodata')
            or baseline['file_sha256'] != files[BASELINE]['BIN/MOVIE.OVL']['sha256']
            or any(baseline[k] != unit[k] for k in ('header', 'header_sha256'))
            or sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']
            or graph['original_reachable_paths_closed'] is not True or graph['checked_reachable_end_exclusive'] != 108
            or any(graph[k] for k in ('unknown_transfers', 'external_tail_transfers', 'unknown_interior_offsets',
                                      'trailing_context_bytes_not_assigned_to_code'))
            or sdk_graph['original_reachable_paths_closed'] is not True
            or sdk_graph['checked_reachable_end_exclusive'] != 28 or sdk_graph['return_offsets'] != [20]
            or sdk_graph['trailing_context_bytes_not_assigned_to_code'] != 4
            or any(sdk_graph[k] for k in ('unknown_transfers', 'external_tail_transfers', 'unknown_interior_offsets'))
            or any(not HASH.fullmatch(baseline[k]) for k in
                   ('normalized_sha256', 'sdk_source_sha256', 'sdk_normalized_sha256'))):
        raise ValueError('MoviePause evidence differs from canonical source, closed108 root or bounded SDK32 context')
    from overlay_matching import _profile, source_body
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('MoviePause canonical source body changed')
    expected_effects = []
    for opened, paused, stream_end, opaque_return in [
            (0, 0, 0, 0), (0, 255, 0xffffffff, 0), (1, 1, 0, 0), (2, 255, 0x80000000, 0),
            (1, 0, 0, 0), (255, 0, 0xffffffff, 0), (2, 0, 0x80000000, 17)]:
        calls = [dict(name='StSetMask', arguments=[1, 0, stream_end]),
                 dict(name='EGSFileStreamPause', arguments=[1])] if opened and not paused else []
        expected_effects.append(dict(opened_flag=opened, paused_flag=paused, stream_end=stream_end,
                                    opaque_provider_return=opaque_return, result=0 if opened else 0x1c,
                                    opaque_provider_calls=calls, only_paused_byte_may_change=True,
                                    minimum_views_and_neighbors_preserved=True))
    if baseline['source_effects'] != expected_effects:
        raise ValueError('MoviePause original effects omit a state, provider argument/order or neighbor check')
    registry = {v['build']: v for v in versions}
    result = {}
    for row in proof['counterparts']:
        version = registry.get(row['build'])
        if version is None or row['build'] in result:
            raise ValueError('Duplicate or unknown MoviePause image')
        context = close_scopes[row['build']]
        bound = next(c for c in context['callee_contexts'] if c['name'] == fn['name'])
        if (any(row[k] != context[k] for k in ('version', 'build', 'executable_sha256', 'core_sha256',
                                              'startup_gp', 'file_sha256', 'file_size', 'load_address'))
                or row['bank'] != 'MOVIE' or row['name'] != fn['name'] or row['size'] != 108
                or int(row['address'], 16) != int(bound['address'], 16)
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 128 <= row['file_offset'] < row['file_offset'] + 184 <= row['file_size']
                or row['target_sha256'] != bound['target_sha256'] or bound['source_sha256'] != fn['target_sha256']
                or row['normalized_sha256'] != baseline['normalized_sha256']
                or row['original_graph'] != graph or graph != bound['original_graph']
                or row['original_operand_pairs'] != bound['original_operand_pairs']
                or row['original_effects'] != expected_effects or row['progress_credit'] != 0
                or row['scope'] != 'only_this_closed_108_byte_MOVIE_function_not_providers_or_whole_bank'
                or any(type(row[k]) is not int or not 0 <= row[k] <= 108
                       for k in ('aligned_equal_code_bytes', 'aligned_different_code_bytes'))
                or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != 108):
            raise ValueError('MoviePause lacks its independently bound complete original effects and closed108 scope')
        calls = [ref['offset'] for ref in context['original_operand_pairs']
                 if ref['kind'] == 'jump' and int(ref['source_address'], 16) == int(fn['address'], 16)]
        caller = row['caller']
        if (not calls or any(caller[k] != context[k] for k in ('name', 'address', 'size'))
                or caller['sha256'] != context['target_sha256'] or caller['genuine_named_call_offsets'] != calls
                or not HASH.fullmatch(caller['object_sha256'])):
            raise ValueError('MoviePause lacks its complete named MovieClose C caller and genuine original JAL')
        mapping = {int(ref['source_address'], 16): int(ref['target_address'], 16) for ref in row['original_operand_pairs']}
        for field in ('global_symbols', 'external_functions'):
            if len(row[field]) != len(fn[field]):
                raise ValueError('MoviePause minimum RAM/provider bindings are incomplete')
            for item, source in zip(row[field], fn[field], strict=True):
                address = int(item['address'], 16)
                if (any(item.get(k) != value for k, value in source.items() if k != 'address')
                        or mapping.get(int(source['address'], 16)) != address
                        or field == 'global_symbols' and address % source['access_width']):
                    raise ValueError('MoviePause minimum RAM/provider binding differs from an individually decoded operand')
                if field == 'global_symbols' and item != next(
                        g for g in open_scopes[row['build']]['global_symbols'] if g['name'] == item['name']):
                    raise ValueError('MoviePause minimum RAM view differs from independently proven MovieOpen')
        sdk = row['sdk_context']
        if (sdk['name'] != 'StSetMask' or int(sdk['address'], 16) != int(row['external_functions'][0]['address'], 16)
                or sdk['checked_window_size'] != 32 or sdk['source_sha256'] != baseline['sdk_source_sha256']
                or not HASH.fullmatch(sdk['target_sha256']) or sdk['normalized_sha256'] != baseline['sdk_normalized_sha256']
                or sdk['original_graph'] != sdk_graph or sdk['function_extent_certified'] is not False
                or sdk['code_credit'] != 0):
            raise ValueError('MoviePause opaque SDK context claims false extent/code credit or loses checked32/reachable28')
        for ref in sdk['original_operand_pairs']:
            if (ref['kind'] not in ('absolute', 'indexed_absolute', 'gp', 'jump')
                    or type(ref['offset']) is not int or ref['offset'] % 4 or not 0 <= ref['offset'] < 32
                    or any(not 0x80010000 <= int(ref[k], 16) < 0x80200000
                           for k in ('source_address', 'target_address'))):
                raise ValueError('MoviePause SDK context contains an invalid individually decoded operand')
        ledger = read_json(root / 'regional/functions' / (version['version'] + '.json'))
        known = next(f for f in ledger['functions'] if f['name'] == 'EGSFileStreamPause')
        main = row['main_provider']
        if (main['name'] != known['name'] or main['target_sha256'] != known['target_sha256']
                or int(main['address'], 16) != int(known['address'], 16)
                or int(main['address'], 16) != int(row['external_functions'][1]['address'], 16)
                or main['kind'] != 'existing_MAIN_binding' or main['code_credit'] != 0):
            raise ValueError('MoviePause MAIN provider is not its independently matched ledger binding')
        neighbors = row['adjacent_contexts']
        if len(neighbors) != 2 or neighbors[1] != context['adjacent_contexts'][0]:
            raise ValueError('MoviePause following76 context does not meet the independent MovieClose entry')
        previous = neighbors[0]
        original = next(f for f in unit['functions'] if f['name'] == 'MovieWaitTillFinishDrawFrame')
        if (previous['name'] != original['name'] or previous['checked_window_size'] != 128
                or int(previous['address'], 16) != int(row['address'], 16) - 128
                or previous['source_sha256'] != original['target_sha256'] or not HASH.fullmatch(previous['target_sha256'])
                or previous['function_identity_and_extent_certified'] is not False or previous['code_credit'] != 0):
            raise ValueError('MoviePause preceding context grants unsupported identity, extent or code credit')
        if set(row['compiled']) != {'native', 'guest'}:
            raise ValueError('MoviePause lacks both complete C variants')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != 108
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != baseline['header_sha256'] or compiled['header'] != baseline['header']
                    or compiled['profile'] != _profile(dict(version, preprocessor_defines=[version['preprocessor_define']]), fn)
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])
                    or any(not HASH.fullmatch(compiled[k]) for k in ('linked_artifact_sha256', 'base_artifact_sha256',
                                                                    'preprocessed_sha256', 'linker_sha256'))):
                raise ValueError('MoviePause complete canonical native/guest C proof differs')
        result[row['build']] = row
    if set(result) != set(registry):
        raise ValueError('MoviePause proof omits a regional image')
    return proof, result


def out_evidence(root, files, versions, open_scopes):
    from overlay_matching import _profile, source_body
    from prove_movie_out import CONTEXTS
    proof = read_json(root / OUT)
    baseline = proof['baseline']
    unit = read_json(root / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == 'MovieOutCallback')
    graph = baseline['source_graph']
    if (proof['schema_version'] != 1 or proof['compiler_cache_enabled'] is not False
            or not re.fullmatch(r'[0-9a-f]{40}', proof['published_us_commit'])
            or proof['movie_open_context_sha256'] != sha((root / OPEN).read_bytes())
            or baseline['function'] != fn or fn['size'] != 284 or fn.get('rodata')
            or fn['forced_match'] != ['asm_barrier', 'shaping_local']
            or baseline['file_sha256'] != files[BASELINE]['BIN/MOVIE.OVL']['sha256']
            or any(baseline[k] != unit[k] for k in ('header', 'header_sha256'))
            or sha((root / baseline['header']).read_bytes()) != baseline['header_sha256']
            or not HASH.fullmatch(baseline['normalized_sha256'])
            or graph['original_reachable_paths_closed'] is not True
            or graph['checked_reachable_end_exclusive'] != 284
            or any(graph[k] for k in ('unknown_transfers', 'external_tail_transfers', 'unknown_interior_offsets',
                                      'trailing_context_bytes_not_assigned_to_code'))):
        raise ValueError('MovieOutCallback canonical declared-forced source or closed284 root changed')
    for kind, symbol, folder in [('native', fn['name'], 'src/overlays'), ('guest', fn['guest_name'], 'src/xport')]:
        if sha(source_body(root, fn[kind + '_source'], symbol, folder).encode()) != fn[kind + '_body_sha256']:
            raise ValueError('MovieOutCallback canonical source body changed')
    # Role-normalized receipts contain authored states and opaque calls, never original code.
    for key, fingerprint in [
            ('source_effects', 'b0109b3c406888574082a8619459211ce89970f20932987e8565126868670162'),
            ('source_registration', '712ffcb78eb5fa44fa53a531f50c4410b264f556098f59e8a0322b1219842e5f')]:
        if sha(json.dumps(baseline[key], sort_keys=True, separators=(',', ':')).encode()) != fingerprint:
            raise ValueError('MovieOutCallback original ordered effects, registration or no-hardware scope changed')

    def bindings(refs, size, source=None):
        if source is not None and [{k: r[k] for k in r if k != 'target_address'} for r in refs] != [
                {k: r[k] for k in r if k != 'target_address'} for r in source]:
            raise ValueError('MovieOutCallback decoded operands omit or change a source role')
        mapping = {}
        for ref in refs:
            old, new = int(ref['source_address'], 16), int(ref['target_address'], 16)
            if (ref['kind'] not in ('absolute', 'indexed_absolute', 'gp', 'jump')
                    or type(ref['offset']) is not int or ref['offset'] % 4 or not 0 <= ref['offset'] < size
                    or not 0x80010000 <= old < 0x80200000 or not 0x80010000 <= new < 0x80200000
                    or old in mapping and mapping[old] != new):
                raise ValueError('MovieOutCallback decoded operands conflict or escape the checked window')
            mapping[old] = new
        return mapping

    bindings(baseline['source_operand_pairs'], 284)
    originals = baseline['registration_contexts']
    if [(c['name'], int(c['address'], 16), c['checked_window_size'], c['bank']) for c in originals] != CONTEXTS:
        raise ValueError('MovieOutCallback source SDK context set changed')
    for c in originals:
        if (c['source_address'] != c['address'] or c['source_sha256'] != c['target_sha256']
                or not HASH.fullmatch(c['source_sha256']) or not HASH.fullmatch(c['normalized_sha256'])
                or c['function_extent_certified'] is not False or c['code_credit'] != 0):
            raise ValueError('MovieOutCallback source SDK context gains false extent/code credit')
        bindings(c['original_operand_pairs'], c['checked_window_size'])
    registry = {v['build']: v for v in versions}
    result = {}
    for row in proof['counterparts']:
        version = registry.get(row['build'])
        if version is None or row['build'] in result:
            raise ValueError('Duplicate or unknown MovieOutCallback image')
        context = open_scopes[row['build']]
        bound = next(c for c in context['callee_contexts'] if c['name'] == fn['name'])
        if (any(row[k] != context[k] for k in ('version', 'build', 'executable_sha256', 'core_sha256',
                                              'startup_gp', 'file_sha256', 'file_size', 'load_address'))
                or row['name'] != fn['name'] or row['bank'] != 'MOVIE' or row['size'] != 284
                or int(row['address'], 16) != int(bound['address'], 16)
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 156 <= row['file_offset'] < row['file_offset'] + 284 <= row['file_size']
                or row['target_sha256'] != bound['target_window_sha256']
                or bound['source_window_sha256'] != fn['target_sha256']
                or row['normalized_sha256'] != baseline['normalized_sha256'] or row['original_graph'] != graph
                or row['declared_forced_constraints'] != fn['forced_match'] or row['progress_credit'] != 0
                or row['scope'] != 'only_this_closed_284_byte_MOVIE_function_not_SDK_or_hardware'
                or row['original_effects'] != baseline['source_effects']
                or row['original_registration'] != baseline['source_registration']
                or any(type(row[k]) is not int or not 0 <= row[k] <= 284
                       for k in ('aligned_equal_code_bytes', 'aligned_different_code_bytes'))
                or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != 284):
            raise ValueError('MovieOutCallback complete original effects, forced classification or registered284 scope changed')
        caller = row['caller']
        if (any(caller[k] != context[k] for k in ('name', 'address', 'size'))
                or caller['sha256'] != context['target_sha256'] or not HASH.fullmatch(caller['object_sha256'])
                or caller['callback_named_relocations'] != [[508, 'R_MIPS_HI16'], [512, 'R_MIPS_LO16']]
                or caller['provider_named_JAL_offsets'] != [516]):
            raise ValueError('MovieOutCallback lacks named MovieOpen C registration relocations')
        mapping = bindings(row['original_operand_pairs'], 284, baseline['source_operand_pairs'])
        for field in ('global_symbols', 'external_functions'):
            if len(row[field]) != len(fn[field]):
                raise ValueError('MovieOutCallback minimum RAM/provider bindings are incomplete')
            for item, source in zip(row[field], fn[field], strict=True):
                old, new = int(source['address'], 16), int(item['address'], 16)
                if (any(item.get(k) != value for k, value in source.items() if k != 'address')
                        or mapping.get(old) != new
                        or field == 'global_symbols' and (new % source['access_width'] or any(
                            target != new + at - old for at, target in mapping.items() if old <= at < old + source['size']))):
                    raise ValueError('MovieOutCallback minimum RAM/provider operands or subfields changed')
                known = next((g for g in context['global_symbols'] if g['name'] == item['name']), None)
                if field == 'global_symbols' and known is not None and item != known:
                    raise ValueError('MovieOutCallback minimum RAM view differs from independent MovieOpen')
        if len(row['registration_contexts']) != len(originals):
            raise ValueError('MovieOutCallback SDK registration context omitted')
        sdk_map = {}
        for c, source in zip(row['registration_contexts'], originals, strict=True):
            if (any(c[k] != source[k] for k in ('name', 'source_address', 'bank', 'checked_window_size',
                                                'source_sha256', 'normalized_sha256', 'original_graph'))
                    or not HASH.fullmatch(c['target_sha256']) or int(c['address'], 16) % 4
                    or c['function_extent_certified'] is not False or c['code_credit'] != 0):
                raise ValueError('MovieOutCallback SDK context changed or claims false extent/code credit')
            decoded = bindings(c['original_operand_pairs'], c['checked_window_size'], source['original_operand_pairs'])
            decoded[int(c['source_address'], 16)] = int(c['address'], 16)
            if any(old in sdk_map and sdk_map[old] != new for old, new in decoded.items()):
                raise ValueError('MovieOutCallback cross-context SDK bindings conflict')
            sdk_map.update(decoded)
        if (int(row['dispatch_pointer_address'], 16) != sdk_map[0x8010f338]
                or not 0x80010000 <= int(row['dispatch_table_address'], 16) < 0x80200000
                or int(row['dispatch_table_address'], 16) % 4 or row['initial_DMA_slot'] != 0
                or int(row['original_initializer_entry'], 16) != sdk_map[0x800e4318]):
            raise ValueError('MovieOutCallback real null-table initialization binding changed')
        ledger = read_json(root / 'regional/functions' / (version['version'] + '.json'))
        if len(row['provider_contexts']) != len(fn['external_functions']):
            raise ValueError('MovieOutCallback opaque provider context omitted')
        for provider, external in zip(row['provider_contexts'], row['external_functions'], strict=True):
            if (provider['name'] != external['name'] or provider['address'] != external['address']
                    or provider['code_credit'] != 0):
                raise ValueError('MovieOutCallback opaque provider gains unrelated binding or code credit')
            if provider['kind'] == 'existing_MAIN_binding':
                known = next(f for f in ledger['functions'] if f['name'] == provider['name'])
                if int(known['address'], 16) != int(provider['address'], 16):
                    raise ValueError('MovieOutCallback existing MAIN provider binding changed')
            elif (provider['kind'] != 'opaque_original_context' or provider['function_extent_certified'] is not False
                  or not HASH.fullmatch(provider['source_sha256']) or not HASH.fullmatch(provider['target_sha256'])):
                raise ValueError('MovieOutCallback opaque provider gains false extent/code credit')
            if provider['kind'] == 'opaque_original_context':
                bindings(provider['original_operand_pairs'], provider['checked_window_size'])
        neighbors = row['adjacent_contexts']
        if len(neighbors) != 2:
            raise ValueError('MovieOutCallback adjacent original context omitted')
        for neighbor, name, at in zip(neighbors, ['MovieStartDecode', 'MovieReadFrame'],
                                     [int(row['address'], 16)-156, int(row['address'], 16)+284], strict=True):
            original = next(f for f in unit['functions'] if f['name'] == name)
            if (neighbor['name'] != name or int(neighbor['address'], 16) != at
                    or neighbor['checked_window_size'] != original['size']
                    or neighbor['source_sha256'] != original['target_sha256']
                    or not HASH.fullmatch(neighbor['target_sha256'])
                    or neighbor['function_identity_and_extent_certified'] is not False or neighbor['code_credit'] != 0):
                raise ValueError('MovieOutCallback adjacent context gains false identity, extent or code credit')
            bindings(neighbor['original_operand_pairs'], neighbor['checked_window_size'])
        if set(row['compiled']) != {'native', 'guest'}:
            raise ValueError('MovieOutCallback lacks both complete C variants')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != 284
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != baseline['header_sha256'] or compiled['header'] != baseline['header']
                    or compiled['profile'] != _profile(dict(version, preprocessor_defines=[version['preprocessor_define']]), fn)
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])
                    or any(not HASH.fullmatch(compiled[k]) for k in ('linked_artifact_sha256', 'base_artifact_sha256',
                                                                    'preprocessed_sha256', 'linker_sha256'))):
                raise ValueError('MovieOutCallback complete canonical native/guest C proof changed')
        result[row['build']] = row
    if set(result) != set(registry):
        raise ValueError('MovieOutCallback proof omits a regional image')
    return proof, result


LOS = 'regional/overlays/los.json'


def los_evidence(root, files, regions):
    """Only the Italian bank acquired by the independently exercised loader."""
    from overlay_matching import _profile
    from overlay_inventory import load_inventory
    from overlay_scopes import load_scopes
    proof = read_json(root / LOS)
    version = next(v for v in regions if v['build'] == 'pal-i')
    if (proof.get('schema_version') != 1 or proof.get('version') != version['version']
            or proof.get('build') != 'pal-i' or proof.get('executable_sha256') != version['executable_sha256']
            or proof.get('core_sha256') != version['text_sha256']
            or proof.get('global_pointer') != version['global_pointer']
            or proof.get('unique_reconstructed_bytes_added') != 0 or proof.get('Data_credit') != 0
            or not re.fullmatch(r'[0-9a-f]{40}', proof.get('published_us_commit', ''))):
        raise ValueError('Italian LOS bank proof belongs to another release or gains false unique/Data credit')
    entries = proof.get('entries')
    if not isinstance(entries, list) or len(entries) != 2 or [
            (e['row']['bank'], e['row']['name'], e['row']['size']) for e in entries] != [
            ('INIT', 'LevelLoadData', 280), ('CHOPPER', 'ChopperTargeting', 1120)]:
        raise ValueError('Italian LOS bank proof must retain both complete loader/provider roots')
    for entry in entries:
        row, fn = entry['row'], entry['function']
        raw = files['pal-i']['BIN/' + row['bank'] + '.OVL']
        if (row['version'] != version['version'] or row['build'] != 'pal-i'
                or any(row[k] != fn[k] for k in ('name', 'address', 'size', 'target_sha256'))
                or row['file_sha256'] != raw['sha256'] or not HASH.fullmatch(row['target_sha256'])
                or int(row['address'], 16) != int(row['load_address'], 16) + row['file_offset']
                or not 0 <= row['file_offset'] < row['file_offset'] + row['size'] <= raw['size']
                or row['complete_original_root_verified'] is not True or row['two_fresh_native_and_guest_pairs'] is not True
                or row['progress_credit'] != 0 or row['aligned_equal_code_bytes'] + row['aligned_different_code_bytes'] != row['size']
                or min(row['aligned_equal_code_bytes'], row['aligned_different_code_bytes']) < 0
                or set(row['compiled']) != {'native', 'guest'}
                or sha((root / entry['header']).read_bytes()) != entry['header_sha256']):
            raise ValueError('Italian LOS bank proof lacks a complete fingerprinted root')
        for kind, compiled in row['compiled'].items():
            if (compiled['exact'] is not True or compiled['compiled_size'] != row['size']
                    or compiled['compiled_sha256'] != row['target_sha256']
                    or compiled['body_sha256'] != fn[kind + '_body_sha256']
                    or compiled['header_sha256'] != entry['header_sha256']
                    or compiled['source'] != fn[kind + '_source']
                    or compiled['symbol'] != (fn['name'] if kind == 'native' else fn['guest_name'])
                    or compiled['profile'] != _profile(dict(version, preprocessor_defines=[version['preprocessor_define']]), fn)):
                raise ValueError('Italian LOS bank proof lacks complete canonical native/guest C')
    provider = entries[1]['row']
    cases = proof['original_loader_effects']['cases']
    if (len(cases) != 3 or [c['level'] for c in cases] != [9, 9, 8]
            or cases[0]['loaded_bank_bytes_verified'] is not True
            or cases[0]['overlay_provider_success'] is not True
            or any(c['failed_or_other_level_paths_acquire_no_bank_credit'] is not True for c in cases[1:])
            or any(c['overlay_provider_success'] is not False for c in cases[1:])
            or cases[0]['actual_bank_read'][0]['sha256'] != provider['file_sha256']
            or cases[0]['actual_bank_read'][0]['size'] != files['pal-i']['BIN/CHOPPER.OVL']['size']
            or len(cases[0]['actual_original_memcpy_arguments']) != 1
            or cases[0]['actual_original_memcpy_arguments'][0][0] != int(provider['load_address'], 16)
            or cases[0]['actual_original_memcpy_arguments'][0][1] != int(cases[0]['actual_bank_read'][0]['destination'], 16)
            or cases[0]['actual_original_memcpy_arguments'][0][2] * 4 != files['pal-i']['BIN/CHOPPER.OVL']['size']
            or cases[0]['actual_registered_end'] != [hex(int(provider['load_address'], 16) + files['pal-i']['BIN/CHOPPER.OVL']['size'])]):
        raise ValueError('Italian CHOPPER proof lacks its actual successful and denied loader paths')
    caller = proof['guarded_MAIN_caller']
    if (caller['name'] != 'NPCLosCheck' or caller['size'] != 6552 or not HASH.fullmatch(caller['target_sha256'])
            or caller['call_sites'] != [hex(int(caller['address'], 16) + 560)] or caller['target'] != provider['address']):
        raise ValueError('Italian CHOPPER proof lacks its independently guarded MAIN call')
    config = dict(version, text_end_exclusive=version['text_end_exclusive'])
    banks = load_inventory(version['overlay_matching_inventory'], root)['versions'][version['version']]
    scopes = load_scopes(config, root)
    if (len(banks) != 1 or banks[0]['id'] != 'CHOPPER' or banks[0]['functions'] != [entries[1]['function']]
            or len(scopes) != 1 or scopes[0]['id'] != 'CHOPPER'
            or scopes[0]['file_sha256'] != provider['file_sha256']
            or scopes[0]['load_address'] != provider['load_address']
            or [(r['file_offset'], r['size'], r['sha256']) for r in scopes[0]['code']] != [
                (provider['file_offset'], 1120, provider['target_sha256'])]):
        raise ValueError('Italian CHOPPER proof differs from its real reviewed binding registry')
    return proof, entries


def tracking(root=ROOT):
    root = Path(root)
    inventory = read_json(root / INVENTORY)
    files = inventory_files(inventory)
    registry = read_json(root / REGISTRY)
    regions = [v for v in registry['versions'] if v.get('identity_alias_of') is None]
    if len({v['build'] for v in regions}) != len(regions):
        raise ValueError('Duplicate regional build')
    baseline = files[BASELINE]
    evidence, observations, scopes = load_evidence(root, files, regions)
    movie, movie_scopes = movie_evidence(root, files, regions)
    for build, proof in movie_scopes.items():
        scopes[build].append(proof)
    sector, sector_scopes = sector_evidence(root, files, regions, movie_scopes)
    for build, proof in sector_scopes.items():
        scopes[build].append(proof)
    opened, open_scopes = open_evidence(root, files, regions, sector_scopes)
    for build, proof in open_scopes.items():
        scopes[build].append(proof)
    closed, close_scopes = close_evidence(root, files, regions, open_scopes)
    for build, proof in close_scopes.items():
        scopes[build].append(proof)
    paused, pause_scopes = pause_evidence(root, files, regions, open_scopes, close_scopes)
    for build, proof in pause_scopes.items():
        scopes[build].append(proof)
    out, out_scopes = out_evidence(root, files, regions, open_scopes)
    for build, proof in out_scopes.items():
        scopes[build].append(proof)
    los, los_entries = los_evidence(root, files, regions)
    for entry in los_entries:
        row = entry['row']
        if any(p['bank'] == row['bank'] and p['file_offset'] < row['file_offset'] + row['size']
               and row['file_offset'] < p['file_offset'] + p['size'] for p in scopes['pal-i']):
            raise ValueError('Italian LOS bank root overlaps an already qualified scope')
        scopes['pal-i'].append(row)
    rows = []
    for version in regions:
        name = version['build']
        if set(files[name]) != set(baseline):
            raise ValueError('Regional overlay file coverage differs from US: ' + name)
        counterparts = []
        for path, row in sorted(files[name].items()):
            original = baseline[path]
            identical = (row['size'], row['sha256']) == (original['size'], original['sha256'])
            scoped = sum(p['size'] for p in scopes[name] if path == 'BIN/' + p['bank'] + '.OVL')
            counterparts.append(dict(
                path=path, size=row['size'], sha256=row['sha256'],
                relation_to_us='identical_file' if identical else 'changed_file',
                size_delta_from_us=row['size'] - original['size'],
                file_aliases=[other for other, values in files.items() if other != name and path in values
                              and (values[path]['size'], values[path]['sha256']) == (row['size'], row['sha256'])],
                byte_observations=observations[(name, path)],
                scope_status='partial_native_code_scope' if scoped else 'unmapped',
                unmapped_file_bytes=row['size'] - scoped))
        proofs = scopes[name]
        code_size = sum(p['size'] for p in proofs)
        rows.append(dict(
            build=name, version=version['version'], executable_sha256=version['executable_sha256'],
            overlay_count=len(counterparts),
            file_relations=dict(Counter(r['relation_to_us'] for r in counterparts)),
            total_file_bytes=sum(r['size'] for r in counterparts),
            qualified_code_scopes=[{k: proof[k] for k in ('bank', 'name', 'file_offset', 'address', 'size',
                                                         'target_sha256', 'load_address', 'scope')} for proof in proofs],
            qualified_data_scopes=[], qualified_padding_scopes=[],
            code_differences=dict(verified_identical_bytes=sum(p.get('aligned_equal_code_bytes', p['size']) for p in proofs),
                                  verified_different_bytes=sum(p.get('aligned_different_code_bytes', 0) for p in proofs),
                                  remainder='unmapped_not_a_whole_bank_code_comparison'),
            data_differences=None, padding_differences=None,
            exact_c_counterparts=[dict(name=proof['name'], size=proof['size'],
                                       evidence=LOS if proof['name'] in {'LevelLoadData', 'ChopperTargeting'}
                                       else OUT if proof['name'] == 'MovieOutCallback' else PAUSE if proof['name'] == 'MoviePause'
                                       else CLOSE if proof['name'] == 'MovieClose' else OPEN if proof['name'] == 'MovieOpen'
                                       else SECTOR if proof['name'] == sector['baseline']['function']['name']
                                       else MOVIE if proof['bank'] == 'MOVIE' else EVIDENCE,
                                       status='native_and_guest_whole_C_exact_canonical_report_pending_publication') for proof in proofs],
            files=counterparts))
    return dict(
        schema_version=1,
        status='whole_file_differences_and_bounded_native_scopes_tracked_for_canonical_reports',
        inputs={path: sha((root / path).read_bytes()) for path in (INVENTORY, REGISTRY, EVIDENCE, MOVIE, SECTOR, OPEN, CLOSE, PAUSE, OUT, LOS)},
        baseline=BASELINE,
        us_file_alias_groups=[
            dict(path=path, size=row['size'], sha256=row['sha256'],
                 versions=[name for name, values in files.items() if path in values
                           and (values[path]['size'], values[path]['sha256']) == (row['size'], row['sha256'])])
            for path, row in sorted(baseline.items())],
        regions=rows,
        distinct_qualified_code_contents=[dict(
            bank='INIT', name=fn['name'], size=fn['size'], sha256=fn['target_sha256'],
            us_reference_commit=evidence['published_us_commit'] if fn['name'] == evidence['name']
            else evidence['additional_published_us_commit'],
            regional_instances=[dict(build=r['build'], address=next(p['address'] for p in scopes[r['build']]
                                                                    if p['name'] == fn['name'])) for r in rows])
            for fn in [evidence['baseline']['function']] + evidence.get('additional_functions', [])]
            + [dict(bank='MOVIE', name=movie['baseline']['function']['name'], size=36, sha256=fingerprint,
                    us_reference_commit=movie['published_us_commit'],
                    regional_instances=[dict(build=r['build'], address=r['address'])
                                        for r in movie_scopes.values() if r['target_sha256'] == fingerprint])
               for fingerprint in sorted({r['target_sha256'] for r in movie_scopes.values()})]
            + [dict(bank='MOVIE', name=sector['baseline']['function']['name'], size=16, sha256=fingerprint,
                    us_reference_commit=sector['published_us_commit'],
                    regional_instances=[dict(build=r['build'], address=r['address'])
                                        for r in sector_scopes.values() if r['target_sha256'] == fingerprint])
               for fingerprint in sorted({r['target_sha256'] for r in sector_scopes.values()})]
            + [dict(bank='MOVIE', name='MovieOpen', size=596, sha256=fingerprint,
                    us_reference_commit=opened['published_us_commit'],
                    regional_instances=[dict(build=r['build'], address=r['address'])
                                        for r in open_scopes.values() if r['target_sha256'] == fingerprint])
               for fingerprint in sorted({r['target_sha256'] for r in open_scopes.values()})]
            + [dict(bank='MOVIE', name='MovieClose', size=92, sha256=fingerprint,
                    us_reference_commit=closed['published_us_commit'],
                    regional_instances=[dict(build=r['build'], address=r['address'])
                                        for r in close_scopes.values() if r['target_sha256'] == fingerprint])
               for fingerprint in sorted({r['target_sha256'] for r in close_scopes.values()})]
            + [dict(bank='MOVIE', name='MoviePause', size=108, sha256=fingerprint,
                    us_reference_commit=paused['published_us_commit'],
                    regional_instances=[dict(build=r['build'], address=r['address'])
                                        for r in pause_scopes.values() if r['target_sha256'] == fingerprint])
               for fingerprint in sorted({r['target_sha256'] for r in pause_scopes.values()})]
            + [dict(bank='MOVIE', name='MovieOutCallback', size=284, sha256=fingerprint,
                    us_reference_commit=out['published_us_commit'],
                    regional_instances=[dict(build=r['build'], address=r['address'])
                                        for r in out_scopes.values() if r['target_sha256'] == fingerprint])
               for fingerprint in sorted({r['target_sha256'] for r in out_scopes.values()})]
            + [dict(bank=e['row']['bank'], name=e['row']['name'], size=e['row']['size'],
                    sha256=e['row']['target_sha256'], us_reference_commit=los['published_us_commit'],
                    regional_instances=[dict(build='pal-i', address=e['row']['address'])]) for e in los_entries],
        independently_exact_counterpart_bytes=sum(p['size'] for proofs in scopes.values() for p in proofs),
        matched_code_bytes_added=sum(p['size'] for proofs in scopes.values() for p in proofs),
        matched_data_bytes_added=0, unique_reconstructed_bytes_added=0,
        publication_status='local_report_change_pending_sole_integrator',
        limits=[
            'File identities and supplied release labels come from the existing authenticated extraction inventory; this is not a new disc-revision certification.',
            'A different whole-file hash does not identify a code, data, padding, relocation or behavior change; null differences mean unknown, not zero.',
            'Only the explicitly listed closed INIT and MOVIE routines, plus the Italian CHOPPER provider, have independent native loader/load-address/entry/context and complete linked native/guest C proof. All other file bytes stay unmapped.',
            'Verified equal/different code bytes compare authenticated corresponding complete roots, including genuine relocated RAM operands, not same-offset whole-bank guesses or changed algorithm claims.',
            'Byte-identical file aliases are not independent source reconstructions or proof of entries, load addresses, GP, globals, callees or ABI.',
            'The US scopes and published overlay C are references only; no US range, binding, compiler result or percentage transfers to another image.',
            'Per-release verification bytes reuse existing US C bodies, not new unique C; remote publication remains separate.',
            'Prototype file differences remain in the original inventory; prototype qualification and regional backlog do not block US retail acceptance.',
            'Local --authenticate checks file fingerprints only, never promotes a native scope or changes progress reports.',
        ])


def authenticate(build, directory, inventory):
    versions = inventory_files(inventory)
    if build not in versions:
        raise ValueError('Unknown overlay input build: ' + build)
    for path, row in versions[build].items():
        raw = Path(directory).joinpath(*PurePosixPath(path).parts).read_bytes()
        if len(raw) != row['size'] or sha(raw) != row['sha256']:
            raise ValueError('Original overlay fingerprint mismatch: ' + build + '/' + path)
    return len(versions[build])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--generate', action='store_true')
    mode.add_argument('--verify', action='store_true')
    parser.add_argument('--authenticate', action='append', default=[], metavar='BUILD=EXTRACTED_DIRECTORY',
                        help='optionally recheck a complete original input set; missing/mismatched files fail')
    args = parser.parse_args()
    try:
        result = tracking()
        for value in args.authenticate:
            build, separator, directory = value.partition('=')
            if not separator or not directory:
                raise ValueError('Use BUILD=EXTRACTED_DIRECTORY for --authenticate')
            count = authenticate(build, directory, read_json(ROOT / INVENTORY))
            print(f'Authenticated {build}: {count} overlay files (no code or C credit).')
        if args.generate:
            (ROOT / OUTPUT).write_text(json.dumps(result, indent=1) + '\n', encoding='utf-8', newline='\n')
        elif read_json(ROOT / OUTPUT) != result:
            raise ValueError('Regional overlay tracking differs from its pinned inventory/registry')
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.exit(1, str(error) + '\n')
    print('Regional overlay tracking and bounded INIT proofs verified; report publication is separate.')


if __name__ == '__main__':
    main()
