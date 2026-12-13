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
