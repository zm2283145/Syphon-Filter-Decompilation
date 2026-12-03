#include "sf/recovered.h"

uint32_t DamageDestroyImmediately(int32_t reason, int32_t index)
{
    uint32_t state = SF_DAMAGE_OBJECT_STATE(index);
    uint32_t hook, result;
    SF_DAMAGE_BYTE(state + 0x23u) |= 2u;
    state = SF_DAMAGE_WORD(state + 0x18u);
    hook = SF_DAMAGE_HOOK;
    result = 0xffffffffu;
    SF_DAMAGE_HALF(state + 8u) = -1;
    if (hook != 0u)
        result = SF_DAMAGE_CALL(hook, (int16_t)index, (int16_t)reason);
    return result;
}
