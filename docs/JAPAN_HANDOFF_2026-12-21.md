# Japan (SLPS_022.16_MAIN) handoff, 2026-12-21

Successor to [the 2026-12-20 handoff](JAPAN_HANDOFF_2026-12-20.md). All
figures are for `SLPS_022.16_MAIN` alone; they are shared with other
versions and must not be summed with them. Round details:
`docs/REGIONAL_VERSIONS.md`, sections "Japan rounds 24-25" onwards.

## Totals (main core, 818,168 code bytes)

| Category | 2026-12-20 (round 25) | Now (round 31) |
| --- | ---: | ---: |
| Authored C (matched) | 1,634 / 590,640 B | 1,744 / 658,376 B |
| Hand-written assembly (US classification) | 44 / 15,596 B | 64 / 34,000 B |
| PsyQ SDK rows | 473 / 94,180 B | 473 / 94,180 B |
| **Matched total** | **2,151 / 2,377, 700,416 B (85.61%)** | **2,281 / 2,408, 786,556 B (96.14%)** |

Overlay C, counted apart: 413 routines, 147,236 B (it was 9 / 1,576 B). This is
413 of 522 US overlay routines; the report's overlay total lists only
the transferred ones, so its 100% does not mean the banks are complete.
The report field `overlay_unmapped_file_bytes` does not subtract transferred
routines yet, in Japan or PAL (`regional/overlays/reporting.py`). Everything above is matched.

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
* Round 31: `NPCLosCheck` (6,552 B), with a reviewed CHOPPER entry for its call.
* Overlays: 404 routines (145,660 B) moved with `prove_banks.py`.

## Still uncredited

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

## Format proposal: code without a US counterpart

Owner rule (2026-12-22): a function or library module that exists only in some
regions is tracked in those regions' reports and must be byte matched there.
It counts in that report's total whether matched or not, and is credited only
on an exact match. This proposal is meant for Japan and PAL alike. Nothing is
implemented yet.

* Such a row has no `us_address`. It carries `us_absent` instead: a check that
  its body, masked at relocations, has no window in the US text, the direct
  call or calls from exact rows, and the credited neighbours whose gap it fills.
* C and assembly rows go in `regional/functions/<VERSION>.json`. Compiler and
  assembler settings are written in the row, since there is no US row to
  inherit from. The source stays behind the regional switches, and an authored
  name keeps its address suffix.
* SDK rows go in `regional/sdk/<VERSION>.json` with library, module, symbol and
  section offset, linked from the library object like every other SDK row.
* An unmatched one keeps its inventory entry, so its bytes stay in the total.
  Neither kind is ever added to a US or shared total. Joint link checks that
  compare a US counterpart must skip these rows.
* Code to change: the US row lookups in `match_regional.py`, `port_regional.py`
  and `scan_regional_main.py`, and `sdk_functions` in `regional_lib.py`. This
  refreshes every regional report, so it needs an agreed slot.

First case: the routine at `0x800D7C48`, called from `EGSDisplaySort`. It is not
Japan-only: its main instruction sequence occurs exactly once in each PAL
executable and never in US. A C draft gives the same instructions; only the
addressing mode of one global is left to the row's assembler flags.
## Next steps

1. The row format above, then `0x800D7C48` here and in PAL.
2. The 109 overlay routines that do not transfer (44,136 B), mostly MENU, TITLE and INIT.
3. SDK sections split at their inner entries, together with PAL.
4. Widen the joint link. Refresh it after any Japanese ledger change:
   rebuild the ledger, then `link/jp_evidence.py --generate --sdk-dir PATH`.

PAL round 82 already reuses four Japanese variants. The `String...` routines may
help there next.

## Working copies

Scripts and saved drafts: `local/japan-drafts/` (git-ignored). WSL
integration copy: `~/sf1-claude-japan`. The scripts in its `local/jp` include
`roundjp.py` (stage a round), `int.sh` (integrate it) and `gate.sh TAR`
(full gate on a `git archive` of the commit). `gate.sh` creates a git index
first, because `check_repo` fails without one.
