# Japan (SLPS_022.16_MAIN) handoff, 2026-12-21

Successor to [the 2026-12-20 handoff](JAPAN_HANDOFF_2026-12-20.md). All
figures are for `SLPS_022.16_MAIN` alone; they are shared with other
versions and must not be summed with them. Round details:
`docs/REGIONAL_VERSIONS.md`, sections "Japan rounds 24-25" onwards.

## Totals (main core, 818,168 code bytes)

| Category | 2026-12-20 (round 25) | Now (round 30) |
| --- | ---: | ---: |
| Authored C (matched) | 1,634 / 590,640 B | 1,743 / 651,824 B |
| Hand-written assembly (US classification) | 44 / 15,596 B | 64 / 34,000 B |
| PsyQ SDK rows | 473 / 94,180 B | 473 / 94,180 B |
| **Matched total** | **2,151 / 2,377, 700,416 B (85.61%)** | **2,280 / 2,408, 780,004 B (95.34%)** |

Overlays are unchanged (INIT 444 + MOVIE 1,132 = 1,576 B, nine
functions). Everything above is matched.

**Linked**, measured separately by the first Japanese joint link
(`link/jp.json`): 1,032 functions / 233,500 B, of which C 907 / 214,708 B,
assembly 39 / 12,184 B and SDK 86 / 6,608 B, plus 30,670 initialized bytes.

## Done

* Round 26: nine shared C routines (2,240 B), unchanged source.
* Round 27: sixteen routines (15,372 B) that take existing PAL branches.
* Round 28: ten Japanese C variants and nine shared routines (10,384 B).
* Round 29: three assertion-line routines and eight newly paired (2,328 B).
* Round 30: 20 Japanese-source variants (22,988 B), 34 shared C routines
  (7,872 B) and the 20 remaining hand-written assembly routines (18,404 B).

## Still uncredited

* `NPCLosCheck` (6,552 B): builds exactly. Its overlay call needs a reviewed
  Japanese CHOPPER entry in the overlay registries and
  `regional/versions.json`. That file is shared, so every regional report
  must be regenerated; agree the timing with whoever is working on PAL.
* `StringMissionCompletedMsg` (8 B): no unique window between credited
  neighbours.
* The 104-byte frame routine at `0x800D7C48`: no US counterpart, so the ledger
  has no row format for it (design below).
* SDK ranges, about 31.3 KB (an earlier note said 27 KB). See the next section.

## SDK rows left out

Of the 551 US SDK rows, 473 are credited. The other 78 total 31,552 B:

| Rule | Rows | Bytes |
| --- | ---: | ---: |
| The row spans another inventory entry | 22 | 23,332 |
| It shares a library section with such a row | 50 | 8,008 |
| Already credited as C (`CheckCallback`, `CdStatus`, `GsInitCoordinate2`, `_spu_getInTransfer`, `GetVideoMode`) | 5 | 196 |
| Not present in Japan (`format`) | 1 | 16 |

All 45 inner entries of the first group are called directly from located code,
so they are real internal library routines and the rule is right to refuse one
row for several functions. No Japanese evidence can change that. The bytes
themselves match the library in all 77 located rows. Crediting them means
splitting a library section at those entries, in `tools/sdk_functions.py` and
`regional_lib.py`; the same change would apply to PAL. List every row with
`local/japan-drafts/scripts/sdkleft.py`.

## Design: a row without a US counterpart

The routine at `0x800D7C48` is not Japan-only: its main instruction sequence
occurs exactly once in each PAL executable and never in US. A C draft gives
the same instructions; only the addressing mode of one global is left to the
row's assembler flags. Proposed ledger row, not implemented:

* `us_address` is null and `us_absent` holds the evidence: the direct call from
  an exact ledger row (`EGSDisplayDraw`), the credited neighbours whose gap it
  fills, and a check that its masked body has no window in the US text.
* Compiler and assembler settings are written in the row, since there is no US
  row to inherit from. The source stays behind the regional switch, and the
  name keeps its address suffix to show that it is ours.
* It counts once in that build's C total, never in a US or shared total. Joint
  link checks that compare a US counterpart must skip it.
* Code to change: the two US row lookups in `match_regional.py`,
  `port_regional.py` and `scan_regional_main.py`. This refreshes every regional
  report, so it belongs in the same round as the CHOPPER entry.

## Next steps

1. The CHOPPER overlay entry, then `NPCLosCheck`.
2. The row format above, then `0x800D7C48` here and in PAL.
3. Overlays, reusing the PAL bank tool once it is published.
4. Widen the joint link. Refresh it after any Japanese ledger change:
   rebuild the ledger, then `link/jp_evidence.py --generate --sdk-dir PATH`.

Several routines still open in PAL now have Japanese variants that may help:
`iTextAddStringCommon`, `EGSDisplaySort`, `JoystickUpdateLook`,
`PickupObjectTake` and the `String...` family.

## Working copies

Scripts and saved drafts: `local/japan-drafts/` (git-ignored). WSL
integration copy: `~/sf1-claude-japan`. The scripts in its `local/jp` include
`roundjp.py` (stage a round), `int.sh` (integrate it) and `gate.sh TAR`
(full gate on a `git archive` of the commit). `gate.sh` creates a git index
first, because `check_repo` fails without one.
