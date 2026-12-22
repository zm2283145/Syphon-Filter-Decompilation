/* SF1 unit: display_movie */
/* Prototype-named routine; original translation unit and formal types unknown. */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

uint32 EGSDisplayAddMovie(uint32 display)
{
    uint16 flags = *SF_DRAFT_PTR(uint16, display + 6u);
    if (flags & 2u)
        return 29u;
    *SF_DRAFT_PTR(uint16, display + 6u) = (uint16)(flags | 2u);
    return 0u;
}

/* SF1 unit: egs_setters_b part 9 of 12 */
/* EGSDisplayDeleteAllSprites / EGSDisplaySetFlashlightFrame / EGSMemDumpHeap (SIPHON.MAP): empty in the retail build. */
int32_t EGSDisplayDeleteAllSprites(void)
{
    return 0;
}

void EGSDisplaySetFlashlightFrame(void *frame)
{
    (void)frame;
}


/* SF1 unit: upstream_named_reuse part 1 of 30 */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

sint32 EGSDisplayDeleteMovie(sint32 a1)
{
    FUNCTION_MARKER(0x800C7A8Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(_WORD, (a1 + 6)) &= ~2u;
    return 0;
}

sint32 EGSDisplayFogOn(sint32 a1)
{
    FUNCTION_MARKER(0x800CB570u, "SCUS_942.40");
    *SF_DRAFT_PTR(_BYTE, (a1 + 240)) = 1;
    return 0;
}

void EGSDisplayPointSourceInit(sint32 a1)
{
    FUNCTION_MARKER(0x800CD608u, "SCUS_942.40");
    *SF_DRAFT_PTR(_DWORD, a1) = 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 8)) = 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 12)) = 0;
    *SF_DRAFT_PTR(_WORD, (a1 + 22)) = 0;
}

void EGSDisplayPointSourceParams(sint32 a1, sint16 a2, sint32 a3)
{
    FUNCTION_MARKER(0x800CD624u, "SCUS_942.40");
    *SF_DRAFT_PTR(_WORD, (a1 + 22)) = a2;
    *SF_DRAFT_PTR(_DWORD, (a1 + 12)) = a3;
}

void EGSDisplayFlashlightParams(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    FUNCTION_MARKER(0x800CD724u, "SCUS_942.40");
    a1_view[3] = a2;
    a1_view[4] = a3;
    a1_view[5] = a4;
}

sint32 EndFlash(sint32 a1)
{
    FUNCTION_MARKER(0x800CCBE8u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int result;

    SF_UPSTREAM_W32(SF_UPSTREAM_R32((uint32)a1 + 28u), 0u);
    result = *SF_DRAFT_PTR(_BYTE, (a1 + 10)) & 0xEF;
    *SF_DRAFT_PTR(_BYTE, (a1 + 10)) = (uint8)result;
    return result;
}

sint32 EGSDisplayBuildLineF(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    _DWORD *native_a1 = SF_DRAFT_PTR(_DWORD, a1);
    FUNCTION_MARKER(0x800C8148u, "SCUS_942.40");
    int result;

    native_a1[2] = 50331648;
    result = 0x40000000;
    native_a1[1] = 0;
    native_a1[3] = a2 | 0x40000000;
    native_a1[4] = a3;
    native_a1[5] = a4;
    return result;
}

sint32 EGSDisplayBuildPoly3F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9)
{
    FUNCTION_MARKER(0x800C7C40u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 0x4000000;
    result = 0x20000000;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x20000000;
    a1_view[4] = a3;
    a1_view[5] = a4;
    a1_view[6] = a9;
    return result;
}

sint32 EGSDisplayBuildLineG(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9)
{
    FUNCTION_MARKER(0x800C811Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;
    a1_view[2] = 0x4000000;
    result = 1342177280;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x50000000;
    a1_view[4] = a3;
    a1_view[6] = a4;
    a1_view[5] = a9;
    return result;
}


/* SF1 unit: egs_misc_b part 3 of 28 */
void EGSDisplayGetLoad(uint16_t *c, uint16_t *g, uint16_t *p, char **error)
{
    *c = gLoadC;
    *g = gLoadG;
    *p = gLoadP;
    *error = gErrorString;
}

int32_t EGSDisplayAddGLine(SfDisplayView *view, SfGLine *line)
{
    line->node = EGSListAdd(&view->glines_94, (uint32_t)(uintptr_t)line);
    return 0;
}

int32_t EGSDisplayDeleteGLine(SfDisplayView *view, SfGLine *line)
{
    if (line != 0 && line->node != 0) {
        EGSListRemove(&view->glines_94, line->node);
        line->node = 0;
    }
    return 0;
}

int32_t EGSDisplayAddSprite(SfDisplayView *view, SfDisplaySprite *sprite)
{
    if (view->sort_mode_14 <= 0)
        sprite->node_28 = EGSListAdd(&view->sprites_90, (uint32_t)(uintptr_t)sprite);
    else
        sprite->node_28 = 0;
    return 0;
}

int32_t EGSDisplayDeleteSprite(SfDisplayView *view, SfDisplaySprite *sprite)
{
    if (sprite != 0 && sprite->node_28 != 0) {
        EGSListRemove(&view->sprites_90, sprite->node_28);
        sprite->node_28 = 0;
    }
    return 0;
}

int32_t EGSDisplayAddPoly(SfDisplayView *view, uint32_t *poly)
{
    if (view->sort_mode_14 <= 0)
        *poly = EGSListAdd(&view->polys_98, (uint32_t)(uintptr_t)poly);
    else
        *poly = 0;
    return 0;
}

int32_t EGSDisplayDeletePoly(SfDisplayView *view, uint32_t *poly)
{
    if (poly != 0 && *poly != 0) {
        EGSListRemove(&view->polys_98, *poly);
        *poly = 0;
    }
    return 0;
}

int32_t EGSDisplayStopTextureAnimation(SfTextureAnimation *animation)
{
    if (animation == 0)
        return 0;
    if (animation->node == 0)
        return 0;
    EGSListRemove(gTextureAnimationList, animation->node);
    return 1;
}

void EGSDisplayFlushCamera(SfDisplayView *view)
{
    EGSListFlush(&view->list_8c);
    EGSListFlush(&view->sprites_90);
    EGSListFlush(&view->glines_94);
    EGSListFlush(&view->polys_98);
}


/* SF1 unit: egs_display_b part 5 of 5 */
int32_t EGSDisplayHAStartUnique(SfHAFrame *frame, void *anim, uint8_t loop)
{
    if (frame->ha_20 != 0)
        EGSDisplayHAStop((uint32_t)(uintptr_t)frame, (*frame->ha_20)->id_04);
    return EGSDisplayHAStart3(frame, anim, loop, 0, 30);
}

void EGSDisplayBuildPoly4GTrans(uint32_t *packet, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, uint32_t c2, uint32_t xy2, uint32_t c3, uint32_t xy3, uint32_t mode)
{
    packet[1] = 0;
    packet[2] = 0x08000000;
    packet[3] = c0 | 0x38000000;
    packet[4] = xy0;
    packet[6] = c1;
    packet[8] = xy1;
    packet[10] = c2;
    packet[5] = xy2;
    packet[7] = c3;
    packet[9] = xy3;
    if (mode < 4) {
        packet[11] = mode;
        ((uint8_t *)packet)[15] |= 2;
    } else {
        packet[11] = 4;
    }
}

void EGSDisplayBuildPoly4FTrans(uint32_t *packet, uint32_t color, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t mode)
{
    packet[1] = 0;
    packet[2] = 0x05000000;
    packet[3] = color | 0x28000000;
    packet[4] = a2;
    packet[5] = a3;
    packet[6] = a4;
    packet[7] = a5;
    if (mode < 4) {
        packet[8] = mode;
        ((uint8_t *)packet)[15] |= 2;
    } else {
        packet[8] = 4;
    }
}

void EGSDisplayBuildPoly3FT(uint32_t *packet, uint32_t color, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    packet[1] = 0;
    packet[2] = 0x07000000;
    packet[3] = color | 0x24000000;
    packet[4] = a2;
    packet[5] = a3;
    packet[6] = a4;
    packet[7] = a5;
    packet[8] = a6;
    packet[9] = a7;
}

SfHAnimation *FindFreeHAnimation(void)
{
    int32_t i;

    for (i = 0; i < 14; i++)
        if (gHAnimationArray[i].active == 0)
            return &gHAnimationArray[i];
    return 0;
}

void EGSDisplayResetOTs(void)
{
    int32_t i;

    for (i = 0; i < gCameraID * 2; i++)
        gOtbl[i].first = 0;
}

int32_t HMDInitOT(void)
{
    int32_t i;

    for (i = 0; i < 24; i++) {
        hmdOtbl[i].length = 8;
        hmdOtbl[i].org = EGSMemMalloc(1024);
        GsClearOt(0, 0, &hmdOtbl[i]);
    }
    return 24 * 1024;
}

void EGSDisplaySetupTransformWorldToScreen(SfWorldCamera2 *camera)
{
    camera->zero_18 = 0;
    camera->matrix_1c = *camera->frame_00;
    GsSetProjection(camera->unknown_04);
    GsSetView2(camera->view_68);
    EGSDisplaySetupGTE(&gEGSIdentityMatrix);
}

int32_t EGSDisplayFindSectorWithLight(SfLightAnim *anim, int32_t light)
{
    int32_t sector = anim->model_10->sector_20;
    uint16_t *lights;
    int32_t i;

    if ((sector >> 24) != -128)
        return 25;
    lights = EGSDisplayGetSectorLightArray(sector);
    if (lights != 0) {
        for (i = 0; i < 32; i += 2) {
            if ((lights[i] & 0x7FFF) == light)
                return 0;
            if ((int16_t)lights[i] == -1)
                return 9;
        }
    }
    return 9;
}

/* EGSDisplayInfraredOn (SIPHON.MAP; SF1 form of the SF2 match): carve five 8000-byte image buffers out of the
 * packet area (asserting the allocation and the mode), flag the camera packet (+6 bit 0x10), select the mode's
 * colour from gInfraredModes and reset the image pointer. */
void EGSDisplayInfraredOn(SfInfraredPacket *packet, int32_t mode)
{
    uint8_t *mem = EGSDisplayPacketAreaMalloc(40000);
    int32_t i;

    if (mem == 0)
        EGSDebugAssert(1, 0, SfEgshmdSourceFile, 262);
    if (mode >= 2)
        EGSDebugAssert(1, 0, SfEgshmdSourceFile, 263);
    packet->flags |= 0x10;
    gInfraredColor = gInfraredModes[mode];
    for (i = 0; i < 5; i++) {
        sfImagesView[i].data_0c = (uint32_t)(uintptr_t)mem;
        mem += 8000;
        sfImagesView[i].active_04 = 0;
        sfImagesView[i].unknown_40 = 0;
    }
    gImagePtr = 0;
}

int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation)
{
    uint32_t flags;
    uint32_t active;

    if (*(uint32_t *)(display + 20) == 0u) {
        if (animation == 0)
            return 1;
        flags = *(uint32_t *)((uintptr_t)*(uint32_t *)(animation + 16) + 40u);
        if (*(uint32_t *)animation != 0u) {
            if (flags & 0x400000u) {
                goto find_active;
                do {
                    EGSDisplayHAStop((int32_t)(uintptr_t)animation, *(int16_t *)((uintptr_t)active + 4));
                find_active:
                    active = (uint32_t)EGSDisplayGetHA((int32_t)(uintptr_t)animation, -1);
                } while (active != 0u);
            }
            EGSListRemove((uint32_t *)(display + 140), *(uint32_t *)animation);
            *(uint32_t *)animation = 0u;
        }
    }
    return 0;
}

/* SF1 unit: upstream_named_reuse part 3 of 30 */
sint32 EGSDisplaySetFogColor(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800CB580u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _BYTE *a1_view = SF_DRAFT_PTR(_BYTE, a1);
    char *a2_view = SF_DRAFT_PTR(char, a2);
    char v2;
    char v3;
    char v4;
    v2 = *a2_view;
    a1_view[16] = *a2_view;
    a1_view[236] = v2;
    v3 = a2_view[1];
    a1_view[17] = v3;
    a1_view[237] = v3;
    v4 = a2_view[2];
    a1_view[18] = v4;
    a1_view[238] = v4;
    return 0;
}

sint32 EGSDisplayFlashlightInit(uint32 a1)
{
    FUNCTION_MARKER(0x800CD6D8u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[3] = 80;
    a1_view[4] = 14;
    result = 6;
    *a1_view = 0;
    a1_view[2] = 0;
    a1_view[1] = 0;
    a1_view[5] = 6;
    a1_view[6] = 0;
    a1_view[7] = 0xFFFFFF;
    return result;
}

sint32 EGSDisplayBuildPoly3G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11)
{
    FUNCTION_MARKER(0x800C7CB0u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 100663296;
    result = 805306368;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x30000000;
    a1_view[4] = a3;
    a1_view[6] = a4;
    a1_view[8] = a9;
    a1_view[5] = a10;
    a1_view[7] = a11;
    return result;
}

sint32 EGSDisplayBuildPoly4F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10)
{
    FUNCTION_MARKER(0x800C7CECu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 83886080;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x28000000;
    a1_view[4] = a3;
    a1_view[5] = a4;
    result = 4;
    a1_view[8] = 4;
    a1_view[6] = a9;
    a1_view[7] = a10;
    return result;
}


/* SF1 unit: claude_main_r4 part 5 of 19 */
/* 0x800C7D8C: EGSDisplayBuildPoly4FT (prototype MAP name; UnfilteredSyphon egsdisp.c). Builds a textured POLY_FT4 packet (length 9, code 0x2C) from four packed xy words, a colour and a texture: tpage through GetTPage, u/v from the texture position within its page (scaled by the colour mode), the CLUT word and the far texture corner. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSDisplayBuildPoly4FT(uint8_t *prim, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t color, uint8_t *texture, int32_t abr)
{
    typedef struct SfFt4 {
        uint32_t pad00;
        uint32_t tag;
        uint32_t len;
        uint32_t code;
        uint32_t xy0;
        uint8_t u0;
        uint8_t v0;
        uint16_t clut;
        uint32_t xy1;
        uint8_t u1;
        uint8_t v1;
        uint16_t tpage;
        uint32_t xy2;
        uint8_t u2;
        uint8_t v2;
        uint16_t pad26;
        uint32_t xy3;
        uint8_t u3;
        uint8_t v3;
        uint16_t pad2E;
    } SfFt4;
    typedef struct SfFtTex {
        uint8_t pad00[12];
        uint32_t pmode;
        int16_t px;
        int16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        uint16_t cy;
    } SfFtTex;
    SfFt4 *p = (SfFt4 *)prim;
    SfFtTex *tex = (SfFtTex *)texture;
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t py;
    int32_t w;
    int32_t h;
    int32_t uEnd;
    int32_t vEnd;
    int32_t u;
    int32_t v;

    p->tag = 0;
    p->len = 0x09000000;
    p->xy0 = xy0;
    p->xy1 = xy1;
    p->xy2 = xy2;
    p->code = color | 0x2C000000;
    p->xy3 = xy3;
    mode = tex->pmode & 3;
    shift = 0;
    if (mode == 0) {
        shift = 2;
    } else if (mode == 1) {
        shift = 1;
    }
    tpage = (uint16_t)GetTPage(mode, abr, tex->px, tex->py);
    if (tpage < 16) {
        u = (tex->px - (tpage << 6)) << shift;
    } else {
        u = (tex->px - ((tpage - 16) << 6)) << shift;
    }
    py = tex->py;
    if (py < 0x100) {
        v = py;
    } else {
        v = py - 0x100;
    }
    w = (tex->pw << shift) - 1;
    h = tex->ph - 1;
    p->u0 = u;
    p->v0 = v;
    p->clut = (tex->cy << 6) | ((tex->cx >> 4) & 0x3F);
    p->v1 = v;
    p->tpage = tpage;
    p->u2 = u;
    uEnd = u + w;
    vEnd = v + h;
    p->u1 = uEnd;
    p->v2 = vEnd;
    p->u3 = uEnd;
    p->v3 = vEnd;
}
#endif


/* SF1 unit: upstream_named_reuse part 7 of 30 */
sint32 EGSDisplayBuildPoly4G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12, sint32 a13)
{
    FUNCTION_MARKER(0x800C7EE0u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 0x8000000;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x38000000;
    a1_view[4] = a3;
    a1_view[6] = a4;
    result = 4;
    a1_view[11] = 4;
    a1_view[8] = a9;
    a1_view[10] = a10;
    a1_view[5] = a11;
    a1_view[7] = a12;
    a1_view[9] = a13;
    return result;
}



/* SF1 unit: counterpart_matches part 15 of 128 */
/* 0x800C7FB0: POLY_GT4 packet after a two-word link header; UVs from a texture record. */
void EGSDisplayBuildPoly4GT(uint32_t *packet, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t c0, uint32_t c1, uint32_t c2, uint32_t c3, uint8_t *tex, int32_t abr)
{
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t u;
    int32_t v;
    int32_t w;
    int32_t h;
    uint8_t *p = (uint8_t *)packet;

    packet[1] = 0;
    packet[2] = 0x0C000000;
    packet[3] = c0 | 0x3C000000;
    packet[4] = xy0;
    packet[6] = c1;
    packet[7] = xy1;
    packet[9] = c2;
    packet[10] = xy2;
    packet[12] = c3;
    packet[13] = xy3;
    mode = *(uint32_t *)(tex + 12) & 3;
    shift = 0;
    if (mode == 0) {
        shift = 2;
    } else if (mode == 1) {
        shift = 1;
    }
    tpage = GetTPage(mode, abr, *(int16_t *)(tex + 16), *(int16_t *)(tex + 18)) & 0xFFFF;
    if (tpage < 16) {
        u = (*(int16_t *)(tex + 16) - tpage * 64) << shift;
    } else {
        u = (*(int16_t *)(tex + 16) - (tpage - 16) * 64) << shift;
    }
    if (*(int16_t *)(tex + 18) < 256) {
        v = *(int16_t *)(tex + 18);
    } else {
        v = *(int16_t *)(tex + 18) - 256;
    }
    w = (*(uint16_t *)(tex + 20) << shift) - 1;
    h = *(uint16_t *)(tex + 22) - 1;
    p[20] = u;
    p[21] = v;
    *(uint16_t *)(p + 22) = (*(uint16_t *)(tex + 30) << 6) | ((*(uint16_t *)(tex + 28) >> 4) & 0x3F);
    p[32] = u + w;
    p[33] = v;
    *(uint16_t *)(p + 34) = tpage;
    p[44] = u;
    p[45] = v + h;
    p[56] = u + w;
    p[57] = v + h;
}

/* 0x800CD824 */
void iEGSDisplayFromLetterbox(void (*callback)(void))
{
    typedef struct SfLetterboxCamera {
        uint8_t unknown_00[12];
        int16_t *rect;
        uint8_t unknown_10[228];
    } SfLetterboxCamera;
    extern SfLetterboxCamera SfData_8012D698[];
    uint8_t pending;
    int32_t i;
    int16_t *rect;

    pending = 0;
    for (i = 0; i < 3; i++) {
        rect = SfData_8012D698[i].rect;
        if (callback == 0) {
            while (rect[3] < SF_VIEW_HEIGHT) {
                rect[3] += 4;
                rect[1] -= 2;
            }
        } else if (rect[3] < SF_VIEW_HEIGHT) {
            pending = 1;
            rect[3] += 4;
            rect[1] -= 2;
        }
    }
    if (callback != 0) {
        if (pending) {
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayFromLetterbox, 2, (uint32_t)(uintptr_t)callback);
        } else {
            callback();
        }
    }
}


/* SF1 unit: egs_display_b part 1 of 5 */
#include "sf/recovered.h"

/* Retail MAIN display routines (main-b). Names from prototype SIPHON.MAP. */

void EGSDisplayBuildTile1(uint32_t *packet, uint32_t color, uint32_t xy)
{
    packet[1] = 0;
    packet[2] = 0x02000000;
    packet[3] = color | 0x68000000;
    packet[4] = xy;
}

void EGSDisplayNoSort(void)
{
    DrawSync(0);
}

int32_t EGSDisplayHAStart2(void *a, void *b, int32_t c, int32_t d)
{
    return EGSDisplayHAStart3(a, b, c, d, 30);
}

int32_t EGSDisplayHAStart(void *a, void *b, int32_t c)
{
    return EGSDisplayHAStart3(a, b, c, 0, 30);
}

void EGSHAnimationInit(void)
{
    int32_t i;

    for (i = 0; i < 14; i++)
        gHAnimationArray[i].active = 0;
}

void InitDamagePolys(void)
{
    int32_t i;

    for (i = 0; i < 60; i++)
        gDamagePolys[i].active_20 = 0;
    gDamagePolyPtr = 0;
}


/* SF1 unit: demo_map_matches part 74 of 270 */
/* 0x800C818C: EGSDisplayAddAnim (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Adds an animation to a display camera's anim list unless its model is hidden or it is already attached, records the camera id in the animation and returns 1 when added. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t EGSDisplayAddAnim(uint32_t display, uint32_t animation)
{
    typedef struct SfAaModel { uint8_t pad_00[40]; uint32_t flags; } SfAaModel;
    typedef struct SfAaAnim { uint32_t node; uint8_t pad_04[4]; uint8_t flags; uint8_t pad_09[7]; SfAaModel *model; } SfAaAnim;
    typedef struct SfAaCamera { uint8_t pad_00[20]; int32_t id; uint8_t pad_18[116]; uint32_t anims; } SfAaCamera;
    SfAaCamera *camera = (SfAaCamera *)display;
    SfAaAnim *anim = (SfAaAnim *)animation;

    if (camera->id != 0)
        return 0;
    if (anim == 0)
        return 1;
    if (anim->node != 0)
        return 0;
    if ((anim->model->flags & 0x2400000) == 0x400000)
        anim->flags |= 0x10;
    anim->node = EGSListAdd(&camera->anims, (uint32_t)anim);
    return 0;
}
#endif


/* SF1 unit: egs_display_b2 part 1 of 5 */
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


/* SF1 unit: egs_setters_b part 6 of 12 */
void EGSDisplayRegisterSectorFaceCollisionArray(void *array)
{
    gSectorsCollidedArray = array;
}


/* SF1 unit: egs_display_b2 part 3 of 5 */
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
        EGSDebugAssert(1, 0, SfEgsdispSourceFile, SF_EGSDISP_PACKET_AREA_SIZE_LINE);
    if (gPacketAreaMallocSize != 0)
        EGSDebugAssert(1, 0, SfEgsdispSourceFile, SF_EGSDISP_PACKET_AREA_FULL_LINE);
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
        EGSDebugAssert(1, 0, SfEgsdispSourceFile, SF_EGSDISP_HMD_CACHE_MISSING_LINE);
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
    EGSDebugAssert(1, 0, SfEgsdispSourceFile, SF_EGSDISP_HMD_CACHE_NO_ENTRY_LINE);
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


/* SF1 unit: egs_ports_b2 part 4 of 10 */
/* a_prim (from SF2 primitive_links.c) */
void a_prim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask SF_REG("$6") = 0x00ffffffu;
    register uint32_t high_mask SF_REG("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head SF_REG("$5");
    register uint32_t second SF_REG("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
    SF_ASM_VOLATILE("" ::: "memory");
}

/* EGSDisplayRegisterFootprint (from SF2 sf2_egsdisplay_register_footprint.c) */
void EGSDisplayRegisterFootprint(uint8_t *footprint, int texture, int sector)
{
    typedef struct SfFootVector { int x, y, z; } SfFootVector;
    extern void EGSDisplayRegisterDamage(SfFootVector *position, int sector, SfFootVector *normal, int texture, int type);
    SfFootVector normal;
    SfFootVector position;
    position.x = *(int *)(footprint + 20);
    position.y = *(int *)(footprint + 24);
    position.z = *(int *)(footprint + 28);
    position.y = -position.y;
    normal.x = *(short *)(footprint + 4);
    normal.y = *(short *)(footprint + 10);
    normal.z = *(short *)(footprint + 16);
    normal.y = -normal.y;
    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    EGSDisplayRegisterDamage(&position, sector, &normal, texture, 666);
}


/* SF1 unit: claude_main_r9_forced part 2 of 3 */
/* 0x800C84F4: iEGSDisplaySort (counterpart of the prototype SIPHON.MAP iEGSDisplaySort, egsdisp.c; inventory name kept). Sorts one camera: clears the sort counters, sets gPacketAreaEnd from the draw buffer packet area, skips the sprite and polygon lists before the second display frame or for camera 0 while the stream flag is set (retail), sorts the sprites (fast sprites for camera 1, otherwise a texture-page packet plus GsSortSprite), runs the point-source setup, HMD, EMD and Gs sorters (the Gs sorter on the scratchpad stack), sorts the line list, then copies the polygon packets into the packet area with the malformed-primitive check, clamping the OT depth and adding a texture-page packet for semi-transparent primitives (retail: whenever the primitive is flagged 0x02000000 in its code word). No video-mode border box in this revision. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t iEGSDisplaySort(void *cameraArg, uint8_t sortHMDs)
{
    typedef struct SfDsNode { void *data; uint8_t pad04[4]; struct SfDsNode *next; } SfDsNode;
    typedef struct SfDsCamera {
        uint8_t pad00[6];
        uint16_t flags;
        uint8_t pad08;
        uint8_t index;
        uint8_t otShift;
        uint8_t pad0b[129];
        SfDsNode *anims;
        SfDsNode *sprites;
        SfDsNode *glines;
        SfDsNode *polys;
        void *refAnim;
        uint16_t polysSorted;
        uint16_t unkA2;
    } SfDsCamera;
    typedef struct SfDsSprite { uint8_t pad00[12]; uint16_t tpage; uint8_t pad0e[22]; uint32_t pri; } SfDsSprite;
    typedef struct SfDsPrim { uint8_t pad00[4]; uint32_t tag; uint32_t len; uint32_t code; uint32_t data[8]; } SfDsPrim;
    typedef struct SfDsOt { uint32_t length; uint32_t *org; uint8_t pad08[12]; } SfDsOt;
    typedef struct SfDsStr8 { char s[8]; } SfDsStr8;
    extern int16_t gCurrentDrawBuffer;
    extern int16_t gSortBuffer;
    extern int32_t gSubsectorsSorted;
    extern int32_t gSubsectorPolysSorted;
    extern uint8_t *gOutPacket_[] __asm__("gOutPacket");
    extern int32_t gPacketAreaSize_ __asm__("gPacketAreaSize");
    extern uint8_t *gPacketAreaEnd_ __asm__("gPacketAreaEnd");
    extern int32_t gPacketAreaFull_ __asm__("gPacketAreaFull");
    extern int32_t SfWord_80116448;
    extern uint16_t SfStreamFlags_ __asm__("SfStreamFlags");
    extern uint8_t *GsOUT_PACKET_P_ __asm__("GsOUT_PACKET_P");
    extern SfDsOt gOtbl_[] __asm__("gOtbl");
    extern SfDsStr8 D_801164E4_ __asm__("D_801164E4");
    extern SfDsStr8 gErrorString_ __asm__("gErrorString");
    extern void GsSortFastSprite_(SfDsSprite *sp, SfDsOt *ot, uint16_t pri) __asm__("GsSortFastSprite");
    extern void GsSortSprite_(SfDsSprite *sp, SfDsOt *ot, uint16_t pri) __asm__("GsSortSprite");
    extern void GsSortGLine_(void *line, SfDsOt *ot, uint16_t pri) __asm__("GsSortGLine");
    extern void a_prim_(uint32_t *ot, void *prim) __asm__("a_prim");
    extern void InitPointSources_(void *anim) __asm__("InitPointSources");
    extern void FinalizePointSources_(void) __asm__("FinalizePointSources");
    extern void SortHMDs(SfDsCamera *camera, SfDsNode *anims, int32_t buffer);
    extern void sub_800D3100(SfDsCamera *camera, SfDsNode *anims, int32_t buffer);
    extern void sub_800CDE88(SfDsCamera *camera, SfDsNode *anims, uint16_t buffer);
    extern void EGSMiscMemcpy_(void *dst, void *src, int32_t words) __asm__("EGSMiscMemcpy");
    extern uint16_t GetTPage_(int32_t tp, int32_t abr, int32_t x, int32_t y) __asm__("GetTPage");
    extern void SetDrawTPage_(void *p, int32_t dfe, int32_t dtd, int32_t tpage) __asm__("SetDrawTPage");
#define camera ((SfDsCamera *)cameraArg)
    uint8_t *end;
    SfDsNode *sprites = camera->sprites;
    SfDsNode *polys = camera->polys;
    SfDsNode *glines = camera->glines;
    SfDsNode *anims;
    uint8_t skip = 0;
    uint32_t maxDepth = 1 << camera->otShift;
    uint8_t *pkt;
    uint8_t *spkt;
    SfDsSprite *sp;
    SfDsPrim *prim;
    int32_t len;
    int32_t code;
    int32_t words;
    int32_t abr;
    uint32_t tag;
    uint16_t tpage;

    gSubsectorsSorted = 0;
    gSubsectorPolysSorted = 0;
    camera->polysSorted = 0;
    camera->unkA2 = 0;
    gPacketAreaEnd_ = gOutPacket_[gCurrentDrawBuffer] + gPacketAreaSize_;
    end = gPacketAreaEnd_;
    anims = camera->anims;
    if (SfWord_80116448 < 2 || (camera->index == 0 && (SfStreamFlags_ & 1))) {
        skip = 1;
    }
    for (; sprites != 0 && !skip; sprites = sprites->next) {
        spkt = GsOUT_PACKET_P_;
        sp = sprites->data;
        if (end < spkt + 0x40) {
            gPacketAreaFull_ = 1;
            break;
        }
        if (sp->pri >= maxDepth) {
            sp->pri = maxDepth - 1;
        }
        if (sp->tpage < 0x20) {
            if (camera->index == 1) {
                GsSortFastSprite_(sp, &gOtbl_[gSortBuffer], sp->pri);
            } else {
                spkt[3] = 1;
                ((uint32_t *)spkt)[1] = 0xE1000200;
                a_prim_(gOtbl_[gSortBuffer].org + sp->pri, spkt);
                GsOUT_PACKET_P_ = spkt + 8;
                GsSortSprite_(sp, &gOtbl_[gSortBuffer], sp->pri);
            }
        }
    }
    if (!(camera->flags & 2) && anims != 0) {
        if (camera->index == 0) {
            InitPointSources_(camera->refAnim);
        }
        if (sortHMDs) {
            SortHMDs(camera, anims, gSortBuffer);
        }
        if (camera->index == 0) {
            FinalizePointSources_();
        }
        sub_800D3100(camera, anims, gSortBuffer);
        /* FORCED: scratch_call_asm - the scratchpad call to sub_800CDE88 (SortGs counterpart) is one asm statement: stack switch, the three argument moves, the jal and the restore, with the caller-saved registers clobbered (retail keeps the buffer argument in a saved register across the switch and leaves the jal delay slot empty). Natural attempts with SF_SPAD_STACK_ENTER/LEAVE around a plain C call: direct gSortBuffer argument 29/362, a local copy of gSortBuffer 29/362, LEAVE_WAIT 30/362 (earlier body forms 27/362): the call outside the asm frees a saved register, so the function keeps maxDepth in a register and the frame shrinks by 8. Best natural 30/362. */
        __asm__(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tjal sub_800CDE88\n\tlui $29, 0x1f80\n\tlw $29, 0($29)"
                         : : "r"(camera), "r"(anims), "r"((uint16_t)gSortBuffer)
                         : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory");
    }
    camera->polysSorted += gSubsectorPolysSorted;
    for (; glines != 0; glines = glines->next) {
        void *line = glines->data;

        if (end < GsOUT_PACKET_P_ + 0x20) {
            gPacketAreaFull_ = 1;
            break;
        }
        GsSortGLine_(line, &gOtbl_[gSortBuffer], 1);
    }
    pkt = GsOUT_PACKET_P_;
    while (polys != 0 && !skip) {
        prim = polys->data;
        len = ((uint8_t *)&prim->len)[3];
        tag = prim->code;
        words = len + 1;
        code = ((int32_t)tag >> 24) & 0xFD;
        if (end < pkt + 0x28) {
            gPacketAreaFull_ = 1;
            break;
        }
        if ((len == 2 && code != 0x68) || (len == 3 && code != 0x40) || (len == 6 && code != 0x30)
            || (len == 4 && code != 0x20 && code != 0x50) || code == 0 || len <= 0 || (code & 0x80)) {
            gErrorString_ = D_801164E4_;
            polys = polys->next;
            continue;
        }
        EGSMiscMemcpy_(pkt, &prim->len, words);
        if (prim->tag >= maxDepth) {
            prim->tag = maxDepth - 1;
        }
        a_prim_(gOtbl_[gSortBuffer].org + prim->tag, pkt);
        pkt += words * 4;
        if ((tag & 0x6000000) == 0x2000000) {
            if ((code == 0x28 && (abr = prim->data[4]) != 4) || (code == 0x38 && (abr = prim->data[7]) != 4)) {
                tpage = GetTPage_(2, abr, 0, 0);
            } else {
                tpage = GetTPage_(2, 0, 0, 0);
            }
            SetDrawTPage_(pkt, 0, 1, tpage);
            a_prim_(gOtbl_[gSortBuffer].org + prim->tag, pkt);
            pkt += 8;
        }
        polys = polys->next;
    }
    GsOUT_PACKET_P_ = pkt;
    return 0;
#undef camera
}
#endif


/* SF1 unit: egs_ports_b part 2 of 10 */
void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, SfLocalScreenMatrix *m)
{
    *(int32_t *)(camera + 24) = 0;
    *(SfMatrix32Words *)(camera + 28) = **(SfMatrix32Words **)camera;
    GsSetProjection(*(uint16_t *)(camera + 4));
    GsSetView2(camera + 104);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
    EGSDisplaySetupGTE(m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
}

void EGSFaceListInit(void *list, int32_t count_arg)
{
    uint8_t *base = (uint8_t *)list;
    int16_t count = (int16_t)count_arg;
    int32_t i;

    for (i = 0; i < count; i++) {
        if (i < count - 1)
            *(uint8_t **)(base + i * 44 + 4) = base + (i + 1) * 44;
        else
            *(uint8_t **)(base + i * 44 + 4) = 0;
    }
}

void EGSAnimGunFlash(SfGunFlashOwner *owner, int32_t type, uint32_t unused)
{
    uint8_t *anim = (uint8_t *)owner;
    int32_t *flash = *(int32_t **)(anim + 0x1c);

    (void)unused;
    if (flash[0] == 0) {
        flash[0] = (int32_t)(uintptr_t)gDLA_npc_gun_flash;
        anim[10] |= 0x10;
        if (type != 666)
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)EndFlash, type, (uint32_t)(uintptr_t)anim);
        *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x1c) = 0x304050;
    }
}

