"""Guard matching scope, byte promotion and fixed-address ELF extraction."""
import copy
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from bytematch import source_digest
from elf32 import function_bytes, read_elf, write_text_elf
from inventory_functions import imported_entries
from matching_config import read_config
from matching import check_report, compiler_flags_for, coverage, function_spans, linker_script, rodata_slots, rodata_status, sha, split_rodata_asm


def test_reviewed_matching_scheduler_flag_is_per_function_and_keeps_baseline():
    config = dict(compiler_flags=['-quiet','-O2','-G8','-mips1'])
    assert compiler_flags_for(config,{}) == config['compiler_flags']
    assert compiler_flags_for(config,dict(compiler_extra_flags=['-fno-schedule-insns'])) == [*config['compiler_flags'],'-fno-schedule-insns']
    assert config['compiler_flags'] == ['-quiet','-O2','-G8','-mips1']


def test_reviewed_small_data_threshold_flag_overrides_baseline_g8():
    # -G16 makes cc1 treat 9..16-byte views as small (macro access) while GNU as keeps -G8.
    config = dict(compiler_flags=['-quiet','-O2','-G8','-mips1'])
    assert compiler_flags_for(config,dict(compiler_extra_flags=['-G16'])) == [*config['compiler_flags'],'-G16']
    assert compiler_flags_for(config,dict(compiler_extra_flags=['-G8'])) == [*config['compiler_flags'],'-G8']


@pytest.mark.parametrize('extra',[
    ['-fno-schedule-insns','-fno-schedule-insns'],
    ['-fno-schedule-insns2'], ['-O0'], ['-DSF_FAKE_TARGET'], ['-fno-schedule-insns',None],
    '-fno-schedule-insns', None,
])
def test_unreviewed_or_ambiguous_matching_compiler_flags_still_fail_closed(extra):
    with pytest.raises(ValueError,match='Unsupported matching compiler flag'):
        compiler_flags_for(dict(compiler_flags=['-O2']),dict(compiler_extra_flags=extra))


def test_linked_elf_preserves_non_16_byte_aligned_function_start(tmp_path):
    # Authored fixture data; no game instructions or binary fixtures.
    code = b'authored test!!!\0'
    path = tmp_path / 'fixture.elf'
    write_text_elf(path, code, 0x8001000c, 'Fixture')
    elf = read_elf(path)
    assert next(s for s in elf['symbols'] if s['name'] == 'Fixture')['value'] == 0x8001000c
    assert function_bytes(path, 'Fixture') == code
    with pytest.raises(ValueError, match='one ELF function'):
        function_bytes(path, 'Absent')


def test_linker_rejects_conflicting_callees_and_keeps_own_entry_section():
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')],
                  external_functions=[dict(name='Callee', address='0x80010200')])
    script = linker_script(config, 0x80010100)
    assert 'PROVIDE(Caller' not in script
    assert 'PROVIDE(Callee = 0x80010200)' in script
    config['external_functions'].append(dict(name='Callee', address='0x80010300'))
    with pytest.raises(ValueError, match='Conflicting'):
        linker_script(config, 0x80010100)


def test_global_bindings_cannot_replace_functions_or_leave_ps1_ram():
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')], global_pointer='0x80100000',
                  global_symbols=[dict(name='gFixture', address='0x80100034', size=4)])
    script = linker_script(config, 0x80010100)
    assert 'PROVIDE(gFixture = 0x80100034)' in script
    assert '_gp = 0x80100000' in script
    config['global_symbols'][0]['name'] = 'Caller'
    with pytest.raises(ValueError, match='Conflicting'):
        linker_script(config, 0x80010100)
    config['global_symbols'][0]['name'] = 'gFixture'
    config['global_symbols'][0]['address'] = '0x80200000'
    with pytest.raises(ValueError, match='outside PS1 RAM'):
        linker_script(config, 0x80010100)


