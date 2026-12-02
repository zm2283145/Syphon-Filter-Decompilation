/* Caller-only fixture, never selected by the normal production profile. */
#include "game_draft.h"

typedef uint32 (*SfValueRootContract)(uint32 value);
static SfValueRootContract contracts[2];

SF_TEST_EXPORT void sf_test_value_root_provider_hooks(
    SfValueRootContract root12, SfValueRootContract root0)
{
    contracts[0] = root12;
    contracts[1] = root0;
}

uint32 sf_math_square_root12_provider(uint32 value)
{
    if (contracts[0] == NULL)
        abort();
    return contracts[0](value);
}

uint32 sf_math_square_root0_provider(uint32 value)
{
    if (contracts[1] == NULL)
        abort();
    return contracts[1](value);
}
