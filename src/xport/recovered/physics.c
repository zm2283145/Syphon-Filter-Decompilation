#include "game_draft.h"

/* Original file ownership and the meaning of parameter_104 remain unresolved. */
sint32 sf_PhysicsGobjBasicInit(sint32 object, sint32 parameter, sint8 mode)
{
    uint32 physics;
    FUNCTION_MARKER(0x800223E0u, "SCUS_942.40");
    if (object == 0)
        return 0;
    physics = *SF_DRAFT_PTR(uint32, (uint32)object + 0x0cu);
    if (physics == 0u)
        return 0;
    *SF_DRAFT_PTR(uint32, physics + 0x104u) = (uint32)parameter;
    physics = *SF_DRAFT_PTR(uint32, (uint32)object + 0x0cu);
    *SF_DRAFT_PTR(uint8, physics + 0x101u) = (uint8)mode;
    return 1;
}
