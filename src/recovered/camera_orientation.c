#include "sf/recovered.h"

/* Internal names and source ownership are unavailable. */

int32_t sub_80018C6C(int32_t command, SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    switch ((uint32_t)command) {
    case 0:
        result = (uint8_t)sub_80018CFC((SfOffset4 *)channel->unknown_3c, NULL, channel->word_04, scratch);
        break;
    case 1:
        result = (uint8_t)sub_80018E78(channel, scratch);
        break;
    case 2:
        result = (uint8_t)sub_80018EF4(channel, scratch);
        break;
    case 3:
        result = (uint8_t)sub_80018F3C(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t sub_80018E78(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        sub_80018FB8(channel, scratch);
        break;
    case 1:
        sub_8001902C(channel, scratch);
        break;
    case 2:
        sub_800191F0(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t sub_80018EF4(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (channel->word_04 == 2)
        sub_800193EC(channel, scratch);
    else
        result = 0;
    return result;
}

int32_t sub_80018F3C(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        sub_80019550(channel, scratch);
        break;
    case 1:
        sub_80019580(channel, scratch);
        break;
    case 2:
        sub_800195D8(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t sub_80018FB8(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    int32_t input;
    int32_t value;
    int32_t result = 1;
    input = (int32_t)scratch->packet_08.word[0];
    if (input < (int32_t)channel->value_9c.word[0])
        value = (int32_t)channel->value_9c.word[0];
    else {
        if ((int32_t)channel->value_ac.word[0] >= input)
            value = input;
        else
            value = (int32_t)channel->value_ac.word[0];
    }
    ((SfOffset4 *)channel->unknown_3c)->word[0] = (uint32_t)value;
    channel->value_8c.word[0] = 1;
    if (scratch->enabled_2c == 1)
        result = sub_800196E4(channel, NULL);
    return (uint8_t)result;
}

int32_t sub_80019550(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    return (uint8_t)sub_80018FB8(channel, scratch);
}

int32_t sub_80019580(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
#else
    /* A packet store can replace the next current component. Keep each
     * add in order instead of allowing a host vector load of all three. */
    volatile uint32_t *packet = scratch->packet_08.word;
    const volatile uint32_t *current = (const volatile uint32_t *)channel->unknown_3c;
    packet[0] += current[0];
    packet[1] += current[1];
    packet[2] += current[2];
#endif
    return (uint8_t)sub_8001902C(channel, scratch);
}

int32_t sub_800195D8(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
#else
    volatile uint32_t *packet = scratch->packet_08.word;
    const volatile uint32_t *current = (const volatile uint32_t *)channel->unknown_3c;
    packet[0] += current[0];
    packet[1] += current[1];
    packet[2] += current[2];
#endif
    return (uint8_t)sub_800191F0(channel, scratch);
}

int32_t sub_800196E4(SfCameraMoveChannel *channel, SfOffset4 *components)
{
    uint8_t result = 1;
    SfOffset4 *orientation = (SfOffset4 *)channel->unknown_3c;
    SfOffset4 *state = (SfOffset4 *)(channel->unknown_3c + 0x10);
    if (channel->word_04 == 0)
        state->word[0] = orientation->word[0];
    else if (components != NULL) {
        if (components->word[0] == 1)
            state->word[0] = orientation->word[0];
        if (components->word[1] == 1)
            state->word[1] = orientation->word[1];
        if (components->word[2] == 1)
            state->word[2] = orientation->word[2];
    } else
        result = 0;
    return result;
}
