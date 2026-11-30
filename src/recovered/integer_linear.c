#include "sf/recovered.h"
int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value,uint32_t *output)
{
    value=(int32_t)(value<0?-(SfLinearWide)value:(SfLinearWide)value);
    if(value<=0x4000)SF_LINEAR_WRITE(output,0,0u);
    else if(value<=0x40000)SF_LINEAR_WRITE(output,0,4u);
    else if(value<=0x400000)SF_LINEAR_WRITE(output,0,8u);
    else if(value<=0x4000000)SF_LINEAR_WRITE(output,0,12u);
    else SF_LINEAR_WRITE(output,0,17u);
    return 0;
}

int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input,uint32_t *output)
{
    int32_t a=SF_LINEAR_READ(input,0),b=SF_LINEAR_READ(input,1),c=SF_LINEAR_READ(input,2);
    int32_t d=SF_LINEAR_READ(input,3),e=SF_LINEAR_READ(input,4),f=SF_LINEAR_READ(input,5);
    uint32_t determinant=SF_LINEAR_PRODUCT(b,d)-SF_LINEAR_PRODUCT(e,a);
    SF_LINEAR_WRITE(output,2,determinant);
    SF_LINEAR_WRITE(output,0,determinant);
    SF_LINEAR_WRITE(output,1,SF_LINEAR_PRODUCT(f,b)-SF_LINEAR_PRODUCT(c,e));
    SF_LINEAR_WRITE(output,3,SF_LINEAR_PRODUCT(c,d)-SF_LINEAR_PRODUCT(f,a));
    return SF_LINEAR_READ(output,0)==0;
}
