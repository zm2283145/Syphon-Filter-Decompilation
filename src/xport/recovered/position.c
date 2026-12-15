#include "game_draft.h"

sint32 sf_EGSMath_VectorINTtoFIX(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800D94C8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, output) = *SF_DRAFT_PTR(uint32, input) << 12;
    *SF_DRAFT_PTR(uint32, output + 4u) = *SF_DRAFT_PTR(uint32, input + 4u) << 12;
    *SF_DRAFT_PTR(uint32, output + 8u) = *SF_DRAFT_PTR(uint32, input + 8u) << 12;
    return 0;
}

sint32 sf_CameraUpdatePositionState(uint32 state, uint32 input, uint32 vector)
{
    uint32 old_x, old_velocity_x, result;
    FUNCTION_MARKER(0x80019A3Cu, "SCUS_942.40");
    if ((uint8)vector == 0u) {
        uint32 incoming_x;
        old_x = *SF_DRAFT_PTR(uint32, state);
        old_velocity_x = *SF_DRAFT_PTR(uint32, state + 16u);
        incoming_x = *SF_DRAFT_PTR(uint32, input);
        *SF_DRAFT_PTR(uint32, state) = incoming_x;
        *SF_DRAFT_PTR(uint32, state + 16u) = (incoming_x - old_x) << 12;
        result = *SF_DRAFT_PTR(uint32, state + 16u) - old_velocity_x;
        *SF_DRAFT_PTR(uint32, state + 32u) = result;
    } else {
        uint32 old_y, old_z, old_fourth;
        uint32 old_velocity_y, old_velocity_z, old_velocity_fourth;
        uint32 incoming_x, incoming_y, incoming_z, incoming_fourth;
        old_x = *SF_DRAFT_PTR(uint32, state);
        old_y = *SF_DRAFT_PTR(uint32, state + 4u);
        old_z = *SF_DRAFT_PTR(uint32, state + 8u);
        old_fourth = *SF_DRAFT_PTR(uint32, state + 12u);
        old_velocity_x = *SF_DRAFT_PTR(uint32, state + 16u);
        old_velocity_y = *SF_DRAFT_PTR(uint32, state + 20u);
        old_velocity_z = *SF_DRAFT_PTR(uint32, state + 24u);
        old_velocity_fourth = *SF_DRAFT_PTR(uint32, state + 28u);
        incoming_x = *SF_DRAFT_PTR(uint32, input);
        incoming_y = *SF_DRAFT_PTR(uint32, input + 4u);
        incoming_z = *SF_DRAFT_PTR(uint32, input + 8u);
        incoming_fourth = *SF_DRAFT_PTR(uint32, input + 12u);
        *SF_DRAFT_PTR(uint32, state) = incoming_x;
        *SF_DRAFT_PTR(uint32, state + 4u) = incoming_y;
        *SF_DRAFT_PTR(uint32, state + 8u) = incoming_z;
        *SF_DRAFT_PTR(uint32, state + 12u) = incoming_fourth;
        *SF_DRAFT_PTR(uint32, state + 16u) = *SF_DRAFT_PTR(uint32, state) - old_x;
        *SF_DRAFT_PTR(uint32, state + 20u) = *SF_DRAFT_PTR(uint32, state + 4u) - old_y;
        *SF_DRAFT_PTR(uint32, state + 24u) = *SF_DRAFT_PTR(uint32, state + 8u) - old_z;
        sf_EGSMath_VectorINTtoFIX(state + 16u, state + 16u);
        *SF_DRAFT_PTR(uint32, state + 32u) = *SF_DRAFT_PTR(uint32, state + 16u) - old_velocity_x;
        *SF_DRAFT_PTR(uint32, state + 36u) = *SF_DRAFT_PTR(uint32, state + 20u) - old_velocity_y;
        result = *SF_DRAFT_PTR(uint32, state + 24u) - old_velocity_z;
        *SF_DRAFT_PTR(uint32, state + 40u) = result;
        (void)old_fourth;
        (void)old_velocity_fourth;
    }
    return (sint32)result;
}
