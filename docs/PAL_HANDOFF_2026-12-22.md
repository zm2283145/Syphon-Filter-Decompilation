# PAL handoff (2026-12-22)

Follows [the 2026-12-21 handoff](PAL_HANDOFF_2026-12-21.md). Counting rules
are those in [regional versions](REGIONAL_VERSIONS.md). Figures are per
release; do not add them up.

## MAIN totals per release

| Release | Functions | Bytes | C | Hand-written assembly | SDK | Left out as data |
|---|---|---|---|---|---|---|
| Italian `SCES_019.13_MAIN` | 2,358 / 2,358 | 818,492 / 818,492 (100%) | 1,741 / 658,696 | 64 / 34,000 | 553 / 125,796 | 132 |
| English `SCES_019.10_MAIN` | 2,358 / 2,358 | 819,184 / 819,184 (100%) | 1,741 / 659,388 | 64 / 34,000 | 553 / 125,796 | 132 |
| French `SCES_019.11_MAIN` | 2,356 / 2,356 | 817,468 / 817,468 (100%) | 1,741 / 657,736 | 64 / 34,000 | 551 / 125,732 | 132 |
| German `SCES_019.12_MAIN` | 2,356 / 2,356 | 817,440 / 817,440 (100%) | 1,741 / 657,708 | 64 / 34,000 | 551 / 125,732 | 132 |
| Spanish `SCES_019.14_MAIN` | 2,358 / 2,358 | 818,492 / 818,492 (100%) | 1,741 / 658,696 | 64 / 34,000 | 553 / 125,796 | 132 |

**The last step to 100% comes from a smaller total, not from new matches.**
Each release leaves out 132 bytes of data and padding inside `.text`, as the
US build does. Against the old total, all five releases stand at
99.98%.

## Data inside `.text`

`regional/text_data/<VERSION>.json` lists 14 slots in six ranges per release:
`gLOSFace`; `gTestHit` and `gTestRay`; `gEmergencyRA`; `SfFlatLightOff` and 12
bytes of padding; `gSortInfo`; and an 84-byte run from `lowColor` to
`gCollidePolys` that includes two text strings. `prove_text_data.py` checked
every range in every release:

* it lies between the same two routines as in the US, and its bytes equal the
  US bytes;
* the routine before it ends in a jump;
* no jump, call or branch in MAIN or in any overlay file targets it;
* no stored word in the executable or in any overlay file points into it.

All six ranges passed in all five releases. They earn no data credit.

## English `EGSDeviceControllerPoll`

The English routine ends with a test of buttons 11 and 8 of the second
controller, and the body of that test is one `nop`. GCC drops an empty body
together with its test, so the source writes `__asm__ volatile("nop")`. The
line is inside `#if defined(SF_VERSION_PAL_E)`. Its forced label is
`inline_nop`, a new category. The audit accepts only that exact statement
inside a single-release guard, and only with a ledger row that lists the nop's
address. `build.json` shows it under `main_forced_labels`.

`StringGetAmmoKind` (US, 176 bytes) does not exist in any PAL release. The PAL
message helpers fill its range.

## This round

* Round 83 adds the routines that Japan had and PAL did not: 14 in Italian,
  72 in English, 70 in French, 72 in German and 70 in Spanish. It includes
  `InterfaceModeInfraredAnimate` in the four remaining releases.
* German has its own code in two routines. `ParticleHitGobj` uses green blood
  (0x64C864 and 0x408040), and `InterfaceSetSniperDoodads` has no target-lock
  message.
* `SfJpWaitFrame_800D7C48` is now C. Japan and all five PAL releases have it;
  the US does not.
* SDK rows now cover every US library row. The 72 rows that were held back
  had inventory entries inside them. 45 of those entries are calls into the
  library's own static routines. They moved to `local_entries` in the SDK
  manifest, as the US inventory does not split these rows either. This lowers
  the function total by 45 per release and does not change the byte total.
* `CheckCallback`, `GetVideoMode`, `GsInitCoordinate2`, `CdStatus` and
  `_spu_getInTransfer` moved from regional C to SDK, where the US counts them.
* `GetClut` and `SetSprt` are credited in Italian, English and Spanish. French
  and German do not contain them. A search of every PsyQ 4.3 and 4.4 module
  found no other library module that only PAL links.
* `ParticleUpdateMovement`, `SetSoundVol` and `SetupAllLoaded` lost their
  forced labels in PAL. The shared source no longer uses the constructs.
  `ParticleUpdate`, `CAMERAObjDispatch`, `InterfaceUpdate`, `NPCObjDispatch`
  and `MovementGobjMoveCAS` keep theirs, because the source still uses them.