void EGSDisplayRemoveDamage(void *object)
{
    int32_t i;

    for (i = 0; i < 60; i++) {
        if (gDamagePolys[i].owner_24 == object)
            gDamagePolys[i].active_20 = 0;
    }
}

int32_t FuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t z;
    int32_t sum;
    int32_t diff;
    int32_t half;
    int32_t quarter;

    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    return sum;
}


/* SF1 unit: counterpart_matches part 4 of 128 */
/* 0x800C8E28 */
void EGSDisplaySetupTransformFrameToScreen(uint8_t *camera, SfLocalScreenMatrix *m)
{
    SfLocalScreenMatrix local;

    local.m[0][0] = m->m[0][0];
    local.m[0][1] = -m->m[0][1];
    local.m[0][2] = m->m[0][2];
    local.m[1][0] = -m->m[1][0];
    local.m[1][1] = m->m[1][1];
    local.m[1][2] = -m->m[1][2];
    local.m[2][0] = m->m[2][0];
    local.m[2][1] = -m->m[2][1];
    local.m[2][2] = m->m[2][2];
    local.t[0] = m->t[0];
    local.t[1] = -m->t[1];
    local.t[2] = m->t[2];
    EGSDisplaySetupTransformLocalToScreen(camera, &local);
}

/* 0x800CD9F4 */
void EGSDisplayFromLetterbox(void (*callback)(void))
{
    extern void iEGSDisplayFromLetterbox(void (*callback)(void));
    extern void iEGSDisplayToLetterbox(void (*callback)(void));

    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayToLetterbox, 0, (uint32_t)(uintptr_t)callback);
    iEGSDisplayFromLetterbox(callback);
}

/* 0x800CDA34 */
void EGSDisplayToLetterbox(void (*callback)(void))
{
    extern void iEGSDisplayFromLetterbox(void (*callback)(void));
    extern void iEGSDisplayToLetterbox(void (*callback)(void));

    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayFromLetterbox, 0, (uint32_t)(uintptr_t)callback);
    iEGSDisplayToLetterbox(callback);
}


/* SF1 unit: counterpart_matches part 92 of 128 */
#ifndef SF_PS1_MATCHING
#undef sfPpPool
#endif

