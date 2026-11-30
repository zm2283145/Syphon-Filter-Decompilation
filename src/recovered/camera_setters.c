#include "sf/recovered.h"

#ifndef SF_PS1_MATCHING

#define R32(a) (*(const volatile uint32_t *)(uintptr_t)(a))
#define W32(a,v) (*(volatile uint32_t *)(uintptr_t)(a) = (uint32_t)(v))
#define R8(a) (*(const volatile uint8_t *)(uintptr_t)(a))
#define LOCAL(p) ((uintptr_t)(p))
#define FRAME(f,m) EGSFrameGetMatrix((f), 0u, (m))
#define REVERSE(v,m,o) EGSGeometry_ReverseTransformVector((SfOffset4 *)(uintptr_t)(v), (m), (SfOffset4 *)(uintptr_t)(o))
#define PITCH(v,o) EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)(v), (uint32_t *)(uintptr_t)(o))
#define YAW(v,o) EGSGeometry_VectorGetXZAngleFromZAxis((SfOffset4 *)(v), (uint32_t *)(uintptr_t)(o))
#define NORMALIZE(v,o) sub_80019630((v), (uint32_t *)(uintptr_t)(o))
#define DELTA(p,v,o) sub_800196AC((p), (v), (uint32_t *)(uintptr_t)(o))
#define SYNC(c,m) sub_800196E4((SfCameraMoveChannel *)(uintptr_t)(c), (SfOffset4 *)(uintptr_t)(m))
#define ANGULAR(c,s) sub_800191F0((SfCameraMoveChannel *)(uintptr_t)(c), (SfCameraMoveScratch *)(uintptr_t)(s))

#endif

int32_t sub_8001902C(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING

    uint32_t matrix[8];
    int32_t input, value;
    uint8_t result = 1;
    if (((SfAddress *)channel->unknown_13c)[1] != 0) {
        EGSFrameGetMatrix(*(SfAddress *)(uintptr_t)((SfAddress *)channel->unknown_13c)[1], 0, matrix);
        EGSGeometry_ReverseTransformVector(&scratch->packet_08, matrix, &scratch->packet_08);
    }
    if (scratch->components_1c.word[0] == 1) {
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
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[1] = (uint32_t)value;
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[2] = (uint32_t)value;
        channel->value_8c.word[2] = 1;
    }
    if (((SfAddress *)channel->unknown_13c)[0] != 0) {
        scratch->packet_08.word[0] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[0];
        scratch->packet_08.word[1] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[1];
        scratch->packet_08.word[2] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[2];
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)sub_800196E4(channel, &scratch->components_1c);
    return result;

#else

    uint32_t matrix[8];
    uintptr_t c = (uintptr_t)channel, s = (uintptr_t)scratch, reference;
    uint32_t axis, input_word, reference_word;
    int32_t input, lower, upper, value;
    uint8_t result = 1;
    if (R32(c + 0x140u) != 0u) {
        FRAME(R32(R32(c + 0x140u)), matrix);
        REVERSE(s + 8u, matrix, s + 8u);
    }
    for (axis = 0; axis < 3u; ++axis) {
        if (R32(s + 0x1cu + 4u*axis) == 1u) {
            input = (int32_t)R32(s + 8u + 4u*axis);
            lower = (int32_t)R32(c + 0x9cu + 4u*axis);
            if (input < lower)
                value = lower;
            else {
                upper = (int32_t)R32(c + 0xacu + 4u*axis);
                value = upper >= input ? input : upper;
            }
            W32(c + 0x3cu + 4u*axis, (uint32_t)value);
            W32(c + 0x8cu + 4u*axis, 1u);
        }
    }
    reference = R32(c + 0x13cu);
    if (reference != 0u) {
        for (axis = 0; axis < 3u; ++axis) {
            if (axis != 0u) reference = R32(c + 0x13cu);
            input_word = R32(s + 8u + 4u*axis);
            reference_word = R32(reference + 4u*axis);
            W32(s + 8u + 4u*axis, input_word - reference_word);
        }
    }
    if (R8(s + 0x2cu) == 1u)
        result = (uint8_t)SYNC(c, s + 0x1cu);
    return result;

#endif
}

