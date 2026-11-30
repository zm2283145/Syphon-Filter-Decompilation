/* Thin production boundaries for still-unverified original GTE implementations.
 * Keep these separate from host-test response providers and matching counts. */
#include "game_draft.h"
uint32 sf_transform_normalize_guest(uint32 input, uint32 output)
{
    return (uint32)sub_800C720C(input, output);
}
uint32 sf_transform_apply_matrix_guest(uint32 matrix, uint32 point, uint32 output)
{
    return sf_ApplyMatrixLV(matrix, point, output);
}