## Overlays

Each release now has its own list of overlay routines,
`regional/overlays/inventory/<VERSION>.json`, written by
`regional/overlays/inventory.py`. The reports measure overlay code against
that list, so unmatched routines count in the total.

| Release | Game code, matched / total | PsyQ code in MOVIE | Together |
|---|---|---|---|
| Italian | 523 / 191,540 of 523 / 191,540 | 17 / 12,288 | 540 / 203,828 (100%) |
| English | 523 / 191,428 of 523 / 191,428 | 17 / 12,288 | 540 / 203,716 (100%) |
| French | 523 / 191,532 of 523 / 191,532 | 17 / 12,288 | 540 / 203,820 (100%) |
| German | 523 / 191,540 of 523 / 191,540 | 17 / 12,288 | 540 / 203,828 (100%) |
| Spanish | 523 / 191,532 of 523 / 191,532 | 17 / 12,288 | 540 / 203,820 (100%) |
| Japan | 524 / 192,092 of 524 / 192,092 | 20 / 16,160 | 544 / 208,252 (100%) |

This is code only. Data and linking have their own sections.

* The tool finds routine boundaries from control flow. On the 17 US banks it
  reproduces all 522 ledger boundaries, and it writes nothing unless it does.
* `prove_banks.py` now takes each routine's place and size from the inventory
  and compiles the shared C with the release's own switch, so a routine may
  differ in size from the US one. Native and guest C must both match. `--why`
  prints the reason for each routine that does not.
* PAL differences are in the shared sources behind `SF_PAL_VIDEO` or a release
  switch. Most are screen positions, the memory card screens in TITLE, the
  objective messages and the text layout in MENU. Shared values are in
  `include/sf/regional_overlay_values.h`.
* Every PAL release and Japan have one 32-byte routine in TITLE that the US
  lacks. PAL has it as `TitleCreateMissingCardFile`, listed in
  `regional/overlays/regional_only.json` and counted only for the releases
  named there.
* **Forced matches:** `LevelLoadCallback` in INIT needs a `volatile` local in
  Italian, French, German and Spanish. It is labelled in those bank files.
  English does not need it. The audit now also checks each release's own source
  text for unlabelled constructs, in MAIN and in the overlays.
* **PsyQ code in MOVIE:** `movie_sdk.py` links the same 17 library modules as
  the US proof at each release's addresses and compares them whole. The report
  shows them under their own category, as the US report does. They are never
  counted as C.
* Japan has no `LevelShowBriefing`. The 320-byte INIT routine at 0x8014dcb8 is
  its own `InitLoadLevelPicture`.
* **A name to settle:** in SUBWAY, `SubwayObjectiveInstructions` and
  `iSubwayInit` call the routine at US 0x8001747C as
  `LevelSetObjectiveInstructionsCallback`. MAIN gives that name to the routine 16
  bytes earlier and has the called one as `sub_8001747C`. The US overlay files say the
  same, so PAL has the conflict too. The bytes match; one of the names is wrong.

## Data

Matched data is a separate figure from matched code, and neither is linked
data. `regional/data/matched/<VERSION>.json` lists the matched objects of
MAIN and `regional/data/matched/overlays/<VERSION>.json` those of the 17
overlays.

| Release | MAIN data, matched / total | Overlay data, matched / total | Of MAIN: release's own source | Of overlays: release's own source |
|---|---|---|---|---|
| Italian | 101,360 / 101,360 | 56,224 / 56,224 | 5,060 | 21,573 |
| English | 100,684 / 100,684 | 55,264 / 55,264 | 2,628 | 3,437 |
| French | 101,264 / 101,264 | 56,280 / 56,280 | 4,952 | 21,541 |
| German | 101,388 / 101,388 | 56,708 / 56,708 | 5,104 | 21,865 |
| Spanish | 101,624 / 101,624 | 56,772 / 56,772 | 5,400 | 22,217 |

MAIN data is `.rdata`, `.data` and `.sdata`. Overlay data is the initialized
bytes before and after each overlay's code. The zero tail of an overlay file
is cleared memory and is left out, as in the US.

How an object is matched (`regional/data/prove_data.py`):

* The source is compiled with the release's own switch. Most objects use the
  US files in `src/data` unchanged.
* The address comes from the release's symbols, from a pointer in an object
  already placed, or from the neighbouring object. The bytes outside pointers
  must be equal there.
* Every pointer must name the right thing: a placed data object, a matched
  routine, a known global, or a label inside the matching routine. One
  unexplained pointer leaves the whole object unmatched.
* `report_regional.py` compiles and links all of it again without the original
  file and compares fingerprints. The CI job does the same.

