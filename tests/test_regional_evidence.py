import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from compact_regional_evidence import LEDGER_PATH, encode_evidence, load_evidence
from check_repo import validate


def test_complete_ledger_survives_legacy_and_compact_storage(tmp_path):
    path = ROOT / LEDGER_PATH
    evidence = load_evidence(path)
    compact = encode_evidence(evidence)
    assert path.read_bytes() == compact
    expanded = json.dumps(evidence, indent=2).encode()
    assert validate(LEDGER_PATH, expanded).startswith('unexpectedly large source file (limit: 1 MiB')
    assert validate(LEDGER_PATH, compact) is None
    for content in [expanded, compact]:
        legacy = tmp_path / 'evidence.json'
        legacy.write_bytes(content)
        loaded = load_evidence(legacy)
        assert loaded == evidence
        assert encode_evidence(loaded) == compact


@pytest.mark.parametrize('content', [
    '{"versions":[],"versions":[{"proof":"lost"}]}',
    '{"versions":[{"proof":{"target_sha256":"first","target_sha256":"second"}}]}',
])
def test_duplicate_evidence_fields_cannot_be_silently_discarded(tmp_path, content):
    path = tmp_path / 'evidence.json'
    path.write_text(content)
    with pytest.raises(ValueError, match='Duplicate regional evidence key'):
        load_evidence(path)


def test_compaction_preserves_the_exact_source_only_byte_limit():
    evidence = {'proof': '\u00e9'}
    overhead = len(encode_evidence(evidence))
    evidence['proof'] += 'x' * (1024 * 1024 - overhead)
    assert len(encode_evidence(evidence)) == 1024 * 1024
    evidence['proof'] += 'x'
    with pytest.raises(ValueError, match='limit: 1 MiB'):
        encode_evidence(evidence)
