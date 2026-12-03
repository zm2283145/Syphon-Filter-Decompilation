#include "game_draft.h"
#include "sf/damage_controls.h"

uint32 sf_DamageDestroyImmediately(sint32 reason, sint32 index)
{
    uint32 state = SF_DAMAGE_GUEST_OBJECT_STATE(index);
    uint32 hook, result;
    FUNCTION_MARKER(0x8006A2B8u, "SCUS_942.40");
    SF_DAMAGE_BYTE(state + 0x23u) |= 2u;
    state = SF_DAMAGE_WORD(state + 0x18u);
    hook = SF_DAMAGE_HOOK;
    result = 0xffffffffu;
    SF_DAMAGE_HALF(state + 8u) = -1;
    if (hook != 0u)
        result = SF_DAMAGE_CALL(hook, (int16_t)index, (int16_t)reason);
    return result;
}
