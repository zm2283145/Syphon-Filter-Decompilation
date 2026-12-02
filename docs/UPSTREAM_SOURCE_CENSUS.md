# Upstream source census

The census measures source supplied by the pinned upstream commit. It does not measure correct PS1 C, linked functions or whole-game completion. Compiler, original-entry, ABI, native/guest behavior and matching-pipeline results are separate evidence.

Run from the repository:

```sh
python tools/upstream_source_inventory.py
python tools/upstream_source_inventory.py --out config/upstream_source_census.json
```

The default upstream commit is `fd6cfe6512b384fba66d58790814fc4b544c28cb`, dated2026-10-17. The tool reads local Git objects, current configured function spans and naming manifests. It never fetches, compiles, reads game executables/maps/assets or copies original data tables. Its default output is stdout; only an explicitly requested report path is written. The supplied fork retains the original commit in its history, so no upstream network request is needed.

At the pinned commit the upstream supplies164 C files,2,217 parsed C definitions and1 macro template.1,554 definitions carry markers identifying1,469 distinct image/address keys (1,467 numeric addresses).85 same-image duplicates exist; they are not additional original functions.284 explicit link-stub macros and123 strict diagnostic-abort source boundaries are separately reported. Five constant-return-only and four empty bodies are observations, not automatically stubs. Ordinary guard/fail-fast abort calls do not imply missing implementations.

Image names remain significant. `SCUS_942.40`, `SCUS_942.40.DEP` and overlays are separate marker contexts. A bare `sub_XXXXXXXX` identifier supplies only an address hint, not an image or original-function proof. Source preprocessor alternatives, unused files and native SDK/BIOS/runtime replacements remain source definitions; the project XML list does not establish final linkage, reachability or game behavior. In the pinned project, game_batch38.c and game_link_stubs.c are unlisted; most same-image duplicates are batch35 versus batch38.

The report excludes source entries inside configured matching spans, including
interior addresses. The current 226-slot snapshot leaves 1,265 non-abort source
work items: 1,150 marked main addresses and 115 identifier hints. Of these,
402 have naming-manifest associations and 863 remain unnamed. Another 109
explicit abort-only addresses are separate. The 19 DEP-context addresses also
remain separate; 17 lie outside configured spans. These work items are not a
proven game function census. The earlier 153-slot snapshot had 1,330 remaining
items; the report records its input hash so the scope can be checked.
The sniffer-registration setter is independently reconstructed, not a reused
upstream body, so it does not reduce this retained-source worklist or add reuse.
The independently reconstructed88B linear3 transpose caller removes one marked
main work item without adding retained-source reuse. Its different original
prototype2700B and retail3100B solver providers remain reference-only; selecting
the existing retail backend for production does not certify either solver C.
The SDK coordinate initializer removes one identifier-hint work item. Its new
aggregate native reconstruction is exact, but the retained scalar form remains
nonmatching; this does not increase the retained-source exact-reuse total.
The complete retained clock initializer resolved one marked main work item,
adding one52B exact reuse entry. Its SDK registration
dependency and address-only callback do not receive additional C credit.
The retained point-source On92/Off76 controls resolve two more marked main
work items, bringing exact reuse to54 implementations /3,292B. Their genuine
list dependencies receive no additional C credit.
The retained drawing-environment20B and CD-initializer48B wrappers resolve two
more marked main work items, bringing exact reuse to56 implementations /3,360B.
The getter materializes only the per-image SDK address. The CD caller ignores
both SDK results; replacing its fatal port adapter with the existing nonfatal
boundary preserves the original failure behavior. SDK contexts/data/algorithms
gain no C credit and no peer source is imported.
The complete retained tangent100B caller resolves one more marked main item,
bringing exact reuse to57 implementations /3,460B. A recorded positive-cosine
native nonmatch precedes the exact ordinary zero-first rewrite. Its existing
SDK and named engine-divider owners stay unchanged and uncredited; neither
their mapped contexts nor address-only table references imply recovered C,
original ABI, units, data payload or allocation. This caller is outside the
bounded CPU-leaf audit, whose historical categories remain unchanged.
The complete voice-field80B and XA-query32B routines resolve two further marked
main items, bringing exact retained-source reuse to59 implementations /3,572B.
Voice's partially initialized carrier and unsigned/fullword selector comparison
are explicitly repaired to match the original full signed shifts and signed-low16
selection; this is not unchanged retained-source equivalence. XA retains its
unsigned-low8 algorithm. Its identical unlisted batch38 duplicate is consolidated
under batch35, and the existing fullword getter gains a correct prototype RAM
view, not an additional C slot or recovered original global type. Historical
bounded unchanged-source compiler-audit categories are not rewritten.

