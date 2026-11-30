#include "sf/recovered.h"

int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame)
{
    if (animation == NULL)
        return 1;
    *frame = animation->frame;
    return 0;
}

int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output)
{
#ifdef SF_PS1_MATCHING
    const SfOffset4 *source = (const SfOffset4 *)(uintptr_t)animation->bounds;
    SfOffset4 *destination = (SfOffset4 *)output;
    (void)reserved;
    destination[0] = source[0];
    destination[1] = source[1];
#else
    const SfBounds *source = (const SfBounds *)(uintptr_t)animation->bounds;
    uint32_t a, b, c, d;
    (void)reserved;
    /* The two 16-byte groups are sequential. A single 32-byte copy would
     * change behavior for overlapping source and output buffers. */
    a = source->word[0]; b = source->word[1];
    c = source->word[2]; d = source->word[3];
    output->word[0] = a; output->word[1] = b;
    output->word[2] = c; output->word[3] = d;
    a = source->word[4]; b = source->word[5];
    c = source->word[6]; d = source->word[7];
    output->word[4] = a; output->word[5] = b;
    output->word[6] = c; output->word[7] = d;
#endif
    return 0;
}

int32_t EGSAnimSetBox(const SfAnim *animation, uint32_t reserved, const SfBounds *input)
{
#ifdef SF_PS1_MATCHING
    const SfOffset4 *source = (const SfOffset4 *)input;
    SfOffset4 *destination = (SfOffset4 *)(uintptr_t)animation->bounds;
    (void)reserved;
    destination[0] = source[0];
    destination[1] = source[1];
#else
    SfBounds *destination = (SfBounds *)(uintptr_t)animation->bounds;
    uint32_t a, b, c, d;
    (void)reserved;
    a = input->word[0]; b = input->word[1];
    c = input->word[2]; d = input->word[3];
    destination->word[0] = a; destination->word[1] = b;
    destination->word[2] = c; destination->word[3] = d;
    a = input->word[4]; b = input->word[5];
    c = input->word[6]; d = input->word[7];
    destination->word[4] = a; destination->word[5] = b;
    destination->word[6] = c; destination->word[7] = d;
#endif
    return 0;
}
