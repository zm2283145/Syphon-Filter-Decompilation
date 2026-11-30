/* Behavior-only portable numerics; not PS1 matching slots. */
#include "sf/recovered.h"

int32_t EGSMathFIXMul(int32_t first,int32_t second)
{
    SfNumericInt64 product=(SfNumericInt64)first*(SfNumericInt64)second;
    SfNumericUInt64 magnitude=product<0?(SfNumericUInt64)(-product):(SfNumericUInt64)product;
    uint32_t truncated=(uint32_t)(magnitude>>12);
    if(product<0){
        /* The original negative path ends in trapping SUB, not SUBU. */
        if(truncated==0x80000000u)sf_numeric_arithmetic_overflow();
        return (int32_t)(0u-truncated);
    }
    return (int32_t)truncated;
}

int32_t SquareRoot12(int32_t value)
{
    uint32_t bits=(uint32_t)value;
    uint32_t scan=value<0?~bits:bits;
    uint32_t leading=32u,even,normalized,shift;
    int32_t exponent,index;
    uint32_t sample;
    if(scan!=0u){
        leading=0u;
        while((scan&0x80000000u)==0u){scan<<=1;++leading;}
    }
    if(leading==32u)return 0;
    even=leading&~1u;
    exponent=(19-(int32_t)even)/2;
    /* Signed division rounds toward0, while the original SRA rounds negative
     * odd exponents down. This branch states that difference explicitly. */
    if(even>19u)--exponent;
    if(even>=24u)normalized=bits<<(even-24u);
    else{
        shift=24u-even;
        normalized=bits>>shift;
        if(value<0)normalized|=0xffffffffu<<(32u-shift);
    }
    index=(int32_t)normalized-64;
    sample=(uint32_t)(int32_t)sf_numeric_square_root12_view(index);
    if(exponent>=0)return (int32_t)(sample<<(uint32_t)exponent);
    return (int32_t)(sample>>(uint32_t)(-exponent));
}
