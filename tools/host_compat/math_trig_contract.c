/* Caller-only fixture, never selected by the normal production profile. */
#include "game_draft.h"

typedef uint32 (*SfTrigPairContract)(uint32 first, uint32 second);
typedef uint32 (*SfTrigValueContract)(uint32 value);
static SfTrigPairContract arctan_contract;
static SfTrigValueContract sin_contract, cos_contract;

SF_TEST_EXPORT void sf_test_trig_provider_hooks(
    SfTrigPairContract arctan, SfTrigValueContract sine, SfTrigValueContract cosine)
{
    arctan_contract = arctan;
    sin_contract = sine;
    cos_contract = cosine;
}

uint32 sf_math_arctan_provider(uint32 first, uint32 second)
{
    if (arctan_contract == NULL)
        abort();
    return arctan_contract(first, second);
}

uint32 sf_math_sin_provider(uint32 value)
{
    if (sin_contract == NULL)
        abort();
    return sin_contract(value);
}

uint32 sf_math_cos_provider(uint32 value)
{
    if (cos_contract == NULL)
        abort();
    return cos_contract(value);
}
