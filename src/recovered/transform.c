#include "sf/recovered.h"

uint32_t sub_80019B94(const SfOffset4 *point, uintptr_t frame_address, SfOffset4 *output)
{
    static const SfTransformVector4 up_source = {0, 4096, 0, 0};
    const SfTransformMatrix *frame=(const SfTransformMatrix *)frame_address;
    SfTransformVector4 right;
    SfTransformVector4 up;
    SfTransformVector4 forward;
    SfTransformVector4 translation;
    SfTransformMatrix matrix;
    SfTransformMatrix reflected;
    int32_t forward_x, forward_y, forward_z, up_x, up_y, up_z;
    up = up_source;
    reflected.m[0][0] = frame->m[0][0];
    reflected.m[0][1] = -frame->m[0][1];
    reflected.m[0][2] = frame->m[0][2];
    reflected.m[1][0] = -frame->m[1][0];
    reflected.m[1][1] = frame->m[1][1];
    reflected.m[1][2] = -frame->m[1][2];
    reflected.m[2][0] = frame->m[2][0];
    reflected.m[2][1] = -frame->m[2][1];
    reflected.m[2][2] = frame->m[2][2];
    forward.x = reflected.m[0][2];
    forward.y = reflected.m[1][2];
    forward.z = reflected.m[2][2];
    if (forward.y) {
        forward.y = 0;
        sf_transform_normalize(&forward, &forward);
    }
    /* Snapshot the basis words before narrowing them into the matrix. */
    forward_z = forward.z;
    forward_x = forward.x;
    up_x = up.x;
    up_y = up.y;
    up_z = up.z;
    forward_y = forward.y;
    right.x = forward_z;
    right.y = 0;
    right.z = 0u - (uint32_t)forward_x;
    matrix.m[0][0] = (int16_t)(forward_z);
    matrix.m[1][0] = (int16_t)(0);
    matrix.m[2][0] = (int16_t)(0u - (uint32_t)forward_x);
    matrix.m[0][1] = (int16_t)(up_x);
    matrix.m[1][1] = (int16_t)(up_y);
    matrix.m[2][1] = (int16_t)(up_z);
    matrix.m[0][2] = (int16_t)(forward_x);
    matrix.m[1][2] = (int16_t)(forward_y);
    matrix.m[2][2] = (int16_t)(forward_z);
    translation.x = frame->t[0];
    translation.y = frame->t[1];
    translation.z = frame->t[2];
    translation.y = 0u - (uint32_t)translation.y;
    matrix.t[0] = translation.x;
    matrix.t[1] = translation.y;
    matrix.t[2] = translation.z;
    (void)right;
    sf_transform_apply_matrix(&matrix, point, output);
    output->word[0] += matrix.t[0];
    output->word[1] += matrix.t[1];
    return output->word[2] += matrix.t[2];
}
