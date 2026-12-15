/* SF1 unit: egs_display_b part 4 of 5 */
void EGSDisplayInfraredOff(SfInfraredPacket *packet)
{
    packet->flags &= ~0x10;
    EGSDisplayPacketAreaFree();
}


/* SF1 unit: egs_display_b2 part 4 of 5 */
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


/* SF1 unit: egs_anim_b part 2 of 5 */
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


/* SF1 unit: egs_display_b part 2 of 5 */
void InitImages(void)
{
    int32_t i;

    for (i = 0; i < 5; i++)
        gImages[i].active_04 = 0;
    gImagePtr = 0;
}


/* SF1 unit: egs_misc_b part 25 of 28 */
int32_t sub_800D0028(uint8_t *object)
{
    int32_t value = *(int16_t *)(object + 22);
    if ((SfFlags_8012D69E[0] & 0x40) == 0)
        return value;
    return (int16_t)(value - 20);
}


/* SF1 unit: claude_main_r18_forced part 2 of 14 */
/* 0x800D0058: SortHMDs (prototype egshmd.c; SF1 game_batch9.c and SF3 SortHMDs).
 * FORCED: scratch_call_asm, load_delay_asm and four shaping_local constructs noted below.
 * Retail restores sp at 0x800D0B7C; the other two DoSortHMD arms jump to the nop at 0x800D0B80.
 * The point-source slot at +8 holds the object pointer used for the self comparison. */
