#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

int32_t EGSDisplayGetHMDSector(uint32_t hmd)
{
    uint32_t position[3];
    position[0] = *SF_DRAFT_PTR(uint32_t,
        *SF_DRAFT_PTR(uint32_t, hmd + 12u) + 20u);
    position[1] = *SF_DRAFT_PTR(uint32_t,
        *SF_DRAFT_PTR(uint32_t, hmd + 12u) + 24u);
    position[2] = *SF_DRAFT_PTR(uint32_t,
        *SF_DRAFT_PTR(uint32_t, hmd + 12u) + 28u);
    position[1] = 0u - position[1];
    return EGSDisplayGetPointSector(SF_UPSTREAM_GUEST_ADDRESS(position));
}
