# SF1 MAIN matching: resume notes, 2026-12-07

These notes track resumed SF1 US-retail MAIN matching rounds and preserve the earlier stopped-session history.
Acceptance is still exact US retail bytes only. ByteMatch metadata must stay honest, and no forcing
constructs are allowed: no empty asm barriers, no dummy, steering or padding locals, no register
hints, and no `volatile` on ordinary variables.

## Published baseline from the earlier handoff

- Last matching batch: round 93 (see "Resumed rounds"). Batch 29 was 270214a.
- MAIN exact code: 474,472 / 817,844 B.
- For the current published checkpoint, inspect GitHub `main`; entries below also record locally verified rounds waiting for publication.
- Batch integration appends to `src/recovered/demo_map_matches.c`. Routines that used
  MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation
  credit it in their comments and commit messages.

## Resumed rounds

- Round 30 added sub_8002E55C (the former near miss), sub_800669B4, sub_800669F4, sub_80016B98,
  GameSysEOL, sub_80016CE4, GameSysGetYRotationFromZ and GameSysRestartLevel (8 routines,
  1,012 B). MAIN exact code is 382,376 / 817,844 B.
- sub_8002E55C matched once the object parameter carried the record view, through casts at its
  uses. A typed local copy of the parameter costs one extra `move`.
- The former 348-B "sub_800669B4" inventory span and the 412-B "sub_80016B98" span each cover
  several functions. Both are now split at their real starts.
- Round 31 added sub_80090490, SndSysCheckXADoneCallback, sub_8006C204, sub_8006C280,
  sub_8006C2E4, ParticleSparkFence, ParticleElectricalSparkShow, ParticleElectricalSparkHide and
  ParticleElectricalSpark (9 routines, 1,280 B). MAIN exact code is 383,656 / 817,844 B.
  The 0x8006C1A0 and 0x80051684 inventory spans were each four functions.
- Rounds 312 and 313 resolve the former host splits inside InterfaceUpdate and
  LevelAddingObjectiveInstruction using the dispatch table and SUBWAY timer.
- Round 32 added sub_8003F2F0, sub_8003D99C, sub_8002E390, sub_8001FB0C, sub_80030CC8 and
  sub_80089440 (6 routines, 2,512 B). MAIN exact code is 386,168 / 817,844 B. All six have
  same-size prototype counterparts, which makes size-matched MAP neighbours a good next queue.
- sub_8001FB0C and sub_80030CC8 store a 16-byte block into a smaller scalar local, as the
  original does, overrunning the saved-register slots. That unparks sub_80030CC8.
- EGSDebugPrinter (0x800DDB94) stays parked: its dev-kit `bgez $29` test needs a `$29` register
  variable plus an empty asm barrier. EGSDebugAssertCallback (12 B at 0x800DDBDC) shares its
  inventory span.
- Round 33 added sub_80024FFC, sub_800732D8, sub_80032784 (prototype TargetInitGobj) and
  sub_800358DC (4 routines, 2,172 B). MAIN exact code is 388,340 / 817,844 B.
- sub_80024FFC returns 1 from its activity check when the runtime pointer is null. A
  branch-normalized compare hid this, so check raw branch targets as well.
- sub_8003BE84 (556 B, radar blip colour) is parked. Everything matches except an unexplained
  unused 8-byte slot at sp+24..31 in retail's 48-byte frame. sub_800938CC is parked for the same
  reason, with a 16-byte slot.
- Round 34 added sub_800876F0 (text glyph lookup), sub_8004B20C and sub_8004AE84 (movement.c)
  and sub_80035F4C (joystick local/world transform) (4 routines, 3,340 B). MAIN exact code is
  391,680 / 817,844 B.
- sub_80035F4C only scheduled its parameter copies like retail once its pointer parameters were
  typed as 16-byte vector structs rather than cast from untyped pointers.
- The new SfTextGlyphsUpper access view overlaps the tail of the older 44-byte
  SfStreamSourceFile view (string plus a 16-byte word block). Neither view claims data bytes.
- Round 35 added sub_80087208 (typewriter text reveal), sub_8006DAE0 (collision detector follow
  update) and sub_8001E350 (game camera orbit placement) (3 routines, 2,540 B). MAIN exact code
  is 394,220 / 817,844 B.
- sub_80087208 only lays out its reveal blip like retail with separate SysPlaySong calls in
  if/else arms; a ternary channel argument does not match.
- sub_8001E350: retail inlines the prototype's angle-to-direction helper. The per-function
  matcher compiles only the routine body, so a file-scope helper is not visible. An inner block
  that takes the helper's two pointer parameters as locals matches. A nested auto inline function
  adds an 8-byte frame shift.
- Round 36 added sub_8001E8A4 (game camera cut) and sub_8003E984 (target cursor line layout)
  (2 routines, 2,580 B). MAIN exact code is 396,800 / 817,844 B.
- sub_8001E8A4 calls sub_80020258 on the scratchpad stack through SF_SPAD_CALL0.
- sub_8003E984 reads gCamera absolutely (`--absolute-externs=gCamera`, `--expand-div`). Its
  depth clamp only allocates like retail when the depth has its own named local.
- Round 37 added sub_80020A8C (camera request add), sub_80020BC0 (camera path follow),
  sub_80020F48 (camera path track) and sub_8001B224 (camera relative move), all gamecam.c
  (4 routines, 2,816 B). MAIN exact code is 399,616 / 817,844 B.
- sub_80020BC0 only allocates like retail (view in $16, player in $17, &m recomputed for
  RotMatrixYXZ) when the angle-to-matrix step is a nested auto inline helper. The helper must
  take svec from the caller, and svec/d/dir must be outer locals, so it adds no inline frame.
- sub_8001B224 only schedules its first side multiply like retail once its input and output
  parameters are typed as vector structs rather than int pointers (gcc 2.7 struct/scalar
  aliasing).
- `local/proto/cand_scan.py` style queue: unmatched MAIN routines with a same-size prototype
  counterpart between ledger anchors. All three listed in round 38 were matched in round 39;
  rerun the scan to replenish.
- Round 38 added SfCASNotify_80029924 (CAS queue notify, cas.c func_8002AD98), FriendlyInit,
  sub_800520B0 (prototype ParticleBuildGlass) and sub_8009498C (prototype
  ShadowCalculateProjectionMatrix) (4 routines, 3,580 B). MAIN exact code is
  403,196 / 817,844 B.
- SfCASNotify_80029924 only spills its list parameter first when the body uses the parameter
  through casts instead of a typed local copy. The same holds for sub_8009498C's output matrix.
- sub_8009498C's axis/plane constants are existing .rdata objects (D_80013554..D_80013594)
  owned by src/data; bind them as access views (extern __asm__ names), not as function rodata.
- Converting a routine that has a host draft stand-in in src/recovered (main_a_retail_state.c)
  needs the stand-in moved to tools/host_compat/main_b_calls.c, otherwise matching.py stops
  with "Duplicate C function".
- Round 39 added sub_8007EFD0 (prototype AnimateGobjElectrocute), EGSDisplayHAnimate and
  sub_8001A0A4 (camera.c func_80019B20) (3 routines, 5,256 B). MAIN exact code is
  408,452 / 817,844 B.
- sub_8007EFD0's six saved/working frame matrices are separate 32-B symbols in retail; an
  array global lets gcc CSE the element addresses (54/416 words).
- EGSDisplayHAnimate is exact only when the body uses the object parameter through a cast
  (a scoped SF_HA_OBJ macro), not a typed local copy; the copy moves `li $7,32767` ahead of
  the `$21` parameter move (445/448 words).
- Round 40 added MovementGobjUpdatePosition and FriendlyGobjGetReferenceY (prototype
  movement.c and friendly.c names; 2 routines, 2,112 B). MAIN exact code is 410,564 / 817,844 B.
- MovementGobjUpdatePosition's fixed-point-to-int conversions differ in polarity: the X term is
  written `x < 0 ? -(-x >> 12) : x >> 12` and Y/Z as `x >= 0 ? ... : ...`; the zero vector is the
  0x80011F30 template. Its host stand-in moved to tools/host_compat/main_b_calls.c.
- FriendlyGobjGetReferenceY uses -212 in retail, where the prototype used -0xD0.
- The probe harness keeps only the function text, so file-scope macros vanish; expand them
  into the body (sub_8001A0A4's spring copies) or define them inside the function.
- Round 41 added sub_800283E0 (prototype cas.c func_80029838), sub_8006FC48 (collision.c
  func_8006F810) and sub_800CBF44 (egsdisp.c EGSAnimHMDLink): 3 routines, 1,600 B. MAIN exact
  code is 412,164 / 817,844 B.
- sub_800283E0 needs one shared result variable, set to 0 just before the flags read and
  returned on the late failure paths; returning constants folds the tail into `sltiu`.
- sub_8006FC48 reads the collision flags at +404 in retail; the prototype used +420.
- sub_800CBF44's prologue schedule depends on declaration initializers (root from the anim
  frame, then the HMD pointer); assigning root in a statement reorders the prologue.
- Round 42 added sub_800938CC (prototype shadow.c func_800916CC) and sub_80094668 (shadow.c
  func_80092468): 2 routines, 940 B. MAIN exact code is 413,104 / 817,844 B.
- sub_800938CC's 48-byte local area is a 44-byte texture record (12-byte header, GsIMAGE and
  a trailing int32), so no spare local is needed. It needs `--absolute-externs=gCamera`.
- sub_80094668 keeps main_b.h's signature and needs
  `--absolute-externs=gCamera,gSniperMode,gSniperCam`; its callees sub_80093AC0 and
  sub_800937DC are bound as external functions.
- Round 43 added ParticleUpdate (0x80055F60, prototype particle.c ParticleUpdate): 1 routine,
  1,500 B. MAIN exact code is 414,604 / 817,844 B.
- ParticleUpdate's inventory span ends at a separate 12-byte byte setter at 0x8005653C
  (`sb $5, gp+3686`), now a flagged boundary. Round 308 corrects the start and the breath flag load below. The camera
  height uses builtin `abs()` (`move; bgez; negu`), `--absolute-la` gives the lui/addiu
  `&SfParticleViewMatrixRef`, and the overlay breath entries bind as SfOvlEntry_8014AB64/AC70.
- Round 44 added sub_80093AC0 (prototype shadow.c func_800918C0, the sniper-outline
  projector): 1 routine, 2,984 B, plus its 164-B rodata at 0x800134B0. MAIN exact code is
  417,588 / 817,844 B.
- matching.py compiles only the function text, so file-scope typedefs are not visible. The
  struct types live in the body, the parameters stay `void *`, and body-local `#define`
  casts name them. Typed locals copied from `void *` params reorder the prologue arg moves
  (735/746), while the cast macros give retail's order.
- Round 45 added sub_80044870 (interface flicker, prototype func_800454B8) and
  CollisionPhysicsGobj_DetectorMotion (0x800734E4): 2 routines, 1,748 B. MAIN exact code is
  419,336 / 817,844 B.
- sub_80044870 tests the interface mode with nested `!=` ifs; `||` and `switch` both fold into a
  range test. DetectorMotion differs from the prototype only in that retail drops the
  static/kinetic coefficient presets and uses a 0x1981 kinetic threshold, and `hold` is at +44.
- A wider counterpart scan (`local/proto/cand_scan2.py`, `simrank.py` and `forcescan.py`, local
  only) pairs near-size prototype routines and flags prototype C that relies on forcing.

- Round 46 added sub_800340AC (target-surface sampler, prototype target.c func_80034D24) and
  HotboxCallback (0x800830AC): 2 routines, 2,000 B. MAIN exact code is 421,336 / 817,844 B.
