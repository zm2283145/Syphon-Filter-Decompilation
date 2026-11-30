/* Host-only scalar behavior candidates. Production SDK routes remain. */
#include "game_draft.h"

sint32 sf_EGSMathFIXMul(sint32 first,sint32 second)
{
    SfGuestNumericInt64 product=(SfGuestNumericInt64)first*(SfGuestNumericInt64)second;
    SfGuestNumericUInt64 magnitude=product<0?(SfGuestNumericUInt64)(-product):(SfGuestNumericUInt64)product;
    uint32 truncated=(uint32)(magnitude>>12);
    FUNCTION_MARKER(0x800C6D4Cu,"SCUS_942.40");
    if(product<0){
        if(truncated==0x80000000u)sf_numeric_arithmetic_overflow();
        return (sint32)(0u-truncated);
    }
    return (sint32)truncated;
}

sint32 sf_SquareRoot12(sint32 value)
{
    uint32 bits=(uint32)value;
    uint32 scan=value<0?~bits:bits;
    uint32 leading=32u,even,normalized,shift;
    sint32 exponent,index;
    uint32 sample;
    FUNCTION_MARKER(0x800EAC44u,"SCUS_942.40");
    if(scan!=0u){
        leading=0u;
        while((scan&0x80000000u)==0u){scan<<=1;++leading;}
    }
    if(leading==32u)return 0;
    even=leading&~1u;
    exponent=(19-(sint32)even)/2;
    if(even>19u)--exponent;
    if(even>=24u)normalized=bits<<(even-24u);
    else{
        shift=24u-even;
        normalized=bits>>shift;
        if(value<0)normalized|=0xffffffffu<<(32u-shift);
    }
    index=(sint32)normalized-64;
    sample=(uint32)(sint32)sf_numeric_guest_square_root12_view(index);
    if(exponent>=0)return (sint32)(sample<<(uint32)exponent);
    return (sint32)(sample>>(uint32)(-exponent));
}