/* 0x800CC214: InitPointSources (prototype and demo MAP name). Walks the point-source list, skipping nodes without a frame, and fills the point-source array with the frame position relative to the camera, the colour and the falloff, records whether Gabe is in camera and stores the active count in gPointSourceHMD. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InitPointSources(void *anim)
{
    typedef struct SfIpsFrame { int16_t m[9]; int16_t pad; int32_t t[3]; } SfIpsFrame;
    typedef struct SfIpsAnim {
        uint8_t pad_00[12];
        SfIpsFrame *frame;
        uint8_t pad_10[4];
        int16_t unk14;
        uint8_t pad_16[6];
        int16_t *color;
    } SfIpsAnim;
    typedef struct SfIpsSource {
        uint32_t pad_0;
        SfIpsFrame *frame;
        void *anim;
        int32_t color;
        int16_t pos[3];
        int16_t radius;
        int32_t count;
        int32_t sum[3];
        SfIpsAnim *anim2;
    } SfIpsSource;
    typedef struct SfIpsNode { SfIpsSource *data; uint32_t pad; struct SfIpsNode *next; } SfIpsNode;
    extern SfIpsSource gPointSourceArray[];
#ifdef SF_PS1_MATCHING
    extern int32_t sfIpsCount __asm__("gPointSourceCount");
    extern SfIpsNode *sfIpsList __asm__("gPointSourceList");
    extern SfIpsAnim sfIpsCameraAnim __asm__("gCameraAnim");
    extern SfIpsFrame *sfIpsCameraFrame[] __asm__("gCameraArray");
#else
#define sfIpsCount (*(int32_t *)sf_draft_guest_ptr(0x801164C4u))
#define sfIpsList (*(SfIpsNode **)sf_draft_guest_ptr(0x80116478u))
#define sfIpsCameraAnim (*(SfIpsAnim *)sf_draft_guest_ptr(0x80128DC0u))
#define sfIpsCameraFrame ((SfIpsFrame **)sf_draft_guest_ptr(0x8012D698u))
#endif
    extern uint8_t gGabeInCamera;
    extern int32_t gPointSourceHMD;
    SfIpsNode *node = sfIpsList;
    SfIpsSource *p;
    SfIpsSource *ps;
    SfIpsFrame *frame;
    int16_t *color;
    int32_t cnt;
    int32_t i;

    for (i = 0; i < sfIpsCount; i++) {
        p = &gPointSourceArray[i];
        if (p->anim2 != 0) {
            cnt = p->count;
            color = p->anim2->color;
            if (cnt != 0 && (i != 0 || gGabeInCamera)) {
                color[2] = p->sum[0] / cnt * 8 + 500;
                color[3] = p->sum[1] / cnt * 8 + 500;
                color[4] = p->sum[2] / cnt * 8 + 500;
            }
        }
    }
    gPointSourceArray[0].anim = anim;
    sfIpsCount = 2;
    gPointSourceArray[0].anim2 = anim;
    gPointSourceArray[1].anim = &sfIpsCameraAnim;
    gPointSourceArray[1].anim2 = 0;
    sfIpsCameraAnim.unk14 = 0;
    sfIpsCameraAnim.frame = sfIpsCameraFrame[0];
    while (node != 0 && sfIpsCount + 1 < 10) {
        ps = node->data;
        frame = ps->frame;
        if (frame != 0) {
            ps->pos[0] = frame->t[0];
            ps->pos[1] = frame->t[1];
            ps->pos[2] = frame->t[2];
            ps->anim = 0;
            ps->anim2 = 0;
            gPointSourceArray[sfIpsCount++] = *ps;
        }
        node = node->next;
    }
    gPointSourceHMD = sfIpsCount;
}
#ifndef SF_PS1_MATCHING
#undef sfIpsCount
#undef sfIpsList
#undef sfIpsCameraAnim
#undef sfIpsCameraFrame
#endif

/* 0x800C8EE8: EGSDisplaySortFade (prototype and demo MAP name). On the first call after a fade request builds the two full-screen fade tiles and their draw-mode packets; then steps the fade level (gFadeRGB, demo MAP 0x80115542) by the fade rate (gFadeRate, demo MAP 0x80115540) between the ambient level and 255, invoking the fade callback when the fade completes, and links the current buffer's tile and draw-mode packet into the ordering table. Retail forces full white while the retail-only frame counter word is below 8. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void EGSDisplaySortFade(uint32_t **ot)
{
    typedef struct SfSfTile { uint32_t tag; uint8_t r0, g0, b0, code; int16_t x0, y0, w, h; } SfSfTile;
    typedef struct SfSfMode { uint32_t tag; uint32_t code[2]; } SfSfMode;
    extern int16_t SfDisplayBufferIndex;
    extern uint8_t SfByte_801164ED;
    extern int16_t SfHalf_801164DA;
    extern int16_t SfHalf_801164D8;
    extern int32_t SfWord_80116448;
#ifdef SF_PS1_MATCHING
    extern SfSfTile SfFadeTiles[];
    extern SfSfMode SfFadeModes[];
#else
#define SfFadeTiles ((SfSfTile *)sf_draft_guest_ptr(0x801223C8u))
#define SfFadeModes ((SfSfMode *)sf_draft_guest_ptr(0x801223E8u))
#endif
    extern void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw);
    extern void DoFadeCallback(void);
    uint32_t *otp = ot[1];
    SfSfTile *tile = &SfFadeTiles[SfDisplayBufferIndex];
    SfSfMode *mode = &SfFadeModes[SfDisplayBufferIndex];
    int32_t ambient = gAmbientLightBytes[0];
    int32_t i;
    int32_t c;
    SfSfTile *t;
    SfSfMode *m;

    if (SfByte_801164ED) {
        SfByte_801164ED = 0;
        SfHalf_801164DA = ambient;
        for (i = 0; i < 2; i++) {
            m = &SfFadeModes[i];
            t = &SfFadeTiles[i];
            *((uint8_t *)t + 3) = 3;
            t->code = 0x60;
            t->x0 = -0xD0;
            t->y0 = -SF_VIEW_HEIGHT / 2 - 16;
            t->w = 0x1A0;
            t->h = SF_VIEW_HEIGHT + 32;
            t->code |= 2;
            SetDrawMode(m, 0, 1, GetTPage(1, 2, 0, 0) & 0xFFFF, 0);
        }
    }
    if ((SfHalf_801164DA == 0xFF && SfHalf_801164D8 > 0) || (SfHalf_801164DA == ambient && SfHalf_801164D8 < 0)) {
        DoFadeCallback();
        c = SfHalf_801164DA;
    } else {
        SfHalf_801164DA += SfHalf_801164D8;
        if (SfHalf_801164DA >= 0x100) {
            SfHalf_801164DA = 0xFF;
        } else if (SfHalf_801164DA < ambient) {
            SfHalf_801164DA = ambient;
        }
        if (SfWord_80116448 < 8) {
            c = 0xFF;
        } else if (SfHalf_801164D8 == 0) {
            c = ambient;
        } else {
            c = SfHalf_801164DA;
        }
    }
    tile->r0 = c;
    tile->g0 = c;
    tile->b0 = c;
    tile->tag = (tile->tag & 0xFF000000) | (*otp & 0xFFFFFF);
    *otp = (*otp & 0xFF000000) | ((uint32_t)(uintptr_t)tile & 0xFFFFFF);
    mode->tag = (mode->tag & 0xFF000000) | (*otp & 0xFFFFFF);
    *otp = (*otp & 0xFF000000) | ((uint32_t)(uintptr_t)mode & 0xFFFFFF);
}
#ifndef SF_PS1_MATCHING
#undef SfFadeTiles
#undef SfFadeModes
#endif

/* 0x800CBCB8: EGSDisplayRegisterHMDDamage (prototype and demo MAP name). For the camera target it refreshes the Gabe damage cache when empty or stale; then finds the cache entry for the animation frame, locates the hit vertex (by vertex search or bone normal, transforming the hit point by the bone matrix in the latter case) and inserts its id into the entry's sorted ten-slot damage list, returning 1 when added. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t EGSDisplayRegisterHMDDamage(void *anim, int32_t bone, int32_t *in, int32_t *out, uint8_t byVertex)
{
    typedef struct SfRhHmd { uint8_t pad_0[16]; SfGabeCache *cache; } SfRhHmd;
    typedef struct SfRhModel { uint8_t pad_0[32]; SfRhHmd *info; } SfRhModel;
    typedef struct SfRhAnim { uint8_t pad_0[16]; SfRhModel *model; uint32_t pad_14; uint8_t *key; } SfRhAnim;
    typedef struct SfRhCamera { uint8_t pad_0[0x9C]; SfRhAnim *ref; } SfRhCamera;
#ifdef SF_PS1_MATCHING
    extern SfRhCamera sfRhCamera[] __asm__("gCameraArray");
#else
#define sfRhCamera ((SfRhCamera *)sf_draft_guest_ptr(0x8012D698u))
#endif
#ifdef SF_PS1_MATCHING
    extern SfGabeCache SfGabeCacheAddress[];
#else
#define SfGabeCacheAddress (&sfGabeCache8)
#endif
    extern uint32_t EGSDisplayFindAnimBoneVertexNearAndFacing(void *anim, int32_t bone, int32_t *in, int32_t *out);
    extern uint32_t EGSDisplayFindHMDBoneNormalFacing(void *hmd, int32_t bone, int32_t *in, void *anim);
    SfRhHmd *hmd = ((SfRhAnim *)anim)->model->info;
    SfGabeCache *list = hmd->cache;
    SfGabeEntry *e;
    SfGteMatrix *m;
    uint32_t found;
    uint32_t id;
    int32_t i;
    int32_t j;
    int32_t n;
    int32_t k;

    if (anim == (void *)sfRhCamera[0].ref) {
        if (sfGabeCache8.count == 0 || gGabeCacheEntry[0].frame != ((SfRhAnim *)anim)->key) {
            InitGabeDamage();
        }
        list = SfGabeCacheAddress;
    }
    GsSetProjection(300);
    if (list == 0) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        e = &list->entries[i];
        if (e->frame == ((SfRhAnim *)anim)->key) {
            m = ((SfGteMatrix **)e->frame)[bone];
            found = byVertex ? EGSDisplayFindAnimBoneVertexNearAndFacing(anim, bone, in, out)
                             : EGSDisplayFindHMDBoneNormalFacing(hmd, bone, in, anim);
            if (found == 0) {
                return 0;
            }
            id = found;
            j = 0;
            n = e->count;
            if (!byVertex) {
                ApplyMatrixLV((SfMatrix32 *)m, (const SfVector3 *)in, (SfVector3 *)out);
                out[0] += m->t[0];
                out[1] += m->t[1];
                out[2] += m->t[2];
                out[1] = -out[1];
            }
            if (n == 10) {
                return 0;
            }
            for (; j < n; j++) {
                if (id == (uint32_t)e->list[j]) {
                    return 0;
                }
                if (id < (uint32_t)e->list[j]) {
                    break;
                }
            }
            for (k = n; j < k; k--) {
                e->list[k] = e->list[k - 1];
            }
            e->list[j] = id;
            e->count++;
            return 1;
        }
    }
    return 0;
}

/* SF1 unit: claude_mainb_r15 part 2 of 2 */
/* 0x800C9140: EGSDisplaySortFogScrim = retail EGSDisplaySortFogScrim (6 arguments; called twice from EGSDisplaySort/EGSDisplaySort; SF2/SF3 have a shorter 784-byte EGSDisplaySortFogScrim). Sets camera 0's projection and view (counter cleared, view matrix copied from the camera frame), builds the scrim matrix at the camera position (height optionally rescaled about the fog base height, rounded toward zero), stores primitive class/flags/depth into the fog record, flips the Y axis of the matrix, then sorts the fog (EGSDisplaySortFog) and adds a draw-mode tpage packet; unless mode 4, also a full-screen semi-transparent TILE in the fog colour (infrared camera: green channel = brightest fog channel, via MAX) and a SetDrawMode packet with the fog's blend rate. Written fresh from the retail disassembly (the Copilot draft round192-render-fog-scrim.c scored 88/270). FORCED (publisher r11, delivered clean): duplicate_alias - the camera frame pointer is read through two views (local CAMERA for the matrix copy, header gCameraArray.frame_00 for the position); the delivered dead store 'pos.y = y; pos.y = y + base' was rewritten as 'pos.y = y; pos.y += base' (exact; without the first store 266/267). Borderline (ordinary C): block-scope CAMERA/FOG/OT macros view the header-typed gCameraArray prefix, the int32 header gFogInfo and the void* OT parameter through local struct types; the post-call camera-position reads use the header's gCameraArray.frame_00 (SfAddress) cast to SfMatrix32*; MAX is a block-local macro. PS1-only. */
#ifdef SF_PS1_MATCHING
void EGSDisplaySortFogScrim(uint32_t primitiveClass, uint32_t flags, int32_t mode, int32_t depth, void *otArg,
                  uint8_t useCameraHeight)
{
    typedef struct SfFsCamera {
        SfMatrix32 *frame;
        uint16_t projection;
        uint8_t flags;
        uint8_t pad07[17];
        uint32_t counter;
        SfMatrix32 matrix;
        uint8_t pad3c[44];
        uint8_t view[1];
    } SfFsCamera;
    typedef struct SfFsFog {
        uint32_t primitiveClass;
        uint32_t flags;
        uint8_t pad08[8];
        int32_t depth;
        int32_t abr;
        uint8_t red, green, blue;
        uint8_t pad1b[37];
        int32_t baseHeight;
        int32_t heightScale;
    } SfFsFog;
    typedef struct SfFsOT {
        uint32_t length;
        uint32_t *org;
    } SfFsOT;
    typedef struct SfFsTile {
        uint8_t tag[3];
        uint8_t len;
        uint8_t r0, g0, b0, code;
        int16_t x0, y0, w, h;
    } SfFsTile;
    extern uint32_t *GsOUT_PACKET_P;
    extern void EGSDisplaySortFog(SfFsFog *fog, uint32_t *ot);
    extern void EGSMiscMemcpy(void *dst, void *src, int32_t words);
    extern void SetDrawTPage(void *p, int dfe, int dtd, int tpage);
    extern void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw);
#define CAMERA ((SfFsCamera *)&gCameraArray)
#define FOG ((SfFsFog *)gFogInfo)
#define OT ((SfFsOT *)otArg)
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    SfMatrix32 matrix;
    struct { int32_t x, y, z; } pos;
    uint32_t tpage[2];
    SfFsTile tile;
    uint32_t drawMode[3];
    uint32_t *packet;
    int32_t infrared;
    int32_t brightest;
    int32_t y;
    int32_t product;

    matrix = gEGSIdentityMatrix;
    infrared = CAMERA->flags & 0x10;
    GsSetProjection(CAMERA->projection);
    CAMERA->counter = 0;
    CAMERA->matrix = *CAMERA->frame;
    GsSetView2(CAMERA->view);
    /* FORCED: duplicate_alias (publisher r11) - the camera frame pointer is read through the local CAMERA view for the
       matrix copy above and through the header gCameraArray.frame_00 here; one view for both gives 1072 B (CAMERA->frame
       here 185/267, frame_00 for the copy 39/267). */
    pos.x = ((SfMatrix32 *)gCameraArray.frame_00)->translation[0];
    pos.y = ((SfMatrix32 *)gCameraArray.frame_00)->translation[1];
    pos.z = ((SfMatrix32 *)gCameraArray.frame_00)->translation[2];
    pos.y = -pos.y;
    if (!useCameraHeight) {
        pos.y = pos.y - FOG->baseHeight;
        product = pos.y * FOG->heightScale;
        if (product < 0)
            y = -(-product >> 12);
        else
            y = product >> 12;
        pos.y = y;
        pos.y += FOG->baseHeight;
    }
    matrix.translation[0] = pos.x;
    matrix.translation[1] = pos.y;
    matrix.translation[2] = pos.z;
    FOG->primitiveClass = primitiveClass;
    FOG->flags = flags;
    FOG->depth = depth;
    matrix.rotation[1] = -matrix.rotation[1];
    matrix.rotation[3] = -matrix.rotation[3];
    matrix.rotation[5] = -matrix.rotation[5];
    matrix.rotation[7] = -matrix.rotation[7];
    matrix.translation[1] = -matrix.translation[1];
    EGSDisplaySetupGTE(&matrix);
    EGSDisplaySortFog(FOG, OT->org + depth);
    packet = GsOUT_PACKET_P;
    SetDrawTPage(tpage, 0, 1, GetTPage(2, 1, 0, 0) & 0xffff);
    EGSMiscMemcpy(packet, tpage, 2);
    a_prim(OT->org + depth, packet);
    packet += 2;
    if (mode != 4) {
        brightest = MAX(FOG->red, MAX(FOG->green, FOG->blue));

        tile.len = 3;
        tile.code = 0x60;
        tile.x0 = -208;
        tile.y0 = -SF_VIEW_HEIGHT / 2 - 16;
        tile.w = 416;
        tile.h = SF_VIEW_HEIGHT + 32;
        tile.code |= 2;
        tile.r0 = infrared ? 0 : FOG->red;
        tile.g0 = infrared ? brightest : FOG->green;
        tile.b0 = infrared ? 0 : FOG->blue;
        EGSMiscMemcpy(packet, &tile, 4);
        a_prim(OT->org + depth, packet);
        packet += 4;
        SetDrawMode(drawMode, 0, 1, GetTPage(2, FOG->abr, 0, 0) & 0xffff, 0);
        EGSMiscMemcpy(packet, drawMode, 3);
        a_prim(OT->org + depth, packet);
        packet += 3;
    }
    GsOUT_PACKET_P = packet;
#undef CAMERA
#undef FOG
#undef OT
#undef MAX
}
#endif

/* SF1 unit: demo_map_matches part 9 of 270 */
/* US 0x800C956C, authored name. The retail caller runs pass 1 for
 * type 3, then pass 0 for the other types unless it switched buffers.
 * The November queue uses a 16-byte stride. Retail stores the ordering
 * table in each entry and advances by 20. Recheck capacity each time. */
#ifdef SF_PS1_MATCHING
uint16_t iSubdivideLoop(uint8_t pass)
{
    typedef struct {
        uint32_t polygon;
        uint8_t kind;
        uint8_t parameters[11];
        uint32_t orderingTable;
    } Entry;
    extern uint32_t gSubdivideCount;
    extern int32_t gPacketAreaFull;
    extern uint8_t *GsOUT_PACKET_P;
    extern Entry gSubdividePolys[];
    extern void iegsDisplay_800D59CC(Entry *entry, uint32_t orderingTable);
    uint32_t start = (uint32_t)(uintptr_t)GsOUT_PACKET_P;
    uint32_t i;

    for (i = 0; i < gSubdivideCount; i++) {
        Entry *entry = &gSubdividePolys[i];
        uint32_t kind = entry->kind;

        if (gPacketAreaFull)
            break;
        if (kind != 3 && (pass % 2))
            continue;
        if ((pass == 0) & (kind == 3))
            continue;
        iegsDisplay_800D59CC(entry, entry->orderingTable);
    }
    return (uint16_t)(((uint32_t)(uintptr_t)GsOUT_PACKET_P - start) / 40);
}
#endif

/* 0x800C964C: EGSDisplaySubdividePolys (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). When stream flag bit 0 is set, redirects GsOUT_PACKET_P to the subdivision packet buffer for the current display buffer (SfOverlayLoadBase or SfSubdividePacketsB, end at +18224) and runs iSubdivideLoop(1) only, restoring the packet pointer afterwards; otherwise runs iSubdivideLoop(1) and iSubdivideLoop(0). Reports an overflow through sprintf(gErrorString, SfSubdividePacketTag) when gPacketAreaFull is set. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EGSDisplaySubdividePolys(void)
{
    extern uint8_t sfSubdivideStreamFlags __asm__("SfStreamFlags");
    extern int16_t SfDisplayBufferIndex;
    extern uint8_t *GsOUT_PACKET_P;
    extern uint8_t *gPacketAreaEnd;
    extern int32_t gPacketAreaFull;
    extern char gErrorString[];
    extern char SfSubdividePacketTag[];
    extern uint8_t SfOverlayLoadBase[];
    extern uint8_t SfSubdividePacketsB[];
    extern uint16_t iSubdivideLoop(uint8_t pass);
    uint8_t split = sfSubdivideStreamFlags & 1;
    uint8_t *saved = GsOUT_PACKET_P;

    if (split) {
        uint8_t *buf = SfOverlayLoadBase;

        if (SfDisplayBufferIndex == 0)
            buf = SfSubdividePacketsB;
        GsOUT_PACKET_P = buf;
        gPacketAreaEnd = buf + 18224;
    }
    iSubdivideLoop(1);
    if (!split)
        iSubdivideLoop(0);
    else
        GsOUT_PACKET_P = saved;
    if (gPacketAreaFull)
        sprintf(gErrorString, SfSubdividePacketTag);
}
#endif


/* SF1 unit: demo_map_matches part 231 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x800C9714: display interrupt that turns off the scheduled flashlight. */
void EGSDisplayFlashlightOffInterrupt(void)
{
    extern uint8_t SfInterruptFlashlight[];
    extern uint32_t sfInterruptFlashlightOff(uint32_t slot) __asm__("EGSDisplayFlashlightOff");

    sfInterruptFlashlightOff((uint32_t)(uintptr_t)SfInterruptFlashlight);
}
#endif


/* SF1 unit: claude_main_r15_forced part 1 of 3 */
/* Claude match-main round 15 (2026-12-13): FORCED MAIN matches (see each comment and the row's forced_match). Reconstructed
   from US retail SCUS_942.40, each started from its MrSapps/UnfilteredSyphon prototype counterpart. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800C973C: EGSDisplaySort (counterpart of the prototype SIPHON.MAP EGSDisplaySort, egsdisp.c; inventory name kept; SF2/SF3 twins EGSDisplaySort). Per-frame display sort: retail stream mode (with three or more cameras the packet area of draw buffer 1 shrinks or grows by 8188 bytes when SfStreamFlags bit 0 changes, asserting against the OT tag, then DrawSync), frame counters, the player gouraud light (OuterProduct12 + three GsSetFlatLight), interrupt queue, work base, flashlight entry list with the retail head index, texture animations, Gabe view reset, the camera loop (now from the last camera down; camera frames copied only for active cameras; OT clear only for active cameras; iEGSDisplaySort gets the tick), gamma OT clear and fade (now also in the first 8 ticks), fog scrim pair with the random fog flashlight (EGSDisplaySortFogScrim = the 6-argument retail EGSDisplaySortFogScrim), EGSDisplaySubdividePolys on the scratchpad stack, packet load, buffer swap, infrared image re-link (depth clamp, tag, AddPrim below 8189), movie path, frame-rate wait, and (retail) the stream overload fallback (PlayerRollSndCASAnimCB, clear the stream bit, DrawSync) instead of EGSDeviceRender. ORIGINAL INLINE ASM: scratchpad stack switch (SF_SPAD_STACK_ENTER/LEAVE) around the EGSDisplaySubdividePolys call, words 0x800CA290-0x800CA2A0 and 0x800CA2A8-0x800CA2B0 (the call itself is C). FORCED (3 constructs, the same three the publisher flagged in SF3's EGSDisplaySort twin): duplicate-alias local lv for the image record, the prototype's temporary-plus-recomputed angle ternary, and the gFLArray[n].angle store beside the e pointer (each removal test in its comment; best natural form 216/951 words, 3800 B). Borderline (kept as ordinary C): image start/end/mark typed int32_t (retail compares them signed), the if + do/while form of the image loop (the for form leaves the alias copy in a filled delay slot), static const up vector (its own rodata, 0x800138B0/16). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsdisp.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t EGSDisplaySort(uint8_t run, int32_t tick)
{
    typedef struct SfEdFrame { SfGteMatrix matrix; } SfEdFrame;
    typedef struct SfEdNode { void *data; void *prev; struct SfEdNode *next; } SfEdNode;
    typedef struct SfEdFl { uint8_t pad00[4]; uint32_t headFlag; SfEdFrame *frame; uint8_t pad0c[16]; int32_t color; SfGteMatrix ws; } SfEdFl;
    typedef struct SfEdFLEntry { int32_t x, y, z; uint32_t angle; } SfEdFLEntry;
    typedef struct SfEdCoord { int32_t flg; SfGteMatrix coord; } SfEdCoord;
    typedef struct SfEdView { SfGteMatrix view; SfEdCoord *super; } SfEdView;
    typedef struct SfEdAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0b; SfEdFrame *frame; uint8_t pad10[24]; int32_t unk28; } SfEdAnim;
    typedef struct SfEdCam {
        SfEdFrame *frame;
        uint16_t projection;
        uint16_t flags;
        uint8_t pad08;
        uint8_t index;
        uint8_t pad0a[10];
        int32_t id;
        SfEdCoord coord;
        uint8_t pad3c[44];
        SfEdView view;
        void *anims;
        void *sprites;
        void *glines;
        void *polys;
        SfEdAnim *refAnim;
        uint8_t padA0[64];
        uint8_t ambient[3];
        uint8_t padE3;
        uint8_t fog[16];
    } SfEdCam;
    typedef struct SfEdOt { uint32_t length; uint32_t *org; uint8_t pad08[8]; uint8_t *tag; } SfEdOt;
    typedef struct SfEdImage { uint8_t pad00[4]; int32_t start; int32_t end; uint8_t pad0c[4]; int32_t mark; uint8_t pad14[44]; int32_t enabled; } SfEdImage;
    typedef struct SfEdFog { uint8_t pad00[20]; int32_t w14; uint8_t pad18[4]; int32_t w1c, w20, w24, w28, w2c, w30; } SfEdFog;
    extern SfEdCam gCam_[] __asm__("gCameraArray");
    extern SfEdOt gOtbl_[] __asm__("gOtbl");
    extern SfEdOt gammaOT_[] __asm__("SfDisplayGammaOts");
    extern SfEdImage gImages_[] __asm__("gImages");
    extern int32_t gImagePtr_ __asm__("gImagePtr");
    extern uint8_t *gOutPacket_[] __asm__("gOutPacket");
    extern uint8_t *sfPacketAreaEnd_ __asm__("sf_packet_area_end");
    extern uint8_t *GsOUT_PACKET_P_ __asm__("GsOUT_PACKET_P");
    extern int32_t gPacketAreaSize_ __asm__("gPacketAreaSize");
    extern int32_t gPacketAreaFull_ __asm__("gPacketAreaFull");
    extern int32_t gGameTick_ __asm__("SfWord_80116448");
    extern uint16_t gCameraID_ __asm__("gCameraID");
    extern int16_t gCurrentCamera_ __asm__("SfHalf_8011644E");
    extern int32_t gFogFlag_ __asm__("gFogFlag");
    extern int32_t gTerrainFog_ __asm__("gTerrainFog");
    extern uint8_t gFogFlashTrigger_ __asm__("SfSoundExciteRequest");
    extern int16_t gDisplayBuffer_ __asm__("SfDisplayBufferIndex");
    extern int16_t gCurrentDrawBuffer_ __asm__("gCurrentDrawBuffer");
    extern int16_t gSortBuffer_ __asm__("gSortBuffer");
    extern SfEdNode *gFlashlightList_ __asm__("gFlashlightList");
    extern uint8_t gFogScrimFlag_ __asm__("gFrameRate");
    extern int32_t gFlashEffect_ __asm__("gFlashEffect");
    extern void *gTextureAnimationList_ __asm__("gTextureAnimationList");
    extern int16_t gFrameRate_ __asm__("SfHalf_80116484");
    extern int32_t dTicks_ __asm__("dTicks");
    extern int16_t gLoadP_ __asm__("gLoadP");
    extern int16_t gMaxPackets_ __asm__("gMaxPackets");
    extern int32_t gResetGabeView_ __asm__("SfWord_801164F8");
    extern int32_t gLastVSync_ __asm__("SfWord_801164FC");
    extern int16_t gFLHead_ __asm__("SfHalf_80116974");
    extern int32_t gFLCount_ __asm__("SfWord_80116A58");
    extern uint8_t gRunFlag_ __asm__("SfByte_80116A90");
    extern int32_t gSubdivideCount_ __asm__("gSubdivideCount");
    extern char gErrorString_[8] __asm__("gErrorString");
    extern uint8_t sfPacketAreaReady_ __asm__("sfPacketAreaReady");
    extern SfEdFog *gFogInfo_ __asm__("gFogInfo");
    extern int32_t lastCounterTick_ __asm__("lastCounterTick");
    extern int32_t lastCounterTickSort_ __asm__("lastCounterTickSort");
    extern uint16_t SfStreamFlags_ __asm__("SfStreamFlags");
    extern SfEdFLEntry gFLArray[];
    extern SfGteMatrix GsIDMATRIX2;
    extern SfEdView gGabeView;
    extern SfEdCoord gGabeCoord_ __asm__("SfData_8013C5D8");
    extern SfGteVector gPCGouraudLight;
    extern SfGteVector gFoo;
    extern SfGteMatrix gCameraWSMatrix;
    extern SfGteMatrix GsWSMATRIX_ __asm__("GsWSMATRIX");
    extern uint32_t SfIrImageTags[];
    extern uint32_t SfInterruptFlashlight_[] __asm__("SfInterruptFlashlight");
    extern void GsSetFlatLight_(int32_t id, SfGteVector *v) __asm__("GsSetFlatLight");
    extern void GsSetWorkBase_(uint8_t *base) __asm__("sub_800E9F74");
    extern void GsInitCoordinate2_(void *super, SfEdCoord *base) __asm__("GsInitCoordinate2");
    extern void GsSetLightMode_(int32_t mode) __asm__("GsSetLightMode");
    extern void GsSetFogParam_(void *fog) __asm__("GsSetFogParam");
    extern int32_t iEGSDisplaySort_(SfEdCam *camera, uint8_t sortHMDs, int32_t tick) __asm__("iEGSDisplaySort");
    extern void EGSDisplaySortFade_(SfEdOt *ot) __asm__("EGSDisplaySortFade");
    extern void EGSDisplaySortFogScrim_(int32_t a, int32_t b, int32_t c, int32_t d, SfEdOt *ot, int32_t flag) __asm__("EGSDisplaySortFogScrim");
    extern void FogFlashlightOff_(void) __asm__("EGSDisplayFlashlightOffInterrupt");
    extern void EGSDisplayFlashlightInit_(uint32_t *light) __asm__("EGSDisplayFlashlightInit");
    extern void EGSDisplayFlashlightFrame_(uint32_t *light, SfEdFrame *frame, int32_t z) __asm__("EGSDisplayFlashlightFrame");
    extern void EGSDisplayFlashlightParams_(uint32_t *light, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayFlashlightParams");
    extern void EGSDisplayFlashlightOn_(uint32_t *light) __asm__("EGSDisplayFlashlightOn");
    extern void EGSDisplayQueueInterrupt_(void (*fn)(void), int32_t delay, int32_t arg) __asm__("EGSDisplayQueueInterrupt");
    extern int rand_(void) __asm__("rand");
    extern void EGSDisplaySubdividePolys_(void) __asm__("EGSDisplaySubdividePolys");
    extern void AddPrim_(uint32_t *ot, void *p) __asm__("AddPrim");
    extern void StreamPacketFull_(void) __asm__("PlayerRollSndCASAnimCB");
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern void SfJpWaitFrame_800D7C48(uint8_t run);
#endif
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_S)
    extern uint8_t sfProtectTicks_ __asm__("SfByte_801165BB");
    extern uint8_t sfProtectCount_ __asm__("D_801165BC");
    extern char sfErrorText_[] __asm__("gErrorString");
    extern char sfPacketFullText_[] __asm__("SfPacketFullText");
    extern char sfFaceCacheFullText_[] __asm__("SfFaceCacheFullText");
    extern char sfProtectFormat_[] __asm__("SfProtectFormat");
    extern void *memcpy(void *, const void *, unsigned int);
    extern int32_t gFaceCache_ __asm__("gFaceCache");
    extern int sprintf(char *, const char *, ...);
#endif
    static const SfGteVector upInit = {0, 0x1000, 0, 0};
    SfGteVector dir;
    SfGteVector up;
    SfGteVector fd;
    SfGteMatrix m;
    SfGteVector c1;
    SfGteVector c2;
    SfEdAnim *ref;
    uint8_t movie;
    uint8_t stream = 0;
    SfEdNode *node;
    SfEdFl *fl;
    SfEdFLEntry *e;
    SfEdCam *camera;
    SfEdOt *ot;
    SfEdImage *img;
    int32_t j;
    int32_t p;
    int32_t mark;
    int32_t angle;
    int32_t depth;
    int32_t left;
    int32_t i;
    int32_t load;
    uint16_t t;

    movie = gCam_[0].flags & 2;
    if (gCameraID_ >= 3) {
        stream = SfStreamFlags_ & 1;
    }
    ref = 0;
    if (run) {
        ref = gCam_[0].refAnim;
    }
    if (sfPacketAreaReady_ != stream && gCameraID_ >= 3) {
        if (stream) {
            gPacketAreaSize_ -= 8188;
            sfPacketAreaEnd_ -= 8188;
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)) /* Japan and PAL have no packet-area check here */
            if (sfPacketAreaEnd_ + gPacketAreaSize_ >= gOtbl_[7].tag) {
                sf_ui_assert(1, 0, SfEgsdispSourceFile, 1378);
            }
