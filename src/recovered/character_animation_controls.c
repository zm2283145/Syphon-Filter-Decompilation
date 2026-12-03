#include "sf/recovered.h"

void CASGetCurrentAnim(int32_t index, int32_t *animation, uint32_t *frame)
{
    uint32_t current;
    current = EGSDisplayGetHAWithType(
        SF_CAS_WORD(SF_CAS_OBJECT_STATE(index) + 8u), 0);
    *animation = SF_CAS_HALF(current + 4u);
    *frame = SF_CAS_WORD(current + 0x14u);
}

uint32_t PlayerRightFootCASAnimCB(int16_t first, uint32_t second, uint32_t third)
{
    return sf_lower_player_foot_request(first, second, third, 1u);
}

uint32_t PlayerLeftFootCASAnimCB(int16_t first, uint32_t second, uint32_t third)
{
    return sf_lower_player_foot_request(first, second, third, 0u);
}

uint32_t PlayerJumpCASAnimCB(int16_t index, uint32_t first, uint32_t second, uint32_t third)
{
    return sf_lower_player_jump_request(SF_CAS_OBJECT_STATE((int32_t)index), first, second, third);
}
