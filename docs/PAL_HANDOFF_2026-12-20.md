# PAL handoff (2026-12-20)

Where the five PAL MAIN ledgers stand after rounds 74-81, and what is
left. Counting rules are those in [regional versions](REGIONAL_VERSIONS.md):
C, hand-written assembly and SDK are separate categories, and the US builds
stay at 100%.

## Totals per release

| Release | Functions | Bytes | C | Hand-written assembly | SDK |
|---|---|---|---|---|---|
| Italian `SCES_019.13_MAIN` | 2,264 / 2,406 | 770,716 / 818,624 (94.15%) | 1,726 / 642,520 | 64 / 34,000 | 474 / 94,196 |
| English `SCES_019.10_MAIN` | 2,207 / 2,390 | 743,176 / 819,316 (90.71%) | 1,669 / 614,980 | 64 / 34,000 | 474 / 94,196 |
| French `SCES_019.11_MAIN` | 2,209 / 2,389 | 744,464 / 817,600 (91.05%) | 1,671 / 616,268 | 64 / 34,000 | 474 / 94,196 |
| German `SCES_019.12_MAIN` | 2,194 / 2,389 | 736,196 / 817,572 (90.05%) | 1,669 / 613,984 | 64 / 34,000 | 461 / 88,212 |
| Spanish `SCES_019.14_MAIN` | 2,209 / 2,390 | 745,756 / 818,624 (91.10%) | 1,671 / 617,560 | 64 / 34,000 | 474 / 94,196 |
Round80 (assembly) and round81 (`ServiceCallbacks`) are described in
[regional versions](REGIONAL_VERSIONS.md). Each proof is
`regional/proofs/<version>/roundNN-000.json`.

## Hand-written assembly (%hi/%lo work)

The US `src/asm` sources keep their hard-coded addresses. The native link
already relocates their data operands (`symbolic_source` in
`tools/native_link.py`). Regional builds now reuse that step through
`regional_asm_source` in `regional/tools/match_regional.py`, which also
renames `D_XXXXXXXX` operands to the US data view holding that address.
The only source change is a German `.ifdef` in `egs_display_sort_hmd.s`.
All 19 routines that were uncredited are now credited in every PAL release
(Italian already had three). Repeated bodies are chosen by a paired
neighbour or caller, and each proof lists every copy.

## Remaining PAL C routines

Not credited in any PAL release; drafts are kept under `local/` (not in git).

* `iTextAddStringCommon` (US 1,816; PAL 1,944, English 2,076). A word-wrap
  rewrite with more locals. First difference at +0x0: the frame grows from
  96 to 120 bytes, and `sprites`, `startX` and `lines` move to the stack.
* `EGSDisplaySort` (US 3,804; PAL 3,964). Several inserted blocks,
  including stores at offsets 60 and 4. Not attempted.
* `JoystickUpdateLook` (US 5,756; PAL 5,932). A 53-instruction block near
  +0x760 and a call to 0x800ECDF4. Not attempted.
* Drafts that stopped at one difference: `PickupObjectTake` (entry
  scheduling of two stores), `iTextGetWindowOffsets` (`lb` where retail
  uses `lbu` with a shift pair), `InterfaceModeInfraredAnimate` (Italian;
  retail reloads 0x2AAAAAAB where ours reuses it).

## Overlays

`regional/overlays/tracking.json` already lists all 18 overlay files for
Japan and each PAL release; every file differs from US. PAL overlay files
total about 307-309 KB per release (Italian 308,488 bytes). Only a few
routines are scoped: INIT (3; Italian 4), MOVIE (6) and the Italian
`ChopperTargeting` in CHOPPER, 1,576 bytes per release (Italian 2,976).
The US overlay ledgers (`config/overlay_matching/<version>/`) hold 522
functions (191,372 bytes) in 17 banks. PAL overlay matching would need, per
bank: an authenticated load address, entry evidence from MAIN callers, a
`regional/overlay_matching/<version>/<BANK>.json` unit like `CHOPPER.json`,
and report support. Existing tools: `tools/overlay_matching.py`,
`tools/overlay_inventory.py`, `regional/overlays/track.py` and the
`prove_*.py` scripts. Not started.

## On hold

* PAL-only LIBGPU modules `GetClut` and `SetSprt`: no SDK rows yet. They
  are bound by name only where a credited routine calls them.
* Japan SDK rows (kept locally).