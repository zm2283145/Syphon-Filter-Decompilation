# PAL handoff (2026-12-21)

Follows [the 2026-12-20 handoff](PAL_HANDOFF_2026-12-20.md). Counting rules
are those in [regional versions](REGIONAL_VERSIONS.md): C, hand-written
assembly and SDK are separate MAIN categories, overlays are counted apart
from MAIN, matched and linked are separate measures, and the US builds stay
at 100%. Figures are per release; do not add them up.

## MAIN totals per release

| Release | Functions | Bytes | C | Hand-written assembly | SDK |
|---|---|---|---|---|---|
| Italian `SCES_019.13_MAIN` | 2,267 / 2,406 | 774,272 / 818,624 (94.58%) | 1,729 / 646,076 | 64 / 34,000 | 474 / 94,196 |
| English `SCES_019.10_MAIN` | 2,208 / 2,390 | 744,680 / 819,316 (90.89%) | 1,670 / 616,484 | 64 / 34,000 | 474 / 94,196 |
| French `SCES_019.11_MAIN` | 2,211 / 2,389 | 746,080 / 817,600 (91.25%) | 1,673 / 617,884 | 64 / 34,000 | 474 / 94,196 |
| German `SCES_019.12_MAIN` | 2,196 / 2,389 | 737,812 / 817,572 (90.24%) | 1,671 / 615,600 | 64 / 34,000 | 461 / 88,212 |
| Spanish `SCES_019.14_MAIN` | 2,211 / 2,390 | 747,372 / 818,624 (91.30%) | 1,673 / 619,176 | 64 / 34,000 | 474 / 94,196 |

Round 82 (`regional/proofs/<version>/round82-000.json`) added three PAL C
variants:

* `PickupObjectTake`, all five releases (1,504 bytes): the two message
  pointers start at zero in their declarations and the player health is read
  through a record type, which lets the health load be scheduled ahead of
  the stores as in retail.
* `iTextGetWindowOffsets`, Italian, French, German and Spanish (112 bytes):
  the US body with the line height fixed at 8. The `lbu` plus shift pair comes
  from the 16-bit subtraction. English keeps the US routine.
* `InterfaceModeInfraredAnimate`, Italian only (1,940 bytes): the cursor
  height clamp is a plain conditional expression. The other releases have no
  paired address yet.

Linked (`link/pal.json`): Italian 856 units, 191,388 code bytes; the others
gain `iTextGetWindowOffsets` (French, German, Spanish 769 / 168,376; English
771 / 169,444).

## Overlays (staged, not published)

Staged in this round: `regional/overlays/prove_banks.py` moves the verified
US overlay C to each PAL release, bank by bank, and writes
`regional/overlays/banks/<version>/<BANK>.json`.
`regional/overlays/reporting.py` adds these rows to the regional report
scope and rebuilds every native and guest variant for each report.

* Load address: the PAL value of the symbol that the credited MAIN routine
  passes to `SysLoadOverlay`. The level banks use
  `SfStateOverlayBase_80146630` from `SfSysStateApply`. INIT uses
  `sf_upstream_heap_boundary` and MENU/MOVIE use `SfOverlayLoadBase`, both
  from `SysLoadOverlay`. Each routine is recompiled and compared before its
  relocation is read. Values: Italian 0x801472d8 / 0x8014cd70 / 0x8013e2d8,
  English 0x801471b8 / 0x8014cc28 / 0x8013e1b8, French 0x80146d10 /
  0x8014c7a8 / 0x8013dd10, German 0x80146df8 / 0x8014c8d8 / 0x8013ddf8,
  Spanish 0x80147330 / 0x8014cdc8 / 0x8013e330. The Italian values match
  the earlier CHOPPER and LOS evidence.
* Location: the US object is masked only at its relocations and must have
  one copy in the PAL file. A repeated body is accepted only when exactly
  one copy lies between its found US-order neighbours.
* Checks: the routine's own `j` targets must equal its PAL address. Same-bank
  calls must agree with the load address. Jump tables are bound from their
  section relocation, and the compiled table must equal the original.
* Credit: native and guest C both compile to the PAL bytes. Credit covers
  code only: no overlay data, whole bank or link credit. Rows already
  credited by the INIT, MOVIE, CHOPPER or LOS proofs are skipped.

| Release | Transferred rows | Earlier rows | Overlay code matched |
|---|---|---|---|
| Italian | 357 / 141,040 | 11 / 2,976 | 368 / 144,016 |
| English | 361 / 143,116 | 9 / 1,576 | 370 / 144,692 |
| French | 359 / 142,440 | 9 / 1,576 | 368 / 144,016 |
| German | 359 / 142,440 | 9 / 1,576 | 368 / 144,016 |
| Spanish | 359 / 142,440 | 9 / 1,576 | 368 / 144,016 |