def test_linker_sizes_are_function_local_and_derived_from_ram_labels():
    size = dict(name='_tcache_size', start='Base', end='Next')
    fn = dict(name='Caller', address='0x80010100', linker_sizes=[size])
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[fn, dict(name='Other', address='0x80010200')],
                  global_symbols=[dict(name='Base', address='0x8013D630', size=4),
                                  dict(name='Next', address='0x80146630', size=4)])
    assert 'PROVIDE(_tcache_size = Next - Base);' in linker_script(config, 0x80010100)
    assert '_tcache_size' not in linker_script(config, 0x80010200)
    for bad in [dict(name='Caller'), dict(name='Base'), dict(name='_gp'), dict(name='!'),
                dict(start='Other'), dict(end='Unknown'), dict(end='Base'),
                dict(start='Next', end='Base'), dict(value=0x9000)]:
        fn['linker_sizes'] = [dict(size, **bad)]
        with pytest.raises(ValueError, match='linker size'):
            linker_script(config, 0x80010100)
    fn['linker_sizes'] = [size, size]
    with pytest.raises(ValueError, match='linker size'):
        linker_script(config, 0x80010100)



def test_overlay_call_binding_is_caller_local_and_needs_declared_jal_sites():
    from matching import check_overlay_call_sites
    config = copy.deepcopy(read_config(ROOT / 'config/ps1_matching.json'))
    caller = dict(name='FixtureCaller', address='0x80020100', size=16, target_sha256='0' * 64,
                  overlay_calls=[dict(name='ChopperTargeting', bank='CHOPPER', call_sites=['0x80020104'])])
    config['functions'] = [caller, dict(name='FixtureOther', address='0x80020200', size=4)]
    config['external_functions'] = []
    assert 'PROVIDE(ChopperTargeting = 0x80149AC0);' in linker_script(config, 0x80020100)
    assert 'ChopperTargeting' not in linker_script(config, 0x80020200)
    jal = (0x0C000000 | (0x80149AC0 >> 2) & 0x03FFFFFF).to_bytes(4, 'little')
    check_overlay_call_sites(config, caller, bytes(4) + jal + bytes(8))
    for code in [bytes(16), bytes(4) + jal + jal + bytes(4), jal + bytes(12)]:
        with pytest.raises(ValueError, match='declared call sites'):
            check_overlay_call_sites(config, caller, code)
    good = caller['overlay_calls'][0]
    for bad, reason in [(dict(bank='MENU'), 'reviewed overlay entry'), (dict(name='NoSuchEntry'), 'reviewed overlay entry'),
                        (dict(call_sites=[]), 'reviewed overlay entry'), (dict(call_sites=['0x80020110']), 'outside the calling'),
                        (dict(call_sites=['0x80020106']), 'outside the calling'), (dict(extra=1), 'Invalid overlay call')]:
        caller['overlay_calls'] = [dict(good, **bad)]
        with pytest.raises(ValueError, match=reason):
            linker_script(config, 0x80020100)
    caller['overlay_calls'] = [good]
    config['external_functions'] = [dict(name='ChopperTargeting', address='0x80020300')]
    with pytest.raises(ValueError, match='conflicts'):
        linker_script(config, 0x80020100)

def test_explicit_narrow_global_views_remain_separate_and_do_not_mutate_config():
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')],
                  global_symbols=[
                      dict(name='gHalf', address='0x80100036', size=2, access_width=2),
                      dict(name='gByte', address='0x80100035', size=1, access_width=1)])
    before = json.dumps(config, sort_keys=True)
    script = linker_script(config, 0x80010100)
    assert 'PROVIDE(gByte = 0x80100035)' in script
    assert 'PROVIDE(gHalf = 0x80100036)' in script
    assert json.dumps(config, sort_keys=True) == before
    config['global_symbols'][0].pop('access_width')
    with pytest.raises(ValueError, match='outside PS1 RAM'):
        linker_script(config, 0x80010100)


def test_narrow_global_access_metadata_survives_explicit_prototype_remapping():
    from probe_matching import prototype_bindings

    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100',
                                  prototype='0x80010120')],
                  global_symbols=[dict(name='gHalf', address='0x80100036',
                                       prototype='0x80101036', size=2, access_width=2)])
    remapped, omitted = prototype_bindings(config, {})
    assert omitted == []
    assert 'PROVIDE(gHalf = 0x80101036)' in linker_script(remapped, 0x80010120)
    assert config['global_symbols'][0]['address'] == '0x80100036'
    config['global_symbols'][0]['prototype_view_size'] = 1
    remapped, _ = prototype_bindings(config, {})
    with pytest.raises(ValueError, match='Invalid original global access width'):
        linker_script(remapped, 0x80010120)


