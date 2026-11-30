#include "game_draft.h"
static uint32 regs[32],events[4][3],event_count,force_readback,readback;
static void record(uint32 kind,uint32 a,uint32 b)
{if(event_count>=4u)sf_numeric_gte_contract_failure();events[event_count][0]=kind;events[event_count][1]=a;events[event_count][2]=b;++event_count;}
SF_TEST_EXPORT void sf_test_root0_configure(uint32 seed,uint32 force,uint32 count)
{uint32 i;for(i=0;i<32u;++i)regs[i]=seed^(0x01020304u*(i+1u));event_count=0;force_readback=force;readback=count;}
SF_TEST_EXPORT uint32 sf_test_root0_register(uint32 i){return i<32u?regs[i]:0u;}
SF_TEST_EXPORT uint32 sf_test_root0_event_count(void){return event_count;}
SF_TEST_EXPORT uint32 sf_test_root0_event(uint32 i,uint32 field){return i<event_count && field<3u?events[i][field]:0u;}
void sf_gte_write_data(uint32 index,uint32 bits)
{
    uint32 mask=0x80000000u,count=0u,sign=bits>>31;
    if(index!=30u)sf_numeric_gte_contract_failure();
    while(mask!=0u && ((bits&mask)!=0u)==(sign!=0u)){++count;mask>>=1;}
    record(1,index,bits);regs[30]=bits;regs[31]=count;
}
uint32 sf_gte_read_data(uint32 index)
{uint32 result;if(index!=31u)sf_numeric_gte_contract_failure();result=force_readback?readback:regs[31];record(2,index,result);return result;}
void sf_test_root0_note_lookup(sint32 index){record(3,(uint32)index,0u);}
SF_TEST_EXPORT uint32 sf_test_root0_guest_address(const void *pointer){return sf_draft_guest_address(pointer);}
