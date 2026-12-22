"""Regional builds are tracked in regional/, decoupled from the US provenance digest."""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'regional/tools'))
import matching
import regional_lib
import report_regional

VERSIONS = regional_lib.load_versions()
IDS = [v['version'] for v in VERSIONS]


def test_registry_lists_every_regional_build_once_and_keeps_us_separate():
    registry = json.loads((ROOT / 'config/bytematch.json').read_text())
    assert registry['regional_registry'] == 'regional/versions.json'
    assert set(registry['matching_configs']) == {'SCUS_942.40_MAIN'}
    assert set(IDS) | {'SCUS_942.40_MAIN'} == set(registry['versions'])
    workflow = (ROOT / '.github/workflows/source-checks.yml').read_text()
    regional_job = workflow[workflow.index('\n  regional:'):]
    assert 'continue-on-error: true' in regional_job
    for version in IDS:
        assert f'- {version}\n' in regional_job
        assert f'version: {version}\n' not in workflow[:workflow.index('\n  regional:')]


@pytest.mark.parametrize('version', VERSIONS, ids=IDS)
def test_ledger_rows_are_tracked_c_inside_scope_with_exact_spans(version):
    ledger = regional_lib.ledger_for(version)
    bodies = matching.source_bodies()
    config = regional_lib.matching_config(version, ledger)
    assert config['text_size'] == int(config['text_end_exclusive'], 16) - int(config['text_start'], 16)
    us = {f['name']: f for f in regional_lib.read_json(ROOT / 'config/ps1_matching.json')['functions']}
    for row in ledger['functions']:
        if row.get('asm_source'):
            # Hand-written assembly only where the US build already classifies the routine so.
            assert us[row['name']].get('asm_source') == row['asm_source'] == row['source_path']
            assert matching.asm_source_path(row) and row['us_address'] == us[row['name']]['address']
        else:
            assert bodies[row['name']][0] == row['source_path'] and row['source_path'].startswith('src/')
    slots = {s['name']: s for s in matching.function_spans(config)}
    for row in ledger['functions']:
        assert slots[row['name']]['address'] == int(row['address'], 16)
        assert slots[row['name']]['size'] == row['size']
    assert sum(s['size'] for s in matching.coverage(config)) == matching.core_code_size(config)
    assert ledger['verified_functions'] == len(ledger['functions'])
    assert ledger['verified_bytes'] == sum(f['size'] for f in ledger['functions'])
    regional_lib.defines(version)
    matching.linker_script(config, int(ledger['functions'][0]['address'], 16))


@pytest.mark.parametrize('version', IDS)
def test_regional_digest_reads_only_regional_inputs(version):
    # US source/config/tool changes must not alter a regional report's provenance.
    for path in regional_lib.digest_inputs(version):
        assert path.resolve().is_relative_to((ROOT / 'regional').resolve()) and path.is_file()
    assert not (ROOT / 'regional').resolve().is_relative_to((ROOT / 'config').resolve())

@pytest.mark.parametrize('version', VERSIONS, ids=IDS)
def test_committed_report_provenance_matches_regional_inputs(version):
    folder = regional_lib.PROGRESS / version['version']
    if not (folder / 'report.json').exists():
        pytest.skip('No regional report committed yet')
    raw = (folder / 'report.json').read_bytes().replace(b'\r\n', b'\n')
    assert json.loads((folder / 'provenance.json').read_text()) == report_regional.provenance(version, raw)
    ledger = regional_lib.ledger_for(version)
    assert report_regional.summary(version, json.loads(raw), ledger) == json.loads((folder / 'build.json').read_text())


