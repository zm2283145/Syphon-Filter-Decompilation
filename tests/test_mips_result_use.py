"""Independent synthetic first-use cases; no original instruction fixtures."""
from pathlib import Path
import struct,sys
import pytest
sys.path.insert(0,str(Path(__file__).resolve().parent))
from mips_result_use import first_use
def i(op,rs,rt,value):return(op<<26)|(rs<<21)|(rt<<16)|(value&0xffff)
def r(rs,rt,rd,fn):return(rs<<21)|(rt<<16)|(rd<<11)|fn
BASE=0x80040000
RETURN=r(31,0,0,8)
@pytest.mark.parametrize('words,kind,offset',[
    ([i(43,4,2,0),RETURN,0],'first_v0_read',0),
    ([i(9,0,2,9),RETURN,0],'overwritten',0),
    ([RETURN,0],'return_preserves_v0',0),
    ([RETURN,i(35,4,2,0)],'uncertain_return_with_pending_v0_load',0),
    ([i(34,4,2,0),0,RETURN,0],'first_v0_read',0),
    ([i(38,4,2,0),0,RETURN,0],'first_v0_read',0),
    ([12,i(9,0,2,0),RETURN,0],'exception_boundary',0),
    ([13,i(9,0,2,0),RETURN,0],'exception_boundary',0),
    ([RETURN,13],'exception_boundary',4),
    ([i(1,4,16,1),0,RETURN,0],'unsupported',0),
    ([i(1,4,17,1),0,RETURN,0],'unsupported',0),
    ([i(1,4,2,1),0,RETURN,0],'unsupported',0),
    ([i(35,4,2,0),i(43,5,2,0),RETURN,0],'first_v0_read',4),
    ([i(35,4,2,0),0,i(43,5,2,0),RETURN,0],'overwritten_after_load_delay',0),
    ([i(4,4,0,3),i(43,5,2,0),RETURN,0,RETURN,0],'first_v0_read',4),
    ([i(4,2,0,3),0,RETURN,0,RETURN,0],'first_v0_read',0),
    ([(3<<26)|((0x80050000>>2)&0x3ffffff),0,RETURN,0],'later_call_before_v0_read',0),
    ([(3<<26)|((0x80050000>>2)&0x3ffffff),i(43,4,2,0),RETURN,0],'first_v0_read',4),
    ([i(4,2,2,3),0,i(43,4,2,0),0,RETURN,0],'return_preserves_v0',16),
])
def test_first_use_synthetic(words,kind,offset):
    data=struct.pack('<'+'I'*len(words),*words)
    result=first_use(dict(data=data,load=BASE),BASE,BASE+len(data),BASE-8)
    assert len(result)==1
    assert result[0]['kind']==kind and int(result[0]['address'],16)==BASE+offset
