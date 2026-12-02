#include "sf/recovered.h"

SF_API uint32_t EGSMathFIX_ValueSquareRoot(uint32_t value, uint32_t *result)
{
    *result = sf_math_square_root12_provider(value);
    return 0;
}

SF_API uint32_t EGSMathINT_ValueSquareRoot(uint32_t value, uint32_t *result)
{
    *result = sf_math_square_root0_provider(value);
    return 0;
}
