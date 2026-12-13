/* Claude match-main round 7 (2026-12-13): FORCED MAIN matches (owner decision 2026-12-13: compiler-steering constructs
   allowed as a last resort, declared with forced_match on the row and a FORCED: comment in the body).
   Kept apart from the clean C units so they can be counted and cleaned up separately. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002AB34: EFFECTSObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of effect objects: activation (6) sets the active flag 0x40 and shows the fire of types 54/83 through sub_8004FD20 (ParticleFireShow) at the negated frame position, or for type 117 starts the scrim scroll at its rate byte on the first activation (counter SfWord_80116640); deactivation (5) hides the fire or stops the scrim when the counter drops to zero; message 2 calls overlay code 0x8014F344. FORCED (dummy_argument, duplicate_alias): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EFFECTSObjDispatch(uint8_t *message)
{
    typedef struct SfEfVec {
        int32_t x;
        int32_t y;
        int32_t z;
    } SfEfVec;
    typedef struct SfEfFrame {
        uint8_t pad00[20];
        SfEfVec pos;
    } SfEfFrame;
    typedef struct SfEfAnim {
        uint8_t pad00[12];
        SfEfFrame *frame;
    } SfEfAnim;
    typedef struct SfEfObj {
        uint8_t flags;
        uint8_t flags1;
        int16_t id;
        uint8_t pad04[4];
        SfEfAnim *anim;
    } SfEfObj;
    typedef struct SfEfInfo {
        int32_t type;
        uint8_t pad04[48];
        SfEfObj *runtime;
        uint8_t pad38[20];
    } SfEfInfo;
    typedef struct SfEfModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfEfModel;
    typedef struct SfEfMsg {
        uint16_t id;
        uint16_t priority;
        int16_t from;
        int16_t pad06;
        int32_t to;
    } SfEfMsg;
    extern SfEfInfo *sfEfInfos __asm__("gameObjectsInfo");
    extern SfEfModel *sfEfModels __asm__("gameObjectsModelInfo");
    /* FORCED: ParticleFireHide takes only the id, but it is called here through a three-argument alias that also
       passes the type and the object (dummy arguments). Retail keeps type in a1 and obj in a2 at the call as if
       they were arguments; with the one-argument call gcc allocates them elsewhere. Best natural result 110/136. */
    extern void sfEfFireHide(int16_t id, int32_t type, SfEfObj *obj) __asm__("ParticleFireHide");
#define SF_EF_INFOS sfEfInfos
#define SF_EF_MODELS sfEfModels
    extern int32_t SfWord_80116640;
    extern void sub_8004FD20(int16_t id, SfEfVec *pos, int32_t size, int32_t kind);
    extern void GameCameraSetScrimScrollRate(int32_t rate);
    extern void SfOvlEntry_8014F344(SfEfObj *obj);
    SfEfMsg *msg = (SfEfMsg *)(void *)message;
    SfEfObj *obj = SF_EF_INFOS[msg->to].runtime;
    int32_t type = obj->id == 666 ? 666 : SF_EF_MODELS[SF_EF_INFOS[obj->id].type].kind;
    SfEfVec pos;

    switch (msg->id) {
    case 6:
        obj->flags |= 0x40;
        if (type != 117) {
            pos.x = obj->anim->frame->pos.x;
            pos.y = obj->anim->frame->pos.y;
            pos.z = obj->anim->frame->pos.z;
            pos.y = -pos.y;
            if (type == 54) {
                sub_8004FD20(obj->id, &pos, 3072, 1);
            } else if (type == 83) {
                sub_8004FD20(obj->id, &pos, 4096, 2);
            }
        } else {
            if (SfWord_80116640 == 0) {
                GameCameraSetScrimScrollRate(obj->flags1);
            }
            SfWord_80116640++;
        }
        break;
    case 5:
        obj->flags &= ~0x40;
        if (type != 117) {
            sfEfFireHide(obj->id, type, obj);
        } else if (--SfWord_80116640 <= 0) {
            GameCameraSetScrimScrollRate(0);
            SfWord_80116640 = 0;
        }
        break;
    case 2:
        SfOvlEntry_8014F344(obj);
        break;
    }
}
#endif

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

/* 0x80054FBC: ParticleUpdateMovement (prototype MAP name; UnfilteredSyphon particle.c). Shared particle step: ages and fades the particle, follows the group's object, integrates velocity (wind SfData_8012FA20 for flag 0x4000, gravity, drag for 0x10) and below the floor either kills, bounces with random spread (0x40) or stops it; returns 0 when it died. FORCED (block_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t ParticleUpdateMovement(uint8_t *group, void *particle)
{
    typedef struct SfPmVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfPmVec;
    typedef struct SfPmGroup {
        uint32_t fade;
        uint32_t flags;
        uint8_t pad08[12];
        int16_t gobjId;
        uint8_t pad16[4];
        int16_t wind;
        int16_t unk1C;
        uint8_t pad1E[4];
        uint8_t unk22;
    } SfPmGroup;
    typedef struct SfPmParticle {
        SfPmVec pos;
        SfPmVec vel;
        int32_t color;
        int16_t state;
    } SfPmParticle;
    typedef struct SfPmMove {
        SfPmVec pos;
        SfPmVec vel;
    } SfPmMove;
    typedef struct SfPmObj {
        uint8_t pad00[12];
        SfPmMove *move;
    } SfPmObj;
    typedef struct SfPmInfo {
        int32_t type;
        uint8_t pad04[48];
        SfPmObj *runtime;
        uint8_t pad38[20];
    } SfPmInfo;
    extern SfPmInfo *sfPmInfos __asm__("gameObjectsInfo");
    extern SfPmVec SfData_8012FA20;
#define g ((SfPmGroup *)group)
#define p ((SfPmParticle *)particle)
    uint32_t flags = g->flags;
    int32_t alive = 1;
    SfPmMove *move;
    int16_t life;
    int32_t half;
    int32_t quarter;
    int32_t r0;
    int32_t r1;
    int32_t vy;

    if (!(flags & 0x80)) {
        p->state--;
    }
    if (p->state == 0) {
        goto dead;
    }
    if (p->state < g->unk22) {
        p->color -= g->fade;
    }
    if (g->flags & 0x20000) {
        move = sfPmInfos[g->gobjId].runtime->move;
        p->pos.vx += move->vel.vx >> 12;
        p->pos.vy += move->vel.vy >> 12;
        p->pos.vz += move->vel.vz >> 12;
    }
    p->pos.vy += p->vel.vy >= 0 ? p->vel.vy >> 12 : -(-p->vel.vy >> 12);
    p->pos.vx += p->vel.vx;
    p->pos.vz += p->vel.vz;
    if (flags & 0x4000) {
        p->pos.vx += SfData_8012FA20.vx >> 5;
        p->pos.vz += SfData_8012FA20.vz >> 5;
    }
    p->vel.vy += g->wind;
    if (flags & 0x10) {
        p->vel.vx -= (p->vel.vx + 1) >> 4;
        p->vel.vz -= (p->vel.vz + 1) >> 4;
    }
    if (!(flags & 0x20) && p->pos.vy < g->unk1C) {
        if (flags & 0x80) {
        dead:
            alive = 0;
        } else if (flags & 0x40) {
            life = p->state;
            {
                int32_t rnd = rand() & life;

                /* FORCED: the empty do-while is a block barrier that keeps the rand() mask ahead of the
                   vel.vx load as in retail; without it the two loads swap (best natural result 181/183). */
                do {
                } while (0);
                vy = p->vel.vx;
                half = life >> 1;
                p->vel.vx = (vy >> 1) + rnd - half;
            }
            p->vel.vz = (p->vel.vz >> 1) + (rand() & life) - half;
            r0 = rand();
            r1 = rand() & half;
            quarter = life >> 2;
            vy = p->vel.vy >> ((r0 & 1) + 1);
            vy = vy >= 0 ? vy : -vy;
            vy += r1;
            vy -= quarter;
            p->vel.vy = vy;
            p->pos.vy = g->unk1C;
        } else {
            p->pos.vy = g->unk1C;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
        }
    }
    return alive;
