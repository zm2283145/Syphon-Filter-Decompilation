#include "sf/recovered.h"

int32_t PhysicsGobjBasicInit(const SfPhysicsGobj *object, uint32_t parameter, uint32_t mode)
{
    SfPhysicsState *physics;
    if (object != NULL) {
        physics = (SfPhysicsState *)(uintptr_t)object->physics;
        if (physics != NULL)
            goto initialize_state;
    }
    return 0;

initialize_state:
    physics->parameter_104 = parameter;
    /* Reload: the preceding store can overlap the owner's pointer. */
    ((SfPhysicsState *)(uintptr_t)object->physics)->mode = (uint8_t)mode;
    return 1;
}
