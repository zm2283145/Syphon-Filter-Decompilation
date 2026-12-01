"""Synthetic tests: no game inputs, tools, network or scans."""
import importlib.util
import json
from pathlib import Path
import struct
import pytest

TOOL = Path(__file__).with_name("scan_regional_matching.py")
if not TOOL.is_file():
    TOOL = Path(__file__).resolve().parents[1] / "tools" / "scan_regional_matching.py"
spec = importlib.util.spec_from_file_location("regional_scanner_test_subject", TOOL)
scanner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(scanner)

@pytest.mark.parametrize("value", [[], {}, [{"slug": "../x"}], [{"slug": 3}], [{"slug": "ok", "executable": "x", "exe_sha256": 9}]])
def test_registry_rejects_invalid(tmp_path, value):
    p = tmp_path / "inputs.json"
    p.write_text(json.dumps(value))
    with pytest.raises(ValueError):
        scanner.read_registry(p)

def test_registry_duplicate_and_valid(tmp_path):
    row = dict(slug="pal-e", executable="analysis/input", exe_sha256="a"*64)
    p = tmp_path / "inputs.json"
    p.write_text(json.dumps({"regions": [row]}))
    assert scanner.read_registry(p) == {"pal-e": row}
    p.write_text(json.dumps([row, row]))
    with pytest.raises(ValueError, match="Duplicate"):
        scanner.read_registry(p)

@pytest.mark.parametrize("out", ["config/output", "local", "local/../../escape"])
def test_output_confined(tmp_path, out):
    with pytest.raises(ValueError):
        scanner.confined_output(tmp_path, Path(out))
    assert scanner.confined_output(tmp_path, Path("local/probes/run")) == tmp_path / "local/probes/run"

def test_block_bounds_fail_closed():
    image = {"load": 0x80000000, "data": b"12345678"}
    assert scanner.block(image, 0x80000002, 4) == b"3456"
    for address, size in [(0x7fffffff, 1), (0x80000000, -1), (0x80000007, 2)]:
        with pytest.raises(ValueError):
            scanner.block(image, address, size)

def test_candidate_normalization_is_separate_from_raw_and_entry():
    # Authored MIPS JAL + JR RA + NOP, with a relocated callee.
    words = lambda target: struct.pack("<3I", 0x0c000000 | ((target >> 2) & 0x3ffffff), 0x03e00008, 0)
    source = dict(load=0x80010000, gp=0x80100000, data=words(0x80012340))
    target = dict(load=0x80020000, gp=0x80110000, data=words(0x80022340))
    rows = scanner.candidates(source, target, scanner.coarse(target["data"]), source["load"], 12, target["load"], target["load"]+12)
    assert len(rows) == 1
    assert rows[0]["normalized_equal"] is True
    assert rows[0]["raw_identical"] is False
    assert rows[0]["entry_evidence_status"] == "window_candidate_not_proven_entry"
    assert rows[0]["reference_pairs"][0]["source_address"] == "0x80012340"
    assert rows[0]["reference_pairs"][0]["target_address"] == "0x80022340"
    assert scanner.candidates(source, target, scanner.coarse(target["data"]), source["load"], 12, target["load"]+4, target["load"]+12) == []

def test_aligned_occurrences_only():
    assert scanner.finds(b"xabcabcabc", b"abc") == [4]

def test_save_contains_metadata_only(tmp_path, monkeypatch):
    monkeypatch.setattr(scanner, "OUTPUT", tmp_path)
    scanner.save("result.json", {"matching_credit": 0, "candidate_sha256": "a"*64})
    assert json.loads((tmp_path/"result.json").read_text())["matching_credit"] == 0
    assert not (tmp_path/"result.json.tmp").exists()
