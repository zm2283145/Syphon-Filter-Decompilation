# Japan (SLPS_022.16_MAIN) handoff, 2026-12-22

Successor to [the 2026-12-21 handoff](JAPAN_HANDOFF_2026-12-21.md). Figures are
for this release alone; do not add them to other releases. Matched code,
matched data and linked bytes are three separate measures.

## Status

| Measure | Functions | Bytes |
| --- | ---: | ---: |
| Main program, matched code | 2,356 / 2,356 | 818,036 / 818,036 (100%) |
| of which C | 1,741 | 658,304 |
| of which hand-written assembly | 64 | 34,000 |
| of which PsyQ SDK | 551 | 125,732 |
| Overlays, matched C | 524 / 524 | 192,092 / 192,092 (100%) |
| Main program, linked | 1,033 | 233,508 |

* 132 bytes of data and padding inside `.text` are left out of the code total,
  as in US and PAL. Against the old total the main program is at 99.98%.
* No Japanese data is credited as matched. The link holds 30,670 initialized
  bytes that equal the original (`link/jp.json`).
* 74 main routines (144,052 bytes) carry forced-match labels.
* **Overlay figures are game C only.** The MOVIE bank also holds PsyQ library
  code (12,288 bytes in PAL). For Japan it is neither credited nor in the total,
  so the bank as a whole is not complete.

## What is left

1. **Data:** main program first, then the overlays, with the PAL tools
   (`regional/data`). Text and tables are matched from source, never copied.
2. **MOVIE library code:** `movie_sdk.py` stops on Japan because `LIBMCRD` is not
   the 4.3 module that US and PAL link. Find the SDK version it comes from. It
   probably explains why Japan links `strncpy` and lacks `format`. By the owner
   rule this code must then be added to Japan's total.
3. **Linking:** widen `regional/joint_japan`. The largest blockers are
   startup-cleared arrays, SDK routines with relocations and initializers that
   hold pointers. After any Japanese ledger change, rebuild the ledger and run
   `link/jp_evidence.py --generate --sdk-dir PATH`.

## Notes

* `format` (LIBAPI `A65`) is the only US library row that Japan does not contain.
  `strncpy` (LIBC `C26`) is the only library module that Japan links and US and
  PAL do not.
* A change to `regional/versions.json` needs
  `python regional/overlays/track.py --generate` before the reports.
* `tests/test_regional_overlays.py` needs the other regional tests to run first,
  because they set its import path.
* The ledger file is close to the 1 MiB source limit (1,024,743 bytes).

Scripts and drafts: `local/japan-drafts/` (git-ignored). WSL: `~/sf1-claude-japan`.
`local/jp/gate.sh TAR` runs the full gate on a `git archive` of a commit.