#endif
        } else {
            gPacketAreaSize_ += 8188;
            sfPacketAreaEnd_ += 8188;
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)) /* Japan and PAL have no packet-area check here */
            if (sfPacketAreaEnd_ + gPacketAreaSize_ >= gOtbl_[5].tag) {
                sf_ui_assert(1, 0, SfEgsdispSourceFile, 1384);
            }
#endif
        }
        sfPacketAreaReady_ = stream;
        DrawSync(0);
    }
    gGameTick_ = tick;
    gSubdivideCount_ = 0;
    gErrorString_[0] = 0;
    gPacketAreaFull_ = 0;
    gRunFlag_ = run;
    lastCounterTickSort_ = lastCounterTick_;
    if (ref != 0) {
        up = upInit;
        dir.vx = ref->frame->matrix.m[0][2];
        dir.vy = ref->frame->matrix.m[1][2];
        dir.vz = ref->frame->matrix.m[2][2];
        dir.vy = 0;
        OuterProduct12(&dir, &up, &gPCGouraudLight);
        GsSetFlatLight_(0, &gFoo);
        GsSetFlatLight_(1, &gPCGouraudLight);
        GsSetFlatLight_(2, &gFoo);
    }
    if (!movie) {
        EGSDisplayCheckInterruptQueue(run);
        movie = gCam_[0].flags & 2;
    }
    GsSetWorkBase_(gOutPacket_[gCurrentDrawBuffer_]);
    if (!movie) {
        node = gFlashlightList_;
        gFLCount_ = 0;
        gFLHead_ = -1;
        for (; node != 0; node = node->next) {
            int32_t n;
            uint32_t a;

            fl = node->data;
            fd.vx = fl->frame->matrix.m[0][2];
            fd.vy = fl->frame->matrix.m[1][2];
            fd.vz = fl->frame->matrix.m[2][2];
            fd.vy = -fd.vy;
            if (fl->headFlag & 1) {
                fd.vx = -fd.vx;
                fd.vy = -fd.vy;
                fd.vz = -fd.vz;
                gFLHead_ = gFLCount_;
            }
            angle = ratan2(fd.vz, fd.vx);
            e = gFLArray;
            n = gFLCount_;
            e += n;
            e->x = fl->frame->matrix.t[0];
            e->y = fl->frame->matrix.t[1];
            gFLCount_ = n + 1;
            e->z = fl->frame->matrix.t[2];
            e->y = -e->y;
            a = angle & 0xFFFF;
            /* FORCED: temporary 'a' with 'angle & 0xFFFF' recomputed in the else arm (prototype form); the plain ternary or the temporary in both arms merges the arms (3792 / 3800 B) */
            /* FORCED: duplicate access form - stores through gFLArray[n] although e points at the same entry; e->angle gives 3796 B */
            gFLArray[n].angle = (fl->color == 0xFF) ? a | 0x80000000 : angle & 0xFFFF;
        }
        if (gTextureAnimationList_ != 0 && run) {
            EGSDisplayRunTextureAnimations();
        }
        if (gResetGabeView_) {
            gGabeView.view = GsIDMATRIX2;
            gResetGabeView_ = 0;
            GsInitCoordinate2_(0, &gGabeCoord_);
            gGabeView.super = &gGabeCoord_;
        }
    }
    for (i = gCameraID_ - 1; i >= 0; i--) {
        camera = &gCam_[i];
        if (i != 0 && (camera->flags & 1)) {
            camera->frame->matrix = gCam_[0].frame->matrix;
        }
        if (camera->id > 0) {
            camera->anims = gCam_[0].anims;
            camera->sprites = gCam_[0].sprites;
            camera->polys = gCam_[0].polys;
        }
        gSortBuffer_ = gCurrentDrawBuffer_ + camera->index * 2;
        if (gOtbl_[gSortBuffer_].length == 0) {
            continue;
        }
        gCurrentCamera_ = i;
        if (!movie && gFlashlightList_ != 0) {
            for (node = gFlashlightList_; node != 0; node = node->next) {
                SfEdFl *fl = node->data;

                m = fl->frame->matrix;
                if (fl->headFlag & 1) {
                    fd.vx = m.m[0][0];
                    fd.vy = m.m[1][0];
                    fd.vz = m.m[2][0];
                    c1.vx = m.m[0][1];
                    c1.vy = m.m[1][1];
                    c1.vz = m.m[2][1];
                    c2.vx = m.m[0][2];
                    c2.vy = m.m[1][2];
                    c2.vz = m.m[2][2];
                    fd.vx = -fd.vx;
                    fd.vy = -fd.vy;
                    fd.vz = -fd.vz;
                    c2.vx = -c2.vx;
                    c2.vy = -c2.vy;
                    c2.vz = -c2.vz;
                    m.m[0][0] = fd.vx;
                    m.m[1][0] = fd.vy;
                    m.m[2][0] = fd.vz;
                    m.m[0][1] = c1.vx;
                    m.m[1][1] = c1.vy;
                    m.m[2][1] = c1.vz;
                    m.m[0][2] = c2.vx;
                    m.m[1][2] = c2.vy;
                    m.m[2][2] = c2.vz;
                }
                gGabeCoord_.flg = 0;
                gGabeCoord_.coord = m;
                GsSetView2(&gGabeView);
                fl->ws = GsWSMATRIX_;
            }
        }
        if (!movie || (camera == &gCam_[1] && (gCam_[1].flags & 4))) {
            if (camera->flags & 1) {
                GsClearOt(0, 0, &gOtbl_[gSortBuffer_]);
            }
            if (camera->id >= 0) {
                GsSetProjection(camera->projection);
                camera->coord.flg = 0;
                camera->coord.coord = camera->frame->matrix;
                GsSetView2(&camera->view);
                if (gFlashlightList_ != 0 || gFlashEffect_ > 0 || (camera->flags & 0x10)) {
                    gCameraWSMatrix = GsWSMATRIX_;
                }
                gFogFlag_ = gTerrainFog_;
                GsSetLightMode_(1);
                GsSetFogParam_(gCam_[0].fog);
            }
            EGSDisplaySetGTEAmbient(camera->ambient[0] * 16, camera->ambient[1] * 16, camera->ambient[2] * 16);
            if (camera->flags & 1) {
                iEGSDisplaySort_(camera, run, tick);
            }
        }
    }
    ot = &gammaOT_[gCurrentDrawBuffer_];
    left = gOutPacket_[gCurrentDrawBuffer_] + gPacketAreaSize_ - GsOUT_PACKET_P_;
    GsClearOt(0, 0, ot);
    if (gGameTick_ < 8 || left > 100) {
        EGSDisplaySortFade_(ot);
    }
    if (!movie && gFogScrimFlag_ && gRunFlag_ && left > 5200) {
        uint8_t ir = gCam_[0].flags & 0x10;
        int32_t a;

        if (!ir || (a = gFogInfo_->w28) == 0) {
            a = gFogInfo_->w24;
        }
        EGSDisplaySortFogScrim_(gFogInfo_->w1c, a, gFogInfo_->w14, 0, ot, 0);
        if (gFogInfo_->w2c && gFogFlashTrigger_) {
            gFogFlashTrigger_ = 0;
            a = (ir && gFogInfo_->w30) ? gFogInfo_->w30 : gFogInfo_->w2c;
            EGSDisplaySortFogScrim_(gFogInfo_->w20, a, 4, 2047, &gOtbl_[gSortBuffer_], 1);
            EGSDisplayFlashlightInit_(SfInterruptFlashlight_);
            EGSDisplayFlashlightFrame_(SfInterruptFlashlight_, gCam_[0].frame, 0);
            EGSDisplayFlashlightParams_(SfInterruptFlashlight_, rand_() % 30 + 60, 31, 31);
            EGSDisplayFlashlightOn_(SfInterruptFlashlight_);
            EGSDisplayQueueInterrupt_(FogFlashlightOff_, rand_() % 2 + 2, 0);
        }
    }
    if (gGameTick_ != 0x7FFFFFFF) {
        SF_SPAD_STACK_ENTER();
        EGSDisplaySubdividePolys_();
        SF_SPAD_STACK_LEAVE();
    }
    if (gGameTick_ < 60) {
        load = gMaxPackets_;
        if (load >= 10000) {
            load = 9999;
        }
        gLoadP_ = load;
    } else {
        gLoadP_ = (GsOUT_PACKET_P_ - gOutPacket_[gCurrentDrawBuffer_]) / 40;
    }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    t = gCurrentDrawBuffer_;
    gDisplayBuffer_ = t;
    gCurrentDrawBuffer_ = 1 - t;
#else
    t = gDisplayBuffer_;
    gDisplayBuffer_ = gCurrentDrawBuffer_;
    gCurrentDrawBuffer_ = t;
#endif
    if (!movie) {
        if (gOtbl_[0].length != 0) {
            VSync(1);
            DrawSync(0);
            if (gCam_[0].flags & 0x10) {
                for (i = 1; i < 4; i++) {
                    j = (gImagePtr_ + i) % 5;
                    img = &gImages_[j];
                    p = img->start;
                    if (img->enabled && p != 0 && p != img->end) {
                        SfEdImage *lv; /* FORCED: duplicate-alias local - second name for img (retail keeps a copy in s7 for the in-loop mark reload; without it movie is not spilled, 3744 B) */

                        mark = img->mark;
                        /* FORCED: block_barrier - the loop is written as a guarded do-while so the alias copy lv = img sits in the guard
                           (publisher round 10: the for form leaves the copy in a filled delay slot and does not match). */
                        if (p < img->end) {
                            lv = img;
                            do {
                                if (p == mark) {
                                    mark = lv->mark;
                                }
                                depth = ((int32_t *)p)[5] - i * 8;
                                if (depth >= 0 && depth < 4) {
                                    depth = 4;
                                }
                                ((uint32_t *)p)[1] = SfIrImageTags[i - 1];
                                if (depth < 8189) {
                                    AddPrim_(gOtbl_[gDisplayBuffer_].org + (depth >> 2), (void *)p);
                                }
                                p += 24;
                            } while (p < img->end);
                        }
                    }
                }
            }
        }
    }
    if (movie) {
        if (gCam_[0].refAnim) {
            gCam_[0].refAnim->unk28 = 0;
            gCam_[0].refAnim->flags &= ~2;
        }
        DrawSync(0);
        VSync(0);
        EGSDeviceRender();
        return 1;
    }
    if (!gRunFlag_) {
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        VSync(0);
#else
        VSync(2);
#endif
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    } else if (gGameTick_ == 0x7FFFFFFF) {
        while (VSync(-1) < gLastVSync_ + (run ? gFrameRate_ : 2)) {
        }
    } else {
        /* Japan and PAL pace running frames in a separate device routine. */
        SfJpWaitFrame_800D7C48(run);
#else
    } else {
        while (VSync(-1) < gLastVSync_ + (run ? gFrameRate_ : 2)) {
        }
#endif
    }
    gLastVSync_ = VSync(-1);
    if (!stream || gLoadP_ < gMaxPackets_) {
        EGSDeviceRender();
    } else {
        StreamPacketFull_();
        SfStreamFlags_ &= ~1;
        DrawSync(0);
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_S)
        sfProtectTicks_ = 60;
        sfProtectCount_ = 4;
#endif
    }
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_S)
    /* Italian, English and Spanish show the packet, face-cache and protection
       counters in the error string. */
    if (gPacketAreaFull_) {
        memcpy(sfErrorText_, sfPacketFullText_, 8);
    } else if (!gFaceCache_) {
        memcpy(sfErrorText_, sfFaceCacheFullText_, 8);
    }
    if (sfProtectTicks_ != 0) {
        sfProtectTicks_--;
        sprintf(sfErrorText_, sfProtectFormat_, sfProtectCount_);
    }
#endif
    dTicks_++;
    return 0;
}
#endif


/* SF1 unit: claude_main_r3 part 34 of 35 */
/* 0x800CA618: EGSDisplayResetBuffers (retail inventory name). Resets the graphics system and both display buffers and clears the gamma and main ordering tables. Match-main round 3, reconstructed from the US retail executable. */
void EGSDisplayResetBuffers(void)
{
    extern SfOrderingTable SfDisplayGammaOts[];
    extern void GsSwapDispBuff(void);
    int32_t i;

    DrawSync(0);
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    for (i = 0; i < 2; i++) {
        GsClearOt(0, 0, &SfDisplayGammaOts[i]);
        if (gOtbl[i].first != 0)
            GsClearOt(0, 0, &gOtbl[i]);
    }
    DrawSync(0);
}


/* SF1 unit: egs_misc_b part 18 of 28 */
void DoFadeCallback(void)
{
    SfMainBCallback callback = SfPendingDisplayCallback;
    if (callback != 0) {
        SfPendingDisplayCallback = 0;
        callback();
    }
}


/* SF1 unit: counterpart_matches part 67 of 128 */
/* 0x800CA718: EGSDisplayFadeFull (prototype and demo MAP name; the demo map gives the same 56-byte size after DoFadeCallback). Sets the full fade level and applies it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void EGSDisplayFadeFull(void)
{
    extern void EGSDisplayResetBuffers(void);

    SfHalf_801164D8 = 1;
    SfHalf_801164DA = 255;
    EGSDisplayResetBuffers();
    DoFadeCallback();
}

/* 0x800CCB40: EGSDisplayReinitCameras (prototype and demo MAP name). Resets the camera, display-list, flash, point-source and fade state, clears the 12 display interrupts and reinitializes the damage and image tables. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void EGSDisplayReinitCameras(void)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t sfReinitTexAnim __asm__("gTextureAnimationList");
    extern uint32_t sfReinitFlashlight __asm__("gFlashlightList");
    extern uint32_t sfReinitPointSource __asm__("gPointSourceList");
#else
#define sfReinitTexAnim gTextureAnimationList[0]
#define sfReinitFlashlight gFlashlightList[0]
#define sfReinitPointSource gPointSourceList[0]
#endif
    extern uint32_t SfWord_80116468;
    extern uint8_t SfByte_8011646C;
    extern uint8_t SfByte_8011646D;
    extern int16_t SfHalf_801165CA[];
    extern void InitGabeDamage(void);
    extern void InitImages(void);
    extern void InitDamagePolys(void);
    int32_t i;

    gCameraID = 0;
    gHMDVertTriplets = 0;
    gDisplayInterruptList = 0;
    sfReinitTexAnim = 0;
    sfReinitFlashlight = 0;
    SfWord_80116468 = 0;
    SfByte_8011646C = 1;
    gFlashEffect = 0;
    sfReinitPointSource = 0;
    gScrimModel = 0;
    SfByte_8011646D = 0;
    gFrameRate = 0;
    SfHalf_801164D8 = 0;
    SfHalf_801164DA = 0;
    SfPendingDisplayCallback = 0;
    for (i = 132; i >= 0; i -= 12) {
        *(uint32_t *)((uint8_t *)gDisplayInterruptArray + i) = 0;
    }
    gPointSourceCount = 0;
    *(int16_t *)(gCameraAnim.unknown_00 + 20) = 0;
    gCameraAnim.model_28 = 0;
    SfHalf_801165CA[0] = -1;
    InitGabeDamage();
    InitImages();
    InitDamagePolys();
}


/* SF1 unit: egs_misc_b part 24 of 28 */
void EGSDisplayFadeClear(void)
{
    SfHalf_801164D8 = 0;
    SfHalf_801164DA = gAmbientLightBytes[0];
    DoFadeCallback();
}


/* SF1 unit: claude_main_r2 part 5 of 8 */
/* 0x800CA780: EGSDisplayFadeStart (retail inventory name). Runs the pending display callback, stores a*b (b limited to 1..255, else 0) as its delay and installs the new callback; returns 1. Match-main round 2, reconstructed from the US retail executable. */
int32_t EGSDisplayFadeStart(int32_t a, int32_t b, void (*callback)(void))
{
    extern void (*SfPendingDisplayCallback)(void);
    extern int16_t SfHalf_801164D8;

    if (b == 0 || (uint32_t)b > 255)
        b = 0;
    if (SfPendingDisplayCallback != 0)
        SfPendingDisplayCallback();
    SfHalf_801164D8 = a * b;
    SfPendingDisplayCallback = callback;
    return 1;
}


