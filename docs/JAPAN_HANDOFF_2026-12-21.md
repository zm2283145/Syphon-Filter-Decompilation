# Japan (SLPS_022.16_MAIN) handoff, 2026-12-21

Successor to [the 2026-12-20 handoff](JAPAN_HANDOFF_2026-12-20.md). All
figures are for `SLPS_022.16_MAIN` alone; they are shared with other
versions and must not be summed with them. Round details:
`docs/REGIONAL_VERSIONS.md`, sections "Japan rounds 24-25" onwards.

## Totals (main core, 818,168 code bytes)

| Category | 2026-12-20 (round 25) | Now (round 30) |
| --- | ---: | ---: |
| Authored C (matched) | 1,634 / 590,640 B | 1,743 / 651,824 B |
| Hand-written assembly (US classification) | 44 / 15,596 B | 64 / 34,000 B |
| PsyQ SDK rows | 473 / 94,180 B | 473 / 94,180 B |
| **Matched total** | **2,151 / 2,377, 700,416 B (85.61%)** | **2,280 / 2,408, 780,004 B (95.34%)** |

Overlays are unchanged (INIT 444 + MOVIE 1,132 = 1,576 B, nine
functions). Japan has no joint link file, so there is no Japanese
"linked" measure; everything above is matched.

## Done

* Round 26: nine shared C routines (2,240 B), unchanged source.
* Round 27: sixteen routines (15,372 B) that take existing PAL branches.
* Round 28: ten Japanese C variants and nine shared routines (10,384 B).
* Round 29: three assertion-line routines and eight newly paired (2,328 B).
* Round 30: 20 Japanese-source variants (22,988 B), 34 shared C routines
  (7,872 B) and the 20 remaining hand-written assembly routines (18,404 B).

## Still uncredited

* `NPCLosCheck` (6,552 B): builds exactly. Its overlay call needs a reviewed
  Japanese CHOPPER entry in the overlay registries and
  `regional/versions.json`. That file is shared, so every regional report
  must be regenerated; agree the timing with whoever is working on PAL.
* `StringMissionCompletedMsg` (8 B): no unique window between credited
  neighbours.
* The Japan-only 104-byte frame routine at `0x800D7C48`: no US counterpart,
  so the ledger has no row format for it.
* About 27 KB of SDK ranges that the PAL-style partition rules leave out.

## Next steps

1. The CHOPPER overlay entry, then `NPCLosCheck`.
2. A row format for region-only routines, then `0x800D7C48`.
3. Japanese joint link (scoped only, nothing built). It needs an SLPS
   profile in `regional/joint/pal_profiles.py`, Japanese startup-cleared
   storage bounds, handling for the different SDK tail, and its own evidence
   file beside the PAL one in `link/`.

Several routines still open in PAL now have Japanese variants that may help:
`iTextAddStringCommon`, `EGSDisplaySort`, `JoystickUpdateLook`,
`PickupObjectTake` and the `String...` family.

## Working copies

Scripts and saved drafts: `local/japan-drafts/` (git-ignored). WSL
integration copy: `~/sf1-claude-japan`. The scripts in its `local/jp` include
`roundjp.py` (stage a round), `int.sh` (integrate it) and `gate.sh TAR`
(full gate on a `git archive` of the commit). `gate.sh` creates a git index
first, because `check_repo` fails without one.