@pytest.mark.parametrize('version', VERSIONS, ids=IDS)
def test_regional_sdk_rows_reuse_published_us_library_rows_with_exact_spans(version):
    ledger = regional_lib.ledger_for(version)
    sdk = regional_lib.sdk_functions(version, ledger)
    if not sdk:
        pytest.skip('No regional SDK rows')
    us = {r['name']: r for r in regional_lib.read_json(ROOT / 'config/sdk_functions.json')['functions']}
    config = regional_lib.matching_config(version, ledger, sdk)
    slots = {s['name']: s for s in matching.function_spans(config)}
    taken = [(int(f['address'], 16), int(f['address'], 16) + f['size']) for f in ledger['functions']]
    for row in sdk:
        if row.get('regional_only'):
            assert row['name'] not in us and 'us_address' not in row and row['release']
        else:
            source = us[row['name']]
            assert (row['library'], row['module'], row['symbol'], row['size'], row['us_address']) == (
                source['library'], source['module'], source['symbol'], source['size'], source['address'])
        address = int(row['address'], 16)
        assert slots[row['name']]['address'] == address and slots[row['name']]['size'] == row['size']
        assert not any(a < address + row['size'] and address < b for a, b in taken)
    assert regional_lib.SDK / (version['version'] + '.json') in regional_lib.digest_inputs(version['version'])
    folder = regional_lib.PROGRESS / version['version']
    if (folder / 'build.json').exists():
        built = json.loads((folder / 'build.json').read_text())
        assert built['main_sdk_functions'] == len(sdk)
        assert built['main_sdk_bytes'] == sum(r['size'] for r in sdk)
        assert built['matched_functions'] == len(ledger['functions']) + len(sdk)


@pytest.mark.parametrize('mutation', ['size', 'us_address', 'name', 'overlap', 'call_binding', 'data_binding'])
def test_regional_sdk_manifest_rejects_changed_rows(tmp_path, monkeypatch, mutation):
    version = next((v for v in VERSIONS if (regional_lib.SDK / (v['version'] + '.json')).is_file()), None)
    if version is None:
        pytest.skip('No regional SDK rows')
    ledger = regional_lib.ledger_for(version)
    manifest = regional_lib.read_json(regional_lib.SDK / (version['version'] + '.json'))
    row = next(r for r in manifest['functions'] if 'section_offset' not in r)
    if mutation == 'size':
        row['size'] += 4
    elif mutation == 'us_address':
        row['us_address'] = '0x%08X' % (int(row['us_address'], 16) + 4)
    elif mutation == 'name':
        row['name'] = ledger['functions'][0]['name']
    elif mutation == 'overlap':
        row['address'] = ledger['functions'][-1]['address']
    elif mutation == 'call_binding':
        manifest['call_bindings'][row['symbol']] = row['address']
    else:
        manifest['data_bindings']['GsOUT_PACKET_P'] = '0x80000000'
        ledger = dict(ledger, global_symbols=[dict(name='GsOUT_PACKET_P', address='0x80000004', size=4)])
    monkeypatch.setattr(regional_lib, 'SDK', tmp_path)
    (tmp_path / (version['version'] + '.json')).write_text(json.dumps(manifest))
    with pytest.raises(ValueError):
        regional_lib.sdk_functions(version, ledger)


def regional_only_rows():
    """(version, row) for every routine that a regional build has and the US executable does not."""
    for version in VERSIONS:
        ledger = regional_lib.ledger_for(version)
        for row in ledger['functions'] + regional_lib.sdk_functions(version, ledger):
            if row.get('regional_only'):
                yield version, row


def test_regional_only_rows_never_enter_the_us_build():
    rows = list(regional_only_rows())
    assert rows
    names = {row['name'] for _, row in rows} | {row['symbol'] for _, row in rows if 'symbol' in row}
    us = regional_lib.read_json(ROOT / 'config/ps1_matching.json')
    sdk = regional_lib.read_json(ROOT / 'config/sdk_functions.json')['functions']
    inventory = regional_lib.read_json(ROOT / us['function_inventory'])['entries']
    assert not names & {f['name'] for f in us['functions']}
    assert not names & {n for f in sdk for n in (f['name'], f['symbol'])}
    assert not names & {e.get('name') for e in inventory}
    report = regional_lib.read_json(ROOT / 'config/progress/SCUS_942.40_MAIN/report.json')
    assert not names & {f['name'] for unit in report['units'] for f in unit.get('functions', [])}
    for version, row in rows:
        assert not version['version'].startswith('SCUS_') and 'us_address' not in row


def test_every_ledger_row_without_a_us_routine_is_marked_regional_only():
    us = {f['name'] for path in ('config/ps1_matching.json', 'config/sdk_functions.json')
          for f in regional_lib.read_json(ROOT / path)['functions']}
    for version in VERSIONS:
        for row in regional_lib.ledger_for(version)['functions']:
            assert (row['name'] not in us) == bool(row.get('regional_only')), (version['version'], row['name'])


