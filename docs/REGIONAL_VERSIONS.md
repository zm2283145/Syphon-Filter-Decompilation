# Regional matching builds

All versions use the same authored C in `src/main/` and `src/overlays/` and belong to
[one ByteMatch project](https://bytematch.dev/zm2283145/SyphonFilter-xport).
Each version has its own executable fingerprint, code scope, entry inventory,
linker bindings, build ledger, objdiff report and CI artifact. An address shift
or a normalized instruction match alone earns no exact-byte credit.

| Version | Supplied release | Matching configuration or regional ledger |
| --- | --- | --- |
| `SCUS_942.40_MAIN` | Original US inputs | `config/ps1_matching.json` |
| `SCUS_942.40_REV1_MAIN` | Newly supplied US v1.1 | [Shared C ledger](../regional/functions/SCUS_942.40_REV1_MAIN.json) |
| `SLPS_022.16_MAIN` | Japan | [Shared C ledger](../regional/functions/SLPS_022.16_MAIN.json) |
| `SCES_019.10_MAIN` | PAL English | [Shared C ledger](../regional/functions/SCES_019.10_MAIN.json) |
| `SCES_019.11_MAIN` | PAL French | [Shared C ledger](../regional/functions/SCES_019.11_MAIN.json) |
| `SCES_019.12_MAIN` | PAL German | [Shared C ledger](../regional/functions/SCES_019.12_MAIN.json) |
| `SCES_019.13_MAIN` | PAL Italian | [Shared C ledger](../regional/functions/SCES_019.13_MAIN.json) |
| `SCES_019.14_MAIN` | PAL Spanish | [Shared C ledger](../regional/functions/SCES_019.14_MAIN.json) |

The newly supplied US v1.1 main executable has SHA256
`bac292061ad5bc718ce137ef5b43d3d7e9b1b65248fb0d52229f328ccfe4ab4e`,
identical to both earlier US executable inputs. Its separate tracker entry is
an explicitly documented identity alias. These observations describe the supplied
files; they do not identify an independently different US revision or certify
the labels on every disc release. Matches shared by versions are counted per
version and should not be summed as unique reconstruction work.

`config/regional_shared_source.json` records per-version bindings and existing
routines still needing counterpart or dependency review. This metadata earns no
matching credit; the linked byte hashes and objdiff reports do.
Its reviewed US commit pins the regional consumer's input census. Each review
distinguishes fresh existing proofs, complete linked-C counterparts, unresolved
caller identity, missing read-only-data bindings and shared literal-address
changes still requiring the US source owner's review. Private header-override
probes remain uncredited until the actual shared source independently rebuilds.
New regional verification adds no unique reconstructed C bytes.

The generated inline evidence ledger uses compact JSON with a final newline;
all historical proof objects, reviews and claims remain fully decoded JSON,
without compressed payloads or external references. After editing it, run
`python tools/compact_regional_evidence.py` (or `--check` to check formatting).
The formatter rejects duplicate keys rather than silently discarding evidence
and enforces the unchanged source-only 1 MiB per-file limit. Pretty-printing
for inspection is safe, but committing an expanded copy can exhaust that limit.

Size limits (user decision, 2026-12-20): the generated objdiff report
`regional/progress/<version>/report.json` may grow to 8 MiB, the same
allowance as the generated US reports in `config/progress`. Every other
regional file, including ledgers, inventories, proof manifests and the
other progress files, keeps the 1 MiB limit; ledgers that would exceed it
are written with one compact row per line.

The regional consumer reviews the full backlog of certified published US C,
not speculative upstream source. The catch-up campaign pins public main and
continues bounded rounds across Japan and all five PAL releases while useful
work remains. Each new ledger row records its independent entry/caller
reference, decoded regional bindings and complete first linked-C fingerprint.
Existing matches and code denominators are retained; unmatched, variant,
context-blocked and assembly-only entries receive no new C credit.
Already-published compiler-steering C can transfer under the same profile;
regional rows retain its `forced_match` declarations rather than presenting
it as clean C. Register hints and empty barriers do not authorize new
instruction-emitting assembly. Scratch-call, load-delay and original-inline-asm
cases remain separate unless their regional requirements are independently met.
Existing linker-defined distances between validated RAM labels retain their
normal linker checks. They earn no Data credit and do not establish original
allocation limits.
Large new rounds keep complete proofs in version-scoped files under
`regional/proofs/`, in bounded chunks below the unchanged 1 MiB file limit.
Ledger references authenticate both the manifest and each complete function
proof; regional report provenance includes those files. This does not split,
prune or replace the historical `config/regional_shared_source.json` ledger.

The canonical MAIN catch-up is freshly qualified against published
`60573aa477ebdad4cda371e8539e40c91b1f8a4a`. All seven published baselines are
rebuilt locally without C caches before adding credit; their existing complete
C artifacts, report units, denominators, overlays and identity alias are
retained. The older bulk leaves are historical research, not certificates for
this source tree. Actual canonical names, paths, bodies and preprocessing are
used, including `SysFinishStallCallback` and
`ObjectTextureAnimationsHack` in `src/main/object.c`.

Each release independently authenticates the full executable, core and startup
GP, complete original entries/returns, named operands and both freshly compiled
C neighbors. Entire anchored original windows must be unique. Every member of
a contiguous group has its own closed original root and two complete exact C
links before any member earns credit. Named field witnesses use freshly rebuilt
canonical objects, HI16/LO16 relocations and actual original load/store sites;
both pinned 32-bit compilers check the authored layouts and reject a wrong
camera offset. These minimum views do not recover declarations or allocations.

The 958 counterparts add **136,060 regional verification bytes, zero unique C
or Data**: Italian, Spanish, French and German each add 159 routines/22,588B;
English adds 162/23,080B and Japan adds 160/22,628B. All seven actual reports
are generated and verified twice with two further fresh complete-C passes for
the added roots. Same-path whole artifacts agree; only actual input-path
metadata may differ between the earliest and final canonical links.
Old matched core/overlay units remain identical, and only exact previously
zero-credit intervals are split or renamed. Version-scoped manifests remain
under the unchanged 1 MiB limit.

The six `SetMusicUnderscoreVol` candidates remain uncredited because their
complete control graphs contain unsupported exception paths. The additional
frame-orthonormalization family and `MovieOutCallback` remain separate,
unfinished probes. Discovery leads, variant callers, original SDK algorithms
and unmapped code receive no inferred credit. These results are a local
source-only handoff until the sole SF1 integrator publishes them.

The following bounded increment uses the same published canonical source on
regional parent `d521ac855470604a396d9677f208cb1112941b7c`. It adds
`JoystickTransformCameraVector`888 and
`EGSFrameRotationMatrixOrthonormalizeYXZ`104 in each release:
**12 counterparts/5,952 regional verification bytes, zero unique C or Data**.

The joystick entry follows the complete exact8-byte C neighbor. Its exclusive
end is independently reached by the real `JoystickUpdateController`872
caller's named `R_MIPS_26` relocation to `JoystickUpdateMovement`. The original
following variant has a closed1,936-byte checked context with reachable calls
back to the candidate at824 and1068; the certified US caller instead calls at
820 and1064. That variant remains context only, not compiled equivalence or
an independently certified1,936-byte function size. Only its entry is added to
the inventory; its implementation and remaining7,868-byte interval remain
unmatched. The existing PSX compiler and
`--absolute-externs=gCamera` flag are retained.

The frame body has two isolated normalized104-byte hits in each core. Only
one fills the independently compiled `EGSFrameSetMatrix` to
`EGSFrameRotationMatrixOrthonormalize` bracket and calls the previously
verified324-byte YXZ math routine at both44 and72. The entire bracket is
unique. The frame uses its own ordinary CDK profile, not the math callee's
PSX profile. Complete originals, all decoded named operands, two first whole-C
links and two further fresh current links precede two complete seven-version
report passes. All previous matched artifacts, core/overlay units, denominators
and alias remain unchanged; only the exact old zero-credit spans are split.
No exception, caller, provider, allocation or unmapped-code credit is inferred.

The camera follow-up is rebuilt on published post-chain commit
`26554f80cb43ae738c0fe49dd898527504516953`. It adds the existing
`sub_8001D9A4` 2,416-byte routine in each release: **six counterparts/14,496
regional verification bytes, zero unique C or Data**. Complete exact C
neighbors, the actual `GameCameraSnapToTargets` named call, closed original
roots and two fresh whole-C links independently establish each entry and end.
All eighteen field loads have named HI16/LO16, original effective-address
and pinned 32-bit layout witnesses for the authored control view's
`unknown_04` +4 and `unknown_5c` +92 fields.

Four provisional interior starts at `0x8001EAFC` are retired only because
their sole apparent MAIN call sites lie inside the existing hash-authenticated
PCHAN.HOG data, not code. The rejected entries and all producer locations
remain in each affected inventory. The strict function-span guard is unchanged;
this adds no Data credit and changes no denominator.

The original channel 8 overflow and declared `register_hint` are preserved.
Twelve actual regional type words are zero. The two direct MAIN initializer
paths pass their individually decoded mode pointers through `CameraInit`
into `CameraSetMode`, which copies mode+240 to camera+3028 on successful
initialization. This is not a global unreachability guarantee: indirect calls,
later writers and allocation capacity are not proved. `GameCameraInit` is
original context only, including its two BREAK sites, not new C credit.

The already-credited `GameCameraSnapToTargets` has genuinely rebuilt proofs
for its current local callee return declaration; its old 60573aa4 hashes remain
explicitly historical rather than being relabelled. Those six refreshes add
no functions or bytes. The uncredited `GameCameraUpdateCallback`,
`NPCLosCheck` scratchpad/CHOPPER requirements and all six music exception-path
cases remain outside this increment. Source-only regional handoffs are not
published gains until incorporated by the sole SF1 integrator.

The following Italian-only increment verifies eighteen existing US sound,
MIDI, weapon-save and streaming routines: **2,148 regional verification
bytes, zero unique C or Data**. The unchanged strict bracket and indexed-operand
checks apply to every root. The weapon fields additionally retain independent
named full-C witnesses; the streaming fields retain the original +28 witness,
fresh named candidate +28/+32 objects, both pinned 32-bit layouts and a
rejected wrong-offset layout. These are minimum authored access views, not
original allocation or declaration claims. Other releases receive no new
credit from this increment.

The Italian LOS increment independently qualifies `NPCLosCheck` (6,552 bytes)
through its complete original bracket, a real caller-local CHOPPER registry
binding, and the original stack-switch checks. Its **24 original inline-ASM
bytes remain declared and separately reported**; they are not new authored C.
The actual successful level-9 buffered load and original memcpy establish
the 1,120-byte `ChopperTargeting` provider at its real destination, with denied
and other-level paths acquiring no bank credit. The complete 280-byte
`LevelLoadData` and provider each reproduce the original in both native and
guest C. This adds 7,952 Italian verification bytes, zero unique C/Data, and
reduces only the explicitly qualified file bytes previously labelled
unmapped. MAIN's 818,624-byte denominator and every other release's credit
remain unchanged. Full ENTER equivalence, global bank residency, SDK/file
providers and the remaining bank bytes are not claimed.

The following Italian-only HMD/NPC increment adds eight counterparts and
4,512 verification bytes, with no new unique C or Data. The complete HMD
root uses the published Italian assertion lines 2495/2528 instead of US
2485/2518; these two semantic constants are checked explicitly, not hidden
by normalization. Its unique complete filename and named object references
are authenticated before qualifying the seven dependent NPC roots.
`NPCDeactivate` retains its existing `shaping_local` forced-C classification.
No instruction-emitting ASM, allocation or other-release credit is added.

Eight further Italian HOG, SOL, explosion, HMD-animation and sound
counterparts add 1,452 verification bytes, zero unique C/Data. Five complete
initialized minimum views are independently unique in both originals; the
sound alias resolves to the already-verified `PauseAllLoops` root. Complete
brackets, indexed operand checks and fresh whole-C pairs remain required.
The grenade/roll trio, `NPCDoAction` and operand-only proposals remain
uncredited; their partial dependency evidence is not a match.

The subsequent coordinate-field increment qualifies those four previously
held grenade/roll/action roots, 2,280 verification bytes and zero unique
C/Data. Independently authenticated retained objects name each coordinate
field; the original grenade-position base, three stores and derived load
are traced in both releases. Fresh candidate objects confirm every named
HI16/LO16 addend before complete C links and original brackets pass.
These are only minimum three-coordinate views, not allocation claims.

Seven Italian weapon, sound-group and flashlight counterparts add 532
verification bytes, zero unique C/Data. Retained named objects establish
weapon fields and the sound byte alias at the existing group's base plus
two. Flashlight placement requires all seven slots of the complete unique
84-byte display interval, its original neighbors and three independently
retained named accesses, not just the two words' byte signature. Complete
brackets, indexed roles and two fresh whole-C links qualify each root.
The display neighbors and interval receive no additional C, ASM or Data
credit. Both sprite roots remain uncredited because the proposed color
object lacks an independent identity.

Round30 adds eighteen Italian counterparts and 7,820 verification bytes,
zero unique C/Data. Ten collision, text, NPC and objective roots use
independently authenticated minimum fields and retained original neighbors.
The text sound-tick view records the different US/Italian distances to its
right neighbor; it does not infer a shared layout or padding. Five geometry
roots require the complete four-member segment/line bracket and the separate
reverse-ray caller, resolving repeated bodies without signature-only credit.
Three display/texture roots use retained named camera-word accesses and the
independently identified external `MoveImage` entry. Its five-entry original
SDK family and unique diagnostic slots establish identity only, not additional
C, ASM or Data credit. Particles, sprite color, music and the separate
math/plane groups remain uncredited by this increment.

Round31 adds seventeen Italian counterparts and 2,588 verification bytes,
zero unique C/Data: three matrix-vector routines, three target-camera
routines, five plane routines and the six-root flash/texture/billboard prefix.
Complete original brackets, named bindings and two fresh whole-C links qualify
each root; repeated short bodies retain their ambiguous discovery records.
The identity-matrix dependency uses the unique serialized pointer across both
matrix copies in each original. Its authored initialized views do not turn
zero-size `STT_NOTYPE` symbols into original allocation extents.

The plane constant is a complete 16-byte per-function readonly section,
referenced through an unnamed `STT_SECTION` relocation and four word loads,
not a newly named global. Seventeen aligned copies of the vector exist in
each image. Its placement instead uses the unique complete 44-byte interval
between independently named HOG and VSync diagnostic contexts. Those SDK
contexts and readonly bytes receive no additional C, ASM or Data credit.

`PlaneGetY` and `EGSDisplayInitBillboardAnimation` preserve their compiler
division-error `BREAK` 7/6 instructions. An explicit opt-in control check
recognizes only the complete signed-DIV quotient/remainder guard and records
both exceptional exits alongside normal returns. It does not ignore traps,
change ordinary control checks or accept unrelated exceptions or unsupported
delay slots. Regional provenance is regenerated for all seven profiles
because this shared analyzer is an input; non-Italian matching credit and
native US outputs are unchanged. Joystick, effects bank-context, particle,
sprite-color and music candidates remain excluded from this increment.

Round32 adds three Italian effects counterparts and 616 verification bytes,
zero unique C/Data: `ObjectFreezeAnim`64, `SfNullObjDispatch`8 and
`EFFECTSObjDispatch`544. The complete unique original bracket between two
retained C neighbors resolves the repeated empty body. Named US relocations,
complete linked objects, original dispatch-table entries 54/83/117 and the
actual INIT loader route independently establish the counter word and opaque
call entry. Each root passes two fresh whole-C links. `ObjectFreezeAnim`
retains its `register_hint` classification; `EFFECTSObjDispatch` retains
`dummy_argument` and `duplicate_alias`. No instruction-emitting ASM is added.

The new four-byte counter view is supported by its actual clear, increment,
decrement and clamp accesses. The separate 132-byte callback/sound reset
routine supplies closed original context only: three other bindings remain
unsupported, so it receives no C credit. The opaque entry is specific to the
original INIT physical call slot used by effects message 2, not proof of
all-bank equivalence or runtime residency. Complete hashed INIT originals,
their independently closed neighboring routines and the retained reset call
establish that limited identity; none receives provider C, ASM or Data credit
or expands the supported-overlay denominator. Joystick, its initializer,
the loader/queue candidates, particles, sprite color and music remain
uncredited. No shared source or analyzer changes are required, so all other
versions' complete reports and provenances remain unchanged.

Round33 adds three Italian counterparts and 2,604 verification bytes, zero
unique C/Data: `SysFlushMsgQueue`72, `SysLoadData`432 and
`GameSysJoystick`2100. The complete closed 504-byte queue/loader group lies
between two retained C neighbors. Named objects, the independently closed
original `SysExecute` caller and the retained copier's actual argument,
count and ID accesses establish the distinct next-queue base and halfword
ID fields, without deriving a second allocation from adjacency. The period
compiler confirms 28-byte messages and a four-byte count prefix; a wrong
32-byte layout is rejected. Both path formats have minimum complete
13/9-byte NUL views, independently placed in a unique complete 64-byte
interval by retained named movie/overlay callers, not string signatures alone.

The joystick keeps its `offset_arithmetic` classification. Its authored
controller-head view is only 20 bytes, not the US 384-byte view or an original
allocation. Individual mode/button fields, the actual halfword timer
increments and the complete index/timer interval are checked separately;
the different US/Italian gaps beside the pending byte are not transferred.
The demo-buffer pointer is established through the actual boot/main route,
the explicitly variant frame-loop writer and the newly whole-C-verified
loader. The 168-byte original SDK boot ends in `BREAK`1: its default graph
remains not normally closed, with no analyzer change or SDK credit. The
bounded frame-loop switch and closed `SysExecute` supply original context
only, as do `main`, `SysInit` and the joystick initializer. The new external
`srand` binding uses the complete BIOS trampoline family, not SDK C credit.
All three credited roots pass two fresh whole-C links. No original
allocation, padding, Data, additional ASM or overlay coverage is inferred.

Round34 independently qualifies `ObjectResetCallbacksAndSounds`132 in
Italian, adding 132 verification bytes and zero unique C/Data. Its complete
closed original root lies between two retained C neighbors. Five explicit
authored initializers form a unique identical 228-byte interval, anchored
before, inside and after by retained named object/whole-ELF accesses.
This places the two sound-record views independently; the second has ten
standalone aligned occurrences and is not placed by stride alone. The period
US data labels are `NOTYPE` with size zero: they establish addresses, not
original allocation extents.

The remaining byte view has named zero-addend reads and a clear in the
original PLAYER/TGT dispatchers. Both complete retained brackets, all
instruction slots and all three bounded switch graphs are checked, including
76/43/41 serialized table entries and their US object relocations. Named
retained dispatch-table access and matching original pointer roles establish
reader identity. These readers, `NPCActionDoneCAS` and `ObjectAimModeReset`
remain original context only, not additional C credit. The reset itself
passes the unchanged strict operand/boundary gate and two fresh whole-C
links. No source, analyzer, SDK, Data, ASM, padding, allocation or overlay
coverage is added.

Round35 uses published `b290352dd81595ba976d644a9638a10b08f33b41` and
independently qualifies Italian `LIGHTObjDispatch`2684 and
`ROTATINGObjDispatch`328: **3,012 regional verification bytes, zero unique
C or Data**. Both complete original roots fill the retained
`UseBeaconUpdate` to `ObjectTeleportPlayer` bracket and pass two fresh
whole-C links. The LIGHT switch proof checks all 41 serialized entries,
the named US object relocations, the unsigned bound and every resolved
original control-flow edge. The default analyzer still reports the
indirect jump as unresolved; the separate authenticated table proof closes
that specific graph without weakening the analyzer.

The generated table owns only 164 bytes; its four compiler-alignment bytes
remain uncredited. The vector is a minimum 16-byte address view in a unique
92-byte initialized interval, not the source's overlapping fifth word or an
original allocation. Two INIT-only code-entry views are established by the
actual hashed loader/destination, named dispatch slots and complete original
provider/neighbor contexts. These do not establish all-bank residency,
provider C, Data or additional overlay coverage. The INIT assertion variants
and `ObjectDoMovieEx` remain original context only. Full canonical regression,
preservation and report-freeze gates remain required before publication.

Round36 uses published `cf0d2334961383366e86c5678bbcf7b4fea12467` and
independently qualifies eleven Italian counterparts: `SysStatePop`96,
`SysExeTickQueueInit`72, `SysExeTickGetTimerTicks`68,
`SysExeTickQueueTimer`284, `EGSDeviceControllerPoll`364,
`EGSDeviceControllerRead`96, `EGSDeviceControllerGetStatus`96,
`TextAddPersistentString`172, `TextAddMarker`360, `DoorLiftMoveUpdate`1024
and `EGSDisplayPacketAreaMalloc`228. These add **2,860 regional verification
bytes and zero unique C or Data**. Every complete original root has its
independently established role, closed graph and actual named-object
bindings; every whole canonical C body passes two fresh uncached links.
Assertion differences use only the published version-selected macros.

Two next-entry boundaries split only previously zero-credit spans.
`SysSetState` is identified by its complete original 52-byte body, actual
named state-depth/stack/callee operands and retained surrounding routines.
The first entry after `DoorLiftMoveUpdate` is independently selected by
the corresponding `ELEVATORObjDispatch` table index from the retained
dispatcher's actual named-table operand. Neither entry receives C credit,
and the bounded pointer search establishes no dispatch-table allocation.

The ten new minimum views claim neither original allocations nor Data.
The timer view covers sixteen 12-byte entries. Controller records have
60-byte stride but only 476 bytes of observed access: the last four bytes
remain unclaimed. The packet view is 68 bytes, and the controller filename
owns only its eleven NUL-terminated bytes, not the following five-byte gap.
The text-list aliases identify one four-byte head, independently cleared
by the original initializer and used by the persistent/marker paths; the
text filename owns nine bytes, not the US twelve-byte view. The elevator
context is an address-only byte in a unique typed 260-byte initialized
interval with independent retained anchors; its callee does not read it.
Period size-zero data labels establish placement, not allocation extents.

The original countdown is an independently identified caller of the
persistent-string routine, but its text x-coordinate changes from 50 to 58:
it remains a genuine uncredited variant, not assertion metadata. The
joystick initializer's +92 field, three aim-reset words, original-only
initializers/dispatchers and SDK/INIT providers remain uncredited.
Normal US/REV1 generation and US verification, full Italian verification,
unaffected-version reports/provenances, all 1,495 prior complete Italian
artifacts and supported overlays, fixed denominators, and the final
deterministic report freeze remain mandatory before publication.

Round37 uses published `657e64ee69f447ec164a583c1a0ebddfd108c117` and
independently qualifies five Italian counterparts: `SysSetState`52,
`ELEVATORObjDispatch`1836, `TextDeleteWindowLines`120, `Textstrlen`88 and
`PickupShowStatusMsg`228. These add **2,324 regional verification bytes and
zero unique C or Data**. Complete original boundaries, caller/neighbor roles,
graphs and actual named-object operands are rechecked on that pin, followed
by paired complete uncached links of the unchanged shared C.

The elevator switch owns 164 bytes for its 41 independently resolved entries;
the following four zero alignment bytes remain unowned. Its unknown indirect
transfer is retained in the default analysis and closed separately against
every original table target and the unsigned bounds check. The actual named
MAIN call, authenticated INIT loader/file and original constructor bracket
identify only a four-byte opaque INIT-specific provider entry. They establish
neither provider C, Data, runtime residency nor all-bank equivalence.

Three additional minimum views cover ten 24-byte text-line primitives,
27 two-byte pickup-message handles and 27 checksum bytes. Their independently
closed original initializers, retained callers/neighbors and actual named
zero-addend operands agree with the new users. Original loops establish these
access extents, not original allocation sizes; alignment gaps are unclaimed.
`TextInitialize` and `PickupInitData` remain original-only context. The former
has a genuine spare-window Y change from 90 to 95 and five unresolved views.
`TextActivateAllWindows` remains excluded pending a US-exact source correction
for its pointer bounds. The unresolved text-animation compiler shape and
pickup-take regional differences also receive no credit.

Normal US/REV1 generation and US verification, full Italian verification,
unaffected-version reports/provenances, all 1,506 prior complete Italian
artifacts and supported overlays, fixed denominators, and paired final
deterministic report passes remain required before publication. The existing
joystick +92, countdown geometry and aim-reset binding holds are unchanged.

Round38 uses published `ba25e9f56a3f06bfad846b382102baf893e769a8` and
independently qualifies `PickupInitData`332, `ObjectBombDamagedCallback`176
and `SWITCHObjDispatch`2120: **2,628 regional verification bytes and zero
unique C or Data**. The unchanged authored C passes two fresh complete
uncached links per root after normal US/REV1 regeneration and verification.

The pickup initializer's four remaining fields are minimum access views:
one four-byte counter and three byte flags. Its actual named zero stores
agree with separately identified original readers/writers. The bomb family
has complete closed bodies between retained `iSwitchReactivate` and
`ObjectDetonateBomb`, with retained `UseSetSwitchCallback` following.
`ObjectBombDeath`120 supplies byte-flag context and a next-entry boundary,
not C credit. No adjacency-based field placement or blanket GP shift is used.

The counter reader is the localized Italian `StringInitMessages`104,
identified by the actual named call in the authenticated original INIT
`ENTEROverlay` and its closed body ending at the known contact-message
entry. It selects localized pointers with a counter comparison against two;
the US 160-byte function formats strings instead. Only their independently
established role and actual word read support the minimum view. Neither
source equivalence nor C credit is claimed for that regional variant.

The switch owns 164 bytes for 41 original table entries, with four unowned
zero alignment bytes. Its default unknown indirect transfer at +196 remains
recorded; a separate check resolves every table target, proves the unsigned
message bound has no bypass, and closes every instruction in both bodies.
The existing retained `ObjectElectronicDestruction`184 supplies one named
callee alias. The actual message-two call and the authenticated INIT file,
loader and closed 400-byte `SWITCHObjInit` context identify only a four-byte
opaque INIT-specific code-entry view. Provider C, allocations, Data,
all-bank equivalence and runtime residency remain unclaimed.

Normal native gates, full Italian verification, all six unaffected regional
build/report/provenance checks, all 1,511 prior complete Italian artifacts
and supported overlays, fixed denominators, and paired final report passes
remain mandatory before publication. `TextActivateAllWindows` remains held:
the incomplete extern fixes its declared window bound, but not the
before-start pointer formed by its postdecrement condition. Other established
regional variants and unresolved bindings retain their previous exclusions.

Round39 uses published `8838f83fdc31ce1292e7087e1d2e83f247088e87` and
independently qualifies `TGTObjDispatch`2608 and `ObjectBombDeath`120:
**2,728 regional verification bytes and zero unique C or Data**.
Both unchanged authored bodies pass paired complete uncached links.

The target dispatcher has a complete original bracket between retained
`ObjectUprightFrameMatrix` and `ObjectAimModeGetHighest`, including the
closed but still uncredited 48-byte aim-reset context. All 41 MAIN table
entries and all 71 INIT target-initializer entries are checked against actual
native object relocations. Separate graph checks resolve every destination
and preserve the default analyzers' unknown indirect-transfer records.
MAIN owns only 164 table bytes; its four compiler alignment bytes remain
unowned, regardless of the following retail item.

The three new target code-entry views are scoped to physical PARK2 or INIT,
not every bank at those addresses. The authenticated INIT `ENTEROverlay`
names the actual PARK2 filename-table entry, suffix, destination and buffered
load into the retained loader. The full physical files, two closed PARK2
128/260-byte originals, the INIT 568-byte original with its resolved table,
current exact native US source suppliers and independently retained MAIN
callees establish the named dispatch roles. None of those provider contexts
receives new C, Data, allocation, all-bank or residency credit.

The bomb-death word and byte have independent complete death-camera and
mission-report readers, with named US object operands and retained original
boundaries. The mission callee is an opaque code-entry view only: its closed
Italian 464-byte body lies between retained restart/objective routines and
preserves eight ordered named call roles, but its localized message-pointer
handling is not the US 456-byte source. The camera, report, mission variant
and aim-reset contexts remain uncredited. No blanket address or GP shift
establishes any of the six new minimum views.

Normal native regeneration and verification, the full Italian build, all six
unaffected regional build/report/provenance checks, all 1,514 prior complete
Italian artifacts and supported overlays, fixed denominators, and paired
final deterministic report passes remain required before publication.
The text-decrement, joystick +92, countdown-geometry and aim-reset binding
holds retain their previous exclusions.

Round40 uses published `d3cb89c153e0a8274b0194feafb5604b064d938b` and
independently qualifies `SPECIALObjDispatch`2060 and
`NPCCopKilledWashington`620: **2,680 regional verification bytes and zero
unique C or Data**. Both unchanged authored bodies pass paired complete
uncached links with exactly two new minimum four-byte word views.

The special dispatcher lies between retained callback and shock-sound
entries. All 44 original table entries, owning 176 bytes, agree with actual
native object relocations. Its unsigned message-minus-two guard has no
bypass into the indexed transfer, and a separate graph check resolves all
table destinations while retaining the default unknown-transfer evidence.
The checkpoint-pointer view has two independent named reads in the
separately bracketed Italian 344-byte objective-completion original. Eight
ordered named calls establish that original's role, not C equivalence: its
localized pointer-output path differs from the US 340-byte stack-buffer path.

The Washington NPC original has retained outer boundaries and a complete
148-byte predecessor context. Its counter agrees with the actual named
zero store in the complete original 236-byte INIT reset routine reached by
authenticated `ENTEROverlay` call +1896. The current native US supplier,
physical INIT file, five retained MAIN callees and one independently
bracketed original-only 16-byte callback setter establish that reset role.
The objective variant, NPC predecessor, callback setter, ENTER and INIT reset
receive no new C or Data credit. Neither minimum view establishes an
allocation, overlay residency or all-bank equivalence.

Round1's 118 historical inline proofs move unchanged into the existing
fingerprinted `round1-000.json` manifest format. Expanding those references
reproduces the complete prior ledger semantics exactly, including the
original source pin, evidence, counts and history. This storage-only split
adds no credit and keeps the existing one-MiB file guard unchanged.

Normal native regeneration and verification, the full Italian build, all six
unaffected regional build/report/provenance checks, all 1,516 prior complete
Italian artifacts and supported overlays, fixed denominators, and paired
final deterministic report passes remain required before publication.
All previous text-decrement, joystick +92, countdown-geometry and aim-reset
binding holds retain their exclusions.

Round41 uses published `58bee3802e8d4c715c50bcbebc69a3830ad44dc0` and
independently qualifies `iSaveCreateContinue`1288 and
`SaveRestoreContinue`700: **1,988 regional verification bytes and zero
unique C or Data**. The seven Italian assertion constants come from the
published version-selected header, with US defaults preserved. Both ordinary
complete C bodies pass two uncached links against the unmodified originals;
the original-role comparison alone is not the matching proof.

The retained 44-byte `SaveCreateContinue` queues the actual named create
entry. The restore entry is the actual named call from the complete original
240-byte INIT player-setup routine, independently bounded by the previously
authenticated following INIT context. The physical INIT file and loader,
current exact native US supplier, all 15 table relocations and destinations,
unsigned guard and complete resolved graph establish that caller's role.
Its four compiler alignment bytes remain unowned, and the INIT routine,
table and helper/provider contexts receive no new C or Data credit.

Four new minimum views cover the assertion filename, generator count,
continue-point accesses and level-data word. Both independently identified
complete originals supply named complementary reads and writes for each.
The filename bytes are checked directly. The continue view's existing +8
alias agrees with a separate retained save routine, but its 1,756-byte access
extent does not establish an original allocation or Data reconstruction.
No address or GP shift supplies a missing binding.

The restore end boundary has a separate complete 744-byte original context
and its following exact-shape 48-byte accessor. The 744-byte memory-card
writer is a real variant of US 692 bytes: five retained ordered call roles,
an independently bracketed original-only 12-byte stereo getter and an extra
opaque helper are recorded explicitly. Only its entry supplies an uncredited
inventory boundary; neither that variant, getter, accessor nor extra helper
receives C, Data or provider-equivalence credit.

Normal native regeneration and verification, the full Italian build, all six
unaffected regional build/report/provenance checks, all 1,518 prior complete
Italian artifacts and supported overlays, fixed denominators, and paired
final deterministic report passes remain required before publication.
All previous text-decrement, joystick +92, countdown-geometry and aim-reset
binding holds retain their exclusions.

Round42 uses published `c0728810842053e2ecfb2c1d62ad5f702c6ed362` and
independently qualifies `SysSoundSetStereoFlag`44,
`SysSoundGetStereoFlag`12, `SaveGetMemoryCardBlock`48,
`SaveGetHighestLevel`84 and `SaveIsPlayerVirginal`16:
**204 regional verification bytes and zero unique C or Data**.
Each unchanged ordinary complete C body passes paired uncached links against
its full unmodified Italian original, with every named object operand checked.

The complete original-only memory-card writer744 calls the stereo getter;
the separately closed original-only loaded560 routine calls the setter.
Their ordered named calls and unchanged original operand regions establish
these roles without claiming complete source equivalence. Both are genuine
regional variants of US692 and US512, respectively. Their shared additional
opaque helper remains uncredited. The preceding/following original entries
and retained sound/save anchors establish the accessor boundaries; the actual
named call in the prior authenticated physical INIT240 context identifies
the virgin-save predicate, which ends at retained `ShadowInit`.

Two new minimum views cover one stereo-state byte and the 256-byte save-block
access range. Complementary original SB/LBU accesses establish the byte view,
including its explicit byte alignment. Independent actual named operands in
the two save variants include the writer's four-byte store at +252 and the
loader's read at +248; the retained `mLevelData` +4 alias agrees.
Neither view establishes an original declaration, allocation, initialized
Data reconstruction, bank residency or provider equivalence.

Normal native regeneration and verification, the full Italian build, all six
unaffected regional build/report/provenance checks, all 1,520 prior complete
Italian artifacts and supported overlays, fixed denominators, and paired
final deterministic report passes remain required before publication.
The writer744, loaded560, opaque helper and original INIT/table contexts
receive no new C or Data credit. All previous text-decrement, joystick +92,
countdown-geometry and aim-reset binding holds retain their exclusions.

Round43 uses published `18c0d774dccc7e828ad58f8ec4313f881b69ed0a` and
independently qualifies `SoundSetupFootsteps`764, `SetupAllLoaded`1396 and
`ClearVABsResolvedFlag`24: **2,184 regional verification bytes and zero unique
C or Data**. All three complete shared C bodies pass paired uncached links
against their complete Italian originals, with actual named object operands
and internal section relocations checked. No global or external views are
added. `SetupAllLoaded` retains its published `shaping_local` classification.

The footstep table owns 84 bytes: all 21 original destinations agree with the
actual object relocation addends. Its unsigned level-below-21 guard, lack of
entry bypasses and complete resolved control-flow graph are checked separately
from the default analyzer's retained unknown indirect transfer. The compiler's
four trailing alignment bytes remain unowned. Retained neighboring routines
and the independently authenticated physical INIT/ENTER call identify both
ends; the original-only sound initializer supplies an uncredited boundary.

The provider roots retain their separate original boundaries. The complete
original-only MIDI304 context ends at the 24-byte clear routine; its named
initializer call and the clear routine's end identify `SetupAllLoaded`, which
ends at retained `ReleaseAllSoundBlocks`. Physical INIT/ENTER caller roles,
MIDI304, `SysInitSound`836, the genuine menu476 variant, unresolved SDK
providers and two runtime pointer views receive no C, Data, allocation or
residency credit. The initializer's Italian assertion macro does not by itself
resolve its dependency holds.

Normal native regeneration and verification, the full Italian build, all six
unaffected regional build/report/provenance checks, all 1,525 prior complete
Italian artifacts and supported overlays, fixed denominators, and paired
final deterministic report passes remain required before publication.
All previous text-decrement, joystick +92, countdown-geometry and aim-reset
binding holds retain their exclusions.

Round44 uses published `495c73d31bedd96a755af44c1d5e98351a7c81dc`.
Fourteen shared C functions add **7,848 Italian verification bytes**.
The [counterpart proofs](../regional/proofs/SCES_019.13_MAIN/round44-000.json)
record the original dispatch entries, decoded object relocations, complete
control flow and full linked body fingerprints.

Eight callbacks cover jump, crouch, reload, climb down, target acquisition,
aim and target selection. The original `PlayerCASInit` references locate the
108 action sets in each executable. The set completion pointers and sequence
start pointers identify the callbacks independently of their code. The
authenticated physical INIT/ENTER call at offset 1,516 identifies
`TargetResetLevelState`. The nine functions account for 3,604 bytes.

The remaining 4,244 bytes cover glass, tracer and shell updates and flat and
world polygon rendering. The original `ssUpdateAndDisplay` references locate
the two particle dispatch tables. The glass callback also reproduces its
complete 16-byte read-only mask at the Italian address.

Two uncached focused builds each verify all 14 new bodies and 56 retained
functions. Six new address bindings cover only observed accesses, including
the first localized target-message pointer. The next Italian pointer belongs
to the armor message. Context routines, tables, literals and SDK calls earn
no additional code or data credit. The MAIN denominator remains 818,624
bytes. Splitting previously unmatched spans changes the provisional function
count.

Round45 keeps the published US source from Round44 and adds **eight Italian
functions and 2,324 verification bytes**. The
[counterpart proofs](../regional/proofs/SCES_019.13_MAIN/round45-000.json)
cover all original instructions, complete function boundaries and two fresh
focused builds with 37 retained witnesses.

The physical INIT/ENTER call at offset 1,500 leads to the full 7,580-byte
`CASAnimInit` context. The 30 event lists identify the edge-grab, door and
XA callbacks. The edge-grab switch reproduces all 70 relocated destinations.
The adjacent XA wrapper and two line-of-sight helpers fill complete gaps
between retained functions. The latter pair includes a 16-byte direction
constant.

The NPC route selector writes a three-word result between two retained
vector slots. The fire-wave routine reads the camera matrix pointer and
sets the flag cleared by the original particle initializer. The supporting
overlay, particle contexts, access views, read-only sections and dispatch
tables receive no additional credit.

Round46 adds **eleven Italian functions and 1,972 verification bytes** from
the same published US source. The [proofs](../regional/proofs/SCES_019.13_MAIN/round46-000.json)
include paired focused links of the new functions alongside 39 retained
routines.

Physical INIT/ENTER calls identify the particle and NPC initializers. Their
state accesses agree with the adjacent particle setter and a separate NPC
class test. The halfword cleared by NPC initialization aliases the two bytes
already accessed at offset 2 in the generator-count view. The physical
MUSEUM2 guard callback independently identifies `NPCDropGun`.

The original `SysInit` transfer to `GameSysTableHook` precedes ENTER by 16
bytes in each executable. The hook stores the address of a 46-record level
message table. Its handler slots distinguish the empty function at ID 3 and
`GameSysEOL` at ID 33. The latter and `PlayerReinit` both call the retained
`SavePlayerPreserve` through its US alias. The remaining two functions compute
horizontal distance and rotation.

The provisional Italian label at `0x80016B14` reused a US address. The
retained `GameSysJoystick` call at offset 584 targets `SysStopMovie` there.
That 528-byte span keeps its boundaries and zero credit under a neutral name.
The 132-byte distance routine is at `0x8001738C`. All prior exact rows and
the supported overlay coverage are preserved.

Round47 adds **four Italian functions and 3,672 verification bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round47-000.json) cover the
complete bodies and two fresh focused builds alongside 31 retained functions.

