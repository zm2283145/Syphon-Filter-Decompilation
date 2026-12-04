# Matching workflow

Keep editing iterations small and integrate related ready functions in batches.
Three matching workers prepare separate ignored packages; the main worker owns
shared headers, adapters, build profiles, progress metadata and publication.

## Required target

The authenticated supplied US retail executable is the required target.
Retail native C, guest code, production dispatch and behavior must be qualified
against that input, with complete original and emitted-allocation guards.
Prototype MAP/symbols are optional naming/reference evidence. A missing,
unmatched or unqualified prototype counterpart does not block retail acceptance;
neither does the lack of new non-US regional verification. Independent retail
failures, unknown input ownership and held ranges remain blocking.

Existing certified prototype and regional bodies, metadata and checks are
preserved. Supplemental CI reports remain visible but are not retail-publication
gates. Do not copy retail addresses, results or ABI assumptions into another
image, delete an existing failing check, or turn a retail failure into success
by relabeling its target.

The ordinary matching configuration already accepts retail entries without
prototype fields, and handoffs may contain only the retail PS1 variant.
For a new guest implementation with no qualified prototype host body, record
`prototype: null`, `host_prototype_enabled: false` and
`prototype_status: "not_targeted"` in `config/recovered_functions.json`.
Guard its prototype native definition and dispatch case consistently so the
prototype build neither imports retail-only bindings nor exposes unsupported
dispatch. This is explicit absence of support, not proof that no counterpart
exists. Existing explicitly scoped `unidentified_counterpart` and
`changed_implementation` records remain valid.

## Editing a function

1. Recover its boundary, original identity, calling convention and dependencies
   from the independently authenticated retail executable. Use optional MAP
   evidence for names; record unknown names and hooked math explicitly.
2. Compare a candidate with the pinned compilers in one WSL invocation:

   ```powershell
   wsl -d Ubuntu-24.04 --cd D:\Claude\SF1\Syphon-Filter-Decompilation --exec python3 tools/probe_matching.py CameraGetDisplay --matrix config/matching_probe_trials.json
   ```

   This matrix compares both GCC variants, with and without `-mmips-as`, while
   inheriting the function's assembler settings. Use a private matrix for other
   reviewed assembler trials such as `--expand-div`. See
   [compiler probes](MATCHING_PROBES.md) for candidate/header and prototype inputs.
3. After a shared edit, run named-function tests and their known transitive callers:

   ```sh
   python tools/check_matching_change.py --function EGSMath_VectorINTtoFIX --run
   ```

   Repeat `--function` for several edited bodies. Selection uses direct calls in
   reconstructed native C and pytest names. It cannot discover every indirect
   call, fixture dependency or unnamed test; inspect the printed selection and run
   additional affected tests when needed. This is an editing check.
4. Prepare native C, guest-memory code, declarations, dispatch, original comparison
   tests, precise compiler settings and dependency/data evidence together. Validate
   the package with [the handoff checker](MATCHING_HANDOFF.md). Pending work stays
   pending; exact code with hooked math does not certify that math.

## Build reuse

Normal host builds use content-addressed libraries under ignored `local/build`.
Keys cover sources, literal transitive headers, build settings, tool contents and
relevant environment. Unsupported dynamic include/time inputs, line splicing and
alternative preprocessor tokens or non-ASCII encoding inputs disable reuse.
Library contents are hashed before reuse and concurrent builds share a lock.
Unchanged generated bridge files retain their timestamps.

Windows host linking uses an MSVC response file for the unchanged linker options,
object list and libraries, avoiding the process command-line limit in long
worktree paths.

Keep ordinary shared macros on one line when possible. A continued macro
activates the conservative line-splicing safeguard for the whole scanned
header and disables host reuse. Batch22 folded two such macros into equivalent
single lines; actual consecutive builds then reused the same verified library
path, hash and timestamp on Windows and Linux. The safeguard remains intact.

PS1 builds preprocess every function, then reuse compilation/assembly/linking only
when the preprocessed bytes, complete linker script, selected tool contents and
settings agree. Every hit still passes ELF ownership, raw code and read-only-data
validation. These caches do not store an accepted progress decision.

Force fresh builds when reviewing a batch:

```sh
python tools/build_host.py --no-cache
python tools/matching.py --no-cache
python tools/matching.py --verify
```

`--verify` always rebuilds PS1 C without cache reuse, including in CI, and checks
the committed report without original game inputs. Host `--no-cache` produces a
separate library so an already loaded Windows DLL never needs overwriting.

Local measurements with 58 reconstructed routines on this workstation:

| Operation | Cold / before | Warm / after |
| --- | ---: | ---: |
| PS1 compilation stage | 39.59 s | 19.39 s |
| Default host library | 2.52 s | 0.73 s |
| Complete indexed source-policy check | 21.47 s | 0.54 s |

The source-policy checker batches Git object reads while retaining every path,
size and content check. These timings describe those individual steps; original
instruction execution and other test work still take time.

## Integration and publication

Publish each coherent, accepted retail batch promptly, even a single routine.
Do not wait for unrelated candidates, blocked overlays, peer replies or optional
counterpart sweeps. Workers can prepare independent packages while the sole
integrator completes the required retail checks and source-only push. Reuse
unchanged content-authenticated evidence without repeating historical audits;
regenerate the tracker for publication, not each compiler experiment.

