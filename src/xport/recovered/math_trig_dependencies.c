#include "game_draft.h"

/* Existing SDK boundaries; no original trigonometric algorithm proof. */
uint32 sf_math_arctan_provider(uint32 first, uint32 second)
{
    return (uint32)sf_ratan2((sint32)first, (sint32)second);
}

uint32 sf_math_sin_provider(uint32 value)
{
    return (uint32)sf_rsin((sint32)value);
}

uint32 sf_math_cos_provider(uint32 value)
{
    return (uint32)sub_800EA474((sint32)value);
}