Mode 3 in the original seven-entry interface animator table selects
`InterfaceModeNightvisionAnimate`. The next mode establishes its end.
The physical INIT/ENTER call leads to the original interface setup, which
independently references the same 26 quads and two triangles. Three original
meter calls select the three points used by `InterfaceAnimateRadarLine`.
Each Italian Y coordinate and its corresponding caller constant move up
eight pixels. The variant callers remain uncredited.

`EGSTextureCreateAnimated` uses a 50-slot pool immediately after the Italian
frame tick array. The four intervening US bytes do not occur in Italy.
`EGSDisplayReinitCameras` resets three fields between retained display
references. These views describe accesses only and add no data credit.

Round48 adds **nine Italian sound functions and 972 verification bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round48-000.json) cover five
contiguous windows between retained sound functions. Two fresh focused builds
each reproduce 27 complete bodies, including the nine additions.

`SoundRegisterMIDI` calls `SsSeqOpen` and `SsSepOpen`. `ShutdownSound` calls
`SsQuit`. The three targets agree with the supplied PsyQ 4.3 sound library
at all 175 relocation sites across both originals. The manifest records the
neighboring functions, shared data references and module diagnostics. These
are external call targets only.

The original `DoSoundTick` switch and both callback paths independently
identify the six words used by the VAB and XA setters and direct playback
wrappers. The two indirect targets remain unresolved and the exception paths
end at BREAK. This evidence adds no tick routine, SDK or data credit.

