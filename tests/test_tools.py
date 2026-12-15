import json
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check_repo import check, validate
from compare_builds import normalize
from compare_builds import corroborate_short_spans
from organize_xport import functions, replace_identifiers


def test_normalization_preserves_constants_and_branch_shape():
    # Authored instruction fixtures, not game binary extracts.
    data = struct.pack('<6I', 0x24040016, 0x14800003, 0, 0x3c028011, 0x8c425c68, 0x8f830120)
    normalized, references = normalize(data, 0x80115c68)
    actual = struct.unpack('<6I', normalized)
    assert actual[:3] == (0x24040016, 0x14800003, 0)
    assert actual[3:] == (0x3c020000, 0x8c420000, 0x8f830000)
    assert references[4] == ('absolute', 0x80115c68)
    assert references[5] == ('gp', 0x80115d88)


def test_identifier_renaming_does_not_touch_strings_or_comments():
    source = 'int sub_80010000(void) { /* sub_80010000 */ puts("sub_80010000"); return sub_80010000(); }'
    changed = replace_identifiers(source, {'sub_80010000': 'sf_Example'})
    assert 'int sf_Example(' in changed
    assert 'return sf_Example();' in changed
    assert '/* sub_80010000 */' in changed
    assert '"sub_80010000"' in changed


def test_function_parser_ignores_comments_nested_blocks_and_initializers():
    source = 'int data[] = {1,2};\n/* int fake() {} */\nint Real(void)\n{ if (1) { return 2; } else if (0) { return 3; } return 0; }'
    found = functions(source)
    assert [f['name'] for f in found] == ['Real']
    assert source[found[0]['start']:found[0]['end']].endswith('}')


def test_source_only_policy_blocks_inputs_and_disguised_binaries():
    assert validate('local/game.iso', b'plain')
    assert validate('tools/game.bin', b'plain')
    assert validate('src/payload.c', b'PS-X EXE' + b'\0' * 32)
    assert validate('src/blob.py', b'\xff\xfe\xfd')
    assert validate('analysis/symbols.json', b'{}')
    assert validate('src/authored.c', b'int Example(void) { return 0; }') is None


def test_index_guard_catches_force_added_image(tmp_path):
    subprocess.run(['git', 'init', '-q', str(tmp_path)], check=True)
    (tmp_path / 'game.iso').write_bytes(b'local image fixture')
    subprocess.run(['git', 'add', '-f', 'game.iso'], cwd=tmp_path, check=True)
    failures = check(tmp_path)
    assert failures and failures[0][0] == 'game.iso'


def test_migration_manifest_has_one_identity_per_retail_address():
    manifest = json.loads((ROOT / 'config/source_migration.json').read_text())
    addresses = [e['retail_address'] for e in manifest['entries']]
    assert len(addresses) == len(set(addresses))
    assert all(e['original_symbol'] != 'SysPauseSound' or e['retail_address'] != '0x800201A8' for e in manifest['entries'])
    assert any(e['original_symbol'] == 'GameCameraActivateAndDisplay' and e['retail_address'] == '0x800201A8' for e in manifest['entries'])
    for path in manifest['confirmed_original_paths']:
        assert (ROOT / 'src/xport' / path).is_file()


def test_all_renamed_definitions_are_present_and_old_identifiers_are_absent():
    manifest = json.loads((ROOT / 'config/source_migration.json').read_text())
    sources = list((ROOT / 'src/xport').rglob('*.c'))
    definitions = [f['name'] for p in sources for f in functions(p.read_text())]
    from collections import Counter
    counts = Counter(definitions)
    old_names = {e['old_name'] for e in manifest['entries']}
    verified = {'sf_' + f['name'] for f in json.loads((ROOT / 'config/recovered_functions.json').read_text())['functions']}
    consolidations = {}
    for path in (ROOT / 'config').glob('reconstruction_batch*.json'):
        for change in json.loads(path.read_text()).get('definition_consolidations', []):
            # A later function-name batch may rename the consolidated definition.
            name = change.get('current_name', change['name'])
            assert name in verified
            assert name not in consolidations
            assert 0 < change['after'] < change['before']
            consolidations[name] = change
    for entry in manifest['entries']:
        expected = len(entry['origin_files'])
        current_name = entry.get('current_name', entry['new_name'])
        if change := consolidations.get(current_name):
            assert change['before'] == expected
            expected = change['after']
        assert counts[current_name] == expected
    assert not old_names.intersection(definitions)


