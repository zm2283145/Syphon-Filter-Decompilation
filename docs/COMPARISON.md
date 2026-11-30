# Supplied prototype and retail comparison

The November 11, 1998 prototype contains a 229,038-byte linker map with 3,798
distinct names. Those include code, globals, SDK routines, linker labels and
absolute constants. They are not 3,798 recovered game functions.

## Retail v1.0 versus v1.1

The main executable in both supplied images has SHA-256:

`bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e`

All 101 common files hash identically, including all 18 overlays. v1.0 has
additional backup logs and three dummy files; v1.1 instead has one dummy file.
The ISO creation fields begin January 19, 1999 and March 10, 1999 respectively.
Both main executables' directory records are January 19, 1999. Filesystem dates
are metadata, not independent proof of compilation dates.

These supplied images can therefore share verified code symbol addresses.

The current reconstruction reaches 77 exact retail routines and 9,980 matched
main-core bytes. Seventy-six have reviewed prototype counterparts, including
18 newly compiled with the final shared header in batch15. The three-argument
retail transform has no established prototype counterpart; the prototype reset
uses a different four-argument SDK call. Version-specific UI data layouts and
assertions also remain explicit. See [matching evidence](MATCHING.md).

## Prototype to retail symbol coverage

There are 2,039 named intervals in the prototype core text section after
excluding linker boundary labels. The next named address defines a candidate
span; that is not a proof of an original function boundary.

| Result | Named spans | Interpretation |
| --- | ---: | --- |
| Unique exact bytes | 97 | Strong direct evidence for the same code span |
| Unique normalized body | 796 | Candidates after masking calls and RAM address relocations |
| Short span with multiple corresponding callers | 29 | Candidates supported by at least two caller spans |
| Short span with a disambiguating known callee | 58 | Additional candidates with one-to-one targets |
| Short or ambiguous | 299 | Names not automatically assigned |
| Target identity collision | 1 | Name rejected pending review |
| No full-span match | 759 | May have changed; not evidence of removal |

The first four groups total 980 intervals, about 48.1% of this named core-code
interval set. This is candidate symbol coverage, **not whole-game similarity or
decompilation progress**. Among the 796 relocation candidates, 243 have at least
two consistent known outgoing edges. No whole-game completion claim follows.

Matched exact spans cover 10,528 bytes of the prototype's 951,516-byte core text
section. Relocation candidates cover a further 186,884 bytes. The method does
not promote fuzzy or partial matches and intentionally leaves changed routines
unresolved. It preserves ordinary constants and relative branches while masking
identified RAM references, GP offsets and direct jump/call destinations.

Small wrappers can have the same normalized form despite different meanings.
One such collision was found: a prototype sound wrapper and a camera wrapper
both matched one retail address. Only the camera identity had corroborating
callee matches, and the sound identity was rejected. Migration now requires
one identity per retail target.

There are also 175 named data-reference candidates supported by multiple
independent matching spans. The first batch produced 162 distinct named address constants
after aliases are consolidated. They remain reference-based candidates.

Overlay comparison found 202 unique normalized span candidates, reported only
as file offsets. Overlays reuse RAM addresses and the prototype's flat map does
not establish every symbol's binary ownership. These candidates are **not**
automatically renamed in the imported source.

## Applied source cleanup

The initial migration found definitions at 527 of the selected unique
retail addresses. Those identifiers are now named `sf_<OriginalSymbol>`, avoiding
SDK/libc collisions. References and declarations were renamed consistently.
There are 565 definition occurrences at those addresses, including pre-existing
duplicate/stub implementations in upstream. The initial migration preserved
the definition multiset rather than silently deleting duplicates.

68 definitions moved into 12 modules under the recovered `s/` paths. For
renamed identities, six file assignments have direct compiled-path-reference
evidence and 72 use documented prefix inference; other assignments remain
unresolved. The initial 34 retained paths are represented, with unpopulated files marked
as uncompiled placeholders. These paths do not establish a complete original
tree. No original source contents or local-variable names were recovered. A subsequent
retail review confirmed `s/intrface.c` through two assertion filename/line call
sites, bringing the confirmed relative-path lower bound to 35. Its uncompiled
placeholder and `config/source_layout.json` record the evidence; the associated
function bodies remain unverified in their existing files. This does not add
matching code or establish camera module filenames.

The first seven functions received new implementations under `src/xport/recovered/`, plus
independent structure-based equivalents under `src/recovered/`:

- `CameraGetDisplay`
- `CameraSetDisplayRegion`
- `CameraSetDisplayPriority`
- `CameraSetLeadFrameOffset`
- `CameraSetWatchFrameOffset`
- `CameraSetParent`
- `EGSTextureSetSpriteDimensions`

The existing display getter and parent setter were replaced with clearer
implementations using the upstream guest-memory bridge. Five implementations
are additions. That first twelve-routine set was compared with actual original MIPS bytes
from all three supplied executables, through both direct C forms and the
retail dispatcher: 108 function/build/implementation tests, each with 64 cases,
for 6,912 behavior comparisons. Tests check return values
where meaningful and all sandbox memory, including null handling, truncation
and overlapping input. These are finite behavior tests, not formal proof or
compiler byte-matching results.


## Second reconstruction and matching batch

Five further routines are now behavior-verified: `EGSAnimGetBox`,
`EGSAnimSetBox`, `EGSAnimGetFrame`, `EGSFrameLinkParent`, and
`EGSTextureSetSpriteTransparency`. The animation routines live in the recovered
`s/egsanim.c` module; frame ownership remains unresolved.