#undef g
#undef p
}
#endif

/* 0x8006DDEC: sub_8006DDEC (counterpart of the prototype collision.c func_8006E0BC, unnamed in SIPHON.MAP). Attaches or detaches an object's hand-held collision detector at the CAS hip motion: attach (1) restores the saved detector, moves it to the hip height in the object frame, sets the carry velocity from the hip offsets (reversed or doubled while retreating), copies the floor detector's records, makes it the floor detector and sets its three flags; detach (0, no hip motion) saves it and re-bases it on the floor detector. Both paths store the object height above its lowest point. Retail drops the prototype's walk-key test and sets the flags to 1. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_8006DDEC(uint8_t *gobjPtr, uint8_t attach)
{
    typedef struct SfHdVec {
        int32_t vx, vy, vz, pad;
    } SfHdVec;
    typedef struct SfHdDet {
        uint8_t pad00[20];
        int32_t height;
        int32_t base;
        uint8_t pad1C[32];
        uint32_t translation[17];
        int32_t nextY;
        uint8_t pad84[232];
        int32_t count;
        void **records;
    } SfHdDet;
    typedef struct SfHdInfo {
        uint8_t pad00[12];
        int32_t vx, vy, vz;
        uint8_t pad18[5];
        uint8_t flag1D, flag1E, flag1F;
        uint8_t pad20[4];
        SfHdDet *floor;
        uint8_t pad28[4];
        SfHdDet *hold;
        SfHdDet *holdSaved;
    } SfHdInfo;
    typedef struct SfHdMove {
        uint8_t pad00[272];
        int32_t lowest[4];
        int32_t top[4];
        uint8_t pad130[112];
        SfHdInfo *coll;
    } SfHdMove;
    typedef struct SfHdCas {
        uint32_t flags;
    } SfHdCas;
    typedef struct SfHdAnim {
        uint8_t pad00[12];
        uint32_t frame;
    } SfHdAnim;
    typedef struct SfHdGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfHdAnim *anim;
        SfHdMove *move;
        SfHdCas *cas;
    } SfHdGobj;
    extern int8_t *CASGetHipMotion(int16_t id);
    extern uint8_t sfFullRetreat(uint8_t *gobj) __asm__("JoystickGobjIsInFullRetreat");
#define gobj ((SfHdGobj *)gobjPtr)
    SfHdVec v;
    /* FORCED: unused1 and unused2 are never referenced; they only give the 88-byte frame retail reserves (v at sp+16,
       the 32 bytes at sp+32..63 unreferenced), as the two unused locals of the prototype func_8006E0BC do. Without them the body is
       identical but the frame is 64 bytes (best natural result 144/158 words, only the frame offsets differ). */
    SfHdVec unused1;
    int16_t unused2[4];
    SfHdInfo *info;
    SfHdDet *det;
    int8_t *hip;
    int32_t i;

    info = gobj->move->coll;
    hip = CASGetHipMotion(gobj->id);
    if (hip != 0) {
        if (attach == 1) {
            if (info->hold == 0) {
                info->hold = info->holdSaved;
                info->holdSaved = 0;
            }
            det = info->hold;
            if (det != 0) {
                v.vx = 0;
                v.vy = det->height - hip[1];
                v.vz = 0;
                EGSFrameTransformVector((SfVector3 *)&v, gobj->anim->frame, 0, (SfVector3 *)&v);
                MovementBasicInfoUpdateCurrent((uint32_t)(uintptr_t)det->translation);
                MovementBasicInfoUpdate(det->translation, (SfOffset4 *)&v);
                info->vx = -(hip[0] << 12);
                info->vy = 0;
                info->vz = -(hip[2] << 12);
                if (sfFullRetreat(gobjPtr)) {
                    if (gobj->cas->flags & 0x100000) {
                        info->vz = -info->vz;
                    } else if (gobj->cas->flags & 4) {
                        info->vz = -(info->vz * 2);
                    }
                }
                if (info->floor != 0) {
                    det->count = info->floor->count;
                    for (i = 0; i < det->count; i++) {
                        det->records[i] = info->floor->records[i];
                    }
                } else {
                    det->count = 0;
                }
                info->floor = det;
                info->flag1D = 1;
                info->flag1E = 1;
                info->flag1F = 1;
                det->base = gobj->move->top[0] - gobj->move->lowest[0];
            }
        }
    } else if (attach == 0) {
        if (info->holdSaved == 0) {
            info->holdSaved = info->hold;
            info->hold = 0;
        }
        det = info->hold;
        if (det != 0 && info->floor != 0) {
            v.vx = 0;
            v.vy = 0;
            v.vz = 0;
            v.vy = info->floor->nextY - info->floor->height + det->height;
            MovementBasicInfoUpdateCurrent((uint32_t)(uintptr_t)det->translation);
            MovementBasicInfoUpdate(det->translation, (SfOffset4 *)&v);
            det->base = gobj->move->top[0] - gobj->move->lowest[0];
        }
    }
    return 1;
#undef gobj
}
#endif

