/* Confirmed path s/egsmisc.c; placement of this routine is prefix inference. */
#include "game_draft.h"

void sf_EGSMiscMemset(uint32 destination, uint32 reserved, uint32 byte_count)
{
    FUNCTION_MARKER(0x800DE7FCu, "SCUS_942.40");
    (void)reserved;
    while (byte_count >= 4u) {
        *SF_DRAFT_PTR(uint32, destination) = 0xffffffffu;
        byte_count -= 4u;
        destination += 4u;
    }
}