#ifdef SF_PS1_MATCHING
void sub_800D0058(SfHmdCamera *camera, SfHmdList *list, int otIndex)
{
    extern uint32_t sfH_gTerrainFog __asm__("gTerrainFog");
    extern int32_t gFogFlag;
    extern SfHmdSniffer *sfH_gSnifferAnim __asm__("gSnifferAnim");
    extern uint16_t SfStreamFlags;
    extern int32_t SfWord_8011654C;
    extern void *gHMDDLA;
    extern uint8_t gDLA_none[];
    extern int32_t gInfraredColor;
    extern int32_t SfWord_80116540;
    extern SfHmdList *SfWord_8012D724;
    extern uint8_t SfByte_80116550;
    extern int32_t sfH_gImagePtr __asm__("gImagePtr");
    extern SfHmdImage sfH_gImages[] __asm__("gImages");
    extern int32_t SfWord_80116528;
    extern int32_t SfWord_80116530;
    extern uint8_t *SfWord_8011652C;
    extern int16_t gCurrentDrawBuffer;
    extern SfHmdOT sfH_hmdOtbl[] __asm__("hmdOtbl");
    extern SfHmdOT sfH_gOtbl[] __asm__("gOtbl");
    extern uint8_t *GsOUT_PACKET_P;
    extern uint32_t *sfH_gInfraredModel __asm__("gInfraredModel");
    extern char sfH_SfEgshmdSourceFile[] __asm__("SfEgshmdSourceFile");
    extern uint8_t SfData_8010E01C[];
    extern uint8_t gPCGouraudLight[];
    extern SfHmdText SfHmdOverflowText;
    extern SfHmdText sfHmdError_ __asm__("gErrorString");
    extern SfHmdObj *SfData_8012FCA8[];
    extern int32_t sfH_gPointSourceCount __asm__("gPointSourceCount");
    extern SfHmdPointSource gPointSourceArray[];
    extern void InitImages(void);
    extern void EGSDisplaySetupGTE(void *matrix);
    extern void sfH_EGSDisplayAnimateHMD(SfHmdObj *obj) __asm__("EGSDisplayAnimateHMD");
    extern int EGSDisplayOnScreen(int range, int limit);
    extern int sfH_sub_800D0028(SfHmdObj *obj) __asm__("sub_800D0028");
    extern void sfH_GsClearOt(int offset, int point, SfHmdOT *ot) __asm__("GsClearOt");
    extern void sfH_sf_ui_assert(int a, int b, char *file, int line) __asm__("sf_ui_assert");
    extern void GsSetFlatLight(int id, void *light);
    extern void sfH_DoSortHMD(uint32_t *hmd, int key, uint32_t *ot, SfHmdObj *obj) __asm__("DoSortHMD");
    extern void GsSortOt(SfHmdOT *src, SfHmdOT *dst);
    SfHmdObj *objs[6];
    int16_t depths[8];
    SfHmdObj *self;
    int k;
    int n;
    int sniper;
    int fogStart;
    int start;
    int far;
    int range;
    int fogOn;
    uint8_t *scrim;
    uint8_t infrared;
    uint8_t targetLight;
    SfHmdInfo *tgt;
    SfHmdImage *image;
    uint32_t *hmd;
    int16_t sortOffset;
    uint8_t isTgt;
    uint8_t isSelf;
    uint32_t fog;
    int index;
    int falloff;

    fog = sfH_gTerrainFog;
    fogStart = fog & 0xFFFF;
    self = gPointSourceArray[0].active;
    n = 0;
    start = fogStart;
    sniper = camera->sniper;
    k = 0;
    if (sniper)
        start = fogStart + (fogStart >> 3);
    falloff = ((int)fog >> 16) - 1; /* FORCED: shaping_local - single-use falloff temporary (inline shift count: 4096 constant scheduled first, r18r01) */
    far = start + ((4096 - start) >> falloff);
    range = far - start;
    fogOn = gFogFlag;
    scrim = 0;
    infrared = 0;
    targetLight = 0;
    image = 0;
    index = 0; /* FORCED: shaping_local - dead init of the function-scope index keeps 'index = gImagePtr' a copy (move a0,v0); without it 3376 B (r18r02) */
    tgt = sfH_gSnifferAnim->info;
    if (!sniper && (SfStreamFlags & 1))
        return;
    SfWord_8011654C = 0;
    gHMDDLA = gDLA_none;
    if (camera->flags & 0x10) {
        if (gInfraredColor != SfWord_80116540)
            infrared = 1;
        else
            targetLight = 1;
    }
    if (list && camera->sniper)
        list = SfWord_8012D724;
    if (SfByte_80116550) {
        SfByte_80116550 = 0;
        InitImages();
    }
    if (camera->flags & 0x10) {
        index = sfH_gImagePtr++;
        if (sfH_gImagePtr == 5)
            sfH_gImagePtr = 0;
        image = &sfH_gImages[index];
        image->count = 0;
    }
    for (; list; list = list->next) {
        SfHmdObj *obj = list->obj;
        uint8_t isTarget = 0;
        uint32_t flags;

        if (targetLight)
            isTarget = obj->info == tgt;
        flags = obj->info->flags;
        if ((flags & 0x400000) && obj->p24 && obj->p36 && (!(obj->flags8 & 8) || isTarget) && (!(flags & 0x2000000) || isTarget)) {
            int16_t d;
            int dist = 4500;

            if (obj->flags10 & 0x40)
                dist = 20000;
            EGSDisplaySetupGTE(obj->matrix);
            if (!isTarget)
                sfH_EGSDisplayAnimateHMD(obj);
            d = EGSDisplayOnScreen(dist, 240);
            if (d >= 1001 && !sniper)
                d = EGSDisplayOnScreen(dist, 205);
            if (obj == self) {
                SfWord_80116528 = d;
                if (sniper || (camera->flags & 0x10) || (SfStreamFlags & 1))
                    goto clear;
            }
            if (d) {
                if (n >= 6)
                    n = 5;
                objs[n++] = obj;
                depths[k++] = isTarget ? 200 : d;
            } else
                obj->pos->fade = 100;
        }
    clear:
        obj->flags8 &= 0xBF;
        obj->flags9 &= 0xDF;
    }
    /* FORCED: shaping_local - fogStart reused as the index of both later loops (own index variable: prologue spills differ, 3376 B, r18r03) */
    for (fogStart = 0; fogStart < n; fogStart++) {
        SfHmdObj *obj = objs[fogStart];
        SfHmdInfo *info = obj->info;
        SfHmdPos *pos = obj->pos;
        int ot;
        int16_t d;
        uint16_t flags;
        int16_t r, g, b;

        ot = fogStart * 4 + (sniper ? 2 : 0) + gCurrentDrawBuffer;
        isTgt = 0;
        hmd = info->hmd;
        d = depths[fogStart];
        if (targetLight)
            isTgt = info == tgt;
        flags = camera->flags;
        isSelf = obj == self;
        /* FORCED: shaping_local - authored SfColorMax helper (include/sf/main_a_inline.h) for the three colour clamps; the plain if or ?: forms give the 328-byte frame (r18s04, r18r04) */
        r = SfColorMax(pos->r);
        g = SfColorMax(pos->g);
        b = SfColorMax(pos->b);
        sortOffset = sfH_sub_800D0028(obj);
        pos->fade = 0;
        SfWord_80116530 = 1536;
        if (infrared)
            gte_ldbkdir(0, 3000, 0);
        else {
            if (fogOn && far < d && !sniper && !(obj->flags10 & 0x10)) {
                pos->fade = 100;
                continue;
            }
            if (fogOn && start < d) {
                int t = far - d;

                pos->fade = 100 - t * 100 / range;
                SfWord_80116530 = t * 1536 / range;
                gte_ldbkdir(r * t / range, g * t / range, b * t / range);
            } else if (d >= 512 && info->hmdNear) {
                int add;
                int x = 1024 - d;

                if (x < 0)
                    x = 0;
                SfWord_80116530 = x * 3;
                add = 1536 - SfWord_80116530;
                if (add > 0) {
                    r = r + add >= 4096 ? 4095 : r + add;
                    g = g + add >= 4096 ? 4095 : g + add;
                    b = b + add >= 4096 ? 4095 : b + add;
                }
                gte_ldbkdir(r, g, b);
            } else
                gte_ldbkdir(r, g, b);
        }
        sfH_GsClearOt(0, 0, &sfH_hmdOtbl[ot]);
        if (info->hmdNear && !sniper && d >= 1024)
            hmd = info->hmdNear;
        if (flags & 0x10) {
            if (infrared || isTgt) {
                scrim = GsOUT_PACKET_P;
                SfWord_8011652C = image->base + 8000;
                if (image->count == 0) {
                    image->start = image->base;
                    GsOUT_PACKET_P = image->base;
                } else
                    GsOUT_PACKET_P = image->cur;
                image->packets[image->count] = GsOUT_PACKET_P;
                image->depth[image->count++] = d >> 2;
                if (info != tgt) {
                    hmd = sfH_gInfraredModel;
                    if (hmd == 0)
                        sfH_sf_ui_assert(1, 0, sfH_SfEgshmdSourceFile, 638);
                }
            } else
                flags = (flags & 0xFFEF) | 0x8000;
        }
        if (d < 70 && isSelf && !(obj->flags11 & 0x20)) {
            if (d < 37)
                continue;
            flags |= 0x8000;
            obj->flags9 |= 0x20;
        }
        GsSetFlatLight(1, isSelf ? gPCGouraudLight : SfData_8010E01C);
        if (isTgt) {
            gte_ldbkdir(0, 0, 3072);
            sfH_DoSortHMD(hmd, 0x100000, sfH_gOtbl[otIndex].org, obj);
        } else if (*hmd & 1)
            sfH_DoSortHMD(hmd, (flags << 16) + d, sfH_hmdOtbl[ot].org + 128, obj);
        else {
            int key = (flags << 16) + d;
            uint32_t *otp = sfH_hmdOtbl[ot].org + 128;

            /* FORCED: scratch_call_asm - the scratchpad DoSortHMD call is one asm statement (stack switch, argument moves, jal, restore) clobbering the caller-saved registers; with SF_SPAD_STACK_ENTER/LEAVE around a plain call reload uses t1-t3 instead of s3/s5/s7 and the frame is 272 (r18s02) */
            __asm__(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tmove $7, %3\n\tjal DoSortHMD\n\tlui $29, 0x1f80\n\tlw $29, 0($29)" : : "r"(hmd), "r"(key), "r"(otp), "r"(obj) : SF_SPAD_CALL_CLOBBERS);
        }
        /* FORCED: load_delay_asm - SF_LOAD_DELAY() is the retail load-delay nop AT the join label after the scratchpad-call arm (the other two arms jump to it); the nop inside the asm template moves both j targets (2 raw words, r18s09) */
        SF_LOAD_DELAY();
        if (infrared || isTgt) {
            image->cur = GsOUT_PACKET_P;
            if (GsOUT_PACKET_P - image->start > 8000)
                sfHmdError_ = SfHmdOverflowText;
            GsOUT_PACKET_P = scrim;
            if (isTgt)
                continue;
        }
        if (!sniper && !isSelf)
            SfData_8012FCA8[SfWord_8011654C++] = obj;
        {
            int z = (d >> 2) + sortOffset;

            if (z <= 0)
                z = 1;
            sfH_hmdOtbl[ot].point = z;
        }
        GsSortOt(&sfH_hmdOtbl[ot], &sfH_gOtbl[otIndex]);
    }
    for (fogStart = 0; fogStart < SfWord_8011654C; fogStart++) {
        int c = sfH_gPointSourceCount;

        if (c >= 10)
            break;
        gPointSourceArray[c].active = 0;
        sfH_gPointSourceCount = c + 1;
        gPointSourceArray[c].obj = SfData_8012FCA8[fogStart];
    }
}
#endif


/* SF1 unit: upstream_named_reuse part 28 of 30 */
void EGSDisplayRegisterInfraredModel(uint32 model)
{
    FUNCTION_MARKER(0x800D0D90u, "SCUS_942.40");
    SF_UPSTREAM_INFRARED_MODEL = model;
}


/* SF1 unit: text_display_state part 3 of 3 */
void EGSDisplayRegisterSnifferAnim(uint32_t animation_word)
{
    gSnifferAnim=animation_word;
}

/* SF1 unit: egs_ports_b part 3 of 10 */
void EGSDisplayAnimateHMD(uint8_t *view)
{
    uint8_t *display = view;
    uint8_t *node = *(uint8_t **)(display + 32);
    uint8_t *obj;

    if (*(int32_t *)(display + 24) && *(int32_t *)(display + 36)) {
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int32_t *)(obj + 40) == 0 || *(int32_t *)(obj + 40) == 0x4000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        node = *(uint8_t **)(view + 32);
        while (node) {
            obj = *(uint8_t **)node;
            node = *(uint8_t **)(node + 8);
            if (*(int32_t *)(obj + 40) == 0x8000)
                EGSDisplayHAnimate(display, obj, 1);
        }
        if (gHADoneCallback)
            ((void (*)(uint8_t *))(uintptr_t)gHADoneCallback)(display);
    }
}

