#include "sf/recovered.h"

uint32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const uint32_t *records, uint32_t forwarded_word)
{
    uint32_t coefficients[12];
    int32_t index;
    for (index = 0; index < 4; index++)
    {
        coefficients[index] = records[4 * index];
        coefficients[index + 4] = records[4 * index + 1];
        coefficients[index + 8] = records[4 * index + 2];
    }
    return sf_math_linear3_provider(coefficients, forwarded_word);
}