@pytest.mark.parametrize('mutation', ['us_module', 'us_symbol', 'us_address', 'unmarked', 'us_release'])
def test_regional_only_sdk_rows_reject_us_library_code(tmp_path, monkeypatch, mutation):
    version = next(v for v in VERSIONS if v['version'] == 'SCES_019.13_MAIN')
    ledger = regional_lib.ledger_for(version)
    manifest = regional_lib.read_json(regional_lib.SDK / (version['version'] + '.json'))
    row, us = manifest['regional_only_functions'][0], manifest['functions'][0]
    if mutation == 'us_module':
        row.update(library=us['library'], module=us['module'])
    elif mutation == 'us_symbol':
        row['symbol'] = us['symbol']
    elif mutation == 'us_address':
        row['us_address'] = us['us_address']
    elif mutation == 'unmarked':
        del row['regional_only']
    else:
        version = dict(version, preprocessor_define=None)
    monkeypatch.setattr(regional_lib, 'SDK', tmp_path)
    (tmp_path / (version['version'] + '.json')).write_text(json.dumps(manifest))
    with pytest.raises(ValueError, match='regional-only'):
        regional_lib.sdk_functions(version, ledger)


def test_text_data_rows_are_us_slots_between_credited_routines():
    slots = {r['name']: r for r in regional_lib.read_json(ROOT / 'config/ps1_matching.json')['text_data']}
    for version in VERSIONS:
        rows = regional_lib.text_data(version)
        if not rows:
            continue
        ledger = regional_lib.ledger_for(version)
        code = [(int(f['address'], 16), int(f['address'], 16) + f['size'])
                for f in ledger['functions'] + regional_lib.sdk_functions(version, ledger)]
        for row in rows:
            address = int(row['address'], 16)
            assert row['sha256'] == slots[row['name']]['sha256'] and row['size'] == slots[row['name']]['size']
            assert not any(a < address + row['size'] and address < b for a, b in code)
        built = json.loads((regional_lib.PROGRESS / version['version'] / 'build.json').read_text())
        excluded = sum(r['size'] for r in rows)
        assert built['main_text_data_bytes_excluded'] == excluded
        assert built['main_code_bytes'] == version['text_size'] - excluded - sum(
            a['size'] for a in version['embedded_assets'])


@pytest.mark.parametrize('mutation', ['bytes', 'size', 'name', 'executable'])
def test_text_data_rejects_anything_but_a_us_slot(tmp_path, monkeypatch, mutation):
    version = next(v for v in VERSIONS if v['version'] == 'SCES_019.13_MAIN')
    spec = regional_lib.read_json(regional_lib.TEXT_DATA / (version['version'] + '.json'))
    row = spec['text_data'][0]
    if mutation == 'bytes':
        row['sha256'] = '0' * 64
    elif mutation == 'size':
        row['size'] += 4
    elif mutation == 'name':
        row['name'] = 'EGSDeviceControllerPoll'
    else:
        spec['target_executable_sha256'] = '0' * 64
    monkeypatch.setattr(regional_lib, 'TEXT_DATA', tmp_path)
    (tmp_path / (version['version'] + '.json')).write_text(json.dumps(spec))
    with pytest.raises(ValueError):
        regional_lib.text_data(version)


def test_regional_switches_are_named_only():
    with pytest.raises(ValueError, match='regional preprocessor'):
        regional_lib.defines({'preprocessor_define': 'SF_VERSION_TYPO'})
    assert regional_lib.defines({'preprocessor_define': None}) == ['-DSF_PS1_MATCHING']

@pytest.mark.parametrize('flag', [
    '--absolute-externs=', '--absolute-externs=bad/name',
    '--absolute-externs=a,,b', '--absolute-externs=1name',
])
def test_regional_builder_rejects_invalid_absolute_symbol_names(monkeypatch, flag):
    import copy
    import match_regional

    version = VERSIONS[0]
    ledger = copy.deepcopy(regional_lib.ledger_for(version))
    ledger['functions'][0]['assembler_flags'] = [flag]
    monkeypatch.setattr(match_regional, 'ledger_for', lambda _: ledger)
    monkeypatch.setattr(match_regional, 'tool_fingerprints', lambda *args: {})
    with pytest.raises(ValueError, match='Unsupported matching assembler flag'):
        match_regional.build_version(version, {})


