# Overlay Code/Data progress scopes

The main executable and each supported overlay have independent objdiff
categories within the same retail version. `core` is the main executable;
`overlays` aggregates only supported overlay banks. Individual IDs such as
`overlay_movie` and `overlay_tcache` supply each bank's Code and Data measures.
The core category retains its original code denominator and exact C counts.
Overall version totals also include the supported overlay Code/Data ranges.

`config/overlay_scopes.json` is a reviewed scope inventory, selected by a
matching configuration's `overlay_scope_inventory` field. Each supported bank
has a whole-file SHA256, raw load address, source-owner placeholder, and disjoint
code/data/unclassified ranges with individual hashes. Their union must cover
the whole file. Unclassified bytes are excluded from both denominators. These
are authored role classifications; original retail section names, types,
initialized/BSS split and source-file ownership remain unknown where stated.

The supported US scopes include MOVIE code and data plus the explicitly data-only
TCACHE bank; additional reviewed banks are listed in the inventory. A data-only
category has a zero Code denominator; it does not claim an executable was
recovered. Remaining overlays, scripts and potential bytecode formats stay
pending until their native loading/program format and meaningful rebuild
comparison are established. Pending records never create empty progress
categories: objdiff can otherwise display misleading100% for an empty scope.

## Generation and verification

The ordinary `tools/matching.py` generation authenticates each enabled original
file and range, then invokes the real pinned objdiff CLI. Original payloads and
generated objects stay under ignored `local/`. The report is never replaced by
hand-computed totals. Each version owns its separate generated project/report.

Unknown overlay code/data ranges are target-only units, with no base object and
no reconstructed-C or data credit. Unique `__unrecovered_code_range_BANK_N`
symbols are provisional spans, not recovered original functions or an original
function census. Data ranges use explicitly authored object placeholders. The
report objects are section-relative ELF32/MIPS ET_REL wrappers: payloads remain
unchanged and actual runtime addresses remain in the authenticated inventory.
This avoids incorrect objdiff data sizing from high-address executable wrappers.

ROM-free verification loads the declared partition without requiring local game
files. It independently checks the core entry inventory and exact-byte ledger,
every overlay range/placeholder, global Code/Data totals, category totals and
zero credit for unknown ranges. Source digest and scope-inventory provenance bind these
checks to the frozen configuration. Existing synthetic configurations without
an overlay field remain supported; newly generated projects always have `core`.

`config/overlay_matching.json` separately records integrated whole functions.
The inventory is one file per version, named by each matching config's
`overlay_matching_inventory`: `config/overlay_matching.json` holds US 1.0
(`SCUS_942.40_MAIN`) and `config/overlay_matching_ntsc-u-v1.1.json` holds US 1.1
(`SCUS_942.40_REV1_MAIN`). Each version file is an index naming one unit file
per overlay bank, `config/overlay_matching/<version>/<ID>.json` (the unit object,
named by its `id`); `tools/overlay_inventory.py` loads the expanded catalog
(`load_inventory`), writes it back (`save_inventory`) and digests index plus
unit files for provenance. No single source file approaches the 1 MiB check_repo
limit (`tests/test_overlay_matching_inventories.py`).
The matching build compiles native and guest bodies independently with the pinned
PS1 tools, links each at its authenticated raw-overlay address, and compares
full sizes and hashes. A typed overlay ledger binds source, context, profile,
toolchain and linked artifacts. Genuine objdiff base objects come only from
these compiled functions. Unknown gaps stay target-only; Code partitions remain
complete and disjoint. ROM-free CI recompiles and checks the same ledger.

Overlay rows use the configured profile with no compiler extras. The only
reviewed assembler variant is `--expand-div` (the maspsx divide trap expansion
MAIN rows already use); retail must contain the `break 7` trap sequence and the
row must still be exact. Call targets bind to MAIN `.text`, to an entry of the
same bank, or, with an explicit `bank` and `identity_evidence`, to an entry in
the qualified code of a named peer bank whose load range does not overlap the
caller's (for example TITLE calling MOVIE memory-card routines while both are
resident; MENU shares MOVIE's addresses and is never a valid peer for TITLE
there). Local authentication additionally requires the peer target to follow a
`jr ra` pair or start a qualified code interval, so a mid-function address cannot
be named. `absolute_symbols` names evidenced link-time constants (non-zero,
word-aligned, below 0x00200000) that retail loads with `la`; they can never
name RAM or code.