Round49 adds **three Italian VAB registration routines and 808 verification
bytes**. The [proofs](../regional/proofs/SCES_019.13_MAIN/round49-000.json)
follow the physical INIT/ENTER call through the original `SysInitSound` into
`SoundRegisterVABWhole`. Its direct call to `SoundRegisterVABPartly` brackets
`SoundRegisterVABContinue`. The retained completion routine follows.
Two fresh focused builds each reproduce all 11 selected bodies.

The library contains two identical 52-byte wrappers. The unique 112-byte
module prefix, internal callback and neighboring functions establish that the
game calls the first one. The full and partial transfers agree on the three
shared VAB data references. All three SDK targets remain uncredited.

The SPU address reads use a unique sequence immediately after the retained
pickup data. Word 15 coincides with the address-only leading word of the MIDI
view. The named range retains its published 60 bytes. No object extent or
data credit is inferred. `SysInitSound` remains context in this round.

Round50 verifies **all 836 bytes of Italian `SysInitSound`** using the
published assertion line 454. The [proof](../regional/proofs/SCES_019.13_MAIN/round50-000.json)
follows the physical INIT/ENTER calls at offsets 560 and 220 to the entry
and the following menu bank routine. The latter remains uncredited.

The retained volume getter and setter locate the first volume byte. In
both executables, the preceding word holds the only literal pointer to the
slot between the damage and MIDI accesses. `SysInitSound` stores the image
pointer in that slot at offset 108. Both named HOG lookups pass the handle
to the retained reader, which loads the image at offset zero. This establishes
the two distinct addresses without assuming that pointers survive a free.

The VAB and MIDI callees were verified in the preceding rounds. Two fresh
focused builds each reproduce 16 complete routines. The six strings, two
pointer words and second volume byte are access evidence only. No SDK,
data, allocation or additional overlay credit is included.

Round51 verifies **nine Italian functions and 1,104 bytes**. The
[proofs](../regional/proofs/SCES_019.13_MAIN/round51-000.json) cover three
complete intervals. Two fresh focused builds each reproduce all 24 selected
bodies.

The first interval runs from the retained halt routine to the movie stop
entry. The next runs from the retained string noise routine to the rectangle
helper. Retained callers independently establish the endpoint addresses.
The two variant callees receive no credit.

Between `SpriteSuperSetXY` and `SpriteGet`, the interface texture loader
walks 64 names. Following every occurrence of the first name and comparing
all 64 strings identifies exactly one pointer table in each executable.
The color word follows the retained foot-effect pointer. The Italian layout
has eight fewer bytes before the radar IDs. Neither view adds data credit.

The physical INIT/ENTER call at offset 1692 also identifies the nine
instructions of `AnimateDeactivateAllSlots`. Its loop clears the active byte
of seven 96-byte slots. The retained recoil routine immediately follows
and independently references the same slot array.

Round52 verifies **all 416 bytes of Italian `SetupSound`**. The
[proof](../regional/proofs/SCES_019.13_MAIN/round52-000.json) starts at the
physical INIT/ENTER call at offset 212 and ends at the retained whole-bank
registration routine. Two fresh focused builds each reproduce nine bodies.

The original passes 2 and 16 to `SsSetTableSize`. The library computes a
176-byte stride, placing the table base exactly 5,632 bytes before the
callback array in both builds. Only the address is used for matching.

The four external sound targets agree with all 60 library relocations.
Both originals use six timing cases in the same order. The signed and
unsigned checks lead to offsets 304 and 288 respectively. These edges
and the switch account for all 82 instructions of `SsSetTickMode`. The
eight trailing zero bytes remain outside the graph. No SDK, table, overlay
or allocation credit is included.

Round53 verifies **18 Italian MAIN routines and 3,932 bytes**. The
[proofs](../regional/proofs/SCES_019.13_MAIN/round53-000.json) cover 57 full
bodies in each of two fresh focused builds. The camera update retains its
24 bytes of original scratchpad assembly. Across Italian MAIN the two
declared routines now contain 48 bytes of original assembly.

The physical INIT/ENTER call at offset 28 identifies `GameCameraInit`.
Its mode table selects the retained true predicate, `GameCameraUpdateCallback`
and `GameCameraApplyView`. The two division guards use sine and cosine
lookups at indices 413 and 611. The original table gives 2,425 and 3,301
in both builds, producing a field of view of 261 and bypassing both BREAK
sites. Initialization clears the countdown at control offset 512 and the
update decrements it immediately before the retained slot list.

Other INIT/ENTER calls locate the fog loader, the XZ and Y collision
setters and the display allocator. The loader copies 100 words before the
retained blast origin. Original sorter accesses independently corroborate
the packet flag, packet count and frame interval. The full 36-byte LSEEK
library member identifies the development call in `EGSFileAccess`. No
return behavior is assumed for its development BREAK.

The differing display, graphics, state and text routines provide boundaries
and call evidence only. No data, SDK or overlay credit is included.

Round54 verifies **six Italian MAIN dispatchers and 6,516 bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round54-000.json)
identify the door, fire, generator, glass, laser and pickup handlers at the
same indices of the original 128-entry dispatch table. Two fresh focused
builds each reproduce 23 complete MAIN bodies.

The message 2 path in each dispatcher calls a constructor in the physical
INIT file. The original INIT functions from the linked-camera lookup through
the switch constructor fit together without gaps. Retained calls from the
elevator, light, rotating and switch dispatchers independently identify
entries in this sequence. The separate path helper differs in two assertion
line arguments. Its callers and original instructions provide context only.

The checks cover five 41-entry message tables and the door handler's second
121-entry table. The four bytes after each read-only section remain unowned.
The new constructor names bind only the observed INIT entry addresses.
There is no additional overlay, data or residency credit.

Round55 verifies **six Italian MAIN routines and 6,300 bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round55-000.json)
cover 37 complete linked bodies in each of two fresh focused builds.

Eight action sets use `PlayerCameraModeCAS` as the completion callback and
ten use `NPCActionDoneCAS`. Their switches have 68 and 76 entries. The
physical INIT animation setup references the event list at Italian
`0x80104ccc`. Event 1 calls `GameCamDeathViewCASAnimCB`, followed by the
negative list terminator. Three 68-byte sound tables appear immediately
before the gravity value in both executables.

Interface mode 4 selects `InterfaceModeMenuAnimate`. The neighboring modes
establish both boundaries. Both 25-entry switches and the 248-byte quad
table agree after decoding the addresses. The remaining four alignment
bytes after the switch tables stay unowned. Two unique adjacent direction
tables identify the defaults used by `GameSysJoystickInit`. The retained
window color setter and string length routine bracket
`TextActivateAllWindows`. No table, allocation or overlay credit is included.

Round56 verifies **11 Italian MAIN functions and 11,016 bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round56-000.json)
cover 42 complete bodies in each of two uncached focused builds.

The signed division analysis recognizes 26 complete compiler guards and
preserves all 52 exceptional exits. The frame rate calculation uses an
unsigned quotient. Both original functions contain the same five instructions
at offset 120. The nonzero branch skips BREAK 7 and reads the quotient.
The proof retains the default analyzer's exception record at offset 132 and
counts that exit separately. No assumptions about runtime divisors are needed.

The original particle update table selects the explosion and taser callbacks
at indices 0 and 5. The taser and electrical spark reference the same
16-byte vector after the particle source filename. The other checks cover
line and box intersection, NPC damage, fog color, sprite centering, music
volume and movie audio. The 12-byte reader between the fade routine and
sound block lookup has a unique whole body in each executable. No table,
constant or overlay credit is included.

Round57 verifies **three Italian MAIN routines and 4,152 bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round57-000.json)
cover 30 complete linked functions in each of two focused builds.
The original Italian main loop calls `SysExecute` at `0x80014f74` and
`SysMovieTransitionTick` at `0x800151f0`. Only the two call windows of
the variant main loop provide evidence.

`SysExecute` processes CAS before the state checks and message dispatch.
Global and level messages jump to the handler call. Object and special
recipient 666 messages pass through a null check first. The special read
lies outside the normal 128-entry dispatch table and adds no table ownership.
Five original scratchpad stack switches account for 124 bytes. Across the
three classified Italian functions, 172 bytes remain original assembly.

`SysStall` installs the movie transition callback. `DoSoundTick` uses a
14-entry switch, clears the VAB callback after calling it and clears the XA
callback before calling its saved value. All eight signed division exception
exits remain explicit. The indirect calls establish local continuations only.
No credit is claimed for runtime callback targets, data or overlays.

Round58 verifies **three Italian MAIN dispatchers and 3,644 bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round58-000.json)
cover 27 complete linked functions in each of two focused builds.
The dispatch table selects the automatic pickup at index 99, the computer
at indices 4 and 5 and the switch handler at indices 46 and 89. All five
indirect calls use the same callback words as the retained setters.

The physical INIT constructor chains identify each message 2 call. The
retained target and door handlers establish neighboring boundaries.
No runtime callback or overlay credit is included.

The apparent entry at `0x8008dfe8` lies 36 bytes inside the pickup handler.
Its sole aligned JAL producer at `0x800ac82c` lies inside the authenticated
embedded PCHAN.HOG. The inventory retains the rejected entry, the producer
and the asset digest. The provisional count decreases by one. The original
code denominator and all previously verified functions remain unchanged.

Round59 verifies **five Italian MAIN routines and 2,220 bytes**.
The [proofs](../regional/proofs/SCES_019.13_MAIN/round59-000.json)
cover 25 complete functions in each of two focused builds.

Dispatch indices 26, 87, 88, 100 and 108 select `INTERACTObjDispatch`.
The message 10 path uses the BASEEXT alarm switch for type 100 and the
CAVE missile action at the other call site. The physical files establish
the entry addresses without claiming runtime residency. The neighboring
BASEEXT objective routine reorders loads and supplies boundary context only.

Dispatch index 42 selects `NPCGenDispatch`. Its eight-byte NPC filename
ends immediately before the damage callback in Italy. The US executable
has four additional intervening bytes. The INIT object creation entry and
both assertion sites agree. The two dispatchers add no overlay credit.

Unique call windows in the differing interface setup and display sorter
identify `ObjectAimModeReset` and `EGSDisplaySetGTEAmbient`. The retained
resolution getter and the call to the graphics reset provider establish
`EGSDeviceGraphicsReset`. No data or SDK credit is included.

Round60 verifies the **3,604-byte Italian `PLAYERObjDispatch`**.
The [proof](../regional/proofs/SCES_019.13_MAIN/round60-000.json)
records two uncached builds of ten complete functions. The player occupies
dispatch slot zero between verified neighboring functions. The US compiler
steering classifications remain in the Italian ledger.

The compiler emits a 48-byte literal section at `0x80010b1c` and a 43-entry
message table at `0x80010b60`. Both match their original addresses and
fingerprints independently. All 43 object relocations lead to the same
17 relative targets in both originals. The 20 intervening bytes and four
alignment bytes after the table stay unowned.

Message 2 enters at offset 140 and calls the physical INIT player constructor
at offset 144. The constructor sits between player collision setup and camera
scrim initialization. Its assertion line changes from 2,738 to 2,844.
These contexts add no provider, data or runtime residency credit.

The regional builder now uses the existing split read-only section checks.
Before adding this function, fresh builds of all seven regional profiles
reproduced their prior reports and summaries byte for byte. Only the shared
tool provenance changed in that checkpoint.

Round61 verifies **seven Italian functions and 5,984 bytes**. The
[proof](../regional/proofs/SCES_019.13_MAIN/round61-000.json)
includes two uncached builds of 35 complete functions. The original global
message records 18 and 19 select `ParticleUpdate` and `GameReactivateTerrain`.
Two calls from `MovementUpdateAfterDisplay` identify `AnimateProcess`.
The camera dispatch entries, the objective callback exchange and its
consumer supply further independent checks.

The sniper HUD uses the localized messages and aliases records 8 through
15 of the existing bar array. The difficulty message also matches its
Italian pointer and text. The terrain stack switch contributes 24 original
assembly bytes. Three routines retain forced scratch calls, including two
grandfathered US cases. These matches add no unique C, data or overlay
credit.

Round62 verifies **ten Italian functions and 1,084 bytes** in the display,
controller and debug code. The
[proof](../regional/proofs/SCES_019.13_MAIN/round62-000.json)
compares two uncached builds of 26 complete functions. The controller
initializer passes two 34-byte buffers to `PadInitDirect`. The direct
call inside the repeated `PadStartCom` wrapper distinguishes it from
other wrappers. Four original screen tests also have identical bodies.
The caller and following function distinguish the animation target.

The controller's first call points to `MemCardInit` at offset `0x1eb0` in
both physical MOVIE files. Both MAIN images have zeros there. The SDK
objects establish context for these calls. No runtime residency, external
provider, SDK, assembly, data or overlay credit follows from that evidence.

Round63 verifies **ten Italian functions and 4,452 bytes**. The
[proof](../regional/proofs/SCES_019.13_MAIN/round63-000.json)
includes two uncached builds of 25 complete functions. The 3,868-byte
object sorter retains its US compiler steering classifications. The
approved US source passes the existing `check_srav` audit. Both originals,
all three objects and both Italian links contain the same unrelocated
`srav` instruction at offset 152.

The display caller and three adjacent assembly callees establish context
only. All five absolute operands in the final callee resolve to the packet
or DLA references in the corresponding original. Its three jumps stay
within the checked function, including the code following the return.

Three frame helpers share the same instructions and call targets in each
build. Their complete sequence between verified neighbors is unique.
They keep their US order without any distinction in inferred behavior.
The camera transition accessors independently agree with the callback
on the control word at offset 512. No new assembly, provider, data or
overlay credit is included.

Round64 verifies **five Italian functions and 788 bytes**. Two uncached
builds each compared 20 complete functions. The
[proof](../regional/proofs/SCES_019.13_MAIN/round64-000.json)
checks all ten compiler-generated interface dispatch entries, preserves
the forced scratch call and resolves the aim alias to the existing
eight-byte return stub. The timer callback remains dynamic.

The Italian failure helper passes a localized string directly to
`LevelObjectivesIncomplete`. The US helper constructs its message with
`sprintf`. Both complete helper bodies and both countdown renderers
supply context only. The two texture step routines call physical INIT
and TITLE entries respectively. Their original overlay instruction
sequences and direct calls are checked without asserting residency or
adding provider, data or overlay credit.

Round65 verifies **three Italian display sorters and 6,536 bytes**. The
[proof](../regional/proofs/SCES_019.13_MAIN/round65-000.json)
records two uncached builds of 16 complete functions. The main sorter
calls both the terrain and HMD sorters. Its scratch call also identifies
the object sorter from Round63. All three retain their US compiler
steering classifications. The HMD load-delay nop is the destination of
both other paths at the join. The two terrain shift sites pass the
approved US source audit and the independent Italian instruction checks.

Six complete SDK objects have unique matches outside their relocation
fields in both originals. The original terrain callees include a BREAK,
eight bytes of padding in one screen test and a sector routine with a
local branch-and-link. Its 40 unreachable bytes after the outer return
remain explicit. These checks add no provider, SDK, data, assembly or
overlay credit.

Round66 verifies **two Italian routines and 424 bytes**. The
[proof](../regional/proofs/SCES_019.13_MAIN/round66-000.json)
uses two uncached builds of nine functions. In each original a unique
literal pointer identifies `MovementGobjMoveCAS` 204 bytes after the
action table address loaded by `PlayerCASInit`. The two scratch calls
share one stack restore. The path without a call skips that restore
and reaches the forced load-delay nop. Four calls from three retained
callers identify `EGSDebugAssert`. Both stack tests, both delay slots,
the BREAK and the compiler string are checked. The runtime callback
target remains unknown.

The two routines account for 60 further bytes of original inline
assembly inside the verified C and retain explicit compiler steering.
The US grandfathered registry is unchanged. There is no additional
assembly, allocation, Data, SDK or overlay credit.

Round67 verifies **54 more functions and 16,100 code bytes in each of
PAL English, French, German and Spanish** against published US source
`495c73d31bedd96a755af44c1d5e98351a7c81dc`. The Italian ledger supplies
the candidate list. The four new proof manifests cover
[English](../regional/proofs/SCES_019.10_MAIN/round67-000.json),
[French](../regional/proofs/SCES_019.11_MAIN/round67-000.json),
[German](../regional/proofs/SCES_019.12_MAIN/round67-000.json) and
[Spanish](../regional/proofs/SCES_019.14_MAIN/round67-000.json).

Each release has 59 unique windows that pair a new function with an
existing neighbor on the same side in US 1.0, Italian and the target
release. Two uncached compilations per release reproduce the complete
bodies, including the two forced scratch calls from `AnimateProcess`
to `AnimateAimArmPose`. The proof checks named relocations against
the existing bindings and follows branch targets and delay slots.
Full regional C ledger checks and reports retain every prior matched unit,
overlay and core byte denominator. Splitting unmatched spans adds 32
provisional boundaries per release relative to the previous reports.
The prior README overstated the French, German and Spanish provisional
counts by one. The table now uses the generated report counts.
The batch adds no unique C or data credit.

