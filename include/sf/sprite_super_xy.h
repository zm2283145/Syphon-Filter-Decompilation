#ifndef SF_SPRITE_SUPER_XY_H
#define SF_SPRITE_SUPER_XY_H

#include "sf/recovered.h"

#ifndef SF_PROTOTYPE_19981111
#define SF_SUPER_SPRITE(s, i) (SF_TEXTURE_SPRITE(s)[i])
#ifdef SF_PS1_MATCHING
#define SF_SUPER_WIDTH(s, i) ((uint16_t)SF_SUPER_SPRITE(s, i).word[2])
#else
static __inline uint32_t sf_super_sprite_width(uintptr_t sprites, uint32_t index)
{
    const uint8_t *width = (const uint8_t *)sf_texture_pointer(SF_TEXTURE_OFFSET(sprites, 44u * index + 8u));
    return (uint32_t)width[0] | ((uint32_t)width[1] << 8);
}
#define SF_SUPER_WIDTH(s, i) sf_super_sprite_width((uintptr_t)(s), (i))
#endif

SF_API void SpriteSuperSetXY(SfMultiRecord44 *sprites, int32_t count, uint32_t x, uint32_t y);
#endif

#endif
