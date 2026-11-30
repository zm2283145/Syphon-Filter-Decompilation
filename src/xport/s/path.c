/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* PathSetPositionToPoint: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch146.c; upstream implementation remains unverified. */
sint32 sf_PathSetPositionToPoint(sint32 entity, sint32 index)
{
    sint32 position[3];
    FUNCTION_MARKER(0x80022AA8u, "SCUS_942.40");
    sub_800229F0(entity, index, sf_draft_guest_address(position));
    return sf_EGSFrameSetPosition(r_u32(r_u32((uint32)entity + 8u) + 12u), 0, (sint32)sf_draft_guest_address(position));
}
