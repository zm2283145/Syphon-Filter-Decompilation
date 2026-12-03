#include "game_draft.h"
#include "sf/game_control_callers.h"

void sf_CASGetCurrentAnim(int32_t index, uint32 animation, uint32 frame)
{
    uint32 current;
    FUNCTION_MARKER(0x80028B20u, "SCUS_942.40");
    current = SF_CAS_GUEST_GET_HA(SF_CAS_WORD(SF_CAS_GUEST_OBJECT_STATE(index) + 8u), 0);
    SF_CAS_WORD(animation) = (int32_t)SF_CAS_HALF(current + 4u);
    SF_CAS_WORD(frame) = SF_CAS_WORD(current + 0x14u);
}

sint32 sf_PlayerRightFootCASAnimCB(int16_t first, sint32 second, sint32 third)
{
    FUNCTION_MARKER(0x80024604u, "SCUS_942.40");
    return sf_lower_player_foot_request(first, second, third, 1u);
}

sint32 sf_PlayerLeftFootCASAnimCB(int16_t first, sint32 second, sint32 third)
{
    FUNCTION_MARKER(0x8002462Cu, "SCUS_942.40");
    return sf_lower_player_foot_request(first, second, third, 0u);
}

uint32 sf_PlayerJumpCASAnimCB(int16_t index, uint32 first, uint32 second, uint32 third)
{
    FUNCTION_MARKER(0x80024C40u, "SCUS_942.40");
    return sf_lower_player_jump_request(SF_CAS_GUEST_OBJECT_STATE((int32_t)index), first, second, third);
}
