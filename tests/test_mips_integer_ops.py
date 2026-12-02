"""Hand-encoded signed shifts/branches and observable R3000 delay behavior."""
import struct
import pytest
from mips_leaf import execute


def code(words):
    return struct.pack('<'+'I'*len(words), *words)


@pytest.mark.parametrize('value,shift,expected', [
    (0x80000000,0,0x80000000), (0x80000000,1,0xc0000000),
    (0x80000000,12,0xfff80000), (0x80000000,31,0xffffffff),
    (0xffffffff,12,0xffffffff), (0x7fffffff,1,0x3fffffff),
    (0x7fffffff,31,0), (0,31,0),
])
def test_sra_signed_boundaries(value,shift,expected):
    # SRA v0,a0,shift; JR ra; NOP.
    program=code([(4<<16)|(2<<11)|(shift<<6)|3,0x03e00008,0])
    actual,_=execute(program,0x80010000,[value],bytearray(4),0x10000000)
    assert actual==expected


@pytest.mark.parametrize('value,expected', [(0,9),(1,8),(0x7fffffff,8),(0x80000000,9),(0xffffffff,9)])
def test_blez_signed_condition_and_taken_delay_slot(value,expected):
    # BLEZ a0,+3; v0=7 in its delay slot. Each return adds a distinct value
    # in JR's delay slot, distinguishing both paths and both delay executions.
    program=code([(6<<26)|(4<<21)|3,0x24020007,0x03e00008,0x24420001,0x03e00008,0x24420002])
    actual,_=execute(program,0x80010000,[value],bytearray(4),0x10000000)
    assert actual==expected


@pytest.mark.parametrize('previous,loaded,expected', [(0,1,9),(1,0xffffffff,8)])
def test_blez_consumes_preceding_loads_old_register(previous,loaded,expected):
    # LW a0,0(a1); BLEZ a0,+3 must consume the old a0. The load becomes
    # visible during the branch delay slot, after its condition was chosen.
    program=code([0x8ca40000,(6<<26)|(4<<21)|3,0x24020007,0x03e00008,0x24420001,0x03e00008,0x24420002])
    registers=[]
    actual,_=execute(program,0x80010000,[previous,0x10000000],bytearray(struct.pack('<I',loaded)),0x10000000,registers_out=registers)
    assert actual==expected and registers[4]==loaded


@pytest.mark.parametrize('value,expected', [(0,8),(1,9),(0x7fffffff,9),(0x80000000,8),(0xffffffff,8)])
def test_bgtz_signed_condition_and_delay_slots(value,expected):
    program=code([(7<<26)|(4<<21)|3,0x24020007,0x03e00008,0x24420001,0x03e00008,0x24420002])
    actual,_=execute(program,0x80010000,[value],bytearray(4),0x10000000)
    assert actual==expected


@pytest.mark.parametrize('left,right,expected', [
    (0,0,0),(0,1,1),(1,0,0),(0xffffffff,0,0),(0,0xffffffff,1),
    (0x80000000,0x7fffffff,0),(0x7fffffff,0x80000000,1),
    (0xffffffff,0xffffffff,0),(0x80000000,0xffffffff,1),
])
def test_sltu_unsigned_word_boundaries(left,right,expected):
    # SLTU v0,a0,a1; JR ra; NOP. These comparisons differ from signed SLT.
    program=code([(4<<21)|(5<<16)|(2<<11)|0x2b,0x03e00008,0])
    actual,_=execute(program,0x80010000,[left,right],bytearray(4),0x10000000)
    assert actual==expected


@pytest.mark.parametrize('previous,loaded,expected', [(0,0xffffffff,1),(0xffffffff,0,0)])
def test_sltu_consumes_preceding_loads_old_register(previous,loaded,expected):
    # LW a0,0(a2); SLTU must compare the old a0 before the load becomes visible.
    program=code([0x8cc40000,(4<<21)|(5<<16)|(2<<11)|0x2b,0x03e00008,0])
    registers=[]
    actual,_=execute(program,0x80010000,[previous,1,0x10000000],bytearray(struct.pack('<I',loaded)),0x10000000,registers_out=registers)
    assert actual==expected and registers[4]==loaded


@pytest.mark.parametrize('left,right,expected', [
    (0,0,0), (0xffffffff,0,0xffffffff),
    (0xaaaaaaaa,0x55555555,0xffffffff), (0xfffffffd,0xfffffffd,0),
    (0xfffffffd,0xfffffffc,1), (0x80000000,0x7fffffff,0xffffffff),
])
def test_xor_full_register_words(left,right,expected):
    program=code([(4<<21)|(5<<16)|(2<<11)|0x26,0x03e00008,0])
    actual,_=execute(program,0x80010000,[left,right],bytearray(4),0x10000000)
    assert actual==expected
