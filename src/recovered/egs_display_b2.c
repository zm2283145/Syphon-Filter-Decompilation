#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* byte/halfword field stores narrow as compiled */
#endif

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

/* EGSDisplayInitTextureAnimation (SIPHON.MAP): SF2 match on the SF1 24-byte texture-animation record (SfTexAnim). */
uint8_t *EGSDisplayInitTextureAnimation(void *frames, void *info, int32_t count, int32_t delay, int32_t mode)
{
    SfTexAnim *anim = EGSMemMalloc(24);

    anim->width_08 = 16;
    anim->dest_10 = frames;
    anim->frames_14 = info;
    anim->count_04 = count;
    anim->height_09 = 64;
    if (mode >= 0)
        anim->frame_06 = mode;
    else
        anim->frame_06 = 0;
    anim->delay_05 = delay;
    anim->last_0c = 0;
    anim->unknown_00 = EGSListAdd(gTextureAnimationList, (uint32_t)(uintptr_t)anim);
    return (uint8_t *)anim;
}

/* EGSDisplayGetSectorRotBoxList / EGSDisplayGetMovieHeap / EGSDisplayForceUpdate (SIPHON.MAP): three routines of one
 * former inventory span; the box-list lookup is the SF2 match without its null check. */
void EGSDisplayGetSectorRotBoxList(void *animation, uint32_t *count, uint8_t **boxes)
{
#define anim ((int32_t *)animation)
    int32_t *list = 0;
    uint8_t *sector;

    sector = *(uint8_t **)(uintptr_t)(anim[4] + 0x20);
    if (sector != (uint8_t *)-1)
        list = *(int32_t **)(sector + 0x84);
    if (list == 0 || anim[0] == 0) {
        *count = 0;
        *boxes = 0;
    } else {
        *count = list[0];
        *boxes = (uint8_t *)(list + 1);
    }
#undef anim
}

uint32_t EGSDisplayGetMovieHeap(void)
{
    extern uint32_t gTextureCache;

    return gTextureCache;
}

void EGSDisplayForceUpdate(uint8_t *anim)
{
    anim[8] |= 0x80;
}

/* EGSDisplayFlashlightOn (SIPHON.MAP; SF2 match): add an idle, configured flashlight to gFlashlightList. */
int32_t EGSDisplayFlashlightOn(uint32_t *light)
{
    if (light[0] != 0 || light[2] == 0)
        return 0;
    light[0] = EGSListAdd(gFlashlightList, (uint32_t)(uintptr_t)light);
    return 1;
}

/* EGSDisplayIsFlashlightOn (SIPHON.MAP): a flashlight is on while it holds its list node. */
int32_t EGSDisplayIsFlashlightOn(uint32_t *light)
{
    return light[0] != 0;
}

/* EGSDisplayQueueInterrupt (SIPHON.MAP; SF1 form of the SF2/SF3 match): queue a display-frame callback in the
 * 12-entry gDisplayInterruptArray pool linked on gDisplayInterruptList, re-arm a queued (callback, argument) pair,
 * or (delay 0) cancel it. */
void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument)
{
    typedef struct { uint32_t callback; int32_t count; uint32_t arg; } DisplayInterrupt;
    typedef struct InterruptNode { DisplayInterrupt *item; int32_t pad; struct InterruptNode *next; } InterruptNode;
    InterruptNode *node = (InterruptNode *)gDisplayInterruptList;
    DisplayInterrupt *slot;
    int32_t i;

    if (sfDisplayInterruptReset) {
        int32_t offset;
        for (offset = (int32_t)(11 * sizeof(DisplayInterrupt)); offset >= 0; offset -= (int32_t)sizeof(DisplayInterrupt))
            *(uint32_t *)((uint8_t *)gDisplayInterruptArray + offset) = 0;
        sfDisplayInterruptReset = 0;
    }
    for (; node != 0; node = node->next) {
        DisplayInterrupt *item = node->item;
        if (item->callback == callback && item->arg == argument) {
            if (delay == 0) {
                EGSListRemove((uint32_t *)sfDisplayInterruptListAddr, (uint32_t)(uintptr_t)node);
                item->callback = 0;
            } else
                item->count = delay;
            return;
        }
    }
    if (delay == 0)
        return;
    for (i = 0; i < 12; i++) {
        slot = &((DisplayInterrupt *)gDisplayInterruptArray)[i];
        if (slot->callback == 0)
            break;
    }
    if (i < 12) {
        slot->callback = callback;
        slot->count = delay;
        slot->arg = argument;
        EGSListAdd((uint32_t *)sfDisplayInterruptListAddr, (uint32_t)(uintptr_t)slot);
    }
}
/* EGSDisplayCheckInterruptQueue (SIPHON.MAP): count down queued callbacks (every frame when forced, else only
 * the 0xE0C00000 always-tick entries) and run each that reaches zero unless the level serial changed. */