/* SF1 unit: claude_publisher part 3 of 6 */
/* 0x800CA7FC: EGSDisplayDraw (prototype MAP name). Ends a display frame: swaps the GS buffers, sets the draw area, draws the infrared/flash fill boxes, calls the MOVIE overlay hook (bound as SfOvlEntry_8013E578) and re-enables the display; returns a status word (shared header updated to int32_t). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t EGSDisplayDraw(void)
{
    typedef struct SfEddRect {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;
    } SfEddRect;
    typedef struct SfEddOt {
        uint32_t length;
        uint8_t *org;
        uint8_t pad08[12];
    } SfEddOt;
    typedef struct SfEddArea {
        uint32_t w[3];
    } SfEddArea;
    typedef struct SfEddCamera {
        uint8_t pad00[6];
        uint16_t flags;
        uint8_t priority;
        uint8_t index;
        uint8_t pad0a[2];
        SfEddRect *region;
        uint8_t bg[3];
        uint8_t pad13[225];
    } SfEddCamera;
    typedef struct SfEddDispEnv {
        int16_t x;
        int16_t y;
        uint8_t pad04[16];
    } SfEddDispEnv;
    typedef struct SfEddBox {
        uint32_t attribute;
        int16_t x;
        int16_t y;
        uint16_t w;
        uint16_t h;
        uint8_t r;
        uint8_t g;
        uint8_t b;
    } SfEddBox;
    extern int16_t SfDisplayBufferIndex;
    extern SfEddOt SfDisplayGammaOts[];
    extern SfEddArea SfData_80122400[];
    extern SfEddCamera SfData_8012D698[];
    extern uint8_t SfByte_801165BB;
    extern int32_t SfWord_80116448;
    extern uint32_t SfWord_80116540;
    extern void GsSwapDispBuff(void);
    extern int32_t EGSDeviceProtectedCall(void *fn, int32_t a, void *b, int32_t c);
    extern void PlayerRollSndCASAnimCB();
    extern void SetDispMask(int32_t mask);
    extern int32_t SfOvlEntry_8013E578(void);
    extern void sub_800E9C14(SfEddOt *ot);
    extern void GetDispEnv(SfEddDispEnv *env);
    extern void SetDrawArea(SfEddArea *area, SfEddRect *rect);
    extern void AddPrim(void *ot, void *prim);
    extern void GsSortBoxFill(SfEddBox *box, SfEddOt *ot, uint16_t pri);
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern int32_t GsGetActiveBuff(void);
#endif
#if defined(SF_VERSION_NTSC_J)
    extern uint8_t gLevelReady;
    extern uint8_t gSysHaltState;
#endif
#define SF_EDD_OTBL ((SfEddOt *)(void *)gOtbl)
    uint16_t res[2];
    SfEddDispEnv env;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    SfEddRect rect;
    int32_t y;
#endif
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
    uint8_t lace;
#endif
    SfClearRect clear;
    SfEddBox box;
    SfEddOt *gamma;
    uint8_t cleared;
    int32_t pri;
    int32_t i;
    int32_t ret;
    SfEddCamera *camera;
    SfEddOt *ot;
    SfEddRect *r;
    SfEddRect *r2;
    SfEddArea *area;
    int16_t idx;

    gamma = &SfDisplayGammaOts[SfDisplayBufferIndex];
    ResetGraph(1);
    if (SfByte_801165BB == 0) {
        EGSDeviceProtectedCall(GsSwapDispBuff, 3, PlayerRollSndCASAnimCB, 0);
    } else {
        GsSwapDispBuff();
    }
    EGSDeviceGraphicsGetResolution(&res[0], &res[1]);
    SetDispMask(SfWord_80116448 >= 8);
    cleared = 0;
    if (SfData_8012D698[0].flags & 2) {
        ret = SfOvlEntry_8013E578();
        if (ret != 0) {
            return ret;
        }
        if (SfData_8012D698[1].flags & 4) {
            sub_800E9C14(&SF_EDD_OTBL[(int16_t)(SfDisplayBufferIndex + 2)]);
        }
    } else {
        GetDispEnv(&env);
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
        lace = env.y;
#endif
        for (pri = 0; pri < 5; pri++) {
            for (i = 0; i < gCameraID; i++) {
                camera = &SfData_8012D698[i];
                idx = SfDisplayBufferIndex + camera->index * 2;
                ot = &SF_EDD_OTBL[idx];
                if (ot->length == 0 || camera->priority != pri) {
                    continue;
                }
                r = camera->region;
                if (r->w == 0 || r->h == 0) {
                    continue;
                }
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
                if (lace == 0 && r->y < 240) {
                    r->y += 240;
                } else if (r->y >= 240) {
                    camera->region->y -= 240;
                }
#endif
                if (!(camera->flags & 1)) {
                    continue;
                }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                {
                    /* PAL draws into a 256-line (Japan: 240-line) buffer selected by GsGetActiveBuff. */
                    rect = *camera->region;
                    y = rect.y;
                    rect.y = GsGetActiveBuff() ? y + SF_VIEW_HEIGHT : y;
                    area = &SfData_80122400[idx];
                    SetDrawArea(area, &rect);
                }
#else
                area = &SfData_80122400[idx];
                SetDrawArea(area, camera->region);
#endif
                AddPrim(ot->org + ((4 << ot->length) - 4), area);
                if (!cleared) {
                    clear = *(SfClearRect *)camera->region;
#if defined(SF_VERSION_NTSC_J)
                    /* Japan: 240-line buffers; while a level loads in halt state 4, a later camera keeps its own y. */
                    if (camera->index != 0 && gLevelReady == 0 && gSysHaltState == 4) {
                        y = clear.y;
                        clear.y = GsGetActiveBuff() ? y + 240 : y;
                    } else {
                        clear.y = GsGetActiveBuff() != 0 ? 240 : 0;
                        clear.h = 240;
                    }
#elif defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                    clear.y = GsGetActiveBuff() != 0 ? 256 : 0;
                    clear.h = 256;
#else
                    if (clear.h != 240) {
                        clear.h = 240;
                        clear.y = clear.y >= 240 ? 240 : 0;
                    }
#endif
                    if ((camera->flags & 0x10) && gInfraredColor == (int32_t)SfWord_80116540) {
                        ClearImage(&clear, (uint8_t)gInfraredColor, (uint8_t)((uint32_t)gInfraredColor >> 8), (uint8_t)((uint32_t)gInfraredColor >> 16));
                    } else {
                        ClearImage(&clear, camera->bg[0], camera->bg[1], camera->bg[2]);
                    }
                    cleared = 1;
                } else if (camera->flags & 8) {
                    box.attribute = 0;
                    box.x = camera->region->x - sf_multi_origin.x;
                    r2 = camera->region;
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                    if (r2->y >= 256) {
                        r2->y -= 256;
                    }
#else
                    if (r2->y >= 240) {
                        r2->y -= 240;
                    }
#endif
                    box.y = camera->region->y - sf_multi_origin.y;
                    box.w = camera->region->w;
                    box.h = camera->region->h;
                    box.r = camera->bg[0];
                    box.g = camera->bg[1];
                    box.b = camera->bg[2];
                    GsSortBoxFill(&box, ot, (1 << ot->length) - 2);
                }
                sub_800E9C14(ot);
            }
        }
    }
    if (!(SfData_8012D698[0].flags & 2)) {
        if (SfHalf_801164DA != 0 || gFrameRate != 0) {
            sub_800E9C14(gamma);
        }
    }
    return 0;
#undef SF_EDD_OTBL
}


/* SF1 unit: display_camera_controls */
#include "sf/recovered.h"

int32_t EGSCameraGetFrame(SfAddress *frame)
{
    *frame = gCameraArray.frame_00;
    return 0;
}

void EGSDisplaySetAmbientLight(uint32_t red, uint32_t green, uint32_t blue)
{
    gAmbientLight = (blue << 16) + (green << 8) + red;
}

/* SF1 unit: claude_main_r3 part 4 of 35 */
/* 0x800CACE0: sub_800CACE0 (inventory boundary unidentified_code_800CACE0). Stores a halfword at gCameraArray+4 and returns 0. Match-main round 3, reconstructed from the US retail executable. */
int32_t sub_800CACE0(int16_t value)
{
    *(int16_t *)&gCameraArray.opaque_04[0] = value;
    return 0;
}


/* SF1 unit: egs_device_b part 2 of 3 */
/* Retail MAIN 0x800CACF0 EGSDisplayProjectionAngleToDistance (SIPHON.MAP).
 * Same routine as the SF2/SF3 matches, but SF1 halves with an explicit
 * round-toward-zero shift; the resolution outputs are two separate 16-bit
 * locals (a 2-element array would be 8-byte aligned and grow the frame). */
int32_t EGSDisplayProjectionAngleToDistance(int32_t angle, int32_t *distance)
{
    int16_t width, height;
    int32_t tangent;
    int32_t result;

    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution((uint16_t *)&width, (uint16_t *)&height);
    result = EGSMath_ValueTan(angle >= 0 ? angle >> 1 : -(-angle >> 1), &tangent);
    if (result != 0)
        return result;
    *distance = sf_EGSMathFIXDiv(width >= 0 ? width >> 1 : -(-width >> 1), (uint32_t)tangent);
    return 0;
}


/* SF1 unit: egs_math_b part 2 of 4 */
int32_t EGSCameraSetProjectionAngle(uint8_t *camera, int32_t angle)
{
    int32_t distance;
    int32_t error;

    if ((error = EGSDisplayProjectionAngleToDistance(angle, &distance)) != 0)
        return error;
    *(int16_t *)(camera + 4) = (int16_t)distance;
    return 0;
}

int32_t EGSCameraView(void)
{
    return 0;
}


/* SF1 unit: egs_display_b2 part 5 of 5 */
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
/* SF1 unit: counterpart_matches part 17 of 128 */
/* 0x800CAED0 */
int32_t EGSDisplayCameraMalloc(uint8_t *camera, int32_t packet_size)
{
    typedef struct SfGsOT {
        uint32_t length;
        void *org;
        uint32_t offset;
        uint32_t point;
        void *tag;
    } SfGsOT;
    /* SfData_8013D560 is an address-only view of gOtbl as an array of GsOT headers. */
    extern SfGsOT SfData_8013D560[];
    extern uint8_t SfData_801550E0[];
    int32_t i;
    int32_t bits;
    int32_t size;
    int32_t j;

    i = camera[9] * 2;
    bits = camera[10];
    size = 0;
    if (SfData_8013D560[i].length != 0) {
        return 0;
    }
    for (j = i; j < i + 2; j++) {
        size = 4 << bits;
        SfData_8013D560[j].length = bits;
        SfData_8013D560[j].org = EGSMemMalloc(size);
        GsClearOt(0, 0, &SfData_8013D560[j]);
    }
    if (packet_size > 0) {
        sf_packet_area_end[0] = SfData_801550E0;
        gOutPacket = SfData_801550E0 + packet_size * 64;
        gPacketAreaSize = packet_size * 64;
        gPacketAreaSafeSize = packet_size * 64;
        gInitHeap = gOutPacket + packet_size * 64;
    }
    return size * 2;
}

/* 0x800CC908 */
void EGSDisplayInitBillboardAnimation(uint8_t *billboard, int16_t *frames, int32_t count)
{
    typedef struct SfBillboardAnim {
        uint8_t count;
        uint8_t speed;
        int16_t frame;
        int32_t timer;
        int16_t *frames;
    } SfBillboardAnimState;
    extern int rand(void);
    SfBillboardAnimState *anim;
    int16_t *table;
    int32_t i;
    int16_t u;
    int16_t v;
    /* Never referenced; retail still reserves its 8-byte stack slot. */
    int16_t unused[4];

    (void)unused;
    anim = EGSMemMalloc(12);
    table = EGSMemMalloc(count * 4);
    for (i = 0; i < count; i++) {
        u = frames[i * 2];
        v = frames[i * 2 + 1];
        table[i * 2] = u - ((u >> 6) << 6);
        table[i * 2 + 1] = v & 0xFF;
    }
    anim->frames = table;
    anim->count = count;
    anim->frame = rand() % count;
    anim->speed = rand() % 3 + 4;
    anim->timer = 0;
    *(uint32_t *)(*(uint8_t **)(billboard + 16) + 40) |= 0x10000000;
    *(SfBillboardAnimState **)(billboard + 24) = anim;
}


/* SF1 unit: demo_map_matches part 267 of 270 */
#ifdef SF_PS1_MATCHING
/* 0x800CB250, display camera creation. Adapted for US retail from the
 * team's draft and the permitted MrSapps/UnfilteredSyphon 76bbd940
 * EGSCameraCreate in egsdisp.c. See docs/UPSTREAM.md.
 * FORCED: asm_barrier for incoming parent, position, index and slot.
 * volatile keeps both index constraints. register_hint fixes position
 * in s2. spelled_arithmetic preserves the
 * signed halfword slot. offset_arithmetic uses the 244-byte camera
 * stride. dummy_argument reflects the ignored second argument of
 * EGSFrameCreate. */
int32_t EGSCameraCreate(SfFrame *parent, SfVector3 *posPtr, uint16_t dist, void *region, uint16_t priority,
                     uint8_t otShift, int32_t unused, void **out)
{
    typedef struct SfCcCamera {
        void *frame;
        uint16_t projection, flags;
        uint8_t priority, index, otShift, pad0B;
        void *region;
        uint8_t bgColor[3], pad13;
        int32_t id;
        uint8_t coord[80];
        SfMatrix32 view;
        void *viewCoord;
        void *anims, *sprites, *glines, *polys, *refAnim;
        uint8_t padA0[64];
        uint8_t ambient[3], padE3[13];
        uint8_t fogOn, padF1[3];
    } SfCcCamera;
    extern const SfMatrix32 GsIDMATRIX2;

    register SfVector3 *pos __asm__("$18");
    uint16_t id;
    SfCcCamera *camera;
    SfVector3 p;
    int32_t err, shifted, slot;

    (void)unused;
    /* Three empty clobbers move the incoming parent save ahead of the
     * stack argument loads. With two, the output pointer loads first. */
    __asm__("" : : : "$4");
    __asm__("" : : : "$4");
    __asm__("" : : : "$4");
    pos = posPtr;
    id = gCameraID++;
    __asm__ volatile("" : "=r"(id) : "0"(id));

    __asm__("" : "=r"(pos) : "0"(pos));
    shifted = (int32_t)((uint32_t)id << 16);
    slot = shifted >> 16;
    __asm__ volatile("" : "=r"(slot) : "0"(slot), "r"(shifted));
    camera = (SfCcCamera *)((uintptr_t)&gCameraArray + sizeof(SfCcCamera) * (uint32_t)slot);

    /* The matched allocator ignores argument two, which holds the
     * signed slot at the call site. It never follows this value. */
    err = EGSFrameCreate(&camera->frame, (void *)(uintptr_t)slot);
    if (err != 0) {
        return err;
    }
    camera->id = -1;
    camera->projection = dist;
    camera->priority = priority;
    camera->region = region;
    camera->index = id;
    camera->otShift = otShift;
    camera->flags = 0;
    camera->anims = 0;
    camera->sprites = 0;
    camera->glines = 0;
    camera->polys = 0;
    camera->refAnim = 0;
    camera->bgColor[0] = camera->bgColor[1] = camera->bgColor[2] = 0;
    camera->fogOn = 0;
    camera->ambient[0] = 0x80;
    camera->ambient[1] = 0x80;
    camera->ambient[2] = 0x80;
    /* Set up the view before placing its newly allocated frame. */
    camera->view = GsIDMATRIX2;
    GsInitCoordinate2(0, (uint32_t)(uintptr_t)camera->coord);
    camera->viewCoord = camera->coord;
    EGSFrameGetPosition((SfFrame *)camera->frame, parent, &p);
    p.word[0] += pos->word[0];
    p.word[1] += pos->word[1];
    p.word[2] += pos->word[2];
    EGSFrameSetPosition((SfFrame *)camera->frame, (SfAddress)(uintptr_t)parent, &p);
    *out = camera;
    return 0;
}
#endif


