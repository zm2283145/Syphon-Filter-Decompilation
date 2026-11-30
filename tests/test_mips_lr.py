"""Synthetic ISA fixtures, independent of any game instruction sequence."""
import random,struct
import pytest
from mips_leaf import execute
ENTRY=0x80010000;BASE=0x10000000;INITIAL=0xa1b2c3d4
def instruction(op,rs,rt,offset):return(op<<26)|(rs<<21)|(rt<<16)|(offset&0xffff)
def code(words):return struct.pack('<'+'I'*len(words),*words)
def finish(rt=5):return[(rt<<21)|(2<<11)|0x21,0x03e00008,0]
@pytest.mark.parametrize('op,expected',[(0x22,[0x11b2c3d4,0x2211c3d4,0x332211d4,0x44332211]),(0x26,[0x44332211,0xa1443322,0xa1b24433,0xa1b2c344])])
@pytest.mark.parametrize('lane',range(4))
@pytest.mark.parametrize('displacement',[0,-8])
def test_partial_load_all_lanes(op,expected,lane,displacement):
 memory=bytearray.fromhex('1122334455667788');access=[]
 program=code([instruction(op,4,5,displacement),0,*finish()])
 result,_=execute(program,ENTRY,[BASE+lane-displacement,INITIAL],memory,BASE,access_log=access)
 assert result==expected[lane]and memory==bytearray.fromhex('1122334455667788')
 assert access==[('read',BASE,4)] # Abstract aligned RAM read, not physical bus proof.
LEFT=['a1223344','b2a13344','c3b2a144','d4c3b2a1'];RIGHT=['d4c3b2a1','11d4c3b2','1122d4c3','112233d4']
@pytest.mark.parametrize('op,expected',[(0x2a,LEFT),(0x2e,RIGHT)])
@pytest.mark.parametrize('lane',range(4))
@pytest.mark.parametrize('displacement',[0,-8])
def test_partial_store_all_lanes_preserves_neighbors(op,expected,lane,displacement):
 memory=bytearray.fromhex('0a0b0c0d11223344fafbfcfd');regs=[];access=[]
 program=code([instruction(op,4,5,displacement),0x03e00008,0])
 execute(program,ENTRY,[BASE+4+lane-displacement,INITIAL],memory,BASE,registers_out=regs,access_log=access)
 assert memory==bytearray.fromhex('0a0b0c0d'+expected[lane]+'fafbfcfd')and regs[5]==INITIAL
 assert access==[('write',BASE+4 if op==0x2a else BASE+4+lane,lane+1 if op==0x2a else 4-lane)]
@pytest.mark.parametrize('lane,expected',list(enumerate([0x13121110,0x14131211,0x15141312,0x16151413])))
@pytest.mark.parametrize('reverse',[False,True])
def test_paired_loads_both_orders(lane,expected,reverse):
 ops=[instruction(0x22,4,5,3),instruction(0x26,4,5,0)]
 if reverse:ops.reverse()
 result,_=execute(code([*ops,0,*finish()]),ENTRY,[BASE+lane,INITIAL],bytearray(range(0x10,0x20)),BASE)
 assert result==expected
@pytest.mark.parametrize('lane',range(4))
@pytest.mark.parametrize('reverse',[False,True])
def test_paired_stores_both_orders(lane,reverse):
 ops=[instruction(0x2a,4,5,3),instruction(0x2e,4,5,0)]
 if reverse:ops.reverse()
 memory=bytearray(range(16));expected=memory.copy();expected[lane:lane+4]=bytes.fromhex('d4c3b2a1')
 execute(code([*ops,0x03e00008,0]),ENTRY,[BASE+lane,INITIAL],memory,BASE)
 assert memory==expected
@pytest.mark.parametrize('op,expected',[(0x22,0x2211c3d4),(0x26,0xa1443322)])
def test_partial_load_remains_delayed(op,expected):
 # First normal consumer observes the existing model's old GPR; a following
 # consumer sees loaded data. MIPS-I prohibits relying on that immediate read.
 program=code([instruction(op,4,5,1),(5<<21)|(2<<11)|0x21,(5<<21)|(3<<11)|0x21,0x03e00008,0]);regs=[]
 result,_=execute(program,ENTRY,[BASE,INITIAL],bytearray.fromhex('11223344'),BASE,registers_out=regs)
 assert result==INITIAL and regs[3]==expected
