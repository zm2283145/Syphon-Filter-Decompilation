# One-function compiler probes

Run `tools/probe_matching.py` for one-function comparisons. The tool is analysis
only: it never stages
reports, edits source/configuration, updates progress, bootstraps tools,
downloads inputs, exports original target bytes, or promotes matches.

Run once inside Linux/WSL from the repository root. All requested trials
share one preprocessed C snapshot in that invocation. Existing pinned GCC
archives/cc1 and the clean pinned maspsx checkout are checked read-only.
System cpp and MIPS binutils must already be installed.

## Quick comparisons

Compare the named native body from `src/main` or `src/overlays` with both pinned compilers:

```
python3 tools/probe_matching.py sub_80018A70
```

Use a private authored candidate/header without changing shared files:

```
python3 tools/probe_matching.py CandidateName \
  --candidate local/candidates/candidate.c \
  --header local/candidates/candidate_types.h \
  --address 0x8001902C --size 452
```

For an unconfigured target, address and size must be explicit. The executable
must match its full reviewed fingerprint, every original range is checked,
and an optional --target-sha256 can assert an additional function fingerprint.
A target override is exploratory evidence and never changes matching metadata.
Only the named function body is compiled; put required declarations/inline
helpers in the selected header and reviewed external bindings in configuration.

The default header is include/sf/recovered.h. The selected header and body
are snapshotted; the report records their hashes and the actual preprocessed
input hash shared by every trial. Other functions in a candidate file are
not silently linked or treated as recovered code.

Choose compilers/settings directly:

```
python3 tools/probe_matching.py CameraGetDisplay \
  --compiler gcc-2.7.2-cdk --compiler gcc-2.7.2-psx \
  --compiler-extra=-mmips-as --assembler-flag=--expand-div
```

The equals form is necessary for option values beginning with a dash.
Compiler extras use matching.compiler_flags_for, the same policy as the
matching build (currently the reviewed -mmips-as extra). Function-configured
compiler_extra_flags are inherited when no override is supplied. Reviewed
assembler flags are -G0, -G8, --dont-force-G0 and --expand-div. Function
assembler_flags are inherited unless overridden; --clear-assembler-flags
explicitly clears them. Conflicting/duplicate/unknown flags are rejected.
No shell command strings or arbitrary output-writing compiler flags are accepted.

## Trial matrices

`config/matching_probe_trials.json` supplies the usual four compiler trials.
It inherits assembler settings from the selected function. A private matrix can
override them using the same schema:

```
{
  "schema_version": 1,
  "trials": [
    {"id":"cdk-default","compiler":"gcc-2.7.2-cdk",
     "compiler_extra_flags":[],"assembler_flags":[]},
    {"id":"psx-mips-as","compiler":"gcc-2.7.2-psx",
     "compiler_extra_flags":["-mmips-as"],"assembler_flags":["--expand-div"]}
  ]
}
```

```
python3 tools/probe_matching.py CameraGetDisplay --matrix local/trials.json
```

Omitted flag fields inherit the selected function's reviewed settings;
explicit empty lists clear them. Trial ids must be unique safe path components.
Matrices cannot be combined with per-trial CLI overrides. The compiler list
is restricted to the two supported pinned CDK/PSX toolchains.

For Windows PowerShell, launch the entire comparison in one WSL invocation:

```
wsl -d Ubuntu-24.04 --cd D:\Claude\SF1\Syphon-Filter-Decompilation --exec python3 tools/probe_matching.py CameraGetDisplay --matrix config/matching_probe_trials.json
```

The CLI itself deliberately requires Linux/WSL; mocked unit tests remain
portable and require neither game files nor installed historical tools.

## Originals, bindings and read-only data

Default input is the local retail1.0 SCUS executable. --build retail-1.1 or
--build prototype-1998-11-11 selects the corresponding local input. --exe
allows another path to the hash-checked input; --exe-sha256 supplies an explicit
reviewed whole-input fingerprint when needed. Existing configured code/table
fingerprints are checked before compilation. Configured GP must agree with
the executable startup.

