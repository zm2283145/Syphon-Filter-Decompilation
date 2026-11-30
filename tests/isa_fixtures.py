"""Independently authored MIPS fixtures, never extracted game instructions.

Root can import run_fixtures and pass its own execute/MipsBreak after applying
the minimal patch. Encoders assemble only this test's short authored programs.
"""
import struct

def r(rs,rt,rd,fn):return (rs<<21)|(rt<<16)|(rd<<11)|fn
def i(op,rs,rt,imm):return (op<<26)|(rs<<21)|(rt<<16)|(imm&0xffff)
def packed(words):return struct.pack('<'+'I'*len(words),*words)
def break_word(code,subcode=0):return ((code&0x3ff)<<16)|((subcode&0x3ff)<<6)|0x0d

def run_fixtures(execute, break_type):
    address=0x10000000;entry=0x80010000
    count=0
    assert break_word(6)==0x0006000d and break_word(7)==0x0007000d
    # DIV a0,a1; MFLO v0; MFHI v1; SW v0,(a2); SW v1,4(a2); JR ra; NOP.
    division=packed([r(4,5,0,0x1a),r(0,0,2,0x12),r(0,0,3,0x10),i(0x2b,6,2,0),i(0x2b,6,3,4),r(31,0,0,8),0])
    arithmetic=[(7,3,2,1),(-7,3,-2,-1),(7,-3,-2,1),(-7,-3,2,-1),(0,3,0,0),
                (0x7fffffff,2,1073741823,1),(-0x80000000,2,-1073741824,0),
                (-0x80000000,0x7fffffff,-1,-1),(0x7fffffff,-0x80000000,0,0x7fffffff),
                (-0x80000000,-0x80000000,1,0),(-2,-0x80000000,0,-2)]
    for a,b,q,rem in arithmetic:
        memory=bytearray(8)
        execute(division,entry,[a,b,address],memory,address)
        assert struct.unpack('<II',memory)==(q&0xffffffff,rem&0xffffffff),(a,b,memory)
        count+=1
    # BLTZ a0,label; ADDIU v0,zero,7 (delay); ADDIU v0,zero,9;
    # label: JR ra; NOP. This independently checks negative/zero/positive
    # conditions and that the branch delay instruction still executes.
    branch=packed([i(1,4,0,2),i(9,0,2,7),i(9,0,2,9),r(31,0,0,8),0])
    for value,wanted in [(-1,7),(-0x80000000,7),(0,9),(1,9),(0x7fffffff,9)]:
        result,_=execute(branch,entry,[value],bytearray(1),address)
        assert result==wanted,(value,result)
        count+=1
    # A zero divisor is evaluated by DIV, then the program guard raises7.
    # The store in the guard's branch delay slot remains observable.
    guarded_zero=packed([r(4,5,0,0x1a),i(5,5,0,2),i(0x2b,6,4,0),break_word(7),r(0,0,2,0x10),r(31,0,0,8),0])
    memory=bytearray(4)
    try:execute(guarded_zero,entry,[23,0,address],memory,address)
    except break_type as exc:assert exc.code==7 and exc.subcode==0 and exc.raw_code==0x1c00 and exc.pc==entry+12
    else:raise AssertionError('Expected explicit BREAK7')
    assert struct.unpack('<I',memory)[0]==23
    count+=1
    # Signed overflow DIV is likewise followed by an explicit software BREAK6;
    # DIV itself must not throw early or manufacture a usable remainder.
    overflow=packed([r(4,5,0,0x1a),break_word(6)])
    try:execute(overflow,entry,[-0x80000000,-1],bytearray(1),address)
    except break_type as exc:assert exc.code==6 and exc.subcode==0 and exc.raw_code==0x1800 and exc.pc==entry+4
    else:raise AssertionError('Expected explicit BREAK6')
    count+=1
    # Fail closed for unguarded invalid HI/LO reads and uninitialized HI.
    for a,b in [(1,0),(-0x80000000,-1)]:
        try:execute(division,entry,[a,b,address],bytearray(8),address)
        except ValueError as exc:assert 'HI/LO' in str(exc)
        else:raise AssertionError('Expected unavailable invalid divide result')
        count+=1
    try:execute(packed([r(0,0,2,0x10),r(31,0,0,8),0]),entry,[],bytearray(1),address)
    except ValueError as exc:assert 'HI/LO' in str(exc)
    else:raise AssertionError('Expected uninitialized HI rejection')
    count+=1
    return count
