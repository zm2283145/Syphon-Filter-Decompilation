#include "game_draft.h"

sint32 sf_EGSMathFIX_VectorGetXZComponent(uint32 input,uint32 output)
{
    sint32 squared[2];
    sint32 x,z;
    FUNCTION_MARKER(0x800DA15Cu,"SCUS_942.40");
    x=*SF_DRAFT_PTR(volatile sint32,input);
    squared[0]=sf_EGSMathFIXMul(x,x);
    z=*SF_DRAFT_PTR(volatile sint32,input+8u);
    squared[1]=sf_EGSMathFIXMul(z,z);
    *SF_DRAFT_PTR(volatile sint32,output)=sf_SquareRoot12((sint32)((uint32)squared[0]+(uint32)squared[1]));
    return 0;
}

sint32 sf_EGSMathINT_VectorGetXZComponent(uint32 input,uint32 output)
{
    uint32 x,z;
    FUNCTION_MARKER(0x800DA108u,"SCUS_942.40");
    x=*SF_DRAFT_PTR(volatile uint32,input);
    z=*SF_DRAFT_PTR(volatile uint32,input+8u);
    *SF_DRAFT_PTR(volatile sint32,output)=sf_SquareRoot0((sint32)(x*x+z*z));
    return 0;
}

sint32 sf_EGSMathFIX_VectorGetXYComponent(uint32 input,uint32 output)
{
    sint32 squared[2];
    sint32 x,y;
    FUNCTION_MARKER(0x800DA214u,"SCUS_942.40");
    x=*SF_DRAFT_PTR(volatile sint32,input);
    squared[0]=sf_EGSMathFIXMul(x,x);
    y=*SF_DRAFT_PTR(volatile sint32,input+4u);
    squared[1]=sf_EGSMathFIXMul(y,y);
    *SF_DRAFT_PTR(volatile sint32,output)=sf_SquareRoot12((sint32)((uint32)squared[0]+(uint32)squared[1]));
    return 0;
}

sint32 sf_EGSMathFIX_VectorGetYZComponent(uint32 input,uint32 output)
{
    sint32 squared[2];
    sint32 y,z;
    FUNCTION_MARKER(0x800DA2CCu,"SCUS_942.40");
    y=*SF_DRAFT_PTR(volatile sint32,input+4u);
    squared[0]=sf_EGSMathFIXMul(y,y);
    z=*SF_DRAFT_PTR(volatile sint32,input+8u);
    squared[1]=sf_EGSMathFIXMul(z,z);
    *SF_DRAFT_PTR(volatile sint32,output)=sf_SquareRoot12((sint32)((uint32)squared[0]+(uint32)squared[1]));
    return 0;
}

sint32 sf_EGSMathINT_VectorGetXYComponent(uint32 input,uint32 output)
{
    uint32 x,y;
    FUNCTION_MARKER(0x800DA1C0u,"SCUS_942.40");
    x=*SF_DRAFT_PTR(volatile uint32,input);
    y=*SF_DRAFT_PTR(volatile uint32,input+4u);
    *SF_DRAFT_PTR(volatile sint32,output)=sf_SquareRoot0((sint32)(x*x+y*y));
    return 0;
}

sint32 sf_EGSMathINT_VectorGetYZComponent(uint32 input,uint32 output)
{
    uint32 y,z;
    FUNCTION_MARKER(0x800DA278u,"SCUS_942.40");
    y=*SF_DRAFT_PTR(volatile uint32,input+4u);
    z=*SF_DRAFT_PTR(volatile uint32,input+8u);
    *SF_DRAFT_PTR(volatile sint32,output)=sf_SquareRoot0((sint32)(y*y+z*z));
    return 0;
}
