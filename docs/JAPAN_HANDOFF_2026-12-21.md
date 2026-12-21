# Japan (SLPS_022.16_MAIN) handoff, 2026-12-21

Successor to [the 2026-12-20 handoff](JAPAN_HANDOFF_2026-12-20.md). All
figures are for `SLPS_022.16_MAIN` alone; they are shared with other
versions and must not be summed with them. Round details:
`docs/REGIONAL_VERSIONS.md`, sections "Japan rounds 24-25" onwards.

## Totals (main core, 818,168 code bytes)

| Category | 2026-12-20 (round25) | Now (round27) |
| --- | ---: | ---: |
| Authored C (matched) | 1,634 / 590,640 B | 1,659 / 608,252 B |
| Hand-written assembly (US classification) | 44 / 15,596 B | 44 / 15,596 B |
| PsyQ SDK rows | 473 / 94,180 B | 473 / 94,180 B |
| **Matched total** | **2,151 / 2,377, 700,416 B (85.61%)** | **2,176 / 2,381, 718,028 B (87.76%)** |

Overlays are unchanged (INIT 444 + MOVIE 1,132 = 1,576 B, nine
functions). Japan has no joint link file, so there is no Japanese
"linked" measure; everything above is matched.

## Done

* Round26: nine shared C routines (2,240 B), unchanged source.
* Round27: sixteen routines (15,372 B) that take existing PAL branches
  under `SF_VERSION_NTSC_J` (guards in five modules, assertion lines in
  `include/sf/regional_source_lines.h`). US and PAL output unchanged.

## Next steps

1. Japanese-only C variants (`#if defined(SF_VERSION_NTSC_J)`), smallest
   first: `InterfaceSetup` (constant-only: 9 countdown and 18 radar text
   sprites), `SysStopMovie`, `EGSDeviceControllerInit`,
   `EGSDeviceSetVideoType`, `SysInit`, `EGSDeviceGraphicsInit`/`ReInit`,
   `GameSysJoystickInit`, `TextGetGlyphIndex`; then the large ones
   (`MainLoop`, `EGSDisplayDraw`, `EGSDisplaySort`, `PickupObjectTake`,
   `iTextAddStringCommon`, `TextAnimateWindowStrings`,
   `InterfaceModeMenuAnimate`, `JoystickUpdateLook`).
2. `PLAYERObjDispatch` (needs its two `rodata_slots`) and `NPCLosCheck`
   (needs a reviewed Japanese CHOPPER overlay entry for its
   `overlay_calls`; Japan has no overlay matching inventory yet).
3. Pair the 71 unpaired routines; scope a Japanese joint link.

Scripts: `local/japan-drafts/scripts/` (git-ignored). WSL working copy:
`~/sf1-claude-japan`.