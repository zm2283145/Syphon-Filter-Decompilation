/* SF1 unit: sprite_creation part 2 of 2 */
uint32_t EGSTextureCreate(SfSpriteRecord44 *texture)
{
    uint32_t *data=(uint32_t *)(uintptr_t)SF_CREATE_RECORD(texture)->word[0];
    uint32_t *info=SF_CREATE_INFO(texture);
    if (data==0 || SF_CREATE_WORD(data)[0]!=16)
        return 19;
    sf_create_tim_info(SF_CREATE_DATA_NEXT(data),info);
    SF_CREATE_RECORD(texture)->word[10]=0;
    SF_CREATE_BYTE(texture)[9]=0;
    SF_CREATE_BYTE(texture)[8]=0;
    return 0;
}

/* SF1 unit: counterpart_matches part 20 of 127 */
/* 0x800DDD88: EGSTextureCreateAnimated (prototype MAP name). Links a texture to
   the shared animation slot for its size, allocating a new slot from the
   50-entry pool when none matches. */
int32_t EGSTextureCreateAnimated(uint8_t *texture, int16_t *size)
{
    typedef struct SfTexAnimSlot {
        int16_t x;
        int16_t y;
        uint8_t used;
        uint8_t pad5[3];
        struct SfTexAnimSlot *next;
    } SfTexAnimSlot;
    extern SfTexAnimSlot *SfWord_801165E0;
    extern int16_t SfHalf_801165E4;
    extern SfTexAnimSlot SfData_80122830[];
    extern const char SfEgstexSourceFile[];
    SfTexAnimSlot *slot;
    SfTexAnimSlot *entry;

    if (texture == 0) {
        return 19;
    }
    if ((uint16_t)size[0] >= 1024) {
        return 14;
    }
    if ((uint16_t)size[1] >= 512) {
        return 14;
    }
    texture[8] = 1;
    slot = SfWord_801165E0;
    if (slot != 0) {
        do {
            if (slot->x == size[0] && slot->y == size[1]) {
                *(SfTexAnimSlot **)(texture + 4) = slot;
                slot = 0;
            } else if (slot->next == 0) {
                entry = &SfData_80122830[SfHalf_801165E4++];
                if (SfHalf_801165E4 >= 50) {
                    EGSDebugAssert(1, 0, SfEgstexSourceFile, 158);
                }
                if (entry != 0) {
                    entry->x = size[0];
                    entry->y = size[1];
                    entry->used = 0;
                    entry->next = 0;
                    *(SfTexAnimSlot **)(texture + 4) = entry;
                    slot->next = entry;
                    slot = 0;
                }
            } else {
                slot = slot->next;
            }
        } while (slot != 0);
    } else {
        entry = &SfData_80122830[SfHalf_801165E4++];
        if (SfHalf_801165E4 >= 50) {
            EGSDebugAssert(1, 0, SfEgstexSourceFile, 182);
        }
        if (entry != 0) {
            entry->x = size[0];
            entry->y = size[1];
            entry->used = 0;
            entry->next = 0;
            SfWord_801165E0 = entry;
            *(SfTexAnimSlot **)(texture + 4) = entry;
        }
    }
    return 0;
}


/* SF1 unit: egs_ports_b part 8 of 10 */
int32_t EGSTextureLoad(uint8_t *texture)
{
    SfClearRect image;
    SfClearRect clut;
    SfTextureInfo *info;

    DrawSync(0);
    info = (SfTextureInfo *)(texture + 12);
    if (!info)
        return 19;
    image.x = info->image.x;
    image.y = info->image.y;
    image.w = info->image.w;
    image.h = info->image.h;
    LoadImage(&image, info->pixels);
    if ((info->flags >> 3) & 1) {
        clut.x = info->clut.x;
        clut.y = info->clut.y;
        clut.w = info->clut.w;
        clut.h = info->clut.h;
        LoadImage(&clut, info->palette);
    }
    texture[9] = 1;
    return 0;
}


