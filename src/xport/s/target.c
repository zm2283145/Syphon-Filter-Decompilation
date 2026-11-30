/* Confirmed path s/target.c; function placement uses name-prefix inference.
 * Offset-based names retain uncertainty about the individual IDs/counters. */
#include "game_draft.h"

void sf_TargetClear(uint32 owner)
{
    uint32 target, flags, value;
    FUNCTION_MARKER(0x800334F0u, "SCUS_942.40");
    target = *SF_DRAFT_PTR(uint32, owner + 0x14u);
    *SF_DRAFT_PTR(uint16, target) = 0xffffu;
    *SF_DRAFT_PTR(uint16, target + 0xbcu) = 0xffffu;
    *SF_DRAFT_PTR(uint16, target + 0x5eu) = 0xffffu;
    flags = *SF_DRAFT_PTR(uint32, target + 4u);
    value = *SF_DRAFT_PTR(uint32, target + 0xacu);
    *SF_DRAFT_PTR(uint32, target + 0xd4u) = 0;
    *SF_DRAFT_PTR(uint32, target + 0xb8u) = 0;
    *SF_DRAFT_PTR(uint32, target + 0xc0u) = 0;
    *SF_DRAFT_PTR(uint32, target + 4u) = flags & ~2u;
    *SF_DRAFT_PTR(uint32, target + 0xb0u) = value;
}
