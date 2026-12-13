# Incremental PS1 matching build

This builds authored C into real MIPS-I code and links each routine at its
original retail address. It is a foundation for matching, not yet a bootable
whole-game relink. The Windows xport project and the host behavior build remain
separate targets.

## Prerequisites

Use Python 3.12+, Git, and x86-64 Linux. On this Windows PC the scripts use the
existing **Ubuntu-24.04** WSL distribution. Override its name with
`SF_WSL_DISTRO` if needed. Install the Linux distribution packages:

```sh
sudo apt-get update
sudo apt-get install cpp binutils-mipsel-linux-gnu
```

`tools/bootstrap_matching.py` downloads tools into ignored `local/toolchain/`:

- [old-gcc](https://github.com/decompals/old-gcc) release 0.17,
  `gcc-2.7.2-cdk` (Cygnus 2.7.2 / SN32.3.7.0004) by default, plus the pinned
  `gcc-2.7.2-psx` variant for CameraActivate, CameraDisplay,
  CameraActivateAndDisplay, GameCameraActivate, GameCameraSetModeDefault and
  GameSysJoystickSetMode and the address-named internal helpers sub_8001C780
  and sub_8001C838, plus CameraAccessMoveInfo and the movement dispatcher
  sub_80018A70, and FindSoundBlockByID/FindSoundBlockByNum.
- [maspsx](https://github.com/mkst/maspsx) at the pinned commit, modeling
  ASPSX 2.77 through GNU MIPS binutils.
- [objdiff CLI](https://github.com/encounter/objdiff) 3.8.3.

Download hashes and the maspsx commit are in `config/matching_toolchain.json`.
No Sony SDK, game images or executable inputs are downloaded or distributed.
Compiler choice is supported by the observed exact matches; it is not proof
of the precise toolchain used for every original module.

## Build and inspect

### Input-aware research batches

`tools/matching_reservations.py` provides a reusable research-only reservation
index. Authenticate complete inputs with `authenticate_input`; overlay identities
also require the exact bank and load context. Load a batch's pinned scalar
observations once with `ReservationIndex.refresh_legacy`, then query all candidate
ranges against that same snapshot. Unchanged evidence/observation/companion pins
reuse normalization; changed or unresolvable evidence revokes cached identity.
The low-level resolution functions accept already verified document bytes/pins;
callers remain responsible for a complete current ownership/hold inventory.

The index retains foreign observations without treating matching RAM addresses
as ownership in another executable or bank. Unknown identities remain blocking.
Typed code-pool declarations are not reconstructed C or failed emissions;
same-bank data/unclassified exclusions and actual native/C/MAX holds still block.
An observation wrapper must resolve its own exact pinned citation: its author's
input identity never leaks into a cited record. Primary/prototype sizes are kept
in their own image roles; extra emitted MAX extents cannot be laundered into a
scope citation.

Rank fresh, unowned candidates in batches, favoring already canonical
dependencies and simple complete native entries. Record a precise blocker and
move on when a candidate stalls. A batch or first-port budget is not a permanent
ban on ordinary evidence-led work on genuinely fresh candidates. Explicitly
closed/held candidates remain closed; this does not authorize type, flag,
profile, assembler, or other prohibited forcing. Reuse the existing compiler
cache during exploration, but retain fresh original-input, whole-ELF preservation,
ROM-free verification, report and exact-push CI gates before publication.

The first input-aware MAIN batch ranked 326 read gaps in 0.242 seconds after
2.927 seconds of pinned provenance work. Eight native attempts took 1.775 seconds
and yielded three native identities, not three C matches. The unchanged first
ordinary C for `EGSCameraGetFrame` (US `0x800CACC8`, prototype `0x800C54F4`, 24
bytes) and `EGSDisplaySetAmbientLight` (US `0x800CD7E8`, prototype `0x800C7F58`,
32 bytes) matched both originals. These contribute 56 unique US bytes, not
double credit for the prototype or byte-identical retail alias. No other region,
overlay, original data allocation, full camera-array layout, or runtime contract
is inferred.

Two local measurements of the same 32 real MAX-overlap queries against 108,948
frozen observations produced identical overlap sets: repeated scalar scans took
1.24--1.34 seconds, index construction plus first queries 0.97--1.53 seconds,
and reused-index queries 0.00020--0.00043 seconds. Cold construction was not
consistently faster; this is a reusable range-lookup measurement, not an
end-to-end reconstruction or published-bytes-per-hour speedup. Original-only
contracts covered 3,560 cases across both inputs in 0.541 seconds; final focused
native/guest/dispatcher/reference/inventory/lookup checks passed 84 cases.

The getter copies `gCameraArray` word zero to an aligned word output and returns
zero, including supported same-field/reference-field aliases. The setter writes
`(blue << 16) + (green << 8) + red` modulo 32 bits to the named `gAmbientLight`
word: full input words are not masked to channels and addition is not bitwise
OR. Its return is unspecified; a dispatcher zero is only the existing authored
void-dispatch convention. The camera's existing 160-byte prefix and field at
offset 156 retain their size/offset; only the newly observed first word is named.
The source grouping is authored, not an original source-file attribution.

Put the supplied retail PS-X executable at
`analysis/retail-1.0/extracted/SCUS_942.40`, or supply a different local path:

```sh
python tools/matching.py --exe path/to/SCUS_942.40
```

Both supplied retail executables have the required canonical SHA-256. Other
releases need separately researched addresses and fingerprints; the script
rejects an unrecognized input.

The pipeline extracts each reconstructed function's tracked C body verbatim,
preprocesses it with the shared partial-structure header and minimal C types,
and compiles with `-O2 -G8 -mips1 -mcpu=3000 -msoft-float`. Modern `cpp` avoids
the old preprocessor's filesystem limitations under WSL. Per-function linking
uses `SUBALIGN(4)` to preserve original starts that are not 16-byte aligned.
The linker must resolve all references; unresolved symbols fail the build.
Named reconstructed functions and explicitly identified external functions
receive their original addresses through validated linker bindings. The current
function retains its real `.text` symbol rather than becoming an absolute
symbol. No external implementation is counted as recovered merely because its
address has been identified. Each build-ledger row records its pinned compiler
and assembler flags. Validated globals receive address bindings as well; the
retail `_gp` value is checked against executable startup code.

Objects, assembly, linker scripts, linked functions and local target objects
are under `local/build/ps1/`. The generated, ignored root `objdiff.json` can be
opened in the objdiff GUI/VS Code extension. Automatic builds are disabled;
rerun the command after C edits, then refresh objdiff. The CLI is installed
locally and generates the report during every local build.

The 16-byte copy routines use aggregate assignments in the PS1 build.
The old compiler expands these after scheduling, reproducing the original
register choices and delay slots. Their host forms use explicit snapshots
to preserve defined behavior for partial overlap in the differential tests.
The PS1 forms are verified independently by exact linked-byte fingerprints.

The report covers **all** scoped main-core code, with separate target-only
symbols for the evidenced unmatched code spans. Current byte and span counts
are in the [README](../README.md); this is not a final whole-game function count.
Unmatched endpoints may contain padding or undiscovered entries. Explicitly
unidentified boundaries preserve code following a newly reconstructed function.
It must count 975,656 bytes. Symbol-sized reconstructed function bytes
are compared directly with target SHA-256 hashes. There is no instruction
masking, assembly fallback, `incbin`, or copied original code in tracked C.
Alignment padding outside a function symbol is excluded from its slot.

## First exact batch

The batch sections describe their checkpoints. The README and build ledger
record the current totals, including later matches of earlier reconstructions.

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| CameraGetDisplay | 0x80018430 | 44 |
| CameraSetDisplayRegion | 0x8001845C | 52 |
| CameraSetDisplayPriority | 0x80018490 | 44 |
| CameraSetLeadFrameOffset | 0x80018914 | 40 |
| CameraSetWatchFrameOffset | 0x8001893C | 40 |
| CameraSetParent | 0x80018964 | 48 |
| EGSFrameLinkParent | 0x800CBF10 | 52 |
| EGSAnimGetBox | 0x800D8E60 | 80 |
| EGSAnimGetFrame | 0x800D8EB0 | 32 |
| EGSAnimSetBox | 0x800D9008 | 76 |
| EGSTextureSetSpriteDimensions | 0x800DE2BC | 32 |
| EGSTextureSetSpriteTransparency | 0x800DE31C | 108 |
| **Total** | | **648** |

## Further exact reconstruction batch

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| GameCameraShakeModifyMagnitude | 0x800208A4 | 40 |
| PhysicsGobjBasicInit | 0x800223E0 | 56 |
| TargetClear | 0x800334F0 | 60 |
| TextComputeChecksum | 0x800865BC | 48 |
| PickupSetDataIDs | 0x8008C900 | 40 |
| **Added** | | **244** |

This brings the exact total to 892 bytes across seventeen routines. Text,
pickup and target adapters now populate their confirmed original relative
paths, using documented prefix inference for individual function ownership.
The physics initializer uses a common failure return and initialization label
to retain the original branch layout. Its pointer is reloaded after the first
store to preserve aliased-memory behavior. See `config/reconstruction_batch3.json`.

## Utility and display batch

Seven further exact routines add 352 bytes:

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| EGSMath_VectorNegate | 0x800D9E64 | 56 |
| EGSListFind | 0x800DE5A0 | 64 |
| EGSListCount | 0x800DE7DC | 32 |
| EGSMiscMemset | 0x800DE7FC | 40 |
| EGSFileGetFileSize | 0x800DF11C | 44 |
| EGSFileGetBufferSize | 0x800DF148 | 80 |
| EGSHogGetBlockCount | 0x800DFCD0 | 36 |
| **Added** | | **352** |

At this checkpoint the exact total was 1,244 bytes across 24 routines.
`CameraDisplay` was behavior-verified but nonmatching; the recursive activation
batch below later achieved its exact match. Two duplicate buffer-size drafts were
replaced by a single verified guest adapter. The explicit consolidation is
recorded in `config/reconstruction_batch4.json` and checked by the migration
integrity test.

The observed `EGSMiscMemset` ignores its second argument and fills complete
words with all ones, leaving trailing bytes untouched. File buffer sizing
tests preserve 32-bit rounding overflow and distinguish the sign of field
0x08; that field's original type and role remain unresolved. Vector negation
uses unsigned word arithmetic to preserve wraparound without signed C overflow.

## First call-based reconstruction

CameraActivateAndDisplay at `0x800183D4` adds **92 exact bytes**, for 1,336 total
across 25 exact routines. The PSX GCC 2.7.2 variant reproduces its original
saved-register allocation; the CDK variant produced different bytes from the
same authored C. This is a matching build choice, not proof of the complete
original toolchain history.

The caller masks activation results to a byte and calls CameraDisplay only
when that byte equals 1. Its original MIPS instructions execute with the real
display routine in the behavior checks. The then-unverified CameraActivate
callee was replaced by an explicit test-only stub on both sides, with identical
results and display-pointer mutations. The MIPS hook clobbers caller-saved
registers; checks verify restored saved registers and stack pointer, call
arguments, return values and object memory. Dedicated scratch-stack bytes are
excluded from host-object comparison because native C uses its own host stack.

The test helper is under `tools/host_compat/`; it is not part of the production
port, PS1 build or matched byte count. Original code is never replaced by a hook
when a loaded code region exists. Unsupported hooked load-delay cases fail.
The shared test session builds/loads the native library once, avoiding Windows
DLL replacement while it is in use. Details are in `config/reconstruction_batch5.json`.

These names come from the prototype map. Structure/type/variable names in our
C are reconstructed descriptions, not claimed original source identifiers.

## Global camera callers

Three game-camera routines add **220 exact bytes**, bringing the total to
1,556 bytes across 28 exact routines:

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| GameCameraActivate | 0x80020100 | 128 |
| GameCameraDisplay | 0x80020180 | 40 |
| GameCameraActivateAndDisplay | 0x800201A8 | 52 |

`gCamera` retains its prototype symbol name; its retail address is corroborated
by references in seven independent transferred function spans. The second
global, `sf_game_camera_control`, is an authored 92-byte partial view covering
an activation-object word and the observed mode field at offset 0x58. Its
original name, type, object boundaries and full layout remain unknown. Padding
names and field descriptions do not claim original source declarations.

These routines use the startup global pointer with assembler options
`-G8 --dont-force-G0`. This allows the assembler to emit the original GP-relative
reference for the four-byte `gCamera` external while the larger partial control
view uses absolute references. GameCameraActivate needs the pinned PSX compiler
variant; the other two use CDK. Address bindings and compiler selection alone
are not progress: each function's complete linked bytes must match its target.

GameCameraActivate returns the activation result as a full word. When enabling,
it records a supplied object or checks that a previously recorded object exists,
and requests the default mode when the observed mode field is -1.
GameCameraActivateAndDisplay always calls display after activation, even when
activation fails. This differs from the lower-level CameraActivateAndDisplay,
which masks the result to a byte and displays only when that byte equals 1.

Original caller and available callee instructions execute in the tests, with
sparse global memory and the prototype or retail startup GP. CameraActivate
and GameCameraSetModeDefault remain explicit unverified test stubs. Cases cover
pointer replacement by callees, cached-object state, mode changes, byte arguments,
full-word results and unconditional display calls. Native C, guest adapters and
dispatch are compared across all three supplied builds. The cumulative suite
contains 20,736 original-code behavior comparisons and 295 passing tests.
See `config/reconstruction_batch6.json` for evidence and limitations.

## Recursive activation and exact display

CameraActivate at `0x800182C0` adds **200 exact bytes**. CameraDisplay at
`0x80018388`, previously nonmatching, now matches its **76 bytes** exactly after
expressing the null/failure block before the flag update and selecting the
pinned PSX compiler. The same compiler matches CameraActivate's saved-register
allocation and byte-sized local success flag. These are authored C types and
control flow supported by byte matching, not recovered original declarations.

All 30 reconstructed routines now match, totaling **1,832 bytes (0.1878%)** of
the scoped main core. No new original function entry was needed: the provisional
inventory remains 1,956 spans. The report has 49 build groups, not 49 original
translation units or remaining tasks.

The prototype map supplies `gCameraList`; its prototype and retail addresses
were reviewed in corresponding activation instructions. Our view is two stored
32-bit camera pointers. Activation mode 1 first recursively removes one matching
entry, then inserts into the first free slot. Other low-byte modes remove the
first matching entry. Null cameras fail; a full list can reject activation.
Existing duplicate entries are not all removed in one call.

The default host library now uses the recovered activation implementation.
Original instructions execute the full activation/display call chains on the
MIPS side, including recursion and global list state. Only the unverified
GameCameraSetModeDefault dependency remains stubbed in these checks. A separate
caller-contract library deliberately replaces activation on both sides to
retain arbitrary ABI result and side-effect coverage; it cannot substitute for
the real-callee comparisons or contribute matched progress.

There are 9,216 additional real-callee behavior comparisons across four entry
routines, three supplied builds and native/guest/dispatch paths. The cumulative
suite has 29,952 behavior comparisons and 336 passing tests. It checks both list
slots, global/control state, return values, object memory, saved registers, GP
and stack preservation. See `config/reconstruction_batch7.json`.

## Requested-mode selection and default mode

Two routines add **332 exact bytes**:

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| sub_8001C780 (original name unavailable) | 0x8001C780 | 184 |
| GameCameraSetModeDefault | 0x8001C9F0 | 148 |

All 32 reconstructed routines now match, totaling **2,164 bytes (0.2218%)** of
the main core. The report still has 1,956 provisional spans, now grouped into
53 build units. Both additions use the pinned PSX compiler.

The internal selector sets or clears the requested mode's bit, then searches
the request mask from the highest supported position downward. It writes a
context word through the output pointer only when the requesting mode has
sufficient priority. The third argument is unused. Original names and types
for this helper and its fields remain unavailable; its identifier is an address.
Guest identifiers for it and the two remaining dependencies use the `sf_`
prefix to distinguish them from native test/PS1 entry points. Prefixing those
unverified dependencies does not claim their implementations as recovered.

The prototype starts that search at **20**, while retail starts at **12**.
No mode enumeration or meaning for the additional prototype bits is asserted.
`SF_PROTOTYPE_19981111` selects the older limit in a separate behavior-test
library; the published PS1 matching version remains retail. Local probes also
link both reconstructed routines to the prototype addresses and match their
original bytes exactly. The host shift form explicitly masks variable counts
to preserve R3000 behavior for arbitrary word inputs; exact PS1 builds retain
the original shift expression and are verified by complete machine-code hashes.

The authored control view now extends through offset 0x78: a request mask at
0x64 and a pointer to context words at 0x78. Its size of 124 bytes is the extent
of this partial view, not an asserted original object boundary or declaration.
Default-mode code conditionally stores the supplied object before the apply
call, always calls the finish helper, ignores both dependency results and returns
1. Only those two still-unverified internal dependencies are stubbed in the new
full call-chain comparisons. Their hooks record call order and observed state,
and provide identical configured returns and global mutations on both sides.

The normal host library contains all recovered routines. Separate contract
variants replace activation/default mode or default mode alone; a prototype
variant changes the priority limit. Guest output locals use the existing
guest-address API with a minimal host-only pointer-token implementation in the
test helper. This avoids truncating host stack addresses; it does not replace
or certify the Windows port's full memory runtime.

The 9,216 added original-code comparisons cover four entry routines across all
three builds and native/guest/dispatch paths. Cases include aliased outputs,
unchanged outputs on failure, unused invalid pointers, wrapped shift counts,
signed mode comparisons, competing priorities and dependency side effects.
The cumulative suite has **39,168 behavior comparisons and 386 passing tests**.
Independent authored fixtures check SLLV, NOR and signed SLT; a ROM-free test
preserves the prototype/retail priority-limit difference. See
`config/reconstruction_batch8.json`.

## Joystick layouts and full mode call chains

Five routines add **452 exact bytes**:

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| GameSysJoystickSetMode | 0x8003545C | 124 |
| sub_8001C838 (original name unavailable) | 0x8001C838 | 280 |
| GameSysJoystickGetMode | 0x800354D8 | 16 |
| GameCameraGetMode | 0x8001C950 | 16 |
| GameCameraGetAction | 0x8001C9A0 | 16 |

All 37 reconstructions match, totaling **2,616 bytes (0.2681%)** of the main
core. Local prototype probes match these five routines as well. The two larger
functions use PSX GCC; the getters use the default CDK variant.

Paired calls in the reviewed camera helper identify the retail joystick setter
with the prototype's `GameSysJoystickSetMode` symbol. The preserved table name is
`mJoyBtnInfo`. Its record stride changes from 28 bytes in the prototype to 24 in
retail, and the preserved word moves from offset 0x14 to 0x10. Sixteen records
form a configuration. The setter returns the old mode, stores the new mode and
configuration pointer, and copies only that word from each old record into its
new counterpart. Its original field name and meaning remain unknown.

The binding table is an actual array symbol in PS1 builds. Host tests bind the
same typed view to authored low-address memory so stored pointers remain 32-bit.
Tests supply eight configurations; neither that fixture size nor the one-stride
global binding metadata is asserted as the original complete array declaration.
The joystick-control view covers two observed words and the opaque word between
them. Its original global name and object boundaries remain unknown.

The camera helper updates a joystick-priority mask, scans it from index 20 in
the prototype or 12 in retail, and selects the corresponding joystick mode. If
no scanned bit remains it requests mode 5. A missing disabled bit returns zero
without a call. It reloads the mode-table entry after calling the setter, then
stores that reloaded value in the camera control view. Aliasing cases make the
real setter overwrite this entry and verify that the reload is preserved.

The camera control view now extends through offset 0x80. Prototype getter
references corroborate `mode_58` and `action_60` and disambiguate their retail
getter identities; the joystick getter reads the same word as the verified
setter. These four newly transferred function names are original map names.
The internal helper retains an address-based name, and original source-file
ownership remains unresolved. Guest joystick code stays in the descriptive
`src/xport/recovered/joystick.c` module, included in the Windows project.

The 16-byte joystick getter leaves 20 subsequent bytes unidentified. A third
explicit unknown boundary preserves those bytes rather than inflating the
getter, giving **1,957 provisional spans and 60 build groups**. Zero-argument
getters legitimately accept a null argument array; missing-argument rejection
remains checked for routines requiring arguments.

There are **18,432 additional original-code comparisons**, including full mode
call chains with only the unverified camera apply routine stubbed. They cover
all 64 old/new configuration pairs, versioned record layouts, unchanged record
bytes, full tables, aliased reloads, getters, global/control state and ABI
preservation across all three builds and native/guest/dispatch paths. Separate
finish-contract variants preserve earlier isolated caller tests. The cumulative
suite has **57,600 behavior comparisons and 459 passing tests**, including a
ROM-free preservation check for both record layouts. See
`config/reconstruction_batch9.json`.

## Movement commands, generated tables and stack arguments

Four routines add **612 exact code bytes**:

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| CameraAccessMoveInfo | 0x80018994 | 104 |
| sub_80018A70 (command dispatcher) | 0x80018A70 | 348 |
| sub_80018BCC (read-only wrapper) | 0x80018BCC | 64 |
| sub_80018C0C (read/write wrapper) | 0x80018C0C | 96 |

The latter three original names remain unavailable. These are descriptive
roles and address-based identifiers. The first two match with the PSX compiler;
the wrappers match with the default CDK compiler. Local probes also match all
four prototype routines. The total is **3,228 main-core bytes (0.3309%) across
41 exact routines**. The inventory remains 1,957 provisional spans, grouped
into 65 build units.

The dispatcher is authored as a C switch. Its compiler-generated 32-byte jump
table must occupy the reviewed original data slot and match an independent
target hash, as must its code. Retail uses `0x80010178`; prototype uses
`0x8001019C`. No original table bytes are supplied to the assembler or linker.
An undeclared generated table fails the build, and matching text with different
generated data cannot be published as an exact function. CI recreates and checks
that data from C without game inputs. These 32 data bytes are outside the code
denominator and add no ByteMatch code progress.

The camera view now covers nine observed 324-byte movement-channel slots from
offset 0x1B0 and a 48-byte command scratch view at 0xD14. These are authored
partial layouts with offset assertions, not recovered original declarations or
complete object boundaries. The host address calculation preserves 32-bit wrap
and the original computed-channel null check. Only an active byte equal to 1
enters command processing. The dispatcher routes eight selectors to the observed
value/auxiliary fields. Command 1 on selector 0 clears six state words after
the callee returns, preserving the other words, even if that callee returns zero.

Both wrappers take five arguments. The first four use O32 registers; the fifth
is the caller stack word at `sp+0x10`. Two competing upstream read/write drafts
with five and nine parameters are replaced by one verified five-argument body.
The read-only abort boundary/link stub is replaced by real C. Dispatch rejects
four-argument calls to either five-argument wrapper. The interpreter now sets up
stack arguments and can inspect them in explicitly declared callee hooks;
independent authored fixtures check fifth-argument reads and delay-slot stores.

The tests execute original caller, dispatcher and wrapper instructions with
their local original jump tables. Three leaf handlers remain explicit stubs
with matching configured returns and mutations on both sides. The added 9,216
comparisons cover all selectors, invalid commands/selectors, active-byte modes,
computed-null channel addresses, aliased scratch/state, post-call clearing,
return-byte truncation, five-argument forwarding and saved-register/stack state.
There are **66,816 cumulative original-code comparisons and 502 passing tests**.
See `config/reconstruction_batch10.json`.

The larger camera apply routine remains unreconstructed. Its original code
reads some unwritten stack words. Tracing the downstream component handling is
necessary before replacing the draft's aborting guessed-input helpers; this
batch does not claim to resolve those inputs or the remaining leaf handlers.

## Movement read/write leaves (batch 11)

Two additional internal routines now match exactly: `sub_80018CFC` (108 bytes)
and `sub_80018D68` (272 bytes). This brings coverage to **43 routines and
3,608 / 975,656 bytes (0.3698%)**. Their names, fields and locals are authored
descriptions; original internal names and source-file ownership remain unknown.

There are 55,296 new original-code comparisons across native C, guest adapters
and address dispatch, bringing the cumulative total to 122,112. Overlapping
buffers exercise changes to component masks and enabled flags during writes.
An independent sequential model also checks every original data access. The
reader snapshots all four words for vector formats; the writer preserves W
and reloads controls after stores. These leaf findings do not justify dropping
unwritten XYZ in deeper transformation paths.

The earlier dispatcher tests explicitly use a separate contract build with
read/write stubs. Normal builds use the reconstructed leaves. See
`config/reconstruction_batch11.json` for the evidence boundary.

## Movement handlers, clamp and add wrappers (batch 12)

Nine more internal functions match exactly, adding 936 bytes for **52 routines
and 4,544 / 975,656 main-core bytes (0.4657%)**. The scalar setter preserves
signed clamping, inverted-bound behavior and exact enabled-byte tests. Add
wrappers preserve 32-bit wrap and sequential reads; state copies preserve W
and re-read masks when aliased stores can change them. Original internal names,
local names and translation-unit ownership remain unknown.

The added 166,140 original-code comparisons exercise native C, guest adapters
and address dispatch. Reconstructed children run their real original bytes;
only three larger setters remain explicit ABI/mutation hooks. Cumulative
comparisons total 288,252. The earlier dispatcher contract suite now explicitly
replaces all three of its dependencies in a separate host build.

Targeted partial overlaps additionally make component masks alias destination
words and make state stores overwrite enabled flags. Linux GCC exposed host
reordering in two addition wrappers and five older animation, frame, physics
and negate reconstructions. Host-only volatile accesses now preserve the
original grouping, pointer reloads and sequential stores. The PS1 expressions
remain separately verified against original bytes.

The newly exposed alternate angular setter at `0x800193EC` remains an explicit
unverified production boundary and is excluded from matching. Its reviewed
entry brings the provisional inventory to 1,958 spans, including 1,906 unmatched
spans. This is a research inventory rather than a final game function census.
See `config/reconstruction_batch12.json` for per-function evidence and limits.

## Lead/watch frame setters and resets (batch 13)

Four frame routines add 456 exact bytes, bringing main-core coverage to
**56 routines and 5,000 / 975,656 bytes (0.5125%)**. The prototype confirms
`CameraSetLeadFrame` and `CameraSetWatchFrame`; internal reset names and
original file ownership remain unknown. Header fields are authored views with
checked offsets, preserving the existing camera channel and scratch layout.

Setters store their frame before reading an optional offset, snapshot four
words, run the reset and clear twelve XYZ state words while retaining padding.
Reset callers reload the frame after position updates before obtaining its
orientation. Prototype resets use the direct four-argument SDK transform;
retail uses a separate three-argument wrapper. Their spans are 96 versus 92
bytes. No prototype counterpart for that wrapper is inferred.

The shared native, guest32 and address-dispatch paths pass 18,432 new original
instruction comparisons, bringing the cumulative total to 306,684. Setters
execute actual original reset instructions. Each image uses three explicit
dependency hooks; their adversarial four-word writes and state mutations
validate caller behavior without claiming SDK math. High host temporary
addresses are resolved through the existing guest-pointer API and checked for
identity across calls. See `config/reconstruction_batch13.json` for limits.

## Position-state update and fixed-point helper (batch 14)

Two more routines add 400 exact bytes, bringing coverage to **58 routines and
5,400 / 975,656 main-core bytes (0.5535%)**. The unnamed 344-byte update computes
fixed-point velocity and acceleration while preserving snapshots and derivative
padding. Its flag tests the low byte for zero, rather than equality to one.
The 56-byte `EGSMath_VectorINTtoFIX` shifts XYZ sequentially with 32-bit wrap,
retaining partial-overlap propagation. Original local/type names are unknown.

The new position/helper tests add 55,296 original-code comparisons without
callee hooks. Another 18,432 comparisons execute real setter/reset/position/
fixed-point chains, bringing cumulative comparisons to 380,412. Native update C is
void for exact compilation; its guest adapter preserves original incidental v0
bits for existing callers. Earlier frame caller tests now explicitly use the
isolated frame_copy_contract profile as well as the real default chains; only
transform and orientation math stay hooked in those real-chain cases.
See `config/reconstruction_batch14.json`.

Separate retail assertion evidence confirms original path `s/intrface.c`. An
uncompiled placeholder extends the known relative-path lower bound to 35, with
two directly supported function attributions in `config/source_layout.json`.
Those drafts remain unverified and add no matching code. Camera file ownership
remains unknown; a preceding `s/level.c` reference does not establish it.

## Frame, movement, math and interface integration (batch 15)

Nineteen more routines add 4,580 exact bytes, bringing the scoped total to
**77 routines / 9,980 bytes (1.0229%)**. The batch includes four frame SDK
functions, three movement setters, three scalar helpers, three angle/vector
wrappers, three cut/behind requests, two interface callers and the retail
transform wrapper. Eighteen new prototype counterparts also compile exactly
with the final shared header. No same-wrapper prototype entry is established
for the three-argument retail transform.

The UI implementations now occupy directly evidenced original path
`src/xport/s/intrface.c`. `iSetupDirectionSprites` retains its directly named
prototype identity as an explicitly inferred retail transfer, supported by
the independently matched counterpart, behavior and retail assertion. No direct
prototype main-text caller was located. The first UI routine remains unnamed.
Types, fields and local names remain authored descriptions.

Frame orientation executes real recovered rotation-matrix code. Scalar
normalization executes the real recovered modulus helper, including its
adjust-before-remainder behavior and explicit BREAK6 overflow case. Modulus
requires the reviewed `--expand-div` assembler setting; the retail transform
uses `-mmips-as` and independently checked compiler-generated up-vector data.
Both retail UI callers require their own checked filename-data slot at the
same original address. Their prototype variants emit no filename data.

The new suites add 381,954 original-code comparisons, bringing the cumulative
total to 762,366. Repeated platforms/reruns are not counted again, and 405
unmapped or unaligned setter cases are excluded before native execution.

The shared frame view stays 36 bytes; its separate node view extends to 48.
Unwritten matrix/vector padding is preserved. Separate frame, orientation,
setter-math and modulus caller profiles retain earlier adversarial contracts.
Only the scalar trap profiles install armed host exception interception;
normal host profiles fail fast on unexpected arithmetic traps. Windows uses
the installed MSVC runtime import library for those tests, with an authored
single-symbol `RaiseException` import definition. No game/compiler binaries
or generated libraries are tracked.

Matching bytes and conditional caller behavior do not establish GTE numerics,
rendering, allocator or still-hooked math algorithms. Native UI pointer globals
have host width; full guest-slot alias tests run on the guest/dispatch paths.
See `config/reconstruction_batch15.json` for evidence scope and comparison
counts. Original instruction execution now includes independently tested signed
halfword loads, shifts, signed branches, DIV/HI/LO and explicit software BREAKs;
unsupported CPU/GTE behavior still fails closed.

## Verify without game inputs

For editing iterations, see the [matching workflow](MATCHING_WORKFLOW.md),
[one-function compiler probes](MATCHING_PROBES.md) and
[agent handoff format](MATCHING_HANDOFF.md). Normal builds reuse validated local
compilation artifacts; the verification command below always compiles afresh.

```sh
python tools/matching.py --verify
```

This recompiles the PS1 functions and verifies the committed build ledger,
source digest, original slot fingerprints, report coverage and matching totals.
It does not read any executable or original object. GitHub Actions uses this
route before producing the [ByteMatch artifact](BYTEMATCH.md).

New routines need reviewed original spans and target fingerprints in
`config/ps1_matching.json`, authored C under `src/recovered/`, and local report
regeneration. Additional external references and globals need independently
reviewed bindings in the linker configuration.

After new entry research, regenerate the provisional inventory before the
matching report:

```sh
python tools/inventory_functions.py
python tools/matching.py
```

This uses canonical local retail inputs, the upstream function markers/link
stubs, and accepted exact/relocation candidates in the local comparison CSV.
Prototype candidates are evidence for provisional entries, not newly proven C
matches. Alias addresses are deduplicated; overlays, comments, unaligned entries
and conflicting/unresolved candidate rows do not become core entries.

## Sprite and list integration (batch 16)

Six more routines add 972 exact bytes: SpriteGet, SpriteGetTemporary,
SpriteCreateMulti, SpriteSetMultiXY, SpriteShowMulti and EGSListAdd. The scoped
total is **83 routines / 10,952 bytes (1.1225%)**. All six also compile to the
complete prototype counterparts with the shared header; ListAdd's prototype
filename data is checked independently. The report contains 1,961 provisional
code spans and 121 build groups. Those groups are not original source-file or
task counts. See `config/reconstruction_batch16.json`.

Prototype multi-sprites use an 8-byte list view; retail uses a 12-byte counted
array. The implementations preserve observed callback reloads, aliases and
zero-count BREAK7 prefixes. Their selected void APIs use dispatch0. The temporary
allocator retains the original strict search boundary and permissive final
boundary; malformed maps can overwrite boundary entries or fail to terminate.
Bounded malformed-state interpreter checks do not certify native termination.

ListAdd preserves the 16-bit counter, post-store head reload and writes through
raw zero links into physical PS1 RAM. Only this routine's verified RAM accesses
are normalized for host/guest views; zero sentinels remain raw words. The
prototype directly identifies `s/egsmisc.c:71`; its verified retail counterpart
is placed there by inference. Sprite ownership and neighboring routine ownership
remain unresolved. Local, member and partial type names are authored.

The pinned maspsx omitted external-symbol size declarations from its GP decision
metadata, which could drop a required load-delay NOP. The shared
`tools/maspsx_adapter.py` supplies that metadata while importing the pinned
checkout unchanged. It performs no target-specific instruction rewriting.
The adapter applies only when GP addressing is enabled and GNU G0 is not forced;
unsupported eligible operand spellings and ambiguous declarations fail closed.
Both regular builds and compiler probes use it, and their fingerprints include
its source. CI runs 24 independent compiler/assembler regressions after tool
bootstrap, including actual stale-load failures, signed relocations and unchanged
G0/large/unknown-size/older-version controls. ListAdd is exact at 100/156 bytes;
the stock wrapper's 96/152-byte outputs are retained only as local failed proofs.

The batch adds 59,952 original-versus-C comparisons, including 48 multi-sprite
exception prefixes, for 822,318 cumulative comparisons. Repeated hosts/reruns,
standalone ISA tests and original/model-only malformed cases are excluded.
The helpers' isolated dependency contracts do not imply that every UI or sprite
caller now executes a fully reconstructed call chain.

## List, vector and temporary-sprite integration (batch 17)

Twelve more routines add 1,240 exact bytes, bringing the scoped total to
**95 routines / 12,192 bytes (1.2496%)**. All twelve also reproduce their complete
prototype counterparts with the final shared header. The report retains 1,961
provisional code spans, including 1,866 unmatched spans, in 134 build groups.
These groups do not count original files or remaining tasks. See
`config/reconstruction_batch17.json`.

The batch adds AddToEnd/Flush, all six selected integer/fixed vector-component
wrappers, BulletTextureGet, SpriteFootFxTextureGet and temporary-sprite Init/
Dispose. AddToEnd's prototype assertion directly identifies `s/egsmisc.c:91`;
its retail placement is a counterpart transfer. Flush, math and sprite file
ownership remain unknown. Local names, partial types and descriptive modules
remain authored.

The list implementations preserve raw zero-sentinel tests, observed physical-RAM
writes, captured-next traversal and post-counter head reloads. Flush's Remove
call remains an explicit unverified contract; its numeric consumers elsewhere
are unchanged. Bounded cyclic-list checks certify original/model prefixes only.

Integer vector wrappers preserve the low32 bits of signed MULT products and
wrapped sums. Fixed wrappers reload the second component after multiplication.
Both forms write one output word and return0, including zero vectors. Earlier
angle tests retain their separate arbitrary-output magnitude profile. A unified
numeric contract provider avoids duplicate SDK definitions.

Temporary-sprite initialization resets42 interleaved link/map entries. Disposal
also reads the word immediately beyond a released run. A run ending at logical
capacity42 therefore reads unknown external word42. The matching declaration
and code binding remain42 words/168 bytes; only the host backing view grows to
43 words/172 bytes. This neither establishes the original array extent nor
guesses a sentinel. Malformed headers can go farther; those out-of-view states
are checked only with bounded original/model execution.

Two additional portable candidates, FIXMul and SquareRoot12, have scoped
scalar-return, trapping-overflow and data-read comparisons. **They remain
nonmatching and add zero exact bytes.** Their host-only guest implementations
live outside `src/xport` and are selected through
`config/behavior_recovered_functions.json`. Production retains the existing
FIXMul and raw SquareRoot12 GTE routes through explicit typed adapters. Persistent
GTE/backend state, hardware timing and real exception service are not certified
by the software candidates. Original negative lookup data remains local and
hash checked; no payload or guessed replacement is embedded.

The typed numeric exception catcher is compiled only in `numeric_traps` builds;
normal builds use an independent fail-fast boundary and cacheable trace support.
The existing scalar/BREAK6 catcher remains separate. Actual root default/vector
profiles reused unchanged libraries on both hosts with compilation and linking
hard-rejected during the warm checks. Shared ISA tests cover signed MULT,
trapping SUB/ADDI, variable shifts and the narrow LZCS/LZCR functional subset;
unsupported GTE operations still fail closed.

The batch adds 236,943 original-versus-C comparisons, for 1,059,261 cumulative
comparisons. The added total includes scoped nonmatching numeric candidates and
host call chains; it excludes 18,432 retained angle regressions, repeated hosts/
reruns, independent arithmetic/ISA cases and original/model-only malformed
states. It is a verification ledger, not a matching-progress measure.

## Sprite coordinates, list removal and scoped Root0 recovery (batch 18)

Four routines add 360 exact bytes: EGSTextureGetSpriteXY (64),
SpriteDestroyMulti (8), SpriteHideMulti (124) and EGSListRemove (164).
The scoped total is **99 routines / 12,552 bytes (1.2865%)**. All four also
reproduce their complete prototype counterparts with the final shared header.
The report contains 1,962 provisional spans, of which 1,863 remain unmatched,
in 135 build groups. See `config/reconstruction_batch18.json`.

GetSpriteXY returns 22 for a raw null sprite without accessing memory or
initializing the output. Its sequential X/Y stores preserve input/output and
origin aliases. A separate host profile checks the real MultiCreate/GetSpriteXY
chain for readable nonnull sprites and positive counts. The earlier arbitrary
output contract remains separate; no coordinates are invented for unwritten
original stack values. GetSpriteXY retains the existing `s/egstex.c` prefix
inference. No new direct original-file attribution is claimed.

DestroyMulti is an eight-byte count reset in retail, but repeatedly removes
list nodes in the prototype. HideMulti preserves the versions' different list
and array traversal and callback reloads. DeleteSprite remains an explicit
dependency contract. The matching origin view stays four bytes; authored
128-byte host backing permits scoped alias tests without establishing the
original global's full extent or neighboring contents.

ListRemove preserves raw zero tests, pointer guards, previous-field reloads,
captured free head/count, physical RAM writes and the final 16-bit counter store.
The canonical API is void with dispatch returning 0. Existing result-valued draft consumers
use a compatibility adapter rather than receiving a fabricated universal
return. One CheckStreamRequests mismatch callsite has independently verified
incoming v0=-1, including an execution of the whole original caller and callee
under explicit CD contracts. Generic null-node legacy users retain the existing
unbound ambient-result boundary. The compatibility adapter's extra counter read
is scoped to normal mapped RAM, without MMIO or concurrency equivalence claims.

The local audit found 25 retail and 26 prototype direct JAL callers. None locally
reads outgoing v0 before an overwrite, later call or return; return propagation
does not prove a whole-program void signature. Indirect/dynamic and compressed
or unloaded references remain unresolved. The authored first-use analyzer has
independent synthetic cases for load delays, merge loads, exception boundaries
and unsupported link branches, and fails closed outside its reviewed subset.

SquareRoot0 adds a third portable numerical candidate and **zero exact bytes**.
Its opt-in software and GTE-API contract test profiles preserve the default SDK
boundary and production callbacks. Tests cover signed normalization, the external
halfword view, a wrapped left shift before the final logical shift, and real
integer-vector callers in all three planes. The optional guest GTE contract
consumes the value returned by read31. Real backend behavior, persistent state
and hardware timing remain unverified. Original lookup payloads stay local.

This batch adds 164,928 original-versus-C comparisons, for 1,224,189 cumulative
comparisons. Root0 contributes 121,920 unique cases from 146,304 raw cases after
excluding 24,384 repeated native routes across its two profiles. Repeated hosts
and reruns, retained tests, independent ISA/auditor cases and original/model-only
checks are excluded. These counts describe verification, not matching progress.

## Frame axes, movement and stream callers (batch 19)

Twelve routines add 932 exact bytes, bringing the main-core total to
**111 routines / 13,484 bytes (1.3820%)**. Each also reproduces its complete
prototype counterpart. See `config/reconstruction_batch19.json`.

| Routine | Retail address | Exact bytes |
| --- | --- | ---: |
| EGSFrameGetLocalX | 0x800DCACC | 80 |
| EGSFrameGetLocalY | 0x800DCB1C | 80 |
| EGSFrameGetLocalZ | 0x800DCB6C | 80 |
| FlushStreamReqList | 0x800828A4 | 84 |
| FlushAllStreamRequests | 0x800828F8 | 84 |
| FlushStreamRequests | 0x80082ED4 | 260 |
| EGSFrameSetPositionLocal | 0x800DC978 | 36 |
| EGSFrameMove | 0x800DC9D8 | 148 |
| EGSFrameMoveLocal | 0x800DCA6C | 36 |
| EGSDisplayGetDefaultCamera | 0x800CB544 | 16 |
| EGSAnimSetReferenceAnim | 0x800CB554 | 16 |
| EGSDisplayRegisterScrimModel | 0x800CB564 | 12 |

The report has 1,964 provisional spans, including 1,853 unmatched spans, in
152 build groups. DefaultCamera and RegisterScrimModel provide two newly
evidenced starts. No original source-file ownership is established for this
batch. MAP names, paired callers, helper relationships and the ordered tiny
function cluster support the identities; tiny fingerprints alone are ambiguous.

Axis getters call the real rotation routine, then sign-extend three column
halfwords into sequential XYZ stores. They return 0 and leave output+12 alone.
Their direct adversarial rotation-contract tests remain a separate profile.
Move always consumes and adds all three delta words after GetPosition, even on
a getter error; only getter success invokes SetPosition. The local wrappers pass
the frame itself as relative. Wrapped additions, callback reloads and forwarded
results are preserved. The native stored-relative ABI retains its verified
32-bit frame-address domain.

Separate chain tests execute original and recovered Move/MoveLocal with the real
GetPosition and SetPosition bodies. Only MatrixInvert, ApplyMatrixLV and
TransformPoint remain explicit contracts. Their configured external mutation
probe is distinct from Move's high native local output; event relationships
check the actual local data flow without inventing ambient stack values.

Stream routines reuse canonical guest RAM and the recovered ListRemove rather
than allocating another native global owner. An isolated profile replaces only
the stream dependency adapters for mutation testing. Captured request/next
pointers, queue selection after callbacks and post-call status writes remain
observable. CdControlF retains the existing byte command boundary and remains
an unverified driver dependency. Prototype AckVram identifies its protected
callback word; the corresponding retail word stays opaque. Located callers
support selected void APIs, without asserting that incidental original v0 is 0.

The named camera global exposes an authored 160-byte prefix with its reference
word at +0x9C. This does not establish a camera array extent or the original full
type, and does not substitute the app-level SfCamera view. Native test backing
and production guest memory stay explicit. Full opaque setter words are retained;
the getter preserves full native pointer identity in host tests.

The batch adds 132,666 original-versus-C comparisons, for 1,356,855 cumulative
comparisons. This includes real rotation/position/ListRemove chains and six
true 64-bit head-window cases. It excludes 4,608 C-only reference sequences,
original-only stack-alias/read observations, repeated hosts and reruns. Lower
SDK contracts, driver internals, GTE backend behavior and hardware timing remain
outside these proofs.

## Archive, texture creation, collision flags and particles (batch 20)

Eleven routines add 1,072 exact bytes, bringing the main-core total to
**122 routines / 14,556 bytes (1.4919%)**. All eleven also reproduce the complete
prototype functions. The report has 1,964 provisional spans, 1,842 unmatched
spans and 167 build groups. See `config/reconstruction_batch20.json`.

Collision add/remove manipulate two flag bits through an owner pointer; their
names do not imply linked-list operations. Low-byte flag arguments, the fifth
argument captured before stores, and pointer reloads preserve aliased inputs.

Hog lookups preserve signed counts/indices, packed NUL names, wrapped offsets
and reloads after the comparison callback. An authored eight-byte frame area
in the PS1-only source reproduces the observed stack allocation. Its original
declaration and purpose remain unknown. Tests compare original, exact and clean
compiler variants, including complete stack memory and a hypothetical callee
observer. This does not establish BIOS behavior or an original local name.
Prepare the ignored evidence explicitly after source/header changes:

```sh
python tests/prepare_hog_frame.py
python -m pytest -q tests/test_hog_frame.py
```

Preparation requires local original executables and the pinned matching tools.
Ordinary tests skip when these inputs/proofs are absent; stale supplied evidence
fails validation. Generated original objects and diagnostic variants stay local.

Texture creation now composes with the real recovered Hog lookup by default.
Only its dedicated adapter can be intercepted by the isolated contract profile;
canonical archive lookups remain real. The FootFx pair reloads its second name
after the first call and returns the second result. Existing descriptor ownership
is retained with an 88-byte minimum host backing, without claiming the original
array extent. BIOS comparison and TIM decoding remain explicit dependencies.

Particle initializers preserve sequential accesses, arithmetic shifts, wrapped
negation, late fourth-component loading and full mode words. Native APIs select
void initializers; guest dispatch preserves legacy raw results. Two direction
routines use the narrowly allowed `-fno-schedule-insns` compiler option, leaving
the later scheduling pass enabled. This reproduces the target, without proving
the original build flags. Native sparse state backing is test-only.

No new original filename ownership is established. Existing path placements
remain labeled as prefix inference; local names and bounded structure views are
authored. This batch adds 100,854 original-versus-C comparisons, bringing the
cumulative count to 1,457,709. Repeated hosts/reruns, 2,304 duplicated guarded Hog
cases, C-only checks and original/model-only controls are excluded.

## NPC state, scalar SDK calls and display timing (batch 21)

Fifteen routines add 508 exact bytes: **137 routines / 15,064 main-core bytes
(1.5440%)**. All fifteen also reproduce complete prototype counterparts. A
sixteenth, SetVideoMode, is behavior-verified but remains nonmatching and adds
zero exact bytes. See `config/reconstruction_batch21.json`.

The inventory now contains 1,967 provisional spans: 1,450 source entries, 508
prototype-transfer candidates and nine explicitly unidentified boundaries. There
are 1,830 unmatched spans and 191 report build groups. New boundaries preserve
remaining code/padding after the actual function sizes. Neither spans nor build
groups are a final whole-game function/source-file census. Overlays/data stay
outside the 975,656-byte denominator; original-path knowledge remains 35 paths.

NPC helpers preserve 16-byte record indexing, flag/count alias order, signed
disable predicates and wrapped halfword/word increments. Five callback setters
exchange full opaque tokens; InitData reaches their real implementations. Its
numeric interface preserves an observed result without asserting an original C
return declaration. Static analysis found no supported original InitData caller;
indirect and overlay callers remain unresolved.

Five original data names are directly confirmed in the prototype MAP:
generatorInfo, npcNumGenerators, gNextTickAllowMsgLongText, gPointSourceCount
and gPointSourceArray. Retail transfer is corroborated by complete routines and
block/data relationships. The two face-animation views address array offsets
0x08 and0x28; they are not separately named globals. Authored linker-view labels
are retained, with their original-name mapping in the batch metadata.
npcNumGenerators is a halfword inside an authored aligned linker view; no
preceding-byte contents or complete allocation/type are inferred. The enabled
counter's name remains authored. Local names and descriptive file layouts are
also authored; existing npc.c ownership remains prefix inference.

The MIDI API performs two ordered halfword stores and stays void. Original
ambient v0 is not asserted zero; dispatch0 is a separate adapter convention.
The video getter reads a full word. Setter/getter wrappers perform exactly their
signed-low16 conversions, with real canonical shared state and callees.

| Video routine | Exact bytes | Observed behavior |
| --- | ---: | --- |
| GetVideoMode | 16 | Return full state word |
| EGSDeviceSetVideoType | 36 | Sign-extend low16 input, forward full old state |
| EGSDeviceGetVideoType | 36 | Sign-extend low16 of getter result |
| SetVideoMode | 0 | Return old full word, store new full word |

SetVideoMode's clean CDK body is 16 bytes versus the original 20, with different
AT/V1 results. Its source is used in the production guest tree and native tests,
but remains outside exact slots. Tests compare original/compiled setter and
caller memory, access order, call arguments and results; caller-clobbered AT/V1
differences are explicit. No async/MMIO/hardware timing equivalence is claimed.
The source selector validates production-enabled behavior ownership separately
from host-only numeric overrides. Existing numeric SDK profiles remain intact.

Text timing retains its meaningful full-word result. A prototype caller forwards
it through an epilogue, so a void diagnostic was rejected. Capturing the old word,
conditionally updating it and returning the same unsigned comparison matches both
pinned compilers without new flags. Face registration has corroborated block/data
identity despite no direct main JAL. It stores enable1 and mirrors the full input
word to two observed locations, then returns1. Reachability and original source
ownership remain unknown.

Refresh optional local compiled evidence after header/source/binding changes:

```sh
python tests/prepare_hog_frame.py
python tests/prepare_video_state.py
python -m pytest -q tests/test_hog_frame.py tests/test_compiled_video_state.py
```

Preparation explicitly requires supplied originals and installed pinned tools.
Ordinary tests skip missing local evidence and never download these inputs;
present stale evidence fails validation. Original-derived objects stay ignored.

This batch adds 151,314 original-versus-C comparisons, bringing the cumulative
count to 1,609,023. It conservatively excludes 9,216 reused getter routes,
exploratory source-search trials, C-only boundary/owner tests, repeated hosts
and reruns. Correct behavior and a lower heuristic score do not award exact bytes.

## Matrix, archive lifecycle and object classification (batch 22)

Seven routines add 1,300 exact code bytes: **144 routines / 16,364 main-core
bytes (1.6772%)**. All seven have complete prototype counterparts. The current
inventory remains 1,967 provisional spans, with 1,452 source-marker entries,
506 prototype-transfer candidates and nine unidentified boundaries. There are
1,823 unmatched spans and 202 report build groups. These are provisional code
spans and build groups, not a complete original function/source-file census.
Overlays and data remain outside the 975,656-byte denominator.

| Routine | Bytes | Preserved observations |
| --- | ---: | --- |
| EGSDeviceGraphicsGetResolution | 32 | Ordered halfword reads/stores; overlapping outputs |
| EGSFrameGetMatrix | 324 | Four branches, grouped copies, wrap negation, result0 |
| EGSHogOpen_Common | 352 | Allocation/publication order and original failure cleanup |
| EGSHogOpenWithBuffer | 144 | Raw guards and five-word Common call |
| EGSHogOpen | 120 | Raw guards and actual Common call |
| EGSHogClose | 108 | Image free, reloaded handle free, output clear |
| LevelGameObjectIsInvisibleClass | 220 | Signed index, sentinel666 and eight class values |

The matrix getter uses the existing32-byte view and identity owner. Native
byte object-representation helpers preserve original3+3+2 or4+4 copy groups,
including bounded partial overlap. Its two numerical callees remain unverified;
the default host boundary forwards registered callbacks and fails fast when
unbound. Explicit SDK, getter and transform caller contracts retain separate
owners. The local inverse padding remains indeterminate. Portable providers
observe initialized rotation/translation fields; they do not inspect that pad.
The original composition code reads a wholeword containing it, with documented
RT33 truncation supporting only the previously stated inference, not a full
GTE numerical/hardware proof.

The shared matrix view/header is safe for production guest inclusion and does
not import the native test API. The existing frame/output API is retained.
The source now also uses directly confirmed original names
gNextTickAllowMsgLongText and gPointSourceCount; the array-word aliases remain
explicit gPointSourceArray+0x08/+0x28 views. Classifier pointer words retain the
original gameObjectsInfo/gameObjectsModelInfo names, with authored76/20-byte
stride views and unknown full declarations/allocations.

HOG Common publishes its8-byte allocation before checking zero, stages image
allocation before reloading output, and retains allocation-failure leaks and
cleanup of supplied buffers. Successful Open/Size services must initialize their
output words. Hooks never observe prior automatic-local contents; read_count is
not consumed. Close rejects zero output/handle/image, otherwise reloads output
between frees and clears it last. The valid lifecycle corpus keeps its output
container outside freed storage. Adversarial aliases use noninvalidating heap
contracts, not a claim about real allocator use-after-free behavior.

Six canonical SDK host callbacks remain explicit unverified boundaries, with
no algorithms or fabricated outputs. FileGetBufferSize retains its real existing
owner. Production aliases and host-only transport/providers are separate;
original assertion-target aliases do not establish extra SDK/data owners.
Open/Close/Close is an authored composition of real original functions, not a
newly discovered original game caller. Common's literal s/egshog.c/line216
establishes its direct path evidence only. Wrapper/Close ownership stays open,
and original path knowledge remains35 relative paths.

This batch adds 290,493 original-versus-C comparisons, for 1,899,516 cumulative.
Repeated hosts/reruns, the reused3,456-case SDK-provider corpus, C-only ABI/arity
checks and the previously credited text/face tests are excluded. Fresh source
and ROM-free gates remain required before publication; exact wrapper code does
not award matching credit to its unverified dependencies.

## Integer helpers, level resources and SDK state (batch 23)

Nine routines add 792 exact bytes: **153 routines / 17,156 main-core bytes
(1.7584%)**. All nine have complete prototype counterparts. The regenerated
inventory contains 1,969 provisional spans, including 1,457 source entries,
501 prototype-only candidates and 11 unidentified post-function boundaries.
There are 1,816 unmatched spans and 215 report build groups. Two added span
boundaries preserve unknown remaining code; they are not invented original
functions. Overlays/data remain outside the 975,656-byte denominator.

| Routine | Bytes | Preserved observations |
| --- | ---: | --- |
| EGSMathINT_ValueGetScaleForMultiplication | 104 | Thresholds, signed extrema, result0 |
| EGSMathINT_Solve2LinearEquationsIn2Unknowns | 148 | Six captured coefficients, wrapped low products, determinant result |
| EGSMath_VectorFIXtoINT | 128 | Sequential XYZ stores, original signed-minimum edge |
| EGSMath_VectorHalf | 128 | Sequential XYZ stores, original signed-minimum edge |
| LevelGetGameObjectMatrix | 140 | Signed index/count, wrapped stride, grouped matrix copy |
| LevelGetModel | 68 | Real Hog lookup, output clear on error |
| LevelGetHMDModel | 44 | Real Hog lookup, full unchanged return, no extra clear |
| CheckCallback | 16 | Unsigned halfword, exact two-byte observation |
| CdStatus | 16 | Unsigned CD_status byte |

The integer helpers contain complete CPU arithmetic without numerical SDK
contracts. Signed64 products fit the coefficient range and reduce to low32
bits before unsigned subtraction. Solver captures all six inputs before its
stores. The vector helpers retain the original positive result for INT32_MIN
after wrapped negation and arithmetic shifting; ordinary signed division is
different. Native unsigned-byte representation accesses preserve bounded
overlap, with small production-safe arithmetic headers shared by guest code.

The existing76-byte object view exposes only the observed32-byte matrix at+4,
while retaining definition0 and an unknown40-byte tail. These are authored
fields, not recovered original member declarations. gLevelGameObjCount and
gPermHogFile keep original MAP identities and reuse canonical guest RAM.
Both resource wrappers execute the existing332-byte archive helper; its bytes
receive no new credit and its transitive strcmp contract remains explicit.
The duplicate legacy HMD definitions are removed in favor of one owner.

CheckCallback uses an aligned containing4B binding with the observed halfword
at+2. Its original global name and preceding bytes remain unknown. Bare backend
IRQ/vblank CheckCallback behavior is separate and unchanged. CD_status is an
original name with a minimum1B view. No original data payload is committed.

CdSyncCallback is separately behavior-reviewed production code. It exchanges
the opaque32-bit CD_cbsync word and returns the complete previous word, without
native function-pointer conversion or invocation. Its typed one-argument ABI
replaces an abort stub and two unspecified extern declarations. All six shared
compiler trials remain nonmatching: CDK16B or PSX20B with different code.
It receives no exact slot or bytes. CdReadyCallback's backend/stream adapter
remains unchanged and unpromoted; scalar state tests do not certify async CD
hardware behavior.

The new instruction-interpreter support and its221 shared regression checks
are documented in [partial word instructions](MIPS_PARTIAL_WORDS.md). They add
zero matching credit. The batch adds311,886 original/C comparisons, bringing
the cumulative count to2,211,402, excluding repeated hosts/reruns, compiler
trials, reused helper matching bytes, prior classifier revalidation and C-only
controls. Source ownership/local names remain unknown where not directly
evidenced; the confirmed original relative path count stays35.

## Batch24: verify existing upstream implementations first

Thirteen existing upstream algorithms add 736 exact bytes, bringing the scoped
total to **166 functions / 17,892 bytes (1.8338%)**. All thirteen have complete
prototype counterparts. They include display packet builders, fog/flashlight
state, a joystick predicate, two linked-object helpers and save-state clearing.
[Implementation lineage](../config/upstream_named_reuse.json) records the
original upstream bodies, compatibility changes, complete code fingerprints and
declared address-word interfaces. Original local names, complete types and
source-file ownership remain unknown.

Native, selected guest and production guest bodies share dedicated ordinary-RAM
word accessors through the existing guest-pointer owner. This is an explicit
RAM adaptation; it does not certify generic bus/MMIO or invalid-pointer behavior.
The native API retains the upstream 32-bit address arguments. Packet destinations
exclude the active original O32 home/argument area. Pointer graphs are bounded
and initialized. Save clearing retains its void API; dispatch result zero is an
authored policy, not a claim about incidental original v0.

Three unlisted duplicates are consolidated into the compiled owners. The unused
line-builder copy incorrectly declared nine arguments; the verified canonical
function takes five. Fifth through ninth argument words in the other packet
builders retain their actual positional ABI and full values.

The source cleanup separately preserves significant symbol underscores, names
two public wrappers and adds nineteen corroborated inferred identities. There
are now 570 recorded address-to-name mappings. It replaces 173 equivalent GP
address terms with existing aliases and adds two independently supported data
names without creating storage. Twenty-one complete existing bodies move into
directly evidenced files. Earlier prefix-based placements remain inferred.
The source census and compiler audit preserve the distinction between source
presence, raw compiler candidates and verified implementations; neither tool
awards matching progress. See [upstream evidence](UPSTREAM.md).

The inventory contains 1,970 provisional spans: 166 matched and 1,804 unmatched,
with twelve explicitly unidentified boundaries. The 64 bytes after the complete
56-byte fog-color function remain unrecovered. The 239 report groups partition
the same 975,656-byte main-core scope; overlays and data remain outside it.

Shared focused checks pass 311 tests on each host (Windows 82.28 seconds,
Linux 96.43 seconds). All 39 selected compiler/version probes are exact, and a
fresh retail build reproduces all 166 functions without cache reuse in 142.54
seconds. The new tests perform 127,296 original-versus-C comparisons, counted
once across host reruns, bringing the cumulative count to 2,338,698. Interpreter
support, dispatch guards, compiler trials and reused helper bytes add no such
credit. Full-suite and publication results are recorded in the
[batch manifest](../config/reconstruction_batch24.json).

The full shared suites pass 3,573 tests with 32 expected skips on Windows
(1,721.30 seconds), and 3,603 tests with two skips on Linux (1,893.03 seconds).
A subsequent isolated audit-output path guard passes 35 focused tests on Linux;
Windows passes 34 and skips directory-symlink creation for this account. That
change does not alter native or PS1 C. Final report/ROM-free verification and CI
are publication gates, separate from the measured host behavior results.

## Batch25: five more existing upstream display bodies

Five existing upstream implementations add **88 exact bytes**, for
**171 routines / 17,980 bytes (1.8429%)** in the supplied US main core:

| Routine | Retail address | Prototype address | Exact bytes |
| --- | --- | --- | ---: |
| EGSDisplayDeleteMovie | 0x800C7A8C | 0x800C29E8 | 24 |
| EGSDisplayFogOn | 0x800CB570 | 0x800C5D54 | 16 |
| EGSDisplayPointSourceInit | 0x800CD608 | 0x800C7D78 | 20 |
| EGSDisplayPointSourceParams | 0x800CD624 | 0x800C7D94 | 12 |
| EGSDisplayFlashlightParams | 0x800CD724 | 0x800C7E94 | 16 |

These are reused upstream algorithms, not newly discovered routines. Complete
prototype/retail code, mapped names, direct callers and return boundaries were
checked separately from compilation. The flashlight setter's other raw hit is
an interior suffix of the already verified line builder, not another entry.
Three existing address-named functions and their callers gain prototype names;
no original local identifiers, complete types or source folders are invented.
Two identical unlisted duplicates are removed while their compiled owners stay.

The routines preserve partial object contents: movie deletion clears only
halfword offset 6 bit 1; fog sets byte 240; point initialization clears words 0/8/12
and halfword 22; point parameters store halfword 22 then word 12; flashlight
parameters write words 12/16/20. The three void interfaces make no original v0
claim; dispatch result zero is an authored policy. Native and guest code retain
the upstream ordinary-RAM address interface and existing high-pointer windows,
without certifying invalid pointers or bus/MMIO behavior.

The shared original/native/guest/dispatch checks include boundary flag values,
halfword truncation, untouched bytes and retained high-address pointer windows.
The five routines add 48,960 original-code comparisons, counted once across
hosts. All 20 retail compiler-profile probes and five independently linked
prototype probes are exact with no generated data. The affected checks pass
388 tests on each host. The main-core denominator remains 975,656 bytes;
the 1,970 provisional spans now contain 171 matches and 1,799 unmatched spans.
The supplied US identity alias
shares this proof; no additional Japanese/PAL routine is promoted by inference.

Existing upstream bodies remain first in the queue. Of 194 bounded CPU-leaf
candidates, 40 compiled raw-equal, 134 differed and 20 needed context. After these
five promotions, 35 raw-equal entries still need independent review. This does
not exhaust the 1,312 remaining source work items, including larger, calling and
GTE-dependent bodies. [Batch evidence](../config/reconstruction_batch25.json)
keeps these blockers separate from matched bytes.

## Batch26: movement reset and six existing upstream helpers

Seven existing upstream bodies add **288 exact bytes**, for
**178 routines / 18,268 bytes (1.8724%)** in the supplied US main core:

| Routine | Retail address | Prototype address | Exact bytes |
| --- | --- | --- | ---: |
| MovementBasicInfoReset | 0x800482B8 | 0x80048DF4 | 156 |
| GameSysIsTime | 0x80016AE0 | 0x800165D8 | 28 |
| getShift | 0x80055530 | 0x80056F94 | 28 |
| JoystickDirInputDeactivate | 0x8003550C | 0x800360D8 | 24 |
| _spu_getInTransfer | 0x800FB08C | 0x800F4C7C | 24 |
| EGSDisplayPointSourceFrame | 0x800CD61C | 0x800C7D8C | 8 |
| EGSDisplayFlashlightFrame | 0x800CD710 | 0x800C7E80 | 20 |

All have complete mapped prototype intervals and unique complete raw entry hits
within their own executables. The three global-using bodies retain distinct
retail/prototype RAM bindings, so their two builds need not have identical
instruction hashes. No name or address is transferred from a different game.
Two address-named light setters and their callers gain original MAP names; the
unlisted duplicate flashlight setter is consolidated into its production owner.
Original source folders, local names and complete C declarations remain unknown.

Movement reset conditionally copies four words twice, rereading the source
between copies, then clears six three-word ranges. Null source preserves both
position blocks, and partial overlap must retain the observed reread order.
The timing predicate uses modulo-32-bit elapsed subtraction and an unsigned
threshold. `getShift` returns minus one for nonpositive signed input. The joystick
setter changes one word and one byte without touching adjacent padding; the SPU
predicate returns whether its RAM word differs from one, without hardware access.

The point frame setter writes word offset 4. Flashlight frame stores the low-byte
nonzero test at offset 4, then the second argument at offset 8. Its C interface
accepts the full third register and explicitly truncates to `uint8` before that
test: both executables have the actual mask, which the upstream inferred narrow
parameter otherwise lets the compiler omit. Existing narrow caller behavior is
preserved; this is not a claim about the original C argument declaration.
Void v0 remains unclaimed; dispatch zero is authored policy.

All 28 retail compiler-profile trials and seven independently linked prototype
trials are exact. The affected original/native/guest/dispatch and source-layout
checks pass 528 tests on each host, including null/overlapping reset sources,
timer rollover, signed extrema, low-byte register boundaries, unchanged padding
and retained high-address pointer windows. These seven routines add 68,544
original-code comparisons, counted once across hosts, for 2,456,202 cumulative.
The six Japanese/PAL registries gain no inferred matching credit.

The 975,656-byte denominator is unchanged. The 1,971 provisional spans include 178
matches, 1,793 unmatched spans and 13 explicitly unidentified boundaries. In
particular, code after `_spu_getInTransfer` at 0x800FB0A4 remains unclaimed rather
than extending its 24-byte function to the next existing source entry.
The remaining upstream worklist contains 1,305 non-abort items; the bounded audit
still leaves 29 raw-equal candidates, 133 compiled nonmatches and 20 context blockers.
See the separate [batch evidence](../config/reconstruction_batch26.json) and
[reuse lineage](../config/upstream_named_reuse.json).

The post-batch26 CI check exposed missing test-routing metadata on the twelve
new reuse entries. They now explicitly select the existing address-ABI harness
and record their arities. Otherwise the generic guard test calls the legitimate
zero-argument SPU getter without its RAM fixture, while generic leaf comparisons
select an incompatible argument setup. A ROM-free cross-manifest regression
check enforces this routing before any original-code inputs are needed.
This integration correction changes no C body, target bytes or matching totals.

## Batch27: existing point-sector, camera and joystick bodies

Four pinned upstream algorithms add **260 exact bytes**, bringing the supplied
US core to **182 routines / 18,528 bytes (1.8990%)**:

| Routine | Retail address | Prototype address | Exact bytes |
| --- | --- | --- | ---: |
| EGSDisplayGetPointSector | 0x800CCCD4 | 0x800C7444 | 212 |
| GameCameraGetPrimaryGobj | 0x80020714 | 0x8002209C | 16 |
| JoystickActivate | 0x800354FC | 0x800360C8 | 16 |
| JoystickDeactivateMenu | 0x8003558C | 0x80036158 | 16 |

These are complete named prototype intervals, closed retail bodies with unique
full-byte hits and direct JAL references, not padding or arbitrary short-pattern
promotions. The primary getter immediately precedes the independently unique
384-byte camera-shake span and exact 40-byte magnitude span in both executables.
The joystick setters retain the adjacent verified directional setter and unique
104-byte predicate as context. Those structural anchors receive no new C credit.
Three existing address-named bodies and their dependent identifiers gain MAP
names; unlisted link-stub macros remain explicitly non-implementations.

Point-sector follows a finite RAM list through node[0] and object+16, requires
region+40 bit 0x01000000, and excludes signed16 descriptor+2 types -1 and 240.
It returns the first object strictly inside both signed X/Z bounds; equality is
outside. Empty or wholly ineligible lists do not need a position dereference.
The primary getter returns its word unchanged. Activate clears one byte; Menu
stores its argument's low byte. Version-specific list-head, getter and byte
storage are independently bound, not inferred from a blanket GP displacement.
Their aliases are authored RAM views, not original global names or declarations.
No MMIO, concurrent mutation or malformed/cyclic-list behavior is certified.

The actual integrated C passes all 16 retail compiler-profile trials and four
independently linked prototype trials. The 586 focused checks pass on both hosts,
covering all 29 reused bodies, native/guest/dispatcher paths, signed/equality/type
boundaries, zero through six nodes, reversed linkage and first-hit ordering,
unchanged neighbors, saved registers/stack and retained high-address windows.
The ROM-free routing guard includes the new zero-argument entries. Optional
dispatcher result pointers are tested; zero for void results remains authored
policy rather than an original return-register claim.
An additional 79 matching/accounting, regional-scope, inventory and naming
checks pass on each host; these add no original-code comparison credit.

These four bodies add 39,168 original-code comparisons, counted once across
hosts, for 2,495,370 cumulative. The supplied US alias is byte-identical; its
shared progress and repeated compiler trials are not additional reconstructions.
Japan/PAL counts and the 975,656-byte US denominator are unchanged. The upstream
subset is now 29 implementations / 1,372 bytes, not the whole exact ledger.
There remain 1,301 non-abort source work items; the bounded audit still has 25
unpromoted raw-equal candidates, 133 compiled nonmatches and 20 context blockers.
Original source folders, declarations, locals and complete structures remain
unknown. See [batch evidence](../config/reconstruction_batch27.json) and
[pinned reuse lineage](../config/upstream_named_reuse.json).

## Upstream reuse batch 28: memory, streaming and MIDI

Three more existing upstream algorithms add 72 exact bytes: **185 routines /
18,600 main-core bytes (1.9064%)**. These are source reuse, not three novel
discoveries. Their complete named prototype intervals, unique complete bodies
and actual direct callers independently establish each entry in both images.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| EGSMemAvail | 0x800DE3FC | 0x800D801C | 16 |
| UnpauseTerrainStream | 0x80082EC0 | 0x80082644 | 20 |
| ClearMIDIMuteStatus | 0x800C5D34 | 0x800C0E84 | 36 |

The memory query subtracts the observed gStaticChunk word from
gStaticChunkCurrent modulo32; it does not dereference those values. Both original
names occur in both MAP listings, and each actual GP load establishes its own
executable's binding. The stream helper clears only gTerrainStreamPause and the
low byte of cdError, preserving neighboring bytes. Its small-data field reuses
the existing canonical stream-active view; no second RAM owner is introduced.
The first two routines use the established `-G8 --dont-force-G0` assembler
profile. This is explicit per-function metadata, not a global flag change.

The MIDI helper clears 16 words in descending order and returns the preceding
guest address, not zero or a Boolean. A linked label supplies the original
LUI/signed-low address materialization instead of a numeric constant's LUI/ORI.
The authored 17-word view includes the final address-only prefix so the pointer
stays within that view; the prefix is never read or written. Pointer conversion
uses the existing guest-address owner. No target assembly or instruction payload
is supplied, and the original data declaration, name and allocation extent are
not recovered.

All 12 actual integrated retail compiler-profile trials and three separately
linked prototype trials are exact. The 646 focused checks pass on both Windows
and Linux, covering all 32 reused bodies, original/native/guest/dispatcher paths,
unsigned subtraction boundaries, exact byte/word writes, unchanged neighbors,
returned addresses, optional result pointers and null argv for zero arguments.
Another 79 matching/accounting, regional-scope, inventory and naming checks pass
per host, with report-dependent checks run against the regenerated report.
These three bodies add 29,376 original-code comparisons, counted once across
hosts, for 2,524,746 cumulative. Repeated host/compiler runs and the supplied
byte-identical US alias do not add reconstruction credit.

The 16-byte memory body ends at 0x800DE40C, eight bytes before the next previously
inventoried entry. Those bytes remain uncredited, not presumed padding or part
of this function. The inventory now has 1,972 provisional spans, including 14
explicitly unidentified boundaries. Japan/PAL coverage and the US code
denominator are unchanged. The upstream subset is 32 implementations / 1,444
bytes; 1,298 non-abort source work items remain, including the bounded audit's
25 unpromoted raw-equal candidates, 130 compiled nonmatches and 20 context
blockers. See [batch evidence](../config/reconstruction_batch28.json).

## Upstream reuse batch 29: excitation setter and getter

Two more existing upstream algorithms add 48 exact bytes: **187 routines /
18,648 main-core bytes (1.9113%)**. Complete named prototype intervals, unique
actual-byte bodies, direct JAL callers, and the adjacent verified MIDI helper
ground both entries independently of their small sizes.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| SetGlobalExcite | 0x800C5D04 | 0x800C0E54 | 36 |
| GetGlobalExcite | 0x800C5D28 | 0x800C0E78 | 12 |

The setter uses the argument's low byte, clamps values 128..255 to 127, writes
the result as a full word and returns it. Coalescing the decompiler's redundant
inferred result carrier with the byte parameter preserves this algorithm while
recovering the observed code generation. The getter instead reads only the
unsigned low byte and does not clamp it. Treating it as a word getter would be
incorrect even though the setter writes four bytes.

Both named bodies independently bind the same observed word using each image's
actual startup GP: retail 0x80116418, prototype 0x8010FD78. The authored minimum
word view uses canonical guest RAM and introduces no storage. Its original name,
type, allocation extent and source ownership remain unknown. Both routines use
the existing per-function `-G8 --dont-force-G0` profile; neither supplies target
assembly or instruction-forcing constraints.

All eight integrated retail compiler trials and two separately linked prototype
trials are exact. The 685 focused checks pass per host on Windows and Linux,
covering all 34 reused algorithms and native/guest/dispatcher paths, exhaustive
low-byte setter inputs with mixed upper argument bits, distinct access widths,
unchanged neighboring bytes, zero-argument getter routing and optional result
pointers. This adds 19,584 original-code comparisons once across hosts, for
2,544,330 cumulative.
Another 79 matching/accounting, regional-scope, inventory and naming checks pass
per host against the completed regenerated reports.

The getter's original MAP name is now applied consistently to its existing
source references. Two pre-existing unlisted duplicate drafts were consolidated
under `game_batch35.c`, following the existing ownership policy. Their hashes
and Git lineage are recorded; duplicate detection is not bypassed. The rename
phase and subsequent consolidation are explicitly distinguished.

The denominator and all 1,972 inventory spans, including 14 unidentified
boundaries, are unchanged. Japan/PAL coverage is unchanged. The upstream subset
is 34 implementations / 1,492 bytes, with 1,296 non-abort source work items
remaining. The bounded audit still leaves 25 unpromoted raw-equal candidates,
128 compiled nonmatches and 20 context blockers; this is not upstream completion.
See [batch evidence](../config/reconstruction_batch29.json).

## Upstream reuse batch 30: system excitation wrappers

Two existing upstream calling algorithms add 116 exact bytes: **189 routines /
18,764 main-core bytes (1.9232%)**. Complete named prototype intervals, unique
actual-byte bodies, direct JAL callers, complete return/delay slots and calls to
the independently verified setter/getter establish both entries.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| SysSetMusicExciteLevel | 0x8006CF48 | 0x8006B1DC | 32 |
| SysUpdateMusicExciteLevel | 0x8006CF68 | 0x8006B1FC | 84 |

The setter wrapper takes the request's low byte and returns the actual setter's
clamped result. The updater reads the getter's unsigned low byte, compares the
full signed target, subtracts five when that target is lower, compares again,
then narrows only before calling the setter. It is not replaced with a guessed
saturating fade: a current byte of `2` with target `INT32_MIN` produces a working
value of `-3`, whose wrapped byte is clamped to `127` by the genuine setter.

Removing the inferred boolean carrier and irrelevant upper-byte preservation
expresses the same algorithm as two ordinary ordered comparisons. All eight
integrated retail compiler trials and two independently linked prototype trials
are exact, without emitted assembly, constraints or fixed-register variables.
No new global declarations or additional callee matching credit are claimed.

The 725 focused checks pass per host on Windows and Linux, covering all 36
reused algorithms. The new original-code comparisons load the independently
authenticated setter/getter bytes, not hooks, and check their actual call order,
register preservation, return values and non-scratch RAM effects against the
native, guest and dispatcher paths. Signed extremes, byte wrapping, mixed upper
argument/state bits and optional result pointers are included.
Another 81 completed-report accounting, regional, naming and source-definition
checks pass per host.

The first nonleaf cases exposed an existing test stack pointer at the lower
boundary of its reserved scratch area. Moving it inside that same reservation
keeps both callee frames and O32 caller arguments in scratch without reducing
the compared RAM extent. One unlisted duplicate updater is consolidated under
the production owner, with hashes and Git lineage retained and duplicate
detection unchanged.

This adds 19,584 original-code comparisons once across hosts, for 2,563,914
cumulative; already-verified nested callees add no duplicate credit. The
denominator, 1,972 inventory spans and 14 unidentified boundaries are unchanged,
as is Japan/PAL coverage. The upstream subset is 36 implementations / 1,608
bytes, leaving 1,294 non-abort source work items. These calling bodies are outside
the bounded leaf audit; its 25 raw-equal candidates, 128 compiled nonmatches and
20 context blockers remain unpromoted.
See [batch evidence](../config/reconstruction_batch30.json).

## Upstream reuse batch 31: memory initialization and input query

Two more existing SF1 source bodies add 148 exact bytes: **191 routines /
18,912 main-core bytes (1.9384%)**. Both complete named prototype intervals
have one full-byte hit per executable, bounded internal branches, a complete
return/delay slot and actual direct callers.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| EGSMemInit | 0x800DE388 | 0x800D7FA8 | 44 |
| JoystickIsDirInputDeactivated | 0x80035524 | 0x800360F0 | 104 |

The initializer preserves the existing unsigned modular span, heap-base value
and four ordered word stores. Moving declarations before statements resolves
the old C89 context blocker. An address-only linked heap boundary reproduces
the original address arithmetic naturally; no barriers, register constraints,
fixed registers or emitted assembly are needed. Both MAP listings name
`gStaticChunkEnd` and `gEndOfMemory`; actual startup-GP stores independently
bind their retail counterparts. Their word views allocate no data and do not
recover original declarations or heap contents. The startup caller passes
`0x801FF000` and overwrites the result; the observed span in `v0` is not proof
of an original return declaration.

The input query uses the existing result variable and one common return. It
preserves the nonzero word gate, strict byte equality to one, full-word mode
comparisons to five/seven and final strict activation-byte check. Both actual
callers consume the low result byte and branch. The mode label is authored,
not an inferred original variable, enum or structure.

All eight integrated retail compiler trials and two independently linked
prototype trials are exact. The 765 focused checks pass per host on Windows
and Linux across all 38 reused bodies, including original/native/retained-source/
dispatcher paths, retained high-address windows, unsigned wrap, byte values
other than one, full-word mode lookalikes and optional results. The initializer's
retained source uses the existing canonical RAM pointer owner; neither a new
runtime owner nor a broad bus/MMIO or test-only adapter is introduced.
The compared heap-word region expands to all sixteen bytes, preserving adjacent
state in existing memory-availability cases.
All eight genuine reports are regenerated and freshly rebuilt ROM-free;
another 81 accounting, regional, naming and source-contract checks pass per host.

This adds 19,584 original-code comparisons once across hosts, for 2,583,498
cumulative. The denominator, 1,972 provisional spans, 14 unidentified boundaries
and Japan/PAL coverage are unchanged. The upstream subset is 38 implementations /
1,756 bytes; 1,292 non-abort source work items remain. The bounded leaf audit
still leaves 25 raw-equal candidates, 127 nonmatches and 19 context blockers.
Asserted SF1 allocator siblings and newer peer release variants gain no credit.
See [batch evidence](../config/reconstruction_batch31.json) and
[data-name evidence](../config/symbol_address_updates_batch2.json).

## Upstream reuse batch 32: bounded sound-bank lookups

Two existing SF1 source algorithms add 144 exact bytes: **193 routines /
19,056 main-core bytes (1.9531%)**. Each complete 72-byte interval has one
full-byte hit in each executable, named prototype boundaries, bounded internal
branches, a complete return/delay slot and actual direct callers.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| FindSoundBlockByID | 0x800C2EE0 | 0x800BE3DC | 72 |
| FindSoundBlockByNum | 0x800C2F28 | 0x800BE424 | 72 |

Both searches inspect sixteen four-byte guest-bank words, skip zero slots and
return the first bank whose full key word matches. ID reads bank+0; Num reads
bank+8. The result is the guest bank word, not an index, boolean or native
pointer. The ID caller null-gates that result and reads bank+8; the Num caller
moves it to the bank argument register and null-gates it. Existing word-sized
port signatures are preserved, without claiming original return declarations.

Both prototype MAP listings name `gVabBlock`. The actual lookup address pairs
independently bind its retail base `0x801311B0` and prototype base `0x801317C8`.
The linked incomplete array describes a minimum 64-byte guest-word view through
the canonical RAM owner. It allocates no storage, copies no original table and
does not recover a complete original allocation, declaration or bank structure.
This confirms an existing address macro; the numeric-alias count remains 169.

A signed bounded induction variable reproduces the observed signed limit
test without overflow over zero through sixteen. The retained Num pointer/
infinite loop is normalized to the same bounded indexed search. No emitted
assembly, constraints, fixed registers or toolchain modifications are used.
The selected PSX-default profile is exact for both retail and both independently
linked prototype bodies: four of four production probes. The exploratory retail
matrix is six of eight, **not** eight of eight: both CDK-default trials remain
explicitly nonmatching and are not included as exact evidence.

All 805 focused checks pass per host on Windows and Linux across the 40 reused
algorithms. Original/native/retained-source/dispatcher cases cover every slot,
null slots, misses, duplicate keys and first-match order, full-word values,
the distinct key fields, table aliasing and retained high-window bank tokens.
A valid seventeenth sentinel slot exposes over-scanning; the entire authored
table, bank records and neighbors remain unchanged. Optional-result and arity
guards are included. The worst original path executes 198 instructions;
independent boundary checks require 199 interpreter iterations including return
detection. Only these two cases receive a 256-step cap.

The production project retains the batch57 ID owner and batch35 Num owner.
The unlisted batch38 duplicate has a different unresolved draft table
indirection; its removal is not claimed as unchanged C equivalence. Prior and
upstream hashes and Git lineage preserve its source, and strict duplicate
detection remains unchanged.

All eight genuine objdiff reports were regenerated and freshly rebuilt
ROM-free with compiler cache disabled. Another 81 completed-report accounting,
regional, inventory, naming and source-contract checks pass per host.
All eight reports use the same frozen source evidence. The actual US
report contains 277 build groups, not a projected routine-to-unit count.
The denominator, 1,972 provisional spans, 14 unidentified boundaries and
Japan/PAL coverage are unchanged.

This adds 19,584 original-code comparisons once across hosts, for 2,603,082
cumulative. The upstream subset is 40 implementations / 1,900 bytes, leaving
1,290 non-abort source work items. The bounded audit still leaves 25 raw-equal
candidates, 125 nonmatches and 19 context blockers. No anonymous short body,
original data, cross-game body or source-folder discovery gains credit.
See [batch evidence](../config/reconstruction_batch32.json).

## Upstream reuse batch 33: distinct MIDI lookup APIs

Two existing SF1 source algorithms add 148 exact bytes: **195 routines /
19,204 main-core bytes (1.9683%)**. Their complete intervals have unique full-byte
hits, named prototype boundaries, complete returns and internal branch targets.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| FindMIDIByID | 0x800C302C | 0x800BE528 | 72 |
| FindMIDIDesc | 0x800C2FA8 | 0x800BE4A4 | 76 |

`FindMIDIByID` examines exactly six valid descriptor guest words, comparing the
signed halfword at descriptor+12 with the signed16 input. It returns the first
matching index0..5, or -1; it has no null-slot skip. A reviewed real caller in
each executable loads a byte key, scales the returned index by four, then loads
the corresponding shared-table descriptor.

`FindMIDIDesc` instead stops at the first zero table word, compares the full
descriptor word+0, and returns the first matching guest descriptor word or zero.
Its distinct guard/body table loads are retained. The reviewed caller passes a
full word, null-gates the returned descriptor, then reads its halfword+12.
The existing machine-word signatures are preserved; original declarations are
not recovered.

Both prototype MAP listings name `gMIDIDesc`. Independently decoded address
pairs bind retail `0x8012FF98` and prototype `0x80130150`, not a copied sound-bank
relocation delta. The linked incomplete array describes a minimum24B word view
through canonical RAM. This is neither the original allocation extent nor a
six-entry limit on the sentinel scan. No storage, table contents, original
descriptor layout or source-folder attribution is introduced. Its retail alias
already existed; the numeric-alias count remains 169.

The selected natural PSX-default profile matches all four integrated complete
retail/prototype bodies, with no emitted assembly, constraints, fixed registers
or toolchain changes. All 845 focused checks pass per host on Windows and Linux
across 42 reused algorithms. The new cases cover signed16 extremes and upper-bit
argument lookalikes, all six positions and a seventh-slot decoy, misses,
duplicates/firstness, fullword keys and wrong fields, early sentinel stops and
scans beyond six entries, table aliasing, retained high-window tokens,
read-only state, optional results and arity guards. Both new searches retain
the ordinary 160-step interpreter cap.

The listed batch68 ID owner and batch35 descriptor owner remain canonical
equivalents of the native bodies after name normalization. The unlisted batch38
descriptor duplicate has different unresolved native-pointer/table indirection;
its removal is not claimed unchanged equivalent C. Hashes and the prior Git
revision preserve its source without weakening strict duplicate detection.

All eight genuine objdiff reports were regenerated and freshly rebuilt ROM-free
with compiler cache disabled. Another 81 completed-report, accounting, regional,
inventory, naming and source-contract checks pass per host. The actual US
report contains 281 build groups. The complete-index source-only gate is also
required before publication. Japan/PAL
coverage, the denominator, 1,972 provisional spans and 14 unidentified boundaries
are unchanged. This batch adds 19,584 original-code comparisons once, for
2,622,666 cumulative; host reruns and compiler trials add no duplicate credit.
The upstream subset is 42 implementations / 2,048B; the remaining source queue
has 1,288 items and the bounded audit has 25 raw-equal, 123 nonmatching and 19
context-blocked candidates.

The related private 196B `FindSoundEvent` remains nonmatching and excluded.
Peer linked-list MIDI variants do not establish an SF1 array match. No
neighboring code, original data or source-folder discovery gains credit.
See [batch evidence](../config/reconstruction_batch33.json).

## Upstream reuse batch 34: fuzzy distance and movement vectors

Two existing SF1 algorithms add 376 exact bytes: **197 routines / 19,580
main-core bytes (2.0069%)**. Each complete interval has a unique full-byte hit,
a named prototype boundary, reviewed callers and closed internal control flow.
Both bodies are independently byte-identical across the two SF1 executables.

| Routine | Retail | Prototype | Exact bytes |
| --- | --- | --- | ---: |
| EGSGeometry_GetFuzzyDistancePoint2Point | 0x800E0364 | 0x800D9FF0 | 148 |
| MovementGobjUpdateMovement | 0x80049690 | 0x8004A1DC | 228 |

The fuzzy routine reads three32-bit coordinates from each input, forms wrapped
signed absolute differences, selects the signed largest and stores that value
plus the arithmetic-right-shift-by-two of the wrapped secondary sum. It stores
the approximation through arg3 and leaves full `v0` zero; it does not return the
distance. The minimum views are12B per input and4B for the output. Signed-min,
wrapped sums, axis order/ties and overlapping inputs/output are covered without
inventing null guards, saturating arithmetic or complete vector declarations.

Movement captures the guest pointer at object+12 once. Independently nonzero
low bytes of arg2/arg3 enable the groups at offsets80/84/88 and208/212/216.
Each group receives two modulo32 addition passes, using its corresponding
vectors16 and32 bytes later. Other words are untouched and full `v0` is one.
The minimum views are16B for the root and252B for the referenced record, not full
Gobj/movement layouts. Explicit word flag carriers and byte predicates preserve
upper-word lookalikes and the actual masks; the old draft's narrow declarations
are not treated as original ABI evidence. Root/child alias cases verify that
overwriting object+12 does not cause an invented later pointer reload.

The native and listed retained batch51/batch29 owners remain canonical after
name normalization. Natural PSX-default C matches all four integrated complete
retail/prototype bodies, without assembly, constraints, fixed registers,
barriers, copied data, new storage or toolchain changes. All885 focused checks
pass per host on Windows and Linux across44 reused algorithms, including
original/native/retained/dispatcher, high-window, optional-result and arity
checks. Both new routines keep the160-step original-code interpreter limit.

All eight genuine actual-input reports and fresh ROM-free cache-disabled
rebuilds pass, with285 measured US build groups. All81 final
accounting/version/source checks pass per host on Windows and Linux; the
complete-index source-only gate is also required before publication.
The denominator, regional coverage,
1,972 provisional spans,14 unidentified boundaries and169 numeric aliases
are unchanged. This batch adds19,584 original-code comparisons once, for
2,642,250 cumulative; host reruns and compiler trials add no duplicate credit.
The upstream subset is44 implementations /2,424B;1,286 non-abort source work
items remain, with25 raw-equal,121 nonmatching and19 context-blocked candidates
in the bounded audit.

The private112B coordinate initializer remains nonmatching132B PSX/108B CDK,
with copy/observed-return context unresolved. The private204B basic-info updater
also remains excluded: its scalar form is200B, while a direct aggregate204B
near-match is not accepted as a defined-overlap scalar port and an explicit
snapshot grows to280B. The older event-list candidate and peer-only HOG,
streaming and linked-MIDI routines receive no additional SF1 credit. Original
locals/types, allocation extents and physical source folders remain unknown.
See [batch evidence](../config/reconstruction_batch34.json).

## Upstream reuse batch 35: current-state vector copies

The existing `MovementBasicInfoUpdateCurrent` adds136 exact bytes at
retail0x80048420 /prototype0x80048F5C, bringing the US configuration to
**198 routines /19,716 main-core bytes (2.0208%)**. Its complete body has one
unique full-byte hit per independently authenticated executable and the same
SHA256 in both:
`9430a60cbcbe22c72c11e46a5e5682f35402d14545f9d2565ef12d5f05c6d58d`.

Four16B groups at offsets64/80/96/112 replace the groups at0/16/32/48;
each fourth word is copied, whether payload or padding in an unknown original
type. The source interval[64,128) and destination
interval[0,64) are disjoint within a valid minimum128B record. The authored
four-word aggregate view is therefore not a partially overlapping assignment
or an original structure/local/allocation claim. All other bytes remain
unchanged and full `v0` is one. No null guards, globals, new storage, runtime
owner, assembly, constraints or toolchain changes are introduced.

The native body and retained batch32 owner are canonical after name
normalization. Natural PSX-default C matches both complete actual bodies.
Two reviewed callers per image select the guarded root+12 child or child+128;
these address flows do not establish a full object layout or reconstructed
caller C. Both wrappers overwrite the return word, so the callee's independent
machine-word result is retained without claiming an original C declaration.

All905 focused source/behavior checks pass per host on Windows and Linux.
New fixtures cover4-byte-but-not16-byte-aligned records, all16 copied words,
signed-bit extremes/arbitrary bit patterns, unchanged source/neighbors, native
high windows and optional-result/arity handling. The160-step original-code cap
is unchanged. This batch adds9,792 original comparisons once, for2,652,042
cumulative; host reruns, guards and compiler trials add no duplicate credit.
All eight genuine actual reports and fresh cache-disabled ROM-free rebuilds
pass, with287 measured US build groups. All81 final accounting/version/source
checks pass per host on Windows and Linux; the complete-index source-only gate
is also required before publication.

The upstream subset is45 implementations /2,560B;1,285 non-abort work items
remain, including25 raw-equal,120 nonmatching and19 context-blocked entries in
the bounded audit. Regional counts, the denominator,1,972 provisional spans,
14 unidentified boundaries and169 numeric aliases are unchanged.

The adjacent particle-mask136B trial remains private and uncredited:
scalar124B and defined-overlap snapshot176B are not matches. Its kind/point
globals were independently decoded and reuse existing views, but no speculative
volatile qualifier or undefined partially overlapping aggregate copy is used
to force a match. Prior coordinate/basic-info/event candidates and peer-only C
also remain excluded. See [batch evidence](../config/reconstruction_batch35.json).

## Upstream reuse batch 36: display payload lookup and radar radius

Two existing SF1 routines add192 exact bytes, bringing the US configuration
to **200 routines /19,908 main-core bytes (2.0405%)**:

| Routine | Retail | Prototype | Bytes |
| --- | --- | --- | ---: |
| EGSDisplayGetHA | 0x800CB6DC | 0x800C5EC0 | 68 |
| InterfaceSetRadarWorldRadius | 0x8003B2A4 | 0x8003B9B4 | 124 |

Both have independently authenticated complete unique entries in the actual
executables. The native and retained batch57/batch32 definitions are canonical
after name normalization. Natural PSX C is complete-exact in each image;
radar uses the already-supported `-G8 --dont-force-G0 --expand-div` profile,
not assembly, constraints or a matcher change.

GetHA reads root+32 and follows node+0/+8. A negative full-word selector returns
the first raw payload without reading its type or next, including NULL or an
otherwise invalid payload token. Nonnegative selectors compare signed16
payload+4 against the full selector, not a truncated key. Exhaustion returns
zero. Actual callers use the returned guest pointer and repeatedly pass-1.
Minimum root36B/node12B/conditional payload6B views do not establish original
types, allocation extents or caller C.

Radar divides98304 and-81920 by `signed32(uint32(radius)<<5)`, then stores both
low halfwords and returns the full second quotient. The old draft's81920 return
and constant vertical store were incorrect. Both divisions precede either
store. Retail0x80116678/0x8011667C and prototype0x8010FFF0/0x8010FFF4 are
independently GP-derived minimum2B views, not recovered original names/types
or new storage. Gap and surrounding bytes remain unchanged. The native-only
wrapped-zero guard invokes existing `_break(7,0)` before division or writes;
it never returns a success fallback. The original complete assembler BREAK7/6
guards remain intact, including unreachable overflow guards for these numerators.

All951 focused source/behavior checks pass per host on Windows and Linux.
New cases cover reordered/empty lists, selector width/sign and negative-path
no-reads, signed and wrapped denominators, both halfwords/full results,
neighbor preservation, retained high windows and optional-result/arity guards.
Six extra checks cover24 wrapped-zero BREAK7 paths using the existing explicitly
armed non-returning abort catcher. Its interception status6 is not a MIPS code.
Three existing independent scalar arithmetic cases also pass. The original
instruction limits are unchanged. This batch adds19,584 original comparisons
once, for2,671,626 cumulative; reruns, guards/traps and exploration add no credit.
All eight genuine actual reports and fresh cache-disabled ROM-free rebuilds pass.
All81 final accounting/version/source checks pass per host on Windows and Linux;
the complete-index source-only gate also passes before publication.
The genuine completed US report measures290 build groups; this is not inferred
from the number of new functions.

The upstream subset is47 implementations /2,752B. The remaining1,283 non-abort
work items include25 raw-equal,118 nonmatching and19 context-blocked entries in
the bounded audit. Regional coverage, denominator,1,972 provisional spans,
14 unidentified boundaries and169 numeric aliases are unchanged.
The new pinned SF2a2 text body and SF3d177 authored HOG wrappers were incrementally
read and Git-blob verified as leads only; the latter arrived after the frozen
source snapshot. Neither receives an SF1 import or match claim.

Particle136, a_prim64, Poly3FT68 and prior basic-info/coordinate/event candidates
remain excluded. GetTPage's60B audit versus64B MAP interval and
InterfaceDeleteBomb's72B versus376B interval remain unresolved, not assumed
padding or complete entry proofs. No peer bytes, SDK boundary gaps or private
compiler trials inflate coverage. See [batch evidence](../config/reconstruction_batch36.json).

## Existing-source animation lookup and stop (batch37)

Two more existing SF1 routines add236 exact bytes, bringing the US main core
to **202 routines /20,144 bytes (2.0647%)**. Both complete C bodies independently
match the actual retail and prototype executables with natural
`gcc-2.7.2-psx`, default assembler settings and no assembly, register constraints,
fixed registers, dummy stack frame or altered matcher.

| Routine | Retail | Prototype | Bytes |
| --- | --- | --- | ---: |
| `EGSDisplayHAGetHipMotionArray` | `0x800CB764` | `0x800C5F48` | 76 |
| `EGSDisplayHAStop` | `0x800CB994` | `0x800C618C` | 160 |

The hip lookup reads the block at root+12, requires low tag halfwordEFEF at
block-4, subtracts **both** bytes of the byte-swapped upper16 displacement,
and returns header+4 only for header byteEA. The authored minimum views are
root16B/tag4B/header1B, not original structures or an array allocation.
The unlisted batch38 draft instead added one offset byte and retained a
malformed raw dereference/native pointer return. Its consolidation under the
verified batch35 owner records both original and current hashes and a pinned
Git revision; it is explicitly not an unchanged-equivalence claim.

Stop calls the already verified GetHA with both full argument words and
returns45 for a null result. A negative signed payload+32 and nonzero
callback+28 invoke the callback with `(root,0x80000000,payload_word_36)`.
The removal node is reloaded from payload+0 **after** that call.
Real list removal precedes the halfword-1 at+4, flags load at+8, cleared+0,
word-1 at+44 and flags maskAFFFFFFF; success returns0. Payload48B is only a
minimum view. Both entire genuine direct callees execute in the original
behavior checks: GetHA68B and the **different** ListRemove164B retail/112B
prototype bodies. These existing callees receive no additional C credit.

Only the indirect callback is an explicit unverified boundary. Its authored
test token is not an executable entry. All three native words are compared
against the original call, including0/1/80000000/FFFFFFFF context values.
Four callback effects exercise post-call node/flags reloads, changed removal
nodes, cleared list heads and rewritten context. Native paths retain the
existing guest-call owner, never call a guest32 token as a native function
pointer and add no new runtime/storage owner.

All991 focused checks pass per host on Windows and Linux, plus31 authored
call-interpreter checks. The latter include real JALR target/link and delay-slot
semantics, a target/link-register alias and explicit rejection of non-O32
hooks. No actual instruction budget or real-callee validation is relaxed.
The final hip fixture keeps tag word loads aligned even for unaligned byte
headers and includes negative full tags; all20 affected checks additionally
pass per host after this input refinement. The two functions add19,584
original comparisons once, for2,691,210 cumulative. Reruns, guards, existing
callees and private exploration are not counted again.

All eight genuine actual reports and fresh cache-disabled ROM-free rebuilds
pass. All81 final accounting/source/version checks pass per host on Windows
and Linux; the complete-index source-only gate is required before publication.
The completed US report measures293 build groups, not202 original files.
The upstream subset is49 implementations /2,988B;1,281 non-abort
source work items remain. The bounded remainder is25 raw-equal candidates,
117 nonmatches and19 context blockers; Stop was outside that leaf audit.
HMD164 and CAS136 natural compiler residuals remain nonmatches, and the
TransMatrix36/48 boundary disagreement is unresolved. No peer import,
unverified callback or private trial increases these totals.
See [batch evidence](../config/reconstruction_batch37.json).

## Existing-source window-color setter (batch38)

The retained `src/game_batch57.c` color setter adds72 exact bytes, bringing
the US main core to **203 routines /20,216 bytes (2.0720%)**. Its complete
natural `gcc-2.7.2-psx` body independently matches actual retail
`0x80084DD0` and prototype `0x80083CE8`, with default assembler settings.
No assembly, constraints, fixed registers, dummy operations, artificial frame
or matcher/toolchain change is used.

`TextSetWindowColor` narrows its index to low8 and selects only indices0..6
with a20-byte stride. It writes the three low RGB bytes at slot+4/+5/+6,
returning the full selected guest address or zero. Invalid indices write
nothing. All branches and its direct jump remain inside the complete72B
routine; its sole return is at+64 with a NOP delay slot. Two aligned direct
call references are recorded per original image.

The linked roots `0x80120EF8` retail and `0x80121158` prototype use the
existing ordinary-RAM owner. Their incomplete array and typed20B record are
authored access views, not original names, declarations, storage allocations
or physical source attribution. Native and retained guest definitions agree
after recorded function-name substitution. The pinned upstream body hash
preserves source lineage. This seven-slot SF1 implementation is not the peer
games' eight24B/68B implementation.

All1,011 focused checks pass per host on Windows and Linux. The original,
native, retained guest and guarded dispatcher paths cover all256 narrowed
indices, high input bits, RGB truncation/boundaries, invalid no-write/zero
returns, all140 slot bytes and surrounding guards. Existing optional-result
and argument guards remain covered, without changing the interpreter or its
instruction budget. This adds9,792 original comparisons once, for2,701,002
cumulative; host reruns, guards and private trials are not counted again.

The upstream subset is50 implementations /3,060B;1,280 non-abort source
work items remain. The provisional inventory has1,973 spans, including15
explicitly unidentified boundaries; `0x80084E18` is only a boundary after
the verified color body, not a newly identified function. The denominator,
regional scope and169 numeric aliases are unchanged. The bounded remainder
stays25 raw-equal candidates,117 nonmatches and19 context blockers, since
this setter was outside that audit.

All eight genuine actual reports and fresh cache-disabled ROM-free rebuilds
pass. The final81 accounting/source/version/naming checks pass per host on
Windows and Linux. The completed US report measures295 build groups, not203
original source files. The staged source-only gate is required for publication.

The mini96 source has compiler residuals; sprite196 still has register/frame
differences and an unestablished zero-count return contract. Replay96 compiles
to100B, and the callback's reachable40B versus prototype48B physical interval
does not establish the trailing bytes' role. None is promoted. The SF1
initializer500 also remains distinct from the peers'336B/8-window/64-string
body; a failed shape search is not an absence claim.
See [batch evidence](../config/reconstruction_batch38.json).

## Existing-source infrared model registration (batch39)

`EGSDisplayRegisterInfraredModel` adds12 exact bytes at retail`0x800D0D90`
and prototype`0x800CB060`, bringing the US core to204 routines /20,228B
(2.0733%). The first natural PSX body, with existing SDA assembler settings,
stores the full input word at`gInfraredModel` and returns. Its complete
SW/JR/NOP body is independently matched in both actual executables. Tiny-entry
identity comes from the unique complete260B RegModel12+RegSniffer12+AnimateHMD236
neighborhood, not an isolated three-instruction lookalike. Neighbors gain no
new C credit.

The retained batch138 definition is pinned and hashed with its original
`SCUS_942.40.DEP` marker. Actual main-entry evidence is separate: that source
context does not prove main reachability or an original physical source path.
Its void/one-word interface is preserved, including directly dependent source
calls, declarations and legacy callbacks. The current marker now describes
the independently verified main entry. Both MAP listings name the global;
retail`0x80116520` and prototype`0x8010FE74` are minimum4B access views through
the existing RAM owner, not recovered types, allocations or initialization.

All1,031 reused-source/layout checks pass on each host. Full input words,
high/sign bits, guards around the destination, unrelated RAM, ordinary/high
guest windows and guarded optional-result dispatch are compared with the
complete originals. This adds9,792 comparisons once, for2,710,794 cumulative.
The dispatcher zero is authored void policy, not an inferred original v0
result. No assembly, constraints, artificial frame, interpreter or toolchain
change is introduced.

The upstream subset is51 implementations /3,072B. The inventory has1,975
provisional spans and16 unidentified boundaries;`0x800D0D9C` is not a newly
C-verified function. One separate DEP-context entry is consumed, leaving17;
the1,280 main non-abort backlog and25/117/19 bounded-audit remainder are
unchanged. Private Off44 is exact but not integrated across its real SDK
dependency/ABI; Packet84 has13/21 matching words in both natural forms.
Justification156/188 remains nonmatching. Already-certified NoIR20 is not
counted again. See[batch evidence](../config/reconstruction_batch39.json).

Separate regional verification reuses existing certified US source, not new
algorithms. Seven address-only aliases select independently observed Japan/PAL
RAM views while preserving every prototype branch and the default US values.
All12 complete US/prototype consumer probes remain exact. Regional progress
requires each actual shared-source linked body and the combined eight-version
report/fresh-rebuild gates; private header overrides alone earn no bytes.
The integrated regional batch adds148 per-version proofs /9,948 verification
bytes: Japan169/16,976B; English/Italian/Spanish167/16,884B; French/German168/16,904B.
These are not unique reconstructed bytes. That independently reviewed source
census is pinned to the prior203-routine US head; registration was left for
the published-round handoff and incremental follow-up below.

All eight actual reports and fresh cache-disabled ROM-free verifications pass
against the same combined source digest. The US report has297 build groups,
not297 original files. Final accounting/source/version/naming checks pass106
on Linux and105 on Windows, with only the existing unavailable-directory-symlink
case skipped on Windows and exercised on Linux. Publication additionally
requires the staged source-only guard and actual remote-main verification.

The subsequent regional-only registration follow-up independently verifies
the published204-routine US census. The same complete12B setter now matches
Japan`0x800D133C`, English`0x800D13CC`, French`0x800D1374`,
German`0x800D13E4`, Italian`0x800D14B4` and Spanish`0x800D15AC`.
Each uses its own decoded startup-GP-relative minimum4B global binding.
Unique complete260B neighborhood identity and both adjacent three-word entries
are checked; no genuine caller, regional MAP, original declaration/allocation,
neighbor C or extra unique reconstructed bytes are claimed. Existing bindings
are unchanged. This adds6 per-version proofs /72 verification bytes, not US
source or reconstruction credit; Japan is170/16,988B, English/Italian/Spanish
168/16,896B and French/German169/16,916B.
The combined follow-up regenerates all eight actual reports and passes all
eight fresh cache-disabled ROM-free verifications at one frozen source digest.
Final metadata checks again pass106 on Linux and105 on Windows, with the same
single Windows directory-symlink skip exercised on Linux.

### Round40: independently reconstructed sniffer registration

`EGSDisplayRegisterSnifferAnim` is a new complete12B C reconstruction at
retail`0x800D0D9C` and prototype`0x800CB06C`, not a retained-source reuse claim.
Both original MAP orders name the prototype entry and`gSnifferAnim`. The full
unique260B neighborhood independently identifies the second three-word entry
in each authenticated executable; an isolated store signature is insufficient.
The entire first natural PSX C body and then the actual tracked native/header
definition match both complete targets.

One full32-bit opaque animation word is stored through decoded startup GP into
existing ordinary RAM: retail`0x80116524`, prototype`0x8010FE78`. The minimum4B
view, one-word void API and parameter spelling are authored. No input word is
dereferenced or narrowed; no allocation, original declaration/type/path,
genuine caller or scratch-V0 return contract is claimed. Native/guest and
guarded dispatch use the same RAM owner; dispatcher zero is compatibility
policy, not original return-value evidence.

All34 focused display-state tests pass on each host. New coverage contributes
4,608 complete original/model/native/guest/dispatcher comparisons once across
three supplied input instances, including the identical US alias, for
2,715,402 cumulative. Full sign/high/all-ones/zero/random words, the complete
surrounding RAM arena and unrelated heap, exact one-word footprint, preserved
registers and invalid argument guards are checked. Existing display helpers
are regressions, not new comparison credit.

US coverage is205 routines /20,240B (2.0745%); upstream reuse remains51/3,072B.
The1,975-span provisional inventory now has15 unidentified boundaries: the
previous`0x800D0D9C` boundary is independently identified, not presumed from
adjacency. The existing model setter is counted once; neighboring HMD code is
not certified. The six non-US versions retain their prior counters and await
the next pinned published-delta review. All eight actual reports and all eight
fresh cache-disabled, ROM-free rebuild verifications pass at source digest
`55f3132b2797532caf3bc50411f64a0abb0398cec8951806ed64ea9fc77a0d7e`.
Final metadata/naming gates pass105 tests plus one expected Windows symlink skip,
and106 tests on Linux. Staged source-only and remote publication checks remain
separate gates.

### Round41: SDK coordinate reconstruction and regional sniffer proofs

`GsInitCoordinate2` is a complete112B native C reconstruction at
retail`0x800E90D4` and prototype`0x800E2D24`. Both prototype MAP orders name
the entry, the next boundary112B later and`GsIDMATRIX`. The complete normalized
entry is independently unique in each authenticated main core. First natural
PSX aggregate C and the actual tracked native/header definition are exact in
both executables. The existing scalar guest source is nonmatching: its
PSX132B/CDK108B trials are not promoted to retained-source exact reuse.

An authored minimum32B RAM view binds`GsIDMATRIX` at retail`0x80130110` and
prototype`0x80130208`. The minimum80B coordinate view describes observed fields,
not an original type, allocation or object size. Two full-word arguments select
parent and output. The32B copy to output+4 uses three/three/two-word stages;
parent goes to output+72, then output+0 becomes zero. Only unsigned parent0/1
skip the final link: otherwise output+72 is reloaded and output is stored at
parent+76. These are the only writes, including when their destinations alias.
Host C retains defined staged snapshots instead of assuming a whole32B snapshot
or memmove is equivalent. No original matrix payload is included.

The canonical native void interface is authored. The existing guest full-word
signature and compatibility result are retained and forwarded by dispatch;
that result is not compared with original scratch V0. Aggregate expansion also
reuses caller-saved argument registers, which are not declared preserved.
The prototype guest now reads every table word from its correct per-image base
through the existing typed RAM helper. No original local/type/parameter names,
genuine caller or physical SDK source path is claimed.

All46 focused SDK/display-state tests pass on each host. New coverage is4,608
complete original/model/native/guest/dispatcher comparisons counted once across
three supplied input instances, for2,720,010 cumulative. Full ordered access
footprints, complete RAM arenas, partial/self/source/parent aliases, opaque
words, high valid pointers, parent sentinels, actual preserved registers and
dispatch guards are checked. The existing34 tests and host reruns earn no
additional comparison credit. US coverage becomes206 routines /20,352B
(2.0860%);205 have prototype counterparts. The1,975-span inventory has15
unidentified boundaries. The retained-source backlog becomes1,279, while
exact retained reuse remains51 routines /3,072B.

The regional-only`5723b5a` sniffer delta consumes published US`1c2717d`.
Six complete12B entries are independently authenticated through whole-image,
core/startup-GP, unique260B neighborhood and complete store bindings. All1,018
regional target hashes and every prior binding are checked. These six proofs
add72 per-version verification bytes and zero unique reconstructed bytes.
JP becomes171/17,000B; PAL-E/I/S169/16,908B; PAL-F/G170/16,928B. New SDK112
remains uncredited in those six versions; neighboring HMD code is not certified.
All eight actual reports and all eight fresh cache-disabled, ROM-free rebuild
verifications pass at source digest
`e760eb2ae2e5a75ffeaee8d2137b9ce5ebe776fa1c8f06a53997788489a041cf`.
Final metadata/naming gates pass105 tests plus one expected Windows symlink skip,
and106 tests on Linux. Staged source-only and remote publication checks remain
separate gates.

### Round42: retained clock initializer and regional SDK proofs

The complete52B `EGSDeviceCounterInitSystemClock` is exact at
retail`0x800D88FC` and prototype`0x800D2380`. Both prototype MAP orders name
the entry and its next boundary52B later. Each authenticated main core contains
exactly one complete normalized counterpart. The genuine JAL targets
retail`0x800E4214`/prototype`0x800DDE24`, named `VSyncCallback`; its argument
is the full-word address of `ServiceCallbacks` at
retail`0x800D87E0`/prototype`0x800D2028`. Neither callee is new C.

The full pinned upstream `src/game_main.c:463` body, not another game's
reconstruction, supplies the algorithm and preserved zero-argument/fullword
return interface. First natural source-derived PSX52 and actual integrated
native/header C are exact in both originals; CDK48 remains a recorded diagnostic
nonmatch. This is one52B retained-source adaptation, bringing that subset to
52 implementations /3,124B. Current `device_counter.c` placement is port
organization, not an original physical source path.

Three independent minimum4/4/1B views clear retail`0x8011689C`,
`0x801168A0`,`0x801168A4`, or prototype`0x80110214`,
`0x80110218`,`0x8011021C`. Their adjacency does not establish a shared
allocation, original declarations, a64-bit clock or units. All clears precede
the registration request; neighboring bytes and provider mutations survive.
The existing production `sf_native_set_vsync` provider is reused without a
new SDK approximation. Tests isolate the original JAL as an arbitrary
dependency contract, not SDK registration or runtime callback execution.
The fixed callback is an address-only code label, not a formal callback ABI.
Retained-source provenance is independent of test routing: this routine uses
the dedicated `device_clock` dependency runner, not the generic retained-body
setup runner. Dispatcher arity checks accept both declared routes.

All91 focused clock/SDK/reference/device tests pass on each host. New coverage
is4,608 complete original/model/native/guest/dispatcher comparisons counted
once, for2,724,618 cumulative. Tests check both zeroed words, the precise byte
width, full guarded arenas, pre-call state, post-provider mutations, ignored
incidental SDK return, explicit original stack footprint, restored GP/SP,
result-pointer aliases and dispatch guards. The existing80 regressions, host
reruns and guards add no comparison credit. US coverage becomes207 routines
/20,404B (2.0913%);206 have prototype counterparts. The1,975-span inventory
retains15 unidentified boundaries, and the retained-source backlog becomes1,278.

Only regional commit`f38c729` is integrated from published US`f73e24b`.
Six complete SDK112 counterparts and their independently unique complete468B
camera callers/direct JALs are reauthenticated with full input/core/startup-GP
and matrix bindings. All1,024 configured regional target-byte guards are checked;
only six new entry/caller proofs are claimed freshly reviewed. The alternate
3804B caller has no complete normalized counterpart and remains uncredited.
Supplied32B matrix bytes agree but do not establish read-only state, runtime
initialization, an original type or allocation. Six proofs add672 per-version
verification bytes and zero unique C bytes. JP becomes172/17,112B;
PAL-E/I/S170/17,020B; PAL-F/G171/17,040B. New clock52 remains uncredited
outside US.

All eight actual reports and all eight fresh cache-disabled ROM-free
verifications pass at source digest
`742609488ea359b41377141f5c884a5d6179dc8ff0cc04627e6d9224954b8b44`.
Final metadata/naming gates pass105 tests plus one expected Windows symlink skip,
and106 tests on Linux. Staged source-only and remote publication checks remain
separate gates.

### Round43: retained point-source controls and regional clock proofs

| Routine | Retail | Prototype | Whole bytes |
| --- | --- | --- | ---: |
| EGSDisplayPointSourceOn | 0x800CD630 | 0x800C7DA0 | 92 |
| EGSDisplayPointSourceOff | 0x800CD68C | 0x800C7DFC | 76 |

Both complete pinned `fd6cfe6:src/game_batch148.c` bodies supply the algorithms,
not another game's reconstructed C. SF3 reports were control-flow/source leads
only; no peer C or header was imported. Both MAP orders, complete input/core
hashes, reachable startup GP and decoded original owner/callee references
corroborate the entries. On92 is standalone normalized-unique. Off76 has two
normalized hits in each executable; the complete168B On+Off pair is independently
unique and disambiguates it. The other Off-like neighbor receives no new credit.

First natural separate-return On100 was nonmatching in both actuals. One
equivalent short-circuit OR rewrite produces the complete92B match, preserving
read order and effects; no first-source claim is made. Off's first natural76B
source is exact. Four actual tracked native/header whole C builds are exact
with the existing PSX/G8/dont-force-G0 profile. No CDK search, assembly,
constraints, artificial frames, hints or toolchain/matcher changes are used.

Native and guest retain fullword slot arguments and fullword0/1 results.
On returns0 for an existing node OR absent frame; otherwise it stores Add's
complete returned node and returns1 even when that node is0. Off returns0
for an absent node; otherwise Remove precedes the clearing word store and
the result is1 regardless the helper's incidental outcome. No new null-slot
guard or narrowed boolean ABI is introduced. Existing genuine canonical Add
and Remove implementations are reused, not replaced with new approximations.
Native views reuse existing logical list-state handling; guest views preserve
the existing ordinary-RAM contract, not a new portable physical-alias contract.

The original-name `gPointSourceList` head is bound at retail`0x80116478`/
prototype`0x8010FDD0`. Its incomplete PS1 array spelling is an address-only
label for the minimum4B observed head word, not an array-extent claim.
The authored node/frame prefix exposes only8B. Neither view recovers an
original type, allocation, capacity or physical source placement.
`point_source_control.c` is port organization, not an original module claim.
Pinned reuse becomes54 implementations /3,292B. The dedicated
`point_source_control` test kind is separate from provenance; dispatcher arity
checks accept it alongside `upstream_named_reuse` and `device_clock`.
The generic retained runner still selects exactly its prior51 names.

The initial focused suite passes23 tests on each host: complete original
callers with complete genuine original list callees versus independent list
models and real native/guest/dispatcher paths, plus guards and the arity
regression. It checks the original's ordered accesses, full arenas, captured
fullword values, pool/head/state/light/result aliases, restored registers/GP/SP
and dispatch guards. Prototype assertion-only callee paths remain outside
supported cases. The final point/clock/arity regression passes34 tests per host.
New comparisons are4,608 counted once, for2,729,226 cumulative; existing
callee credit, guards, host reruns and regional model reruns are not recounted.
US coverage becomes209 routines /20,572B (2.1085%), with208 prototype
counterparts and1,276 remaining non-abort retained-source work items.

Only regional leaf commit`236baf1` is integrated, excluding its baseline-merge
parent whose tree equals pinned published US`fc049c8`. Six complete52B clock
entries and all1,030 regional target-byte guards are independently authenticated;
only six new clock proofs are freshly reviewed. Complete560B/568B initialization
caller variants have two independently unique contexts and full instruction/
reference/change accounting, including the inserted opaque JAL, resized branch,
PAL immediate and independently decoded indexed-halfword store base. They are
not normalized-equal, behaviorally equivalent or newly matched C. Registration
address contexts are unique complete52B counterparts, with no new callee C.
JP/F/G callback284 contexts normalize completely; PAL-E1012B and I/S1004B
contexts differ and remain opaque address bindings only. All refer to the
independently decoded4/4/1B state; no callback ABI/algorithm, shared allocation,
64-bit state, units, regional MAP or SDK-origin claim is added.
Independent original/effect-order models pass3,072 cases with arbitrary
registration mutations/returns, guarded arenas and preserved GP/SP.
Six proofs add312 regional verification bytes and zero unique reconstructed
bytes. JP becomes173/17,164B; PAL-E/I/S171/17,072B;
PAL-F/G172/17,092B. New point-source controls remain uncredited outside US.

All eight actual reports and all eight fresh cache-disabled ROM-free C
verifications pass at source digest
`7dfbdc466b5937d183214084210ef83e909ee39f8b64940c0c0c12ed318242fe`.
The measured US report contains303 build groups, not303 original source files.
Final metadata/naming/ownership/context checks pass99 tests per host, and
repository artifact guards pass another11 per host; no tests are skipped.
The separate point/clock/arity regression passes34 per host. Staged source-only
and actual remote-publication checks remain separate gates.

### Round44: regional point-source control proofs

Only regional leaf`000fc9d8b43adecf0ad9058fca4233e63e27c861` is integrated.
Its excluded baseline parent`5725d55` has the exact published`dfe9c8a`
tree. The14-path leaf changes regional configurations, inventories, evidence
and documentation, not shared C, headers or generated reports. Final combined
reports are produced separately by the US integrator.

The existing On92/Off76 source is verified in six more supplied executables.
Complete input/core hashes, reachable startup GPs, independently unique168B
pairs, complete232B callers, both head-address references and genuine complete
ListAdd100/Remove164 dependency contexts corroborate the bindings. The caller's
On/Off JALs are at+48/+112; its indirect call remains opaque, not a recovered
callback interface. Off76 still has two standalone normalized candidates per
region. The complete pair and caller disambiguate it; isolated short-signature
selection is not claimed.

Independent executions compare6,144 complete original point-control routines
and genuine regional list callees against ordered-effect/list models. They preserve
fullword slots, early rejects, accepted Add returning0 but caller returning1,
Remove rejection followed by clearing/return1, ordinary-RAM aliases, guarded
arenas and restored registers/GP/SP. These models establish no new regional
native/guest ABI, portable physical-alias contract, complete original type,
allocation, capacity or physical source placement.

Twelve regional proofs add1,008 per-version verification bytes and **zero unique
reconstructed C**. JP becomes175/17,332B; PAL-E/I/S173/17,240B;
PAL-F/G174/17,260B. All1,042 regional target-byte guards are authenticated;
only the12 new controls and their direct contexts are freshly reviewed.
US coverage remains209/20,572B (2.1085%); retained reuse remains54/3,292B.
The2,729,226 unique original-versus-C comparison total is unchanged.

Existing evidence is not compacted or weakened. Each region's On record owns
the new shared pair/caller/callee context; Off explicitly references it while
retaining its own entry, compilation and effect evidence. New reference tables
are lossless pipe-delimited rows with column names declared in the incremental
review. The unchanged1MiB source guard still applies.

The separate own-retained callback preflight remains private and uncredited.
First natural PSX allocator140/setter172 bodies do not match136/168; one
ordinary typed/structured rewrite remains nonmatching under both existing
compilers. No public C/API, constraints, padding, qualifiers, ABI, flags or
matcher policy are changed to manufacture a match.

All eight executable-backed reports and all eight fresh cache-disabled
ROM-free C verifications pass at source digest
`51ad4c396080c3e8e4edc77aef415b59624427d5c2bdb6724dd471a0ee04a388`.
Every prior per-function build-ledger row is preserved exactly. The US report
still has303 build groups; JP has262 and each PAL entry260. These are build
groups, not original source-file counts. Point/clock/arity regression passes34
tests on each host; the final ten metadata/report/naming/ownership/context
suites pass118 per host and source/artifact guards another11, without skips.
Normal source-only staging and independently confirmed remote publication
remain separate final gates.

### Round45: retained drawing-environment and CD initialization wrappers

The complete own pinned getter20B and initializer48B are independently named
by both prototype MAP orders. Their entire68B pair is unique in each
authenticated actual core; existing configured spans do not overlap it.
Retail entries are800D8B38/800D8B4C, prototype800D2648/800D265C.
The native source is`src/recovered/device_sdk_wrappers.c`; guest owners remain
the existing batch95 and game_main definitions, not inferred original files.

The getter writes the per-image`GsDRAWENV`ADDRESS to its mandatory fullword
output and returns0. It neither reads nor copies the SDK data. The mapped
128B`GsSetDrawBuffClip`owner context is independently unique after decoding
the indexed signed LH address bases at40/52; the generic normalizer alone
does not equate it and is unchanged. Its closed normal body is120B followed
by8 zero alignment bytes. Four genuine SH accesses at data offsets6/4/0/2
support only a minimum8B view, not a complete SDK type/allocation/capacity,
data contents or runtime immutability.

The initializer calls the genuine`CdInit`then`CdControl`references with literal
fullword operands14/128/0, discards both returns and returns0, including SDK
failure. Only this retained caller changes from fatal`sf_native_cdcontrol`to
existing nonfatal`sf_CdControl`; unrelated fatal-adapter callers stay unchanged.
No parameter buffer, extra caller dereference, error propagation, runtime
success or original formal SDK ABI is invented. Whole mapped336/316B SDK
contexts authenticate the real references, not logical function boundaries
or new SDK C. Production SDK/address owners are reused, not replaced by tests.

Initial private natural CDK20/48 whole C forms match both originals. After the
nonfatal-boundary correction, four final tracked native/header whole C proofs
also match under unchanged default CDK/G8/G0 settings. No forcing, qualifier,
barrier, assembly, padding, new flag, toolchain or matcher change is used.
The integrated form is not called the first source. Guest renaming, callers,
declarations, dispatcher and dedicated behavior routing remain consistent.

Per host54 focused tests pass without skips. The two new routines contribute
4,608 original-versus-C comparisons, counted once across three implementation
paths and three supplied input instances, not host reruns. This brings the
cumulative total to2,733,834. Guarded arenas, mandatory writes, output/result
aliases, SDK call order/fullword literals, arbitrary SDK returns including0,
provider mutations and restored GP/SP/registers are checked. Test-only SDK
hooks isolate caller effects; they certify no driver algorithm or hardware.

US coverage becomes211/20,640B (2.1155%), retained reuse56/3,360B.
The first combined attempt compiled all211 US bodies exactly but correctly
refused a report: the old unproven80B CdInit inventory span extended through
the next32 bytes. The proven48B body now ends at an explicitly unidentified
800D8B7C boundary using the existing inventory convention, leaving those32
bytes uncredited. All old entries/boundaries remain; the US inventory contains
1,976 provisional spans and16 unidentified boundaries, not a proven original
function count. Neither matcher guards nor matched intervals are weakened.
No new regional bindings are claimed; all1,042 old regional targets/evidence
remain unchanged. Combined executable-backed reports, fresh cache-disabled C,
final metadata/source guards and actual source-only remote publication are
separate final gates.

All eight executable-backed reports and all eight fresh cache-disabled
ROM-free C verifications pass at source digest
`24f79f6ca62ec49dbe9af389c7bbf43c125b0087c95c36238cc64bcf19efd611`.
Every prior per-function build-ledger row is preserved exactly; only the two
US entries gain these two routines. The US reports have306 build groups;
JP remains262 and each PAL entry260. Final metadata/report/naming/ownership
and source/artifact guards pass129 tests per host, including11 source guards,
without skips. Normal source-only staging and independently confirmed remote
publication remain separate final gates.

### Round46: retained tangent caller

`EGSMath_ValueTan` is independently named in both prototype MAP orders:
retail800D9464/prototype800D2F7C, complete100B. The whole retail caller has
one normalized hit in the authenticated actual core. The existing inventory
already ends this span at800D94C8; no boundaries or source intervals change.
Complete own pinned`src/game_batch31.c:1675`supplies the algorithm, not a peer
body or another game's certificate. Native`src/recovered/math_value_tan.c`
and the retained guest owner are authored port organization, not recovered
original physical source placement.

The full input goes to sine THEN cosine. Zero cosine writes0 to the mandatory
output and returns7 without division. Otherwise the full sine/cosine words
go to the genuine named ENGINE`EGSMathFIXDiv`; its full result is stored,
then status0 is returned. Existing SDK/engine port contracts and production
owners remain unchanged. No optional-output guard, approximate math, inferred
units, original formal ABI or callee C is introduced.

The first ordinary positive-cosine native form is a recorded100B NONMATCH in
both originals. One ordinary zero-cosine early-return rewrite is whole100B
EXACT in both, as is the final tracked native/header. The retained guest
positive form remains unchanged apart from removing its stale TODO.
Default CDK/G8/G0 settings are unchanged; no assembly, qualifiers/barriers,
constraints, fixed registers, padding, new flags or matcher changes are used.

Genuine JALs20/32/48 identify SDK`rsin`/`rcos`and the ENGINE divider.
Mapped rsin60,rcos160 and the genuine shared`sin_1`148 contexts receive zero
C credit. Four indexed signed LH address roles in each latter context are
independently decoded; only proven low16 address fields are qualified
privately. The generic normalizer alone does not equate them and is unchanged.
Original`rsin_tbl`80108F40 maps to actual8010F5A8, distinct from the original
`rcossin_tbl`label. These are address roles, not table payload/extent/type or
runtime-immutability claims. Relative internal SDK jump destinations are
checked separately. The engine's mapped184B identity context is NOT one184B
function: its conservative normal entry CFG ends148B, JR140/delay144, leaving
36 following bytes outside that entry CFG. Neither context gains callee C.

Per host64 focused tests pass without skips. The new caller contributes2,304
original-versus-C comparisons, counted once across three implementation paths,
three supplied input instances and256 cases, bringing the cumulative total
to2,736,138. Arbitrary fullword dependency results/mutations, both branches,
no division on zero cosine, mandatory output, output/result aliases, complete
guarded arenas, exact original access/stack footprints and restored registers,
GP and SP are checked. Armed test-only dependency hooks isolate caller effects;
they certify no SDK/engine algorithm or hardware behavior.

US coverage becomes212/20,740B (2.1257%), retained reuse57/3,460B. The backlog
is1,273 non-abort source work items. All1,042 regional targets/evidence and
the historical bounded CPU-leaf categories remain unchanged. Combined actual
reports, fresh cache-disabled C, final metadata/source guards and actual
source-only remote publication are separate final gates.

All eight executable-backed reports and all eight fresh cache-disabled
ROM-free C verifications pass at source digest
`8df0ab6e88f18317cce4ba3237ae82b9054b15f2fa6a8d0cc72f2066573833fc`.
Every prior per-function ledger row is preserved exactly; only both US aliases
gain the new caller. US reports have307 build groups; JP remains262 and each
PAL entry260. Final metadata/report/naming/ownership/source suites pass152
on Linux. Windows passes151 and explicitly skips one existing directory-symlink
audit because the host account lacks that privilege; Linux executes that audit.
Neither host skips any tangent caller/probe test. The11 source/artifact guards
also pass independently on each host and are included in those final totals,
not extra behavior-comparison credit. Source-only staging and independently
confirmed remote publication remain separate final gates.

### Round47: lossless regional evidence and tangent counterparts

The independently exact six-region tangent preflight originally remained
private and uncredited: its complete inline receipts would grow the existing
1,045,083B indented ledger to1,143,841B, exceeding the unchanged1 MiB source
guard by95,265B. No receipt was discarded and no cap or matching rule raised.
Canonical compact JSON reduces the original ledger to712,810B. Independent
whole-object and non-whitespace-token comparisons preserve every historical
proof, claim, string and review exactly. No schema, compressed payload,
deduplication, split storage or new reference mechanism is introduced.

The canonical writer rejects duplicate evidence keys before they could be
silently lost, and uses the existing source-only validator before writing.
Focused regressions cover legacy/compact full-ledger loading, rejection of
duplicate nested proof fields, the original expanded-ledger size failure and
the exact unchanged byte limit, including escaped Unicode. The final inline
ledger contains all six complete receipts, an explicit subset review and the
integrator's disposition:776,632B with271,944B remaining under the same cap.
Removing only those seven additions restores the entire old decoded ledger.
Historical209-census fields and exclusions are not rewritten as a212 census.

Only the existing tracked100B `EGSMath_ValueTan` source is configured in six
additional versions: Japan800D9B04, English800D9F3C, French800D9B74,
German800D9BE4, Italian800D9F84 and Spanish800DA07C. Independently complete
unique168B callers and real JALs20/32/48 corroborate each entry. All18 new
external bindings have whole independently qualified SDK/engine contexts.
The signed-LH table-address qualification does not silently alter the generic
normalizer. Neither those contexts nor their following bytes gain C credit;
the mapped184B engine context still does not establish a184B function.
Source, headers, inventories, global symbols and both US configurations remain
unchanged. Three thousand seventy-two regional original/ordered-effect model
cases are separate evidence, not new direct host-C comparison credit.

Configured regional targets become1,048: JP176/17,432B,
E/I/S174/17,340B and F/G175/17,360B. These600 regional verification bytes
add zero unique reconstructed C. US212/20,740B, retained57/3,460B,
1,273-source backlog and2,736,138 direct original-versus-C comparisons remain
unchanged. All eight final executable-backed reports, fresh cache-disabled C,
metadata/source gates and actual remote publication are separate requirements.

At source digest
`67eb7ce74659685e82c590aca5e3f5edc469af3a9262bc6e78bc9c7fe2c7a7d0`,
all eight executable-backed reports and all eight fresh cache-disabled C
verifications passed. Every previous per-function build-ledger row remains
identical. The15 focused storage/tangent checks passed on each host without
skips. Final source/provenance/policy checks passed242 on Linux without skips;
Windows passed240 with two existing filesystem-symlink privilege skips, both
executed successfully on Linux. No storage, tangent or model check was skipped.
Normal personal-main push, canonical remote/REST verification and exact-head
hosted CI are checked separately after the source-only commit.

### Round48: voice selection and low-byte XA query

Only own pinned SF1 source and the two authenticated executable inputs establish
these entries: `GetVoiceFromField`80B at US800C3470/prototype800BE96C and
`SysSoundIsXAPlaying`32B at US8006C180/prototype8006AAC0. Both prototype MAP
orders agree. Main independently links the complete tracked native and guest
bodies against both originals: eight ordinary default-CDK exact C links, with
no source variants, additional flags, assembler changes or ABI forcing.

Voice scans original bit positions0..23, counts set bits from zero and compares
against the signed low16 selector, returning the selected position or fullword-1.
The retained partially initialized low-byte carrier and unsigned/fullword
selector comparison require two explicit repairs. This is not a claim that the
old decompiler body was unchanged equivalent C. Selector65536 aliases0;
65535 is negative. No SDK allocator identity, voice-record type or capacity is
transplanted from either peer game.

XA preserves the unchanged retained low8 algorithm after the genuine
`PlayingXA` call: word256 returns0 and511 returns255, not boolean1.
The identical unlisted batch38 duplicate is explicitly consolidated under the
existing batch35 owner. The genuine12B dependency loads a complete anonymous
word: real boot GP80115C68+1988 yields US8011642C, whereas
GP8010F600+1932 yields prototype8010FD8C. The existing production getter now
selects exactly those observed views instead of a fixed retail address.
Native host and selected guest bodies reuse that same existing implementation,
not the worker's observed-word fixture. Its minimum4B view, whole reference
bytes and host selection receive zero additional C matching credit.

The first all-eight generation built every214 US function exactly, then both
US report guards correctly rejected the old424B provisional inventory interval
at8006C180. The complete XA body is32B, not424B. Both US inventories now
use the established explicit `unidentified_code_after_reconstructed_function`
marker at8006C1A0, preserving the remaining392B as unmatched code through
8006C328. This is not a claimed following function, inferred name or extra C.
Every old inventory record, every other provisional span and all212 previously
configured spans are unchanged. Provisional spans become1,977, including17
explicitly unidentified boundaries. Initial nonzero logs are preserved; they
are not passing reports. No matcher, guard, extent, schema or compiler changes
were needed.

The46 focused audio checks pass on both Windows and Linux without skips,
including genuine original getter execution, native/guest/dispatcher paths,
signed-selector aliases, all low8 values with high-word variations, guarded
word windows and wrong-version/GP-offset decoys. The initial Windows run had
14 guest-symbol lookup failures; ordinary existing-pattern DLL test-export
declarations fix those without altering either reconstructed body. The initial
failure is retained privately. Helper-selection tests require the one canonical
existing getter and fail closed if it is missing.
The first final-policy pass also rejected the missing standard machine-readable
duplicate-consolidation receipt. Recording its2-to1 count, both owners,
removed-body hashes and preserved Git lineage fixes that metadata omission
without weakening the source-migration guard or changing C. Both initial
policy failures are retained; the interrupted fresh run is not passing evidence.

The new19,584 original-versus-C comparisons are counted once across hosts:
two routines times three implementation paths times three supplied input
instances times1,088 cases. There are two distinct executable hashes, not
three. Additional micro-regressions, guards, reruns, worker fixture/caller
checks and the12B reference callee are not recounted. Cumulative direct
comparisons become2,755,722; US214/20,852B, retained59/3,572B and backlog1,271.
Six-region totals and all historical regional evidence remain unchanged.
The private regional20/48B wrapper proofs still fail existing inventory
boundary checks and gain no configuration or credit. Private SDK
`SetDrawMove`96B remains uncredited pending its separate guest-adapter review;
all previous nonmatch and pre-C contract holds remain stopped.

All eight executable-backed reports, fresh cache-disabled verification,
final metadata/source-only gates and normal remote publication remain required.

Final combined gates pass at immutable source digest
`012311e19cc2f8ce31d9207efeffbdb17211280f50a61b5bc5abebf7957e9bc8`:
all eight actual reports552.78s and all eight cache-disabled verifications770.18s.
The final policy suite passes244 checks on Linux without skips; Windows
passes242 with only the same two filesystem-symlink privilege limitations,
both executed on Linux. All old per-function build rows remain identical,
both US reports have311 groups/214 matches/1,977 provisional spans and the
six regional report payloads remain byte-identical. Regional inline evidence
remains776,632B with every historical decoded object untouched. Source-only
staging and actual remote publication are separate final gates.

### Round49: regional SDK-wrapper boundaries and exact counterparts

This bounded review consumes published US commit`396f375` and only its
already-certified `EGSDeviceGraphicsGetDrawingEnvironment`20B and
`EGSDeviceCdInit`48B wrappers. The authored native source and header remain
byte-identical. No compiler/profile/flags/layout, matcher, source schema or
per-file cap changes, source variants, other-game address/ABI transplants or
new candidate census are involved.

Main independently authenticates all seven complete actual inputs, scoped
cores and real startup GP values. Complete20/48B entries, their68B pair and
the108B boundary context are independently unique in every region. The SDK
label's mapped128B owner context is independently qualified, including two
individually decoded indexed signed-LH operands at40/52, index scale2 and
table-base distance156. SH offsets6/4/0/2 establish a minimum8B view, not a
recovered complete SDK type, allocation, initial contents or physical source
path. That mapped context contains closed120B code plus8B zero alignment;
neither gets C credit. Genuine mapped CdInit336B/CdControl316B contexts are
reference-only, not assertions about their complete logical function extents.

Drawing writes the observed SDK address word to its mandatory output and
returns0, without reading SDK data. CD calls genuine CdInit and then the
nonfatal control entry with raw words14/128/0, ignores both returns including
failures, and returns0. No formal SDK pointer/parameter ABI or runtime success
is inferred. Main reexecutes6,144 original/ordered-effect-model cases,512
per complete entry, checking output aliases, low/high arenas, arbitrary
dependency returns/mutations, event order and complete heap/global/stack and
GP/SP/preserved-register effects. These are not new direct host-C comparisons;
worker/main/host reruns are counted once. Existing US/prototype
native/guest/dispatcher wrapper regressions pass20 checks on each host,
without skips, but are already counted historical comparisons.

The original private C proofs correctly failed the unchanged inventory guard:
drawing's actual start was absent and CD had an80B provisional span. Each
regional inventory now inserts exactly two ordinary existing-pattern records:
the drawing start as a shared-C candidate requiring an independent compiled
fingerprint, and CD's closed END as explicitly unidentified code. CD48B is
followed by32B unmatched code, not a newly named or C-matched function.
Every old inventory record/header and all1,048 old configured spans remain
identical, with no byte loss or code-denominator change. Provisional spans
increase by two per region; this is not a final game-function census.

Main's twelve first ordinary whole-C links all match without cache hits at
the preflight source digest
`012311e19cc2f8ce31d9207efeffbdb17211280f50a61b5bc5abebf7957e9bc8`
in89.22s; each private/proposed-full linker is identical. The original twelve
zero-credit/blocked receipts and their67eb source/probe scope remain verbatim
historical snapshots, including the original proposed-review fields.
The separate nested main-integrator verification contains main's new complete
C ledgers and independent reference/effect disposition. It does not claim
that old proof bytes were compiled at a later digest. Pruning precisely these
twelve added receipts and their one new review restores the entire previous
decoded ledger, including historical209 aggregates/root pin, alias, exclusions
and R47 tangent evidence. The canonical complete inline ledger is979,813B,
leaving68,763B under the unchanged1MiB cap; no evidence is dropped, externalized
or compressed into opaque data.

Configured regional targets become1,060: JP178/17,500B,
E/I/S176/17,408B and F/G177/17,428B. The408 regional verification bytes add
**zero unique reconstructed C**. US214/20,852B, retained59/3,572B,
backlog1,271 and cumulative2,755,722 direct original-C comparisons are unchanged.
SDK data, mapped dependencies/owner, alignment and following code receive no
extra C credit; every unrelated private/nonmatch/pre-C/absent-identity hold
remains stopped.

All eight executable-backed reports, fresh cache-disabled verification,
final metadata/source-only gates and normal remote publication remain required
at a new immutable source digest after integration.

Final combined gates pass at immutable source digest
`a9f8c5590bb637dafa99e52df07f3e3915dbe2d463983bc61600b422ad461b30`:
all eight actual reports663.33s and all eight cache-disabled verifications673.20s.
Final policy passes244 Linux checks without skips100.82s; Windows passes242
with only the same two filesystem-symlink privilege limitations24.29s, both
executed on Linux. All1,488 version-specific build rows are exact and all1,476
old rows are identical; both US report payloads stay byte-identical.
JP reports266 build groups/1,765 provisional spans; all PAL reports264 groups,
with1,767 spans in E/I/S and1,764 in F/G. US remains311 groups/1,977 spans.
These are provisional spans and build groups, not original file/function counts.
The complete inline ledger remains979,813B with all historical objects intact.
Source-only staging and normal remote publication are separate final gates.

### Round50: independently reconstructed fullword XA queue predicate

`SysSoundIsXAQueued` is independently authored from the own named November
prototype `0x8006AF10`/24 and supplied US counterpart `0x8006CB3C`/24.
Both3798-entry MAP orders agree. The whole six-instruction entry is unique
in all three supplied inputs; USv1.1 remains an identical-executable alias,
not another unique reconstruction. A fixed prototype LUI high-half search
initially found zero retail candidates and is not passing evidence. Decoding
the genuine RAM LUI/LW constructor independently qualifies its8012-to8013
high-half relocation, leaving all other words and comparison constants fixed.

An unmodified88B neighborhood, consisting of the preceding64B tail and this
complete24B predicate, is also independently unique. Its four genuine RAM
LUI/low pairs and one genuine JAL are individually qualified. This does not
claim that the structurally different playback parent is an equal complete
188B function. The parent, JAL target, adjacent halfword stores and data
remain reference-only with no additional C, original type or ABI credit.
Detailed authored addresses/hashes/roles are in `reconstruction_batch50.json`;
no original instruction payload is published.

The function reads only the full aligned word at US`0x80128DAC` or prototype
`0x8011EB30`, returning1 exactly for`0xFFFFFFFD` and otherwise0. It is not
lowbyte truthiness, boolean storage or a reconstructed queue-state machine.
The anonymous minimum4B scalar view and nullary uint32 port API recover no
original global name/declaration/owner/allocation/initialization/units or formal
ABI. All six instructions are reachable, ending at JR16 with the actual
SLTIU1 return delay20; there are no alignment or borrowed tail bytes.

The first ordinary private scalar C links exactly in both distinct originals.
The first actual tracked native **and** guest bodies then independently match
both originals: four complete24B links, default CDK, no extra assembler/compiler
flags, variants, qualifiers, barriers, volatile, layout/ABI forcing, assembly,
new types or matching guard/profile/schema changes. A contemporaneous SF3
same-name24 notice arrived after own native discovery and private authorship;
its public C/header body was not read or imported. This is neither retained
source reuse nor SF3 C credit. Original source-file ownership is unavailable.

Focused checks pass48 on Windows28.07s and Linux77.86s without skips.
The new predicate contributes4,608 direct original-C comparisons:
512 cases across three supplied versions and native/guest/dispatcher paths.
They cover every lowbyte value, every32bit sentinel flip, fullword/low16/low24
decoys and randoms, a four-byte-only original memory window with exactly one
read and no mutation, realGP preservation, version decoys, adjacent guards,
dispatcher result aliases and nullary guards. The existing original interpreter
lacked register XOR26; its ordinary bitwise semantics and six hand-encoded
regressions are added, not bypassed. A required missing host API export
declaration is also added; both initial diagnostics are retained privately.
The matching C algorithm, data view, profiles and guards remain unchanged.

Insert only the newly evidenced US start, ending at the existing`0x8006CB54`;
do not rename or certify the following code. All old inventory records remain.
US coverage becomes215/20,876B (2.1397% of unchanged975,656B), with1,978
provisional spans and313 report groups, not original file/function counts.
Retained reuse remains59/3,572B and backlog1,271; direct original-C
comparisons become2,760,330. All six non-US configurations and the complete
979,813B regional ledger remain unchanged; no regional or dependency C credit.

The independently grounded stereo12 getter's first ordinary CDK16/12 and one
unchanged existingPSX16/12 trials are identically nonmatching and stopped.
Its earlier unaligned byte binding rejection happened before compilation.
The master20 getter's prior CDK/PSX hold is excluded before any new C or repair.
Neither getter, its held code or any other private draft is retried or credited.
All eight executable-backed reports pass in809.42s, followed by eight fresh
cache-disabled verifications in738.49s, at immutable source digest
`e1c984797a5116b7355c418e02b7d4c298e53e59e8e8dd23e78131dffba9bba7`.
All1,490 function rows are exact and all1,488 old rows are identical; the six
regional report payloads and complete regional ledger are byte-identical.
The actual313 US report groups include the additional split unknown range;
they are not an inferred original source-file count. Final matching,
ownership, provenance and source-safety checks pass244 on Linux136.29s and
242 on Windows32.01s, with only two established Windows symlink-privilege
limitations; both omitted filesystem checks execute on Linux. Publication
stages only the36 owned source, test, documentation and progress-metadata paths.

## Executable-led linear3 caller and published queue regional extension

`EGSMathINT_SolveLinear3VectorEquationForParameters` is independently reconstructed
from the own prototype MAP and actual executable, not a peer or retained-body
import. Its complete88B US body at`0x800DB3C4` has SHA256
`6bb55d1af558ba1b16af320f5ae6fe660f271bcfcef0db55e56e208ed4935290`;
the named prototype at`0x800D4F8C` has SHA256
`7b8f58c7d9867f330f6a34b4d9dc964b93a1219116c40cac1ec8a243476ae01f`.
Both3798 MAP orders agree. Each complete root is independently unique in
all three supplied inputs, with only genuineJAL64 relocated. Before first C,
all215 then-canonical and194 historical C-outcome intervals were excluded and
1536 original-only opaque-provider cases established the bounded caller view.
The valid-field incoming scan was performed AFTER first C: genuine entryJALs
are US80071F74/prototype80071B04 and no valid external interior transfer was
observed. This timing is not rewritten as a pre-C audit or whole-game guarantee.

The caller reads12 fullwords at offsets0/4/8 of four stride16 records into a
local48B field-major array BEFORE one provider call. Minimum input extent is
60B, not an inferred64B allocation or original structure. A1 remains an opaque
fullword, not a guessed output pointer/type/extent. Full providerV0 is returned
unchanged, not a normalized status. The ordinary signed0..3 index reproduces
the original bounded SLTI loop and indexed source reads avoid advancing beyond
the minimum input object. Its72B frame/local+16/RA+64/JAL64/JR80/NOP84 are
fully included; there is no alignment credit.

First proper native AND guest ordinary CDK/G8/standard-G0 C each match22/22
words in BOTH originals. Actual tracked kernels also match all four complete
linked bodies after the host-only export declaration repair. Neither kernel
has source/qualifier/barrier/assembler/ABI forcing variants. Production moves
only the retained caller owner out of`game_batch148.c`, preserves its
`sub_800DB3C4` lineage and historical source-migration fields, and uses a narrow
adapter through the existing guest-address mapper to unchanged`sub_800DA628`
and its three real static helpers. Original file ownership/types remain unknown.

The providers genuinely differ: prototype800D43B4/2700B versus
US800DA628/3100B, with33 versus41 closed directJ sites and different offsets
for three calls each to already-canonical scale104. Full native hashes and
closed extents are reference evidence, not solver C certification. The
prototype MAP name`EGSMathINT_Solve3LinearEquationsIn3Unknowns` is not applied
as unsupported identical-US-body attribution; the existing US identifier is
retained. Neither provider, existing scale104, caller entries, data nor alignment
adds C credit, and neither is the peers' different1772B solver.

The normal host selector includes the actual retained US provider and all
three helpers. A separate armed caller-contract profile replaces ONLY that
provider boundary. Prototype host composition also uses the same retained US
backend, explicitly NOT the original prototype solver. The first Windows
helper-export mismatch was repaired using existing SF_API, empty in PS1
matching. The CRT-free harness's missing string.h was resolved with bounded
little-endian width1/2/4 test-memory adapters, not SDK/compiler/profile changes
or a production-helper transplant. Both hosts initially passed79 tests with
one ownership-fixture setup failure; forwarding profile kwargs through its
existing setup closure yields80PASS/no skips, Windows24.53s/Linux85.98s.

New enumerated original-C CALLER comparisons are4608 opaque contracts,
384 high-native-window cases and288 same-retained-US-backend compositions:
5280 counted once across both hosts, cumulative2,765,610. The288 compose the
same existing backend on both sides and certify wiring, not either original
solver. Ten dispatcher alias/snapshot/arity/null-result model cases, six
dependency ownership checks and1536 pre-C original-only cases do not increase
that counter. All35 earlier integer-linear regressions remain covered.

Only previously published44ec202 `SysSoundIsXAQueued`24 is extended to six
distinct non-US configurations. Main independently authenticates the exact
seven-source-path alternate-index tree, all seven EXE/core/startup/realGP
guards, each unique complete24 and separate preceding64-tail+predicate24
context88, and6144 original/effect-model cases. Only four individually decoded
actual RAM constructors plus genuineJAL36 vary; all other words/constants stay
fixed. Six fresh affected-only native C links are whole24 exact, cache0,
with full proposed/probe linker scripts identical. These regional model cases
are not direct US host-C comparisons, and144 regional verification bytes add
zero unique reconstructed C, parent188/callee/adjacent-data/type/ABI credit.

Six function receipts plus one review append to the COMPLETE historical inline
ledger. Pruning precisely those seven objects restores the entire previous
decoded AND encoded979813B object, including historical209/root/alias/R47/R49,
pending-zero-credit and stopped-C/reference claims. Main adds its own complete
reference/C/effect disposition only to the new review. Canonical size is
1041652B, leaving6924B under the unchanged1MiB cap: no truncation, reference
substitution, deduplication, schema/guard increase or inventory edits.
All1060 previous regional configured spans and every provisional count/core
denominator remain unchanged. Final all8 gates must independently preserve
all1490 old function rows and establish1498 exact rows at one immutable digest.

US coverage becomes216/20964B (2.1487%), with1978 unchanged provisional spans,
1762 unmatched. Regional targets become1066: JP179/17524B,
E177/17432B,F/G178/17452B,I/S177/17432B. Retained reuse stays59/3572B;
the separately measured source backlog becomes1270. Extra matcher private
Move76/Length112/DeleteSprite72/DeletePoly72/AddMovie44 remain unintegrated,
zero-credit source leads. Every private nonmatch/pre-C/absent-identity hold,
including the two unresolved DeleteGLine interior transfers, stays stopped.

All eight actual executable-backed reports pass in947.04s at immutable source
digest`2b35527cc88fa75e55a01bddac97640e0318f8d1a5d445781a7610744485a129`.
Main independently checks all1498 exact rows and every1490 prior row unchanged.
The actual US report has315 build groups (not an original source-file count);
Japan has268 and the five PAL entries266 each. Fresh cache-disabled verification,
final policy and source-only publication are separate gates.
The focused final policies pass250/no skips on Linux140.96s and
248 on Windows24.93s with only two existing symlink-privilege exclusions;
both filesystem checks execute successfully on Linux.
All eight fresh cache-disabled rebuilds subsequently pass in832.30s at the
same immutable digest. Publication stages only54 owned source, test,
documentation and progress-metadata paths, with1498 exact rows, all1490 prior
rows preserved and every inventory/historical source-migration record intact.

## Executable-led square-root callers, round 52

`EGSMathFIX_ValueSquareRoot` at US800D9374/prototype800D2E8C and
`EGSMathINT_ValueSquareRoot` at US800D93A4/prototype800D2EBC are two complete48B
callers. Each forwards full A0 to its provider, stores the full returned word
at unchanged A1 after the call, and returns explicit0. The authored port views
require only a4B output; original types, units, capacity and formal ABI remain
unknown. This is caller reconstruction, not proof of either SDK algorithm.

Before C selection, both3798-entry MAP orders,194 old C outcomes, the current
matching set and later pending/held ranges were checked. The generic48B wrapper
has four candidates per input and is not identity evidence. A complete named
five-wrapper240B context uniquely grounds these two roots, with only five
genuine JAL target fields varying. Independently unique SDK160/144B contexts
ground the provider entries; only their genuine LH low field varies against a
fixed LUI plus dynamic index. Neighbors, table data and SDK bodies add no C
credit. All unknown and actual-US numeric observations remain checked; twelve
conservative PAL collisions were resolved only by authenticated executable,
GP and complete native-context namespaces.

The first proper ordinary CDK native/guest links match both distinct originals
for both roots: eight whole48B links, each12/12 words. An earlier Windows
frontend refusal happened before compiler invocation; the identical first C,
headers and flags were then used on Linux, without variants or forcing.
Tracked production kernels also match all eight links after guest stores were
routed through the existing width4 bus boundary on hosts; PS1 still emits the
direct SW. Raw RAM0 is not silently treated as an invalid pointer. The matching
host fixture maps raw RAM to its canonical mirror and preserves high native
pointer tokens.

The existing `sf_SquareRoot12` and `sf_SquareRoot0` production boundaries and
their retained SDK bodies remain unchanged and unverified. Normal host
numerical/model/behavior selections are unchanged. A separately armed,
caller-only contract fixture replaces only the two dependency adapters and
aborts if unarmed; its cases do not certify a numerical backend. The focused
caller, dependency-ownership and inventory/census checks pass92/no skips on
each host. The5,376 new direct original-caller/C comparisons are counted once
across hosts, bringing the cumulative scoped total to2,770,986. The3,072
pre-C original-only model cases and dispatcher checks are separate.

The old unknown96B inventory parent is split losslessly into48/48, with no
remainder or neighbor credit. Every other inventory row, bespoke evidence,
historical alias footer and source-migration record is preserved; two unrelated
generator changes were rejected. US coverage becomes218/21,060B (2.1585% of
975,656B), with1,979 provisional spans and1,761 unmatched. These are newly
authored owners, not retained-source or original-TU discoveries: retained reuse
remains59/3,572B and the source backlog1,270. All six regional configurations,
inventories and historical evidence remain unchanged; their1,066 targets add
no new verification bytes in this round.

The all-eight actual reports pass in902.94s at immutable source digest
`b9cc564c69ecb508c8c373b7d0813aebdb9b0e664aeffa043ca3018b08a53000`.
The actual US report has317 build groups, not an original source-file count.
Final focused policies pass253/no skips on Linux114.81s and251 on
Windows25.66s, with only the two existing symlink-privilege exclusions;
both filesystem checks execute on Linux. An earlier policy invocation against
the stale216/1,978-span report correctly rejected its mismatch with the new
218/1,979-span scope. The unchanged source and tests pass after report
regeneration; the initial rejection logs are retained privately.

All eight fresh cache-disabled rebuilds pass in774.56s at that same digest.
Every1,502 current row is exact and all1,498 previous rows are unchanged.
The source-only publication contains42 owned source, test, documentation and
progress-metadata paths; no game inputs, generated binaries, pending private
C, narrow-data tooling proposal or regional-storage changes are included.
All six regional report JSONs are byte-identical to the prior publication;
only their build/provenance source fingerprints are regenerated.

## Where MAIN global symbol bindings live

The MAIN `global_symbols` list is kept in `config/ps1_matching_globals.json`
(`{"global_symbols": [...]}`), named from `config/ps1_matching.json` by
`global_symbols_inventory`, so the hand-maintained configuration stays below
check_repo's 1 MiB limit. Read the configuration through
`tools/matching_config.py` `read_config` (or `matching.load_config`), which
expands the list inline; add new data bindings to the globals file.

## Explicit narrow original-data bindings

`global_symbols` entries may declare `access_width` as the JSON integer1,2 or4.
This is a reviewed data-access width, not an inferred original C type or a
directive to change compiler output. The address must have that natural
alignment, and its existing bounded `size` view must cover at least the access.
For example, an independently qualified two-byte view at an address ending
in`...36` can declare `access_width: 2`; declaring4 still rejects that address.

Omitting the field preserves the existing word-alignment requirement, even
when `size` is1 or2. View size alone does not identify an access width.
Unsupported/non-integer widths, insufficient views, invalid RAM extents,
reserved or conflicting names still reject. Code/dependency, GP and read-only
data alignment remain separately enforced. Prototype remapping preserves the
explicit declaration; an incompatible smaller prototype view rejects rather
than inferring a narrower access.

This tooling change does not introduce data allocations, merge separate
globals, relax GP-range checks, certify callback contracts or reopen stopped
C targets. All eight existing configurations,1,502 matching rows and539
global bindings retain byte-identical linker outputs. New actual game data
bindings still require independent native qualification and exact whole-C
link/report verification; no new routine or byte credit follows from accepting
an address.

The tooling-only source freezes at
`5e7ce290d05f955172ad1dd44a296cdd10de92fdd1988c4fa9a7e4815d9489aa`.
All eight actual report/provenance rebuilds pass in883.66s. The focused linker,
probe and source-safety regressions pass90/no skips on Linux and89 on Windows,
with the existing symlink-privilege exclusion. Final policies pass276/no skips
on Linux99.76s and274 on Windows16.98s with the two existing filesystem
exclusions. No game C, headers, configuration bindings, inventories, historical
evidence or matching counts are changed.

All eight fresh cache-disabled verifications also pass in 711.62s at the same
source digest. The measured source-only delta is 19 paths: the linker tool,
focused tests, this documentation and 16 build/provenance fingerprints. All
eight report JSONs and all 1,502 prior function rows remain byte-identical;
US coverage stays at 218 routines / 21,060 bytes, with zero new C credit.

## Executable-led trigonometric value callers

The separately reconstructed `EGSMath_ValueArctan`, `EGSMath_ValueSin` and
`EGSMath_ValueCos` are complete 48-byte callers in both distinct SF1 originals.
Arctan forwards full A0/A1 and retains A2 as its output address; Sin and Cos
forward full A0 and retain A1. Each stores the opaque provider's full V0 once
after the call and explicitly returns zero. The authored output view is at
least four bytes; original types, units, capacity, status and formal ABI remain
unknown.

Both 3,798-entry prototype MAP orders and the unique complete five-wrapper
240-byte context ground their names. Only five genuine JAL fields vary; the
Arctan delay-slot A2 retention remains fixed and differs from the other four
wrappers. Independently unique complete `ratan2`/`rsin`/`rcos` native reference
contexts span 384/60/160 bytes. Their genuine encoded transfers and live
LUI/dynamic-ADDU/LH address fields identify entries only, not SDK algorithms,
table types, allocation extents or additional C.

Before any C selection, 332 pinned metadata inputs and 70,030 conservative
observations were checked against both address namespaces. All 58 intersections
resolve through fresh executable hashes to explicit separate PAL entries or
containing reference-only contexts, not unknown-scope exemptions. Old 194
original/emitted outcomes, current 218 slots, pending eight / 464 bytes,
17 stopped targets, 87 original/emitted outcomes and two prototype-only holds
remain disjoint. The interval-only handoff independently rechecks 141 native
span hashes across 142 observations; no private C receipt, source patch or held
body is imported or retried.

The first six native links match completely. An initial guest probe header
omitted the existing `sf/recovered.h` store macro and failed to link; this
diagnostic remains preserved, not relabeled as a C match or nonmatch.
Adding that repository header, without changing any candidate body, macro,
type, qualifier, compiler flag or linker binding, gives six complete guest
matches. All twelve tracked native/guest links also match all 12 words.
The Linux-only frontend's earlier Windows invocation rejection likewise
occurred before a compiler trial and is retained separately.

The port uses the unchanged PS1 direct-SW / host width-four bus boundary,
including raw RAM address zero and registered high native-pointer tokens.
Normal profiles retain the three thin adapters to existing SDK/host boundaries;
the separately armed `trig_caller_contract` replaces only those adapters.
Unarmed use aborts. Six production-adapter cases verify fullword forwarding
through existing host instrumentation, not original numerical algorithms.

Focused caller, production-adapter, ownership and inventory checks pass
180 cases without skips on both hosts. New direct original/C comparisons total
8,064: 6,912 low-arena, 864 RAM-zero and 288 high-pointer cases, counted once
across hosts. The cumulative scoped total is 2,779,050; the 4,608 new
original-only pre-C cases and adapter/dispatcher checks add no direct C credit.

Only the prior provisional 48/96-byte spans become three exact 48-byte starts.
All other inventory rows, prior evidence tokens, historical naming annotations
and the per-image footer alias remain unchanged. US coverage becomes
221 routines / 21,204 bytes, with 1,980 provisional spans / 1,759 unmatched.
Retained-source reuse stays 59 routines / 3,572 bytes and backlog 1,270.
The unchanged regional ledger remains 1,041,652 bytes with 6,924 bytes of cap
headroom; this round neither adds regional C nor redesigns its storage.

The immutable source digest is
`27544eda90e2758dcd05b38480a8c216075fac613ed18645490ffa903a5cca6c`.
All eight actual report rebuilds pass in981.3624939s; US reports measure
319 build groups. Final policies pass278 Windows cases with the two existing
filesystem-symlink exclusions, and280 Linux cases without skips.
All eight cache-disabled fresh verifications pass in790.7188411s at the same
digest. All1,508 current exact rows include the1,502 unchanged prior rows;
the six regional configs, inventories and report JSONs remain byte-identical.
The source-only publication has41 paths and adds only three unique callers /
144 bytes; prototype and identical-US alias checks add no unique C.


## Batch55: retained movie-enable routine, US first

`EGSDisplayAddMovie` reuses the upstream algorithm from `src/game_batch60.c`
while preserving its existing guest owner in `src/xport/game_batch60.c`.
The authored native grouping is `src/recovered/display_movie.c`; this path is
not a recovered original translation unit. The routine reads an unsigned
halfword at display+6. Mask0x0002 already set returns29 without writing;
otherwise it sets the mask and returns0. Fullword address/return carriers and
role-based `display`/`flags` names are authored, not recovered declarations.

Complete44-byte native and guest C independently match US800C7A58 and prototype
800C29B4 with the unchanged default CDK/G8 compiler and standard assembler.
After that US gate, the same tracked C separately matches Japan800C7FFC,
English800C8008, French800C808C, German800C80FC, Italian800C80F0 and Spanish800C81E8.
Only the genuine internal J field relocates, with its relative destination
preserved; no constants, register fields or other instructions are masked.
Each target has one whole-code candidate and an independently recorded entry.
The supplied US1.1 remains a complete-executable identity alias.

The new boundary immediately after each44-byte body preserves the following8
bytes as unidentified and uncredited. Every previous inventory entry is retained.
US totals become222 routines /21,248B (2.1778%), including60 retained upstream
implementations /3,616B; the source worklist becomes1,269 items. All eight final
reports and fresh verification builds remain the publication authority.

The historical regional ledger remains byte-identical at1,041,652B. New batch
identity, first compiled comparisons and inventory lineage are stored inline in
`config/reconstruction_batch55.json`, within the unchanged source-only file cap.
Historical fields, pending statuses and held solver work receive no new credit.
No regional-only routine was selected. Pending sprite/poly deletions remain
unimported because fresh review found overlaps with preceding nonmatching
emitted extents; those conservative guards and original worker proofs are kept.

`tests/test_display_movie.py` compares original R3000 execution with native,
guest and dispatcher paths using2,058 flag cases for each supplied executable
and the prototype. It checks halfword access order, all surrounding bytes,
return29/0, repeated enabling, high-host-pointer bridging, short arguments and
nullable dispatcher output. These tests recover neither the complete display
allocation/layout nor all possible game callers.

Final batch55 validation: Windows4,754 passed/45 environment or optional-evidence
skips; Linux4,785 passed/14 environment or optional-evidence skips. The31
focused cases pass on each host. All8 original-input reports and all8 fresh
cache-disabled PS1 verifications pass; all1,508 previous exact version rows are
unchanged, with1,516 current exact version rows. Original game inputs and
generated binaries remain excluded from Git.

## Regional follow-up: five published math value callers

The regional consumer uses published US commit
`4ed52200a344881e39772884cdb5360f4530dec7`, not new regional discovery.
`EGSMathFIX_ValueSquareRoot`, `EGSMathINT_ValueSquareRoot`,
`EGSMath_ValueArctan`, `EGSMath_ValueSin` and `EGSMath_ValueCos` each have
complete48B ordinary-CDK counterparts in Japan and all five supplied PAL builds.
The shared source remains `src/recovered/math_square_root.c` and
`src/recovered/math_trig.c`; no shared C, header, US binding or production
boundary changes are needed.

Each independently unique240B family contains five genuine JALs at offsets
12/60/108/156/204. Those are the only varying instruction fields. Four missing
real function starts are added per regional inventory; the previous first FIX
and following tangent records, headers, evidence and denominators are retained.
Removing only the five new function rows, five reference aliases and four new
starts restores every previous configuration/inventory object exactly.
No anonymous following-function boundary or shortened original routine is
invented.

Complete160/144/384/60/160B SDK reference contexts and the148B shared sine
context corroborate the bindings, including genuine transfers and individually
decoded indexed signed-LH addresses. They receive no provider C, numeric
algorithm, ABI, table-payload, type or allocation credit. The15,360 fresh
original/ordered-effect-model cases are not additional direct host-C comparisons.
The complete first-C proof is inline in
`config/regional_math_value_followup.json`; the entire1,041,652B historical
ledger remains byte-identical. Other pending/held work is not promoted.

Thirty complete first-CDK functions were independently re-extracted from the
consumer's existing ELFs, then all eight genuine original-input reports were
rebuilt with zero cached functions at source digest
`6537a98a6e63f3f57040968f3ac3a12ee091bc9d8b7b3add4afd55ebc38b7144`.
Every1,548 previous core build-ledger row is retained exactly; there are now
1,578 core rows. Japan becomes189/18,292B; PAL-E/I/S187/18,200B;
PAL-F/G188/18,220B. These1,440 regional verification bytes add **zero unique C**.
US remains226/21,732B, MOVIE remains5/84B per supplied US version and overlay
Data remains unmatched. All eight fresh ROM-free builds also pass with zero
cached functions and unchanged genuine reports. The147 math contract cases
and166 metadata/report/inventory/naming/ownership cases pass on both Windows
and Linux, with no skips. Source-only staging and independently confirmed
remote publication remain separate gates.

## Independent SF1 HMD-sector caller

`EGSDisplayGetHMDSector` is independently reconstructed in
`src/recovered/display_get_hmd_sector.c`: US `0x800CF98C`, prototype
`0x800C9C24`, complete92 bytes in both images. Both prototype MAP lists supply
the name; whole-native pairing and control-flow closure establish the extent.
The metadata-only namespace review preserves existing original/emitted holds.
The original source file, original types and formal ABI remain unknown.
`config/display_hmd_sector.json` records the source-free identity and contract.

This is not SF2's76-byte implementation: SF1 receives the address in A0 rather
than A1 and calls the existing212-byte `EGSDisplayGetPointSector`, not the
other game's208-byte provider. No peer C body was read or imported. The
SF1 originals repeatedly read HMD word12 and then referenced words20/24/28,
negate the middle coordinate modulo2^32, and pass the local three-word view
once to the canonical provider. Observed minimum16/32-byte aligned views
establish neither original layouts, allocations, ownership nor runtime safety.
Two complete native caller pairs corroborate the API but add zero C credit.

The first ordinary private US compilation and first unchanged prototype
compilation both matched all23 words. The first public-source US/prototype
compilations also matched all92 bytes, with identical authored body SHA256
`ef74dfb966ae5b75ab838b11bf3c949b3431822dd1c09144e0ce5c48075e6226`.
All four use the existing CDK-G8/default assembler profile: no source/type,
qualifier, compiler/assembler flag, GP, PSX-compiler or instruction-forcing
variants. A public prototype invocation rejected the wrong input profile before
compilation; selecting the actual prototype input was not a C nonmatch/retry.

The existing guest signature and address marker are retained. Its body now uses
an actual three-word unsigned array instead of assuming separately declared
locals are contiguous; unsigned middle-word negation also avoids signed-overflow
undefined behavior. The native API, selected guest export and guarded core
dispatcher are integrated without promoting any adjacent held routine.

The focused checks compose the original92-byte caller with the actual original
212-byte provider, not a return hook, and compare the native, guest and dispatch
implementations over all three supplied executable entries, valid view aliasing,
signed-coordinate boundaries, sector-list cases and high-native-address tokens.
They compare all nonscratch memory/global bytes and check balanced SP/GP.
The18 focused tests and74 naming/inventory/ownership/scope checks pass on both
Windows and Linux without skips. The earlier198 original boundary-hook cases
remain caller-effect evidence, not provider runtime proof or additional C credit.

All eight genuine original-input reports and eight fresh ROM-free builds pass
at source digest
`070a548a897683e6c138d256032d82ebb8ca35ccd86ca0f007f37d5ef48bc9be`.
The ROM-free logs each record zero cached functions. All1,578 previous complete
core ELFs/build rows and20 previous native/guest MOVIE ELFs are byte-identical.
Existing APIs, source bodies and scopes are retained except the directly
related guest-vector repair and appended caller API. The MOVIE source-digest
and preprocessing provenance naturally changes with the added API declaration,
not its source bodies, linker bindings, complete ELFs or84 exact bytes.

The new92-byte caller alone raises each supplied US core entry to227/21,824B;
there are now1,580 per-version core rows, not1,580 unique routines. Regional
counts, MOVIE5/84 per US entry, partial overlay scopes and unmatched Data are
unchanged. The61 report/ByteMatch/regional/overlay guards also pass on both hosts;
all157 Linux matching/probe/cache/GP/load-delay checks pass. These local proofs
do not establish remote CI completion or public ByteMatch service ingestion.
## Source filenames in US 1.0 assertions

The US 1.0 executable retains these filename and line arguments inside already matched MAIN routines. At each call site below, the instructions immediately before the call load the filename address into `a2`. The delay slot of the call to `0x800DDC34` sets the line number in `a3`. Addresses are PS1 virtual addresses. The filename identifies the location of the assertion in the original build.

| Original file | Retail routine and entry | Assertion call site → source line | Filename address | Same name in prototype MAP |
| --- | --- | --- | --- | --- |
| `s/egsdev.c` | `EGSDeviceControllerGetStatus` (`0x800D8548`) | `0x800D8568` → 718 | `0x800138DC` | `0x800D1D90` |
| `s/egsdev.c` | `EGSDeviceControllerRead` (`0x800D84E8`) | `0x800D8508` → 692 | `0x800138DC` | `0x800D1D30` |
| `s/egsfile.c` | `EGSFileAccess` (`0x800DEE4C`) | `0x800DEEAC` → 204 | `0x800139D4` | `0x800D8AD8` |
| `s/egshmd.c` | `EGSDisplayInfraredOn` (`0x800CFC9C`) | `0x800CFCDC` → 262, `0x800CFCFC` → 263 | `0x800138D0` | `0x800C9F34` |
| `s/egshog.c` | `EGSHogOpen_Common` (`0x800DF83C`) | `0x800DF8C4` → 216 | `0x800139E0` | `0x800D94C8` |
| `s/path.c` | `PathGetVelocity` (`0x80022940`) | `0x80022978` → 284 | `0x8001026C` | `0x8002463C` |
| `s/stream.c` | `DataStream` (`0x80082568`) | `0x800825B8` → 138 | `0x8001236C` | `0x80081DD4` |
| `s/terrain.c` | `AllocateFromTerrainCache` (`0x8008012C`) | `0x80080300` → 274 | `0x80012350` | `0x8007F8AC` |
| `s/terrain.c` | `SfTerrainZoomToSector` (`0x800820D4`) | `0x80082108` → 1213 | `0x80012350` | Authored retail name |

The prototype column records the address listed under that spelling in the November 11 map. The file and line evidence comes from retail. See the [assertion argument analysis](../config/source_layout.json) for the calling convention and the [US matching configuration](../config/ps1_matching.json) for the executable and function fingerprints.