The retained movie-enable routine adds a further44B exact reuse entry, bringing
the then-current total to60 implementations /3,616B. Its halfword flag at the supplied
display address+6 is read before testing mask0x0002: already enabled returns29
without a store; otherwise the routine sets that mask and returns0. The named
prototype and all eight retail entries have separate whole-body checks. Original
formal types, local identifiers and translation-unit ownership remain unknown.

The retained NPC path-delta caller adds 76 exact bytes, bringing main-core
reuse to 61 implementations /3,692B. Its four address/word carriers and local
three-word vector preserve unsigned subtraction; the first input is unused.
The existing vector-normalization provider remains an opaque boundary, with no
additional GTE algorithm or data credit. Its original prototype function name
is confirmed; the `s/npc.c` source association remains name-prefix inference.
All eight retail entries independently compile the same caller source.

Three retained frame callers add408 exact main bytes, bringing reuse to64
implementations /4,100B: `EGSFrameGetLocalAxes`176,
`EGSFrameTransformPoint`144 and `EGSFrameTransformVector`88. All three retain
prototype-backed names and exact native/guest bodies in both original builds.
The same native source also matches all six regional counterparts. Frame and
SDK provider boundaries are explicit; no new GTE mathematics or provider/data
credit follows from a caller match. Source grouping and role-based identifiers
are authored; original declarations, local names and translation units remain
unknown. Normal host builds select the recovered Point caller, while explicit
camera/SetPosition contract profiles preserve their independent provider tests.

Five retained MOVIE overlay functions separately contribute 84 exact bytes.
They are outside this main-core worklist and have their own typed overlay
compiler ledger and Code/Data report category. Reused numeric addresses remain
qualified by image: the unrelated four-argument `sub_8013E27C` port definition
and its callers are preserved separately from the verified one-argument MOVIE
handler. The listed legacy one-argument entry remains a forwarding adapter for
retained direct callers; this adapter gains no additional matching credit.
Source presence or an identifier alone cannot resolve that ambiguity.

