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
#ifdef SF_PS1_MATCHING
    physics->parameter_104 = parameter;
    /* Reload: the preceding store can overlap the owner's pointer. */
    ((SfPhysicsState *)(uintptr_t)object->physics)->mode = (uint8_t)mode;
#else
    /* Both accesses are ordered: the parameter store can replace the owner
     * pointer itself, despite the two independently authored struct views. */
    ((volatile SfPhysicsState *)physics)->parameter_104 = parameter;
    ((volatile SfPhysicsState *)(uintptr_t)((const volatile SfPhysicsGobj *)object)->physics)->mode = (uint8_t)mode;
#endif
    return 1;
}
