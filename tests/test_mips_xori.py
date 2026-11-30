"""Independent ROM-free XORI logical/ABI tests; no original game bytes."""
import random,struct
import pytest
from mips_leaf import execute
VALUES=[0,1,0x7fffffff,0x80000000,0xffffffff]
IMMEDIATES=[0,1,0x7fff,0x8000,0xffff]
def code(*v):return struct.pack('<'+'I'*len(v),*v)
def run(program,args=()):
    regs=[];value,_=execute(program,0x80010000,args,bytearray(16),0x10000000,registers_out=regs);return value,regs
@pytest.mark.parametrize('value',VALUES)
@pytest.mark.parametrize('immediate',IMMEDIATES)
def test_xori_zero_extended_immediate_full_word(value,immediate):
    result,regs=run(code(0x38820000|immediate,0x03e00008,0),[value]);assert result==value^immediate and regs[4]==value
@pytest.mark.parametrize('value',VALUES)
@pytest.mark.parametrize('immediate',IMMEDIATES)
def test_xori_inplace_source_destination(value,immediate):
    result,regs=run(code(0x38840000|immediate,0x00801021,0x03e00008,0),[value]);assert result==value^immediate and regs[4]==result
@pytest.mark.parametrize('immediate',IMMEDIATES)
def test_zero_register_source_and_discarded_destination(immediate):
    result,regs=run(code(0x38000000|immediate,0x38020000|immediate,0x03e00008,0));assert result==immediate and regs[0]==0
@pytest.mark.parametrize('immediate',IMMEDIATES)
def test_xori_executes_in_return_delay_slot(immediate):
    result,_=run(code(0x03e00008,0x38820000|immediate),[0x87654321]);assert result==0x87654321^immediate
def test_random_full_words_and_all_immediate_bits():
    rng=random.Random('generic XORI unsigned16 mask')
    for _ in range(512):
        value,immediate=rng.getrandbits(32),rng.getrandbits(16);test_xori_zero_extended_immediate_full_word(value,immediate);test_xori_inplace_source_destination(value,immediate)
