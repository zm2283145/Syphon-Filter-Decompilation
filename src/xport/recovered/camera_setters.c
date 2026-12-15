#include "game_draft.h"

sint32 sf_CameraMoveSetVectorClamped(uint32 channel, sint32 scratch_argument)
{

    uint32 matrix[8];
    uint32 c = channel, s = (uint32)scratch_argument, reference;
    uint32 axis, input_word, reference_word;
    sint32 input, lower, upper, value;
    uint8 result = 1;
    FUNCTION_MARKER(0x8001902Cu, "SCUS_942.40");
    if ((*SF_DRAFT_PTR(volatile uint32, (c + 0x140u))) != 0u) {
        sf_EGSFrameGetMatrix(((*SF_DRAFT_PTR(volatile uint32, ((*SF_DRAFT_PTR(volatile uint32, (c + 0x140u))))))), 0u, (sint32)sf_draft_guest_address(matrix));
        sf_EGSGeometry_ReverseTransformVector((sint32)(s + 8u), (sint32)sf_draft_guest_address(matrix), (s + 8u));
    }
    for (axis = 0; axis < 3u; ++axis) {
        if ((*SF_DRAFT_PTR(volatile uint32, (s + 0x1cu + 4u*axis))) == 1u) {
            input = (sint32)(*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)));
            lower = (sint32)(*SF_DRAFT_PTR(volatile uint32, (c + 0x9cu + 4u*axis)));
            if (input < lower)
                value = lower;
            else {
                upper = (sint32)(*SF_DRAFT_PTR(volatile uint32, (c + 0xacu + 4u*axis)));
                value = upper >= input ? input : upper;
            }
            (*SF_DRAFT_PTR(volatile uint32, (c + 0x3cu + 4u*axis)) = (uint32)((uint32)value));
            (*SF_DRAFT_PTR(volatile uint32, (c + 0x8cu + 4u*axis)) = (uint32)(1u));
        }
    }
    reference = (*SF_DRAFT_PTR(volatile uint32, (c + 0x13cu)));
    if (reference != 0u) {
        for (axis = 0; axis < 3u; ++axis) {
            if (axis != 0u) reference = (*SF_DRAFT_PTR(volatile uint32, (c + 0x13cu)));
            input_word = (*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)));
            reference_word = (*SF_DRAFT_PTR(volatile uint32, (reference + 4u*axis)));
            (*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)) = (uint32)(input_word - reference_word));
        }
    }
    if ((*SF_DRAFT_PTR(volatile uint8, (s + 0x2cu))) == 1u)
        result = (uint8)sf_CameraMoveSnapToTarget((c), (s + 0x1cu));
    return result;

}

sint32 sf_CameraMoveSetAngleClamped(uint32 channel, sint32 scratch_argument)
{

    uint32 c = channel, s = (uint32)scratch_argument, position;
    uint32 axis;
    sint32 input, lower, upper, value, position_value, orientation_value;
    uint8 result = 1;
    FUNCTION_MARKER(0x800191F0u, "SCUS_942.40");
    for (axis = 0; axis < 3u; ++axis) {
        if ((*SF_DRAFT_PTR(volatile uint32, (s + 0x1cu + 4u*axis))) == 1u) {
            input = (sint32)(*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)));
            lower = (sint32)(*SF_DRAFT_PTR(volatile uint32, (c + 0x9cu + 4u*axis)));
            if (input < lower)
                value = lower;
            else {
                upper = (sint32)(*SF_DRAFT_PTR(volatile uint32, (c + 0xacu + 4u*axis)));
                value = upper >= input ? input : upper;
            }
            (*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)) = (uint32)((uint32)value));
            if ((uint32)value != (*SF_DRAFT_PTR(volatile uint32, (c + 0x3cu + 4u*axis)))) {
                sf_CameraWrapAngle((value), (c + 0x3cu + 4u*axis));
                position = c + 0x0cu + 4u*axis;
                position_value = (sint32)(*SF_DRAFT_PTR(volatile uint32, (position)));
                sf_CameraWrapAngle((position_value), (position));
                position_value = (sint32)(*SF_DRAFT_PTR(volatile uint32, (position)));
                orientation_value = (sint32)(*SF_DRAFT_PTR(volatile uint32, (c + 0x3cu + 4u*axis)));
                sf_CameraUnwrapAngleNear((position_value), (orientation_value), (position));
            }
            (*SF_DRAFT_PTR(volatile uint32, (c + 0x8cu + 4u*axis)) = (uint32)(1u));
        }
    }
    if ((*SF_DRAFT_PTR(volatile uint8, (s + 0x2cu))) == 1u)
        result = (uint8)sf_CameraMoveSnapToTarget((c), (s + 0x1cu));
    return result;

}

