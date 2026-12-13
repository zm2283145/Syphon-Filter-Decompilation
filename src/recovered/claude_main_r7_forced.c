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
