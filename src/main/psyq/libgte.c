/* SF1 unit: square_root0_behavior */
/* Behavior-only scalar recovery; no GTE/backend/exact matching claim. */
#include "sf/recovered.h"
int32_t SquareRoot0(int32_t value)
{
    uint32_t bits=(uint32_t)value,scan=value<0?~bits:bits;
    uint32_t leading=32u,even,normalized,shift,sample;
    int32_t index;
    if(scan!=0u){leading=0u;while((scan&0x80000000u)==0u){scan<<=1;++leading;}}
    if(leading==32u)return 0;
    even=leading&~1u;
    if(even>=24u)normalized=bits<<(even-24u);
    else{
        shift=24u-even;normalized=bits>>shift;
        if(value<0)normalized|=0xffffffffu<<(32u-shift);
    }
    index=(int32_t)normalized-64;
    sample=(uint32_t)(int32_t)sf_numeric_square_root12_view(index);
    sample<<=(31u-even)/2u;
    return (int32_t)(sample>>12);
}

/* SF1 unit: main_a_retail_state part 14 of 15 */
int32_t rcos(int32_t angle)
{
    uint32_t args[1];
    args[0] = (uint32_t)angle;
    return (int32_t)sf_draft_call(0x800EA474u, 1u, args);
}


/* SF1 unit: main_a_retail_state part 9 of 15 */
int32_t rsin(int32_t angle)
{
    uint32_t args[1];
    args[0] = (uint32_t)angle;
    return (int32_t)sf_draft_call(0x800EA3A4u, 1u, args);
}

/* SF1 unit: numeric_behavior part 2 of 2 */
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

