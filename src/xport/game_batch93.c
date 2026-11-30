#include "symbol_addresses.h"
#include "game_draft.h"

sint32 sub_8013D830(void)
{
    FUNCTION_MARKER(0x8013D830u, "MOVIE.DEP.OVL");
    sint32 status = sf_EGSFileRewind(r_u32(0x801419E0u));
    if (status)
    {
        sub_8013E8F4();
        return status;
    }
    sf_StSetMask(1, 1, (sint32)r_u32(0x801419ECu));
    sf_StClearRing();
    w_u8(0x80141A2Eu, 1u);
    return 0;
}
