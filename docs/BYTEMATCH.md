# ByteMatch connection

Project: [Syphon Filter Decompilation](https://bytematch.dev/zm2283145/Syphon-Filter-Decompilation).
The owner registered it. CI publishes **SCUS_942.40_MAIN_report**, containing
`report.json` and the optional `functional.json`. Only successful default-branch
push runs become history, per the [official guide](https://bytematch.dev/docs/getting-started).

## Coverage

`SCUS_942.40_MAIN` covers the shared supplied retail executable's main core
`.text`, from `0x8001457C` to `0x801028A4` exclusive: 975,656 bytes. Unknown
code ranges remain in the denominator. Overlays, startup before this core,
and data are outside the version's scope. This is not whole-game completion.
Boundary evidence and hashes are in `config/ps1_matching.json`.

The first matching batch is twelve routines, **648 exact bytes (0.0664%)**.
No relocation masks, instruction substitutions, or fuzzy matches count as
exact. Objdiff's matching total must equal independent comparisons of
symbol-sized linked function bytes against original fingerprints.

Unrecovered ranges have synthetic `__unrecovered_range_*` function symbols so
objdiff includes every scoped code byte. Function and unit totals therefore
count coverage ranges as well as real functions; they are **not a game function
census**. Use `matched_code_percent` for progress. No data is in scope;
objdiff's empty-data percentages do not represent data reconstruction.
Units remain incomplete because this is a partial build. Reconstructed source
paths point into `src/recovered/`; unknown ranges point at `src/xport/`.

## Regenerate and publish

See [matching instructions](MATCHING.md) for prerequisites. After source edits:

```sh
python tools/matching.py
python tools/matching.py --verify
python tools/check_repo.py --staged
```

Commit authored source/tools/configuration and the three metadata files under
`config/progress/SCUS_942.40_MAIN/`. Extracted game code, ELF objects, compiler
downloads and local objdiff configuration stay ignored.

The local build runs pinned **objdiff CLI** and stages its actual report.
`build.json` records sizes/hashes and exact statuses; `provenance.json` binds
the report hash to normalized source, headers, configuration and build tools.
Changes invalidate the report until it is regenerated.

CI independently recompiles/links with the same pinned tools and checks those
fingerprints against the committed ledger and target hashes. It verifies full
scoped coverage and exact totals before uploading metadata only. It never
needs or fetches game inputs. This ROM-free check cannot independently recreate
a new original target or validate newly researched boundaries; those require
local game inputs and review of the scope manifest.

ByteMatch's documented default polling interval is 15 minutes; its GitHub App
can trigger immediate ingestion. The manage page can request a poll. Artifact
success alone does not prove the site's latest ingestion: inspect its displayed
commit and byte total. If access fails, the official guide explains artifact
download authentication. This workflow requires no upload token.

The functional list contains behavior-tested names present in the report.
Already matched routines do not add extra progress. See the
[functional list format](https://bytematch.dev/docs/api#functional-list).