US 1.0 MOVIE has 4,512 bytes of verified game Code and 12,288 bytes of
independently linked SDK Code, or all 16,800 bytes. Its 4,668 Data
bytes are separately matched. US v1.1 retains its independent 4,228-byte
MOVIE Code proof without SDK credit. Report spans are not a function census.

### PsyQ library code inside overlays

Library code can sit in an overlay under a game-side name, so credited overlay rows are
audited byte-for-byte against the pinned PsyQ 4.3 libraries with
`tools/audit_overlay_library.py` (local: needs the raw banks and `SF_PSYQ_LIB`). It
finds every library module whose whole `.text` (64 bytes or more) is placed in a bank,
relocation-aware with the `tools/sdk_functions.py` KEEP masks, and fails if a credited
row lies inside one. Audit of 2026-12-06 (US 1.0): MOVIE.OVL holds LIBPRESS (LIBPRESS
0x8013E9D0-0x8013F060, BUILD 0x8013F060-0x8013F150), LIBMCRD (LIBMCRD
0x8013F4E0-0x80140E50, USERFUNC 0x80140ED0-0x80140FE0, BIOS 0x80140FE0-0x80141690)
and LIBCARD (CARD, INIT 0x80141690-0x80141760, PATCH, END). 25 previously credited MOVIE
rows (848 bytes: the DecDCT* routines, Movie_DecDCTBufSize, MovieGetDecodeWord,
MemCardEnd/Stop/Callback, UserFuncComplete, the eight funcEvSp* stubs, _card_open,
_card_close, _chk_card_event(_x), StartCARD, StopCARD) lie inside those modules; they
are de-credited and kept, hash-pinned, under the unit's `library_routines` with their
archive/module evidence, because the selected production-dispatch harness still
executes four of them. The 18 remaining credited MOVIE rows (including MovieSetupDecode,
MovieOpen, MoviePlayNextFrame and both WaitTillFinishDrawFrame routines) and every
credited row of the other 16 banks lie outside any placed module (293 - 25 = 268 rows
checked). A matching single-routine module under 64 bytes is not evidence: TITLE,
CHOPPER and MOVIE have 16-48 byte call wrappers or setters whose relocation-masked
shape equals SsInitHot, GsSetProjection or OpenTIM while their calls reach game code in
the same bank.

#### US 1.0 MOVIE SDK reporting

Run `python tools/verify_movie_sdk.py` with the original US bank,
`SF_PSYQ_LIB` pointing to the pinned 4.3 LIB directory and `SF_PSYQ_LIB_42`
pointing to the pinned 4.2 LIB directory (default: the sibling `4.2/LIB`).
Unlike the masked placement audit, this links the nine whole objects above
and the 4.2 `VLC_C` object **without reading relocation values from retail**.
For the nine 4.3 objects it resolves 299 jumps, 314 HI/LO pairs and
32 absolute table entries from object expressions, MAIN exports and explicit
address bindings, then compares all `.text` and `.rdata` bytes against the
authenticated bank. Mutable data and BSS are address bindings only.

