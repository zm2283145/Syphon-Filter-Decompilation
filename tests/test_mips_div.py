"""Authored ISA fixtures exercise only the reviewed conservative DIV subset."""
import pytest
from isa_fixtures import run_fixtures,packed,r,i

def test_independent_div_isa_fixtures(scalar_mips):
    assert run_fixtures(scalar_mips.execute,scalar_mips.MipsBreak)==21

def test_div_results_unavailable_after_hook(scalar_mips):
    # DIV a0,a1; JAL independent hooked ABI call; NOP; MFHI v0.
    # MFHI must fail before consuming a stale, pre-call remainder.
    entry=0x80010000;target=0x80020000
    code=packed([r(4,5,0,0x1a),(3<<26)|((target>>2)&0x3ffffff),0,r(0,0,2,0x10)])
    with pytest.raises(ValueError,match='HI/LO'):
        scalar_mips.execute(code,entry,[7,3],bytearray(4),0x10000000,hooks={target:lambda *_:0})
