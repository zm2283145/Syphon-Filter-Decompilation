/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* EGSAnimShowDetailDef: relocation_edge_corroborated_candidate; file: direct_compiled_path_reference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
sint32 sf_EGSAnimShowDetailDef(sint32 object)
{
    uint32 descriptor, flags;
    FUNCTION_MARKER(0x800D8F60u, "SCUS_942.40");
    descriptor = r_u32((uint32)object + 16u);
    if (!r_u32(descriptor + 36u))
        sf_EGSDebugAssert(1, 0u, 0x80013900u, 419);
    flags = r_u8((uint32)object + 10u) | 4u;
    w_u8((uint32)object + 10u, (uint8)flags);
    return sf_EGSAnimInitBox(descriptor, r_u32(descriptor + 36u));
}
