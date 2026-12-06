/* Claude match-main round 2 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with claude_main_r1.c. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002C3E8: LIGHTObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of light objects: flickering lamps 107/111 (message 10 countdown toggles ObjectSetLightState and the detail mesh), falling lamp 109 (damages nearby actives while falling, smokes every fourth tick, and on landing glass, fire, radius damage, camera shake and sounds), collision boxes on activate/deactivate (6/5), shooting and save/restore (20, 21, 26, 41, 42) and death (13). Retail differs from the prototype: landing also smokes and passes the landed flag to ParticleExplosion, activation of 107/111 calls sub_8002C264, and the falling lamp plays/stops songs and calls sub_8002AF78/sub_8002AFB4. The landing test is a GNU C nested inline helper in the matching build (retail inlined it); the explosion direction initializer is the existing .rdata object D_80010F24 (gcc emits it in .rdata, apart from the jump table). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LIGHTObjDispatch(uint8_t *message)
{
    typedef struct SfLtVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLtVec;
    typedef struct SfLtFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfLtFrame;
    typedef struct SfLtAnim {
        uint8_t pad00[10];
        uint8_t flags;
        uint8_t pad0b;
        SfLtFrame *frame;
    } SfLtAnim;
    typedef struct SfLtMove {
        SfLtVec pos;
        uint8_t pad010[16];
        int32_t velX;
        int32_t velY;
        int32_t velZ;
        uint8_t pad02c[213];
        uint8_t airborne;
        uint8_t pad102[6];
        uint8_t grounded;
        uint8_t pad109[35];
        int32_t floorY;
        uint8_t pad130[100];
        uint32_t collFlags;
    } SfLtMove;
    typedef struct SfLtHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
    } SfLtHealth;
    typedef struct SfLtObj {
        uint8_t flags;
        uint8_t count;
        int16_t id;
        int32_t level;
        SfLtAnim *anim;
        SfLtMove *move;
        uint8_t pad10[8];
        SfLtHealth *health;
        uint8_t pad1c[7];
        uint8_t flags23;
    } SfLtObj;
    typedef struct SfLtInfo {
        int32_t type;
        uint8_t pad04[48];
        SfLtObj *runtime;
        uint8_t pad38[20];
    } SfLtInfo;
    typedef struct SfLtModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfLtModel;
    typedef struct SfLtList {
        int32_t count;
        SfLtInfo **infos;
    } SfLtList;
    typedef struct SfLtMsg {
        uint16_t id;
        uint16_t priority;
        int16_t from;
        int16_t pad06;
        int32_t to;
        int32_t *data;
    } SfLtMsg;
#ifdef SF_PS1_MATCHING
    extern SfLtInfo *sfLtInfos __asm__("gameObjectsInfo");
    extern SfLtModel *sfLtModels __asm__("gameObjectsModelInfo");
    extern SfLtList *sfLtActivation __asm__("objActivationList");
    extern const SfLtVec sfLtZeroDir __asm__("D_80010F24");
#define SF_LT_INFOS sfLtInfos
#define SF_LT_MODELS sfLtModels
#define SF_LT_ACTIVATION sfLtActivation
#define SF_LT_ZERO_DIR sfLtZeroDir
#else
    extern uint8_t *objActivationList;
    static const SfLtVec sfLtZeroDir = {0, 0, 0, 0};
#define SF_LT_INFOS ((SfLtInfo *)(void *)gameObjectsInfo)
#define SF_LT_MODELS ((SfLtModel *)(void *)gameObjectsModelInfo)
#define SF_LT_ACTIVATION ((SfLtList *)(void *)objActivationList)
#define SF_LT_ZERO_DIR sfLtZeroDir
#endif
    extern uint32_t gExeTick;
    extern uint32_t SfWord_8010C5F8;
    extern int32_t gExploShakeVector[];
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    extern void ParticleGlassPoint(int32_t id, int32_t gobjId, SfLtVec *point);
    extern void sub_8004FBA0(int32_t owner, int32_t *position, int32_t radius, uint32_t color, int32_t a4, int32_t a5, int32_t a6);
    extern int32_t DamageRadius(int32_t id, SfLtVec *pos, int32_t damage, int32_t inner, int32_t outer, int32_t kind, int32_t self);
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);
    extern void sub_8002AF78(uint8_t *obj);
    extern void sub_8002AFB4(uint8_t *obj);
    extern void sub_8002C264(uint8_t *obj);
    extern void SfOvlEntry_8014FD78(uint8_t *obj, int32_t type);
#ifdef SF_PS1_MATCHING
    /* GNU C nested helper: retail inlines the landing test (velocity within +-0x2000 on each axis). */
    auto inline uint8_t sfLightHasLanded(SfLtMove *move);
    inline uint8_t sfLightHasLanded(SfLtMove *move)
    {
        if ((move->grounded == 0 || !(move->collFlags & 0x100000)) && move->airborne != 0)
            return 0;
        if (move->velX < -8192 || move->velX > 8192)
            return 0;
        if (move->velY < -8192 || move->velY > 8192)
            return 0;
        if (move->velZ < -8192 || move->velZ > 8192)
            return 0;
        return 1;
    }
