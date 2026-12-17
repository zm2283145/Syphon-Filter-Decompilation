# Syphon Filter decompilation — restart handoff, 2026-12-17

The user asked the current publisher and regional-verifier rounds to wrap up.
Both sessions are stopped. Do not start a new round until the user resumes.
This file cannot record its own commit; read `git log` and the Actions page
for the final published state.

## Published state

- US 1.0 (`SCUS_942.40_MAIN`): **817,724 / 817,724** main-core code bytes and
  **203,660 / 203,660** supported overlay code bytes are exact (100%).
- PAL Italian (`SCES_019.13_MAIN`): **1,528 / 2,082** functions,
  **522,304 / 818,624** code bytes (63.80%) after Round43. Supported Italian
  overlays remain 11 functions / 2,976 bytes.
- Other regional reports are unchanged: Japan 480,172 / 818,168, PAL English
  472,084 / 819,316, PAL French 470,872 / 817,600, PAL German
  469,868 / 817,572, PAL Spanish 470,460 / 818,624, US v1.1 48,500 / 817,856.
- Joint US native link (`tools/native_link.py --prioritize`): MAIN 1,993
  functions, 557,468 code bytes, 80,264 data bytes. It has not moved since the
  HMD ordering-table proof because no new retail evidence has turned up.

### Work published in this session's last rounds

| Commit | Change |
| --- | --- |
| Rounds 37–43 | 22 Italian functions (14,736 bytes) verified by the regional verifier and integrated unchanged, each followed by a README row update. |
| `ba25e9f5` | SWITCHObjDispatch jump table owns 164 bytes; 4 compiler padding bytes are recorded as `unowned_alignment_pad`. |
| `58bee380` | Seven Italian save-continue assertion-line macros. |
| `18c0d774` | Italian SysInitSound assertion-line macro (`SF_SYS_INIT_SOUND_LINE`, US 449, Italian 454). |

## How a round is integrated

1. The verifier freezes on a published pin and hands over a source-only commit
   (seven regional proof/config/report/doc paths), its patch and
   `final-validation.json` hashes.
2. The integrator applies the patch to the pin in the hash-pinned WSL Linux
   toolchain, checks the tree, runs `tools/check_repo.py --staged` and a clean
   full regeneration. US must stay 817,724 exact and the other regional
   reports must stay byte-identical.
3. Push the verifier commit unchanged, add the README row in a separate
   commit, push, confirm `ls-remote`, watch CI and send the pin back to the
   verifier for independent confirmation.

Shared-source changes requested by the verifier (assertion-line macros, table
ownership) are made only between rounds. Each needs a clean full regeneration,
`pytest -q tests/test_matching.py tests/test_overlay_matching.py
tests/test_bytematch.py` (118 tests) and refreshed US/REV1 progress digests.

## Holds — do not credit or retry old forms

- `TextActivateAllWindows` (524 bytes): the original forms a pointer one
  element before the array start. Seven defined rewrites compile to 496–520
  bytes; only the incomplete `SfTextWindows[]` extern is published.
- `SysInitSound` (836 bytes): the assertion macro is published, but two runtime
  pointers (`D_8011601C`, `D_801167E8`) and the VAB/MIDI/LIBSND provider
  bindings are not independently proved.
- Italian `TextInitialize` (spare Y 90→95 plus five views), localized
  `StringInit` 104, objective 344 and `LevelMissionFailed` 464 variants,
  joystick +92, countdown geometry, `AimReset`'s three word views, the death
  camera 1116 data views, memory-card writer 744 / loaded 560, menu 476 and the
  opaque helper at `800d8e0c` are variants or context only.
- INIT, ENTER and other provider/SDK contexts carry no C, Data, residency or
  all-bank credit.
- US native linking: avoid the known boundaries (`gCameraAnim` overlap,
  `0x80152D58`, `gImages` +0, `mCobjInfo` record 0, the `SfOvlEntry` roots).

## Next steps when resumed

1. Confirm `main` matches the last published commit and CI passed.
2. The verifier's next lead is the LIBSND dependency set reached by
   `SysInitSound` (SsInit, SsSepOpen, SsSeqOpen, SsSetMVol, SsSetTableSize,
   SsSetTickMode, SsVabTransBodyPartly). Each relocation still needs its own
   binding and boundary proof; `SsSetTickMode`'s default graph is not closed.
3. Keep the 1 MiB ledger/report guard. Move old inline proofs into
   fingerprinted round manifests instead of relaxing it.
4. Resume US native linking only with new retail evidence.

Private inputs, original executables, SDK archives and build outputs stay
outside Git. Local stashes (`ta-loop-variants`, `los-ready` and an older
regional WIP stash) hold unpublished experiments; preserve them.