void EGSDisplayCheckInterruptQueue(uint8_t force)
{
    typedef struct { void (*callback)(int32_t); int32_t count; int32_t arg; } DisplayInterrupt;
    typedef struct InterruptNode { DisplayInterrupt *item; int32_t pad; struct InterruptNode *next; } InterruptNode;
    InterruptNode *node = (InterruptNode *)gDisplayInterruptList;
    InterruptNode *next;
    DisplayInterrupt *item;
    void (*callback)(int32_t);
    int32_t serial = sfCameraWord9C;
    int32_t count;

    while (node != 0) {
        item = node->item;
        next = node->next;
        count = 666;
        if (force || item->arg == (int32_t)0xE0C00000)
            count = --item->count;
        if (count == 0) {
            callback = item->callback;
            item->callback = 0;
            EGSListRemove((uint32_t *)sfDisplayInterruptListAddr, (uint32_t)(uintptr_t)node);
            if (sfCameraWord9C == serial)
                callback(item->arg);
        }
        node = next;
    }
}

/* EGSDisplayPacketAreaMalloc (SIPHON.MAP; SF2/SF3 match plus SF1's two asserts): take half of an 8-byte-rounded
 * block from the end of each packet buffer (gPacketAreaSize / gPacketAreaSafeSize shrink, gPacketAreaMallocSize
 * records the half), move the second buffer pointer and return the zeroed block behind it. */
void *EGSDisplayPacketAreaMalloc(int32_t size)
{
    int32_t half;
    int32_t *p;
    int32_t *q;
    int32_t i;

    DrawSync(0);
    size = (size + 8) & ~7;
    half = size >> 1;
    if (gPacketAreaSize < half)
        EGSDebugAssert(1, 0, SfEgsdispSourceFile, 2107);
    if (gPacketAreaMallocSize != 0)
        EGSDebugAssert(1, 0, SfEgsdispSourceFile, 2108);
    gPacketAreaMallocSize = half;
    gPacketAreaSize -= half;
    gPacketAreaSafeSize -= half;
    sf_packet_area_end[0] = gOutPacket + gPacketAreaSize;
    p = (int32_t *)(sf_packet_area_end[0] + gPacketAreaSize);
    q = p;
    for (i = 0; i < size >> 2; i++)
        *q++ = 0;
    return p;
}

/* EGSDisplayHMDCache (SIPHON.MAP; SF2/SF3 match plus SF1's asserts): maintain the model's display cache
 * (hmd+16 -> +32 -> +16: count + 60-byte entries): drop entries whose owner no longer validates, then claim a
 * free entry for hmd (linking its frame under the entry's frame node) or release hmd's entry. */
void EGSDisplayHMDCache(uint8_t *hmd, int32_t add)
{
    typedef struct { uint8_t *owner; uint8_t *frame; int32_t data; int32_t used; uint8_t pad[44]; } SfHMDCacheEntry;
    typedef struct { int32_t count; SfHMDCacheEntry *entries; } SfHMDCache;
    SfHMDCache *cache = *(SfHMDCache **)(*(uint8_t **)(*(uint8_t **)(hmd + 16) + 32) + 16);
    uint8_t *self = hmd;
    int32_t i;

    if (cache == 0)
        EGSDebugAssert(1, 0, SfEgsdispSourceFile, 2485);
    for (i = 0; i < cache->count; i++) {
        uint8_t *owner = cache->entries[i].owner;
        if (owner != 0 && !ValidateHMD(*(uint16_t *)(owner + 20) & 0x3FF))
            cache->entries[i].owner = 0;
    }
    for (i = 0; i < cache->count; i++) {
        SfHMDCacheEntry *e = &cache->entries[i];
        if (add) {
            if (e->owner == 0) {
                e->owner = hmd;
                *(uint8_t **)(self + 24) = e->frame;
                *(int32_t *)(self + 36) = e->data;
                e->used = 0;
                EGSFrameAddNode(*(void **)(e->frame + 56), *(void **)(hmd + 12));
                return;
            }
        } else if (e->owner == hmd) {
            e->owner = 0;
            *(uint8_t **)(self + 24) = 0;
            *(int32_t *)(self + 36) = 0;
            return;
        }
    }
    EGSDebugAssert(1, 0, SfEgsdispSourceFile, 2518);
}

