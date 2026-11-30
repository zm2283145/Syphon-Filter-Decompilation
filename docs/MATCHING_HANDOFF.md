# Matching handoff version1

A handoff records an authored reconstruction and its evidence in one reviewable JSON manifest. The checker validates file integrity, metadata consistency and the scope of each claim. The [matching workflow](MATCHING_WORKFLOW.md) supplies execution checks and cache policy.

The checker is tools/check_matching_handoff.py; its schema is config/matching_handoff.schema.json. It needs Python3.9+ and its standard library. It reads metadata and declared text files, prints a result, and returns an exit code. Test/build commands in a manifest are informational strings and are never executed.

## Use

Place handoff.json in the agent's package with relative artifact paths:

```sh
python tools/check_matching_handoff.py local/agents/task/handoff.json
python tools/check_matching_handoff.py local/agents/task/handoff.json --json
```

For a detached manifest, select its artifact root explicitly:

```sh
python tools/check_matching_handoff.py local/review/handoff.json --package-root local/agents/task --json
```

Host, guest and dispatch comparisons are recorded separately from exact compiled bytes and hooked SDK/GTE numerics. Original inputs and generated binaries stay outside the declared authored artifacts.

Exit0 means the handoff is structurally consistent, including any honest pending/failed statuses. Exit2 means invalid metadata, unsafe/unavailable artifacts or contradictory claims. JSON output separates exact/nonmatching/pending PS1 variants, native/guest/dispatch passes and math-hooked functions. A valid handoff is review input; integration acceptance remains in the existing build workflow.

## Required record shape

| Area | Record |
| --- | --- |
| schema_version | Integer1; future versions require an explicit checker/schema update |
| package | Stable id, binary unit and concise description |
| artifacts | Relative path, role, declared authored provenance and exact file SHA256 |
| functions | Identity, PS1 version states, native/guest/dispatch/GTE states, dependencies, proven/unknown knowledge and limitations |
| unverified_dependencies | Named call/math/GTE contracts, per-version addresses and authored hook source |
| data | Named or authored data views, bindings, extent status and notes |
| gp | Per-version bound/pending/inapplicable GP context |
| tests | Platform, explicit status, scope, exact command, counts/evidence and limitations |
| limitations | Package-wide boundaries that matter to review |

Empty arrays explicitly describe absent dependencies, data, GP contexts or tests. Optional build_context describes assembler/linker settings. Optional executables records whole-input hashes as metadata; original inputs remain outside the package.

Keep one selected compiler record per function/version. Alternate successful/failed compiler attempts belong in the referenced proof report. Function/version addresses are scoped by package.unit, with optional unit overrides for independent overlays. Overlapping reported function spans inside the same unit/version are rejected. Represent aliases on one identity instead of counting the same entry twice.

## Independent status fields

Each function needs native, guest, dispatch and gte status objects even when work is pending. Its ps1 list may contain only available retail information; prototype information is optional. A known unavailable prototype can be recorded explicitly with status not_available and no invented address/hash.

| Claim | States and required evidence |
| --- | --- |
| PS1 | exact, not_exact, identified, pending, not_available |
| Native/guest/dispatch | passed, failed, pending, not_applicable |
| GTE/numerics | hooked, verified, not_tested, not_applicable |

An exact PS1 record requires address, target size, compiled/target SHA256, compiler id, ordered compiler flags, proof kind and proof file. The two hashes and sizes must agree. Current pinned compiler ids are gcc-2.7.2-cdk and gcc-2.7.2-psx; unknown ids are rejected. Record the actual complete flags, including reviewed per-function extras. The checker does not infer or reorder flags.

proof=linked_bytes refers to the linked comparison report. proof=identical_executable also names same_as_variant; the base must be exact, code metadata must agree, and both complete executable metadata hashes must match. Hash equality is a recorded claim backed by the referenced report; the checker does not load original executables or recompile code.

A passed native/guest/dispatch claim references a source/dispatch artifact and passed test ids scoped to that path. Exact linked bytes alone do not establish a host or guest comparison. A passed numerical GTE claim needs tests explicitly scoped gte_numeric. Unverified math/GTE hooks, including those reached through verified_calls, cannot establish that claim. Use hooked while the caller comparison depends on authored numerical responses.