/* 0x8003CED0: sub_8003CED0 (counterpart of the prototype interface.c func_8003D53C, unnamed in SIPHON.MAP). Places the radar bomb marker: inside the radar range (|x| < 24, |y| < 20) it pulses the colour with gSystemTick, offsets the point to the radar centre (-153, 80) and places mBombPoly through InterfacePlaceQuad with the point passed as one packed word; otherwise it parks the quad off screen. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8003CED0(int32_t *pos)
{
    typedef union SfBpPoint {
        struct {
            int16_t vx, vy;
        } p;
        int32_t w;
    } SfBpPoint;
    typedef struct SfBpPoly {
        uint8_t tag[12];
        union {
            uint32_t word;
            uint8_t c[4];
        } color;
        uint32_t xy[4];
    } SfBpPoly;
    extern SfBpPoly mBombPoly;
    extern uint32_t gSystemTick;
    extern void sfPlaceQuad(SfBpPoly *poly, SfBpPoint pos, int32_t w, int32_t h) __asm__("InterfacePlaceQuad");
#define SF_BP_ABS(x) ({ int32_t _v = (x); if (_v < 0) _v = -_v; _v; })
#define SF_BP_ADD(a, b) ((a)->p.vx += (b)->p.vx, (a)->p.vy += (b)->p.vy)
    SfBpPoint pt;
    SfBpPoint center;
    uint32_t f;
    int32_t c;
    int32_t col;

    if (pos != 0) {
        if (SF_BP_ABS(pos[0]) < 24 && SF_BP_ABS(pos[1]) < 20) {
            center.w = 0x50FF67;
            f = ~gSystemTick & 7;
            c = f << 5;
            col = ((c | 0x1F) << 16) | ((c & 0xFF) << 8) | (c & 0xFF);
            mBombPoly.color.word = col | 0x28000000;
            pt.w = (uint16_t)pos[0] | ((uint16_t)pos[1] << 16);
            SF_BP_ADD(&pt, &center);
            {
                /* FORCED: unused is never referenced; it only gives the 40-byte frame retail reserves (pt/center at
                   sp+16/20, 8 dead bytes at sp+24..31), as the leftover block of the prototype func_8003D53C does.
                   Without it the frame is 32 bytes (best natural result 72/76 words, only the frame differs). */
                uint8_t unused[8];
            }
            sfPlaceQuad(&mBombPoly, pt, f >> 1, f >> 1);
            mBombPoly.color.c[3] |= 2;
            return;
        }
    }
    mBombPoly.xy[0] = 0x04000400;
    mBombPoly.xy[1] = 0x04000400;
    mBombPoly.xy[2] = 0x04000400;
#undef SF_BP_ABS
#undef SF_BP_ADD
}
#endif

/* 0x8001A7AC: sub_8001A7AC (counterpart of the prototype camera.c func_8001A228, unnamed in SIPHON.MAP). Scalar camera spring step: unless at rest, the wanted velocity is the target offset times the gain, the acceleration toward it is clamped to maxAccel, the velocity is cut at zero or at the wanted value and clamped to maxVel, and the value moves by the velocity rounded away from zero from 20.12. The clamps are the prototype's two inline helpers, written as block macros over the locals' addresses. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8001A7AC(int32_t *springPtr)
{
    typedef struct SfCsSpring {
        int32_t value;
        int32_t vel;
        int32_t accel;
        int32_t target;
        int32_t pad10[2];
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCsSpring;
#define s ((SfCsSpring *)springPtr)
#define SF_CS_CLAMP_ABS(p, m) \
    if ((m) >= 0) { \
        if ((m) < *(p)) { \
            *(p) = (m); \
        } else if (*(p) < -(m)) { \
            *(p) = -(m); \
        } \
    }
#define SF_CS_CLAMP_ABS_ALWAYS(p, m) \
    { \
        int32_t _x = *(p); \
        int32_t _m = (m); \
        if (_m >= 0 && (_m < _x || _x < (_m = -_m))) { \
            *(p) = _m; \
        } else { \
            *(p) = _x; \
        } \
    }
    int32_t accel;
    int32_t vel;
    int32_t want;
    int32_t v;

    if (s->value == s->target && s->vel == 0 && s->accel == 0) {
        return;
    }
    want = (s->target - s->value) * s->gain;
    accel = want - s->vel;
    SF_CS_CLAMP_ABS(&accel, s->maxAccel);
    vel = s->vel + accel;
    if ((vel > 0 && want <= 0) || (vel < 0 && want >= 0)) {
        vel = 0;
    } else if ((vel > 0 && vel >= want) || (vel < 0 && vel <= want)) {
        vel = want;
    }
    SF_CS_CLAMP_ABS_ALWAYS(&vel, s->maxVel);
    s->accel = vel - s->vel;
    s->vel = vel;
    v = vel;
    if (v >= 0) {
        v += 0xFFF;
    } else {
        v -= 0xFFF;
    }
    if (v >= 0) {
        v >>= 12;
    } else {
        v = -(-v >> 12);
    }
    s->value += v;
    {
        /* FORCED: unused is never referenced; it only gives the 16-byte frame retail reserves (accel and vel at
           sp+0/4, 8 dead bytes above them), as in the prototype func_8001A228. Without it the frame is 8 bytes
           (best natural result 92/94 words, only the frame size differs). */
        int32_t unused[2];
    }
#undef SF_CS_CLAMP_ABS
#undef SF_CS_CLAMP_ABS_ALWAYS
#undef s
}
#endif

