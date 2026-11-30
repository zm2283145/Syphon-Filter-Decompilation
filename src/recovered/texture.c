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
    uint32_t flags;
    if (sprite == NULL)
        return 0x16;
    flags = sprite->flags & 0x8fffffffu;
    sprite->flags = flags;
    if (mode != 4u)
        sprite->flags = flags | 0x40000000u | ((mode & 3u) << 28);
    return 0;
}
