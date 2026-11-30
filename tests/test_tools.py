import json
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check_repo import check, validate
from compare_builds import normalize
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
    for entry in manifest['entries']:
        assert counts[entry['new_name']] == len(entry['origin_files'])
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
