/* SF1 unit: demo_map_matches part 218 of 270 */
/* Retail 0x80093540, 668 bytes. ShadowInit (prototype SIPHON.MAP at
 * 0x80091344, shadow.c). Resets the shadow request head and all four polygon
 * data fields in each of six pool entries, then generates the 16x32 grayscale
 * shadow texture. Retail divides the radial fade term by three, as confirmed
 * by its signed constant-division sequence. Fixed-point conversion truncates
 * negative values toward zero, and the channel intensity is clamped to 0..31
 * before packing the three 5-bit channels and texture high bit.
 * The vector and polygon records are authored access views. Texture dimensions
 * describe the observed writes; full allocation extents remain unknown and
 * no independent Data credit is added. The existing host stub is preserved.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ShadowInit(void)
{
#define SF_SHADOW_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_SHADOW_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SF_SHADOW_MIN(a, b) ((a) > (b) ? (b) : (a))
    typedef struct SfShadowVector { int32_t x, y, z, pad; } SfShadowVector;
    typedef struct SfShadowPolygon { int32_t data; uint8_t pad04[44]; } SfShadowPolygon;
    typedef struct SfShadowEntry { SfShadowPolygon polygons[4]; } SfShadowEntry;
    extern SfShadowEntry sfShadowPool[6] __asm__("mShadowPool");
    extern uint16_t sfShadowTexture[32][16] __asm__("mShadowTexture");
    extern uint32_t mShadowRequestList;
    extern void sfShadowModulus(SfShadowVector *, int32_t *) __asm__("EGSMath_VectorModulus");
    SfShadowVector point;
    int32_t length;
    int32_t i, j, intensity;

    mShadowRequestList = 0;
    for (i = 0; i < 6; i++) {
        for (j = 3; j >= 0; j--)
            sfShadowPool[i].polygons[j].data = 0;
    }
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 16; j++) {
            point.x = (j - 7) << 9;
            point.y = (i - 15) << 8;
            point.z = 0;
            sfShadowModulus(&point, &length);
            intensity = SF_SHADOW_FIX((4096 - length) * 155 / 3);
            intensity = SF_SHADOW_FIX(intensity * (4096 - (__builtin_abs(point.x) < __builtin_abs(point.y)
                ? (int32_t)__builtin_abs(point.y) : (int32_t)__builtin_abs(point.x)) / 4));
            intensity = SF_SHADOW_MIN(SF_SHADOW_MAX(intensity, 0), 31);
            sfShadowTexture[i][j] = 0x8000 | intensity << 10 | intensity << 5 | intensity;
        }
    }
#undef SF_SHADOW_MIN
#undef SF_SHADOW_MAX
#undef SF_SHADOW_FIX
}
#endif


/* SF1 unit: claude_main_r12 part 4 of 7 */
/* 0x800937DC: ShadowGetIntensity (prototype shadow.c func_800915DC, a static with no MAP entry). Shadow intensity of an object whose model has flag 0x400000: the largest bounding box extent / 16 clamped to 0..255 into the three colour bytes (returns 1), else 0. Same as the prototype (its MAX/MIN macros). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/shadow.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
uint8_t ShadowGetIntensity(SfShObj *obj, uint8_t *rgb)
{
    SfShBox *box;
    int32_t level;
    int32_t c;

    if (obj->anim->model->flags & 0x400000) {
        box = obj->anim->box;
        level = SF_SHADOW_MAX3(box->x, box->y, box->z);
        level /= 16;
        c = SF_SHADOW_MAX(SF_SHADOW_MIN(level, 255), 0);
        rgb[2] = c;
        rgb[1] = c;
        rgb[0] = c;
        return 1;
    }
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 161 of 270 */
/* 0x800938CC: ShadowBuildPolys (prototype counterpart func_800916CC (shadow.c), unnamed in both MAPs). Shadow texture poly build: loads the shadow texture record, then for each active shadow-packet entry transforms its corner vertices to screen space through the camera, builds a flat textured quad with the entry's depth and adds it to the display list, deleting the poly when the entry is flagged hidden. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ShadowBuildPolys(uint8_t *shadow, int32_t *center, int32_t *points, int32_t count, uint8_t *rgb)
{
    typedef struct SfShTexImage {
        uint32_t *tim;
        void *slot;
        uint8_t animated;
        uint8_t loaded;
        uint32_t pmode;
        int16_t px;
        int16_t py;
        uint16_t pw;
        uint16_t ph;
        uint32_t *pixel;
        int16_t cx;
        int16_t cy;
        uint16_t cw;
        uint16_t ch;
        uint16_t *clut;
        int32_t extra;
    } SfShTexImage;
    typedef struct SfShPoly {
        uint32_t data;
        int32_t z;
        uint8_t pad08[7];
        uint8_t flags;
        uint8_t pad10[32];
    } SfShPoly;
    extern void SfShBuild(void *prim, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t color, SfShTexImage *tex, int32_t abr) __asm__("EGSDisplayBuildPoly4FT");
    extern int32_t SfShAdd(void *view, SfShPoly *poly) __asm__("EGSDisplayAddPoly");
    extern int32_t SfShDelete(void *view, SfShPoly *poly) __asm__("EGSDisplayDeletePoly");
    extern void **SfShCamera __asm__("gCamera");
#define SH ((SfShPoly *)shadow)
    SfShTexImage tex;
    int32_t z;
    int32_t i;

    if (count == 4) {
        i = 0;
        if (points[2] > 0 && points[6] > 0 && points[10] > 0 && points[14] > 0) {
            tex.pmode = 2;
            tex.px = 768;
            tex.py = 160;
            tex.pw = 16;
            tex.ph = 32;
            tex.cx = 768;
            tex.cy = 483;
            SfShBuild(shadow, points[0] - (points[1] << 16), points[4] - (points[5] << 16),
                      points[12] - (points[13] << 16), points[8] - (points[9] << 16),
                      ((rgb[2] >> 2) << 16) + ((rgb[1] >> 2) << 8) + (rgb[0] >> 2), &tex, 2);
            SH[0].flags |= 2;
            z = (center[2] - 128) * 3 / 16;
            if (z < 0) {
                z = 0;
            }
            SH[0].z = z;
            if (SH[0].data == 0) {
                SfShAdd(*SfShCamera, &SH[0]);
            }
            i = 1;
        }
        for (; i < 4; i++) {
            if (SH[i].data != 0) {
                SfShDelete(*SfShCamera, &SH[i]);
            }
        }
    }
#undef SH
}
#endif

/* 0x80094668: ShadowUpdateObject (prototype counterpart func_80092468 (shadow.c), unnamed in both MAPs; the name stays sub_ because existing callers declare it). Shadow packet update for one object: rejects objects outside the camera (or sniper camera when sniper mode is active) range, computes the object's ground shadow placement and corners through ShadowCalculateFootprint and ShadowGetIntensity, then emits the textured shadow polys through ShadowBuildPolys; returns nonzero when a shadow was produced. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t ShadowUpdateObject(uint32_t object, SfShadowPacket *packet, int32_t mode)
{
    typedef struct SfSdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfSdVec;
    typedef struct SfSdCaster {
        uint8_t pad000[312];
        uint8_t matrix[20];
        int32_t pos[3];
    } SfSdCaster;
    typedef struct SfSdState {
        SfSdVec pos;
        uint8_t pad010[284];
        int32_t groundY;
        uint8_t pad130[104];
        SfSdCaster *caster;
    } SfSdState;
    typedef struct SfSdObj {
        uint8_t pad00[12];
        SfSdState *state;
    } SfSdObj;
    extern uint8_t SfSdOutline(SfSdObj *obj, SfSdVec *center, SfSdVec *points, int32_t count) __asm__("ShadowCalculateFootprint");
    extern uint8_t SfSdColour(SfSdObj *obj, uint8_t *rgb) __asm__("ShadowGetIntensity");
    extern void SfSdDraw(SfShadowPacket *shadow, SfSdVec *center, SfSdVec *points, int32_t count, uint8_t *rgb) __asm__("ShadowBuildPolys");
    extern void SfSdSetup(void *camera, void *matrix) __asm__("EGSDisplaySetupTransformLocalToScreen");
    extern void SfSdProject(SfSdVec *in, SfSdVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern int32_t SfSdSniperMode __asm__("gSniperMode");
    extern void *SfSdSniperCam __asm__("gSniperCam");
    extern void **SfSdCamera __asm__("gCamera");
    SfSdObj *obj = (SfSdObj *)object;
    SfSdVec center;
    SfSdVec pos;
    SfSdVec screenCenter;
    SfSdVec points[8];
    SfSdVec screenPoints[8];
    uint8_t rgb[4];
    SfSdCaster *caster;
    void *camera;
    int32_t i;

    if (obj != 0 && obj->state != 0 && obj->state->caster != 0 && SfSdOutline(obj, &center, points, mode)) {
        if (!SfSdColour(obj, rgb)) {
            return 0;
        }
        pos = obj->state->pos;
        pos.vy = obj->state->groundY;
        caster = obj->state->caster;
        caster->pos[0] = pos.vx;
        caster->pos[1] = pos.vy;
        caster->pos[2] = pos.vz;
        if (SfSdSniperMode != 2 || (camera = SfSdSniperCam) == 0) {
            camera = *SfSdCamera;
        }
        SfSdSetup(camera, caster->matrix);
        SfSdProject(&center, &screenCenter);
        if (screenCenter.vz > 0) {
            for (i = 0; i < mode; i++) {
                SfSdProject(&points[i], &screenPoints[i]);
            }
            SfSdDraw(packet, &screenCenter, screenPoints, mode, rgb);
            return 1;
        }
    }
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 163 of 270 */
/* 0x80093AC0: ShadowCalculateFootprint (prototype counterpart func_800918C0 (shadow.c), unnamed in both MAPs; the name stays sub_ because existing callers declare it). Character shadow footprint: for character objects with a shadow-casting model, builds a ground-aligned basis from the object's facing, measures the extent of five key bones in that basis to get a bounding rectangle, then writes the footprint centre and 4, 6 or 8 corner points (mirrored through the centre) in world space; returns 1, or 0 for non-characters, hidden models or an unsupported corner count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t ShadowCalculateFootprint(void *objArg, void *centerArg, void *pointsArg, int32_t count)
{
    typedef struct SfOlVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfOlVec;
    typedef struct SfOlSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfOlSVec;
    typedef struct SfOlMat {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfOlMat;
    typedef struct SfOlModel {
        uint8_t pad00[40];
        uint32_t flags;
    } SfOlModel;
    typedef struct SfOlAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        SfOlMat *frame;
        SfOlModel *model;
        uint8_t pad14[4];
        SfOlMat **bones;
    } SfOlAnim;
    typedef struct SfOlObj {
        uint8_t pad00[8];
        SfOlAnim *anim;
        SfOlVec *pos;
        uint8_t pad10[18];
        uint8_t kind;
    } SfOlObj;
    extern const SfOlVec SfOlUp __asm__("D_80013554");
    extern void SfOlNormal(SfOlVec *in, SfOlVec *out) __asm__("GTEMath_VectorNormal");
    extern void SfOlTranspose(SfOlMat *in, SfOlMat *out) __asm__("TransposeMatrix");
    extern void SfOlSetRot(SfOlMat *m) __asm__("SetRotMatrix");
    extern void SfOlSetTrans(SfOlMat *m) __asm__("SetTransMatrix");
    extern void SfOlApply(SfOlSVec *in, SfOlVec *out) __asm__("ApplyRotMatrix");
#define SF_OL_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_OL_HALF(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
#define SF_OL_MIRROR(d, s) ((d)->vx = -(s)->vx, (d)->vy = (s)->vy, (d)->vz = -(s)->vz)
#define obj ((SfOlObj *)objArg)
#define center ((SfOlVec *)centerArg)
#define points ((SfOlVec *)pointsArg)
    int32_t i;

    if ((uint32_t)(obj->kind - 1) < 2) {
        if ((obj->anim->model->flags & 0x400000) && !(obj->anim->flags & 0x10) && obj->pos != 0) {
            SfOlVec box[2] = { { -32, 0, -16 }, { 32, 0, 16 } };
            SfOlMat basis;

            {
                int32_t joints[5] = { 0, 7, 1, 9, 3 };
                SfOlVec reach[5] = { { 32, 0, 16 }, { 12, 0, 16 }, { 12, 0, 16 }, { 3, 0, 3 }, { 3, 0, 3 } };
                SfOlVec origin;
                SfOlMat local = { 0 };
                SfOlVec ahead;

                origin = *obj->pos;
                {
                    SfOlVec across;
                    SfOlVec up = SfOlUp;

                    ahead.vx = obj->anim->frame->m[0][2];
                    ahead.vy = obj->anim->frame->m[1][2];
                    ahead.vz = obj->anim->frame->m[2][2];
                    ahead.vy = -ahead.vy;
                    if (ahead.vy != 0) {
                        ahead.vy = 0;
                        SfOlNormal(&ahead, &ahead);
                    }
                    across.vx = ahead.vz;
                    across.vy = 0;
                    across.vz = -ahead.vx;
                    basis.m[0][0] = across.vx;
                    basis.m[1][0] = across.vy;
                    basis.m[2][0] = across.vz;
                    basis.m[0][1] = up.vx;
                    basis.m[1][1] = up.vy;
                    basis.m[2][1] = up.vz;
                    basis.m[0][2] = ahead.vx;
                    basis.m[1][2] = ahead.vy;
                    basis.m[2][2] = ahead.vz;
                }
                SfOlTranspose(&basis, &local);
                local.t[0] = basis.t[0];
                local.t[1] = basis.t[1];
                local.t[2] = basis.t[2];
                SfOlSetRot(&local);
                SfOlSetTrans(&local);
                {
                    for (i = 0; i < 5; i++) {
                        SfOlVec v;
                        SfOlSVec s;
                        SfOlVec lo;
                        SfOlVec hi;
                        int32_t j = joints[i];

                        v.vx = obj->anim->bones[j]->t[0];
                        v.vy = obj->anim->bones[j]->t[1];
                        v.vz = obj->anim->bones[j]->t[2];
                        v.vy = -v.vy;
                        v.vx -= origin.vx;
                        v.vy -= origin.vy;
                        v.vz -= origin.vz;
                        s.vx = v.vx;
                        s.vy = v.vy;
                        s.vz = v.vz;
                        SfOlApply(&s, &v);
                        {
                            int32_t vx = v.vx;
                            int32_t rx = (reach + i)->vx;
                            int32_t vz = v.vz;
                            int32_t rz = (reach + i)->vz;

                            hi.vx = vx + rx;
                            hi.vz = vz + rz;
                            lo.vx = vx - rx;
                            lo.vz = vz - rz;
                        }
                        if (box[1].vx < hi.vx) {
                            box[1].vx = hi.vx;
                        }
                        if (lo.vx < box[0].vx) {
                            box[0].vx = lo.vx;
                        }
                        if (box[1].vz < hi.vz) {
                            box[1].vz = hi.vz;
                        }
                        if (lo.vz < box[0].vz) {
                            box[0].vz = lo.vz;
                        }
                    }
                }
            }
            {
                SfOlVec ax;
                SfOlVec az;
                SfOlVec ex;
                SfOlVec ez;
                SfOlVec hx;
                SfOlVec hz;
                SfOlVec cx;
                SfOlVec cz;

                {
                    ax.vx = basis.m[0][0];
                    ax.vy = basis.m[1][0];
                    ax.vz = basis.m[2][0];
                    az.vx = basis.m[0][2];
                    az.vy = basis.m[1][2];
                    az.vz = basis.m[2][2];
                    ex.vx = ax.vx * ((box[1].vx - box[0].vx) / 2);
                    ex.vy = ax.vy;
                    ex.vz = ax.vz * ((box[1].vx - box[0].vx) / 2);
                    ex.vx = SF_OL_FIX(ex.vx);
                    ex.vy = SF_OL_FIX(ex.vy);
                    ex.vz = SF_OL_FIX(ex.vz);
                    ez.vx = az.vx * ((box[1].vz - box[0].vz) / 2);
                    ez.vy = az.vy;
                    ez.vz = az.vz * ((box[1].vz - box[0].vz) / 2);
                    ez.vx = SF_OL_FIX(ez.vx);
                    ez.vy = SF_OL_FIX(ez.vy);
                    ez.vz = SF_OL_FIX(ez.vz);
                    cx.vx = ax.vx * ((box[1].vx + box[0].vx) / 2);
                    cx.vy = ax.vy;
                    cx.vz = ax.vz * ((box[1].vx + box[0].vx) / 2);
                    cx.vx = SF_OL_FIX(cx.vx);
                    cx.vy = SF_OL_FIX(cx.vy);
                    cx.vz = SF_OL_FIX(cx.vz);
                    cz.vx = az.vx * ((box[1].vz + box[0].vz) / 2);
                    cz.vy = az.vy;
                    cz.vz = az.vz * ((box[1].vz + box[0].vz) / 2);
                    cz.vx = SF_OL_FIX(cz.vx);
                    cz.vy = SF_OL_FIX(cz.vy);
                    cz.vz = SF_OL_FIX(cz.vz);
                }
                center->vx = cx.vx + cz.vx;
                center->vy = cx.vy + cz.vy;
                center->vz = cx.vz + cz.vz;
                hx.vx = SF_OL_HALF(ex.vx);
                hx.vy = ex.vy;
                hx.vz = SF_OL_HALF(ex.vz);
                hz.vx = SF_OL_HALF(ez.vx);
                hz.vy = ez.vy;
                hz.vz = SF_OL_HALF(ez.vz);
                switch (count) {
                case 4:
                    points[0].vx = ez.vx - ex.vx;
                    points[0].vy = ez.vy - ex.vy;
                    points[0].vz = ez.vz - ex.vz;
                    points[1].vx = ez.vx + ex.vx;
                    points[1].vy = ez.vy + ex.vy;
                    points[1].vz = ez.vz + ex.vz;
                    SF_OL_MIRROR(&points[2], &points[0]);
                    SF_OL_MIRROR(&points[3], &points[1]);
                    break;
                case 6:
                    points[0].vx = ez.vx - hx.vx;
                    points[0].vy = ez.vy - hx.vy;
                    points[0].vz = ez.vz - hx.vz;
                    points[1].vx = ez.vx + hx.vx;
                    points[1].vy = ez.vy + hx.vy;
                    points[1].vz = ez.vz + hx.vz;
                    points[2] = ex;
                    SF_OL_MIRROR(&points[3], &points[0]);
                    SF_OL_MIRROR(&points[4], &points[1]);
                    SF_OL_MIRROR(&points[5], &points[2]);
                    break;
                case 8:
                    points[0].vx = ez.vx - hx.vx;
                    points[0].vy = ez.vy - hx.vy;
                    points[0].vz = ez.vz - hx.vz;
                    points[1].vx = ez.vx + hx.vx;
                    points[1].vy = ez.vy + hx.vy;
                    points[1].vz = ez.vz + hx.vz;
                    points[2].vx = ex.vx + hz.vx;
                    points[2].vy = ex.vy + hz.vy;
                    points[2].vz = ex.vz + hz.vz;
                    points[3].vx = ex.vx - hz.vx;
                    points[3].vy = ex.vy - hz.vy;
                    points[3].vz = ex.vz - hz.vz;
                    SF_OL_MIRROR(&points[4], &points[0]);
                    SF_OL_MIRROR(&points[5], &points[1]);
                    SF_OL_MIRROR(&points[6], &points[2]);
                    SF_OL_MIRROR(&points[7], &points[3]);
                    break;
                default:
                    return 0;
                }
                for (i = 0; i < count; i++) {
                    points[i].vx += center->vx;
                    points[i].vy += center->vy;
                    points[i].vz += center->vz;
                }
                return 1;
            }
        }
    }
    return 0;
#undef SF_OL_FIX
#undef SF_OL_HALF
#undef SF_OL_MIRROR
#undef obj
#undef center
#undef points
}
#endif


/* SF1 unit: counterpart_matches part 65 of 127 */
/* 0x80094820: Shadow pool helper with no MAP symbol (the prototype ShadowInit covers this span). Deletes the four display polys of a shadow packet. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ShadowDeletePolys(SfShadowPacket *packet)
{
    int32_t i;
    uint32_t *poly;

    i = 0;
    poly = (uint32_t *)packet;
    for (; i < 4; i++) {
        if (poly[0] != 0) {
            EGSDisplayDeletePoly(*(SfDisplayView **)gCamera, poly);
        }
        poly += 12;
    }
}


/* SF1 unit: egs_misc_b part 16 of 28 */
uint32_t ShadowRequestDraw(uint32_t shadow)
{
    return EGSListAdd(&mShadowRequestList, shadow);
}

