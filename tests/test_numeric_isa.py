"""Independently authored CPU/LZCS fixtures; no extracted instruction arrays."""
import struct
import pytest

def r(rs,rt,rd,fn):return (rs<<21)|(rt<<16)|(rd<<11)|fn
def i(op,rs,rt,imm):return (op<<26)|(rs<<21)|(rt<<16)|(imm&0xffff)
def cop(rs,rt,rd):return (0x12<<26)|(rs<<21)|(rt<<16)|(rd<<11)
def code(words):return struct.pack('<'+'I'*len(words),*words)
ENTRY=0x80010000;BASE=0x10000000

@pytest.mark.parametrize('a,b',[(0,0),(1,2),(-1,1),(-1,-1),(-7,9),(7,-9),(-0x80000000,-0x80000000),
    (0x7fffffff,0x7fffffff),(-0x80000000,0x7fffffff),(-0x80000000,4096),(1234567,-7654321)])
def test_signed_mult_hi_lo(numeric_mips,a,b):
    program=code([r(4,5,0,0x18),r(0,0,2,0x10),r(0,0,3,0x12),i(0x2b,6,2,0),i(0x2b,6,3,4),r(31,0,0,8),0])
    memory=bytearray(8)
    numeric_mips.execute(program,ENTRY,[a,b,BASE],memory,BASE)
    product=a*b
    assert struct.unpack('<II',memory)==((product>>32)&0xffffffff,product&0xffffffff)

@pytest.mark.parametrize('a,b,wanted',[(7,3,4),(-7,3,-10),(-0x80000000,0,-0x80000000),
    (0,-0x80000000,None),(-0x80000000,1,None),(0x7fffffff,-1,None)])
def test_trapping_sub(numeric_mips,a,b,wanted):
    program=code([r(4,5,2,0x22),i(0x2b,6,2,0),r(31,0,0,8),0]);memory=bytearray(b'KEEP')
    if wanted is None:
        with pytest.raises(numeric_mips.MipsArithmeticOverflow) as caught:
            numeric_mips.execute(program,ENTRY,[a,b,BASE],memory,BASE)
        assert caught.value.pc==ENTRY and memory==b'KEEP'
    else:
        numeric_mips.execute(program,ENTRY,[a,b,BASE],memory,BASE)
        assert struct.unpack('<I',memory)[0]==wanted&0xffffffff

@pytest.mark.parametrize('value,imm,wanted',[(0,1,1),(-0x80000000,1,-0x7fffffff),(0x7fffffff,1,None),(-0x80000000,-1,None)])
def test_trapping_addi(numeric_mips,value,imm,wanted):
    program=code([i(8,4,2,imm),r(31,0,0,8),0])
    if wanted is None:
        with pytest.raises(numeric_mips.MipsArithmeticOverflow):numeric_mips.execute(program,ENTRY,[value],bytearray(4),BASE)
    else:assert numeric_mips.execute(program,ENTRY,[value],bytearray(4),BASE)[0]==wanted&0xffffffff

@pytest.mark.parametrize('fn',[6,7])
def test_variable_right_shifts(numeric_mips,fn):
    program=code([r(5,4,2,fn),r(31,0,0,8),0])
    for bits in [0,1,0x7fffffff,0x80000000,0xffffffff,0x12345678]:
        for shift in [0,1,31,32,33,63,255,0x80000000]:
            value=bits-0x100000000 if fn==7 and bits&0x80000000 else bits
            assert numeric_mips.execute(program,ENTRY,[bits,shift],bytearray(4),BASE)[0]==(value>>(shift&31))&0xffffffff

def test_lzcs_lzcr_all_leading_runs(numeric_mips):
    # Two intervening opcodes and an MFC2 load-delay slot are deliberate.
    program=code([cop(4,4,30),0,0,cop(0,2,31),0,r(31,0,0,8),0])
    for count in range(1,33):
        dense=(1<<(32-count))-1
        sparse=1<<(31-count) if count<32 else 0
        for bits in [dense,sparse,(~dense)&0xffffffff,(~sparse)&0xffffffff]:
            assert numeric_mips.execute(program,ENTRY,[bits],bytearray(4),BASE)[0]==count

def test_lzcr_load_delay(numeric_mips):
    program=code([cop(4,4,30),0,0,cop(0,2,31),r(2,0,3,0x21),i(0x2b,5,3,0),i(0x2b,5,2,4),r(31,0,0,8),0])
    memory=bytearray(8)
    numeric_mips.execute(program,ENTRY,[1,BASE],memory,BASE)
    assert struct.unpack('<II',memory)==(0,31)

@pytest.mark.parametrize('gap',[0,1])
def test_lzcr_short_gap_fails_closed(numeric_mips,gap):
    with pytest.raises(ValueError,match='two intervening'):
        numeric_mips.execute(code([cop(4,4,30),*([0]*gap),cop(0,2,31)]),ENTRY,[1],bytearray(4),BASE)

def test_lzcr_uninitialized_fails_closed(numeric_mips):
    with pytest.raises(ValueError,match='LZCR unavailable'):
        numeric_mips.execute(code([cop(0,2,31)]),ENTRY,[],bytearray(4),BASE)

@pytest.mark.parametrize('word',[cop(4,4,29),cop(0,2,30),cop(6,4,30),0x4a000001,cop(4,4,30)|1])
def test_unknown_cop2_fails_closed(numeric_mips,word):
    with pytest.raises(NotImplementedError):numeric_mips.execute(code([word]),ENTRY,[1],bytearray(4),BASE)

def test_lzcr_clobbered_across_abi_hook(numeric_mips):
    target=0x80020000
    program=code([cop(4,4,30),0,0,(3<<26)|((target>>2)&0x3ffffff),0,cop(0,2,31)])
    with pytest.raises(ValueError,match='LZCR unavailable'):
        numeric_mips.execute(program,ENTRY,[1],bytearray(4),BASE,hooks={target:lambda *_:0})
