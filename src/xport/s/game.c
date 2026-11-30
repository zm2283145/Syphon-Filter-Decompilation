/* Confirmed original relative path: s/game.c.
 * Individual entries below have direct compiled assertion ownership.
 * Bodies are authored port drafts; original source text has not survived. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* sub_80016D34: direct original assertion filename/line ownership of
 * s/game.c; moved unchanged from game_native_untranslated.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
uint32 sub_80016D34(uint32 entity)
{
    uint16 count;
    uint32 offset;
    FUNCTION_MARKER(0x80016D34u, "SCUS_942.40");
    if (r_s16(0x80115CB2u) >= 30)
        sf_EGSDebugAssert(1, 0u, 0x800100FCu, 415);
    count = r_u16(0x80115CB2u);
    offset = (uint32)(sint32)(sint16)count * 4u;
    w_u16(0x80115CB2u, (uint16)(count + 1u));
    w_u32(0x80118330u + offset, entity);
    return offset;
}