/* SF1 unit: counterpart_matches part 8 of 127 */
/* 0x800DE058 */
int32_t EGSTextureMove(uint8_t *texture)
{
    SfTexAnimRect rect;
    uint8_t *image;
    uint8_t move;

    image = texture + 0xC;
    move = 1;
    if (image == 0) {
        return 19;
    }
    if (texture[9] != 1) {
        return 25;
    }
    if (*(uint8_t **)(texture + 4) != 0 && (*(uint8_t **)(texture + 4))[4] == 1) {
        move = 0;
    }
    if (move == 1) {
        (*(uint8_t **)(texture + 4))[4] = 1;
        rect.x = *(int16_t *)(image + 4);
        rect.y = *(int16_t *)(image + 6);
        rect.w = *(int16_t *)(image + 8);
        rect.h = *(int16_t *)(image + 10);
        MoveImage(&rect, *(int16_t *)*(uint8_t **)(texture + 4), *(int16_t *)(*(uint8_t **)(texture + 4) + 2));
    }
    return 0;
}


/* SF1 unit: egs_anim_b part 4 of 5 */
int32_t EGSTextureCreateSprite(uint8_t *tex, uint8_t *spr, int x, int y, int16_t w, uint16_t h)
{
    int fmt;
    int shift;
    unsigned int tpage;

    if (tex == 0) {
        return 19;
    }
    fmt = *(uint32_t *)(tex + 12) & 3;
    shift = 2 - fmt;
    tpage = GetTPage(fmt, 0, *(int16_t *)(tex + 16), *(int16_t *)(tex + 18));
    *(uint32_t *)spr = fmt << 24;
    *(int16_t *)(spr + 4) = x - *(uint16_t *)&POSITION.x;
    *(int16_t *)(spr + 6) = y - *(uint16_t *)&POSITION.y;
    tpage &= 0x1f;
    if (w == 0) {
        *(uint16_t *)(spr + 8) = *(uint16_t *)(tex + 20) << shift;
    } else {
        *(uint16_t *)(spr + 8) = w;
    }
    if (h == 0) {
        *(uint16_t *)(spr + 10) = *(uint16_t *)(tex + 22);
    } else {
        *(uint16_t *)(spr + 10) = h;
    }
    *(uint16_t *)(spr + 12) = tpage;
    *(int16_t *)(spr + 24) = *(uint16_t *)(spr + 8) >> 1;
    *(int16_t *)(spr + 26) = *(uint16_t *)(spr + 10) >> 1;
    if (tpage < 16) {
        spr[14] = (*(int16_t *)(tex + 16) - tpage * 64) << shift;
    } else {
        spr[14] = (*(int16_t *)(tex + 16) - (tpage - 16) * 64) << shift;
    }
    spr[15] = *(uint16_t *)(tex + 18);
    *(uint16_t *)(spr + 16) = *(uint16_t *)(tex + 28);
    *(uint16_t *)(spr + 18) = *(uint16_t *)(tex + 30);
    spr[20] = 128;
    spr[21] = 128;
    spr[22] = 128;
    *(int32_t *)(spr + 32) = 0;
    *(int16_t *)(spr + 28) = 4096;
    *(int16_t *)(spr + 30) = 4096;
    *(int32_t *)(spr + 36) = 0;
    return 0;
}


/* SF1 unit: texture */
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

uint32_t EGSTextureGetSpriteXY(SfMultiRecord44 *sprite,SfMultiXY *output)
{
    if (sprite==NULL)
        return 22;
    SF_TEXTURE_OUTPUT(output)->x=(int16_t)((uint16_t)SF_TEXTURE_SPRITE(sprite)->field.x+(uint16_t)SF_TEXTURE_ORIGIN.x);
    SF_TEXTURE_OUTPUT(output)->y=(int16_t)((uint16_t)SF_TEXTURE_SPRITE(sprite)->field.y+(uint16_t)SF_TEXTURE_ORIGIN.y);
    return 0;
}