/* ShadowProcess: retail 0x80094888, 260 bytes; prototype 0x80092688 (SIPHON.MAP). */
void ShadowProcess(void)
{
    SfClearRect rect;
    int32_t count;
    SfShadowNode *node;
    SfShadowNode *next;
    SfShadowPacket *packet;
    /* retail takes the list address with lui/addiu while the head load is gp-relative */
#ifdef SF_PS1_MATCHING
    extern uint32_t SfShadowRequestListHead[] __asm__("SfShadowRequestListAddr");
#else
    uint32_t *const SfShadowRequestListHead = &mShadowRequestList;
#endif

    rect.x = 768;
    rect.y = 160;
    rect.w = 16;
    rect.h = 32;
    LoadImage(&rect, mShadowTexture);
    node = (SfShadowNode *)(uintptr_t)mShadowRequestList;
    count = 0;
    if (node != 0) {
        packet = mShadowPool;
        do {
            next = node->next;
            if (count < 6 && ShadowUpdateObject(node->object, packet, 4)) {
                packet++;
                count++;
            }
            EGSListRemove(SfShadowRequestListHead, (uint32_t)(uintptr_t)node);
            node = next;
        } while (node != 0);
    }
    for (; count < 6; count++)
        ShadowDeletePolys(&mShadowPool[count]);
}


