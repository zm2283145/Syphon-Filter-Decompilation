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



SfSpriteRecord44 *BulletTextureGet(uint32_t type)
{
    uint32_t index;
    SfSpriteRecord44 *result;
    if (type<26u)
        index=sf_bullet_texture_ids[type];
    else
        index=2;
    if (index!=0) {
#ifdef SF_PS1_MATCHING
        result=&sf_bullet_textures[index];
#else
        result=(SfSpriteRecord44 *)((uintptr_t)sf_bullet_textures+(uint32_t)(44u*index));
#endif
    } else {
        result=NULL;
    }
    return result;
}

SfSpriteRecord44 *SpriteFootFxTextureGet(uint32_t index)
{
#ifdef SF_PS1_MATCHING
    return &sf_footfx_textures[index];
#else
    return (SfSpriteRecord44 *)((uintptr_t)sf_footfx_textures+(uint32_t)(44u*index));
#endif
}

void SpriteInitTemporary(void)
{
    int32_t i=0;
    int32_t available=-1;
    int32_t *length=sf_sprite_temporary_lengths;
    do {
        sf_sprite_temporary[i].word[10]=0;
        *length++=available;
    } while (++i<42);
}

int32_t SpriteDisposeTemporary(SfSpriteRecord44 *sprite)
{
    int32_t index;
    int32_t count;
    int32_t result=0;
#ifdef SF_PS1_MATCHING
    index=(int32_t)(sprite-sf_sprite_temporary);
#else
    /* PS1 exact pointer-difference arithmetic, including malformed addresses. */
    index=(int32_t)((uint32_t)((uintptr_t)sprite-(uintptr_t)sf_sprite_temporary)*0xba2e8ba3u)>>2;
#endif
    if ((uint32_t)index>=42u)
        return 2;
    if (sf_sprite_temporary_lengths[index]<=0)
        return 3;
    count=1;
    if (count<sf_sprite_temporary_lengths[index]) {
        do {
            if (sf_sprite_temporary_lengths[count+index]!=0) {
                goto invalid;
            }
            sf_sprite_temporary_lengths[count+index]=-1;
            ++count;
        } while (count<sf_sprite_temporary_lengths[index]);
    }
    if (sf_sprite_temporary_lengths[count+index]==0)
        goto released;
invalid:
    result=3;
released:
    sf_sprite_temporary_lengths[index]=-1;
    return result;
}
