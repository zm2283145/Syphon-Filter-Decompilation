# SF1 MAIN matching: resume notes, 2026-12-07

This is where the SF1 US-retail MAIN matching rounds stopped, when the user asked all agents to stop.
Acceptance is still exact US retail bytes only. ByteMatch metadata must stay honest, and no forcing
constructs are allowed: no empty asm barriers, no dummy, steering or padding locals, no register
hints, and no `volatile` on ordinary variables.

## Last published state

- Last matching batch: 270214a (batch 29). It added sub_80083800, sub_8008398C, sub_80066D74 and
  sub_80027AB8 (4 routines, 1,592 B).
- MAIN exact code: 381,364 / 817,844 B.
- Batch integration appends to `src/recovered/demo_map_matches.c`. Routines that used
  MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation
  credit it in their comments and commit messages.

## Unpublished near miss

- sub_8002E55C (408 B): object damage-state update; its prototype counterpart is the object.c
  static at 0x8002D190 (UnfilteredSyphon func_8002D190).
  - The probe is natural C: an int16 `type`, an armor/health third and two-thirds split, the
    0x2C/0x38 part pairing, and a state change that writes two unused position/direction vectors.
    Those dead vector stores are present in retail as well.
  - Flags: `-G8 --dont-force-G0 --absolute-externs=gameObjectsInfo`.
  - Every instruction matches except one. Our build copies the `type` argument to `$8` (one extra
    `move`, 412 B), while retail keeps it in `$5` and puts the health-record pointer in `$6`.
  - Tried without effect: dropping the separate health-record local, and an int32 parameter with
    an `(int16_t)` compare.
  - Next idea: pass the object as a typed pointer parameter. This needs the typedefs at file scope.

## Parked (blockers recorded)

- sub_8003CED0: retail frame is 40 B; reaching it needs an unused 8-byte block.
- sub_80087528: retail re-applies `andi 0xff` to a CSE'd target value before the compare.
- TerrainStreamCallback: retail reloads `-1` on every loop iteration; our build and the prototype
  hoist it.
- sub_8001A7AC: retail frame is 16 B, against our 8 B.
- sub_8003F4B0: aspsx's `.comm` rule. The original interface.c defines mTargetCursorPosition at
  file scope, so this needs file-scope definition support plus a bss ownership decision.
- Older register-allocation-only residuals:
  - sub_800E1C18
  - PickupAddUseMsg
  - sub_8006CB74
  - sub_8008BFEC
- EGSDebugAssert needs an authored-ASM scope.

## Next fresh candidates (best-first)

- sub_800669B4 (348 B, npc.c area)
- sub_80016B98 (412 B, game.c area)
- Then the next unmatched MAIN routines by size.

Check `origin/main` and the claims folder before taking any of these.

## Deferred header batch (do once, at a session end)

These need shared-header edits, so they were held back from the per-round batches:

- sub_80088154 returns `int32_t`.
- SysPostMessage takes a `uint8_t` first parameter.
- An access view for D_80102ADC.
- The SfGameCameraModeConfigure signature.
