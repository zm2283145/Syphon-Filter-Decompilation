# PAL handoff (2026-12-21)

Follows [the 2026-12-20 handoff](PAL_HANDOFF_2026-12-20.md). Counting rules
are those in [regional versions](REGIONAL_VERSIONS.md): C, hand-written
assembly and SDK are separate MAIN categories, overlays are counted apart
from MAIN, matched and linked are separate measures, and the US builds stay
at 100%. Figures are per release; do not add them up.

## MAIN totals per release

| Release | Functions | Bytes | C | Hand-written assembly | SDK |
|---|---|---|---|---|---|
| Italian `SCES_019.13_MAIN` | 2,270 / 2,406 | 786,112 / 818,624 (96.03%) | 1,732 / 657,916 | 64 / 34,000 | 474 / 94,196 |
| English `SCES_019.10_MAIN` | 2,211 / 2,390 | 756,652 / 819,316 (92.35%) | 1,673 / 628,456 | 64 / 34,000 | 474 / 94,196 |
| French `SCES_019.11_MAIN` | 2,214 / 2,389 | 757,700 / 817,600 (92.67%) | 1,676 / 629,504 | 64 / 34,000 | 474 / 94,196 |
| German `SCES_019.12_MAIN` | 2,199 / 2,389 | 749,432 / 817,572 (91.67%) | 1,674 / 627,220 | 64 / 34,000 | 461 / 88,212 |
| Spanish `SCES_019.14_MAIN` | 2,214 / 2,390 | 759,212 / 818,624 (92.74%) | 1,676 / 631,016 | 64 / 34,000 | 474 / 94,196 |

Round 82 added `PickupObjectTake`, `iTextGetWindowOffsets`,
`InterfaceModeInfraredAnimate`, `EGSDisplaySort`, `iTextAddStringCommon` and
`JoystickUpdateLook`. The table in
[regional versions](REGIONAL_VERSIONS.md) lists releases and sizes. Every
routine named as unfinished in the 2026-12-20 handoff is now credited in each
release where it has a known address.

Linked (`link/pal.json`):

| Release | Functions | Code bytes | Of these, assembly | Of these, SDK |
|---|---|---|---|---|
| Italian | 856 | 191,388 | 16 / 3,400 | 32 / 4,296 |
| English | 771 | 169,444 | 13 / 2,888 | 29 / 4,040 |
| French | 769 | 168,376 | 13 / 2,888 | 29 / 4,040 |
| German | 769 | 168,376 | 13 / 2,888 | 29 / 4,040 |
| Spanish | 769 | 168,376 | 13 / 2,888 | 29 / 4,040 |

### What the PAL variants do

* `iTextAddStringCommon`: a backslash is a soft hyphen, `-` ends a word, and
  a word that wraps after a soft hyphen leaves a hyphen glyph on the old line.
  That glyph is the `-` entry of the punctuation table (`SfTextPunctGlyphs`
  + 32, bound as `SfTextHyphenGlyph`). Only English keeps 6-pixel lines for the
  small font.
* `JoystickUpdateLook`: the look dead zone is 227 instead of 284, and the
  angle past it is no longer rescaled. While aiming, a stick in state 0 or 1
  turns by its angle past the dead zone, up to 1024.
* `EGSDisplaySort`: no packet-area asserts, and a separate frame wait at
  Italian 0x800d7dc0 (bound under its Japanese name,
  `SfJpWaitFrame_800D7C48`; no release has it reconstructed yet). Italian,
  English and Spanish also write `PK FULL`, `FC FULL` and `PROT %d` to the
  error string.
## Overlays

`regional/overlays/prove_banks.py` moves the verified US overlay C to each PAL release, bank by bank, and writes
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
| Italian | 406 / 147,528 | 11 / 2,976 | 417 / 150,504 |
| English | 411 / 149,776 | 9 / 1,576 | 420 / 151,352 |
| French | 408 / 148,928 | 9 / 1,576 | 417 / 150,504 |
| German | 408 / 148,928 | 9 / 1,576 | 417 / 150,504 |
| Spanish | 408 / 148,928 | 9 / 1,576 | 417 / 150,504 |

A separate read of the finished rows found no conflicts in any release. Each
US symbol maps to one PAL address within a bank, every MAIN name agrees with
the MAIN ledger, and the routines stay in US order.

The US overlay ledgers hold 522 functions (191,372 bytes). What is left in
Italian, by bank (functions / bytes not credited):
MENU 18 / 11,296, TITLE 23 / 7,608, INIT 12 / 7,504, SUBWAY 4 / 2,880,
MUSEUM 9 / 2,124, CAVE 10 / 2,104, LEVSPEC 5 / 1,836, BASEEXT 10 / 1,432,
SUBWAY2 1 / 1,240, MUSEUM2 1 / 1,144, PARK 5 / 856, WHOUSE 2 / 600, SUBWAY3
2 / 124, CATACOMB 2 / 104, MOVIE 1 / 16. Complete: CHOPPER, PARK2.
Most of these have no masked copy, which means the PAL code differs (text and
message handling, as in MAIN), so they need PAL C variants. A few are tiny
bodies with several copies.
## Next steps

1. MAIN routines that Japan credits and PAL does not yet. Japan rounds 26-30
   added about 70 such routines per release (16 in Italian): the pointer form
   of `StringTakeAmmoMsg`, `StringMaxedAmmoMsg`, `StringTakeObjectMsg` and the
   other string helpers, `EGSDeviceControllerPoll` in English,
   `PLAYERObjDispatch`, `sub_800CDE88`, `sub_800D3100` and many small ones.
   Try the shared source first.
2. Overlay PAL variants, largest first: MENU and TITLE (text), then INIT.
3. The MAIN routines that are still provisional in each inventory: PAL-only
   code such as the frame wait, and `InterfaceModeInfraredAnimate` in English,
   French, German and Spanish, which has no paired address there yet.
4. On hold: the LIBGPU modules `GetClut` and `SetSprt`.
5. Some PAL rows (for example `ParticleUpdateMovement`, `SetSoundVol`,
   `SetupAllLoaded`) still carry forced labels that the US rows dropped when
   the shared source was cleaned. They overstate forcing. Review each body
   before removing a label.