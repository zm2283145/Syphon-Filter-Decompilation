/* Caller-only fixture; never selected by the normal production profile. */
#include "game_draft.h"

typedef uint32 (*SfLinear3Contract)(uint32 *coefficients, uint32 forwarded_word);
static SfLinear3Contract contract;

SF_TEST_EXPORT void sf_test_linear3_provider_hook(SfLinear3Contract hook)
{
    contract = hook;
}

uint32 sf_math_linear3_provider(uint32 *coefficients, uint32 forwarded_word)
{
    if (contract == NULL)
        abort();
    return contract(coefficients, forwarded_word);
}