def regional_proof_fixture(tmp_path, monkeypatch):
    version = dict(version='SLPS_022.16_MAIN', executable_sha256='a' * 64)
    proof = dict(full_function_sha256='b' * 64, published_us_pin='c' * 40, round='round2')
    path = tmp_path / 'regional/proofs/SLPS_022.16_MAIN/round2-000.json'
    path.parent.mkdir(parents=True)
    raw = (json.dumps(dict(schema_version=1, version=version['version'],
                          executable_sha256=version['executable_sha256'], published_us_pin='c' * 40,
                          functions=[dict(name='Example', proof=proof)])) + '\n').encode()
    path.write_bytes(raw)
    proof_sha = regional_lib.sha((json.dumps(proof, sort_keys=True, separators=(',', ':')) + '\n').encode())
    relative = path.relative_to(tmp_path).as_posix()
    ledger = dict(functions=[dict(name='Example', target_sha256='b' * 64,
                                 counterpart_proof=dict(manifest=relative, sha256=proof_sha))],
                  catchup_rounds=[dict(published_us_pin='c' * 40, round='round2',
                                      proof_manifests=[dict(path=relative, sha256=regional_lib.sha(raw))])])
    monkeypatch.setattr(regional_lib, 'ROOT', tmp_path)
    return version, ledger, path


def test_regional_linker_retains_declared_ram_label_distances():
    from matching import linker_script
    version = VERSIONS[1]
    ledger = dict(functions=[dict(name='Example', address=version['text_start'], size=32,
                                 target_sha256='b' * 64,
                                 linker_sizes=[dict(name='example_bytes', start='example_start',
                                                    end='example_end')])],
                  global_symbols=[dict(name='example_start', address='0x800F0000', size=4),
                                  dict(name='example_end', address='0x800F0180', size=4)])
    config = regional_lib.matching_config(version, ledger)
    assert 'PROVIDE(example_bytes = example_end - example_start);' in linker_script(
        config, int(version['text_start'], 16))


def test_regional_projection_preserves_original_asm_and_overlay_guard_metadata():
    version = dict(VERSIONS[1], overlay_matching_inventory='regional/overlay_matching.json',
                   overlay_scope_inventory='regional/overlay_scopes.json')
    row = dict(name='Example', address=version['text_start'], size=24, target_sha256='b' * 64,
               original_inline_asm='scratchpad_stack_switch',
               original_inline_asm_ranges=[['0x80010000', '0x80010010'], ['0x80010010', '0x80010018']],
               overlay_calls=[dict(name='BankEntry', bank='FIXTURE', call_sites=['0x80010004'])])
    # sdk=[]: the fixture ledger is not the real ledger, so leave the version's SDK manifest out
    config = regional_lib.matching_config(version, dict(functions=[row]), sdk=[])
    assert config['functions'] == [row]
    assert config['overlay_matching_inventory'] == version['overlay_matching_inventory']
    assert config['overlay_scope_inventory'] == version['overlay_scope_inventory']


def test_regional_original_stack_switch_cannot_lose_or_move_its_classification():
    import copy
    import struct
    from match_regional import check_original_asm
    row = dict(name='Example', address='0x80010000', size=24,
               original_inline_asm='scratchpad_stack_switch',
               original_inline_asm_ranges=[['0x80010000', '0x80010010'], ['0x80010010', '0x80010018']])
    body = 'void Example(void) { SF_SPAD_STACK_ENTER(); SF_SPAD_STACK_LEAVE(); }'
    fields = [(15, 0, 1, 0x1f80), (43, 1, 29, 0), (15, 0, 29, 0x1f80), (13, 29, 29, 0x3e0),
              (15, 0, 29, 0x1f80), (35, 29, 29, 0)]
    code = b''.join(struct.pack('<I', op << 26 | rs << 21 | rt << 16 | immediate)
                    for op, rs, rt, immediate in fields)
    check_original_asm(row, body, code)
    missing = {k: v for k, v in row.items() if not k.startswith('original_inline_asm')}
    with pytest.raises(ValueError, match='without original_inline_asm'):
        check_original_asm(missing, body, code)
    moved = copy.deepcopy(row)
    moved['original_inline_asm_ranges'][0][1] = '0x8001000C'
    with pytest.raises(ValueError, match='ranges differ'):
        check_original_asm(moved, body, code)
    with pytest.raises(ValueError, match='ranges differ'):
        check_original_asm(row, body, bytes(24))


