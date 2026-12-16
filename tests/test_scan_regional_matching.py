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


def test_missing_main_duplicate_requires_independent_edges():
    import scan_regional_main as main

    row = dict(address="0x1000", size=8)
    hits = [dict(address="0x2000"), dict(address="0x3000")]
    entries = {0x2000: [], 0x2008: [], 0x3000: [], 0x3008: []}
    following = {0x1008: dict(address="0x3008", size=8)}
    previous = {0x1000: dict(address="0x2ff8", size=8)}

    def select(left, right, calls=(), occupied=(), external=None):
        return main.classify(row, hits, calls, left, right, entries, occupied, external)

    assert select({}, {})["status"] == "ambiguous"
    assert select({}, following, external=0x3000)["status"] == "unconfirmed"
    assert select(previous, following)["candidate"] == "0x3000"
    assert select({}, following, [hits[1]])["candidate"] == "0x3000"
    assert select(previous, following, [hits[0]])["status"] == "conflict"
    assert select(previous, following, occupied=[(0x3004, 0x3010)])["status"] == "blocked"
    entries[0x3004] = ["possible_entry"]
    assert select(previous, following)["status"] == "blocked"


def test_missing_main_caller_requires_named_relocation_and_actual_destination(monkeypatch):
    import scan_regional_main as main

    def image(base):
        return dict(load=base, data=struct.pack("<II", 0x0c000000 | ((base + 8) >> 2 & 0x3ffffff), 0))

    us = {"A": dict(address="0x80010000", size=8, target_sha256="a"),
          "B": dict(address="0x80010008", size=8)}
    anchors = {"A": dict(address="0x80020000", size=8, target_sha256="b")}
    for relocation, expected in [(("Alias", 0x80020008), 0), (("B", 0x8002000c), 0), (("B", 0x80020008), 1)]:
        monkeypatch.setattr(main, "caller_relocations", lambda *args: ({0: relocation}, "obj", "elf"))
        result = main.caller_index(image(0x80010000), image(0x80020000), us, anchors, {"B"}, Path("."))
        assert len(result["B"]) == expected


def test_missing_main_uses_certified_c_only_and_checks_profile():
    import scan_regional_main as main

    source = dict(load=0x1000, data=b"abcdefgh")
    row = dict(address="0x1000", size=4, name="A", target_sha256=scanner.sha(b"abcd"))
    asm = dict(address="0x1004", size=4, name="B", target_sha256=scanner.sha(b"efgh"), asm_source="b.s")
    config = dict(text_start="0x1000", text_end_exclusive="0x1008", version="us", compiler="cc",
                  functions=[row, asm])
    receipt = dict(name="A", exact=True, source_path="src/main/a.c", compiler="cc", compiler_extra_flags=[],
                   assembler_flags=[], address="0x1000", target_size=4, compiled_size=4,
                   compiled_sha256=row["target_sha256"])
    build = dict(version="us", functions=[receipt, dict(receipt, name="B")])
    assert list(main.certified(config, source, build)) == ["A"]
    receipt["assembler_flags"] = ["-G8"]
    with pytest.raises(ValueError, match="receipt mismatch"):
        main.certified(config, source, build)


def test_missing_main_never_infers_subfields_or_accepts_wrong_targets():
    import scan_regional_main as main

    pairs = [dict(source_address=hex(a), target_address=hex(b), kind=k) for a, b, k in
             [(0x1004, 0x2008, "jump"), (0x3004, 0x4004, "gp"), (0x3000, 0x4004, "absolute")]]
    main.annotate(pairs, {0x3000: [("global_symbols", "G")]}, {"G": ("global_symbols", 0x4000)},
                  dict(address="0x1000", size=12), 0x2000, [dict(name="G", address="0x3000", size=8)], {})
    assert [p["binding"] for p in pairs] == ["conflict", "unresolved", "conflict"]
    assert pairs[1]["possible_subfields"] == [dict(name="G", offset=4)]


def test_main_agreeing_aliases_and_reviewed_subfield_extents():
    import scan_regional_main as main

    aliases = {0x3000: [("global_symbols", "A"), ("global_symbols", "B")]}
    bindings = {n: ("global_symbols", 0x4000) for n in ("A", "B")}
    source = [dict(name="A", address="0x3000", size=12)]
    target = {"A": dict(address="0x4000", size=8)}

    def check():
        pairs = [dict(source_address=hex(0x3000 + i), target_address=hex(0x4000 + i), kind="gp")
                 for i in (0, 4, 8)]
        main.annotate(pairs, aliases, bindings, {}, 0, source, target)
        return pairs

    pairs = check()
    assert [p["binding"] for p in pairs] == ["consistent", "consistent", "unresolved"]
    assert pairs[0]["symbols"] == ["A", "B"]
    assert pairs[1]["offset"] == 4
    bindings["B"] = ("global_symbols", 0x4004)
    assert check()[0]["binding"] == "conflict"
    del bindings["B"]
    assert check()[0]["binding"] == "unresolved"


def test_group_requires_complete_gap_and_noninterchangeable_windows():
    import scan_regional_main as main

    left = dict(address="0x1ff8", size=8)
    right = dict(address="0x2014", size=8)
    entries = {0x2000: [], 0x2010: [], 0x2014: []}
    hits = [dict(address="0x2000"), dict(address="0x2008")]
    rows = [dict(us=dict(name=n, address=hex(0x1000 + i * 8), size=8, target_sha256=n),
                 windows=hits, previous=None if i else left, following=right if i else None,
                 status="ambiguous") for i, n in enumerate(("A", "B"))]
    for hit in hits:
        hit["target_sha256"] = "hash"
    main.bracket_groups(rows, entries)
    assert not any("candidate" in row for row in rows)
    right["address"] = "0x2010"
    main.bracket_groups(rows, entries)
    assert not any("candidate" in row for row in rows)
    hits[1]["target_sha256"] = "different"
    rows[1]["windows"] = hits[1:]
    main.bracket_groups(rows, entries)
    assert [row["candidate"] for row in rows] == ["0x2000", "0x2008"]
    assert rows[0]["group"]["following"] == right
    assert rows[1]["entry_inventory"] is None


@pytest.mark.parametrize("words", [(0x03e00008, 0, 0), (0x03e00008,), (0x08004000, 0)])
def test_window_rejects_trailing_bytes_missing_delay_and_tail(words):
    import scan_regional_main as main

    data = struct.pack("<" + "I" * len(words), *words)
    im = dict(data=data, load=0x80020000, gp=0x80100000)
    result = dict(us=dict(address="0x80020000", size=len(data)), candidate="0x80020000",
                  windows=[dict(address="0x80020000", reference_pairs=[])])
    main.check_window(im, im, result, {}, {}, [], {})
    assert result["status"] == "needs_review"
    assert "incomplete_control" in result["reasons"]