The original box routines read their box pointer from a2. The previous native
getter and callback dispatcher used a two-argument interface. The getter now
preserves the reserved a1 slot, uses a2 for the box pointer, and updates existing
C callers and callback arity. Its duplicate aborting link stub was removed.
The new setter is implemented and dispatched as well. The box copies preserve
sequential 16-byte groups rather than substituting a whole-buffer copy.

A dedicated dispatcher routes the twelve verified retail routines and rejects
insufficient arguments before reading them. The tests exercise dispatch as well
as direct calls. Texture tests cover mode 4, all low-bit modes, negative bit
patterns and arbitrary high bits. Frame tests cover shared and overlapping node
headers so pointer reload order remains observable.

Callee-constrained matching resolved another 58 prototype name candidates. It
keeps ordinary constants and branches, rejects conflicting known targets, skips
truncated candidate sets, and leaves competing new identities unresolved. This
adds 15 unique renamed addresses (16 definition occurrences) to the port, for
542 named addresses across the two cleanup batches. The new names and evidence
are in `config/symbol_updates_batch2.json`; their draft implementations have not
been certified by this rename.

## Next work

1. Review relocation candidates using call graphs and data/string references.
2. Resolve overlay load bases and symbol ownership separately for each overlay.
3. Assign more routines to files using assertion paths and surrounding evidence.
4. Recover argument meaning and structure fields from reads, writes and callers.
5. Replace draft implementations incrementally, adding original-code behavior
   comparisons where practical.
6. Extend the incremental PS1 compiler/linker setup beyond leaf functions,
   adding external symbols and call verification as needed.

## First compiler-matching batch

The twelve reconstructed routines now compile and link to **648 exact retail
bytes** with GCC 2.7.2 CDK, maspsx modeling ASPSX 2.77, and fixed-address GNU
linking. The independently checked objdiff report counts all 975,656 bytes in
the main core, including unrecovered ranges: **0.0664%**. This scope excludes
overlays and data. It is separate from symbol-transfer confidence and the host
port's playability. See [the build instructions](MATCHING.md) for exact addresses,
tool pins, overlap handling, coverage boundaries and ROM-free CI verification.

## Third reconstruction batch

`GameCameraShakeModifyMagnitude`, `PhysicsGobjBasicInit`, `TargetClear`,
`TextComputeChecksum` and `PickupSetDataIDs` add 244 exactly matching bytes.
All seventeen reconstructed routines now total 892 matching bytes, or 0.0914%
of scoped main-core code. The behavior suite performs 11,520 original-MIPS
comparisons across the prototype and both retail inputs, native layouts,
production guest adapters and retail callback dispatch. Pickup tests exercise
all 256 low-byte inputs with randomized high bits and overlapping outputs;
checksum tests include empty, high-bit and 255-byte strings. New target and
physics tests exercise header/state aliasing, null handling and byte truncation.

Physics field 0x104 and several target-state fields remain named by offset;
their roles and original type/local-variable names have not been established.
Text, pickup and target source placement is prefix inference within confirmed
paths, not a new direct assertion-path attribution. Two newly known routine
ends require explicit unidentified coverage boundaries in the provisional
inventory; those boundaries are not promoted to proven function entries.

## Fourth reconstruction batch

Eight more routines bring the behavior-verified total to 25, with 16,128
original-MIPS comparisons across the three inputs and three implementation
paths. Seven of this batch match exactly, adding 352 bytes for 1,244 total
(0.1275% of scoped main-core code). `CameraDisplay` is working nonmatching C;
it does not increase exact progress. It now masks its mode to a byte before
checking equality with 1, correcting the upstream draft's full-word comparison.

The remaining additions cover list count/find, file and buffer sizes, archive
block count, word filling and vector negation. Tests cover empty/missing and
present lists; node-address versus payload matches; file sizes near sector
boundaries and unsigned overflow; null descriptors; unchanged partial words;
and vector overlap including INT_MIN negation. A small authored host-only
`memset` helper supports compiler-generated fills in the CRT-free MSVC tests.
Original game code and compiler outputs remain local.

## Fifth reconstruction batch: calls and ABI checks

CameraActivateAndDisplay now has an exact 92-byte PS1 reconstruction using the
pinned PSX GCC 2.7.2 variant. There are 26 reconstructed routines, 25 exact,
with 1,336 matching bytes (0.1369% of scoped main-core code). The original
caller and display instructions are compared with native C, the production
guest adapter and callback dispatch in all three images. This adds 1,152
caller comparisons for 17,280 total behavior comparisons.

The activation dependency is explicitly stubbed on both sides rather than
claimed as decompiled. Its supplied result and pointer mutations vary across
cases; caller-saved registers are clobbered. Tests check low-byte argument and
result handling, conditional call order, display side effects, restored saved
registers and restored stack pointer. Authored ISA fixtures independently cover
call delay slots, loaded callee execution, hook isolation and rejection of
unmodeled load-in-call-delay cases without requiring game inputs in CI.

The linker resolves named external calls at recorded original addresses and
rejects conflicting bindings. The ELF reader rejects absolute function symbols
as rebuilt code. Function matching remains a direct comparison of linked bytes;
the dependency stub contributes no progress and no original code enters Git.

Detailed per-match CSVs, original strings, maps and extracted code stay local
under `analysis/`. The tracked comparison and migration tools can regenerate
them from user-supplied inputs.
