# Bounded PS1 candidate searches

`tools/permute_matching.py` generates ordinary C suggestions with a pinned local
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) checkout. It
uses the project's reviewed compiler flags, original-executable fingerprints,
symbol bindings and PS1 linker script. Each candidate goes through the pinned
GCC → ASPSX2.77/maspsx → link pipeline. Its bounded function bytes and any declared
read-only data are checked independently of the permuter's heuristic score.

This is a suggestion tool. It never stages files, replaces shared source,
updates a matching report or chooses a candidate for integration. A lower score
does not establish correct behavior. Generated types, temporary variables and
casts require the same alias, overflow and trap review as handwritten changes.

## Install explicitly in WSL

On this Windows project, run the tool inside Ubuntu-24.04:

```powershell
wsl -d Ubuntu-24.04 -- bash -lc 'cd /mnt/d/Claude/SF1/Syphon-Filter-Decompilation && python3 tools/permute_matching.py bootstrap'
```

Bootstrap fetches upstream commit
`860b6d95b5350c2677c89b0c195c7bf3bb6bad0b` and installs the small pure-Python
`toml==0.10.2` wheel into ignored `local/toolchain/decomp-permuter/`. The wheel's
SHA256 is `806143ae5bfb6a3c6e736a764057db0e6a0e05e338b5630894a5f779cabb4f9b`.
The parser is vendored by upstream. No global pip install, network workers,
Docker, PyNaCl or optional Levenshtein extension is needed. Searches never
download or bootstrap implicitly. Commit, tracked checkout changes and installed
dependency file hashes are checked before use.

The existing project PS1 toolchain must already be installed. Its compiler and
assembler pins remain in `config/matching_toolchain.json`; this tool reuses
`probe_matching.verify_pinned_tools`. System `cpp`, `mipsel-linux-gnu-ld` and
`mipsel-linux-gnu-objdump` are required. Their versions are recorded on export;
objdump supplies an advisory score and is not the raw matching authority.

Use WSL bootstrap rather than a Windows-created Git checkout: differing CRLF
checkout settings can make WSL Git report every tracked file as modified. The
tool rejects that state instead of silently rewriting the checkout.

## Run a finite search

An existing small recovered function is a useful installation sanity check:

```powershell
wsl -d Ubuntu-24.04 -- bash -lc 'cd /mnt/d/Claude/SF1/Syphon-Filter-Decompilation && python3 tools/permute_matching.py run CameraGetDisplay --iterations 16 --seconds 20 --out permuter-camera-sanity'
```

The default input is the shared native source/header selected by
`probe_matching`. For work on a new or nonmatching body, supply your ignored C
candidate, header and reviewed matching configuration:

```sh
python3 tools/permute_matching.py run FunctionName \
  --candidate local/candidates/function.c --header local/candidates/function.h \
  --config local/candidates/matching.json \
  --compiler gcc-2.7.2-cdk --iterations 100 --seconds 60 \
  --mutations 3 --seed 1234 --out permuter-function-1
```

The configuration must identify the real target and any external bindings.
Selection and validation are delegated to the shared probe; do not invent
addresses to make candidates link. `--compiler` can select either pinned GCC
version. Compiler and assembler flags stay fixed throughout a run, including
reviewed per-function flags from the configuration. Prototype and both retail
build selections are available through `--build`.

`--iterations` bounds generated candidates; one additional baseline is compiled.
The source cache skips repeated generated text. `--seconds` bounds search work;
export/setup is separate. Each external build stage has a timeout of at most
20 seconds or the remaining search budget. A supervisor also enforces a hard
worker limit of search seconds plus three seconds and cleans up the dedicated
job group. Both limits are finite by default. The first version uses one local
worker and random AST mutations; it does not expose upstream's distributed mode
or manual `PERM_*` enumeration. Padding, fabricated-access, external-signature,
function-signature and statement-removal passes are disabled.

## Inspect results

All original-derived and compiled artifacts stay under a fresh ignored
`local/probes/<run-name>/` directory:

- `request.json`: original hash, target address/size/hash, fixed flags, pinning,
  configuration/linker fingerprints, input source hash and limits.
