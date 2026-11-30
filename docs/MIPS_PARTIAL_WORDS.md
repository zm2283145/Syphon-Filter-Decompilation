# Partial word instructions in the test interpreter

The authored MIPS subset now supports little-endian LWL, LWR, SWL and SWR.
This enables ordinary original file routines without editing their instructions.
The extension itself contributes no game matching bytes or original/C comparison
credit.

The [IDT instruction reference, volume 2, version 3.0](https://www.renesas.com/en/document/mas/idt-assembler-software-reference-guide-vol-2)
describes the byte lanes and the MIPS-I exception allowing consecutive partial
loads into the same destination (printed pages 2-90 through 2-94). Store lane
descriptions are on pages 2-146 through 2-150. Tests use explicit byte examples
and an independent byte-slice oracle rather than a second copy of the masks.

Only the partial-load merge operand receives a pending result for its own
destination. Address and normal store operands use the ordinary register state.
The merged result remains delayed. Suppression of the intermediate pending
write agrees with the independently examined
[DuckStation implementation at pinned commit bb34ef3](https://github.com/stenzek/duckstation/blob/bb34ef3dac7611c7ba206c0eba28e27086819af2/src/core/cpu_core.cpp#L490).
No code from that implementation was copied. Immediate ordinary consumers in
the load delay slot are forbidden by MIPS-I scheduling; those synthetic cases
preserve the subset's existing convention and establish no hardware guarantee.

Loads read an aligned four-byte abstract RAM word. Stores update only selected
bytes, with no read or write of untouched neighbors. Addresses wrap to 32 bits.
The model does not certify physical bus transactions, cache/TLB, MMIO,
interrupts, alignment faults or big-endian behavior. Its memory-region bounds
and access log are explicit test policies.

The shared regression run passes 221 tests on each supported host: 150 new
synthetic cases and 71 existing arithmetic/call cases. It covers every lane,
both pair orders, 64 merge combinations, 4,096 random byte-oracle vectors,
register-zero behavior, signed offsets, wrapped addresses and selected stores.
Run:

```sh
python -m pytest -q tests/test_mips_lr.py tests/test_mips_integer_ops.py tests/test_mips_mult.py tests/test_mips_div.py tests/test_mips_calls.py
```

The upstream reuse audit also required XORI. Its generic implementation uses a
zero-extended 16-bit immediate, preserves register zero and uses the existing
delay-slot machinery. Sixty-one additional ROM-free tests cover full-word
operands, in-place writes, discarded writes, delay slots and randomized inputs.
The combined arithmetic/call/partial-word/XORI run passes 282 tests on each
host. Add `tests/test_mips_xori.py` to the command above. No original game
instructions are rewritten to accommodate the test interpreter.
