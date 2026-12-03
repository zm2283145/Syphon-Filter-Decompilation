# ByteMatch connection

Project: [Syphon Filter Decompilation](https://bytematch.dev/zm2283145/SyphonFilter-xport).
The owner registered it. CI publishes one **VERSION_report** artifact per version, containing
`report.json` and the optional `functional.json`. Only successful default-branch
push runs become history, per the [official guide](https://bytematch.dev/docs/getting-started).
The original `SCUS_942.40_MAIN` entry is preserved. Japan, five PAL releases and
the separately labeled US v1.1 input have their own entries under this project;
see [regional versions](REGIONAL_VERSIONS.md) for configurations and scope.
The registered tracker retains the older `SyphonFilter-xport` URL slug, while
GitHub uses `Syphon-Filter-Decompilation`. Links use the existing tracker so
its published history is preserved.

## Coverage

The `core` category of `SCUS_942.40_MAIN` covers the supplied retail executable's main core
`.text`, from `0x8001457C` to `0x801028A4` exclusive: 975,656 bytes. Unknown
code ranges remain in this category's denominator. Startup before this core
and main-executable data remain outside it. This is not whole-game completion.
Boundary evidence and hashes are in `config/ps1_matching.json`.

The two supplied US versions additionally report `overlays` and 18 individual
`overlay_*` categories, each with independent Code/Data measures. Mission-bank
categories are explicitly partial supported scopes; their unknown complements
remain excluded and documented. See [overlay scope inventory](OVERLAY_SCOPES.md).
The other six versions currently report their main executable only. Select
`core` for the project's primary display and badge so overlay scope additions
do not change the main-executable percentage.

The first matching batch is twelve routines, **648 exact bytes (0.0664%)**.
No relocation masks, instruction substitutions, or fuzzy matches count as
exact. Objdiff's matching total must equal independent comparisons of
symbol-sized linked function bytes against original fingerprints.

The report lists provisional main-core code spans; current counts are in the
[README](../README.md) and report. Entries come from current port definitions
and link stubs, prototype-transfer candidates, and explicitly unidentified
boundaries after reconstructed functions. These last boundaries keep remaining
code outside a newly reconstructed function rather than inflating its size.
They are not claimed to be original function entries.
`config/retail_function_inventory.json` records the evidence for each entry;
`tools/inventory_functions.py` regenerates it from source and local research.
Names not already established in our C retain address-based identifiers.

Unmatched spans run between evidenced entries or explicit boundaries. Their ends
may include padding or functions whose entries have not yet been identified.
The inventory is provisional; it is **not the final whole-game function census**.
Overlay spans are tracked in separate categories. Unknown main spans are grouped into local target objects,
without collapsing their separate function symbols. Unit totals still describe
build/report groupings rather than original compilation units.
The main report covers 1,981 provisional spans in separately reported build groups. An unknown
range unit can contain many functions. The unit count changes as functions are
split out for compilation and does not estimate remaining tasks or source files.
Use `matched_code_percent` in category `core` for main progress. No data is in
the `core` category; main executable data is the separate `main_data` category.
Overlay data has a supported nonzero denominator and remains unmatched until
authored data reconstruction is independently verified.
Units remain incomplete because this is a partial build. Reconstructed source
paths point into `src/recovered/`; unknown ranges point at `src/xport/`.

The initial report in commit `92f5af1` used twelve real functions and eight
coarse placeholder ranges, producing a misleading 20-function total and 60%
function-match measure. Those function metrics were unusable as a census.
The entry inventory corrects that representation; exact matched bytes and
the main-core byte denominator remain unchanged.

## Main executable data and SDK categories

`config/main_data.json` (registered by `main_data_inventory` in
`config/ps1_matching.json`) adds two categories to `SCUS_942.40_MAIN`:

* `main_data` - the retail executable's initialized data: `.rdata`
  `0x80010000`-`0x8001457C` (17,788 bytes: strings, switch tables, constants),
  `.data` `0x801028A4`-`0x80115C68` (78,788 bytes) and `.sdata`
  `0x80115C68`-`0x80116628` (2,496 bytes), 99,072 bytes in all. Boundaries come
  from the core code end, the startup `gp` and the range `__SN_ENTRY_POINT`
  clears, cross-checked against the prototype map's section table. `.sbss`/`.bss`
  (zero-filled) and the overlay/asset-hog area after `0x8013D630` are listed as
  exclusions. Unmatched ranges are target-only units with zero credit. A data
  object earns credit only when its `src/data/*.c` source, compiled by the pinned
  PS1 compiler/assembler and linked at its original address with original symbol
  bindings, reproduces its fingerprinted bytes (`tools/main_data.py`); the
  ledger records each compiled object and CI recompiles it ROM-free.
* `sdk` - core units inside the Sony PsyQ library block `0x800E3D80`-`0x801028A4`
  (125,732 bytes; LIBSN, LIBAPI, LIBETC, LIBGPU, LIBGS, LIBGTE, LIBC2, LIBCD,
  LIBSPU, LIBSND, LIBMATH, LIBDS, LIBPAD), identified from prototype map names
  and relocation-masked signatures. It is a second category on existing core
  units, so `core` totals and percentages are unchanged.

Overlay Data remains in the per-overlay categories above.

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
