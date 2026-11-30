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

## Prototype to retail symbol coverage

There are 2,039 named intervals in the prototype core text section after
excluding linker boundary labels. The next named address defines a candidate
span; that is not a proof of an original function boundary.

| Result | Named spans | Interpretation |
| --- | ---: | --- |
| Unique exact bytes | 97 | Strong direct evidence for the same code span |
| Unique normalized body | 796 | Candidates after masking calls and RAM address relocations |
| Short span with multiple corresponding callers | 29 | Candidates supported by at least two caller spans |
| Short or ambiguous | 357 | Names not automatically assigned |
| Target identity collision | 1 | Name rejected pending review |
| No full-span match | 759 | May have changed; not evidence of removal |

The first three groups total 922 intervals, about 45.2% of this named core-code
interval set. This is candidate symbol coverage, **not whole-game similarity or
decompilation progress**. Among the 796 relocation candidates, 242 have at least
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

There are also 173 named data-reference candidates supported by multiple
independent matching spans. These produce 162 distinct named address constants
after aliases are consolidated. They remain reference-based candidates.

Overlay comparison found 202 unique normalized span candidates, reported only
as file offsets. Overlays reuse RAM addresses and the prototype's flat map does
not establish every symbol's binary ownership. These candidates are **not**
automatically renamed in the imported source.

## Applied source cleanup

The existing upstream code contains definitions at 527 of the selected unique
retail addresses. Those identifiers are now named `sf_<OriginalSymbol>`, avoiding
SDK/libc collisions. References and declarations were renamed consistently.
There are 565 definition occurrences at those addresses, including pre-existing
duplicate/stub implementations in upstream. The initial migration preserved
the definition multiset rather than silently deleting duplicates.

68 definitions moved into 12 modules under the recovered `s/` paths. For
renamed identities, six file assignments have direct compiled-path-reference
evidence and 72 use documented prefix inference; other assignments remain
unresolved. All 34 retained paths are represented, with unpopulated files marked
as uncompiled placeholders. These paths do not establish a complete original
tree. No original source contents or local-variable names were recovered.

Seven functions have new implementations under `src/xport/recovered/`, plus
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
are additions. Each version is compared with the actual original MIPS bytes
from all three supplied executables: 42 function/build/implementation tests,
each with 64 cases, for 2,688 behavior comparisons. Tests check return values
where meaningful and all sandbox memory, including null handling, truncation
and overlapping input. These are finite behavior tests, not formal proof or
compiler byte-matching results.

## Next work

1. Review relocation candidates using call graphs and data/string references.
2. Resolve overlay load bases and symbol ownership separately for each overlay.
3. Assign more routines to files using assertion paths and surrounding evidence.
4. Recover argument meaning and structure fields from reads, writes and callers.
5. Replace draft implementations incrementally, adding original-code behavior
   comparisons where practical.
6. Establish a PS1 compiler/linker setup and measure actual matching bytes
   separately from the native port and symbol identification work.

Detailed per-match CSVs, original strings, maps and extracted code stay local
under `analysis/`. The tracked comparison and migration tools can regenerate
them from user-supplied inputs.