- sub_800340AC adds a flag-byte test before the polygon size word (`data - 1` for quads,
  `data - 12` otherwise, bit 0x40) and keeps the loaded data pointer in a local; `rand() %
  count` needs `--expand-div`. HotboxCallback differs from the prototype in the fence level
  test (levels 14 and 15), separate climb up/down actions (0x35..0x38, no printf) and passing
  the box as SysPostMessage's fifth argument; its globals are absolute (`--absolute-externs`)
  through `__asm__` aliases. The batch adds gElectricFenceFlag (0x80116A3C) and the external
  GameCameraSetModeFixed (0x8001CC64).

- Round 47 added sub_8008836C (friendly ground probe, prototype friendly.c func_80087088) and
  InitBxv2 (0x80076630, converted from a callee binding; its host stand-in moved to
  tools/host_compat/main_b_calls.c): 2 routines, 1,892 B. MAIN exact code is 423,228 / 817,844 B.
- sub_8008836C drops the prototype's face flag-bit test and keeps its dead first `pos` copy
  (retail stores it too). InitBxv2 takes a fourth u8 argument: retail replaces the prototype's
  inner 666 case with an optional 160-unit raise of max Y and picks the Y axis when max Y is 166.
- Round 48 added sub_8002E6F4 (object explosion kick, 1,028 B, with its 64 B {velocity, spin} rodata table), sub_80038AB4 (joystick controller update, 872 B) and sub_80027E50 (CAS animation event callback, 1,140 B); 3,040 B, all clean first-structure ports from UnfilteredSyphon counterparts.
- Round 49 added GameCameraUpdateLeadAndWatchOffsets (0x8001D5AC, 888 B) and GameCameraInit (0x8001FCC4, 1,084 B, 32 B rodata initialiser), reconstructed with UnfilteredSyphon orientation (1,972 B).
- Round 50: sub_80088770 (0x80088770, 860 B; friendly ground snap, prototype counterpart func_800874C0) reconstructed from US retail with MrSapps/UnfilteredSyphon as orientation.
- Round 51: sub_80029048 (cas.c func_8002A4A0 counterpart, CAS layered sequence start, 1,888 B); retail checks the player via gPlayerOffset and installs sub_80027E50 as the event handler. MAIN 435,468.
- Round 52: sub_80044008 (interface.c func_80044AC0 counterpart, sniffer/infrared targeting overlay step, 1,912 B); retail adds an early interface-mode return, cue songs and a below-zero close path. New data global SfSnifferSpareStrings (0x8010DEB0, 12 B). MAIN 435,468.
- Round 53: sub_8006F8C0 (collision.c func_8006F4BC counterpart, post-collision fall classifier, 688 B); retail uses a 704 fall threshold, a -0x11F9A vertical-speed limit and a nested supported/grabbing branch. MAIN 435,468.
- Round 54: sub_800362C4 (joystick.c func_80036D24 counterpart, CAS joystick movement step with inlined next-angle and angle-to-matrix, 1,880 B); new global SfJoyZeroVector 0x80011450. MAIN 435,468.
- Round 55: no publication; sub_8003D100 parked (see Parked).
- Round 56: sub_8004308C (interface menu func_80043B04 counterpart, menu sweep and tick lines for interface mode 4, 3,964 B); two 25-entry jump tables at 0x80011D50 (204 B, flagged 4-byte unowned alignment pad). New globals SfMenuSweepPolys 0x80115F34, SfMenuSweepLines 0x80115F38 and SfMenuSweepQuads 0x80011BB0. MAIN 439,432.
- Round 59: TargetAcquire 0x8003320C (740 B; retail adds the 0x1000000 NPC flag, the model-class-55 check and the weapon 18/21 branch), NPCInitSlot 0x800654F4 (1,024 B, `--absolute-la`; retail adds the curPoint-0 facing call) and sub_80075E80 (retail-only hotbox sweep, 280 B). New globals SfNpcTargetSlots 0x8011CF28, SfNpcMoveSlots 0x8011D438, SfNpcPathCtrlSlots 0x8011DE28 and SfNpcSlotTimers 0x8011E638. MAIN 441,476.
- Round 60: PlayerUseCAS 0x80025204 (1,712 B; two jump tables at 0x80010D20, 196 B, flagged 4-byte unowned alignment pad; the teleport id parameter is 16-bit), SniperShoot 0x80030684 (1,588 B; retail checks weapon 16 first and drops the weapon 6/7 radius damage), TextAddString 0x8008582C (372 B) and TextAddStringMulti 0x800859A0 (868 B). The old sub_8008582C inventory entry covered both text routines; it is now split. sub_80025204 is kept as an address alias. New globals SfData_801193F0, SfWord_8010C398 (field view in gWeaponInfo), SfWord_80116B0C, SfWord_80116938 and SfHalf_80116A20. MAIN 446,016.

- Round 61: iTextAddStringCommon 0x8008507C (1,816 B, the string builder behind the TextAddString family; demo SIPHON.MAP name at Textstrlen+0x58, unnamed prototype counterpart 0x80083F1C). Retail caps strings at 40, retries the glyph run once from slot 0 with a backward live-node scan, walks the text by pointer and stores the caller glyph set before the allocation loop. The window and glyph parameters stay `void *` and are cast at each use, since a local copy changes the prologue order. sub_8008507C is kept as an address alias. MAIN 447,832.
- Round 62: MovementAddGobj 0x800489F8 (120 B; returns 1 when added, 0 when null, without a movement block or already linked) and TargetAcquireCAS 0x80032A1C (396 B, `--absolute-externs`; retail posts the no-target status text only when the target id is negative). New access views SfHalf_80115EAA, SfByte_80115EAD and D_80116314. MAIN 448,348.
- Round 63 (8 routines, 2,504 B): GameSysJoystickInit 0x80034A58 (424), DamageKillAllPeople 0x8006A398 (288), iSndXACB 0x8006C440 (432; retail drops the prototype -3 case and refreshes the volume/pan while still playing), SysPlayXA 0x8006C620 (428; demo MAP name; the direct-play branch shares one id store tail, so the source keeps `source` as `void *` and selects the id with a conditional), UseMsgUpdate4FlashlightChange 0x8008C720 (292), plus unnamed sub_8006A330 (104), sub_8003E6E0 (412) and sub_8008C6A4 (124). sub_8008C10C is now an unverified external dependency. MAIN 450,852.
- Round 64 (5 routines, 2,516 B): iSysDisplayWindows 0x80014B3C (436; demo MAP name), TextUpdate 0x80086830 (444), NPCPickHostageTarget 0x80056D40 (460; the hostage-info base is reloaded into a local after the CAS call), plus retail-only sub_800952A4 (448, polygon edge test) and sub_80094DEC (728, movement bounding box). sub_800865EC and sub_800869EC are new unverified external dependencies. MAIN 453,368.
- Round 65 (5 routines, 2,600 B): SysStopMovie 0x8001629C (528; previously parked on overlay binding, now solved by binding the MOVIE close entry as SfOvlEntry_8013E8F4; callers and the host stub renamed from sub_8001629C), TextActivateAllWindows 0x80084E18 (524), plus retail-only sub_8003129C (492, aim/sway timer; the mode bit must be computed as a `!= 0` comparison), sub_8006D408 (520, excite-song scheduler) and sub_80071384 (536, object physics step). sub_8006ED44 is a new unverified external dependency. Deferred: sub_80035D58 (stack struct copy with bitfield clears), sub_80038098 (soft-float compare with tangled branches). MAIN 455,968.

## Parked (blockers recorded)

- sub_800950C4 (480 B, motion-offset update through EGSMathFIXMul/FIXDiv): best 117/120. The only remaining difference is that retail stores the first else-branch EGSMathFIXDiv result (`sw $2,48($29)`) in the second call's delay slot; struct, array and block-scoped vector shapes all keep it before the call.
- TargetShoot 0x8003352C (2,944 B): best is size-exact with 3 residual hunks. Retail puts the canHit parameter copy (`move $30,$5`) in the recoil-branch delay slot. Two shared `return 0` paths (victim is the player, and after the NPC-miss damage) cross-jump to the tail at 0xB20 in retail but to 0x570 in every source shape tried, including `goto` to a shared label, if/else recoil, init reorders and chained conditions.
- sub_8003D100 (2,204 B, radar blip update): best 534/551 (size exact). The remaining
  differences are scheduling only (the scale load hoisted above the prologue saves and the
  row copy order); the prototype C gets them only with `do { } while (0)` barriers and
  self-copies, which is forcing.
- InterfaceSetup 0x8003B320 (2,656 B, prototype interface.c InterfaceSetup): best 347/664 with
  size and frame (144) exact, under `--absolute-la` (`&gInterfaceWindow` is an absolute `la`)
  and file-scope inline radar-origin helpers that return the XY union by value. Two blockers
  remain. Retail strength-reduces the icon-descriptor offset (`i*2`) as its own induction
  variable, re-adding the table base and keeping `i`; about 15 indexing forms never reproduce
  that. Retail also puts the origin locals at sp+64/68 with an unused 16 B gap before the
  spill slots, while every helper layout tried puts a call temporary or helper frame first.
  The frame size also swings with the inner-loop shape. Retail-only additions (bomb position
  reset, radar colours, NPC arrow and cursor link clears, multi-texture reset) are all
  reconstructed. New globals planned: SfInterfaceCameraOrigin, SfInterfaceBackdrop,
  SfRadarTextSprites (0x8011B530), SfSniperBarPolys (0x8011C498) and SfInterfaceBoxPolys
  (0x8011B4A0); the last three overlap existing data symbols and need overlap allowances.
- sub_8006DDEC (632 B, prototype collision.c func_8006E0BC counterpart): 158/158 instructions
  match apart from the frame. Retail reserves 88 B with the vector at sp+16 and a 32 B
  dead region at sp+32..63 that nothing references (two unused 16 B vectors). Nested `auto
  inline` helpers do not reproduce it, and unused locals would be forcing.
- 0x8001B584 (4,604 B, prototype gamecam.c func_8001B000): not attempted. The prototype C is
  itself non-matching (guarded INCLUDE_ASM fallback with hand-written asm windows and
  register pins).
- sub_8004A55C (1,456 B, prototype movement.c func_8004B058 counterpart; retail adds a
  second argument, a joystick-mode gate, a CAS 51/107 crouch choice and inlines the arctan
  turn): own reconstruction `v62` reaches 1,452 B with every instruction matching except the
  crouch predicate. Retail keeps the 0/1 flag in `$a1` and copies it to `$v0` before the
  test (`move $2,$5`). Int-typed forms coalesce the copy away, and `uint8_t` forms emit
  `andi 0xff` instead. Nested inline, statement-expression, multi-return and caller-variable
  forms were all tried. Needs: the turn-helper mode set in both arms (as in the prototype)
  and the aiming test grouped as `(flags & 0x1000 || active == 4)` so fold does not merge
  it with the 0x800000 test.
- CobjLoop 0x80075B08 (888 B; 0x80075E80 follows it): the prototype body needs `asm volatile` scheduling windows and goto steering to match, which is forcing; no clean reconstruction found yet.
- Deferred to an end-of-session header batch: sub_80038E1C (prototype JoystickGobjTurn, 1,524 B) is exact only with file-scope static inline helpers (forward vector, still check), which the per-function matcher cannot see outside a shared header; in-body statement-expression forms reach 353/381. MovementGobjInitCAS (0x8004A240) returns 0/1 in retail but is declared void in main_a_retail.h and its host stub.
- AnimateProcess 0x8007E314: needs scratchpad stack-switch inline asm (SCRATCH_CALL), calls parked 0x8007F650, and retail adds extra calls (0x8007A49C, 0x80024C8C).
- 0x8007265C (2,344 B, prototype collision.c func_800721EC, the detector drive): the
  prototype C keeps its dot products in memory only by taking their addresses, which is
  forcing. This is the same pattern as 0x80072274.