#else
#define sfLightHasLanded(m) (!(((m)->grounded == 0 || !((m)->collFlags & 0x100000)) && (m)->airborne != 0) \
    && (m)->velX >= -8192 && (m)->velX <= 8192 && (m)->velY >= -8192 && (m)->velY <= 8192 \
    && (m)->velZ >= -8192 && (m)->velZ <= 8192)
#endif
#define SF_LT_MSG ((SfLtMsg *)(void *)message)
    SfLtObj *obj = SF_LT_INFOS[SF_LT_MSG->to].runtime;
    int32_t type = obj->id == 666 ? 666 : SF_LT_MODELS[SF_LT_INFOS[obj->id].type].kind;
    SfLtVec pos;
    SfLtVec other;
    int32_t dist;
    SfLtList *list;
    int32_t i;
    SfLtObj *it;
    uint8_t done;
    uint8_t landed;

    switch (SF_LT_MSG->id) {
    case 10:
        if (type == 107 || type == 111) {
            if ((*(uint32_t *)obj & 0xC8) == 0x48 && obj->health->health > 0) {
                if (--obj->count == 0) {
                    obj->count = obj->level;
                    ObjectSetLightState((uint8_t *)obj, ((obj->flags >> 1) ^ 1) & 1);
                    if (obj->anim->flags & 8) {
                        if (!(obj->flags & 2))
                            EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                        else
                            EGSAnimHideDetailDef((SfAnimDetail *)(void *)obj->anim);
                    }
                }
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
            }
        } else if (type == 109) {
            done = 0;
            landed = sfLightHasLanded(obj->move);
            pos = obj->move->pos;
            list = &SF_LT_ACTIVATION[obj->level];
            for (i = 0; i < list->count; i++) {
                it = list->infos[i]->runtime;
                if (it->health->health > 0) {
                    other.x = it->anim->frame->x;
                    other.y = it->anim->frame->y;
                    other.z = it->anim->frame->z;
                    other.y = -other.y;
                    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&other, (uint32_t)(uintptr_t)&dist);
                    if (dist < 96)
                        DamageGOBJ(-1, SF_LT_MSG->from, it->id, it->health->health, 17);
                }
            }
            if ((gExeTick & 3) == (uint32_t)(obj->id & 3) || landed) {
                SfLtVec at;
                SfLtVec dir = SF_LT_ZERO_DIR;

                at.x = obj->anim->frame->x;
                at.y = obj->anim->frame->y;
                at.z = obj->anim->frame->z;
                at.y = -at.y;
                ParticleExplosion(-1, &at.x, &dir.x, 2048, landed);
            }
            if (landed) {
                SfLtVec hit;

                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                obj->flags &= ~8;
                MovementRemoveGobj((uint8_t *)obj);
                hit.x = obj->anim->frame->x;
                hit.y = obj->anim->frame->y;
                hit.z = obj->anim->frame->z;
                hit.y = -hit.y;
                ParticleGlassPoint(-1, obj->id, &hit);
                sub_8004FBA0(-1, &hit.x, 4096, (uint32_t)-1, 0, 10, 30);
                DamageRadius(-1, &hit, (SfWord_8010C5F8 >> 6) & 0x3FF, 320, 320, 17, 1);
                GameCameraShakeStart(0, 5, 1, gExploShakeVector, 0, &hit.x);
                obj->flags23 |= 2;
                SysPlaySong(0, 1, (uint8_t *)obj, 0);
                SysPlaySong(0, 4, (uint8_t *)obj, 0);
                sub_8002AFB4((uint8_t *)obj);
                done = 1;
            }
            if (!done)
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        break;
    case 6:
        obj->flags |= 0x40;
        if (type != 111) {
            if (type != 52)
                CobjAddWindowGobj(obj, 1, 0, 0);
            else
                CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
            if (type == 94)
                CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, 1);
        }
        if (type == 107 || type == 111) {
            sub_8002C264((uint8_t *)obj);
            if ((*(uint32_t *)obj & 0xC8) == 0x48 && obj->health->health > 0)
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        break;
    case 5:
        obj->flags &= ~0x40;
        if (type != 111) {
            if (type != 52)
                CobjRemoveWindowGobj(obj);
            else
                CobjRemoveBulletCollisionBoxGobj(obj);
            if (type == 94)
                CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj);
        }
        break;
    case 20:
    case 21:
        if (obj->health->health > 0) {
            if (obj->flags & 2)
                ObjectSetLightState((uint8_t *)obj, 0);
            if (type != 111) {
                if (!(obj->flags & 2))
                    DamageGOBJ(-1, SF_LT_MSG->from, obj->id, obj->health->health, 15);
            } else {
                obj->flags &= ~8;
                if (obj->anim->flags & 8)
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
            }
        }
        break;
    case 26:
        if (obj->health->health > 0 && type == 94)
            DamageGOBJ(-1, SF_LT_MSG->from, obj->id, obj->health->health, 15);
        break;
    case 41:
        if (obj->health->health > 0 && type == 107)
            *SF_LT_MSG->data = obj->flags & 8;
        break;
    case 42:
        if (obj->health->health > 0) {
            if (type == 107) {
                if (*SF_LT_MSG->data != 0) {
                    obj->flags |= 8;
                } else if (obj->anim->flags & 8) {
                    ObjectSetLightState((uint8_t *)obj, 0);
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                }
            }
            break;
        }
        obj->count |= 0x80;
        /* fall through */
    case 13:
        if (obj->health->health <= 0 && !(obj->flags & 0x80)) {
            if (type != 52) {
                obj->flags |= 0x80;
                if (type != 109 || SF_LT_MSG->id != 13) {
                    if (obj->flags & 2)
                        ObjectSetLightState((uint8_t *)obj, 0);
                }
                if (type == 107)
                    obj->flags &= ~8;
                if (type == 109 && SF_LT_MSG->id != 42) {
                    if (!(obj->flags & 8)) {
                        SfLtVec at;

                        obj->flags |= 8;
                        MovementAddGobj((uint8_t *)obj);
                        PathGetPoint(obj, PathGetNumPoints((int16_t *)(void *)obj) - 1, &at.x);
                        obj->move->floorY = at.y;
                        obj->level = EGSDisplayGetAnimSector((uint32_t)(uintptr_t)obj->anim);
                        SysPlaySong(0, 0, (uint8_t *)obj, 0);
                        SysPlaySong(0, 4, (uint8_t *)obj, 0);
                        sub_8002AF78((uint8_t *)obj);
                        SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
                    }
                } else {
                    obj->flags23 |= 2;
                }
            } else if (SF_LT_MSG->id != 42) {
                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                if (obj->level == 0) {
                    obj->level = 1;
                    if (obj->anim->flags & 8)
                        EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                    if (obj->level == 0)
                        obj->health->health = obj->health->armor;
                    else
                        obj->flags |= 0x80;
                }
            } else {
                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                obj->flags |= 0x80;
                if (obj->anim->flags & 8)
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
            }
        } else {
            obj->flags23 |= 2;
        }
        break;
    case 2:
        SfOvlEntry_8014FD78((uint8_t *)obj, type);
        break;
    }
