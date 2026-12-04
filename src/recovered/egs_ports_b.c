#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* int32_t to int16_t stores mirror the original narrowing */
#endif

/* Retail MAIN engine routines shared with Syphon Filter 2/3 (main-b batch 8).
 * Bodies ported from the byte-exact SF2/SF3 reconstructions and re-verified
 * against SF1 retail. Function names come from the prototype SIPHON.MAP;
 * iFriendlySolveForYOn2dLine and iEGSFrameUpdateHierarchyAbove are static in
 * the SF1 map and carry the SF2/SF3 SYPHON.MAP names. */

int32_t iFriendlySolveForYOn2dLine(int32_t x1, int32_t y1, int32_t dx, int32_t dy, int32_t x)
{
    int32_t delta = x - x1;

    if (dx != 0) {
        return y1 + dy * delta / dx;
    }
    return 0;
}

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

int32_t EGSDeviceGraphicsInit(int32_t width, int32_t height, uint32_t mode)
{
    if (width > 0 && height > 0 && mode < 2) {
        GsInitGraph(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
        GsDefDispBuff(0, 0, 0, height & 0xffff);
        GsInit3D();
        SfScreenWidth = width;
        SfScreenHeight = height;
        SfGraphicsColorMode = mode;
        EGSDeviceGraphicsClearScreen(0);
        return 0;
    }
    return 1;
}

int32_t EGSDeviceGraphicsReInit(int32_t width, int32_t height, int32_t mode)
{
    if (width <= 0)
        width = SfScreenWidth;
    if (height <= 0)
        height = SfScreenHeight;
    if ((uint32_t)mode >= 2)
        mode = SfGraphicsColorMode;
    GsInitGraph2(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
    GsDefDispBuff(0, 0, 0, height & 0xffff);
    SfScreenWidth = width;
    SfScreenHeight = height;
    SfGraphicsColorMode = mode;
    POSITION.x = SfScreenOffset.x + (width >> 1);
    POSITION.y = SfScreenOffset.y + (height >> 1);
    EGSDeviceGraphicsClearScreen(0);
    return 0;
}

int32_t EGSDeviceGraphicsClearScreen(uint8_t *color)
{
    SfClearRect rect;

    rect.x = 0;
    rect.y = 0;
    if (SfGraphicsColorMode == 0)
        rect.w = SfScreenWidth;
    else if (SfGraphicsColorMode == 1)
        rect.w = SfScreenWidth * 3 / 2;
    else
        return 1;
    rect.h = SfScreenHeight * 2;
    VSync(0);
    ResetGraph(1);
    if (!color)
        ClearImage(&rect, 0, 0, 0);
    else
        ClearImage(&rect, color[0], color[1], color[2]);
    return 0;
}

int32_t EGSAnimInitBox(SfAnimDetailOwner *owner, void *definition)
{
    int32_t *box = (int32_t *)owner;
    int16_t *def = (int16_t *)definition;
    uint32_t flags = box[10];

    if (flags & 0x4000000) {
        box[0] = def[5];
        box[1] = def[6];
        box[2] = def[7];
        box[4] = def[8];
        box[5] = def[9];
        box[6] = def[10];
    } else if (flags & 0x1000000) {
        EGSDisplayGetSectorBox(def, box);
    }
    return 0;
}

int32_t EGSMathINT_VectorScaleToLength(const int32_t *in, int32_t length, int32_t *out)
{
    int32_t modulus;
    int32_t m;

    EGSMath_VectorModulus((void *)in, &modulus);
    m = modulus;
    if (m == 0) {
        return 7;
    }
    out[0] = in[0] * length / m;
    out[1] = in[1] * length / m;
    out[2] = in[2] * length / m;
    return 0;
}

int32_t iEGSFrameUpdateHierarchyAbove(SfHierFrame *frame)
{
    SfHierNode *node;
    SfHierFrame *parent;
    SfHierFrame *child;
    int32_t result;

    if (frame == 0) {
        return 24;
    }
    node = frame->node;
    if (node == 0) {
        return 43;
    }
    parent = node->parent;
    if (parent != 0) {
        result = iEGSFrameUpdateHierarchyAbove(parent);
        if (result != 0) {
            return result;
        }
        if (frame->node->dirty == 1) {
            CompMatrixLV((SfMatrix32 *)parent, (const SfFrame *)frame->node, (SfMatrix32 *)frame);
        }
    } else if (node->dirty == 1) {
        frame->matrix = node->matrix;
    }
    frame->node->dirty = 0;
    child = frame->node->first_child;
    while (child != 0) {
        if (child->node == 0) {
            return 43;
        }
        child->node->dirty = 1;
        child = child->node->next_sibling;
    }
    return 0;
}

int32_t EGSFrameCreate(void **frame, void *unused)
{
    int32_t *created = (int32_t *)EGSMemMalloc(36);

    (void)unused;
    *frame = created;
    if (created == 0)
        return 3;
#ifdef SF_PS1_MATCHING
    *(SfMatrix32Words *)created = *(SfMatrix32Words *)&gEGSIdentityMatrix;
#else
    { const void *ident = &gEGSIdentityMatrix; *(SfMatrix32Words *)created = *(const SfMatrix32Words *)ident; }
#endif
    ((int32_t *)*frame)[8] = 0;
    return 0;
}

int32_t EGSFrameCreateNode(void *frame_arg, void *parent)
{
    uint8_t *frame = (uint8_t *)frame_arg;
    SfHierNode *n;

    if (!frame)
        return 24;
    if (*(SfHierNode **)(frame + 32))
        return 1;
    n = (SfHierNode *)EGSMemMalloc(48);
    *(SfHierNode **)(frame + 32) = n;
    if (!n)
        return 3;
#ifdef SF_PS1_MATCHING
    n->matrix = *(SfMatrix32Words *)&gEGSIdentityMatrix;
#else
    { const void *ident = &gEGSIdentityMatrix; n->matrix = *(const SfMatrix32Words *)ident; }
#endif
    (*(SfHierNode **)(frame + 32))->parent = 0;
    (*(SfHierNode **)(frame + 32))->next_sibling = 0;
    (*(SfHierNode **)(frame + 32))->first_child = 0;
    (*(SfHierNode **)(frame + 32))->dirty = 0;
    EGSFrameAddNode(frame, parent);
    return 0;
}

void EGSFrameSetLocalAxes(void *frame, void *relative, int32_t *x, int32_t *y, int32_t *z)
{
    int16_t m[16];

    m[0] = x[0];
    m[3] = x[1];
    m[6] = x[2];
    m[1] = y[0];
    m[4] = y[1];
    m[7] = y[2];
    m[2] = z[0];
    m[5] = z[1];
    m[8] = z[2];
    EGSFrameSetRotationMatrix(frame, relative, (SfMatrix32 *)m);
}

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

int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right, int32_t *distance)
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
    *distance = sum;
    return 0;
}