Round68 adds **11 functions and 2,492 code bytes in each of PAL
English, French, German and Spanish**. The established Italian matches
supply the reference for these four proof manifests in
[English](../regional/proofs/SCES_019.10_MAIN/round68-000.json),
[French](../regional/proofs/SCES_019.11_MAIN/round68-000.json),
[German](../regional/proofs/SCES_019.12_MAIN/round68-000.json) and
[Spanish](../regional/proofs/SCES_019.14_MAIN/round68-000.json).

Each release has twelve unique adjacent pairs across US 1.0, Italian
and the selected executable. Two uncached focused builds reproduce the
same functions, object files and linked bodies. Full ledger checks and
two report passes preserve all previous matches, overlay results and
code denominators. Splitting unmatched ranges adds ten provisional
boundaries per release. Seven new C functions enter each joint link,
including `NPCOpenDoor`, `PlayerClimbDownCAS` and `SaveGetHighestLevel`.
This uses the same published US source as Round67 and adds no unique
C or data credit.

Round69 adds the PAL video, HUD geometry and assertion variants of
31 shared routines, including `main`, `MainLoop`, `SysInit`,
`EGSDeviceSetVideoType`, the radar and meter HUD and the text clipping
helpers. The C uses the `SF_VERSION_PAL_*` switches through
`include/sf/regional_geometry.h` and `include/sf/regional_source_lines.h`;
US and Japanese builds keep their previous constants and reports.

| PAL release | New functions | New code bytes | Already credited |
| --- | ---: | ---: | --- |
| Italian | 31 | 23,720 | none |
| English | 30 | 23,644 | `TextSetWindowMini` |
| French | 30 | 23,572 | `StreamSynchronous` |
| German | 30 | 23,572 | `StreamSynchronous` |
| Spanish | 31 | 23,720 | none |

The proof manifests are
[Italian](../regional/proofs/SCES_019.13_MAIN/round69-000.json),
[English](../regional/proofs/SCES_019.10_MAIN/round69-000.json),
[French](../regional/proofs/SCES_019.11_MAIN/round69-000.json),
[German](../regional/proofs/SCES_019.12_MAIN/round69-000.json) and
[Spanish](../regional/proofs/SCES_019.14_MAIN/round69-000.json).
Each records two uncached focused builds with identical source, object
and linked files, the original body and compiler jump-table fingerprints,
every named relocation against its regional binding, and the entry
evidence: same-named callers or neighbours in US 1.0 and the release,
the startup call for `main`, an existing inventory entry, or a single
function pointer in both executables. `ParticleDisplayPolyFlat4` in
English, French, German and Spanish rests on that single pointer, and
`StringMissionFailedMsg` there on its existing inventory entry.

The pin is local commit `ff726d99`, not yet published. The same PAL C
serves all five releases, so these per-release gains must not be summed.
The rows are counted as regional C, not as US counterparts. The Italian
ledger is now written with one compact row per line to stay under the
unchanged 1 MiB source limit; its content is unchanged apart from the
new rows. Two new symbol views in the other four releases use the
reviewed Italian size instead of the US extent (`SfNpcSourceFile` is
8 bytes, ending before `SfDamageDamagedCallback`).

Full uncached ledger rebuilds and two identical report passes keep every
prior unit, overlay result and code denominator. The PAL links were
regenerated and repeated with identical evidence. Five of the routines
now link as whole C units in Italian, French, German and Spanish
(`InterfacePlaceRadarHeading`, the three `TextClipSegment*` helpers and
`TextSetWindowMini`) and four in English. Initialized data credit is
unchanged.

Rounds 70 to 72 carry routines already credited in Italy into the
other four PAL ledgers. Each Italian object is masked at its relocations
and searched for a unique window in the release, first at inventory
entries and then at any aligned start. Decoded operands must agree with
every existing binding, jump tables must equal the Italian tables
shifted by the code distance, and each row then passes two uncached
focused builds with its own PAL switch and the usual entry evidence.

| PAL release | Round70 | Round71 (jump tables) | Round72 (other starts) | Total |
| --- | ---: | ---: | ---: | ---: |
| English | 80 / 37,508 | 35 / 33,676 | 29 / 16,228 | 144 / 87,412 |
| French | 86 / 38,484 | 37 / 34,344 | 31 / 16,260 | 154 / 89,088 |
| German | 85 / 37,204 | 37 / 34,344 | 31 / 16,260 | 153 / 87,808 |
| Spanish | 86 / 38,484 | 38 / 35,504 | 30 / 15,652 | 154 / 89,640 |

Values are functions / code bytes per release; the C is shared, so the
releases must not be summed. Rejected rows stay uncredited: windows that
overlap credited code or contain an inventory boundary, release builds
that are not exact (for example `TextAddMarker`, `DoorLiftMoveUpdate`,
`iSaveCreateContinue`, `SaveRestoreContinue`, `SysInitSound`), three
routines with non-unique bodies and two without entry evidence. The
camera link check now accepts the rectangle view wherever a ledger binds
it one word after `gCamera`.

After these rounds Italy has no remaining C routine whose US body
differs only in relocations, apart from two 8-byte stubs with
non-unique bodies. Its 498 uncredited provisional entries (191,996
bytes) are 407 entries / 125,612 bytes in the PsyQ SDK range, which the
US credits as verified SDK objects but the regional ledgers cannot
record, and 91 entries / 66,384 bytes of game code. On the US side the
uncredited game routines are 64 hand-written assembly routines (34,000
bytes, 35 of them differing only in relocations) and 37 C routines
(31,732 bytes) whose Italian bodies differ in frame size, register use
or length, or whose message helpers were restructured for translation.

Round73 adds hand-written assembly rows to the five PAL ledgers. A row
is allowed only where the US build already classifies the routine as
hand-written assembly (`asm_source` in `config/ps1_matching.json`); the
same `src/asm` file is assembled unchanged at the regional address with
the regional bindings, twice without cache. Italian gains 48 routines /
16,984 bytes and English, French, German and Spanish 45 / 15,716 each.
`build.json` reports them as `main_assembly_functions` and
`main_assembly_bytes`; they are never counted as authored C. The joint
PAL links keep linking only the reviewed assembly providers, so the
whole C unit counts do not change. Fifteen US assembly routines have no
unique masked window in the PAL releases and stay uncredited.

Round74 credits PsyQ library routines in the five PAL releases. Each
release has `regional/sdk/<VERSION>.json` in the format of
`config/sdk_functions.json`. Every row is a published US SDK row (same
library, module, symbol, size and section partition) at its PAL
address. Locally, `report_regional.py --generate` links each row from
the pinned Runtime Library 4.3 objects with `tools/sdk_functions.py`
and compares it with the PAL executable. Calls and relocated operands
must reach the regional ledger's bindings, the manifest's six SDK data
operands and the verified addresses of uncredited library routines
(`call_bindings`). CI has no SDK files. It checks the manifest against
the US rows, the ledger and the inventory, then verifies the committed
report. `build.json` counts these rows in matched code and also
reports them as `main_sdk_functions` and `main_sdk_bytes`. They are
never authored C. `match_regional.py` does not build them.

All 551 US routines (125,732 bytes) link byte-for-byte in every PAL
release. The PAL link order differs from the US in two places. LIBAPI
`COUNTER` (five routines, 368 bytes) comes before `VSync`. Italian,
English and Spanish also link two 32-byte LIBGPU modules that the US
lacks (`GetClut` and `SetSprt`). Round 83 credits them, and it replaces the
credit table below: every US library row now counts in every PAL release.
The earlier `VSyncCallbacks` failure came from the search, not the
library. That 8-byte routine also fits a window 0x170 bytes away. With
one placement per module, LIBETC `INTR` links in full.

Credit is narrower than the verified set:

| PAL release | SDK routines credited | SDK bytes credited |
| --- | ---: | ---: |
| Italian, English, French, Spanish | 474 | 94,196 |
| German | 461 | 88,212 |

The other 77 routines (31,536 bytes) verify but stay uncredited.
Twenty-three contain a PAL inventory entry, mostly direct-call targets
inside the US row. Four overlap routines already credited as regional
C. Fifty belong to the same partitioned sections as those routines
(LIBETC `INTR`, `INTR_VB` and `VMODE`, LIBGPU `SYS`, LIBGS `GS_001`
and LIBCD `CDREAD`). These sections are linked whole. In German the
LIBCD `BIOS` section (13 routines, 5,984 bytes) also stays uncredited.
Its US placeholder name `sub_800EDBA4` already names another German
inventory entry. Each PAL inventory gains 187 entries at the starts of
the 551 verified routines. The 364 existing entries there are tagged as
well. 533 starts are library exports
(`psyq_4.3_library_object_boundary`). The other 18 split a section at a
published US inventory boundary
(`psyq_section_partition_at_published_US_boundary`). The provisional
function counts rise by 187. The joint PAL links are regenerated
with unchanged providers and totals. Their `SquareRoot0` check now
accepts an inventory boundary at `InvSquareRoot`; it still compares
both following library routines.

Round74 adds five PAL-selected C variants to all five PAL ledgers
(1,808 bytes per release). Each sits behind the `SF_VERSION_PAL_*`
switches; the US branch is unchanged.

* `UseMsgGetItemText` (108 bytes) returns translated plural names
  (`SfUseMsgGrenadesPlural`, `SfUseMsgGasGrenadesPlural`) instead of
  adding a suffix with `sprintf`.
* `LevelMissionFailed` (464) and `LevelObjectiveComplete` (344) pass
  `&message` to the PAL `StringObjectiveMsg`, which returns a pointer.
* `PickupObjectIsNotMaxed` (332) passes pointers in the same way to
  `StringMaxedAmmoMsg` and `StringUndamagedFlakJacket`.
* `InterfaceCountdownDisplay` (560) copies `gCountdownFmt` with
  `strcpy` and computes 50 Hz ticks (`% 20 / 2`).

Each routine was compiled twice without cache at its PAL address.
Both builds gave identical `.c/.i/.s/.o/.elf` files, and the linked
body equals the original. Each named relocation resolves to a
recorded binding. New bindings: the two plural-name words,
`mNextTickAllowMsgMissionFailed`, `SfCountdownBlink`,
`SfCountdownColorA`, `StringObjectiveMsg`, `StringMaxedAmmoMsg` and
`StringUndamagedFlakJacket`. Proofs are in
`regional/proofs/<VERSION>/round74-000.json`. The US source digest
was refreshed; the US reports and totals are unchanged.

Round75 adds three more routines with the same checks (proofs in
`round75-000.json`):

* `EGSDisplaySetAlternateViewpoint` (576 bytes, all five PAL releases)
  clears the coordinate flag again before each matrix copy.
* `SysInitMenuSoundBank`: Italian, French, German and Spanish (476
  bytes) copy a 21-byte in-game XA header name. English (468) uses the
  unchanged US source.
* `SfTextStringRectOf` (408 bytes; Italian, French, German, Spanish)
  always uses 8-pixel lines. English already credits the US form.

Gains: Italian, French, German and Spanish +3 routines / +1,460
bytes; English +2 / +1,044. `SysInitMenuSoundBank` had no inventory
entry in four releases, so each gains one provisional entry. The
English joint link reports 4 more startup-cleared storage bytes; linked
units and data are unchanged. Drafts that did not match after a few
attempts (`PickupObjectTake`, `iTextGetWindowOffsets`,
`SaveMemoryCardLoaded`) stay uncredited with their first remaining
difference recorded locally.

Round76 adds four more, with the same checks (`round76-000.json`):

* `TextGetGlyphIndex` (536 bytes; Italian, French, German, Spanish)
  uses one Latin-1 switch for every size. It covers accented letters
  (`SfTextGlyphsAccented`) and extra punctuation. Its 880-byte jump
  table is a recorded compiler-data slot.
* `TextAnimateWindowStrings` (956; same four releases) always uses
  8-pixel lines. Its FORCED `register_hint` keeps `node` in `s3`, as
  in these releases.
* `SaveMemoryCardLoaded` (560, all five) reads PAL save bits, which add
  a vibration bit after the stereo bit, and calls
  `EGSDeviceControllerVibrate`.
* `SaveBuildMemoryCardBlock` (744, Italian only) writes that bit. The
  other releases' copies have no entry evidence and stay uncredited.

English keeps the US form of `TextGetGlyphIndex` and
`TextAnimateWindowStrings` (still uncredited there). The PAL
`SfTextPunctGlyphs` view is 72 bytes, ending before
`SfTextCameraView`. A previously drafted routine, `SaveMemoryCardLoaded`,
matched after its stereo, flag and level reads were taken from the
block's own copy of the bits.

Round77 adds `EGSDisplayDraw` (1,188 bytes, all five PAL releases). PAL
no longer adjusts the camera region for interlace. It draws into a copy
of the region whose y is offset by 256 when `GsGetActiveBuff` is set.
It clears 256 lines at y 0 or 256, and folds box regions at 256. The
overlay entry it calls is bound as the global `SfOvlEntry_8013E578`,
as in the US build. No overlay credit follows.

Round78 adds three routines in all five PAL releases (`round78-000.json`):

* `JoystickUpdateMovement` (1,936 bytes). The first-person check
  becomes `!fps ? behind : lookLock == 0 ? |z| <= 0xA49 : behind &&
  stick word 8 < 0`.
* `JoystickUpdateFacing` (2,100 bytes). With side mode set, forward
  facing now also requires a centred move stick. FORCED
  `register_hint`s keep `joy` in `s4` and `move` in `s2`. In Italian,
  French, German and Spanish the provisional entry `sub_800393E0` lies
  inside the closed routine. Its only "direct JAL" producer is a data
  word at offset 110,804 of the hash-authenticated embedded
  `PCHAN.HOG`. The entry moves to `rejected_provisional_entries` with
  that evidence, so those four inventories have one fewer provisional
  entry.
* `InterfaceModeScopeAnimate` (3,600 bytes) adds no scope help lines.

Round80 credits US hand-written assembly routines in all five PAL releases
(`round80-000.json`). They are counted as assembly, separately from C and
SDK. English, French, German and Spanish gain nineteen routines (18,284
bytes): `EGSRotMatYXZ`, `EGSDeviceProtectedCall`, `EGSDeviceProtectReturn`,
`EGSEmergencyBreak`, `EGSDisplaySortHMD`, `EGSDisplaySortGMD`,
`EGSDisplaySortSmallHMD`, `EGSDisplayLOSSectorPolys`,
`EGSDisplayFindAnimBoneVertexNearAndFacing`,
`EGSDisplayFindHMDBoneNormalFacing`, `LOSSetupGTE`, `GTEMath_VectorNormal`,
`EGSDisplayTMDSetupGTE`, `EGSDisplayTMDOnScreen`, `EGSDisplayEMDOnScreen`,
`iegsDisplay_800D39D8`, `iegsDisplay_800D40A4`, `iegsDisplay_800D59CC` and
`iegsDisplay_800D5B50`. Italian gains sixteen (17,016 bytes); it already
credited `iegsDisplay_800D39D8`, `EGSDisplayTMDSetupGTE` and
`EGSDisplayTMDOnScreen`.

The US sources are unchanged apart from one German `.ifdef` in
`egs_display_sort_hmd.s`: German masks with `0xFF00FF00` instead of
`0xFF0000FF`. A regional build assembles each routine with the data
operands already reviewed for the native link (`symbolic_source` in
`tools/native_link.py`). An operand the native link names by its US address
(`D_XXXXXXXX`) is renamed to the reviewed US data view that holds that
address, so each release binds its own address. Every word outside a
relocation must already equal the original.

Some bodies occur more than once in each executable: `GTEMath_VectorNormal`
matches `LOSVectorNormal`, `LOSSetupGTE` matches `iegsDisplay_800D39D8`,
`EGSDisplayTMDSetupGTE` matches `EGSDisplaySetupGTE`, and the 120-byte
on-screen tests (`EGSDisplayTMDOnScreen`, `EGSDisplayEMDOnScreen`) match
`LOSOnScreen` and `EGSDisplayOnScreen`. Each repeated copy is chosen by a
same-named neighbour in both originals or by a caller paired with the US
caller. The proof lists every identical copy.
Round81 adds the PAL `ServiceCallbacks` hang screen in Italian (1,004
bytes), English (1,012) and Spanish (1,004) (`round81-000.json`). When
the sort tick has not followed the counter tick for 1,201 ticks (English:
32,768), the screen is cleared. On the next tick the interrupted thread's
pc, ra and sp are printed with `EmergencyPrintNum`. Pad button 11 then
restarts `MainLoop` with a fresh stack and system state 2; button 8
resumes the thread through `EGSEmergencyBreak`, with the old ra saved in
`gEmergencyRA`. French and German keep the US routine, which they already
credit. `SetSprt` and `GetClut` were bound by name only in this round;
round 83 credits them.
The MOVIE dependency increment records the existing published
`EGSDeviceGraphicsGetColorMode`20 C in round17 for all six releases:
**120 additional regional verification bytes, zero unique C**. Each original
entry is reached by the actual caller-bound `MovieOpen` transfer, with the
complete native caller C retained as context, not separate credit. The
original closed 20-byte root, following inventory boundary, decoded minimum
RAM word and five original store/neighbor-preservation cases per release are
independently checked. The unchanged native C uses the original period
compiler and full linked artifacts; normal fresh regional compiler/report
gates still apply. No SDK, caller, Data/padding or allocation credit is added.
At this stage `MovieOpen`596 native/guest candidates and their indexed callback
contexts had no report credit. The later scoped MovieOpen increment is below.
New source-only regional results remain unpublished until the sole
integrator incorporates them and refreshes the final reports.
Round18 builds from published `b687f075c98d07e3175fb55f7c2d08cc2cf9dda4`
and its canonical version-selected assertion header. It adds only
`SysStatePush`116 in Japan and all five PAL releases: **696 regional
verification bytes, zero unique C**. Each original entry has its complete
`SysSaveScreen` caller, closed return graph and exclusive next inventory entry;
the complete canonical C passes without private line substitutions. The
original assertion passes 1527 regionally and 1530 in US. State-apply and debug
providers remain opaque, and modeled state establishes no allocation limits.
`SysStatePop`96 and `EGSDeviceControllerRead`96 compile exactly from the same
canonical source in all six releases, but remain uncredited: their next
original entries are missing from the provisional inventories. The unchanged
report span guard rejects their 148/192-byte provisional spans rather than
silently treating them as 96-byte functions. Missing boundary entries require
independent original evidence; matching code alone does not supply it.

The sector follow-up adds `MovieSetStreamBufferNumSectors`16 in all six
releases: **96 additional regional verification bytes, zero unique C**.
`python regional/overlays/prove_movie_sector.py verify-originals` reproduces
the full authenticated MOVIE route, actual complete `SysPlayMovie` caller,
preceding36-byte root, exclusive return/delay slot, decoded minimum RAM word
and four original store/return/neighbor cases per release. Both complete
canonical native/guest C variants use the published header and ordinary
regional defines, without private address substitutions.
The actual per-build generator reports INIT444 plus MOVIE52: **496 supported
overlay CodeB and five C functions per release**. Other MOVIE roots, SDK
algorithms, Data, allocation capacity and the unmapped image remainder receive
no new credit. The shared US acceptance scope and all previous core/overlay
matches are retained. New report credit remains local until the sole
integrator publishes the source-only leaf and refreshed reports.