The MPEG decoder at `0x8013F150`–`0x8013F4E0` is the PsyQ 4.2 `VLC_C`
object from `LIBPRESS.LIB` (dated 1998-01-21, 81,950 bytes, SHA256
`318ecc3ce69cebdc934434335f7ad77f1763999b00270b8c1ea9f1f7dec792b4`), taken
from the archive.org item `psyq-420.7z`. Its 912-byte `.text` has 12 HI16/LO16
relocations, all against its own `.data`, and no external references. Its
placement follows from link order alone: `.text` starts where BUILD's ends and
ends at LIBMCRD; its 48-byte `.data` starts where BUILD's ends (`0x8014299C`)
and ends at LIBMCRD's (`0x801429CC`). The 4.2 `LIBPRESS` and `BUILD` objects are
identical to 4.3, so only `VLC_C` comes from 4.2. PsyQ 4.3, 4.4 and the
[4.5 comparison archive](https://github.com/FoxdieTeam/psyq_sdk/tree/c2ef6aec5823c6ca3a2ceef4ee370495e92fa4d2/psyq_4.5/lib)
have a 16-byte-shorter `VLC_C` that does not set COP0 Status bit 17, and match
only 207 of 224 relocation-masked words. The 4.2 archive, like the 4.3 and 4.4
archives, is a private checksum-pinned input and is never committed or
redistributed.

The ten objects contribute **12,176** of their 12,192 linked `.text`
bytes. The last 16 bytes of END are verified but outside Code. The only
exception to the 64-byte minimum is the seven 16-byte LIBCARD services
at `0x80140E50`–`0x80140E90` and `0x80141760`–`0x80141790` (ends exclusive):
C171, C172, A78, A80, A74, A75 and A76. Each requires its own named jump
relocation at the pinned offset in the verified LIBMCRD or INIT object,
an export at offset zero and unique, exact, unpatched text at its assigned
address in the authenticated bank. The generic placement audit is unchanged.

`tools/matching.py` builds separate objdiff bases from these linked objects.
The `movie_sdk` ledger records the 17 allocation fingerprints, independently
of the game compiler ledger. ROM-free CI reproduces the manifest and checks
the partition and report, not the private archives. The `overlay_sdk` category
is a subset of `overlay_movie` and `overlays`, never additional bytes. Its
symbols denote allocations, not individual recovered game functions. These
units earn no Data, functional or linked-completion credit.

A successful private probe alone does not change reported progress. Recovered
data likewise needs an authored,
reproducible comparison; copying original bytes or zero-fill is not credit.

`tools/build_overlay_dispatch.py` and its execution tests verify the five
selected production paths: unchanged dispatcher/error functions, guarded page6
cases, and actual runtime pointer-conversion functions. The other page/core
defaults are projected only after proving these targets have no earlier owner
or pre-switch effects. Platform APIs, single-threaded locks and a bounded
ordinary-RAM bus are explicit test boundaries. This certifies the selected
paths, not the complete port, GTE algorithms, MMIO, faults or concurrency. The
separate `tools/host_compat/calls.c` pointer-token adapter is host test support
and is not represented as the production runtime.

## Private raw-overlay probes

`tools/probe_overlay.py` consumes a reviewed manifest under `local/`. It requires
US1.0 main-image/core/real-startup-GP authentication, raw overlay identities,
qualified disjoint code domains, a complete target interval and pinned first
source/header hashes. Independent entry, extent, incoming, ownership, API and
original/emitted-namespace clearances are mandatory manifest attestations.
They are review certificates, not automatic proof that a contract is correct.

Every dependency has an independently reviewed entry and explicit extent kind:
whole function or reference-only entry context. Main code and overlay domains
stay separate. The existing linker guards validate each disjoint domain before
their symbol assignments are combined; raw overlay headers are never fabricated
as PS-X executables. Overlay images cannot overwrite permanent main code, data
views cannot intersect any qualified code, and simultaneous overlay images
cannot overlap. Different banks reusing one runtime address are distinct inputs,
not interchangeable providers.

The probe uses one ordinary pinned CDK/G8 compiler trial with the established
assembler configuration. Inputs, objects, compiler diagnostics and original
files remain local; it performs no tracker update or source promotion. Preserve
first results and failures according to the current matching handoff. Use
`--check-only` for manifest/authentication/linker preflight without compilation.

## Tooling tests

`tests/test_overlay_scopes.py` uses authored fixtures to check whole-file/range
hashes, exact partitions, excluded gaps, pending scopes, separate Code/Data and
category accounting, ROM-free checks, provenance and rejection of false credit.
Where the pinned local objdiff CLI exists, it generates an actual report for an
authored core plus unknown overlay code/data and verifies their measured totals.
`tests/test_probe_overlay.py` checks the raw probe's authentication and disjoint
namespace guards without game inputs or compiler downloads.

## Current US overlay inventory

Both supplied US builds independently authenticate these identical overlay files.
Code/Data values below are supported bytes. US 1.0 matches 191,372 game
and 12,288 SDK Code bytes out of 203,660, plus all 54,464 supported Data
bytes. Mission scopes are minima, not complete bank inventories.
The other retail versions retain their independent main-executable category.
Regional whole-file differences and aliases are tracked separately in
`regional/overlays/tracking.json` (see [regional versions](REGIONAL_VERSIONS.md)).
All 18 Japanese files and all 18 in each PAL release differ from US. The bounded
first regional native scope is the already-published INIT `InitClearRecords`
body (68 bytes per image), with independent loader/entry and complete native/guest
C proofs in `regional/overlays/evidence.json`. Remaining bytes and all regional
data/padding scopes stay unmapped. The canonical regional generator/verifier
adds only this independently qualified 68-byte Code denominator and its exact
68-byte native/guest counterpart per build. Partial-scope category labels and
summary metadata retain the unknown remainder explicitly; no regional scope
or compiled-C credit follows from whole-file differences or US scope boundaries.

| Overlay | Scope | Code bytes | Data bytes | Unclassified bytes |
| --- | --- | ---: | ---: | ---: |
| MOVIE | Supported partition | 16,800 | 4,968 | 16 |
| TCACHE | Data only | 0 | 36,860 | 4 |
| INIT | Supported partition | 33,012 | 3,908 | 0 |
| MENU | Supported partition | 31,912 | 4,576 | 0 |
| TITLE | Supported partition | 13,972 | 6,452 | 0 |
| LEVSPEC | Supported partition | 2,616 | 1,624 | 0 |
| BASEEXT | Supported partition | 15,756 | 5,912 | 0 |
| CATACOMB | Supported partition | 4,456 | 1,340 | 0 |
| CAVE | Supported partition | 11,220 | 3,180 | 0 |
| CHOPPER | Supported partition | 17,600 | 4,384 | 0 |
| MUSEUM | Supported partition | 4,620 | 1,276 | 0 |
| MUSEUM2 | Supported partition | 4,620 | 1,268 | 0 |
| PARK | Supported partition | 8,608 | 5,704 | 0 |
| PARK2 | Supported partition | 9,348 | 13,812 | 0 |
| SUBWAY | Supported partition | 11,188 | 2,340 | 0 |
| SUBWAY2 | Supported partition | 3,860 | 908 | 0 |
| SUBWAY3 | Supported partition | 8,460 | 1,432 | 0 |
| WHOUSE | Supported partition | 5,612 | 2,556 | 0 |

Level banks are promoted one at a time from a partial minimum to a whole-.text partition (BASEEXT first,
round 3): Code is the interval between the `.rdata` and `.data` sections that `config/overlay_data.json` already
records for the bank, and the bank's `evidence.text_partition` records the checks: every word decodes, the
interval splits into routines that each end in `jr ra` plus its delay slot with no data or padding words
between them, the first routine starts with a stack prologue (WHOUSE: a leaf that begins with a global load), and every `j`/`jal` target lies in MAIN
`.text`, the bank's own `.text` or the co-resident INIT bank (LevelCreateGOBJ, PathSetupEX). The prefix and
suffix stay Data; unrecovered routines stay provisional range placeholders, not a function census.

The Data column above is the original scope inventory. The data partition is now owned by
`config/overlay_data.json` (id word + `.rdata`, `.data`, excluded zero BSS tail per overlay;
see [BYTEMATCH](BYTEMATCH.md#overlay-data)), which replaces these data ranges at load time.

Use ByteMatch category `core` for the main-executable display. The `overlays`
aggregate and individual `overlay_*` categories have independent Code/Data
measures. Scripts, level logic formats and other possible programs remain
documented pending scopes until their execution format and rebuild comparison
are established; they are not published as empty completed categories.
