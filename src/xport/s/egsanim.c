/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* Behavior-verified reconstructions. The box API retains a reserved second
 * register argument: the original reads its box pointer from a2, not a1. */
uint32 sf_EGSAnimGetFrame(uint32 animation, uint32 output)
{
    FUNCTION_MARKER(0x800D8EB0u, "SCUS_942.40");
    if (animation == 0u)
        return 1u;
    *SF_DRAFT_PTR(uint32, output) = *SF_DRAFT_PTR(uint32, animation + 0x0cu);
    return 0u;
}

uint32 sf_EGSAnimGetBox(uint32 animation, uint32 reserved, uint32 output)
{
    uint32 source, a, b, c, d;
    FUNCTION_MARKER(0x800D8E60u, "SCUS_942.40");
    (void)reserved;
    source = *SF_DRAFT_PTR(uint32, animation + 0x10u);
    a = *SF_DRAFT_PTR(uint32, source); b = *SF_DRAFT_PTR(uint32, source + 4u);
    c = *SF_DRAFT_PTR(uint32, source + 8u); d = *SF_DRAFT_PTR(uint32, source + 12u);
    *SF_DRAFT_PTR(uint32, output) = a; *SF_DRAFT_PTR(uint32, output + 4u) = b;
    *SF_DRAFT_PTR(uint32, output + 8u) = c; *SF_DRAFT_PTR(uint32, output + 12u) = d;
    a = *SF_DRAFT_PTR(uint32, source + 16u); b = *SF_DRAFT_PTR(uint32, source + 20u);
    c = *SF_DRAFT_PTR(uint32, source + 24u); d = *SF_DRAFT_PTR(uint32, source + 28u);
    *SF_DRAFT_PTR(uint32, output + 16u) = a; *SF_DRAFT_PTR(uint32, output + 20u) = b;
    *SF_DRAFT_PTR(uint32, output + 24u) = c; *SF_DRAFT_PTR(uint32, output + 28u) = d;
    return 0u;
}

uint32 sf_EGSAnimSetBox(uint32 animation, uint32 reserved, uint32 input)
{
    uint32 destination, a, b, c, d;
    FUNCTION_MARKER(0x800D9008u, "SCUS_942.40");
    (void)reserved;
    destination = *SF_DRAFT_PTR(uint32, animation + 0x10u);
    a = *SF_DRAFT_PTR(uint32, input); b = *SF_DRAFT_PTR(uint32, input + 4u);
    c = *SF_DRAFT_PTR(uint32, input + 8u); d = *SF_DRAFT_PTR(uint32, input + 12u);
    *SF_DRAFT_PTR(uint32, destination) = a; *SF_DRAFT_PTR(uint32, destination + 4u) = b;
    *SF_DRAFT_PTR(uint32, destination + 8u) = c; *SF_DRAFT_PTR(uint32, destination + 12u) = d;
    a = *SF_DRAFT_PTR(uint32, input + 16u); b = *SF_DRAFT_PTR(uint32, input + 20u);
    c = *SF_DRAFT_PTR(uint32, input + 24u); d = *SF_DRAFT_PTR(uint32, input + 28u);
    *SF_DRAFT_PTR(uint32, destination + 16u) = a; *SF_DRAFT_PTR(uint32, destination + 20u) = b;
    *SF_DRAFT_PTR(uint32, destination + 24u) = c; *SF_DRAFT_PTR(uint32, destination + 28u) = d;
    return 0u;
}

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
