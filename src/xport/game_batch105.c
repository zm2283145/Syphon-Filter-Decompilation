#include "symbol_addresses.h"
#include "game_draft.h"

sint32 sf_GsSetLightMode(sint32 mode)
{
    FUNCTION_MARKER(0x800E9B44u, "SCUS_942.40");
    if (mode == 1)
    {
        w_u32(SF_ADDR_GsLIGHT_MODE, (uint32)mode);
        return 1;
    }
    if (mode < 2)
    {
        if (mode == 0)
        {
            w_u32(SF_ADDR_GsLIGHT_MODE, 0u);
            return 2;
        }
    }
    else if (mode == 2 || mode == 3)
    {
        w_u32(SF_ADDR_GsLIGHT_MODE, (uint32)mode);
        return 3;
    }
    return sf_printf(SF_DRAFT_PTR(char, 0x80013D2Cu), mode);
}