The MovieOpen follow-up uses published US commit
`92a4b4939ba736988114693bd085208b28a06a00`. The reproducible
`regional/overlays/prove_movie_open.py` generator verifies Italian first, then
Spanish, French, German and English, and checks Japan separately. Each complete
original596-byte root has the authenticated existing MOVIE loader route and
`SysPlayMovie` caller, preceding sector16 return/delay slot, closed original
control graph, and individually decoded global/callee operands. The following
152-byte source-named MovieRewind window is context only: its original regional
identity/extent and implementation receive no credit.

Ten original MovieOpen cases per release check file-open and coordinate order,
stream mode/end, close/error behavior and minimum-view neighboring memory.
The already-certified original color20 implementation executes in these cases.
Other game/file/assertion providers remain explicit opaque ABI seams. Six
original SDK windows per release retain their full operand/control context,
including unassigned interior or trailing bytes; their checked reachable
closures are not complete SDK function extents or implementation credit.
Twenty minimum RAM views establish no original declarations, initialized Data,
allocation capacity or whole-bank partition.

Both complete unchanged native and guest C variants compile with the existing
period profile, without cache or private substitutions. Entire earliest,
canonical-first, public-first and final ELF files remain preserved; first/final
differences are limited to compiler input-path metadata. Four same-path fresh
report rebuilds have identical complete overlay ELFs. All seven actual reports
are generated and verified twice, retaining every published core/overlay unit.
Unchanged regional core inputs and entire artifacts are qualified by the prior
two fresh core passes; this overlay-only increment does not claim a new full
core build. The intervening US-only flat-light data/comment change is preserved.

Six MovieOpen counterparts add **3,576 regional verification bytes, zero unique
C**. The supported report scope is now **INIT444 plus MOVIE648: 1,092 known
CodeB and six C functions per release**, all matched. Alias scope, core
denominators, US source and acceptance remain unchanged. SDK algorithms,
following context, Data/padding and all unmapped file bytes stay uncredited.
These results are a local source-only handoff until the sole integrator publishes
them; no regional gain is claimed published merely because it was verified here.

Reproduce the current originals and complete C candidates with
`python regional/overlays/prove_movie_open.py generate --us-pin 92a4b4939ba736988114693bd085208b28a06a00`;
recheck originals with
`python regional/overlays/prove_movie_open.py verify-originals`.
Then use the normal regional report generator/verifier to freshly rebuild the
supported overlay scope. Missing original contexts, bindings or complete C
artifacts fail rather than reducing the scope or inventing credit.
Large generated reports use compact JSON without dropping units or measures;
the same source-only file limit still applies.

Round19 transfers the published92a4b493 `ParticleRangeMask`56 body to each
Japanese/PAL core: **336 regional verification bytes, zero unique C**. Every
original root is individually unique within its authenticated core, sits in an
existing exact56-byte native inventory span, and is bounded by the already-exact
`ParticleBuildGlass` and `ParticleGlassPaneWall` bodies. Two complete exact C
callers per release supply six genuine JALs and corresponding named object
relocations. Ten original interpreter cases per release check zero, positive,
negative and INT_MIN behavior, execute the existing GTE leading-zero transfer
where reached, and leave modeled memory unchanged.

This is the same **declared-forced C, not clean C** as US: register hint, empty
asm barrier, spelled nontrapping arithmetic and the already-approved16-byte
GTE source fragment remain explicitly recorded. No source, assembly instruction
or assembly approval is added. The six complete first/second regional links
are bit-identical; full current per-version compiler/report gates remain the
publication authority. Native span names are promoted without splitting or
changing any old matched span, global or callee address. The supported
MovieOpen/INIT scopes, old core matches, alias and US acceptance stay unchanged.
No new Data, provider, allocation or whole-bank credit is inferred.
Source-only batches go to the sole SF1 publisher for report freeze and main
publication. Local verification is not GitHub synchronization, and regional
backlog does not block US acceptance.

The math-value follow-up consumes published US commit
`4ed52200a344881e39772884cdb5360f4530dec7` and only its five48B FIX/INT
square-root and arctangent/sine/cosine callers. Six independently unique240B
families, genuine provider transfers, indexed signed-LH references and30
complete ordinary-CDK C comparisons precede the combined reporting gate.
Four genuinely missing starts are added per inventory without modifying any
old record or denominator. The30 counterparts add1,440 regional verification
bytes and zero unique reconstructed C; provider bodies and original numeric
algorithms remain unverified. The15,360 original/effect-model cases are not
direct host-C evidence. Full new proof is inline in
`config/regional_math_value_followup.json`, within the unchanged1MiB per-file
cap; the historical ledger and unrelated pending/held work remain untouched.

The incremental registration review consumes US commit`38635ff` and its204
certified routines. It adds one12B infrared-model setter per distinct region
using an independently unique complete260B RegModel/RegSniffer/AnimateHMD
neighborhood, decoded complete stores and actual tracked-source C. Neither
neighbor received C credit in that review; no genuine caller or regional MAP is asserted.
The existing ordinary-RAM owner and minimum4B global views are retained.
All old bindings remain unchanged; six regional proofs add72 verification
bytes and zero unique reconstructed bytes.

The next review consumes published US commit `1c2717d` and only its new
`EGSDisplayRegisterSnifferAnim` 12-byte setter. The second complete entry in
each independently unique 260-byte neighborhood has its own decoded startup-GP
destination and fresh exact linked C. Regional original/effect-model checks
cover 256 full-word cases per region. These six proofs add 72 verification
bytes and zero unique reconstructed bytes; existing proofs and exclusions
remain unchanged. The neighboring AnimateHMD routine remains uncredited.

The SDK review consumes published US commit `f73e24b` and only its new
`GsInitCoordinate2` 112-byte routine. Each complete regional entry, full caller
counterpart and matrix binding is independently reviewed before fresh exact
linked-C comparison. Regional original/effect-model checks cover 512 cases per
region, including parent 0/1, full-word low/high addresses, overlapping matrix
copies in three/three/two-word stages and parent/output aliases. The six proofs
add 672 verification bytes and zero unique reconstructed bytes. Minimum 32-byte
matrix and 80-byte coordinate views do not recover original declarations,
allocation extents or physical source paths. Native void and the preserved
guest compatibility result are not original V0 return-ABI evidence.

The clock review consumes published US commit `fc049c8` and only its new
`EGSDeviceCounterInitSystemClock` 52-byte routine. All six complete entries,
independent 4/4/1-byte RAM views and address-only dependencies precede fresh
exact linked-C comparison. Complete initialization-caller variants are
accounted separately, not called normalized-equal or C-matched. The English,
Italian and Spanish callback contexts differ; their decoded opaque addresses
do not establish complete callback equivalence. No registration or callback
body receives C credit or a formal callback interface. Regional
original/effect-order checks cover 512 cases each, including arbitrary
registration mutations and incidental return words. Six proofs add 312
verification bytes and zero unique reconstructed bytes. Adjacency establishes
no shared allocation, 64-bit state, clock units or original declarations.

The point-source review consumes published US commit `dfe9c8a` and only its
new On92/Off76 controls. Each complete 168-byte pair is independently unique;
Off alone still has two normalized candidates per region and is not selected
by its isolated shape. A complete unique 232-byte caller independently
corroborates both entries. The head address and genuine regional ListAdd/Remove
targets are decoded before fresh exact whole-C comparisons. Regional
originals with their genuine list callees pass 512 ordered-effect/model cases
per routine, including failed Add returning caller success, fullword low/high
slots, state/node/head aliases and count wraps. Twelve proofs add 1,008 regional
verification bytes and zero unique reconstructed bytes. The minimum four-byte
head and eight-byte node/frame views establish no complete original
declaration, allocation/capacity, physical source placement or portable
host/guest/physical alias contract; no new caller or list-callee C is claimed.

The tangent review consumes published US commit `65db222` and only its
`EGSMath_ValueTan` 100-byte caller. Complete unique entries, complete168B
projection-caller counterparts and all three genuine regional sine/cosine/engine
bindings precede fresh exact linked C. Indexed signed-LH table-address roles
are independently decoded; the generic matcher is unchanged. Mapped dependency
contexts remain reference-only, including the engine's184B context rather than
a claimed184B logical function. The six proofs add600 regional verification
bytes and zero unique reconstructed bytes. The3,072 original/ordered-effect
model cases are not additional direct host-C comparisons or callee credit.
All historical209-census aggregate fields, root reviewed pin, exclusions,
identity alias and prior proofs remain unchanged historical snapshots; the
new subset review is not a full212-routine census. The two newer US20/48B SDK
wrappers remain outside this regional review.

The following bounded review uses published US commit `396f375` and only the
existing `EGSDeviceGraphicsGetDrawingEnvironment`20B and `EGSDeviceCdInit`48B
wrappers. All seven actual inputs, core fingerprints and real startup GP
values precede independent complete-entry/pair/boundary identity checks.
The SDK label's minimum8B role is corroborated by the complete mapped128B
owner context, including two individually decoded indexed signed-LH table
addresses; genuine mapped CdInit336B/CdControl316B contexts are reference-only.
There is no new SDK data read/type/allocation declaration or callee C credit.
Six thousand one hundred forty-four regional original/ordered-effect cases
cover mandatory output aliases and ordered SDK requests with arbitrary
dependency returns and mutations. These are models, not extra direct host-C
comparisons, and rerunning them does not multiply their count.

Each inventory adds only the actual drawing-wrapper start and an explicitly
unidentified post-CD boundary. The latter is not a proven following function.
Every old record and all1,048 old configured spans stay unchanged; the former
80B CD interval becomes the closed48B wrapper plus32B unmatched code.
Main's twelve fresh ordinary-profile whole-C links independently match before
integration; the final frozen all-version reports remain the matching authority.
The new12 regional targets add408 verification bytes and zero unique C:
JP178/17,500B, E/I/S176/17,408B and F/G177/17,428B. US totals and code-byte
denominators remain unchanged. The original zero-credit blocked receipts,
their old source digest and proposal fields remain historical snapshots;
the separate nested main-integrator verification records the current review.
Pruning exactly the twelve added receipts and their one subset review restores
the entire previous decoded evidence ledger. Nothing replaces or splits its
complete inline proofs, root census/pin, alias or earlier reviews.

The overlay file inventory is in `config/regional_overlay_inventory.json`.
All 18 overlays are identical across the three supplied US input sets. Japan
and every PAL release differ from US in all 18 overlay files; each Japanese/PAL
pair also differs in all 18. The supplied prototype has 15 overlays, all differing
from US, and lacks `CATACOMB.OVL`, `MUSEUM2.OVL` and `SUBWAY3.OVL` in its inventory.
Whole-file hashes include data and padding; they do not measure code changes,
source similarity or decompilation progress. Only the bounded regional entries
listed below are qualified; published US overlay matching is tracked separately.

`regional/overlays/tracking.json` expands that existing inventory into a
per-region, per-bank comparison against US 1.0. It records file aliases, changed
files and size deltas separately. Authenticated raw same-offset equal/different
byte counts, unequal-length tails and observed trailing-zero lengths remain
file observations, not semantic or padding classifications.

The bounded first native scope is the already-published INIT
`InitClearRecords` body: 68 bytes independently authenticated in each of the
six regions. `regional/overlays/evidence.json` records each original EXE/core/GP,
its unique INIT filename-to-load setup, the complete 360-byte native loader
reference, actual destination, closed preceding return, unique whole body and
genuine following caller. Only real RAM address pairs and direct MAIN transfer
fields relocate in the loader reference; branches, scalar constants and other
instructions must remain unchanged. Two original-loader executions per region
check the unbuffered destination using opaque file-call hooks. Seven original
record-memory cases per region retain padding and the unmodified word at +20.
These reference/model checks are not additional C or callee-implementation credit.

Both tracked native and guest C bodies are freshly compiled with the existing
pinned PSX profile, cache disabled, and linked at each independently established
regional entry. Each complete 68-byte result must equal its original. These six
counterparts verify 408 regional bytes of one existing C body, **zero new unique
C**. The canonical `report_regional.py` generator now emits a genuine objdiff
unit for that supported subset: each region gains a 68-byte overlay Code
denominator and 68 matched bytes, independently of unchanged core measures.
The `overlays` and `overlay_init` category names explicitly label known code
only, with the remaining file bytes unmapped. No empty categories are invented
for the other 17 banks or unknown Data/Padding.
All other Japanese/PAL file bytes remain
explicitly unmapped; data/padding differences are `null` (unknown, not zero).
The subsequent catch-up consumes published US commit
`d479fdd27824f0bda5fdea85497fcdb5817bfdae` and independently qualifies
`ObjectMakeMinimumBox` and `ObjectMakeMaximumBox`, 188 bytes each, in Japan and
all five PAL releases. Every complete original root is unique and has the same
closed preceding-return boundary as US. Three complete independently unique
published-C callers identify each minimum-box entry; two identify each
maximum-box entry. Their actual native JALs target the selected entries, with
all scalar constants, registers, branches and internal control-flow edges
preserved. The existing authenticated INIT loader/destination and startup GP
are reused; no address shift is inferred.

All twelve complete unchanged native and guest C bodies independently compile
exactly with the declared period profile and no cache. Versioned evidence
preserves the original six 68-byte proofs and records the twelve additions
separately. The canonical regional generator and verifier now support three
genuine INIT units totaling **444 known Code bytes per release**, all matched:
**2,256 additional regional verification bytes**, **zero unique C**. Core
denominators, matches, US source and US retail acceptance remain unchanged.
The report categories continue to label a closed native subset, not the whole
INIT bank. Caller contexts are not additional code credit. Data/padding and
all remaining file bytes stay unknown/unmapped. These are locally verified
source-only handoff results until the sole integrator actually publishes them.
No whole INIT partition or complete overlay code census is inferred.

The MOVIE increment independently qualifies the already-published
`MovieSetDoubleDecodeBuffers`36 body in all six releases. Each original
`SysPlayMovie`644 caller and `SysLoadTextureCacheOverlay`132 cache-miss route
is already complete exact core C. Executing the original cache/file loader
with opaque provider hooks establishes the actual native filename and
destination; genuine caller JALs, the closed preceding return and following
sector16 entry bound the 36-byte root. Its sole decoded RAM word uses the
unchanged published native/guest C, independently compiled without cache.
Five original word-store/neighbor-preservation cases per release also pass.

At the first MOVIE increment the report had four overlay units: **INIT444 plus MOVIE36,
480 known Code bytes per release**, all matched. MOVIE adds **216 regional
verification bytes and zero unique C**. Its real relocated word operand is
tracked as aligned differing code bytes, not falsely called raw-identical
code or a changed algorithm. No word declaration, Data/padding, physical
allocation or whole-bank scope is inferred. The following
`MovieSetStreamBufferNumSectors`16 address variants are now selected by
`SF_VERSION_*` in `include/sf/overlay_movie.h` (14c683ef); the subsequent sector
proof and MovieOpen increment are recorded above. Publication remains the
sole integrator's responsibility; these results do not change US acceptance.

Reproduce the MOVIE originals and first complete native/guest artifacts with
`python regional/overlays/prove_movie.py generate --us-pin 14c683efe62dd4e04382224558867975536362a4`;
recheck original contexts with
`python regional/overlays/prove_movie.py verify-originals`. Use the canonical
regional report verifier for subsequent fresh complete C rebuilds.
The three supplied US file sets form
18 alias groups, not three independent reconstructions. Prototype file metadata
remains in the original inventory.

```sh
python regional/overlays/track.py --verify
python regional/overlays/track.py --verify --authenticate ntsc-j=analysis/ntsc-j/extracted
python regional/overlays/prove_init.py verify-originals
```

To independently reproduce the box proof and both complete C variants from
the authenticated originals, use
`python regional/overlays/prove_init.py catchup-boxes --us-pin d479fdd27824f0bda5fdea85497fcdb5817bfdae`.
This preserves the original six first-C receipts; use the canonical report
verifier for subsequent fresh rebuilds. Legacy export refuses to discard the
additional versioned evidence.

The first command needs no game inputs and rechecks file classes, pairwise
counts and the committed tracking snapshot. The optional second command
authenticates every original overlay in that input set; missing or changed
files fail rather than becoming an empty successful comparison. Use
`--generate` to refresh metadata after a reviewed inventory/registry change.
Neither command transfers US code ranges, load addresses, data/BSS labels,
bindings or compiler credit to another release. Distinct regional native scopes
need independent loader and disjoint range evidence before any source matching.
The third command reauthenticates all originals and reruns the bounded native
proof without compiling. `prove_init.py compile` repeats both complete C builds
per region with the existing Linux toolchain; `export` checks that the original
proof is unchanged before writing the source-only evidence snapshot. All inputs,
ELFs, raw instructions and intermediate receipts stay under ignored local paths.
The tracker and proofs live outside the US digest. Regional provenance includes
these overlay records and their reporting code; US retail acceptance and totals
are unchanged. Existing first-C receipts retain their original proposal/zero-
report-credit status as history; current report summaries distinguish actual
supported scope and explicit unmapped file bytes.

The existing regional CI publication step runs
`python regional/tools/report_regional.py --verify` after the core rebuild.
That verifier freshly compiles both complete native and guest overlay bodies,
checks the actual ELF artifacts, and includes only the verified entries in
`functional.json`. Missing/changed compiler artifacts, scope, source or report
credit fail instead of silently publishing a core-only or successful empty
overlay result. No regional overlay job becomes a US retail gate.

The next MOVIE increment reuses the same published US92 C for `MovieClose`92.
`regional/overlays/prove_movie_close.py generate` authenticates each full
executable, core, startup GP and original bank independently. Each actual entry
comes from the already-proven MovieOpen caller's three original JALs and named
C object relocations. The unique complete92-byte root has a closed return and
delay slot, individually decoded file/open views and five provider bindings.
`verify-originals` repeats those original checks without compiling.

Six original cases per release cover closed, ordinary/noncanonical open flags,
file-word preservation, exact provider order/arguments and ignored opaque
provider return values. MoviePause108, StUnSetRing128 and the already-pinned
DCT SDK windows are original context only. EGSFileClose retains its existing
MAIN binding; all five providers remain opaque ABI seams in these cases.
The preceding76 and following128 windows receive no regional function-identity,
extent or implementation credit. Minimum RAM views do not establish Data,
allocation capacity or whole-overlay linkage.

Six complete native/guest Close counterparts add **552 regional verification
bytes, zero unique C**. Supported overlays become **INIT444 plus MOVIE740:
1,184 CodeB/seven functions per release**. Core matches/denominators, every
earlier overlay unit, REV1 alias and US acceptance remain unchanged. The
source-only increment and its regenerated reports await the sole publisher;
local verification is not remote integration.

The subsequent `MoviePause`108 increment is reproduced by
`regional/overlays/prove_movie_pause.py generate` and `verify-originals`.
Each full original image/core/GP/bank is independently authenticated. The
complete unique108-byte entry comes from the already-proven MovieClose92
original JAL and named C object relocation, not from adjacency or an address
shift. Three individually decoded minimum RAM views agree with MovieOpen.
The preceding128 and following76 original contexts receive no regional
function-identity, extent or implementation credit; the following window ends
at the independently qualified MovieClose entry.

Seven original cases per release cover closed/open and noncanonical paused
flags, stream-end words, provider order/arguments, ignored provider results and
preserved neighboring minimum-view bytes. Both providers remain opaque ABI
seams in these cases. StSetMask's original32-byte SDK window has28 reachable
bytes and4 unassigned context bytes: neither is new SDK code or function-extent
credit. EGSFileStreamPause retains only its independently matched MAIN binding.