@pytest.mark.parametrize('width', [None, True, 2.0, '2', 0, 3, 8])
def test_global_access_width_requires_an_explicit_supported_integer(width):
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')],
                  global_symbols=[dict(name='gView', address='0x80100034',
                                       size=8, access_width=width)])
    with pytest.raises(ValueError, match='Invalid original global access width'):
        linker_script(config, 0x80010100)


@pytest.mark.parametrize('address,size,width', [
    ('0x80100035', 2, 2), ('0x80100036', 4, 4),
    ('0x7FFFFFFF', 1, 1), ('0x80200000', 2, 2),
    ('0x801FFFFE', 4, 2), ('0x80100034', 0, 1)])
def test_narrow_global_views_still_require_access_alignment_and_ram_bounds(address, size, width):
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')],
                  global_symbols=[dict(name='gView', address=address,
                                       size=size, access_width=width)])
    with pytest.raises(ValueError):
        linker_script(config, 0x80010100)
    config['global_symbols'][0] = dict(
        name='gEnd', address='0x801FFFFE', size=2, access_width=2)
    assert 'PROVIDE(gEnd = 0x801FFFFE)' in linker_script(config, 0x80010100)
    config['global_symbols'][0]['size'] = 1
    with pytest.raises(ValueError, match='Invalid original global access width'):
        linker_script(config, 0x80010100)


@pytest.mark.parametrize('name', ['_gp', 'Caller', 'Dependency', 'invalid-name'])
def test_narrow_global_views_preserve_reserved_names_and_binding_conflicts(name):
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')],
                  external_functions=[dict(name='Dependency', address='0x80010200')],
                  global_symbols=[dict(name=name, address='0x80100036',
                                       size=2, access_width=2)])
    with pytest.raises(ValueError, match='Conflicting or invalid original global binding'):
        linker_script(config, 0x80010100)
    config['global_symbols'] = [
        dict(name='gHalf', address='0x80100036', size=2, access_width=2),
        dict(name='gHalf', address='0x80100038', size=2, access_width=2)]
    with pytest.raises(ValueError, match='Conflicting or invalid original global binding'):
        linker_script(config, 0x80010100)


@pytest.mark.parametrize('area', ['function', 'dependency', 'gp', 'rodata'])
def test_narrow_data_metadata_does_not_relax_other_binding_alignment(area):
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Caller', address='0x80010100')],
                  external_functions=[dict(name='Dependency', address='0x80010200')],
                  global_pointer='0x80100000',
                  global_symbols=[dict(name='gHalf', address='0x80100036',
                                       size=2, access_width=2)])
    if area == 'function':
        config['functions'][0]['address'] = '0x80010102'
    elif area == 'dependency':
        config['external_functions'][0]['address'] = '0x80010202'
    elif area == 'gp':
        config['global_pointer'] = '0x80100002'
    else:
        config['functions'][0]['rodata'] = dict(
            address='0x80008002', size=4, target_sha256='a' * 64)
    with pytest.raises(ValueError):
        linker_script(config, 0x80010100)


def test_absolute_function_symbol_cannot_be_treated_as_rebuilt_code(tmp_path):
    import struct
    path = tmp_path / 'absolute.elf'
    write_text_elf(path, b'authored!', 0x80010000, 'Fixture')
    data = bytearray(path.read_bytes())
    header = struct.unpack_from('<HHIIIIIHHHHHH', data, 16)
    symtab = struct.unpack_from('<10I', data, header[5] + 2 * 40)
    struct.pack_into('<H', data, symtab[4] + 2 * 16 + 14, 0xfff1)
    path.write_bytes(data)
    with pytest.raises(ValueError, match='absolute/undefined'):
        function_bytes(path, 'Fixture')