def test_comparison_outputs_have_no_unresolved_target_collisions():
    import csv
    path = ROOT / 'analysis/comparison/core_code_matches.csv'
    if not path.exists():
        import pytest
        pytest.skip('Local comparison output is not checked into Git')
    rows = list(csv.DictReader(path.open()))
    usable = [r for r in rows if r['retail_address'] and 'review' not in r['status']]
    assert len(usable) == len({r['retail_address'] for r in usable})


def test_callee_edges_disambiguate_short_shapes():
    seed = dict(prototype_address='0x80011000', retail_address='0x80012000', status='exact_unique')
    short = dict(prototype_address='0x80013000', retail_address='', status='short_or_ambiguous',
                 candidate_addresses='0x80014000;0x80015000', normalized_hit_count=2,
                 source_offset=0, span_bytes=4)
    assert corroborate_short_spans([seed, short], {0: ('jump', 0x80011000)},
                                   {0x4000 // 4: ('jump', 0x80012000), 0x5000 // 4: ('jump', 0x80016000)}, 0x80010000) == 1
    assert short['retail_address'] == '0x80014000'


def test_callee_matching_keeps_competing_identities_unresolved():
    seed = dict(prototype_address='0x80011000', retail_address='0x80012000', status='exact_unique')
    template = dict(retail_address='', status='short_or_ambiguous', candidate_addresses='0x80014000',
                    normalized_hit_count=1, span_bytes=4)
    a = dict(template, prototype_address='0x80013000', source_offset=0)
    b = dict(template, prototype_address='0x80013100', source_offset=4)
    assert corroborate_short_spans([seed, a, b], {0: ('jump', 0x80011000), 1: ('jump', 0x80011000)},
                                   {0x4000 // 4: ('jump', 0x80012000)}, 0x80010000) == 0
    assert a['retail_address'] == b['retail_address'] == ''


def test_incremental_symbol_updates_preserve_definitions():
    paths = sorted((ROOT / 'config').glob('symbol_updates_batch*.json'))
    if not paths:
        import pytest
        pytest.skip('Incremental batch not yet applied')
    from collections import Counter
    names = Counter(f['name'] for p in (ROOT / 'src/xport').rglob('*.c') for f in functions(p.read_text()))
    consolidated = {change.get('current_name', change['name']): change for path in (ROOT / 'config').glob('reconstruction_batch*.json')
                    for change in json.loads(path.read_text()).get('definition_consolidations', [])}
    for path in paths:
        for entry in json.loads(path.read_text())['entries']:
            reused = entry.get('old_name_reused_by')
            if reused:
                assert reused['name'] == entry['old_name']
                owners = []
                for source in (ROOT / 'src/xport').rglob('*.c'):
                    text = source.read_text()
                    for function in functions(text):
                        if function['name'] == reused['name']:
                            body = text[function['start']:function['end']]
                            import re
                            marker = re.search(r'FUNCTION_MARKER\(\s*(0x[0-9A-Fa-f]+)[uU]?', body)
                            assert marker is not None
                            owners.append(int(marker[1], 16))
                assert owners == [int(reused['retail_address'], 16)]
            else:
                assert names[entry['old_name']] == 0
            expected = len(entry['origin_files'])
            if change := consolidated.get(entry['new_name']):
                assert change['before'] == expected
                expected = change['after']
            assert names[entry['new_name']] == expected