The US overlay ledgers hold 522 functions (191,372 bytes). What is left in
Italian, by bank (functions / bytes not transferred): MENU 37 / 15,656,
TITLE 27 / 7,780, INIT 13 / 7,572, SUBWAY 7 / 3,116, CAVE 18 / 2,580,
BASEEXT 17 / 2,312, MUSEUM 11 / 2,204, LEVSPEC 5 / 1,836, SUBWAY2 1 / 1,240,
MUSEUM2 1 / 1,144, PARK 8 / 992, WHOUSE 2 / 600, SUBWAY3 4 / 204,
CATACOMB 2 / 104, MOVIE 1 / 16; CHOPPER and PARK2 are complete. Most of these
have no masked copy, which means the PAL code differs (text and message
handling, as in MAIN), so they need PAL C variants. A few are tiny bodies
with several copies.

## Remaining PAL MAIN C

* `iTextAddStringCommon` (Italian 1,944 bytes): a full PAL body is in
  `local/round74-drafts/text.c.iTextAddStringCommon-pal-body-draft.c` (not in
  git). Its features: a soft hyphen `\`, `-` ends a word, a hyphen glyph read
  from three gp bytes and a fixed 8-pixel line. It is the right size, with 58
  masked differences of two kinds. Retail keeps the `x` pointer in `t0`,
  where ours uses `a3` (with `wrapped` the other way round). The
  hyphen-glyph block schedules its loads after the stores. See
  `local/round74-drafts/NOTES.md` for what was tried.
* `EGSDisplaySort` (Italian, English and Spanish 3,964 bytes; French and
  German 3,744). Compared with US, PAL drops the two stream-mode
  `EGSDebugAssert` calls near the start. It adds a tail block that sets two
  bytes (60 and 4), copies 8 bytes from one of two tables depending on two
  gp words, and counts down the first byte into a call to 0x800ed5f4
  (likely a pad actuator call). Not attempted in C.
* `JoystickUpdateLook` (5,932 bytes): not attempted.
* On hold: `GetClut` and `SetSprt`.

## Next steps

1. Overlay PAL variants, largest first: MENU and TITLE (text), INIT.
2. `EGSDisplaySort`, then `JoystickUpdateLook`.
3. `iTextAddStringCommon`: the register choice for `x`.
## Paused 2026-12-21

PAL work was paused at the user's request. The state at the pause:

* **Published?** Nothing new is on `main`; the last PAL publish is still
  `e9d41479`. Round 82 (the three C routines above) is committed and pushed on
  `codex/sf1-italian-082806a4` as `e854af79`. It was built twice without cache
  and passed match, report, validate, link, US `--verify`/ByteMatch and
  `us_evidence` in its working copy. The publishing gate on the merged tree had
  not finished.
* **Staged for publishing** in the publishing worktree
  `...\sf1-bytematch-sync\Syphon-Filter-Decompilation`, local branch
  `claude/pal-pub-dec21` (not pushed). It holds `7f5bfa20` (round 82 on top of
  `origin/main` `335b675a`), a local "WIP overlay transfer" commit, and
  uncommitted README, `docs/REGIONAL_VERSIONS.md` and handoff edits.
* **The gate was stopped partway.** For Italian, English and French it
  passed match, two identical report generations, report `--verify` and
  `link/publish.py`. The rebuilt reports and the log are in
  `local/paused-20261221/`. German, Spanish, Rev1 and Japan were not run,
  nor were US `--verify`, ByteMatch, `us_evidence`, `pal_evidence`,
  `check_repo` and the tests.
* **Overlay bank work.** Uncommitted here: `regional/overlays/reporting.py`
  and `regional/tools/regional_lib.py`, also saved as
  `local/paused-20261221/overlay-reporting.patch`. The tool and test are
  `local/paused-20261221/prove_banks.py` and
  `test_regional_overlay_banks.py`, which go to `regional/overlays/` and
  `tests/`. The 85 bank files are in `local/paused-20261221/banks/`, which
  goes to `regional/overlays/banks/`. They were made from the single-file run
  and split by `local/sdk2/split_banks.py`. Re-run
  `python3 regional/overlays/prove_banks.py --write` before publishing.
* **egsdisp.c.** `EGSDisplaySort` (all five PAL) is applied in this
  worktree, not committed, and saved as
  `local/paused-20261221/egsdisp-EGSDisplaySort.patch`. Round 83 passed in
  WSL: built twice without cache, exact, evidence paired callers and
  neighbours. Its outputs are in `local/paused-20261221/round83-approved/`;
  the three string views are set to 8 bytes. Its integration run was
  stopped before the reports were regenerated. The WSL copy
  `~/sf1-claude-dec20-pal` has round 82 plus `egsdisp.c` and partial round-83
  reports. Notes are in `local/round74-drafts/NOTES.md`.
* **First command on resuming** (WSL):
  `bash /mnt/c/Users/ZachMinton/.codex/worktrees/sf1-italian-dec19/Syphon-Filter-Decompilation/local/sdk2/integrate83.sh`.
  It re-runs the round 83 integration from the approved files. Then commit
  round 83 on the branch, rebuild the publishing tree (round 82 + 83 +
  overlays) on a fresh `origin/main`, and run `local/sdk2/gate83.sh` in full.