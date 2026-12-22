# ByteMatch connection

Project: [Syphon Filter Decompilation](https://bytematch.dev/zm2283145/SyphonFilter-xport).
The owner registered it. CI publishes one **VERSION_report** artifact per version, containing
`report.json`, `functional.json` and `link-scope.json`. Only successful default-branch
push runs become history, per the [official guide](https://bytematch.dev/docs/getting-started).
The original `SCUS_942.40_MAIN` entry is preserved. Japan, five PAL releases and
the separately labeled US v1.1 input have their own entries under this project;
see [regional versions](REGIONAL_VERSIONS.md) for configurations and scope.
The registered tracker retains the older `SyphonFilter-xport` URL slug, while
GitHub uses `Syphon-Filter-Decompilation`. Links use the existing tracker so
its published history is preserved.

## Published link coverage

After each matching job verifies its original objdiff and provenance files,
`python link/publish.py --version VERSION` builds the upload in
`local/build/bytematch/VERSION/linked/`. It sets `metadata.complete` only on
whole units in the audited link, then totals the linked bytes for every
category and the project. It leaves the input report, code-matching
denominator and functional list intact. The US views share the verified US
functional list. The counters do not imply runtime reachability or a boot test.

Use `[bytematch-all]` in the head commit message on a default-branch push
to include Japan and all five PAL releases. Ordinary pushes run the US
jobs. Manual runs also build the regional artifacts. Before relying on
the dashboard, check the individual upload jobs and the live version
measures. Supplemental jobs can fail independently.

### United States

The two disc revisions passed the same executable and overlay audit.
Both published reports use the full primary inventory. The original
389-function revision 1.1 regional build remains an independent check.
The switched image covers all 1,021,384 tracked code bytes and all
153,656 tracked data bytes on both discs. Both published views mark
all 3,053 original objdiff units complete. Four compiler
objects include 44 bytes of assembler alignment. Their full input sections
now reach GNU ld unchanged. The four unclassified bytes in the TCACHE file
remain outside the report inventory.

The linker checks each array's unpadded length by assembling the compiler
label in isolation. It accepts the longer section only when the original
object has one exported label, no relocations, 16-byte section alignment
and an identical prefix followed by zero fill. The map and ELF checks
cover the full section, while imports can resolve only within the array.
The four alignment lengths also appear in `link-scope.json`.

| Compiler symbol | US start | Array bytes | Section bytes | Alignment bytes |
| --- | --- | ---: | ---: | ---: |
| `rsin_tbl` | `0x8010F5A8` | 2,050 | 2,064 | 14 |
| `ratan_tbl` | `0x801143F8` | 2,050 | 2,064 | 14 |
| `_spu_rev_startaddr` | `0x801155E8` | 40 | 48 | 8 |
| `_spu_rev_param` | `0x801157B8` | 680 | 688 | 8 |

`python link/us_evidence.py` checks the recorded target and range inventory.
With the original inputs, `python link/us_evidence.py --joint local/build/ps1/joint`
also replays the private switched-image audit. A changed reviewed ELF
requires a new fingerprint and evidence review.

### PAL and Japan

The PAL link includes assembly and SDK routines that share provisional
objdiff ranges with other code. Only whole verified C units earn published
link credit. The artifact's `link-scope.json` records the larger joint
totals separately. The following table counts MAIN only.

| PAL release | Whole C units | Linked C bytes | Joint providers including SDK and assembly | Joint code bytes | Matched and linked data / initialized range |
| --- | ---: | ---: | ---: | ---: | ---: |
| Italian | 807 | 183,580 | 855 | 191,276 | 22,370 / 101,360 |
| English | 729 | 162,516 | 771 | 169,444 | 22,170 / 100,684 |
| French | 726 | 161,336 | 768 | 168,264 | 22,162 / 101,264 |
| German | 726 | 161,336 | 768 | 168,264 | 22,162 / 101,388 |
| Spanish | 726 | 161,336 | 768 | 168,264 | 22,162 / 101,624 |

The PAL initialized scope runs from the executable load address up to
the start of text, then from the end of text to the startup clear range.
GP separates the latter into data and small data. Only non-overlapping
initializers reproduced at their original addresses earn credit. Gaps
including unassigned alignment stay in the denominator. Startup-cleared
storage, the embedded archive inside text and unmapped overlay data earn
no data credit. Japan follows the same rules from its own record,
`link/jp.json`, checked with `python link/jp_evidence.py --verify`.

Check the PAL evidence with `python link/pal_evidence.py --verify`.
After rebuilding the regional ledgers with private inputs, use
`python link/pal_evidence.py --relink --sdk-dir PATH` to compare the links.
The offline evidence checks require no game files or SDK distribution.

## Coverage

The `core` category of `SCUS_942.40_MAIN` covers the supplied retail executable's main core
`.text`, from `0x8001457C` to `0x801028A4` exclusive (975,656 bytes), minus
the embedded HOG archive and 132 bytes of inline data, leaving 817,724 code bytes. Unknown code ranges remain in this
category's denominator. Startup before this core
remains outside the code denominator. MAIN data contributes to the separate data measure. This is not whole-game completion.
Boundary evidence and hashes are in `config/ps1_matching.json`.

The primary US 1.0 report includes `overlays` and 18 individual
`overlay_*` bank categories, each with independent Code/Data measures. The
additional `overlay_sdk` category labels 12,288 bytes of linked PsyQ 4.3
and 4.2 objects already counted in MOVIE and `overlays`. The US 1.0 game-source
ledger remains at 191,372 bytes. The combined 203,660/203,660 Code bytes
exclude END alignment. Mission-bank
categories are explicitly partial supported scopes; their unknown complements
remain excluded and documented. See [overlay scope inventory](OVERLAY_SCOPES.md).
The seven supplemental CI artifacts, including the US v1.1 identity alias,
report the main executable through the [regional registry](../regional/versions.json)
and [regional reports](../regional/progress). Select
`core` for the project's primary display and badge so overlay scope additions
do not change the main-executable percentage.

The first matching batch is twelve routines, **648 exact bytes (0.0664%)**.
No relocation masks, instruction substitutions, or fuzzy matches count as
exact. Objdiff's matching total must equal independent comparisons of
symbol-sized linked function bytes against original fingerprints.

The report lists provisional main-core code spans; current counts are in the
[README](../README.md) and report. Entries come from current port definitions
and link stubs, prototype-transfer candidates, and explicitly unidentified
boundaries after reconstructed functions. These last boundaries keep remaining
code outside a newly reconstructed function rather than inflating its size.
They are not claimed to be original function entries.
`config/retail_function_inventory.json` records the evidence for each entry;
`tools/inventory_functions.py` regenerates it from source and local research.
Names not already established in our C retain address-based identifiers.

Unmatched spans run between evidenced entries or explicit boundaries. Their ends
may include padding or functions whose entries have not yet been identified.
The inventory is provisional; it is **not the final whole-game function census**.
Overlay spans are tracked in separate categories. Unknown main spans are grouped into local target objects,
without collapsing their separate function symbols. Unit totals still describe
build/report groupings rather than original compilation units.
The primary report records the current span count in the `core` category's `total_functions`. An unknown
range unit can contain many functions. The unit count changes as functions are
split out for compilation and does not estimate remaining tasks or source files.
Use `matched_code_percent` in category `core` for main progress. The `core` category includes
executable data, also available separately under `main_data`.
Overlay data is partitioned and credited from source by `config/overlay_data.json`
(see "Overlay data" below).
Raw matching units start incomplete. The publication step applies the
independent link proof. Unknown code ranges point at `src/xport/`.

The initial report in commit `92f5af1` used twelve real functions and eight
coarse placeholder ranges, producing a misleading 20-function total and 60%
function-match measure. Those function metrics were unusable as a census.
The entry inventory corrects that representation; exact matched bytes and
the main-core byte denominator remain unchanged.

### Per-function .text alignment fill (user decision 2026-12-06)

The pinned assembler pads every compiled C function's `.text` to 16 bytes, while
retail packs functions at 4-byte alignment. This zero fill is a build artifact
of every row: `tools/matching.py` compares and credits only the function
symbol's own bytes (the row's `size`), and fill bytes are never credited. Rows
are not flagged individually for it. `tools/audit_text_padding.py --list`
(after a matching build) lists every row whose linked `.text` runs past its size
and fails if any of those extra bytes is not zero; at its introduction 877 of
1,189 C rows had such fill, all zero. The explicit `unowned_alignment_pad` flag
below is kept only for read-only slots that were held for this reason.
### Unowned alignment padding after a jump table (user decision 2026-12-06)

gcc 2.7.2 rounds each function's `.rodata` up to 8 bytes. A jump table with an
odd number of 4-byte entries (41 entries = 164 bytes, 5 entries = 20 bytes) is
emitted as 168 or 24 bytes, while retail places the next item directly after
the table. The extra 4 bytes are alignment zero-fill that the routine does not
own. Such a routine is accepted as exact only when all of these hold:

1. its code bytes and the table's own bytes are byte-identical to retail;
2. the overrun is exactly the zero-fill that completes 8-byte alignment (1-7
   bytes, checked as zero), never differing real content;
3. credit covers only the bytes the routine owns: the slot `size` stays at the
   table's real size (164, not 168), and the pad bytes stay with the next item;
4. the row's `rodata` slot carries the explicit, greppable flag
   `"unowned_alignment_pad": {"bytes": N, "reason": "..."}`, so the set can be
   listed (`grep -n unowned_alignment_pad config/*.json`), audited or reversed;
5. if neighbours later match so that the whole allocation is exact, the flag is
   removed.

`tools/matching.py` (`rodata_status`, `unowned_alignment_pad`) enforces this;
without the flag a compiled section larger than its slot is never exact.

### Several read-only slots for one routine (publisher round 10, 2026-12-13)

A routine's compiler-generated read-only data normally occupies one slot (`"rodata"`). When retail
places another routine's data between parts of it (PLAYERObjDispatch: its format string and two
camera vectors at 0x80010B14, then sub_800246C0's 20-byte constant, then its jump table at
0x80010B58), the row declares `"rodata_slots"` instead: two or more slots in address order, each with
`address`, `size`, `target_sha256`, an optional reviewed `unowned_alignment_pad` and an optional
`blocks` count (default 1). `tools/matching.py` routes the compiler's read-only blocks (each `.rdata`
switch in the generated assembly, in emission order) to the slots (`split_rodata_asm`), links each slot
at its own address and fingerprints every slot separately (`rodata_status`). The routine is exact only
if its code and every slot are byte-identical; the block count must equal the declared total, so a
changed source cannot silently move literals between slots. Probe tools (`probe_matching.py`) still
take one slot.
## Embedded assets excluded from the denominators

User decision 2026-12-03: embedded asset archives that are not compiled code are excluded
from the code and data denominators and listed in `embedded_assets` of
`config/ps1_matching.json` (range, size, sha256, evidence); `tools/matching.py` verifies each
hash and leaves the range out of the objdiff units. Compiled data tables are not archives.

| Range | Size | Content | sha256 |
|---|---|---|---|
| `0x800982FC`-`0x800BEB64` | 157,800 | embedded copy of `COMMON\PCHAN.HOG` (151 player-animation `.HAN/.UPR/.LWR` blocks) | `e98a5798d9b798bf368ded5bd24dfd2b51026201362c07e3e51cfb93fc43f8e8` |

Evidence: byte-identical to the disc file; HOG header (stamp `0x369860F6`, 151 blocks, see
[HOG format](formats/HOG.md)); preceding code ends with `jr ra` at `0x800982F4` and a function
prologue starts at `0x800BEB64`; nothing in `.text` calls, jumps to or loads an address in the
range; it is the only HOG header in `.rdata`, `.text`, `.data` and `.sdata`. The archive exclusion reduced the original 975,656-byte scope to 817,856 bytes. The overlay/asset load area after `0x8013D630` (`INTRFACEHog`/`SPFXHog`) was
already excluded and no other archive lies in `.rdata`, `.data` or `.sdata`.
Because the archive is data, an overlay row may name an address inside it as a global view
(INIT hands the embedded PCHAN.HOG at `0x800982FC` to the HOG reader); views of MAIN text
otherwise need the exact name and extent of a tracked text-section Data slot
(`tools/embedded_assets.py` `main_data_view`). Neither earns data or code credit.

Three words in the US 1.0 MAIN text section move 12 bytes from core Code into
`main_data` Data. The prototype map names them `gLOSFace` (retail `0x800770F4`),
`gTestHit` (`0x80077270`) and `gTestRay` (`0x80077274`). The first holds a face
index. The other two hold pointers that the box intersection routine writes and
the face helper reads. The 376 bytes between the slots, starting at `0x800770F8`,
are hand-written assembly. The regional
builds retain their own scope definitions.

Two more US words are Data, not alignment fill. The prototype map
places `gEmergencyRA` at `0x800C289C` and `gSortInfo` at `0x800CD2F8`, each
between the same two functions as in retail. `EGSEmergencyBreak` reloads
`ra` from `0x800C77D8` at `0x800C77E8`. `EGSDisplayMalloc` stores the
allocation pointer at `0x800D304C` and `EGSDisplaySortHMD` reads it twice.
Neither word counts as Code or a function.

An additional 84 bytes at `0x800D37A8–0x800D37FC` match the prototype display
data block at `0x800CDAAC–0x800CDB00`. The old provisional function label
came from that exact byte match. The retail routine ends with a return and
delay slot at `0x800D37A0` and `0x800D37A4`. Code resumes at `0x800D37FC`.
The map identifies `lowColor`, then 60 bytes contain three terminated strings.
Five words follow, ending with `gAmbientLight` and `gCollidePolys`. The
flashlight and ambient setters write into this block. The inventory tracks
all seven slots as MAIN Data. Overlay references require an exact
slot name and extent, and call bindings exclude both Data and embedded assets.

The 28 zero bytes at `0x800D2BD4–0x800D2BF0` sit between the return and
delay slot ending `EGSDisplayPointColor` and the start of
`EGSDisplayFindHMDBoneNormalFacing`. Two display routines pass only the start
address to `GsSetFlatLight(2, ...)`. That routine reads 15 bytes, so the first
16 bytes are tracked as `SfFlatLightOff`, a zero `GsF_LIGHT` built from
`src/data/flat_light.c`. With its zero direction, the US `GsSetFlatLight`
returns -1 before updating light 2, so the call does not turn the light
off. The remaining 12 bytes are tracked as
`SfPresumedPadding_800D2BE4` and counted as presumed padding (see below). The
split is a modeling decision. It does not show that the original had two
separate allocations. The same 28-byte extent appears in the US, JP, PAL and
prototype builds while its alignment changes, so ordinary alignment does not
explain it.

Each of these 14 `text_data` slots retains its own report unit. A `source_path`
opts the slot into the regular MAIN data compiler and linker. The label must
match the slot's address, extent and fingerprint. In particular, the packed
strings occupy 60 bytes, not the assembler's padded 64. A slot without a
source remains target-only. Neither references nor alignment earn credit.

### Presumed zero padding inside .text (user decision 2026-12-15)

The owner chose to count the 12 zero bytes at `0x800D2BE4–0x800D2BEF` as
padding "since its all zero". This is an accounting assumption. No evidence
shows original alignment, allocation or that the bytes are unused. The
`text_data` row carries `"presumed_padding": "<reason>"`. `tools/main_data.py`
(`check_presumed_padding`) requires a non-empty reason, no `source_path` and a
fingerprint equal to the SHA-256 of that many zero bytes. The slot remains a
non-code range at its original address. It is still checked against retail
with the other `text_data` slots, but it has no Data unit, so it is outside
the Data total and earns no credit. With these bytes counted as unmatched
Data instead, MAIN Data would be 99,192 / 99,204 and the US aggregate
153,656 / 153,668. To reverse the decision, remove the field.

## Overlay switch tables

An overlay C routine can reference a jump table within a tracked read-only Data
object in the same bank. Both compiled versions must reproduce its original
address, size and SHA-256. All destinations must land inside that function.
For an odd entry count, an explicit alignment record can account for four
trailing zero bytes emitted by the compiler. Those bytes stay outside the
table. Only the existing Data object can earn Data credit. The first such
table is the eleven-entry MENU switch at `0x8013DDCC` in `D_MENU_8013DD90`.

## Main executable data and SDK categories

`config/main_data.json` (registered by `main_data_inventory` in
`config/ps1_matching.json`) adds two categories to `SCUS_942.40_MAIN`:

* `main_data` - the retail executable's initialized data: `.rdata`
  `0x80010000`-`0x8001457C` (17,788 bytes: strings, switch tables, constants),
  `.data` `0x801028A4`-`0x80115C68` (78,788 bytes) and `.sdata`
  `0x80115C68`-`0x80116628` (2,496 bytes), 99,072 section bytes, plus 120 tracked text-section bytes above. Boundaries come
  from the core code end, the startup `gp` and the range `__SN_ENTRY_POINT`
  clears, cross-checked against the prototype map's section table. `.sbss`/`.bss`
  (zero-filled) and the overlay/asset-hog area after `0x8013D630` are listed as
  exclusions. Unmatched ranges are target-only units with zero credit. A data
  object earns credit only when its `src/data/*.c` source, compiled by the pinned
  PS1 compiler/assembler and linked at its original address with original symbol
  bindings, reproduces its fingerprinted bytes (`tools/main_data.py`); the
  ledger records each compiled object and CI recompiles it ROM-free.
  `src/data/` now rebuilds all 99,192 Data bytes, including the inline slots.
  The 12 presumed-padding bytes at `0x800D2BE4` are outside this total.
  Named constant tables (EGS math,
  physics boxes, LIBGTE/LIBSPU tables) have typed sources; the rest is
  transcribed per object as 32-bit word arrays whose pointers name their
  targets (prototype map names where the object start matches, otherwise
  address-based `D_`/`sub_` names). Object starts come from code and data
  references plus the prototype map; recovering element types and string
  literals is follow-up work and does not change the bytes.
* `sdk` - core units inside the Sony PsyQ library block `0x800E3D80`-`0x801028A4`
  (125,732 bytes; LIBSN, LIBAPI, LIBETC, LIBGPU, LIBGS, LIBGTE, LIBC2, LIBCD,
  LIBSPU, LIBSND, LIBMATH, LIBDS, LIBPAD), identified from prototype map names
  and relocation-masked signatures. It is a second category on existing core
  units, so `core` totals and percentages are unchanged.
* `main_asm` - core units whose routine was hand-written in assembly in the original
  (no compiler-shaped prologue/epilogue or register discipline). Per the user's
  decision of 2026-12-03 these are matched from readable assembly sources under
  `src/asm/` (one routine per file; the header says why it is judged hand-written).
  `tools/matching.py` assembles each with GNU as (`-march=r3000 -mabi=32 -EL`),
  links it at its original address with the same linker script as C slots and
  requires the original size and SHA-256 (`asm_source` entries in
  `config/ps1_matching.json`). Like `sdk` it is a second category on core units,
  so each matched byte counts once in `core`. The commit hook allows `.s` files
  only directly under `src/asm/`.

The final jumps in `EGSDisplaySortGMD` and `iegsDisplay_800D5B50` return
from out-of-line paths to their own epilogues. Their `nop` delay slots at
`0x800CF5A8` and `0x800D695C` execute before the jumps take effect. They
belong to those assembly routines, not padding or separate functions.