/* SF1 unit: demo_map_matches part 152 of 270 */
/* 0x8009498C: sub_8009498C (placeholder name kept because CollisionGobjBasicUpdate_Human binds it by this name; the prototype SIPHON.MAP names the counterpart ShadowCalculateProjectionMatrix (shadow.c)). Shadow projection matrix: projects the X and Z unit axes (scaled down by 32) onto the ground plane through the given normal along Y, scales them back up, clamps each to length 0x7E66 when a component is out of range, and writes the X/Y/Z axes and a zero translation into the output matrix. Returns whether both projections succeeded. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8009498C(void *normalArg, void *outArg)
{
    typedef struct SfScpVec { int32_t vx, vy, vz, pad; } SfScpVec;
    typedef struct SfScpPlane { SfScpVec point; SfScpVec normal; } SfScpPlane;
    typedef struct SfScpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfScpMatrix;
    extern const SfScpVec sfScpAxisY __asm__("D_80013554");
    extern const SfScpVec sfScpAxisX __asm__("D_80013564");
    extern const SfScpVec sfScpAxisZ __asm__("D_80013574");
    extern const SfScpVec sfScpOrigin __asm__("D_80013584");
    extern const SfScpPlane sfScpGround __asm__("D_80013594");
    extern void EGSGeometryINT_PointProjectOnPlaneAlongY(SfScpVec *, SfScpPlane *, uint8_t *, int32_t *);
    SfScpVec *normal = normalArg;
    SfScpMatrix *out = outArg;
    SfScpVec ax = sfScpAxisX;
    SfScpVec ay = sfScpAxisY;
    SfScpVec az = sfScpAxisZ;
    SfScpVec t = sfScpOrigin;
    SfScpPlane plane;
    uint8_t ok;
    int32_t y0;
    int32_t y1;

    ax.vx /= 32;
    ax.vy /= 32;
    ax.vz /= 32;
    plane = sfScpGround;
    plane.normal = *normal;
    EGSGeometryINT_PointProjectOnPlaneAlongY(&ax, &plane, &ok, &y0);
    ax.vx = ax.vx;
    ax.vy = y0;
    ax.vz = ax.vz;
    ax.vx <<= 5;
    ax.vy <<= 5;
    ax.vz <<= 5;
    if (ok) {
        az.vx /= 32;
        az.vy /= 32;
        az.vz /= 32;
        plane = sfScpGround;
        plane.normal = *normal;
        EGSGeometryINT_PointProjectOnPlaneAlongY(&az, &plane, &ok, &y1);
        az.vx = az.vx;
        az.vy = y1;
        az.vz = az.vz;
        az.vx <<= 5;
        az.vy <<= 5;
        az.vz <<= 5;
        if (ok) {
            if (ax.vx < -0x7E66 || ax.vx > 0x7E66 || ax.vy < -0x7E66 || ax.vy > 0x7E66 || ax.vz < -0x7E66 || ax.vz > 0x7E66) {
                EGSMathFIX_VectorScaleToLength(&ax.vx, 0x7E66, &ax.vx);
            }
            if (az.vx < -0x7E66 || az.vx > 0x7E66 || az.vy < -0x7E66 || az.vy > 0x7E66 || az.vz < -0x7E66 || az.vz > 0x7E66) {
                EGSMathFIX_VectorScaleToLength(&az.vx, 0x7E66, &az.vx);
            }
            ((SfScpMatrix *)outArg)->m[0][0] = ax.vx;
            ((SfScpMatrix *)outArg)->m[1][0] = ax.vy;
            ((SfScpMatrix *)outArg)->m[2][0] = ax.vz;
            ((SfScpMatrix *)outArg)->m[0][1] = ay.vx;
            ((SfScpMatrix *)outArg)->m[1][1] = ay.vy;
            ((SfScpMatrix *)outArg)->m[2][1] = ay.vz;
            ((SfScpMatrix *)outArg)->m[0][2] = az.vx;
            ((SfScpMatrix *)outArg)->m[1][2] = az.vy;
            ((SfScpMatrix *)outArg)->m[2][2] = az.vz;
            ((SfScpMatrix *)outArg)->t[0] = t.vx;
            ((SfScpMatrix *)outArg)->t[1] = t.vy;
            ((SfScpMatrix *)outArg)->t[2] = t.vz;
        }
    }
    return ok;
}
#endif


/* SF1 unit: demo_map_matches part 197 of 270 */
/* 0x80094DEC: CollisionBuildSweepBounds (authored name; retail-only routine with no counterpart in either MAP). Retail-only movement bounding box: builds the min/max corners from the start position, the movement vector (clamped to 0 on each side) and the XZ/Y spreads, using round-toward-zero 12-bit fixed-point scaling, offset by the radius on X/Z and by the low/high Y bounds. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void CollisionBuildSweepBounds(int32_t *pos, int32_t radius, int32_t low_y, int32_t high_y,
                  int32_t *move, int32_t spread_xz, int32_t spread_y, int32_t *box)
{
#define SF_BOX_FIX12(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_BOX_LO(a, s) ((a) <= 0 ? (a) - (s) : -(s))
#define SF_BOX_MAX0(a) ((a) < 0 ? 0 : (a))
    box[0] = pos[0] + SF_BOX_FIX12(SF_BOX_LO(move[0], spread_xz)) - radius;
    box[1] = low_y + SF_BOX_FIX12(SF_BOX_LO(move[1], spread_y));
    box[2] = pos[2] + SF_BOX_FIX12(SF_BOX_LO(move[2], spread_xz)) - radius;
    box[4] = pos[0] + SF_BOX_FIX12(SF_BOX_MAX0(move[0]) + spread_xz) + radius;
    box[5] = high_y + SF_BOX_FIX12(SF_BOX_MAX0(move[1]) + spread_y);
    box[6] = pos[2] + SF_BOX_FIX12(SF_BOX_MAX0(move[2]) + spread_xz) + radius;
}
#endif


/* SF1 unit: claude_mainb_r13_forced part 1 of 2 */
/* Claude SF1 matcher B round 13 (2026-12-13): FORCED MAIN matches (see each comment and the row's forced_match). Reconstructed
   from US retail SCUS_942.40. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x800950C4: sub_800950C4 (authored name; called by CollisionTestFaceContact when byte 56 stays set). Motion segment setup for an object state: when the limit reaches the duration, start/end points along the shape's direction (EGSMathFIXMul by duration - elapsed + offset and by duration) and their difference; otherwise the per-tick motion (EGSMathFIXDiv of motion by duration) scaled by elapsed - offset, start = step - motion, end = start, difference zero. offset = state->offset * 4096. The state is viewed through a block-scope struct #define over the byte pointer parameter (borderline, same convention as earlier MAIN rows). FORCED (shaping_local, 2 locals): the first FIXDiv result is held in a temporary and motion[1] is loaded before the scaled.x store, so the store fills the second FIXDiv call's delay slot like retail. Natural best 117/120 words (match-main r10c19, only that store slot differs). PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_800950C4(uint8_t *object)
{
    typedef struct {
        int32_t x, y, z, w;
    } MotionVector;
    typedef struct {
        uint8_t reserved[8];
        int16_t *direction;
    } MotionShape;
    typedef struct {
        uint8_t reserved[16];
        int32_t offset;
        int32_t motion[3];
        uint8_t reserved20[4];
        MotionShape *shape;
        uint8_t reserved28[12];
        int32_t limit;
        uint8_t reserved38[4];
        int32_t elapsed;
        int32_t duration;
        uint8_t reserved44[16];
        MotionVector start;
        MotionVector end;
        int32_t difference[3];
    } MotionState;
#define state ((MotionState *)object)
    MotionVector direction;
    MotionVector step;
    MotionVector scaled;
    int32_t offset = state->offset * 4096;
    int32_t duration = state->duration;
    int32_t elapsed = state->elapsed;
    int16_t *shapeDirection = state->shape->direction;

    if (state->limit >= duration) {
        int32_t time;

        time = duration - elapsed + offset;
        direction.x = shapeDirection[0];
        direction.y = shapeDirection[1];
        direction.z = shapeDirection[2];
        state->start.x = EGSMathFIXMul(direction.x, time);
        state->start.y = EGSMathFIXMul(direction.y, time);
        state->start.z = EGSMathFIXMul(direction.z, time);
        state->end.x = EGSMathFIXMul(direction.x, duration);
        state->end.y = EGSMathFIXMul(direction.y, duration);
        state->end.z = EGSMathFIXMul(direction.z, duration);
        state->difference[0] = state->start.x - state->end.x;
        state->difference[1] = state->start.y - state->end.y;
        state->difference[2] = state->start.z - state->end.z;
    } else {
        /* FORCED: shaping_local x, m1 - the first FIXDiv result is held in a temporary and motion[1] is loaded before the scaled.x
         * store, so the store lands in the second FIXDiv call's delay slot like retail (natural form: 117/120 words). */
        int32_t x = EGSMathFIXDiv(state->motion[0], duration);
        int32_t m1 = state->motion[1];

        scaled.x = x;
        scaled.y = EGSMathFIXDiv(m1, duration);
        scaled.z = EGSMathFIXDiv(state->motion[2], duration);
        step.x = EGSMathFIXMul(scaled.x, elapsed - offset);
        step.y = EGSMathFIXMul(scaled.y, elapsed - offset);
        step.z = EGSMathFIXMul(scaled.z, elapsed - offset);
        state->start.x = step.x - state->motion[0];
        state->start.y = step.y - state->motion[1];
        state->start.z = step.z - state->motion[2];
        state->end = state->start;
        state->difference[0] = 0;
        state->difference[1] = 0;
        state->difference[2] = 0;
    }
}
#endif


