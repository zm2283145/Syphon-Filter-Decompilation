/* Authored NPC wrapper grouping; original translation unit/formal types unknown. */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4100)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
sint32 NPCPathDeltaToAction(uint32 unused, uint32 context, uint32 point, uint32 output)
{
    uint32 reference, point_x, reference_x, point_z, reference_z;
    uint32 direction[3];
    reference = *SF_DRAFT_PTR(uint32, context + 12u);
    point_x = *SF_DRAFT_PTR(uint32, point);
    reference_x = *SF_DRAFT_PTR(uint32, reference);
    direction[1] = 0u;
    direction[0] = point_x - reference_x;
    point_z = *SF_DRAFT_PTR(uint32, point + 8u);
    reference_z = *SF_DRAFT_PTR(uint32, reference + 8u);
    direction[2] = point_z - reference_z;
    return GTEMath_VectorNormal(SF_UPSTREAM_GUEST_ADDRESS(direction), output);
}
#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