/* 0x8003BE84: sub_8003BE84 (counterpart of the prototype interface.c func_8003C4F8, unnamed in SIPHON.MAP). Radar NPC blip colour: stores the slot's threat level, maps it to red/yellow/green (negative = 0xFA6464), steps the blip colour toward it by at most 10 per channel (the prototype's inline iStepColor over the two colours' addresses) and, when the slot holds the player's current target in target mode, blends the player marker colour toward 0x503028 with rcos(gSystemTick). FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8003BE84(int32_t slot, int32_t level)
{
    typedef struct SfRbPoly {
        uint8_t tag[12];
        uint32_t color;
        uint8_t xy[20];
    } SfRbPoly;
    typedef union SfRbColor {
        int32_t w;
        uint8_t c[4];
    } SfRbColor;
    typedef struct SfRbTarget {
        int16_t targetId;
    } SfRbTarget;
    typedef struct SfRbGobj {
        uint8_t pad00[20];
        SfRbTarget *target;
    } SfRbGobj;
    extern int32_t SfRadarNpcWords[];
    extern SfRbPoly SfRadarNpcBlipPolys[];
    extern int16_t SfRadarNpcIds[];
    extern SfRbPoly SfRadarPlayerPoly;
    extern uint8_t SfByte_80116B7C;
    extern SfRbGobj *sfRbPlayer __asm__("gObjPlayer");
    extern uint32_t gSystemTick;
    extern int rcos(int a);
    SfRbPoly *blip;
    int32_t k;
    SfRbColor cur;
    SfRbColor want;
    int32_t c;

    SfRadarNpcWords[slot] = level;
    blip = &SfRadarNpcBlipPolys[slot];
    if (level < 0) {
        level = 0xFA6464;
    } else if (level < 0x553) {
        level *= 0x300;
        k = level >> 12;
        if (level < 0) {
            k = -(-level >> 12);
        }
        level = (k & 0xFF) | 0xFF00;
    } else if (level < 0xAA7) {
        level = (level - 0x553) * 0x300;
        k = level >> 12;
        if (level < 0) {
            k = -(-level >> 12);
        }
        level = ((~k & 0xFF) << 8) | 0xFF;
    } else {
        level = 0xFF;
    }
    cur.w = blip->color;
    want.w = level;
    {
        SfRbColor *pc = &cur;
        SfRbColor *pw = &want;

        for (c = 0; c < 3; c++) {
            if (pw->c[c] < pc->c[c]) {
                pw->c[c] = (pw->c[c] < pc->c[c] - 10) ? pc->c[c] - 10 : pw->c[c];
            } else {
                int32_t v = pw->c[c];

                if (pc->c[c] + 10 < v) {
                    v = pc->c[c] + 10;
                }
                pw->c[c] = v;
            }
        }
    }
    level = want.w;
    blip->color = level | 0x28000000;
    if (sfRbPlayer->target->targetId == SfRadarNpcIds[slot] && SfByte_80116B7C) {
        /* FORCED: unused is never referenced; it only gives the 48-byte frame retail reserves (cur/want at sp+16/20,
           8 dead bytes at sp+24..31, mix at sp+32), as the unused array of the prototype func_8003C4F8 does. Without
           it the frame is 40 bytes (best natural result 131/139 words, only the mix offset and frame differ). */
        uint8_t unused[8];
        uint8_t mix[4];
        uint8_t *m = mix;
        int32_t t;
        int32_t i;

        cur.w = level;
        want.w = 0x503028;
        t = (rcos(gSystemTick << 8) + 0x1000) >> 5;
        m[3] = 0;
        for (i = 0; i < 3; i++) {
            m[i] = (t * cur.c[i] + (0x100 - t) * want.c[i]) >> 8;
        }
        SfRadarPlayerPoly.color = *(int32_t *)mix | 0x28000000;
    }
}
#endif

/* 0x80072274: sub_80072274 (counterpart of the prototype collision.c func_80071E04, unnamed in SIPHON.MAP). Momentum exchange between an object and the object it touches: mass-scales both velocities, writes the relative velocity, and returns in the last argument the object's mass-scaled acceleration minus the change toward the shared velocity (the mass-weighted mean when the other object has mass, its velocity otherwise, zero without one). FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_80072274(void *aPtr, void *bPtr, void *relPtr, void *outPtr)
{
    typedef struct SfRmVec {
        int32_t vx, vy, vz, pad;
    } SfRmVec;
    typedef struct SfRmMove {
        uint8_t pad00[96];
        SfRmVec vel;
        SfRmVec accel;
        uint8_t pad80[132];
        int32_t mass;
    } SfRmMove;
    typedef struct SfRmGobj {
        uint8_t pad00[12];
        SfRmMove *move;
    } SfRmGobj;
#define a ((SfRmGobj *)aPtr)
#define b ((SfRmGobj *)bPtr)
#define rel ((SfRmVec *)relPtr)
#define out ((SfRmVec *)outPtr)
    SfRmVec va;
    SfRmVec vb;
    SfRmVec aa;
    SfRmVec ab;
    SfRmVec pa;
    SfRmVec pb;
    SfRmVec sum;
    SfRmVec vc;
    SfRmVec dv;
    int32_t ratio;
    int32_t ma;
    int32_t mb;

    /* FORCED: taking ratio's address keeps it in a stack slot (sp+160, spilled around the three EGSMathFIXMul calls
       through $5) as retail does, as in the prototype func_80071E04. Without it ratio lives in s0 and the frame is
       184 bytes (best natural result 136/250 words). */
    (void)&ratio;
    va = a->move->vel;
    aa = a->move->accel;
    ma = a->move->mass;
    if (ma == 0x1000) {
        pa = va;
    } else {
        pa.vx = EGSMathFIXMul(va.vx, ma);
        pa.vy = EGSMathFIXMul(va.vy, ma);
        pa.vz = EGSMathFIXMul(va.vz, ma);
    }
    if (b != 0 && b->move != 0) {
        vb = b->move->vel;
        ab = b->move->accel;
        rel->vx = va.vx - vb.vx;
        rel->vy = va.vy - vb.vy;
        rel->vz = va.vz - vb.vz;
        mb = b->move->mass;
        if (mb > 0) {
            if (mb == 0x1000) {
                pb = vb;
            } else {
                pb.vx = EGSMathFIXMul(vb.vx, mb);
                pb.vy = EGSMathFIXMul(vb.vy, mb);
                pb.vz = EGSMathFIXMul(vb.vz, mb);
            }
            sum.vx = pa.vx + pb.vx;
            sum.vy = pa.vy + pb.vy;
            sum.vz = pa.vz + pb.vz;
            ratio = EGSMathFIXDiv(ma, ma + mb);
            vc.vx = EGSMathFIXMul(sum.vx, ratio);
            vc.vy = EGSMathFIXMul(sum.vy, ratio);
            vc.vz = EGSMathFIXMul(sum.vz, ratio);
        } else if (ma == 0x1000) {
            vc = vb;
        } else {
            vc.vx = EGSMathFIXMul(vb.vx, ma);
            vc.vy = EGSMathFIXMul(vb.vy, ma);
            vc.vz = EGSMathFIXMul(vb.vz, ma);
        }
    } else {
        ab.vx = 0;
        ab.vy = 0;
        ab.vz = 0;
        *rel = va;
        vc.vx = 0;
        vc.vy = 0;
        vc.vz = 0;
    }
    dv.vx = vc.vx - pa.vx;
    dv.vy = vc.vy - pa.vy;
    dv.vz = vc.vz - pa.vz;
    if (ma == 0x1000) {
        *out = aa;
    } else {
        out->vx = EGSMathFIXMul(aa.vx, ma);
        out->vy = EGSMathFIXMul(aa.vy, ma);
        out->vz = EGSMathFIXMul(aa.vz, ma);
    }
    out->vx -= dv.vx;
    out->vy -= dv.vy;
    out->vz -= dv.vz;
    return 1;
