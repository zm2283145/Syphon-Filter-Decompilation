#include "sf/recovered.h"

SfSpriteRecord44 *SpriteGet(uint32_t sprite)
{
#ifdef SF_PS1_MATCHING
    return &sf_sprite_templates[sprite];
#else
    /* PS1 word arithmetic wraps before adding the externally bound base.
     * The native view is a pointer identity; out-of-range IDs are not read. */
    return (SfSpriteRecord44 *)((uintptr_t)sf_sprite_templates + (uint32_t)(44u * sprite));
#endif
}

SfSpriteRecord44 *SpriteGetTemporary(int32_t count)
{
    int32_t i, j;
    for (i = 0; i + count < 42; i += sf_sprite_temporary_lengths[i]) {
        if (sf_sprite_temporary_lengths[i] <= 0) {
            for (j = i; sf_sprite_temporary_lengths[j] < 0 && j < i + count; ++j)
                ;
            if (j == i + count)
                break;
            i = j;
        }
    }
    if (i + count > 42)
        return NULL;
    sf_sprite_temporary_lengths[i] = count;
    for (j = i + 1; j < i + count; ++j)
#ifdef SF_PS1_MATCHING
        sf_sprite_temporary_lengths[j] = 0;
#else
        *((volatile int32_t *)sf_sprite_temporary_lengths + j) = 0;
#endif
    return &sf_sprite_temporary[i];
}
