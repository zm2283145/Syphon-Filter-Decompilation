# SF1 source layout

Matched SF1 C lives in game modules, grouped by subsystem and by image:

```text
src/main/<module>.c        US MAIN game code, one file per original module (npc.c, camera.c, ...)
src/main/psyq/<lib>.c      PsyQ SDK routines matched in MAIN (libc, libcd, libetc, libgs, libgte, libspu)
src/main/host_storage.c    Host-only globals and storage with no retail address
src/overlays/<overlay>.c   Matched code for one overlay (init.c, movie.c, subway.c, ...)
```

This replaced the 174 files in the former `src/recovered/` folder. The move did not change
any matched byte, function name, compiler flag, provider or report total. The seven
MAIN ranges unmatched at that time (19,940 bytes) stayed unmatched; the report lists the
ranges that remain.

## Compiler units

A module file is a reading view. It is not one compiler input. Each matched function is still
compiled exactly as before:

- MAIN: `#include "sf/recovered.h"` followed by the function body.
- Overlays: the overlay header and inline helpers followed by the function body.

The host build still compiles each original compiler unit as one file. Every module
therefore keeps markers that record which unit each block came from:

```c
/* SF1 unit: camera_move */
/* SF1 unit: demo_map_matches part 3 of 41 */
```

A marker must start a line. Its text runs to the next marker or to the end of the file, and
ends with one blank separator line. The first marker is at the top of the file.
`tools/source_units.py` reads the markers, joins each unit's parts in order and returns:

- `units(root)`: unit name to full unit text, for the host build and audits;
- `function_sources(root)`: function name to (module, unit, body), for matching and probes.

A function name defined in two places is an error.

Do not edit or remove marker lines by hand unless you are moving a whole unit. Code between
two markers belongs to the earlier marker's unit, so file-scope declarations stay with the
unit that needs them.

## How functions were placed

Each MAIN function was placed by its US retail address:

| Method | Functions | Evidence |
|---|---:|---|
| Name | 667 | The function name appears in a prototype module listing. |
| Bracketing | 709 | Both neighbours by address belong to the same module. |
| Boundary | 366 | The neighbours belong to different modules. Placed with the preceding module. |
| Unit neighbour | 15 | No retail address (host-only helpers). Kept beside the neighbouring code in its unit. |
| SDK | 13 | A PsyQ library routine. |
| Overlay | 552 | All code from one overlay goes to that overlay's file. |