def test_core_partition_includes_all_unknown_bytes_and_rejects_overlaps():
    config = dict(text_start='0x80010000', text_end_exclusive='0x80010100', text_size=256,
                  functions=[dict(name='Example', address='0x80010010', size=16)])
    slots = coverage(config)
    assert [(s['address'], s['size'], s['recovered']) for s in slots] == [
        (0x80010000, 16, False), (0x80010010, 16, True), (0x80010020, 224, False)]
    config['functions'].append(dict(name='Overlap', address='0x80010018', size=16))
    with pytest.raises(ValueError, match='Overlapping'):
        coverage(config)


def test_multiple_elf_symbols_preserve_unmatched_entry_offsets(tmp_path):
    path = tmp_path / 'entries.elf'
    code = b'first123second45'
    write_text_elf(path, code, 0x8001000c, functions=[('First', 0, 8), ('Second', 8, 8)])
    assert function_bytes(path, 'First') == code[:8]
    assert function_bytes(path, 'Second') == code[8:]
    with pytest.raises(ValueError, match='overlapping'):
        write_text_elf(path, code, 0x8001000c, functions=[('First', 0, 12), ('Second', 8, 8)])


def test_dispatch_loads_and_stack_prologues_share_one_entry():
    config = read_config(ROOT / 'config/ps1_matching.json')
    entries = imported_entries(ROOT, 0x80017D78, 0x80066D74)
    spans = function_spans(config)
    for start, end, name in [
        (0x80017D78, 0x80017DD4, 'LevelAddingObjectiveInstruction'),
        (0x80027C4C, 0x80027D3C, 'PlayerReinit'),
        (0x80034C28, 0x8003545C, 'GameSysJoystick'),
        (0x8003FB0C, 0x8003FC44, 'InterfaceUpdate'),
        (0x80055F5C, 0x8005653C, 'ParticleUpdate'),
        (0x80066B08, 0x80066D74, 'NPCCopKilledWashington'),
    ]:
        assert [a for a in entries if start <= a < end] == [start]
        assert entries[start]['names'] == {name}
        actual = [row for row in spans if start <= row['address'] < end]
        assert [(r['name'], r['address'], r['size']) for r in actual] == [(name, start, end - start)]
    flag = next(g for g in config['global_symbols'] if g['name'] == 'particleBreathFlag')
    assert int(flag['address'], 16) == int(config['global_pointer'], 16) + 0xE34
    assert flag['access_width'] == 2


def test_movie_and_instruction_callback_bindings_are_distinct():
    config = read_config(ROOT / 'config/ps1_matching.json')
    routines = {r['address']: r for r in config['functions']}
    globals_by_name = {r['name']: r for r in config['global_symbols']}
    assert 'prototype' not in routines['0x8001746C']
    assert routines['0x8001747C']['prototype'] == '0x800171C8'
    assert 'prototype' not in globals_by_name['SfLevelObjectiveInstructionsCallback']
    assert globals_by_name['D_80115CC4']['prototype'] == '0x8010F658'


def test_inventory_deduplicates_entries_and_excludes_overlays_and_comments(tmp_path):
    folder = tmp_path / 'src/xport'
    folder.mkdir(parents=True)
    (folder / 'example.c').write_text('''
int sf_Example(void) { FUNCTION_MARKER(0x80010010u, "SCUS_942.40"); return 0; }
int Alias(void) { FUNCTION_MARKER(0x80010010u, "SCUS_942.40"); return 0; }
int Overlay(void) { FUNCTION_MARKER(0x80010020u, "INIT.OVL"); return 0; }
int Comment(void) { /* FUNCTION_MARKER(0x80010030u, "SCUS_942.40"); */ return 0; }
XPORT_LINK_STUB(sub_80010040, 0x80010040u, "SCUS_942.40")
// XPORT_LINK_STUB(sub_80010050, 0x80010050u, "SCUS_942.40")
''')
    entries = imported_entries(tmp_path, 0x80010000, 0x80010100)
    assert set(entries) == {0x80010010, 0x80010040}
    assert entries[0x80010010]['names'] == {'Example', 'Alias'}
    assert entries[0x80010040]['evidence'] == {'source_link_stub'}