#undef SF_LT_MSG
#undef SF_LT_INFOS
#undef SF_LT_MODELS
#undef SF_LT_ACTIVATION
#undef SF_LT_ZERO_DIR
#ifndef SF_PS1_MATCHING
#undef sfLightHasLanded
#endif
}

/* 0x8002C264: sub_8002C264 (retail inventory name). Switches a light object on (flag bit 3 set: clears the dead bit, light on, active) or off. Match-main round 2, reconstructed from the US retail executable. */
void sub_8002C264(uint8_t *obj)
{
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);

    if (obj[0] & 8) {
        obj[35] &= ~2;
        ObjectSetLightState(obj, 1);
        obj[0] |= 0x40;
    } else {
        obj[0] &= ~0x40;
        ObjectSetLightState(obj, 0);
        obj[35] |= 2;
    }
}

/* 0x8003E908: sub_8003E908 (retail inventory name). Adjusts the target-cursor counter by delta (deleting the cursor when it drops to zero, capping growth at 4) and returns it. Match-main round 2, reconstructed from the US retail executable. */
int32_t sub_8003E908(int32_t delta)
{
    extern int32_t SfTargetCursorActive;
    extern void iDeleteTargetCursor(void);

    if (delta < 0) {
        if (SfTargetCursorActive == 0)
            return 0;
        SfTargetCursorActive += delta;
        if (SfTargetCursorActive <= 0)
            iDeleteTargetCursor();
    } else if (SfTargetCursorActive < 4) {
        SfTargetCursorActive += delta;
        if (SfTargetCursorActive > 4)
            SfTargetCursorActive = 4;
    }
    return SfTargetCursorActive;
}

