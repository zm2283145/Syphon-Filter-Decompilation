/* Prototype-named routine; original translation unit and formal types unknown. */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

uint32 EGSDisplayAddMovie(uint32 display)
{
    uint16 flags = *SF_DRAFT_PTR(uint16, display + 6u);
    if (flags & 2u)
        return 29u;
    *SF_DRAFT_PTR(uint16, display + 6u) = (uint16)(flags | 2u);
    return 0u;
}
