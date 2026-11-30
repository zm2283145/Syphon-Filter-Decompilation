#include "symbol_addresses.h"
#include "game_draft.h"

uint32 sub_80027DF8(void)
{
    uint32 flag;
    FUNCTION_MARKER(0x80027DF8u, "SCUS_942.40");
    flag = r_u32(SF_ADDR_gSniperMode);
    if (flag != 0u)
        return (uint32)sf_CASRequestAction((sint32)r_u32(SF_ADDR_gPlayerOffset), 13);
    return flag;
}
