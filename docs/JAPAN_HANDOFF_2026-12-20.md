# Japan (SLPS_022.16_MAIN) handoff, 2026-12-20

Japan was brought up with the same methods the PAL rounds use. All figures
are for `SLPS_022.16_MAIN` alone; they are shared with other versions and
must not be summed with them. Details: `docs/REGIONAL_VERSIONS.md`,
section "Japan rounds 24-25".

## Totals (main core, 818,168 code bytes)

| Category | Before | After |
| --- | ---: | ---: |
| Authored C (shared, matched) | 1,424 / 480,172 B | 1,634 / 590,640 B |
| Hand-written assembly (US classification) | 0 | 44 / 15,596 B |
| PsyQ SDK rows | 0 | 473 / 94,180 B |
| **Matched total** | **1,424 / 2,081, 480,172 B (58.69%)** | **2,151 / 2,377, 700,416 B (85.61%)** |

Overlays are unchanged (INIT 444 + MOVIE 1,132 = 1,576 B, nine
functions). Japan has no joint link file (`link/pal.json` covers PAL
only), so there is no Japanese "linked" measure yet; everything above is
matched (exact compiled/assembled/linked bodies in the regional report).

## Done (verified, published as one gated batch)

* Round24 SDK: `regional/sdk/SLPS_022.16_MAIN.json`. 550/551 US library
  routines link exactly; `format` is absent from the Japanese executable;
  `_bu_init` sits at `0x801027B4` (not on the `strncpy` thunk at
  `0x80102F34`). 473 credited after the PAL-style exclusions.
* Round24 assembly: 44 US hand-written assembly routines.
* Round25 shared C: 210 routines found by unique relocation-masked windows
  of the US objects, rebuilt twice with `SF_VERSION_NTSC_J`.

## Classification of the 132 US routines still uncredited (85,940 B)

From `local/japan-drafts/round26-staged/census.json` and `probe*.json`
(Japan copy compiled at the paired address, masked at relocations):

* Exact under the Japanese switch, not yet credited: 15. Round26 staged
  9 of them (2,240 B: SysStatePop, GameFuzzyXZDistancePoint2Point,
  sub_8001747C, SoundRegisterVABCompleteCallback, SetXACallbackFunction,
  PlayXADirectByIDwCB, EGSDisplayFlashlightOffInterrupt,
  EGSDeviceControllerRead, sub_800D3100); 5 tiny bodies are not unique
  and sub_800CDE88 (srav forcing) did not build exactly.
  PLAYERObjDispatch (rodata_slots) and NPCLosCheck (overlay_calls +
  scratchpad asm) need their extra row fields carried over.
* Shared PAL variant (exact when compiled with a PAL switch): 16 routines,
  about 15,600 B. SfSysStateApply, LevelMissionFailed,
  LevelObjectiveComplete, JoystickUpdateMovement, JoystickUpdateFacing,
  InterfaceCountdownDisplay, InterfaceModeScopeAnimate, NPCObjDispatch,
  StringMissionFailedMsg, StringContactMeiXingMsg,
  EGSDisplaySetAlternateViewpoint (PAL guards); TextAddMarker,
  DoorLiftMoveUpdate, iSaveCreateContinue, EGSDisplayPacketAreaMalloc,
  EGSDisplayHMDCache (Italian assertion lines).
* Constant-only difference: InterfaceSetup (2 words).
* Real difference (Japanese code, needs a variant): 16 C routines, about
  23,300 B, e.g. MainLoop, SysInit, JoystickUpdateLook,
  InterfaceModeMenuAnimate, iTextAddStringCommon, TextAnimateWindowStrings,
  TextGetGlyphIndex (Shift-JIS text), EGSDisplaySort, EGSDisplayDraw,
  PickupObjectTake, SysStopMovie, video setup routines.
* No paired Japanese address yet: 51 C routines (8,896 B; many string and
  save routines replaced for Japanese text) and 20 assembly routines
  (11 immediate-only, 4 duplicate bodies, 2 size, 2 unpaired, 1 changed).

## Next steps

1. Integrate Round26 from `local/japan-drafts/round26-staged/approved`
   (copy ledger, inventory and proofs, rebuild, two report passes,
   validator), then gate and publish.
2. Apply `local/japan-drafts/round27-pal-shared-variants-UNVERIFIED.patch`
   (adds `defined(SF_VERSION_NTSC_J)` to the PAL guards and Italian line
   macros only; US and PAL preprocessing is unchanged). Not yet compiled:
   check each of the 16 under the Japanese switch, build candidate rows
   with `local/japan-drafts/scripts/candj.py` (take `forced_match` from the
   PAL ledger row, e.g. JoystickUpdateFacing's register hints), run
   `roundjp.py`, then refresh the US digest with an uncached rebuild and
   confirm both US reports and all PAL rebuilds are unchanged.
3. Japanese-only variants for the real differences, smallest first.
4. A Japanese joint link (like `link/pal.json`) for linked-unit credit.

Scripts used: `local/japan-drafts/scripts/` (git-ignored; adapted from the
PAL agent's round 73/79 tools). Local `local/` content is not on GitHub.
