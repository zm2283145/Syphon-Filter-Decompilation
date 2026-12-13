#ifndef SF_OVERLAY_TITLE_US_H
#define SF_OVERLAY_TITLE_US_H
#include "sf/overlay_title.h"

#ifdef SF_PS1_MATCHING
/* Adapted with permission from MrSapps/UnfilteredSyphon 76bbd940, src/title/title.c. */
struct SfTitleRGB { uint8_t r, g, b; };
struct SfTitleSprite {
    uint32_t prefix[5];
    uint8_t r, g, b, code;
    uint32_t tail[5];
};

static inline void TitleSpriteGetRGB(struct SfTitleRGB *c, struct SfTitleSprite *sprite)
{
    c->r = sprite->r;
    c->g = sprite->g;
    c->b = sprite->b;
}

static inline void TitleSpritePutRGB(struct SfTitleSprite *sprite, struct SfTitleRGB *c)
{
    sprite->r = c->r;
    sprite->g = c->g;
    sprite->b = c->b;
}
#endif
#endif