- `base.c`, `context.h`, `function.ld`, `target.o`: verified search context.
- `trials/*/candidate.c`, `.s`, `.o`, `.elf`, stage logs and `compile.json`:
  every compiled suggestion, including failed builds.
- `results.json`: atomic progress and final results, seeds, heuristic scores,
  raw hashes, word differences, read-only-data status, elapsed time and counts.

`raw_exact_candidates` includes an already matching baseline if present;
`raw_exact_baseline` makes that explicit. These are candidate counts, not newly
decompiled functions. `minimum_heuristic_score` is only a metric. No lowest-score
source is copied into a preferred or promoted output.

The scorer receives function-only ELF containers made from the unchanged target
or compiled function bytes. This avoids unrelated functions and trailing section
alignment affecting its search score. The real linked ELF remains the raw-byte
and read-only-data authority. No instruction, register, delay slot or target byte
is patched or rewritten. Unexpected writable/undeclared read-only sections,
unresolved dependencies and changed exported target bytes fail closed.

`export` writes the same verified context without searching. It also provides
the [upstream input-directory interface](https://github.com/simonlindholm/decomp-permuter/blob/860b6d95b5350c2677c89b0c195c7bf3bb6bad0b/USAGE.md):
`base.c`, `target.o`, `compile.sh` and `settings.toml`. The compile wrapper accepts
`input.c -o output.o` within that ignored run directory and supports repeated
invocations without output collisions. For upstream programs using temporary
files, set `TMPDIR` to the run's `tmp/` directory. The upstream CLI itself has no
general finite iteration limit; use this tool's `run` for bounded searches.

## Measured PS1 experiment

These measurements came from WSL on this project drive while other validation
was running; they are not isolated maximum-throughput benchmarks.

| Operation | Observed result |
|---|---|
| Fresh local Git/wheel bootstrap | 9.89 seconds |
| Verified search setup, first smoke run | 3.92 seconds |
| 16 TransposeMatrix mutations plus baseline | 11.68 seconds; 17 valid compilations |
| 64 mutations plus baseline | 48.45 seconds; 65 attempts, 60 valid, 5 failed |
| Median compiler/link/extraction cost in 64 run | 0.67 seconds per attempt |
| Median stage costs | cc1 0.128 s; maspsx 0.427 s; ld 0.073 s |
| One-second search budget | Stopped at 1.04 seconds of search work |
| Second pinned PSX compiler | Baseline plus four mutations completed |
| Default shared CameraGetDisplay source/header | Baseline plus two mutations completed; known baseline remained exact |

`TransposeMatrix` produced 32 unique compiled hashes and **zero raw exact
matches**. Its heuristic score improved from 310 to 285, but that lowest-scoring
candidate failed an authored partial-overlap case at destination = source − 8.
Across 16 authored arenas and 19 aligned overlap layouts, 19 of the 32 unique
variants failed behavior comparisons; 13 passed that bounded corpus. This does
not prove those 13 correct for every input.

An independent authored `jr ra; nop` fixture with an extra trailing NOP received
upstream score zero while its raw size and bytes differed. The adapter rejects
that as `heuristic_zero_not_raw_match`. Upstream's
[normalization code](https://github.com/simonlindholm/decomp-permuter/blob/860b6d95b5350c2677c89b0c195c7bf3bb6bad0b/src/objdump.py)
is a search heuristic; raw equality and focused behavioral validation remain
separate requirements. No new matching credit came from these experiments.

## Tests and limitations

`tests/test_permute_matching.py` uses authored fixtures and mocked compiler/tool
pipelines. Normal pytest never clones, downloads dependencies, invokes a real
PS1 compiler or starts a large search. Actual-tool experiments are explicit CLI
runs. Windows unit tests cover portable logic; Linux covers the symlink check
and is required for the CLI and compiler processes.

The pinned parser and old compiler may reject some C extensions or generated
types; failed candidates are retained and reported. Mutation does not certify
aliasing, signed overflow, arithmetic traps, unwritten padding or SDK/GTE
contracts. The tool does not reconstruct declarations/macros back into the
original shared source, validate a production port or update progress. Review
the generated C and use the project's focused original/native/guest/dispatch
checks before authoring an integration change.
