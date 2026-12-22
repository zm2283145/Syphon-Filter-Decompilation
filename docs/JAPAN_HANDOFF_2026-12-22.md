# Japan (SLPS_022.16_MAIN) handoff, 2026-12-22

Successor to [the 2026-12-21 handoff](JAPAN_HANDOFF_2026-12-21.md). Figures are
for this release alone; do not add them to other releases. Matched code,
matched data and linked bytes are three separate measures.

## Status

| Measure | Count | Bytes |
| --- | ---: | ---: |
| MAIN, matched code | 2,356 / 2,356 | 818,036 / 818,036 (100%) |
| of which C | 1,741 | 658,304 |
| of which hand-written assembly | 64 | 34,000 |
| of which PsyQ SDK | 551 | 125,732 |
| MAIN, matched data | | 100,640 / 100,640 (100%) |
| Overlays, matched code | 544 / 544 | 208,252 / 208,252 (100%) |
| of which game C | 524 | 192,092 |
| of which PsyQ modules in MOVIE | 20 | 16,160 |
| Overlays, matched data | | 54,820 / 54,820 (100%) |
| Linked: MAIN code and data | | 818,036 and 100,760 |
| Linked: overlay code and data | | 208,252 and 54,820 |

* 132 bytes of data and padding inside `.text` are left out of the code total,
  as in US and PAL. Against the old total MAIN is at 99.98%. 120 of them are
  variables, and the link includes those.
* 74 MAIN routines (144,052 bytes) carry forced-match labels.
* 2,344 bytes of the MAIN data and 4,547 of the overlay data come from
  Japan's own sources, `src/data/regional/jp.c` and
  `src/data/regional/overlay/<bank>_j.c`. A script transcribed them, as in PAL:
  texts are C strings and pointers name their target. The meaning of many numbers is
  not worked out yet.

## Whole-release link

`link/full_link.py` links MAIN and 17 overlays in one pass. No input is left
out, and none differs from the original. The rebuilt executable (1,824,768 bytes)
has the original SHA-256,
`779c18903711f46795734a33f658ff517ae48eac6197d29ced4c9e703bb155d2`, and the 17
overlay files equal the originals.

What the link does not cover:

* **Supplied game archives (603,140 bytes, in no total).** PCHAN.HOG comes from the
  US 1.0 disc. INTRFACE.HOG and SPFX.HOG come from Japan's own executable, so the
  comparison proves nothing about INTRFACE.HOG. SPFX.HOG also equals the US disc
  file, except for its time stamp.
* **TCACHE.OVL** is left out. Nothing explains its bytes 4 to 7.
* **16 zero bytes in MOVIE** at 0x801400E8 are the own data of PsyQ's `LIBCARD` `END`
  module, which keeps them after its code. They lie between two modules, outside
  the overlay's data sections. They are linked from the archive and named
  `PsyQ_LIBCARD45_END_data`, but they are in no code or data total.

## Cleared memory is not data

The zero tail of an overlay file is cleared memory. Japan has more of it than the US:

* INIT ends with 20,568 bytes for the level picture (`SfJpLevelPictureData` and
  `SfJpLevelPicture`).
* The PsyQ 4.5 libraries clear more memory in MOVIE.
* BASEEXT, LEVSPEC and PARK have longer text buffers, as in PAL.

`storage_start` in `regional/data/data_report.py` finds the boundary from the
variables that the release's own code names, and the report check rejects any
other. The first version of the tool used the US length. That had made the PAL
overlay data totals too high since `c8be4af9`; the
[PAL handoff](PAL_HANDOFF_2026-12-22.md) lists the correction.

## PsyQ versions

* **Memory card code in MOVIE: PsyQ 4.5.** All 17 `LIBCARD` and `LIBMCRD` modules are
  exact in 4.5. `LIBMCRD:LIBMCRD` (7,456 bytes) is in none of 4.3, 4.4 and 4.6.
* **Video code in MOVIE:** `LIBPRESS` and `BUILD` are exact in 4.2, 4.3 and 4.4, and
  `VLC_C` only in 4.2. `LIBPRESS` and `VLC_C` differ in 4.6. The 4.5 file was not
  available.
* `strncpy` (LIBC `C26`) is the only MAIN library module that Japan links and US and
  PAL do not. The 4.5 card format module calls it. `format` (LIBAPI `A65`) is the
  only US row that Japan lacks.
* The archives are private inputs. `movie_sdk.py` pins them by SHA-256. Set
  `SF_PSYQ_LIB_45`, or put `4.5/LIB` beside `4.3/LIB`.

**For Syphon Filter 2** (checked in the US executable and the SCES-02285 MOVIE
overlay; nothing in that repository was changed):

* `LIBCARD:PATCH` and `LIBMCRD:LOW` are exact in 4.5 and 4.6. `LIBCARD:CARD` and
  `LIBMCRD:USERFUNC` are exact in 4.4, 4.5 and 4.6.
* `LIBCARD:INIT`, `LIBCARD:END`, `LIBMCRD:INIT`, `LIBMCRD:LIBMCRD` and `LIBMCRD:BIOS`
  match none of 4.4, 4.5 and 4.6 as whole modules. Which version SF2 used for them
  is open. SF2 matches those routines from C.

## What is left

1. `TCACHE.OVL`: 36,864 bytes, a 4-byte id, 4 unexplained bytes and a zero tail.
2. Readability, not a matching claim: proper names and types for the values in
   `src/data/regional`.

## Notes

* A change to `regional/versions.json` needs
  `python regional/overlays/track.py --generate` before the reports.
* After a change to any matched list, run `link/full_evidence.py --generate` and
  `link/jp_evidence.py --generate`. The published report uses the whole-release link;
  the older partial link in `link/jp.json` is still checked.
* The full local pytest needs pytest 8 or newer. With 7.4 it shows false setup errors.
* The ledger file is close to the 1 MiB source limit (1,024,743 bytes).

Scripts and drafts: `local/japan-drafts/` (git-ignored). WSL: `~/sf1-claude-japan`.
`local/jp/gate.sh TAR` runs the full gate on a `git archive` of a commit.
