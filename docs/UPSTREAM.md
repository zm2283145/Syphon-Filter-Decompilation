# Upstream source

This project uses [psxports/SyphonFilter-xport](https://github.com/psxports/SyphonFilter-xport)
as its source base, imported from commit
`fd6cfe6512b384fba66d58790814fc4b544c28cb`.

The initial import is in `src/xport/`. Its original MIT license and copyright
notice for Timur Gagiev are preserved in the root `LICENSE` file. Upstream's
icon and other non-source artwork are excluded. The original checkout remains
local and ignored under `reference/`.

The working repository is a GitHub fork under `zm2283145/Syphon-Filter-Decompilation`.
Its history descends directly from the four original upstream commits; the
earlier independent local import history was not published. Existing upstream
source was moved from `src/` to `src/xport/` before applying our source cleanup.
Inherited artwork is removed from the current tree, while the original upstream
commits remain intact. No disc images, extracted assets or original linker maps
are added by our commits.

Upstream is a draft native port, with inferred interfaces, adapters and
unfinished code. Importing or renaming a function does not establish that its
existing C implementation matches the game. New changes distinguish symbol
identity, source-file attribution and implementation verification.

The upstream-first cleanup records 570 address-to-name mappings. Fifteen earlier
names now retain their original leading underscores, and the separate public
`SsInit`/`SpuInit` wrappers have their own identities. The historical migration
names remain in provenance; `current_name` identifies corrected spellings.
See [the cleanup manifest](../config/upstream_cleanup_batch1.json).
Nineteen additional inferred names have independent caller or global-reference
corroboration, or distinctive complete-body evidence. Their confidence and
unchanged backend/ABI status are recorded in
[the subsequent name review](../config/symbol_updates_batch5.json).

Existing global aliases replace 173 equivalent GP address expressions in 67
functions. Two additional address names, `gCASJoystickGobjID` and
`pEGSMathIdentityMatrix`, have paired prototype/retail reference evidence.
These aliases introduce no storage and do not establish original C declarations.
The linker map supplies no original local variable names.

Source layout is recorded separately from function naming. Of the first 68
definition moves, six had direct path evidence and 62 followed name prefixes.
The later cleanup moves 21 complete existing bodies into 13 modules using
filename and line arguments in reachable assertions within reviewed original
function bounds. Those bodies remain unverified upstream C. Thirty-five known
relative paths are a lower bound on the original tree.

The cleanup also repairs two existing cross-file helper calls by exposing their
sole definitions and adding exact declarations. It retains both helper bodies
and their owners. The entire C function-body multiset is preserved under the
explicit identifier, equivalent-address and linkage changes. These edits add no
matching bytes; exact compiler and behavior verification is recorded separately.

The subsequent reuse batch verifies 13 existing upstream algorithms against
complete prototype and retail functions, adding 736 exact bytes. Dedicated
ordinary-RAM accessors use the existing guest-pointer owner. Three unlisted
duplicate definitions were removed after retaining the compiled canonical
owners, including the corrected five-argument line-builder interface.
See [implementation lineage](../config/upstream_named_reuse.json),
[compiler audit](UPSTREAM_COMPILER_AUDIT.md) and
[source census](UPSTREAM_SOURCE_CENSUS.md). The other raw compiler candidates
remain separate from verified matching progress.

`src/main/` and `src/overlays/` contain newly authored C reconstructions that can be
tested independently against locally supplied executables. The full port still
requires upstream's separate xport runtime and an appropriate Windows SDK.

## Prototype counterpart reference

The prototype-counterpart routines (the `counterpart_matches` and
`counterpart_letterbox` compiler units in `src/main/`) are
reconstructed from the US retail executable, with prototype and demo map names
used only as naming evidence. MrSapps'
[UnfilteredSyphon](https://github.com/MrSapps/UnfilteredSyphon) (upstream
commit `8950f27`), a matching decompilation of the November 1998 prototype, may
be consulted and adapted as a reference for these routines. Its author gave
permission for this use (via Discord, per the repository owner). Commits that
draw on it credit it. Every routine is accepted only when it is byte-exact
against US retail, and prototype matching is not a target.

The US MAIN callback `sub_80031858` adapts the signed aim step and counter
from MrSapps/UnfilteredSyphon `8950f27`, `src/main/target.c:func_80032304`,
in the team's retail draft. `TargetInitGobj` installs it in the modifier
table consumed by `TargetCalcProb`. An empty compiler barrier separates the
profile reload from the maximum read, so the 192 bytes count as forced C.

`sub_8004A55C` uses Claude's `v62r` retail movement draft and the
`MovementTurnTowards` and `MovementValueArctan` helper pattern from
MrSapps/UnfilteredSyphon `8950f27`, `src/main/movement.c:func_8004B058`.
US retail passes the original movement pointer as a second argument and
uses different action tests. The mask local and empty block barrier in
`sfFeHolding` make the 1,456 bytes forced C. The host keeps its void forwarder.

The US first-tick edge-grab callback `sub_8006F288` adapts the geometry in
MrSapps/UnfilteredSyphon `8950f27`, `src/main/collision.c:CollisionGobjSetModeEdgeGrab`,
with the XZ determinant from `src/main/friendly.c:FriendlyInsideEdge` and the
team's jump draft. Retail registers the callback separately, preserves the
same-slot target and records the bone start on success. The projection locals,
height representation copy and const factor reads make the 1,424 bytes forced C.

`sub_800246C0` completes the team's round 233 jump draft using the state
transitions and speed calculation from MrSapps/UnfilteredSyphon `8950f27`,
`src/main/player.c:func_800265FC`. Retail action 24 selects animation 50
through `D_80106684`; INIT installs `0x80103FA4`, whose frame 10 calls
`PlayerJumpCASAnimCB`. Player creation runs `InitPlayerCollision` before
`PlayerCASInit`, installing the state required on a successful projection.
`EGSMathFIXDiv` saturates at zero speed. The packed snapshot and projected
velocity temporaries make this 1,408-byte provider forced C. The four-word
host transport, existing Data and SDK bindings receive no additional credit.

`sub_8003D100` completes Claude's v55k radar draft using the scale helper
and scheduling notes in MrSapps/UnfilteredSyphon `8950f27`,
`src/main/interface.c:iRadarScale` and `func_8003D76C`. The row-zero block,
four matrix and three translation self-copies, box snapshot and packed
point view make these 2,204 bytes forced C. The scale row and translation
reuse existing Data. The six NPC slots use the retail add/remove contract.

`sub_80097F98` combines the team's `q9` nested face layout and `codex130b`
corner writes with the existing `game_batch20.c` transport. The repeated
offset local makes the 868 bytes forced C. The host transport and the
three scratch views receive no additional credit.

`InterfaceSetup` adapts Claude's `v57z4` and MrSapps/UnfilteredSyphon
`8950f27`, `src/main/interface.c:InterfaceSetup` and `iRadarOrigin`.
INIT calls the US routine at `0x8003B320`. Separate icon byte offsets,
the origin helper's 16-byte frame block, depth pointer expressions and
loop locals make its 2,656 bytes forced C. The setup views include the
same meter origins, slide coordinates and zoom bars used by the update
routines; no overlapping storage receives additional Data credit.

`AnimateProcess` (`0x8007E314`) uses the team's `g14` and `game_batch20.c`
with MrSapps/UnfilteredSyphon `8950f27`, `src/main/animate.c:AnimateProcess`.
US retail adds a left-hand edge-grab update and changes the pause tests.
The two `SF_SPAD_CALL1` invocations, local snapshots and indexed aim-request
view make the 916 bytes forced C.

Its pose callee `sub_8007F650` (2,168 bytes) follows `func_8007E650` in
MrSapps/UnfilteredSyphon `8950f27`, `src/main/animate.c`, used with the
author's permission. The US row keeps that function's six empty loop levels and
unused vector, and names the paused pass after its `AnimateProcess` caller.
It also uses struct assignment instead of a byte copy. The row counts as forced C.
`RotMatrixYXZ` writes only rotation, and `EGSFrameSetRotationMatrix` reads and
restores translation Y. See [why that read is defined](BYTEMATCH.md#us-aim-pose-helper-at-0x8007f650).

The contact projection `sub_8007159C` (3,288 bytes) takes its contact
layout (normal at 0x44, push at 0x68, weight at 0x78) from `CollHit` in
MrSapps/UnfilteredSyphon `8950f27`, `src/main/collision.c`, used with the
author's permission. That project still keeps the function, its
`func_8007112C`, as assembly; the C was reconstructed from US retail. The
row counts as forced C. See [the zero-contact copy](BYTEMATCH.md#us-contact-projection-at-0x8007159c).

`sf_math_linear3_provider` (`0x800DA628`, 3,100 bytes) adapts the elimination
in MrSapps/UnfilteredSyphon `8950f27`, `src/main/egsmath.c:EGSMathINT_Solve3LinearEquationsIn3Unknowns`.
The team's `game_batch149.c:sub_800DA628` supplies the US six-permutation
pivot search and signed rescaling. Conditional row wrap instead of modulo
three is disclosed as forced C. Only the US PS1 provider is credited; the
2,700-byte prototype at `0x800D43B4` differs. The host adapter, caller and
scale helper retain their existing ownership.

`ParticleUpdateTaser` (US `0x8004D5C4`, 3,116 bytes) adapts Claude's
`put15` draft and MrSapps/UnfilteredSyphon `8950f27`
`src/main/particle.c:ParticleUpdateTaser` with permission. The US line
update shares the tick sample with brightness, reuses the wave and color
locals for projected depth, and keeps the signed group bias separate.
Those shaping locals, far and promoted argument aliases and runtime
offsets are reported as forced C. The 16-byte zero vector at `0x80011F60`
is already owned by MAIN Data; the function adds Code only.

`sub_80079AFC` (US GobjCollideLoop, 2,464 bytes) adapts the team's
`src/xport/game_batch4.c` and, with permission, MrSapps/UnfilteredSyphon
`8950f27` `src/main/gtegeo.c:GobjCollideLoop`. US uses projection 50,
a ten-box assertion threshold and class-specific temporary bounds. Both
passes use the front hit record despite the separate back owner store.
INIT links visible runtimes and stamps animation IDs; collision flags are
enabled through the owner's animation. NPCGobjInit uses PlayerCASInit
except for class 60, whose PARK2 handler calls BossCASInit. Forced C:
the position snapshots, separate hit slots, bounds alias, record offsets,
four empty scheduling barriers and volatile origin Y store retain US code
generation. The matrix and constant bindings add no Data credit.

`sub_8001F1B8` (US camera shake, 2,388 bytes) adapts the C portions of
MrSapps/UnfilteredSyphon `8950f27`, `src/main/gamecam.c:func_8001EF10`,
with the author's permission, and the team's `game_batch12.c`. The distance
block uses Claude's matched `sub_80088EFC` magnitude pattern with widened
negation, not the prototype's handwritten assembly. The shake slots and
signs follow `GameCameraShakeStart` and `sf_game_camera_control`. Vector
temporaries, two volatile Y reads, an empty keep-live barrier and the
shifted vibration scale make this forced C. No physical registers are pinned.

The MOVIE counterpart files use the same MrSapps/UnfilteredSyphon `8950f27`
reference. `MovieOutCallback` continues Claude's retail draft at `0x8013DF00`.
Its two empty compiler barriers keep the output-index read before the slice
address calculation. The 284 bytes count as forced C, not as part of the
LIBPRESS routines called by the decoder.

US `sub_8006CB74` uses the team's `game_batch66.c` and, with permission,
MrSapps/UnfilteredSyphon `8950f27`, `src/main/sound.c:SysSoundPlayRandXA`.
The prototype supplies the 32-entry list and options array. Retail reads
the sentinel first but selects among at most four IDs, passing the source
object through to `SysPlayXA`. The IDs are read-only; only the mask changes.

The six MAIN, five CATACOMB, seven PARK2 and one SUBWAY3 tables referenced
by the retail selector and its wrappers start with a zero mask and at least
one ID. A pick with two or more choices leaves another choice; the last
pick resets the mask after playback. The no-repeat wrapper at `0x8006CD10`
checks its disabled mask before forwarding. PARK2's `Park2TriggerLinkedBlast`
actually calls `0x8006CB74` directly with the 68-byte `0x80148DFC` table,
not that timed wrapper. The two PARK2 source views now use the direct name;
their linked bytes and overlay credit are unchanged.

The US inline MAIN data definitions use the supplied prototype `SIPHON.MAP`
labels and retail references documented in `docs/BYTEMATCH.md`. The display
block also matches the supplied prototype at `0x800CDAAC` for 84 bytes.
MrSapps/UnfilteredSyphon `8950f27`, `src/main/egsdisp.c` (used with permission),
corroborates the sort workspace pointer, emergency return word, packed shifts
and ambient color. Only the US retail placements earn Data credit.

US `sub_80050AB0` (ParticleFireWaveDeath, 620 bytes) adapts Claude's SF1
particle draft and MrSapps/UnfilteredSyphon `76bbd94047fd53b2305913c595bc5d4eaef1b256`,
`src/main/particle.c:ParticleFireWaveDeath` (used with permission). The display
camera's first field points to its frame, as corroborated by `CameraGetDisplay`
and the particle update. This typed access resolves the flag-store scheduling
difference without register hints or assembly. The prototype MAP names the
counterpart at `0x80051504`; only the US retail function is credited.

US `sub_800426A0` (2,540 bytes) uses `src/xport/game_batch7.c` and
MrSapps/UnfilteredSyphon `76bbd94047fd53b2305913c595bc5d4eaef1b256`,
`src/main/interface.c:InterfaceModeNightvisionAnimate` (used with permission).
The frame corners, signed ruler coordinates and zoom progression use the
updated source with unsigned coordinate packing and the project's retail
sprite and display interfaces. `D_80115F44` and `gMultiTextures[76]` are
already compiled Data. The adjacent scope routine remains separate.

US `sub_8003EE3C` (1,204 bytes) adapts Claude's cursor draft and the permitted
MrSapps/UnfilteredSyphon `76bbd94047fd53b2305913c595bc5d4eaef1b256`
`src/main/interface.c:InterfaceTargetCursorDrawSmall`. The display projection
and shared extent follow that source; the retail caller supplies a third
argument for the model-dependent depth clamp.

US `sub_8003DB64` (1,904 bytes, forced C) adapts `src/xport/game_batch11.c`,
Claude's HUD draft and the permitted MrSapps/UnfilteredSyphon
`76bbd94047fd53b2305913c595bc5d4eaef1b256`
`src/main/interface.c:InterfaceMetersUpdate` and `iBlendColor`. The shared
meter edges, five-pixel clamps and danger pulse use the retail display and
text bindings. Empty constraints and shaping locals preserve register and
stack layout; no instructions are embedded. The four label pointers are
existing Data, and the host alias `SfInterfaceUpdate` adds no second credit.

US `sub_80041830` (3,696 bytes, scope animation) adapts
`src/xport/game_batch4.c`, the team's scope draft and
[MrSapps/UnfilteredSyphon](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/interface.c)
`InterfaceModeScopeAnimate` with the author's permission. The two ruler
loops use the project's view fields and packet layouts. The second packs
signed halfword tick positions with an unsigned shift. The US compiler
produces the full function and the separate 48-byte switch block at
`0x80011D20` without register constraints. The switch block already belongs
to `D_80011D20` in the data ledger.

US `sub_80036A1C` (5,756 bytes, joystick look and camera update) uses the
team's input draft and the author's permission to adapt
[MrSapps/UnfilteredSyphon](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/joystick.c)
`iJoyLookStick`, `JoyBitMask` and the signed angle and speed formulas.
The US version uses different camera modes, controller mappings and
stillness tests. Its final camera limits use the existing retail data
objects `D_80011440` through `D_80011480`. The [forced C
classification](BYTEMATCH.md#us-joystick-look-at-0x80036a1c) documents the
compiler-dependent choices.

US camera collision at 0x800959EC (3,356 bytes) adapts the team's
camera sweep draft and the GameCamCollide routine from
[MrSapps/UnfilteredSyphon](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/gamecam.c)
with the author's permission. The retail version queries the primary
object and two mode fields on entry, caps the second-pass radius at 120
and tests edge length with EGSMathFIX_VectorModulus. See the
[US evidence and forced C classification](BYTEMATCH.md#us-camera-collision-at-0x800959ec).

US `sub_800CB250` (468 bytes, display camera creation) adapts the team's
draft and the permitted
[MrSapps/UnfilteredSyphon](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/egsdisp.c)
`EGSCameraCreate`. The US call passes the signed camera slot in the
unused second argument of the frame allocator. See the [US call-site
checks and forced C classification](BYTEMATCH.md#us-display-camera-creation-at-0x800cb250).

US `sub_8001B584` (4,604 bytes, camera mode application) adapts
`GameCameraApplyMode` from [MrSapps/UnfilteredSyphon gamecam.c](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/gamecam.c)
with the author's permission. The US routine uses 168-byte views and a
different angle selection for modes 6–9. See the [US camera packet checks](BYTEMATCH.md#us-camera-mode-application-at-0x8001b584).

US `sub_80096A90` (5,192 bytes, detector contacts) builds on the team
contact draft. We used `CollisionDetectorCollideFaces` from
[MrSapps/UnfilteredSyphon collision.c](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/collision.c)
with the author's permission to compare the face and vertex loops.
The US routine tracks separate endpoint tolerances and checks existing
contacts before collecting a new one. See the [US caller and frame
checks](BYTEMATCH.md#us-detector-contacts-at-0x80096a90).

For US `sub_80052448` we compared the team draft with `ParticleRangeMask`
in [MrSapps/UnfilteredSyphon particle.c](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/particle.c)
with the author's permission. The US reconstruction declares the GTE
output correctly through the existing project macro and returns the
constant observed in retail directly. See the [single approved GTE
site](BYTEMATCH.md#us-pane-particle-range-mask-at-0x80052448).

US `NPCTakeShot` (`0x800630C0`, 2,084 bytes) combines the team's `r9b05`
and `src/xport/game_batch11.c` drafts with `NPCTakeShot` in
[MrSapps/UnfilteredSyphon npc.c](https://github.com/MrSapps/UnfilteredSyphon/blob/76bbd94047fd53b2305913c595bc5d4eaef1b256/src/main/npc.c),
used with the author's permission. `D_8010C8C4` and `SfNpcSlotTimers`
retain their existing storage owners. See the [US target-ID and CAS
invariants](BYTEMATCH.md#us-npc-shot-handler-at-0x800630c0).