Six complete native/guest Pause counterparts add **648 regional verification
bytes, zero unique C**. Supported overlays become **INIT444 plus MOVIE848:
1,292 CodeB/eight functions per release**. All earlier core/overlay units,
core denominators, REV1 and US behavior remain unchanged. No initialized Data,
allocation capacity or fully linked overlay/native image is claimed. Final
report provenance is regenerated on the local source-only tree; only the
sole publisher's actual canonical integration makes it published.

`regional/overlays/prove_movie_out.py generate` and `verify-originals` add the
registered `MovieOutCallback`284 counterpart. Each independently hashed original
image/core/GP/bank supplies a unique closed284 root. The exact596-byte MovieOpen
C caller supplies named callback HI16/LO16 relocations at508/512 and the actual
DecDCToutCallback JAL at516. All eight minimum typed RAM views, their subfields
and four callees are independently decoded; overlapping MovieOpen views agree.

The original ResetCallback initializer executes its real DMA initializer and
eight-slot clear loop, then stores the returned real setter into the initially
null dispatch-table slot. Real DecDCToutCallback/DMACallback/setter execution
covers registration, same-pointer no-write, replacement, unregister and
reregistration. Other SDK calls are explicit opaque ABI seams. Register checks
record original word-write operands only: **no interrupt delivery, hardware
behavior or W1C emulation is claimed**. The separately executed callback's eleven
cases cover mode/flag combinations, signed threshold equality and overflow,
both valid buffer indices, halfword wrapping, provider mutations, ordered
visible effects and preserved neighboring bytes. Incidental V0 values do not
become a void callback return contract.

This remains **declared-forced C**, retaining US `asm_barrier` and `shaping_local`;
it is not new clean C. Eight SDK windows and both adjacent game contexts receive
no new identity, extent or implementation credit. Six complete native/guest
counterparts add **1,704 regional verification bytes, zero unique C/Data**.
Supported overlays become **INIT444 plus MOVIE1,132: 1,576 CodeB/nine functions
per release**. All earlier core/overlay units and core denominators remain
unchanged; REV1 gains no overlay scope. Publication still requires sole-integrator
integration and current seven-report provenance.

## Japan rounds 24-25 (2026-12-20)

Japan had no SDK, assembly or bulk US rows before these rounds. They use
the PAL methods unchanged; every figure is for `SLPS_022.16_MAIN` alone
and is shared with other versions, so it must not be summed with them.

| Japan | Functions | Code bytes | Share of 818,168 |
| --- | ---: | ---: | ---: |
| Before | 1,424 / 2,081 | 480,172 | 58.69% |
| Round24 SDK rows | +473 | +94,180 | |
| Round24 hand-written assembly | +44 | +15,596 | |
| Round25 shared C | +210 | +110,468 | |
| After | 2,151 / 2,377 | 700,416 | 85.61% |

**SDK** (`regional/sdk/SLPS_022.16_MAIN.json`). An independent placement
links 550 of the 551 US library routines byte-for-byte. LIBAPI `format`
(the B(0x41) thunk) is not in the Japanese executable: `close` is followed
directly by `nextfile`, and the 16-byte body occurs nowhere in the text.
LIBAPI `_bu_init` (A(0x70)) is linked earlier than in the US, at
`0x801027B4` before the PAD module; a masked search had first placed it on
the A(0x1A) `strncpy` thunk at `0x80102F34`, which is not a US row and stays
uncredited. Credit omits the same 77 verified routines as the PAL
manifests (inventory entry inside, overlap with regional C, or a shared
partitioned section), leaving 473 routines / 94,180 bytes. The inventory
gains 186 routine starts (364 existing entries tagged).

**Assembly** (`round24-000.json`). As in Round73, a row may name a US
`src/asm` file only where the US build already classifies the routine as
hand-written assembly; it is assembled unchanged at the Japanese address,
twice without cache. Fifteen US assembly routines have no unique masked
window in Japan and five have identical bodies at several places
(`EGSDisplayOnScreen`, `EGSDisplayTMDOnScreen`, `EGSDisplayEMDOnScreen`,
`EGSDisplayTMDSetupGTE`, `iegsDisplay_800D39D8`); they stay uncredited.

**Shared C** (`round25-000..002.json`). Every remaining US C routine was
searched with its US object, masked at relocations, among the Japanese
inventory entries and then anywhere in the text. Unique windows were
compiled twice without cache with `SF_VERSION_NTSC_J` at the Japanese
address and kept only when the whole linked body, compiler data and
named relocations match and the routine has entry evidence. No source
changed. Two new global views follow the Japanese layout, as in the PAL
ledgers: `SfNpcSourceFile` (8 bytes) and `D_80116314` (4 bytes). Rejected:
five windows overlapping credited code or an inventory boundary, one
inexact build (`PlayXADirectByIDwCB`), four without entry evidence and
three non-unique bodies.

State, remaining classification and next steps:
[Japan handoff](JAPAN_HANDOFF_2026-12-22.md) (earlier:
[2026-12-21](JAPAN_HANDOFF_2026-12-21.md),
[2026-12-20](JAPAN_HANDOFF_2026-12-20.md)).

## Japan round 26 (2026-12-21)

| Japan | Functions | Code bytes | Share of 818,168 |
| --- | ---: | ---: | ---: |
| Before | 2,151 / 2,377 | 700,416 | 85.61% |
| Round26 shared C | +9 | +2,240 | |
| After | 2,160 / 2,379 | 702,656 | 85.88% |

**Shared C** (`round26-000.json`). Nine published US C routines whose
unchanged source compiles exactly under `SF_VERSION_NTSC_J` at the paired
Japanese address: `SysStatePop`, `GameFuzzyXZDistancePoint2Point`,
`sub_8001747C`, `SoundRegisterVABCompleteCallback`, `SetXACallbackFunction`,
`PlayXADirectByIDwCB`, `EGSDisplayFlashlightOffInterrupt`,
`EGSDeviceControllerRead` and `sub_800D3100` (which keeps its US forcing
labels and `srav_sites`, shifted to the Japanese address). Each was built
twice without cache; each has paired neighbours and an earlier inventory
entry. No source changed. Two new inventory starts raise the provisional
count from 2,377 to 2,379. Left out: five tiny bodies that occur at more
than one place, and `sub_800CDE88`, which does not build exactly.

## Japan round 27 (2026-12-21)

| Japan | Functions | Code bytes | Share of 818,168 |
| --- | ---: | ---: | ---: |
| Before | 2,160 / 2,379 | 702,656 | 85.88% |
| Round27 C shared with PAL | +16 | +15,372 | |
| After | 2,176 / 2,381 | 718,028 | 87.76% |

**C shared with PAL** (`round27-000.json`). Sixteen routines that differ
from US 1.0 compile exactly for Japan once the Japanese build takes an
existing PAL branch. The source change only adds `defined(SF_VERSION_NTSC_J)`
to existing guards; US and PAL preprocessing is unchanged, and the US
build, both US reports and all five PAL rebuilds are byte-identical.

* PAL guards (`SF_VERSION_NTSC_J` joins the five PAL switches):
  `LevelMissionFailed`, `LevelObjectiveComplete` (objective text by
  pointer), `JoystickUpdateMovement`, `JoystickUpdateFacing`,
  `InterfaceCountdownDisplay` (50 Hz ticks and the countdown format
  string), `InterfaceModeScopeAnimate` (no scope help lines),
  `StringMissionFailedMsg`, `StringContactMeiXingMsg` and
  `EGSDisplaySetAlternateViewpoint`.
* Assertion lines in `include/sf/regional_source_lines.h`: Japan passes the
  PAL lines in `SfSysStateApply` and `NPCObjDispatch`, and the Italian
  lines in `TextAddMarker`, `DoorLiftMoveUpdate`, `iSaveCreateContinue`,
  `EGSDisplayPacketAreaMalloc` and `EGSDisplayHMDCache`. The Italian-only
  `SaveRestoreContinue` and system-tick lines stay Italian-only.

Row settings follow the PAL ledger rows: `NPCObjDispatch` keeps the
`scratch_call_asm` label and its 164-byte jump table with the four
unowned alignment bytes; `SfSysStateApply` keeps its 44-byte table with
four unowned bytes. `JoystickUpdateFacing` keeps the US labels
(`register_hint`, `shaping_local`) because its PAL branch still uses the
two register hints. Japanese sizes come from the full compiled bodies:
`InterfaceModeScopeAnimate` is 3,600 bytes, `StringMissionFailedMsg` 36
and `iSaveCreateContinue` 1,288 (the rest of each inventory span stays
uncredited). Two new inventory starts raise the provisional count to 2,381.

## Japan round 28 (2026-12-21)

| Japan | Functions | Code bytes | Share of 818,168 |
| --- | ---: | ---: | ---: |
| Before | 2,176 / 2,381 | 718,028 | 87.76% |
| Round28 Japanese C variants | +10 | +6,632 | |
| Round28 shared C | +9 | +3,752 | |
| After | 2,195 / 2,382 | 728,412 | 89.03% |

**Japanese variants** (`round28-000.json`). Each source change is a
`defined(SF_VERSION_NTSC_J)` branch; US and PAL preprocessing is unchanged
and the US build, both US reports and all PAL rebuilds are byte-identical.

* `InterfaceSetup` (2,656 B): Japan sets up nine countdown sprites (as PAL)
  and 18 radar text sprites (`include/sf/regional_geometry.h`). The two
  radar text offsets keep the US values (6 and 12), as the already credited
  Japanese `InterfaceMetersUpdate` requires.
* `SysStopMovie` (528 B): also clears `gSysHaltState`.
* `EGSDeviceControllerInit` (60 B): stores 0 in the controller flag.
* `EGSDeviceSetVideoType` (124 B): clears VRAM first, as PAL does. The row
  uses the PAL row's compiler and assembler settings (`gcc-2.7.2-psx`,
  `--absolute-la`); with the US `gcc-2.7.2-cdk` profile the three zero
  arguments to `ClearImage` share one register.
* `SysInit` (568 B): also calls `SsInit`, as PAL does (Japan keeps the
  240-line screen).
* `EGSDeviceGraphicsInit` (208 B) / `EGSDeviceGraphicsReInit` (248 B): the PAL
  `SetDispMask` and buffer-index stores, without the PAL display window.
* `GameSysJoystickInit` (420 B): stores 0 in `SfJoystickFlightControls`.
* `TextGetGlyphIndex` (700 B): the large font also maps `;` and the degree
  sign (0xB0), so the mini-font punctuation starts 8 bytes later in the
  table. The `SfTextPunctGlyphs` view grows from 76 to 84 bytes (minimum
  access only).
* `TextAnimateWindowStrings` (1,120 B): Japan picks 6-pixel lines when bit 4
  of the window's first word is set, instead of the string's 0x80 flag. It
  keeps the US `register_hint` label.

**Shared C** (unchanged source): `PLAYERObjDispatch` (3,604 B), now with its two
`rodata_slots` (48-byte table and 172-byte jump table with four unowned
alignment bytes) at the Japanese addresses; `SysResetLetterBox` (64 B, paired through its neighbours and
the callback pointer in `SysStopMovie`) and seven 12-byte routines
(`SfLevelGetLoadHeader`, `sub_8005653C`, `SysSoundGetStereoFlag`,
`sub_800C2ED4`, `GetStereoMode`, `EGSDisplaySetCollideY`,
`EGSDebugSetAssertCallback`). `EGSGeometry_TransformSegment` was rejected
(body not unique). `NPCLosCheck` still needs a reviewed Japanese CHOPPER
overlay entry for its overlay call.

## Japan round 29 (2026-12-21)

| Japan | Functions | Code bytes | Share of 818,168 |
| --- | ---: | ---: | ---: |
| Before | 2,195 / 2,382 | 728,412 | 89.03% |
| Round29 Italian assertion lines | +3 | +1,632 | |
| Round29 shared C (newly paired) | +8 | +696 | |
| After | 2,206 / 2,388 | 730,740 | 89.31% |

**Assertion lines** (`round29-000.json`). Japan also passes the Italian
lines in `SaveRestoreContinue` (700 B), `SysInitSound` (836 B) and
`EGSDeviceControllerGetStatus` (96 B); `include/sf/regional_source_lines.h`
adds `SF_VERSION_NTSC_J` to those three Italian guards. US and PAL
preprocessing is unchanged.

**Newly paired shared C.** A search compiled each still-unpaired US C
routine under `SF_VERSION_NTSC_J` and looked for relocation-masked windows
anywhere in the Japanese text that no credited row covers. Single free
windows that passed the round checks: `SetupSound` (416 B),
`EGSMath_VectorApplyReverseRotationMatrix` (180 B), `SoundRegisterVABWhole`
(32 B), `GameCameraSetTransitionTime` and `SysGetMovieStatus` (16 B each),
`unidentified_code_800C7940`, `EGSDisplaySetFrameRate` and
`EGSDisplaySetFrameInterval` (12 B each). Rejected by the round checks:
`GameSysGetYRotationFromZ`, `EGSMath_VectorApplyMatrix` and
`GameCameraShakeStop` (body not unique), `MovementGobjCrouchCAS` and
`SaveGetMemoryCardBlock` (no entry evidence), `MovementGobjJumpCAS` and
`AUTOPICKUPObjDispatch` (a Japanese inventory entry inside the window).
Four sound getters, the 160-byte `sub_800DD9A8` family and several 8-byte
stubs match more than one free window and stay unpaired.

All rounds 26-29 rows were built twice without cache by the round tool,
then the whole Japanese ledger was rebuilt without cache; the US build
(uncached), both US reports, US 1.1 and all five PAL ledgers were rebuilt
and are unchanged apart from the US source digest.

## Japan round 30 (2026-12-21)

| Japan | Functions | Code bytes | Share of 818,168 |
| --- | ---: | ---: | ---: |
| Before | 2,206 / 2,388 | 730,740 | 89.31% |
| Round30 Japanese C variants | +20 | +22,988 | |
| Round30 shared C | +34 | +7,872 | |
| Round30 hand-written assembly | +20 | +18,404 | |
| After | 2,280 / 2,408 | 780,004 | 95.34% |

**Entry evidence.** Between credited neighbours the Japanese routines have
the same names, order and gaps as US 1.0. A routine whose body also occurs
elsewhere is accepted only inside a unique complete window between two
already credited routines (the PAL round24 rule); each proof records it as
`anchored_window`. Two provisional inventory entries inside
`MovementGobjJumpCAS` (`0x8004C000`) and `AUTOPICKUPObjDispatch`
(`0x8008DFE8`) moved to `rejected_provisional_entries`: every apparent JAL to
them is a data word of the embedded animation archive, as in PAL.

**Japanese variants** (`round30-000.json`), all behind `SF_VERSION_NTSC_J`:

* `MainLoop` (1,432 B): before leaving the loading state it resets the text
  camera view to y 0, height 240. It has no overlay-base local, as in most
  PAL releases.
* `JoystickUpdateLook` (5,932 B): dead zone 227 instead of 284, all scales
  divide by 4,096, and the +356 mode has its own clamped branch.
* `EGSDisplayDraw` (1,276 B) and `EGSDisplaySort` (3,744 B): the PAL draw
  buffer path with 240 lines; no packet-area assertions, and running frames
  are paced by a Japan-only routine at `0x800D7C48` (not credited).
* `iTextAddStringCommon` (2,076 B): a backslash marks a soft hyphen. When the
  line wraps there, a `-` glyph is drawn.
* `InterfaceModeMenuAnimate` (3,984 B): half as many marks.
* `PickupObjectTake` (1,504 B) and eight `String...` routines (820 B): fixed
  Japanese strings by pointer instead of assembled sentences. The new
  `SfJp...` globals are authored names and access views only.
* PAL branches that Japan also takes: `SysInitMenuSoundBank`,
  `UseMsgGetItemText`, `PickupObjectIsNotMaxed`, `SaveBuildMemoryCardBlock`
  and `SaveMemoryCardLoaded` (the vibration bit).

`MainLoop` and `EGSDisplayDraw` add absolute-address externs to their
assembler flags. No new forcing construct was added; `MainLoop`,
`JoystickUpdateLook`, `EGSDisplaySort` and `sub_800CDE88` keep the US labels.

**Shared C** includes `sub_800CDE88` (3,868 B), `AUTOPICKUPObjDispatch`
(1,160 B), `MovementGobjJumpCAS` (556 B) and `SysExeTickQueueTimer` (284 B,
with the Italian assertion line). **Assembly**: the 20 remaining US
hand-written routines, assembled from the unchanged sources with Japanese
bindings; this category now equals the PAL one (64 / 34,000 B).

Still uncredited: `NPCLosCheck` (6,552 B, exact, but its CHOPPER overlay call
needs a reviewed Japanese overlay entry), the 8-byte
`StringMissionCompletedMsg`, the 104-byte Japan-only frame routine and the
SDK ranges left out by the PAL-style SDK partition rules.

## Japanese joint link (2026-12-21)

`python3 regional/joint_japan/japan_main.py --sdk-dir "$SF_PSYQ_LIB"` links
Japanese MAIN with the shared PAL linker and compares every kept section with
the retail executable. The record is `link/jp.json`; `link/jp_evidence.py`
checks it without game files. Matching credit does not change.

| Linked in `SLPS_022.16_MAIN` | Functions | Code bytes |
| --- | ---: | ---: |
| C | 907 | 214,708 |
| Hand-written assembly | 39 | 12,184 |
| PsyQ SDK | 86 | 6,608 |
| Total | 1,032 | 233,500 |

It also holds 30,670 initialized bytes and 59,506 startup-cleared bytes.
All caller and data checks written for the Italian link hold for Japan, with
none omitted. Differences from the PAL setup:

* Japan keeps the US camera rectangle and compass marks, so both use the US
  sources. The two line-of-sight flags have the PAL layout
  (`regional/joint_japan/los_flags.c`).
* `providers.json` pins 23 assembly and 54 SDK routines without any import.
  Losing one fails the build.
* Compiler switch tables that refer only to their own function are linked
  with it. They are not counted as data.
* 249 further initializers are placed by rule (`japan_data.py`). One compiled
  caller must relink to the whole original routine in both executables, all
  symbols inside the label must move together, the full extent must equal US,
  and the US order must hold. Labels with pointers are left out.

The files are outside `regional/joint` because `link/pal.json` fingerprints
that directory. The largest remaining blockers are startup-cleared arrays,
SDK routines with relocations, and initializers that hold pointers.

## PAL round 82 and overlay transfer (2026-12-21)

**MAIN C** (`round82-000.json`), each routine built twice without cache:

| Routine | Releases | Bytes |
| --- | --- | ---: |
| `PickupObjectTake` | all five PAL | 1,504 |
| `iTextGetWindowOffsets` | Italian, French, German, Spanish | 112 |
| `InterfaceModeInfraredAnimate` | Italian | 1,940 |
| `EGSDisplaySort` | Italian, English, Spanish / French, German | 3,964 / 3,744 |
| `iTextAddStringCommon` | Italian, French, German, Spanish / English | 1,944 / 2,076 |
| `JoystickUpdateLook` | all five PAL | 5,932 |

`PickupObjectTake`, `EGSDisplaySort`, `iTextAddStringCommon` and
`JoystickUpdateLook` use the same source branches as Japan (rounds 28-30),
with small PAL differences. `EGSDisplaySort` and `JoystickUpdateLook` keep the
US forced labels. The PAL `EGSDisplaySort` rows also need `--absolute-la` and
two more `--absolute-externs` names, because retail reaches those symbols
without `gp`. The US build is byte-identical.
**Label correction.** The PAL rows for `JoystickUpdateFacing` (round 78, all
five) and `TextAnimateWindowStrings` (round 76, Italian, French, German,
Spanish) omitted the US `forced_match` labels although their source still
pins registers. The rows now carry them; the credited bytes do not change. The
old proof files are left as written.
`tests/test_regional_forced_labels.py` rejects the omission in future.

