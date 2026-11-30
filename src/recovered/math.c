#include "sf/recovered.h"

int32_t EGSMath_VectorNegate(const SfVector3 *source, SfVector3 *output)
{
    /* Unsigned storage gives the R3000's defined wraparound at INT_MIN.
     * Keep reads/writes sequential for partially overlapping vectors. */
    output->word[0] = 0u - source->word[0];
    output->word[1] = 0u - source->word[1];
    output->word[2] = 0u - source->word[2];
    return 0;
}