Named function/global/GP bindings come from current configuration. Prototype
bindings use only explicit prototype fields or the authored recovered-function
manifest; missing identities are omitted and reported, not shifted by a guessed
constant. A needed missing binding therefore fails at link time. Prototype GP
requires an explicit prototype_global_pointer. The shared configured research
code bounds are retained unless prototype_text_start/prototype_text_end_exclusive
are explicitly supplied in configuration; they are not widened to the whole
loaded image, which also contains pre-code tables. --config can select a
private reviewed configuration without editing the shared one.

Generated rodata needs its existing configured slot or all three explicit
overrides together:

```
--rodata-address 0x80010178 --rodata-size 32 --rodata-sha256 REVIEWED_SHA256
```

Original table bytes are fingerprint-checked. The linker uses the exact
declared slot and SUBALIGN(4). A code match with missing/different rodata is
not exact. Undeclared/unsupported read-only sections, writable emitted data,
undefined/absolute/moved function symbols and malformed artifacts fail closed.
The tool does not supply original data arrays to force a match.

When generated data differs by version, a reviewed function entry may declare
`prototype_rodata` as a separate address/size/hash object, or explicit `null`
when the prototype emits none (for example an absent assertion filename).
This cannot be combined with the older nested prototype address/hash fields.
Explicit absence still rejects any allocated read-only data generated by the
candidate; it does not bypass the data check.

## Outputs and interpretation

Every run creates a fresh ignored local/probes/NAME-TIMESTAMP directory.
--out tuning/run01 selects a fresh relative name beneath local/probes.
Existing outputs, traversal and symlink redirection are rejected. Compiler
inputs, candidate assembly/objects/ELFs and logs remain there. No original
target binary/ELF is written.

results.json schema1 records input/source/header/preprocessed hashes, reviewed
bindings/script identity, actual pinned tool hashes, trial settings, raw code
and rodata hashes, size differences, position-aligned instruction-word mismatch
offsets and scores. It never includes original instruction values/byte arrays.
complete is false in intermediate snapshots and true after all requested trials
have finished. Individual compile/link failures are retained while other trials
continue; a preprocessing failure marks all trials failed without invoking them.

The word score is equal32-bit words at fixed offsets divided by the larger
word count. Missing/extra words count as differences. It is a debugging aid,
not semantic equivalence, objdiff's fuzzy score or decompilation progress.
EXACT requires full raw code equality and any required rodata equality.

Exit0 means comparisons completed, including ordinary nonmatches. Exit1 means
at least one failed/invalid trial. Invalid inputs/tool pins fail before compilation
with CLI exit2. No exit status stages/promotes anything. After reviewing an edit,
the separate check_matching_change.py can select affected function/caller tests;
normal full-batch validation and report handling remain explicit root workflows.

## Tests

```
python -m pytest tests/test_probe_matching.py -q
```

Tests use independently authored PS-X/ELF/word fixtures and a mocked build
pipeline. They cover body/header selection, shared preprocessing, compiler
settings/inheritance, pin checks, named/global/GP/prototype bindings, immutable
inputs/progress/index, output confinement, raw word scores, staged failures,
strict rodata handling and formatting. They require no game binaries or compiler
installations. A Windows symlink-permission test may skip; Linux exercises it.

Probes use the same `tools/maspsx_adapter.py` as the matching worker and record
its SHA256 alongside the unchanged pinned maspsx commit. The adapter supplies
eligible external-symbol sizes for GP/load-delay decisions; it never patches
target instructions. Its independent real-tool regressions run with:

```sh
python -m pytest tests/test_maspsx_adapter.py -q
```

These tests require the bootstrapped Linux MIPS tools, but no game inputs. They
skip before bootstrap; CI explicitly runs them again after matching verification.