int32_t sub_800191F0(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING

    int32_t input, value;
    uint32_t *position;
    uint8_t result = 1;
    if (scratch->components_1c.word[0] == 1) {
        input = (int32_t)scratch->packet_08.word[0];
        if (input < (int32_t)channel->value_9c.word[0])
            value = (int32_t)channel->value_9c.word[0];
        else {
            if ((int32_t)channel->value_ac.word[0] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[0];
        }
        scratch->packet_08.word[0] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[0]) {
            sub_80019630(value, &((SfOffset4 *)channel->unknown_3c)->word[0]);
            position = &channel->value_0c.word[0];
            sub_80019630((int32_t)*position, position);
            sub_800196AC((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[0], position);
        }
        channel->value_8c.word[0] = 1;
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        scratch->packet_08.word[1] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[1]) {
            sub_80019630(value, &((SfOffset4 *)channel->unknown_3c)->word[1]);
            position = &channel->value_0c.word[1];
            sub_80019630((int32_t)*position, position);
            sub_800196AC((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[1], position);
        }
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        scratch->packet_08.word[2] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[2]) {
            sub_80019630(value, &((SfOffset4 *)channel->unknown_3c)->word[2]);
            position = &channel->value_0c.word[2];
            sub_80019630((int32_t)*position, position);
            sub_800196AC((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[2], position);
        }
        channel->value_8c.word[2] = 1;
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)sub_800196E4(channel, &scratch->components_1c);
    return result;

#else

    uintptr_t c = (uintptr_t)channel, s = (uintptr_t)scratch, position;
    uint32_t axis;
    int32_t input, lower, upper, value, position_value, orientation_value;
    uint8_t result = 1;
    for (axis = 0; axis < 3u; ++axis) {
        if (R32(s + 0x1cu + 4u*axis) == 1u) {
            input = (int32_t)R32(s + 8u + 4u*axis);
            lower = (int32_t)R32(c + 0x9cu + 4u*axis);
            if (input < lower)
                value = lower;
            else {
                upper = (int32_t)R32(c + 0xacu + 4u*axis);
                value = upper >= input ? input : upper;
            }
            W32(s + 8u + 4u*axis, (uint32_t)value);
            if ((uint32_t)value != R32(c + 0x3cu + 4u*axis)) {
                NORMALIZE(value, c + 0x3cu + 4u*axis);
                position = c + 0x0cu + 4u*axis;
                position_value = (int32_t)R32(position);
                NORMALIZE(position_value, position);
                position_value = (int32_t)R32(position);
                orientation_value = (int32_t)R32(c + 0x3cu + 4u*axis);
                DELTA(position_value, orientation_value, position);
            }
            W32(c + 0x8cu + 4u*axis, 1u);
        }
    }
    if (R8(s + 0x2cu) == 1u)
        result = (uint8_t)SYNC(c, s + 0x1cu);
    return result;

#endif
}

int32_t sub_800193EC(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING

    uint32_t matrix[8];
    SfOffset4 direction;
    if (((SfAddress *)channel->unknown_13c)[1] != 0) {
        EGSFrameGetMatrix(*(SfAddress *)(uintptr_t)((SfAddress *)channel->unknown_13c)[1], 0, matrix);
        EGSGeometry_ReverseTransformVector(&scratch->packet_08, matrix, &direction);
    } else
        direction = scratch->packet_08;
    if (scratch->components_1c.word[0] == 1)
        EGSGeometryFIX_VectorGetAngleFromXZPlane(&direction, &scratch->packet_08.word[0]);
    if (scratch->components_1c.word[1] == 1) {
        if (direction.word[0] == 0 && direction.word[2] == 0)
            scratch->packet_08.word[1] = ((SfOffset4 *)channel->unknown_3c)->word[1];
        else
            EGSGeometry_VectorGetXZAngleFromZAxis(&direction, &scratch->packet_08.word[1]);
    }
    if (scratch->components_1c.word[2] == 1)
        scratch->packet_08.word[2] = ((SfOffset4 *)channel->unknown_3c)->word[2];
    if (((SfAddress *)channel->unknown_13c)[0] != 0) {
        scratch->packet_08.word[0] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[0];
        scratch->packet_08.word[1] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[1];
        scratch->packet_08.word[2] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[2];
    }
    return (uint8_t)sub_800191F0(channel, scratch);

#else

    uint32_t matrix[8], direction[4];
    uintptr_t c = (uintptr_t)channel, s = (uintptr_t)scratch, reference;
    uint32_t axis, input_word, reference_word;
    if (R32(c + 0x140u) != 0u) {
        FRAME(R32(R32(c + 0x140u)), matrix);
        REVERSE(s + 8u, matrix, LOCAL(direction));
    } else {
        /* Preserve the original four-word snapshot, including incoming W. */
        direction[0] = R32(s + 8u);
        direction[1] = R32(s + 12u);
        direction[2] = R32(s + 16u);
        direction[3] = R32(s + 20u);
    }
    if (R32(s + 0x1cu) == 1u)
        PITCH(direction, s + 8u);
    if (R32(s + 0x20u) == 1u) {
        if (direction[0] == 0u && direction[2] == 0u)
            W32(s + 12u, R32(c + 0x40u));
        else
            YAW(direction, s + 12u);
    }
    if (R32(s + 0x24u) == 1u)
        W32(s + 16u, R32(c + 0x44u));
    reference = R32(c + 0x13cu);
    if (reference != 0u) {
        for (axis = 0; axis < 3u; ++axis) {
            if (axis != 0u) reference = R32(c + 0x13cu);
            input_word = R32(s + 8u + 4u*axis);
            reference_word = R32(reference + 4u*axis);
            W32(s + 8u + 4u*axis, input_word - reference_word);
        }
    }
    return (uint8_t)ANGULAR(c, s);

#endif
}
