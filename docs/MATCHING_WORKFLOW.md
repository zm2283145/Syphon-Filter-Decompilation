# Matching workflow

Keep editing iterations small and integrate related ready functions in batches.
Three matching workers prepare separate ignored packages; the main worker owns
shared headers, adapters, build profiles, progress metadata and publication.

## Editing a function

1. Recover its boundary, original identity, calling convention and dependencies
   from independently checked executable/MAP evidence. Record unknown names and
   hooked math explicitly.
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

Aim for 10-20 related, fully prepared routines per integration batch. A correctness
fix or dependency bottleneck can justify a smaller batch. Workers should continue
preparing independent packages while the main worker integrates the ready queue.
Avoid repeatedly regenerating the tracker for each compiler experiment.

Before publication:

1. Review each handoff and merge the ABI, globals, structures, guest dispatch and
   test profiles. Run focused tests while resolving integration issues.
2. Run the full host suite on Windows and Linux. Force fresh host builds for the
   profiles touched by the batch; cached unchanged profiles may be reused during
   development. Keep original-code comparison results separate from hooked
   dependency contracts.
3. Regenerate the genuine objdiff report after the source, tools and configuration
   are final (`python tools/matching.py --no-cache`). Then run
   `python tools/matching.py --verify` for the clean ROM-free gate. Review exact
   byte totals, generated rodata and the unchanged coverage denominator.
4. Stage authored sources, tools, metadata and documentation. Run
   `python tools/check_repo.py --staged`, review the staged diff, commit and push.
   Original inputs and generated libraries/objects remain ignored locally.

GitHub Actions repeats the source policy, host tests and fresh PS1 verification
before publishing the ByteMatch report artifact. A probe score, a cache hit or a
valid handoff alone never increases reported progress.
