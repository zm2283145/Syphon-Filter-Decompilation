#include "game_draft.h"

uint32 sf_EGSMathINT_SolveLinear3VectorEquationForParameters(
    uint32 input, uint32 forwarded_word)
{
    uint32 coefficients[12];
    const uint32 *records = SF_DRAFT_PTR(uint32, input);
    sint32 index;
    FUNCTION_MARKER(0x800DB3C4u, "SCUS_942.40");
    for (index = 0; index < 4; index++)
    {
        coefficients[index] = records[4 * index];
        coefficients[index + 4] = records[4 * index + 1];
        coefficients[index + 8] = records[4 * index + 2];
    }
    return sf_math_linear3_provider(coefficients, forwarded_word);
}
