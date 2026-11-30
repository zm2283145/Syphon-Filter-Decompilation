/* Optional host/port-API contract candidate, not enabled production code. */
#include "game_draft.h"
sint32 sf_SquareRoot0(sint32 value)
{
    uint32 bits=(uint32)value,leading,even,normalized,shift,sample;
    sint32 index;
    FUNCTION_MARKER(0x800EA904u,"SCUS_942.40");
    sf_gte_write_data(30u,bits);
    leading=sf_gte_read_data(31u);
    if(leading==0u || leading>32u)sf_numeric_gte_contract_failure();
    if(leading==32u){
        if(bits!=0u && bits!=0xffffffffu)sf_numeric_gte_contract_failure();
        return 0;
    }
    even=leading&~1u;
    if(even>=24u)normalized=bits<<(even-24u);
    else{
        shift=24u-even;normalized=bits>>shift;
        if(value<0)normalized|=0xffffffffu<<(32u-shift);
    }
    index=(sint32)(normalized-64u);
    if((value>=0 && (index<0 || index>191)) ||
       (value<0 && (index < -320 || index > -129)))sf_numeric_gte_contract_failure();
    sample=(uint32)(sint32)sf_numeric_guest_square_root12_view(index);
    sample<<=(31u-even)/2u;
    return (sint32)(sample>>12);
}
