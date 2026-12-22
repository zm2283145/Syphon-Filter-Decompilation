# Syphon Filter Decompilation

[![ByteMatch](https://bytematch.dev/zm2283145/SyphonFilter-xport.svg?version=SCUS_942.40_MAIN&category=core&label=Main%20core%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/SyphonFilter-xport/SCUS_942.40_MAIN?category=core)
[![US code linked](https://bytematch.dev/zm2283145/SyphonFilter-xport.svg?version=SCUS_942.40_MAIN&category=core&label=US%20code%20linked&measure=complete_code_percent)](https://bytematch.dev/zm2283145/SyphonFilter-xport/SCUS_942.40_MAIN?category=core)
[![US data matched](https://bytematch.dev/zm2283145/SyphonFilter-xport.svg?version=SCUS_942.40_MAIN&category=core&label=US%20data%20matched&measure=matched_data_percent)](https://bytematch.dev/zm2283145/SyphonFilter-xport/SCUS_942.40_MAIN?category=main_data)
[![US data linked](https://bytematch.dev/zm2283145/SyphonFilter-xport.svg?version=SCUS_942.40_MAIN&category=core&label=US%20data%20linked&measure=complete_data_percent)](https://bytematch.dev/zm2283145/SyphonFilter-xport/SCUS_942.40_MAIN?category=main_data)

Both US revisions link all **1,021,384 tracked code bytes** and
all **153,656 tracked data bytes** across MAIN and the supported
overlay scopes. This includes 44 bytes of verified input-section alignment.
Four unclassified bytes in the TCACHE file remain outside the tracked inventory.
See [published link coverage](docs/BYTEMATCH.md#published-link-coverage)
for the two-disc checks, the five partial PAL links and the data ranges.

The PS1 matching build produces a genuine objdiff report for ByteMatch.
The authenticated supplied US retail executable is the required target.
Prototype MAP names and existing prototype proofs remain useful reference
evidence, but a prototype counterpart, byte match or runtime/API qualification
is not required for retail acceptance. Existing certified regional and prototype
support is retained, not inferred for new retail-only routines.
Current US 1.0 main-core coverage: **817,724 / 817,724 bytes (100%)**,
including hand-written assembly and verified SDK objects.
The two supplied US builds also report separate Code/Data categories for all
18 overlays; mission categories explicitly contain partial supported scopes.
US 1.0 matches **203,660 / 203,660 supported overlay Code bytes (100%)**:
191,372 game bytes and 12,288 linked MOVIE SDK bytes. `overlay_sdk` is a
subset, not additional credit. All 54,464 supported overlay Data bytes match.
Across MAIN and supported overlays, the [US aggregate](https://bytematch.dev/zm2283145/SyphonFilter-xport/SCUS_942.40_MAIN?category=)
matches **1,021,384 / 1,021,384 Code bytes (100%)** and **153,656 / 153,656 Data bytes (100%)**.
See [overlay scope inventory and limits](docs/OVERLAY_SCOPES.md).
The primary US entry also tracks `main_data` (the executable's initialized
.rdata/.data/.sdata plus 120 bytes inside .text, **99,192 / 99,192 bytes**
rebuilt exactly from `src/data/` C) and `sdk` (main-core code from linked Sony PsyQ libraries,
`0x800E3D80`-`0x801028A4`, also counted in `core`). Twelve zero bytes at
`0x800D2BE4` are counted as presumed padding by owner decision, so they are
outside the Data total and earn no credit. This is an accounting assumption,
not proof of alignment. Counting them as unmatched Data instead gives
99,192 / 99,204 MAIN and 153,656 / 153,668 aggregate Data bytes.
See [ByteMatch](docs/BYTEMATCH.md).
See [matching build](docs/MATCHING.md) and [tracker setup](docs/BYTEMATCH.md).
Eight retail build entries share this code under the same ByteMatch project.
Each has independent fingerprints, regional linker bindings and a CI report.
Supplemental rows below retain their last certified totals; they are not new
retail-publication prerequisites or additional unique reconstruction credit.

| Supplied build | Tracker version | Matched main-core functions | Main-core exact bytes |
| --- | --- | ---: | ---: |
| US supplied base | `SCUS_942.40_MAIN` | 2,356 / 2,356 | 817,724 / 817,724 (100%, including assembly and SDK) |
| US v1.1 (verified identical input) | `SCUS_942.40_REV1_MAIN` | 2,356 / 2,356 | 817,724 / 817,724 (100%, shared US inventory) |
| Japan | `SLPS_022.16_MAIN` | 2,356 / 2,356 | 818,036 / 818,036 (100%, 64 / 34,000 hand-written assembly, 551 / 125,732 SDK; 132 bytes of data inside `.text` left out) |
| PAL English | `SCES_019.10_MAIN` | 2,358 / 2,358 | 819,184 / 819,184 (100%, 64 / 34,000 hand-written assembly, 553 / 125,796 SDK; 132 bytes of data inside `.text` left out) |
| PAL French | `SCES_019.11_MAIN` | 2,356 / 2,356 | 817,468 / 817,468 (100%, 64 / 34,000 hand-written assembly, 551 / 125,732 SDK; 132 bytes of data inside `.text` left out) |
| PAL German | `SCES_019.12_MAIN` | 2,356 / 2,356 | 817,440 / 817,440 (100%, 64 / 34,000 hand-written assembly, 551 / 125,732 SDK; 132 bytes of data inside `.text` left out) |
| PAL Italian | `SCES_019.13_MAIN` | 2,358 / 2,358 | 818,492 / 818,492 (100%, 64 / 34,000 hand-written assembly, 553 / 125,796 SDK; 132 bytes of data inside `.text` left out) |
| PAL Spanish | `SCES_019.14_MAIN` | 2,358 / 2,358 | 818,492 / 818,492 (100%, 64 / 34,000 hand-written assembly, 553 / 125,796 SDK; 132 bytes of data inside `.text` left out) |

The US v1.1 entry is an explicit whole-executable identity alias of the supplied
base inputs. Shared version totals are not additional unique reconstruction
work. See [regional builds and scope](docs/REGIONAL_VERSIONS.md).

Overlay code is counted apart from the main core, against each release's own list
of overlay routines. All five PAL releases match every overlay routine: 523 game
routines (191,428 to 191,540 bytes) and 17 PsyQ modules (12,288 bytes) each. Japan
matches all 524 of its game routines (192,092 bytes). The PsyQ library code in its
MOVIE overlay is not matched, and that total leaves it out. These are code bytes.
The PAL releases also match their data from source: 100,684 to 101,624 bytes in the
main executable and 55,504 to 57,236 bytes in the overlays. All of it is also linked
as one image per PAL release. With three supplied game archives, that gives each
executable and 17 overlay files byte for byte; `TCACHE.OVL` is not included. See the
[PAL handoff](docs/PAL_HANDOFF_2026-12-22.md) and the
[Japan handoff](docs/JAPAN_HANDOFF_2026-12-22.md).

Five already-published square-root and trigonometric value callers now have
30 complete regional C proofs: 1,440 per-version verification bytes, not new
unique reconstruction or SDK-algorithm credit. Their full inline evidence is in
`config/regional_math_value_followup.json`; the historical regional ledger is
unchanged.

The independently reconstructed SF1 `EGSDisplayGetHMDSector` matches all92 bytes
in US and prototype originals. It takes the HMD address in A0, not SF2's A1,
and calls the existing SF1 point-sector212 routine.
Only the new92-byte caller receives additional US credit; its three-word guest
vector no longer assumes adjacent scalar locals. See `config/display_hmd_sector.json`.

The camera-frame getter (24 bytes) and ambient-light setter (32 bytes) also
match both US and prototype originals. Their 56 unique bytes use minimum
observed global views, not reconstructed data allocations. The setter preserves
full-word, modulo-32-bit addition rather than masking or OR-ing color channels.

Eight additional callers add 464 unique US bytes, independently matching both
US and prototype originals. Their native and guest bodies live in
`character_animation_controls.c` and `game_control_callers.c` under the recovered
source directories. These are authored module groupings, not original source-file
attributions.

| Original prototype name | US entry | Prototype entry | Whole bytes |
| --- | --- | --- | ---: |
| `CASGetCurrentAnim` | `80028B20` | `80029F78` | 120 |
| `PlayerRightFootCASAnimCB` | `80024604` | `80026540` | 40 |
| `PlayerLeftFootCASAnimCB` | `8002462C` | `80026568` | 40 |
| `iElectronicStopShockSnd` | `8002DD98` | `8002BD44` | 36 |
| `GSAddAnim` | `80081DBC` | `80081664` | 100 |
| `SniperToggleMode` | `8002FAF8` | `8003088C` | 36 |
| `InterfaceRadarTurnOff` | `8003C8C4` | `8003CF38` | 44 |
| `InterfaceRadarTurnOn` | `8003CA38` | `8003D0AC` | 48 |

CAS reuses the canonical 76-byte record and existing verified handle lookup,
storing the signed animation halfword before rereading the potentially aliased
frame word. Foot requests preserve signed-low16 selection and fullword results.
`GSAddAnim` captures the secondary display before the first request and rereads
mode afterward. Sniper returns the provider's low8 bits, not a boolean; radar
stores its byte before invoking the provider and preserves provider mutations.
Other providers remain opaque through retained production adapters. Signatures
and minimum data views do not establish original C declarations, callback
typedefs, complete allocations or additional Data matching. Prototype proofs,
the identical US alias and emitted padding add no unique reconstruction credit;
non-US regional totals remain unchanged.

Two further callers add 196 unique US bytes: `DamageDestroyImmediately`
(120 bytes, US `8006A2B8`, prototype `80069470`) and `PlayerJumpCASAnimCB`
(76 bytes, US `80024C40`, prototype `80026898`). Their authored source groupings
are `damage_controls.c` and `character_animation_controls.c`. Damage receives
reason then fullword index, marks the state byte, reloads the health token,
captures the callback before the health halfword store, and passes signed-low16
index then reason to that opaque callback. Jump selects signed-low16 index and
forwards the state token and all three remaining words without root writes.
Both preserve fullword results and provider mutations. The canonical object
table and 76-byte stride are reused; no provider algorithm, original callback
typedef, complete layout, storage allocation or Data matching is claimed.
The complete 128/80-byte emitted sections remain guarded, without padding credit.
See `config/actor_control_callers.json` for whole-original pins and API limits.

The [matching workflow](docs/MATCHING_WORKFLOW.md) documents cached development
builds, focused checks, compiler trials and batch integration.
It also covers [automated C drafts](docs/LEAF_DRAFTS.md) and
[bounded compiler searches](docs/permuter-matching.md).

This is [zm2283145's fork](https://github.com/zm2283145/Syphon-Filter-Decompilation)
of [psxports/SyphonFilter-xport](https://github.com/psxports/SyphonFilter-xport).
The upstream Git history is preserved, with our changes committed on top.

A symbol-assisted continuation of [SyphonFilter-xport](https://github.com/psxports/SyphonFilter-xport),
using a locally supplied November 11, 1998 prototype to identify retail code.
The imported source retains its original MIT license and attribution.

The supplied retail v1.0 and v1.1 executables are byte-identical. All 101 files
common to those two disc images are identical; differences in their file sets
are dummy padding and backup logs. These results identify these supplied images,
not every regional release or disc bearing the same version label.

## Current work

- Existing upstream source has 579 address-to-name mappings recorded, including
  prototype-backed display and SDK names. Significant leading underscores are
  preserved; automatic counterpart mappings retain their stated confidence.
- Address aliases name 169 retail addresses. Another 173 constant address
  expressions now use existing aliases, without adding data allocations.
- The initial layout migration moved 68 definitions into 12 modules; six moves
  had direct path evidence and 62 used name-prefix inference. A further 21
  existing functions now occupy files identified by bounded original assertions.
- All 35 confirmed original relative source paths represented; unassigned paths
  are explicitly labeled, uncompiled placeholders.
- The initial 243 camera, joystick, path, animation, frame, interface, texture, text,
  pickup, target, physics, file, archive, list, memory, music, math, display, save and SDK
  routines reconstructed or reused and compared with original MIPS code,
  including adapters and dispatch. 238 have prototype counterparts; the transform
  wrapper, raw-word joystick direction setter, path-point position caller and
  multi-sprite position helper and collision Y-negation routine
  have retail-only evidence.
- All 243 compile and link to the exact supplied retail bytes at their
  original addresses using the pinned PS1 toolchain.
- The US 1.0 report lists 2,357 provisional main-core code spans with 2,354 matched
  and 3 unmatched. These include SDK allocations and individual functions.
- Report units are build groups, not a count of original source files or tasks.
  Build groups include unknown ranges containing many function spans.

The multi-sprite position helper has a separately exact432-byte native body and
two-byte width access. Its retained guest keeps the authored scratch result and
signed16-y API; guest PS1 matching and an original return ABI are not claimed.
The full448-byte historical exclusion, including16 overhang bytes, is retained.

The authored `CollisionNegateYValues` native routine matches368 retail bytes,
using genuine native pointers and a flexible member tail, not a four-slot pool.
Its existing guest API and scratch-result transport remain compatible; neither
an original return declaration nor guest PS1 matching is claimed. See
`config/collision_face_y.json` for the partial views,400-pointer cache and limits.

The upstream-first audit has verified 64 existing main implementations, adding 4,100
exact bytes. The [source census](docs/UPSTREAM_SOURCE_CENSUS.md) separately
records source presence, duplicates, placeholders and remaining work. Its counts
do not certify additional matching code.
Retained source remains evidence for executable-led reconstruction; source
presence alone is not proof of a match.
The current backlog contains 1,265 non-abort source work items. The historical
bounded256-byte CPU-leaf audit records25 raw-equal candidates,117 retained-source
nonmatches and19 context blockers, not current unfulfilled routine counts.
The SDK coordinate initializer now has a separately reconstructed exact native
body; its retained scalar form is still nonmatching. Larger/calling/GTE routines
are not certified or exhausted by that bounded audit.
The retained clock initializer preserves two word clears, one byte clear and
its full-word callback registration request. Neither the SDK registration nor
the callback body gains C credit or a formal callback interface.
The retained point-source On92/Off76 controls preserve their fullword interfaces
and reuse the real list routines. Their minimum8B prefix and minimum4B
`gPointSourceList` head views do not establish original layouts or allocations.
The drawing-environment getter returns only the named SDK data address. The CD
initializer preserves both SDK requests and returns0 even when they fail; only
its retained fatal port boundary changes to the existing nonfatal adapter.
Neither wrapper certifies SDK algorithms, data layout or runtime success.
The retained tangent caller preserves fullword sine-then-cosine requests,
mandatory output and zero-cosine status7 without division. Its named engine
divider and SDK dependencies gain no additional C credit or inferred units.
Its complete100B body also independently matches all six distinct non-US builds;
the600 regional verification bytes are not additional unique reconstructed C.
The complete inline regional evidence is compact JSON under the unchanged
1 MiB source-file cap; every historical decoded proof and claim is retained.
The80B voice-field lookup preserves signed-low16 selector aliases and scans
only bit positions0..23. Its two retained decompiler repairs are explicit,
not unchanged-source equivalence. The32B XA query returns the genuine
dependency's low8 bits, not a boolean. Its existing fullword getter now selects
the independently observed US/prototype RAM word; that12B dependency receives
no additional C matching credit.
The independently reconstructed24B `SysSoundIsXAQueued` compares one complete
anonymous word with `0xFFFFFFFD` and returns0/1; its minimum4B view does not
reconstruct the XA state machine, original storage type or runtime guarantee.
Its first ordinary native and guest whole-C links match both distinct originals.
The same complete24B predicate independently matches all six distinct non-US
builds; the144 regional verification bytes add no unique reconstructed C.
The88B `EGSMathINT_SolveLinear3VectorEquationForParameters` copies12 fullwords
from an observed minimum60B stride16 input view into a local48B transpose before
one provider call. Its second argument and returned word remain opaque and
unnarrowed. Native and guest C match both originals. The different2700B prototype
and3100B retail providers receive no solver C credit; production retains the
existing US backend, and caller-contract tests use a separate explicit boundary.
The unique complete168B pair disambiguates Off, whose standalone normalized
shape is nonunique. Its regional counterparts are recorded separately.

Three additional portable numeric candidates have scoped scalar behavior tests.
They remain nonmatching and host-only; the production SDK routes are preserved.
SetVideoMode and CdSyncCallback also have tested, production-enabled C source.
Both remain nonmatching and contribute no exact bytes. The video wrappers use
real recovered state; the CD callback word retains its canonical RAM owner.
Known original data names include generatorInfo, npcNumGenerators,
gNextTickAllowMsgLongText, gPointSourceCount, gPointSourceArray, gStaticChunkEnd
and gEndOfMemory. `gInfraredModel` and `gSnifferAnim` are independently confirmed
by both MAP listings and their complete registration word stores; their minimum
views do not recover original declarations or allocations. The existing `gVabBlock` address name is independently
confirmed by both complete sound-bank lookups and both prototype MAP listings.
`GsIDMATRIX` retains its confirmed MAP name through a minimum32B RAM-copy view,
not an original declaration, allocation or embedded data payload.
Authored
binding labels identify bounded views, without claiming complete declarations.
The text timer and point count now use their confirmed original names in C;
new object/model table views also retain their original MAP names.

Automatic relocation-based names remain candidates until reviewed. File
attribution records distinguish direct compiled-path references from name-prefix
inference. Original local variable names and complete structure definitions are
not present in the flat linker map and must be reconstructed.

This is an early research project. The full port has not been built or tested
for playability here. The incremental PS1 build links reconstructed functions
into their original address slots; it does not yet build a bootable whole game.
Symbol coverage is not a decompilation completion percentage.

## Layout

```text
src/xport/             Imported port, with symbol-assisted cleanup
  s/                   Known core paths; per-function attribution is recorded
  bin/                 Known secondary paths; ownership remains evidence-based
  recovered/           New guest-memory implementations; file ownership unresolved
  game_batch*.c        Remaining drafts awaiting attribution and verification
src/main/              Matched US MAIN C, grouped into game modules (docs/SOURCE_LAYOUT.md)
  psyq/                Matched PsyQ SDK routines, one file per library
src/overlays/          Matched overlay C, one file per overlay
include/sf/            Partial structures with checked field offsets
config/                Authored provenance and migration metadata
tools/                 Disc triage, symbol comparison, migration and Git checks
tests/                 Tool tests and C-versus-MIPS behavior comparisons
docs/                  Findings, evidence levels and next steps
```

Read [the comparison report](docs/COMPARISON.md) and
[upstream attribution](docs/UPSTREAM.md). The complete original map, extracted
assets, string dumps and per-match research outputs remain local under
`analysis/` and are not tracked.

## Source-only Git policy

The root `.gitignore` starts by ignoring everything, then permits source,
configuration, tests and authored documentation. Disc images, archives, game
executables, assets, original maps and generated analysis remain excluded.
No Git LFS pointers to game data are used.

Enable the repository's additional index check after cloning:

```sh
git config core.hooksPath .githooks
python tools/check_repo.py --staged
```

The hook checks the complete next-commit index and rejects inputs and binary
files even if force-added. CI repeats this check. Keep game inputs in ignored
`local/` and generated extraction/comparison output in ignored `analysis/`.

## Reproduce local research

Python tools use the standard library; Capstone is optional for disassembly.
Supply your own disc images and retain the extracted files locally. For example:

```sh
python tools/inspect_psx_disc.py "path/to/prototype.bin" --out analysis/prototype-1998-11-11
python tools/analyze_prototype_map.py analysis/prototype-1998-11-11
python tools/inspect_psx_disc.py "path/to/retail-1.0.bin" --out analysis/retail-1.0
python tools/inspect_psx_disc.py "path/to/retail-1.1.bin" --out analysis/retail-1.1
python tools/compare_builds.py --prototype analysis/prototype-1998-11-11 --retail analysis/retail-1.0 --other-retail analysis/retail-1.1 --out analysis/comparison
```

The one-time import/migration tools document how the upstream baseline was
created. Do not rerun migration over an edited source tree. Its provenance is
retained in `config/source_migration.json`.

## PS1 matching build

Supply the retail executable and overlay banks locally. Set `SF_PSYQ_LIB` to
the PsyQ 4.3 LIB directory and `SF_PSYQ_LIB_44` to the 4.4 LIB directory for
MAIN's CDREAD exception. MOVIE's VLC decoder needs the pinned PsyQ 4.2
`LIBPRESS.LIB` in `SF_PSYQ_LIB_42` (default: the sibling `4.2/LIB`). Install WSL Ubuntu with `cpp` and
`binutils-mipsel-linux-gnu` (or use native Linux), then run:

```sh
python tools/matching.py
python tools/matching.py --verify
```

The first command downloads pinned open-source tools, compiles C, links at the
original addresses, and runs objdiff. It generates an ignored `objdiff.json` for
the objdiff UI and stages metadata under `config/progress/SCUS_942.40_MAIN/`.
The second rebuilds and verifies that report without needing game inputs.
Compiler-generated switch tables also need exact, independently checked data
fingerprints. Their bytes stay outside the main-core code progress measure.

## Validate the new C

Install pytest, then run:

```sh
python -m pip install "pytest>=8,<10"
python tools/build_host.py
python -m pytest -q
```

Host tests need MSVC on Windows or a C compiler on Linux. The leaf functions can
be built without the Windows SDK. Differential tests use hash-checked local
executables and skip when those inputs are absent; no game fixtures are fetched
or bundled. The small test interpreter models branch and load delay slots and
fails on unsupported instructions. Its scope is the selected reconstructed
routines and explicitly recorded call sequences.
Camera callers are checked with real activation, display, mode selection,
default-mode and joystick code. Only the large camera apply dependency remains
stubbed in these full chains. Separate libraries retain labeled stubs for earlier
caller contracts. The prototype scans through mode 20 and uses 28-byte joystick
records; retail scans through mode 12 and uses 24-byte records. Dedicated test
builds preserve those differences. Checks include whole binding tables, global
state, output aliases, reloads after calls and saved-register/stack preservation.
The stubbed apply implementation is not certified.
The movement-command caller, dispatcher and five-argument wrappers are checked
with three explicit leaf stubs. Their command routing, selected fields, state
resets, pointer side effects and O32 stack argument are verified; those leaf
implementations and the larger apply routine remain work in progress.

The full imported Windows project is in `src/xport/platform/win/SF.sln`.
It expects the separate xport runtime at ignored `local/xport/src/`, plus the
Windows SDK and original upstream build prerequisites. Those dependencies are
not bundled. A host test DLL is not a runnable game or PS1 executable.