Before publication:

1. Review each handoff and merge the ABI, globals, structures, guest dispatch and
   test profiles. Run focused tests while resolving integration issues.
2. Regenerate the provisional entry inventory when entries or function bounds
   change (`python tools/inventory_functions.py` with local research inputs).
   Regenerate the genuine report from the frozen code/configuration with
   `python tools/matching.py --no-cache` before the full tests: the suite validates
   that report against the current entry scope and rejects stale reports.
3. Run focused host regressions for changed routines and affected callers on
   Windows and Linux. Reuse unchanged content-authenticated profiles and escalate
   to broader suites when the change or targeted results require them. Keep
   original-code comparisons separate from hooked dependency contracts; optional
   exhaustive all-image sweeps must not delay accepted retail publication.
4. After recording validation metadata, refresh the report if its source digest
   changed (normal cached compilation still revalidates linked bytes). Then run
   `python tools/matching.py --verify` for the clean ROM-free gate. Review exact
   byte totals, generated rodata and the unchanged coverage denominator.
5. Stage authored sources, tools, metadata and documentation. Run
   `python tools/check_repo.py --staged`, review the staged diff, commit and push.
   Original inputs and generated libraries/objects remain ignored locally.

GitHub Actions repeats the source policy, host tests and fresh PS1 verification
before publishing the ByteMatch report artifact. A probe score, a cache hit or a
valid handoff alone never increases reported progress.

## Plan integration batches

Run the read-only planner on explicit worker handoffs:

```sh
python tools/matching_batch.py local/agents/worker/one/handoff.json local/agents/worker/two/handoff.json > local/batch-plan.json
```

It validates source/proof artifact hashes with the existing handoff checker,
excludes already configured functions and blocks overlapping/name-conflicting
claims across workers. Pending behavior/dispatch or nonmatching PS1 work remains
outside the review batches. Whole related packages stay together, with at most
20 new functions per batch by default. Larger packages need an explicit limit
or a reviewed smaller handoff. Known explicit dependency contracts remain visible.

Planning targets the retail-1.0 report only. The unit comes from config.version;
the historical dot-to-underscore spelling in some handoffs is accepted as an
explicit alias. Prototype proof records are validated by the handoff checker but
are not compared against retail addresses by this planner or required for a
retail-only handoff. Preserve any supplied nonmatches as diagnostics, without
making an optional prototype result a retail acceptance condition.

Data/dependency symbol disagreements across packages or the current configuration
block batching, as do bindings into another function identity. Compatible data
view overlaps and differing view extents remain explicit `binding_reviews`:
resolve shared ownership, aliasing and backing extent during review before merging.

The shared conftest namespace also gets a static duplicate-fixture check. Repeat
`--fixtures path/to/conftest.py` to check other explicit namespaces. This checks
top-level `@pytest.fixture` declarations and explicit literal `name=` aliases;
it does not resolve plugins, imported aliases or conditional/dynamic definitions.
Ordinary pytest collection still remains required.

`configured` means the target name, span and fingerprint are already in the
matching configuration. It does not establish that a proposed header, API or
behavior fix has already been merged; review such updates separately.

The output includes focused-check commands for after shared integration and one
set of publication gates for each batch, with report generation before the tests
that validate its current scope. Run the affected host regressions on Windows and
Linux once the batch sources are frozen. During editing, use focused checks and
compiler probes; their selection still needs review for indirect callees and
fixture dependencies. This avoids repeatedly running the full suites or updating
ByteMatch for every source variation.

This planner does not execute handoff commands, merge source, certify a handoff's
semantic claims or award matching bytes. Private inputs, drafts and generated
objects remain ignored. Review dependency composition and original behavior,
then regenerate the genuine report and pass the fresh ROM-free gate.

## Automated drafting and bounded compiler search

[Leaf drafting](LEAF_DRAFTS.md) ranks local return-bounded discovery hints, emits
strict-template or m2c C drafts and optionally probes them with the pinned PS1
toolchain. Explicitly exclude functions claimed by other workers. Generated
assembly, C, compiler outputs and original inputs stay under ignored local paths.
The optional m2c dependency needs explicit pinned bootstrap; pure templates and
ordinary tests do not download it.

[Bounded permutation searches](permuter-matching.md) try ordinary C variations
with explicit trial/time limits. Every compiled result has a raw code/rodata
comparison separate from its heuristic score. A measured 64-mutation experiment
took 48.45 seconds; the lowest-score candidate failed an overlap case. Review
behavior before choosing source changes.

Work related routines together using independently established call relationships
and shared layouts. One exact function can guide compiler recipes and types for
its neighbors, without establishing their original file ownership or flags.
The reviewed NPC queue demonstrated two whole packages containing nine functions
and340 target bytes. Those functions were subsequently integrated in batch21;
new queue entries remain candidates until reviewed and verified.

After a draft passes identity, bounds, ABI and behavior review, prepare a normal
handoff and use the batch planner above. Freeze each integrated batch, run its
full host gates once, regenerate the genuine report and verify a fresh PS1 build.
No drafting or search command edits matching progress, stages files or pushes Git.
