#include "game_draft.h"
#include "sf/recovered.h"

uint32 sf_EGSMath_ValueArctan(uint32 first, uint32 second, uint32 result)
{
    FUNCTION_MARKER(0x800D93D4u, "SCUS_942.40");
    SF_MATH_VALUE_STORE(result, sf_math_arctan_provider(first, second));
    return 0;
}

uint32 sf_EGSMath_ValueSin(uint32 value, uint32 result)
{
    FUNCTION_MARKER(0x800D9404u, "SCUS_942.40");
    SF_MATH_VALUE_STORE(result, sf_math_sin_provider(value));
    return 0;
}

uint32 sf_EGSMath_ValueCos(uint32 value, uint32 result)
{
    FUNCTION_MARKER(0x800D9434u, "SCUS_942.40");
    SF_MATH_VALUE_STORE(result, sf_math_cos_provider(value));
    return 0;
}
