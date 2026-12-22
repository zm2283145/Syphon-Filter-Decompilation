# PAL handoff (2026-12-22)

Follows [the 2026-12-21 handoff](PAL_HANDOFF_2026-12-21.md). Counting rules
are those in [regional versions](REGIONAL_VERSIONS.md). Figures are per
release; do not add them up.

## MAIN totals per release

| Release | Functions | Bytes | C | Hand-written assembly | SDK |
|---|---|---|---|---|---|
| Italian `SCES_019.13_MAIN` | 2,358 / 2,364 | 818,492 / 818,624 (99.98%) | 1,741 / 658,696 | 64 / 34,000 | 553 / 125,796 |
| English `SCES_019.10_MAIN` | 2,357 / 2,364 | 818,668 / 819,316 (99.92%) | 1,740 / 658,872 | 64 / 34,000 | 553 / 125,796 |
| French `SCES_019.11_MAIN` | 2,356 / 2,362 | 817,468 / 817,600 (99.98%) | 1,741 / 657,736 | 64 / 34,000 | 551 / 125,732 |
| German `SCES_019.12_MAIN` | 2,356 / 2,362 | 817,440 / 817,572 (99.98%) | 1,741 / 657,708 | 64 / 34,000 | 551 / 125,732 |
| Spanish `SCES_019.14_MAIN` | 2,358 / 2,364 | 818,492 / 818,624 (99.98%) | 1,741 / 658,696 | 64 / 34,000 | 553 / 125,796 |

## What is left in MAIN

| Category | Italian, French, German, Spanish | English |
|---|---|---|
| Authored C | none | `EGSDeviceControllerPoll`, 516 bytes at 0x800d8ae4 |
| Assembly | none | none |
| SDK | none | none |
| Provisional, not code | 6 ranges, 132 bytes | 6 ranges, 132 bytes |

* The 132 bytes are data and padding inside `.text`, in the same places and
  sizes as in the US executable. The US configuration lists them as
  `text_data` (`gLOSFace`, `gTestHit`, `gTestRay`, `gEmergencyRA`,
  `SfFlatLightOff`, `gAmbientLight`, `gCollidePolys` and their neighbours) and
  leaves them out of the code total. The regional tools do not support
  `text_data` yet, so the PAL totals still count these bytes as unmatched.
* English `EGSDeviceControllerPoll` ends with a test of buttons 11 and 8 of
  the second controller whose body is one `nop`. C with
  `__asm__ volatile("nop")` as that body matches every byte outside
  relocation fields. The forced-match audit has no category for a bare `nop`,
  so the routine is not credited and the draft is not in the source.
* `StringGetAmmoKind` (US, 176 bytes) does not exist in any PAL release. The
  PAL message helpers fill its range.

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

Linked (`link/pal.json`):

| Release | Functions | Code bytes | Of these, assembly | Of these, SDK |
|---|---|---|---|---|
| Italian | 861 | 191,428 | 16 / 3,400 | 32 / 4,296 |
| English | 801 | 170,992 | 13 / 2,888 | 29 / 4,040 |
| French, German, Spanish (each) | 799 | 169,924 | 13 / 2,888 | 29 / 4,040 |
## Overlays

No change this round: 417 / 150,504 in Italian, French, German and Spanish,
420 / 151,352 in English. Left in Italian: MENU 18 / 11,296, TITLE 23 /
7,608, INIT 12 / 7,504, others 52 / 14,460. There are two causes:

* The guest C in `src/xport` uses literal US addresses, for example
  `SF_MENU_SELECTION_ADDRESS`. The native C of 10 MENU, TITLE and INIT routines
  already matches Italian, and only the guest copy fails. These addresses need
  a value per release.
* The rest need PAL branches. In MENU these are line numbers, a joypad map
  with one entry fewer and larger text buffers.

## Next steps

1. Overlay PAL variants: MENU, TITLE, INIT, then the level banks.
2. Decide on `text_data` for the regional totals and on the English `nop`.
3. Extend the joint links to more of the newly credited units.