**Texts and tables of one release** are in `src/data/regional` (MAIN) and
`src/data/regional/overlay`. They were transcribed from the original by a
script, in the same way as the US data files: texts are C strings, pointers
name their target, and other values are numbers. What the numbers mean is not
worked out yet. `prove_data.py` rejects a source that writes an address as a
number. No original file is copied into the source.

* `pal_common.c` and `<bank>_common.c` hold what is the same in all five
  releases. Names with `SfPalI_`, `SfPalE_`, `SfPalF_`, `SfPalG_` and
  `SfPalS_` belong to one release and end in its address.
* In a few overlays the last text is followed by one or two bytes that the
  original linker left behind. The source writes them out with a comment.
* The briefing table in INIT points into the data of the level overlays, so match
  INIT after the others.
* Still without a match or a list: `TCACHE.OVL` (36,864 bytes: a 4-byte id, 4
  unexplained bytes and a zero tail) and the 132 bytes inside `.text`.
* **Corrected on 2026-12-22:** from commit `c8be4af9` until this correction, the
  overlay data totals were too high, in both the matched and the total figure: 240
  bytes in English, 504 in French, 376 in German, 376 in Italian and 464 in Spanish.
  Zero-filled variables were counted as matched data, because the tool took the
  length of an overlay's cleared memory from the US file. The tables here show the
  corrected totals, and all five releases still match 100% of them.
* The start of the cleared memory now comes from the variables that each release's
  own code names (`storage_start` in `regional/data/data_report.py`). A wrong
  boundary fails the report check. BASEEXT, LEVSPEC and PARK have longer text
  buffers than the US, and TITLE differs in every PAL release. MAIN was not
  affected: the startup code clears memory from exactly where the lists end.

## Linking

`link/full_link.py` links a whole release in one pass: MAIN and 17
overlays. It also links Japan. In all five PAL releases every matched routine and data object is in the
link and none differs from the original.

| Release | MAIN code, linked bytes | MAIN data | Overlay code | Overlay data | Whole overlay files |
|---|---|---|---|---|---|
| Italian | 818,492 | 101,480 | 203,828 | 56,224 | 17 of 18 |
| English | 819,184 | 100,804 | 203,716 | 55,264 | 17 of 18 |
| French | 817,468 | 101,384 | 203,820 | 56,280 | 17 of 18 |
| German | 817,440 | 101,508 | 203,828 | 56,708 | 17 of 18 |
| Spanish | 818,492 | 101,744 | 203,820 | 56,772 | 17 of 18 |

**What these totals cover:** all code (C, hand-written assembly and PsyQ
library) and all initialized data, including 120 bytes of variables inside
`.text` that the matched data total leaves out.

**What they do not cover:**

* PCHAN.HOG (157,800 bytes inside MAIN) is a game file, not source. It is taken
  from the US 1.0 disc, because no PAL disc has it as a file. Its SHA-256 equals
  that of the copy in every PAL executable. It is in no total.
* INTRFACE.HOG (186,652 bytes) and SPFX.HOG (258,688 bytes) at the end of the
  executable are game files too. They are in no total.
* TCACHE.OVL is left out. Nothing explains its bytes 4 to 7.

**Complete executables:** the same step builds each PAL executable as a whole
file, and all five have the original SHA-256 (1,824,768 bytes). In Italian that is
919,972 linked bytes, 603,140 bytes of supplied game archives, 299,608 zeros and a
2,048-byte header made from the linked entry point.

* No PAL disc has INTRFACE.HOG or SPFX.HOG as a file. Both are taken from the
  Japanese executable, which holds the same archives, so a PAL executable is
  never compared with its own bytes. SPFX.HOG also equals the file on the US 1.0
  disc, except for its time stamp.
* To build a release without any other disc, run `python3 link/full_link.py --version
  SCES_019.13_MAIN --sdk-dir <PsyQ 4.3 LIB>`. It takes the three archives from the
  release's own executable and says so. That is fine for playing or testing, but
  it proves nothing about the archives, so the evidence uses the other discs.
* 19 of the 104 pictures in INTRFACE.HOG were found only in the PAL and Japanese
  executables, in no other file on the Italian or Japanese disc.

How the link works:

* Every address that one input takes from another becomes a symbol that is
  defined inside the input holding it. Only null and four flag words stay
  numbers.
* The place of each input comes from the matched lists, as in the US link. The
  link proves that the inputs fit together. Within MAIN or one overlay it does
  not prove that a name is the right one.
