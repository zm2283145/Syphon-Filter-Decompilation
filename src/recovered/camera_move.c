#include "sf/recovered.h"

int32_t CameraAccessMoveInfo(SfCamera *camera, int32_t command, int32_t index, int32_t operation)
{
    SfCameraMoveChannel *channel;
    uint8_t result;
#ifdef SF_PS1_MATCHING
    channel = &camera->move_channels[index];
#else
    /* Preserve the original address wrap and computed-channel null check. */
    channel = (SfCameraMoveChannel *)(uintptr_t)((SfAddress)(uintptr_t)camera + (324u*(uint32_t)index + 432u));
#endif
    if (channel != NULL) {
        if (channel->active == 1)
            result = (uint8_t)sub_80018A70(command, channel, operation,
                (SfCameraMoveScratch *)(uintptr_t)((SfAddress)(uintptr_t)camera + 3348u));
        else
            result = 0;
    } else
        result = 0;
    return result;
}

int32_t sub_80018A70(int32_t command, SfCameraMoveChannel *channel, int32_t operation, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    switch (operation) {
    case 0:
        result = (uint8_t)sub_80018C0C(command, &channel->value_0c, NULL, channel->word_04, scratch);
        if (command == 1) {
            channel->state_1c.word[0] = 0;
            channel->state_1c.word[1] = 0;
            channel->state_1c.word[2] = 0;
            channel->state_2c.word[0] = 0;
            channel->state_2c.word[1] = 0;
            channel->state_2c.word[2] = 0;
        }
        return result;
    case 1:
        result = (uint8_t)sub_80018C6C(command, channel, scratch);
        break;
    case 2:
        result = (uint8_t)sub_80018C0C(command, &channel->value_9c, &channel->auxiliary_bc, channel->word_04, scratch);
        break;
    case 3:
        result = (uint8_t)sub_80018C0C(command, &channel->value_ac, &channel->auxiliary_cc, channel->word_04, scratch);
        break;
    case 4:
        result = (uint8_t)sub_80018C0C(command, &channel->value_dc, &channel->auxiliary_10c, channel->word_04, scratch);
        break;
    case 5:
        result = (uint8_t)sub_80018C0C(command, &channel->value_ec, &channel->auxiliary_11c, channel->word_04, scratch);
        break;
    case 6:
        result = (uint8_t)sub_80018C0C(command, &channel->value_fc, &channel->auxiliary_12c, channel->word_04, scratch);
        break;
    case 7:
        result = (uint8_t)sub_80018BCC(command, &channel->value_8c, NULL, channel->word_04, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t sub_80018BCC(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    if (command == 0)
        result = (uint8_t)sub_80018CFC(value, auxiliary, word, scratch);
    else
        result = 0;
    return result;
}

int32_t sub_80018C0C(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    switch (command) {
    case 0:
        result = (uint8_t)sub_80018CFC(value, auxiliary, word, scratch);
        break;
    case 1:
        result = (uint8_t)sub_80018D68(value, auxiliary, word, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}


int32_t sub_80018CFC(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    (void)auxiliary;
    if (word == 0)
        scratch->packet_08.word[0] = value->word[0];
    else if (word < 3) {
#ifdef SF_PS1_MATCHING
        scratch->packet_08 = *value;
#else
        uint32_t x = value->word[0], y = value->word[1];
        uint32_t z = value->word[2], fourth = value->word[3];
        scratch->packet_08.word[0] = x;
        scratch->packet_08.word[1] = y;
        scratch->packet_08.word[2] = z;
        scratch->packet_08.word[3] = fourth;
#endif
    } else
        result = 0;
    if (result == 1)
        scratch->source_18 = (SfAddress)(uintptr_t)value;
    return result;
}

int32_t sub_80018D68(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (word == 0) {
        value->word[0] = scratch->packet_08.word[0];
        if (scratch->enabled_2c == 1 && auxiliary != NULL)
            auxiliary->word[0] = scratch->packet_08.word[0];
    } else if (word < 3) {
        if (scratch->components_1c.word[0] == 1)
            value->word[0] = scratch->packet_08.word[0];
        if (scratch->components_1c.word[1] == 1)
            value->word[1] = scratch->packet_08.word[1];
        if (scratch->components_1c.word[2] == 1)
            value->word[2] = scratch->packet_08.word[2];
        if (scratch->enabled_2c == 1 && auxiliary != NULL) {
            if (scratch->components_1c.word[0] == 1)
                auxiliary->word[0] = scratch->packet_08.word[0];
            if (scratch->components_1c.word[1] == 1)
                auxiliary->word[1] = scratch->packet_08.word[1];
            if (scratch->components_1c.word[2] == 1)
                auxiliary->word[2] = scratch->packet_08.word[2];
        }
    } else
        result = 0;
    return result;
}