Module names come from the November 1998 prototype's symbols in MrSapps'
[UnfilteredSyphon](https://github.com/MrSapps/UnfilteredSyphon). The prototype `interface`
module uses its retail name, `intrface`. A name only counts when the prototype lists it in
exactly one MAIN module. Placement did not use `config/source_migration.json`, which records
xport history rather than module ownership.

The 366 boundary placements are not proven. They follow address order only. If evidence
shows a function belongs to the next module, move it with its unit marker.

The ten routines from `TextExpirePersistentStrings`
through `TextInitialize` moved from `hotbox.c` to `text.c`. The 26 routines from `FriendlyInit`
through the group 4 edge selector moved from `text.c` to `friendly.c`. The prototype text
label and Friendly floor helpers anchor these groups. The fake-face pool and Y transforms
sit with their Friendly callers for readability, not as a claim about their original source file.

Other boundary corrections keep complete marker blocks together:

| From | To | Evidence |
|---|---|---|
| `physics.c` | `path.c` | The three `PathGet` accessors share `SfPathSourceFile` assertions and read `LevelGetPathInfo`. |
| `target.c` | `joystick.c` | `GameSysJoystickInit` loads and copies the button tables; the joystick interrupt uses the binding callback. |
| `sound.c` | `collision.c` | The prototype collision helper at `0x8006D9F4` corresponds to `CollisionGobjUpdatePushMotion`, which calls the detector helpers. `CollisionInit` stays in a mixed block with `SysSoundSetMasterVolume`. |
| `strings.c` | `pickup.c` | `PickupInitData` resets the pickup slots and registers the use-message callbacks beside it. |
| `egsmem.c` | `egsmisc.c` | `EGSListInit` builds the free list consumed by `EGSListAdd` and `EGSListAddToEnd`. |
| `player.c` | `cas.c` | `SYSCasInit` resets the CAS list and delay state. `CASAnimEventCB` has a static prototype counterpart in `cas.c`. |
| `cas.c` | `object.c` | `ObjectTextureAnimationsHack` starts the object group. Object dispatchers use the callback and ambient sound helpers. |
| `object.c` | `sniper.c` | `SniperSetMode` is named in both MAPs and controls scope mode. |
| `sniper.c` | `target.c` | `TargetInitGobj` installs the scoring callbacks, including the prototype `target.c` helper at `0x80031F6C`. |
| `intrface.c` | `weapon.c` | `WeaponUpdate` is the MAP-named dropped pickup update. |
| `weapon.c` | `movement.c` | The five orientation and look-at routines operate on the movement state and frame. |
| `friendly.c` | `pickup.c` | `PickupSetUseMsgText` calls `UseMsgGetItemText` for the item label. |
| `friendly.c` | `strings.c` | `StringTakeAmmoMsg` and `StringMaxedAmmoMsg` both call `StringGetAmmoKind`. |
| `egsframe.c` | `egsdebug.c` | `EGSDebugPrinter` has a prototype `egsdebug.c` counterpart. Initialization and callback registration set the flag and callback read by `EGSDebugAssert`. |
| `egshmd.c` | `egsdev.c` | The MAP-named `EGSDeviceRender` samples frame timing by video mode and calls `EGSDisplayDraw`. |
| `los.c` | `intrface.c` | The interface uses the level-specific NPC callback. `InterfaceForceOff` resets the interface mode, radar lines and slide rows. |
| `npc.c` | `damage.c` | `iDamagePacketAlloc` and `iDamagePacketFree` manage the packet list used by the gas cloud and `DamagePacketUpdate`. |
| `egshmd.c` | `egsdev.c` | `FindFreeCallback` allocates the counter callback slots for its only caller, `EGSDeviceCounterSetPeriodicCallback`. It sits directly before `EGSDeviceRender` in both MAPs. |
| `pickup.c` | `object.c` | The prototype MAP places `LIGHTObjDispatch` among the object dispatchers (`LASERObjDispatch`, `ROTATINGObjDispatch`). Retail keeps it after `ObjectLightSetAlive`. |
| `egsframe.c` | `egsdebug.c` | The prototype MAP places `DoAssertPrint` between `EGSDebugAssertCallback` and `EGSDebugAssert`. Retail keeps the same order. Part 5 of `counterpart_matches` was split so that it can move, and the later parts were renumbered; the unit text is unchanged. |

`UseBeaconUpdate` stays in `pickup.c`. The prototype MAP lists it among the key and bomb use
routines, but retail places it beside the object light code, so the two builds disagree.

`GameCameraRequestModeBit` and `GameCameraRequestJoystickMode` sit in `gamecam.c` with
the mode setters that call them and read `sf_game_camera_control`. This grouping does not
resolve the original file ownership of the camera routines (`config/source_layout.json`).

## Guard normalisation

Four units wrapped many functions in one `#ifdef SF_PS1_MATCHING` block:
`demo_map_matches`, `claude_main_r18_forced`, `egs_frame_b` and `egs_misc_b`. These blocks
were split so that each function has its own guard. The preprocessor output is the same and
every function body is unchanged.

## Function names

Matched functions use their prototype MAP name when the correspondence is proven. Otherwise
they keep an address placeholder (`sub_8001xxxx`) until there is evidence for a better name.
`config/function_name_updates_batch1.json` records 336 later names. Each entry gives its origin:
`prototype_correspondence` or `reconstructed_from_behavior`. It also records a confidence and
the evidence, so a reconstructed name can be replaced if a better source appears. Apply a
manifest with `python tools/apply_function_renames.py <manifest>`; `--check` confirms that no
old name remains. The tool also renames aliases that embed the name, such as `sf_<name>`.
`config/function_name_updates_batch2.json` records three prototype names (`TextSpriteInitialize`,
`FriendlyGobjGetFoundEdge` and `ShadowCalculateProjectionMatrix`) and nine descriptive names
inferred from the text and Friendly callers and bodies.
`config/function_name_updates_batch3.json` records the prototype and demo name
`GameCameraSetModeDeath`, the demo name `DoFadeCallback`, and three names inferred from
the state, camera and targeting code.
`config/function_name_updates_batch4.json` records three inferred names: `StringGetAmmoKind`,
`PickupSuspendUseMessages` and `PickupResumeUseMessages`. Camera dispatch saves pickup IDs
and requests removal with message 19, then requests their return with message 18.
Pinned source and body hashes and the progress reports must then be refreshed and verified.

## Shared layouts

Each matched body is compiled on its own after `sf/recovered.h`, so a layout a body needs must be
declared either inside the body or in that header. Bodies that repeated the PsyQ GTE layouts as
block-scope typedefs now use the shared `SfGteVector`, `SfGteSVector`, `SfGteMatrix` and
`SfTransformVector4` from `sf/recovered.h`. A typedef emits no code, and US, REV1 and regional
output stayed byte-identical. Other repeated layouts, such as health or model views that only
match by size and offset, are left in their functions until their real owner is known.

## Adding a match

1. Put the function in the module that owns its address. Add it to an existing unit, or start
   a new unit with a new marker.
2. Point the function's `source_path` in `config/ps1_matching.json` (or the overlay config)
   at that module.
3. Run the matching build and the checks in [MATCHING.md](MATCHING.md).