void EGSDisplaySetGTEAmbient(int32_t red, int32_t green, int32_t blue)
{
    gte_ldbkdir(red, green, blue);
}


/* SF1 unit: claude_main_r1 part 27 of 29 */
/* 0x800D0E94: Fooble (prototype MAP name at the paired address). Moves angle a a quarter of the way toward angle b on the 4096 circle, taking the short way round and wrapping into -2048..2048. Match-main round 2, reconstructed from the US retail executable. */
int32_t Fooble(int32_t a, int32_t b)
{
    if ((a - b < 0 ? b - a : a - b) > 2048) {
        if (a < 0)
            b -= 4096;
        else
            a -= 4096;
    }
    a += (b - a) >> 2;
    if (a < -2048)
        a += 4096;
    if (a > 2048)
        a -= 4096;
    return a;
}


/* SF1 unit: demo_map_matches part 154 of 270 */
/* 0x800D0F08: EGSDisplayHAnimate (prototype SIPHON.MAP name (egshmd.c), at the aligned position). Hierarchical display animation step: reads the next packed keyframe record of the animation script (handling the 0xFC loop marker and the start callback), decodes per-bone rotation deltas in 2/3/4/6-byte forms and optional translation bytes, rebuilds each changed frame's local matrix with EGSRotMatYXZ, or in blend mode eases the rotations toward the target pose with Fooble; at script end it either loops (with loop callback) or stops the animation. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EGSDisplayHAnimate(uint8_t *hmd, uint8_t *objArg, int32_t a2)
{
    typedef struct SfHaMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfHaMat;
    typedef struct SfHaRot { int16_t vx, vy, vz, pad; } SfHaRot;
    typedef struct SfHaNode { SfHaMat local; uint8_t pad20[12]; uint8_t dirty; } SfHaNode;
    typedef struct SfHaFrame { uint8_t pad00[32]; SfHaNode *node; } SfHaFrame;
    typedef struct SfHaSkel { uint8_t pad00[4]; int32_t boneCount; } SfHaSkel;
    typedef struct SfHaDamage { uint8_t pad00[32]; SfHaSkel *skeleton; } SfHaDamage;
    typedef struct SfHaHmd {
        uint8_t pad00[16];
        SfHaDamage *damage;
        uint8_t pad14[4];
        SfHaFrame **frames;
        uint8_t pad1c[8];
        SfHaRot *rotations;
    } SfHaHmd;
    typedef void (*SfHaCallback)(void *, int32_t, int32_t);
    typedef struct SfHaObj {
        uint8_t pad00[4];
        int16_t id;
        uint8_t pad06[2];
        union { uint32_t all; uint8_t steps; } flags;
        uint8_t *start;
        uint8_t *cur;
        int32_t code;
        uint8_t pad18[4];
        SfHaCallback callback;
        uint32_t callbackFlags;
        int32_t callbackArg;
        int32_t type;
        int32_t loops;
        uint8_t pad30[4];
        SfHaRot targets[1];
    } SfHaObj;
    extern int16_t sfHaFooble(int32_t, int32_t) __asm__("Fooble");
    extern void sfHaRotMat(SfHaRot *, SfHaMat *) __asm__("EGSRotMatYXZ");
    extern void sfHaStop(void *, int32_t) __asm__("EGSDisplayHAStop");
    uint8_t apply = a2;
#define SF_HA_OBJ ((SfHaObj *)objArg)
    SfHaMat mat;
    SfHaHmd *h;
    SfHaSkel *skel;
    uint8_t blend;
    int32_t code;
    uint16_t mask;
    uint16_t weight;
    SfHaFrame **frames;
    uint8_t *data;
    uint8_t *start;
    SfHaRot *rot;
    SfHaFrame *frame;
    SfHaNode *node;
    SfHaNode *cur;
    int32_t b;
    int32_t n;
    int32_t i;

    weight = 0x7FFF;
    data = SF_HA_OBJ->cur;
    blend = (SF_HA_OBJ->flags.all >> 29) & 1;
    h = (SfHaHmd *)hmd;
    frames = h->frames;
    skel = h->damage->skeleton;
    if ((data[0] & 0xF0) != 0xF0) {
        return;
    }
    code = data[1];
    SF_HA_OBJ->code = code;
    if (!blend) {
        if (code == 0xFC && (SF_HA_OBJ->flags.all & 0x10000000)) {
            data = SF_HA_OBJ->cur = SF_HA_OBJ->start;
            code = data[1];
            SF_HA_OBJ->code = code;
        }
        if ((SF_HA_OBJ->callbackFlags & 0x04000000) && (SF_HA_OBJ->callbackFlags & 0xFF) == code && SF_HA_OBJ->callback != 0) {
            start = SF_HA_OBJ->start;
            SF_HA_OBJ->callback(hmd, code | 0x04000000, SF_HA_OBJ->callbackArg);
            if (SF_HA_OBJ->start != start) {
                return;
            }
        }
    } else {
        n = SF_HA_OBJ->flags.steps;
        if (code == 0xFC) {
            data = SF_HA_OBJ->cur = SF_HA_OBJ->start;
            code = data[1];
        }
        if (SF_HA_OBJ->type == 0x8000) {
            weight = 0x2B2D;
        } else if (SF_HA_OBJ->type == 0x4000) {
            weight = 0x54D2;
        }
        if (--n == 0) {
            SF_HA_OBJ->flags.all &= 0xDFFFFF00;
        } else {
            SF_HA_OBJ->flags.all = (SF_HA_OBJ->flags.all & ~0xFF) | n;
        }
    }
    data += 2;
    mask = (data[0] << 8) | data[1];
    data += 2;
    for (i = 0; i < skel->boneCount; i++, mask >>= 1) {
        b = data[0];
        rot = &h->rotations[i];
        frame = frames[i];
        if (blend) {
            node = frame->node;
            if (weight & 1) {
                rot->vx = sfHaFooble(rot->vx, SF_HA_OBJ->targets[i].vx);
                rot->vy = sfHaFooble(rot->vy, SF_HA_OBJ->targets[i].vy);
                rot->vz = sfHaFooble(rot->vz, SF_HA_OBJ->targets[i].vz);
                sfHaRotMat(rot, &mat);
                mat.t[0] = node->local.t[0];
                mat.t[1] = node->local.t[1];
                mat.t[2] = node->local.t[2];
                frame->node->local = mat;
                frame->node->dirty = 1;
            }
            weight >>= 1;
        }
        if (mask & 1) {
            if (blend) {
                if (!(b & 0x80)) {
                    data += 2;
                } else if (b & 0x40) {
                    data += 4;
                } else if (!(b & 0x20)) {
                    data += 3;
                } else {
                    data += 6;
                }
                if (code == 1 || i == 0) {
                    data += 3;
                }
            } else {
                if (!(b & 0x80)) {
                    uint8_t b1 = data[1];
                    data += 2;
                    rot->vx += (int32_t)(b << 25) >> 27;
                    rot->vy += (int32_t)((b << 30) | ((b1 & 0xE0) << 22)) >> 27;
                    rot->vz += (int32_t)(b1 << 27) >> 27;
                } else if (b & 0x40) {
                    uint8_t b1 = data[1];
                    uint8_t b2 = data[2];
                    int32_t b3 = data[3];
                    data += 4;
                    rot->vx += (int32_t)((b << 26) | ((b1 & 0xF0) << 18)) >> 22;
                    rot->vy += (int32_t)((b1 << 28) | ((b2 & 0xFC) << 20)) >> 22;
                    rot->vz += ((int32_t)(b2 << 30) >> 22) | b3;
                } else if (!(b & 0x20)) {
                    uint8_t b1 = data[1];
                    uint8_t b2 = data[2];
                    data += 3;
                    rot->vx += (int32_t)((b << 27) | ((b1 & 0xC0) << 19)) >> 25;
                    rot->vy += (int32_t)((b1 << 26) | ((b2 & 0x80) << 18)) >> 25;
                    rot->vz += (int32_t)(b2 << 25) >> 25;
                } else {
                    if (b & 0x10) {
                        b |= 0xE0;
                    } else {
                        b &= 0x1F;
                    }
                    { int32_t t = ((uint8_t)b << 8) + data[1]; rot->vx = t; }
                    { int32_t t = (data[2] << 8) + data[3]; rot->vy = t; }
                    { int32_t t = (data[4] << 8) + data[5]; rot->vz = t; }
                    data += 6;
                }
                if (code == 1) {
                    mat.t[0] = (int8_t)data[0];
                    mat.t[1] = -(data[1] << 24) >> 24;
                    mat.t[2] = (int8_t)data[2];
                    data += 3;
                } else {
                    cur = frame->node;
                    if (i == 0) {
                        data += 3;
                    }
                    mat.t[0] = cur->local.t[0];
                    mat.t[1] = cur->local.t[1];
                    mat.t[2] = cur->local.t[2];
                }
                if (apply) {
                    sfHaRotMat(rot, &mat);
                    frame->node->local = mat;
                    frame->node->dirty = 1;
                }
            }
        }
    }
    SF_HA_OBJ->cur = data;
    if (!blend && data[1] == 0xFC) {
        if ((SF_HA_OBJ->flags.all & 0x10000000) && --SF_HA_OBJ->loops != 0) {
            if ((SF_HA_OBJ->callbackFlags & 0x10000000) && SF_HA_OBJ->callback != 0) {
                SF_HA_OBJ->callback(hmd, 0x10000000, SF_HA_OBJ->callbackArg);
            }
        } else {
            sfHaStop(hmd, SF_HA_OBJ->id);
        }
    }
#undef SF_HA_OBJ
}
#endif


/* SF1 unit: counterpart_matches part 127 of 127 */
/* 0x800D3050: SortDamage (prototype MAP name). Walks the 60 damage polys and sorts each active one into the current ordering table through EGSDisplaySortDamage, passing bit 4 of the current level's flags. Uses the existing SfData_8013D560 (GsOT header view of gOtbl) and SfFlags_8012D69E (244-byte level rows) bindings. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SortDamage(int32_t buffer)
{
    typedef struct { uint16_t flags; uint8_t rest[242]; } SfSdLevel;
    typedef struct { uint32_t length; uint32_t org; uint8_t rest[12]; } SfSdOt;
    extern void EGSDisplaySortDamage(SfDamagePoly *poly, int32_t flag, uint32_t ot, uint8_t *verts);
    extern uint16_t SfHalf_8011644E;
#ifdef SF_PS1_MATCHING
    extern SfSdLevel sfSdLevels[] __asm__("SfFlags_8012D69E");
    extern SfSdOt sfSdOtbl[] __asm__("SfData_8013D560");
#define SF_SD_LEVELS sfSdLevels
#define SF_SD_OTBL sfSdOtbl
#else
#define SF_SD_LEVELS ((SfSdLevel *)(void *)SfFlags_8012D69E)
#define SF_SD_OTBL ((SfSdOt *)(void *)gOtbl)
#endif
    int32_t i;

    for (i = 0; i < 60; i++)
    {
        SfDamagePoly *poly = &gDamagePolys[i];
        if (poly->active_20 != 0)
            EGSDisplaySortDamage(poly, SF_SD_LEVELS[SfHalf_8011644E].flags & 0x10,
                                 SF_SD_OTBL[buffer].org, poly->unknown_28);
    }
#undef SF_SD_LEVELS
#undef SF_SD_OTBL
}

/* SF1 unit: egs_setters_b part 4 of 12 */
void *FindFreeCallback(void)
{
    int32_t index;

    if (!gCallbacksInitialized) {
        gCallbacksInitialized = 1;
        for (index = 4; index >= 0; --index)
            gCallbackArray[index][1] = 0xCACACACAu;
    }
    for (index = 0; index < 5; ++index) {
        if (gCallbackArray[index][1] == 0xCACACACAu) {
            gCallbackArray[index][1] = 0;
            return gCallbackArray[index];
        }
    }
    return 0;
}


