#include "sf/recovered.h"

/* Retail MAIN display/file helpers shared with Syphon Filter 2 (main-b batch 16). SF1 differs
 * from the SF2 matches in small ways: the fogged-out distance adds 1/8 (not 1/4), EGSDisplayClear
 * has no DrawSync, and EGSFileSearchCD scans 16 fog-header entries of 24 bytes with a 16-byte
 * name buffer. Names from SIPHON.MAP (EGSDisplayFlushClearRegions / EGSDisplayClearRegion are
 * the two 8-byte stubs after EGSDisplayClear). */

uint32_t EGSDisplayGetFuzzyFoggedOutDistance(void)
{
    uint32_t fog = gTerrainFog;
    uint32_t near = fog & 0xffff;
    uint32_t shift = (fog >> 16) - 1;
    uint32_t dist = near + ((4096 - near) >> shift);

    if (near >= 4096)
        return 15000;
    return dist + (dist >> 3);
}

void EGSDisplayClear(void)
{
    SfClearRect rect;
    uint16_t width, height;

    EGSDeviceGraphicsGetResolution(&width, &height);
    rect.y = 0;
    rect.x = 0;
    rect.w = width;
    rect.h = height * 2;
    ClearImage(&rect, 0, 0, 0);
}

int32_t EGSDisplayFlushClearRegions(void)
{
    return 1;
}

int32_t EGSDisplayClearRegion(void)
{
    return 0;
}

SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name)
{
    char buffer[16];
    char *separator;
    const uint8_t *item;
    int32_t index;
    uint32_t offset;
    uint32_t sectors;
    if (gFogHeader) {
        separator = strrchr(name, '\\');
        /* The original leaves the buffer unchanged without a separator. */
        if (separator)
            strcpy(buffer, separator + 1);
        separator = strchr(buffer, ';');
        if (separator)
            *separator = 0;
        for (index = 0, offset = 16; index < 16; ++index, offset += 24) {
            item = (const uint8_t *)(uintptr_t)gFogHeader + offset;
            if (!strcmp((const char *)item, buffer)) {
                CdIntToPos((int32_t)(
                    ((const uint32_t *)(uintptr_t)gFogHeader)[2] +
                    *(const uint32_t *)(item + 16)), entry->location.byte);
                sectors = *(const uint32_t *)(item + 20);
                if (!sectors)
                    return 0;
                entry->size = sectors << 11;
                return entry;
            }
        }
    }
    return CdSearchFile(entry, name);
}

/* main-b round 5: FindFreeFile (SF2 core_round46 source adapted to SF1 SfFileR). */
uint32_t FindFreeFile(void)
{
    int32_t i;
    int32_t offset;
    uint32_t marker;
    if (!gFilesInitialized) {
        gFilesInitialized = 1;
        marker = 0xcacacacau;
        for (offset = 80; offset >= 0; offset -= 20)
            *(uint32_t *)((uint8_t *)gFileArray + offset + 4) = marker;
    }
    for (i = 0; i < 5; ++i) {
        if (gFileArray[i].length_04 == (int32_t)0xcacacacau) {
            gFileArray[i].length_04 = 0;
            return (uint32_t)(uintptr_t)&gFileArray[i];
        }
    }
    return 0;
}

/* EGSFaceListHead (SIPHON.MAP): returns the last node of a singly linked face list. Compiled C
 * (integrator 2026-12-03: exact with gcc 2.7.2 cdk and psx), replacing the earlier .s source. */
void *EGSFaceListHead(void **list)
{
    while (*list != 0)
        list = (void **)*list;
    return list;
}

/* EGSDisplayRunTextureAnimations (SIPHON.MAP): SF2 match adapted to SF1 (byte width/height, one delay byte,
 * frame advanced before MoveImage). */
void EGSDisplayRunTextureAnimations(void)
{
    SfTexAnimNode *node;
    SfTexAnim *anim;
    SfTexAnimRect r;
    int16_t *pos;
    uint16_t frame;

    for (node = sfTextureAnimationHead; node; node = node->next_08) {
        anim = node->anim;
        r.w = anim->width_08;
        r.h = anim->height_09;
        if (!anim->delay_05)
            return;
        if (sfTicks < anim->last_0c + anim->delay_05)
            return;
        frame = anim->frame_06;
        anim->last_0c = sfTicks;
        pos = &anim->frames_14[(int16_t)frame * 2];
        anim->frame_06 = frame + 1;
        r.x = pos[0];
        r.y = pos[1];
        MoveImage(&r, anim->dest_10[0], anim->dest_10[1]);
        if (anim->frame_06 == anim->count_04)
            anim->frame_06 = 0;
    }
}