To count all reconstructed C, sum the sizes of verified MAIN function slots
without an `asm_source` entry in the [matching configuration](../config/ps1_matching.json).
The `sdk` category groups by **address range**, so it includes any C reconstructions
inside that range. For example, at [d7f36da](https://github.com/zm2283145/Syphon-Filter-Decompilation/commit/d7f36da2bde8eabeac539b529be9de1292c78204),
104,068 bytes came from reconstructed C, including 184 bytes in five SDK routines
(`GetVideoMode`, `CheckCallback`, `CdStatus`, `_spu_getInTransfer`, and
`GsInitCoordinate2`). Another 30,128 bytes came from hand-written assembly and
107,936 from library objects. Together they account for all 242,132 matched
bytes in `core`. The SDK category displays 108,120 bytes because it also includes
those five C routines.

SDK code credit: the baseline is Sony PsyQ Runtime Library 4.3
(per-function, relocation-masked comparison inside the SDK range: 4.3 matches
120,856 bytes uniquely, 4.4 only 96,200). `config/sdk_functions.json` lists the
routines credited from the original library objects (library, module, symbol,
retail address, size, SHA-256). Locally `tools/sdk_functions.py` reads each
routine's `.text` from the LIB files kept outside the repository
(`SF_PSYQ_LIB`, default `../../sdk/4.3/LIB`), requires non-relocated bytes to
equal retail, relocated words to keep their instruction bits and calls between
listed routines to reach their retail addresses, and emits the objdiff base.
CI has no SDK files and checks the committed manifest against the ledger and
report. These routines count in both `core` and `sdk`. Nothing from the SDK is
committed. Inventory boundaries added for these routines carry the evidence
`psyq_4.3_library_object_boundary`.

The first US SDK expansion added 51 exports (2,596 bytes) from complete
4.3 modules placed in MAIN, bringing SDK coverage to 110,728 bytes. Each
export uses its object's symbol offset, not a search for a short routine in
isolation. For example, `SpuRead` and `SpuWrite` have the same masked shape
at `0x800FE4A4`, but only `SpuWrite` calls the placed transfer helper.
Eleven additional boundaries split previously uncredited ranges; no existing
entry was removed. Ambiguous library aliases, anonymous prefixes and exports
crossing existing inventory entries were not added in this batch.

The next 14,080 bytes bring MAIN SDK coverage to 124,808 of 125,732 bytes.
`section_offset` rows partition an entire linked `.text` at inventory boundaries,
including internal entries that PsyQ does not export. A `sub_` label identifies
an inventory span, not a recovered original name or a claim that the span
contains only one routine. The linker checks all exports, instruction bits,
non-relocated bytes and each named or section-relative jump before slicing
the section. Existing named rows still undergo their individual checks.
Eight 4.3 sections supply 11,216 previously uncredited bytes. Separately,
`GS_132` adds 352 bytes: the call at the matched site targets `GsGetLw`,
not the byte-different `GsGetLwUnit` required by `LIBHMD:VWUNIT`.

**Local input for US MAIN generation:** set `SF_PSYQ_LIB_44` to the PsyQ 4.4
LIB directory (default: `4.4/LIB` beside `4.3/LIB`). Only `LIBCD.LIB:CDREAD`
uses this archive, pinned by SHA-256 in `tools/sdk_functions.py`. Its 2,512
bytes at `0x800EFC84` match all 628 masked words and all 81 jumps. The 4.3
object is only 1,968 bytes. This is evidence of a matching object, not the
version of the entire SDK. Two new `psyq_4.4_library_object_boundary` entries
identify `CdReadCallback` and `CdReadMode`. ROM-free verification needs
neither archive. No library bytes are checked in.

The final 924 SDK bytes cover the remaining 25 slots, completing the
125,732-byte US MAIN library range without changing its boundaries. Three
8-byte slots are the `.text` prefixes of `C114`, `MSC00` and `A63`, verified
together with the following exports. They are not three additional routines.
The other slots have named exports. Checks include the `SSOPENP` and
`SSOPENQ` callback references distinguishing `DE_18` from `DE_19`, the
`GsOUT_PACKET_P` address used by `GsSetWorkBase`, and the distinct damper
and stereo globals. `C_009` and `C_011` corroborate `StSetMask`'s operands.

The manifest identifies **reproducing objects**, not a unique original
archive or spelling. `LIBC:MEMCMP` and `BCMP` have identical text and
relocations; the TITLE caller uses the result only as a zero test.
`LIBMATH:EQDF2` and `NEDF2` also coincide; the matched caller uses
`__eqdf2`. `LIBAPI:C112` and `LIBCARD:C112` both supply `_bu_init` and
`LIBC2` also supplies the matching memory routines. Each location counts
once. None of these placements earns game C, Data or overlay credit.

Library code is never game C. The five C reconstructions above (`GetVideoMode`,
`CheckCallback`, `CdStatus`, `_spu_getInTransfer`, `GsInitCoordinate2`; 184 bytes)
are PsyQ routines and are credited in SDK scope only: they are linked from their
4.3 objects like every other SDK routine (`GetVideoMode` as its whole 28-byte
LIBETC `VMODE` `.text`: 16 bytes of code and the object's 12-byte zero tail, which
ends where retail `ResetGraph` starts). Their C files stay as host behaviour models
and earn no ByteMatch credit. `tools/audit_main_library.py` (run in CI through
`tests/test_audit_main_library.py`) fails any `config/ps1_matching.json` row, C or
authored assembly, that overlaps or is named like an SDK-scope routine or lies in a
PsyQ code range. Locally, with `SF_PSYQ_LIB` and the retail executable, it also
scans every row's retail bytes against the 4.3 objects (relocation-masked): same-name
bodies, other-name full bodies of 16 bytes or more that start a library routine and
whose calls reach the retail addresses of their SDK-scope callees, and library
routines of 64 bytes or more inside a row all fail, and every whole PsyQ module
placed in MAIN must lie in a PsyQ code range (223 do). Its one recorded exception is
`CDPosToLong` 0x800C610C, a game-side copy of `CdPosToInt` (the library routine is
linked separately at 0x800EDB24). Shorter or call-unverified matches (for example
`EGSFrameUpdateNode` against `CdFlush`, both `jal` + `li a0` wrappers) are generic
shapes, not identity.
SDK library runs in link order (start-end exclusive, library, functions):

```text
800E3D80-800E3F24 LIBSN         4 fns  PClseek .. __do_global_dtors
800E3F24-800E3F54 LIBAPI        3 fns  InitHeap .. ExitCriticalSection
800E3F54-800E4164 LIBETC        1 fns  VSync .. VSync
800E4164-800E4184 LIBAPI        2 fns  ChangeClearPAD .. ChangeClearRCnt
800E4184-800E484C LIBETC       10 fns  ResetCallback .. SetIntrMask
800E484C-800E4894 LIBAPI        4 fns  _96_remove .. HookEntryInt
800E4894-800E4C84 LIBETC        4 fns  startIntrVSync .. GetVideoMode
800E4C84-800E8024 LIBGPU       41 fns  ResetGraph .. SetDrawMove
800E8024-800EA3A4 LIBGS        37 fns  GsSortGLine .. GsGetLw
800EA3A4-800EC384 LIBGTE       65 fns  rsin .. _patch_gte
800EC384-800EC394 LIBAPI        1 fns  FlushCache .. FlushCache
800EC394-800EC84C LIBGTE        4 fns  TransRot_32 .. ApplyTransposeMatrixLV
800EC84C-800ED284 LIBC2        15 fns  puts .. memmove
800ED284-800ED404 LIBCD         2 fns  StSetRing .. CdInit
800ED404-800ED414 LIBAPI        1 fns  DeliverEvent .. DeliverEvent
800ED414-800EFC74 LIBCD        34 fns  CdStatus .. CdSearchFile
800EFC74-800F01E4 LIBC2         1 fns  strncmp .. strncmp
800F01E4-800F1624 LIBCD        16 fns  CdReadBreak .. StCdInterrupt
800F1624-800F17C4 LIBSPU        1 fns  SpuClearReverbWorkArea .. SpuClearReverbWorkArea
800F17C4-800F17D4 LIBAPI        1 fns  WaitEvent .. WaitEvent
800F17D4-800F2474 LIBSPU       13 fns  _spu_init .. SpuStart
800F2474-800F2494 LIBAPI        2 fns  OpenEvent .. EnableEvent
800F2494-800F2750 LIBSPU        3 fns  _SpuDataCallback .. _SpuIsInAllocateArea_
800F2750-800F2BC4 LIBSND       10 fns  SsSeqClose .. SsInit
800F2BC4-800F2BE4 LIBSPU        1 fns  SpuInit .. SpuInit
800F2BE4-800F59B4 LIBSND       53 fns  SsSetLoop .. SsQuit
800F59B4-800F5A34 LIBSPU        1 fns  SpuQuit .. SpuQuit
800F5A34-800F5A54 LIBAPI        2 fns  CloseEvent .. DisableEvent
800F5A54-800F5D24 LIBSND        5 fns  _SsSndSetReplayMode .. SsSetSerialAttr
800F5D24-800F60A4 LIBSPU        1 fns  SpuSetCommonAttr .. SpuSetCommonAttr
800F60A4-800F6404 LIBSND        3 fns  SsSetMVol .. SsStart2
800F6404-800F67E4 LIBAPI        5 fns  SetRCnt .. ResetRCnt
800F67E4-800F7F94 LIBSND       23 fns  _SsSndCrescendo .. SsUtAllKeyOff
800F7F94-800F8794 LIBSPU        3 fns  SpuSetVoiceAttr .. _spu_pitch2note
800F8794-800F90F4 LIBSND        7 fns  SsUtChangeADSR .. SsUtSetReverbDelay
800F90F4-800F9AA4 LIBSPU        2 fns  SpuSetReverbModeParam .. _spu_setReverbAttr
800F9AA4-800F9BE4 LIBSND        3 fns  SsUtSetReverbDepth .. SsUtGetReverbType
800F9BE4-800F9CB4 LIBSPU        1 fns  SpuSetReverb .. SpuSetReverb
800F9CB4-800FA0D4 LIBSND        8 fns  SsUtSetReverbFeedback .. SsUtSetVVol
800FA0D4-800FA134 LIBSPU        1 fns  SpuGetVoiceVolume .. SpuGetVoiceVolume
800FA134-800FA7B4 LIBSND        4 fns  _SsVmDoAllocate .. _SsVmFlush
800FA7B4-800FACB4 LIBSPU        5 fns  SpuSetNoiseVoice .. SpuGetVoiceEnvelope
800FACB4-800FB004 LIBSND        1 fns  _SsVmInit .. _SsVmInit
800FB004-800FB0A4 LIBSPU        3 fns  SpuInitMalloc .. _spu_getInTransfer
800FB0A4-800FC264 LIBSND       10 fns  _SsVmKeyOn .. vmNoiseOn
800FC264-800FC2B4 LIBSPU        1 fns  SpuSetNoiseClock .. SpuSetNoiseClock
800FC2B4-800FDC14 LIBSND       19 fns  vmNoiseOff .. SsVabClose
800FDC14-800FDF94 LIBSPU        2 fns  SpuFree .. _spu_gcSPU
800FDF94-800FE4A4 LIBSND        4 fns  SsVabOpenHeadSticky .. SsVabTransBody
800FE4A4-800FE594 LIBSPU        3 fns  SpuWrite .. SpuSetTransferMode
800FE594-800FE724 LIBSND        1 fns  SsVabTransBodyPartly .. SsVabTransBodyPartly
800FE724-800FE7B4 LIBSPU        1 fns  SpuWritePartly .. SpuWritePartly
800FE7B4-800FE7E4 LIBSND        1 fns  SsVabTransCompleted .. SsVabTransCompleted
800FE7E4-800FE894 LIBSPU        1 fns  SpuIsTransferCompleted .. SpuIsTransferCompleted
800FE894-800FE8A4 LIBAPI        1 fns  TestEvent .. TestEvent
800FE8A4-800FEDD4 LIBSND-MOD    6 fns  SsQueueKeyOn .. SsVoiceCheck
800FEDD4-800FEF24 LIBMATH       2 fns  (retail-only double compare 0x800FEDD4) .. __fixdfsi
800FEF24-800FF3D4 LIBMATH       6 fns  _dbl_shift .. _err_math
800FF3D4-800FF434 LIBDS         4 fns  DsSyncCallback .. DsDataCallback
800FF434-801005E4 LIBPAD       21 fns  PadChkVsync .. _padWaitRXready
801005E4-80100604 LIBAPI        2 fns  SysEnqIntRP .. SysDeqIntRP
80100604-80101BB4 LIBPAD       10 fns  _padSetAct .. PadInitDirect
80101BB4-80101BC4 LIBC2         1 fns  bzero .. bzero
80101BC4-80102114 LIBPAD        4 fns  _padInitDirSeq .. chkRC2wait
80102114-801028A4 LIBAPI       25 fns  open .. _remove_ChgclrPAD
```

LIBSND-MOD marks six non-standard `Ss*` sound routines linked inside the
libsnd/libspu block (probably a developer-modified libsnd object).

Overlay Data remains in the per-overlay categories above.

## Overlay data

`config/overlay_data.json` (registered by `overlay_data_inventory` in
`config/ps1_matching.json`, read by `tools/overlay_data.py`) owns the data
partition of every raw overlay; `config/overlay_scopes.json` keeps owning the
code partition. Per overlay it records:

* `.rdata` - file offset 0 (the overlay id word, prototype map section
  `$<ovl>`, then `<ovl>.rdata`: strings, jump tables, constants) up to the first
  scoped code byte. INIT has no id word (as in the prototype map).
* `.data` - from the end of the last code routine (final `jr ra` plus delay
  slot) to the start of the zero BSS tail.
* `excluded` - the zero BSS tail stored in the file image (the prototype
  overlays are stored the same way: file size = rdata+text+data+bss). Its length
  is the prototype SIPHON.MAP `<ovl>.bss` size when the retail zero tail covers
  it (MOVIE 316, TITLE 2,752, LEVSPEC 144, BASEEXT 384, CHOPPER 568, MUSEUM 232,
  PARK 120, PARK2 5,184, SUBWAY 408, SUBWAY2 20, WHOUSE 84); MENU and CAVE have a
  shorter retail zero tail than the prototype BSS, so BSS starts after their last
  nonzero word; CATACOMB, MUSEUM2 and SUBWAY3 have no prototype counterpart and
  use the maximal word-aligned zero tail. INIT has no BSS in the prototype and
  keeps its whole post-code range as data. TCACHE has an ID word, a
  [four-byte gap](#tcache-file-offsets-4-through-7) and a 36,856-byte
  zero tail. Only the ID word counts as initialized data.

Mission-bank bytes between scoped code ranges stay unclassified (unreviewed
code). Each section is split into objects at the addresses the overlay code
references (`lui`/`%lo` pairs), at pointer targets and at string literals and
transcribed into `src/data/overlay/<ovl>_rdata.c` / `<ovl>_data.c`; names are
the prototype map's where a referenced prototype object aligns uniquely with the
retail bytes, the names the matched overlay code already binds, otherwise
`D_<OVL>_<address>` placeholders. Overlay data is compiled with `-G0` (it lies
outside the MAIN gp window, so small objects stay in `.data`/`.rdata` in source
order) and linked at its runtime address; the `overlay_data` ledger in
`build.json` records each object, and a data unit earns `matched_data` only
when every object in it compiled to its fingerprinted bytes. All 18 overlays:
54,464 bytes of initialized data in 1,099 objects, all rebuilt from source
(before: 58,564 tracked bytes that included TCACHE's BSS and only 186 bytes of
mission-bank data views).

## Forced C matches

A C row that only matches with a construct that steers the compiler (register hints, an empty asm
barrier or keep-live, an empty `do { } while (0)`, loop or block used as a barrier, a shaping or dummy local, `volatile` on an ordinary variable, a duplicate
extern or alias, hand-computed offset arithmetic, a dummy call argument) is allowed as a last resort
(owner decision, 2026-12-13). It must carry `"forced_match": [...]` in its matching row (vocabulary:
`register_hint`, `asm_barrier`, `block_barrier`, `shaping_local`, `volatile`, `duplicate_alias`, `offset_arithmetic`,
`dummy_argument`, `scratch_call_asm`, `load_delay_asm`, `spelled_arithmetic` [arithmetic spelled out instead of `%` or another plain
operator], `dummy_case` [a no-effect case label added to change a switch's table shape]) and a `FORCED:` comment at its source. Forced rows are still exact and still count as
compiled C bytes, but progress reports list them separately from clean C. `tools/audit_forced_matches.py`
prints the clean, forced and assembly totals for MAIN and the overlays. It fails when a flag is malformed
or lacks its comment, or when a row uses a detectable construct (empty asm, register asm, `volatile`, empty `do { } while (0)` or `for` loop)
without the flag. Rows credited before the decision that trip a detector are listed in
`config/forced_match_grandfathered.json` and are not relabelled.

US MENU `MenuMapUpdatePlayerArrow` (`0x80143780`, 976 bytes) uses one cursor to scan the map
sections and then save the menu selection across the refresh. This removes its register hint
in both C variants. GCC assigns the cursor to `s0` and the position pointer to `s1` on its own.


### US MAIN clean C follow-up

Three functions now produce identical PS1 objects and linked functions without compiler barriers
or dead initializers. The original sizes, addresses, compiler options and target hashes are unchanged.

| Routine | Address | Bytes | Change |
| --- | --- | ---: | --- |
| `ParticleUpdateMovement` | `0x80054FBC` | 732 | Promote the signed lifetime to 32 bits for bounce arithmetic and remove the empty loop. |
| `SetupAllLoaded` | `0x800BF2A0` | 1,396 | Keep sound type and lookup mode in signed halfwords. Remove the redundant type copy, dead initializers and nested helper. |
| `SetSoundVol` | `0x800C12E4` | 1,540 | Use the existing event pointer for immediate cancellation and set the sequence stop timing directly. |

`python3 tools/audit_forced_matches.py` counts 1,667 clean MAIN rows (515,048 bytes) and 73 forced
MAIN rows (142,068 bytes). These 3,668 bytes were already exact and add no new linked coverage.

## Regenerate and publish

See [matching instructions](MATCHING.md) for prerequisites. After source edits:

```sh
python tools/matching.py
python tools/matching.py --verify
python tools/check_repo.py --staged
```

Commit authored source/tools/configuration and the three metadata files under
`config/progress/SCUS_942.40_MAIN/`. Extracted game code, ELF objects, compiler
downloads and local objdiff configuration stay ignored.

The local build runs pinned **objdiff CLI** and stages its actual report.
`build.json` records sizes/hashes and exact statuses; `provenance.json` binds
the report hash to normalized source, headers, configuration and build tools.
Changes invalidate the report until it is regenerated.

CI independently recompiles/links with the same pinned tools and checks those
fingerprints against the committed ledger and target hashes. It verifies full
scoped coverage and exact totals before uploading metadata only. It never
needs or fetches game inputs. This ROM-free check cannot independently recreate
a new original target or validate newly researched boundaries; those require
local game inputs and review of the scope manifest.

ByteMatch's documented default polling interval is 15 minutes; its GitHub App
can trigger immediate ingestion. The manage page can request a poll. Artifact
success alone does not prove the site's latest ingestion: inspect its displayed
commit and byte total. If access fails, the official guide explains artifact
download authentication. This workflow requires no upload token.

The functional list contains behavior-tested names present in the report.
Already matched routines do not add extra progress. See the
[functional list format](https://bytematch.dev/docs/api#functional-list).

### C with original inline asm

Some routines switch the stack to the scratchpad around calls (`lui at,0x1f80; sw sp,0(at); lui sp,0x1f80;
ori sp,sp,0x3e0` ... `lui sp,0x1f80; lw sp,0(sp)`). C cannot move `$sp`, so the original used inline asm for
those instructions (orchestrator ruling 2026-12-13; the ground is that C cannot express it, not any recovered
original header). A MAIN or overlay row may emit exactly those instructions through `SF_SPAD_STACK_ENTER()` /
`SF_SPAD_STACK_LEAVE()` / `SF_SPAD_STACK_LEAVE_WAIT()` (`include/sf/psx_inline.h`) or an equivalent template,
with everything else in C, when the row carries `"original_inline_asm": "scratchpad_stack_switch"` and
`"original_inline_asm_ranges"` (the retail `[start, end)` span of each switched region, from the switch to its restore) and arrives in its own
commit. These rows are reported on their own line, "C with original inline asm": not clean C, not forced C, not
hand-written asm routines.

Putting the argument moves and the `jal` inside the asm as well (`SF_SPAD_CALL0/CALL1/CALL0_WAIT`) is not
original inline asm: such a row is forced (`"forced_match": [..., "scratch_call_asm"]`, a `FORCED:` comment, its own
commit) and counted as forced C. `tools/audit_forced_matches.py` checks every asm template in a row instruction by
instruction against its declaration and rejects any other instruction-emitting inline asm. The 22 MAIN rows
(13,320 bytes) that already used such inline asm before the ruling are listed in
`config/inline_asm_grandfathered.json` and are not relabelled.

In the US PARK2 overlay, `BOSSObjDispatch` now calls the flame update at `0x80147A8C` directly
from C between `SF_SPAD_STACK_ENTER` and `SF_SPAD_STACK_LEAVE`. GCC emits the original `jal`
at `0x801470B8` with its empty delay slot. Four one-argument NPC calls still require
`SF_SPAD_CALL1`, so this 1,580-byte dispatcher remains a forced C row. Recompiling all
15 PARK2 functions in both native and guest form reproduced all 30 object files and their
linked outputs byte for byte. The independent audit of the existing 90 images and the
source-only overlay rebuild confirmed the same 23,160-byte PARK2 file for both US revisions.

Debug-assert stack test and break (owner ruling 2026-12-13, kind `"debug_assert_asm"`): EGSDebugAssert (0x800DDC34)
tests the sign of the stack pointer with `bgez $29` twice and halts with `break 0x0,0x80` when no assert callback is
set. Evidence that these were inline asm in the original: retail leaves the delay slot after both `bgez $29` branches
an unfilled `nop`, which gcc 2.7.2 fills from the following C (`move $5,$17`, `li $2,1`) for every C spelling of the
test (register variable on `$29`, signed/unsigned/mask/pointer/global variants: 232 of 240 bytes); a `break` cannot
come from C. Everything else in the routine is ordinary gcc output (frame, save order, `-G8` small-data loads, printf
calls). A row declaring `"original_inline_asm": "debug_assert_asm"` may emit only `SF_SP_TEST_BGEZ(label)` /
`SF_SP_TEST_BLTZ(label)` (`bgez`/`bltz $29` to a C label; the assembler supplies the delay-slot `nop`) and
`SF_BREAK(code)` (`include/sf/psx_inline.h`), or templates of exactly those instructions; its
`"original_inline_asm_ranges"` must cover exactly those words (8 bytes per test, 4 per break), and when the retail
executable is present the audit checks every word in the ranges is an sp test followed by `nop`, or a break. Any other
asm fails. These rows count as "C with original inline asm"; an extra steering construct (for example an empty asm
barrier) makes the row forced C that also carries the original inline asm.

Load-delay nop (orchestrator ruling 2026-12-13, forced kind `load_delay_asm`): outside the grandfathered rows,
`SF_LOAD_DELAY()` (an asm `nop`) is accepted only in a forced MAIN row that declares `load_delay_asm` and lists each use's
distinct word-aligned retail address inside the row in `"load_delay_sites"`; the number of sites must equal the number of uses, and with the retail
executable present each site must be a `nop` word. It is a steering construct (the nop the original got from a
load-delay slot at a join label), so the row counts as forced C; an undeclared use fails the audit.

## Hand-written asm credited on evidence: unidentified_code_800C6E24 (publisher round 10, 2026-12-13)

Owner standing rule: a routine is credited as hand-written assembly only when the evidence makes that very
likely, and the evidence is recorded. `unidentified_code_800C6E24` (0x800C6E24, 36 bytes, unnamed in the
prototype MAP) is assembled from `src/asm/egs_unnamed_800c6e24.s` and matched byte-exact by `tools/matching.py`
like the other `src/asm` rows (main_asm, never C). Verified by the publisher: the nine retail words; the routine
fills the gap between the credited hand-written EGSMathFIXDiv (0x800C6D90) and EGSMiscMemcpy (0x800C6E48); the
1998-11-11 prototype has the same nine instructions at 0x800C1EE8 between the same two symbols with no MAP symbol
(a local routine of the asm file); its temporaries are $8/$9 with $2/$3 free and $9 reused, while the natural C
(`end = src + n; do *dst++ = *src++; while (end != src); return 0;`) compiles with the pinned gcc 2.7.2 to the
same shape on $2/$3 (4 of 9 words equal); no jal/j, address build or data word in retail MAIN refers to it.
Evidence file: `agents/_wip/claude-match-ovl/ASM-EVIDENCE.md` section 1 (private working notes).

## US scope animation at 0x80041830

The [scope reconstruction](UPSTREAM.md) covers 924 words up to the
night-vision routine at `0x800426A0`. The linked switch block reproduces
eleven in-function targets and a trailing zero at `0x80011D20`. Only the
3,696 code bytes add coverage.

Mode 2 starts with `gMultiTextures[75]` at −1. On the way up, the step
helper at `0x80040B50` stops reporting a change when it stores 13. On the
way down, the scope removes its graphics and returns at −1. Drawing uses
levels 0 through 12. The US view starts at (−100, −45) with width 200
and height 90, so the jitter divisor `h + 1` ranges from 1 to 91.

The cursor lines use slots 0–3 for the crosshairs, 4–12 and 13–21 for
the rulers and 22–25 for the connector. The four text pointers come
from words 4–7 of the existing eleven-word `D_8010DE90` block. The four
halfword stores span the existing eight-byte `gSniperView` object.
Neither view adds data credit.

## US joystick look at 0x80036A1C

The [joystick reconstruction](UPSTREAM.md) ends at `0x80038098`. Its
1,439 instructions occupy 5,756 bytes. The four zero bytes following the
linked body are alignment fill and earn no credit. All five 16-byte
constants already have MAIN data owners.

The first state test requires both a still turn and the CAS still flag.
The later speed and acceleration tests accept either condition. Both
branches of the base-speed test select the same value. Their source form
preserves a conditional load of the active byte at function offset 1,588.
The US code establishes that load and the common speed. The comparisons
that fold away are an inference from the later acceleration test.

The controller read uses port zero, which writes the first pad pointer.
Bit indices use an unsigned one and a five-bit shift count. The temporary
zoom vector has room for all four words even when only X is consumed.
The line-of-sight helper writes three coordinates before the override
copies them. The camera request contains three signed axes and unnamed
padding. Command 3 for angle channel 6 goes through `sub_80018F3C` and
`sub_800195D8`. Its three component additions never consume the padding.

This is forced C. The shared vector slots, speed spill, folded state test
and address-taken projections preserve the 264-byte frame and register
allocation. An empty block separates the first two mode flags. Explicit
offsets describe the two 60-byte stick records and camera fields.
Unsigned arithmetic preserves wrap and the fixed-point conversions
truncate toward zero. The match includes all 67 call sites.

## US camera collision at 0x800959EC

The [camera sweep](UPSTREAM.md) ends at `0x80096708`. Its 839 instructions
include all seven calls. The four bytes of alignment fill after the C
body are excluded. The three shift vectors start from the existing
16-byte MAIN constant `D_800135C4`. This adds no data credit.

The calls at `0x80020470` and `0x80020DF4` pass four-word vector slots.
Only three axes carry values. In both passes `sub_80094DEC` writes the
six bounds tested for triangles and quads. Within `sub_80096A30`,
`sub_80096708` initializes the hit byte and writes the plane intersection
on success. A surviving hit runs `sub_800950C4`, which writes all three
correction axes at offset 84. The edge check uses the difference of two
signed 16-bit coordinates per axis. Its modulus helper always writes the
length.

The first list starts at `gCameraAnim` offset 40. The other is the
primary object's animation list when its ID matches the joystick ID.
`iCobjHandleCollisionBox_RegisterBox` encodes a live object's ID plus
one in bits 4 through 13, and `AddFaceToFaceList` links its faces.
The sweep assumes valid live owners for nonzero IDs. As in
`InitCreateRuntimes`, each object record has a 76-byte stride and its
runtime pointer at offset 52.

For encoded ID zero, the US code loads a word 24 bytes before the object
table, then skips the actor test. `InitRelocateWorld` obtains the table
from offset 20 of the loaded world. In all 20 authenticated US worlds,
the standalone and preloaded files agree through the object table. This
earlier word lies in the model table, aligned and at least 924 bytes
into the world. The PS1 code computes its byte address with unsigned
arithmetic and never follows this word as an actor pointer.

This is forced C. Two empty compiler constraints retain the list head
and face store. The spread comparison, bounds result and address-taken
dot product preserve the 376-byte frame and scheduling. Volatile reads
reload the two vertex pointers for each edge axis. The arithmetic keeps
32-bit wrap, signed fixed-point shifts and the retail order of rounding
before scaling the back tolerance.

## US display camera creation at 0x800CB250

The [display camera routine](UPSTREAM.md) ends at `0x800CB424`.
All 117 instructions match, including four calls. The trailing 12 bytes
of zero alignment fill are excluded.

The direct US calls in `CameraInit`, `InterfaceSetup` and `TextInitialize`
all pass a null parent and provide at least three position words.
`EGSDisplayInit` and `EGSDisplayReinitCameras` reset the slot counter.
The INIT entry path sets up the game, text and interface cameras.
The player setup also creates a scope camera. `EGSDisplayCameraMalloc`
callers confirm the 244-byte stride. This PS1 access assumes the next
slot exists and adds no claim about the size of the full array.

The routine advances the counter before allocation. If allocation fails
it returns without publishing an output pointer. On success the matched
`EGSFrameCreate` initializes the frame from the identity matrix.
`EGSFrameGetPosition` writes all three coordinates before the unsigned
position additions. `EGSFrameSetPosition` consumes those three words.

This is forced C. Three empty clobbers of the incoming parent register
move its save ahead of the stack argument loads. Two leave the output
load ahead of it. A register hint and empty position constraint retain
the second argument in s2. Two volatile empty constraints keep the
unsigned index and its signed slot conversion distinct. The slot value
is also present in the allocator's second argument, which the matched
allocator ignores. These constraints emit no instructions.

## US camera mode application at 0x8001B584

The PS1 implementation of `sub_8001B584` in
[camera.c](../src/main/camera.c) matches
1,151 instructions through `0x8001C77C`, including all 30 direct calls.
The 11 switch destinations at `0x80010240` match 44 bytes. The existing
`unowned_alignment_pad` check verifies the compiler's four zero bytes
separately. Retail places `SfPathSourceFile` at `0x8001026C`. Neither
the switch table nor the padding adds Data credit.

### Packet inputs

`GameCameraInit` installs the 13 mode slots at `0x801037D0` and the
views at `0x80102F48`. The US rows select views 0 through 12 at a
168-byte stride. Each view contains the complete four-word gain at
offset 120. Retail already reads that coefficient at `0x8001C1D0`
before testing the address. The watch request replicates one
coefficient across three axes.

Several US copies move whole 16-byte packets with fewer than four
active words. The C uses typed packets with unnamed trailing padding
and representation copies. It does not evaluate the inactive lanes as
integers or rely on a prior stack occupant.

* Modes 6–8 obtain pitch and yaw from the current angle packet.
  A pitch difference of less than 114 units snaps to the view.
  Mode 9 sets only pitch. The component mask disables Z for all four
  and Y for mode 9.
* Both initialization tables select type 2 for channel 6. The gameplay
  row is active and the other row is inactive. Neither installs a
  transform source. For an active channel, operation 1 reaches
  `sub_800191F0` through `sub_80018E78` and checks the component mask
  before each read. Its scalar alternative `sub_80018FB8` consumes X
  only. The optional yaw word is copied as bytes even on this path.
* Mode 12 sends a complete watch direction with a three-axis mask.
  `sub_800193EC` and `sub_800196E4` do not inspect a fourth mask
  component. The acceleration packet at `0x8001BE6C` supplies XYZ
  with X and Y enabled. Operation 5 goes through `sub_80018D68`
  and uses only the requested axes.

The two `sf_game_camera_control` views share one existing linker symbol.
The primary pointer at offset zero is tested, then loaded again.
Only the distinct target field can be cleared between these accesses.
The active placement comes from the existing `SfData_80119398` list head.

### Forced C

The recovered source uses two register hints for the spring apply
flags, separate typed views of the control record, a second zero
vector initializer and the original fixed-point gain rounding. No
instruction-emitting assembly is added. The literal at `0x800101E0`
supplies all four gain scale words. The existing `SfByte_800101D0`
binding now records the full 16 bytes transferred twice at entry.
These access widths carry no additional Data credit.

This PS1 match preserves the host port and its explicit input adapters.
It does not establish runtime equivalence for the port.

## US detector contacts at 0x80096A90

The PS1 body of `sub_80096A90` in
[shadow.c](../src/main/shadow.c) matches
1,298 US instructions including all nine direct calls. The next routine
`sub_80097ED8` starts at the end of the 5,192-byte range. The compiler's
eight trailing zero bytes are excluded. The host implementation is
unchanged.

### Caller and contact storage

The call at `0x8006D97C` in `sub_8006D708` passes the actor, held
detector, signed maximum correction and the current detector's record
list. The fifth argument is the address of the current detector's
count. The current and held detectors can differ.

* `CollisionDetectorInitParams` clears the count at byte 364 and takes
  the list at byte 368 from parameter byte 56. `InitPlayerCollision` in
  INIT sets up body, head and foot lists of 15 pointers each. Their
  records have a 144-byte stride. Both foot detectors share a list.
* The contact pass clears the count before collecting, checks existing
  normals and caps insertion at 15. When testing a triangle or quad,
  the final edge wraps back to vertex zero.
* The 132-byte probe goes through `sub_80096A30`. The plane test
  supplies the projection, and the correction helper supplies both
  vectors used on a hit. The response takes one third of the sum of
  the positive and negative extrema on each axis.

### Forced C and frame verification

GCC 2.7.2 PSX uses a 536-byte frame. The vertex and duplicate-contact
loops both start at zero. During optimization the compiler replaces
their entry comparisons and retains two internal `USE` records.
The register allocation dump assigns those records to stack offsets
472 and 480. Neither slot emits a load or store. The two caller saves
land at 488 and 492. No extra local is reserved to fill that space.

The forced classification covers register hints, empty compiler
barriers, retained intermediate values, the volatile hit barrier,
packed-word address calculations and explicit fixed-point arithmetic.
The same face cursor traverses the list for marking, correction and
cleanup. There is no instruction-emitting inline assembly in this row.
The US comparison gives no new data, overlay or regional credit.

## US pane particle range mask at 0x80052448

The owner approved one use of the existing `SF_GTE_LZC` macro on
2026-12-15. This 56-byte MAIN helper counts once as **forced C**.
Its `gte_lzc_asm` declaration covers only the four instructions at
`[0x80052460, 0x80052470)`. The GTE receives the magnitude from a0,
waits two instructions and transfers the leading-bit count to v1.
The output constraint is tied to a defined zero input. The function
never uses v1 to compute its return value.

The register hint binds that output to v1. An empty constraint keeps
the extent and initial result live. Unsigned subtraction models the
nontrapping negate on the PS1. For `INT_MIN` the bit pattern remains
negative, so both that input and zero bypass the transfer and return
zero. All other inputs return `0x7fffffff`. Both `ParticleGlassPaneWall`
and `ParticleGlassPaneCeiling` pass three extents in a0 and save the v0
results at stack offsets 40, 44 and 48. The next helper boundary is
`0x80052480`. Eight compiler alignment bytes are excluded.

The audit pins the US row, target hash, exact range, macro operands
and tied-output template. With the US executable present it checks
the site's SHA-256 independently. The existing ROM-free build verifies
the complete function against its target hash. All other rows retain
their previous rules. See the [source credit](UPSTREAM.md).

## US aim pose helper at 0x8007F650

`sub_8007F650` is called by `AnimateProcess` (0x8007E4D8, 0x8007E56C) for
non-zero slot modes after it stores its paused flag in `slot->unk00`.
This 2,168-byte MAIN row counts once as **forced C**. The `block_barrier`
is six empty loop levels around the `aimAngle` store. Fewer levels leave
`slot` and `aiming` in swapped saved registers. The two `shaping_local`
entries are the two-word `facing` array and an unused 16-byte vector,
which keep the dot product and the pose matrix at retail stack offsets.
The `spelled_arithmetic` entry is the negate-twice recoil and hit kicks.
The best natural form found reaches 535/542 words. These constructs are
marked for later cleanup.

The apply pass builds the automatic `AnimMatrix m` with `RotMatrixYXZ`,
which writes only `m.m`. `m.t` is never written. `EGSFrameSetRotationMatrix`
negates `translation[1]` on entry and negates it back before it returns,
so this read and negation are defined under C11 and C17:

- `m` is in its lifetime for the whole call. It is declared in the block
  that makes the call, and the callee does not keep the pointer.
- Its address is taken, so 6.3.2.1p2 (reading an uninitialized
  register-eligible object) does not apply. The member holds an
  indeterminate value (6.7.9p10).
- The callee reads it through a `uint32_t` lvalue, the unsigned type
  corresponding to the member's `int32_t` effective type (6.5p7).
  `uint32_t` has no padding bits (7.20.1.1p2), so every bit pattern is a
  value and none is a trap representation (6.2.6.2p1). The read gives an
  unspecified value, not undefined behavior (3.19.2, 6.2.6.1p5).
- `0u - x` is unsigned arithmetic, which wraps modulo 2^32 (6.2.5p9). It
  cannot overflow, and the result is stored back through the same lvalue.

No signed negation of the indeterminate member occurs. All three output
paths (`MulMatrix0` and both nine-entry copies) read only rotation, and
the bone path with no world matrix copies `m.m` directly. The value
therefore never affects game state. The ROM-free build verifies the
function against its target hash, and there is no inline assembly in
this row. See the [source credit](UPSTREAM.md).

## US NPC shot handler at 0x800630C0

`NPCTakeShot` (`0x800630C0`, 2,084 bytes) counts once in MAIN as **forced C**
(`asm_barrier`, `shaping_local`): three empty register/memory barriers and
the packed weapon-rate, flag and level locals preserve the reload delay
schedule, alongside the retained 16-byte `obj->move` stack copy and the
1920 distance clamp.

Its sole caller across MAIN and all overlays is `NPCDoShootingSchedule`
(`0x800638E4`), which requires an active NPC slot with `health != -1` and
`npc->flags & 0x2000`. That guarantees two invariants:

- Active scheduled NPCs already have `obj->cas` initialized (`NPCGobjInit`
  and `NPCGenDispatch`, plus `BossCASInit` for class 60 in PARK2; class 3
  in CHOPPER is skipped before reading NPC state).
- `0x800621FC` in `NPCPickAimer` (`0x80061F78`) is the sole instruction in
  `SCUS_942.40` that sets `npc->flags |= 0x2000`, and its sole caller
  `TargetCalcAimScore` (`0x80031488`) runs inside `TargetCalcProb`
  (`0x8003194C`) only after `if (target->id < 0) return;`. No NPC can enter
  `NPCTakeShot` before acquiring `targetId >= 0`.

When `TargetResolveShot` (`0x8003352C`) hits a live non-class-55 reference
object (`npc->flags & 0x1000000`, such as SUBWAY terrorist `184` targeting
class-44 control panel `57`), `TargetResolveShot` damages `ref` and returns
`1`, and `NPCTakeShot` (`restore < 0 && hit`) then indexes
`gameObjectsInfo_[obj->target->targetId].runtime` and damages it a second
time. While `ref` has `health > 0`, `TargetAcquire` (`0x8003320C`) always
assigns `targetId = ref >= 0` (observed live in SUBWAY at ticks 8–46), and
no live-NPC path stores `-1` into `targetId` outside locally-restored
scopes (`restore >= 0` skips the `restore < 0` block). Once `ref` reaches
`health <= 0`, `TargetResolveShot` cannot take the reference return and
checks `targetId < 0` before returning `0`. Every reachable execution of
`gameObjectsInfo_[obj->target->targetId]` therefore uses a valid
non-negative index. See the [source credit](UPSTREAM.md).

## US contact projection at 0x8007159C

`sub_8007159C` is called once, from the contact routine in `cobj.c`, with
the object's motion and its contact list. It picks up to three planes the
motion pushes into, returns how many it found, the remaining slide vector
and the slide axis, and shares the blocked motion between those contacts.
This 3,288-byte MAIN row counts once as **forced C**:

- `shaping_local`: the dot products go through the result's address, as an
  inlined by-address helper would, and `share` has its address taken. Both
  keep the values in the stack slots retail uses.
- `spelled_arithmetic`: six stores to a member at offset 0 (`slide.vx` in
  the two-plane case and each chosen contact's `push.vx`) are written `*&x = ...`.
  GCC 2.7.2 then treats them as plain memory stores, so its scheduler orders
  them against nearby loads as retail does.

The best natural form found reaches 806/822 words.

When no plane is chosen, `slide` is never written and the function copies
it to the caller's vector with `*slideOut = slide`. This copy is defined under
C11 and C17:

- `slide` is in its lifetime for the whole call. Its address is taken
  (`SfProjModulus(&slide, slideLength)`, bound to `EGSMath_VectorModulus`), so 6.3.2.1p2 does not apply.
- The copy is a struct assignment. A structure value is never a trap
  representation (6.2.6.1p6), and its `int32_t` members have no padding
  bits or trap representations (7.20.1.1p1). The copied members hold
  unspecified values.

No arithmetic in this function reads them. The ROM-free build verifies the
row against its target hash, and there is no inline assembly in it.

The sole caller, `CollisionPhysicsGobj_DetectorMotion` (`0x800734E4`, clean
C), subtracts the returned vector from the motion before it checks for
zero contacts, then returns without using the difference. It reads both
vectors and stores the difference through `uint32_t` lvalues, the unsigned
type corresponding to `int32_t` (6.5p7). Unsigned subtraction wraps modulo
2^32 (6.2.5p9), so the unspecified values cannot cause overflow. That
caller still builds the same retail bytes. Passive 36,000-frame boots of
US 1.0 and 1.1 reached the zero-contact path 35 times out of 2,676 calls
each, and each time the difference was discarded. Thanks to the projection
and NPC behaviour session for the caller change and the traces.

## Joint native link of closed US providers

`tools/native_link.py` links each closed US MAIN and overlay provider into one
ELF per module and compares the linked bytes with authenticated retail. These
are linked-build counts. They are separate from ByteMatch matched credit and do
not change it.

The joint link reproduced the initialized bytes of all 19 module ELFs
and 71 context-specific probes. The independent audit compared 122,026
initialized sections across the 90 images to both US revisions. The
ordinary images contain 808,584 distinct initialized bytes. The table
counts each provider once and excludes probes and 44 bytes of verified
section alignment. Those 44 bytes are linked, but cannot supply imports.

Compared with `495c73d3`, the link gained 52 MAIN code inputs and
53 overlay code inputs, adding 58,060 code bytes. Verified data
providers add 3,400 initialized bytes. Every earlier provider retained
its name, address, size and kind.

| Scope | Code inputs | Code bytes | Initialized data bytes |
|---|---|---|---|
| MAIN | 2,045 | 604,904 | 82,528 |
| Overlays | 310 | 73,916 | 47,192 |
| Total | 2,355 | 678,820 | 129,720 |

These counts need the private PsyQ libraries, so CI does not reproduce
them and no CI artifact carries them.

Every tracked game function has a complete linked body somewhere in
the set. The following counts exclude SDK exports. Contextual functions
require a particular combination of banks or a verified message path.
These counts do not establish a single complete executable or prove
that the game selected the correct bank at runtime.

| Inventory | Ordinary functions | Context only | Total functions | Code bytes |
|---|---:|---:|---:|---:|
| US MAIN | 1,497 | 308 | 1,805 | 691,992 |
| US 1.0 overlays | 241 | 281 | 522 | 191,372 |
| US 1.1 overlay subset | 213 | 228 | 441 | 100,640 |

The 441 rows in the supplemental US 1.1 inventory are a subset of
the 522 US 1.0 rows. All 522 bodies matched both sets of disc files.
MAIN's ordinary bodies span 479,556 bytes. Its contextual bodies span
212,436 bytes. The US 1.0 overlays have 61,628 ordinary and 129,744
contextual bytes.

After preparing the retail inputs and SDK libraries, run the joint
link and independent audit from the repository root.

```sh
python3 tools/native_link.py --prioritize
python3 tools/audit_native_link.py
```

The audit writes `local/build/ps1/joint/coverage.json` with the
images that contain each complete function. It checks the selected
bank, exported symbol, section start, full size and SHA-256 against
the tracked row. A partial entry or call site cannot satisfy it.
Repeated copies across images count once. The audit also requires
all 2,327 complete bodies in `PARK2-state.elf` itself and checks the
separate count of supplemental functions.

The switched ELF has 1,180,508 initialized bytes. The audit compares
their address ranges against the following inventories in each
physical bank. A different section split is allowed. Any overlapping,
missing or extra range fails the check.

| Switched input | Items | Initialized bytes |
|---|---:|---:|
| Tracked game functions | 2,327 | 883,364 |
| SDK code ranges | 620 | 138,020 |
| MAIN data objects | 1,397 | 99,192 |
| Overlay data objects | 1,098 | 54,464 |
| HOG directories | 3 | 5,468 |

These are the contents of one verification image. They do not change
ordinary credit or establish a bootable disc. The MAIN data inventory
includes 14 bytes each after `rsin_tbl` and
`ratan_tbl` and eight each after `_spu_rev_startaddr` and `_spu_rev_param`.
The three directory ranges exclude their media payloads.

To rebuild the US executable after the audit, point the packer at an
extracted COMMON folder or supply a private US data track with
`--disc`. Both inputs work with either revision.

```sh
python3 tools/rebuild_us.py --common /path/to/COMMON --source-overlays --write
python3 tools/rebuild_us.py --disc /path/to/track.bin --with-overlays --write
```

The packer generates the 2,048-byte PS-X EXE header using the linked
SNMAIN entry. The remaining file consists of 922,384 linked bytes,
573,580 media bytes from INTRFACE.HOG, SPFX.HOG and PCHAN.HOG, and
302,180 packer-supplied zero bytes. The packer fills only 12 bytes
of presumed padding, the gap from `0x80116628`
to `0x80160000`, and 640 bytes of final sector alignment. All file
offsets must be covered exactly once. The HOG directories come from
the link because the two TIM archives on disc carry different timestamps.
Each directory and its COMMON payload must reproduce the authenticated
embedded archive digest. The packer compares the complete 1,800,192-byte
`SCUS_942.40` against both original files after assembly.

Without `--write` the command only verifies. The output folders under
`local/build/ps1/rebuilt/` are `exe` for the executable alone, `source`
for the executable with 17 overlays, and `archive` for all 18 including
the [four unclassified TCACHE bytes](#tcache-file-offsets-4-through-7). The command reads
the selected disc without changing it. This verifies reconstructed
files and makes no claim about live execution.

To reconstruct the individual overlay files after the audit, run
`python3 tools/rebuild_overlays.py --source-only`. This checks 17
complete files (269,316 bytes) against both discs, including SUBWAY,
INIT and MOVIE. The packer orders the switched ELF sections by address
within each physical bank. It appends zeros only for declared storage
tails, and checks each resulting file size and digest. No implicit
gap filling is allowed.

Running `python3 tools/rebuild_overlays.py` also reconstructs TCACHE.
The linked ID covers four bytes and the declared zero tail covers
36,856 bytes. File offsets 4 through 7 remain unclassified. Only this
mode takes those four bytes from the authenticated disc input and
checks their separate digest. The result matches all 18 files
(306,180 bytes). The archival span earns no source or data credit.

Append `--write` to save the verified files locally under
`local/rebuilt-overlays/source/BIN` or
`local/rebuilt-overlays/archive/BIN`, respectively.

MAIN data includes local switch tables. The ordinary provider counts exclude
unowned storage, address-only imports, unresolved reference chains,
multi-section providers, unbacked literals and assembler fill. A data
reference into displaced storage must have a linked provider for that storage. A shared literal pool is linked only when every
native owner of its data is linked. Padded switch tables and the SQRT and
rcossin table references are linked symbolically in the joint-only input.
`tests/test_native_link.py` covers these rules.

MOVIE links the `.text` sections of PsyQ 4.3 LIBPRESS and BUILD and
4.2 VLC_C from the pinned archives. Set `SF_PSYQ_LIB_42` if the 4.2
`LIB` directory is not beside the other SDK versions. Export labels
partition each module for relocation and reporting; they do not identify
every internal routine. Each module requires all its text and the existing
MOVIE C providers for its entire data ranges. The archive's LIBPRESS
initializer differs from retail, so it does not supply data. The three
bit-31 commands write through the MDEC control pointer at `0x80141B80`;
they are not MAIN addresses. Decoder text counts as SDK, not recovered C.

MOVIE also links PsyQ 4.3 LIBMCRD's `LIBMCRD`, `USERFUNC` and `BIOS`,
plus LIBCARD's `CARD`, `INIT`, `PATCH`, `END` and seven service stubs.
Each stub needs its archive export, a unique retail placement and the
reviewed caller relocation. The `PATCH` copy routine references the
152-byte block before the first public export. That block counts as
one SDK input. Two relocation pairs in `END` point into its final 16
bytes. The original MOVIE data objects at `0x801419D0` and `0x801419DC`
supply those bytes. Only the preceding 112 bytes count as SDK code.

The memory-card modules add 9,280 linked SDK code bytes. Their
relocations also resolve the 32-word MOVIE table at `0x8013D6B8`.
After linking, the checker requires continuous coverage from the MOVIE
load address to the start of the zero tail. Both US revisions match
all 21,468 initialized bytes, comprising 16,800 code bytes and 4,668
data bytes. The 89 code inputs include both game functions and SDK
ranges.

Five card BSS sections contribute 288 bytes of storage. Each requires
the pinned archive extent, at least two matching instruction pairs
and a position inside the authenticated zero tail. Together with the
existing 24 bytes, these cover 312 of 316 storage bytes. The two-byte
gaps at `0x80142A1A` and `0x80142A22` remain unclaimed.

The joint assembler resolves direct numeric loads and stores only when
the entire field has a provider in the caller's own bank. MOVIE's loop
flag byte and stream sector word use separate initialized C objects.

BASEEXT, LEVSPEC and PARK pass five buffers to
`StringObjectiveObjectsRemaining2`. Each format starts with a literal
that `sprintf` writes to the first byte. The link claims only that byte
in each bank, not the distance to the next buffer. The resident
flashlight interrupt passes a pointer whose first word
`EGSDisplayFlashlightOff` reads.

Run `python3 tools/native_link.py --prioritize` to write
`local/build/ps1/joint/priorities.json` alongside the verified report.
`singles` ranks hypothetical fixes by additional code bytes. `bundles`
groups complete sets of prerequisites by root count, then code bytes.
Each estimate counts a function once per bank, including functions that
need only a subset of the group. `still_blocked` counts affected code
that needs other fixes. `reach` is transitive caller exposure, **not**
additional credit. `cycles` lists mutually dependent providers.
The estimates use the final closure pass and assume a rejected input
could become available; its uninspected dependencies remain unknown.
Only a new link and map comparison can establish gains.

For a level's explicit `bank: INIT` entry calls, the overlay manifest
checks co-residency and the target entry against the authenticated images.
The joint link requires a zero-addend `R_MIPS_26` to a closed INIT
function and includes its actual INIT dependencies in the level ELF.
`init_imports` identifies those objects; only INIT counts their bytes.
Unqualified calls and data references cannot use those extra providers.

`INIT-call.elf` also checks 19 calls from MAIN while INIT is resident.
`GENObjDispatch`, `EFFECTSObjDispatch` and `ROTATINGObjDispatch` link in
full in that image. The other 16 probes check the compiler's JAL and delay
slot only. Each requires a zero-addend relocation and a closed function at
the exact INIT entry. The report keeps the player call in `uncredited_call`
and lists the others in `additional_uncredited_calls`. MAIN gets no extra
credit for these checks.

The same INIT call image checks eight compiler-generated dispatch slots
against complete handlers. Classes 17, 25 and 78 use `GENObjDispatch`, 54,
83 and 117 use `EFFECTSObjDispatch`, 63 uses `ROTATINGObjDispatch` and 41
uses `SfNullObjDispatch`. Each word needs its original zero-addend
`R_MIPS_32` and the exact entry point. `uncredited_dispatch_slots` reports
these checks separately. The full class table is checked in the
separate switched image below.

`INIT-queue.elf` checks eight more slots with INIT loaded. Classes 47,
57 and 91 use `EFFECTS2ObjDispatch`. Classes 16, 37, 39, 48 and 90 use
`ObjectFireDispatch`. Both complete handlers link to their original
INIT callees and post with priority four. Each 41-entry switch requires
the original bounds check, two table relocations and all 41 local
destinations. Each class slot requires its own `R_MIPS_32` against the
handler entry. These checks cover 1,268 bytes of handler code, 328 bytes
of switch tables and 32 bytes of class slots. The report lists them in
INIT's `uncredited_queue.dispatch_slots`, outside the module totals.

Four level-specific `-dispatch.elf` images cover five more class slots
with MAIN, INIT and the named bank present. BASEEXT supplies the spotlight
and alert light (22 and 110), WHOUSE the platform (23), and MUSEUM and
MUSEUM2 their respective targets (67 and 114). Each handler must link to
INIT's `LevelCreateGOBJ`. The checks require the 25-way WHOUSE switch,
the four 41-way switches and the five priority-four self posts in the
three queued handlers. A function in a different bank at the same address
cannot supply the class. Each bank reports its own `uncredited_dispatch`.
These three sets of dispatch probes cover 21 of the 128 class words.
The smaller images retain their own call and residency restrictions.
`PARK2-state.elf` links the original table as a single input.

`CASAnimInit` forms 30 distinct callback-list addresses with paired HI16
and LO16 references. Each list contains frame and callback pairs, ending
with `(-1, 0)`. The joint input labels these boundaries while preserving
all 176 compiler words. The ordinary link covers 19 lists (504 bytes).
The switched `PARK2-state.elf` checks all 30 lists (704 bytes), including
both foot callbacks and the guarded call to `ParkPlayerSplash`. The full
7,580-byte initializer writes bit 31 into 13 completion masks. The
compiler uses register a3 only for these stores after loading the bit.
Each store retains the original relocation to field 24 of its record.
`CASStartSequence` reads this field as a mask and combines it with the
event flags. `InitClearRecords` resets 158 CAS slots in 32-byte steps.
The clear itself establishes only the active byte and six words per slot.

Direct calls to `CASRequestAction` put 45 distinct positive action
numbers in the delay slot. The request rejects zero, then `iCASRequest`
appends an action to the object's queue if there is room. `CASProcess`
passes the same queue to `SfCASFinish_80029CC4`, which sets a byte for
each unique action and substitutes zero for duplicates. The notification
loop skips zero and clears the indexed byte. The linker checks both
loops and anchors the flag references one byte before action 1. Only
the 45 observed flags have storage. The notification routine and
`CASProcess` remain outside the ordinary MAIN count.

`InitCreateRuntimes` stores each visible object's ID at offset 2.
`NPCFindGobjIDForGenerator` searches five consecutive IDs. `NPCGenerate`
stores generator, path and variant bytes at three times the ID relative
to the generator base. `NPCObjDispatch` reads the same fields to save
the NPC state. These 15 bytes of MAIN storage are separate from the
active NPC list.

In the reverse direction, `INIT-call.elf` checks three calls from
`ENTEROverlay` and both complete MAIN allocators. The camera allocation
passes 400 in the JAL delay slot. Its positive-size path takes the end of
the last linked INIT data section at `0x801550E0` as the start of two
25,600-byte packet buffers. A section-end symbol supplies the address and
claims no storage there. Later, `EGSMemAvail` passes its result to
`EGSDisplayMalloc`, which calls the camera allocator with zero in the
size argument. The `uncredited_display` report keeps these checks
separate from the ordinary totals. The switched image checks the full function.

`ClearHeapBelow` subtracts the INIT file length in words. Its original
HI16 and LO16 relocations resolve to the distance from the first linked
INIT data section to the end of the last one. Both must match the
authenticated file boundaries. `LoadPlayerAnimations` uses two separate
filename tables within the compiler's `gActionInfo` block. The joint input
retains every filename relocation. The 151 fixed-list words and 21
eight-word rows link independently of the action descriptors.
Level 13 fills all eight additional slots. `LevelLoadHMD` checks the next
input word for termination, supporting 158 outputs in total.

`CAS-actions.elf` checks 78 complete 44-byte action records with their
linked sequence, callback and model providers. For each nonzero sequence
pointer, the check follows the same 24-byte steps as `CASInit` until a
negative halfword. Several sequences cross compiler label boundaries.
A missing continuation excludes the action. The two high-bit words at
action 98 offset 16 and action 99 offset 20 are set and clear masks.
`sub_800284C8` ORs the first field into the flags and ANDs them with
the complement of the second. Only these two declarations are corrected.

`MAIN.uncredited_actions` lists the verified rows. Actions 2, 3 and 66
depend on the reviewed queue path. No consumer may bind to an incomplete
array through its first row. The complete 108-row table and
`PlayerCASInit` remain outside the ordinary linked totals.

`INIT-hogs.elf` checks all 312 bytes of `InitLoadHogTextures` and the
100-byte range at `ENTEROverlay+0x90`. This range loads both texture
archives, installs the PCHAN handle, calls `LoadPlayerAnimations(1)`,
sets up sound and the menu sound bank, and saves the heap pointer.
All six calls retain their compiler relocations and delay slots.

The loader selects INTRFACE at `0x80160000` (86 TIMs) or SPFX at
`0x80187B00` (115 TIMs). PCHAN starts at `0x800982FC` with 151
animations. The probe authenticates each complete archive, checks the
TIM block lengths and rebuilds only the three directories from the
headers, offsets and names. The 5,468 directory bytes and the asset
payloads receive no credit. INIT reports the probe in `uncredited_hogs`.

In both US executables the fixed list at `0x8010AA64` contains 150
distinct PCHAN filenames and a null terminator. Only 94 names have the
same index in both lists. The archive entry `RNLUN1.HAN` is absent
from the fixed list. Read the animations by filename to preserve the
order used by the player.

SUBWAY's objective callback setter resolves to the linked function at
`0x8001747C`. Its original import name collides with MAIN's adjacent movie
setter. TITLE clears eight halfwords backwards. `TitleBuildSlotMenu`
increments the level pointer before each of its five reads, so its
minus-four displacement requires no word before the slot array.

Zero-initialized (NOBITS) fields are linked only when the startup clear covers
them and the code reaches them through a direct, width-checked GP access, a
paired LUI access or a verified indexed queue, array or pointer extent. They
give no initialized data credit. The MAIN data count excludes 139,989
bytes of this storage.

Each overlay can also supply its own NOBITS fields. The linker checks the
reviewed excluded tail against the authenticated bank image, requires it
to be zero through the end of the file, and verifies that each relocated
access fits inside that tail. Equal addresses in different banks do not
share storage. These fields give no initialized data credit and cannot
satisfy MAIN imports.

At `0x80116ba8`, `SysExeTickQueueInit` clears all three words in each of
16 timers. `SysExeTickGetTimerTicks` independently walks the queue at
the same 12-byte stride. `EGSDisplayResetBuffers` checks two adjacent
20-byte headers at `0x8013d560`. For each active header, `GsClearOt`
reads the length and table pointer and writes the remaining three words.
This backs the table pointer used by `SortDamage`.

`NPCInit` marks six slots free. `NPCListAdd` searches those slots and
passes the index to `NPCInitSlot`. Only successful selections establish
storage. `NPCAllocSlot` confirms the same bases and strides for the
216-byte targets and 424-byte movement records. The corresponding
initializers check the allocation sizes, and the reset paths write
the first and last fields. Each slot also has a four-byte timer.
`MovementGobjInitCAS` verifies the 344-byte path allocation, but only
the first word of each path record is backed here.

The compiler view `gCameraAnim` starts at `0x80128dc0`, where the
joint link has no storage provider. `GameCamCollide` directly reads
only its word at offset 40. The linked SDK COMMON object `_svm_rattr`
already covers that word at offset 8. The joint assembler explicitly
references this existing owner after checking the retail instructions
and the original compiler operand. The matching display reset stores
also use the halfword at `0x80128dd4`, which `InitPointSources` clears
independently. The camera dependency chain includes `GameCameraInit`,
`GameCameraUpdateCallback` and the 264-byte `D_80103B78` data block
that refers to the callback.

The second light slot adds evidence for the pointer itself.
`InitPointSources` stores it at offset 52 of the light array and writes
its frame member at `0x80128DCC`. The slot-one branch in
`FinalizePointSources` reads that frame at offset 12, updates the byte
at offset 10 and clears the model word at offset 40. The joint assembler
forms the pointer from the frame with a signed displacement of -12.
The code must link with the flag, frame, reset halfword, model owner and
consumer. No symbol or storage is added at the view origin.

The friendly collision wrappers place the same pointer at offset 8 in
a temporary object after comparing the model address with `0x80000000`.
`CollisionNegateYValues` reads offset 40 through that pointer. The restore
wrapper links in MAIN. Preparing the face lists also needs the contextual
collision path through `GobjCollideLoop`.

`EGSDeviceProtectedCall` and `EGSDeviceProtectReturn` save and restore
the protected callback state. The joint assembler pairs each load or
store with its original upper address instruction and emits relocations
to the existing MAIN data. The two byte stores in the return path use
offsets 2 and 3 in `D_801165B8`. This closes the callback dependency
of `ServiceCallbacks` and `EGSDeviceCounterInitSystemClock`.

The two camera display loops save and restore 32-byte matrices and
four-byte projection values at matching strides. `EGSFrameGetMatrix`
and `EGSFrameSetMatrix` verify all eight words. During electrocution,
bones 14, 6 and 12 use separate saved and current matrices.
`iAnimateFrameSaveOffLocalMatrix` copies each full saved matrix.
`iAnimateFrameRestoreLocalMatrix` writes nine halfwords and three
position words in each current matrix, leaving two bytes of padding
per matrix outside the storage count.

The fallback shadow face in `sub_80097F98` uses one 44-byte face,
one flag byte and four vertices. Only six bytes per eight-byte
vertex have verified coordinate stores. `StringInitMessages` clears
two handle and format-pointer pairs. The two formats start with
literal characters, so the link can back the first byte of each
destination without assuming a buffer length.

The joint link checks five 20-byte file slots, five 16-byte callback slots
and fourteen 172-byte animation slots against both the backward initialization
stores and the forward free-slot searches. `AnimateProcess` walks a separate
seven-slot array in 96-byte steps. Its comparison uses the end address plus
12, not an eighth slot. The scrim update and removal loops both walk thirteen
32-byte polygons. The radar bomb packet uses the 36-byte extent
written by `EGSDisplayBuildPoly4F`, not just the four coordinate words.
These are startup-cleared storage, not initialized data.

`PauseMusicUnderscore` stores and replays sequence numbers starting at index
zero. Only that first byte is counted as storage; the sequence count varies
by MIDI descriptor. Both letterbox loops read three rectangle pointers, 244
bytes apart. Those reads establish three words, not the intervening fields.

`CASGetHipMotion` writes three bytes at each of fourteen four-byte strides.
The joint link leaves the fourth byte of every entry unclaimed. The compiler
subtracts four from the table address before adding the scaled frame number
in the jump delay slot. This computes a return pointer, not a read before
the table.

`FriendlyInit` sets up ten collision boxes with eight vertices, six faces
and six flag bytes each. The registration loops confirm the vertex, face
and flag strides. `CollisionInitFakeFacePool` separately initializes thirty
44-byte faces followed by four eight-byte vertices per face, with thirty
flag bytes in a separate array.

`InterfaceSetup` builds a 36-byte radar center, five radar lines and 36
cursor lines. The packet writers confirm the last word of each packet.
`InitStreamRequests` and `StreamRequest` agree on thirty 36-byte slots
and the free flag at offset 28. The table does not supply the overlay base.

`INIT-stream.elf` checks the complete `InitStreaming` and
`InitStreamRequests` functions together with TCACHE. The cache pointer store
must resolve through the linked `tcacheOverlayId` at `0x8013D630`. The
TCACHE, MOVIE and MENU images share that load address. The check proves
the TCACHE placement and leaves both functions out of the totals. It does
not establish when the game loads that bank.

The same image links `FlushStreamRequests`, `DeactivateSector`,
`FindBadCacheEntries` and `AllocateFromTerrainCache`. The protected
callback comparison must resolve to INIT's `InitSetReadyFlag` before
the branch that skips cancellation.

`PARK-call.elf` checks the footstep call to `ParkPlayerSplash` with PARK
resident. Both left and right callback wrappers must lead to `PlayerFootCB`,
and each of the three frame lists must reference both wrappers.
`uncredited_footsteps` identifies the inputs without giving MAIN credit
for a bank-specific dependency.

The INIT compiler block at `0x801545F4` contains two 21-word tables.
`LevelLoadData` and `ENTEROverlay` read overlay names at `0x801545F4`.
`ENTEROverlay` reads the corresponding briefing pointers at `0x80154648`.
Only the first table links inside INIT. For the second, each
`<bank>-briefing.elf` checks the original pointer relocations against
the selected mission's 28-byte records and their strings. Each pointer
addresses the third word of its record. Level 0 and level 20 both use
SUBWAY. The report lists all 21 checks under `uncredited_briefings`.

The 21 words at `D_INIT_8014C128` select 19 distinct mission initializers.
Each `<bank>-mission.elf` checks the matching pointer relocations against
that bank's code. The `uncredited_missions` rows distinguish the complete
`CaveLevelSetup` from the other 18 entry ranges. Those ranges end before
the first branch or, for `iBaseext2Init`, before a timer callback.

`SUBWAY-mission.elf` supplies the actual first word. It links the call
and delay slot at `ENTEROverlay+0x768` to the complete 236-byte
`InitResetLevelDispatch`. The level halfword at `0x80130C88` indexes
the pointer table by four bytes, and the loaded pointer feeds a JALR.
The first 272 bytes of `iSubwayInit` link six calls. These initialize
two texture animations, set the NPC alert, initialize the viral radar,
set up the flashlight and reset saved objectives and timers. Later
branches and callbacks remain outside this check.

`SUBWAY-init.elf` links Georgia Street's `LevelLoadData` and `SetupTerrain`
with the real TCACHE, SUBWAY and INIT sections. `SysLoadOverlay` forms
the copy limit by subtracting the TCACHE base plus `0x9000` from the
INIT base. The offset must reach the linked SUBWAY header. The joint
input retains the original paired relocations. The level read passes
`0x800` bytes through `SysLoadData` into the buffer at `0x8012F148`.
The terrain path at `0x80128DF8` requires 23 bytes for an eight-character
level name. Both buffers are excluded from initialized data. The report
lists the context-specific functions under `uncredited_level_load`.

That image checks 22 complete functions and five calls by `ENTEROverlay`
to load the level, initialize stream requests, start streaming, set up
terrain and fix up sectors. Each call retains its JAL and delay slot.
The checks follow `ObjectReplaceSector` through terrain replacement,
sector activation, cache allocation, eviction and cancellation. They
also cover the active-sector callback and VRAM page loader. For
`SysStreamTextureCacheOverlay`, the linker computes `_tcache_size`
by subtracting the linked TCACHE header address from the SUBWAY header
address. Both relocations for the 36,864-byte capacity stay in place.
These five call sites are also part of the switched image's complete initializer.

The `<bank>-queue.elf` images test callers of `SysPostMessage` at
`0x80015364` that set priorities one through four. Each direct call
has a reviewed relocation, a fixed argument sequence and a checked
delay slot. Branches cannot bypass the priority load. In `UseObject`,
both paths set priority three. `NPCUpdateUseMsgRange` jumps to shared
stores with priority three in the delay slot or falls through with
priority four. `initPointAction` has a bounded switch after its call.
All seven switch entries relocate to local instructions beyond the
argument setup. The link checks the bound, load pair and destinations.

The compiler saves the priority in `s4`, masks it to eight bits and
branches at `+0x120` to `+0x28C` when the result differs from five.
The link retains the entry and queue ranges with their original
relocations. It omits immediate
priority-five handling, including the three special recipients
(`0xFFFF`, `0xFFFE` and `0xFFFD`) and the object dispatch path through
the table at `0x801028A4`, checked separately in `PARK2-state.elf`.

A separate `LEVEL-post.elf` checks the priority-five calls from
`MainLoop` and `SysExecute` (message 4) and `ENTEROverlay` (message 1).
All three pass `0xFFFE` as source and recipient. The check covers the
argument setup, each call and its delay slot, and rejects branches
that bypass the setup. For `MainLoop`, it also checks the switch
destinations and the branch delay slot that supplies message 4.

The probe links the dispatcher at `+0x000..+0x193` and its return at
`+0x344..+0x377`. The jump at `+0x18C` retains its original
`R_MIPS_26` destination using the start of the return range. The level
table pointer at `0x80130C8C` selects 12-byte rows with callbacks at
offsets 8 and 4. This probe stops before the runtime callback targets.
The report lists the three sites in `uncredited_level_posts` and gives
no whole-function credit for these ranges.

`OBJECT-post.elf` links 240 contiguous bytes at `ENTEROverlay+0x63C`.
Eleven calls lead through runtime creation, model lookup, lights,
collision, animation, camera setup and the first level message. The
complete `LevelFindModels` posts message 2 with priority five in a
counted loop. The complete 888-byte dispatcher uses the object's
76-byte runtime record, its 20-byte model record and the model's
class halfword to select the handler.

For class zero, the actual first word of `D_801028A4` points at the
260-byte entry range of `PLAYERObjDispatch`. Both the compiler switch
and the data view at `0x80010B58` must relocate message 2 to entry
offset `0x8C`. That path links `PlayerInit` and both argument choices
for `TargetInitGobj`. It stops before the player-offset branch.
The `INIT.uncredited_object_post` row separates this partial class from
36 slots with complete handlers. The latter include 20 new entries
for automatic pickup, camera, switches, and three other handlers. The
four pickup-related immediate posts require the full dispatcher. The
priority checks include alternate entries via jump delay slots in
`sub_8008DE28` and `sub_80091D08`. The two callers that forward priority
three through `ObjectRefMultiSYSPOSTMSG0` must supply it in the call
delay slot. Other player messages, recipient 666 and unresolved classes
remain outside the proof.

The same object image checks the checkpoint writer.
`SaveCreateContinue` queues `iSaveCreateContinue` via the display
interrupt. The writer sends message 41 with priority five and two
pointers into each eight-byte object record. The creation and restore
loops establish 100 generator halfwords, 640 alive bits, 130 object
records and 30 eight-byte weapon records. The first generator
halfword had its own witness. The remaining 1,558 bytes are
zero-initialized storage. The restore path still has open dependencies.

Seven `<bank>-objectives.elf` images verify 13 mission routines that
call `LevelObjectiveComplete` and reach this writer. Each image has one
active level bank. Georgia Street supplies `SubwayCompleteObjective`
and `SubwaySwitchObjectiveResult`. The other images use SUBWAY2,
BASEEXT, LEVSPEC, MUSEUM, PARK and WHOUSE. The checks exclude any
additional direct users of the dispatcher. Each bank lists its linked
scripts under `uncredited_objectives`.

Two frame sections in `OBJECT-post.elf` preserve every relocation,
instruction and delay slot. The 56 bytes at `SysExecute+0xA4` process
and clear move requests, restore the player and camera face lists,
then call `CASProcess`. The complete CAS routine applies requests,
clears duplicates and delivers notifications. The apply routine
uses priority five. The notification routine uses priorities two
and five in call order. The message and recipient still depend on
the active object and sequence. This check covers the call sites
and dispatcher, subject to the class limits above.

The 108 bytes at `InterfaceUpdate+0x24` start with `SniperUpdate`.
The cursor and radar branches converge on `WeaponUpdate`, which
reaches `PickupObjectTake`. The image also links `NPCDeactivate`
and `NPCDropPickupStuff` through the key and weapon drop routines.
`INIT.uncredited_object_post.frame_steps` identifies both sections.
The separate PARK2 check below links both `SysExecute` and
`InterfaceUpdate` in full.

`DOOR-post.elf` links twelve door slots and five elevator slots. Their
handlers call the INIT constructors and the two movement updates.
The exit path reaches level restart, save-screen and movie code, so this
image also requires the actual TITLE and MOVIE providers and the cache
and packet boundaries. The door message switch has 41 entries. A zero
alignment word separates it from the 121-entry class switch, which
selects a distinct branch for class 62. Every switch relocation and
all 14 posts in the two handlers and their movement updates must match.
The report records these priorities in `INIT.uncredited_doors`.

`PARK2-state.elf` checks fourteen mutually exclusive overlays. TITLE,
PARK2, CHOPPER, BASEEXT, PARK, CAVE, SUBWAY, SUBWAY3, WHOUSE, MUSEUM,
MUSEUM2, LEVSPEC, CATACOMB and SUBWAY2 each start at `0x80146630`.
GNU ld places their ID words 21, 17, 12, 9, 16, 11, 13, 15, 20, 18,
19, 8, 10 and 14 at that address with `OVERLAY` and keeps the load
images separate. One `NOCROSSREFS_TO` rule per target section rejects
direct relocations between sections in different banks, including
local switch tables. The provider lookup checks each bank independently.
A MAIN import in this range needs a reviewed caller, symbol and bank.
The ordinary images retain their original overlap and alias checks.

The switched image contains all 2,327 tracked function bodies, covering
691,992 MAIN bytes and 191,372 overlay bytes. The linker first records
the 2,043 functions reached by following relocations and section
dependencies from the reviewed inputs. It then checks 284 additional
functions as independent inputs. The report lists them separately in
`MAIN.uncredited_park_damage.supplemental`. These include 278 MAIN
functions and six overlay functions, among them `MuseumNoOp` and
`CatacombPostDoorMessages`. The latter retains all three queue posts
with priorities 4, 4 and 3. The second step establishes placement,
without implying execution on any gameplay path. Each body must have
its own complete section, bank, address, size and matching bytes.
All ordinary counts stay separate from this switched image.

Run `python3 tools/audit_supplemental.py` on the same joint folder
to trace calls within the 284 supplemental inputs. It checks the
original object labels and `R_MIPS_26` relocations against the linked
JAL targets and both US revisions. Matching a numeric address alone
cannot distinguish overlay banks. The 47 call sites establish 40
distinct edges and 32 descendants, including the path from
`ObjectReplaceSector` through `TerrainReplaceSector` to
`FlushSectorFromCache`. The other 252 have no incoming direct call
from the inspected functions. The script records the sites and
paths in `supplemental.json`. This does not identify indirect calls
or change the 2,043 functions reached from the reviewed inputs.

The switched link also verifies 551 MAIN and 69 MOVIE SDK code ranges.
The remaining data includes 123 independent objects. For mixed read-only
objects, compiler switch tables retain their relocations. The linker
extracts 78 explicit C words in the intervening spans from the assembled
data objects, rejecting any partial or relocated word. This does not
claim assembler alignment bytes or include the HOG payloads.

The image starts at the original PS-X EXE entry `0x800E3DA4`. The
private PsyQ 4.3 `LIBSN.LIB` member `SNMAIN` contributes its entire
384-byte text section with all 36 original relocation expressions
translated to ELF. The SDK section descriptors tie the start of text
to `main`, the start of data to the class table and the end of BSS
to the cache boundary. The linker measures the empty constructor
and destructor lists before the first read-only byte at `0x80010000`.
The saved return address around `InitHeap` accounts for four BSS
bytes. The stack setup must OR the KSEG0 mask with the relocated
RAM size minus eight. The entry calls `main`, which calls `__main`,
`ResetCallback`, `EGSDeviceSetVideoType` and `MainLoop`. This verifies
the entry path in the switched link without adding ordinary credit
for the startup code.

The same image checks all 560 bytes of `SysInit` and its call to
`ENTEROverlay`. The application passes a literal heap ceiling of
`0x801FF000` to `EGSMemInit`. Only the switched image accepts this
instruction pair with the original JAL relocation, stack header
(`0x801FFFF0`, offset zero) and heap boundary stores. The packet
midpoint is derived from the texture cache bounds. The camera
allocation checks just the two bytes at offsets 9 and 10 from its
argument. SUBWAY's exit movie contributes 18 bytes of witnessed
fields with a two-byte gap. These checks add no initialized data.

Both INIT tables retain all 21 relocations. The level 12 LEVSPEC
briefing and the level 13 CATACOMB initializer share address
`0x801475C4`. A local copy of the briefing input renames that import
and verifies the original offsets, relocation types and addends.
The linker resolves every entry to its own bank's record or complete
initializer. In CAVE the original four-byte C word containing
the sector string `C3` ends before the separate compiler switch table.
The HOG directories use the same authenticated executable spans as
`INIT-hogs.elf`.

The same image checks a second, independent overlay area. TCACHE (ID 5),
MENU (ID 6) and MOVIE (ID 7) all begin at `0x8013d630`. The linker gives
each its own load image and rejects direct references between them. The state-7
entry in the ten-way `MainLoop` switch selects the call at `+0x1B0` to
`MenuExecute`. This image links the complete 1,416-byte loop with its
64-byte filename and switch table. All ten targets must agree, including
state three's movie guard, the priority-five message, both paths into
`SysExecute`, and the TITLE and MENU entries. It also checks the calls
to `SysInit` and `EGSDisplaySort` and includes all 46 TITLE functions.

State seven in `SfSysStateApply` clears bit zero of `SfStreamFlags`
before `SysStall`, which clears that same bit before streaming the
overlay. With this bit clear `EGSDisplaySubdividePolys` skips the packet
buffer addresses that overlap MENU and MOVIE. The proof checks both
clears, the load call and the subdivision branch.

The level-zero branch in `MenuApplyCheatCode` guards a read of SUBWAY's
zoom object at `0x80149b04`. Both relocation halves and every direct
branch entering the guard are checked.

The six halfword reads in `MenuClosePositionEditor` span twelve bytes
ending at the menu stack. `MenuClose` passes a four-byte handle to
`EGSFileClose`, which reads and clears the word. These checks complete
two initialized MENU tables, `D_MENU_80145E48` and `D_MENU_801462B8`,
adding 72 and 52 ordinary data bytes respectively.

The guard in `DamageGOBJ` requires level 4 for its call to
`Park2PlayEncounterLine`. The level-to-bank mapping, branch targets,
condition register, JAL and delay slot must agree. The TITLE animator
is separately reached from the memory card interface. The report lists
each bank's section names under `MAIN.uncredited_park_damage`. This
checks the relocations under those distinct residency conditions.
It cannot establish which bank the live game has loaded at a given tick.

The level-nine branches guard the `ChopperTargeting` call in
`NPCLosCheck` and the `chopperPos+4` read in `NPCGenerate`. The latter
passes `0x8011cf18` to the screen projector, whose two coordinate stores
account for eight additional startup-clear bytes. `InterfaceUpdate`
reaches these routines through the NPC checks. Its ten switch targets,
interface mode load and priority-four message setup are verified in
the same image.

The actor and weather paths check NPC, target and interaction dispatch,
the CHOPPER and BASEEXT breath effects, and the PARK rain and BASEEXT
snow callbacks. The SPECIAL dispatcher adds eleven class slots. Its
44 jump destinations and priority-three post are checked along with
the end-of-level movie and save screen paths.

`D_801028A4` links as one 512-byte object with 124 original
`R_MIPS_32` relocations to 34 distinct complete handlers. Slots 38,
43, 50 and 68 contain zero with no relocation. Both `SysExecute` and
`sub_80015364` reference the table. The report records the section
in `MAIN.uncredited_park_damage.class_table`, every nonzero class and
its bank in `complete_handlers`, and the four null entries in
`null_slots`. None of these entries adds ordinary MAIN credit.

The level-specific checks include the helicopter (3), falling objects
(15), trains (30 and 31), boss (60) and alarm box (125). Each has
a 41-way message switch. The helicopter flight routine loads a
16-byte zero vector immediately before a four-byte gap and the switch.
The two train routines read the third car identifier at a displacement
of four bytes from the first row. The boss flame update reads a frame
pointer at a displacement of twelve bytes from the start of its ring.
The linker checks these two halfwords and the pointer in their own
overlay tails. It makes no claim on the remaining array elements.

The original 552-byte `D_80102AF4` table links through
`GameSysTableHook` in this image. All 46 records retain their IDs and
null post callbacks. The nine nonzero handler pointers have their
original relocations, including INIT player setup in row 1, interface
update in row 14 and particle update in row 16. The player setup path
checks all 15 level cases and both jump delay slots before posting
message 17 at priority zero. The smaller MOVIE image keeps its
independently verified partial table.

The same image checks all 108 action descriptors and follows every
nonzero sequence pointer to its terminator. It links `PlayerCASInit`,
both `PlayerUseCAS` switches and both restore paths in
`SaveRestoreContinue`. The full `SysExecute` posts message 4 at priority
five and steps through 28-byte records. The lookup by object class,
special dispatch and indirect call must match the original instructions.
The link does not establish live object state or message order.

Class 42 reaches `NPCGenDispatch` and `LevelCreateGOBJ`. The same
image checks 15 light, nine glass and one laser class slot.
It reaches the corresponding INIT constructors and damage routines
through `DamageGobjCAS2` and `NPCKill`. Class zero links all 3,604
bytes of `PLAYERObjDispatch` in this image. Its first read-only slot
matches three consecutive MAIN data labels. Its second slot supplies
43 switch targets, each checked against a separate MAIN word relocation.
The compiler's four trailing alignment bytes receive no additional
credit. The five queue calls have priorities 4, 2, 4, 4 and 4 in address
order. The smaller `OBJECT-post.elf` retains its message-2 entry only.

The report lists the functions, direct callers and priorities in
`uncredited_queue`. A single priority remains an integer. Multiple
calls or distinct paths into a call appear in instruction order.
`CatacombPostDoorMessages` posts with priorities four, four and three.
Both posts in `CaveStartFallingChain` use priority four.
In the CAVE and LEVSPEC images, `CavePostObjectMessage24` and
`LevspecStatusMessage` each pass priority three in the delay slot of
their call to `ObjectRefMultiSYSPOSTMSG0`. The helper saves the value
in `s4` and forwards its low byte on each iteration. The check requires
one incoming call per image and rejects any intervening write that
changes the saved priority. It makes no assumption about other users
of the helper.

Each image contains only MAIN and the
named bank. That checks collision events, NPC doors and switches, XA
playback, objective messages, INIT briefing display and SUBWAY train
placement without assuming the other banks are present.
The checks do not establish the targets of runtime callback pointers.
They add no code or initialized data to the ordinary totals.

The menu animator uses two 25-entry switches. Each bound, indexed load,
jump and local relocation must agree. The 204 linked bytes include the
zero word aligning the second table. Four trailing bytes remain outside
the provider. The same checks cover the two switches in `DOORObjDispatch`
and the filename before the switch in `MainLoop`. The complete door
handler links in `DOOR-post.elf`. The full loop is checked in `PARK2-state.elf`.

`InterfaceAnimate` walks seven four-byte callbacks at `0x80011B8C`.
`InterfaceMetersUpdate` uses byte loads into a separate eight-byte
visibility table at `0x80011BA8`. The joint inputs split at that
boundary, preserving all seven original callback relocations.

`InterfaceSetup` copies a 44-byte backdrop, builds four 24-byte radar
lines and four 36-byte meter boxes. Separate loops build two radar
frames and two blips as 36-byte polygons. Its three calls to
`TextSpriteInitialize` pass six weapon sprites, eight countdown sprites
and 19 radar sprites. The initializer stores words at offsets zero
and 40 and advances both pointers by 44. These buffers are part of
startup-cleared MAIN storage. The separate queue image now checks
`InterfaceMetersUpdate`, `InterfaceStartCountdown`, its camera wrapper
and the countdown start callback.

The queue proof also links three complete CAS frame lists. INIT stores
the list pointer in the last word of a 32-byte slot. Each list has one
frame, a callback relocation and a `-1, 0` terminator. The report records
them in `MAIN.uncredited_queue.cas_callbacks`.

| Slot | Frame | Callback |
| ---: | ---: | --- |
| 26 | 1 | `GameCamDeathViewCASAnimCB` |
| 51 | 25 | `PlayerOpenDoorCASAnimCB` |
| 128 | 50 | `SoundPlayXACASAnimCB` |

`INTERFACE-call.elf` links `InterfaceForceOff`, `InterfaceAnimate`
and all seven callbacks under a separate bank assumption. Modes one
through five select radar, scope, night vision, menu and infrared.
The sixth wrapper at `0x80044780` calls INIT's `InitAnimateModeSixScreen`.
The seventh at `0x800447E4` calls TITLE's `AnimateMemCardScreen`.
Both overlays fit in this image because TITLE ends at `0x8014B5F8`
and INIT starts at `0x8014C0A8`. The link checks the seven word
relocations, the two overlay calls with their delay slots and the
queued dependencies. `MAIN.uncredited_interface` records this result
separately. The link does not establish which overlays are loaded
at a particular frame.

`STATE-call.elf` follows state push, pop and replacement through
`SfSysStateApply`. Its buffered load requests `TITLE.OVL` at
`0x80146630`. The TITLE header provides the far end of the cache
capacity calculation in this image. The SUBWAY and TITLE headers are
never combined. The packet buffer address still comes from the end of
the final INIT section. Both boundaries are required in this link.

`SysStall` passes a formatted overlay name to LIBC's C25 `strcpy`
stub. `SysMovieTransitionTick` passes the same destination at
`0x8013C720` to `SysLoadOverlay`. This supports one byte of MAIN
storage at the start of the string, including the empty-string case.
The buffer's full allocation size remains unknown. The link also
checks the stall completion callback and the mission-failure timer's
path through restart and halt. `MAIN.uncredited_state` lists the
21 selected functions. They include `SysUnhalt`, the Washington
officer death callback and the two conditional failure and restart
routines. These overlap the existing loader and display
checks and add no ordinary code or initialized data credit.

`MOVIE-state.elf` uses the MOVIE header at the lower end of the
same window, with TITLE at the upper end. The image excludes TCACHE.
It links 22 MAIN routines for reading input, controlling playback,
restoring texture pages and handling level transitions, plus seven TITLE
routines that play movies or check playback state. The end-of-level
callback reaches `SysSaveScreen` and `TitleOpenSaveScreen` through
the original interrupt path. The other branch in `SysStopMovie`
takes priority three from its delay slot and queues the message.
The link checks the routes into `SniperSetMode` during the weapon
change sequence, the sniper toggle and the death sequence.

The MOVIE image also covers two sections of `SysInit`. The 64 bytes
at `0x80014E48` set up the 384 by 240 display, clock, CD drive,
movie overlay, controller and display buffers. The 164 bytes at
`0x80014EA4` include the alternate display reset path and the common
INIT load. They initialize CAS, cameras, movement, game state and
shadows, then clear 100 message records and their count. The two
overlay filenames share one compiler pool with offsets zero and 12.
The initialization prefix, intervening state-depth jump and final
overlay call remain outside these inputs.

`GameSysTableHook` installs the level table at `0x80102AF4` through
the original base plus 40. The MOVIE image links 43 complete 12-byte
rows, including all 37 empty entries and six callbacks. The three
remaining rows require `InitLevelPlayerSetup`, `InterfaceUpdate` and
`ParticleUpdate`. Their entry addresses alone cannot close those rows.
The report lists the retained IDs in `MAIN.uncredited_movie.level_rows`.

Both the TCACHE and MOVIE images check row 17. The
linker verifies the table address installed by `GameSysTableHook`,
the index calculation in `SysExecute`, and each original message ID,
handler relocation and null callback. In the MOVIE image, row 4
selects `GameSysJoystick`. The checks cover the controller read,
input update, weapon selection, fade callback and path to `SysStopMovie`.

In the TCACHE image, row 17 selects `GameReactivateTerrain`. The
final 36 bytes of `InitLevelPlayerSetup` send this message at priority
zero. The level switch selects player reset for Georgia Street. Its
jump loads 17 in the delay slot before joining the same post. The
handler calls `TerrainUpdateActivation` and can repeat the request at
priority zero. The three posts inside the activation routine use
priorities two, one and four in address order. The linker checks all
ten routines listed in `MAIN.uncredited_state.activation`, including
sector activation, deactivation and cache streaming. The switched
image also covers the complete player setup and message dispatcher.

The movie request starts with the literal five-byte path prefix
`\CUT\`. The linker verifies the format string, the `sprintf` loop
that copies each literal, and the callback that passes the same
destination to `SysPlayMovie`. The rest of the variable filename
and the two alignment bytes after the completion message remain
unclaimed. Separate stores establish the dimensions, format,
completion message and the sender and recipient. The path through
`SniperSetMode` also checks entering and leaving aim mode and
waiting for a VRAM page swap.

The 28-byte `MainLoop` excerpt at `0x800146D4` reads the same flag
that `MovieClose` clears. It calls `SysStopMovie` when the flag is
zero. The nonzero branch targets the separate priority-five post
in `LEVEL-post.elf`. The `MAIN.uncredited_movie` report records
the excerpt and contextual routines. The complete loop is verified
separately in `PARK2-state.elf`.

The scope setup loop builds 26 four-point polygons at `0x8011C498`.
Zoom bars use eight of them beginning at index eight. The following
two triangles start at `0x8011C840` and use a 28-byte stride. The demo
window passes five 44-byte sprites at `0x80118250` to the same text
initializer as the HUD. These fields allow the scope and night-vision
animators, the zoom indicator and the demo display to link in
`MAIN-queue.elf`.

`ChopperObjectInit` stores the NPC pointer at offset 28 of the game
object. The pointer is the first address of CHOPPER's authenticated
zero tail, immediately after its last eight initialized bytes.
The linker defines a zero-size symbol at that section end. The timer
word at offset 36 and the rate halfword at offset 56 require separate
storage providers. All three original HI16 and LO16 pairs remain in
the input. This links the 760-byte initializer without claiming any
other bytes of NPC storage.

The TITLE memory-card write passes `0x280` bytes from `0x801469A4`.
That exact span links as `mFileHeader`. Its SC header specifies three
icon frames. The final two colors in the 16-entry icon palette are
`0x0421` and `0x8000`, which resemble an address when read as a word.
All sixteen colors must agree with the grayscale sequence. Four
seven-entry callback tables follow the header, beginning at
`0x80146C24`. They retain their original relocations and do not
contribute to the 640-byte data credit.

`CARD-call.elf` checks 13 TITLE routines and 14 direct calls to MOVIE's
memory-card library. Each call must match the declared bank and entry,
relocation and delay slot. `TitleCardResult` has two seven-way switches
with one internal alignment word. `SaveGetMemoryCardBlock` supplies
256 bytes to both the read and verification paths at `0x8014B258`.
The image includes INIT for the interface callbacks and excludes the
overlapping texture cache. `TITLE.uncredited_card` records these calls
separately from ordinary code and data counts.

`TITLE-game.elf` checks all 46 TITLE routines in the contiguous
13,972-byte code range beginning at `0x80146DE8`. The state-four
call at `0x80014754` in `MainLoop` enters `TitleExecute`.
`TitleShutdown` is checked as a separate entry. The image uses
MOVIE's memory-card library for five additional calls in
`TitleMainMenuSelect` and `TitleExecute` and retains all four
seven-entry callback tables, including repeated and null entries.

For New Game, `TitleReadPad` gets the selection callback from
`0x80146C24`. The first slot points to `TitleMainMenuSelect`.
After the card checks, the direct path calls `TitleEnterMode8(1)`.
It stores mode 8 at `0x8014A8B0`, which `TitleExecute` reads
before calling `SysChangeLevel(0)`. The linker verifies the branch
and the delay-slot argument. `TITLE.uncredited_game` records a
static check of this path. Only the eight-byte call site from
`MainLoop` is present, and the check adds no ordinary byte credit.

TITLE clears the menu depth in `TitleSetupCardScreen`. The ten-entry
limit in `TitleModePush` and the paired halfword stores and loads in
push and pop identify the 40-byte stack ending at `0x8014B5F8`.
The card screen also initializes a sprite word at `0x8014B088` and
writes the first line color at `0x8014ADA0`. These 48 bytes belong
to TITLE's zero tail. `TITLE-queue.elf` checks both stack functions,
save-slot selection, message setup and dismissal, the pop wrapper
and `AnimateMemCardScreen` through their resident text dependencies.
They remain outside the ordinary code total.

The death view passes `0x80118438` through `GameCameraSetModeDeath`,
`GameCameraSetMode` and `SfGameCameraModeRequest`. For view two,
`GameCameraAddRequest` uses this explicit slot. It stores the mode
and four position words, establishing 20 bytes of MAIN storage.
Other CAS lists remain outside this queue proof.

Two more callers supply their own camera request slots. For a type
119 camera, `PlayerUseCAS` passes `0x801193F0` to `PlayerUseObjectLook`.
The helper preserves the address in `t0` while building a position
on the stack, then passes it in `a3` to `GameCameraSetModeSnapToWall`.
`WeaponTaser` passes `0x8011C968` directly to
`GameCameraSetModeFirstPerson`. Both wrappers enable a request
with a non-null position, for modes four and ten respectively. Each
explicit slot receives the same 20-byte write. The four bytes before
`SfCasHipTable` remain unclaimed. These checks establish storage
only. Both callers still depend on other routines.

`StringContactMeiXingMsg` selects a button from the nine labels at
`0x8010BB18`. Its longest formatted contact prompt uses 18 literal bytes,
a three-byte button, a nine-byte name and a terminator. The link covers
those 31 bytes of startup-cleared storage at `0x801216D8`.

Both `GobjCollideLoop` calls to `LOSSetupGTEBoth` pass `0x8012FCE0`
as the output matrix. The first pass stores eight words through that
pointer.

The INIT page loop uses two banks of 33 sixteen-byte records. The sector
position starts at offset 4, with page indices at 9 and 10. The second
bank's TRANSTUN filename requires 22 bytes including the terminator.
These extents are startup-cleared MAIN storage.

`EGSListInit` initializes 850 twelve-byte nodes, clearing the first previous
pointer and the last next pointer. The damage packet allocator wraps its
index at 16 and checks the used byte at offset 28 in each 32-byte slot.

INIT passes a resident target record at `0x8012C8B0` to `TargetInitGobj`.
The MAIN routine allocates 216 bytes when given no record and writes at
offsets 0 and 212 on the shared path. The separate eight CAS slots at
`0x8012C860` have matching reset and search loops. Neither span includes
the SDK storage between them.

BASEEXT's alert and spot lights both pass `0x8014B9D4` to the same
constructor. MUSEUM and MUSEUM2 pass `0x80147C58` and `0x80147C54`,
respectively. Each 216-byte record must fit its own bank's zero tail.
CHOPPER passes a pointer loaded at runtime, not a fixed record address.

`MenuPushMenu` shifts ten two-byte entries. Only the destinations count
as stack storage: the last read reaches the word reset by `MenuResetState`.
In SUBWAY and SUBWAY3 the flashlight initializer clears the train index
before the object scan. Both train builders start at car zero, so the first ID,
first three position coordinates and first count have fixed addresses.
The five-car stride does not establish either array's capacity or justify
claiming the fourth word of the position.

`MenuBuildItems` clears 35 halfwords backwards from `0x8014644C`
through `0x80146408`, excluding the title ID at `0x8014644E`.
CHOPPER, SUBWAY and SUBWAY3 pass fixed bank-local pointers to
`EGSDisplayFlashlightInit`. MAIN writes all eight words, including
the last in the return delay slot.

`Park2FireFlameSegment` resets its ring index to zero at 72 and stores
three coordinates at offsets 0, 4 and 8. Only those 12 bytes at
`0x8014B8C8` are required for the base relocation, not the padding or
the full ring.

The poller and `PadInitDirect` use two 34-byte input buffers. In multitap
mode the decoder reads eight bytes at offsets 2, 10, 18 and 26. The direct
path clears the presence byte of each unused device. Its three stores
use signed offsets of -119, -59 and 1 with an index of 180 or 420.
The original relocations stay in place. Only the six effective destinations
and the two primary presence bytes need storage.

`MOVIE-call.elf` links `EGSDeviceControllerInit` to MOVIE's `MemCardInit`
and `EGSDisplayDraw` to `MoviePlayNextFrame`. Both full callers,
`EGSDeviceRender` and `EGSDisplayInit` stay outside the ordinary totals.
Camera zero and the two alternating buffer indices establish two 12-byte
drawing-area commands. `SetDrawArea` and `AddPrim` write all three words
of each. The gap before the controller records remains unclaimed.

The controller reader and status accessor both check for ports below
eight and use a 60-byte stride. Only the individual status bytes are
needed for their base label. `SaveBuildMemoryCardBlock` writes eight
successive bytes at `0x801217C3`; the loop does not cover `0x801217CB`.

`TitleSetupCardScreen` builds a 36-byte polygon at `0x8014B064`.
The builder writes offsets 4 through 32 and `EGSDisplayAddPoly` sets
the first word. The highlight view starts eight bytes into this polygon.
`ShadowInit` clears just one word in each of 24 polygon slots and fills
the 16 by 32 halfword texture uploaded by `ShadowProcess`.
`HMDInitOT` sets the length and table pointer of 24 ordering-table
headers at a 20-byte stride; `GsClearOt` then writes their offset, point
and tag words, so each 20-byte header is fully accessed.
`EGSDisplaySortFade` initializes two 16-byte tiles and two 12-byte
draw modes and updates both packet tags in the ordering table.

`SetupSound` passes two sequences and sixteen tracks to `SsSetTableSize`.
The SDK advances by 176 bytes and writes the last word of each track.
The initial empty texture list and zero counter witness only the first
animated slot's coordinates. TITLE creates four sprites at 44-byte
intervals; the constructor supplies the first word of each.

`EGSDeviceRender` wraps the initially zero frame index at 100 before
storing each four-byte tick. `EGSDisplayInit` initializes two gamma
ordering tables at 20-byte intervals. It writes the first two words
of each table and `GsClearOt` writes the remaining three.

`EGSFileOpenFog` copies 100 words into `fogHeader` at `0x80135BE8`.
The linked `EGSMiscMemcpy` loop writes 25 groups of four words, so
the header occupies 400 bytes, not the full 2,048-byte input sector.

`GameCameraShakeStart` uses the caller's non-null slot or searches a
resident pool with a 68-byte stride. It reads a word at offset 64.
SUBWAY and SUBWAY3 each supply one fixed slot, and CAVE supplies two
adjacent slots. Their storage stays in their respective overlay images.

`GameCameraScrimInit` builds thirteen eight-byte rectangles in resident
storage. `NPCInitTerrainGenerator` uses the same GP-relative halfword
that `NPCInit` resets at `0x801169BA`; the two bytes before it are not
required or claimed by this reference.

`SpriteSetupInterface` steps through 64 sprite templates with the same
44-byte stride used by `SpriteGet`. The health meter masks 256 palette
halfwords. `InterfaceForceOff` resets six 24-byte radar lines, a separate
array from the five lines used by the radar frame.

The icon creation loop starts at index one, but the position update visits
all 23 entries including zero. Building and removing the selection strip
both use seven 12-byte entries. Two 24-byte lines and two 36-byte boxes
precede those entries and have separate packet builder calls.

`SetupAllLoaded` tests and sets bit 31 of the sound count at bank offset
12. The linker checks the mask, branch and read-modify-write sequence
before treating `0x80000000` as a flag rather than an address.

The HMD, small HMD and GMD sorters relocate the packet pointer and
their resident rendering data. Both HMD routines also relocate the
lighting and world-to-screen matrices. In GMD the sign test on `$t9`
selects the lighting path. The linker checks that branch before accepting
bit 31 as a flag. These changes also close `DoSortHMD`.
`EGSEmergencyBreak` reloads its return address from `gEmergencyRA`.

PsyQ's BREAK member declares a 12-byte `_CntDrEnv` at the address
identified by four retail instruction pairs, `0x80131018`. The linker
checks the packet header and both command words. These bytes count only
as uninitialized storage. In `ContinueDraw`, both KSEG0 masks apply to
24-bit packet links. The linker checks the traversal and its terminal
value `0x00ffffff`. This closes `ContinueDraw`, `BreakDraw` and `IsIdleGPU`.

The collision pool starts at the first live node. `CobjInit` passes
indices 1 through 114 to `SfListPrependUnique`. The allocator copies
five words per node, sets byte 7 and uses the link at offset 16.
Removal tests the same byte and returns pooled entries to the same
free list. This establishes 2,280 bytes starting at `0x8011E9AC`.
Slot zero and the four bytes after the last node remain unclaimed.

Both sector loops in `TerrainUpdateActivation` start at zero, but
the level determines the count. The link claims only the first byte
at `0x8012C7D8` for `CobjHandleHotBoxXZ`. `ParticleTaserRetract`
passes the second word of `mPointSrcLights` to `EGSDisplayPointSourceOff`.
Both read that word and the latter clears it. This reuses the existing
four bytes at `0x8011CDD8`.

The infrared setup and reset loops visit five 68-byte image slots in
opposite directions. `InitImages` clears the word at offset 4.
`EGSDisplayInfraredOn` writes the buffer pointer at offset 12, then
clears offset 4 and the count at offset 64. The linker
checks all 15 words before relocating the indexed stores. This closes
both loops and `EGSDisplayReinitCameras`.

`SortHMDs` clears the selected slot's packet count before appending.
The link checks the slot stride, buffer bounds, writes to the current
packet pointer and the first packet and depth stores. The display path
reads the same fields. The indexed address comes from the first start
word minus four. Six words per slot must link, leaving the leading word
and the later variable-count entries unclaimed. No `gImages` base
symbol is defined.

A separate counter at `0x8011654C` starts at zero. The HMD sorter
appends an object to the list at `0x8012FCA8` and the point-source
loop reads the first word there. No fixed upper bound is established
for that list. These checks link `SortHMDs` and `iEGSDisplaySort`.

`DISPLAY-call.elf` follows INIT's `LevelLoadCallback` through
`TextUpdate`, `InterfaceAnimate` and the complete `EGSDisplaySort`.
It also links the eight-byte call and delay slot at `0x80014A7C` in
`MainLoop` to the same sorter. The complete loop links in `PARK2-state.elf`.
The sorter uses the same five slots and the existing literal pool at
`0x800138B0`. It compares a camera pointer against the address six
bytes below camera one's flags. The comparison creates no camera
storage. LIBGS `GsSetFogParam` reads a halfword, a word and three
color bytes at offsets 228, 232 and 236 in camera zero. The gaps stay
unclaimed.

The subdivision routine chooses one of two temporary packet buffers
when bit zero of the stream flags is set. The first starts at the
overlay load address. The second starts halfway to the TITLE header,
at `0x80141E30`. Each branch sets a limit 18,224 bytes above its
start. The linker derives the midpoint from the two headers and checks
that no selected section owns it. The image also checks the movie
draw call guarded by camera flag 2. These references describe
different uses of the overlay window. They establish no simultaneous
buffer allocation and give no storage credit for either buffer.
`INIT.uncredited_sort` records the contextual checks.

The terrain sorter `sub_800D3100`, three assembly renderers,
`iegsCheckScreenSplit` and `iSubdivideLoop` link together. The linker
checks the high bits used for flash effects, color packing, leading-zero
masks and screen-coordinate signs. The renderer at `0x800D40A4` writes
95 subdivision slots of 20 bytes each starting at `0x80128058`. The last
word in each slot holds the ordering table. The independent consumer
uses the same stride and passes that word to `iegsDisplay_800D59CC`.

`InitPointSources` reserves two slots at `0x8012FA38` and copies 44-byte
records while the incremented count stays below ten. `SortHMDs` can
fill the tenth slot and writes its final word. The two existing face
collision fields share the first record. This also closes
`EGSDisplayRegisterFaceCollisionAnim` and the eight initialized bytes
of `D_801164C4`. The arrays themselves get no initialized data credit.

Before the terrain pass, `FinalizePointSources` calls
`EGSFastInitFaceList`. This installs `gFaceList` at `0x80131218` as the
head of `gFaceCache` and asks `EGSFaceListInit` to chain 150 records.
The initializer advances by 44 bytes and clears the final next link.
The terrain renderer pops a face through offset 4 and adds it to the list
at animation offset 40. `AddFaceToFaceList` updates the previous head's
back link at offset 0. The four-vertex path stores its last pointer at
offset 40 in the face. The 6,600-byte pool ends at the separate sound
table at `0x80132BE0`. It contributes no initialized data.

The object sorter `sub_800CDE88` now links through `gFLArray`.
`EGSDisplaySort` writes all four words starting at index zero and the
sorter reads them with the same 16-byte stride. Neither loop proves an
upper bound, so only the first record supplies storage. At `0x8013C628`,
`OuterProduct12` writes three words and `GsSetFlatLight` reads three
following color bytes. The sixteenth byte remains unclaimed.

Both bone-facing assembly routines now relocate the second argument of
their final `GsSetFlatLight` call against the existing 16-byte
`SfFlatLightOff` object. This does not claim any following bytes or count
the assembly routines as C.

`LOSSetupGTE` relocates the world-to-screen matrix against the same
`GsWSMATRIX` storage as `LOSSetupGTEBoth`. The sector loop accepts twenty
eight-byte records. `GTELOSFinish` writes the last word of an 80-byte hit
before testing whether the index is below 19, so the hit pool also needs
twenty entries. `LOSSortHits` confirms the 80-byte stride.
When the sorted count reaches two, the first comparison reads pointers
at `0x80130F10` and `0x80130F14` and can swap them. `NPCLosCheck`
uses the second address plus four times its index. The four bytes
of that second slot have independent evidence. The rest of the
sorted array remains unclaimed.

`SniperCheckLOS` builds a directional request at `sp+0x60`. Its two
window outputs pass through `_LOSPointAlongDirection` to
`_LOSPoint2Point`. The latter checks both pointers before writing
a single flag byte at `0x80116660` and copying five words to
`0x801195C0`. The fifth store is at offset 16. The four bytes before
the next sprite array stay unclaimed. These fields let
`MAIN-queue.elf` link `SniperCheckLOS` and `SniperUpdate`.

`EGSDisplayLOSSectorPolys` increments two counters at offsets `0x108` and
`0x10c` of the existing `EGSDisplaySectorOnScreen` assembly object. The
loads and stores relocate against that owner. The eight bytes after its
return delay slot are not credited a second time as initialized data.

For a relocated base the linker follows straight-line integer instructions
to actual loads and stores. Only the accessed fields count as storage. The
scan stops at a control transfer, unknown instruction or base overwrite.
The collision solver's first output word has a separate check of the call
and the caller's load through the saved register.

`FriendlyGobjSelectGroupEdge` compares the dot product with signed bounds at
group offsets 12 and 16. In the joint link the four `-2147483647` minima in
the 108-byte groups are integers, not imports from `0x80000001`. Each must
pair with `-2048` at the next word, even across the split data labels.

`PLAYERObjDispatch` stays out of MAIN. INIT already links the 1,172-byte
`PlayerInit` at `0x80153D88`. The independent INIT call probe checks
the compiler JAL at `0x8002340C` and its delay slot against this entry.
Only the probe defines the caller's alias. `DamageGOBJ` also needs the
PARK2-only provider at `0x80146A5C`.

The SDK functions come from the private PsyQ 4.3 libraries named by
`SF_PSYQ_LIB`. `tools/native_sdk.py` translates each archive object's
relocations into GNU form and links the complete resident section. PsyQ
COMMON storage needs an archive definition and corroborating retail
accesses. For a single consumer, the linker checks the specific member
and its reviewed references. SDK objects stay private and these functions
do not count as C matches.

### TCACHE file offsets 4 through 7

The November 1998 prototype's `SIPHON.MAP` places the four-byte
`$tcache` section at `0x801377E0` and `tcache.bss` at `0x801377E8`.
The `_tcache_text_size`, `_tcache_rdata_size`, `_tcache_data_size`,
`_tcache_sdata_size` and `_tcache_sbss_size` symbols are all zero.
The gap is consistent with alignment. The map gives no rule for its
contents, and its `0x9800`-byte prototype image differs in size from retail.

To repeat the comparison with the supplied private files, check
`analysis/*/extracted/BIN/TCACHE.OVL` against the retail file hashes in
`regional/overlays/tracking.json`. Each retail file is `0x9000` bytes
with ID 5 and only zeros from offset 8 through the end. The US revisions
are identical. Japan and the five PAL releases each have a distinct
word at offset 4, the only location where the retail files differ.

For an independent search, take the four bytes at offset 4 from the
authenticated US file. Search each file under the supplied SDK 4.2,
4.3 and 4.4 directories for that sequence. There were no hits in the
65 files checked. For each US BIN, use `Disc.read` from
`tools/inspect_psx_disc.py` to scan consecutive 2,048-byte ISO payloads
in LBA order, retaining three bytes across chunk boundaries. Each
disc had one hit, at byte 4 of LBA 88417 in v1.0 and byte 4 of LBA
1028 in v1.1. Both are the first sector of `BIN/TCACHE.OVL` in
`Disc.inventory()`. This search found no independent source for
the US word. A source-only reconstruction still needs evidence for
how the original build produced it.

## US terrain sorter at 0x800D3100

The owner approved a defined PS1 shift for the terrain fog only. This
1,704-byte MAIN routine counts once as **forced C**. It matches the
prototype `SortEMDs` in `egsdisp.c`; the inventory name `sub_800D3100`
is kept because `iEGSDisplaySort` declares it.

`srav_asm` covers exactly two `SF_SRAV` uses, at `0x800D3170` and
`0x800D32AC`. Each emits one `srav` of `4096 - fog` by the high half of
`gTerrainFog`. A zero high half makes the count -1. The PS1 uses only
the low five bits of the count, so it shifts by 31. The same shift in
C is undefined, so the source states the hardware instruction instead
of relying on compiler behavior. A port must mask the count with 31.

The other declarations are disclosed in the source. Register hints pin
near fog, the shift results, the raw flags and camera height, the view
offset and the fog limit to their retail registers. Empty constraints
keep the inputs, chain pointer, old count and transform, the widened
fog and the negated height live. Volatile reads repeat the camera
frame, sector flag and frame translation loads. The view offset is
spelled as `view * 20` in three steps. `gOtbl` is read through a typed
order-table alias. `__builtin_abs` sees a value bounded by a signed
16-bit basis, so it cannot overflow.

The audit pins the US row, target hash and both site addresses, and
requires the exact macro text and exactly two uses. With the US
executable present it checks that both retail words are `srav`. All
other rows keep their previous rules. Astra reconstructed the source;
no external donor was used. There is no new data, overlay or regional
credit.

## US object sorter at 0x800CDE88

The owner approved one more defined PS1 shift, for the object fog. This
3,868-byte MAIN routine counts once as **forced C**. It matches the
prototype `SortGs` in `egsdisp.c`; the inventory name `sub_800CDE88` is
kept because `iEGSDisplaySort` declares it. It sorts each camera's
animated objects: culling radius, flashlight cones, the GTE background
colour for infrared, terrain lighting, fog or an attachment's light,
the depth bias, then an HMD or GMD draw.

`srav_asm` covers one `SF_SRAV` at `0x800CDF20`. It shifts
`4096 - near fog` by the high half of `gTerrainFog` minus one. Both
Museum records in `DLF.RFF` store zero there, so the count is -1, which
the PS1 masks to 31 (far fog 5000 becomes 4999; the alternate 5625
becomes 5624). A port must mask the count with 31. The other
declarations (register hints, staging locals and typed aliases for the
retail globals and calls) are disclosed in the source. The layouts the
sorter reads are authored views in `include/sf/sort_gs.h`.
`D_80116518`, the order-table base it saves, gains an access view only.

The audit now pins each approved SRAV row by name, address, size,
target hash and site list, so neither sorter's permission carries over
to the other. Astra reconstructed the source; no external donor was
used. There is no new data, overlay or regional credit.