Existing upstream bodies are the matching priority. Batch25's bounded 256-byte
CPU-leaf audit selected 194 candidates before its five promotions: 40 compiled
raw-equal, 134 compiled differently and 20 needed context. Batch26 promotes six
more raw-equal candidates and the flashlight frame body after making its observed
register low-byte mask explicit. Batch27 verifies four more existing raw-equal
bodies with entry, ABI and ordinary-RAM behavior gates. Batch28 resolves three
previous nonmatches using explicit GP/address-label views and validates their
unchanged algorithms. Batch29 verifies the existing excitation setter/getter,
retaining their different word-store/byte-read widths and consolidating two
unlisted duplicate drafts under the verified production owner.
Batch30 verifies the existing 32/84-byte system excitation wrappers, preserving
their signed comparisons and byte argument semantics while executing their
authenticated original callees in differential checks. Its calling bodies are
outside the bounded leaf audit, so none of that audit's categories changes.
Batch31 verifies the existing 44-byte memory initializer after repairing its
C89 declaration context, and the 104-byte directional-input query after
expressing its existing result with a common return. All per-image accesses
are independently decoded; no new algorithm, peer-body import or original data
allocation is introduced. These resolve one context blocker and one nonmatch.
Batch32 verifies the two existing 72-byte sound-bank lookups using equivalent
bounded searches and a linked minimum sixteen-word table view. The selected
PSX-default profile is exact in both executables; the two exploratory
CDK-default negatives remain recorded. One unlisted duplicate is consolidated
with hashes and Git lineage, without asserting its different draft indirection
was unchanged equivalent C. These resolve two more prior nonmatches.
Batch33 verifies the existing 72-byte MIDI ID/index lookup and 76-byte
sentinel-terminated descriptor lookup. Their shared linked minimum six-word
view does not impose a six-entry bound on the sentinel scan. Both retain their
different key widths, result meanings and null-entry behavior. A second unlisted
batch38 duplicate is consolidated with hashes and Git lineage; its unresolved
draft indirection is not claimed equivalent. These resolve two prior nonmatches.
Batch34 verifies the existing 148-byte fuzzy-distance and 228-byte Gobj movement
algorithms. Explicit unsigned wrap preserves the observed32-bit arithmetic;
the movement flag carriers retain independent low-byte predicates. Both use
canonical RAM and preserve output/pointer alias behavior. Their original types
and physical source folders remain unknown. These resolve two prior nonmatches;
the private coordinate initializer and basic-info updater remain excluded.
Batch35 verifies the existing136B current-state updater: four disjoint16B copies
within one minimum128B record, including padding words. Its authored aggregate
view does not establish an original structure. The related particle-mask136B
candidate remains excluded: scalar124B and defined-overlap snapshot176B are
nonmatching. This resolves one prior nonmatch without introducing a partially
overlapping aggregate assignment or speculative volatile qualifier.
Batch36 verifies the existing68B display payload lookup and124B radar-radius
setter. The lookup preserves a negative full-word selector's no-dereference
return and signed-halfword comparison otherwise. Both radar quotients precede
their halfword stores, with wrapped signed denominator and full second quotient
return. Existing assembler division expansion retains the original guards;
the native-only wrapped-zero guard uses the existing fail-fast guest BREAK.
Two minimum2B GP views are authored, not recovered original names or types.
These resolve two prior nonmatches. Packet trials and two conflicting MAP
boundary intervals remain private and uncredited.
Batch37 verifies the existing76B hip-motion lookup and160B animation stop.
The lookup subtracts both bytes of the byte-swapped tag displacement; an
unlisted, non-equivalent batch38 draft is consolidated with pinned source
hashes under the verified batch35 owner. Stop preserves its three-word
callback and post-callback node/flags reloads, executing the genuine
GetHA68 and ListRemove164-retail/112-prototype bodies in behavior checks.
Only the callback is an explicitly unverified boundary. No callee receives
additional C credit. This resolves one bounded prior nonmatch; the calling
stop routine lies outside that leaf audit. HMD164, CAS136 and the conflicting
TransMatrix36/48 interval remain private and uncredited.
Batch38 verifies the existing72B window-color setter from batch57, preserving
its low-byte index, seven selectable20B slots, RGB-byte writes and full
selected-address/zero return. A shared guard-first access view uses the existing
RAM owner; the incomplete root and record spelling are authored, not recovered
original declarations or allocation extents. Both complete original routines
and native/retained guest/dispatcher paths are independently checked. This
routine was outside the bounded audit, so none of its categories changes.
Adjacent mini96 and sprite196 compiler residuals remain uncredited, as do
replay96 and the callback40/prototype48 physical-interval disagreement.
Batch39 verifies the existing12B model registration from batch138. Its pinned
source explicitly carries a DEP marker; full actual main bodies and a unique
complete260B named neighborhood independently establish the main entry. The
DEP context is not hidden or promoted to original main-source attribution.
The full-word store and retained void interface use the existing RAM owner;
the original MAP name gInfraredModel does not recover its C type or allocation.
This consumes one separate DEP-context entry, not a main bounded-audit item,
so the1,280 main backlog and all bounded-audit categories remain unchanged.
Private Off44 C is exact but unpromoted pending its real dependency/ABI
integration; Packet84 and both justification forms remain nonmatching.
Batch42 verifies the complete52B clock initializer from pinned game_main.c,
retaining its zero-argument/fullword-result interface, two word clears, byte
clear and existing registration provider. Three independent minimum RAM views
and an address-only callback label supply per-image bindings, not original
allocation/types, a64-bit clock or time units. The SDK call is an explicitly
unverified dependency contract; its mutations survive and its incidental
return is ignored. This calling routine lies outside the bounded leaf audit,
so that audit's historical categories do not change.
Batch43 verifies the complete retained point-source On92/Off76 bodies from
pinned game_batch148.c. On's separate-return first100B form remains a recorded
nonmatch; one equivalent short-circuit OR92B form is exact. Off's first natural
76B source is exact. The complete168B pair is uniquely corroborated in both
actual cores; Off alone has two normalized hits in each and is not called
standalone unique. Fullword interfaces, Add's full returned node and
return1-even-on-zero behavior, and Remove-before-clear order are preserved
with genuine existing list callees. Minimum8B prefix/minimum4B named head
views are authored access contracts, not original declarations or allocation.
Both are calling routines outside the bounded leaf audit, whose categories
remain unchanged. No peer C/header or extra callee C credit is introduced.
The remaining 25 raw-equal candidates still
require entry, ABI and behavior review; 117 compiled nonmatches and 19 context
blockers remain. None gains matching credit from the audit alone.
Omitted larger, calling, GTE and complex-control-flow bodies
remain in the upstream backlog rather than being classified as absent.