#undef a
#undef b
#undef rel
#undef out
}
#endif

/* 0x8007265C: sub_8007265C (counterpart of the prototype collision.c func_800721EC, the detector drive; unnamed in SIPHON.MAP). For the detector the object stands on: builds the drive force from the object's facing (or copies the stored drive when not attached), derives the velocity by the mass, adds the floor detector's next and current velocity on the unlocked axes (projected on the facing or its right when one axis is locked), clamps upward components, and in pure strafe removes the camera-right component of both. Retail adds the attached test (info+28) and reads the axis locks from info+29..31. FORCED (shaping_local, duplicate_alias): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_8007265C(uint8_t *gobjPtr, void *det, void *velPtr, void *outPtr)
{
    typedef struct SfDmVec {
        int32_t vx, vy, vz, pad;
    } SfDmVec;
    typedef struct SfDmDet {
        uint8_t pad00[92];
        SfDmVec curVel;
        uint8_t pad6C[48];
        SfDmVec nextVel;
    } SfDmDet;
    typedef struct SfDmInfo {
        uint8_t pad00[12];
        SfDmVec drive;
        uint8_t attached;
        int8_t lock[3];
        uint8_t pad20[4];
        SfDmDet *floor;
    } SfDmInfo;
    typedef struct SfDmMove {
        uint8_t pad00[260];
        int32_t mass;
        uint8_t pad108[152];
        SfDmInfo *coll;
    } SfDmMove;
    typedef struct SfDmFrame {
        int16_t m[3][3];
    } SfDmFrame;
    typedef struct SfDmAnim {
        uint8_t pad00[12];
        SfDmFrame *frame;
    } SfDmAnim;
    typedef struct SfDmGobj {
        uint8_t pad00[8];
        SfDmAnim *anim;
        SfDmMove *move;
    } SfDmGobj;
    typedef struct SfDmMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfDmMatrix;
    extern SfDmMatrix ***sfDmCamera __asm__("gCamera");
    extern uint8_t sfDmPureStrafe(uint8_t *gobj) __asm__("JoystickGobjIsInPureStrafe");
#define obj ((SfDmGobj *)gobjPtr)
#define vel ((SfDmVec *)velPtr)
#define out ((SfDmVec *)outPtr)
#define SF_DM_DOT(a, b) (EGSMathFIXMul((a).vx, (b).vx) + EGSMathFIXMul((a).vy, (b).vy) + EGSMathFIXMul((a).vz, (b).vz))
#define SF_DM_CAM (**sfDmCamera)
    SfDmVec fwd;
    SfDmVec right;
    SfDmVec t;
    SfDmVec g;
    int8_t free[3];
    int32_t mass;
    SfDmInfo *info;

    /* FORCED: (1) d1..d6 have their addresses taken ((void)&dN) so that each dot product lives in its own stack
       slot (sp+88..100, 168/172) and is reloaded through $5 around the EGSMathFIXMul calls, as in retail and the
       prototype func_800721EC; (2) the second multiplier of each drive term is read through a const view of info,
       which lets the t.vx store sink past that load into the call's delay slot as retail schedules it. Without them
       the best natural result is 94/586 words (size 2,320). */
    mass = obj->move->mass;
    info = obj->move->coll;
    vel->vx = 0;
    vel->vy = 0;
    vel->vz = 0;
    out->vx = 0;
    out->vy = 0;
    out->vz = 0;
    if (det == info->floor) {
        fwd.vx = obj->anim->frame->m[0][2];
        fwd.vy = obj->anim->frame->m[1][2];
        fwd.vz = obj->anim->frame->m[2][2];
        fwd.vy = -fwd.vy;
        right.vx = fwd.vz;
        right.vy = 0;
        right.vz = -fwd.vx;
        if (info->attached) {
            if (info->drive.vx != 0) {
                t.vx = EGSMathFIXMul(right.vx, info->drive.vx);
                t.vy = EGSMathFIXMul(right.vy, ((const SfDmInfo *)info)->drive.vx);
                t.vz = EGSMathFIXMul(right.vz, info->drive.vx);
                out->vx += t.vx;
                out->vy += t.vy;
                out->vz += t.vz;
            }
            if (info->drive.vz != 0) {
                t.vx = EGSMathFIXMul(fwd.vx, info->drive.vz);
                t.vy = EGSMathFIXMul(fwd.vy, ((const SfDmInfo *)info)->drive.vz);
                t.vz = EGSMathFIXMul(fwd.vz, info->drive.vz);
                out->vx += t.vx;
                out->vy += t.vy;
                out->vz += t.vz;
            }
            out->vy += info->drive.vy;
        } else {
            *out = info->drive;
        }
        *vel = *out;
        if (mass != 0x1000 && mass != 0) {
            vel->vx = EGSMathFIXDiv(vel->vx, mass);
            vel->vy = EGSMathFIXDiv(vel->vy, mass);
            vel->vz = EGSMathFIXDiv(vel->vz, mass);
        }
        free[0] = info->lock[0] == 0;
        free[1] = info->lock[1] == 0;
        free[2] = info->lock[2] == 0;
        if (free[0] || free[1] || free[2]) {
            g = info->floor->nextVel;
            if (free[0]) {
                if (free[2]) {
                    out->vx += g.vx;
                    out->vz += g.vz;
                } else {
                    int32_t d1;

                    (void)&d1;
                    d1 = SF_DM_DOT(g, right);
                    t.vx = EGSMathFIXMul(right.vx, d1);
                    t.vy = EGSMathFIXMul(right.vy, d1);
                    t.vz = EGSMathFIXMul(right.vz, d1);
                    out->vx += t.vx;
                    out->vy += t.vy;
                    out->vz += t.vz;
                }
            } else {
                int32_t d2;

                (void)&d2;
                d2 = SF_DM_DOT(g, fwd);
                t.vx = EGSMathFIXMul(fwd.vx, d2);
                t.vy = EGSMathFIXMul(fwd.vy, d2);
                t.vz = EGSMathFIXMul(fwd.vz, d2);
                out->vx += t.vx;
                out->vy += t.vy;
                out->vz += t.vz;
            }
            if (free[1]) {
                out->vy += g.vy;
            }
            if (mass != 0x1000 && mass != 0) {
                out->vx = EGSMathFIXMul(out->vx, mass);
                out->vy = EGSMathFIXMul(out->vy, mass);
                out->vz = EGSMathFIXMul(out->vz, mass);
            }
            if (out->vy <= 0) {
                out->vy = 0;
            }
            g = info->floor->curVel;
            if (free[0]) {
                if (free[2]) {
                    vel->vx += g.vx;
                    vel->vz += g.vz;
                } else {
                    int32_t d3;

                    (void)&d3;
                    d3 = SF_DM_DOT(g, right);
                    t.vx = EGSMathFIXMul(right.vx, d3);
                    t.vy = EGSMathFIXMul(right.vy, d3);
                    t.vz = EGSMathFIXMul(right.vz, d3);
                    vel->vx += t.vx;
                    vel->vy += t.vy;
                    vel->vz += t.vz;
                }
            } else {
                int32_t d4;

                (void)&d4;
                d4 = SF_DM_DOT(g, fwd);
                t.vx = EGSMathFIXMul(fwd.vx, d4);
                t.vy = EGSMathFIXMul(fwd.vy, d4);
                t.vz = EGSMathFIXMul(fwd.vz, d4);
                vel->vx += t.vx;
                vel->vy += t.vy;
                vel->vz += t.vz;
            }
            if (free[1]) {
                vel->vy += g.vy;
            }
            if (vel->vy <= 0) {
                vel->vy = 0;
            }
        }
    }
    if (sfDmPureStrafe(gobjPtr)) {
        SfDmVec axis;
        SfDmVec proj;
        SfDmMatrix cam;
        int32_t d5;
        int32_t d6;

        (void)&d5;
        (void)&d6;
        cam.m[0][0] = SF_DM_CAM->m[0][0];
        cam.m[0][1] = -SF_DM_CAM->m[0][1];
        cam.m[0][2] = SF_DM_CAM->m[0][2];
        cam.m[1][0] = -SF_DM_CAM->m[1][0];
        cam.m[1][1] = SF_DM_CAM->m[1][1];
        cam.m[1][2] = -SF_DM_CAM->m[1][2];
        cam.m[2][0] = SF_DM_CAM->m[2][0];
        cam.m[2][1] = -SF_DM_CAM->m[2][1];
        cam.m[2][2] = SF_DM_CAM->m[2][2];
        proj.vx = cam.m[0][0];
        proj.vy = cam.m[1][0];
        proj.vz = cam.m[2][0];
        axis.vx = -proj.vz;
        axis.vy = 0;
        axis.vz = proj.vx;
        d5 = SF_DM_DOT(*out, axis);
        proj.vx = EGSMathFIXMul(axis.vx, d5);
        proj.vy = EGSMathFIXMul(axis.vy, d5);
        proj.vz = EGSMathFIXMul(axis.vz, d5);
        out->vx -= proj.vx;
        out->vy -= proj.vy;
        out->vz -= proj.vz;
        d6 = SF_DM_DOT(*vel, axis);
        proj.vx = EGSMathFIXMul(axis.vx, d6);
        proj.vy = EGSMathFIXMul(axis.vy, d6);
        proj.vz = EGSMathFIXMul(axis.vz, d6);
        vel->vx -= proj.vx;
        vel->vy -= proj.vy;
        vel->vz -= proj.vz;
    }
    return 1;