def test_new_function_end_preserves_unidentified_code_instead_of_growing_match(tmp_path):
    path = tmp_path / 'entries.json'
    config = dict(version='Fixture', original_executable_sha256='fixture', text_start='0x80010000',
                  text_end_exclusive='0x80010100', function_inventory=str(path),
                  functions=[dict(name='Reconstructed', address='0x80010010', size=16)])
    inventory = {k: config[k] for k in ['version', 'original_executable_sha256', 'text_start', 'text_end_exclusive']}
    inventory['entries'] = [dict(name=name, address=address) for name, address in [
        ('Unmatched', '0x80010000'), ('Reconstructed', '0x80010010'),
        ('unidentified_code_80010020', '0x80010020'), ('Another', '0x80010080')]]
    path.write_text(json.dumps(inventory))
    spans = function_spans(config)
    assert sum(s['size'] for s in spans) == 256
    assert sum(s['size'] for s in spans if s['recovered']) == 16
    inventory['entries'].pop(2)
    path.write_text(json.dumps(inventory))
    with pytest.raises(ValueError, match='boundaries conflict'):
        function_spans(config)


def test_actual_report_cannot_promote_unknown_code_or_drop_denominator():
    directory = ROOT / 'config/progress/SCUS_942.40_MAIN'
    report = json.loads((directory / 'report.json').read_text())
    ledger = json.loads((directory / 'build.json').read_text())
    config = read_config(ROOT / 'config/ps1_matching.json')
    check_report(report, config, ledger)
    reduced = copy.deepcopy(report)
    reduced['measures']['total_code'] = str(int(report['measures']['matched_code']) + 4)
    with pytest.raises(ValueError, match='denominator'):
        check_report(reduced, config, ledger)
    promoted = copy.deepcopy(report)
    promoted['measures']['matched_code'] = str(int(report['measures']['matched_code']) + 4)
    complete = report['measures']['matched_code'] == report['measures']['total_code']
    # With every byte matched, a promotion overruns the denominator before the raw-byte comparison.
    with pytest.raises(ValueError, match='invalid objdiff code totals' if complete else 'raw-byte'):
        check_report(promoted, config, ledger)
    misreported = copy.deepcopy(report)
    misreported['measures']['matched_code'] = str(int(report['measures']['matched_code']) - 4)
    with pytest.raises(ValueError, match='raw-byte'):
        check_report(misreported, config, ledger)
    hidden = copy.deepcopy(report)
    names = [u['name'] for u in hidden['units'] if u['name'].startswith('core/')]
    dropped = next((n for n in names if n.startswith('core/__unrecovered')), names[0])
    hidden['units'] = [u for u in hidden['units'] if u['name'] != dropped]
    with pytest.raises(ValueError, match='coverage'):
        check_report(hidden, config, ledger)
    wrong_census = copy.deepcopy(report)
    wrong_census['measures']['total_functions'] = 12
    with pytest.raises(ValueError, match='counters'):
        check_report(wrong_census, config, ledger)


def test_movie_sdk_credit_needs_the_ledger_and_its_separate_category():
    directory = ROOT / 'config/progress/SCUS_942.40_MAIN'
    report = json.loads((directory / 'report.json').read_text())
    ledger = json.loads((directory / 'build.json').read_text())
    config = read_config(ROOT / 'config/ps1_matching.json')
    with pytest.raises(ValueError, match='MOVIE SDK ledger'):
        check_report(report, config, dict(ledger, movie_sdk=ledger['movie_sdk'][:-1]))
    service = next(u for u in report['units'] if u['name'].endswith('/PsyQ_LIBCARD_C171'))
    service['metadata']['progress_categories'].remove('overlay_sdk')
    with pytest.raises(ValueError, match='completion/category'):
        check_report(report, config, ledger)


def test_build_tool_edits_invalidate_report_but_python_cache_does_not(tmp_path):
    tools = tmp_path / 'tools'
    tools.mkdir()
    script = tools / 'compile.py'
    script.write_text('flags = ["-O2"]\n')
    before = source_digest(tmp_path)
    cache = tools / '__pycache__'
    cache.mkdir()
    (cache / 'compile.pyc').write_bytes(b'local cache')
    assert source_digest(tmp_path) == before
    script.write_text('flags = ["-O0"]\n')
    assert source_digest(tmp_path) != before