/* SF1 unit: egs_shape_ports part 2 of 3 */
/* 0x800CB424: same instruction shape as Syphon Filter 2 (SCUS-94451) EGSDisplayTransformWorldPointToScreen at 0x80015B6C. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (order). */
int32_t EGSDisplayTransformWorldPointToScreen(int32_t *world, void *camera_, int32_t *out)
{
    typedef struct { void *frame; uint16_t focal; } SfProjCam;
#ifdef SF_PS1_MATCHING
    extern uint32_t GetResolution_l(int16_t *w, int16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
#else
#define GetResolution_l(w, h) EGSDeviceGraphicsGetResolution((uint16_t *)(w), (uint16_t *)(h))
#endif
#ifdef SF_PS1_MATCHING
    extern int32_t GetMatrix_l(void *frame, void *relative, SfGteMatrix *m) __asm__("EGSFrameGetMatrix");
#else
#define GetMatrix_l(frame, relative, m) EGSFrameGetMatrix((SfAddress)(uintptr_t)(frame), (SfAddress)(uintptr_t)(relative), (uint32_t *)(uintptr_t)(m))
#endif
#ifdef SF_PS1_MATCHING
    extern int ReverseTransform_l(int32_t *point, SfGteMatrix *m, int32_t *out) __asm__("EGSGeometry_ReverseTransformPoint");
#else
#define ReverseTransform_l(point, m, out) EGSGeometry_ReverseTransformPoint((point), (m), (out))
#endif
#define camera ((SfProjCam *)camera_)
    SfGteMatrix m;
    int16_t w;
    int16_t h;
    int32_t v;

    GetResolution_l(&w, &h);
    GetMatrix_l(camera->frame, 0, &m);
    ReverseTransform_l(world, &m, out);
    if (w == 0 || out[2] == 0)
        return 7;
    out[0] = EGSMathFIXMul(*&v = EGSMathFIXDiv(out[0], out[2]), camera->focal);
    v = EGSMathFIXDiv(out[1], out[2]);
    v = v * (h << 2) / (w * 3);
    out[1] = EGSMathFIXMul(v, camera->focal);
    return 1;
#undef camera
#ifndef SF_PS1_MATCHING
#undef GetResolution_l
#undef GetMatrix_l
#undef ReverseTransform_l
#endif
}

/* 0x800CD790: same instruction shape as this executable EGSDisplayPointSourceOff at 0x800cd68c. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (order). */
uint32_t EGSDisplayFlashlightOff(uint32_t slot)
{
    uint32_t node;
    node = SF_POINT_CONTROL(slot)->node;
    if (!node)
        return 0;
    EGSListRemove(gFlashlightList, node);
    SF_POINT_CONTROL(slot)->node = 0;
    return 1;
}

/* 0x800CDB54: same instruction shape as Syphon Filter 2 (SCUS-94451) ssXAAttenuate at 0x800B2694. Retail name unknown. */
void EGSDisplaySetFrameInterval(uint32_t value)
{
    extern int16_t SfHalf_80116484;
    SfHalf_80116484 = value;
}


/* SF1 unit: display_reference */
#include "sf/recovered.h"
void EGSAnimSetReferenceAnim(uint32_t reference_animation)
{
    gCameraArray.reference_animation_9c=reference_animation;
}
SfDefaultCameraPrefix *EGSDisplayGetDefaultCamera(void)
{
    return &gCameraArray;
}
void EGSDisplayRegisterScrimModel(uint32_t model)
{
    gScrimModel=model;
}

/* SF1 unit: egs_setters_b part 1 of 12 */
#include "sf/recovered.h"

/* Retail MAIN display/device/memory setters and getters above 0x80088000 (main-b batch 12).
 * Several were located by compiling the matched SF2 sources with the SF1 toolchain and
 * searching SF1 retail (relocation-masked); all are written against SF1's own globals.
 * Names: SIPHON.MAP (functions; gCollideXZ, gFineCollideXZ, gFogInfo, gFrameRate,
 * gTerrainFog, gFlashEffect, gFlashIntensity, gCallbackArray, gSectorsCollidedArray,
 * gStaticChunkCurrent). gCollideY is the SF2 SYPHON.MAP name; gEGSDebugFlag and
 * gCallbacksInitialized are authored (statics without a map name). */

void EGSDisplaySetCollideXZ(int32_t collide, int32_t fine)
{
    gCollideXZ = collide;
    gFineCollideXZ = fine;
}

void EGSDisplaySetCollideY(int16_t collide)
{
    gCollideY = collide;
}

void EGSDisplayRegisterFogScrim(int32_t info)
{
    gFogInfo = info;
    gFrameRate = 1;
}

void EGSDisplaySetFrameRate(int32_t rate)
{
    gFrameRate = (uint8_t)rate;
}

void EGSDisplaySetTerrainFog(int32_t first, int32_t second)
{
    gTerrainFog = (second << 16) + (int16_t)first;
}

int32_t EGSDisplaySetFogDepth(uint8_t *display, int16_t start, int32_t depth)
{
    *(int16_t *)(display + 228) = start;
    *(int32_t *)(display + 232) = depth;
    return 0;
}

int32_t EGSDisplaySetAmbient(uint8_t *display, uint8_t red, uint8_t green, uint8_t blue)
{
    display[224] = red;
    display[225] = green;
    display[226] = blue;
    return 0;
}


/* SF1 unit: upstream_named_reuse part 27 of 30 */
uint32 EGSDisplayHAGetHipMotionArray(sint32 a1)
{
    uint32 block = SF_UPSTREAM_R32((uint32)a1 + 12u);
    sint32 tag = SF_UPSTREAM_RS32(block - 4u);
    if ((uint16)tag == 0xefefu)
    {
        uint32 header = block - (((tag >> 8) & 0xff00u) + ((uint32)tag >> 24));
        if (*SF_DRAFT_PTR(uint8, header) == 234u)
            return header + 4u;
    }
    return 0u;
}

sint32 EGSDisplayHAStop(sint32 a1, sint32 a2)
{
    uint32 callback, flags;
    sint32 payload = SF_UPSTREAM_HA_LOOKUP(a1, a2);
    if (!payload)
        return 45;
    if (SF_UPSTREAM_RS32((uint32)payload + 32u) < 0)
    {
        callback = SF_UPSTREAM_R32((uint32)payload + 28u);
        if (callback)
            SF_UPSTREAM_CALLBACK3(callback, (uint32)a1, 0x80000000u,
                SF_UPSTREAM_R32((uint32)payload + 36u));
    }
    SF_UPSTREAM_LIST_DETACH((uint32)a1 + 32u, SF_UPSTREAM_R32((uint32)payload));
    *SF_DRAFT_PTR(sint16, (uint32)payload + 4u) = -1;
    flags = SF_UPSTREAM_R32((uint32)payload + 8u);
    SF_UPSTREAM_W32((uint32)payload, 0u);
    SF_UPSTREAM_W32((uint32)payload + 44u, 0xffffffffu);
    SF_UPSTREAM_W32((uint32)payload + 8u, flags & 0xafffffffu);
    return 0;
}

sint32 EGSDisplayGetHA(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800CB6DCu, "SCUS_942.40");
    uint32 node = SF_UPSTREAM_R32((uint32)a1 + 32u);
    while (node)
    {
        uint32 payload = SF_UPSTREAM_R32(node);
        if (a2 < 0 || SF_UPSTREAM_RS16(payload + 4u) == a2)
            return (sint32)payload;
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}


/* SF1 unit: upstream_named_reuse part 5 of 30 */
sint32 EGSDisplayGetHAWithType(sint32 a1, sint32 a2)
{
    uint32 node, payload;
    FUNCTION_MARKER(0x800CB720u, "SCUS_942.40");
    node = SF_UPSTREAM_R32((uint32)a1 + 32u);
    while (node)
    {
        payload = SF_UPSTREAM_R32(node);
        if (a2 < 0 || SF_UPSTREAM_R32(payload + 40u) == (uint32)a2)
            return (sint32)payload;
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}


/* SF1 unit: egs_anim_b part 3 of 5 */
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


/* SF1 unit: frame */
#include "sf/recovered.h"

int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent)
{
    /* Reload node pointers between writes, as in the original. This also
     * preserves behavior when a node overlaps one of the frame headers. */
#ifdef SF_PS1_MATCHING
    ((SfFrameNode *)(uintptr_t)frame->node)->parent = (SfAddress)(uintptr_t)parent;
    ((SfFrameNode *)(uintptr_t)frame->node)->next_sibling =
        ((SfFrameNode *)(uintptr_t)parent->node)->first_child;
    ((SfFrameNode *)(uintptr_t)parent->node)->first_child = (SfAddress)(uintptr_t)frame;
#else
    const volatile SfFrame *frame_view = frame, *parent_view = parent;
    ((volatile SfFrameNode *)(uintptr_t)frame_view->node)->parent = (SfAddress)(uintptr_t)parent;
    ((volatile SfFrameNode *)(uintptr_t)frame_view->node)->next_sibling =
        ((const volatile SfFrameNode *)(uintptr_t)parent_view->node)->first_child;
    ((volatile SfFrameNode *)(uintptr_t)parent_view->node)->first_child = (SfAddress)(uintptr_t)frame;
#endif
    return 0;
}

/* SF1 unit: demo_map_matches part 160 of 270 */
/* 0x800CBF44: EGSAnimHMDLink (prototype SIPHON.MAP EGSAnimHMDLink (egsdisp.c); the name stays sub_ because existing callers declare it). HMD model link: binds the HMD data to the animation's model (flag 0x400000) and, for a single instance or an uncached multi-copy model, allocates the cache list and per-copy frame and rotation tables, creates one frame per HMD block from the block's rotation and translation, then links each frame to its parent block's frame or to the animation root. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EGSAnimHMDLink(uint8_t *anim, uint8_t *hmdData, void *anims, int32_t copies)
{
    typedef struct SfHlMtx { int16_t r[3][3]; int16_t pad; int32_t t[3]; } SfHlMtx;
    typedef struct SfHlCache { int32_t count; uint8_t *slots; } SfHlCache;
    typedef struct SfHlSlot { void *owner; void **frames; void *rot; int32_t pad0C[12]; } SfHlSlot;
    typedef struct SfHlHmd { int32_t pad00; int32_t blockCount; int32_t primWords; int32_t pad0C; SfHlCache *cache; } SfHlHmd;
    typedef struct SfHlBlock {
        int32_t size;
        int32_t pad04[3];
        uint16_t r[9];
        int16_t t[3];
        uint8_t pad28[16];
        int16_t parent;
        int16_t pad3A;
        void *frame;
    } SfHlBlock;
    typedef struct SfHlModel { uint8_t pad00[32]; void *info; uint8_t pad24[4]; uint32_t flags; void *anims; } SfHlModel;
    typedef struct SfHlAnim {
        uint8_t pad00[12];
        void *frame;
        SfHlModel *model;
        int32_t pad14;
        void **frames;
        int32_t pad1C;
        void *haList;
        void *rot;
    } SfHlAnim;
    extern void *SfHlAlloc(int32_t size) __asm__("sf_hog_open_malloc");
    extern void SfHlFrameCreate(void **out, void *node) __asm__("EGSFrameCreateWithNode");
    extern void SfHlFrameSetMatrix(void *frame, SfHlMtx *m) __asm__("EGSFrameSetMatrixParent");
    extern void SfHlFrameLink(void *frame, void *parent) __asm__("EGSFrameLinkParent");
    void *root = ((SfHlAnim *)anim)->frame;
    SfHlHmd *hmd = (SfHlHmd *)hmdData;
#define a ((SfHlAnim *)anim)
    SfHlMtx m;
    SfHlCache *cache;
    SfHlSlot *slots;
    SfHlSlot *slot;
    void **frames;
    SfHlBlock *blk;
    void *parent;
    int32_t i;
    int32_t j;

    a->model->info = hmd;
    a->model->flags |= 0x400000;
    a->frames = 0;
    a->rot = 0;
    if (copies == 0 || hmd->cache == 0) {
        cache = SfHlAlloc(8);
        slots = SfHlAlloc(copies * sizeof(SfHlSlot));
        if (copies != 0) {
            cache->count = copies;
            cache->slots = (uint8_t *)slots;
            hmd->cache = cache;
        }
        for (i = 0; copies != 0 ? i < copies : i <= 0; i++) {
            frames = SfHlAlloc(hmd->blockCount * 4);
            if (copies != 0) {
                slot = &slots[i];
                slot->owner = 0;
                slot->frames = frames;
                slot->rot = SfHlAlloc(hmd->blockCount * 8);
            } else {
                a->frames = frames;
                a->rot = SfHlAlloc(hmd->blockCount * 8);
            }
            blk = (SfHlBlock *)(hmd->primWords * 4 + (int32_t)hmd + 36);
            for (j = 0; j < hmd->blockCount; j++) {
                m.r[0][0] = blk->r[0];
                m.r[1][0] = blk->r[1];
                m.r[2][0] = blk->r[2];
                m.r[0][1] = blk->r[3];
                m.r[1][1] = blk->r[4];
                m.r[2][1] = blk->r[5];
                m.r[0][2] = blk->r[6];
                m.r[1][2] = blk->r[7];
                m.r[2][2] = blk->r[8];
                m.t[0] = blk->t[0];
                m.t[1] = blk->t[1];
                m.t[2] = blk->t[2];
                SfHlFrameCreate(&frames[j], 0);
                blk->frame = frames[j];
                SfHlFrameSetMatrix(frames[j], &m);
                blk = (SfHlBlock *)((int32_t)blk + blk->size);
            }
            blk = (SfHlBlock *)(hmd->primWords * 4 + (int32_t)hmd + 36);
            for (j = 0; j < hmd->blockCount; j++) {
                if (blk->parent >= 0) {
                    parent = frames[blk->parent];
                } else {
                    parent = root;
                }
                SfHlFrameLink(frames[j], parent);
                blk = (SfHlBlock *)((int32_t)blk + blk->size);
            }
        }
    } else {
        a->frames = 0;
        a->rot = 0;
    }
    a->model->anims = anims;
    a->haList = 0;
#undef a
}
#endif


/* SF1 unit: demo_map_matches part 46 of 270 */
/* 0x800CC47C: FinalizePointSources (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Finalizes the point light sources for the frame: binds each source to its animation frame, positions and sizes it from the collision radius, takes the model colour and offsets it along the model's facing, then terminates the list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FinalizePointSources(void)
{
    typedef struct SfFpsFrame { uint8_t pad00[20]; int32_t t[3]; } SfFpsFrame;
    typedef struct SfFpsModel { uint8_t pad00[28]; int32_t color; } SfFpsModel;
    typedef struct SfFpsAnim {
        uint8_t pad00[10]; uint8_t flags; uint8_t pad0B;
        SfFpsFrame *frame; SfFpsModel *model; uint8_t pad14[4];
        int16_t **matrix; uint8_t pad1C[12]; int32_t unk28;
    } SfFpsAnim;
    typedef struct SfFpsSource {
        uint8_t pad00[4]; SfFpsFrame *frame; SfFpsAnim *anim; int32_t color;
        int16_t pos[3]; int16_t radius; int32_t count; int32_t sum[3]; SfFpsAnim *anim2;
    } SfFpsSource;
    extern SfFpsSource sfFpsArray[] __asm__("gPointSourceArray");
    extern int32_t sfFpsCount __asm__("gPointSourceCount");
    extern int32_t sfFpsCollideXZ __asm__("gCollideXZ");
    extern void sfFpsInitFaceList(void) __asm__("EGSFastInitFaceList");
    SfGteVector v;
    SfFpsSource *ps;
    SfFpsAnim *a2;
    SfFpsAnim *a;
    int32_t *t;
    int32_t i;

    for (i = 0; i < sfFpsCount; i++) {
        ps = &sfFpsArray[i];
        a2 = ps->anim2;
        a = ps->anim;
        if (i != 1 && a2 == 0) {
            continue;
        }
        if (i == 1) {
            t = a->frame->t;
            a->unk28 = 0;
            a->flags |= 2;
            ps->frame = a->frame;
        } else {
            t = a2->frame->t;
            a2->unk28 = 0;
            a2->flags |= 2;
            ps->frame = a2->frame;
        }
        ps->color = 0;
        ps->pos[0] = t[0];
        ps->pos[1] = t[1] + ((i != 0) ? 0x80 : 0x28);
        ps->pos[2] = t[2];
        ps->count = 0;
        ps->sum[2] = 0;
        ps->sum[1] = 0;
        ps->sum[0] = 0;
        if (i != 1) {
            ps->radius = sfFpsCollideXZ;
            if (i != 0) {
                ps->radius = sfFpsCollideXZ - 0x8C;
            }
        } else {
            ps->radius = sfFpsCollideXZ + 0x40;
        }
        if (a2 != 0 && (a2->flags & 0x10)) {
            ps->color = a2->model->color;
            if (i != 0) {
                v.vx = (*a2->matrix)[2];
                v.vy = (*a2->matrix)[5];
                v.vz = (*a2->matrix)[8];
                v.vy = -v.vy;
                ps->pos[0] -= v.vx >> 5;
                ps->pos[2] -= v.vz >> 5;
            }
        }
    }
    sfFpsArray[sfFpsCount].frame = 0;
    sfFpsInitFaceList();
}
#endif


/* SF1 unit: egs_display_b part 3 of 5 */
void EGSFastInitFaceList(void)
{
    gFaceCache = gFaceList;
    EGSFaceListInit(gFaceList, 150);
}


/* SF1 unit: text_display_state part 2 of 3 */
uint32_t EGSDisplayRegisterFaceCollisionAnim(uint32_t animation_word)
{
    gPointSourceCount=1;
    sf_face_collision_animation_a[0]=animation_word;
    sf_face_collision_animation_b[0]=animation_word;
    return 1;
}


/* SF1 unit: egs_setters_b part 3 of 12 */
void EGSDisplaySetFlashTime(int32_t time)
{
    gFlashEffect = time;
    gFlashIntensity[0] = 120;
}

void EGSDisplayFlashEffect(int32_t time, int32_t intensity)
{
    gFlashEffect = time;
    gFlashIntensity[0] = intensity;
}

void EGSDisplayRedFlashEffect(void)
{
}


/* SF1 unit: egs_misc_b part 7 of 28 */
int32_t EGSDisplayStartTextureAnimation(SfTextureAnimation *animation)
{
    if (animation != 0) {
        animation->node = EGSListAdd(gTextureAnimationList, (uint32_t)(uintptr_t)animation);
        return 1;
    }
    return 0;
}


/* SF1 unit: counterpart_matches part 22 of 128 */
/* 0x800CCABC: EGSDisplayStopLevel (prototype MAP name). Clears per-level
   display lists and state, then flushes the three cameras. */
void EGSDisplayStopLevel(void)
{
    typedef struct SfStopLevelCamera {
        uint8_t head[6];
        uint16_t flags_6;
        uint8_t mid[0x9C - 8];
        int32_t word_9c;
        uint8_t tail[244 - 0xA0];
    } SfStopLevelCamera;
#ifdef SF_PS1_MATCHING
    extern SfStopLevelCamera sfStopLevelCameras[] __asm__("SfData_8012D698");
#define SF_STOP_CAMERAS sfStopLevelCameras
    extern int32_t sfStopTexAnimHead __asm__("gTextureAnimationList");
    extern int32_t sfStopFlashlightHead __asm__("gFlashlightList");
    extern int32_t sfStopPointSourceHead __asm__("gPointSourceList");
#define SF_STOP_TEXANIM sfStopTexAnimHead
#define SF_STOP_FLASHLIGHT sfStopFlashlightHead
#define SF_STOP_POINTSOURCE sfStopPointSourceHead
#else
    extern void *sf_host_display_cameras(void);
#define SF_STOP_CAMERAS ((SfStopLevelCamera *)sf_host_display_cameras())
#define SF_STOP_TEXANIM gTextureAnimationList[0]
#define SF_STOP_FLASHLIGHT gFlashlightList[0]
#define SF_STOP_POINTSOURCE gPointSourceList[0]
#endif
    int32_t i;

    gFrameRate = 0;
    SF_STOP_TEXANIM = 0;
    SF_STOP_CAMERAS[0].word_9c = 0;
    SF_STOP_FLASHLIGHT = 0;
    SF_STOP_POINTSOURCE = 0;
    gFlashEffect = 0;
    SF_STOP_CAMERAS[0].flags_6 &= 0xFF2E;
    for (i = 0; i < 3; i++) {
        EGSDisplayFlushCamera((SfDisplayView *)&SF_STOP_CAMERAS[i]);
    }
    EGSDisplayFadeClear();
#undef SF_STOP_CAMERAS
#undef SF_STOP_TEXANIM
#undef SF_STOP_FLASHLIGHT
#undef SF_STOP_POINTSOURCE
}


/* SF1 unit: egs_misc_b part 5 of 28 */
void EGSAnimGunFlash2(SfGunFlashOwner *owner, int32_t a1, uint32_t color)
{
    EGSAnimGunFlash(owner, a1, color);
    owner->flash_10[7] = color & 0xFFFFFF;
}

int32_t EGSAnimOnScreen(SfAnim *anim)
{
    GsSetProjection(*(uint16_t *)gCameraArray.opaque_04);
    EGSDisplaySetupGTE((void *)(uintptr_t)anim->frame);
    return EGSDisplayOnScreen(8192, 240);
}

int32_t EGSDisplayGetAnimSector(uint32_t anim)
{
    SfHMDSector *sector = (SfHMDSector *)(uintptr_t)EGSDisplayGetHMDSector(anim);

    if (sector == 0)
        return -1;
    if (sector->active_00 == 0)
        return -1;
    return sector->model_10->sector_20[1];
}


/* SF1 unit: upstream_named_reuse part 13 of 30 */
void EGSDisplayPointSourceFrame(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800CD61Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(_DWORD, (a1 + 4)) = a2;
}

void EGSDisplayFlashlightFrame(sint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800CD710u, "SCUS_942.40");
    *SF_DRAFT_PTR(_DWORD, (a1 + 4)) = (uint8)a3 != 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 8)) = a2;
}

sint32 EGSDisplayGetPointSector(uint32 a1)
{
    FUNCTION_MARKER(0x800CCCD4u, "SCUS_942.40");
    const sint32 *position = SF_DRAFT_PTR(sint32, a1);
    uint32 node = SF_UPSTREAM_R32(SF_UPSTREAM_SECTOR_LIST_HEAD_ADDR);
    while (node != 0u)
    {
        uint32 object = SF_UPSTREAM_R32(node);
        uint32 region = SF_UPSTREAM_R32(object + 16u);
        if ((SF_UPSTREAM_R32(region + 40u) & 0x1000000u) != 0u)
        {
            sint32 type = SF_UPSTREAM_RS16(SF_UPSTREAM_R32(region + 32u) + 2u);
            if (type != -1 && type != 240)
            {
                sint32 x = position[0];
                if (SF_UPSTREAM_RS32(region) < x && x < SF_UPSTREAM_RS32(region + 16u))
                {
                    sint32 z = position[2];
                    if (SF_UPSTREAM_RS32(region + 8u) < z && z < SF_UPSTREAM_RS32(region + 24u))
                        return (sint32)object;
                }
            }
        }
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}


/* SF1 unit: claude_main_r4 part 12 of 19 */
/* 0x800CCDD0: EGSDisplayRegisterDamage (prototype MAP name; UnfilteredSyphon egsdisp.c). Takes the next of the 60 damage decals (wrapping gDamagePolyPtr, re-initialising the pool when the D_80116514 flag is set), stores owner, UVs and CLUT/tpage of the texture, and builds the decal quad around the hit position from two normalised cross products of the direction and the surface normal (scaled by 1/512, or 1/256 for owner 666). The px term is kept in a temporary as retail orders the or of 0x80 there. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSDisplayRegisterDamage(void *posPtr, void *dirPtr, void *normalPtr, void *texPtr, void *ownerPtr)
{
    typedef struct SfRdPoly {
        SfGteSVector v[4];
        int32_t active;
        void *owner;
        int32_t uv[4];
    } SfRdPoly;
    typedef struct SfRdTex {
        uint8_t pad00[16];
        uint16_t px;
        uint16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        int16_t cy;
    } SfRdTex;
    extern int32_t sfRdPtr __asm__("gDamagePolyPtr");
    extern SfRdPoly sfRdPolys[] __asm__("gDamagePolys");
    extern uint8_t D_80116514;
#define pos ((SfGteVector *)posPtr)
#define dir ((SfGteVector *)dirPtr)
#define normal ((SfGteVector *)normalPtr)
#define tex ((SfRdTex *)texPtr)
#define ownerId ((int32_t)ownerPtr)
    SfGteVector a;
    SfGteVector b;
    SfRdPoly *d;
    int32_t shift;
    int32_t u;
    int32_t w;
    uint16_t py;
    int16_t h;
    int32_t v;
    int32_t t;
    int32_t x;
    int32_t s;
    int32_t tp;

    d = &sfRdPolys[sfRdPtr++];
    shift = 9;
    u = tex->px & 0x3F;
    w = tex->pw * 2 - 1;
    py = tex->py;
    h = tex->ph - 1;
    if (ownerId == 666) {
        shift = 8;
    }
    if (D_80116514) {
        InitDamagePolys();
        D_80116514 = 0;
    }
    if (sfRdPtr == 60) {
        sfRdPtr = 0;
    }
    d->active = 1;
    d->owner = ownerPtr;
    t = ((tex->cy << 6) | ((tex->cx >> 4) & 0x3F)) << 16;
    v = py & 0xFF;
    d->uv[0] = t + (v << 8) + u * 2;
    x = ((v + h) << 8) + u * 2;
    tp = ((tex->px & 0x3FF) >> 6) | 0x80;
    s = ((((py >> 4) & 0x10) | tp | ((py & 0x200) * 4)) << 16) + (v << 8) + u * 2
        + (int16_t)w;
    d->uv[2] = x;
    d->uv[3] = x + (int16_t)w;
    d->uv[1] = s;
    OuterProduct12(dir, normal, &a);
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        OuterProduct12(dir, pos, &a);
    }
    GTEMath_VectorNormal((uint32_t)&a, (uint32_t)&a);
    OuterProduct12(&a, dir, &b);
    GTEMath_VectorNormal((uint32_t)&b, (uint32_t)&b);
    a.vx >>= shift;
    a.vy >>= shift;
    a.vz >>= shift;
    b.vx >>= shift;
    b.vy >>= shift;
    b.vz >>= shift;
    d->v[0].vx = pos->vx - a.vx + b.vx;
    d->v[0].vy = -(pos->vy - a.vy + b.vy);
    d->v[0].vz = pos->vz - a.vz + b.vz;
    d->v[1].vx = pos->vx + a.vx + b.vx;
    d->v[1].vy = -(pos->vy + a.vy + b.vy);
    d->v[1].vz = pos->vz + a.vz + b.vz;
    d->v[2].vx = pos->vx + a.vx - b.vx;
    d->v[2].vy = -(pos->vy + a.vy - b.vy);
    d->v[2].vz = pos->vz + a.vz - b.vz;
    d->v[3].vx = pos->vx - a.vx - b.vx;
    d->v[3].vy = -(pos->vy - a.vy - b.vy);
    d->v[3].vz = pos->vz - a.vz - b.vz;
#undef pos
#undef dir
#undef normal
#undef tex
#undef ownerId
}
#endif


/* SF1 unit: egs_anim_b part 5 of 5 */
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

/* SF1 unit: claude_main_r4 part 8 of 19 */
/* 0x800CD35C: EGSDisplaySetAlternateViewpoint (prototype MAP name; UnfilteredSyphon egsdisp.c). Mirrors the given matrix (negating its x and z columns), installs it as the alternate view coordinate (SfData_8013C5D8, view SfData_801311F0), stores the resulting world-screen matrix in SfData_8012DB60, then restores the matrix and stores the second world-screen matrix in SfData_8012FD48, resetting the GTE to the identity each time. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSDisplaySetAlternateViewpoint(uint8_t *matrix)
{
    typedef struct SfAvCoord {
        uint32_t flg;
        SfGteMatrix coord;
    } SfAvCoord;
    extern SfAvCoord SfData_8013C5D8;
    extern uint8_t SfData_801311F0[];
    extern SfGteMatrix SfData_8012FD48;
    extern SfGteMatrix SfData_8012DB60;
    extern SfGteMatrix GsWSMATRIX;
    SfGteMatrix *m = (SfGteMatrix *)matrix;

    SfData_8013C5D8.flg = 0;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    SfData_8013C5D8.flg = 0; /* PAL clears the flag again before each copy */
#endif
    SfData_8013C5D8.coord = *m;
    GsSetView2(SfData_801311F0);
    EGSDisplaySetupGTE(&gEGSIdentityMatrix);
    SfData_8012DB60 = GsWSMATRIX;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    SfData_8013C5D8.flg = 0; /* PAL clears the flag again before each copy */
#endif
    SfData_8013C5D8.coord = *m;
    GsSetView2(SfData_801311F0);
    SfData_8012FD48 = GsWSMATRIX;
    EGSDisplaySetupGTE(&gEGSIdentityMatrix);
}
#endif


