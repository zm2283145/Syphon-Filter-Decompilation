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
from matching import check_report, coverage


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


def test_core_partition_includes_all_unknown_bytes_and_rejects_overlaps():
    config = dict(text_start='0x80010000', text_end_exclusive='0x80010100', text_size=256,
                  functions=[dict(name='Example', address='0x80010010', size=16)])
    slots = coverage(config)
    assert [(s['address'], s['size'], s['recovered']) for s in slots] == [
        (0x80010000, 16, False), (0x80010010, 16, True), (0x80010020, 224, False)]
    config['functions'].append(dict(name='Overlap', address='0x80010018', size=16))
    with pytest.raises(ValueError, match='Overlapping'):
        coverage(config)


def test_actual_report_cannot_promote_unknown_code_or_drop_denominator():
    directory = ROOT / 'config/progress/SCUS_942.40_MAIN'
    report = json.loads((directory / 'report.json').read_text())
    ledger = json.loads((directory / 'build.json').read_text())
    config = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    check_report(report, config, ledger)
    reduced = copy.deepcopy(report)
    reduced['measures']['total_code'] = '648'
    with pytest.raises(ValueError, match='denominator'):
        check_report(reduced, config, ledger)
    promoted = copy.deepcopy(report)
    promoted['measures']['matched_code'] = str(int(report['measures']['matched_code']) + 4)
    with pytest.raises(ValueError, match='raw-byte'):
        check_report(promoted, config, ledger)
    hidden = copy.deepcopy(report)
    hidden['units'] = [u for u in hidden['units'] if not u['name'].startswith('core/__unrecovered')]
    with pytest.raises(ValueError, match='coverage'):
        check_report(hidden, config, ledger)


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
