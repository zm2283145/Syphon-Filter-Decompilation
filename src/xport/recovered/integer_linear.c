#include "game_draft.h"
#include "../../../include/sf/integer_math.h"
sint32 sf_EGSMathINT_ValueGetScaleForMultiplication(sint32 value,uint32 output)
{
    FUNCTION_MARKER(0x800DA5C0u,"SCUS_942.40");
    value=(int32_t)(value<0?-(SfLinearWide)value:(SfLinearWide)value);
    if(value<=0x4000)*SF_DRAFT_PTR(uint32,output)=0u;
    else if(value<=0x40000)*SF_DRAFT_PTR(uint32,output)=4u;
    else if(value<=0x400000)*SF_DRAFT_PTR(uint32,output)=8u;
    else if(value<=0x4000000)*SF_DRAFT_PTR(uint32,output)=12u;
    else *SF_DRAFT_PTR(uint32,output)=17u;
    return 0;
}
sint32 sf_EGSMathINT_Solve2LinearEquationsIn2Unknowns(uint32 input,uint32 output)
{
    int32_t a=*SF_DRAFT_PTR(volatile int32_t,input),b=*SF_DRAFT_PTR(volatile int32_t,input+4u),c=*SF_DRAFT_PTR(volatile int32_t,input+8u);
    int32_t d=*SF_DRAFT_PTR(volatile int32_t,input+12u),e=*SF_DRAFT_PTR(volatile int32_t,input+16u),f=*SF_DRAFT_PTR(volatile int32_t,input+20u);
    uint32 determinant=SF_LINEAR_PRODUCT(b,d)-SF_LINEAR_PRODUCT(e,a);
    FUNCTION_MARKER(0x800DA52Cu,"SCUS_942.40");
    *SF_DRAFT_PTR(volatile uint32,output+8u)=determinant;
    *SF_DRAFT_PTR(volatile uint32,output)=determinant;
    *SF_DRAFT_PTR(volatile uint32,output+4u)=SF_LINEAR_PRODUCT(f,b)-SF_LINEAR_PRODUCT(c,e);
    *SF_DRAFT_PTR(volatile uint32,output+12u)=SF_LINEAR_PRODUCT(c,d)-SF_LINEAR_PRODUCT(f,a);
    return *SF_DRAFT_PTR(volatile uint32,output)==0;
}