/* SF1 unit: point_source_control */
#include "sf/recovered.h"

uint32_t EGSDisplayPointSourceOn(uint32_t slot)
{
    uint32_t node;
    if (SF_POINT_CONTROL(slot)->node || !SF_POINT_CONTROL(slot)->frame)
        return 0;
    node = EGSListAdd(gPointSourceList, slot);
    SF_POINT_CONTROL(slot)->node = node;
    return 1;
}

uint32_t EGSDisplayPointSourceOff(uint32_t slot)
{
    uint32_t node;
    node = SF_POINT_CONTROL(slot)->node;
    if (!node)
        return 0;
    EGSListRemove(gPointSourceList, node);
    SF_POINT_CONTROL(slot)->node = 0;
    return 1;
}

/* SF1 unit: counterpart_letterbox */
/* Kept apart from counterpart_matches.c: its block-scope camera-record view
   would conflict with iEGSDisplayFromLetterbox's in one translation unit. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#endif

/* 0x800CD90C */
void iEGSDisplayToLetterbox(void (*callback)(void))
{
    typedef struct SfLetterboxCamera {
        uint8_t unknown_00[12];
        int16_t *rect;
        uint8_t unknown_10[228];
    } SfLetterboxCamera;
    extern SfLetterboxCamera SfData_8012D698[];
    uint8_t pending;
    int32_t i;
    int16_t *rect;

    pending = 0;
    for (i = 0; i < 3; i++) {
        rect = SfData_8012D698[i].rect;
        if (callback == 0) {
            while (rect[3] > SF_LETTERBOX_HEIGHT) {
                rect[3] -= 4;
                rect[1] += 2;
            }
        } else if (rect[3] > SF_LETTERBOX_HEIGHT) {
            pending = 1;
            rect[3] -= 4;
            rect[1] += 2;
        }
    }
    if (callback != 0) {
        if (pending) {
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayToLetterbox, 2, (uint32_t)(uintptr_t)callback);
        } else {
            callback();
        }
    }
}

/* SF1 unit: demo_map_matches part 109 of 270 */
/* 0x800CDBC8: EGSDisplayFogPrimColor (authored name; already bound under this name for its callers). Depth-fogs a primitive colour: when gFogFlag is set and the depth lies past the near fog distance from gTerrainFog, scales the RGB bytes at +20..+22 by the remaining distance to the far fog plane (clearing them at or beyond it). Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void EGSDisplayFogPrimColor(uint8_t *prim, int32_t depth)
{
    extern int32_t gFogFlag;
    int32_t fogNear = gTerrainFog & 0xFFFF;
    int32_t shift = (gTerrainFog >> 16) - 1;
    int32_t fogFar = fogNear + ((0x1000 - fogNear) >> shift);
    int32_t range = fogFar - fogNear;
    int32_t r, g, b;
    int32_t dist;

    if (gFogFlag != 0 && fogNear < depth) {
        dist = fogFar - depth;
        if (depth >= fogFar) {
            prim[20] = prim[21] = prim[22] = 0;
        } else {
            r = prim[20] * dist / range;
            g = prim[21] * dist / range;
            b = prim[22] * dist / range;
            prim[20] = r;
            prim[21] = g;
            prim[22] = b;
        }
    }
}
#endif


/* SF1 unit: egs_ports_b part 10 of 10 */
void BillboardAnimate(uint8_t *billboard)
{
    SfBillboardAnim *anim = *(SfBillboardAnim **)(billboard + 24);
    uint8_t *poly;
    int16_t *uv;
    int32_t u;
    int32_t v;

    if (!anim->delay)
        return;
    if (dTicks[0] < anim->last + anim->delay)
        return;
    anim->last = dTicks[0];
    poly = *(uint8_t **)(*(uint8_t **)(billboard + 16) + 32);
    uv = &anim->uv[anim->frame++ * 2];
    u = uv[0] << 1;
    v = uv[1];
    *(int32_t *)(poly + 40) = ((v + 31) << 8) + u + 31;
    *(int32_t *)(poly + 68) = (v << 8) + u;
    *(int32_t *)(poly + 32) = (*(int16_t *)(poly + 34) << 16) + ((v + 31) << 8) + u;
    *(int32_t *)(poly + 36) = (*(int16_t *)(poly + 38) << 16) + (v << 8) + u;
    *(int32_t *)(poly + 60) = (*(int16_t *)(poly + 62) << 16) + (v << 8) + u + 31;
    *(int32_t *)(poly + 64) = (*(int16_t *)(poly + 66) << 16) + ((v + 31) << 8) + u + 31;
    if (anim->frame == anim->count)
        anim->frame = 0;
}

/* SF1 unit: claude_main_r7_forced part 2 of 10 */
/* 0x800CF77C: EGSDisplayCalculateHMDTerrainLighting (prototype MAP name; UnfilteredSyphon egsdisp.c). Accumulates EGSDisplayPointColor over the sector models of a list whose x/z bounds contain the animation position and stores the averaged colour times 16 (450 grey when none). --expand-div for the checked divisions. FORCED (asm_barrier, shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSDisplayCalculateHMDTerrainLighting(void *list, uint8_t *animPtr, int16_t *out)
{
    typedef struct SfTlAccum {
        uint8_t pad00[16];
        int16_t pos[3];
        int16_t pad16;
        int32_t count;
        int32_t sum[3];
    } SfTlAccum;
    typedef struct SfTlModel {
        int32_t min[4];
        int32_t max[4];
        void *info;
        uint8_t pad24[4];
        uint32_t flags;
    } SfTlModel;
    typedef struct SfTlFrame {
        uint8_t pad00[20];
        int32_t t[3];
    } SfTlFrame;
    typedef struct SfTlAnim {
        uint8_t pad00[12];
        SfTlFrame *frame;
        SfTlModel *model;
    } SfTlAnim;
    typedef struct SfTlNode {
        SfTlAnim *data;
        uint8_t pad04[4];
        struct SfTlNode *next;
    } SfTlNode;
    extern void EGSDisplayPointColor(void *info, SfTlAccum *acc);
#define anim ((SfTlAnim *)animPtr)
    SfTlAccum acc;
    /* FORCED: unused is never referenced; it only gives the 104-byte frame retail reserves (8 dead bytes below p).
       The empty asm that uses ret below keeps the cleared result live in s2 as retail does. Without both the frame
       is 96 bytes and s2 is not kept (best natural result 0/132, every stack offset shifted). */
    int16_t unused[4];
    int32_t p[4];
    SfTlModel *model;
    SfTlFrame *frame;
    int32_t count;
    int32_t ret;

    frame = anim->frame;
    acc.pos[0] = frame->t[0];
    acc.pos[1] = frame->t[1];
    acc.pos[2] = frame->t[2];
    acc.count = acc.sum[0] = acc.sum[1] = acc.sum[2] = 0;
    EGSFrameGetPosition((const SfFrame *)anim->frame, 0, (SfVector3 *)p);
    ret = 0;
    for (; list != 0; list = ((SfTlNode *)list)->next) {
        ret = 0;
        model = ((SfTlNode *)list)->data->model;
        if ((model->flags & 0x1000000) && p[0] > model->min[0] && p[0] < model->max[0] && p[2] > model->min[2]
            && p[2] < model->max[2]) {
            EGSDisplayPointColor(model->info, &acc);
        }
    }
    count = acc.count;
    if (count != 0) {
        out[0] = acc.sum[0] / count * 16;
        out[1] = acc.sum[1] / count * 16;
        out[2] = acc.sum[2] / count * 16;
        __asm__("" : : "r"(ret));
        return 0;
    }
    out[0] = out[1] = out[2] = 450;
    return 0;
#undef anim
}
#endif


/* SF1 unit: display_get_hmd_sector */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

int32_t EGSDisplayGetHMDSector(uint32_t hmd)
{
    uint32_t position[3];
    position[0] = *SF_DRAFT_PTR(uint32_t,
        *SF_DRAFT_PTR(uint32_t, hmd + 12u) + 20u);
    position[1] = *SF_DRAFT_PTR(uint32_t,
        *SF_DRAFT_PTR(uint32_t, hmd + 12u) + 24u);
    position[2] = *SF_DRAFT_PTR(uint32_t,
        *SF_DRAFT_PTR(uint32_t, hmd + 12u) + 28u);
    position[1] = 0u - position[1];
    return EGSDisplayGetPointSector(SF_UPSTREAM_GUEST_ADDRESS(position));
}

/* SF1 unit: claude_main_r5 part 16 of 17 */
/* 0x800CF9E8: EGSDisplayHMDInActiveSector (prototype MAP name, shape 1.000; UnfilteredSyphon egsdisp.c). True when the HMD's sector (EGSDisplayGetHMDSector) exists and its first node is set. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSDisplayHMDInActiveSector(uint32_t hmd)
{
    int32_t *sector = (int32_t *)(uintptr_t)EGSDisplayGetHMDSector(hmd);

    if (sector != 0 && *sector != 0)
        return 1;
    return 0;
}
#endif


/* SF1 unit: counterpart_matches part 42 of 128 */
/* 0x800CFA70: EGSDisplayHAInterpolate (prototype MAP name). Advances a hierarchical animation by the given step count while keeping
   the displayed pose, then swaps saved and current poses and rewinds. */
void EGSDisplayHAInterpolate(void *anim_pointer, void *motion_pointer, int32_t steps)
{
    typedef struct { int16_t value[4]; } SfHaPose;
    typedef struct { uint8_t opaque00[4]; int32_t part_count; } SfHaModelInfo;
    typedef struct { uint8_t opaque00[32]; SfHaModelInfo *info; } SfHaModel;
    typedef struct {
        uint8_t opaque00[16];
        SfHaModel *model;
        uint8_t opaque14[16];
        SfHaPose *pose;
    } SfHaAnim;
    typedef struct {
        uint8_t opaque00[8];
        uint32_t flags;
        uint32_t start;
        uint32_t cursor;
        int32_t frame;
        uint8_t opaque18[28];
        SfHaPose saved[1];
    } SfHaMotion;
    SfHaAnim *anim = anim_pointer;
#define motion ((SfHaMotion *)motion_pointer)
    int32_t parts = anim->model->info->part_count;
    int32_t i;
    SfHaPose swap;

    for (i = 0; i < parts; i++)
        motion->saved[i] = anim->pose[i];
    for (i = 0; i < steps; i++)
        EGSDisplayHAnimate((uint8_t *)anim_pointer, (uint8_t *)motion_pointer, 0);
    for (i = 0; i < parts; i++) {
        swap = anim->pose[i];
        anim->pose[i] = motion->saved[i];
        motion->saved[i] = swap;
    }
    motion->frame = 1;
    motion->cursor = motion->start;
    motion->flags |= steps + 0x20000000;
}
#undef motion

/* 0x800CFBFC: EGSDisplayHADoneCallback (prototype MAP name). Stores the hierarchical-animation completion callback. */
void EGSDisplayHADoneCallback(uint32_t callback)
{
    gHADoneCallback = callback;
}

/* SF1 unit: terrain_sort */
#include "sf/recovered.h"
#include "sf/psx_inline.h"
/* 0x800D3100: sub_800D3100 (counterpart of the prototype SIPHON.MAP SortEMDs, egsdisp.c; inventory name kept
 * because iEGSDisplaySort declares it). Sorts the terrain sectors of one camera: works out the fog limits,
 * finds the sector under the camera, then for every visible sector loads its matrix, picks the
 * flashlight, flash, infrared and stream lighting modes and draws the primary or alternate mesh into the
 * view's order table. The sector under the camera is drawn 72 bytes deeper in the table when it lies in a
 * different terrain group. Afterwards the animated lights of up to 24 drawn sectors run every other frame.
 * Reconstructed from US retail; the prototype map gave the name and module.
 * FORCED: register_hint pins near fog to s0 and the shift results, raw flags and camera height to v0,
 * the view offset to a0 and the fog limit to a1. asm_barrier keeps the camera and chain inputs, the
 * chain pointer, the old count and transform, the widened fog and the negated height live where retail
 * keeps them. volatile repeats the camera frame, sector flag and frame translation reads from memory as
 * retail does. offset_arithmetic
 * spells the view offset as view * 20 in three steps. shaping_local adds extra, mag and test.
 * duplicate_alias reads gOtbl through the typed local alias orders. srav_asm is SF_SRAV at the two
 * owner-approved sites 0x800D3170 and 0x800D32AC. PS1-only: host builds never compile this body. */
#ifdef SF_PS1_MATCHING
void sub_800D3100(void *camera_input, void *chain_input, int32_t view)
{
    typedef struct { int32_t x, y, z; } Vector;
    typedef struct {
        int16_t basis[10];
        Vector translation;
    } CameraFrame;
    typedef struct {
        CameraFrame *frame;
        uint8_t reserved4[2];
        uint16_t flags;
        uint8_t reserved8;
        uint8_t alternate;
        uint8_t reserved10[146];
        const uint32_t *mask;
        uint16_t reserved160;
        uint16_t count;
    } Camera;
    typedef struct {
        uint8_t reserved[32];
        uint16_t *primary;
        uint16_t *alternate;
        uint32_t flags;
    } Terrain;
    typedef struct {
        uint8_t reserved8[8];
        uint8_t flags8;
        uint8_t reserved9;
        uint8_t flags10;
        uint8_t reserved11;
        SfMatrix32 *matrix;
        Terrain *terrain;
    } Mesh;
    typedef struct Link {
        Mesh *mesh;
        uint8_t reserved4[4];
        struct Link *next;
    } Link;
    /* One 20-byte order-table record per view; order is the current insertion point. */
    typedef struct { uint32_t length; uintptr_t order; uint32_t reserved[3]; } ViewOrder;
    extern ViewOrder orders[] __asm__("gOtbl");
    extern int32_t gTerrainFog, gFogFlag; extern long D_80116454;
    extern int32_t gFlashEffect, SfWord_80116448;
    extern uint16_t SfStreamFlags;
    extern Mesh *SfWord_80116070;

    extern uint32_t SfWord_80116928, SfWord_80116AE0;
    extern long D_80116560;
    extern long D_8011655C; extern uint8_t gGabeInCamera;
    extern void SortDamage(int32_t);
    extern void iegsDisplay_800D39D8(SfMatrix32 *);
    extern int32_t EGSDisplaySectorOnScreen(Terrain *);
    extern void iegsDisplay_800D40A4(uint16_t *, uint32_t, uintptr_t, Mesh *);
    extern void EGSDisplayRunAnimatedLights(uint16_t *);
    Camera *camera = camera_input;
    Link *chain = chain_input;
    enum { LIGHT_LIMIT = 24 };
    uint16_t *lights[LIGHT_LIMIT + 1];
    int32_t light_count;
    uint8_t setup_pending;
    /* Low half: near fog distance. High half: fog falloff shift plus one (EGSDisplaySetTerrainFog). */
    int32_t packed_fog = gTerrainFog;
    register int32_t near __asm__("$16") = (uint16_t)packed_fog;
    int32_t fog = near;
    int32_t shift; int32_t wide_fog, world_x, world_z;
    register int32_t distance __asm__("$2");
    uintptr_t base_order;
    uint32_t camera_flags, point_flags;
    int32_t bias;

    Vector point;
    Mesh *point_sector;


    __asm__("" : "=r"(camera), "=r"(chain) : "0"(camera), "1"(chain));

    setup_pending = 1;
    if (camera->alternate) {
        int32_t extra;  extra = near >> 3;
        fog = near + extra;
    }
    /* Porting note: a zero high half (Museum and Museum2, from the SortGs fog analysis) makes the count -1.
     * PS1 SRAV uses only its low five bits, so retail shifts by 31. Shifting by -1 in C is undefined;
     * SF_SRAV keeps the hardware result. A port needs (shift & 31). */
    shift = (packed_fog >> 16) - 1;

    {register int32_t scaled __asm__("$2"); SF_SRAV(scaled, 4096 - fog, shift); scaled = fog + scaled; light_count = 0;     __asm__ volatile("" : : "r"(scaled)); wide_fog = scaled;}
    { uint32_t sector_mask = 0x20000u;
    {
    Mesh *owner = SfWord_80116070;
    CameraFrame *f = ((volatile Camera *)camera)->frame;
    register uint32_t bits __asm__("$2") = ((volatile Terrain *)owner->terrain)->flags;
    bits &= sector_mask; camera_flags = bits;
    /* The raw flag register is reused for the frame Z, as in retail. */
    bits = (uint32_t)((volatile CameraFrame *)f)->translation.z; world_z = (int32_t)bits; world_x = ((volatile CameraFrame *)f)->translation.x;
    {     register uint32_t offset __asm__("$4") = (uint32_t)view << 2; offset += (uint32_t)view; offset <<= 2;     { base_order = *(uintptr_t *)((uintptr_t)&orders[0].order + offset); } }
    }
    /* Camera X/Z packed into the last scratchpad word. */
    *(uint32_t *)0x1f8003fcu = (uint32_t)world_x + ((uint32_t)world_z << 16);
    point.x = world_x;
    point.y = (*(CameraFrame *volatile *)&camera->frame)->translation.y;
    point.z = (*(CameraFrame *volatile *)&camera->frame)->translation.z;
    point.y = 0u - (uint32_t)point.y;
    point_sector = (Mesh *)(uintptr_t)EGSDisplayGetPointSector((uintptr_t)&point);
    /* 666 marks "no sector under the camera". */
    point_flags = point_sector ? point_sector->terrain->flags & sector_mask : 666; }
    if (camera->alternate || (camera->mask && !*camera->mask) || (camera->flags & 16) || (SfStreamFlags & 1)) gGabeInCamera = 0; else gGabeInCamera = 1;
    { register int32_t limit __asm__("$5"); if (gFogFlag) {register int32_t scaled __asm__("$2"); SF_SRAV(scaled, 4096 - fog, shift); limit = fog + scaled;} else limit = 0x2000;

    point.x = camera->frame->basis[2];
    D_80116454 = limit; }
    point.y = camera->frame->basis[5];
    wide_fog += wide_fog >> 1;
    point.z = camera->frame->basis[8];

    {
    point.y=-point.y;
    __asm__("" : "=r"(distance) : "0"(point.y));
    }
    /* The basis entry is a signed 16-bit value, so the magnitude cannot overflow. */
    { int32_t mag;mag=__builtin_abs(distance);
    bias = mag > 2500 ? 2048 : mag > 1800 ? 768 : 256; }
    if (!camera->alternate) {
        SfWord_80116AE0 = 0;
        SfWord_80116928 = 0;
        D_80116560 = (long)((uint32_t)D_80116560 + 1u);
        if (gFlashEffect > 0) {
            --gFlashEffect;
        }
    }
    for (; chain; chain = chain->next) {
        Mesh *mesh = chain->mesh;
        Terrain *terrain = mesh->terrain;
        uint32_t mode;
        uint8_t identity; SfMatrix32 *transform;
        uint8_t on_screen;
        uint16_t *mesh_data;

        __asm__ volatile("" : : "r"(chain), "r"(chain));
        if (!(terrain->flags & 0x1000000u) || (mesh->flags8 & 8)) {
            continue;
        }
        mode = bias;
        {
            uint16_t old_count = camera->count;
            transform = mesh->matrix;
            __asm__("" : : "r"(old_count),"r"(transform));
            ((unsigned char *)&D_8011655C)[1] = 0;
            camera->count = old_count + 1;
        }
        identity = transform == &gEGSIdentityMatrix;
        if (!identity || *gFlashlightList || setup_pending || gFlashEffect > 0) {
            if (setup_pending) {
                EGSDisplaySetupGTE(&gEGSIdentityMatrix);
                SortDamage(view);
                setup_pending = 0;
            }
            iegsDisplay_800D39D8(mesh->matrix);
            if (*gFlashlightList) {
                mode |= 0x80000000u;
            }
            if (gFlashEffect > 0) {
                mode |= 0x40000000u;
            }
        }
        if (camera->flags & 16) {
            mode = 0x200000c8u;
        }
        if (terrain->flags & 0x200000u) {
            gFogFlag = 0x3fff;
            D_80116454 = 0x2000;
        }
        if (camera->flags & 128) {
            if ((int16_t)terrain->primary[1] == 240) {
                continue;
            }
            gFogFlag = 329728;
            mode |= 0x10000000u;
            D_80116454 = 1000;
        }
        if (!camera->alternate && (SfStreamFlags & 1)) {
            gFogFlag = 262400;
            mode |= 0x10000000u;
            D_80116454 = 730;
        }
        iegsDisplay_800D39D8(mesh->matrix);
        if (!identity) {
            mode = (mode & 0xffff0000u) | (2u * (uint16_t)mode);
            { int32_t test;
            if (mesh->flags10 & 32) test = 1; else test = EGSDisplayOnScreen(8000, 200);
            if (test) goto visible;
            continue;
            }
        } else {
            if (point_flags == camera_flags && point_flags != 666 &&
                point_flags != (terrain->flags & 0x20000u)) {
                orders[view].order = base_order + 72;
                ((unsigned char *)&D_8011655C)[1] = 18;
            }
        }
visible:
        if (light_count < LIGHT_LIMIT) {
            lights[light_count++] = terrain->primary;
        }
        on_screen = SfWord_80116448 >= 9 && EGSDisplaySectorOnScreen(terrain);
        mesh_data = (mesh->flags10 & 4) ? terrain->alternate : terrain->primary;
        iegsDisplay_800D40A4(mesh_data, mode, on_screen ? orders[view].order : 0, mesh);
        orders[view].order = base_order;
        if (terrain->flags & 0x200000u) {
            D_80116454 = wide_fog;
            gFogFlag = gTerrainFog;
        }
        if (!identity) {
            iegsDisplay_800D39D8(&gEGSIdentityMatrix);
        }
    }
    if (!camera->alternate && (D_80116560 & 1)) {
        int32_t i;
        for (i = 0; i < light_count; ++i) {
            EGSDisplayRunAnimatedLights(lights[i]);
        }
    }
}
#endif


