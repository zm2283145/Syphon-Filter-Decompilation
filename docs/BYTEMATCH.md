# ByteMatch connection

Project: [Syphon Filter Decompilation](https://bytematch.dev/zm2283145/Syphon-Filter-Decompilation).
The repository owner registered it on ByteMatch. Repository metadata and the
progress badge use the renamed GitHub fork.

ByteMatch reads objdiff progress reports from successful default-branch push
workflows, in artifacts named `<VERSION>_report`. Its optional `functional.json`
describes working non-matching C separately. See the official
[setup guide](https://bytematch.dev/docs/getting-started) and
[functional list format](https://bytematch.dev/docs/api#functional-list).

## Current state

The host test build and symbol comparison do not produce original PS1 matching
objects. There is therefore no genuine objdiff report yet. The integration
deliberately publishes no placeholder report, inferred completion percentage or
symbol-transfer count. A live matching percentage awaits the PS1 matching build.

The workflow calls `tools/bytematch.py --ci`. It uploads `report.json` and the
verified functional-C list as `SCUS_942.40_report` only when an actual report is
present and passes validation. Missing reports produce an explicit workflow
summary, not a fabricated zero-percent report. Once ingested, the badge reflects
the report's matching measure. Finite behavior tests are not counted as matches.

v1.0 and v1.1 share the supplied executable, so they use one code version,
`SCUS_942.40`. Prototype code and overlay attribution require separate handling.

## When the matching build is ready

1. Generate the original objdiff `report.json` locally from target and rebuilt
   PS1 objects. Keep game inputs and original objects local and ignored.
2. Give every unit a repository-relative `metadata.source_path`. Mark a unit
   complete only when the matching build links it from source.
3. Stage only the metadata:

   ```sh
   python tools/bytematch.py --stage-report path/to/objdiff/report.json
   python tools/bytematch.py --ci
   ```

4. Commit the source and `config/progress/SCUS_942.40/` metadata, run source-only
   checks, and push to main. CI prepares the artifact without game images or
   object files. ByteMatch reads it on its next poll; its manage page can poll now.

The staging tool records the report hash and a normalized source/config digest.
CI rejects stale reports after code changes, missing provenance, external source
paths and embedded binary/instruction payloads. This is a metadata guard, not a
replacement for objdiff or proof that a supplied report was honestly generated.

The generated functional list includes only the routines in the verified
reconstruction manifest, and only names actually present in the report. It
handles the project's `sf_` names, original map names and address-based aliases.

An optional local preview requires no report:

```sh
python tools/bytematch.py --functional-out local/build/functional.json
```

Do not create upload tokens or GitHub App permissions just to prepare this
configuration. Public GitHub Actions artifact ingestion is the initial route;
the site's manage page explains any missing artifact access if ingestion fails.
