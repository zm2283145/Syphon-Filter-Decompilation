#include "game_draft.h"

/* Original source-file ownership is unresolved. */
sint32 sf_EGSMath_VectorNegate(uint32 source, uint32 output)
{
    FUNCTION_MARKER(0x800D9E64u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, output) = 0u - *SF_DRAFT_PTR(uint32, source);
    *SF_DRAFT_PTR(uint32, output + 4u) = 0u - *SF_DRAFT_PTR(uint32, source + 4u);
    *SF_DRAFT_PTR(uint32, output + 8u) = 0u - *SF_DRAFT_PTR(uint32, source + 8u);
    return 0;
}