/* 0x80086540: sub_80086540 (retail inventory name). Extends a text string's expiry tick to gSystemTick + ticks (saturating at -1 on wrap) and returns it. Match-main round 2, reconstructed from the US retail executable. */
uint32_t sub_80086540(uint16_t marker, int32_t ticks)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t gSystemTick;
#define SF_R2_TICK gSystemTick
#else
#define SF_R2_TICK gSystemTick[0]
#endif
    extern void sub_800834D8(void);
    uint8_t *text = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(marker);
    uint32_t end;

    if (text == 0)
        return 0;
    end = SF_R2_TICK + ticks;
    if (end >= *(uint32_t *)(text + 8)) {
        if (end < SF_R2_TICK)
            *(uint32_t *)(text + 8) = (uint32_t)-1;
        else
            *(uint32_t *)(text + 8) = end;
        sub_800834D8();
    }
    return *(uint32_t *)(text + 8);
#undef SF_R2_TICK
}

/* 0x800CA780: sub_800CA780 (retail inventory name). Runs the pending display callback, stores a*b (b limited to 1..255, else 0) as its delay and installs the new callback; returns 1. Match-main round 2, reconstructed from the US retail executable. */
int32_t sub_800CA780(int32_t a, int32_t b, void (*callback)(void))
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

/* 0x8006C12C: sub_8006C12C (retail inventory name). Stops the excite song when one is set, then calls sub_800C0A78 and sub_800C1B54 with the low byte of channel. The callee 0x8006BE10 is the existing MAIN binding sf_lower_stop_song_request (prototype SysStopSong). Match-main round 2, reconstructed from the US retail executable. */
void sub_8006C12C(int32_t channel)
{
    extern int32_t SfWord_8011680C;
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    extern void sub_800C0A78(int32_t channel);
    extern void sub_800C1B54(int32_t channel);

    if (SfWord_8011680C != -1)
        sf_lower_stop_song_request(SfSoundExciteSongChannel, SfSoundExciteSongId);
    sub_800C0A78(channel & 0xFF);
    sub_800C1B54(channel & 0xFF);
}

/* 0x800C5DEC: sub_800C5DEC (retail inventory name). Stores three bytes into entry index of the three 16-byte arrays of 52-byte record set at 0x80121FE8. Retail ends here; sub_800C5E3C follows. Match-main round 2, reconstructed from the US retail executable. */
void sub_800C5DEC(int32_t set, int32_t index, int32_t a, int32_t b, int32_t c)
{
    typedef struct SfMixSet {
        uint8_t head[2];
        uint8_t a[16];
        uint8_t b[16];
        uint8_t c[16];
        uint8_t pad32[2];
    } SfMixSet;
    extern SfMixSet SfData_80121FE8[];

    SfData_80121FE8[set].a[index] = a;
    SfData_80121FE8[set].b[index] = b;
    SfData_80121FE8[set].c[index] = c;
}

/* 0x800D9054: InitMasters (prototype MAP name). Allocates the master animation TMD and animation tables for maxMasterAnims entries, clears the count and the TMD table. Match-main round 2, reconstructed from the US retail executable. */
void InitMasters(void)
{
    extern int16_t SfHalf_801165CA;
    int16_t i;

    masterAnimTMDs = (int32_t *)EGSMemMalloc(maxMasterAnims * 4);
    masterAnims = (int32_t *)EGSMemMalloc(maxMasterAnims * 4);
    SfHalf_801165CA = 0;
    for (i = 0; i < maxMasterAnims; i++)
        masterAnimTMDs[i] = 0;
}
