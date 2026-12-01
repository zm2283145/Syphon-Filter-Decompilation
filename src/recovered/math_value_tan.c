#include "sf/recovered.h"

int32_t EGSMath_ValueTan(int32_t value,int32_t *output)
{
    int32_t sine;
    uint32_t cosine;
    sine=sf_rsin(value);
    cosine=(uint32_t)sub_800EA474(value);
    if(cosine==0)
    {
        *output=0;
        return 7;
    }
    *output=sf_EGSMathFIXDiv(sine,cosine);
    return 0;
}
