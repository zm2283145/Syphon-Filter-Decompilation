#include "sf/recovered.h"

int32_t EGSTextureSetSpriteDimensions(SfSprite *sprite, uint32_t width, uint32_t height)
{
    if (sprite == NULL)
        return 0x16;
    sprite->width = (uint16_t)width;
    sprite->height = (uint16_t)height;
    return 0;
}

int32_t EGSTextureSetSpriteTransparency(SfSprite *sprite, uint32_t mode)
{
    if (sprite == NULL)
        return 0x16;
    sprite->flags &= ~0x40000000u;
    sprite->flags &= ~0x10000000u;
    sprite->flags &= ~0x20000000u;
    if (mode != 4u) {
        sprite->flags |= 0x40000000u;
        sprite->flags |= (mode & 3u) << 28;
    }
    return 0;
}
