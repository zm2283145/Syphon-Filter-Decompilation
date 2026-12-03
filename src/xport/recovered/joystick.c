#include "game_draft.h"
#include "symbol_addresses.h"
#include "recovered_addresses.h"
#include "sf/joystick_direction.h"

/* Descriptive module grouping; original translation-unit ownership unresolved.
 * The prototype records are 28 bytes with the preserved word at 0x14; retail
 * records are 24 bytes with that word at 0x10. Its original meaning is unknown. */
sint32 sf_GameSysJoystickSetMode(sint32 mode)
{
    uint32 previous, source, offset, index;
#ifdef SF_PROTOTYPE_19981111
    const uint32 stride = 28u, state_offset = 0x14u;
#else
    const uint32 stride = 24u, state_offset = 0x10u;
#endif
    FUNCTION_MARKER(0x8003545Cu, "SCUS_942.40");
    previous = *SF_DRAFT_PTR(uint32, SF_RECOVERED_JOYSTICK_CONTROL_ADDR);
    source = 16u * stride * previous;
    offset = 0u;
    *SF_DRAFT_PTR(uint32, SF_RECOVERED_JOYSTICK_CONTROL_ADDR) = (uint32)mode;
    *SF_DRAFT_PTR(uint32, SF_RECOVERED_JOYSTICK_CONTROL_ADDR + 8u) = SF_ADDR_mJoyBtnInfo + 16u * stride * (uint32)mode;
    for (index = 0u; index < 16u; ++index) {
        uint32 state_word = *SF_DRAFT_PTR(uint32, SF_ADDR_mJoyBtnInfo + source + state_offset);
        source += stride;
        *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, SF_RECOVERED_JOYSTICK_CONTROL_ADDR + 8u) + offset + state_offset) = state_word;
        offset += stride;
    }
    return (sint32)previous;
}

sint32 sf_GameSysJoystickGetMode(void)
{
    FUNCTION_MARKER(0x800354D8u, "SCUS_942.40");
    return *SF_DRAFT_PTR(sint32, SF_RECOVERED_JOYSTICK_CONTROL_ADDR);
}

#ifndef SF_PROTOTYPE_19981111
void sf_JoystickSetDirectionalInputType(uint32 index, uint32 value)
{
    uint32 base;
    FUNCTION_MARKER(0x800396D8u, "SCUS_942.40");
    base = SF_JOY_DIRECTION_BASE;
    SF_JOY_DIRECTION_WORD(base + 28u * index + 24u) = value;
}
#endif