def test_generated_rodata_needs_its_own_verified_slot():
    data = b'authored-table!!\0'
    spec = dict(address='0x80008000', size=len(data), target_sha256=sha(data))
    section = dict(name='.rodata', address=0x80008000, size=len(data), data=data, flags=2)
    with pytest.raises(ValueError, match='explicit original slot'):
        rodata_status({}, [section])
    assert rodata_status(dict(rodata=spec), [section])['exact']
    for changed in [dict(section, address=0x80008004), dict(section, size=len(data)+4),
                    dict(section, data=b'x' + data[1:])]:
        assert not rodata_status(dict(rodata=spec), [changed])['exact']
    assert not rodata_status(dict(rodata=spec), [])['exact']
    with pytest.raises(ValueError, match='Unsupported allocated read-only'):
        rodata_status({}, [dict(section, name='.other_constants')])


def test_unowned_alignment_pad_needs_a_reviewed_flag_and_zero_fill():
    table = bytes(range(1, 21))  # five-entry jump table, emitted as 24 bytes
    section = dict(name='.rodata', address=0x80008000, size=24, data=table + bytes(4), flags=2)
    spec = dict(address='0x80008000', size=20, target_sha256=sha(table))
    assert not rodata_status(dict(rodata=spec), [section])['exact']
    flagged = dict(spec, unowned_alignment_pad=dict(bytes=4, reason='gcc pads the 20-byte table to 8'))
    status = rodata_status(dict(rodata=flagged), [section])
    assert status['exact'] and status['compiled_sha256'] == sha(table) and status['unowned_alignment_pad'] == 4
    assert status['target_size'] == 20 and status['compiled_size'] == 24
    for changed in [dict(section, data=table + b'\0\0\0\1'), dict(section, size=20, data=table),
                    dict(section, size=32, data=table + bytes(12)), dict(section, data=b'x' + table[1:] + bytes(4))]:
        assert not rodata_status(dict(rodata=flagged), [changed])['exact']
    for bad in [dict(bytes=4), dict(bytes=8, reason='r'), dict(bytes=0, reason='r'), dict(bytes=3, reason='r'),
                dict(bytes=4, reason=' '), dict(bytes='4', reason='r'), 4]:
        with pytest.raises(ValueError, match='Unowned alignment pad'):
            rodata_status(dict(rodata=dict(spec, unowned_alignment_pad=bad)), [section])


def test_readonly_linker_slot_cannot_replace_scoped_code():
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Switch', address='0x80010100',
                                  rodata=dict(address='0x80008000', size=16, target_sha256='a'*64))])
    script = linker_script(config, 0x80010100)
    assert '.rodata 0x80008000' in script and '*(.rodata.*)' in script
    config['functions'][0]['rodata']['address'] = '0x80010000'
    with pytest.raises(ValueError, match='overlaps scoped code'):
        linker_script(config, 0x80010100)


def test_matching_text_without_matching_generated_table_is_rejected():
    directory = ROOT / 'config/progress/SCUS_942.40_MAIN'
    report = json.loads((directory / 'report.json').read_text())
    ledger = json.loads((directory / 'build.json').read_text())
    config = read_config(ROOT / 'config/ps1_matching.json')
    # Add a required table to a genuinely matching slot without supplying
    # a verified compiler-produced table in the ledger. Text cannot promote it.
    config['functions'][0]['rodata'] = dict(address='0x80008000', size=16, target_sha256='a'*64)
    with pytest.raises(ValueError, match='compiler-generated read-only data'):
        check_report(report, config, ledger)


def _two_slots():
    literals = b'Hung at 0x%8lX\0\0' + bytes(range(32))
    table = bytes(range(64, 84))
    return literals, table, [dict(address='0x80010B14', size=len(literals), target_sha256=sha(literals)),
                             dict(address='0x80010B58', size=len(table), target_sha256=sha(table),
                                  unowned_alignment_pad=dict(bytes=4, reason='five-entry table padded to 8'))]


