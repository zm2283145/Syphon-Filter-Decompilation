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
    if evidence['schema_version'] != 1 or evidence['name'] != 'InitClearRecords' or evidence['compiler_cache_enabled'] is not False:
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
    for kind, symbol, folder in [('native', fn['name'], 'src/recovered'), ('guest', fn['guest_name'], 'src/xport')]:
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
    return evidence, observed, scopes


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
    rows = []
    for version in regions:
        name = version['build']
        if set(files[name]) != set(baseline):
            raise ValueError('Regional overlay file coverage differs from US: ' + name)
        counterparts = []
        for path, row in sorted(files[name].items()):
            original = baseline[path]
            identical = (row['size'], row['sha256']) == (original['size'], original['sha256'])
            scoped = 68 if path == 'BIN/INIT.OVL' else 0
            counterparts.append(dict(
                path=path, size=row['size'], sha256=row['sha256'],
                relation_to_us='identical_file' if identical else 'changed_file',
                size_delta_from_us=row['size'] - original['size'],
                file_aliases=[other for other, values in files.items() if other != name and path in values
                              and (values[path]['size'], values[path]['sha256']) == (row['size'], row['sha256'])],
                byte_observations=observations[(name, path)],
                scope_status='partial_native_code_scope' if scoped else 'unmapped',
                unmapped_file_bytes=row['size'] - scoped))
        proof = scopes[name]
        rows.append(dict(
            build=name, version=version['version'], executable_sha256=version['executable_sha256'],
            overlay_count=len(counterparts),
            file_relations=dict(Counter(r['relation_to_us'] for r in counterparts)),
            total_file_bytes=sum(r['size'] for r in counterparts),
            qualified_code_scopes=[{k: proof[k] for k in ('bank', 'name', 'file_offset', 'address', 'size',
                                                         'target_sha256', 'load_address', 'scope')}],
            qualified_data_scopes=[], qualified_padding_scopes=[],
            code_differences=dict(verified_identical_bytes=68, verified_different_bytes=0,
                                  remainder='unmapped_not_a_whole_bank_code_comparison'),
            data_differences=None, padding_differences=None,
            exact_c_counterparts=[dict(name=proof['name'], size=68, evidence=EVIDENCE,
                                       status='native_and_guest_whole_C_exact_canonical_report_pending_publication')],
            files=counterparts))
    return dict(
        schema_version=1,
        status='whole_file_differences_and_six_bounded_INIT_scopes_tracked_for_canonical_reports',
        inputs={path: sha((root / path).read_bytes()) for path in (INVENTORY, REGISTRY, EVIDENCE)},
        baseline=BASELINE,
        us_file_alias_groups=[
            dict(path=path, size=row['size'], sha256=row['sha256'],
                 versions=[name for name, values in files.items() if path in values
                           and (values[path]['size'], values[path]['sha256']) == (row['size'], row['sha256'])])
            for path, row in sorted(baseline.items())],
        regions=rows,
        distinct_qualified_code_contents=[dict(
            bank='INIT', name='InitClearRecords', size=68,
            sha256=evidence['baseline']['function']['target_sha256'],
            us_reference_commit=evidence['published_us_commit'],
            regional_instances=[dict(build=r['build'], address=scopes[r['build']]['address']) for r in rows])],
        independently_exact_counterpart_bytes=408,
        matched_code_bytes_added=408, matched_data_bytes_added=0, unique_reconstructed_bytes_added=0,
        publication_status='local_report_change_pending_sole_integrator',
        limits=[
            'File identities and supplied release labels come from the existing authenticated extraction inventory; this is not a new disc-revision certification.',
            'A different whole-file hash does not identify a code, data, padding, relocation or behavior change; null differences mean unknown, not zero.',
            'Only INIT InitClearRecords/68 has independent native loader/load-address/entry/context and complete linked native/guest C proof per region. All other file bytes stay unmapped.',
            'Byte-identical file aliases are not independent source reconstructions or proof of entries, load addresses, GP, globals, callees or ABI.',
            'The US scopes and published overlay C are references only; no US range, binding, compiler result or percentage transfers to another image.',
            'Six independently exact 68-byte counterparts add 408 regional report bytes of one existing C body, not new unique C; remote publication remains separate.',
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
    print('Regional overlay tracking and six bounded INIT/68 proofs verified; report publication is separate.')


if __name__ == '__main__':
    main()
