#include "sf/recovered.h"

int32_t EGSTextureSetSpriteDimensions(SfSprite *sprite, uint32_t width, uint32_t height)
{
    if (sprite == NULL)
        return 0x16;
    sprite->width = (uint16_t)width;
    sprite->height = (uint16_t)height;
    return 0;
}