* Overlays share load addresses, so for a reference from one overlay or MAIN into
  another the address does not say which overlay is meant. Each such reference has
  one owner, found by name (`Owners` in `full_link.py`): the overlay that holds the
  same name at the same place in the US build, the name a PsyQ archive exports, or
  the reviewed owner lists of the US link. The link stops if none of them settles it.
  `overlay_references` counts the references by kind of proof.
* Names for the start of overlay memory, such as `sf_upstream_heap_boundary`, mean
  the memory itself and not one overlay. They become `slot_low`, `slot_level` and
  `slot_init`, and the linker checks that all overlays of a slot start there. The
  sizes of the lower slot and of INIT are worked out by the linker as well.
* Cleared memory has addresses only. Its sizes come from the PsyQ archives and
  from the variables that the matched code names.

`link/full_evidence.py` checks `link/regional_full.json` without game files, and
`--relink` links again. The evidence is bound to the matched lists and is
rejected when one of them changes. The older partial links in `link/pal.json`
are still checked, but the published reports use the whole-release link.

The reports in `regional/progress` hold match figures only, so they have no overall
`complete_code` or `complete_data`. `link/publish.py` adds the linked totals from
the evidence, and Actions uploads the result as the report for ByteMatch.

## For the Japan work

All of these points are done. See the [Japan handoff](JAPAN_HANDOFF_2026-12-22.md).

* **Frame wait:** `SfJpWaitFrame_800D7C48` is now C in `src/main/egsdev.c`, and
  its guard includes `SF_VERSION_NTSC_J`. It matches Japan at 0x800d7c48 (104
  bytes) outside relocation fields. Flags: `-G8 --dont-force-G0`, compiler
  `gcc-2.7.2-psx`. Mark the row `"regional_only": true` and give it no
  `us_address`. New symbol: `SfJpLastWaitCount` (gp + 0x870 in Japan).
* **SDK gap:** the Japan manifest lacks 78 US rows (31,552 bytes), and 77 of
  them already have verified addresses in `call_bindings`. PAL had the same
  gap. The blockers were 45 inventory entries that are PsyQ's own static
  routines. Move each such entry into its library row as `local_entries`, but
  only if its sole evidence is `direct_JAL_destination_candidate`. Then link
  every row. `regional_lib.sdk_functions` accepts `local_entries`.
* **Library routines credited as C:** `CheckCallback`, `GetVideoMode`,
  `GsInitCoordinate2`, `CdStatus` and `_spu_getInTransfer` block complete
  sections. The US counts them as SDK, so PAL moved them from C to SDK. In
  Japan, check `format` as well.
* **Data inside `.text`:** `python3 regional/tools/prove_text_data.py --version
  SLPS_022.16_MAIN` finds the same 14 slots (132 bytes), and every check
  passes. `gLOSFace` is at 0x80077750, `gTestHit` at 0x800778cc, `gEmergencyRA`
  at 0x800c7d7c, `SfFlatLightOff` at 0x800d3180, `gSortInfo` at 0x800d35f8 and
  `lowColor` at 0x800d3d54. Add `--write` to record them. This work did not
  change the Japan ledger.
* **Overlays:** the Japan bank files were proved again, because the shared
  sources changed. 45 more routines match. `prove_banks.py --version
  SLPS_022.16_MAIN --why` gives a reason for the rest. Many differ in one
  word, a screen position, and may only need
  `defined(SF_VERSION_NTSC_J)` in an existing branch.
* **MOVIE library code:** Japan links the PsyQ 4.5 memory card libraries. The
  other releases use 4.3.

## Ledger size

Four PAL ledgers and the Japan ledger are at about 1.03 MB. The limit for a
source file is 1,048,576 bytes. Overlay rows have their own files, and PAL MAIN
has no code left to add, so nothing is blocked now.

Proposal: move `external_functions` and `global_symbols` to
`regional/bindings/<VERSION>.json`. That takes about 118 KB out of the English
ledger and about 179 KB out of the Italian one. `ledger_for` would join the two
files, and `digest_inputs` would cover both. Splitting off the assembly rows
would save only 28 KB. The change touches every regional ledger, so it should
be its own commit after the Japan round is published.

## Order of work

Matched code, matched data and linked bytes are three separate figures. Never
present one as another.

1. MAIN code: done.
2. Overlay code in all five releases: done.
3. Data of MAIN and the overlays in all five releases: done, except the items
   listed under Data.
4. Linking of all matched code and data in all five releases: done.
5. Complete files: each executable and 17 overlay files equal the originals. The
   executables include supplied game archives. `TCACHE.OVL` is open.
6. Readability, not a matching claim: give the values and structures in
   `src/data/regional` proper names and types where their meaning is known.

Each clean stage is published through the full gate, in turn with the Japan
work.