**Overlays** (`regional/overlays/prove_banks.py`,
`regional/overlays/banks/<version>/<BANK>.json`). The verified US overlay
C is moved bank by bank. The load address is the PAL value that the credited
MAIN loader code passes to `SysLoadOverlay`. Each routine is found by its US
object masked at relocations. Its bindings are read back from the PAL
bytes, and native and guest C must both compile to the PAL bytes. The
regional report rebuilds every row. Credit covers overlay code only: no
overlay data, whole bank or link credit.

Totals, what is left and next steps: [PAL handoff](PAL_HANDOFF_2026-12-21.md).

## Japan round 31 and overlays (2026-12-21)

| Japan | Functions | Code bytes | Share |
| --- | ---: | ---: | ---: |
| Main core before | 2,280 / 2,408 | 780,004 / 818,168 | 95.34% |
| `NPCLosCheck` | +1 | +6,552 | |
| Main core after | 2,281 / 2,408 | 786,556 / 818,168 | 96.14% |
| Overlay C before | 9 | 1,576 | |
| Overlay C after | 413 | 147,236 | |

**`NPCLosCheck`** (`round31-000.json`) builds exactly from the unchanged
source. Its one call into CHOPPER needs a reviewed target, so Japan now has a
CHOPPER entry in `regional/overlay_matching.json`, `overlay_scopes.json` and
`versions.json`, as Italian does. `ChopperTargeting` (`0x8014a188`, 1,120 B)
comes from the exact overlay proof below. The call sits at the same offset as
in US. The routine is counted once, in the overlay total.

**Overlays**. `regional/overlays/prove_banks.py --version SLPS_022.16_MAIN`
transfers 404 US overlay routines (145,660 B) in 17 banks. The tool and its
rules are the PAL ones, unchanged. The load addresses come from the same
credited loader routines. Nine INIT and MOVIE routines keep their earlier
proofs and are skipped.

The overlay percentage in the report covers only transferred code. It reads
100% because routines without a match are not in its total: 109 US overlay
routines (44,136 B) do not transfer yet, mostly in MENU and TITLE (22 each),
INIT (14), BASEEXT and CAVE (10 each). CHOPPER and PARK2 are complete.

## Routines that only a regional release has

A function or library module that a regional release has and the US executable
does not belongs in that release's report, and in no other.

* It counts in that release's total whether it matches or not. A percentage
  can therefore go down when such a routine is found.
* It never enters the US reports, the US manifests or a shared total.
* A library routine is credited only when the unmodified PsyQ object, relocated
  to its address, equals the original bytes. It is listed under
  `regional_only_functions` in `regional/sdk/<VERSION>.json` with its library,
  module, release and hash. If no library object matches, try C or assembly
  under that release and keep the routine in the total as unmatched.
* C or assembly rows carry `"regional_only": true` in the ledger and have no
  `us_address`.

`build.json` reports these rows as `main_regional_only_functions` and
`main_regional_only_bytes`. They are part of the C, assembly or SDK counts,
not an extra category. `tests/test_regional_builds.py` fails if such a row
appears in the US manifests, inventory or report, or if a regional library row
reuses a US module or symbol.

| Routine | Releases | Category | Bytes |
|---|---|---|---|
| `GetClut` (LIBGPU `P01`, PsyQ 4.3) | Italian, English, Spanish | SDK | 32 |
| `SetSprt` (LIBGPU `P22`, PsyQ 4.3) | Italian, English, Spanish | SDK | 32 |
| `SfJpWaitFrame_800D7C48` | all five PAL releases; also in Japan | C | 104 |

Every module of PsyQ 4.3 and 4.4 was searched in each PAL executable. No other
module that only PAL links was found.

## PAL round 83 (2026-12-22)

`round83-000.json`, each routine built twice without cache: 14 routines / 964
bytes in Italian, 72 / 30,600 in English, 70 / 28,416 in French, 72 / 30,672 in
German and 70 / 27,864 in Spanish. Most use branches that Japan already
selected.

* A tiny body with several copies is placed by its two neighbours: the same
  named routines must touch it on both sides in both executables. The proof
  lists every copy.
* Five inventory starts inside `MovementGobjJumpCAS`, `AUTOPICKUPObjDispatch`
  and `ParticleInit` were retired. Each came from a word that looks like a
  `jal`, and all of those words lie in the embedded animation archive.
* All 551 US library rows now count in every PAL release. Library-internal
  call targets inside a row moved from the inventory to the row's
  `local_entries`. Five one-block library routines moved from C to SDK, where
  the US counts them.
* Three rows lost forced labels that the shared source no longer needs.
  `tests/test_regional_forced_labels.py` now checks both directions.

## PAL round 84 and data inside .text (2026-12-22)

* Round 84 credits English `EGSDeviceControllerPoll` (516 bytes). Its source
  holds one `__asm__ volatile("nop")`, labelled `inline_nop` (owner decision
  2026-12-22). `tools/audit_forced_matches.py` states the rule.
* `regional/text_data/<VERSION>.json` lists data and padding inside `.text`.
  Each slot must be a US `text_data` slot with the same bytes. The slots leave
  the code total and earn no data credit. All five PAL releases have 132 bytes.
  This raises the percentage by lowering the total: from 99.98% to 100%, with
  no new match.
* `build.json` reports `main_text_data_slots`, `main_text_data_bytes_excluded`,
  `main_forced_functions`, `main_forced_bytes` and `main_forced_labels`.

## Japan round 32: main program complete (2026-12-22)

| Japan main core | Functions | Bytes |
| --- | ---: | ---: |
| Before | 2,281 / 2,408 | 786,556 / 818,168 (96.14%) |
| After | 2,356 / 2,356 | 818,036 / 818,036 (100%) |
| C | 1,741 | 658,304 |
| Hand-written assembly | 64 | 34,000 |
| PsyQ SDK | 551 | 125,732 |

The rules are those of PAL rounds 83 and 84.

* **Library rows.** 550 of the 551 US rows are in Japan and all are linked
  from the library objects. 45 library-internal call targets moved from the
  inventory to `local_entries`. `CheckCallback`, `GetVideoMode`,
  `GsInitCoordinate2`, `CdStatus` and `_spu_getInTransfer` moved from C to SDK.
  The 551st US row, `format` (LIBAPI `A65`), does not occur in Japan.
* **Code that US does not have** (`regional_only`). `strncpy` (LIBC `C26`, 16
  bytes at `0x80102f34`) is linked only by Japan. The Japanese MOVIE overlay
  calls it. `SfJpWaitFrame_800D7C48` (104 bytes) is shared with PAL.
* **`StringMissionCompletedMsg`** (8 bytes) is placed by its two neighbours. The
  proof lists every copy of the body. Both C rows are in `round32-000.json`.
* **Data inside `.text`.** The same 14 slots as in US and PAL, 132 bytes, leave
  the total. Against the old total Japan stands at 99.98%. The slots earn no
  data credit.

The function total falls from 2,408 to 2,356 because provisional inventory
starts were resolved, not because routines were dropped. 74 routines (144,052
bytes) carry forced-match labels, listed in `build.json`.

## Japan overlays complete (2026-12-22)

| Japan overlay C | Routines | Bytes |
| --- | ---: | ---: |
| Before | 458 / 523 | 150,036 / 192,044 |
| After | 524 / 524 | 192,092 / 192,092 (100%) |

This is game C only: no overlay data, whole bank or link credit. The next round adds
the PsyQ library code inside the MOVIE bank. Rows are proved by
`prove_banks.py`, as in PAL.

* **Shared branches.** Japan takes almost every PAL overlay branch. The
  conditions now read `SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)`, in both the
  native and the guest source. That alone completes 14 of the 17 banks.
* **MENU.** The main page has three entries instead of six, there are 124 line
  records instead of 136, and assertion lines are Japan's own.
* **TITLE.** Japan keeps the options picture that PAL dropped, clears flight
  controls after a demo, and handles a few memory card cases differently.
* **INIT.** Japan shows one picture per level while loading, where US and PAL
  show the text briefing. `InitLoadLevelPicture` (320 bytes) loads it,
  `InitAnimateModeSixScreen` fades it in and `ENTEROverlay` places the text
  camera around it. `LevelShowBriefing` does not exist in Japan.
* **Only in Japan:** `InitLoadLevelPicture` and `MenuRemoveObjectiveText` (48
  bytes, a helper that other releases have inline in `MenuClose`). Both names
  are ours, as are the `SfJp...` data names.
* **Inventory fix.** `inventory.py` missed a routine that lies before the first
  US one in a bank. In Japan that is `MenuRemoveObjectiveText`, so the list
  grew from 523 to 524 routines. The five PAL lists are byte-identical.

`ENTEROverlay` reads the load counter as `volatile`, because an interrupt
callback changes it while the loop waits. Its row carries that label. US and
PAL compile to the same bytes as before; only source fingerprints change.

## Japan data and whole-release link (2026-12-22)

| Japan | Matched / total | Linked |
| --- | ---: | ---: |
| MAIN code | 818,036 / 818,036 | 818,036 |
| MAIN data | 100,640 / 100,640 | 100,760 |
| Overlay code: 524 game routines, 20 PsyQ modules | 208,252 / 208,252 | 208,252 |
| Overlay data | 54,820 / 54,820 | 54,820 |

The linked MAIN data includes 120 bytes of variables inside `.text`. The link
rebuilds the executable (SHA-256 `779c1890...`) and 17 overlay files. Details and
limits are in the [Japan handoff](JAPAN_HANDOFF_2026-12-22.md).

* **MOVIE library code:** the 17 memory card modules come from PsyQ 4.5. The three
  video modules come from the 4.3 and 4.2 files that the other releases use.
  `movie_sdk.py` pins the archives by SHA-256.
* **PAL correction:** the PAL overlay data totals published since `c8be4af9` were
  240 to 504 bytes too high per release, because cleared memory was counted as
  data. The [PAL handoff](PAL_HANDOFF_2026-12-22.md) has the figures.

## CI: regional jobs manual-only (2026-12-13)

Regional jobs manual-only since 2026-12-13 by owner decision; re-enable by restoring the push trigger.
On push and pull_request, `.github/workflows/source-checks.yml` runs only the US jobs: source and tool
checks, US 1.0 matching with its ByteMatch report, and the US 1.1 (`SCUS_942.40_REV1_MAIN`) regional
build. The Japanese and PAL builds moved to the `regional-manual` job, which runs only on
`workflow_dispatch`. To re-enable them on push, remove that job's `if:` line, or move its versions back
into the `regional` matrix. No regional code, configuration or report was removed.

## Find missing MAIN C candidates

Use a clean published checkout and the full caller artifacts from
`regional/tools/match_regional.py` (`function.o`, `cache.json` and `function.elf`).
For example, to search Italian PAL without repeating a pending verification:

```sh
python tools/scan_regional_main.py --pin "$(git rev-parse HEAD)" --version SCES_019.13_MAIN --exclude ParticleRangeMask
```

Repeat `--exclude` for other pending names. Omit `--version` to search Italian,
Spanish, French, German, English and Japanese separately. `--analysis` points
to the extracted input tree and `--build` to the regional build directory.
The pin checks checkout identity, not publication; use a commit on public main.

`local/main-scan/<VERSION>.json` records the search, including conflicts and
unresolved operands. `anchored.json` contains only leads for compiler review.
The scanner checks complete US and regional image fingerprints and looks for
matching windows between credited neighbors or at named caller relocations.
A group must fill the gap between both neighbors with no missing bytes.
Internal boundaries in a group are proposed, not credited inventory entries.
The scan never derives bindings from a regional displacement, edits a ledger,
or proves a match. Recheck each entry, operand and boundary before rebuilding
the unchanged C with the pinned profile and the release's preprocessor switch.

## Build and inspect a version

Extract your own disc archives under ignored `local/regions/`. The existing
`tools/inspect_psx_disc.py IMAGE.bin --out analysis/pal-e` can extract and
inventory an image locally. No game image, executable, overlay, MAP, original
object or toolchain binary belongs in Git.

For example, after the PAL English executable has been extracted:

```sh
python tools/matching.py --config config/versions/pal-e.json --exe analysis/pal-e/extracted/SCES_019.10
python tools/matching.py --config config/versions/pal-e.json --verify
```

The first command checks the full executable hash, startup GP, scoped code hash
and individual targets, compiles shared C, links at regional addresses, and runs
the pinned objdiff CLI. The second rebuilds without disc inputs and compares
the committed metadata against freshly linked C. Use `--config` with the
corresponding file for each version; always supply that version's executable
when generating a report.

The original US build retains `local/build/ps1/`. Other versions use
`local/build/ps1/<VERSION>/`, including their own `objdiff.json` for the UI.
The ignored root `objdiff.json` continues to open the original US build.
Progress metadata is stored under `config/progress/<VERSION>/`.

After any source, header, configuration or tool change, regenerate all version
reports so they bind the same current source digest. Each report retains its
own exact-byte comparisons; matching one executable never promotes another.
The registry records default ignored input paths. With all inputs extracted,
`python tools/matching_versions.py --jobs 3` generates all reports, and
`python tools/matching_versions.py --verify --jobs 3` verifies them without game
inputs. Logs stay under `local/build/versions/`. Repeat `--version VERSION` to
select a smaller group.
Names transfer only with recorded counterpart evidence. Original local names,
complete type declarations and file ownership still require separate evidence.
An unidentified routine can retain its stable US address-based source name
across builds; its actual address in each executable is in that configuration.

### Partial Italian MAIN joint link

Run `python3 regional/joint/italian_main.py` in the matching Linux
environment with the Italian and US 1.0 disc inputs. The command rebuilds
the Italian C ledger without the object cache. It also assembles eleven
existing assembly sources. Each requires a named call relocation from
a verified Italian caller, a direct call in each original and identical
assembly body bytes. The adjacent unnamed 36-byte routine following
`EGSMathFIXDiv` is checked separately and excluded. The published
272-byte extent of `EGSDisplaySectorOnScreen` contains two trailing
counter words. They remain within that assembly provider and receive
no separate data credit.

The joint link uses relocatable objects and the shared native linker.
It removes dependencies without providers, checks the GNU ld map and
compares each retained ELF section with the Italian original. The
default build links **251 functions and 44,016 code bytes**, including
eleven assembly providers and 1,204 assembly bytes. This is a separate subset measurement
and adds no regional matching credit. The command supplies no SDK
archives, storage, initialized data, overlays or functions depending on
unowned read-only sections. The ELF, map, provider list and hypothetical
blocker rankings remain under `local/build/regional/SCES_019.13_MAIN/joint/`.

To include independently verified PsyQ 4.3 sections, use
`python3 regional/joint/italian_main.py --sdk-dir "$SF_PSYQ_LIB"`.
The optional run writes to a separate `joint-sdk/` directory. Each
module must supply a complete unrelocated text section at its original
location in both releases. The linker checks all exported functions
in shared sections for contiguous extents, registered offsets and
matching fingerprints. It independently checks the full provisional
inventory interval when this includes adjacent exports. Only an export
with a named caller relocation and matching destinations in both
originals enters the link. The caller and the entire section must
identify the same entry point.

This path retains the default set and links **312 functions
and 58,204 code bytes**. That comprises 273 C functions (54,048 bytes),
11 original assembly functions (1,204 bytes) and 28 SDK providers
(2,952 bytes). The SDK inputs remain outside the repository. These
runs leave the regional ledger and C credit unchanged.

Add `--with-data` to either command to compile 112 initialized labels
with the Italian build switch. The first seven labels cover the HMD
bounds, two adjacent identity matrix labels, the game object pointer
and both list state words. Named caller relocations, including nine
halfword reads across the matrix, must recover the same roles in
each original. The startup descriptors following the matrix identify
each release's own code boundaries. The two list state labels have
separate reads at offsets zero and four.

For each of 71 single-view words, `regional/joint/italian_words.json`
records a load and a store in distinct C functions. Both original
executables must address the corresponding word via GP at those sites.
The newly compiled Italian objects must use the named relocation with
zero addend and the same full-word operations. The verifier rejects
overlapping regional views. These labels make no claim about runtime
allocation sizes or the contents of any pointed-to storage.

Five more words have two complete named views. The C label, two
inventories, original load and store, and both compiler relocations
must agree. Only the reviewed pair may overlap. These words include
the pending CAS list and sniper mode. A shared word contributes its
four bytes once.

The 912-byte weapon block holds 26 records and three trailing arrays.
Named operands in `WeaponGetTip`, `WeaponReplace`, `WeaponTaser` and
`PlayerReinit` identify the table and its fields. Each record starts with a pointer.
The compiler must emit exactly 26 named, zero-addend word relocations
to 23 distinct labels. The link also verifies the complete C definitions
of those labels. Every non-pointer byte must agree across releases.
The 24-byte null sequence is identified independently by the fallback
operand and record stride in `CASGetAnimSequence`.

[The settings checks](../regional/joint/pal_settings.py) link seven
caller objects against US 1.0 and each selected PAL release. The save
and restore routines address the first word of `gWeaponsAvailable`.
Two weapon routines access the second word via `mCurWeaponAnimIdx`.
The two views share four bytes. Only the two four-byte C labels own
storage. The verifier also checks the sound volume getter and setter,
the music volume read, and the original initialization sequence for
the three signed volumes and unsigned stereo flag. These four bytes
share one C label.

Three more paired links verify the two line-of-sight flag reads and
the neighboring VRAM counter access. The flags occupy offsets 1 and 2
of the US word and offsets 0 and 1 of [the PAL word](../regional/joint/pal_los.c).
The verifier checks both complete compiled words, the preceding pointer
and the positions of both following counters. The link contributes
four initialized bytes for the flags.

With just `--with-data`, the `joint-data/` build links 343 functions,
51,524 code bytes and 1,604 initialized bytes. Using both options also
verifies the 4,096-entry `rcossin_tbl` against the unrelocated LIBGTE
CSTBL section, the two original executables and the compiled C table.
Two calls from `EGSDisplayHAnimate` identify the rotation provider.
All six indexed loads in `EGSRotMatYXZ` must use the same table and all
three jumps must reach the same local labels in both releases.
The published assembly uses symbolic relocations for these loads
in the joint build. The separate SDK routine `RotMatrixYXZ` uses
different registers. Its six table loads, three jumps, two original
callers and complete FGO_02 relocation inventory are checked independently.

The combined build also uses the complete LIBGTE `SquareRoot0` and
`SquareRoot12` text sections. Their original relocation pairs refer
to the 384-byte `SQRT` table. `GTEMath_VectorNormal` and `LOSVectorNormal`
load from the separate inverse square-root table 420 bytes beyond
the start of `SQRT`. The linker assembles each source independently.
Each named caller must reach the correct routine and each absolute
jump must stay within its own 304-byte routine.
The verifier checks all seven C labels covering that table
against both originals and the complete MSC02 and MTX_006 data
sections. It checks the neighboring InvSquareRoot and VectorNormalS
code solely to establish the end of SquareRoot0.

The constant pool of `EGSMath_VectorModulus` contains a 16-byte zero
vector. A paired compiler relocation and original operands in both
releases distinguish it from the adjacent zero vector. The native
linker resolves this pool to its separately compiled data label and
checks the final linked reference.