def test_pair_bypasses_merge_but_suppresses_intermediate_writeback():
 # Explicit interpreter convention, cross-checked against primary emulator
 # implementation; using rt in this delay slot is not a MIPS-I ISA guarantee.
 program=code([instruction(0x22,4,5,4),instruction(0x26,4,5,1),(5<<21)|(2<<11)|0x21,(5<<21)|(3<<11)|0x21,0x03e00008,0]);regs=[]
 result,_=execute(program,ENTRY,[BASE,INITIAL],bytearray.fromhex('1122334455667788'),BASE,registers_out=regs)
 assert result==INITIAL and regs[3]==0x55443322
@pytest.mark.parametrize('op,expected',[(0x22,0x2211c3d4),(0x26,0xa1443322)])
def test_preceding_lw_same_rt_forwarded_only_to_merge(op,expected):
 memory=bytearray.fromhex('11223344d4c3b2a1')
 result,_=execute(code([instruction(0x23,4,5,4),instruction(op,4,5,1),0,*finish()]),ENTRY,[BASE,0x99887766],memory,BASE)
 assert result==expected
def test_rt_equals_base_uses_old_base_and_pending_merge_value():
 memory=bytearray.fromhex('11223344d4c3b2a1')
 # LW a0,0(a1); LWR a0,1(a0). Address uses old a0=BASE; merge uses new pending.
 result,_=execute(code([instruction(0x23,5,4,0),instruction(0x26,4,4,1),0,*finish(4)]),ENTRY,[BASE,BASE+4],memory,BASE)
 assert result==0xa1443322
def test_other_pending_register_commits_normally():
 memory=bytearray.fromhex('11223344d4c3b2a1');regs=[]
 result,_=execute(code([instruction(0x23,4,6,4),instruction(0x26,4,5,1),0,*finish()]),ENTRY,[BASE,INITIAL],memory,BASE,registers_out=regs)
 assert result==0xa1443322 and regs[6]==INITIAL
@pytest.mark.parametrize('op,expected',[(0x2a,'b2a13344'),(0x2e,'11d4c3b2')])
def test_store_source_does_not_bypass_pending_load(op,expected):
 memory=bytearray.fromhex('1122334401020304');regs=[]
 execute(code([instruction(0x23,4,5,4),instruction(op,4,5,1),0x03e00008,0]),ENTRY,[BASE,INITIAL],memory,BASE,registers_out=regs)
 assert memory[:4]==bytes.fromhex(expected)and regs[5]==0x04030201
@pytest.mark.parametrize('op',[0x22,0x26])
@pytest.mark.parametrize('lane',range(4))
def test_load_zero_register_keeps_zero_and_reads_ram(op,lane):
 regs=[];access=[]
 result,_=execute(code([instruction(op,4,0,lane),0,*finish(0)]),ENTRY,[BASE],bytearray.fromhex('11223344'),BASE,registers_out=regs,access_log=access)
 assert result==regs[0]==0 and access==[('read',BASE,4)]
@pytest.mark.parametrize('op',[0x2a,0x2e])
@pytest.mark.parametrize('lane',range(4))
def test_masked_store_needs_only_selected_ram_bytes(op,lane):
 # Unselected bytes are unmapped: a read-modify-write implementation must fail.
 start=BASE if op==0x2a else BASE+lane;width=lane+1 if op==0x2a else 4-lane
 memory=bytearray([0xff]*width);access=[]
 execute(code([instruction(op,4,0,lane),0x03e00008,0]),ENTRY,[BASE],memory,start,access_log=access)
 assert memory==bytes(width)and access==[('write',start,width)]