#undef obj
#undef vel
#undef out
#undef SF_DM_DOT
#undef SF_DM_CAM
}
#endif

/* 0x80026808: sub_80026808 (counterpart of the prototype SIPHON.MAP iWeaponGrenadeCB, player.c; inventory name kept). Per-tick grenade update: after 60 ticks deletes the animation and sets off a gas cloud (kind 0x14, sub_8006AE14) or an explosion for the thrower, then removes the object; otherwise steps the flight, casts a line of sight 19 units ahead and, when it moved, damages a hit window or bounces off what it hit (friction on the tangential part scaled by the normal/velocity fuzzy-length ratio, restitution on the normal part, a bounce sound above 12.8 units, gas grenades go off at once); then emits the fuse particles and requeues itself through EGSDisplayQueueInterrupt. The prototype's static inline helpers (GrenadeSwap, GrenadeFuzzyLength, GrenadeDot, GrenadeFixDiv) are shared from sf/main_a_inline.h as SfGrenade*. FORCED (block_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_80026808(uint8_t *grenadePtr)
{
    typedef SfGrenadeVec SfGrVec;
    typedef struct SfGrMove {
        SfGrVec pos;
        uint8_t pad10[64];
        SfGrVec step;
        SfGrVec launchVel;
        SfGrVec impulse;
        uint8_t pad80[176];
        int32_t restitution;
        int32_t friction;
    } SfGrMove;
    typedef struct SfGrHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfGrHealth;
    typedef struct SfGrGobj {
        uint8_t flags0;
        uint8_t flags1;
        int16_t id;
        int32_t kind;
        uint8_t *anim;
        SfGrMove *move;
        uint8_t pad10[8];
        SfGrHealth *healthInfo;
        uint8_t pad1C[6];
        uint8_t npcState;
    } SfGrGobj;
    typedef struct SfGrInfo {
        int32_t type;
        uint8_t pad04[48];
        SfGrGobj *runtime;
        uint8_t pad38[20];
    } SfGrInfo;
    typedef struct SfGrRequest {
        SfGrVec *from;
        SfGrVec *to;
        SfGrGobj *fromObj;
        SfGrGobj *toObj;
        SfGrVec *dir;
        void *angles;
        int32_t distance;
        uint8_t *noHit;
        SfGrVec *hitPos;
        SfGrVec *hitNormal;
        void *hitInfo;
        uint8_t *windowHit;
        void *windowInfo;
    } SfGrRequest;
    typedef struct SfGrOwner {
        uint8_t pad00[20];
        uint16_t id;
    } SfGrOwner;
    typedef struct SfGrHit {
        uint8_t pad00[8];
        int32_t type;
        uint8_t pad0C[60];
        SfGrOwner *owner;
    } SfGrHit;
    extern SfGrInfo *sfGrInfos __asm__("gameObjectsInfo");
    extern SfGrGobj *mGrenadeGobj[2];
    extern int16_t npcGrenadeThrowerID;
    extern int32_t losWindowCount;
    extern SfGrGobj *losWindowArray[];
    extern SfGrHit *losHitsSorted[];
    extern void sub_8006AE14(int32_t id, SfGrVec *pos, int32_t active);
    extern void DamageExplosion(int32_t id, SfGrVec *pos, int32_t active);
    extern void MovementRemoveGobj(SfGrGobj *gobj);
    extern uint8_t _LOSPoint2PointCollide(SfGrRequest *req);
    extern void DamageGOBJ(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind);
    extern void npcGrenadeLanded(uint8_t npc);
    extern void SysPlaySong(int32_t a, int32_t song, SfGrGobj *gobj, int32_t d);
    extern void ParticleFuse(SfGrVec *pos);
#define grenade ((SfGrGobj *)grenadePtr)
#define SF_GR_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))

    SfGrVec pos;
    SfGrVec hitPos;
    SfGrVec hitNormal;
    SfGrVec step;
    SfGrVec dir;
    SfGrVec next;
    SfGrVec ahead;
    SfGrVec push;
    SfGrVec vel;
    SfGrVec tang;
    SfGrVec norm;
    SfGrGobj *hit;
    SfGrHit *los;
    int32_t kind;
    int32_t thrower;
    int32_t id;
    int32_t dot;
    int32_t ratio;
    int32_t scale;
    uint8_t noHit;
    SfGrGobj *gobj = grenade;
    void *display = *(void **)gCamera;

    pos = grenade->move->pos;
    kind = grenade->kind;
    if (grenade->flags1++ > 60) {
        EGSDisplayDeleteAnim((uint8_t *)display, grenade->anim);
        pos = grenade->move->pos;
        thrower = grenade == mGrenadeGobj[0] ? gPlayerOffset : npcGrenadeThrowerID;
        if (kind == 0x14) {
            sub_8006AE14(thrower, &pos, 1);
        } else {
            DamageExplosion(thrower, &pos, 1);
        }
        MovementRemoveGobj(gobj);
        gobj->flags0 = 1;
        return;
    }
    step = gobj->move->step;
    next.vx = pos.vx + SF_GR_FIX(step.vx);
    next.vy = pos.vy + SF_GR_FIX(step.vy);
    next.vz = pos.vz + SF_GR_FIX(step.vz);
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&step, (uint32_t)(uintptr_t)&dir);
    ahead.vx = next.vx + SF_GR_FIX(dir.vx * 19);
    ahead.vy = next.vy + SF_GR_FIX(dir.vy * 19);
    ahead.vz = next.vz + SF_GR_FIX(dir.vz * 19);
    /* FORCED: the request sits two blocks deep (the outer block holds nothing else) so that its stack slot is free
       again when the fuzzy-length helpers are inlined below; their locals then reuse it (sp+200..208) as in retail
       and the prototype iWeaponGrenadeCB. With one block they get fresh slots and the frame grows to 320 bytes
       (best natural result 511/547 words). */
    {
        {
            SfGrRequest req;

            req.from = &pos;
            req.to = &ahead;
            req.fromObj = gobj;
            req.toObj = 0;
            req.noHit = &noHit;
            req.hitPos = &hitPos;
            req.hitNormal = &hitNormal;
            req.hitInfo = 0;
            _LOSPoint2PointCollide(&req);
        }
    }
    if (pos.vx != ahead.vx || pos.vy != ahead.vy || pos.vz != ahead.vz) {
        if (losWindowCount != 0) {
            DamageGOBJ((int16_t)gPlayerOffset, (int16_t)gPlayerOffset, losWindowArray[0]->id, 100, 0);
        } else if (!noHit) {
            los = losHitsSorted[0];
            hit = 0;
            id = los != 0 && los->type == 1 ? los->owner->id & 0x3FF : -1;
            if (id >= 0) {
                hit = sfGrInfos[id].runtime;
            }
            if (hit == 0 || (uint32_t)(hit->npcState - 1) >= 2 || hit->healthInfo->health == -1) {
                npcGrenadeLanded(grenade != mGrenadeGobj[0]);
                push.vx = hitPos.vx - next.vx;
                push.vy = hitPos.vy - next.vy;
                push.vz = hitPos.vz - next.vz;
                push.vx <<= 12;
                push.vy <<= 12;
                push.vz <<= 12;
                gobj->move->step.vx += push.vx;
                gobj->move->step.vy += push.vy;
                gobj->move->step.vz += push.vz;
                push.vx = hitNormal.vx << 4;
                push.vy = hitNormal.vy << 4;
                push.vz = hitNormal.vz << 4;
                gobj->move->step.vx += push.vx;
                gobj->move->step.vy += push.vy;
                gobj->move->step.vz += push.vz;
                vel.vx = gobj->move->launchVel.vx + gobj->move->impulse.vx;
                vel.vy = gobj->move->launchVel.vy + gobj->move->impulse.vy;
                vel.vz = gobj->move->launchVel.vz + gobj->move->impulse.vz;
                SfGrenadeDot(&vel, &hitNormal, &dot);

                norm.vx = EGSMathFIXMul(hitNormal.vx, dot);
                norm.vy = EGSMathFIXMul(hitNormal.vy, dot);
                norm.vz = EGSMathFIXMul(hitNormal.vz, dot);
                tang.vx = vel.vx - norm.vx;
                tang.vy = vel.vy - norm.vy;
                tang.vz = vel.vz - norm.vz;
                {
                    int32_t fr = gobj->move->friction;

                    SfGrenadeFixDiv(SfGrenadeFuzzyLength(norm.vx, norm.vy, norm.vz),
                                    SfGrenadeFuzzyLength(vel.vx, vel.vy, vel.vz) + 1, &ratio);
                    scale = fr * ratio;
                }
                scale = SF_GR_FIX(scale);
                scale = -scale;
                tang.vx = EGSMathFIXMul(tang.vx, scale);
                tang.vy = EGSMathFIXMul(tang.vy, scale);
                tang.vz = EGSMathFIXMul(tang.vz, scale);
                gobj->move->impulse.vx += tang.vx;
                gobj->move->impulse.vy += tang.vy;
                gobj->move->impulse.vz += tang.vz;
                scale = gobj->move->restitution;
                scale = -scale;
                scale -= 0x1000;
                norm.vx = EGSMathFIXMul(norm.vx, scale);
                norm.vy = EGSMathFIXMul(norm.vy, scale);
                norm.vz = EGSMathFIXMul(norm.vz, scale);
                gobj->move->impulse.vx += norm.vx;
                gobj->move->impulse.vy += norm.vy;
                gobj->move->impulse.vz += norm.vz;
                if ((uint32_t)(norm.vx + 0xCCC0) > 0x19980 || (uint32_t)(norm.vy + 0xCCC0) > 0x19980
                    || (uint32_t)(norm.vz + 0xCCC0) > 0x19980) {
                    SysPlaySong(1, 0xB, gobj, 0);
                }
                if (kind == 0x14) {
                    gobj->flags1 = 61;
                }
            }
        }
    }
    ParticleFuse(&pos);
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_80026808, 1, (uint32_t)(uintptr_t)grenadePtr);
#undef grenade
#undef SF_GR_FIX
}
#endif

