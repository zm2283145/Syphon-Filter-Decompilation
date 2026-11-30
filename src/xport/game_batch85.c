#include "symbol_addresses.h"
#include "game_draft.h"

uint32 sub_8013EC6C(uint32 source)
{
    FUNCTION_MARKER(0x8013EC6Cu, "MOVIE.DEP.OVL");
    return sf_DMACallback(1u, source);
}
