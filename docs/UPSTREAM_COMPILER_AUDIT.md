# Auditing existing upstream C

`upstream_source_inventory.py` owns the read-only source census. `upstream_compile_audit.py` consumes its exact Git C/header snapshot and definition offsets, selects conservative return-bounded CPU leaves from the hash-checked retail executable, and compiles the actual upstream definitions unchanged. It never updates matching status, stages sources, downloads tools, or patches original instructions.

The historical receipt in `config/upstream_reuse_audit.json` covers181 distinct addresses, scoped before the13 named736B source-reuse batch:179 strict CPU leaves and2 rejected BIOS syscall closures.51 candidates reproduced1448 retail bytes,107 compiled differently, and23 needed context.13 named counterparts were subsequently subjected to separate entry/ABI/native/guest verification;38 other raw entries712B remained provisional. These historical counts do not describe the current matching ledger or whole-game completion.

Source definitions, source markers, image/address keys, declared source signatures and raw equality are distinct evidence. Empty return suffixes can be provisional interior entries. Flat MAP names do not establish original local variables, full declarations or source folders. The static census keeps overlays and dependency contexts separate and distinguishes aborting placeholders from actual implementation presence; the compiler selector omits explicit diagnostic-abort-only addresses.

Run from the repository under Linux/WSL with locally supplied originals and explicitly installed pinned tools:

```
python tools/upstream_source_inventory.py
python tools/upstream_compile_audit.py --out local/audit-unique --probe --limit 100 --upstream-gp-literal
```

Use a fresh output path. Everything generated stays below ignored `local/`. `--all` covers the entire eligible pool, and `--max-bytes 256` or512 broadens the conservative selector. This excludes configured spans by any overlap and rejects calls, syscalls, COP state, absolute jumps, escaping branches and invalid control-delay slots. It does not convert MAP gaps or source lengths into original function sizes; omitted functions may still have useful source.

`--upstream-gp-literal` restores the exact retail GP macro from the pinned upstream header only after checking it against executable startup. It does not invent a GP-register binding or substitute prototype addresses. `--context` accepts a separately reviewed ordinary C header; `--bind name=address` records explicit RAM linker bindings. Header identity/extent/algorithm assumptions require review: compilation does not prove them. Missing types, globals, SDK/runtime owners or algorithms remain `needs_context`; they are never filled with fabricated outputs. Ordinary header assembly shortcuts are rejected.

The default context supplies target32 aliases, plain guest32 pointer casts and typed ordinary RAM lvalues. Metadata markers expand to zero-code declarations so their unchanged semicolons remain compatible with GCC2.7's declaration ordering. Full source body/signature hashes, upstream commit, compiler/header/preprocessed hashes, explicit bindings, complete target hashes and ELF evidence are recorded. Both pinned compilers use default flags. Shared artifact checks verify the selected function entry and reject undeclared allocated writable/read-only data before raw equality is accepted.

The output distinguishes `raw_exact_candidate`, `nonmatching_compiled` and `needs_context`. Every candidate retains `not_reviewed` entry/ABI/source-owner statuses and zero automatic credit. Promotion requires independent complete entry/counterpart/ABI review, original-versus-native/guest behavior tests, all-version matching proof and the existing source-only gates. Generated assembly, ELF outputs and source snapshots are review material in ignored storage; they do not belong in Git.
