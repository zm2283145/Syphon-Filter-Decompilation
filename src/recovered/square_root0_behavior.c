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
