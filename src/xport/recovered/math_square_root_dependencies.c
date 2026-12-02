#include "game_draft.h"

/* Existing production SDK boundaries; their implementations remain unverified. */
uint32 sf_math_square_root12_provider(uint32 value)
{
    return (uint32)sf_SquareRoot12((sint32)value);
}

uint32 sf_math_square_root0_provider(uint32 value)
{
    return (uint32)sf_SquareRoot0((sint32)value);
}