- 0x8007F650 (2,168 B, prototype animate.c func_8007E650): matched on 2026-12-15 as forced C with
  the six nested `do { } while (0)` blocks and the unused stack local. See docs/BYTEMATCH.md.
- TextSpriteInitialize (0x800848D4, 196 B): retail's frame is 48 B where 40 would suffice; the
  extra 8-byte slot has no natural source, and the prototype C gets it only with an unused
  local, which is forcing.
- 0x8007159C (3,288 B, prototype collision.c func_8007112C): best 42/822. Retail keeps four
  scalars (dot, dot2, len, ratio) in memory at sp+128..140; the prototype C gets that only by
  taking their addresses to steer allocation, which is forcing.
- EGSCameraCreate (sub_800CB250, 468 B): best 114/117. Retail stores the post-incremented
  gCameraID before the index computation; the prototype C gets that order only with an empty
  loop barrier, which is a forcing construct. GsIDMATRIX2 is at retail 0x80130EE0.
- EFFECTSObjDispatch (0x8002AB34, 544 B): best 110/136 (a $5/$6 swap). It is exact only when
  ParticleFireHide gets extra steering arguments it does not take, which is forcing.
- 0x8003BE84 (556 B, radar NPC blip colour, prototype interface.c func_8003C4F8): best 75/142.
  Same inline-frame family as the radar pair: retail's 48-byte frame has 8 bytes the prototype
  C fills with an unused array, and the inlined colour-step loop compares through end pointers.
- 0x8001D924 (128 B, prototype gamecam.c func_8001D89C): the 120-byte frame needs 88 bytes of
  unused locals in the prototype C, which is forcing.
- 0x8001F1B8 (2,388 B, prototype gamecam.c func_8001EF10, retail differs only in addresses):
  the prototype C relies on register-asm hints and an inline asm block. Not yet attempted
  without them.
- 0x80077DB0 LOSSetupGTEBoth (496 B): no prototype C; the body uses `$30` as a work register
  and looks like authored assembly.

- 0x80072274 (collision momentum exchange, prototype func_80071E04): retail keeps the
  EGSMathFIXDiv ratio in a caller-saved register and spills it in a 192-byte frame. The
  prototype C only matched by taking the ratio's address, which is a forcing construct.
- 0x8003EE3C (target cursor sibling, prototype func_8003EF48 family): best 204/301
  instructions. Retail copies the bracket half-width into a second register for the last
  bracket line and the a/8 tick, and swaps $4/$5 for the a*2 and scale product temporaries.

