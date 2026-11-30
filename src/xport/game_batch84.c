#include "symbol_addresses.h"
#include "game_draft.h"

void sub_8013E9D0(sint32 value)
{
    FUNCTION_MARKER(0x8013E9D0u, "MOVIE.DEP.OVL");
    if (!value)
        sf_ResetCallback();
    sub_8013EC90((uint32)value);
}