/* SF1 unit: egs_device_b part 1 of 3 */
#include "sf/recovered.h"

/* Retail MAIN 0x800D769C EGSDeviceRender (prototype SIPHON.MAP 0x800D0EFC).
 * Per-frame counters and the frame-rate sample: gGlobalFrameCounter is the
 * SIPHON.MAP name; the other frame globals are statics in the SF1 map and
 * carry the identically laid out SF2 SYPHON.MAP names (gSystemCounter,
 * gLastFrameCount, gFrameCounter, gFrameTickCount). gFrameTicks (the 100-entry
 * clock history) is authored. Matches with gcc-2.7.2-psx -fno-schedule-insns:
 * the volatile clock word is read after the history store, as written. */

void EGSDeviceRender(void)
{
    uint32_t elapsed;

    gFrameCounter++;
    gFrameTickCount++;
    gGlobalFrameCounter++;
    if (gFrameTickCount == 100)
        gFrameTickCount = 0;
    gFrameTicks[gFrameTickCount] = sf_clock_opaque_word0;
    elapsed = sf_clock_opaque_word0 - gSystemCounter;
    if (GetVideoMode() ? elapsed >= 50 : elapsed >= 60) {
        uint32_t now = sf_clock_opaque_word0;
        int32_t count = gFrameCounter;
        gFrameCounter = 0;
        gSystemCounter = now;
        gLastFrameCount = count;
    }
    EGSDisplayDraw();
}