Bindings for an exact variant must be bound or explicitly not_applicable for version-conditional dependencies. Pending bindings remain valid on pending work. A PS1-only handoff may leave hook source absent while host/guest/numerical work is pending; tested or hooked claims require their authored support artifact. verified_calls identifies real package callees with corresponding exact variants. An explicitly hooked edge may point to a package function's own entry under its canonical name, which supports separate caller-contract profiles; an interior/wrong-name binding is rejected.

## Identity and source knowledge

identity.original_name_status is confirmed, inferred or unknown. Confirmed/inferred records include original_name and concise evidence. Evidence should identify the MAP source, paired caller, validated boundaries or other independent correspondence that supports the claim. Tiny code-shape similarity alone should stay an inference until corroborated.

Every function includes knowledge.proven and knowledge.unknown. Record original file/type/member/local names as unknown when only offsets and behavior are recovered. An authored name is useful without being an original identifier. An authored partial view is useful without proving the original object boundary.

Artifact ownership is declared as authored or upstream_authored. This describes the provenance being handed off for review. The field does not establish provenance by itself. Record data extents as proven, authored_view or unknown; proven_bytes may document the observed subset of a larger authored view. SDK example gEGSIdentityMatrix has a32B host view but only18B read by the recovered caller.

## Artifact rules

Every file referenced by a function, proof, test or hook must appear in artifacts with its own SHA256. Paths use forward slashes and stay inside the selected package root after resolving links. Absolute paths, drive/UNC forms, backslashes, parent traversal, alternate data streams and escaping links are rejected. Missing/nonregular files, aliased duplicate files and stale hashes are rejected.

Declared artifacts must be UTF-8 text from the allowed source/header/snippet/test/metadata/document formats, including authored INI configuration and JUnit XML evidence. C/header/guest/dispatch roles have compatible filename checks. Referenced binaries, original image/executable/map/symbol files, original-input directories, NUL/control-byte data and recognized binary signatures are rejected. The checker streams artifact hashes and text checks; it does not load large binaries into memory. Manifest/schema JSON metadata is bounded to8MiB. XML is treated as text and no entities are parsed or fetched.

Generated objects, DLLs/ELFs, local game inputs and unrelated scratch files may remain ignored beside a package; only declared handoff artifacts are inspected. Package commands and external schema URLs are never run or fetched. A text file's origin still requires source review; filename/content guards are not a provenance proof.

## Partial example

This is a valid shape for work that has not yet produced a matching source or comparison. It requires no fabricated prototype, host/guest path or GTE result:

```json
{
  "schema_version": 1,
  "package": {"id": "camera-leaf", "unit": "SCUS_942.40_MAIN", "description": "Identity investigation."},
  "artifacts": [],
  "functions": [{
    "name": "sub_80012340",
    "identity": {"original_name_status": "unknown", "evidence": []},
    "ps1": [{"variant": "retail-1.0", "status": "pending"}],
    "native": {"status": "pending"},
    "guest": {"status": "pending"},
    "dispatch": {"status": "pending"},
    "gte": {"status": "not_tested"},
    "unverified_dependencies": [],
    "knowledge": {"proven": [], "unknown": ["Original name, boundary and declaration."]},
    "limitations": ["No exactness or behavior claim yet."]
  }],
  "unverified_dependencies": [], "data": [], "gp": [], "tests": [], "limitations": []
}
```

For a completed package, add source/header/guest/dispatch paths, compiler-specific hashes, explicit SDK contracts, GP/data bindings, platform test commands and padding/profile limitations.

## Integration and validation

Run `python -m pytest tests/test_matching_handoff.py -q`. No test invokes a compiler or reads original game inputs. The optional reference-library schema check skips when jsonschema is absent; runtime validation has no such dependency. The checker implements the published schema's keyword set and rejects new unsupported constraints; compiler pins also require a code update, so editing the schema alone cannot silently relax them.

The handoff standard complements the root batch/focused-selection workflow. Root owns cache keys, compiling selected bodies, running scoped comparisons, broad regression gates and tracker/report updates. This checker writes no cache or generated project files and changes no exactness requirements.