sint32 sf_CameraMoveSetAngleFromDirection(uint32 channel, uint32 scratch_argument)
{

    uint32 matrix[8], direction[4];
    uint32 c = channel, s = (uint32)scratch_argument, reference;
    uint32 axis, input_word, reference_word;
    FUNCTION_MARKER(0x800193ECu, "SCUS_942.40");
    if ((*SF_DRAFT_PTR(volatile uint32, (c + 0x140u))) != 0u) {
        sf_EGSFrameGetMatrix(((*SF_DRAFT_PTR(volatile uint32, ((*SF_DRAFT_PTR(volatile uint32, (c + 0x140u))))))), 0u, (sint32)sf_draft_guest_address(matrix));
        sf_EGSGeometry_ReverseTransformVector((sint32)(s + 8u), (sint32)sf_draft_guest_address(matrix), (sf_draft_guest_address(direction)));
    } else {
        /* Preserve the original four-word snapshot, including incoming W. */
        direction[0] = (*SF_DRAFT_PTR(volatile uint32, (s + 8u)));
        direction[1] = (*SF_DRAFT_PTR(volatile uint32, (s + 12u)));
        direction[2] = (*SF_DRAFT_PTR(volatile uint32, (s + 16u)));
        direction[3] = (*SF_DRAFT_PTR(volatile uint32, (s + 20u)));
    }
    if ((*SF_DRAFT_PTR(volatile uint32, (s + 0x1cu))) == 1u)
        sf_EGSGeometryFIX_VectorGetAngleFromXZPlane(sf_draft_guest_address(direction), (s + 8u));
    if ((*SF_DRAFT_PTR(volatile uint32, (s + 0x20u))) == 1u) {
        if (direction[0] == 0u && direction[2] == 0u)
            (*SF_DRAFT_PTR(volatile uint32, (s + 12u)) = (uint32)((*SF_DRAFT_PTR(volatile uint32, (c + 0x40u)))));
        else
            sf_EGSGeometry_VectorGetXZAngleFromZAxis(sf_draft_guest_address(direction), (s + 12u));
    }
    if ((*SF_DRAFT_PTR(volatile uint32, (s + 0x24u))) == 1u)
        (*SF_DRAFT_PTR(volatile uint32, (s + 16u)) = (uint32)((*SF_DRAFT_PTR(volatile uint32, (c + 0x44u)))));
    reference = (*SF_DRAFT_PTR(volatile uint32, (c + 0x13cu)));
    if (reference != 0u) {
        for (axis = 0; axis < 3u; ++axis) {
            if (axis != 0u) reference = (*SF_DRAFT_PTR(volatile uint32, (c + 0x13cu)));
            input_word = (*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)));
            reference_word = (*SF_DRAFT_PTR(volatile uint32, (reference + 4u*axis)));
            (*SF_DRAFT_PTR(volatile uint32, (s + 8u + 4u*axis)) = (uint32)(input_word - reference_word));
        }
    }
    return (uint8)sf_CameraMoveSetAngleClamped((c), (sint32)(s));

}