def test_regional_proofs_authenticate_scoped_full_function_fingerprints(tmp_path, monkeypatch):
    version, ledger, path = regional_proof_fixture(tmp_path, monkeypatch)
    assert regional_lib.proof_manifests(version, ledger) == [path]
    ledger['functions'][0]['target_sha256'] = 'd' * 64
    with pytest.raises(ValueError, match='complete fingerprinted counterpart proof'):
        regional_lib.proof_manifests(version, ledger)


@pytest.mark.parametrize('mutation', ['bytes', 'target', 'unreferenced', 'duplicate', 'escape', 'round', 'proof_source'])
def test_regional_proofs_reject_stale_or_wrong_target_manifests(tmp_path, monkeypatch, mutation):
    version, ledger, path = regional_proof_fixture(tmp_path, monkeypatch)
    spec = ledger['catchup_rounds'][0]['proof_manifests'][0]
    if mutation == 'bytes':
        path.write_bytes(path.read_bytes() + b' ')
    elif mutation == 'target':
        version['executable_sha256'] = 'd' * 64
    elif mutation == 'unreferenced':
        ledger['functions'] = []
    elif mutation == 'duplicate':
        ledger['catchup_rounds'][0]['proof_manifests'].append(dict(spec))
    elif mutation == 'round':
        ledger['catchup_rounds'][0]['round'] = 'round3'
    elif mutation == 'proof_source':
        manifest = json.loads(path.read_bytes())
        proof = manifest['functions'][0]['proof']
        proof['published_us_pin'] = 'd' * 40
        raw = (json.dumps(manifest) + '\n').encode()
        path.write_bytes(raw)
        spec['sha256'] = regional_lib.sha(raw)
        ledger['functions'][0]['counterpart_proof']['sha256'] = regional_lib.sha(
            (json.dumps(proof, sort_keys=True, separators=(',', ':')) + '\n').encode())
    else:
        spec['path'] = 'regional/proofs/SLPS_022.16_MAIN/../round2-000.json'
    with pytest.raises(ValueError, match='Regional proof manifest'):
        regional_lib.proof_manifests(version, ledger)


