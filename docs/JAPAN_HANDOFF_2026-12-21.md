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

## Paused 2026-12-21 (owner request, to free the PC)

Exact state:

* Published on main: round26 (`335b675a`, Actions run 50905513474, success).
* Round27 (`8dc2a1da`, this commit's parent) is on `claude/sf1-japan-dec20`
  only, NOT on main. Its integration passed (Japan rebuilt without cache,
  US uncached build 817,724/817,724 with both US reports unchanged, US 1.1
  and all five PAL ledgers unchanged, `pal_evidence` passes). The fresh-dir
  gate was stopped during pytest: every gate step before pytest returned 0
  (US verify, both ByteMatch runs, `us_evidence`, `pal_evidence`, match,
  report and publish for all seven regional versions); `check_repo` and
  the targeted pytest still have to run (`check_repo` needs a git index, see
  `local/japan-drafts/scripts/chk.sh`).
* Rounds 28-29 (unverified for publishing; not committed): 30 routines,
  12,712 B, Japan would be 2,206 / 2,388, 730,740 B (89.31%). The round tool
  built every row twice without cache, and the integration rebuilt the whole
  Japanese ledger exactly and the uncached US build (100%, reports
  unchanged); the US 1.1/PAL rebuilds and the gate did not finish. Saved as
  `local/japan-drafts/rounds28-29-UNVERIFIED.patch` (source, README, docs)
  with staged ledgers/proofs in `local/japan-drafts/round28-29-staged/`;
  the edited files are still in this worktree. One more comment-only header
  edit is pending (`scripts/usfix29.sh`).

First command on resuming (WSL, low priority, from a fresh fetch):

    nice -n 19 bash ~/sf1-claude-japan/local/jp/gate.sh /tmp/g27.tar   # or re-tar round27 first

then `chk.sh` with the round27 docs (`local/japan-drafts/docs27`), and if
everything passes, fetch origin/main, fast-forward and push `8dc2a1da` to
main. Then re-run `scripts/integrate29.sh` (round28 is already applied in
`~/sf1-claude-japan`), `usfix29.sh`, and a full gate before publishing
rounds 28-29.