/* EGSDisplayMalloc (SIPHON.MAP; SF1 form of the SF2 match): allocate the sort info ((gHMDVertTriplets + 4) * 36
 * bytes), each camera's ordering tables (244-byte cameras; the HMD ordering table before the last one), then split
 * what is left of size (less 2 KB) into the two packet buffers. Returns the packet count (bytes per buffer / 40),
 * also stored in gMaxPackets. */
int32_t EGSDisplayMalloc(int32_t size)
{
    int32_t used;
    int32_t half;
    int32_t count;
    int32_t i;

    gInitHeap = 0;
    used = (gHMDVertTriplets + 4) * 36;
    gSortInfo[0] = EGSMemMalloc(used);
    for (i = 0; i < gCameraID; i++) {
        if (i == gCameraID - 1)
            used += HMDInitOT();
        used += EGSDisplayCameraMalloc((uint8_t *)&gCameraArray + i * 244, 0);
    }
    half = (size - used - 2048) >> 1;
    gPacketAreaSize = half & ~7;
    sfPacketAreaReady = 1;
    gPacketAreaSafeSize = half & ~7;
    count = half / 40;
    sf_packet_area_end[0] = EGSMemMalloc(gPacketAreaSize);
    gOutPacket = EGSMemMalloc(gPacketAreaSize);
    gMaxPackets = count;
    return count;
}

/* EGSDisplayPacketAreaFree (SIPHON.MAP): give a EGSDisplayPacketAreaMalloc block back to both packet buffers. */
void EGSDisplayPacketAreaFree(void)
{
    if (gPacketAreaMallocSize != 0) {
        gPacketAreaSize += gPacketAreaMallocSize;
        gPacketAreaSafeSize += gPacketAreaMallocSize;
        gPacketAreaMallocSize = 0;
        sf_packet_area_end[0] = gOutPacket + gPacketAreaSize;
        DrawSync(0);
    }
}

/* egsDisplaySetupDamage (SIPHON.MAP): copy the damage-poly list of the model's cache entry (gGabeCache when the
 * model is camera 0's subject) into the scratchpad (0x1F8000C0), zero terminated. PS1-only body: it writes the
 * scratchpad directly, so the host keeps its native stub (tools/host_compat/main_b_calls.c). */
#ifdef SF_PS1_MATCHING
void egsDisplaySetupDamage(uint32_t *flags, uint8_t *hmd)
{
    typedef struct { uint8_t *owner; int32_t unknown_04[2]; int32_t count; int32_t list[11]; } SfDamageEntry;
    typedef struct { int32_t count; SfDamageEntry *entries; } SfDamageCache;
    int32_t *out = (int32_t *)0x1F8000C0;
    SfDamageCache *cache = (SfDamageCache *)flags[4];
    int32_t i;
    int32_t j;

    if (hmd == (uint8_t *)sfCameraWord9C)
        cache = (SfDamageCache *)gGabeCache;
    if (cache != 0) {
        for (i = 0; i < cache->count; i++) {
            SfDamageEntry *e = &cache->entries[i];
            if (e->owner == hmd) {
                int32_t n = e->count;
                for (j = 0; j < n; j++)
                    *out++ = e->list[j];
                break;
            }
        }
    }
    *out = 0;
}
#endif

/* EGSDisplayRegisterHMD (SIPHON.MAP): grow gHMDVertTriplets to the model's total vertex-triplet count; models of
 * type 15 get four fixed offsets in their primitive header. */