/* SF1 unit: demo_map_matches part 195 of 270 */
/* 0x800952A4: CollisionPointInsideEdges (authored name; retail-only routine with no counterpart in either MAP). Retail-only polygon edge test: walks the polygon edges and returns 0 as soon as the point lies outside an edge by more than the scaled margin (dot product against the octagonal-approximated edge length), otherwise 1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t CollisionPointInsideEdges(int32_t *pos, void *edges, int32_t margin)
{
    typedef struct SfEdgePoint {
        int32_t count;
        int32_t x;
        int32_t y;
        int32_t z;
    } SfEdgePoint;
    typedef struct SfEdgeVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfEdgeVec;
#define SF_EDGE_OCTAGON_LENGTH(v)                      \
    ({                                                 \
        int32_t sf_ax = (v).vx >= 0 ? (v).vx : -(v).vx; \
        int32_t sf_az = (v).vz >= 0 ? (v).vz : -(v).vz; \
        int32_t sf_sum = sf_ax + sf_az;                \
        int32_t sf_gap = sf_ax - sf_az;                \
        int32_t sf_half = sf_sum >> 1;                 \
        int32_t sf_quarter = sf_sum >> 2;              \
        if (sf_gap < 0)                                \
            sf_gap = sf_az - sf_ax;                    \
        if (sf_gap < sf_half)                          \
            sf_sum -= sf_quarter;                      \
        else if (sf_gap <= sf_half + sf_quarter)       \
            sf_sum -= sf_sum >> 3;                     \
        sf_sum;                                        \
    })
    SfEdgePoint *poly = (SfEdgePoint *)edges;
    SfEdgePoint *p;
    SfEdgePoint *q;
    SfEdgeVec normal;
    SfEdgeVec offset;
    struct {
        int32_t vx;
        int32_t vz;
    } dot;
    int32_t length;
    int32_t i;
    int32_t j;

    if (margin >= 0)
        margin >>= 12;
    else
        margin = -(-margin >> 12);
    for (i = 0; i < poly->count; i++) {
        p = &poly[i];
        j = i + 1;
        if (j == poly->count)
            j = 0;
        q = poly + j;
        normal.vx = p->z - q->z;
        normal.vz = q->x - p->x;
        length = SF_EDGE_OCTAGON_LENGTH(normal) < 2 ? 1 : SF_EDGE_OCTAGON_LENGTH(normal);
        offset.vx = pos[0] - p->x;
        offset.vz = pos[2] - p->z;
        dot.vx = offset.vx * normal.vx + offset.vz * normal.vz;
        if (dot.vx > margin * length)
            return 0;
    }
    return 1;
#undef SF_EDGE_OCTAGON_LENGTH
}
#endif


/* SF1 unit: claude_mainb_r15_forced */
/* Claude SF1 matcher B round 15 (2026-12-13): FORCED MAIN matches (forced_match rows; every steering construct is marked FORCED).
   Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80095464: CollisionPointInFace (retail-only, no prototype MAP name; next to the shadow code). Point-in-face test: projects the face onto the plane of the dominant axis of its normal (largest of abs(normal) via MAX), takes the point's two other coordinates in whole units (rounded toward zero; the leading one negated when the normal points the positive way, with the edge differences flipped to keep the winding) and the vertex offsets from vertex 0, then returns CollisionPointInsideEdges(probe, projected, margin). Written fresh from the retail disassembly (Copilot draft round193-polygon-projection.c scored 4/354): abs() is the libc builtin (gcc expand_abs gives retail's move/negu pattern), MAX/WHOLE/REVERSE are block-local macros. FORCED (shaping_local, 1 construct): an unused 8-byte local only gives retail's 128-byte frame; natural form 350/354 words (frame 120). PS1-only. */