int32_t EGSGeometry_RotationMatrixToAngleYXZ(const int16_t *m, int32_t *angles)
{
    int32_t x[4];
    int32_t y[4];
    int32_t z[4];
    int32_t r[4];

    x[0] = m[0];
    x[1] = m[3];
    x[2] = m[6];
    y[0] = m[1];
    y[1] = m[4];
    y[2] = m[7];
    z[0] = m[2];
    z[1] = m[5];
    z[2] = m[8];
    (void)y;
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)z, (uint32_t *)angles);
    if (!z[0] && !z[2])
        angles[1] = 0;
    else
        angles[1] = ratan2(z[0], z[2]);
    r[0] = angles[0];
    r[1] = angles[1];
    r[2] = 0;
    EGSGeometry_VectorReverseRotateYXZ(x, r, x);
    angles[2] = ratan2(x[1], x[0]);
    return 0;
}

int32_t EGSGeometry_PointProjectOnPlane(int32_t *point, int32_t *plane, int32_t *out)
{
    int32_t v[3];
    int32_t dist;
    int32_t *p = v;

    EGSGeometry_GetDistancePoint2Plane(point, plane, &dist);
    p[0] = EGSMathFIXMul(plane[4], dist);
    p[1] = EGSMathFIXMul(plane[5], dist);
    p[2] = EGSMathFIXMul(plane[6], dist);
    out[0] = point[0] - v[0];
    out[1] = point[1] - v[1];
    out[2] = point[2] - v[2];
    return 0;
}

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
