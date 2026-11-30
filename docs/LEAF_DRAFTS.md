# Drafting leaf candidates

This workflow generates review candidates and initial C drafts from private game
inputs. It never updates the matching configuration, handoffs, progress report,
Git index, or remote repository. A raw-equal draft still needs independent
identity, function-boundary, ABI, native/guest, ownership, and dependency review.

The [upstream m2c project](https://github.com/matt-kempster/m2c) is installed at an
explicit pinned revision under ignored `local/toolchain/`. Its source is not
vendored into this repository. The adapter uses the exercised `mipsel-gcc-c`
target, text-only GNU assembly, deterministic variable names, and `--no-cache`.
It supplies no original data sections or data initializers. Inferred `arg0`,
types, and offset/address labels are authored draft labels, not recovered original
variable names or structures. Upstream m2c is GPL-3.0-only; keep its separate
license with its local installation.

Run these commands from the repository root:

```powershell
# Pure templates need only Python and our existing extracted/comparison inputs.
python tools/draft_leaf_candidates.py --rank-only --out local/drafts/rank-001
python tools/draft_leaf_candidates.py --backend template --limit 10 --out local/drafts/template-001

# Explicit optional dependency installation. Ordinary tests/runs never download.
python tools/bootstrap_m2c.py --install
python tools/bootstrap_m2c.py  # verify installed revision/dependencies only

# Select named examples and verify ordinary compiled C using existing PS1 tools.
python tools/draft_leaf_candidates.py --backend both --name SetMIDIVolPan --name GetVideoMode --name SetNextTickAllowMsgLongText --out local/drafts/selected-001 --probe
```

On Windows, `--probe` delegates to the existing WSL distribution through
`bootstrap_matching.linux_run`; it does not bootstrap the PS1 toolchain. Pinned
GCC 2.7.2 CDK/PSX and ASPSX 2.77 through maspsx must already exist. On Linux it
runs directly. The probe uses the shared maspsx metadata adapter, preserving the
existing matching workflow's extern-size handling. m2c itself was exercised on both Windows Python 3.14 and WSL
Python 3.12. A missing or modified m2c install yields an explicit unavailable
status while template generation remains usable. Use a fresh output directory
when changing source, tool versions, platform, or selection; existing different
authored/generated text is never overwritten.

The source checkout is revision-qualified (`local/toolchain/m2c-<revision>`).
Bootstrap pins local `core.autocrlf=false` and `core.eol=lf` before checkout;
it never edits global/user Git configuration or resets an existing dirty tree.
This matters when Windows and WSL share an install: a checkout affected by
Windows' global CRLF conversion was correctly refused by Linux. It was retained
and a fresh LF checkout passed both hosts. Dependency contents are compared with
the hash-pinned wheel before a receipt can be created.

Discovery defaults to `analysis/comparison/core_code_matches.csv`, produced by
the existing `tools/compare_builds.py` workflow. It accepts a small documented
set of comparison *candidate* statuses, bounded spans (8..96 bytes), one name,
return-bounded code with zero-only trailing padding, and no direct/JALR calls.
An optional `--queue local/leaf_queue.json` consumes an existing discovery queue.
Inputs are hashes/addresses/symbol hints, not proof of retail identity. In
particular a MAP interval can include padding or alternate entry points.

Every original executable and candidate range is hash checked before drafting.
Known matched function names and **any overlapping configured function span**
are excluded, including apparent interior subentries. Use repeated `--exclude
Name` for agent claims; claims are recorded in the manifest and never guessed
from another agent's working directory. `--name` restricts generation to those
names. Default selection ranks high-scoring strict templates first; `--limit`
is bounded to 1..20. Neither ranking nor comparison status provides progress.

The strict templates model R3000 delayed loads, the return delay slot, integer
wrap, sequential memory operations, and signed byte/halfword reads. They cover
simple scalar getters/setters, pointer chains, masks, and small constant returns.
They refuse calls/branches, COP/GTE/syscall/HI-LO operations, unknown operands,
saved-register changes, unused memory reads, non-RAM/MMIO addresses, unaligned
accesses, code writes inside the known text scope, and broad/computed effects.
Some legitimate functions need manual context and will be refused. Refusal is
recorded, never worked around with instruction replacement or original bytes.

Generated strict-template C declares load temporaries at function entry for the
pinned C89 compiler. Reads and writes retain their original effect order;
moving a declaration does not move a memory read or establish alias/ABI safety.

m2c is a complementary initial-C backend for supported instructions, including
conditional setters. Its decoder/formatter supports only a documented subset
of integer MIPS and rejects unrecognized instructions. All assembly emitted by
the adapter is text-only; data/include directives are rejected. Absolute/GP
labels and ordinary C are drafts; numerical dependencies, source ownership and
return ABI remain unverified. m2c failure or an old-GCC compile failure stays
visible in private diagnostics. There is no helper stub that fabricates success.

`drafts.json` contains ranked hints, exclusions/refusals, executable/input/source
hashes, bindings, and generated relative paths. `raw_probe.json` contains fresh
full-function linked-byte comparisons for each compiler/backend, including size,
hashes and flags. The probe does not normalize relocations or reuse old reports.
It requires the named ELF function at the requested entry, rejects allocated
writable sections and undeclared generated read-only data, and creates entirely
fresh per-compiler output directories. Existing child symlinks cannot be followed
by compiler/linker output writes. Artifact validation failures stay explicit.
`raw_equal_draft` means only equality at the selected retail address/size;
`raw_different_draft` and `failed` remain explicit. Every result has
`progress_credit: 0`; native and guest behavior are `not_tested`.

All generated C, original-function assembly, preprocessed files, objects,
executables, compiler diagnostics, and discovery manifests stay under resolved
ignored `local/`. Path traversal and symlink escapes are refused. **Do not stage
or promote a whole output directory.** Reconstruct and review an authored source
body and field declarations, independently verify counterpart/boundaries/ABI,
write meaningful original-vs-C tests, then create a normal reviewed matching
handoff. The existing handoff validator and integration planner own that later
stage; this tool does not duplicate or bypass them.

Hermetic tests use authored synthetic instruction encodings and mocked tool
invocation, with no original fixtures, PS1 compiler, m2c, or network dependency:

```powershell
python -m pytest -q -p no:cacheprovider tests/test_leaf_automation.py
```

The separately executed private trial used four retail hints: GetVideoMode,
SetMIDIVolPan, EGSDisplayRegisterFaceCollisionAnim, and
SetNextTickAllowMsgLongText. Default CSV discovery found 151 bounded hints;
configured-span/name exclusions removed 33 and explicit concurrent-agent
claims removed three, leaving 115 ranked hints and 14 strict-template candidates.
Four selected functions produced seven drafts and 14 compiler comparisons.
Thirteen were raw equal; the CDK template form of the face-collision registration
setter differed while PSX matched. Both m2c profiles matched all four examples.
The conditional text setter was rejected by strict templates and generated by
m2c. The drafting trial itself established no identity/ABI, native/guest or
prototype validation and added no matching credit. The four routines were later
independently reviewed and integrated in batch21.
The fresh LF installation repeated all 14 comparisons on Windows and Linux.
Hermetic tests passed 71 cases plus two unavailable-symlink-privilege skips on
Windows and all 73 cases on Linux.
