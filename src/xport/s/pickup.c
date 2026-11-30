/* Confirmed path s/pickup.c; function placement uses name-prefix inference. */
#include "game_draft.h"

sint32 sf_PickupSetDataIDs(uint32 packed_id, uint32 category_id, uint32 item_id)
{
    FUNCTION_MARKER(0x8008C900u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, category_id) = (packed_id & 0x80u) != 0u;
    *SF_DRAFT_PTR(uint16, item_id) = (uint16)(packed_id & 0x3fu);
    return packed_id & 0x3fu;
}
