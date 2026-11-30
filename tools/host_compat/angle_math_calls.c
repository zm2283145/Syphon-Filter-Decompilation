/* Explicit arithmetic ABI probes, not magnitude/trigonometric algorithms. */
#include "sf/recovered.h"
#include "game_draft.h"
static uint32 input_address,output_address,magnitude_word,magnitude_result,angle_word,seed,flags,count;
static uintptr_t events[4][8];
#define G32(a) (*SF_DRAFT_PTR(volatile uint32,(a)))
SF_TEST_EXPORT void sf_test_angle_configure(uint32 input,uint32 output,uint32 horizontal,uint32 status,uint32 angle,uint32 value,uint32 mutations)
{input_address=input;output_address=output;magnitude_word=horizontal;magnitude_result=status;angle_word=angle;seed=value;flags=mutations;count=0;}
SF_TEST_EXPORT uint32 sf_test_angle_event_count(void){return count;}
SF_TEST_EXPORT uintptr_t sf_test_angle_event(uint32 index,uint32 field)
{return index<count && index<4u && field<8u?events[index][field]:0u;}
static uintptr_t *record(uint32 kind,uintptr_t a,uintptr_t b)
{
    uint32 i;
    uintptr_t *row=events[count<4u?count:3u];
    for(i=0;i<8u;++i)row[i]=0;
    row[0]=kind;row[1]=a;row[2]=b;++count;return row;
}
#ifdef SF_MAGNITUDE_CONTRACT_TEST
int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input,int32_t *output)
{
    const volatile uint32_t *p=input->word;
    uint32 x=p[0],z=p[2];
    uintptr_t *row=record(1,(uintptr_t)input,(uintptr_t)output);
    row[3]=x;row[4]=z;
    if(flags&1u)G32(input_address+4u)^=seed;
    if(flags&2u)G32(output_address)=seed^0x55aa0011u;
    /* The inspected real magnitude callee always writes this one word. Do
     * not read it before the write or fabricate its neighboring stack pad. */
    *(volatile int32_t *)output=(int32_t)magnitude_word;
    return (int32_t)magnitude_result;
}
#endif
int32_t ratan2(int32_t first,int32_t second)
{
    record(2,(uint32)first,(uint32)second);
    if(flags&4u){G32(input_address)^=seed;G32(input_address+8u)^=seed<<1;}
    if(flags&8u)G32(output_address)=seed^0x66778899u;
    return (int32_t)angle_word;
}
