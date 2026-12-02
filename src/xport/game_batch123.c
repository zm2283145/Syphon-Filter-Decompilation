#include "symbol_addresses.h"
#include "game_draft.h"

/* Authored accepted implementation moved to overlays/movie/leaves.c. */

void sub_801412AC(void)
{
    uint32 enabled, index;
    FUNCTION_MARKER(0x801412ACu, "MOVIE.OVL");
    enabled = sf_EnterCriticalSection();
    for (index = 0u; index < 8u; ++index)
        CloseEventPSX(r_u32(0x80142AE4u + 4u * index));
    if (enabled == 1u)
        sf_ExitCriticalSection();
}

/* Authored accepted implementation moved to overlays/movie/leaves.c. */
