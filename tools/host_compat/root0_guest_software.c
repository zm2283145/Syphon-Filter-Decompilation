/* Host-only candidate; production keeps the existing raw SDK adapter. */
#include "game_draft.h"
sint32 sf_SquareRoot0(sint32 value)
{
    uint32 bits=(uint32)value,scan=value<0?~bits:bits;
    uint32 leading=32u,even,normalized,shift,sample;
    sint32 index;
    FUNCTION_MARKER(0x800EA904u,"SCUS_942.40");
    if(scan!=0u){leading=0u;while((scan&0x80000000u)==0u){scan<<=1;++leading;}}
    if(leading==32u)return 0;
    even=leading&~1u;
    if(even>=24u)normalized=bits<<(even-24u);
    else{
        shift=24u-even;normalized=bits>>shift;
        if(value<0)normalized|=0xffffffffu<<(32u-shift);
    }
    index=(sint32)normalized-64;
    sample=(uint32)(sint32)sf_numeric_guest_square_root12_view(index);
    sample<<=(31u-even)/2u;
    return (sint32)(sample>>12);
}