def test_large_regional_reports_keep_entire_payload_under_unchanged_source_cap():
    from check_repo import size_limit
    limit = size_limit('regional/progress/SLPS_022.16_MAIN/report.json')
    report = dict(units=[dict(name=f'row_{i}', values=list(range(8))) for i in range(limit // 80)])
    raw = (json.dumps(report, indent=3) + '\n').encode()
    assert len(raw) > limit
    encoded = report_regional.report_bytes(raw, 'SLPS_022.16_MAIN')
    assert len(encoded) <= limit and json.loads(encoded) == report
    assert encoded.endswith(b'\n')


def test_oversized_regional_payload_cannot_bypass_source_cap():
    from check_repo import size_limit
    raw = json.dumps(dict(value='x' * size_limit('regional/progress/SLPS_022.16_MAIN/report.json'))).encode()
    with pytest.raises(ValueError, match='unchanged source-only size limit'):
        report_regional.report_bytes(raw, 'SLPS_022.16_MAIN')


def test_regional_report_compacts_whole_percentages_only_when_needed(monkeypatch):
    unit = dict(name='100.0', measures=dict(matched_code_percent=100.0, matched_data_percent=37.25),
                sections=[dict(fuzzy_match_percent=88.0, size=100.0)])
    report = dict(units=[unit])
    raw = (json.dumps(report, separators=(',', ':')) + '\n').encode()
    version = 'SCES_019.13_MAIN'
    monkeypatch.setattr(report_regional, 'size_limit', lambda path: len(raw))
    assert report_regional.report_bytes(raw, version) == raw
    assert report_regional.report_bytes(json.dumps(report, indent=2).encode(), version) == raw
    monkeypatch.setattr(report_regional, 'size_limit', lambda path: len(raw) - 4)
    encoded = report_regional.report_bytes(raw, version)
    assert len(encoded) == len(raw) - 4 and encoded.endswith(b'\n')
    assert json.loads(encoded) == report
    decoded = json.loads(encoded)['units'][0]
    assert isinstance(decoded['measures']['matched_code_percent'], int)
    assert isinstance(decoded['sections'][0]['fuzzy_match_percent'], int)
    assert isinstance(decoded['sections'][0]['size'], float)
    assert report_regional.report_bytes(encoded, version) == encoded
    monkeypatch.setattr(report_regional, 'size_limit', lambda path: len(encoded) - 1)
    with pytest.raises(ValueError, match='unchanged source-only size limit'):
        report_regional.report_bytes(raw, version)


def test_regional_shared_restore_requires_both_call_paths_and_delay(monkeypatch, tmp_path):
    import struct
    import audit_forced_matches
    from match_regional import check_original_asm
    monkeypatch.setattr(audit_forced_matches, 'RETAIL_EXE', tmp_path / 'no-disc')
    name, base = 'MovementGobjMoveCAS', 0x80010000
    row = dict(name=name, us_address='0x8004B7C4', address=hex(base), size=184,
               original_inline_asm='scratchpad_stack_switch', forced_match=['load_delay_asm'],
               load_delay_sites=[hex(base + 164)],
               original_inline_asm_ranges=[[hex(base + a), hex(base + b)]
                                           for a, b in [(80, 96), (132, 148), (156, 164)]])
    body = matching.source_bodies()[name][1]
    code = bytearray(row['size'])
    for start in (80, 132):
        struct.pack_into('<5I', code, start, 0x3c011f80, 0xac3d0000, 0x3c1d1f80, 0x37bd03e0, 3 << 26)
        struct.pack_into('<I', code, start - 8, (5 << 26) | 9)
    struct.pack_into('<I', code, 104, (2 << 26) | ((base + 156) >> 2 & 0x3ffffff))
    struct.pack_into('<2I', code, 156, 0x3c1d1f80, 0x8fbd0000)
    check_original_asm(row, body, code)
    for offset in (72, 80, 100, 104, 108, 124, 132, 152, 156, 164):
        bad = bytearray(code)
        bad[offset] ^= 1
        with pytest.raises(ValueError):
            check_original_asm(row, body, bad)
    with pytest.raises(ValueError):
        check_original_asm(dict(row, load_delay_sites=[hex(base + 168)]), body, code)


def test_regional_debug_assert_uses_registered_ranges_and_linked_tests(monkeypatch, tmp_path):
    import struct
    import audit_forced_matches
    from match_regional import check_original_asm
    monkeypatch.setattr(audit_forced_matches, 'RETAIL_EXE', tmp_path / 'no-disc')
    name, base = 'EGSDebugAssert', 0x80010000
    row = dict(name=name, us_address='0x800DDC34', address=hex(base), size=240,
               original_inline_asm='debug_assert_asm', forced_match=['asm_barrier'],
               original_inline_asm_ranges=[[hex(base + a), hex(base + b)]
                                           for a, b in [(40, 48), (140, 152)]])
    body = matching.source_bodies()[name][1]
    code = bytearray(row['size'])
    for start in (40, 144):
        struct.pack_into('<I', code, start, 0x07a10002)
    struct.pack_into('<I', code, 140, 0x200d)
    check_original_asm(row, body, code)
    for offset in (42, 44, 140, 146, 148):
        bad = bytearray(code)
        bad[offset] ^= 1
        with pytest.raises(ValueError):
            check_original_asm(row, body, bad)
    with pytest.raises(ValueError):
        check_original_asm({k: v for k, v in row.items() if not k.startswith('original_inline_asm')}, body, code)
    row['original_inline_asm_ranges'][0] = [hex(base + 44), hex(base + 52)]
    with pytest.raises(ValueError):
        check_original_asm(row, body, code)


def test_regional_assembly_names_native_data_operands_by_their_us_view():
    from match_regional import regional_asm_source
    hmd = regional_asm_source('EGSDisplaySortHMD', 'src/asm/egs_display_sort_hmd.s')
    assert '%hi(SfWord_8011652C)' in hmd and 'D_8011652C' not in hmd
    assert '%lo(SfHalf_8011644E)' in hmd  # D_8011644C+2 is the US half-word view
    call = regional_asm_source('EGSDeviceProtectedCall', 'src/asm/egs_device_protected_call.s')
    assert '%hi(D_801165AC)' in call  # no US data view holds 0x801165AC
    path = 'src/asm/iegs_display_800d39d8.s'
    assert regional_asm_source('iegsDisplay_800D39D8', path) == (ROOT / path).read_text()