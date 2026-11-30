"""Independently authored signed MULT result fixtures; no original arrays."""
import struct
import pytest
def r(rs,rt,rd,fn):return (rs<<21)|(rt<<16)|(rd<<11)|fn
def store(base,value,offset):return (0x2b<<26)|(base<<21)|(value<<16)|(offset&0xffff)

@pytest.mark.parametrize('a,b',[(0,0),(1,2),(-1,1),(-1,-1),(-7,9),(7,-9),(-0x80000000,-0x80000000),
    (0x7fffffff,0x7fffffff),(-0x80000000,0x7fffffff),(-0x80000000,4096),(1234567,-7654321)])
def test_signed_mult_results(vector_math_mips,a,b):
    program=[r(4,5,0,0x18),r(0,0,2,0x10),r(0,0,3,0x12),store(6,2,0),store(6,3,4),r(31,0,0,8),0]
    memory=bytearray(8);base=0x10000000;entry=0x80010000
    vector_math_mips.execute(struct.pack('<7I',*program),entry,[a,b,base],memory,base)
    product=a*b
    assert struct.unpack('<II',memory)==((product>>32)&0xffffffff,product&0xffffffff)