void EGSDisplayRegisterHMD(uint8_t *hmd)
{
    int32_t *p = (int32_t *)(((int32_t *)hmd)[2] * 4 + (uintptr_t)hmd + 36);
    int32_t count = ((int32_t *)hmd)[1];
    int32_t total = 0;
    int32_t i;

    for (i = 0; i < count; i++) {
        total += p[2];
        p = (int32_t *)((uint8_t *)p + p[0]);
    }
    if (gHMDVertTriplets < total)
        gHMDVertTriplets = total;
    if (((int32_t *)hmd)[1] == 15) {
        SfRotVec *q = (SfRotVec *)(hmd + ((int32_t *)hmd)[5] + 416);
        q[0].vy = -51;
        q[1].vy = -10;
        q = (SfRotVec *)(hmd + ((int32_t *)hmd)[5] + 416);
        q[2].vy = -20;
        q[3].vy = 20;
    }
}

/* EGSDisplayMovieMalloc (SIPHON.MAP; SF2/SF3 match): move the packet area (gOutPacket / sf_packet_area_end,
 * gPacketAreaSize) behind the movie buffer, saving the old settings; a null buffer restores them. Built with
 * cc1 -G16: the 12-byte sfPacketAreaEnd12 view is small for cc1 (macro access) but lui-addressed by GNU as -G8. */
int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size)
{
    uint8_t *start = (uint8_t *)(((uintptr_t)(buffer + size) + 7) & ~7);
    uint8_t *end = sfPacketAreaEnd12[0] + gPacketAreaSize + 16376;
    uint32_t half = (uint32_t)(end - start - 8) >> 1;
    uint8_t *oldBase;
    uint8_t *oldCurrent;
    int32_t oldSize;

    if (buffer == 0) {
        if (sfMovieSavedSize == 0)
            return 0;
        gPacketAreaSize = sfMovieSavedSize;
        sfMovieSavedSize = 0;
        gOutPacket = sfMovieSavedBase;
        sfPacketAreaEnd12[0] = sfMovieSavedCurrent;
        return 1;
    }
    if (end < start) {
#ifdef SF_PS1_MATCHING
        extern int printf(const char *format, ...);
        printf(SfMovieMallocMessage);
#endif
    }
    oldBase = gOutPacket;
    oldSize = gPacketAreaSize;
    oldCurrent = sfPacketAreaEnd12[0];
    gPacketAreaSize = half;
    gOutPacket = start;
    sfPacketAreaEnd12[0] = (uint8_t *)((uintptr_t)(start + half + 3) & ~3);
    sfMovieSavedBase = oldBase;
    sfMovieSavedCurrent = oldCurrent;
    sfMovieSavedSize = oldSize;
    return half;
}

/* InitGabeDamage (SIPHON.MAP): reset the player-model damage cache (gGabeCache) to the single entry
 * gGabeCacheEntry[0], owned by camera 0's subject model. */
void InitGabeDamage(void)
{
    uint8_t *hmd;

    sfGabeCache8.count = 1;
    sfGabeCache8.entries = gGabeCacheEntry;
    hmd = (uint8_t *)(uintptr_t)sfCameraWord9C;
    gGabeCacheEntry[0].count = 0;
    gGabeCacheEntry[0].frame = *(uint8_t **)(hmd + 24);
    gGabeCacheEntry[0].owner = hmd;
}

/* EGSDisplaySetFlashlightParameters (SIPHON.MAP): intensity clamped to 128 into gFlashlightIntensity; gFlashlightShift
 * packs (base << 16) + shift. Both words live inside the hand-written display text (like lowColor). */
void EGSDisplaySetFlashlightParameters(int16_t intensity, int16_t shift, int16_t base)
{
    int32_t value = intensity;

    if (value > 128)
        value = 128;
    gFlashlightIntensity = value;
    gFlashlightShift = (int32_t)(((uint32_t)base << 16) + (uint32_t)shift);
}

/* EGSDisplayTextOverMovies (SIPHON.MAP): set or clear flag 4 in camera 1's halfword at +6 (gCameraArray + 250). */
void EGSDisplayTextOverMovies(uint8_t on)
{
    if (on)
        gCameraArray.second_camera_flags_fa |= 4;
    else
        gCameraArray.second_camera_flags_fa &= ~4;
}