def test_several_rodata_slots_route_compiler_blocks_in_emission_order():
    _, _, slots = _two_slots()
    asm = '\t.rdata\n\t.align\t2\n$LC0:\n\t.ascii\t"x"\n\t.text\nf:\n\t.rdata\n\t.align\t3\n$L9:\n\t.word\t$L1\n\t.text\n'
    split = split_rodata_asm(asm, slots)
    assert split.count('.section\t.rodata.sfslot0,"a"') == 1 and split.count('.section\t.rodata.sfslot1,"a"') == 1
    assert split.index('sfslot0') < split.index('$LC0') < split.index('sfslot1') < split.index('$L9') and '.rdata' not in split
    with pytest.raises(ValueError, match='emitted 2 read-only blocks'):
        split_rodata_asm(asm, [dict(slots[0], blocks=2), slots[1]])
    with pytest.raises(ValueError, match='more read-only blocks'):
        split_rodata_asm(asm + '\t.rdata\n', slots)
    with pytest.raises(ValueError, match='Unsupported read-only section'):
        split_rodata_asm(asm.replace('\t.rdata\n\t.align\t3', '\t.section\t.rodata\n\t.align\t3'), slots)


def test_several_rodata_slots_are_each_fingerprinted():
    literals, table, slots = _two_slots()
    function = dict(rodata_slots=slots)
    sections = [dict(name='.rodata.slot0', address=0x80010B14, size=len(literals), data=literals, flags=2),
                dict(name='.rodata.slot1', address=0x80010B58, size=24, data=table + bytes(4), flags=2)]
    status = rodata_status(function, sections)
    assert status['exact'] and [s['exact'] for s in status['slots']] == [True, True]
    assert status['slots'][1]['unowned_alignment_pad'] == 4
    assert not rodata_status(function, sections[:1])['exact']
    assert not rodata_status(function, [sections[0], dict(sections[1], address=0x80010B5C)])['exact']
    assert not rodata_status(function, [dict(sections[0], data=b'x' + literals[1:]), sections[1]])['exact']
    with pytest.raises(ValueError, match='declared output sections'):
        rodata_status(function, sections + [dict(sections[0], name='.rodata', address=0x80010C00)])


def test_several_rodata_slots_link_separately_and_are_validated():
    _, _, slots = _two_slots()
    config = dict(text_start='0x80010000', text_end_exclusive='0x80020000',
                  functions=[dict(name='Dispatch', address='0x80014000', rodata_slots=slots)])
    config['text_start'] = '0x80012000'
    script = linker_script(config, 0x80014000)
    assert '.rodata.slot0 0x80010B14' in script and '*(.rodata.sfslot0)' in script
    assert '.rodata.slot1 0x80010B58' in script and '*(.rodata.sfslot1)' in script
    assert rodata_slots(dict(rodata=slots[0])) == [slots[0]] and rodata_slots({}) == []
    for bad in [dict(rodata_slots=slots[:1]), dict(rodata_slots=slots, rodata=slots[0]),
                dict(rodata_slots=list(reversed(slots))), dict(rodata_slots=[slots[0], dict(slots[1], address='0x80010B20')]),
                dict(rodata_slots=[dict(slots[0], blocks=0), slots[1]]), dict(rodata_slots=[dict(slots[0], name='x'), slots[1]])]:
        with pytest.raises(ValueError):
            rodata_slots(bad)


def test_matching_text_needs_every_declared_rodata_slot_verified():
    directory = ROOT / 'config/progress/SCUS_942.40_MAIN'
    report = json.loads((directory / 'report.json').read_text())
    ledger = json.loads((directory / 'build.json').read_text())
    config = read_config(ROOT / 'config/ps1_matching.json')
    _, _, slots = _two_slots()
    row = next(r for r in ledger['functions'] if r['exact'] and not rodata_slots(next(f for f in config['functions'] if f['name'] == r['name'])))
    fn = next(f for f in config['functions'] if f['name'] == row['name'])
    fn['rodata_slots'] = slots
    row['rodata'] = dict(exact=True, slots=[dict(exact=True, compiled_size=slots[0]['size'], compiled_sha256=slots[0]['target_sha256'],
                                                 compiled_address=slots[0]['address'])])
    with pytest.raises(ValueError, match='compiler-generated read-only data'):
        check_report(report, config, ledger)