Naming associations are metadata only. Historical/current symbol-update manifests can show that a source address already has an inferred name, but cannot prove original C declarations, local variable names, complete types, data ownership or original folders. Upstream paths such as game_batch*.c describe that port's organization. Original-path provenance remains in the separately reviewed source-layout metadata.

The census deliberately reports unchanged-upstream compilation and behavior totals as **null/unknown**, not zero. `new_matching_credit:0` means this census awards no progress. Source lengths, address gaps and prototype MAP windows are never converted into verified bytes or percentages. A measured compiler pilot cannot be extrapolated from a biased sample into whole-game completion either.

## Reuse by compiler audits

```python
from upstream_source_inventory import git_source_snapshot, source_definitions

snapshot = git_source_snapshot(root)  # {commit, files: {relative_path: raw_bytes}}
for path, raw in snapshot['files'].items():
    if path.endswith('.c'):
        text = raw.decode('utf-8-sig')
        for definition in source_definitions(path, raw):
            body = text[definition['start']:definition['end']]
            # body_sha256 hashes exactly this UTF-8 body, preserving CRLF.
```

The snapshot API returns exact C/header bytes without materializing sources. `start`/`end` are Python character offsets into that exact UTF-8-sig-decoded text. **Do not use read_text() newline normalization before slicing.** Headers and source are pinned to the resolved commit, not a mutable working tree or changing branch ref.

Definition records contain path/name/line, body hash, explicit marker image/address pairs, a separate optional identifier hint and macro/placeholder observations. They contain no source body text. Consumers must retain image identity, exclude macro templates and review duplicate source choices. No compiler context, missing variable, external dependency, register binding or data value is synthesized by the API.

`git_project_sources(root, commit, snapshot['files'])` optionally returns project source-list metadata and unresolved conditions/exclusions. It never evaluates MSBuild. A compiler audit may prefer the listed batch35 definition over unlisted batch38, but must still freeze the exact source body/hash and independently validate original entries, ABI and behavior. The census itself selects no compiler and modifies no matching registry/report.
