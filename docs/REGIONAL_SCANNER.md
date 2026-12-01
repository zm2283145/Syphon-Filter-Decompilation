# Regional candidate scanner

`tools/scan_regional_matching.py` compares configured US function windows with hash-checked local PS-X EXEs. It writes research metadata beneath ignored `local/` only. It never changes configuration, source, progress or a ByteMatch report; it runs no compiler, downloader or installer.

```powershell
python -B tools/scan_regional_matching.py --config config/ps1_matching.json --inputs config/regional_scan_inputs.json --out local/regions/candidate-scan
```

The inputs registry is a JSON object with a `regions` list. Each row supplies `slug`, `version_id`, `executable` (repository-relative input path) and `exe_sha256`. An optional `scope_receipt` names an independently reviewed JSON receipt containing `executable_sha256`, `start`, `end_exclusive`, `text_sha256` and `following_data_sha256` (SHA256 of the 64 bytes immediately after the core). Do not distribute EXEs, maps or extracted data. For Japan use the reviewed `config/versions/ntsc-j_boundary.json` receipt; the baseline SDK tail is followed by additional Japanese code and cannot alone delimit that image.

The scanner verifies the baseline whole-EXE, core and every configured function hash before creating outputs. It checks regional EXE hashes and independently normalizes each complete candidate window after a broad location filter. It records raw equality separately, all ambiguous candidates, reference pairs and zero matching credit. A raw or normalized occurrence does not prove a canonical function entry, original name, source-file ownership, equivalent behavior or compiler matching. Tiny epilogues and duplicate leaf bodies require independent caller/materializer and boundary evidence. An identical whole EXE can retain the existing address binding explicitly.

Startup scope evidence follows reachable instructions, records the reachable GP initializer and compares the full 168-byte known startup. Conservative core-end evidence combines the complete 112-byte baseline SDK tail, its return/delay/padding and the following pointer-table structure. These conventions are specific to the current game baseline, not a generic executable section parser. A supplied scope receipt is fingerprint checked, never semantically approved by this tool. Outputs retain these limits. Rodata correspondence and ABI/behavior verification remain separate; no normalized window awards byte credit.

The initial seven-input run reproduced132 unique Japanese and131–132 unique PAL normalized windows from 166 configured functions; 27 short/duplicate windows per distinct region remained ambiguous. The new US v1.1 archive has the identical whole-EXE hash and retains 166 bindings. Independently reviewed references and subsequent raw compiler probes selected 143 functions per J/PAL region elsewhere; this scanner does not itself certify those entries or grant their progress. The broader 1970-entry transfer remains deferred. Provisional regional JAL/context inventories are separate from confirmed complete function counts.

Ordinary tests use authored instruction fixtures and temporary metadata only:

```powershell
python -B -m pytest -q tests/test_scan_regional_matching.py
```