#ifdef SF_PS1_MATCHING
uint8_t CollisionPointInFace(int32_t *point, void *faceArg, int32_t margin)
{
    typedef struct SfPpVertex {
        int16_t x, y, z;
    } SfPpVertex;
    typedef struct SfPpFace {
        int32_t count;
        uint32_t pad04;
        SfPpVertex *normal;
        uint8_t pad0c[8];
        SfPpVertex *points[5];
    } SfPpFace;
    typedef struct SfPpPoint {
        int32_t count, x, y, z;
    } SfPpPoint;
    extern int abs(int);
    extern int32_t CollisionPointInsideEdges(int32_t *probe, SfPpPoint *points, int32_t margin);
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define WHOLE(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
#define REVERSE(v) ((v) >= 0 ? -((v) >> 12) : -(v) >> 12)
    SfPpFace *face = faceArg;
    SfPpVertex *normal;
    int32_t probe[4];
    SfPpPoint projected[5];
    /* FORCED: shaping_local - spare is never referenced; it only gives the 128-byte frame retail reserves (8 dead bytes above
       projected). Without it the frame is 120 bytes: 350/354 words, the only difference. */
    SfPpVertex spare;
    int32_t ax, ay, az, largest;
    int32_t i;

    normal = face->normal;
    ax = abs(normal->x);
    ay = abs(normal->y);
    az = abs(normal->z);
    largest = MAX(ax, MAX(ay, az));
    projected[0].count = face->count;
    if (largest == ax) {
        if (face->normal->x < 0) {
            probe[0] = WHOLE(point[1]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[i]->y - face->points[0]->y;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        } else {
            probe[0] = REVERSE(point[1]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[0]->y - face->points[i]->y;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        }
    } else if (largest == ay) {
        if (face->normal->y >= 0) {
            probe[0] = WHOLE(point[0]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[i]->x - face->points[0]->x;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        } else {
            probe[0] = REVERSE(point[0]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[0]->x - face->points[i]->x;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        }
    } else {
        if (face->normal->z < 0) {
            probe[0] = WHOLE(point[0]);
            probe[2] = WHOLE(point[1]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[i]->x - face->points[0]->x;
                projected[i].z = face->points[i]->y - face->points[0]->y;
            }
        } else {
            probe[0] = REVERSE(point[0]);
            probe[2] = WHOLE(point[1]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[0]->x - face->points[i]->x;
                projected[i].z = face->points[i]->y - face->points[0]->y;
            }
        }
    }
    return CollisionPointInsideEdges(probe, projected, margin);
#undef MAX
#undef WHOLE
#undef REVERSE
}
#endif

/* SF1 unit: demo_map_matches part 266 of 270 */
#ifdef SF_PS1_MATCHING
/* 0x800959EC, two-pass camera collision. Adapted for US retail from the
 * team's camera sweep draft and the permitted MrSapps/UnfilteredSyphon
 * 76bbd940 GameCamCollide in gamecam.c. See docs/UPSTREAM.md.
 * FORCED: asm_barrier keeps the list head and face assignment in place.
 * shaping_local preserves the dot spill, bounds result and spread comparison.
 * volatile repeats each edge pointer read. offset_arithmetic covers the
 * pre-test owner fetch. spelled_arithmetic preserves wrapping and Q12 shifts. */
uint8_t GameCamCollide(int32_t *start, int32_t *step, int32_t *direction, int32_t *end)
{
    typedef struct {
        int32_t v[3];
        uint32_t : 32; /* Only three axes have values in the four-word copy. */
    } Vector;
    typedef struct {
        int16_t v[3];
        uint16_t flags;
    } Point;
    typedef struct {
        int32_t vertices, reserved4;
        const Point *normal;
        Point embedded;
        const Point *point[4];
    } Face;
    typedef struct Link {
        uint32_t reserved0;
        struct Link *next;
        Face face;
    } Link;
    typedef struct {
        Vector position;
        int32_t radius;
        Vector movement;
        const Face *face;
        int32_t bias, limit, scale, slide_limit;
        uint8_t hit, reserved57[3];
        int32_t offset_dot, approach_dot;
        Vector contact;
        Vector correction, other, difference;
    } Clip;
    typedef struct {
        uint8_t reserved[40];
        Link *faces;
    } Shape;
    typedef struct {
        uint8_t reserved0[2];
        int16_t id;
        uint8_t reserved4[4];
        Shape *shape;
        uint8_t reserved12[22];
        uint8_t kind;
    } Actor;
    extern const Vector D_800135C4;
    extern int32_t gCASJoystickGobjID;
    extern int32_t SfGameCameraGetModeWord5C(void);
    extern void CollisionBuildSweepBounds(int32_t *, int32_t, int32_t, int32_t, int32_t *, int32_t, int32_t, int32_t *);
    extern void CollisionTestFaceContact(uint8_t *);
    Vector normal_step;
    Clip clip;
    int32_t bounds[8];
    uint8_t collided = 0;
    Actor *camera_actor = (Actor *)(uintptr_t)GameCameraGetPrimaryGobj();
    int32_t camera_mode = GameCameraGetMode();
    int32_t camera_submode = SfGameCameraGetModeWord5C();
    uint32_t pass;

#define Q12(v) ((v) >= 0 ? (v) >> 12 : (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)(v)) >> 12)))
#define ADDR(p) ((uint32_t)(uintptr_t)(p))
#define IN_BOUNDS3(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis]) &&               \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4]))
#define IN_BOUNDS4(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis] ||                \
      p3->v[axis] >= bounds[axis]) &&                                                                             \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4] || p3->v[axis] <= bounds[(axis) + 4]))

    GTEMath_VectorNormal(ADDR(step), ADDR(&normal_step));
    for (pass = 0; pass < 2; ++pass) {
        Vector shift = D_800135C4, positive = D_800135C4, negative = D_800135C4;
        int32_t spread;
        uint32_t list;
        /* Sweep first, then resolve penetration at the corrected endpoint. */
        if (!pass) {
            int32_t bias, limit, scale;
            clip.position = *(const Vector *)start;
            clip.radius = 0;
            clip.movement.v[0] = (uint32_t)step[0] << 12;
            clip.movement.v[1] = (uint32_t)step[1] << 12;
            clip.movement.v[2] = (uint32_t)step[2] << 12;
            clip.bias = 0;
            clip.limit = 0;
            clip.scale = 0x10000;
            clip.slide_limit = 0;
            end[0] = (uint32_t)start[0] + step[0];
            end[1] = (uint32_t)start[1] + step[1];
            end[2] = (uint32_t)start[2] + step[2];
#define CABS(x) ((x) >= 0 ? (x) : (int32_t)(0u - (uint32_t)(x)))
#define CMAX(x, y) ((x) < (y) ? (y) : (x))
            bias = CABS(clip.bias);
            limit = CABS(clip.limit);
            scale = CABS(clip.scale);
            if (bias < CMAX(limit, scale))
                spread = CMAX(CABS(clip.limit), CABS(clip.scale));
            else
                spread = CABS(clip.bias);
            CollisionBuildSweepBounds(clip.position.v, clip.radius, (uint32_t)clip.position.v[1] - clip.radius,
                         (uint32_t)clip.position.v[1] + clip.radius, clip.movement.v, spread, spread, bounds);
        } else {
            clip.position = *(const Vector *)end;
            clip.radius = 80;
            clip.bias = 0x8000;
            clip.limit = 0x20000;
            clip.scale = 0x10000;
            clip.movement.v[0] = 0;
            clip.movement.v[1] = 0;
            clip.movement.v[2] = 0;
            clip.slide_limit = 0;
            spread = 0x20000;
            CollisionBuildSweepBounds(clip.position.v, clip.radius, (uint32_t)clip.position.v[1] - clip.radius,
                         (uint32_t)clip.position.v[1] + clip.radius, clip.movement.v, spread, spread, bounds);
        }
        for (list = 0; list < 2; ++list) {
            Link *node;
            if (!list)
                node = (Link *)gCameraAnim.model_28;
            else {
                node = 0;
                if (camera_actor && camera_actor->id == gCASJoystickGobjID)
                    node = camera_actor->shape->faces;
            }

            if ((int32_t)(uintptr_t)node >= 0)
                continue;
            /* Retain the list walk after the address sign test. */
            __asm__("" : "=r"(node) : "0"(node));
            for (; node; node = node->next) {
                const Face *face = &node->face;
                int32_t id = (((uint32_t)face->embedded.flags << 18) >> 22) - 1;
                const Point *p0, *p1, *p2;
                int32_t j;
                uint32_t owner;
                clip.face = face;
                __asm__("" : : "m"(clip.face));
                /* The ID is one-based in bits 4..13. For a static face, retail
                 * fetches a word 24 bytes before the object table in the loaded
                 * world, but never interprets that word as an actor. */
                owner = *(const uint32_t *)((uint32_t)gameObjectsInfo + (uint32_t)id * 76u + 52u);
                if (id >= 0 && (uint32_t)(((const Actor *)owner)->kind - 1) < 2 &&
                    (camera_mode != 12 || camera_submode != 2))
                    continue;
                p0 = clip.face->point[0];
                p1 = clip.face->point[1];
                p2 = clip.face->point[2];
                {
                    uint8_t inside;
                    if (clip.face->vertices == 3) {
                        if (IN_BOUNDS3(1) && IN_BOUNDS3(0) && IN_BOUNDS3(2))
                            goto keep;
                        else
                            goto skip;
                    } else if (clip.face->vertices == 4) {
                        const Point *p3 = clip.face->point[3];
                        if (IN_BOUNDS4(1) && IN_BOUNDS4(0) && IN_BOUNDS4(2))
                            goto keep;
                    }
                skip:
                    inside = 0;
                    goto checked;
                keep:
                    inside = 1;
                checked:
                    if (!inside)
                        continue;
                }
                if (pass == 1) {
                    int32_t dot;
                    (void)&dot; /* Keep the intermediate in the probe frame. */
                    dot = clip.face->normal->v[0] * (uint32_t)direction[0] +
                          clip.face->normal->v[1] * (uint32_t)direction[1] +
                          clip.face->normal->v[2] * (uint32_t)direction[2];
                    dot = Q12(dot);
#define ANGLE(x) ((x) >= -4096 ? (x) : -4096)
#define RADIUS(x) ((4096 - ANGLE(x)) >= 6145 ? (120 << 12) : 80 * (4096 - ANGLE(x)))
                    clip.radius = Q12(RADIUS(dot));
                    dot = clip.face->normal->v[0] * (uint32_t)normal_step.v[0] +
                          clip.face->normal->v[1] * (uint32_t)normal_step.v[1] +
                          clip.face->normal->v[2] * (uint32_t)normal_step.v[2];
                    dot = Q12(dot);
                    dot = (int32_t)(0u - (uint32_t)dot);
                    clip.limit = 32 * Q12(3723 * (ANGLE(dot) + 409));
                }
                CollisionTestFaceContact((uint8_t *)&clip);
                /* Reject nonzero edge lengths below 24. */
                if (clip.hit == 1) {
                    for (j = 0; j < clip.face->vertices; ++j) {
                        int32_t next = j == clip.face->vertices - 1 ? 0 : j + 1;
                        Vector edge;
                        int32_t length;
#define EDGE_POINT(index) (*(const Point *volatile *)&clip.face->point[(index)])
                        edge.v[0] = EDGE_POINT(next)->v[0] - EDGE_POINT(j)->v[0];
                        edge.v[1] = EDGE_POINT(next)->v[1] - EDGE_POINT(j)->v[1];
                        edge.v[2] = EDGE_POINT(next)->v[2] - EDGE_POINT(j)->v[2];
#undef EDGE_POINT
                        EGSMathFIX_VectorModulus(edge.v, &length);
                        if (((uint32_t)length - 1u) < 23) {
                            clip.hit = 0;
                            break;
                        }
                    }
                }
                if (clip.hit) {
                    collided = 1;
                    if (!pass) {
                        clip.movement.v[0] += (uint32_t)clip.correction.v[0];
                        clip.movement.v[1] += (uint32_t)clip.correction.v[1];
                        clip.movement.v[2] += (uint32_t)clip.correction.v[2];
                        shift.v[0] += (uint32_t)clip.correction.v[0];
                        shift.v[1] += (uint32_t)clip.correction.v[1];
                        shift.v[2] += (uint32_t)clip.correction.v[2];
                    } else {
                        if (clip.correction.v[0] > positive.v[0])
                            positive.v[0] = clip.correction.v[0];
                        if (clip.correction.v[0] < negative.v[0])
                            negative.v[0] = clip.correction.v[0];
                        if (clip.correction.v[1] > positive.v[1])
                            positive.v[1] = clip.correction.v[1];
                        if (clip.correction.v[1] < negative.v[1])
                            negative.v[1] = clip.correction.v[1];
                        if (clip.correction.v[2] > positive.v[2])
                            positive.v[2] = clip.correction.v[2];
                        if (clip.correction.v[2] < negative.v[2])
                            negative.v[2] = clip.correction.v[2];
                    }
                }
            }
        }
        if (pass == 1) {
            shift.v[0] = (uint32_t)positive.v[0] + negative.v[0];
            shift.v[1] = (uint32_t)positive.v[1] + negative.v[1];
            shift.v[2] = (uint32_t)positive.v[2] + negative.v[2];
        }
        shift.v[0] = Q12(shift.v[0]);
        shift.v[1] = Q12(shift.v[1]);
        shift.v[2] = Q12(shift.v[2]);
        end[0] += (uint32_t)shift.v[0];
        end[1] += (uint32_t)shift.v[1];
        end[2] += (uint32_t)shift.v[2];
    }
#undef RADIUS
#undef ANGLE
#undef CABS
#undef CMAX
#undef IN_BOUNDS4
#undef IN_BOUNDS3
#undef ADDR
#undef Q12
    return collided;
}
#endif


/* SF1 unit: demo_map_matches part 250 of 270 */
/* US retail 0x80096708: checks a movement segment against a plane and records the corrected contact offset. */
#ifdef SF_PS1_MATCHING
void CollisionTestPlaneContact(uint8_t *record)
{
    typedef struct { int32_t x, y, z, pad; } SfPlaneVector;
    typedef struct {
        uint8_t unused00[8];
        const int16_t *normal;
        uint8_t unused0c[8];
        const int16_t *origin;
    } SfContactPlane;
    typedef struct {
        SfPlaneVector origin;
        int32_t clearance;
        SfPlaneVector travel;
        const SfContactPlane *plane;
        int32_t upper_limit, lower_limit, unused30, correction_limit;
        uint8_t hit;
        int32_t offset_dot, approach_dot;
        SfPlaneVector contact;
    } SfPlaneContact;
    extern int32_t EGSMathFIXDiv(int32_t numerator, int32_t denominator);
    SfPlaneContact *context = (SfPlaneContact *)record;
    SfPlaneVector normal, travel, offset, correction, contact;
    struct { int32_t approach, depth, fraction; } projection;
    int32_t clearance, approach, limit, depth, depth_xy, depth_z;

#define SF_WHOLE_FIXED(value) ((value) >= 0 ? (value) >> 12 : -(-(value) >> 12))
    context->hit = 0;
    normal.x = context->plane->normal[0];
    normal.y = context->plane->normal[1];
    normal.z = context->plane->normal[2];
    travel.x = SF_WHOLE_FIXED(context->travel.x);
    travel.y = SF_WHOLE_FIXED(context->travel.y);
    travel.z = SF_WHOLE_FIXED(context->travel.z);
    projection.approach = -(travel.x * normal.x + travel.y * normal.y + travel.z * normal.z);
    if (projection.approach < -21696)
        return;

    offset.x = context->origin.x - context->plane->origin[0];
    offset.y = context->origin.y - context->plane->origin[1];
    offset.z = context->origin.z - context->plane->origin[2];
    depth_xy = offset.x * normal.x + offset.y * normal.y;
    depth_z = offset.z * normal.z;
    offset.x = (int32_t)((uint32_t)offset.x << 12);
    offset.y = (int32_t)((uint32_t)offset.y << 12);
    offset.z = (int32_t)((uint32_t)offset.z << 12);
    clearance = (int32_t)((uint32_t)context->clearance << 12);
    projection.depth = depth_xy + depth_z;
    if (context->upper_limit < projection.depth - projection.approach - clearance)
        return;
    if (projection.depth < -context->lower_limit)
        return;

    context->hit = 1;
    approach = projection.approach;
    limit = context->correction_limit;
    depth = projection.depth;
    context->offset_dot = depth;
    context->approach_dot = approach;
    if (limit >= approach) {
        correction.x = EGSMathFIXMul(normal.x, approach - depth);
        correction.y = EGSMathFIXMul(normal.y, projection.approach - projection.depth);
        correction.z = EGSMathFIXMul(normal.z, projection.approach - projection.depth);
        contact.x = context->travel.x + correction.x;
        contact.y = context->travel.y + correction.y;
        contact.z = context->travel.z + correction.z;
    } else {
        int32_t fraction = EGSMathFIXDiv(depth, approach);
        int32_t x = context->travel.x;
        int32_t y, fraction_y, contact_x;
        projection.fraction = fraction;
        contact_x = EGSMathFIXMul(x, fraction);
        y = context->travel.y;
        fraction_y = projection.fraction;
        contact.x = contact_x;
        contact.y = EGSMathFIXMul(y, fraction_y);
        contact.z = EGSMathFIXMul(context->travel.z, projection.fraction);
    }
    context->contact.x = offset.x + contact.x;
    context->contact.y = offset.y + contact.y;
    context->contact.z = offset.z + contact.z;
#undef SF_WHOLE_FIXED
}
#endif


/* SF1 unit: claude_main_r1 part 20 of 29 */
/* 0x80096A30: CollisionTestFaceContact (retail inventory name). Updates an object with CollisionTestPlaneContact, then while its byte 56 is set re-evaluates it with CollisionPointInFace and calls sub_800950C4 when it stays set. Match-main round 2, reconstructed from the US retail executable. */
void CollisionTestFaceContact(uint8_t *obj)
{
    extern void CollisionTestPlaneContact(uint8_t *obj);
    extern uint8_t CollisionPointInFace(uint8_t *a, int32_t b, int32_t c);
    extern void sub_800950C4(uint8_t *obj);

    CollisionTestPlaneContact(obj);
    if (obj[56]) {
        obj[56] = CollisionPointInFace(obj + 68, *(int32_t *)(obj + 36), *(int32_t *)(obj + 48));
        if (obj[56])
            sub_800950C4(obj);
    }
}


/* SF1 unit: demo_map_matches part 269 of 270 */
#ifdef SF_PS1_MATCHING
/* 0x80096A90, classify and resolve detector contacts against the face list.
 * US retail reconstruction from the team contact draft. Compared with
 * MrSapps/UnfilteredSyphon 76bbd940 CollisionDetectorCollideFaces in
 * collision.c with the author's permission. See docs/UPSTREAM.md.
 * FORCED: register_hint and asm_barrier preserve endpoint and vertex
 * lifetimes and the active face across the box call. shaping_local
 * retains the dot product store and separate per-end radius products.
 * volatile keeps the first hit read after the probe. offset_arithmetic
 * locates packed flag words and owner records. spelled_arithmetic keeps
 * the retail fixed-point scaling and sign handling. */
void CollisionDetectorCollideFaces(SfCdGobj *actor_input, SfCdDet *detector_input, int32_t correction_limit, void *slots_input,
                  int32_t *count)
{
    typedef struct {
        int16_t v[3];
        uint16_t flags;
    } Vertex;
    typedef union {
        Vertex xyz;
        uint32_t words[2];
    } PackedVertex;
    typedef struct {
        int32_t count;
        uint8_t *flags;
        Vertex *normal;
        PackedVertex embedded;
        Vertex *verts[4];
    } Polygon;
    typedef struct Face {
        struct Face *prev, *next;
        Polygon polygon;
    } Face;
    typedef struct {
        int32_t x, y, z;
        uint32_t : 32;
    } Vector;
    typedef struct {
        uint8_t prefix[404];
        uint32_t flags;
    } ActorState;
    typedef struct {
        uint32_t flags, unused;
        uint8_t type;
    } Classification;
    typedef struct {
        uint16_t unused;
        int16_t id;
        uint8_t prefix[8];
        ActorState *state;
        Classification *classification;
    } Actor;
    typedef struct {
        uint8_t prefix[20];
        int32_t radius, height;
        uint8_t body[288];
        union {
            Vector vector;
            int32_t words[4];
        } position;
        Vector move, result;
    } Detector;
    typedef struct {
        int32_t count;
        Vector points[4];
        Vector normal;
        uint8_t body[40];
        int32_t parameter_a, parameter_b, unknown, elapsed;
        Polygon *polygon;
    } Collision;
    extern void *sub_80097F98(void *);
    extern void CollisionBuildSweepBounds(int32_t *, int32_t, int32_t, int32_t, int32_t *, int32_t, int32_t, int32_t *);
    extern void CollisionTestFaceContact(uint8_t *);
    register Detector *detector __asm__("$23") = (Detector *)(void *)detector_input;
    Vector lo, hi;
    union {
        Vector vec[3];
        int32_t words[12];
    } motion;

    int32_t bounds[8];
    typedef struct {
        Vector origin;
        int32_t clearance;
        Vector travel;
        void *plane;
        int32_t upper_limit, lower_limit, tolerance, correction_limit;
        uint8_t hit;
        int32_t elapsed, duration;
        Vector intercept, start, end;
        Vector difference;
    } Contact;

    register Polygon *poly __asm__("$22");
    Vertex **v;
    Classification *classification;

    register int32_t k __asm__("$2");
    int32_t magnitudeB;
    int32_t magnitudeT;

    int32_t radius;

    uint8_t empty;

    int32_t one;
    Face *face;
    int32_t vertexCount;
    int32_t slope;

    register int32_t tolerance __asm__("$2");
    int32_t ownerIndex;
    uint32_t solidAddr;
    int32_t solidBit;
    SfFlInfo *owner;
    extern void sub_80015364(uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void CollisionCopyPolygonPoints(uint8_t *, uint8_t *);
    int32_t modelClass;
    int32_t actorId;
    int32_t objectId;
    int32_t vertexIndex;
    Vertex **vertex;
    register uintptr_t nextVertex __asm__("$6");

    register int32_t dx __asm__("$4");
    register int32_t dy __asm__("$5");
    register int32_t dz __asm__("$2");
    register int32_t px __asm__("$2");
    register int32_t py __asm__("$2");
    int32_t pz;
    register int32_t az __asm__("$6");

    int32_t swap;
    Classification *traits;
    uint32_t fakeAddr;
    int32_t fakeBit;
    int32_t contactIndex;
    Collision **slot;
    uintptr_t priorAddr;
    int32_t priorBit;
    int32_t otherX;
    int32_t normalX;
    int32_t dotX;
    int32_t dotY;
    Collision *output;
    int32_t contactClass;

    ActorState *movement;
    int32_t preferTop;
    int32_t *origin;

    Contact record;
    extern const Vector D_800135C4;

    Vector positive, negative;
    Vector edge, length;

    int32_t bottomThreshold, topThreshold;
    register int32_t slideLimit __asm__("$16");

    int32_t dot;
    Actor *actor;
    Collision **slots;
    uint8_t collect;
    Face *head;
    int32_t scaleB, scaleT, radB, radT;
    int32_t spreadB, spreadT;
    char onGround;
    char onSteep;
    uint8_t onWall;
    uint32_t pass;
    int32_t lastOwner;
    char fixedTolerance;
    int32_t floorMinimum;
    int32_t wordIndex;
    int32_t bitOffset;

    __asm__("" : : "r"(detector) : "$16");
    /* Keep the stored intermediate of the duplicate normal test. */
    (void)&dot;
    actor = (Actor *)(void *)actor_input;
    slots = slots_input;
    onGround = 0;
    onSteep = 0;
    onWall = 0;
    lastOwner = -1;
    fixedTolerance = 0;
    classification = actor->classification;
    __asm__("" : "=rm"(actor), "=rm"(slots) : "0"(actor), "1"(slots));
    slideLimit = correction_limit;
    if (classification->type == 9 || (classification->flags & 0x400) != 0)
        fixedTolerance = 1;
    positive = D_800135C4;
    negative = D_800135C4;
    collect = 0;
    if (count)
        collect = slots != 0;
    if (collect)
        *count = 0;
    /* Sweep both detector endpoints. The orientation draft uses a
     * single radius product, but the US routine evaluates each end. */
    head = sub_80097F98(actor);
    hi = detector->position.vector;
    lo = hi;
    lo.y -= (uint32_t)detector->radius;
    hi.y += (uint32_t)detector->radius + detector->height;

    motion.vec[0] = detector->move;
    radB = detector->radius;
    radT = detector->radius;
    motion.vec[1] = lo;
    motion.vec[1].y += (uint32_t)radB;
    motion.vec[2] = hi;
    motion.vec[2].y -= (uint32_t)radT;

#define SF_TOUCH_MAX(a, b) ((a) < (b) ? (b) : (a))
#define SF_TOUCH_MAXF(a, b) ((a) > (b) ? (a) : (b))
    k = (int32_t)(1228u * (uint32_t)radB);

    magnitudeB = (k >= 0) ? k : (int32_t)(0u - (uint32_t)k);
    scaleB = k;
    spreadB = SF_TOUCH_MAXF(SF_TOUCH_MAX(magnitudeB, 26208), 19648);
    k = (int32_t)(1228u * (uint32_t)radT);

    magnitudeT = (k >= 0) ? k : (int32_t)(0u - (uint32_t)k);
    scaleT = k;
    spreadT = SF_TOUCH_MAXF(SF_TOUCH_MAX(magnitudeT, 26208), 19648);
#define SF_TOUCH_FIX12(v) ((v) >= 0 ? (v) >> 12 : -((int32_t)(0u - (uint32_t)(v)) >> 12))
#define SF_TOUCH_POS(v) ((v) >= 0 ? (v) : 0)

    bottomThreshold =
        motion.words[5] + (uint32_t)SF_TOUCH_FIX12((int32_t)((uint32_t)SF_TOUCH_POS(motion.words[1]) + spreadB));
    topThreshold = motion.words[9] +
                   (uint32_t)SF_TOUCH_FIX12((motion.words[1] <= 0 ? (int32_t)((uint32_t)motion.words[1] - spreadT)
                                                                  : (int32_t)(0u - (uint32_t)spreadT)));
    origin = detector->position.words;
    radius = radT;
    if (radB >= radT)
        radius = radB;

    preferTop = spreadB < spreadT;
    CollisionBuildSweepBounds(origin, radius, lo.y, hi.y, motion.words, (preferTop == 0 ? spreadB : spreadT),
                 (preferTop == 0 ? spreadB : spreadT), bounds);

    record.upper_limit = 19648;
    record.tolerance = 26208;
    record.correction_limit = slideLimit;
    __asm__("" : "=r"(face) : "0"(head));
    /* Mark triangles and quads that overlap the swept box. */
    for (; face; face = face->next) {
        uint16_t *info;
#define IN_BOUNDS3(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis]) &&               \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4]))
#define IN_BOUNDS4(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis] ||                \
      p3->v[axis] >= bounds[axis]) &&                                                                             \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4] || p3->v[axis] <= bounds[(axis) + 4]))

        const Vertex *p0, *p1, *p2;
        uint32_t flag;
        uint32_t bit;
        poly = &face->polygon;
        __asm__("" : : "r"(poly));
        info = &face->polygon.embedded.xyz.flags;
        flag = (uintptr_t)info;
        bit = 0;
        if (flag & 3u) {
            bit = (flag & 3u) * 8u;
            flag &= ~3u;
        }
        {
            uint32_t ignored = *(uint32_t *)flag & (1u << bit);
            __asm__("" : : "r"(ignored));
            if (ignored)
                goto next_face;
        }
        p0 = face->polygon.verts[0];
        p1 = face->polygon.verts[1];
        p2 = face->polygon.verts[2];
        {
            uint8_t inside;
            if (face->polygon.count == 3) {
                if (IN_BOUNDS3(1) && IN_BOUNDS3(0) && IN_BOUNDS3(2))
                    goto keep;
                else
                    goto skip;
            } else if (face->polygon.count == 4) {
                const Vertex *p3 = face->polygon.verts[3];
                if (IN_BOUNDS4(1) && IN_BOUNDS4(0) && IN_BOUNDS4(2))
                    goto keep;
            }
        skip:
            inside = 0;
            goto checked;
        keep:
            inside = 1;
        checked:
            if (inside != 1)
                goto next_face;
        }
        {
            vertexCount = poly->count;
            v = poly->verts;
            *info |= 2u;
            if (v[0]->v[1] <= bottomThreshold || v[1]->v[1] <= bottomThreshold || v[2]->v[1] <= bottomThreshold ||
                (vertexCount == 4 && v[3]->v[1] <= bottomThreshold))
                *info |= 8u;
            if (v[0]->v[1] >= topThreshold || v[1]->v[1] >= topThreshold || v[2]->v[1] >= topThreshold ||
                (vertexCount == 4 && v[3]->v[1] >= topThreshold))
                *info |= 4u;
        }
    next_face:;
    }
    __asm__("" : : : "$10");
    /* Test the upper end first. The second pass also checks the
     * lowest accepted vertex before trying a floor correction. */
    pass = 0;
    one = 1;
    floorMinimum = (uint32_t)bottomThreshold - 20u;
    do {
        face = head;
        __asm__("" : : "r"(face));
        if (head) {
            do {
                poly = &face->polygon;
                if ((face->polygon.embedded.xyz.flags & 2) != 0) {
                    __asm__("" : : "r"(poly));
                    vertexCount = face->polygon.count;
                    slope = face->polygon.embedded.xyz.v[1];
                    v = poly->verts;
                    record.hit = 0;
                    if (pass == one) {
                        if ((face->polygon.embedded.xyz.flags & 8) != 0 && slope >= -2047 &&
                            (slope >= 2896 || v[0]->v[1] >= floorMinimum || v[1]->v[1] >= floorMinimum ||
                             v[2]->v[1] >= floorMinimum || (vertexCount == 4 && v[3]->v[1] >= floorMinimum))) {
                            record.plane = poly;
                            record.origin = motion.vec[1];
                            record.travel = detector->move;
                            record.tolerance = 26208;
                            record.lower_limit = scaleB;
                            record.clearance = radB;

                            CollisionTestFaceContact((uint8_t *)&record);
                            __asm__ volatile("" : : "m"(record.hit));
                        }
                    } else if ((face->polygon.embedded.xyz.flags & 4) != 0 && slope < 2048) {
                        record.plane = poly;
                        record.origin = motion.vec[2];
                        record.travel = detector->move;
                        record.lower_limit = scaleT;
                        if (!fixedTolerance)
                            tolerance = (int32_t)((uint32_t)radT << 11);
                        else
                            tolerance = 26208;
                        __asm__("" : : "r"(tolerance));
                        record.tolerance = tolerance;
                        __asm__("" : : "m"(record.tolerance));
                        record.clearance = radT;

                        CollisionTestFaceContact((uint8_t *)&record);
                    }
                    if (record.hit) {
                        ownerIndex = (int32_t)(((uint32_t)poly->embedded.xyz.flags << 18) >> 22) - 1;
                        if (ownerIndex >= 0) {
                            solidAddr = (uintptr_t)&poly->embedded.xyz.flags;
                            if (ownerIndex != lastOwner) {
                                solidBit = 14;
                                if ((solidAddr & 3) != 0) {
                                    solidBit = 8 * (solidAddr & 3) + 14;
                                    solidAddr &= 0xFFFFFFFC;
                                }
                                wordIndex = solidBit >> 5;
                                solidBit &= 31;
                                if ((*(uint32_t *)(solidAddr + 4u * (uint32_t)wordIndex) &
                                     ((uint32_t)one << solidBit)) != 0) {
                                    owner = (SfFlInfo *)((uint32_t)ownerIndex * 76u + (uintptr_t)gameObjectsInfo);
                                    if (owner->runtime->npcState != 7) {
                                        if (ownerIndex == 666 ||
                                            (modelClass = gameObjectsModelInfo[owner->modelIndex].class_00,
                                             modelClass != 32) &&
                                                modelClass != 55) {
                                            actorId = actor->id;
                                            objectId = ownerIndex;
                                            sub_80015364(0x1Au, 1u, actorId, objectId, 0, 0, 0, 0);
                                        }
                                    }
                                }
                            }
                        }
                        lastOwner = ownerIndex;
                        if (record.hit == one) {
                            if (slope >= 2897) {
                                int32_t last;
                                /* The final edge wraps back to the first vertex. */
                                for (vertexIndex = 0; vertexIndex < vertexCount; ++vertexIndex) {
                                    last = vertexCount - 1;
                                    vertex = &v[vertexIndex];
                                    nextVertex = (vertexIndex != last) ? vertexIndex + 1 : 0;
                                    nextVertex = nextVertex * 4u + (uintptr_t)v;
                                    __asm__("" : "=r"(nextVertex) : "0"(nextVertex));
                                    dx = (*(Vertex **)nextVertex)->v[0];
                                    px = (*vertex)->v[0];
                                    dx -= px;
                                    edge.x = dx;
                                    dy = (*(Vertex **)nextVertex)->v[1];
                                    py = (*vertex)->v[1];
                                    if (dx < 0)
                                        dx = -dx;
                                    length.x = dx;
                                    __asm__("" : : "m"(length.x));
                                    dy -= py;
                                    edge.y = dy;
                                    dz = (*(Vertex **)nextVertex)->v[2];
                                    pz = (*vertex)->v[2];
                                    if (dy < 0)
                                        dy = -dy;
                                    length.y = dy;
                                    dz -= pz;
                                    az = dz;
                                    if (dz < 0)
                                        az = -az;
                                    edge.z = dz;
                                    length.z = az;
                                    if (length.x < length.y) {
                                        swap = length.x;
                                        length.x = length.y;
                                        length.y = swap;
                                    }
                                    if (length.x < length.z) {
                                        swap = length.x;
                                        length.x = length.z;
                                        length.z = swap;
                                    }
                                    if ((uint32_t)(length.x + ((length.y + length.z) >> 2) - 1) < 0xA)
                                        record.hit = 0;
                                }
                            }
                            if (record.hit == one) {
                                if (ownerIndex >= 0 && ownerIndex != 666 &&
                                    gameObjectsModelInfo[gameObjectsInfo[ownerIndex].definition_00].class_00 ==
                                        55) {
                                    traits = actor->classification;
                                    if ((traits->flags & 8) != 0 || traits->type == 8 ||
                                        (traits->flags & 0x400) != 0)
                                        record.hit = 0;
                                }
                                fakeAddr = (uintptr_t)&poly->embedded.xyz.flags;
                                if (record.hit == one) {
                                    fakeBit = 15;
                                    if ((fakeAddr & 3) != 0) {
                                        fakeBit = 8 * (fakeAddr & 3) + 15;
                                        fakeAddr &= 0xFFFFFFFC;
                                    }
                                    wordIndex = fakeBit >> 5;
                                    fakeBit &= 31;
                                    if ((*(uint32_t *)(fakeAddr + 4u * (uint32_t)wordIndex) &
                                         ((uint32_t)one << fakeBit)) == 0) {
                                        /* Reject an opposing contact already in the list. */
                                        for (contactIndex = 0; contactIndex < *count; ++contactIndex) {
                                            slot = &slots[contactIndex];
                                            if (record.elapsed < 20960 || (*slot)->elapsed < 20960) {
                                                register uint32_t flagWord __asm__("$2");
                                                priorAddr = (uintptr_t) & (*slot)->polygon->embedded.xyz.flags;
                                                priorBit = 15;
                                                if ((priorAddr & 3) != 0) {
                                                    bitOffset = 8 * (priorAddr & 3);
                                                    __asm__("" : : "r"(bitOffset));
                                                    priorBit = bitOffset + 15;
                                                    priorAddr &= 0xFFFFFFFC;
                                                }
                                                __asm__("" : : "r"(priorAddr), "r"(priorBit));
                                                wordIndex = priorBit >> 5;
                                                priorBit &= 31;
                                                flagWord = *(uint32_t *)(priorAddr + 4u * (uint32_t)wordIndex);
                                                __asm__("" : : "r"(flagWord));
                                                if ((flagWord & ((uint32_t)one << priorBit)) == 0) {
                                                    otherX = (*slot)->normal.x;
                                                    normalX = poly->normal->v[0];
                                                    dotX = EGSMathFIXMul(normalX, otherX);
                                                    dotY = EGSMathFIXMul(poly->normal->v[1], ((*slot)->normal.y));
                                                    dot = (uint32_t)dotX + (uint32_t)dotY +
                                                          EGSMathFIXMul(poly->normal->v[2], ((*slot)->normal.z));
                                                    if (dot < -4014) {
                                                        record.hit = 0;
                                                        goto duplicates_checked;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                duplicates_checked:
                                    if (record.hit == one) {
                                        detector->move.x += (uint32_t)record.end.x;
                                        detector->move.y += (uint32_t)record.end.y;
                                        detector->move.z += (uint32_t)record.end.z;
                                        detector->result.x += (uint32_t)record.end.x;
                                        detector->result.y += (uint32_t)record.end.y;
                                        detector->result.z += (uint32_t)record.end.z;
                                        if (record.difference.x > positive.x)
                                            positive.x = record.difference.x;
                                        if (record.difference.x < negative.x)
                                            negative.x = record.difference.x;
                                        if (record.difference.y > positive.y)
                                            positive.y = record.difference.y;
                                        if (record.difference.y < negative.y)
                                            negative.y = record.difference.y;
                                        if (record.difference.z > positive.z)
                                            positive.z = record.difference.z;
                                        if (record.difference.z < negative.z)
                                            negative.z = record.difference.z;
                                        if (slope >= 2048) {
                                            if (pass == one) {
                                                onGround = 1;
                                                if (slope >= 2896)
                                                    onSteep = 1;
                                            }
                                        } else if (slope >= -2048)
                                            onWall = 1;
                                        if (collect == one && (int32_t)*count < 15) {
                                            output = slots[*count];
                                            CollisionCopyPolygonPoints((uint8_t *)poly, (uint8_t *)output);
                                            if (ownerIndex >= 0 && ownerIndex != 666 &&
                                                ((contactClass = gameObjectsModelInfo[gameObjectsInfo[ownerIndex]
                                                                                          .definition_00]
                                                                     .class_00,
                                                  contactClass == 15) ||
                                                 contactClass == 67)) {
                                                slots[*count]->parameter_a = 0u;
                                                slots[*count]->parameter_b = 0u;
                                            } else {
                                                slots[*count]->parameter_a = 6195u;
                                                slots[*count]->parameter_b = 2162u;
                                            }

                                            slots[*count]->elapsed = record.elapsed;
                                            slots[*count]->polygon = poly;
                                            ++*count;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                face = face->next;
            } while (face);
        }
        ++pass;
    } while (pass < 2);
    /* Apply one third of the signed extrema on each axis, then
     * clear the temporary face flags before publishing movement. */
    edge.x = positive.x + negative.x;
    edge.y = positive.y + negative.y;
    edge.z = positive.z + negative.z;
    edge.x /= 3;
    edge.y /= 3;
    edge.z /= 3;
    detector->result.x += (uint32_t)edge.x;
    detector->result.y += (uint32_t)edge.y;
    face = head;
    empty = head == 0;
    detector->result.z += (uint32_t)edge.z;
    if (!empty) {
        int32_t keep = -15;
        __asm__("" : "=r"(keep) : "0"(keep));
        do {
            face->polygon.embedded.xyz.flags &= keep;
            face = face->next;
        } while (face);
    }
    if (onSteep)
        actor->state->flags |= 0x100000u;
    if (onGround)
        actor->state->flags |= 4u;

    if (onWall) {
        movement = actor->state;

        movement->flags |= 2u;
    }
#undef IN_BOUNDS3
#undef IN_BOUNDS4
#undef SF_TOUCH_FIX12
#undef SF_TOUCH_MAX
#undef SF_TOUCH_MAXF
#undef SF_TOUCH_POS
}
#endif


/* SF1 unit: claude_main_r3 part 31 of 35 */
/* 0x80097ED8: CollisionCopyPolygonPoints (retail inventory name). Copies a polygon (count, up to four halfword points and a centre) into a 32-bit point record and marks it valid. Match-main round 3, reconstructed from the US retail executable. */
void CollisionCopyPolygonPoints(uint8_t *src, uint8_t *dst)
{
    typedef struct SfPcIn {
        int32_t count;
        uint8_t pad04[4];
        int16_t *center;
        uint8_t pad0c[8];
        int16_t *points[1];
    } SfPcIn;
    typedef struct SfPcVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPcVec;
    typedef struct SfPcOut {
        int32_t count;
        SfPcVec points[4];
        int32_t cx;
        int32_t cy;
        int32_t cz;
        uint8_t pad50[4];
        uint8_t valid;
    } SfPcOut;
    SfPcIn *in = (SfPcIn *)src;
    SfPcOut *out = (SfPcOut *)dst;
    int32_t i;

    out->count = in->count;
    for (i = 0; i < in->count; i++) {
        out->points[i].x = in->points[i][0];
        out->points[i].y = in->points[i][1];
        out->points[i].z = in->points[i][2];
    }
    out->cx = in->center[0];
    out->cy = in->center[1];
    out->cz = in->center[2];
    out->valid = 1;
}


/* SF1 unit: claude_main_r18_forced part 12 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x80097F98: team q9 face layout and codex130b corner writes.
 * FORCED: shaping_local offset is rebuilt before each vertex. The sole
 * caller at 0x80096B8C already reads actor->classification; retail's
 * later actor check does not make a null input valid. */
void *sub_80097F98(void *input)
{
    typedef struct { int32_t x, y, z, pad; } Position;
    typedef struct { int16_t x, y, z, pad; } Vertex;
    typedef struct {
        int32_t vertex_count;
        uint8_t *flags;
        Vertex *normal;
        Vertex normal_storage;
        Vertex *vertex[4];
    } FacePoly;
    typedef struct Face Face;
    struct Face {
        Face *previous, *next;
        FacePoly poly;
    };
    typedef struct { uint8_t bytes[184]; int32_t floor_y; } Movement;
    typedef struct {
        Position position;
        uint8_t bytes[392];
        Movement *movement;
    } ActorState;
    typedef struct { uint32_t flags, unknown; uint8_t type; } ActorClass;
    typedef struct { uint8_t bytes[40]; void *default_face; } ActorBounds;
    typedef struct {
        uint8_t bytes[8];
        ActorBounds *bounds;
        ActorState *state;
        ActorClass *classification;
    } Actor;
    extern Face sf_actor_face_scratch[1];
    extern Vertex sf_actor_face_vertices[][4];
    extern uint8_t sf_actor_face_flags[];
    Actor *actor = input;
    uint8_t type = actor->classification->type;
    Position origin;
    int32_t offset[3];
    int32_t i, n;

    if ((type != 4 && (actor->classification->flags & 0x00810000u) != 0x00800000u) ||
        type == 6 || !actor || !actor->state || !actor->state->movement)
        return actor->bounds->default_face;

    for (i = 0; i < 1; i++) {
        sf_actor_face_scratch[i].poly.vertex_count = 4;
        for (n = 0; n < 4; n++)
            sf_actor_face_scratch[i].poly.vertex[n] = &sf_actor_face_vertices[i][n];
        sf_actor_face_scratch[i].poly.normal = &sf_actor_face_scratch[i].poly.normal_storage;
        sf_actor_face_scratch[i].poly.flags = &sf_actor_face_flags[i];
        sf_actor_face_scratch[i].poly.normal->pad = 0;
        *sf_actor_face_scratch[i].poly.flags = 0;
        if (i - 1 >= 0)
            sf_actor_face_scratch[i].previous = &sf_actor_face_scratch[i - 1];
        else
            sf_actor_face_scratch[i].previous = 0;
        sf_actor_face_scratch[i].next = i + 1 < 1 ? &sf_actor_face_scratch[i + 1] : 0;
    }
    origin = actor->state->position;
    origin.y = actor->state->movement->floor_y;

#define SF_FACE_CORNER(index, dx, dz) \
    offset[0] = (dx); offset[1] = 0; offset[2] = (dz); \
    sf_actor_face_scratch[0].poly.vertex[index]->x = (uint32_t)origin.x + offset[0]; \
    sf_actor_face_scratch[0].poly.vertex[index]->y = origin.y + offset[1]; \
    sf_actor_face_scratch[0].poly.vertex[index]->z = (uint32_t)origin.z + offset[2]
    SF_FACE_CORNER(0, -256, -256);
    SF_FACE_CORNER(1, -256, 256);
    SF_FACE_CORNER(2, 256, 256);
    SF_FACE_CORNER(3, 256, -256);
#undef SF_FACE_CORNER

    sf_actor_face_scratch[0].poly.normal->x = 0;
    sf_actor_face_scratch[0].poly.normal->y = 4096;
    sf_actor_face_scratch[0].poly.normal->z = 0;
    return sf_actor_face_scratch;
}
#endif


