#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword/byte writes */
#endif

/* Retail MAIN animation/display routines shared with Syphon Filter 2 (main-b batch 15):
 * EGSAnimSimpleCreate, DoSortHMD, EGSDisplayHAStart3 and EGSTextureCreateSprite (SIPHON.MAP
 * names). Located by the compiled SF2-source search and written with SF1 declarations;
 * EGSDisplayHAStart3 keeps SF1's (void *, void *, ...) prototype and views the first two
 * parameters through local macros so the register allocation stays that of the original. */

int32_t EGSAnimSimpleCreate(SfAddress model, SfAddress source, uint32_t flags, uint8_t **out)
{
    uint8_t *master;

    if (model == 0) {
        return 1;
    }
    *out = (uint8_t *)EGSMemMalloc(28);
    master = (uint8_t *)FindMasterAnim((void *)(uintptr_t)model, (int32_t)(uintptr_t)*out, flags);
    *(uint8_t **)(*out + 16) = master;
    if (!(flags & 0x1000000)) {
        EGSAnimInitBox((SfAnimDetailOwner *)master, (void *)(uintptr_t)model);
    }
    *(SfAddress *)(master + 32) = model;
    (*out)[8] = 0;
    (*out)[9] = 64;
    (*out)[10] = 0;
    (*out)[11] = 0;
    *(SfAddress *)(*out + 12) = source;
    *(SfAddress *)(*out + 0) = 0;
    *(SfAddress *)(*out + 4) = 0;
    *(int16_t *)(*out + 20) = 0;
    *(SfAddress *)(*out + 24) = 0;
    return 0;
}

int32_t DoSortHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd)
{
    extern uint8_t gDLA_none[];
    extern uint8_t *gHMDDLA;
    extern int16_t GsLIGHTWSMATRIX[];
    uint8_t small = *flags & 1;
    int32_t dir[4];
    int result;

    if (*(uint32_t *)(hmd + 8) & 0xa0) {
        EGSFrameUpdateHierarchy(*(void **)(hmd + 12));
        hmd[8] &= 0x7f;
    }
    if (hmd[8] & 0x14) {
        if (hmd[8] & 4) {
            hmd[8] &= ~4;
        }
        return 0;
    }
    if (hmd[10] & 0x10) {
        int16_t *m = **(int16_t ***)(hmd + 24);
        uint8_t *dla = **(uint8_t ***)(hmd + 28);
        int x = m[2];
        int y;
        int z;
        dir[0] = x;
        y = m[5];
        dir[1] = y;
        z = m[8];
        dir[1] = -y;
        dir[2] = z;
        if (dla == (uint8_t *)gDLA_npc_gun_flash) {
            dir[0] = -x;
            dir[1] = y;
            dir[2] = -z;
        }
        gHMDDLA = dla;
        GsLIGHTWSMATRIX[0] = dir[0];
        GsLIGHTWSMATRIX[1] = dir[1];
        GsLIGHTWSMATRIX[2] = dir[2];
    }
    egsDisplaySetupDamage(flags, hmd);
    if (small) {
        result = EGSDisplaySortSmallHMD(flags, ot, pri, hmd);
    } else {
        result = EGSDisplaySortHMD(flags, ot, pri, hmd);
    }
    hmd[8] |= 0x40;
    gHMDDLA = gDLA_none;
    return result;
}

int32_t EGSDisplayHAStart3(void *object, void *animation, int32_t loop, int32_t callback, int32_t extra)
{
#define obj ((uint8_t *)object)
#define anim ((int32_t)(uintptr_t)animation)
    uint8_t *model = *(uint8_t **)(obj + 16);
    uint8_t *data;
    uint8_t **node;
    uint8_t *ha;

    if (*(uint32_t *)(model + 40) & 0x02000000) {
        data = *(uint8_t **)(model + 44);
    } else {
        data = (*(uint8_t ***)(model + 44))[anim];
    }
    node = *(uint8_t ***)(obj + 32);
    if (data[0] == 234) {
        data += data[1] + (data[2] << 8);
    }
    while (node != 0) {
        uint8_t *h = node[0];
        uint8_t **next = (uint8_t **)node[2];
        if (*(uint8_t **)(h + 12) == data) {
            return 0;
        }
        if (*(int32_t *)(h + 40) == callback || callback == 0 || *(int32_t *)(h + 40) == 0) {
            EGSDisplayHAStop((int32_t)(uintptr_t)obj, *(int16_t *)(h + 4));
        }
        node = next;
    }
    ha = (uint8_t *)FindFreeHAnimation();
    if (ha == 0) {
        return 0;
    }
    *(uint32_t *)ha = EGSListAdd((uint32_t *)(obj + 32), (uint32_t)(uintptr_t)ha);
    *(uint32_t *)(ha + 8) = 0x40000000;
    if (loop) {
        *(uint32_t *)(ha + 8) = 0x50000000;
    }
    *(uint8_t **)(ha + 12) = data;
    *(uint8_t **)(ha + 16) = data;
    *(int32_t *)(ha + 20) = -1;
    *(int32_t *)(ha + 24) = -1;
    *(int16_t *)(ha + 4) = anim;
    *(int16_t *)(ha + 6) = extra;
    *(int32_t *)(ha + 48) = 0;
    *(int32_t *)(ha + 32) = 0;
    *(int32_t *)(ha + 28) = 0;
    *(int32_t *)(ha + 36) = 0;
    *(int32_t *)(ha + 40) = callback;
    *(int32_t *)(ha + 44) = loop;
    EGSDisplayHASetCurrentFrame(obj, anim, 1);
    return (int32_t)(uintptr_t)ha;
#undef obj
#undef anim
}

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

int32_t EGSDisplayHASetCurrentFrame(uint8_t *display, int32_t id, uint32_t frame)
{
    uint8_t *ha = SF_DRAFT_PTR(uint8_t, EGSDisplayGetHA((int32_t)SF_UPSTREAM_GUEST_ADDRESS(display), id));
    uint8_t *model = SF_DRAFT_PTR(uint8_t, *SF_DRAFT_PTR(uint32_t, *(uint32_t *)(display + 16) + 32u));
    uint8_t *p;

    if (ha == 0)
        return 45;
    p = SF_DRAFT_PTR(uint8_t, *(uint32_t *)(ha + 12));
    for (;;) {
        uint32_t f;
        uint32_t mask;
        int32_t i;
        uint8_t c;

        if ((p[0] >> 4) != 15)
            return 0;
        f = p[1];
        if (f == frame) {
            *(uint32_t *)(ha + 16) = (uint32_t)SF_UPSTREAM_GUEST_ADDRESS(p);
            *(uint32_t *)(ha + 20) = f;
            return 0;
        }
        p += 2;
        if (f == 252)
            return 46;
        {
            const volatile uint8_t *bytes = p;
            uint32_t high = bytes[0];
            uint32_t low = bytes[1];
            mask = low | (high << 8);
        }
        p += 2;
        for (i = 0; i < *(int32_t *)(model + 4); i++) {
            c = p[0];
            if (mask & 1) {
                if (!(c & 0x80))
                    p += 2;
                else if (c & 0x40)
                    p += 4;
                else if (!(c & 0x20))
                    p += 3;
                else
                    p += 6;
                if (f == 1 || i == 0)
                    p += 3;
            }
            mask >>= 1;
        }
    }
}
