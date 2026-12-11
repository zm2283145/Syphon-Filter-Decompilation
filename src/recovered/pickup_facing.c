#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x8008E280: update the pickup's facing flag against the selected actor. */
void sub_8008E280(uint8_t *object, int32_t target)
{
    typedef struct Vec {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct Transform {
        int16_t m[3][3];
        Vec translation;
    } Transform;
    typedef struct Child {
        uint8_t fields[12];
        const Transform *transform;
    } Child;
    typedef struct Actor {
        uint8_t fields[12];
        const Vec *position;
        uint8_t state[18];
        uint8_t kind;
    } Actor;
    typedef struct Entry {
        uint8_t fields[52];
        const Actor *actor;
        uint8_t rest[20];
    } Entry;
    extern const Entry *objects __asm__("gameObjectsInfo");
    extern const Actor *player __asm__("gObjPlayer");
    const Transform *transform = (*(const Child **)(object + 8))->transform;
    Vec direction, origin, position;
    const Actor *actor;

    direction.x = transform->m[0][2];
    direction.y = transform->m[1][2];
    direction.z = transform->m[2][2];
    direction.y = -direction.y;
    origin.x = transform->translation.x;
    origin.y = transform->translation.y;
    origin.z = transform->translation.z;
    origin.y = -origin.y;
    actor = objects[target].actor;
    if ((uint32_t)(actor->kind - 1) >= 2) {
        actor = player;
    }
    position = *actor->position;
    if ((position.x - origin.x) * direction.x + (position.z - origin.z) * direction.z > 0) {
        object[0] &= ~2;
    } else {
        object[0] |= 2;
    }
}
#endif
