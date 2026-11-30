#include "sf/recovered.h"

int32_t EGSMath_VectorNegate(const SfVector3 *source, SfVector3 *output)
{
    /* Unsigned storage gives the R3000's defined wraparound at INT_MIN.
     * Keep reads/writes sequential for partially overlapping vectors. */
#ifdef SF_PS1_MATCHING
    output->word[0] = 0u - source->word[0];
    output->word[1] = 0u - source->word[1];
    output->word[2] = 0u - source->word[2];
#else
    const volatile uint32_t *input = source->word;
    volatile uint32_t *destination = output->word;
    destination[0] = 0u - input[0];
    destination[1] = 0u - input[1];
    destination[2] = 0u - input[2];
#endif
    return 0;
}
