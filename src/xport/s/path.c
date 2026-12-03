/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* PathSetPositionToPoint: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch146.c; this retained body now exactly matches retail64.
 * Original source/TU inference and formal ABI uncertainty remain unchanged. */
sint32 sf_PathSetPositionToPoint(sint32 entity, sint32 index)
{
    sint32 position[3];
    FUNCTION_MARKER(0x80022AA8u, "SCUS_942.40");
    sub_800229F0(entity, index, sf_draft_guest_address(position));
    return sf_EGSFrameSetPosition(r_u32(r_u32((uint32)entity + 8u) + 12u), 0, (sint32)sf_draft_guest_address(position));
}

/* sub_80022994: direct original assertion filename/line ownership of
 * s/path.c; moved unchanged from game_batch146.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_80022994(sint32 entity)
{
    uint32 handle, path = 0u;
    FUNCTION_MARKER(0x80022994u, "SCUS_942.40");
    if ((uint8)sf_LevelGetPathInfo(r_s16((uint32)entity + 2u), sf_draft_guest_address(&handle), sf_draft_guest_address(&path)) != 1u)
        sf_EGSDebugAssert(1, 0, 0x8001026Cu, 307);
    return (sint32)r_u32(path);
}

/* sub_800229F0: direct original assertion filename/line ownership of
 * s/path.c; moved unchanged from game_batch146.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_800229F0(sint32 entity, sint32 index, uint32 output)
{
    uint32 handle, path = 0u;
    uint32 offset;
    sint32 value;
    FUNCTION_MARKER(0x800229F0u, "SCUS_942.40");
    if ((uint8)sf_LevelGetPathInfo(r_s16((uint32)entity + 2u), sf_draft_guest_address(&handle), sf_draft_guest_address(&path)) != 1u)
        sf_EGSDebugAssert(1, 0, 0x8001026Cu, 329);
    offset = (uint32)index << 3;
    value = r_s16(r_u32(path + 4u) + offset);
    sf_character_event_write(output, (uint32)value, 4u);
    value = r_s16(r_u32(path + 4u) + offset + 2u);
    sf_character_event_write(output + 4u, (uint32)value, 4u);
    value = r_s16(r_u32(path + 4u) + offset + 4u);
    sf_character_event_write(output + 8u, (uint32)value, 4u);
    return value;
}
