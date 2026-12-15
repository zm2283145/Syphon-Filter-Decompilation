#include "game_draft.h"

/* Retail-only wrapper; no prototype same-wrapper entry is established.
 * Matrix/vector padding stays unspecified and is not consumed by its contracts. */
sint32 sf_CameraTransformPointLevel(sint32 point, sint32 frame, uint32 output)
{
    FUNCTION_MARKER(0x80019B94u, "SCUS_942.40");
    uint16 reflected[9];
    uint32 forward[4], matrix[8];
    uint16 *rotation = (uint16 *)(void *)matrix;
    uint32 i, token, matrix_token, value;
    for (i = 0; i < 9; ++i)
        reflected[i] = *SF_DRAFT_PTR(uint16, (uint32)frame + 2u*i);
    reflected[1] = (uint16)(0u - reflected[1]);
    reflected[3] = (uint16)(0u - reflected[3]);
    reflected[5] = (uint16)(0u - reflected[5]);
    reflected[7] = (uint16)(0u - reflected[7]);
    forward[0] = (uint32)((sint32)(reflected[2] ^ 0x8000u) - 32768);
    forward[1] = (uint32)((sint32)(reflected[5] ^ 0x8000u) - 32768);
    forward[2] = (uint32)((sint32)(reflected[8] ^ 0x8000u) - 32768);
    if (forward[1] != 0) {
        forward[1] = 0;
        token = sf_draft_guest_address(forward);
        (void)sf_transform_normalize_guest(token, token);
    }
    rotation[0] = (uint16)forward[2];
    rotation[3] = 0;
    rotation[6] = (uint16)(0u - forward[0]);
    rotation[1] = 0;
    rotation[4] = 4096;
    rotation[7] = 0;
    rotation[2] = (uint16)forward[0];
    rotation[5] = (uint16)forward[1];
    rotation[8] = (uint16)forward[2];
    matrix[5] = *SF_DRAFT_PTR(uint32, (uint32)frame + 20u);
    matrix[6] = 0u - *SF_DRAFT_PTR(uint32, (uint32)frame + 24u);
    matrix[7] = *SF_DRAFT_PTR(uint32, (uint32)frame + 28u);
    matrix_token = sf_draft_guest_address(matrix);
    (void)sf_transform_apply_matrix_guest(matrix_token, (uint32)point, output);
    value = *SF_DRAFT_PTR(uint32, output) + matrix[5];
    *SF_DRAFT_PTR(uint32, output) = value;
    value = *SF_DRAFT_PTR(uint32, output + 4u) + matrix[6];
    *SF_DRAFT_PTR(uint32, output + 4u) = value;
    value = *SF_DRAFT_PTR(uint32, output + 8u) + matrix[7];
    *SF_DRAFT_PTR(uint32, output + 8u) = value;
    return (sint32)value;
}
