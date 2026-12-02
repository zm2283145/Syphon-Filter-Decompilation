#include "game_draft.h"
#include "sf/recovered.h"

uint32 sf_EGSMathFIX_ValueSquareRoot(uint32 value, uint32 result)
{
    FUNCTION_MARKER(0x800D9374u, "SCUS_942.40");
    SF_MATH_VALUE_STORE(result, sf_math_square_root12_provider(value));
    return 0;
}

uint32 sf_EGSMathINT_ValueSquareRoot(uint32 value, uint32 result)
{
    FUNCTION_MARKER(0x800D93A4u, "SCUS_942.40");
    SF_MATH_VALUE_STORE(result, sf_math_square_root0_provider(value));
    return 0;
}
