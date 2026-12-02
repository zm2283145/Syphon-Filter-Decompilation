#include "sf/recovered.h"

SF_API uint32_t EGSMath_ValueArctan(uint32_t first, uint32_t second, uint32_t *result)
{
    *result = sf_math_arctan_provider(first, second);
    return 0;
}

SF_API uint32_t EGSMath_ValueSin(uint32_t value, uint32_t *result)
{
    *result = sf_math_sin_provider(value);
    return 0;
}

SF_API uint32_t EGSMath_ValueCos(uint32_t value, uint32_t *result)
{
    *result = sf_math_cos_provider(value);
    return 0;
}
