#include "symbol_addresses.h"
#include "game_draft.h"

sint32 sub_8013D8A0(void)
{
    FUNCTION_MARKER(0x8013D8A0u, "MOVIE.DEP.OVL");
    sf_EGSFileStreamPlay((sint32)r_u32(0x801419E0u), 0, 0);
    sf_StSetMask(0, 1, (sint32)r_u32(0x801419ECu));
    w_u8(0x80141A2Eu, 0u);
    return 0;
}