- 0x8003C0B0 (1,640 B, radar blip/arrow layout, prototype func_8003C724) and 0x800410D0
  (1,888 B, prototype func_8004146C): retail inlines a radar point helper whose 16-byte inline
  frame (point, centre and 8 spare bytes) is reused by every expansion. Best 365/410 (a nested
  auto inline helper puts each expansion's slots 4 bytes high because of its static-chain slot).
  By-value helper parameters give the right offsets but a 160-byte frame instead of 120. The
  prototype C reaches the layout with a file-scope static inline helper and an unused 8-byte
  array, which is a forcing construct, and the per-function matcher cannot see file-scope
  helpers.
- sub_8003CED0: retail frame is 40 B; reaching it needs an unused 8-byte block.
- sub_80087528: retail re-applies `andi 0xff` to a CSE'd target value before the compare.
- TerrainStreamCallback: retail reloads `-1` on every loop iteration; our build and the prototype
  hoist it.
- sub_8001A7AC: retail frame is 16 B, against our 8 B.
- 0x80050AB0 (620 B, prototype ParticleFireWaveDeath): best 142/155 after about 65 statement
  orders of the view-matrix copy. Retail reuses $6 for the last matrix-pointer reload while the
  floor value stays live in $2, and it places the `pos.vx` add earlier.
- ParticleUpdateMovement 0x80054FBC (732 B, needs `--absolute-externs=gameObjectsInfo` and the
  16-B wind vector at 0x8012FA20): best 181/183. Retail schedules the `sra` of the halved
  random term before the `lw` of vel.vx; the prototype C reaches it only with an empty loop
  barrier, which is a forcing construct.
- 0x800937DC (240 B, prototype shadow.c func_800915DC, bytes identical to retail): best 34/60.
  Retail re-tests the 0..255 clamp (`slti`/`blez`); our gcc-2.7.2 CSEs it into one temporary
  (`bgez`) under every type and macro/local variant tried, and gcc-2.7.2-cdk gets 23/60.
- 0x800CF77C EGSDisplayCalculateHMDTerrainLighting (528 B, `--expand-div`): best 131/132.
  Retail keeps a dead `ret = 0` in `$18` but returns constant 0; the prototype C reaches it
  only with an empty asm use, which is a forcing construct.
- sub_8003F4B0: aspsx's `.comm` rule. The original interface.c defines mTargetCursorPosition at
  file scope, so this needs file-scope definition support plus a bss ownership decision.
- Older register-allocation-only residuals:
  - sub_800E1C18
  - sub_8006CB74
- EGSDebugAssert needs an authored-ASM scope.
- Round 311 resolves the five-argument NPCCopKilledWashington entry at 0x80066B08.
- sub_800382B0 (513 instructions): best 498/513. The remaining difference is a register-allocation
  tie between the joystick and strafe values.
- sub_80038098: retail keeps a dead `still` computation that gcc 2.7.2 always removes from natural C.
- `TerrainStreamCallback` is resolved in round 230. Using a separate remainder scalar closed
  the two-word register difference in the earlier same-size draft (UnfilteredSyphon orientation).

## Next fresh candidates (best-first)

- The next unmatched MAIN routines by size. Split multi-function inventory spans at their real
  starts first.

Check `origin/main` and the claims folder before taking any of these.

- Round 66 (4 routines, 2,188 B): sub_80066F90 (540, NPC use-message proximity), MovementCharacterRelative (544, prototype MAP name), sub_8002AD54 (548, EFFECTS2ObjDispatch counterpart) and sub_80022120 (556, camera scrim update). The effects dispatcher also matches its 164-byte jump table. Its four-byte unowned alignment pad receives no credit. MovementCharacterRelative keeps the existing host forwarding contract in host_compat. MAIN 458,156. Resumed from the December 10 Copilot checkpoint.

- Round 67 adds sub_8008CD00 (228 B), the prototype iPickupObjectTakenMsg counterpart. The preceding inventory span included a separate 336-byte routine starting at 0x8008CDE4. The new boundary follows the original return and delay slot and a new stack-frame prologue. The checksum comparison explicitly narrows to the original byte result. MAIN 458,384.

- Round 68 adds PickupObjectIsNotMaxed (336 B), named directly by prototype SIPHON.MAP. Uses the existing gWeaponInfo access view and retains the sub_8008CDE4 address alias for byte-return callers. Both pickup routines in the former combined span are now reconstructed. MovementWorldRelative adds another 584 B with the retail transition handling and original prototype name, preserving the host forwarding contract. The two routines add 920 B. MAIN 459,304.

- Round 69 adds sub_8002F5D8 (556 B), the aiming-mode entry helper. The explicit AIM_NONE state from the prototype source retains the original mode dispatch. Retail also loads the texture cache for weapon 13 and restores the player animation for modes outside 0 through 2. Function and local record names remain authored where original symbol names are unavailable. MAIN 459,860.

- Round 70 adds sub_8002F804 (580 B), the companion aiming-mode exit helper. It preserves the original scalar and 16-byte camera-view saves, restores player animation and interface state, and re-enters the remaining mode. Absolute address loads for the block saves use the existing --absolute-la assembler behavior, while scalar stores remain GP-relative. MAIN 460,440.

- Round 71 resolves the former 564-byte span at 0x80017904 into three exact routines: the 56-byte latch check, the 52-byte restart callback and LevelMissionFailed (456 B, prototype MAP name). The mission routine preserves the signed 16-bit reason, retail XA handling and 200-tick delayed restart. Its deadline global uses the prototype name mNextTickAllowMsgMissionFailed. Existing address aliases keep caller bindings. MAIN 461,004.

- Round 72 adds sub_8008C10C (588 B), the extracted use-message helper used by PickupAddUseMsg and UseMsgUpdate4FlashlightChange. It preserves the locked/use callbacks, flashlight conditions, default-text fallback and text-handle assignment. The prototype has the same logic within PickupAddUseMsg. The empty-text prefix has an authored address binding with no Data credit. The batch also adds sub_80048B0C (588 B), the animated-character height helper, with the retail bone exclusions and four-word fallback copies. The SF2 prototype MAP names the related helper iMovementGobjUpdateCollisionLowestFrame (0x800643E0). Its instructions confirm the animation gating, bone-height role and halfword bounds output. SF1's original helper name is unknown. Both helpers add 1,176 B. MAIN 462,180.

- Round 73 adds sub_800284C8 (600 B), corresponding to the unnamed prototype cas.c helper at 0x80029920. It applies sequence action flags or set defaults, copies the optional model header and handles the request-state flag reset. sub_8008A0AC (624 B) constructs collision walls from collected edges and preserves retail's selectable 384/64 height. Its counterpart is the unnamed prototype friendly.c helper at 0x80088BAC. Original helper names remain unknown. The batch also splits the former 632-byte span at 0x80092590 into SavePlayerPreserve (252 B, prototype MAP 0x80090418) and SavePlayerRestore (380 B, prototype MAP 0x8009058C). Preserve clamps retail health, saves the inventory and tick, and invokes the no-argument SOL helper on a level change. Restore preserves retail weapon/CAS and interface refreshes. All four routines use authored access views and add no Data credit. MAIN 464,036.

- Round 74 reconstructs the whole former 648-byte SaveObjectivesNTimersReinit span as five actual routines. SaveObjectivesNTimersReinit is 224 B, SaveInternalTimer is 16 B, sub_800923F8 is a 48-byte retail weapon-21 adjustment, SaveReturnToSOL is 168 B, and sub_800924D0 is a 192-byte highest-level/SOL snapshot helper. Three function names and mSOLState are directly named by prototype SIPHON.MAP. The two helper names remain unknown. Every new boundary follows an original return/delay slot and the next routine's prologue or leaf body. mSOLState is a minimum 116-byte access view with no independent Data credit. MAIN 464,684.

- Round 75 adds SetMasterVolume (632 B, retail 0x800C3814, prototype MAP 0x800BECEC). The retail routine preserves volume ducking restoration, music updates, XA scaling/panning and loaded-bank sound updates including type 2. The PS1 source takes the prototype's signed 16-bit volume and retains an observed signed 16-bit type local. The unchanged native forwarding body moved to host_compat, preserving its existing two-word signature and draft call. No shared header changed and no Data credit is added. MAIN 465,316.

- Round 76 adds npcGrenadeLanded (652 B, retail 0x800591FC, prototype MAP 0x8005A5DC). Retail expands the grenade-response and warning-voice logic. Preserve its last-iterated-object id parity even when the retained close NPC differs. The special voice case uses a normal switch, and the first NPC scan has the prototype inline helper's separate local index. Original MAP global aliases npcGrenadeLandedCheck, npcAlertByScream and mGrenadeGobj use minimum access views alongside the existing authored aliases. state45 remains an unknown field; no Data credit. MAIN 465,968.

- Round 77 adds ShadowInit (668 B, retail 0x80093540, prototype MAP 0x80091344). It resets the six shadow packets and request head, then builds the 16x32 grayscale texture. Retail's radial fade divides by three; fixed-point conversion truncates negative values toward zero and the channel clamp is 0..31. Plain arithmetic/min/max macros preserve the original expression structure. Existing native host stub and shared headers remain unchanged. Texture and record access views add no independent Data credit. MAIN 466,636.

- Round 78 adds sub_80083B1C (732 B), the retail-only screen-segment clipping coordinator for the two already matched helpers. It retains the address name because original MAP identity/source attribution is unknown. It preserves ignored helper results, both-helper handling for zero/unhandled shared masks, and x/y-only endpoint collapse. The native draft and shared headers remain unchanged. MAIN 467,368.

- Round 79 adds sub_80030FA4 (760 B), the retail targeting movement-penalty update corresponding to unnamed prototype target.c func_80031C70. Retail adds a 40-tick weighted transition and clamps ramp progress at 128. The stored movement value narrows to signed 16 bits before comparison with the profile maximum. Original MAP identity is unknown; local timing fields are authored views and add no Data credit. Native draft and shared headers remain unchanged. MAIN 468,128.

- Round 80 adds MovementGobjInitCAS (796 B, retail 0x8004A240, prototype MAP 0x8004AD60). It allocates/reuses the observed 344-byte character movement state and preserves selective initialization, unwritten vector padding and retail-only gaps. Input/velocity/type prefix views are authored from prototype-oriented accesses; unknown retail fields retain byte offsets. The existing void native forwarding ABI moves unchanged to host_compat; no shared header changes or Data credit. MAIN 468,924.

- Round 81 splits the old 828-byte span at 0x8002DE00 into ObjectElectronicDestruction (184 B, prototype MAP 0x8002BD68) and sub_8002DEB8 (644 B, unnamed prototype object.c func_8002CAB0). Both compile exactly, including inverted frame positions, retail's shared sound-stop helper, random upward/spin impulses and signed message ids. Old address alias sub_8002DE00 stays available to existing matching callers. Local views add no Data credit; native drafts and shared headers remain unchanged. MAIN 469,752.

- Round 82 adds sub_8007DFD4 (832 B), the animation aim-mode selector corresponding to unnamed prototype-oriented animate.c func_8007D120. It preserves weapon byte/class fallback logic, pose/two-handed selection and the retail action-8 exclusions for kinds 19/20 while kind 0 remains allowed there. Plain nested branches match without a goto or steering constructs. Original MAP identity is unknown; all local views are authored with no Data credit. Native drafts/shared headers unchanged. MAIN 470,584.

- Round 83 splits the old 848-byte span at 0x8002A0A4 into sub_8002A0A4 (432 B ambient-sound timer), iObjectDoMovieEx (76 B, prototype MAP 0x8002B328) and ObjectDoMovieEx (340 B, prototype MAP 0x8002B368). The timer preserves full-id runtime/signed-id position lookup and its strict 960 threshold. The launcher preserves the camera-view offset 3356, retail mode checks and assertion; that assertion directly references original path s/object.c at line 384. Movie-info/three string bindings are observed prefixes only, with no new Data credit. Native drafts/headers unchanged. MAIN 471,432.

- Round 84 adds ParticleFireShow (856 B, retail 0x8004FD20, prototype MAP 0x80050878). It preserves retail level 19, path-linked particle setup/division traps, fallback constructor flags and y adjustment, group byte 0x26 for type 3, and the returned group pointer. The fallback input/global write order follows the actual code. Two matched callers now use the original callee name, and their older orientation/sector descriptions are corrected to fire/object-id semantics. Local access views add no Data credit; native code/headers unchanged. MAIN 472,288.

- Round 85 adds SysPostMessage (888 B, retail 0x80015364, prototype MAP 0x80015048), compiled as sub_80015364 to preserve the legacy native interface's widened arguments. Original-name linker alias and inventory identity are retained. The complete retail sender-hook, immediate-dispatch, duplicate-filter and queue paths are exact, including byte inputs/halfword fields, the partially initialized 65533 header, unchecked global/level handlers and the retail queued d0 store. Three handler-table access bindings add no Data credit. Native code/headers unchanged. MAIN 473,176.

- Round 86 adds the independent 12-byte setter sub_8005653C immediately after ParticleUpdate. BASEEXT and PARK forward two words to it; the setter ignores the first and stores the low byte of the second in the existing SfByte_80116ACE view. No original name, new Data credit, or regional match is claimed. MAIN 473,188.

- Round 87 adds sub_80040B50 (88 B), the signed interface level step, and sub_8008E3BC (52 B), the guarded child flag clear. The level step stores 13 on the upward 12-to-13 transition but returns 0; downward 0-to-minus-1 returns 1. Direct retail calls and adjacent return/prologue boundaries split the flag clear from a larger unmatched span. The 0x8008E3F0 neighbor remains uncredited. No original names, Data credit, or regional matches are claimed. MAIN 473,328.

- Round 88 adds two adjacent object sound routines, sub_8008E3F0 (300 B) and sub_8008E51C (184 B). They preserve the retail level-8 cue handling and the level-5 selection (27 rather than 19) on the single-cue flag path. Two independent return/prologue boundaries define the complete bodies; 0x8008E5D4 remains unmatched. No original names, Data credit, or regional matches are claimed. MAIN 473,812.

- Round 89 adds sub_800C9714 (40 B), the queued flashlight-off interrupt, and sub_800DDBDC (12 B), the independent assert callback setter. The setter is bounded by its own store/return and the previous routine's return delay slot; EGSDebugPrinter remains held and uncredited. EGSDebugAssert loads the same existing GP-relative word and calls it when nonzero. The flashlight storage binding is address-only; no new Data or regional matches are claimed. The 400-byte chain helper at 0x8008E5D4 remains uncredited: a same-size probe does not reproduce its table reload and register allocation. MAIN 473,864.

- Round 90 adds sub_80040548 (172 B), the weapon-strip selection step. It destroys the old strip, rebuilds around the next weapon for positive direction or the previous weapon otherwise, and places seven groups at y = -80 with 98-pixel spacing. A named centered slot followed by addition in retail operand order matches; a same-size version with the operands reversed misses one instruction. No new Data or regional matches are claimed. MAIN 474,036.

- Round 91 splits the former 192-byte span into GetPanChange (112 B), AddPan (56 B), and GetMasterVolume (24 B). GetPanChange preserves the sign-directed delta and separate wrap paths; AddPan narrows the sum before wrapping and leaves exactly 360 unchanged. GetMasterVolume uses the existing signed halfword table also referenced by SetMasterVolume. The order and identities are corroborated by the prototype SIPHON.MAP; source is independently reconstructed from US retail. No Data or regional changes. MAIN 474,228.

- Round 92 adds two direct-call-confirmed grab-mode wrappers between existing inventory entries: CollisionGobjSetModeEdgeGrab (60 B) installs the probe callback and returns 1; CollisionGobjReleaseModeGrabCAS (76 B) looks up the signed ID and clears its probe, ignoring the message word. The original names are corroborated by the prototype SIPHON.MAP. Two new call/address bindings claim no code credit for their targets. The existing native forwarding body is unchanged in host compatibility. No Data or regional changes. MAIN 474,364.

- Round 93 adds JoystickGobjTeleport (108 B, prototype MAP 0x80039CD4). It checks the active joystick object's runtime pointer before forwarding all four arguments, requesting the behind-camera view, and deactivating directional input. The sibling look-at wrapper was already matched; the earlier held turn routine is unchanged. The existing host forwarding body is preserved. No Data or regional changes. MAIN 474,472.

- Round 94 adds PickupAddUseMsg (268 B, prototype MAP name). While the scripted camera is busy it queues the object ID in the first free slot; otherwise it suppresses duplicates and adds the message when the two-entry table has space. Separate queue, search, and insertion indices reproduce the retail register allocation. The native stub is unchanged; no Data or regional changes. MAIN 474,740.

- Round 95 adds sub_8006EC64 (224 B), the grab-mode installer used by both round 92 wrappers. It changes mode only after validating the object and installing or removing the probe. Installing from outside mode 1 saves the previous mode; removing from mode 1 restores it. Block-local mode views in the two paths reproduce retail. The called helper at 0x8006EB60 is address-only; no Data or regional changes. MAIN 474,964.

- Round 96 adds sub_8006EB60 (260 B), the probe attachment helper. It rejects slots outside 0 through 14, copies active state and two four-word vectors only when replacing the same slot, and clears the installed pointer for an invalid slot or null probe. The two vector assignments preserve retail's four-load/four-store copies without scratch padding. No Data or regional changes. MAIN 475,224.

- Round 97 adds sub_8008BFEC (288 B), which decrements the pending pickup count, shifts later records field by field, and clears the new tail. A guarded do-while reproduces the source-index register and capturing the tail for the first two fields preserves retail's reloads. The PS1 caller uses one argument without changing its exact bytes; the host shim retains its existing interface. No Data or regional changes. MAIN 475,512.

- Round 98 adds the timed gas-effect starter sub_8006AE14 (352 B) and its tick sub_8006ACEC (296 B). The starter keeps the byte-wide variant and a local copy of the four-word particle template. The tick caps each reschedule delay to the remaining duration and merges its flag-clear paths into one write. Three authored views bind existing addresses; no Data or regional credit changes. MAIN 476,160.

- Round 99 adds SfSysStateApply (416 B, authored name; unnamed prototype counterpart at 0x80015A64). The compiler-generated dispatch table matches all eleven retail entries (44 B); the four zero fill bytes in the local linked section are unowned. The native forwarding body is unchanged and the hardware and overlay addresses are binding-only. No separate Data or regional credit changes. MAIN 476,576.
- Round 100 adds sub_8008B164 (532 B), the US retail counterpart of the prototype FriendlyGobjGetFoundEdge. It remaps selectors 14 and 15, tests the edge flags, and optionally copies three vectors. The exact five-entry dispatch table (20 B) excludes four compiler fill bytes. Checking the output field before assigning the local output pointer reproduced the retail branch delay slot. The host keeps its existing forwarding ABI. MAIN 477,108.
- Round 101 adds sub_80088154 (240 B), which dispatches proximity and hit hotbox queries from an adjusted object position. The retail traversal passes the queries at offsets 12 and 152, establishing the 140-byte record stride. Typed vector assignments reproduce the copies; the native void stub is unchanged. MAIN 477,348.
- Round 102 adds DamageExplosion (508 B), which applies radial damage and the associated particle and camera effects. The shared effect argument starts after radius selection, allowing GCC to reuse the dead outer-radius register without another save. Its shake-vector address binding carries no separate Data credit. MAIN 477,856.
- Round 103 splits the former 456-byte unidentified inventory span into the mission-failure reporter at 0x80017BB0 (116 B) and LevelObjectiveComplete at 0x80017C24 (340 B). Reviewed US overlay calls corroborate both entries. The halfword objective parameter reproduces the index conversion without an extra move. No overlay or Data credit changes. MAIN 478,312.
- Round 104 adds SfXAReadyCallback (552 B at 0x800C6298, authored name). It reads the sector header, advances queued XA playback, and stops after repeated CD errors. Capturing the pending record before resetting playback bookkeeping reproduced the final six instruction differences. PrepareXA retains its existing binding and host fallback; no SDK or Data credit changes. MAIN 478,864.
- Round 105 adds sub_8005B238 (364 B), an independent route-neighbor selector using the same 12-byte point layout as getPointActionLink. It prefers the first valid action neighbor and falls back to link zero. The three-coordinate result is an access view only; no original symbol, direct caller, or Data credit is claimed. MAIN 479,228.
- Round 108 adds sub_8002AFF0 (720 B), a fire-effect event dispatcher. The 41 dispatch words match; the existing D_80011020 Data record and the US INIT FIREObjInit overlay proof keep their existing ownership. Sort adjustment and draw-queue probes (106 and 107) remain unmatched with no credit. MAIN 479,948.
- Round 109 adds sub_8008DE28 (1,028 B), a computer-object event dispatcher. The class stays live for the INIT initializer call, and setting the default callback result after the early guards restores the retail delay slot. The 44 dispatch words match without changing the existing Data or INIT overlay proof. MAIN 480,976.
- Round 112 adds sub_80039410 (496 B), the weapon-strip controller helper. It uses byte-wide masks for the two direction checks and full-width masks for the held-state checks. Initializing direction before the controller read and reading the two binding fields directly through a typed view restores retail's saved register and delay slot. The previous-button halfword is an access view only. Spatial audio and text-sprite initialization (110 and 111) remain unmatched with no credit. MAIN 481,472.
- Round 113 adds sub_80096708 (808 B), the first callee of sub_80096A30. It rejects out-of-range plane contacts and applies either a normal correction or scaled travel. Keeping the horizontal and vertical dot products separate until after the clearance conversion restores the middle schedule; capturing the next multiply arguments before committing the first coordinate restores the call delay slots. The native stand-in is unchanged. MAIN 482,280.
- Round 114 splits the 480-byte range after EGSFrameTransformVector into three 160-byte wrappers at 0x800DD9A8, 0x800DDA48, and 0x800DDAE8. Their independently bounded bodies are identical: obtain the relative matrix, transform the origin with translation, transform the direction without translation, and return the matrix lookup status. The shared body keeps the stack matrix address at each call, avoiding the extra save from the usual inline helper. No original names or callers are claimed; the following routine and debug holds are untouched. MAIN 482,760.
- Round 119 adds sub_80024654 (108 B), a shared animation callback that clears three bytes only when each object, animation, and state view exists. Thirteen retail table entries point to it. The old boundary name remains an address alias for the existing Data relocations; the next routine starts separately at 0x800246C0. No original name or separate Data credit is claimed. MAIN 482,868.
- Round 120 adds sub_800932AC (48 B), which outputs the existing 256-byte save block, its size, and optionally the word at offset 0x80. Its return delay slot ends before SaveMemoryCardLoaded. No storage ownership, original name, or separate Data credit is claimed. MAIN 482,916.
- Round 121 adds sub_80092FF8 (692 B), which packs the current controls, continue state, audio and display settings, and computes both checksums over the save payload. The byte-returning getters retain the retail masks, and signed integer promotion reproduces the level comparison. The checksum walk uses a word-array view of the same existing save block. No original name or separate Data credit is claimed. MAIN 483,608.

- Round 125 adds sub_80066A74 (148 B), a US SUBWAY2-called MAIN helper that latches NPC state for model classes 53 and 76. It skips the model lookup for entity 666. The object byte offset is calculated before adding the table address, preserving the retail operand order. The two words at 0x80066B08 and the neighboring credited routine are left unchanged. MAIN 483,756.

- Round 130 adds sub_80091D08 (1,456 B), an object-message dispatcher referenced twice in D_801028A4. Reading each state byte through the message again preserves the original reload between object flag stores. All 41 dispatch entries match; the compiler's four extra alignment bytes are excluded, and the existing D_800133E0 Data proof and INIT ownership are unchanged. sub_8002C378 remains an uncredited call dependency. MAIN 485,212.

- Round 138 adds sub_80032730 (84 B), a target-state reset split from the preceding uncredited picker after its return and delay slot. It clears the eight CAS slot IDs and copies the level's halfword into the existing target-profile record for kind 2. The profile access uses the existing table binding, with no new Data credit. MAIN 485,296.

- Rounds 139-140 add sub_8007E6A8 (36 B, animation-slot reset) and sub_80066768 / sub_8006682C (196 B / 28 B, NPC slot claim and release). All three are separate leaves after the preceding return and delay slot. A byte-stride loop preserves the original animation slot addressing, while the NPC helpers reuse the existing list, target-bank and movement-bank bindings. No new Data credit. MAIN 485,556.

- Round 142 adds sub_800865EC (580 B), the text panel backdrop helper called by TextUpdate. It merges line rectangles and updates the existing backdrop polygon. Copying each halfword and masking the signed left edge in a word before packing preserves the retail schedule. No new Data credit. MAIN 486,136.

- Round 144 adds NPCRestore (960 B at 0x800663A8), which restores the saved NPC placement and resumes its assigned path or route. Separate waypoint loads and object position stores preserve the retail schedule; an aggregate assignment was 12 bytes short. Existing callers and the separate slot claim and release proofs are unchanged. No new Data credit. MAIN 487,096.

- Round 160 adds ReleaseAllSoundBlocks (464 B at 0x800BF814). The shutdown path closes the first MIDI descriptor without advancing its index, then closes the VAB banks. Keeping the self-clearing MIDI slot loop and ordered VAB loop initialization preserves the retail schedule. The function is bounded by the preceding setup routine and the existing ReleaseOneSoundBlock proof. No new Data credit. MAIN 487,560.

- Round 165 adds sub_80090D88 (1,176 B), the pickup object dispatcher. The 41-entry table matches independently; its alignment word and existing Data proof remain unchanged. Message 2 uses the existing INIT overlay PICKUPObjInit entry. MAIN 488,736.

- Round 173 adds iSndCalcVolPan (908 B at 0x8006B90C), the positional volume and pan helper. The camera-relative angle is scaled and shifted unsigned before the negative-angle correction and wrap to 360 degrees. The host forwarding path and existing Data proofs are unchanged. MAIN 489,644.

- Round 181 adds sub_80088FB4 (1,164 B), which groups nearby friendly-edge rows after approximate and exact distance checks and a fixed-point normal comparison. One four-word measure array preserves the stack layout for the three distance outputs and the normal sum. The separate sub_80088EFC hold remains address-only; host code and Data proofs are unchanged. MAIN 490,808.

- Round 190 adds ParticleGlassPoint (1,424 B), with model-specific particle emitters and a shared initializer for the two blue bursts. Its read-only proof reuses the up vector already proved by ParticleSparkShower, without new Data credit. MAIN 492,232.

- Round 191 adds NPCActivate (1,512 B), which registers the object and applies its level-specific activation behavior. Writing the two special activation flags separately preserves the original instruction sequence. The scratchpad call and the separate NPCDeactivate hold are unchanged. MAIN 493,744.

- Round 192 adds sub_80031F2C (1,044 B), the player target-retention and view-cone check used by TargetAcquire. The full camera matrix and basis are distinct stack locals; narrowing the mode into a local byte preserves the prologue's two saved-register moves. The host draft and the separate sub_80032340 hold are unchanged. MAIN 494,788.

- Round 193 adds sub_8008F964 (1,024 B), the lift path update used by ELEVATORObjDispatch. Keeping the last waypoint expression in the call preserves the distinct path-argument schedules, and keeping the unsigned timer comparison in a byte preserves its inversion. The adjacent sub_8008F8B0 hold and existing Data proofs are unchanged. MAIN 495,812.

- Round 194 adds sub_8008E280 (316 B), the pickup-facing flag helper called twice by the pickup dispatcher. Loading all three components before inverting the vertical component preserves the CDK schedule. The chain helper at 0x8008E5D4 remains uncredited. MAIN 496,128.

- Round 195 adds sub_80076380 (688 B), the LOS height adjustment read by GetSortOrder. Isolating the exceptional `-3` result for a narrow descending gap leaves a shared signed-step path and preserves both register allocation and instruction order. The other LOS and text drafts remain uncredited. MAIN 496,816.

- Round 196 adds sub_8008E764 (1,672 B), the pickup path, rotation, and motion event helper. Sharing the real velocity temporary across two event paths preserves the frame layout; decrementing the unsigned seven-bit count in its nonzero arm preserves its delay-slot schedule. Two retail calls and adjacent returns corroborate the new inventory entry. The 400-byte chain helper at 0x8008E5D4 remains uncredited; no Data bytes are claimed. MAIN 498,488.

- Round 200 adds sub_8008AD30 (1,076 B), the friendly-edge cache initializer and five-way selector. Casting the original object parameter at its field accesses rather than copying it into a typed local preserves the prologue save order. The five table entries match the existing 20-byte Data proof at 0x80012820; the compiler's four zero alignment bytes remain unowned. The host forwarding path and the independent sub_80088EFC hold are unchanged. MAIN 499,564.
- Round 230 adds `TerrainStreamCallback` (364 B at `0x80080758`). `ActivateSector` passes its address to `StreamRequest`. Keeping the serialized offset and reduced remainder as distinct scalars matches the `mfhi` destination and final address addition without register forcing. The existing caller, host forwarding body, and Data proofs are unchanged. MAIN 499,928.
- Round 232 adds `sub_80026608` (512 B), a callback referenced five times by the existing `D_80103F94` table. Computing the lower-clamp comparison and the selected strength separately from the same signed scaled elapsed value matches the PSX compiler's quotient schedule. The preceding and following code remain uncredited, and the direct callee `0x80027584` is address-only. MAIN 500,440.
- Round 239 adds US retail `MenuPreviewSpeech` (144 B of MENU Code, no MAIN C or Data delta). The JAL at `0x80141B44` targets `0x80141964`; the return and delay slot end at `0x801419F4`, where `MenuVolumeChange` starts. The pinned PSX compiler preserves the unsigned deadline comparison and independently clears both zero arguments to `SysPlayXA`. No regional mapping is claimed.
- Round 240 adds three US retail MENU routines (456 B of Code, no MAIN C or Data delta): `MenuTruncateTextItems` (`0x8013FDB8–0x8013FE80`, called at `0x80140038` and `0x80140554`), `MenuRefreshObjectiveSprites` (`0x801412E4–0x80141338`, callback pointer at `0x801463A0`), and `MenuInitializeVolumeBoxes` (`0x801448D0–0x8014497C`, callback pointer at `0x80146360`). Deriving the slider row as `16 * channel - 31` preserves the PSX compiler's stride and row-update placement. No regional mapping is claimed.
- Round 241 adds two US retail MENU routines (736 B of Code, no MAIN C or Data delta): `MenuColorToggleText` (`0x8013F298–0x8013F3C4`, called by `MenuInitializeVolumeBoxes` at `0x80144958`) and `MenuOpenPositionEditor` (`0x80144628–0x801447DC`, callback pointer at `0x80146350`). Masking X after signed coordinate arithmetic preserves the retail signed halfword loads in the editor backdrop builder. No regional mapping is claimed.
- Round 242 adds three US retail MENU routines (576 B of Code, no MAIN C or Data delta): `MenuMoveBrightnessCursor` (`0x80140DB4–0x80140E2C`, callback pointer at `0x8013DD64`), `MenuPreviewPositionalSound` (`0x80141858–0x8014191C`, called at `0x80141B14`), and `MenuAdjustAudioOption` (`0x80141A98–0x80141B9C`, called at `0x80142D40` and `0x80142D60`). The positional preview copies all four source words before passing its local position to `SysPlaySong`; `MenuStopAudio` was already credited and is unchanged. No regional mapping is claimed.
- Round 243 adds two US retail MENU routines (360 B of Code, no MAIN C or Data delta): `MenuStartSelectedLevel` (`0x8013F8EC–0x8013F948`, callback pointer at `0x801462F4`) and `MenuSetListCursor` (`0x801406CC–0x801407D8`, called at `0x80142D84` and `0x80142DA0`). The level callback targets the MAIN entry at `0x80027C4C`, confirmed in Round 310 as the beginning of `PlayerReinit`. The cursor's empty-list frame call is also address-only. No regional mapping is claimed.
- Round 244 adds `MenuMoveSubmenuCursor` (`0x8013FE80–0x80140058`, callback pointer at `0x8013DD4C` and direct call at `0x80140EA0`), 472 B of US retail MENU Code. Computing the prior item's byte offset separately from the table base reproduces the retail register reuse; the current item still uses a typed index. MAIN C, Data and regional mappings are unchanged.
- Round 245 adds three US retail overlay routines (340 B of Code, no MAIN C or Data delta): BASEEXT `BaseExtUpdateSineOffset` (`0x8014A394–0x8014A424`, called at `0x8014A614`), BASEEXT `BaseExtReleaseParticleGroup` (`0x8014A59C–0x8014A5D0`, called at `0x801480AC`), and PARK `ParkUpdateSineOffset` (`0x80147EFC–0x80147F8C`, called at `0x8014815C`). Narrowing the biased second sine term before adding the first preserves the original schedule in both banks. Shared MAIN and local overlay callees stay address-only for these rows. No regional mapping is claimed.
- Round 246 adds two US retail TITLE routines (360 B of Code, no MAIN C or Data delta): `TitleMoveSaveSlot` (`0x80148CD4–0x80148D88`, callback pointer at `0x80146C40`) and `TitleSelectSaveSlot` (`0x80148C00–0x80148CB4`, callback pointer at `0x80146C34`). They preserve the card-state cursor adjustment, selection bounds, and the distinct sound and mode changes for opening and leaving the menu. No regional mapping is claimed.
- Round 247 adds two US retail TITLE routines (432 B of Code, no MAIN C or Data delta): `TitleSelectCardAction` (`0x80148A54–0x80148B1C`, callback pointer at `0x80146C2C`) and `TitleMoveMenuHighlight` (`0x80148D88–0x80148E70`, callback pointers at `0x80146C44` and `0x80146C48`). The card action keeps separate result branches and queues the shared operations in retail order; the highlight callback checks card readiness in mode 1 and changes the old and new text intensities before refreshing the frame through an address-only binding at `0x80148610`. No regional mapping is claimed.
- Round 248 adds `TitlePlayIntro` (`0x80148F78–0x80149048`, callback pointer at `0x80146C5C`), 208 B of US retail TITLE Code. The routine resets the selection, tests the first movie sprite's status word before adding four sprites, starts the intro movie, and updates display and controller state. The status word at `0x8014B518` aliases offset 40 of the first sprite. The 156-byte movie descriptor is referenced, not newly credited as Data. No regional mapping is claimed.
- Round 252 adds `TitleSetupCardScreen` (`0x80147924–0x80147A70`, direct calls at `0x80149E60` and `0x8014A438`), 332 B of US retail TITLE Code. It initializes both text windows, card state, sprites, and the selection backdrop. Its paired indexed stores reproduce the selection reset; the resident MOVIE entry at `0x8013F52C` is bound by address only. No Data or regional credit is claimed.
- Round 254 adds `BaseExtInitializeSmoke` (`0x8014A424–0x8014A59C`, direct calls at `0x80148080`, `0x80148280`, and `0x80148994`), 376 B of US retail BASEEXT Code. It initializes the smoke emitter from the player position and two existing vector objects, preserving the active-group and allocation checks. The vector objects do not receive new Data credit. No regional mapping is claimed.
- Round 255 adds `BaseextProcessObjects` (`0x801477E4–0x80147A10`, with direct calls at `0x801476AC`, `0x8014775C`, `0x80147A3C`, `0x80148478`, `0x801489E0`, and `0x80149480`), 556 B of US retail BASEEXT Code. The routine only tests the incoming mode word for zero; existing aliases at that address pass either zero or the player object's address. Expressing the object loop as an indexed 76-byte stride lets GCC strength-reduce it into the retail instruction order. Adjacent `BaseextPlaySong15` and `BaseextAlert` are already accounted for; no Data or regional credit is claimed.

- Round 267 adds `Park2SpawnObjectBlast` (`0x801468D8–0x80146958`, direct call at `0x801469A8`), 128 B of US retail PARK2 Code. It copies the model position before negating Y and calls the existing MAIN `ParticleExplosion` with the overlay's direction-vector address. The extent starts at the PARK2 Code boundary, after a table of data values; the next entry at `0x80146958` remains uncredited. The vector at `0x80148DA8` is address-only for this round. No MAIN Code, Data, or regional credit is claimed.

- Round 268 adds `Park2PlayEncounterLine` (`0x80146A5C–0x80146A88`, direct MAIN call at `0x8006A060`), 44 B of US retail PARK2 Code. It passes the existing dialogue table at `0x80148E40` and the incoming object to `SysSoundPlayRandTimeLimitedNoRepeatGobjXA`. The linked-blast caller and MAIN animation-rate helper remain uncredited. No MAIN Code, Data, or regional credit is claimed.
- Round 270 adds `Museum2InitTextureAnimation0` (`0x801468E8–0x80146924`, callback queued at `0x8014749C`), 60 B of US retail MUSEUM2 Code. The entry begins at the Code boundary and invokes the existing MAIN texture-animation initializer before setting the height to 32. The frame and animation tables at `0x80147B24` and `0x80147B3C` have existing Data proofs; no new Data, MAIN Code, or regional credit is claimed.
- Round 271 adds two US retail SUBWAY callbacks (440 B of Code): `SubwayExitCallback` (`0x80148AC0–0x80148B5C`, installed at `0x80148B98` and reinstalled at `0x80148B48`) and `SubwayHandleUseMessage` (`0x80148DB4–0x80148ED0`, registered at `0x801491B0`). The exit callback preserves the exact button comparison, pre-incremented movie index and shared filename/request address. The index starts at zero and the longest table filename is 13 bytes before its terminator. The use callback preserves the linked-object class check and copies all four position words when dispatching mode 1. No Data, MAIN Code, or regional credit is claimed.

- Round 273 adds `WhouseCountdownExpired` (`0x80146EB0–0x80146F54`), 164 B of US retail WHOUSE Code. Both countdown-start paths in `WhouseLevelAlert` register this callback. It checks signed player health and the mission-failure latch before shaking and flashing the view. The MAIN particle helper at `0x80050AB0` is address-only; no MAIN Code, Data, or regional credit is claimed.
- Round 274 adds `MenuMoveAudioOptionCursor` (`0x8014167C–0x80141858`, audio-page callback table slot at `0x8013DD50`), 476 B of US retail MENU Code. The audio page has 11 items across two adjacent verified data blocks. Only options 4–6 address the three 120-byte slider boxes; option 7 updates stereo text. The callback preserves the 127 sentinel and the distinction between stopping the preview and unpausing sound. No MAIN Code, Data, or regional credit is claimed.
- Round 275 adds `MenuDeleteSliderPolys` (`0x8013F670–0x8013F714`), 164 B of US retail MENU Code. The audio-page cleanup calls it for each of the three 120-byte slider boxes. It unlinks only nonzero primitive tags at offsets 0, 24, 48, and 84, matching the two line and two quad records initialized by `MenuBuildSliderBox`. No MAIN Code, Data, or regional credit is claimed.

- Round 288 adds two US retail wind-vector routines, `BaseExtUpdatePhaseVector` (`0x8014A2C4–0x8014A394`, called at `0x8014A404`) and `ParkUpdatePhaseVector` (`0x80147E2C–0x80147EFC`, called at `0x80147F6C`): 416 unique overlay Code bytes. Each uses its own two already-qualified zero-initialized phase counters and the resident SDK sine/cosine, then writes only the X and Z components of the shared wind vector. Keeping the biased modulation separate from the derived radius preserves the retail argument and shift scheduling. No MAIN C, Data, or regional credit changes.

- Round 289 adds US retail MENU `MenuSelectBriefingObjective` (`0x8014057C–0x801406CC`, 336 B). The callback at `0x8013DD70` also has direct calls at `0x8013F788` and `0x80142FE8`. Its November 11 prototype counterpart starts at `0x8013A4F8`. Retail pops the menu on a negative cursor and then selects objective zero. Using element 12 of the same item-count array as `MenuBuildBriefingList` preserves the address load after the cursor paths join. No MAIN C, Data, or regional credit changes.

- Round 290 adds US MENU `MapLocateSilo` (`0x8013E570–0x8013E664`, 244 B), the final map callback at `0x8014617C`. Retail chooses between two projections at X = 4937. The prototype uses one projection at `0x80138750`.
- Round 291 adds US MENU `MapLocateSubway` (`0x8013DF9C–0x8013E180`, 484 B). Slots 0 and 1 at `0x80146130` and `0x80146134` share this one body. Retail writes the projected coordinates before returning visibility.

The locator names follow MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c`. Prototype slots 0 and 1 point to `0x8013825C`. Slot 2 is null there, correcting the previous attribution for retail `0x8013E180`. No change to its body, MAIN C, Data, or regional credit.

- Round 292 adds MAIN `SysStreamTextureCacheOverlay` (`0x80015BEC–0x80015CA0`, 180 B), called by `SysStall` at `0x80015D94`. Prototype SIPHON.MAP places it at `0x8001588C`, with MrSapps/UnfilteredSyphon `8950f27` (`src/main/system.c`) as orientation. The prototype's `_tcache_size` is 0x9800. In retail the linker computes 0x9000 from the verified overlay load addresses 0x80146630 and 0x8013D630. This absolute size has no storage. The cached path passes zero to the completion callback. The stream path passes the context word through `DataStreamCallback`, which restores the first filename byte. The stall callback ignores that argument. MAIN C 500,620 B. No Data, overlay or regional credit changes.

- Round 294 adds US MENU `MenuPlayerReady` (`0x8013FA58–0x8013FAC0`, 104 B). The callers at `0x8013FAEC` and `0x8013FC70` both mask the result to a byte. Both now use named bindings. Retail adds the active-state and flag checks to the prototype selection logic.
- Round 296 adds US MENU `MenuClosePositionEditor` (`0x801411F8–0x801412E4`, 236 B). The exit table at `0x801463B8` points to this routine. The six label handles and position fields agree with `MenuOpenPositionEditor`. Retail adjusts the display origin before saving the edited coordinates.

Both names are authored. Prototype orientation comes from MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c` (`func_80139A50` and `func_8013B04C`). Each routine contributes once to MENU Code. No MAIN, Data or regional change.

- Round 299 corrects a US MAIN inventory error. The prototype match at `0x800D37A8` identifies display data, including `gAmbientLight`, between two routines. The 84 bytes move from unmatched Code to unmatched Data. This removes one provisional function with no gain in matched bytes or functions. The overlay loader and private probe now distinguish named inline Data from call targets. See `docs/BYTEMATCH.md`.

- Rounds 297, 298 and 300 add three US MENU brightness callbacks after the separate round 299 MAIN Data correction. The opening callback `MenuOpenBrightnessEditor` (`0x80144AF0–0x80144C18`, 296 B) saves the low byte of `gAmbientLight` in the high byte. `MenuAcceptBrightness` (`0x8013FD44–0x8013FD78`, 52 B) replaces it with the cursor value before popping the menu. `MenuCloseBrightnessEditor` (`0x8014118C–0x801411F8`, 108 B) removes the line and quad, then expands the signed byte into three channels. The callback pointers are at `0x80146374`, `0x8014630C` and `0x801463A8` respectively.

The names are authored. Prototype orientation comes from MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c` (`func_8013E480`, `func_80139CE4` and `func_8013AFC8`). Both PS1 versions match independently. Count 456 unique MENU Code bytes, with no additional MAIN, Data or regional change.

- Round 301 adds US MENU `MenuOpenLevelOption` (`0x8013F948–0x8013FA58`, 272 B), the callback at `0x801462F8`. The name is authored. The prototype table places `func_801399C4` after `func_80139994` in MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c`. Retail dispatches eleven cursor values and passes its three confirmation callbacks to `MenuShowMessage`. Their declarations now reflect the argument sent by `MenuConfirmSelection`. Both compiled jump tables match the 44 bytes at `0x8013DDCC` owned by `D_MENU_8013DD90`. No new Data, MAIN or regional credit.

- Round 302 adds US MENU `MenuSelectDebugOption` (`0x8013F7A0–0x8013F8EC`, 332 B) at callback slot `0x801462F0`. Its 13-entry table begins at `0x8013DD94`. The prototype `func_80139738` at `0x8013977C` and `0x801397A4` accesses the mapped `gObjectives` and `gMissionFailed`. Their paired retail accesses are at `0x8013F818` and `0x8013F824`.
- Rounds 303 and 304 add `MenuEnableCheat` (`0x801414A0–0x80141590`, 240 B) and `MenuDisableCheat` (`0x80141590–0x8014167C`, 236 B). The calls at `0x80142D1C` and `0x80142D04` consume the returned status. The two eight-entry tables start at `0x8013DDFC` and `0x8013DE1C`. The paired stores agree with `MenuGetCheatFlags`, whose four globals now use their prototype names.

Prototype orientation for rounds 302–304 comes from MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c` (`func_80139738`, `func_8013B2B0`, `func_8013B38C`). The callback names are authored. Across rounds 301–304, both versions of each routine reproduce 1,080 unique MENU Code bytes and all 40 table entries. The tables remain part of the existing Data object. MAIN, regional and matched Data totals stay unchanged.

- Round 305 adds US MENU `MenuMoveJoyMapCursor` (`0x80141B9C–0x80141DE0`, 580 B). The callback pointer at `0x8013DD54` and calls at `0x8014255C` and `0x80142574` agree. The original accesses all fourteen 12-byte items up to `0x80146268`, including item 13. Both item views now cover the same range. The 14-entry switch at `0x8013DE3C` remains part of `D_MENU_8013DD90`. The authored name follows the controller mapping page. See MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c`, `func_8013B8F8` for the prototype logic. Retail uses different heading selectors and label colors. No new Data, MAIN or regional credit.

- Round 306 adds US MENU `MenuMovePairedItemCursor` (`0x801402CC–0x8014057C`, 688 B). Authored name. See MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c`, prototype `func_8013A220`. Retail changes the sound, heading and colors and omits the prototype single-row reset. Both direct calls (`0x8014084C`, `0x8014086C`) follow the map readiness and nonempty checks. The builder stores two labels per active row at `0x80143D54` and `0x80143E08`. Entries 9 and 10 of the cursor dispatch table point here, but `MenuMainSelect` excludes the corresponding preview choices 1 and 2. The heading-skip loop assumes a selectable row. The 13 entries in each cursor, item-table and exit vector now have consistent bounds including page 12. No MAIN, Data or regional change.

- Round 308 corrects the Round 43 US MAIN `ParticleUpdate` entry. Dispatch slot 16 points to `0x80055F5C` at `0x80102BB8`. The preceding routine has already returned. The initial signed halfword load from GP + `0xE34` reads `particleBreathFlag` at `0x80116A9C` for the branch at `0x80055F80`. The November prototype's `particle.c` routine at `0x80057A90` also loads its flag before the prologue, using a word there. The host helper at `0x80055F60` remains callable for compatibility and no longer supplies a second inventory start. The full 1,504 bytes up to `0x8005653C` match. This replaces the former 1,500-byte body, adds four MAIN C bytes and removes one provisional function. No additional matched functions, Data, overlay or regional credit.

- Round 309 names the US dispatch adapters for `GameSysJoystick` and `ParticleUpdate` from the November MAP. Slots 4 and 16 agree in both builds. The ID load at `0x80034C28` feeds the runtime lookup that follows the prologue at `0x80034C30`. The latter is a host continuation. The 2,100-byte retail joystick span through the return before `GameSysJoystickSetMode` remains unmatched. The two host adapters retain their existing return values. See `config/symbol_updates_batch10.json` for identity evidence. One fewer provisional function and no new matching credit.

- Round 310 corrects `PlayerReinit` to `0x80027C4C–0x80027D3C` (240 B). INIT at `0x801537F4` and MENU at `0x8013F92C` both call the load of `gObjPlayer` before the prologue. The prototype at `0x80029128` confirms the no-argument signature. The old 232-byte match omitted this load.
- Round 311 corrects `NPCCopKilledWashington` to `0x80066B08–0x80066D74` (620 B). SUBWAY2 at `0x80146B70`, PARK at `0x80146F40` and SUBWAY at `0x801482B0` each supply five arguments. The SUBWAY selector returns 0, 1 or 3. The entry loads `gPlayerOffset` itself, also seen at prototype `0x800660B8`. The two objective-related globals use their MAP names and remain access views. The old 612-byte match compared against an uninitialized local. The host dispatcher now accepts the original five-argument entry and retains the six-argument helper. See MrSapps/UnfilteredSyphon `8950f27`, `src/main/player.c` and `src/main/npc.c`. Together these two corrections add 16 MAIN C bytes and remove two provisional boundaries. No additional matched functions, overlay, Data or regional credit.

- Round 312 recovers `InterfaceUpdate` (`0x8003FB0C–0x8003FC44`, 312 MAIN C bytes). Dispatch slot 14 at `0x80102BA0` and its prototype counterpart at `0x800FCBE0` both point to the initial load of `gInEOLState`. The prototype MAP identifies the routine at `0x8003FF00` and flag at `0x80110248`. The two skipped calls correspond to `NPCLosCheck` and `NPCAim`. The host continuation at `0x8003FB14` receives the flag and remains callable. Its inventory start is removed. The ten switch targets match the existing 40-byte `D_80011CF8` Data object. No new Data, overlay or regional credit. See MrSapps/UnfilteredSyphon `8950f27`, `src/main/interface.c`.

- Round 313 adds `LevelAddingObjectiveInstruction` (`0x80017D78–0x80017DD4`, 92 MAIN C bytes). SUBWAY constructs `0x80017D78` in the third argument at `0x80149084–0x80149088` and calls `SysExeTickQueueTimer` at `0x8014908C`. After 20 ticks, `GameCamCheckScriptCamDoneCallback` retries or calls this entry with no arguments. The provider at `0x80148590` clears itself through the setter at `0x8001747C`. The old host continuation at `0x80017D7C` takes the loaded provider and is excluded from function counts.
- The November MAP pair `0x800171C8` and `0x800178EC` shares the provider at `0x8010F658`. Both retail operations use `0x80115CC4`. The legacy MAIN API called `LevelSetObjectiveInstructionsCallback` at `0x8001746C` instead writes the adjacent movie callback at `0x80115CC0`. Its public name and address remain for compatibility. The SUBWAY PS1 binding already targets `0x8001747C`. See MrSapps/UnfilteredSyphon `8950f27`, `src/main/level.c`. No Data, overlay or regional change.

- Round 314 adds the CAS sequence check `sub_8002833C` (164 MAIN C bytes). Its only direct caller at `0x800291D8` passes the request on the stack and consumes the low result byte. The corresponding prototype call at `0x8002A630` targets an unnamed static routine. The two 41-word bodies differ only in the jump to the return path and the call to `CASGetAnimSequence`. The adjacent rule check now declares all three slot states, consistent with the sequence starter. Its bytes are unchanged. See MrSapps/UnfilteredSyphon `8950f27`, `src/main/cas.c`, `func_80029794`. The name remains numeric because the MAP supplies no function name. No Data, overlay or regional change.

- Round 317 adds the US MENU handler `MenuApplyCheatCode` (`0x80142790–0x80142950`, 448 B). Authored name. The four input records at `0x801463BC` supply the loop index passed at `0x801432C0`. The handler sets the level count, enables unlimited ammo, toggles the flag checked by `DamageGobjCAS2`, or selects the zoom and XA cue. The prototype debug actions in MrSapps/UnfilteredSyphon `8950f27`, `src/menu/menu.c`, share some calls. No direct prototype identity is claimed.
- Action 3 reads the SUBWAY object index only on level zero. SUBWAY writes -1 at `0x80148F88` and the object loop index at `0x801494B8` to `0x80149B04`. A missing object takes the same path as distance below 160. The fuzzy distance helper reads three coordinates per point. Only the MENU handler earns Code credit. No MAIN, Data or regional change. Splitting the enclosing unknown range adds two units to the function denominator.

- Round 318 adds `UseBeaconUpdate` (`0x8002C378–0x8002C3E8`, 112 MAIN C bytes), resolving the Round 130 call dependency. The November MAP labels `0x8008BCF0`. The class-111 lookup, source masks and both calls in slot 46 agree. Retail delegates the light change to `sub_8002C2E8`. See MrSapps/UnfilteredSyphon `8950f27`, `src/main/pickup.c`.
- Slots 46 and 89 of `0x800FC8E4` point to `BOMBObjDispatch` and `INTERACTObjDispatch` respectively. Both slots in retail `0x801028A4` point to `sub_80091D08`, so no single MAP name is assigned to that dispatcher. Its two calls at `0x800920C8` and `0x8009210C` correspond to the prototype bomb paths at `0x8008CF74` and `0x8008CFA4`. No Data, overlay or regional credit.

- Round 319 adds US `iSubdivideLoop` (`0x800C956C–0x800C964C`, 224 MAIN C bytes). The existing authored name describes the helper called twice by `EGSDisplaySubdividePolys`. Pass 1 visits type 3. Pass 0 visits the other types. Packet overflow stops iteration and the result counts 40-byte packet units.
- The November MAP and the prototype loop at `0x800CD3AC` identify `gSubdivideCount`, `gSubdividePolys`, `gPacketAreaFull` and `gPacketAreaEnd`. US setup clears the count and overflow flag at `0x800C98A0` and `0x800C98A8`. The producer at `0x800D4FE8` and consumer agree on a 20-byte retail stride, versus 16 bytes in November. The US renderer receives the entry and its ordering table. No separate MAP name is claimed for the helper. No Data, overlay or regional change.

## US overlay follow-up: MENU and INIT

Two existing US drafts from rounds 272 and 278 now have independent retail
input evidence. Both names are authored. See MrSapps/UnfilteredSyphon
(`8950f27`, `76bbd940`, used with permission) for prototype orientation only:
the November menu format and object dispatch are not retail contracts.
The two native/guest pairs add 504 Code bytes once, with no MAIN, Data,
regional or scope changes.

- MENU `MenuStreamNextMapTexture` (`0x80143B50–0x80143C6C`, 284 B).
  INIT at `0x8014DC14–0x8014DC24` stores the DLF base plus field `0x68`
  at `0x80116AF4`, distinct from the load header at `0x80116B94`.
  MENU takes this directory through `0x80017FFC` at `0x80144FE4` and
  passes it to `OpenHogForStreaming` at `0x801452DC`. The call at
  `0x80143FD0` starts `MAP1.TIM` with context zero. `DataStreamCallback`
  forwards the context, and the call at `0x80143C38` advances it by one.
  All 20 US v1.0 FOG extents were checked against their disc inventory.
  In each, the MENU.HOG header, offsets and packed names agree with the
  DLF directory through the last name (not the padding). Five levels have
  no maps, twelve have one, SILO has two, and SUBWAY and SUBWAY2 have three.
  All map blocks fit `0xF000`. `EGSHogGetBlockInfoFromHeader` compares
  complete names, so `StreamHogBlock` returns 5 without queuing a callback
  on the first missing map. The highest reachable sprite index is 2;
  `MAP17.TIM` cannot be reached.
- INIT `InitConfigureSwitchObject` (`0x80150E9C–0x80150F78`, 220 B).
  This is not `SWITCHObjInit`. MAIN dispatch table `0x801028A4` slots
  46 and 89 share `0x80091D08`, which passes the runtime and class on
  message 2. Comparing the DLF world records with their standalone BINs
  found nine class-46 objects (PARK 5, PARK2 1, SUBWAY 2, SUBWAY2 1)
  and six class-89 objects (WHOUSE and WHOUSE2, three each). None uses
  ID 666 or an invisible class. `InitCreateRuntimes` sets the ID and
  health pointer to the corresponding record plus `0x38`.
  All 15 model names are `BOMB.TMD`. `LevelFindModels` resolves the
  first group to `BOMB.GMD` and the second to `BOMB.HMD` with `BOMB.HAN`
  in their respective permanent HOGs. Thus `LevelCreateGOBJ` takes neither
  the empty-name nor the missing-model path. On successful level load,
  `EGSAnimSimpleCreate` or `EGSAnimHMDCreate` supplies the animation at
  runtime offset 8 and `LevelCreateGOBJ` restores the health pointer at
  `0x18`. The timer uses the already matched `UseBeaconUpdate`.

## US overlay follow-up: CAVE, PARK2 and SUBWAY

- CAVE `CaveHandleObjectTransition` (`0x80148D5C–0x80148F04`, 424 B).
  The call to `ObjectSetMovieDoneCallback` at `0x80149204` registers
  the signed object-ID callback. The round 271 draft omitted the second
  argument of `sub_80017ED8` (`LevelObjectiveAdd`). The existing MAIN
  definition and the `LevelObjectiveAdd(2, -1)` call in MrSapps/UnfilteredSyphon
  `8950f27`, `src/cave/cave.c`, support the no-quip argument. It belongs
  to the objective call, not to `TerrainGetSectorIdByName`. The non-34
  path assumes an initialized second level NPC, as in `NPCGobjInit` for
  path kind 4. This is a match for the standalone US CAVE bank, not
  evidence that the SILO FOG loads it: that directory names WHOUSE.
- PARK2 `Park2TriggerLinkedBlast` (`0x80146958–0x80146A5C`, 260 B).
  MAIN calls this entry for class 66 with the source object and message
  sender. The PARK2 FOG contains one class-66 object (8), linked to
  class-60 object 9. The round 268 draft now saves the signed link before
  the two calls and keeps the linked runtime distinct from the source.
  The stores use the health record at runtime offset `0x18`.
- PARK2 `Park2InitializeDisplayPools` (`0x80147630–0x801477E0`, 432 B),
  called at `0x80147408`. The round 263 draft now indexes textures 2–5
  independently of the quad pointer increment, following the 72-entry
  loop in MrSapps/UnfilteredSyphon `76bbd940`, `src/park2/park2.c`.
  The fifth group at `0x8014A648` is also the final light, not a separate
  allocation. The nine pool records end where the groups begin. The
  point-source initializer leaves the frame at offset 4 intact. The
  one-argument frame call uses the observed PS1 interface; MAIN's extra
  host parameter is unused.

- SUBWAY `SubwayShowFacingMessage` (`0x80148CBC–0x80148DB4`, 248 B).
  `SubwayWatchPlayer` and `SubwayHandleUseMessage` pass a runtime and
  a local position. The round 256 draft now follows the mutable position
  parameter and signed object ID in `SubwayCommArrayCheckFacing`
  (MrSapps/UnfilteredSyphon `76bbd940`, `src/subway/subway.c`).
  Only the first three vector components are needed. `TextAddMarker`
  receives the ID, caption, 60 ticks and a null sprite pointer.

All four names are authored. Prototype source used with permission for
orientation. Only the four US bank ranges count (1,364 Code bytes total);
no MAIN, Data or regional change.

## US SUBWAY special-object callback

`SubwayPrepareExitMovie` (`0x801488C8` to `0x80148AC0` exclusive, 504 B)
is registered at `0x80149180`. The round 272 draft now uses the same
switch bit at `0x80149910` as `SubwaySwitchObjectiveResult`, the signed
`SubwayObjectiveResult` binding, and the objective/quip flow of
`SubwaySpecialObjectCallback` in MrSapps/UnfilteredSyphon `76bbd940`,
`src/subway/subway.c` (used with permission). The US-only unlinked path
remains from the retail draft. The first movie name fits in the 128-byte
name field of the 156-byte request at `0x80149914`; its end is the
separate index at `0x801499B0`. The callback passed to `SysStall` is
`SubwayShutdown`. No new Data, MAIN or regional credit.

## US TITLE slot writer

`TitleWriteSaveSlot` (`0x80147F28` to `0x80148070` exclusive, 328 B)
is passed as a confirmation callback at `0x8014838C` and called at
`0x801483A0` and `0x8014A2AC`. The round 251 draft now reads the signed
level from `gSysInfo[0]` using MAIN's array view. `TitleSelectSaveSlot`
checks the five-slot index. `sub_800932AC` supplies 256 bytes and word
32 for the two time arrays. The level copies and callback follow
`CardOverwriteAnswered` in MrSapps/UnfilteredSyphon `76bbd940`,
`src/title/title.c` (used with permission); the time copies and two
queued operations are retail-specific. The MOVIE card calls use the
existing `TitleCreateCardFileConfirm` bindings without additional credit.

Separate hold: `TitleDisplaySlotTimes` at `0x801491B8` matches with an
eight-byte local buffer, but `%d:%02d` needs nine bytes including NUL
starting at 720,000,000 ticks. The save accessor returns a full word.
The increment in `src/xport/game_main.c` has no cap, and the restore in
`src/recovered/counterpart_matches.c` checks sums but copies the full
word. The buffer starts at `sp+16` and the first saved register is at
`sp+24`. Do not credit without a proven input bound or a safe matching draft.

## US TITLE card-menu sprites

`TitleUpdateCardMenuSprites` (`0x80149328` to `0x8014952C` exclusive,
516 B) is referenced at `0x80146C78`. The round 276 draft uses the
indexed RGB accessors and branch-local writes from MrSapps/UnfilteredSyphon
`76bbd940`, `src/title/title.c`, with permission. The US-specific header
keeps the existing regional context unchanged. The helpers are inlined,
not separate functions for credit. `src/xport/game_batch119.c` confirms
four 44-byte sprites, RGB at offsets 20–22, the frame threshold of 629,
and the nine-word controller map restored on exit. The open flag and
frame counter belong to resident MOVIE; neither adds Data or MOVIE credit.

## US PARK2 segment retirement

`Park2RetireFireSegment` (`0x801477E0` to `0x80147A8C`, end exclusive,
684 B) follows the display-pool initializer. The call at `0x80147BF8`
passes the segment, a mutable stack position and the display view.
The round 276 draft uses the pool bases and shared index from
`FlamethrowerJetLanded` in MrSapps/UnfilteredSyphon `76bbd940`,
`src/park2/park2.c` (author permission via Discord per the user).
US retail checks `ParticleFireShow` before updating the light and
sound object, and clears the key on failure.

The 72 quads end at `0x8014B8A0`. Retirement indexes nine keys there;
the initializer clears only the first five. All nine are zero in the
authenticated bank. The nine pool lights and five group lights are the
same storage used by `Park2InitializeDisplayPools`, not new Data.
The US PARK2 FOG has five consecutive class-42 objects (39 through 43).
`InitCreateRuntimes` assigns them runtimes, and MAIN dispatch table
entry 42 selects `NPCGenDispatch`, which records the first ID even
without terrain generators. The three rotating slots use IDs 39–41.
Only the PARK2 Code extent counts, once across both source bodies.

## US INIT mode-six lines

`InitUpdateModeSixLines` (`0x8014D4F4` to `0x8014D5A0`, end exclusive,
172 B) tests the interface mode, not the mission number. The three
direct calls are at `0x8014D4AC`, `0x8014DEE8` and `0x8014E2C0`.
The round 260 draft's old `0x80145098` binding was one bank too low.
The line builder and cleanup in `game_batch64.c`, the update in
`game_batch66.c` and `D_INIT_80155098` agree on three 24-byte records
ending at `0x801550E0`. The update walks the tags by pointer and writes
the indexed second endpoint at offset 20, packing both coordinates as
16-bit values. No separate endpoint array or additional Data credit.

## US INIT level dispatch

`InitResetLevelDispatch` (`0x8014E0CC` to `0x8014E1B8`, end exclusive,
236 B) is called at `0x8014DF14` with the phase. The caller ignores
the result. The round 266 draft uses the reset grouping, separate tick
assignments and final indexed call from `LevelSpecificInit` in
MrSapps/UnfilteredSyphon `76bbd940`, `src/init/init.c` (author permission
via Discord per the user). The six resident callees match the MAIN
entries. US retail retains its own flag resets and does not make the
prototype camera pitch call.

The signed level selects one of 21 pointers in the already credited
84-byte `D_INIT_8014C128`. Each pointer is aligned and in range in the
standalone bank named by the corresponding `D_INIT_801545F4` entry.
This verifies the table, not which bank is loaded in every FOG. In
particular the SILO/WHOUSE caveat still applies. No callback body,
table Data, MAIN or regional credit is added.

## US INIT object paths

`InitAttachObjectPath` (`0x8015389C` to `0x801539A0`, end exclusive,
260 B) has seven direct INIT calls, including `EFFECTSObjInit`,
`ELEVATORObjInit`, `FIREObjInit` and `LASERObjInit`. The guest adapter
in `game_batch139.c` confirms that zero velocity rejects the path
independently of the optional two-node check. The round 277 draft now
groups the two `LevelGetPathInfo` outputs, checks the count before
relocating the point array and reads the velocity alongside the newly
allocated movement pointer. `GameSysInitMoveInfo` allocates 424 bytes;
the three word stores are at offsets 356, 360 and 384. Both assertions
use `bin/init.c` at `0x8014C284`, lines 2403 and 2435.

Across 20 authenticated US FOGs the seven class-54 records with
non-null paths have space for the eight-byte header and all eight-byte
points. The field at object offset 44 also carries other classes'
payloads; this is not a claim that every nonzero value denotes a path.
No MAIN, Data or regional credit is added.

## US SUBWAY2 countdown

`Subway2FinishBombCountdown` (`0x80146930` to `0x80146A44`, end
exclusive, 276 B) is the target of `Subway2ObjectHit` at `0x80146BE0`
and the five-second callback registered at `0x80146E84`. The address
alias in the shared regional header predates this US match. The revised
draft uses scoped health pointers and a signed passage ID from
`Subway2BlowPassage` in MrSapps/UnfilteredSyphon `76bbd940`,
`src/subway2/subway2.c` (author permission via Discord per the user).
Retail updates both records before the calls and passes the same
four-word position buffer to `ObjectBigExplosionFX` and `DamageExplosion`.

The SUBWAY2 FOG's overlay matches the standalone bank. Its world has
one passage (204, class 88), rubble object (206, class 118), bomb
(0, class 46) and agent (209, class 53). The agent's reference is
zero, the bomb ID, not the passage ID. The permanent HOG contains
`DEVICE.GMD`, `GATEM.GMD`, `BOMB.GMD` and `CHEMO.HMD`. MAIN dispatch
table `0x801028A4` selects `NPCObjDispatch` for class 53. On successful
initialization `NPCObjDispatch` creates the agent animation and
`NPCGobjInit` sets state 2, not the state 4 rejected by
`ObjectMatchToRefID`. The runtime health pointers come from
`InitCreateRuntimes` and `LevelCreateGOBJ`. No Data, MAIN or regional
credit is added.

## Deferred header batch (do once, at a session end)

These need shared-header edits, so they were held back from the per-round batches:

- SysPostMessage takes `uint8_t` id and priority parameters on PS1. Its exact 888-B PS1 body is currently sub_80015364, with the original-name linker alias retained. Unifying that C definition name needs a coordinated caller/header edit that preserves the widened native forwarding interface.
- An access view for D_80102ADC.
- The SfGameCameraModeConfigure signature.
- GetVoiceVolume (0x800C31E8, 648 B) takes an `int16_t program` second parameter. Its C
  (prototype snddrv.c, UnfilteredSyphon draft) is exact under `-G8 --dont-force-G0 --expand-div`
  with that signature. The current `int32_t` declaration gives 652 B. Recheck the callers in
  sound_b.c and counterpart_matches.c after the edit.