/* SF1 unit: sort_gs */
#include "sf/recovered.h"
#include "sf/psx_inline.h"
/* 0x800CDE88: sub_800CDE88 (counterpart of the prototype SIPHON.MAP SortGs, egsdisp.c; inventory name kept
 * because iEGSDisplaySort declares it). Sorts the animated objects of one camera into the view's order
 * table. It works out the fog limits and the sector under the camera, builds the billboard rotation
 * when the camera has objects, then for each drawable object picks a culling radius, adds the
 * flashlight cones, sets the GTE background colour for infrared, terrain lighting, fog or attachment
 * light, adjusts the depth bias and draws it as an HMD or GMD model.
 * Reconstructed from US retail by the SF1 matching sessions; the prototype map gave the name and module.
 * PS1-only: host builds never compile this body. */
#ifdef SF_PS1_MATCHING
void sub_800CDE88(SgCamera *camera, SgNode *anims, int32_t buffer)
{
    /* FORCED: srav_asm uses SF_SRAV only at 0x800CDF20 for the PS1 fog count.
     * register_hint keeps the fog result and channel temporaries in v0,
     * brightness in v1, red and green in a1/a3 and the light sum in s4.
     * shaping_local stages the packed light, brightness, clamps and fog products.
     * duplicate_alias uses local typed names for the retail globals and calls.
     * The existing GTE background-color writes use gte_ldbkdir. */
    extern int32_t D_80116518;
    extern uint32_t sgTerrainFog_[] __asm__("gTerrainFog");
    extern int32_t gFogFlag_[] __asm__("gFogFlag");
    extern SgAnim *sgGabe_[] __asm__("sf_face_collision_animation_a");
    extern uint8_t SfByte_80116A90_[] __asm__("SfByte_80116A90");
    extern int32_t gInfraredColor_[] __asm__("gInfraredColor");
    extern int32_t SfWord_80116540_[] __asm__("SfWord_80116540");
    extern uint16_t SfStreamFlags_[] __asm__("SfStreamFlags");
    extern SgAnim *SfWord_80116070_[] __asm__("SfWord_80116070");
    extern int32_t SfWord_80116448_[] __asm__("SfWord_80116448");
    extern SgMatrix *SfData_8012D698_[] __asm__("SfData_8012D698");
    extern int32_t SfWord_80116A58_[] __asm__("SfWord_80116A58");
    extern SgFlatLight gFLArray[];
    extern int16_t SfHalf_80116974_[] __asm__("SfHalf_80116974");
    extern int32_t SfWord_80116528_[] __asm__("SfWord_80116528");
    extern int32_t SfWord_80116474_[] __asm__("SfWord_80116474");
    extern uint32_t sgTicks_[] __asm__("dTicks");
    extern int32_t SfWord_8012D724_[] __asm__("SfWord_8012D724");
    extern SgOt sgOtbl[] __asm__("gOtbl");
    extern SgAnim *sg_EGSDisplayGetPointSector(SgVector *point) __asm__("EGSDisplayGetPointSector");
    extern void sg_GTEMath_VectorNormal(SgVector *in, SgVector *out) __asm__("GTEMath_VectorNormal");
    extern void sg_EGSGeometry_UnitVectorToRotationMatrix(SgVector *unit, int32_t mode, SgMatrix *out) __asm__("EGSGeometry_UnitVectorToRotationMatrix");
    extern void sg_EGSFrameSetRotationMatrix(SgFrame *frame, int32_t mode, SgMatrix *rot) __asm__("EGSFrameSetRotationMatrix");
    extern int32_t sg_FuzzyXZDistancePoint2Point(SgVector *a, SgFlatLight *b) __asm__("FuzzyXZDistancePoint2Point");
    extern int32_t sg_ratan2(int32_t y, int32_t x) __asm__("ratan2");
    extern void sg_EGSDisplayTMDSetupGTE(SgFrame *frame) __asm__("EGSDisplayTMDSetupGTE");
    extern int32_t sg_EGSDisplayTMDOnScreen(int32_t radius, int32_t nearClip) __asm__("EGSDisplayTMDOnScreen");
    extern int32_t sg_EGSDisplayCalculateHMDTerrainLighting(void *terrain, uint8_t *anim, int16_t *out) __asm__("EGSDisplayCalculateHMDTerrainLighting");
    extern int32_t sg_sub_800D0028(SgAnim *attached) __asm__("sub_800D0028");
    extern void sg_BillboardAnimate(SgAnim *anim) __asm__("BillboardAnimate");
    extern void sg_EGSFrameUpdateHierarchy(SgFrame *frame) __asm__("EGSFrameUpdateHierarchy");
    extern void sg_EGSDisplayAnimateHMD(SgAnim *anim) __asm__("EGSDisplayAnimateHMD");
    extern void sg_DoSortHMD(void *hmd, int32_t flags, int32_t ot, SgAnim *anim) __asm__("DoSortHMD");
    extern void sg_EGSDisplaySortGMD(void *tmd, int32_t flags, int32_t ot, int32_t attr) __asm__("EGSDisplaySortGMD");
    SgVector pos;
    SgMatrix rot;
    SgVector camPos;
    SgMatrix view;
    SgVector dir;
    SgVector side;
    union { SgVector normal; int16_t halves[8]; } n;
    SgModel *model;
    uint32_t mflags;
    int32_t ot;
    int32_t index;
    int32_t fogNear;
    int32_t fogFar;
    int32_t fogRange;
    int32_t fogOn;
    SgAnim *gabe;
    uint8_t run;
    int32_t flags;
    uint8_t sniffer;
    uint8_t boost;
    uint8_t sameSector;
    int32_t sector;
    SgAnim *player;
    int32_t far;
    int32_t range;
    int8_t attr;
    SgAnim *att;
    int32_t angle;
    SgMatrix *cam;
    SgAnim *anim;
    SgAnim *found;
    SgFlatLight *light;
    uint32_t fog = sgTerrainFog_[0];
    int32_t playerSector;
    int32_t shift;
    int32_t radius, z, i, d, a, sh, v, lev, dist, bias, colour;
    register int32_t r __asm__("$5");
    register int32_t g __asm__("$7");
    int32_t b;
    register int32_t sum __asm__("$20");
    int32_t sumG, sumB;
    uint8_t wide;
    int32_t phase;
    int32_t inRange;
    void *tmd;

    fogNear = fog & 0xFFFF;
    index = camera->index;
    ot = sgOtbl[buffer].org;
    if (index)
        fogNear += fogNear >> 3;
    /* Museum and Museum2 store zero in the high half, so the count is -1.
     * PS1 SRAV uses only the low five bits (31). Shifting by -1 in C is undefined. */
    shift = ((int32_t)fog >> 16) - 1;
    sniffer = 0;
    {
        register int32_t scaled __asm__("$2");
        SF_SRAV(scaled, 4096 - fogNear, shift);
        fogFar = fogNear + scaled;
    }
    fogRange = fogFar - fogNear;
    flags = camera->flags;
    fogOn = gFogFlag_[0];
    gabe = sgGabe_[0];
    run = SfByte_80116A90_[0];
    if (flags & 0x10)
        sniffer = gInfraredColor_[0] == SfWord_80116540_[0];
    boost = 0;
    if (!index && !(flags & 0x10) && ((flags & 0x80) || (*(uint8_t *)SfStreamFlags_ & 1)))
        boost = 1;
    player = SfWord_80116070_[0];
    playerSector = player->model->flags & 0x20000;
    camPos.vx = camera->frame->t[0];
    camPos.vy = camera->frame->t[1];
    sameSector = 0;
    camPos.vz = camera->frame->t[2];
    camPos.vy = (int32_t)(0u-(uint32_t)camPos.vy);
    found = sg_EGSDisplayGetPointSector(&camPos);
    if (found)
        sector = found->model->flags & 0x20000;
    else
        sector = 666;
    if (sector == playerSector && sector != 666)
        sameSector = 1;
    if (SfWord_80116448_[0] < 9)
        return;
    D_80116518 = ot;
    if (camera->anims) {
        cam = SfData_8012D698_[0];
        view.m[0][0] = cam->m[0][0];
        view.m[0][1] = -cam->m[0][1];
        view.m[0][2] = cam->m[0][2];
        view.m[1][0] = -cam->m[1][0];
        view.m[1][1] = cam->m[1][1];
        view.m[1][2] = -cam->m[1][2];
        view.m[2][0] = cam->m[2][0];
        view.m[2][1] = -cam->m[2][1];
        view.m[2][2] = cam->m[2][2];
        view.t[0] = cam->t[0];
        view.t[1] = (int32_t)(0u - (uint32_t)cam->t[1]);
        view.t[2] = cam->t[2];
        dir.vx = view.m[0][0];
        dir.vy = view.m[1][0];
        dir.vz = view.m[2][0];
        dir.vx = -dir.vx;
        dir.vy = -dir.vy;
        dir.vz = -dir.vz;
        dir.vy = 0;
        sg_GTEMath_VectorNormal(&dir, &dir);
        side.vy = 4096;
        side.vx = (int32_t)(0u - (uint32_t)dir.vz);
        side.vz = dir.vx;
        sg_GTEMath_VectorNormal(&side, &n.normal);
        sg_EGSGeometry_UnitVectorToRotationMatrix(&n.normal, 0, &rot);
    }
    while (anims) {
        anim = anims->anim;
        model = anim->model;
        mflags = model->flags;
        if (!(mflags & 0x6000000) || (anim->flags8 & 8))
            goto next;
        sum = 0;
        sumG = 0;
        sumB = 0;
        far = fogFar;
        range = fogRange;
        attr = anim->attr;
        att = 0;
        if ((mflags & 0x400000) && (anim->flags10 & 0x40))
            radius = 20000;
        else if (boost)
            radius = 900;
        else if (mflags & 0x10000) {
            radius = 2000;
            if ((att = anim->u.attached) != 0)
                radius = 4500;
            else if (model->altTmd) {
                if (!anim->frame->node) {

                    anim->frame->matrix.m[0][0] = rot.m[0][0];
                    anim->frame->matrix.m[0][1] = -rot.m[0][1];
                    anim->frame->matrix.m[0][2] = rot.m[0][2];
                    anim->frame->matrix.m[1][0] = -rot.m[1][0];
                    anim->frame->matrix.m[1][1] = rot.m[1][1];
                    anim->frame->matrix.m[1][2] = -rot.m[1][2];
                    anim->frame->matrix.m[2][0] = rot.m[2][0];
                    anim->frame->matrix.m[2][1] = -rot.m[2][1];
                    anim->frame->matrix.m[2][2] = rot.m[2][2];
                } else
                    sg_EGSFrameSetRotationMatrix(anim->frame, 0, &rot);
            }
        } else
            radius = 4500;
        if (!(mflags & 0x100000)) {
            for (i = 0; i < SfWord_80116A58_[0]; i++) {
                uint32_t info;
                light = &gFLArray[i];
                info = light->u.info;
                angle = (int16_t)info;
                wide = info >> 31;
                pos.vx = anim->frame->matrix.t[0];
                pos.vy = anim->frame->matrix.t[1];
                pos.vz = anim->frame->matrix.t[2];
                pos.vy = (int32_t)(0u-(uint32_t)pos.vy);
                d = sg_FuzzyXZDistancePoint2Point(&pos, light);
                if (anim->owner && SfHalf_80116974_[0] != i && (anim->owner->model->flags & 0x100000))
                    continue;
                if (wide)
                    inRange = d < 1281;
                else
                    inRange = d < 2081;
                if (inRange) {
                    pos.vx = (int32_t)((uint32_t)pos.vx - (uint32_t)light->x);
                    pos.vy = (int32_t)((uint32_t)pos.vy - (uint32_t)light->y);
                    pos.vz = (int32_t)((uint32_t)pos.vz - (uint32_t)light->z);
                    a = (int32_t)((uint32_t)sg_ratan2(pos.vz, pos.vx) - (uint32_t)angle);
                    if (a < 0)
                        a += 4096;
                    if (a >= 2049)
                        a = (int32_t)(4096u - (uint32_t)a);
                    if (a < 600) {
                        sh = d >> 9;
                        v = (int32_t)(600u - (uint32_t)a);
                        if (sh < 2)
                            sh = 2;
                        v >>= sh;
                        sum = (int32_t)((uint32_t)sum + (uint32_t)v);
                        if (!wide) {
                            sumG = (int32_t)((uint32_t)sumG + (uint32_t)v);
                            sumB = (int32_t)((uint32_t)sumB + (uint32_t)v);
                        } else {
                            sum = v >> 2;
                            sumG = (int32_t)((uint32_t)sumG + (uint32_t)(v >> 4));
                            sumB = (int32_t)((uint32_t)sumB + (uint32_t)(v >> 4));
                        }
                    }
                }
            }
        }
        if (anim->attr & 0x80) {
            far += far >> 1;
            range = far - fogNear;
        }
        sg_EGSDisplayTMDSetupGTE(anim->frame);
        if (anim->flags10 & 0x20)
            z = sg_EGSDisplayTMDOnScreen(radius, 1024);
        else
            z = sg_EGSDisplayTMDOnScreen(radius, index ? 140 : 400);
        if (!(anim->flags10 & 0x40) && (z == 0 || (fogOn && far < z)))
            { anims = anims->next; continue; }
        if (anim->attr & 0x10)
            {
                register int32_t level __asm__("$2") = anim->attr & 0xF;
                r = level << 8;
            }
        else
            r = 3072;
        {
            register int32_t brightness __asm__("$3");
            int32_t clamped;
            register uint32_t delta __asm__("$2") = (uint32_t)sum << 4;
            brightness = (int32_t)((uint32_t)r + delta);
            clamped = 4095;
            if (brightness < 4096) clamped = brightness;
            r = clamped;
        }
        if (flags & 0x10) {
            r = 0;
            g = 1023;
            b = -(anim->flags11 >> 7) & 0x190;
        } else if (anim->attr & 0x40) {
            colour = anim->u.colour;
            if (!colour) {
                sg_EGSDisplayCalculateHMDTerrainLighting((void *)(uintptr_t)SfWord_8012D724_[0], (uint8_t *)anim, n.halves);
                colour = ((uint32_t)(n.halves[0] >> 4) << 16) + ((uint32_t)(n.halves[1] >> 4) << 8) + (n.halves[2] >> 4);
                anim->u.colour = colour;
                if (!colour)
                    anim->u.colour = 1;
            }
            lev = colour >> 16;
            r = lev;
            { register int32_t mid __asm__("$2") = colour >> 8; g = mid & 0xFF; }
            b = colour & 0xFF;
            if (sum != 0) {
                {
                    register int t __asm__("$2");
                    if ((int32_t)((uint32_t)(int16_t)lev + (uint32_t)sum) > 255)
                        t = 255;
                    else
                        t = (int32_t)((uint32_t)lev + (uint32_t)sum);
                    r = t;
                }
                {
                    register int t __asm__("$2");
                    if ((int32_t)((uint32_t)(int16_t)g + (uint32_t)sumG) > 255)
                        t = 255;
                    else
                        t = (int32_t)((uint32_t)g + (uint32_t)sumG);
                    g = t;
                }
                {
                    int t;
                    if ((int32_t)((uint32_t)(int16_t)b + (uint32_t)sumB) > 255)
                        t = 255;
                    else
                        t = (int32_t)((uint32_t)b + (uint32_t)sumB);
                    b = t;
                }
            }
            r = (int32_t)((uint32_t)r << 4);
            g = (int32_t)((uint32_t)g << 4);
            b = (int32_t)((uint32_t)b << 4);
        } else {
            b = r;
            if (sum >= 31 && sumB < sum) {
                register int32_t scaled __asm__("$2");
                if ((r >> 6) < (sum > 255 ? 255 : sum)) {
                    if (sum > 255) r = 4080; else r = (int32_t)((uint32_t)sum << 4);
                } else {
                    scaled = r >> 6;
                    r = (int32_t)((uint32_t)scaled << 4);
                }
                b = 0;
                g = 0;
            } else
                g = b;
        }
        if (fogOn && fogNear < z) {
            int32_t red;
            register int32_t channel __asm__("$2");
            channel = (int16_t)r;
            dist = (int32_t)((uint32_t)far - (uint32_t)z);
            red = (int32_t)((uint32_t)channel * (uint32_t)dist) / range;
            channel = (int16_t)g;
            gte_ldbkdir(red, (int32_t)((uint32_t)channel * (uint32_t)dist) / range, (int32_t)((uint32_t)(int16_t)b * (uint32_t)dist) / range);
        } else
            gte_ldbkdir(r, g, b);
        anim->flags10 &= 0x7F;
        if (att) {
            SgAnim *carrier = att;
            SgLightColour *carrierLight = att->light;
            if (!run || !att->object || (att == gabe && SfWord_80116528_[0] < 37)) {
                anims = anims->next;
                continue;
            }
            if (((flags & 0x10) || (SfStreamFlags_[0] & 1)) && att == gabe) {
                anims = anims->next;
                continue;
            }
            anim->flags10 = (anim->flags10 & 0xF) | (att->flags10 & 0xF0) | 0x80;
            if (att->attr & 0x20)
                attr |= 0x20;
            if (!(flags & 0x10))
                gte_ldbkdir(carrierLight->r, carrierLight->g, carrierLight->b);
            bias = -48;
            if (!(carrier->flags11 & 0x10))
                bias = sg_sub_800D0028(carrier);
            if (z < 60 && (int16_t)bias < 0)
                bias = 0;
        } else if (anim->bias == 1)
            bias = (uint16_t)gabe->bias;
        else {
            bias = -10;
            if ((mflags & 0x4000000) && (anim->flags11 & 1))
                bias = -24;
        }
        if ((sameSector && anim->owner && sector != (anim->owner->model->flags & 0x20000))
            || (SfWord_80116474_[0] == 8 && anim->owner == player && z >= 1251))
            bias = (int32_t)((uint32_t)bias + 24u);
        sgOtbl[buffer].org = (int32_t)((uint32_t)ot + ((uint32_t)(int16_t)bias << 2));
        if (mflags & 0x10000000)
            sg_BillboardAnimate(anim);
        else if (!(mflags & 0x10000))
            anim->bias = 0;
        else if (anim->flags8 & 0x20)
            sg_EGSFrameUpdateHierarchy(anim->frame);
        if (mflags & 0x400000) {
            sg_EGSDisplayAnimateHMD(anim);
            sg_DoSortHMD(model->tmd, (uint32_t)camera->flags << 16, sgOtbl[buffer].org, anim);
        } else {
            tmd = (anim->flags10 & 4) ? model->altTmd : model->tmd;
            if ((mflags & 0x10000) && !att && model->altTmd) {
                int32_t intensity;
                phase = sgTicks_[0] & 0xF;
                if (phase >= 8)
                    intensity = 4095 - (15 - phase) * 250;
                else
                    intensity = 4095 - phase * 250;
                if (!(flags & 0x10))
                    gte_ldbkdir(intensity, intensity, intensity);
                tmd = model->altTmd;
            }
            if (boost)
                gte_ldbkdir(300, 300, 300);
            if (sniffer)
                attr |= 0x20;
            sg_EGSDisplaySortGMD(tmd, anim->flags10, sgOtbl[buffer].org, attr);
        }
        if ((int16_t)bias)
            sgOtbl[buffer].org = ot;
    next:
        anims = anims->next;
    }
}
#endif
