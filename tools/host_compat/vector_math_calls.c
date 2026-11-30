/* Independent test-only ABI contracts. No original numeric algorithms/data. */
#include "sf/recovered.h"
#include "game_draft.h"
static uint32 which,input_address,output_address,first_result,second_result,root0_result,root12_result,seed,flags,count,mul_count;
static uint32 events[3][4];
#define G32(a) (*SF_DRAFT_PTR(volatile uint32,(a)))
SF_TEST_EXPORT void sf_test_vector_math_configure(uint32 kind,uint32 input,uint32 output,uint32 first,uint32 second,uint32 root0,uint32 root12,uint32 value,uint32 mutations)
{which=kind;input_address=input;output_address=output;first_result=first;second_result=second;root0_result=root0;root12_result=root12;seed=value;flags=mutations;count=0;mul_count=0;}
SF_TEST_EXPORT uint32 sf_test_vector_math_event_count(void){return count;}
SF_TEST_EXPORT uint32 sf_test_vector_math_event(uint32 index,uint32 field)
{return index<count && index<3u && field<4u?events[index][field]:0u;}
#ifndef SF_ROOT0_CONTRACT_TEST
static void record(uint32 kind,uint32 first,uint32 second)
{
    uint32 *row=events[count<3u?count:2u];
    row[0]=kind;row[1]=first;row[2]=second;row[3]=0;++count;
}
#endif
#ifdef SF_VECTOR_MATH_CONTRACT_TEST
int32_t EGSMathFIXMul(int32_t first,int32_t second)
{
    uint32 value;
    uint32 first_axis=which==2u?1u:0u,second_axis=which==1u?1u:2u;
    record(1,(uint32)first,(uint32)second);
    if(mul_count==0u){
        if(flags&1u)G32(input_address+4u*second_axis)^=seed;
        if(flags&2u)G32(output_address)=seed^0x55aa0011u;
        value=first_result;
    }else{
        if(flags&4u){G32(input_address+4u*first_axis)^=seed;G32(input_address+4u*second_axis)^=(seed<<1)|(seed>>31);}
        value=second_result;
    }
    ++mul_count;return (int32_t)value;
}
#endif
#ifndef SF_ROOT0_CONTRACT_TEST
static void mutate_root(void)
{
    if(which>=4u){
        if(flags&1u)G32(input_address+(which==5u?4u:0u))^=seed;
        if(flags&2u)G32(output_address)=seed^0x66778899u;
    }else if(flags&8u){G32(input_address+(which==3u?8u:0u))^=seed;G32(output_address)=seed^0x66778899u;}
}
#endif
#ifndef SF_ROOT0_CONTRACT_TEST
int32_t SquareRoot0(int32_t value)
{record(2,(uint32)value,0);mutate_root();return (int32_t)root0_result;}
#endif
#ifdef SF_VECTOR_MATH_CONTRACT_TEST
int32_t SquareRoot12(int32_t value)
{record(3,(uint32)value,0);mutate_root();return (int32_t)root12_result;}
#endif
/* Preserve the old XZ test API without owning a second SDK provider. */
SF_TEST_EXPORT void sf_test_xz_configure(uint32 input,uint32 output,uint32 first,uint32 second,uint32 root,uint32 value,uint32 mutations)
{sf_test_vector_math_configure(3u,input,output,first,second,0u,root,value,mutations);}
SF_TEST_EXPORT uint32 sf_test_xz_event_count(void){return count;}
SF_TEST_EXPORT uint32 sf_test_xz_event(uint32 index,uint32 field)
{
    uint32 value=sf_test_vector_math_event(index,field);
    return field==0u && value==3u?2u:value;
}
/* Existing production SDK name; the typed sf_SquareRoot0 adapter is compiled
 * from the actual production_dependencies.c in every rehearsal profile. */
#ifndef SF_ROOT0_CONTRACT_TEST
SF_TEST_EXPORT uint32 sub_800EA904(sint32 value){return (uint32)SquareRoot0(value);}
#endif