The RATAN module contributes `ratan2` with three local jumps and two
matching references to the arctangent table. The joint link uses
the named C array `ratan_tbl` for the 1,025 signed halfwords. All
2,064 bytes of the SDK section must agree with both original images.
Only the 2,050 bytes of array elements enter the joint ELF. The
report records 14 excluded alignment bytes.

The `joint-sdk-data/` build links **523 functions, 98,324 code bytes
and 20,858 initialized bytes**. It contains 477 C functions (91,560
bytes), fourteen assembly functions (2,468 bytes), 32 SDK routines
(4,296 bytes) and 123 data labels. These measurements belong to the
partial ELF only. Regional data credit remains zero.

### Startup-cleared storage

Add `--with-storage` to any of those commands to include verified
BSS fields. The output folder gains a `-storage` suffix. The startup
entry and its four-byte clear loop establish the Italian bounds
`[0x80117218, 0x8013e2d8)` and the global pointer. Each field must
be addressed in both original releases through the corresponding
named relocation in a freshly compiled Italian function. The verifier
tracks direct GP accesses and adjacent high/low address pairs. For
a formed address it follows straight-line accesses until a control
transfer or register overwrite.

Thirteen retained callers also verify the same indexing, loop bounds
and field offsets as the US linker review. This covers 16 array spans
including the particle pool of 160 records at 104 bytes each. The
Italian sound initialization assertion has its own source line.
The verifier checks that difference at the named assertion call.
The arrays contain 22 of the 813 individual field witnesses.

Seven more callers establish collision and joystick storage in each
PAL release. The verifier links each fresh PAL object twice with its
US and regional bindings. The complete function must match each
original. Named relocations tie the US linker checks to each PAL
field. This covers the first parameter read through a saved register
after the solver call, the fake face pool, collision box arrays and
joystick binding rows 0, 1, 3 and 7. Gaps between rows remain unclaimed.
The ten distinct ranges contain six previously observed words.
The snap-to-wall camera routine also loads one word through `gCamera`
after a GP-relative pointer load and its delay slot. The startup clear
must cover the 3,400 bytes passed to `memset` by `CameraInit`. Only the
four bytes of the observed word enter the storage set.

The [storage checks](../regional/joint/pal_storage.py) also establish
ten arrays shared across PAL. The same compiler objects must link at
both US and PAL addresses, with named relocations for the list pool,
damage packets, stream requests, file and callback slots, both animation
arrays, line-of-sight hits, damage polygons and camera scrim polygons.
Both inventories must agree with each count and stride. Only the
20 hit records qualify from the paired line-of-sight checks. The
sector polygon writer remains outside the PAL C ledger.

These arrays add 20,407 previously uncovered bytes and allow another
24 C functions totaling 4,632 bytes to link in each full PAL build.
The Italian link checks 816 NOBITS contributions totaling 54,507 bytes
without initialized data and 823 totaling 59,159 bytes with it.
These occupy memory only and receive zero initialized-data credit.

The [matrix setup checks](../regional/joint/pal_gte.py) also use
sixteen existing word witnesses from `GobjCollideLoop`. Four named
calls reach `LOSSetupGTE` or `LOSSetupGTEBoth`. The verifier assembles
each source and links the same object against both original executables.
The complete routines must match, including the eight loads through
the frame pointer and the jump back to repeat them with `GsWSMATRIX`.
The link requires all eight words of each referenced matrix.

| Additional options with `--with-storage` | Linked functions | Code bytes | Initialized bytes |
| --- | ---: | ---: | ---: |
| None | 393 | 60,084 | 0 |
| `--sdk-dir` | 463 | 75,616 | 0 |
| `--with-data` | 588 | 96,168 | 2,956 |
| `--sdk-dir` and `--with-data` | 855 | 191,276 | 22,370 |

Round69 reran only the last row; the three partial rows predate it.

Combining `--with-storage` and `--with-data` links the complete 12-byte
camera initializer. The compiler builds the published US label and
[the PAL pointer and view](../regional/joint/camera_view.c) separately.
Both objects must have one pointer relocation, a zero origin and a
384-pixel width. The US height is 240 and the five PAL heights are 256.
The verifier checks the full label, the four excluded alignment bytes,
the original call that passes the view next to the camera pointer,
and the path through `CameraInit` to `EGSCameraCreate`. This adds no
matched data credit or claim on unverified caller bodies.

Using both options also requires the extracted US 1.0 and selected PAL
`BIN/INIT.OVL` inputs. The verifier checks both file hashes and the
unique five-row call to `SetupMultiTextures` within the original INIT
texture-loading sequence. It links six MAIN routines against both
originals to verify the texture stride, foot effects and temporary
sprite arrays. The eight storage ranges cover 58 texture records,
two foot effects, 42 temporary records and their 42 lengths. One
previously observed word falls inside these ranges.

The compiler builds the US table and
[the PAL initializer](../regional/joint/pal_textures.c) separately.
The verifier checks all 324 bytes, ten pointer relocations and twelve
excluded alignment bytes. The twelve visible compass marks move down
eight pixels. The four blank marks, 26 bullet IDs and eight interface
counters stay unchanged. Five pointer arrays reference 57 contiguous
sprite names and a separate empty string. These 64 labels add 1,340
initialized bytes without claiming INIT code.

With all three options, [the vector checks](../regional/joint/pal_vectors.py)
link each retained caller object against US 1.0 and the selected PAL
executable. Each original must confirm the whole function, both halves
of each address load and the complete constant pool. Two 16-byte
reset views lie at the starts of 32-byte initializers. The verifier
checks the adjacent unit vectors and bounds both labels using separately
referenced constants and the particle filename. The fuse and snow
routines share one vector, so their overlapping pools use three C
labels in total. Only linked data providers own these bytes.

The largest build includes 807 C functions, 16 assembly functions,
32 SDK routines and 196 initialized data labels. The storage option
leaves the regional matching ledger unchanged.

### Reusing the Italian link checks across PAL

Use `--version` with a PAL ledger ID. This example builds English with
all optional providers enabled.

```sh
python3 regional/joint/italian_main.py --version SCES_019.10_MAIN --with-storage --with-data --sdk-dir "$SF_PSYQ_LIB"
```

The command rebuilds only the selected ledger with its own preprocessor
symbol, executable, addresses and GP. It writes to the same mode-specific
folder under `local/build/regional/<version>/`. Omitting `--version`
selects Italy. None of the joint modes changes regional matching credit.

The fixed profiles in `regional/joint/pal_profiles.py` list witnesses
that are unavailable outside Italy. The other builds omit three original
screen tests, three SDK routines, both HMD bounds, one paired word and
five array callers. They also omit 25 single-view words in English
and 27 in French, German and Spanish. All four links omit five
Italian vector callers. They still check the first particle vector
to bound the velocity initializer. The weapon records retain three
named callers and all 26 pointer checks. No build silently removes
a required provider after a failed comparison.

| PAL build | Linked functions | Code bytes | Initialized bytes | Startup-cleared bytes |
| --- | ---: | ---: | ---: | ---: |
| English | 771 | 169,444 | 22,170 | 36,840 |
| French | 768 | 168,264 | 22,162 | 36,832 |
| German | 768 | 168,264 | 22,162 | 36,832 |
| Italian | 855 | 191,276 | 22,370 | 59,362 |
| Spanish | 768 | 168,264 | 22,162 | 36,828 |

These partial ELF totals use all three options. Identical counts can
cover different addresses and code fingerprints. Each version must
match its own original bytes, linker map and storage bounds.

## Scope and reporting

Each Japanese/PAL version covers its main executable core, from startup's call
to `main` through the reviewed final SDK code boundary. Prefix code, data and all
18 regional overlays are excluded from those matching percentages; US overlay
categories are separate supported scopes. Unknown scoped code stays
in the denominator. Entry-to-entry spans are provisional; unit and function
counters are not a final whole-game census or a count of original source files.

CI uses a version matrix to perform a fresh PS1 build and publish one
`<VERSION>_report` artifact per version, containing only `report.json` and
`functional.json`. This follows ByteMatch's documented
[multiple-version artifact convention](https://bytematch.dev/docs/getting-started).
Regional functional lists include only routines with that version's exact C
proof. The service imports successful default-branch workflow runs; a published
artifact alone does not prove the site has ingested that commit yet.

## Regional code differences (2026-12-03 survey)

A relocation-masked alignment of each whole executable against US 1.0 (1,990
provisional US spans, 975,656 bytes) gives the following research picture.
It is not matching credit; only linked C in each version's report counts.

| Build | Same code (raw or relocated only) | Immediate-only changes | Changed | US-only | Region-only bytes in core |
| --- | ---: | ---: | ---: | ---: | ---: |
| US v1.1 | 1,990 / 975,656 B (byte-identical EXE and overlays) | 0 | 0 | 0 | 0 |
| Japan | 1,936 / 922,196 B | 14 / 12,560 B | 37 / 40,492 B | 3 / 408 B | 5,912 B |
| PAL English | 1,923 / 913,040 B | 29 / 25,776 B | 35 / 36,432 B | 3 / 408 B | 6,240 B |
| PAL French/German/Italian/Spanish | 1,920-1,922 / ~910-913 KB | 29 / 25,776 B | 36-38 / 36.9-39.2 KB | 3 / 408 B | 5.0-6.2 KB |

Region-specific code is concentrated in a few areas:

- Localized text: the US `StringTakeAmmoMsg`/`StringTakeObjectMsg` family is
  replaced, neighbouring string/objective routines change and four new small
  routines follow them; HUD/interface layout routines change with the text.
- PAL video: `main` selects PAL mode, the US `EGSDeviceSetVideoType` wrapper is
  absent, graphics initialization changes, and twelve routines differ only by
  240/256-line screen constants.
- Assertion line numbers: 14 Japanese and 17 PAL routines differ only by the
  `__LINE__` value passed to their assertion helper. Shared C selects these
  through `include/sf/regional_source_lines.h`.
- Japan keeps a different SDK tail plus extra BIOS file-I/O thunks.
- Overlays: all 18 retail overlays exist in every region and every Japanese/PAL
  whole-file fingerprint differs from US. The independently exact bounded
  INIT and MOVIE counterparts are recorded above. Earlier approximate code-similarity,
  Japanese MOVIE code-growth and INIT zero-fill observations are unqualified
  survey leads, not authenticated regional code/data/padding partitions or
  compiler proofs. The per-bank tracker leaves these classifications unknown
  outside those bounded native scopes until loading/range evidence is reviewed.

Regional core denominators already include every region-only byte. Published
US matches are reused in a region only after the same C is linked at that
region's addresses and compared with its original bytes.

## Regional tracking outside the US digest (regional/)

Since 2026-12-03 the six Japanese/PAL builds and the byte-identical US v1.1
alias are tracked in `regional/`, not through `config/versions/` (those files
remain as the historical evidence baseline). The US provenance digest covers
`src/`, `include/`, `config/` and `tools/`; `regional/` sits outside it, so US
work never stales a regional report and regional work never stales the US one.

- `regional/versions.json`: each build's executable fingerprint, code scope,
  startup GP, preprocessor switch and compiler profile.
- `regional/functions/<VERSION>.json`: the ledger. Each row names the module in
  `src/main` that holds the tracked C, its US address, the regional address/size/fingerprint and
  optional read-only data slot, plus the regional link bindings decoded from
  relocation pairs. `verified_us_commit` records the US commit the rows were
  verified against; it is advanced each regional round.
- `regional/inventory/<VERSION>.json`: provisional regional spans (the
  denominator is the whole regional core minus the documented embedded assets).
- `embedded_assets` in `regional/versions.json`: every build carries the same
  embedded copy of `COMMON\PCHAN.HOG` (157,800 bytes, sha256 `e98a5798...f8e8`,
  US 1.0/1.1 at `0x800982FC`, NTSC-J `0x800988A0`, PAL-E `0x800988AC`, PAL-F
  `0x80098930`, PAL-G `0x800989A0`, PAL-I `0x80098994`, PAL-S `0x80098A8C`). It is
  asset data and is excluded from each core denominator (user decision 2026-12-03;
  see `docs/BYTEMATCH.md`), e.g. US v1.1 975,656 -> 817,856 bytes.
- `regional/progress/<VERSION>/`: objdiff report, summary and a provenance
  digest over only the files above and `regional/tools/`.

`python regional/tools/match_regional.py --verify` recompiles every ledger row
from the current tracked C with that build's switch and relinks it at the
regional address; `python regional/tools/report_regional.py --verify` checks
the report provenance and stages the ByteMatch artifact. CI runs both in a
separate, non-blocking `regional` job. If later US source work stops matching
at a regional address, that job fails and the row is fixed or dropped in the
next regional round; the US gate is unaffected.

Ordinary local builds cache compiled objects using the preprocessed source,
compiler and assembler settings, tool contents and regional worker. Every
object is checked before reuse, then relinked with the complete current
regional bindings. The linked function address, code bytes and read-only
data are checked again on every run. Adding a binding leaves unrelated
objects reusable. `--verify` continues to force a fresh compile and assembly.

A regional round: `port_regional.py` (needs the regional EXEs) proposes rows
for newly published US C, `match_regional.py` rebuilds them,
`port_regional.py --prune` keeps only exact rows, and
`report_regional.py --generate` writes the report.

## December 10 shared routines

The US 1.1 ledger adds the seven routines published in US rounds 66 through 68,
covering 3,336 code bytes. Japan and all five PAL builds share exact compiled
versions of MovementCharacterRelative, MovementWorldRelative and the camera
scrim update at US address 0x80022120, covering 1,684 code bytes per build.
Each target uses its own original executable hash, callee bindings and globals.
The regional compiler accepts the same named absolute-external flag syntax as
the primary compiler probes.

Four PAL inventories previously split MovementWorldRelative at 0x8004C000.
All apparent direct JAL references to that address occur inside the embedded
HOG animation archive. The inventories retain those rejected candidate records
and their asset-word addresses. The complete rebuilt routines establish the
code boundaries used by the reports.


The aiming-mode helper at US 0x8002F5D8 also reproduces all 556 bytes in each
additional retail build. Each entry uses the corresponding camera object,
weapon table and saved-view bindings recovered from that executable. The
sniper-camera binding follows the original pointer adjustment from its saved
view at offset 3356. This establishes the address used by the code and leaves
the full original camera allocation extent unknown.


The companion exit helper at US 0x8002F804 also matches all 580 bytes in the
seven additional builds. Its four-word camera-view saves retain absolute
address loads, while scalar saves use GP-relative stores. The regional driver
accepts the primary builder's existing --absolute-la ASPSX setting for this
original encoding. Reports credit the code bytes per build and leave original
saved-view allocation extents unknown.


The mission/restart transfer adds the 56-byte latch check and 52-byte restart
callback to every additional build. US 1.1 also reproduces all 456 bytes of
LevelMissionFailed. Japan and PAL have different mission-failure instruction
sequences and a 40-byte stack frame. Those implementations require further
reconstruction before they can enter the shared-source reports.

The 588-byte use-message helper at US 0x8008C10C and the 588-byte animated
character height helper at US 0x80048B0C reproduce all their code in every
additional build. The empty-text binding begins with a verified zero byte in
each executable. Its full allocation extent remains unknown and receives no
Data credit. Each build gains two routines and 1,176 code bytes.

The next transfer reproduces the animation-set flag helper, collision-edge
wall helper, SavePlayerPreserve and SavePlayerRestore in every additional
build. Each has the same code size as its reviewed US implementation, with
that build's own callee and global bindings. The two save routines retain
their original prototype MAP names and their separate retail boundaries.
Each build gains four routines and 1,856 code bytes.

The five objective, timer and start-of-level save routines from US round 74
also compile exactly in every additional build, adding 648 code bytes per
version. They preserve the separate retail function boundaries and the MAP
names SaveObjectivesNTimersReinit, SaveInternalTimer and SaveReturnToSOL.
The two unnamed helpers retain their authored address names. The 16-byte
timer setter is located between independently matched neighboring routines
before its complete compiled code is compared against that executable.
The mSOLState binding follows the observed start-of-level state accesses;
its complete allocation extent remains unknown and receives no Data credit.

SetMasterVolume from US round 75 reproduces all 632 code bytes in every
additional build. Each target retains its own duck-state globals, master
levels, running-music state, XA settings and loaded-bank bindings. These
access views receive no independent Data credit.

npcGrenadeLanded from US round 76 also reproduces all 652 code bytes in each
additional build. The MAP-named grenade and scream flags and grenade-pointer
view use that executable's addresses. The retained close NPC is the last
qualifying slot, while voice class 0 uses the last iterated object's id
parity. The source preserves both retail behaviors and leaves state45's
meaning and complete data extents unknown, with no independent Data credit.

ShadowInit from US round 77 reproduces all 668 code bytes in every additional
build. Each target uses its own shadow request head, polygon-pool and texture
bindings. Texture dimensions and record strides describe observed accesses;
complete original allocations remain unknown and receive no Data credit.
All 2,581 registered regional routines were relinked and verified, including
one newly compiled routine per build using the checked object cache.

The retail targeting movement-penalty update at US 0x80030FA4 (round 79)
reproduces all 760 code bytes in every additional build, including its
weighted timing transition and signed 16-bit movement clamp. The 732-byte
screen-segment clipping coordinator at US 0x80083B1C (round 78) also matches
in US 1.1 and Japan. The scan found no unique identical instruction-shape
candidate for that coordinator in PAL; no PAL credit is added for it.
Both routines keep authored address names where original MAP identities
are absent. These nine added entries receive code credit only.

MovementGobjInitCAS from US round 80 reproduces all 796 code bytes in every
additional build. The original prototype MAP name is retained. Each target
preserves the 344-byte allocation request, selected initialization stores,
untouched gaps and padding, and its own allocator binding. Access views add
no independent Data credit.

ObjectElectronicDestruction (184 bytes) and the breakable-object explosion
handler at US 0x8002DEB8 (644 bytes) from round 81 also reproduce all code in
every additional build. Each retains its actual separate function boundary,
build-specific callee/global bindings, and the original signed message id.
The electronic destruction routine uses its prototype MAP name; the second
routine retains an authored address name. No new Data credit is added.

The animation aim-mode selector at US 0x8007DFD4 (round 82) reproduces all
832 code bytes in every additional build. Each uses its own object-info table
binding and retains the weapon-class fallback, action-8 exclusions, pose
classification and final flag restriction. The original MAP name is unknown;
the address name and authored access views remain explicit, with no new Data
credit.

The ambient-sound timer (432 bytes) and iObjectDoMovieEx (76 bytes) from US
round 83 also reproduce all code in every additional build. ObjectDoMovieEx
(340 bytes) matches in US 1.1 and Japan. No unique identical instruction-shape
candidate was found for the PAL movie launcher, so it remains uncredited
there. The movie-info and launcher string bindings are observed access
prefixes only and receive no Data credit.

ParticleFireShow (856 bytes, US round 84) also reproduces all code in every
additional build. Each retains the original MAP function name, path/particle
bindings, level-19 behavior, division traps and fallback ordering. Existing
matching callers now use that original callee name with their own regional
binding. The old address alias remains available; access views add no Data
credit.

All 2,641 registered regional routines were relinked and verified against
their own executable, and each genuine objdiff report was regenerated and
verified. US 1.1 has 389 verified routines / 48,500 code bytes, Japan has
381 / 46,264, PAL English has 375 / 44,988, and PAL French, German, Italian
and Spanish each have 374 / 44,892. These are per-build totals.
