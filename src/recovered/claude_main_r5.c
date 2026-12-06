/* Claude match-main round 5 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800355EC: sub_800355EC (prototype MAP name JoystickGobjIsInPureNonRollingStrafe, paired by opcode shape; UnfilteredSyphon joystick.c). True when JoystickGobjIsInPureStrafe holds and the CAS state is not 9 (roll). JoystickGobjIsInPureStrafe is declared with the prototype's byte return, as retail masks the result. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800355EC(uint8_t *gobj)
{
    typedef struct SfNrCas {
        uint8_t pad00[8];
        uint8_t active;
    } SfNrCas;
    typedef struct SfNrGobj {
        uint8_t pad00[16];
        SfNrCas *cas;
    } SfNrGobj;
    extern uint8_t JoystickGobjIsInPureStrafe(uint8_t *gobj);

    if (JoystickGobjIsInPureStrafe(gobj) && ((SfNrGobj *)gobj)->cas->active != 9) {
        return 1;
    }
    return 0;
}
#endif

/* 0x800BED24: sub_800BED24 (prototype MAP name SoundRegisterVABContinue, paired by opcode shape; UnfilteredSyphon snddrv.c). Continues a partial VAB body transfer with SsVabTransBodyPartly; on failure clears the transfer state (SfWord_801163E8 = -1, SfWord_801163EC = 0), otherwise records the block and its VAB id and returns the block once the transfer reports that id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *sub_800BED24(uint8_t *blockPtr, uint8_t *vb, uint32_t size)
{
    typedef struct SfVcBlock {
        uint8_t pad00[8];
        int32_t vabId;
    } SfVcBlock;
    extern int16_t SsVabTransBodyPartly(uint8_t *body, uint32_t size, int16_t vab);
    extern int32_t SfWord_801163E8;
    extern uint32_t SfWord_801163EC;
#define block ((SfVcBlock *)blockPtr)
    int16_t ret = SsVabTransBodyPartly(vb, size, block->vabId);

    if (ret == -1) {
        SfWord_801163E8 = ret;
        SfWord_801163EC = 0;
        return 0;
    }
    SfWord_801163EC = (uint32_t)blockPtr;
    SfWord_801163E8 = block->vabId;
    if (ret == block->vabId) {
        return blockPtr;
    }
    return 0;
#undef block
}
#endif

/* 0x800E1B60: sub_800E1B60 (prototype MAP name EGSGeometryFIX_PlaneGetUnitUphillGradient, paired by opcode shape; UnfilteredSyphon egsgeom.c). Unit uphill gradient of a plane from its unit normal: y = sqrt(1 - ny*ny), x and z = -n.x*ny / y and -n.z*ny / y (zero when y is 0). EGSMathFIX_ValueMultiply is the prototype's product-into-local helper, written as a local macro. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800E1B60(int32_t *normal, int32_t *out)
{
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
#define EGSMathFIX_ValueMultiply(a, b, r) (*(r) = EGSMathFIXMul((a), (b)))
    int32_t sq;
    int32_t tmp;

    EGSMathFIX_ValueMultiply(normal[1], normal[1], &sq);
    EGSMathFIX_ValueSquareRoot(0x1000 - sq, (uint32_t *)&out[1]);
    if (out[1] == 0) {
        out[0] = 0;
        out[2] = 0;
    } else {
        EGSMathFIX_ValueMultiply(-normal[0], normal[1], &tmp);
        out[0] = EGSMathFIXDiv(tmp, out[1]);
        EGSMathFIX_ValueMultiply(-normal[2], normal[1], &tmp);
        out[2] = EGSMathFIXDiv(tmp, out[1]);
    }
    return 0;
#undef EGSMathFIX_ValueMultiply
}
#endif

/* 0x800E1C18: sub_800E1C18 (prototype MAP name EGSGeometryINT_PlaneGetY, paired by opcode shape; UnfilteredSyphon egsgeom.c). Height of a plane given by an origin and two edge vectors at the XZ position of a point (Cramer's rule); returns 7 and the point's own y when the edges are parallel in XZ. --expand-div for the checked division. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800E1C18(int32_t *origin, int32_t *e0, int32_t *e1, int32_t *p, int32_t *y)
{
    int32_t ox = origin[0], oy = origin[1], oz = origin[2];
    int32_t ax = e0[0], ay = e0[1], az = e0[2];
    int32_t bx = e1[0], by = e1[1], bz = e1[2];
    int32_t px = p[0], pz = p[2];
    int32_t det = ax * bz - az * bx;
    int32_t u, v;

    if (det == 0) {
        *y = p[1];
        return 7;
    }
    u = -bx * (pz - oz) + bz * (px - ox);
    v = ax * (pz - oz) - az * (px - ox);
    *y = oy + (ay * u + by * v) / det;
    return 0;
}
#endif

/* 0x800E19F0: sub_800E19F0 (prototype MAP name EGSGeometry_VectorAlignAlongPlane, paired by opcode shape; UnfilteredSyphon egsgeom.c). Removes the normal component of a vector and rescales the remainder to the original length; returns 1 with a zero vector when nothing is left. The projection is written through an int pointer to its first component, as in the upstream source. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800E19F0(int32_t *vPtr, int32_t *normalPtr, int32_t *outPtr)
{
    typedef struct SfAlVec {
        int32_t vx, vy, vz, pad;
    } SfAlVec;
#define v ((SfAlVec *)vPtr)
#define normal ((SfAlVec *)normalPtr)
#define out ((SfAlVec *)outPtr)
#define EGSMathFIX_VectorDot(a, b, r) (*(r) = EGSMathFIXMul((a)->vx, (b)->vx) + EGSMathFIXMul((a)->vy, (b)->vy) + EGSMathFIXMul((a)->vz, (b)->vz))
    SfAlVec d;
    SfAlVec proj;
    int32_t *o = &proj.vx;
    int32_t dot;
    int32_t len;

    EGSMathFIX_VectorDot(v, normal, &dot);
    o[0] = EGSMathFIXMul(normal->vx, dot);
    o[1] = EGSMathFIXMul(normal->vy, dot);
    o[2] = EGSMathFIXMul(normal->vz, dot);
    d.vx = v->vx - proj.vx;
    d.vy = v->vy - proj.vy;
    d.vz = v->vz - proj.vz;
    if (d.vx == 0 && d.vy == 0 && d.vz == 0) {
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        return 1;
    }
    GTEMath_VectorNormal((uint32_t)&d, (uint32_t)&d);
    EGSMath_VectorModulus(v, &len);
    out->vx = EGSMathFIXMul(d.vx, len);
    out->vy = EGSMathFIXMul(d.vy, len);
    out->vz = EGSMathFIXMul(d.vz, len);
    return 0;
#undef EGSMathFIX_VectorDot
#undef v
#undef normal
#undef out
}
#endif

/* 0x8001AF64: sub_8001AF64 (prototype MAP name CameraUpdateBeforeDisplay, paired by opcode shape; UnfilteredSyphon camera.c; the existing binding of that name sits on the restoring twin at 0x8001B040). Saves the display frame matrix and projection of both cameras into gCameraOriginalMatrices/gCameraOriginalProjections, then rescales each active camera with iCameraScale. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_8001AF64(void)
{
    extern uint32_t gCameraOriginalMatrices[16];
    extern int32_t gCameraOriginalProjections[2];
    extern int32_t iCameraScale(uint32_t *camera);
    int32_t i;
    SfAddress frame;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            frame = **(SfAddress **)(uintptr_t)gCameraList[i];
            EGSFrameGetMatrix(frame, 0, &gCameraOriginalMatrices[i * 8]);
            gCameraOriginalProjections[i] = *(uint16_t *)(*(uint8_t **)(uintptr_t)gCameraList[i] + 4);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            iCameraScale((uint32_t *)(uintptr_t)gCameraList[i]);
    }
    return 1;
}
#endif

/* 0x800C0EB0: sub_800C0EB0 (prototype MAP name SetMusicUnderscoreVol, paired by opcode shape; UnfilteredSyphon snddrv.c). Sets the volume of a music underscore sound: -1 restores the default, -3 fades to zero and stops; without a playing underscore it only stores the value, with time 0 it applies at once (AdjustRunningMusicVol), otherwise it schedules or retimes a type-10 SoundEvent slide (mode 3 rescales by the slide in progress). --expand-div for the checked divisions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_800C0EB0(void *blockPtr, int16_t snd, int16_t vol, int16_t time, int16_t mode)
{
    typedef struct SfMuEntry {
        uint8_t pad00[9];
        uint8_t vol;
        uint8_t pad0a[2];
        uint8_t defVol;
        uint8_t pad0d[11];
    } SfMuEntry;
    typedef struct SfMuBlock {
        int32_t id;
        SfMuEntry *sounds;
    } SfMuBlock;
    typedef struct SfMuEvent {
        int16_t kind;
        int16_t id;
        void *block;
        uint16_t unk08;
        int16_t step;
        uint16_t unk0C;
        int16_t unk0E;
        int16_t value;
        int16_t pad12;
        int16_t unk14;
    } SfMuEvent;
#define block ((SfMuBlock *)blockPtr)
#define abs(x) __builtin_abs(x)
    SfMuEntry *sounds;
    int16_t diff;
    int16_t stop;
    int16_t d;
    SfMuEvent *ev;

    if (snd != -1 && block != 0) {
        sounds = block->sounds;
        if (vol == -1) {
            vol = sounds[snd].defVol;
        }
        stop = (vol == -3);
        if (stop) {
            vol = 0;
        }
        if (gPlayingMIDIUnderscore == 0) {
            sounds[snd].vol = vol;
            return;
        }
        if (time == 0) {
            RemoveSoundEvent(FindSoundEvent(10, (int32_t)block, snd));
            sounds[snd].vol = vol;
            AdjustRunningMusicVol();
            if (stop) {
                StopMusicUnderscore();
            }
            return;
        }
        diff = vol - sounds[snd].vol;
        if (diff != 0) {
            ev = (SfMuEvent *)FindSoundEvent(10, (int32_t)block, snd);
            if (mode == 3 && ev != 0) {
                d = vol - ev->value;
                if (d == 0) {
                    sounds[snd].vol = vol;
                    AdjustRunningMusicVol();
                    if (stop) {
                        StopMusicUnderscore();
                    }
                    RemoveSoundEvent(ev);
                    return;
                }
                time = abs(diff * time / d);
                if (time <= 0) {
                    time = 1;
                }
            }
            if (ev == 0) {
                ev = (SfMuEvent *)NewSoundEvent(10, (int32_t)block, snd);
            }
            if (time > abs(diff)) {
                ev->unk08 = abs(time / diff);
                ev->unk0E = 1;
                ev->unk0C = ev->unk08;
                if (vol >= sounds[snd].vol) {
                    ev->step = 1;
                } else {
                    ev->step = -1;
                }
            } else {
                ev->step = diff / time;
                ev->unk0E = 0;
            }
            ev->value = vol;
            if (stop) {
                ev->unk14 = 1;
            } else {
                ev->unk14 = 0;
            }
        }
    }
#undef block
#undef abs
}
#endif

/* 0x80074D54: CobjHandleHotBox (prototype MAP name; UnfilteredSyphon cobj.c). Hot-box point query: rejects boxes whose centre is outside the query radius or whose half sizes cannot reach the point, moves the point into the box frame (inverse matrix for rotated boxes and objects, origin offset for axis-aligned model bounds) and sets *hit when it lies inside the box, posting message 0x1A for flagged game objects. The prototype's static inline hot-box helpers (centre, half size, rotation, origin, box) are written as local block macros over node types 1 (rotated box), 2 (game object) and 3 (model bounds). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CobjHandleHotBox(void *node_view, void *query_view, uint8_t *hit)
{
    typedef struct SfHhVec {
        int32_t vx, vy, vz, pad;
    } SfHhVec;
    typedef struct SfHhMtx {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHhMtx;
    typedef struct SfHhBounds {
        SfHhVec min;
        SfHhVec max;
    } SfHhBounds;
    typedef struct SfHhRot {
        uint32_t flags;
        SfHhVec center;
        SfHhMtx mtx;
        SfHhVec size;
    } SfHhRot;
    typedef struct SfHhModel {
        uint8_t pad00[12];
        SfHhMtx *frame;
        SfHhBounds *bounds;
    } SfHhModel;
    typedef struct SfHhGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfHhModel *anim;
    } SfHhGobj;
    typedef struct SfHhNode {
        SfHhGobj *gobj;
        uint8_t type;
        uint8_t unk05;
        uint8_t flags;
    } SfHhNode;
    typedef struct SfHhQuery {
        int32_t unk00;
        SfHhGobj *unk04;
        SfHhVec point;
        SfHhGobj *self;
        int32_t radius;
    } SfHhQuery;
#define node ((SfHhNode *)node_view)
#define q ((SfHhQuery *)query_view)
#define HB_ROT(n) ((SfHhRot *)(n)->gobj)
#define HB_GOBJ(n) ((n)->gobj->anim)
#define HB_MODEL(n) ((SfHhModel *)(n)->gobj)
#define HALVE(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
#define HB_FLIP_MATRIX(dst, src)        \
    (dst).m[0][0] = (src)->m[0][0];    \
    (dst).m[0][1] = -(src)->m[0][1];   \
    (dst).m[0][2] = (src)->m[0][2];    \
    (dst).m[1][0] = -(src)->m[1][0];   \
    (dst).m[1][1] = (src)->m[1][1];    \
    (dst).m[1][2] = -(src)->m[1][2];   \
    (dst).m[2][0] = (src)->m[2][0];    \
    (dst).m[2][1] = -(src)->m[2][1];   \
    (dst).m[2][2] = (src)->m[2][2];    \
    (dst).t[0] = (src)->t[0];          \
    (dst).t[1] = -(src)->t[1];         \
    (dst).t[2] = (src)->t[2];
#define HB_GET_INV_MATRIX(n, type, mtx, out)                 \
    switch (type) {                                         \
    case 1:                                                 \
        *(out) = &HB_ROT(n)->mtx;                           \
        break;                                              \
    case 2:                                                 \
        HB_FLIP_MATRIX(mtx, HB_GOBJ(n)->frame);             \
        EGSMath_MatrixInvert((const SfFrame *)&(mtx), (SfMatrix32 *)&(mtx)); \
        *(out) = &(mtx);                                    \
        break;                                              \
    case 3:                                                 \
        HB_FLIP_MATRIX(mtx, HB_MODEL(n)->frame);            \
        EGSMath_MatrixInvert((const SfFrame *)&(mtx), (SfMatrix32 *)&(mtx)); \
        *(out) = &(mtx);                                    \
        break;                                              \
    }
#define CobjHotBoxGetCenter(nd, type, out) \
    { \
        SfHhBounds *b; \
        switch (type) { \
        case 1: \
            *(out) = HB_ROT(nd)->center; \
            break; \
        case 2: \
            (out)->vx = HB_GOBJ(nd)->frame->t[0]; \
            (out)->vy = HB_GOBJ(nd)->frame->t[1]; \
            (out)->vz = HB_GOBJ(nd)->frame->t[2]; \
            (out)->vy = -(out)->vy; \
            break; \
        case 3: \
            b = HB_MODEL(nd)->bounds; \
            (out)->vx = b->max.vx + b->min.vx; \
            (out)->vy = b->max.vy + b->min.vy; \
            (out)->vz = b->max.vz + b->min.vz; \
            (out)->vx = HALVE((out)->vx); \
            (out)->vy = HALVE((out)->vy); \
            (out)->vz = HALVE((out)->vz); \
            break; \
        } \
    }
#define CobjHotBoxGetHalfSize(nd, type, sz, out) \
    { \
        SfHhBounds *b; \
        SfHhBounds *m; \
        switch (type) { \
        case 1: \
            *(sz) = HB_ROT(nd)->size; \
            (out)->vx = (sz)->vx >> 1; \
            (out)->vy = (sz)->vy >> 1; \
            (out)->vz = (sz)->vz >> 1; \
            break; \
        case 2: \
            b = HB_GOBJ(nd)->bounds; \
            (out)->vx = b->max.vx - b->min.vx; \
            (out)->vy = b->max.vy - b->min.vy; \
            (out)->vz = b->max.vz - b->min.vz; \
            break; \
        case 3: \
            m = HB_MODEL(nd)->bounds; \
            (out)->vx = m->max.vx - m->min.vx; \
            (out)->vy = m->max.vy - m->min.vy; \
            (out)->vz = m->max.vz - m->min.vz; \
            (out)->vx = (out)->vx >> 1; \
            (out)->vy = (out)->vy >> 1; \
            (out)->vz = (out)->vz >> 1; \
            break; \
        } \
    }
#define CobjHotBoxIsUnrotated(nd, type, out) \
    switch (type) { \
    case 1: \
        *(out) = 0; \
        break; \
    case 2: \
        *(out) = 0; \
        break; \
    case 3: \
        *(out) = 1; \
        break; \
    }
#define CobjHotBoxGetOrigin(nd, type, out) \
    { \
        SfHhBounds *b; \
        switch (type) { \
        case 1: \
            (out)->vx = -HB_ROT(nd)->mtx.t[0]; \
            (out)->vy = -HB_ROT(nd)->mtx.t[1]; \
            (out)->vz = -HB_ROT(nd)->mtx.t[2]; \
            break; \
        case 2: \
            (out)->vx = HB_GOBJ(nd)->frame->t[0]; \
            (out)->vy = HB_GOBJ(nd)->frame->t[1]; \
            (out)->vz = HB_GOBJ(nd)->frame->t[2]; \
            (out)->vy = -(out)->vy; \
            break; \
        case 3: \
            b = HB_MODEL(nd)->bounds; \
            (out)->vx = b->max.vx + b->min.vx; \
            (out)->vy = b->max.vy + b->min.vy; \
            (out)->vz = b->max.vz + b->min.vz; \
            (out)->vx = HALVE((out)->vx); \
            (out)->vy = HALVE((out)->vy); \
            (out)->vz = HALVE((out)->vz); \
            break; \
        } \
    }
#define CobjHotBoxGetBox(nd, type, box) \
    { \
        SfHhVec c; \
        int32_t t; \
        int32_t u; \
        switch (type) { \
        case 1: \
            (box)->min.vx = 0; \
            (box)->min.vy = 0; \
            (box)->min.vz = 0; \
            (box)->max = HB_ROT(nd)->size; \
            break; \
        case 2: \
            *(box) = *HB_GOBJ(nd)->bounds; \
            t = (box)->min.vy; \
            (box)->min.vy = (box)->max.vy; \
            (box)->max.vy = t; \
            (box)->min.vy = -(box)->min.vy; \
            (box)->max.vy = -(box)->max.vy; \
            break; \
        case 3: \
            *(box) = *HB_MODEL(nd)->bounds; \
            u = (box)->min.vy; \
            (box)->min.vy = (box)->max.vy; \
            (box)->max.vy = u; \
            (box)->min.vy = -(box)->min.vy; \
            (box)->max.vy = -(box)->max.vy; \
            c.vx = (box)->max.vx + (box)->min.vx; \
            c.vy = (box)->max.vy + (box)->min.vy; \
            c.vz = (box)->max.vz + (box)->min.vz; \
            c.vx = HALVE(c.vx); \
            c.vy = HALVE(c.vy); \
            c.vz = HALVE(c.vz); \
            (box)->min.vx -= c.vx; \
            (box)->min.vy -= c.vy; \
            (box)->min.vz -= c.vz; \
            (box)->max.vx -= c.vx; \
            (box)->max.vy -= c.vy; \
            (box)->max.vz -= c.vz; \
            break; \
        } \
    }
    SfHhVec point;
    SfHhVec center;
    SfHhVec d;
    SfHhVec half;
    SfHhVec v;
    int32_t radius;
    int32_t adx;
    int32_t ady;
    int32_t adz;
    int32_t sum;
    int32_t far;
    uint8_t type;

    q->unk04 = q->self;
    *hit = 0;
    type = node->type;
    radius = q->radius;
    point = q->point;
    CobjHotBoxGetCenter(node, type, &center);
    d.vx = center.vx - point.vx;
    adx = d.vx >= 0 ? d.vx : -d.vx;
    if (radius < adx) {
        return 1;
    }
    d.vy = center.vy - point.vy;
    ady = d.vy >= 0 ? d.vy : -d.vy;
    if (radius < ady) {
        return 1;
    }
    d.vz = center.vz - point.vz;
    adz = d.vz >= 0 ? d.vz : -d.vz;
    if (radius < adz) {
        return 1;
    }
    CobjHotBoxGetHalfSize(node, type, &v, &half);
    sum = half.vx + half.vy + half.vz;
    if (sum < adx || sum < ady || sum < adz) {
        return 1;
    }
    if (ady < adx) {
        far = adz;
        if (far < adx) {
            far = adx;
        }
    } else {
        far = adz;
        if (far < ady) {
            far = ady;
        }
    }
    if (half.vx > half.vy) {
        if (half.vy < half.vz) {
            sum = half.vx + half.vz;
        } else {
            sum = half.vy + half.vx;
        }
    } else if (half.vx < half.vz) {
        sum = half.vy + half.vz;
    } else {
        sum = half.vy + half.vx;
    }
    if (sum < far) {
        return 1;
    }
    if (type == 2 && node->gobj == q->self) {
        return 1;
    }
    {
        SfHhMtx mtx;
        SfHhBounds box;
        uint8_t unrotated;
        SfHhMtx *m;

        CobjHotBoxIsUnrotated(node, type, &unrotated);
        if (!unrotated) {
            HB_GET_INV_MATRIX(node, type, mtx, &m);
            ApplyMatrixLV((SfMatrix32 *)m, (const SfVector3 *)&point, (SfVector3 *)&point);
            point.vx += m->t[0];
            point.vy += m->t[1];
            point.vz += m->t[2];
        } else {
            CobjHotBoxGetOrigin(node, type, &v);
            point.vx -= v.vx;
            point.vy -= v.vy;
            point.vz -= v.vz;
        }
        CobjHotBoxGetBox(node, type, &box);
        if (point.vx >= box.min.vx && point.vx <= box.max.vx && point.vy >= box.min.vy && point.vy <= box.max.vy &&
            point.vz >= box.min.vz && point.vz <= box.max.vz) {
            *hit = 1;
            if (type == 2 && (node->flags & 2)) {
                SysPostMessage(0x1A, 1, q->self->id, node->gobj->id, 0, 0, 0, 0);
            }
        }
    }
    return 1;
#undef node
#undef q
#undef HB_ROT
#undef HB_GOBJ
#undef HB_MODEL
#undef HALVE
#undef HB_FLIP_MATRIX
#undef HB_GET_INV_MATRIX
#undef CobjHotBoxGetCenter
#undef CobjHotBoxGetHalfSize
#undef CobjHotBoxIsUnrotated
#undef CobjHotBoxGetOrigin
#undef CobjHotBoxGetBox
}
#endif

/* 0x800C2C94: ReverbSet (prototype MAP name; UnfilteredSyphon snddrv.c). Switches the SPU reverb type (off, depth 0, new type, clear work area, wait flag, on) when it changes, stores the depth and turns reverb on unless a work-area clear is pending; type -1 turns it off. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void ReverbSet(int16_t type, int16_t depth)
{
    extern int16_t gRevType;
    extern int16_t gRevDepth;
    extern int16_t gReverbWaiting;
    extern void SsUtReverbOn(void);

    if (type != -1) {
        if (type != gRevType) {
            SsUtReverbOff();
            SsUtSetReverbDepth(0, 0);
            SsUtSetReverbType(type);
            SpuClearReverbWorkArea(type);
            gReverbWaiting = 1;
            SsUtReverbOn();
            gRevType = type;
        }
        gRevDepth = depth;
        if (gReverbWaiting == 0)
            ReverbOn();
    } else {
        ReverbOff();
    }
}
#endif

/* 0x8003566C: sub_8003566C (prototype MAP name JoystickGobjIsInFastWalkBack; UnfilteredSyphon joystick.c). True for the joystick-controlled object in CAS state 1 while JoystickGobjIsInFullRetreat holds; retail drops the prototype's walk-key test. JoystickGobjIsInFullRetreat is called through an alias declared with the prototype's byte return (retail masks the result; the header declares an int). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8003566C(uint8_t *gobjPtr)
{
    typedef struct SfJfCas {
        uint8_t pad00[8];
        uint8_t active;
    } SfJfCas;
    typedef struct SfJfGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        SfJfCas *cas;
    } SfJfGobj;
    extern int32_t gCASJoystickGobjID;
    extern uint8_t sfFullRetreat(uint8_t *gobj) __asm__("JoystickGobjIsInFullRetreat");
#define gobj ((SfJfGobj *)gobjPtr)

    if (gobj->id == gCASJoystickGobjID && gobj->cas->active == 1 && sfFullRetreat(gobjPtr)) {
        return 1;
    }
    return 0;
#undef gobj
}
#endif

/* 0x800356CC: sub_800356CC (prototype MAP name JoystickGobjShouldCollideWithEdges; UnfilteredSyphon joystick.c; SF2/SF3 twins on claude/sf2- and sf3-match-main). For the joystick-controlled object in CAS states 4/10/12/2 or with CAS flags 0x1000/0x8000: no edge collision while fast-walking back (sub_8003566C), while movement flag 0x100 is set with vertical velocity above -94662, with flag 0x80000, or in CAS states 9 and 6. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800356CC(uint8_t *gobjPtr)
{
    typedef struct SfJeCas {
        uint32_t flags;
        uint8_t pad04[4];
        uint8_t active;
    } SfJeCas;
    typedef struct SfJeMove {
        uint8_t pad00[36];
        int32_t velY;
        uint8_t pad28[364];
        uint32_t edgeFlags;
    } SfJeMove;
    typedef struct SfJeGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[8];
        SfJeMove *move;
        SfJeCas *cas;
    } SfJeGobj;
    extern int32_t gCASJoystickGobjID;
    extern uint8_t sub_8003566C(uint8_t *gobj);
#define gobj ((SfJeGobj *)gobjPtr)
    SfJeMove *move;
    uint8_t state;
    uint32_t flags;

    if (gobj->id != gCASJoystickGobjID) {
        return 0;
    }
    state = gobj->cas->active;
    if (state != 4 && !(gobj->cas->flags & 0x1000) && state != 10 && !(gobj->cas->flags & 0x8000) &&
        state != 12 && state != 2) {
        return 0;
    }
    if (sub_8003566C(gobjPtr)) {
        return 0;
    }
    move = gobj->move;
    flags = move->edgeFlags;
    if ((flags & 0x100) && move->velY > -94662) {
        return 0;
    }
    if (flags & 0x80000) {
        return 0;
    }
    state = gobj->cas->active;
    if (state == 9 || state == 6) {
        return 0;
    }
    return 1;
#undef gobj
}
#endif

/* 0x800357CC: sub_800357CC (prototype static function at 0x8003642C, UnfilteredSyphon joystick.c func_8003642C, paired by content). Updates a two-button input: samples both bits of the pad bit array (address may be unaligned) while SfWeaponSelectHoldCount is negative, otherwise clears them, and sets the state to 1 (first pressed), 2 (second pressed) or 0. The bit test is the prototype's JoyTestBit inline, written as a statement-expression macro. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_800357CC(uint8_t *inputPtr, uint32_t *pad)
{
    typedef struct SfJiInput {
        uint8_t pad00[21];
        uint8_t down0;
        uint8_t down1;
        uint8_t pad17;
        int32_t state;
        uint8_t pad1c[12];
        int32_t bit1;
        int32_t bit0;
    } SfJiInput;
    extern int32_t SfWeaponSelectHoldCount;
#define input ((SfJiInput *)inputPtr)
#define JoyTestBit(bitsArg, nArg) ({ \
        uint8_t *bits_ = (bitsArg); \
        int32_t n_ = (nArg); \
        uint32_t misalign_ = (uint32_t)bits_ & 3; \
        int32_t word_; \
        int32_t bit_; \
        if (misalign_ != 0) { \
            n_ += misalign_ * 8; \
            bits_ = (uint8_t *)((uint32_t)bits_ & ~3); \
        } \
        word_ = n_ >> 5; \
        bit_ = 1 << (n_ & 0x1F); \
        (((uint32_t *)bits_)[word_] & bit_) != 0; \
    })
    uint8_t *bits;
    uint8_t was0;
    uint8_t was1;

    bits = (uint8_t *)(pad + 1);
    was0 = input->down0;
    was1 = input->down1;
    if (SfWeaponSelectHoldCount < 0) {
        input->down0 = JoyTestBit(bits, input->bit0);
        input->down1 = JoyTestBit(bits, input->bit1);
    } else {
        input->down0 = 0;
        input->down1 = 0;
    }
    if (input->down0) {
        if (input->down1 && was0) {
            if (!was1) {
                input->state = 2;
            }
        } else {
            input->state = 1;
        }
    } else if (input->down1) {
        input->state = 2;
    } else {
        input->state = 0;
    }
#undef input
#undef JoyTestBit
}
#endif

/* 0x800DB244: sub_800DB244 (prototype MAP name EGSMathINT_SolveLinear2VectorEquationForParameters; ported from the SF2 claude/sf2-match-main twin with SF1 retail's nested MAX). Solves v2 = s*v0 + t*v1: takes the cross product of the first two vectors, drops the coordinate of its largest absolute component and passes the remaining two rows to EGSMathINT_Solve2LinearEquationsIn2Unknowns. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800DB244(int32_t *input, uint32_t *output)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    int32_t n[4];
    int32_t c[2][3];
    int32_t i;
    int32_t m;

    OuterProduct0(input, input + 4, n);
    n[0] = ABS(n[0]);
    n[1] = ABS(n[1]);
    n[2] = ABS(n[2]);
    m = MAX(n[0], MAX(n[1], n[2]));
    if (m == n[2]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4];
            c[1][i] = input[i * 4 + 1];
        }
    } else if (m == n[0]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 1];
            c[1][i] = input[i * 4 + 2];
        }
    } else {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 2];
            c[1][i] = input[i * 4];
        }
    }
    return EGSMathINT_Solve2LinearEquationsIn2Unknowns(&c[0][0], output);
#undef ABS
#undef MAX
}
#endif

/* 0x8008CC68: sub_8008CC68 (prototype MAP name PickupObjectSet, shape 1.000; UnfilteredSyphon pickup.c). Queues a pickup (object, armour, weapon, amount, message flag) in the four-entry table at SfHalf_80121738 while the player is alive. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8008CC68(int16_t objId, uint8_t armor, uint8_t weapon, int16_t amount, uint8_t showMsg)
{
    typedef struct SfPsHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfPsHealth;
    typedef struct SfPsPlayer {
        uint8_t pad00[24];
        SfPsHealth *healthInfo;
    } SfPsPlayer;
    typedef struct SfPsPending {
        int16_t objId;
        uint8_t armor;
        uint8_t weapon;
        int16_t amount;
        int16_t showMsg;
    } SfPsPending;
    extern int32_t SfWord_80116840;
    extern SfPsPending SfHalf_80121738[];

    if (((SfPsPlayer *)gObjPlayer)->healthInfo->health > 0 && SfWord_80116840 < 4) {
        SfHalf_80121738[SfWord_80116840].objId = objId;
        SfHalf_80121738[SfWord_80116840].armor = armor;
        SfHalf_80121738[SfWord_80116840].weapon = weapon;
        SfHalf_80121738[SfWord_80116840].amount = amount;
        SfHalf_80121738[SfWord_80116840].showMsg = showMsg;
        SfWord_80116840++;
    }
}
#endif

/* 0x8008CA44: UseObject (prototype MAP name, shape 1.000; UnfilteredSyphon pickup.c). When the object has a pending use message, posts message 0x19 from it to the player (removing its use prompt) and 0x27 from the player to every other pending object. The parameter is 16-bit as in retail (the callers' block declarations pass an int). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void UseObject(int16_t objId)
{
    typedef struct SfUoMsg {
        int16_t pad00;
        int16_t objId;
        int16_t msgId;
    } SfUoMsg;
    extern int32_t SfWord_8011683C;
    extern SfUoMsg SfHalf_80121758[];
    extern void PickupRemoveUseMsg(int16_t id);
    uint8_t found = 0;
    int32_t i;

    for (i = SfWord_8011683C - 1; i >= 0; i--) {
        if (objId == SfHalf_80121758[i].objId) {
            found = 1;
            break;
        }
    }
    if (found) {
        for (i = SfWord_8011683C - 1; i >= 0; i--) {
            int32_t to = SfHalf_80121758[i].objId;
            uint8_t msg = 0x27;
            int32_t from;
            uint8_t prio;

            if (objId != (int16_t)to) {
                prio = 3;
                from = gPlayerOffset;
            } else {
                PickupRemoveUseMsg(objId);
                msg = 0x19;
                prio = 3;
                to = gPlayerOffset;
                from = objId;
            }
            SysPostMessage(msg, prio, from, to, 0, 0, 0, 0);
        }
    }
}
#endif

/* 0x80025C04: iWeaponShootCB (prototype MAP name, shape 1.000; already bound under this name for its callers; UnfilteredSyphon player.c). Shoot callback: when the player's CAS has flag 0x100 requests action 70 and, for a pending shoot request 2 with a weapon other than the taser (14), action 21; clears mShootReqFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void iWeaponShootCB(void)
{
    typedef struct SfWsCas {
        uint32_t flags;
    } SfWsCas;
    typedef struct SfWsGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        SfWsCas *cas;
    } SfWsGobj;
    typedef struct SfWsInfo {
        uint8_t pad00[36];
        uint8_t weapon;
        uint8_t pad25[15];
        SfWsGobj *runtime;
    } SfWsInfo;
    extern int32_t gCurrentWeapon;
    extern uint8_t mShootReqFlag;
    extern void CASRequestAction(int32_t id, int32_t action);
#define INFO(id) ((SfWsInfo *)&gameObjectsInfo[id])
#define GOBJ_WEAPON_NOT_TASER(g) \
    ((g)->id != gPlayerOffset ? (INFO((g)->id)->weapon == 0 || INFO((g)->id)->weapon != 14) \
                              : gCurrentWeapon != 14)
    SfWsGobj *gobj = INFO(gPlayerOffset)->runtime;

    if (gobj->cas->flags & 0x100) {
        CASRequestAction(gobj->id, 70);
        if (mShootReqFlag == 2 && GOBJ_WEAPON_NOT_TASER(gobj)) {
            CASRequestAction(gobj->id, 21);
        }
    }
    mShootReqFlag = 0;
#undef INFO
#undef GOBJ_WEAPON_NOT_TASER
}
#endif

/* 0x800D9C90: sub_800D9C90 (prototype MAP name EGSMathFIX_VectorScaleForMultiplication, shape 1.000; UnfilteredSyphon egsmath.c). Rescales a vector by its largest absolute component so products fit: <<8 up to 0x1000, <<2 up to 0x40000, >>4 up to 0x1000000, else >>11. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800D9C90(int32_t *inPtr, int32_t *outPtr)
{
    typedef struct SfVsVec {
        int32_t vx, vy, vz, pad;
    } SfVsVec;
#define in ((SfVsVec *)inPtr)
#define out ((SfVsVec *)outPtr)
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    int32_t ax, ay, az, max;

    ax = ABS(in->vx);
    ay = ABS(in->vy);
    az = ABS(in->vz);
    max = MAX(ax, MAX(ay, az));
    if (max <= 0x1000) {
        out->vx = in->vx << 8;
        out->vy = in->vy << 8;
        out->vz = in->vz << 8;
    } else if (max <= 0x40000) {
        out->vx = in->vx << 2;
        out->vy = in->vy << 2;
        out->vz = in->vz << 2;
    } else if (max <= 0x1000000) {
        out->vx = in->vx >> 4;
        out->vy = in->vy >> 4;
        out->vz = in->vz >> 4;
    } else {
        out->vx = in->vx >> 11;
        out->vy = in->vy >> 11;
        out->vz = in->vz >> 11;
    }
    return 0;
#undef in
#undef out
#undef ABS
#undef MAX
}
#endif

/* 0x80052EF8: ParticleGlassPaneCeiling (prototype MAP name, shape 0.998; UnfilteredSyphon particle.c). Shatters a ceiling glass pane: floor from the object's path (or ParticleFindFloor), texture mode for object type 0x56, a falling-shard group of 2*(rows+cols) particles plus two dust groups when the pool has room, then builds rows x cols shard pairs with sub_800520B0 (prototype ParticleBuildGlass). SF1 retail uses update types 3/9 and its own wind constants. --expand-div for the checked divisions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleGlassPaneCeiling(int32_t unused, int32_t id, int32_t *minPtr, int32_t *maxPtr)
{
    typedef struct SfGcVec {
        int32_t vx, vy, vz, pad;
    } SfGcVec;
    typedef struct SfGcPoint {
        int16_t x, y, z, pad;
    } SfGcPoint;
    typedef struct SfGcPath {
        int32_t unk00;
        SfGcPoint *points;
    } SfGcPath;
    typedef struct SfGcParticle {
        uint8_t pad00[20];
        int32_t velY;
        uint8_t pad18[14];
        int16_t next;
        uint8_t pad28[60];
        int16_t spin;
        uint8_t pad66[2];
    } SfGcParticle;
    typedef struct SfGcGroup {
        uint8_t pad00[26];
        int16_t wind;
        int16_t floor;
        int16_t head;
        uint8_t pad20[3];
        uint8_t size;
        uint8_t pad24;
        uint8_t unk25;
        uint8_t pad26[6];
        int32_t updateType;
        int32_t drawType;
    } SfGcGroup;
    extern int32_t LevelGetPathInfo(int32_t id, int32_t *velocity, SfGcPath **path);
    extern int32_t ParticleFindFloor(int32_t y);
    extern int32_t sub_80052448(int32_t value);
    extern void ParticleInitEmitterMask(SfGcVec *origin, SfGcVec *mask);
    extern void ParticleInitAngle(int32_t angle, int32_t a1, int32_t a2);
    extern void ParticleInitLifeColor(int32_t life, int32_t color);
    extern SfGcGroup *ParticlePoolAllocate(int32_t count, void *owner);
    extern void ParticleStart(SfGcGroup *group, int32_t count);
    extern void sub_800520B0(SfGcParticle *p, SfGcVec *pos, SfGcVec *edge, SfGcVec *center, int32_t type, int32_t textured);
    extern int rand(void);
    extern int16_t SfHalf_80116768;
    extern int16_t SfHalf_8011676C;
    extern int16_t SfHalf_80116770;
    extern int16_t SfHalf_80116774;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleActiveCount;
    extern SfGcVec SfData_8010C888;
    extern SfGcParticle SfParticlePool[];
#define min ((SfGcVec *)minPtr)
#define max ((SfGcVec *)maxPtr)
#define GOBJ_TYPE(i) ((i) == 666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00)
    SfGcVec center;
    SfGcVec size;
    int32_t velocity;
    SfGcPath *path;
    int32_t rows;
    int32_t cols;
    int32_t textured;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t spin;
    int32_t dx, dy, dz;
    int32_t floor;
    SfGcGroup *g;
    SfGcGroup *dust;
    SfGcParticle *p;
    int32_t i;
    int32_t n;
    int32_t r;
    int32_t s;
    int32_t s2;

    path = 0;
    LevelGetPathInfo(id, &velocity, &path);
    textured = 0;
    if (path != 0) {
        floor = path->points[1].y;
    } else {
        floor = ParticleFindFloor(min->vy);
    }
    if (GOBJ_TYPE(id) == 0x56) {
        textured = 0x8000;
        floor = -0x1BC;
    }
    dx = __builtin_abs(max->vx - min->vx);
    dy = __builtin_abs(max->vy - min->vy);
    dz = __builtin_abs(max->vz - min->vz);
    size.vx = sub_80052448(dx);
    size.vy = sub_80052448(dy);
    size.vz = sub_80052448(dz);
    center.vx = (min->vx + max->vx) >> 1;
    center.vy = (min->vy + max->vy) >> 1;
    center.vz = (min->vz + max->vz) >> 1;
    if (textured) {
        SfHalf_80116770 = dx;
        SfHalf_80116774 = dz;
        SfHalf_80116768 = min->vx;
        SfHalf_8011676C = min->vz;
    }
    rows = (rand() & 3) + 1;
    cols = (rand() & 3) + 1;
    ParticleInitEmitterMask(&center, &size);
    ParticleInitAngle(0x555, 0, 0);
    ParticleInitLifeColor(1, 0xEF9F9F);
    gParticleSmokeSize = textured | 0x202;
    ParticleInitDirection((const SfVector3 *)&SfData_8010C888, 0, 0);
    g = ParticlePoolAllocate((rows + cols) * 2, 0);
    if (g != 0) {
        g->size = 16;
        g->wind = -0x2916;
        g->updateType = 3;
        g->floor = floor;
        g->drawType = 1;
        ParticleStart(g, (rows + cols) * 2);
    }
    if (SfParticleActiveCount + 12 < 0x78) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        gParticleSmokeSize = 0x282;
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust->size = size.vx >> 4;
            dust->wind = -0x2996;
            dust->floor = floor;
            dust->updateType = 9;
            dust->drawType = 0;
            ParticleStart(dust, 6);
        }
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust->size = size.vx >> 3;
            dust->floor = floor;
            dust->wind = -0x2816;
            dust->updateType = 9;
            dust->drawType = 0;
            ParticleStart(dust, 6);
        }
    }
    if (g != 0 && (i = g->head) >= 0) {
        SfGcVec pos;
        SfGcVec edge;

        g->unk25 = 3;
        spin = (rand() & 0x3F) - 0x1F;
        stepY = (max->vy - min->vy) / rows;
        stepX = (max->vx - min->vx) / rows;
        pos.vx = min->vx;
        pos.vy = min->vy;
        for (n = 0; n < rows; n++) {
            p = &SfParticlePool[i];
            pos.vz = min->vz;
            r = (rand() & 7) + 7;
            edge.vz = 0;
            edge.vx = r * stepX >> 4;
            edge.vy = r * stepY >> 4;
            sub_800520B0(p, &pos, &edge, &center, 3, textured);
            p->velY = ((rand() & 0xF) + 1) << 11;
            s = spin >> (r & 1);
            p->spin = s;
            pos.vz = max->vz;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
            p = &SfParticlePool[i];
            sub_800520B0(p, &pos, &edge, &center, 3, textured);
            pos.vx += stepX;
            pos.vy += stepY;
            p->velY = ((rand() & 0xF) + 1) << 11;
            p->spin = s;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
        }
        stepY = (max->vy - min->vy) / cols;
        stepZ = (max->vz - min->vz) / cols;
        pos.vy = min->vy;
        pos.vz = min->vz;
        for (n = 0; n < cols; n++) {
            p = &SfParticlePool[i];
            pos.vx = min->vx;
            r = (rand() & 7) + 7;
            edge.vx = 0;
            edge.vy = r * stepY >> 4;
            edge.vz = r * stepZ >> 4;
            sub_800520B0(p, &pos, &edge, &center, 6, textured);
            p->velY = ((rand() & 0xF) + 1) << 11;
            s2 = spin >> (r & 1);
            p->spin = s2;
            pos.vx = max->vx;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
            p = &SfParticlePool[i];
            sub_800520B0(p, &pos, &edge, &center, 6, textured);
            pos.vy += stepY;
            pos.vz += stepZ;
            p->velY = ((rand() & 0xF) + 1) << 11;
            p->spin = s2;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
        }
    }
    return (uint8_t *)g;
#undef min
#undef max
#undef GOBJ_TYPE
}
#endif

/* 0x8005F58C: NPCGenerate (prototype MAP name, shape 0.994; UnfilteredSyphon npc.c). Spawns an NPC from generator genIdx when fewer than gLevData's maximum are active: picks a free generator object and path, places the start point (level 9 at the chopper height), and creates it when forced (first 100 ticks, level 9) or when the point is in range and off screen (SF1 screen width 785); records the spawn tick, last id and the generator/path/variant record. generatorInfo is read through a pointer-typed alias (the header declares an array). --expand-div for the checked modulo. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t NPCGenerate(int32_t genIdx)
{
    typedef struct SfNgPoint {
        int16_t x, y, z;
    } SfNgPoint;
    typedef struct SfNgGen {
        uint8_t pad00[5];
        uint8_t variants;
        uint8_t pad06[2];
        SfNgPoint **paths;
        uint8_t pad0C[4];
    } SfNgGen;
    typedef struct SfNgVec {
        int32_t vx, vy, vz, pad;
    } SfNgVec;
    typedef struct SfNgNpc {
        uint8_t pad00[44];
        int16_t dist;
    } SfNgNpc;
    typedef struct SfNgGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[24];
        SfNgNpc *npc;
    } SfNgGobj;
    typedef struct SfNgInfo {
        uint8_t pad00[52];
        SfNgGobj *runtime;
        uint8_t pad38[20];
    } SfNgInfo;
    typedef struct SfNgLevel {
        uint8_t pad00[82];
        int16_t maxActiveNPCs;
    } SfNgLevel;
    typedef struct SfNgRecord {
        uint8_t gen;
        uint8_t path;
        uint8_t variant;
    } SfNgRecord;
    extern SfNgGen *sfNgGenerators __asm__("generatorInfo");
    extern SfNgLevel *gLevData;
    extern int16_t gSysInfo;
    extern SfNgVec chopperPos;
    extern SfNgVec pcPos;
    extern uint32_t gExeTick;
    extern uint8_t SfByte_80116988;
    extern int16_t SfHalf_801168C4;
    extern int32_t SfWord_801168CC;
    extern int32_t SfNpcGenLastTick;
    extern int16_t SfNpcGenLastId;
    extern SfNgVec SfData_8011CF08;
    extern SfNgVec SfData_8011CF18;
    extern SfNgRecord SfData_8012D688[];
    extern int32_t NPCFindGobjIDForGenerator(void);
    extern int32_t sub_8005EEA4(int32_t genIdx);
    extern int32_t NPCCreateGenerator(SfNgGen *gen, int32_t id, int32_t path, int32_t variant);
    extern void NPCRemoveDead(void);
    extern void EGSDisplayTransformWorldPointToScreen(SfNgVec *point, void *camera, SfNgVec *screen);
    extern int rand(void);
    int32_t ret = 0;
    int32_t dist;
    int32_t force = gExeTick < 100;
    SfNgGen *gen = &sfNgGenerators[genIdx];
    int32_t id;
    SfNgGobj *obj;
    int32_t path;
    SfNgPoint *pt;
    int32_t r;
    int32_t slot;

    if (SfByte_80116988 < gLevData->maxActiveNPCs) {
        id = NPCFindGobjIDForGenerator();
        if (id >= 0) {
            obj = ((SfNgInfo *)gameObjectsInfo)[id].runtime;
            path = sub_8005EEA4(genIdx);
            if (path >= 0) {
                pt = gen->paths[path];
                if (gSysInfo == 9) {
                    force = 1;
                    pt->y = chopperPos.vy;
                }
                SfData_8011CF08.vx = pt->x;
                SfData_8011CF08.vy = pt->y;
                SfData_8011CF08.vz = pt->z;
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)&SfData_8011CF08, (uint32_t)&pcPos, (uint32_t)&dist);
                if (force || (uint32_t)(dist - 0x3C1) < 0x1B7F) {
                    EGSDisplayTransformWorldPointToScreen(&SfData_8011CF08, *(void **)gCamera, &SfData_8011CF18);
                    if (force || dist > 0x640 || SfData_8011CF18.vz <= 0 || (uint32_t)(SfData_8011CF18.vx + 200) >= 0x311) {
                        r = rand() % gen->variants;
                        if (NPCCreateGenerator(gen, id, path, r)) {
                            ret = 1;
                            obj->npc->dist = dist;
                            slot = id - SfHalf_801168C4;
                            SfWord_801168CC = gExeTick;
                            SfNpcGenLastTick = gExeTick;
                            SfByte_80116988++;
                            SfNpcGenLastId = obj->id;
                            SfData_8012D688[slot].gen = genIdx;
                            SfData_8012D688[slot].path = path;
                            SfData_8012D688[slot].variant = r;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        }
    } else {
        NPCRemoveDead();
    }
    return ret;
}
#endif

/* 0x800DEC7C: sub_800DEC7C (prototype MAP name EGSFileOpenFog; UnfilteredSyphon egsfile.c). Closes the old fog file, opens the named one into gFogFilePtr, reads its first 2048-byte sector into a stack buffer (asserting egsfile.c line 132 on a short read), copies the 100-word header to fogHeader and records its CD sector. gFogFilePtr is used through a scalar alias (the header declares an array); --absolute-la as retail takes its address with lui/addiu. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800DEC7C(char *name)
{
    typedef struct SfFogHeader {
        uint8_t pad00[8];
        int32_t sector;
        uint8_t pad0C[388];
    } SfFogHeader;
    extern SfFogHeader fogHeader;
    extern uint32_t sfFogFile __asm__("gFogFilePtr");
    extern void EGSMiscMemcpy(void *dst, void *src, int32_t words);
    uint8_t buf[0x800];
    uint32_t nread;

    FileCloseFog();
    if (EGSFileOpen(name, &sfFogFile) == 0) {
        EGSFileRead((SfFileR *)sfFogFile, buf, 0x800, &nread);
        if (nread != 0x800)
            sf_ui_assert(1, 0, SfEgsfileSourceFile, 132);
        EGSMiscMemcpy(&fogHeader, buf, sizeof(SfFogHeader) / 4);
        gFogHeader = &fogHeader;
        ((SfFogHeader *)gFogHeader)->sector = CdPosToInt((void *)sfFogFile);
        return 1;
    }
    return 0;
}
#endif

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

/* 0x80027DCC: sub_80027DCC (retail inventory name; referenced only from the callback table at 0x80104208). Plays song channel 2 (SysPlaySong(0, 2, 0, 0)). Reconstructed from the US retail executable. PS1-only: host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_80027DCC(void)
{
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);

    SysPlaySong(0, 2, 0, 0);
}
#endif