/* 0x80078724: LOSGeometry_GetIntersectLine2AnimFacePlane (prototype MAP name; UnfilteredSyphon gtegeo.c). Intersects a ray with the plane of an animated face: flips the face's vertex y, builds and normalises the face normal (stored back as halfwords), intersects (origin returned and a miss reported when the ray is parallel), then tests the point against the face with iLOSGeometry_IsIntersectPoint2CoplanarAnimFace, using a tolerance of 4 or, when SfByte_80116062 is set, 4 plus 27/4096 of one minus the cosine between the ray and the normal (retail-only), and flips the y back. FORCED (shaping_local, asm_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(uint8_t *rayPtr, uint8_t *facePtr, int32_t *outPtr, int32_t *normalPtr)
{
    typedef struct SfLfVec {
        int32_t vx, vy, vz, pad;
    } SfLfVec;
    typedef struct SfLfFix {
        int32_t vx, vy;
    } SfLfFix;
    typedef struct SfLfSVec {
        int16_t vx, vy, vz, pad;
    } SfLfSVec;
    typedef struct SfLfRay {
        SfLfVec origin;
        SfLfVec dir;
    } SfLfRay;
    typedef struct SfLfFace {
        int32_t count;
        uint8_t pad04[4];
        SfLfSVec *faceNormal;
        uint8_t pad0C[8];
        SfLfSVec *v[4];
    } SfLfFace;
    extern uint8_t SfByte_80116062;
    extern void OuterProduct0(SfLfVec *a, SfLfVec *b, SfLfVec *out);
    extern void LOSVectorNormal(SfLfVec *in, SfLfVec *out);
    extern uint8_t iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(SfLfVec *p, SfLfFace *face, int32_t tolerance);
#define ray ((SfLfRay *)rayPtr)
#define face ((SfLfFace *)facePtr)
#define out ((SfLfVec *)outPtr)
#define normal ((SfLfVec *)normalPtr)
#define SF_LF_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_LF_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SF_LF_MAX(a, b) ((a) > (b) ? (a) : (b))
    SfLfVec edge1;
    SfLfVec edge0;
    SfLfFix denom;
    SfLfVec base;
    SfLfVec diff;
    SfLfVec step;
    SfLfFix num;
    int32_t i;
    int32_t miss;
    int32_t tolerance;
    int32_t t;
    int32_t a;
    int32_t b;

    miss = 0;
    for (i = 0; i < face->count; i++) {
        face->v[i]->vy = -face->v[i]->vy;
    }
    edge1.vx = face->v[2]->vx - face->v[1]->vx;
    edge1.vy = face->v[2]->vy - face->v[1]->vy;
    edge1.vz = face->v[2]->vz - face->v[1]->vz;
    edge0.vx = face->v[0]->vx - face->v[1]->vx;
    edge0.vy = face->v[0]->vy - face->v[1]->vy;
    edge0.vz = face->v[0]->vz - face->v[1]->vz;
    OuterProduct0(&edge1, &edge0, normal);
    LOSVectorNormal(normal, normal);
    face->faceNormal->vx = normal->vx;
    face->faceNormal->vy = normal->vy;
    face->faceNormal->vz = normal->vz;
    denom.vx = ray->dir.vx * normal->vx + ray->dir.vy * normal->vy + ray->dir.vz * normal->vz;
    denom.vx = SF_LF_FIX(denom.vx);
    if (denom.vx != 0) {
        base.vx = face->v[1]->vx;
        base.vy = face->v[1]->vy;
        base.vz = face->v[1]->vz;
        diff.vx = base.vx - ray->origin.vx;
        diff.vy = base.vy - ray->origin.vy;
        diff.vz = base.vz - ray->origin.vz;
        num.vx = diff.vx * normal->vx + diff.vy * normal->vy + diff.vz * normal->vz;
        /* FORCED: t, a and b only reorder the statements: each result is stored after the next call's arguments are
           loaded (so the stores land in the call delay slots as retail schedules them), as in the prototype; and the empty
           asm in the positive arm of the tolerance rounding keeps the shift out of the jump's delay slot, which then takes
           the +4 from the join as in retail. Best natural result 254/299 words (size 1,192). */
        t = SF_LF_FIX(num.vx);
        a = ray->dir.vx;
        b = denom.vx;
        num.vx = t;
        t = EGSMathFIXDiv(a, b);
        a = ray->dir.vy;
        b = denom.vx;
        step.vx = t;
        step.vy = EGSMathFIXDiv(a, b);
        a = ray->dir.vz;
        b = denom.vx;
        t = EGSMathFIXDiv(a, b);
        a = step.vx;
        b = num.vx;
        step.vz = t;
        t = EGSMathFIXMul(a, b);
        a = step.vy;
        b = num.vx;
        step.vx = t;
        t = EGSMathFIXMul(a, b);
        a = step.vz;
        b = num.vx;
        step.vy = t;
        step.vz = EGSMathFIXMul(a, b);
        out->vx = ray->origin.vx + step.vx;
        out->vy = ray->origin.vy + step.vy;
        out->vz = ray->origin.vz + step.vz;
    } else {
        *out = ray->origin;
        miss = 1;
    }
    if (!miss) {
        tolerance = 4;
        if (SfByte_80116062) {
            GTEMath_VectorNormal((uint32_t)(uintptr_t)&ray->dir, (uint32_t)(uintptr_t)&base);
            num.vy = EGSMathFIXMul(base.vx, normal->vx) + EGSMathFIXMul(base.vy, normal->vy)
                + EGSMathFIXMul(base.vz, normal->vz);
            num.vy = abs(num.vy);
            num.vy = SF_LF_MAX(SF_LF_MIN(num.vy, 0x1000), 0);
            t = (0x1000 - num.vy) * 27;
            if (t >= 0) {
                t >>= 12;
                __asm__("");
            } else {
                t = -(-t >> 12);
            }
            tolerance = t + 4;
        }
        miss = iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(out, face, tolerance) != 1;
    }
    for (i = 0; i < face->count; i++) {
        face->v[i]->vy = -face->v[i]->vy;
    }
    face->faceNormal->vy = -face->faceNormal->vy;
    return miss;
#undef ray
#undef face
#undef out
#undef normal
#undef SF_LF_FIX
#undef SF_LF_MIN
#undef SF_LF_MAX
}
#endif
