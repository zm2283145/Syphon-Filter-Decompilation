#include "game_draft.h"

/* Descriptive module; original translation-unit ownership and internal helper
 * names remain unresolved. Guest pointers retain their original 32-bit values. */
sint32 sf_CameraAccessMoveInfo(sint32 camera, sint32 command, sint32 index, sint32 operation)
{
    uint32 channel = (uint32)camera + (324u*(uint32)index + 432u);
    FUNCTION_MARKER(0x80018994u, "SCUS_942.40");
    if (channel == 0u || *SF_DRAFT_PTR(uint8, channel) != 1u)
        return 0;
    return (uint8)sf_sub_80018A70(command, channel, operation, (uint32)camera + 3348u);
}

sint32 sf_sub_80018A70(sint32 command, uint32 channel, sint32 operation, uint32 scratch)
{
    uint8 result;
    FUNCTION_MARKER(0x80018A70u, "SCUS_942.40");
    switch (operation) {
    case 0:
        result = (uint8)sf_sub_80018C0C(command, channel + 0xcu, 0u, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        if (command == 1) {
            *SF_DRAFT_PTR(uint32, channel + 0x1cu) = 0u;
            *SF_DRAFT_PTR(uint32, channel + 0x20u) = 0u;
            *SF_DRAFT_PTR(uint32, channel + 0x24u) = 0u;
            *SF_DRAFT_PTR(uint32, channel + 0x2cu) = 0u;
            *SF_DRAFT_PTR(uint32, channel + 0x30u) = 0u;
            *SF_DRAFT_PTR(uint32, channel + 0x34u) = 0u;
        }
        return result;
    case 1:
        result = (uint8)sf_sub_80018C6C(command, (sint32)channel, (sint32)scratch);
        break;
    case 2:
        result = (uint8)sf_sub_80018C0C(command, channel + 0x9cu, channel + 0xbcu, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    case 3:
        result = (uint8)sf_sub_80018C0C(command, channel + 0xacu, channel + 0xccu, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    case 4:
        result = (uint8)sf_sub_80018C0C(command, channel + 0xdcu, channel + 0x10cu, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    case 5:
        result = (uint8)sf_sub_80018C0C(command, channel + 0xecu, channel + 0x11cu, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    case 6:
        result = (uint8)sf_sub_80018C0C(command, channel + 0xfcu, channel + 0x12cu, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    case 7:
        result = (uint8)sf_sub_80018BCC(command, channel + 0x8cu, 0u, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    default:
        result = 0u;
        break;
    }
    return result;
}

sint32 sf_sub_80018BCC(sint32 command, uint32 value, uint32 auxiliary, uint32 word, uint32 scratch)
{
    FUNCTION_MARKER(0x80018BCCu, "SCUS_942.40");
    if (command == 0)
        return (uint8)sf_sub_80018CFC(value, (sint32)auxiliary, word, scratch);
    return 0;
}

sint32 sf_sub_80018C0C(sint32 command, uint32 value, uint32 auxiliary, uint32 word, uint32 scratch)
{
    FUNCTION_MARKER(0x80018C0Cu, "SCUS_942.40");
    switch (command) {
    case 0:
        return (uint8)sf_sub_80018CFC(value, (sint32)auxiliary, word, scratch);
    case 1:
        return (uint8)sf_sub_80018D68(value, auxiliary, word, (sint32)scratch);
    default:
        return 0;
    }
}

sint32 sf_sub_80018CFC(uint32 value, sint32 auxiliary, uint32 word, uint32 scratch)
{
    uint8 result = 1;
    FUNCTION_MARKER(0x80018CFCu, "SCUS_942.40");
    (void)auxiliary;
    if (word == 0u)
        *SF_DRAFT_PTR(uint32, scratch + 8u) = *SF_DRAFT_PTR(uint32, value);
    else if (word < 3u) {
        uint32 x = *SF_DRAFT_PTR(uint32, value);
        uint32 y = *SF_DRAFT_PTR(uint32, value + 4u);
        uint32 z = *SF_DRAFT_PTR(uint32, value + 8u);
        uint32 fourth = *SF_DRAFT_PTR(uint32, value + 12u);
        *SF_DRAFT_PTR(uint32, scratch + 8u) = x;
        *SF_DRAFT_PTR(uint32, scratch + 12u) = y;
        *SF_DRAFT_PTR(uint32, scratch + 16u) = z;
        *SF_DRAFT_PTR(uint32, scratch + 20u) = fourth;
    } else
        result = 0u;
    if (result == 1u)
        *SF_DRAFT_PTR(uint32, scratch + 0x18u) = value;
    return result;
}

sint32 sf_sub_80018D68(uint32 value, uint32 auxiliary, uint32 word, sint32 scratch_argument)
{
    uint32 scratch = (uint32)scratch_argument;
    uint8 result = 1;
    FUNCTION_MARKER(0x80018D68u, "SCUS_942.40");
    if (word == 0u) {
        *SF_DRAFT_PTR(uint32, value) = *SF_DRAFT_PTR(uint32, scratch + 8u);
        if (*SF_DRAFT_PTR(uint8, scratch + 0x2cu) == 1u && auxiliary != 0u)
            *SF_DRAFT_PTR(uint32, auxiliary) = *SF_DRAFT_PTR(uint32, scratch + 8u);
    } else if (word < 3u) {
        if (*SF_DRAFT_PTR(uint32, scratch + 0x1cu) == 1u)
            *SF_DRAFT_PTR(uint32, value) = *SF_DRAFT_PTR(uint32, scratch + 8u);
        if (*SF_DRAFT_PTR(uint32, scratch + 0x20u) == 1u)
            *SF_DRAFT_PTR(uint32, value + 4u) = *SF_DRAFT_PTR(uint32, scratch + 12u);
        if (*SF_DRAFT_PTR(uint32, scratch + 0x24u) == 1u)
            *SF_DRAFT_PTR(uint32, value + 8u) = *SF_DRAFT_PTR(uint32, scratch + 16u);
        if (*SF_DRAFT_PTR(uint8, scratch + 0x2cu) == 1u && auxiliary != 0u) {
            if (*SF_DRAFT_PTR(uint32, scratch + 0x1cu) == 1u)
                *SF_DRAFT_PTR(uint32, auxiliary) = *SF_DRAFT_PTR(uint32, scratch + 8u);
            if (*SF_DRAFT_PTR(uint32, scratch + 0x20u) == 1u)
                *SF_DRAFT_PTR(uint32, auxiliary + 4u) = *SF_DRAFT_PTR(uint32, scratch + 12u);
            if (*SF_DRAFT_PTR(uint32, scratch + 0x24u) == 1u)
                *SF_DRAFT_PTR(uint32, auxiliary + 8u) = *SF_DRAFT_PTR(uint32, scratch + 16u);
        }
    } else
        result = 0u;
    return result;
}

sint32 sf_sub_80018C6C(sint32 command, sint32 channel_argument, sint32 scratch_argument)
{
    uint32 channel = (uint32)channel_argument, scratch = (uint32)scratch_argument;
    uint8 result;
    FUNCTION_MARKER(0x80018C6Cu, "SCUS_942.40");
    switch ((uint32)command) {
    case 0:
        result = (uint8)sf_sub_80018CFC(channel + 0x3cu, 0, *SF_DRAFT_PTR(uint32, channel + 4u), scratch);
        break;
    case 1: result = (uint8)sf_sub_80018E78(channel, scratch); break;
    case 2: result = (uint8)sf_sub_80018EF4(channel, scratch); break;
    case 3: result = (uint8)sf_sub_80018F3C(channel, scratch); break;
    default: result = 0u; break;
    }
    return result;
}

sint32 sf_sub_80018E78(uint32 channel, uint32 scratch)
{
    uint8 result = 1;
    FUNCTION_MARKER(0x80018E78u, "SCUS_942.40");
    switch (*SF_DRAFT_PTR(uint32, channel + 4u)) {
    case 0: sf_sub_80018FB8(channel, scratch); break;
    case 1: sf_sub_8001902C(channel, scratch); break;
    case 2: sf_sub_800191F0(channel, scratch); break;
    default: result = 0u; break;
    }
    return result;
}

sint32 sf_sub_80018EF4(uint32 channel, uint32 scratch)
{
    uint8 result = 1;
    FUNCTION_MARKER(0x80018EF4u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, channel + 4u) == 2u)
        sf_sub_800193EC(channel, scratch);
    else
        result = 0u;
    return result;
}

sint32 sf_sub_80018F3C(uint32 channel, uint32 scratch)
{
    uint8 result = 1;
    FUNCTION_MARKER(0x80018F3Cu, "SCUS_942.40");
    switch (*SF_DRAFT_PTR(uint32, channel + 4u)) {
    case 0: sf_sub_80019550(channel, scratch); break;
    case 1: sf_sub_80019580(channel, scratch); break;
    case 2: sf_sub_800195D8(channel, scratch); break;
    default: result = 0u; break;
    }
    return result;
}

sint32 sf_sub_80018FB8(uint32 channel, uint32 scratch)
{
    sint32 input = *SF_DRAFT_PTR(sint32, scratch + 8u), value, result = 1;
    FUNCTION_MARKER(0x80018FB8u, "SCUS_942.40");
    if (input < *SF_DRAFT_PTR(sint32, channel + 0x9cu))
        value = *SF_DRAFT_PTR(sint32, channel + 0x9cu);
    else if (*SF_DRAFT_PTR(sint32, channel + 0xacu) >= input)
        value = input;
    else
        value = *SF_DRAFT_PTR(sint32, channel + 0xacu);
    *SF_DRAFT_PTR(sint32, channel + 0x3cu) = value;
    *SF_DRAFT_PTR(uint32, channel + 0x8cu) = 1u;
    if (*SF_DRAFT_PTR(uint8, scratch + 0x2cu) == 1u)
        result = sf_sub_800196E4(channel, 0u);
    return (uint8)result;
}

sint32 sf_sub_80019550(uint32 channel, uint32 scratch)
{
    FUNCTION_MARKER(0x80019550u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, scratch + 8u) += *SF_DRAFT_PTR(uint32, channel + 0x3cu);
    return (uint8)sf_sub_80018FB8(channel, scratch);
}

sint32 sf_sub_80019580(uint32 channel, uint32 scratch)
{
    FUNCTION_MARKER(0x80019580u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, scratch + 8u) += *SF_DRAFT_PTR(uint32, channel + 0x3cu);
    *SF_DRAFT_PTR(uint32, scratch + 12u) += *SF_DRAFT_PTR(uint32, channel + 0x40u);
    *SF_DRAFT_PTR(uint32, scratch + 16u) += *SF_DRAFT_PTR(uint32, channel + 0x44u);
    return (uint8)sf_sub_8001902C(channel, scratch);
}

sint32 sf_sub_800195D8(uint32 channel, uint32 scratch)
{
    FUNCTION_MARKER(0x800195D8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, scratch + 8u) += *SF_DRAFT_PTR(uint32, channel + 0x3cu);
    *SF_DRAFT_PTR(uint32, scratch + 12u) += *SF_DRAFT_PTR(uint32, channel + 0x40u);
    *SF_DRAFT_PTR(uint32, scratch + 16u) += *SF_DRAFT_PTR(uint32, channel + 0x44u);
    return (uint8)sf_sub_800191F0(channel, scratch);
}

sint32 sf_sub_800196E4(uint32 channel, uint32 components)
{
    uint8 result = 1;
    FUNCTION_MARKER(0x800196E4u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, channel + 4u) == 0u)
        *SF_DRAFT_PTR(uint32, channel + 0x4cu) = *SF_DRAFT_PTR(uint32, channel + 0x3cu);
    else if (components != 0u) {
        if (*SF_DRAFT_PTR(uint32, components) == 1u)
            *SF_DRAFT_PTR(uint32, channel + 0x4cu) = *SF_DRAFT_PTR(uint32, channel + 0x3cu);
        if (*SF_DRAFT_PTR(uint32, components + 4u) == 1u)
            *SF_DRAFT_PTR(uint32, channel + 0x50u) = *SF_DRAFT_PTR(uint32, channel + 0x40u);
        if (*SF_DRAFT_PTR(uint32, components + 8u) == 1u)
            *SF_DRAFT_PTR(uint32, channel + 0x54u) = *SF_DRAFT_PTR(uint32, channel + 0x44u);
    } else
        result = 0u;
    return result;
}