@pytest.mark.parametrize('op,offset',[(0x22,0x23),(0x26,0x20)])
def test_effective_address_wraps_to32bits(op,offset):
 result,_=execute(code([instruction(op,4,5,offset),0,*finish()]),ENTRY,[0xfffffff0,INITIAL],bytearray.fromhex('11223344'),0x10)
 assert result==0x44332211
def test_new_partial_load_still_cancels_on_immediate_gpr_write():
 result,_=execute(code([instruction(0x22,4,5,3),0x24050007,*finish()]),ENTRY,[BASE,INITIAL],bytearray.fromhex('11223344'),BASE)
 assert result==7

def byte_merge(register,word,op,lane):
 result=bytearray(register)
 if op==0x22:result[3-lane:4]=word[:lane+1]
 else:result[:4-lane]=word[lane:]
 return bytes(result)
@pytest.mark.parametrize('op',[0x22,0x26,0x2a,0x2e])
def test_randomized_byte_oracle(op):
 rng=random.Random('generic byte oracle '+str(op))
 for case in range(1024):
  register=rng.randbytes(4);word=rng.randbytes(4);lane=case%4;memory=bytearray(word)
  if op in[0x22,0x26]:
   expected=byte_merge(register,word,op,lane)
   result,_=execute(code([instruction(op,4,5,lane),0,*finish()]),ENTRY,[BASE,int.from_bytes(register,'little')],memory,BASE)
   assert result.to_bytes(4,'little')==expected and bytes(memory)==word
  else:
   expected=bytearray(word)
   if op==0x2a:expected[:lane+1]=register[3-lane:]
   else:expected[lane:]=register[:4-lane]
   execute(code([instruction(op,4,5,lane),0x03e00008,0]),ENTRY,[BASE,int.from_bytes(register,'little')],memory,BASE)
   assert memory==expected
@pytest.mark.parametrize('first',[0x22,0x26])
@pytest.mark.parametrize('second',[0x22,0x26])
@pytest.mark.parametrize('left_lane',range(4))
@pytest.mark.parametrize('right_lane',range(4))
def test_consecutive_merge_combinations(first,second,left_lane,right_lane):
 a=bytes.fromhex('11223344');b=bytes.fromhex('55667788');initial=INITIAL.to_bytes(4,'little')
 expected=byte_merge(byte_merge(initial,a,first,left_lane),b,second,right_lane)
 result,_=execute(code([instruction(first,4,5,left_lane),instruction(second,4,5,4+right_lane),0,*finish()]),ENTRY,[BASE,INITIAL],bytearray(a+b),BASE)
 assert result.to_bytes(4,'little')==expected
def test_partial_result_cancels_after_forwarding_previous_lw():
 result,_=execute(code([instruction(0x23,4,5,4),instruction(0x26,4,5,1),0x24050007,*finish()]),ENTRY,[BASE,INITIAL],bytearray.fromhex('11223344fafbfcfd'),BASE)
 assert result==7
def test_store_base_does_not_bypass_pending_load():
 memory=bytearray.fromhex('1122334400000020');regs=[]
 execute(code([instruction(0x23,6,4,0),instruction(0x2e,4,5,1),0x03e00008,0]),ENTRY,[BASE,INITIAL,BASE+4],memory,BASE,registers_out=regs)
 assert memory[:4]==bytes.fromhex('11d4c3b2')and regs[4]==0x20000000
@pytest.mark.parametrize('op,expected',[(0x22,0x44332211),(0x26,0x44332211)])
def test_partial_load_in_branch_delay_slot(op,expected):
 displacement=3 if op==0x22 else 0
 program=code([0x10000002,instruction(op,4,5,displacement),0x24050007,0,*finish()])
 result,_=execute(program,ENTRY,[BASE,INITIAL],bytearray.fromhex('11223344'),BASE)
 assert result==expected
@pytest.mark.parametrize('op',[0x22,0x26])
def test_partial_load_requires_mapped_aligned_word_in_this_ram_model(op):
 with pytest.raises(ValueError,match='outside mapped data'):
  execute(code([instruction(op,4,5,0),0,*finish()]),ENTRY,[BASE,INITIAL],bytearray([0x11]),BASE)
