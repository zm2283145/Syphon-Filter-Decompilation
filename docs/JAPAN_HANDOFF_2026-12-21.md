# Japan (SLPS_022.16_MAIN) handoff, 2026-12-21

Successor to [the 2026-12-20 handoff](JAPAN_HANDOFF_2026-12-20.md). All
figures are for `SLPS_022.16_MAIN` alone; they are shared with other
versions and must not be summed with them. Round details:
`docs/REGIONAL_VERSIONS.md`, sections "Japan rounds 24-25" onwards.

## Totals (main core, 818,168 code bytes)

| Category | 2026-12-20 (round25) | Now (round26) |
| --- | ---: | ---: |
| Authored C (shared, matched) | 1,634 / 590,640 B | 1,643 / 592,880 B |
| Hand-written assembly (US classification) | 44 / 15,596 B | 44 / 15,596 B |
| PsyQ SDK rows | 473 / 94,180 B | 473 / 94,180 B |
| **Matched total** | **2,151 / 2,377, 700,416 B (85.61%)** | **2,160 / 2,379, 702,656 B (85.88%)** |

Overlays are unchanged (INIT 444 + MOVIE 1,132 = 1,576 B, nine
functions). Japan has no joint link file, so there is no Japanese
"linked" measure; everything above is matched.

## Done

* Round26: nine shared C routines (2,240 B), unchanged source, built
  twice without cache under `SF_VERSION_NTSC_J`.

## Next steps

1. Round27 (in progress): 16 routines that compile exactly once the
   Japanese build takes the PAL branches (`SF_VERSION_NTSC_J` added to the
   PAL guards in five modules and to the Italian assertion-line macros in
   `include/sf/regional_source_lines.h`). US and PAL preprocessing is
   unchanged.
2. `InterfaceSetup`: two immediate words differ (constant-only).
3. Japanese-only C variants for the 16 routines with real differences,
   smallest first.
4. Pair the 71 unpaired routines; scope a Japanese joint link.

Scripts: `local/japan-drafts/scripts/` (git-ignored). WSL working copy:
`~/sf1-claude-japan`.