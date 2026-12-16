/* SF1 unit: claude_main_r1 part 29 of 29 */
/* 0x8008B5BC: UseMsgGetItemText (retail inventory name). Returns the use message of an item; for items 18 and 19 formats it with the plural suffix by the gWeaponInfo[19]/[20] count byte into the shared buffer SfData_80121718. Match-main round 3 (kept in this unit, where gWeaponInfo has no host array bound), reconstructed from the US retail executable. */
char *UseMsgGetItemText(int16_t item)
{
    typedef struct SfAmInfo {
        uint8_t pad00[10];
        uint8_t count;
        uint8_t pad0b[21];
    } SfAmInfo;
#ifdef SF_PS1_MATCHING
    extern SfAmInfo sfAmInfo[] __asm__("gWeaponInfo");
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_AM_INFO sfAmInfo
#define SF_AM_COUNT(k) SF_AM_INFO[k].count
#define SF_AM_SPRINTF(o, f, a, b) sprintf(o, f, a, b)
#else
    extern uint8_t gWeaponInfo[];
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_AM_INFO ((SfAmInfo *)(void *)gWeaponInfo)
#define SF_AM_COUNT(k) SF_AM_INFO[k].count
#define SF_AM_SPRINTF(o, f, a, b) sf_host_sprintf6(o, f, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern char *gUseMsgs[];
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    char *msg = gUseMsgs[item];

    if (item == 18) {
        SF_AM_SPRINTF(SfData_80121718, SfWord_80116164, msg, SF_AM_COUNT(19) != 1 ? SfPluralSuffix : SfEmptyString);
        msg = SfData_80121718;
    } else if (item == 19) {
        SF_AM_SPRINTF(SfData_80121718, SfWord_80116164, msg, SF_AM_COUNT(20) != 1 ? SfPluralSuffix : SfEmptyString);
        msg = SfData_80121718;
    }
    return msg;
#undef SF_AM_INFO
#undef SF_AM_COUNT
#undef SF_AM_SPRINTF
}

/* SF1 unit: demo_map_matches part 254 of 270 */
#ifdef SF_PS1_MATCHING
/* US 0x8002C378. UseBeaconUpdate, November MAP 0x8008BCF0.
 * See MrSapps/UnfilteredSyphon 8950f27, src/main/pickup.c. Retail
 * delegates the light state change to ObjectLightSetAlive. */
#ifdef SF_PS1_MATCHING
void UseBeaconUpdate(uint8_t *object)
{
    typedef struct { uint8_t flags; uint8_t pad01[31]; uint32_t options; } BeaconSource;
    extern uint8_t *iObjectFindNearbyLight(uint8_t *, int32_t);
    extern void ObjectLightSetAlive(uint8_t *, uint8_t *, uint8_t);
    BeaconSource *source = (BeaconSource *)object;
    uint8_t *light = iObjectFindNearbyLight(object, 111);

    if (light != 0) {
        int32_t on = 0;

        if (!(source->options & 0x0A000000)) {
            uint32_t active = source->flags & 0x20;
            on = active != 0;
        }
        ObjectLightSetAlive(light, (uint8_t *)source, on);
    }
}
#endif
#endif

#ifdef SF_PS1_MATCHING
/* US 0x80091D08 handles slots 46 and 89. In the November image these
 * belong to BOMBObjDispatch and INTERACTObjDispatch respectively.
 * Both beacon calls here correspond to the prototype bomb paths. */
void sub_80091D08(void *input)
{
    typedef struct { uint8_t gap[20]; int32_t x, y, z; } SwitchPose;
    typedef struct {
        uint8_t gap[10];
        uint8_t flags, unused;
        const SwitchPose *pose;
    } SwitchAnim;
    typedef struct { uint8_t gap[8]; int16_t active; } SwitchPhysics;
    typedef struct {
        uint8_t flags, state;
        int16_t id;
        uint8_t gap4[4];
        SwitchAnim *anim;
        uint8_t gap12[12];
        const SwitchPhysics *physics;
        uint8_t gap28[7];
        uint8_t event;
    } SwitchObject;
    typedef struct {
        uint32_t definition;
        uint8_t gap[44];
        int16_t link;
        uint8_t gap50[2];
        SwitchObject *object;
        uint8_t tail[20];
    } SwitchRecord;
    typedef struct {
        uint16_t type;
        uint16_t unused;
        int32_t sender, receiver;
        uint32_t *event;
        uint16_t *state;
    } SwitchMessage;
    extern SwitchRecord *sfSwitchRecords __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern void InterfaceAddBomb(int32_t);
    extern void InterfaceDeleteBomb(void);
    extern void ObjectDetonateBomb(uint8_t *);
    extern void PickupRemoveUseMsg(int16_t);
    extern void UseObject(int16_t);
    extern void UseBeaconUpdate(uint8_t *);
    extern void sub_800669B4(int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void (*sfSwitchNotify)(int16_t, int16_t) __asm__("SfSwitchCallback");
    extern void SfOvlEntry_80150E9C(SwitchObject *, int32_t);
    const SwitchMessage *msg = input;
    SwitchRecord *records = sfSwitchRecords;
    SwitchObject *object = ((SwitchRecord *)
        ((uintptr_t)(msg->receiver * (int32_t)sizeof(*records)) + (uintptr_t)records))->object;
    int32_t id = object->id;
    int32_t kind;

    if (id != 666) {
        const SwitchRecord *record = (const SwitchRecord *)
            ((uintptr_t)(id * (int32_t)sizeof(*records)) + (uintptr_t)records);
        kind = gameObjectsModelInfo[record->definition].class_00;
    } else {
        kind = 666;
    }
    switch (msg->type) {
    case 6:
        object->flags |= 0x40;
        if (kind == 46) {
            CobjAddBulletCollisionBoxGobj(object, 1, 0, 0);
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 0);
            if ((object->state & 0x80) || object->physics->active <= 0)
                break;
        } else if (object->flags & 0x20) {
            break;
        }
        InterfaceAddBomb(object->id);
        break;
    case 5:
        object->flags &= ~0x40;
        if (kind == 46) {
            CobjRemoveBulletCollisionBoxGobj(object);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
            if (!(object->state & 0x80) && object->physics->active > 0)
                InterfaceDeleteBomb();
        } else if (!(object->flags & 0x20)) {
            InterfaceDeleteBomb();
        }
        break;
    case 18:
        if (!(object->flags & 0x20) && object->physics->active > 0) {
            PickupAddUseMsg(object->id, 0);
            SysPostMessage(36, 4, object->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 19:
        if (!(object->flags & 0x20)) {
            PickupRemoveUseMsg(object->id);
            SysPostMessage(25, 3, object->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 13:
        if (!(object->state & 0x80) && object->physics->active <= 0 && kind == 46)
            ObjectDetonateBomb((uint8_t *)object);
        break;
    case 20:
        if (kind == 46) {
            if (!(object->state & 0x80)) {
                SwitchRecord *entries = sfSwitchRecords;
                int32_t link = ((SwitchRecord *)
                    ((uintptr_t)(object->id * (int32_t)sizeof(*entries)) + (uintptr_t)entries))->link;
                if (link != -1) {
                    SwitchObject *linked = ((SwitchRecord *)
                        ((uintptr_t)(link * (int32_t)sizeof(*entries)) + (uintptr_t)entries))->object;
                    linked->event &= ~1;
                    NPCEnableGenerator(link);
                }
            }
            break;
        }
        /* Fall through. */
    case 36:
    case 39: {
        uint8_t byPlayer = msg->sender == gPlayerOffset;
        uint8_t canUse = byPlayer ? !(object->flags & 0x20) : !(object->state & 0x80);
        SfTransformVector4 position;

        if (!canUse)
            break;
        if (byPlayer) {
            object->flags |= 0x20;
            UseBeaconUpdate((uint8_t *)object);
            UseObject(object->id);
            if (kind != 46)
                InterfaceDeleteBomb();
        } else {
            uint8_t state = object->state | 0x80;
            uint8_t event = object->event | 8;
            object->state = state;
            object->event = event;
            UseBeaconUpdate((uint8_t *)object);
            sub_800669B4(msg->sender);
            InterfaceDeleteBomb();
            if (object->anim->flags & 8)
                EGSAnimShowDetailDef((SfAnimDetail *)object->anim);
        }
        position.x = object->anim->pose->x;
        position.y = object->anim->pose->y;
        position.z = object->anim->pose->z;
        position.y = -position.y;
        SysPlaySong(1, 20, 0, (int32_t)(uintptr_t)&position);
        if (object->physics->active > 0 && sfSwitchNotify)
            sfSwitchNotify(object->id, (int16_t)msg->sender);
        break;
    }
    case 41:
        *msg->event = (object->event >> 1) & 1;
        *msg->state = object->flags | (object->state << 8);
        break;
    case 42:
        object->flags = ((const uint8_t *)msg->state)[0];
        object->state = ((const uint8_t *)msg->state)[1];
        if (object->state & 0x80) {
            object->event |= 2;
            if ((object->state & 0x80) && (object->anim->flags & 8))
                EGSAnimShowDetailDef((SfAnimDetail *)object->anim);
        }
        break;
    case 2:
        SfOvlEntry_80150E9C(object, kind);
        break;
    }
}
#endif


/* SF1 unit: claude_main_r2 part 1 of 8 */
/* Claude match-main round 2 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with claude_main_r1.c. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002C3E8: LIGHTObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of light objects: flickering lamps 107/111 (message 10 countdown toggles ObjectSetLightState and the detail mesh), falling lamp 109 (damages nearby actives while falling, smokes every fourth tick, and on landing glass, fire, radius damage, camera shake and sounds), collision boxes on activate/deactivate (6/5), shooting and save/restore (20, 21, 26, 41, 42) and death (13). Retail differs from the prototype: landing also smokes and passes the landed flag to ParticleExplosion, activation of 107/111 calls ObjectLightApplyState, and the falling lamp plays/stops songs and calls ObjectSmallFireSndStart/ObjectSmallFireSndStop. The landing test is a GNU C nested inline helper in the matching build (retail inlined it); the explosion direction initializer is the existing .rdata object D_80010F24 (gcc emits it in .rdata, apart from the jump table). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LIGHTObjDispatch(uint8_t *message)
{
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
        SfTransformVector4 pos;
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
    extern const SfTransformVector4 sfLtZeroDir __asm__("D_80010F24");
#define SF_LT_INFOS sfLtInfos
#define SF_LT_MODELS sfLtModels
#define SF_LT_ACTIVATION sfLtActivation
#define SF_LT_ZERO_DIR sfLtZeroDir
#else
    extern uint8_t *objActivationList;
    static const SfTransformVector4 sfLtZeroDir = {0, 0, 0, 0};
#define SF_LT_INFOS ((SfLtInfo *)(void *)gameObjectsInfo)
#define SF_LT_MODELS ((SfLtModel *)(void *)gameObjectsModelInfo)
#define SF_LT_ACTIVATION ((SfLtList *)(void *)objActivationList)
#define SF_LT_ZERO_DIR sfLtZeroDir
#endif
    extern uint32_t gExeTick;
    extern uint32_t SfWord_8010C5F8;
    extern int32_t gExploShakeVector[];
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    extern void ParticleGlassPoint(int32_t id, int32_t gobjId, SfTransformVector4 *point);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t radius, uint32_t color, int32_t a4, int32_t a5, int32_t a6);
    extern int32_t DamageRadius(int32_t id, SfTransformVector4 *pos, int32_t damage, int32_t inner, int32_t outer, int32_t kind, int32_t self);
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);
    extern void ObjectSmallFireSndStart(uint8_t *obj);
    extern void ObjectSmallFireSndStop(uint8_t *obj);
    extern void ObjectLightApplyState(uint8_t *obj);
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
    SfTransformVector4 pos;
    SfTransformVector4 other;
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
                SfTransformVector4 at;
                SfTransformVector4 dir = SF_LT_ZERO_DIR;

                at.x = obj->anim->frame->x;
                at.y = obj->anim->frame->y;
                at.z = obj->anim->frame->z;
                at.y = -at.y;
                ParticleExplosion(-1, &at.x, &dir.x, 2048, landed);
            }
            if (landed) {
                SfTransformVector4 hit;

                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                obj->flags &= ~8;
                MovementRemoveGobj((uint8_t *)obj);
                hit.x = obj->anim->frame->x;
                hit.y = obj->anim->frame->y;
                hit.z = obj->anim->frame->z;
                hit.y = -hit.y;
                ParticleGlassPoint(-1, obj->id, &hit);
                ParticleFire(-1, &hit.x, 4096, (uint32_t)-1, 0, 10, 30);
                DamageRadius(-1, &hit, (SfWord_8010C5F8 >> 6) & 0x3FF, 320, 320, 17, 1);
                GameCameraShakeStart(0, 5, 1, gExploShakeVector, 0, &hit.x);
                obj->flags23 |= 2;
                SysPlaySong(0, 1, (uint8_t *)obj, 0);
                SysPlaySong(0, 4, (uint8_t *)obj, 0);
                ObjectSmallFireSndStop((uint8_t *)obj);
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
            ObjectLightApplyState((uint8_t *)obj);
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
                        SfTransformVector4 at;

                        obj->flags |= 8;
                        MovementAddGobj((uint8_t *)obj);
                        PathGetPoint(obj, PathGetNumPoints((int16_t *)(void *)obj) - 1, &at.x);
                        obj->move->floorY = at.y;
                        obj->level = EGSDisplayGetAnimSector((uint32_t)(uintptr_t)obj->anim);
                        SysPlaySong(0, 0, (uint8_t *)obj, 0);
                        SysPlaySong(0, 4, (uint8_t *)obj, 0);
                        ObjectSmallFireSndStart((uint8_t *)obj);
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


/* SF1 unit: text_display_state part 1 of 3 */
#include "sf/recovered.h"

uint32_t SetNextTickAllowMsgLongText(uint32_t tick_word)
{
    uint32_t old=gNextTickAllowMsgLongText;
    if(old<tick_word)gNextTickAllowMsgLongText=tick_word;
    return old<tick_word;
}


/* SF1 unit: counterpart_matches part 73 of 127 */
/* 0x8008BD14: PickupInitData (prototype and demo MAP name). Clears the two use-message slots, the four pickup slots and the 27-entry key table, zeroes the pickup counters, resyncs the long-text tick with gExeTick and clears the locked-string, use-string, key, switch, bomb, level-object and computer callbacks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PickupInitData(void)
{
    struct SfPickupSlot6 {
        uint16_t id;
        int16_t a;
        int16_t b;
    };
    struct SfPickupSlot8 {
        int16_t id;
        uint8_t a;
        uint8_t b;
        int16_t c;
        int16_t d;
    };
    extern uint16_t SfHalf_80121764[];
    extern uint8_t SfByte_8012179C[];
    extern int32_t SfWord_8011683C;
    extern int32_t SfWord_80116840;
    extern uint32_t SfWord_80116B2C;
    extern uint32_t SfWord_80116B20;
    extern uint16_t SfHalf_80116834;
    extern uint8_t SfByte_80116838;
    extern uint8_t SfByte_80116844;
    extern uint8_t SfByte_80116848;
    extern uint8_t SfByte_80116960;
#ifdef SF_PS1_MATCHING
    extern struct SfPickupSlot6 sfPickupSlots6[] __asm__("SfHalf_80121758");
    extern struct SfPickupSlot8 sfPickupSlots8[] __asm__("SfHalf_80121738");
    extern uint32_t sfPickupExeTick __asm__("gExeTick");
    extern uint32_t sfPickupLongTextTick __asm__("gNextTickAllowMsgLongText");
#else
    extern uint32_t gExeTick;
#define sfPickupSlots6 ((struct SfPickupSlot6 *)sf_draft_guest_ptr(0x80121758u))
#define sfPickupSlots8 ((struct SfPickupSlot8 *)sf_draft_guest_ptr(0x80121738u))
#define sfPickupExeTick gExeTick
#define sfPickupLongTextTick gNextTickAllowMsgLongText
#endif
    int32_t i;

    for (i = 0; i < 2; i++) {
        sfPickupSlots6[i].id = 0xFFFF;
        sfPickupSlots6[i].b = -1;
        sfPickupSlots6[i].a = -1;
    }
    for (i = 0; i < 4; i++) {
        sfPickupSlots8[i].id = -1;
        sfPickupSlots8[i].a = 0;
        sfPickupSlots8[i].b = 0;
        sfPickupSlots8[i].c = 0;
        sfPickupSlots8[i].d = 0;
    }
    SfWord_8011683C = 0;
    SfWord_80116840 = 0;
    SfWord_80116B2C = 0;
    SfWord_80116B20 = 0;
    sfPickupLongTextTick = sfPickupExeTick;
    for (i = 0; i < 27; i++) {
        SfHalf_80121764[i] = 0xFFFF;
        SfByte_8012179C[i] = 0;
    }
    SfHalf_80116834 = 0xFFFF;
    SfByte_80116838 = 0;
    SfByte_80116844 = 0;
    SfByte_80116848 = 0;
    SfByte_80116960 = 0;
    SetLockedStringCallback(0);
    SetUseStringCallback(0);
    PickupSetKeyCallback(0);
    UseSetSwitchCallback(0);
    UseSetBombCallback(0);
    UseSetLevSpecObjCallback(0);
    UseSetComputerCallback(0);
}


/* SF1 unit: egs_misc_b part 14 of 28 */
SfMainBCallback SetLockedStringCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfLockedStringCallback;
    SfLockedStringCallback = callback;
    return old;
}

SfMainBCallback SetUseStringCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfUseStringCallback;
    SfUseStringCallback = callback;
    return old;
}

SfMainBCallback PickupSetKeyCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfKeyCallback;
    SfKeyCallback = callback;
    return old;
}

SfMainBCallback UseSetBombCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfBombCallback;
    SfBombCallback = callback;
    return old;
}

SfMainBCallback UseSetLevSpecObjCallback(SfMainBCallback callback)
{
    SfMainBCallback old = gObjectInteractionCallback;
    gObjectInteractionCallback = callback;
    return old;
}

SfMainBCallback UseSetComputerCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfComputerCallback;
    SfComputerCallback = callback;
    return old;
}

SfMainBCallback UseSetSwitchCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfSwitchCallback;
    SfSwitchCallback = callback;
    return old;
}


/* SF1 unit: claude_main_r1 part 24 of 29 */
/* 0x8008BEA0: PickupIsUseMsgActive (retail inventory name). Returns 1 when an id other than -1 is held in one of the SfWord_8011683C six-byte slots at 0x80121758. Match-main round 2, reconstructed from the US retail executable. */
int32_t PickupIsUseMsgActive(int16_t id)
{
    typedef struct SfPickSlot {
        int16_t kind;
        int16_t id;
        int16_t count;
    } SfPickSlot;
    extern int32_t SfWord_8011683C;
    extern SfPickSlot SfHalf_80121758[];
    int32_t i;

    if (id == -1)
        return 0;
    for (i = 0; i < SfWord_8011683C; i++) {
        if (id == SfHalf_80121758[i].id)
            return 1;
    }
    return 0;
}


/* SF1 unit: demo_map_matches part 84 of 270 */
/* 0x8008BF10: PickupDeleteUseMsgSlot (authored name; counterpart unnamed in both MAPs). Removes use-message slot idx from the 6-byte message table SfHalf_80121758 by shifting the later entries down and decrementing the count SfWord_8011683C; counterpart of UnfilteredSyphon's static func_8008A550 (pickup.c). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PickupDeleteUseMsgSlot(int32_t idx)
{
    typedef struct SfUseMsg {
        uint16_t textId;
        int16_t objId;
        int16_t msgId;
    } SfUseMsg;
    extern int32_t SfWord_8011683C;
    extern SfUseMsg SfHalf_80121758[];
    int32_t i;
    int32_t j;

    for (SfWord_8011683C--, j = idx, i = idx + 1; j < SfWord_8011683C; j++, i++) {
        SfHalf_80121758[j].textId = SfHalf_80121758[i].textId;
        SfHalf_80121758[j].msgId = SfHalf_80121758[i].msgId;
        SfHalf_80121758[j].objId = SfHalf_80121758[i].objId;
    }
    SfHalf_80121758[SfWord_8011683C].textId = 0xFFFF;
    SfHalf_80121758[SfWord_8011683C].msgId = -1;
    SfHalf_80121758[SfWord_8011683C].objId = -1;
}
#endif


/* SF1 unit: demo_map_matches part 239 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x8008BFEC: compacts the pending pickup table after removing a slot. */
void PickupDeletePendingSlot(int32_t index)
{
    typedef struct {
        int16_t object_id;
        uint8_t armor;
        uint8_t weapon;
        int16_t amount;
        int16_t show_message;
    } SfPickupSlot;
    extern SfPickupSlot SfHalf_80121738[];
    extern int32_t SfWord_80116840;
    int32_t last;

    if (index < --SfWord_80116840) {
        int32_t next = index + 1;
        do {
            SfHalf_80121738[index].object_id = SfHalf_80121738[next].object_id;
            SfHalf_80121738[index].armor = SfHalf_80121738[next].armor;
            SfHalf_80121738[index].weapon = SfHalf_80121738[next].weapon;
            SfHalf_80121738[index].amount = SfHalf_80121738[next].amount;
            SfHalf_80121738[index].show_message = SfHalf_80121738[next].show_message;
            ++index;
            ++next;
        } while (index < SfWord_80116840);
    }
    last = SfWord_80116840;
    SfHalf_80121738[last].armor = 0;
    SfHalf_80121738[last].object_id = -1;
    SfHalf_80121738[SfWord_80116840].weapon = 0;
    SfHalf_80121738[SfWord_80116840].amount = 0;
    SfHalf_80121738[SfWord_80116840].show_message = 0;
}
#endif


/* SF1 unit: demo_map_matches part 211 of 270 */
/* Retail 0x8008C10C, 588 bytes. Builds or refreshes one use-message record:
 * selects the use or locked-object callback, suppresses flashlight-dependent
 * prompts with the existing empty text, and stores TextAddMarker's handle or
 * the empty-text sentinel. The prototype embeds this logic in PickupAddUseMsg
 * in pickup.c. Retail has a separate helper with an explicit record index.
 * Callback argument views follow the prototype and the observed retail
 * object, message and runtime-pointer argument registers. Record fields and
 * the helper name remain authored. Complete allocation extents are unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PickupSetUseMsgText(int32_t object_id, int32_t message_id, int32_t index)
{
    typedef union SfUseFlags { uint32_t word; struct { uint8_t flags0, flags1; int16_t id; } bytes; } SfUseFlags;
    typedef struct SfUseObject { SfUseFlags flags; uint8_t pad04[30]; uint8_t state; } SfUseObject;
    typedef struct SfUseInfo { int32_t model; uint8_t pad04[48]; SfUseObject *runtime; uint8_t pad38[20]; } SfUseInfo;
    typedef struct SfUseModel { int16_t type; uint8_t pad02[18]; } SfUseModel;
    typedef struct SfUseRecord { uint16_t text_id; int16_t object_id, message_id; } SfUseRecord;
    typedef char *(*SfUseString)(int16_t object_id, int16_t message_id, SfUseObject *object);
    extern SfUseInfo *sfUseInfo __asm__("gameObjectsInfo");
    extern SfUseModel *sfUseModels __asm__("gameObjectsModelInfo");
    extern SfUseRecord sfUseRecords[] __asm__("SfHalf_80121758");
    extern SfUseString sfUseString __asm__("SfUseStringCallback");
    extern SfUseString sfLockedString __asm__("SfLockedStringCallback");
    extern int32_t gPlayerFlashlight;
    extern char SfPickupEmptyUseText[];
    extern char *UseMsgGetItemText(int16_t message_id);
    extern uint32_t strlen(const char *text);
    extern uint16_t TextAddMarker(uint16_t object_id, char *text, int32_t ticks, void *sprites);
    char *text = 0;
    SfUseObject *object;
    int32_t type;
    uint8_t state;

    object = sfUseInfo[object_id].runtime;
    type = object_id == 666 ? 666 : sfUseModels[sfUseInfo[object_id].model].type;
    state = object->state;
    if (state != 11) {
        if ((state != 13 || (object->flags.word & 10) != 10) &&
            (gPlayerFlashlight ||
             (type != 120 && type != 87 && type != 121 && type != 122 && type != 123 && type != 124))) {
            if (state != 9 || !(object->flags.bytes.flags0 & 16)) {
                if (sfUseString)
                    text = sfUseString((int16_t)object_id, (int16_t)message_id, object);
            } else if (sfLockedString) {
                text = sfLockedString((int16_t)object_id,
                         object_id == 666 ? 666 : sfUseModels[sfUseInfo[object_id].model].type, object);
            }
        } else {
            text = SfPickupEmptyUseText;
        }
    } else if (!gPlayerFlashlight && type == 79) {
        text = SfPickupEmptyUseText;
    }
    if (!text)
        text = UseMsgGetItemText((int16_t)message_id);
    sfUseRecords[index].text_id = strlen(text) ? TextAddMarker((uint16_t)object_id, text, -1, 0) : 65535;
}
#endif


/* SF1 unit: demo_map_matches part 237 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x8008C358; prototype SIPHON.MAP identifies the paired call target. */
void PickupAddUseMsg(int16_t object_id, int32_t message_id)
{
    typedef struct {
        int16_t object_id, message_id, next_text_id;
    } SfUseSlotView;
    extern int32_t SfScriptCamBusy;
    extern int16_t SfData_80116830[];
    extern int32_t SfWord_8011683C;
    extern SfUseSlotView SfHalf_8012175A[];
    extern void PickupSetUseMsgText(int32_t object_id, int32_t message_id, int32_t index);

    if (SfScriptCamBusy) {
        int32_t queued;

        for (queued = 0; queued < 2; ++queued)
            if (SfData_80116830[queued] == -1)
                break;
        if (queued < 2)
            SfData_80116830[queued] = object_id;
    } else {
        int32_t i;

        for (i = 0; i < SfWord_8011683C; ++i)
            if (object_id == SfHalf_8012175A[i].object_id)
                return;
        if (SfWord_8011683C < 2) {
            int32_t slot = SfWord_8011683C;
            SfHalf_8012175A[slot].message_id = message_id;
            SfHalf_8012175A[slot].object_id = object_id;
            PickupSetUseMsgText(object_id, (int16_t)message_id, slot);
            SfWord_8011683C++;
        }
    }
}
#endif


/* SF1 unit: counterpart_matches part 12 of 127 */
/* 0x8008C464: drops the use-message for a removed pickup and frees its key slot. */
void PickupRemoveUseMsg(int16_t id)
{
    typedef struct SfUseRecord {
        uint16_t message;
        int16_t ref_id;
        int16_t kind;
    } SfUseRecord;
    typedef struct SfUseSlot {
        int16_t ref_id;
        int16_t unknown_02[3];
    } SfUseSlot;
    extern int32_t SfWord_8011683C;
    extern int32_t SfWord_80116840;
    extern SfUseRecord SfHalf_80121758[];
    extern SfUseSlot SfHalf_80121738[];
    extern uint32_t gameObjectsInfoWords[];
    extern uint32_t gameObjectsModelInfoWords[];
    extern void TextRemoveString(int32_t message);
    extern void PickupDeleteUseMsgSlot(int32_t index);
#ifdef SF_PS1_MATCHING
    extern void PickupDeletePendingSlot(int32_t index);
#else
    extern void PickupDeletePendingSlot(int32_t index, int16_t id);
#endif
    int32_t i;
    int16_t kind;

    for (i = 0; i < SfWord_8011683C; i++) {
        if (id == SfHalf_80121758[i].ref_id) {
            if (SfHalf_80121758[i].message != 0xFFFF) {
                TextRemoveString(SfHalf_80121758[i].message);
            }
            PickupDeleteUseMsgSlot(i);
            break;
        }
    }
    if (id != 666) {
        kind = *(uint16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + *(int32_t *)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76) * 20);
    } else {
        kind = 666;
    }
    if (kind == 79 || kind == 80 || kind == 44) {
        for (i = 0; i < SfWord_80116840; i++) {
            if (id == SfHalf_80121738[i].ref_id) {
#ifdef SF_PS1_MATCHING
                PickupDeletePendingSlot(i);
#else
                PickupDeletePendingSlot(i, id);
#endif
                break;
            }
        }
    }
}


/* SF1 unit: claude_main_r3 part 32 of 35 */
/* 0x8008C5E0: PickupSuspendUseMessages (authored name). Requests removal with message 19 for each of the SfWord_8011683C entries of the 6-byte table, remembering their ids in SfData_80116830, and fills the rest of the two slots with -1. Match-main round 3, reconstructed from the US retail executable. */
void PickupSuspendUseMessages(void)
{
    typedef struct SfRqEntry {
        int16_t id;
        uint8_t pad02[4];
    } SfRqEntry;
    extern int32_t SfWord_8011683C;
    extern SfRqEntry SfHalf_8012175A[];
    extern int16_t SfData_80116830[];
    int32_t i;

    for (i = 0; i < SfWord_8011683C; i++) {
        SfData_80116830[i] = SfHalf_8012175A[i].id;
        SysPostMessage(19, 5, SfHalf_8012175A[i].id, SfHalf_8012175A[i].id, 0, 0, 0, 0);
    }
    for (; i < 2; i++)
        SfData_80116830[i] = -1;
}


/* SF1 unit: demo_map_matches part 191 of 270 */
/* 0x8008C6A4: PickupResumeUseMessages (authored name; unnamed static between PickupRemoveUseMsg and UseMsgUpdate4FlashlightChange). Posts message 18/5 for each pending pickup id in the two-entry table at 0x80116830, stopping at the first -1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void PickupResumeUseMessages(void)
{
    extern int16_t sfPkPostIds[2] __asm__("SfData_80116830");
    int32_t i;

    for (i = 0; i < 2; i++) {
        if (sfPkPostIds[i] == -1) {
            break;
        }
        SysPostMessage(18, 5, sfPkPostIds[i], sfPkPostIds[i], 0, 0, 0, 0);
    }
}
#endif

/* 0x8008C720: UseMsgUpdate4FlashlightChange (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Refreshes the use messages after a flashlight change: for each use-message record (textId, objId, msgId) whose object model type is a flashlight-dependent pickup (79, 87, 120-124; object 666 is treated as type 666), removes its text string when present and re-issues the message through PickupSetUseMsgText. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void UseMsgUpdate4FlashlightChange(void)
{
    typedef struct SfUmUse { uint16_t textId; int16_t objId; int16_t msgId; } SfUmUse;
    typedef struct SfUmInfo { int32_t model; uint8_t pad04[72]; } SfUmInfo;
    typedef struct SfUmModel { int16_t type; uint8_t pad02[18]; } SfUmModel;
    extern SfUmUse sfUmUses[] __asm__("SfHalf_80121758");
    extern int32_t sfUmCount __asm__("SfWord_8011683C");
    extern SfUmInfo *sfUmInfos __asm__("gameObjectsInfo");
    extern SfUmModel *sfUmModels __asm__("gameObjectsModelInfo");
    extern void sfUmRemove(uint16_t id) __asm__("TextRemoveString");
    extern void PickupSetUseMsgText(int32_t objId, int32_t msgId, int32_t index);
    int32_t i;
    int32_t type;

    for (i = 0; i < sfUmCount; i++) {
        if (sfUmUses[i].objId != 666) {
            type = sfUmModels[sfUmInfos[sfUmUses[i].objId].model].type;
        } else {
            type = 666;
        }
        if (type == 79 || type == 120 || type == 87 || type == 121 || type == 122 || type == 123 || type == 124) {
            if (sfUmUses[i].textId != 0xFFFF) {
                sfUmRemove(sfUmUses[i].textId);
            }
            PickupSetUseMsgText(sfUmUses[i].objId, sfUmUses[i].msgId, i);
        }
    }
}
#endif


/* SF1 unit: pickup part 2 of 2 */
/* PickupGetData: object record byte +36, else 19/20 from flag bits 0x3000; bit 7 marks the player or flag 0x4000. */
uint8_t PickupGetData(int16_t *pickup)
{
    uint32_t value;
    uint32_t flags;

    value = *((uint8_t *)&gameObjectsInfo[pickup[1]] + 36);
    if (value == 0) {
        flags = *(uint32_t *)((uint8_t *)&gameObjectsInfo[pickup[1]] + 36) & 0x3000;
        if (flags != 0x1000)
            value = flags == 0x2000 ? 20 : 0;
        else
            value = 19;
    }
    if (pickup[1] == gPlayerOffset
            || (*(uint32_t *)((uint8_t *)&gameObjectsInfo[pickup[1]] + 36) & 0x4000))
        value |= 0x80;
    return (uint8_t)value;
}

uint32_t PickupSetDataIDs(uint32_t packed_id, uint16_t *category_id, uint16_t *item_id)
{
    uint8_t item_bits = (uint8_t)packed_id;
    if ((packed_id & 0x80u) != 0)
        *category_id = 1;
    else
        *category_id = 0;
    *item_id = (uint16_t)(item_bits & 0x3fu);
    return item_bits & 0x3fu;
}

/* SF1 unit: counterpart_matches part 72 of 127 */
/* 0x8008C928: PickupObjectAddUseMsgs (prototype and demo MAP name). Adds the item and category use messages for a pickup and registers its ammunition count from gWeaponInfo. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PickupObjectAddUseMsgs(uint8_t *obj, uint32_t id)
{
    struct SfPkWeaponInfo {
        uint8_t pad0[9];
        uint8_t perClip;
        uint8_t single;
        uint8_t pad1;
        uint32_t flags;
        uint8_t pad2[8];
        int16_t useMsg;
        uint8_t pad3[6];
    };
#ifdef SF_PS1_MATCHING
    extern struct SfPkWeaponInfo sfPkWeapon[] __asm__("gWeaponInfo");
#else
    extern uint8_t gWeaponInfo[];
#define sfPkWeapon ((struct SfPkWeaponInfo *)gWeaponInfo)
#endif
    extern int16_t SfHalf_80116384[];
    extern void PickupObjectSet(int32_t slot, int32_t category, int32_t item, uint32_t amount, int32_t flags);
    int16_t ids[2];
    int32_t count;

    PickupSetDataIDs(id & 0xff, (uint16_t *)&ids[0], (uint16_t *)&ids[1]);
    count = 0;
    if (ids[1] != 0) {
        PickupAddUseMsg(*(int16_t *)(obj + 2), sfPkWeapon[ids[1]].useMsg);
        if (ids[1] != 19 && ids[1] != 20 && ids[1] != 16) {
            count = sfPkWeapon[ids[1]].perClip * ((sfPkWeapon[ids[1]].flags & 7) + 1);
        } else {
            count = sfPkWeapon[ids[1]].single;
        }
    }
    if (ids[0] != 0) {
        PickupAddUseMsg(*(int16_t *)(obj + 2), SfHalf_80116384[ids[0]]);
    }
    PickupObjectSet(*(int16_t *)(obj + 2), ids[0], ids[1], count, 1);
}

/* 0x80091C14: ObjectDetonateBomb (prototype and demo MAP name). Spawns the explosion at the bomb position, removes the bomb from the interface and use messages, zeroes its timer and shows its detail model. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ObjectDetonateBomb(uint8_t *gobj)
{
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t radius, uint32_t color,
                             int32_t a4, int32_t a5, int32_t a6);
    extern void InterfaceDeleteBomb(void);
    int32_t position[3];

    position[0] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 20);
    position[1] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 24);
    position[2] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 28);
    position[1] = -position[1];
    ParticleFire(-1, position, 5120, 0x203C5A14, 100, 0, 100);
    InterfaceDeleteBomb();
    PickupRemoveUseMsg(*(int16_t *)(gobj + 2));
    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0)
        *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = 0;
    if (*(*(uint8_t **)(gobj + 8) + 10) & 8)
        EGSAnimShowDetailDef(*(SfAnimDetail **)(gobj + 8));
}


/* SF1 unit: claude_main_r5 part 10 of 17 */
/* 0x8008CC68: PickupObjectSet (prototype MAP name PickupObjectSet, shape 1.000; UnfilteredSyphon pickup.c). Queues a pickup (object, armour, weapon, amount, message flag) in the four-entry table at SfHalf_80121738 while the player is alive. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void PickupObjectSet(int16_t objId, uint8_t armor, uint8_t weapon, int16_t amount, uint8_t showMsg)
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


/* SF1 unit: demo_map_matches part 99 of 270 */
/* 0x8008CB5C: PickUpInventory (prototype and demo SIPHON.MAP name PickUpInventory (0x118 after UseObject in every build); already bound under this name for its callers). Takes an inventory pickup once: marks the object's taken bit (0x20), runs UseObject and, for a model with detail whose animation has detail flag 8 in state 11, removes its damage display and shows its detail definition. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PickUpInventory(int16_t id)
{
    typedef struct SfPuObject {
        uint8_t flags_00;
        uint8_t pad01;
        int16_t id_02;
        uint8_t pad04[4];
        SfAnimDetail *anim_08;
        uint8_t pad0c[22];
        uint8_t state_22;
    } SfPuObject;
    typedef struct SfPuRecord {
        int32_t definition_00;
        uint8_t pad04[48];
        SfPuObject *object_34;
        uint8_t pad38[20];
    } SfPuRecord;
    typedef struct SfPuModel {
        int32_t pad00;
        uint8_t *detail_04;
        uint8_t pad08[12];
    } SfPuModel;
    extern SfPuRecord *gameObjectsInfoWords;
    extern SfPuModel *gameObjectsModelInfoWords;
    extern void UseObject(int16_t id);
    extern void EGSDisplayRemoveDamage(void *object);
    SfPuObject *object = gameObjectsInfoWords[id].object_34;

    if (!(object->flags_00 & 0x20)) {
        object->flags_00 |= 0x20;
        UseObject(id);
        if (*gameObjectsModelInfoWords[gameObjectsInfoWords[object->id_02].definition_00].detail_04 != 0
            && (((uint8_t *)object->anim_08)[10] & 8) && object->state_22 == 11) {
            EGSDisplayRemoveDamage(object);
            EGSAnimShowDetailDef(object->anim_08);
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 207 of 270 */
/* Retail 0x8008CD00, 228 bytes. Prototype MAP counterpart iPickupObjectTakenMsg at 0x8008B12C. Keep the address name used by existing callers. Reuses an active pickup message when its byte checksum agrees, extends its duration, and replaces it otherwise. The original returns before the separate prologue at 0x8008CDE4. Array names are authored address views. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PickupShowStatusMsg(char *message, int32_t index)
{
    extern uint16_t SfHalf_80121764[];
    extern uint8_t SfByte_8012179C[];
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void TextExtendStringExpiry(uint16_t handle, int32_t duration);
    extern void TextRemoveString(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t strlen(const char *text);
    uint8_t show;

    if (TextIsStringShowing(SfHalf_80121764[index])) {
        if (SfByte_8012179C[index] == (uint8_t)TextComputeChecksum((const uint8_t *)message)) {
            TextExtendStringExpiry(SfHalf_80121764[index], strlen(message) * 2 + 24);
            show = 0;
        } else {
            TextRemoveString(SfHalf_80121764[index]);
            show = 1;
        }
    } else {
        show = 1;
    }
    if (show) {
        SfHalf_80121764[index] = TextStatusMessage(message, 0);
        SfByte_8012179C[index] = TextComputeChecksum((const uint8_t *)message);
    }
}
#endif

/* Retail 0x8008CDE4. Prototype SIPHON.MAP names PickupObjectIsNotMaxed at 0x8008B210. Tests player health, ammunition capacity and armor capacity, showing the existing maximum-capacity messages. The local record types describe reviewed offsets, with authored field names. Existing callers retain the sub_8008CDE4 address alias and byte return view. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t PickupObjectIsNotMaxed(int32_t object_id)
{
    typedef struct SfPickupHealth { uint8_t pad00[6]; int16_t armor; int16_t health; } SfPickupHealth;
    typedef struct SfPickupObject { uint8_t flags0, flags1; uint8_t pad02[22]; SfPickupHealth *health; } SfPickupObject;
    typedef struct SfPickupInfo { uint8_t pad00[52]; SfPickupObject *runtime; uint8_t pad38[20]; } SfPickupInfo;
    typedef struct SfPickupWeapon { uint8_t pad00[24]; int16_t description; uint8_t pad1a[6]; } SfPickupWeapon;
    extern SfPickupInfo *sfPickupInfo __asm__("gameObjectsInfo");
    extern SfPickupObject *sfPickupPlayer __asm__("gObjPlayer");
    extern SfPickupWeapon sfPickupWeapons[] __asm__("gWeaponInfo");
    extern uint8_t WeaponIsFull(int32_t ammo_type);
    extern void StringMaxedAmmoMsg(char *out, int32_t description, int32_t plural, int32_t bullets);
    extern void StringUndamagedFlakJacket(char *out);
    extern void PickupShowStatusMsg(char *text, int32_t index);
    char armor_message[64];
    char ammo_message[64];
    int16_t armor;
    int16_t weapon;
    int32_t ammo_type;
    int32_t not_maxed = 1;
    SfPickupObject *object = sfPickupInfo[object_id].runtime;

    if (sfPickupPlayer->health->health <= 0)
        return 0;
    PickupSetDataIDs(object->flags1, (uint16_t *)&armor, (uint16_t *)&weapon);
    ammo_type = 1;
    if (weapon != 2)
        ammo_type = weapon;
    if (ammo_type != 0 && WeaponIsFull(ammo_type)) {
        StringMaxedAmmoMsg(ammo_message, sfPickupWeapons[weapon].description,
                          ammo_type != 19 && ammo_type != 20,
                          ammo_type != 6 && ammo_type != 7);
        not_maxed = 0;
        PickupShowStatusMsg(ammo_message, weapon);
    }
    if (armor == 1 && sfPickupPlayer->health->armor >= 600) {
        StringUndamagedFlakJacket(armor_message);
        PickupShowStatusMsg(armor_message, 26);
        not_maxed = 0;
    }
    return not_maxed;
}
#endif


/* SF1 unit: claude_main_r1 part 15 of 29 */
/* 0x8008CF34: sub_8008CF34 (retail inventory name). Plays sound 20 on channel 1 at a copy of the player's position. Match-main round 2, reconstructed from the US retail executable. */
void sub_8008CF34(void)
{
    extern uint8_t *gObjPlayer;
    extern void SysPlaySong(int32_t song, int32_t channel, void *gobj, int32_t *pos);
    SfTransformVector4 pos = **(SfTransformVector4 **)(gObjPlayer + 12);

    SysPlaySong(1, 20, 0, &pos.x);
}


/* SF1 unit: counterpart_matches part 120 of 127 */
/* 0x8008CF8C: PickupObjectTake (prototype and demo MAP name). Takes every pending pickup slot (automatic ones, or manual ones whose object is usable): adds new weapons or ammunition and their taken/maxed messages, flak jacket armor (+250 capped at 600, or a full 600 when the source object persists) and keycards (posting message 27 to the key owner), records inventory pickups for manual takes and removes consumed slots, then refreshes the slot list. Retail calls PickupDeletePendingSlot with only the slot index. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t PickupObjectTake(uint8_t manual)
{
    struct SfPtSlot {
        int16_t ref_id;
        uint8_t armor;
        uint8_t weapon;
        int16_t amount;
        int16_t auto_msg;
    };
    struct SfPtWeaponInfo {
        uint8_t unknown_00[24];
        int16_t name;
        uint8_t unknown_1a[6];
    };
    struct SfPtRuntime {
        uint8_t flags0;
        uint8_t unknown_01;
        int16_t id;
        uint8_t unknown_04[30];
        uint8_t state;
    };
    struct SfPtObject {
        int32_t definition_00;
        uint8_t unknown_04[44];
        int16_t ref_id;
        int16_t unknown_32;
        struct SfPtRuntime *runtime;
        uint8_t unknown_38[20];
    };
    struct SfPtHealth {
        uint8_t unknown_00[6];
        int16_t armor;
        int16_t health;
    };
    extern int32_t SfWord_80116840;
    extern uint32_t gWeaponsAvailable[];
    extern uint32_t gameObjectsModelInfoWords[];
    extern const char SfPickupSourceFile[];
    extern uint8_t *gObjPlayer;
    extern void WeaponAdd(int32_t weapon, int32_t ammo);
    extern int32_t StringTakeAmmoMsg(char *output, int16_t count, int16_t item, uint8_t named, uint8_t plural);
    extern void StringMaxedAmmoMsg(char *buffer, int16_t item, uint8_t named, uint8_t plural);
    extern void SysPlayXA(int32_t track, int32_t a1, int32_t a2);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
    extern uint8_t WeaponIsFull(int32_t weapon);
    extern void StringTakeObjectMsg(char *buffer, int32_t count, int32_t item);
    extern void StringUndamagedFlakJacket(char *buffer);
    extern void PickupShowStatusMsg(char *buffer, int32_t item);
    extern void PickUpInventory(int32_t id);
    extern void sub_8008CF34(int32_t mode);
#ifdef SF_PS1_MATCHING
    extern struct SfPtSlot sfPtSlots[] __asm__("SfHalf_80121738");
    extern struct SfPtWeaponInfo sfPtWeapons[] __asm__("gWeaponInfo");
    extern struct SfPtObject *sfPtObjects[] __asm__("gameObjectsInfo");
#define SF_PT_OBJECTS sfPtObjects[0]
    extern int16_t sfPtAddAmmo(int32_t weapon, int32_t ammo) __asm__("WeaponAddAmmo");
    extern void sfPtRemove(int32_t index) __asm__("PickupDeletePendingSlot");
#else
    extern uint8_t gWeaponInfo[];
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern void WeaponAddAmmo(int32_t weapon, int32_t ammo);
    extern void PickupDeletePendingSlot(int32_t index, int16_t id);
#define sfPtSlots ((struct SfPtSlot *)sf_draft_guest_ptr(0x80121738u))
#define sfPtWeapons ((struct SfPtWeaponInfo *)(void *)gWeaponInfo)
#define SF_PT_OBJECTS ((struct SfPtObject *)(void *)gameObjectsInfo)
#define sfPtAddAmmo(weapon, ammo) (WeaponAddAmmo((weapon), (ammo)), (int16_t)0)
#define sfPtRemove(index) PickupDeletePendingSlot((index), 0)
#endif
    char flak_msg[64];
    char taken_msg[64];
    uint8_t took;
    uint8_t any = 0;
    uint8_t notify = 0;
    int32_t i;
    struct SfPtSlot *slot;
    int32_t type;
    uint8_t consumed;
    uint8_t armor_taken;
    int32_t weapon;
    int16_t added;
    uint8_t not_grenade;
    uint8_t not_pistol;
    int16_t key;
    int32_t wpn;

    if ((*(struct SfPtHealth **)(gObjPlayer + 24))->health <= 0) {
        return 0;
    }
    i = SfWord_80116840 - 1;
    if (i >= 0) {
        slot = &sfPtSlots[i];
        do {
            if (!manual ? !sfPtSlots[i].auto_msg
                        : (slot->ref_id == -1 || !(SF_PT_OBJECTS[slot->ref_id].runtime->flags0 & 0x20))) {
                armor_taken = 0;
                took = 0;
                type = slot->ref_id != -1
                    ? (slot->ref_id != 666
                           ? *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + SF_PT_OBJECTS[slot->ref_id].definition_00 * 20)
                           : 666)
                    : -1;
                consumed = 0;
                if (type == -1 || SF_PT_OBJECTS[slot->ref_id].runtime->state == 2 || type == 99) {
                    consumed = 1;
                }
                wpn = sfPtSlots[i].weapon;
                weapon = 1;
                if (wpn != 2) {
                    weapon = wpn;
                }
                if (weapon != 0) {
                    if (SF_BIT_ARRAY_TEST(gWeaponsAvailable, weapon)) {
                        not_grenade = weapon != 19 && weapon != 20;
                        not_pistol = weapon != 6 && weapon != 7;
                        if (!WeaponIsFull(weapon)) {
                            added = sfPtAddAmmo(weapon, sfPtSlots[i].amount);
                            took = 1;
                            StringTakeAmmoMsg(taken_msg, added, sfPtWeapons[wpn].name, not_grenade, not_pistol);
                        } else {
                            StringMaxedAmmoMsg(taken_msg, sfPtWeapons[wpn].name, not_grenade, not_pistol);
                        }
                    } else {
                        took = 1;
                        WeaponAdd(weapon, sfPtSlots[i].amount);
                        StringTakeObjectMsg(taken_msg, sfPtSlots[i].amount, sfPtWeapons[wpn].name);
                        if (weapon == 18) {
                            SysPlayXA(130, 0, 1);
                        }
                    }
                    PickupShowStatusMsg(taken_msg, wpn);
                }
                if (sfPtSlots[i].armor) switch (sfPtSlots[i].armor) {
                case 1:
                    if ((*(struct SfPtHealth **)(gObjPlayer + 24))->armor < 600) {
                        armor_taken = 1;
                        StringTakeObjectMsg(flak_msg, 1, 24);
                        if (consumed) {
                            struct SfPtHealth *health = *(struct SfPtHealth **)(gObjPlayer + 24);
                            int32_t armor = health->armor;

                            armor += 250;

                            if (armor > 600) {
                                armor = 600;
                            }
                            health->armor = armor;
                        } else {
                            (*(struct SfPtHealth **)(gObjPlayer + 24))->armor = 600;
                        }
                    } else {
                        StringUndamagedFlakJacket(flak_msg);
                    }
                    PickupShowStatusMsg(flak_msg, 26);
                    break;
                case 2:
                    if (sfPtSlots[i].ref_id == -1) {
                        EGSDebugAssert(1, 0, SfPickupSourceFile, 883);
                    }
                    key = SF_PT_OBJECTS[SF_PT_OBJECTS[sfPtSlots[i].ref_id].runtime->id].ref_id;
                    if (key == -1) {
                        EGSDebugAssert(1, 0, SfPickupSourceFile, 886);
                    }
                    armor_taken = 1;
                    StringTakeObjectMsg(flak_msg, 1, 25);
                    WeaponAdd(23, 0);
                    if (key != -1) {
                        SysPostMessage(27, 5, sfPtSlots[i].ref_id, key, 0, 0, 0, 0);
                    }
                    TextStatusMessage(flak_msg, 0);
                    break;
                }
                if (took || armor_taken) {
                    if (manual && slot->ref_id != -1) {
                        PickUpInventory(slot->ref_id);
                    }
                    any = 1;
                    if (consumed) {
                        notify = 1;
                    }
                }
                if (consumed) {
                    sfPtRemove(i);
                }
            }
            slot--;
        } while (--i >= 0);
    }
    if (notify) {
        sub_8008CF34(0);
    }
    return any;
#undef sfPtSlots
#undef sfPtWeapons
#undef SF_PT_OBJECTS
#undef sfPtAddAmmo
#undef sfPtRemove
}


/* SF1 unit: claude_main_r3 part 30 of 35 */
/* 0x8008D56C: PickupShowLockedMsg (retail inventory name). Shows the locked-object string from SfLockedStringCallback as a status message, or extends the one already showing when its checksum matches. Match-main round 3, reconstructed from the US retail executable. */
void PickupShowLockedMsg(int16_t a, int16_t b)
{
    extern uint16_t SfHalf_80116834;
    extern uint8_t SfByte_80116838;
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t TextExtendStringExpiry(uint16_t marker, int32_t ticks);
    char *text = SfLockedStringCallback != 0 ? ((char *(*)(int16_t, int16_t))SfLockedStringCallback)(a, b) : 0;
    uint8_t show;

    if (text != 0) {
        show = 1;
        if (TextIsStringShowing(SfHalf_80116834) && SfByte_80116838 == (uint8_t)TextComputeChecksum((const uint8_t *)text)) {
            TextExtendStringExpiry(SfHalf_80116834, 60);
            show = 0;
        }
        if (show) {
            SfHalf_80116834 = TextStatusMessage(text, 0);
            SfByte_80116838 = TextComputeChecksum((const uint8_t *)text);
        }
    }
}


/* SF1 unit: counterpart_matches part 9 of 127 */
/* 0x8008D634 */
int32_t UseKey(void)
{
    typedef struct SfKeyRecord {
        int16_t ref_id;
        int16_t kind;
        int16_t unknown_04;
    } SfKeyRecord;
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    extern void sub_80025204(int16_t player, int32_t message);
    extern int32_t SfWord_8011683C;
    extern int32_t gPlayerOffsetWords[];
    extern SfKeyRecord SfHalf_8012175A[];
    int32_t i;

    for (i = 0; i < SfWord_8011683C; i++) {
        if (SfHalf_8012175A[i].kind == 4) {
            if (*(int16_t *)(ObjectMatchToRefID(SfHalf_8012175A[i].ref_id, 99) + 2) != SfHalf_8012175A[i].ref_id) {
                sub_80025204((int16_t)gPlayerOffsetWords[0], 34);
                return 1;
            }
        }
    }
    return 0;
}


/* SF1 unit: claude_main_r4 part 7 of 19 */
/* 0x8008D6E8: KeyDroppedByNPC (prototype and demo MAP name KeyDroppedByNPC; UnfilteredSyphon pickup.c; kept under its existing binding name used by AUTOPICKUPObjDispatch). Drops the key referenced by a dying NPC: copies the NPC's third frame matrix into the key's level record, flattens it, normalises it, places it on the floor below the NPC, makes it the key's frame, clears the hidden detail bit and posts activation message 6. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void KeyDroppedByNPC(uint8_t *npcObj)
{
    typedef struct SfKdAnim {
        uint8_t unk00[12];
        SfGteMatrix *frame;
        uint8_t pad10[8];
        SfGteMatrix **frames;
    } SfKdAnim;
    typedef struct SfKdMove {
        uint8_t pad000[300];
        int32_t unk12C;
    } SfKdMove;
    typedef struct SfKdObj {
        union {
            uint32_t word;
            struct {
                uint8_t flags0;
                uint8_t pad01;
                int16_t id;
            } b;
        } u;
        uint8_t pad04[4];
        SfKdAnim *anim;
        SfKdMove *move;
    } SfKdObj;
    typedef struct SfKdInfo {
        int32_t type;
        SfGteMatrix matrix;
        uint8_t pad24[12];
        int32_t refId;
        uint8_t pad34[24];
    } SfKdInfo;
    typedef struct SfKdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
    } SfKdVec;
#ifdef SF_PS1_MATCHING
    extern SfKdInfo *sfKdInfos __asm__("gameObjectsInfo");
#define SF_KD_INFOS sfKdInfos
#else
#define SF_KD_INFOS ((SfKdInfo *)(void *)gameObjectsInfo)
#endif
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    SfKdObj *npc = (SfKdObj *)npcObj;
    SfKdVec pos;
    SfKdObj *key;
    SfKdInfo *info;
    int32_t ref = SF_KD_INFOS[npc->u.b.id].refId;

    if (ref != -1) {
        key = (SfKdObj *)ObjectMatchToRefID(ref, 99);
        if (key->u.b.id != npc->u.b.id && !(key->u.word & 0x22)) {
            key->u.b.flags0 |= 2;
            SF_KD_INFOS[key->u.b.id].matrix = *npc->anim->frames[2];
            info = &SF_KD_INFOS[key->u.b.id];
            info->matrix.m[0][0] = 0;
            info->matrix.m[2][0] = 0;
            info->matrix.m[1][1] = 0;
            info->matrix.m[1][2] = 0;
            MatrixNormal_0(&info->matrix, &info->matrix);
            info->matrix.t[1] = -(npc->move->unk12C + 40);
            key->anim->frame = &info->matrix;
            pos.vx = info->matrix.t[0];
            pos.vy = -info->matrix.t[1];
            pos.vz = info->matrix.t[2];
            EGSFrameSetPosition((SfFrame *)key->anim->frame, 0, (const SfVector3 *)&pos);
            key->anim->unk00[8] &= ~8;
            SysPostMessage(6, 5, key->u.b.id, key->u.b.id, 0, 0, 0, 0);
        }
    }
#undef SF_KD_INFOS
}
#endif


/* SF1 unit: counterpart_matches part 115 of 127 */
/* 0x8008D8F0: iKeyRestore (name from the SCUS-94362 demo SIPHON.MAP, sha256 a53e94af...853c, by order alignment: it sits 0xA0 before AUTOPICKUPObjDispatch and 0x208 after KeyDroppedByNPC/KeyDroppedByNPC in both builds). Tick-timer callback for a restored key: when the object referenced by the key's level record has flag 0x10 the key is cleared of the taken bit 0x20, otherwise it is marked taken and the keycard counter SfWord_80116B20 (demo MAP gLevelKeycardsTaken) is incremented. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iKeyRestore(uint8_t *obj)
{
    typedef struct SfKeyInfo {
        uint8_t pad00[48];
        int32_t ref;
        uint8_t *runtime;
        uint8_t pad38[20];
    } SfKeyInfo;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t SfWord_80116B20;
    uint8_t *key = obj;
    SfKeyInfo *infos = (SfKeyInfo *)gameObjectsInfo;

    if (*infos[infos[*(int16_t *)(key + 2)].ref].runtime & 0x10) {
        *key &= ~0x20;
        return;
    }
    *key |= 0x20;
    SfWord_80116B20++;
}

/* 0x8008D990: AUTOPICKUPObjDispatch (prototype and demo MAP name). Auto-pickup key dispatcher: message 10 collects the key when the player is within fuzzy distance 192 (PickupObjectSet/PickupObjectTake via PickupObjectSet/sub_8008CF8C, keycard count, optional key callback) or re-posts itself; 41 lets a dead carrier NPC drop it (KeyDroppedByNPC, demo MAP KeyDroppedByNPC) and saves its packed position (0x7FFF when not placed); 42 restores that position or queues iKeyRestore; 6/5 set and clear the active bit; 2 calls the overlay entry at 0x8014EDBC. The 41-entry jump table at 0x80012D58 is bound with its alignment word. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void AUTOPICKUPObjDispatch(uint8_t *message)
{
    typedef struct SfApuSVec {
        int16_t x;
        int16_t y;
        int16_t z;
    } SfApuSVec;
    typedef struct SfApuFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfApuFrame;
    typedef struct SfApuAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        SfApuFrame *frame;
    } SfApuAnim;
    typedef struct SfApuHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfApuHealth;
    typedef struct SfApuObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfApuAnim *anim;
        uint8_t pad0c[12];
        SfApuHealth *health;
    } SfApuObj;
    typedef struct SfApuInfo {
        uint8_t pad00[48];
        int32_t ref;
        SfApuObj *runtime;
        uint8_t pad38[20];
    } SfApuInfo;
    typedef struct SfApuMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
        void *data0;
        void *data1;
    } SfApuMsg;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint8_t *gObjPlayer;
    extern uint32_t SfWord_80116B20;
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern void PickupObjectSet(int32_t slot, int32_t category, int32_t item, uint32_t amount, int32_t flags);
    extern uint8_t PickupObjectTake(uint8_t manual);
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void KeyDroppedByNPC(SfApuObj *npc);
    extern void iKeyRestore(uint8_t *key);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, void *direction, int32_t roll);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void SfOvlEntry_8014EDBC(SfApuObj *key);
    SfApuMsg *msg = (SfApuMsg *)message;
    SfApuObj *key = ((SfApuInfo *)gameObjectsInfo)[msg->to].runtime;
    SfApuObj *npc;
    int32_t ref;

    switch (msg->id) {
    case 10: {
        SfTransformVector4 player_pos;
        SfTransformVector4 key_pos;
        int32_t dist;

        if ((*(uint32_t *)key & 0x62) == 0x42) {
            player_pos = **(SfTransformVector4 **)(gObjPlayer + 12);
            key_pos.x = key->anim->frame->x;
            key_pos.y = key->anim->frame->y;
            key_pos.z = key->anim->frame->z;
            key_pos.y = -key_pos.y;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&player_pos, (uint32_t)(uintptr_t)&key_pos,
                                                    (uint32_t)(uintptr_t)&dist);
            if (dist <= 192) {
                key->flags = (key->flags & ~2) | 0x20;
                key->anim->flags |= 8;
                PickupObjectSet(key->id, 2, 0, 0, 0);
                PickupObjectTake(0);
                SfWord_80116B20++;
                if (SfKeyCallback != 0) {
                    ((void (*)(int32_t))SfKeyCallback)(key->id);
                }
            } else {
                SysPostMessage(10, 4, key->id, key->id, 0, 0, 0, 0);
            }
        }
        break;
    }
    case 41: {
        SfApuSVec saved;
        SfTransformVector4 pos;
        SfTransformVector4 up;

        ref = ((SfApuInfo *)gameObjectsInfo)[key->id].ref;
        if (ref != -1) {
            npc = (SfApuObj *)ObjectMatchToRefIDByCatID(ref, 2);
            if (key->id != npc->id && !(*(uint32_t *)key & 0x22) && npc->health->health <= 0) {
                KeyDroppedByNPC(npc);
            }
        }
        if ((*(uint32_t *)key & 0x22) == 2) {
            pos.x = key->anim->frame->x;
            pos.y = key->anim->frame->y;
            pos.z = key->anim->frame->z;
            pos.y = -pos.y;
            saved.x = pos.x;
            saved.y = pos.y;
            saved.z = pos.z;
        } else {
            saved.x = 0x7FFF;
            saved.y = 0x7FFF;
            saved.z = 0x7FFF;
        }
        *(int32_t *)msg->data0 = (uint16_t)saved.x | ((uint16_t)saved.y << 16);
        *(int16_t *)msg->data1 = saved.z;
        break;
    case 42:
        saved.x = ((int16_t *)msg->data0)[0];
        saved.y = ((int16_t *)msg->data0)[1];
        saved.z = *(int16_t *)msg->data1;
        if (saved.x == 0x7FFF && saved.y == saved.x && saved.z == saved.y) {
            key->flags &= ~2;
            if (((SfApuInfo *)gameObjectsInfo)[key->id].ref != -1) {
                SysExeTickQueueTimer((void *)(uintptr_t)iKeyRestore, 1, (int32_t)(uintptr_t)key);
            }
            key->anim->flags |= 8;
            break;
        }
        up.x = 0;
        up.y = 4096;
        up.z = 0;
        EGSFrameSetOrientation(key->anim->frame, 0, &up, 0);
        pos.x = saved.x;
        pos.y = saved.y;
        pos.z = saved.z;
        EGSFrameSetPosition((SfFrame *)key->anim->frame, 0, (const SfVector3 *)&pos);
        key->flags = (key->flags | 2) & ~0x20;
        key->anim->flags &= ~8;
    }
    /* fall through */
    case 6:
        key->flags |= 0x40;
        if ((*(uint32_t *)key & 0x22) == 2) {
            SysPostMessage(10, 4, key->id, key->id, 0, 0, 0, 0);
        }
        break;
    case 5:
        key->flags &= ~0x40;
        break;
    case 2:
        SfOvlEntry_8014EDBC(key);
        break;
    }
}


/* SF1 unit: demo_map_matches part 248 of 270 */
/* US retail 0x8008DE28: dispatches computer-object events. */
#ifdef SF_PS1_MATCHING
void sub_8008DE28(void *event_ptr)
{
    typedef struct {
        uint16_t id;
        uint16_t pad02;
        int32_t source;
        int32_t object;
        uint32_t *saved_flags;
    } SfComputerEvent;
    typedef struct {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        uint8_t *runtime;
        uint8_t pad0c[12];
        uint8_t *health;
    } SfComputerObject;
    typedef struct {
        int32_t model;
        uint8_t pad04[48];
        SfComputerObject *object;
        uint8_t pad38[20];
    } SfComputerLevelObject;
    typedef struct {
        int16_t class_id;
        uint8_t pad02[18];
    } SfComputerModel;
    extern SfComputerLevelObject *sfComputerObjects __asm__("gameObjectsInfo");
    extern SfComputerModel *sfComputerModels __asm__("gameObjectsModelInfo");
    extern int16_t gSysInfo;
    extern uint8_t (*sfComputerBomb)(int16_t) __asm__("SfBombCallback");
    extern char *(*sfComputerLockedText)(int16_t) __asm__("SfLockedStringCallback");
    extern void (*sfComputerMovieDone)(int16_t) __asm__("gObjectMovieDoneCallback");
    extern void PickupRemoveUseMsg(int16_t);
    extern void sfComputerDestroy(void *, int32_t) __asm__("ObjectElectronicDestruction");
    extern int32_t PickupIsUseMsgActive(int16_t);
    extern int32_t rand(void);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void UseObject(int16_t);
    extern uint16_t TextStatusMessage(char *, int32_t);
    extern void SfInitComputerObject_8014EE38(void *, int32_t);
    SfComputerEvent *event = event_ptr;
    SfComputerObject *obj = sfComputerObjects[event->object].object;
    int32_t class_id = obj->id == 666 ? 666 :
        sfComputerModels[sfComputerObjects[obj->id].model].class_id;

    switch (event->id) {
    case 6:
        obj->flags |= 0x40;
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        if (!(obj->flags & 1))
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
        break;
    case 5:
        obj->flags &= ~0x40;
        CobjRemoveBulletCollisionBoxGobj(obj);
        if (!(obj->flags & 1))
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        break;
    case 18:
        if (!(*(uint32_t *)obj & 0xa0)) {
            PickupAddUseMsg(obj->id, 1);
            if (!(obj->flags & 8))
                SysPostMessage(21, 4, obj->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 19:
        if (!(obj->flags & 0x20))
            goto remove_pickup;
        break;
    case 41:
        *event->saved_flags = obj->flags;
        break;
    case 42:
        obj->flags = *event->saved_flags;
        /* Restored objects still run the health-dependent path. */
    case 13:
        if (*(int16_t *)(obj->health + 8) > 0)
            break;
        if (!(obj->flags & 0x80)) {
            obj->flags |= 0x80;
            sfComputerDestroy(obj, event->source);
            if (!(uint8_t)PickupIsUseMsgActive(obj->id))
                break;
remove_pickup:
            PickupRemoveUseMsg(obj->id);
            if (!(obj->flags & 8))
                SysPostMessage(25, 3, obj->id, gPlayerOffset, 0, 0, 0, 0);
        } else if (obj->runtime[10] & 8) {
            EGSAnimShowDetailDef((SfAnimDetail *)obj->runtime);
        }
        break;
    case 20:
    case 27:
        if (obj->flags & 0x10)
            obj->flags &= ~0x10;
        break;
    case 21:
    case 39:
        if (!(obj->flags & 0x10)) {
            uint8_t use;
            if (obj->flags & 0x20)
                break;
            if ((obj->flags & 0x80) && gSysInfo == 8)
                break;
            obj->flags |= 0x20;
            use = 1;
            if (sfComputerBomb)
                use = sfComputerBomb(obj->id);
            SysPlaySong(2, rand() & 1 ? 33 : 34, (int32_t)(uintptr_t)obj, 0);
            if (use == 1)
                ObjectRefMultiSYSPOSTMSG0(obj->id, 21, 3);
            UseObject(obj->id);
        } else if (sfComputerLockedText) {
            char *message = sfComputerLockedText(obj->id);
            if (message)
                TextStatusMessage(message, 0);
        }
        break;
    case 45:
        if (sfComputerMovieDone && (obj->flags & 0x20))
            sfComputerMovieDone(obj->id);
        break;
    case 2:
        SfInitComputerObject_8014EE38(obj, class_id);
        break;
    default:
        break;
    }
}
#endif


/* SF1 unit: egs_ports_b2 part 3 of 10 */
/* IsWideDoor (from SF2 core_round7.c) */
uint32_t IsWideDoor(const uint8_t *gobj)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 8);
    const uint8_t *door = (const uint8_t *)(uintptr_t)*(const uint32_t *)(owner + 16);
    uint32_t wide = 0;
    if (*(const int32_t *)(door + 16) - *(const int32_t *)(door + 0) >= 225 ||
        *(const int32_t *)(door + 24) - *(const int32_t *)(door + 8) >= 225)
        wide = 1;
    return wide;
}


/* SF1 unit: pickup_facing */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x8008E280: update the pickup's facing flag against the selected actor. */
void DoorCheckToucherSide(uint8_t *object, int32_t target)
{
    typedef struct Transform {
        int16_t m[3][3];
        SfTransformVector4 translation;
    } Transform;
    typedef struct Child {
        uint8_t fields[12];
        const Transform *transform;
    } Child;
    typedef struct Actor {
        uint8_t fields[12];
        const SfTransformVector4 *position;
        uint8_t state[18];
        uint8_t kind;
    } Actor;
    typedef struct Entry {
        uint8_t fields[52];
        const Actor *actor;
        uint8_t rest[20];
    } Entry;
    extern const Entry *objects __asm__("gameObjectsInfo");
    extern const Actor *player __asm__("gObjPlayer");
    const Transform *transform = (*(const Child **)(object + 8))->transform;
    SfTransformVector4 direction, origin, position;
    const Actor *actor;

    direction.x = transform->m[0][2];
    direction.y = transform->m[1][2];
    direction.z = transform->m[2][2];
    direction.y = -direction.y;
    origin.x = transform->translation.x;
    origin.y = transform->translation.y;
    origin.z = transform->translation.z;
    origin.y = -origin.y;
    actor = objects[target].actor;
    if ((uint32_t)(actor->kind - 1) >= 2) {
        actor = player;
    }
    position = *actor->position;
    if ((position.x - origin.x) * direction.x + (position.z - origin.z) * direction.z > 0) {
        object[0] &= ~2;
    } else {
        object[0] |= 2;
    }
}
#endif

/* SF1 unit: demo_map_matches part 230 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x8008E3BC. Both record views cover only the fields accessed here. */
void sub_8008E3BC(void *object)
{
    typedef struct {
        uint8_t fields[8];
        uint8_t flags;
    } Frame;
    typedef struct {
        uint8_t flags;
        uint8_t fields[7];
        Frame *frame;
    } Object;

    if (((Object *)object)->flags & 1)
        ((Object *)object)->frame->flags &= (uint8_t)~8;
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x8008E3F0: select object sound cues from two flag bytes and the level. */
void DoorStartMoveSnd(uint8_t *object)
{
    extern int16_t gSysInfo;
    extern int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t position);

    if (object[0] & 0x40) {
        if (object[1] & 0x80) {
            if (gSysInfo != 8) {
                SysPlaySong(0, 8, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 9, (int32_t)(uintptr_t)object, 0);
            } else {
                SysPlaySong(0, 19, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 21, (int32_t)(uintptr_t)object, 0);
            }
        } else {
            if (gSysInfo != 8) {
                SysPlaySong(0, 27, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 28, (int32_t)(uintptr_t)object, 0);
            } else {
                SysPlaySong(0, 30, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 21, (int32_t)(uintptr_t)object, 0);
            }
        }
    } else if (object[1] & 0x80) {
        SysPlaySong(0, gSysInfo != 5 ? 19 : 27, (int32_t)(uintptr_t)object, 0);
    } else {
        SysPlaySong(0, 30, (int32_t)(uintptr_t)object, 0);
    }
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x8008E51C: stop or replace the active cue; level 8 only stops it. */
void DoorStopMoveSnd(uint8_t *object)
{
    extern int16_t gSysInfo;
    extern void SysStopSong(int32_t type, int32_t song);
    extern int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t position);

    if (object[0] & 0x40) {
        if (object[1] & 0x80) {
            if (gSysInfo != 8) {
                SysStopSong(0, 9);
                SysPlaySong(0, 6, (int32_t)(uintptr_t)object, 0);
            } else {
                SysStopSong(0, 21);
            }
        } else if (gSysInfo != 8) {
            SysStopSong(0, 28);
            SysPlaySong(0, 29, (int32_t)(uintptr_t)object, 0);
        } else {
            SysStopSong(0, 21);
        }
    }
}
#endif


/* SF1 unit: claude_main_r12 part 3 of 7 */
/* 0x8008E5D4: DoorCheckElevatorExit (prototype pickup.c func_8008C3A4, a static with no MAP entry). Walks an elevator object's reference chain: a type-14 link triggers the end of level (sub_80017698(0), returns 1); other links except type 34 count as floors (three or more, a missing runtime or a different npcState end the walk with 0). Same as the prototype; the end-of-level exit is written before the loop (goto), as in the original layout. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/pickup.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t DoorCheckElevatorExit(SfFlGobj *obj)
{
    extern SfFlInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern SfFlModel *sfModel_ __asm__("gameObjectsModelInfo");
    extern void sub_80017698(int32_t);
    int16_t floors = 1;
    uint16_t ref = obj->id;
    SfFlGobj *rt;
    int16_t type;

    goto start;
eol:
    sub_80017698(0);
    return 1;
start:
    while ((int16_t)(ref = sfInfo_[(int16_t)ref].refId) != -1) {
        type = (int16_t)ref != 666 ? sfModel_[sfInfo_[(int16_t)ref].modelIndex].type : 666;
        if (type == 0xE) goto eol;
        if (type != 0x22) {
            if (++floors >= 3) {
                return 0;
            }
            rt = sfInfo_[(int16_t)ref].runtime;
            if (rt == NULL || rt->npcState != obj->npcState) {
                return 0;
            }
        }
    }
    return 0;
}
#endif

/* 0x8008F8B0: DoorLiftStart (prototype pickup.c func_8008C534, a static with no MAP entry). Elevator arrival: reads the object position (unused, as in the prototype), plays songs 0x15 and 0x11 on the object, sets flag bit 3 and hands the object and type to DoorLiftMoveUpdate. Same as the prototype. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/pickup.c, used with the author's permission) as orientation. PS1-only: host builds keep their stub. */
#ifdef SF_PS1_MATCHING
void DoorLiftStart(SfPkGobj *obj, int32_t type)
{
    extern void sfPlaySong_(int32_t, int32_t, int32_t, int32_t) __asm__("SysPlaySong");
    extern void DoorLiftMoveUpdate(SfPkGobj *obj, int32_t type);
    SfPkVec pos;

    pos.vx = obj->anim->frame->pos[0];
    pos.vy = obj->anim->frame->pos[1];
    pos.vz = obj->anim->frame->pos[2];
    pos.vy = -pos.vy;
    sfPlaySong_(0, 0x15, (int32_t)obj, 0);
    sfPlaySong_(0, 0x11, (int32_t)obj, 0);
    obj->flags0 |= 8;
    DoorLiftMoveUpdate(obj, type);
}
#endif


/* SF1 unit: pickup_update */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x8008E764: advance pickup paths, rotations, and motion events. */
void DoorMoveUpdate(uint8_t *object, int32_t event)
{
    typedef struct Motion {
        uint8_t fields[128];
        SfTransformVector4 velocity;
        uint8_t pad144[16];
        SfTransformVector4 nominal;
        uint8_t pad176[48];
        SfTransformVector4 target, accumulated;
        uint8_t pad256[60];
        int32_t gain;
    } Motion;
    typedef struct Child {
        uint8_t fields[8];
        uint8_t flags;
        uint8_t pad[3];
        void *frame;
    } Child;
    typedef struct Pickup {
        uint8_t flags, timer;
        int16_t id;
        uint8_t fields[4];
        Child *child;
        Motion *motion;
        uint8_t pad[16];
        uint8_t displayFlags;
    } Pickup;
    typedef struct PathStatus {
        uint8_t arrived;
    } PathStatus;
    extern const SfTransformVector4 launchTarget __asm__("SfPickupLaunchTarget");
    extern void followPath(Pickup *, void *, int32_t, uint8_t,
                           int32_t, int32_t, uint8_t *) __asm__("PathHandleEx");
    extern uint8_t wideDoor(Pickup *) __asm__("IsWideDoor");
    extern void rotateFrame(void *, const SfTransformVector4 *) __asm__("EGSFrameRotateLocalYXZ");
    extern void movedCue(Pickup *) __asm__("DoorStopMoveSnd");
    extern void stoppedCue(Pickup *) __asm__("DoorStartMoveSnd");
    extern int32_t triggerChain(Pickup *) __asm__("DoorCheckElevatorExit");
    extern void removeMotion(Pickup *) __asm__("MovementRemoveGobj");
    extern void post(uint8_t, uint8_t, int32_t, int32_t,
                     int32_t, int32_t, int32_t, int32_t) __asm__("sub_80015364");
    extern void *clearBytes(void *, int32_t, uint32_t) __asm__("memset");
    uint8_t finished;
#define pickup ((Pickup *)object)

    switch (event) {
    case 6:
    case 10:
    case 73:
    case 96:
    case 113:
    case 118:
    case 126:
        if (pickup->motion != 0) {
            PathStatus reached;
            followPath(pickup, 0, 1, 1, -1, -1, &reached.arrived);
            if (!reached.arrived) {
                goto repeat;
            }
            pickup->flags = (pickup->flags ^ 1) & ~8;
            if (!(pickup->timer & 128)) {
                pickup->flags |= 128;
                pickup->displayFlags |= 128;
                if (event == 126) {
                    pickup->flags ^= 4;
                    if (pickup->flags & 1) {
                        pickup->child->flags |= 8;
                    }
                }
            }
            goto moved;
        }
        {
            /* Rotation and event 62 share the velocity temporary. */
            SfTransformVector4 angles, velocity;
            uint8_t wide, timer;
            int32_t remaining;
            clearBytes(&velocity, 0, sizeof(velocity));
            velocity.x = 0;
            velocity.y = !(pickup->flags & 2) ? -170 : 170;
            velocity.z = 0;
            angles = velocity;
            wide = wideDoor(pickup);
            if (wide) {
                angles.y = !(pickup->flags & 2) ? -68 : 68;
            }
            rotateFrame(pickup->child->frame, &angles);
            timer = pickup->timer;
            remaining = (timer & 127) - 1;
            pickup->timer = (timer & 128) | (remaining & 127);
            if (pickup->timer & 127) {
                goto repeat;
            }
            pickup->flags = (pickup->flags ^ 3) & ~8;
            pickup->timer &= 128;
            if (!wide) {
                pickup->timer |= 6;
            } else {
                pickup->timer |= 15;
            }
            if (!(pickup->timer & 128)) {
                pickup->displayFlags |= 128;
            }
        moved:
            movedCue(pickup);
            triggerChain(pickup);
            return;

        case 7:
        case 59: {
            PathStatus returning;
            uint8_t timer, remaining;
            if (pickup->motion == 0) {
                return;
            }
            timer = pickup->timer;
            remaining = timer & 127;
            if (!remaining) {
                followPath(pickup, 0, 1, 1, -1, -1, &returning.arrived);
                if (!returning.arrived) {
                    goto repeat;
                }
                if (!(pickup->timer & 128)) {
                    pickup->flags |= 128;
                }
                pickup->flags ^= 5;
                if (pickup->flags & 1) {
                    returning.arrived = 0;
                    pickup->timer = (pickup->timer & 128) | 72;
                } else {
                    pickup->flags &= ~8;
                    if (!(pickup->timer & 128)) {
                        pickup->displayFlags |= 128;
                    }
                    triggerChain(pickup);
                }
                movedCue(pickup);
            } else {
                --remaining;
                pickup->timer = (timer & 128) | (remaining & 127);
                if (!(pickup->timer & 127)) {
                    stoppedCue(pickup);
                }
                returning.arrived = 0;
            }
            if (returning.arrived) {
                return;
            }
            goto repeat;
        }
        case 62: {
            SfTransformVector4 nominal;
            velocity = pickup->motion->velocity;
            finished = 0;
            if ((pickup->timer & 7) == 2) {
                if (velocity.x > 0) {
                    velocity.y = 0;
                    velocity.z = 0;
                    velocity.x = 699050;
                } else {
                    velocity.y = 0;
                    velocity.z = 0;
                    velocity.x = -279620;
                    pickup->motion->gain = 2662;
                    pickup->motion->target = launchTarget;
                    pickup->timer = (pickup->timer & ~7) | 3;
                }
                pickup->motion->accumulated.x += velocity.x;
                pickup->motion->accumulated.y += velocity.y;
                pickup->motion->accumulated.z += velocity.z;
            } else if ((pickup->timer & 7) == 3) {
                if (velocity.x >= 228) {
                    nominal = pickup->motion->nominal;
                    nominal.x = -nominal.x;
                    pickup->motion->target = nominal;
                    pickup->timer = (pickup->timer & ~7) | 4;
                }
            } else {
                if (velocity.x <= 0) {
                    nominal = pickup->motion->nominal;
                    nominal.x = -nominal.x;
                    pickup->motion->target = nominal;
                    pickup->motion->gain = 4096;
                }
                nominal = pickup->motion->nominal;
                if (nominal.x > 0 && velocity.x > 0) {
                    pickup->flags ^= 1;
                    removeMotion(pickup);
                    finished = 1;
                    triggerChain(pickup);
                }
            }
            break;
        }
        }

    default:
        return;
    }
    if (finished) {
        return;
    }
repeat:
    post(10, 4, pickup->id, pickup->id, 0, 0, 0, 0);
#undef pickup
}
#endif

/* SF1 unit: claude_main_r14 part 3 of 3 */
/* 0x8008EDEC: DOORObjDispatch (prototype pickup.c DOORObjDispatch (SIPHON.MAP); placeholder name kept because the object dispatch table data_data_801028_a4.c refers to it by this name). Door object message dispatcher (41-entry message table and a 121-entry door-type table, both in the rodata slot 0x80012EB0): 10 activate (DoorMoveUpdate), 6/5 collision boxes, 26 touch (retail adds the lift-door path test: PathGetPoint 0/1 heights against the move direction, door and toucher heights, then flips the path point/direction and toggles type-7 flags), 13 damage, 18/19 use messages, 20/21/24 open (retail: type-126 doors also call sub_8008E3BC, linked doors are activated through DoorMoveUpdate with their own type, type 62 rotates and plays song 27), 27, 41 save state (retail tests flag 0x40 for the path point), 42 restore (retail: flag 8 clears into flag 1, path doors restore point/direction, other doors rotate +-0x400 by flag 2), 2 INIT overlay create 0x8014F04C. Prototype constructs taken as-is: GOBJ_TYPE (gameobj.h), the *(u32 *)gobj flag-word test (object.c form), the explicit memset of the rotation vector. NOTE: retail's door-type switch is a jump table over 6..126, which gcc only emits with at least 12 case labels; the prototype lists 11, so one extra label falling into the break group is required - written as case 7 (a door type this routine tests elsewhere); any unused value in range gives the same bytes. FORCED (dummy_case; publisher round 10 reclassification on the orchestrator ruling): see the FORCED comment at case 0x7. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/pickup.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void DOORObjDispatch(void *msgArg)
{
    typedef struct SfDoMsg { uint16_t id; uint16_t pad02; int32_t from; int32_t to; void *data[2]; } SfDoMsg;
    typedef struct SfDoAnim { uint8_t unk00[12]; SfGteMatrix *frame; } SfDoAnim;
    typedef struct SfDoMove { uint8_t pad00[128]; SfGteVector rot; uint8_t pad90[96]; SfGteVector unkF0; uint8_t pad100[100]; int32_t point; uint8_t pad168[4]; int32_t dir; } SfDoMove;
    typedef struct SfDoHealth { uint8_t pad00[8]; int16_t health; } SfDoHealth;
    typedef struct SfDoGobj { uint8_t flags0; uint8_t flags1; int16_t id; uint8_t pad04[4]; SfDoAnim *anim; SfDoMove *move; uint8_t pad10[8]; SfDoHealth *healthInfo; uint8_t pad1C[4]; uint8_t unk20[2]; uint8_t npcState; uint8_t flags23; } SfDoGobj;
    typedef struct SfDoInfo { int32_t modelIndex; uint8_t pad04[44]; int32_t refId; SfDoGobj *runtime; uint8_t pad38[20]; } SfDoInfo;
    typedef struct SfDoModelInfo { int16_t type; uint8_t pad02[18]; } SfDoModelInfo;
    extern SfDoInfo *sfDoInfo_ __asm__("gameObjectsInfo");
    extern SfDoModelInfo *sfDoModelInfo_ __asm__("gameObjectsModelInfo");
    extern int32_t sfDoPlayerOffset_ __asm__("gPlayerOffset");
    extern void sfDoActivate_(SfDoGobj *door, int32_t type) __asm__("DoorMoveUpdate");
    extern void sfDoOpen_(SfDoGobj *door) __asm__("DoorStartMoveSnd");
    extern void sfDoOpenSpecial_(SfDoGobj *door) __asm__("sub_8008E3BC");
    extern void sfDoLink_(SfDoGobj *door, int32_t from) __asm__("DoorCheckToucherSide");
    extern void sfDoCreate_(SfDoGobj *door, int32_t type) __asm__("SfOvlEntry_8014F04C");
    extern void sfDoAddBullet_(SfDoGobj *g, int32_t a, int32_t b, int32_t c) __asm__("CobjAddBulletCollisionBoxGobj");
    extern void sfDoAddBox_(SfDoGobj *g, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("CobjAddCollisionBoxGobj");
    extern void sfDoRemoveBullet_(SfDoGobj *g) __asm__("CobjRemoveBulletCollisionBoxGobj");
    extern void sfDoRemoveBox_(SfDoGobj *g) __asm__("CobjRemoveCollisionBoxGobj");
    extern void sfDoPost_(int32_t msg, int32_t a, int32_t from, int32_t to, int32_t b, int32_t c, int32_t d, int32_t e) __asm__("sub_80015364");
    extern void sfDoPathGetPoint_(SfDoGobj *g, int32_t i, SfGteVector *out) __asm__("PathGetPoint");
    extern void sfDoPathSet_(SfDoGobj *g, int32_t point) __asm__("PathSetPositionToPoint");
    extern void sfDoShowDetail_(SfDoAnim *anim) __asm__("EGSAnimShowDetailDef");
    extern void sfDoRemoveDamage_(SfDoGobj *g) __asm__("EGSDisplayRemoveDamage");
    extern void sfDoRemoveHoles_(SfDoGobj *g) __asm__("ObjectRemoveAndIgnoreBulletHoles");
    extern void sfDoAddUse_(int32_t id, int32_t a) __asm__("PickupAddUseMsg");
    extern void sfDoRemoveUse_(int32_t id) __asm__("PickupRemoveUseMsg");
    extern void sfDoMoveAdd_(SfDoGobj *g) __asm__("MovementAddGobj");
    extern int32_t sfDoPlaySong_(int32_t a, int32_t song, void *g, int32_t d) __asm__("SysPlaySong");
    extern void sfDoRotateLocal_(SfGteMatrix *f, SfGteVector *r) __asm__("EGSFrameRotateLocalYXZ");
    extern void sfDoSetRotation_(SfGteMatrix *f, int32_t a, SfGteVector *r) __asm__("EGSFrameSetRotationYXZ");
/* prototype gameobj.h GOBJ_TYPE, as-is */
#define SF_DO_TYPE(id) ((id) != 0x29A ? sfDoModelInfo_[sfDoInfo_[id].modelIndex].type : 0x29A)
#define msg ((SfDoMsg *)msgArg)
    SfGteVector p0;
    SfGteVector p1;
    SfGteVector rot;
    SfGteVector pos;
    SfDoGobj *door = sfDoInfo_[msg->to].runtime;
    int32_t type = SF_DO_TYPE(door->id);
    int32_t ref;
    SfDoGobj *linked;
    int32_t state;
    int32_t *dst;
    switch (msg->id) {
    case 10:
        if (!(door->flags0 & 0x10)) {
            sfDoActivate_(door, type);
        }
        break;
    case 6:
        if (!(door->flags1 & 0x80)) {
            sfDoAddBullet_(door, 1, 0, (door->unk20[0] >> 4) & 1);
        }
        sfDoAddBox_(door, 1, 0, 1, 1);
        break;
    case 5:
        if (!(door->flags1 & 0x80)) {
            sfDoRemoveBullet_(door);
        }
        sfDoRemoveBox_(door);
        break;
    case 26:
        if ((door->flags1 & 7) != 4) {
            sfDoPost_(0x1A, 4, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
        }
        if (type != 0x7E && (*(uint32_t *)door & 0x8048) == 0x48) {
            SfDoGobj *other = sfDoInfo_[msg->from].runtime;

            if (door->flags0 & 0x80) {
                SfDoMove *move = door->move;

                sfDoPathGetPoint_(door, 0, &p0);
                sfDoPathGetPoint_(door, 1, &p1);
                if ((p0.vy < p1.vy && move->dir == 1) || (p1.vy < p0.vy && move->dir == 0)) {
                    rot.vx = door->anim->frame->t[0];
                    rot.vy = door->anim->frame->t[1];
                    rot.vz = door->anim->frame->t[2];
                    rot.vy = -rot.vy;
                    pos.vx = other->anim->frame->t[0];
                    pos.vy = other->anim->frame->t[1];
                    pos.vz = other->anim->frame->t[2];
                    pos.vy = -pos.vy;
                    if (pos.vy < rot.vy) {
                        door->flags0 &= 0x7F;
                        if (move->dir == 0) {
                            move->point = 0;
                            move->dir = 1;
                        } else {
                            move->point = 1;
                            move->dir = 0;
                        }
                        if (type == 7) {
                            door->flags0 ^= 5;
                        }
                    }
                }
            }
        }
        break;
    case 13:
        if (door->healthInfo->health <= 0 && (door->unk20[0] & 0x10)) {
            if (door->anim->unk00[0xA] & 8) {
                sfDoShowDetail_(door->anim);
                sfDoRemoveDamage_(door);
            } else {
                door->flags23 |= 2;
                sfDoRemoveHoles_(door);
            }
        }
        break;
    case 18:
        if (!(door->flags0 & 0x10)) {
            if (!(door->flags0 & 0x20) && type != 0x61 && type != 0x54) {
                sfDoPost_(0x18, 3, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
            }
        } else {
            sfDoAddUse_(door->id, 3);
        }
        break;
    case 19:
        if (!(door->flags0 & 0x20)) {
            if (!(door->flags0 & 0x10)) {
                if (type != 0x61 && type != 0x54) {
                    sfDoPost_(0x19, 3, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
                }
            } else {
                sfDoRemoveUse_(door->id);
            }
        }
        break;
    case 20:
        if ((door->flags0 & 8) && (type == 7 || type == 0x3B)) {
            break;
        }
        if (type == 0x61 || type == 0x54) {
            door->flags0 &= ~0x10;
            door->flags23 |= 2;
            door->healthInfo->health = -1;
            break;
        }
        /* fall through */
    case 21:
        door->flags0 |= 8;
        if (!(door->flags1 & 0x80)) {
            sfDoRemoveHoles_(door);
        }
        if (type != 0x3E) {
            sfDoOpen_(door);
            if (type == 0x7E) {
                sfDoOpenSpecial_(door);
            }
            sfDoActivate_(door, type);
            break;
        }
        /* fall through */
    case 24:
        if (door->flags0 & 0x10) {
            break;
        }
        sfDoOpen_(door);
        switch (type) {
        case 0x49:
        case 0x71:
        case 0x76:
        case 0x60:
        case 0xA:
        case 0x6:
        case 0x7E:
            sfDoLink_(door, msg->from);
            ref = door->id;
            while ((ref = sfDoInfo_[ref].refId) != -1) {
                linked = sfDoInfo_[ref].runtime;
                if (linked != NULL && linked->npcState == 9) {
                    linked->flags0 |= 0x28;
                    sfDoLink_(linked, msg->from);
                    if (!(linked->flags1 & 0x80)) {
                        sfDoRemoveHoles_(linked);
                    }
                    if (type == 0x7E) {
                        sfDoOpenSpecial_(door);
                    }
                    sfDoActivate_(linked, SF_DO_TYPE(ref));
                }
            }
            break;
        case 0x3E:
            if (door->flags0 & 0x20) {
                return;
            }
            door->flags1 = (door->flags1 & ~7) | 2;
            sfDoMoveAdd_(door);
            rot.vy = 0;
            rot.vz = 0;
            rot.vx = 0x44444;
            door->move->unkF0.vx += rot.vx;
            door->move->unkF0.vy += rot.vy;
            door->move->unkF0.vz += rot.vz;
            sfDoPlaySong_(0, 0x1B, door, 0);
            break;
        /* FORCED: dummy_case - an extra no-effect label in the break group: gcc 2.7.2 emits retail's 6..126 jump table only with
           >= 12 case labels and the prototype lists 11; the value 7 is unverifiable (any unused value in range gives the same bytes).
           Natural 11-label form: compare tree, 2,892 B, 310/723 words. */
        case 0x7:
        case 0x3B:
        case 0x54:
        case 0x61:
            break;
        }
        door->flags0 |= 0x28;
        if (!(door->flags1 & 0x80)) {
            sfDoRemoveHoles_(door);
        }
        if (msg->id == 0x18) {
            sfDoPost_(0x19, 3, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
        }
        sfDoActivate_(door, type);
        break;
    case 27:
        if (door->flags0 & 0x10) {
            door->flags0 &= ~0x10;
        }
        break;    case 41:
        state = (door->flags23 >> 1) & 1;
        dst = (int32_t *)msg->data[0];
        if (door->flags0 & 0x40) {
            state |= door->move->point << 16;
        }
        *dst = state;
        if ((door->flags0 & 1) && type != 0x3E) {
            door->flags0 ^= 2;
        }
        *(int16_t *)msg->data[1] = door->flags0 | (door->flags1 << 8);
        if ((door->flags0 & 1) && type != 0x3E) {
            door->flags0 ^= 2;
        }
        break;
    case 42:
        if (*(int16_t *)msg->data[0] != 0) {
            door->flags23 |= 2;
        } else if (door->healthInfo->health <= 0 && (door->anim->unk00[0xA] & 8)) {
            sfDoShowDetail_(door->anim);
        }
        door->flags0 = ((uint8_t *)msg->data[1])[0];
        door->flags1 = ((uint8_t *)msg->data[1])[1];
        if (type != 0x3E) {
            if (door->flags0 & 8) {
                door->flags0 = (door->flags0 & ~8) ^ 1;
            }
            if (door->flags0 & 0x40) {
                door->move->point = ((int16_t *)msg->data[0])[1];
                door->move->dir = door->move->point != 0;
                sfDoPathSet_(door, door->move->point);
            } else if (door->flags0 & 1) {
                memset(&pos, 0, sizeof(pos));
                pos.vx = 0;
                pos.vy = !(door->flags0 & 2) ? -0x400 : 0x400;
                pos.vz = 0;
                rot = pos;
                sfDoRotateLocal_(door->anim->frame, &rot);
                door->flags0 ^= 2;
            }
        } else if (door->flags0 & 1) {
            door->flags1 = (door->flags1 & ~7) | 4;
            rot = door->move->rot;
            rot.vx += 0x3F4;
            if (rot.vx > 0x800) {
                rot.vx -= 0x1000;
            } else if (rot.vx < -0x800) {
                rot.vx += 0x1000;
            }
            sfDoSetRotation_(door->anim->frame, 0, &rot);
        }
        break;
    case 2:
        sfDoCreate_(door, type);
        break;
    }
#undef msg
#undef SF_DO_TYPE
}
#endif

/* SF1 unit: elevator_path */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x8008F964: advances the lift path and handles arrival notifications. */
void DoorLiftMoveUpdate(uint8_t *object, int32_t event)
{
    typedef struct Runtime {
        uint8_t fields[356];
        int32_t pathTimer;
    } Runtime;
    typedef struct Lift {
        uint8_t flags, counter;
        int16_t id;
        uint32_t tick;
        uint32_t state;
        Runtime *runtime;
    } Lift;
    typedef struct PlayerStats {
        uint8_t fields[8];
        int16_t active;
    } PlayerStats;
    typedef struct Player {
        uint8_t fields[24];
        PlayerStats *stats;
    } Player;
    extern uint8_t pathContext[] __asm__("SfElevatorPathContext");
    extern const char sourceFile[] __asm__("SfPickupSourceFile");
    extern uint32_t clockTick __asm__("gExeTick");
    extern int32_t playerId __asm__("gPlayerOffset");
    extern const Player *player __asm__("gObjPlayer");
    extern int16_t level __asm__("gSysInfo");
    extern uint8_t updatePath(Lift *, void *, int32_t, uint8_t,
                              int32_t, int32_t, uint8_t *) __asm__("PathHandleEx");
    extern void assertPath(int32_t, int32_t, const char *, int32_t) __asm__("EGSDebugAssert");
    extern void post(uint8_t, uint8_t, int32_t, int32_t,
                     int32_t, int32_t, int32_t, int32_t) __asm__("sub_80015364");
    extern void resetPlayer(int32_t) __asm__("sub_80017698");
    extern void stopSong(int32_t, int32_t) __asm__("SysStopSong");
    extern void playSong(int32_t, int32_t, Lift *, int32_t) __asm__("SysPlaySong");
    uint8_t reached;
#define SF_LIFT ((Lift *)object)

    if (SF_LIFT->flags & 8) {
        uint8_t playCue, pathResult, ready;
        if (event != 64) {
            pathResult = updatePath(SF_LIFT, pathContext, 1, 1, -1, -1, &reached);
        } else {
            pathResult = updatePath(SF_LIFT, pathContext, 1, 1, 0,
                                    (SF_LIFT->flags & 128) ? (SF_LIFT->counter & 127) - 1 : 1,
                                    &reached);
        }
        if (pathResult != 1) {
            assertPath(1, 0, sourceFile, 2361);
        }
        if (reached == 0) {
            post(10, 4, SF_LIFT->id, SF_LIFT->id, 0, 0, 0, 0);
            ready = SF_LIFT->tick >= clockTick;
            if (!ready) {
                if (SF_LIFT->flags & 2) {
                    post(38, 5, SF_LIFT->id, playerId, 0, 0, 0, 0);
                    SF_LIFT->flags &= ~2;
                }
            } else if (!(SF_LIFT->flags & 2) && (SF_LIFT->flags & 1)) {
                post(37, 5, SF_LIFT->id, playerId, 0, 0, 0, 0);
                SF_LIFT->flags |= 2;
            }
            return;
        }
        post(38, 5, SF_LIFT->id, playerId, 0, 0, 0, 0);
        playCue = 1;
        SF_LIFT->flags = (SF_LIFT->flags & 245) | 1;
        if ((SF_LIFT->flags & 128) && event == 64) {
            SF_LIFT->flags &= 127;
            SF_LIFT->runtime->pathTimer = 0;
        } else if (event == 13) {
            SF_LIFT->flags ^= 4;
            if (SF_LIFT->flags & 4) {
                SF_LIFT->counter = (SF_LIFT->counter & 128) | 60;
                post(10, 4, SF_LIFT->id, SF_LIFT->id, 0, 0, 0, 0);
            } else {
                ready = SF_LIFT->tick >= clockTick;
                if (ready && player->stats->active > 0) {
                    playCue = 0;
                    resetPlayer(0);
                }
            }
            SF_LIFT->tick = clockTick;
        } else if (level == 8) {
            ready = SF_LIFT->tick >= clockTick;
            if (ready && player->stats->active > 0) {
                playCue = 0;
                resetPlayer(0);
            }
        }
        if (playCue) {
            stopSong(0, 21);
            playSong(0, 18, SF_LIFT, 0);
        }
    } else if ((SF_LIFT->flags & 4) && event == 13) {
        uint8_t message;
        uint8_t previous = SF_LIFT->counter;
        int32_t remaining = (previous & 127) - 1;
        SF_LIFT->counter = (previous & 128) | (remaining & 127);
        if ((SF_LIFT->counter & 127) != 0) {
            message = 10;
        } else {
            message = 35;
        }
        post(message, 4, SF_LIFT->id, SF_LIFT->id, 0, 0, 0, 0);
    }
#undef SF_LIFT
}
#endif

/* SF1 unit: counterpart_matches part 103 of 127 */
/* 0x8008FD64: ELEVATORObjDispatch (prototype MAP name). Message handler for elevator and lift objects: tick/use updates, collision box add/remove, player use prompts, rider-below reversal, lock text, the save/restore position messages (41/42) and init. Retail adds the type-13 XA cue (SysPlayXA 136). UseObject (0x8008CA44) and SysPlayXA (0x8006C620) are prototype SIPHON.MAP names of the paired call targets; ELEVATORObjInit is the overlay-resident init at 0x8014F444. The switch jump table is the 168-byte rodata slot at 0x80013140 (164-byte table plus retail zero padding). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ELEVATORObjDispatch(uint8_t *message)
{
    typedef struct SfElMove { uint8_t pad_000[356]; int32_t stop; uint8_t pad_168[4]; int32_t up; } SfElMove;
    typedef struct SfElFrame { uint8_t pad_00[20]; int32_t x, y, z; } SfElFrame;
    typedef struct SfElAnim { uint8_t pad_00[12]; SfElFrame *frame; } SfElAnim;
    typedef struct SfElGobj { uint8_t flags; uint8_t count; int16_t id; uint32_t tick; SfElAnim *anim; SfElMove *move; } SfElGobj;
    typedef struct SfElMsg { uint16_t id; uint8_t pad_02[2]; int32_t from; int32_t to; void *data0; void *data1; } SfElMsg;
    typedef struct SfElRecord { int32_t model; uint8_t pad_04[48]; SfElGobj *runtime; uint8_t pad_38[20]; } SfElRecord;
    typedef struct SfElModel { int16_t type; uint8_t pad_02[18]; } SfElModel;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint32_t gExeTick;
    extern int32_t PathObjectIsAtClosestPoint(uint8_t *path, uint8_t *object, int16_t first, int16_t second, uint8_t fallback);
    extern int32_t PathObjectIsAtPoint(uint8_t *gobj, int32_t point);
    extern int32_t PathGetNumPoints(int16_t *path);
    extern void UseObject(int32_t id);
    extern void SysPlayXA(int32_t track, int32_t a1, int32_t a2);
    extern void ELEVATORObjInit(uint8_t *gobj, int32_t type);
    extern void DoorLiftMoveUpdate(uint8_t *gobj, int32_t type);
    extern void DoorLiftStart(uint8_t *gobj, int32_t type);
    extern void PickupShowLockedMsg(int32_t id, int32_t type);
#define SF_EL_RECORD(i) (&((SfElRecord *)(void *)gameObjectsInfo)[i])
#define SF_EL_TYPE(i) ((i) != 666 ? ((SfElModel *)(void *)gameObjectsModelInfo)[SF_EL_RECORD(i)->model].type : 666)
#define msg ((SfElMsg *)message)
    SfTransformVector4 pos;
    SfTransformVector4 rider;
    SfElGobj *lift;
    SfElGobj *other;
    SfElMove *move;
    int32_t type;
    uint8_t recent;

    lift = SF_EL_RECORD(msg->to)->runtime;
    type = SF_EL_TYPE(lift->id);
    switch (msg->id) {
    case 10:
        if (lift->move != 0 && *(int16_t *)(*(uint8_t **)(gObjPlayer + 24) + 8) > 0) {
            DoorLiftMoveUpdate((uint8_t *)lift, type);
        }
        break;
    case 6:
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)lift, 1, 0, 1, 1);
        break;
    case 5:
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)lift);
        break;
    case 18:
        if ((uint8_t)PathObjectIsAtClosestPoint((uint8_t *)lift, gObjPlayer, 0, 1, 1)) {
            PickupAddUseMsg(lift->id, 2);
            SysPostMessage(35, 3, lift->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 19:
        SysPostMessage(25, 3, lift->id, gPlayerOffset, 0, 0, 0, 0);
        PickupRemoveUseMsg(lift->id);
        break;
    case 26:
        lift->tick = gExeTick;
        if (type != 13 && (lift->flags & 8)) {
            other = SF_EL_RECORD(msg->from)->runtime;
            if (lift->flags & 1) {
                pos.x = lift->anim->frame->x;
                pos.y = lift->anim->frame->y;
                pos.z = lift->anim->frame->z;
                pos.y = -pos.y;
                rider.x = other->anim->frame->x;
                rider.y = other->anim->frame->y;
                rider.z = other->anim->frame->z;
                rider.y = -rider.y;
                if (rider.y < pos.y) {
                    move = lift->move;
                    lift->tick = 0;
                    lift->flags &= ~1;
                    if (move->up == 0) {
                        move->stop = 0;
                        move->up = 1;
                    } else {
                        move->stop = 1;
                        move->up = 0;
                    }
                }
            }
        }
        break;
    case 27:
        if (lift->flags & 0x10) {
            lift->flags &= ~0x10;
        }
        break;
    case 20:
        if (type != 13) {
            if (!(*(uint32_t *)lift & 0x18)
                && !(uint8_t)PathObjectIsAtClosestPoint((uint8_t *)lift, (uint8_t *)SF_EL_RECORD(msg->from)->runtime, 0, 1, 0)) {
                DoorLiftStart((uint8_t *)lift, type);
            }
        } else if (!(*(uint32_t *)lift & 0xC)) {
            DoorLiftStart((uint8_t *)lift, 13);
        }
        break;
    case 35:
    case 39:
        if (!(lift->flags & 0x10)) {
            if (!(lift->flags & 8)) {
                UseObject(lift->id);
                if (type == 64 && SF_EL_TYPE(msg->from) == 65) {
                    lift->flags |= 0x80;
                    lift->move->up = 0;
                    lift->move->stop = (lift->count & 0x7F) - 1;
                }
                recent = lift->tick >= gExeTick;
                if (recent) {
                    if (type == 13) {
                        SysPlayXA(136, 0, 1);
                    }
                    SysPostMessage(37, 5, lift->id, gPlayerOffset, 0, 0, 0, 0);
                    lift->flags |= 2;
                    DoorLiftStart((uint8_t *)lift, type);
                } else {
                    DoorLiftStart((uint8_t *)lift, type);
                }
            }
        } else {
            PickupShowLockedMsg(lift->id, type);
        }
        break;
    case 41:
        pos.x = lift->anim->frame->x;
        pos.y = lift->anim->frame->y;
        pos.z = lift->anim->frame->z;
        pos.y = -pos.y;
        *(int32_t *)msg->data0 = pos.y;
        *(int16_t *)msg->data1 = lift->flags | (lift->move->stop << 8);
        break;
    case 42:
        pos.x = lift->anim->frame->x;
        pos.y = lift->anim->frame->y;
        pos.z = lift->anim->frame->z;
        pos.y = -pos.y;
        pos.y = *(int32_t *)msg->data0;
        EGSFrameSetPosition((SfFrame *)lift->anim->frame, 0, (const SfVector3 *)&pos);
        lift->flags = ((uint8_t *)msg->data1)[0];
        lift->move->stop = ((uint8_t *)msg->data1)[1];
        lift->move->up = lift->move->stop != 0;
        if (type == 64 && (uint8_t)PathObjectIsAtPoint((uint8_t *)lift, PathGetNumPoints((int16_t *)lift) - 1)) {
            lift->move->up = 1;
        }
        if (lift->flags & 8) {
            SysPostMessage(10, 4, lift->id, lift->id, 0, 0, 0, 0);
        }
        break;
    case 2:
        ELEVATORObjInit((uint8_t *)lift, type);
        break;
    }
#undef msg
#undef SF_EL_TYPE
#undef SF_EL_RECORD
}


/* SF1 unit: demo_map_matches part 128 of 270 */
/* 0x80090490: PickupCheckWeaponUseArea (authored name; pickup-area sibling of UseKey). Checks whether the player can use a pickup area with the current weapon. The weapon comes from gCurrentWeapon for the player object, otherwise from the object record byte at +36 or its 0x3000 flags (19 or 20). It scans the active use records for kind 3 and, if weapon 25 meets model class 92 or weapon 24 meets class 88, sends message 34 to the player (sub_80025204) and returns 1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t PickupCheckWeaponUseArea(void)
{
    typedef struct SfUseRecord {
        int16_t ref_id;
        int16_t kind;
        int16_t unknown_04;
    } SfUseRecord;
    extern void sub_80025204(int16_t player, int32_t message);
    extern int32_t gPlayerOffsetWords[];
    extern int32_t gCurrentWeapon;
    extern int32_t SfWord_8011683C;
    extern SfUseRecord SfHalf_8012175A[];
    int32_t id = *(int16_t *)(gObjPlayer + 2);
    int32_t weapon;
    int32_t model;
    int32_t flags;
    int32_t i;

    if (id != gPlayerOffsetWords[0]) {
        if (gameObjectsInfo[id].opaque24[0] != 0) {
            weapon = gameObjectsInfo[id].opaque24[0];
        } else {
            flags = *(uint32_t *)gameObjectsInfo[id].opaque24 & 0x3000;
            if (flags != 0x1000) {
                weapon = (flags == 0x2000) ? 20 : 0;
            } else {
                weapon = 19;
            }
        }
    } else {
        weapon = gCurrentWeapon;
    }
    for (i = 0; i < SfWord_8011683C; i++) {
        if (SfHalf_8012175A[i].kind == 3) {
            if (SfHalf_8012175A[i].ref_id != 666) {
                model = gameObjectsModelInfo[gameObjectsInfo[SfHalf_8012175A[i].ref_id].definition_00].class_00;
            } else {
                model = 666;
            }
            if ((weapon == 25 && model == 92) || (weapon == 24 && model == 88)) {
                sub_80025204((int16_t)gPlayerOffsetWords[0], 34);
                return 1;
            }
        }
    }
    return 0;
}
#endif


/* SF1 unit: counterpart_matches part 123 of 127 */
/* 0x800912A4: SWITCHObjDispatch (prototype MAP name). Switch/console object messages:
   collision setup and teardown, use-prompt enter/leave (18/19), activation by press or
   shot (13/20/39) with the optional computer callback and timed reactivation, save
   (41) and restore (42) of the switch state, and overlay setup (2). */
void SWITCHObjDispatch(uint8_t *message)
{
    typedef struct SfSwFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfSwFrame;
    typedef struct SfSwAnim {
        uint8_t pad00[10];
        uint8_t flags;
        uint8_t pad0b;
        SfSwFrame *frame;
    } SfSwAnim;
    typedef struct SfSwHealth {
        uint8_t pad00[2];
        int16_t kind;
        uint8_t pad04[2];
        int16_t maxHealth;
        int16_t health;
    } SfSwHealth;
    typedef struct SfSwObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfSwAnim *anim;
        uint8_t pad0c[12];
        SfSwHealth *health;
        uint8_t pad1c[6];
        uint8_t npcState;
        uint8_t flags23;
    } SfSwObj;
    typedef struct SfSwInfo {
        int32_t type;
        uint8_t pad04[44];
        int32_t ref;
        SfSwObj *runtime;
        uint8_t pad38[20];
    } SfSwInfo;
    typedef struct SfSwModel {
        uint16_t kind;
        uint8_t pad02[18];
    } SfSwModel;
    typedef struct SfSwMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
        int32_t *data0;
        uint16_t *data1;
    } SfSwMsg;
    extern uint32_t gWeaponsAvailable[];
    extern int rand(void);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void UseObject(int32_t id);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void WeaponRemove(int32_t weapon);
    extern void ObjectRefMultiSYSPOSTMSG0(int16_t id, uint8_t type, uint8_t message);
    extern void EFFECTS2ObjDispatch(uint8_t *message);
    extern void sub_8002DE00(SfSwObj *sw, int32_t from);
    extern void PickupShowLockedMsg(int32_t id, int32_t type);
    extern void SfOvlEntry_8015037C(SfSwObj *sw, int16_t type);
#ifdef SF_PS1_MATCHING
    extern SfSwInfo *sfSwInfos __asm__("gameObjectsInfo");
    extern SfSwModel *sfSwModels __asm__("gameObjectsModelInfo");
    extern int32_t sfSwPlayer __asm__("gPlayerOffset");
#define SF_SW_INFOS sfSwInfos
#define SF_SW_MODELS sfSwModels
#define SF_SW_PLAYER sfSwPlayer
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
#define SF_SW_INFOS ((SfSwInfo *)(void *)gameObjectsInfo)
#define SF_SW_MODELS ((SfSwModel *)(void *)gameObjectsModelInfo)
#define SF_SW_PLAYER gPlayerOffset
#endif
#define SF_SW_MSG ((SfSwMsg *)(void *)message)
    SfTransformVector4 pos;
    SfSwObj *sw = SF_SW_INFOS[SF_SW_MSG->to].runtime;
    int16_t type = sw->id == 666 ? 666 : SF_SW_MODELS[SF_SW_INFOS[sw->id].type].kind;
    SfSwObj *other;
    int32_t ref;
    int32_t result;
    uint8_t more;
    uint8_t linked;

    switch (SF_SW_MSG->id) {
    case 6:
        CobjAddBulletCollisionBoxGobj(sw, 1, 0, 1);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)sw, 1, 0, 1, 0);
        if (type == 65) {
            EFFECTS2ObjDispatch(message);
        }
        break;
    case 5:
        CobjRemoveBulletCollisionBoxGobj(sw);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)sw);
        /* fall through */
    case 10:
        if (type == 65) {
            EFFECTS2ObjDispatch(message);
        }
        break;
    case 18:
        if (type == 65) {
            break;
        }
        sw->flags |= 0x40;
        if (!(sw->flags & 0x20)) {
            SysPostMessage(20, 3, sw->id, SF_SW_PLAYER, 0, 0, 0, 0);
            PickupAddUseMsg(sw->id, 4);
        }
        break;
    case 19:
        if (type == 65) {
            break;
        }
        sw->flags &= ~0x40;
        if (!(sw->flags & 0x20)) {
            SysPostMessage(25, 3, sw->id, SF_SW_PLAYER, 0, 0, 0, 0);
            PickupRemoveUseMsg(sw->id);
        }
        break;
    case 21:
    case 27:
        if (sw->flags & 0x10) {
            sw->flags &= ~0x10;
        }
        break;
    case 13:
        if (type == 28 || type == 122 || type == 36 || type == 123 || type == 121 || type == 124 || type == 106) {
            break;
        }
        if (type == 58) {
            if (SF_SW_MSG->from != SF_SW_PLAYER) {
                break;
            }
            more = 1;
            ref = sw->id;
            do {
                ref = SF_SW_INFOS[ref].ref;
                if (ref != -1) {
                    other = SF_SW_INFOS[ref].runtime;
                    if (other != 0) {
                        if (other->npcState == 4) {
                            more = 0;
                        } else if (other->npcState == 9 && (other->anim->flags & 8)) {
                            EGSAnimShowDetailDef((SfAnimDetail *)(void *)other->anim);
                        }
                    }
                    SysPostMessage(20, 3, sw->id, ref, 0, 0, 0, 0);
                } else {
                    more = 0;
                }
            } while (more);
            if (!(sw->anim->flags & 8)) {
                sw->flags23 |= 2;
            } else {
                EGSAnimShowDetailDef((SfAnimDetail *)(void *)sw->anim);
            }
            break;
        }
        /* fall through */
    case 20:
    case 39:
        if (!(sw->flags & 0x10)) {
            if (sw->flags & 0x20) {
                break;
            }
            sw->flags |= 0x20;
            switch (type) {
            case 58:
                break;
            case 106:
                if (SF_SW_MSG->from == SF_SW_PLAYER) {
                    sw->flags &= ~0x20;
                    break;
                }
                /* fall through */
            case 27:
            case 28:
            case 29:
            case 36:
            case 65:
            case 121:
            case 122:
            case 123:
            case 124:
                if (*(int16_t *)(ObjectMatchToRefID(sw->id, 99) + 2) != sw->id) {
                    if (SF_BIT_ARRAY_TEST(gWeaponsAvailable, 23)) {
                        WeaponRemove(23);
                    }
                }
                pos.x = sw->anim->frame->x;
                pos.y = sw->anim->frame->y;
                pos.z = sw->anim->frame->z;
                pos.y = -pos.y;
                if (sw->health->kind != 4) {
                    SysPlaySong(0, 20, (int32_t)(uintptr_t)sw, 0);
                } else if (SF_SW_MSG->id != 13) {
                    SysPlaySong(2, (rand() & 1) ? 33 : 34, (int32_t)(uintptr_t)sw, 0);
                } else {
                    sub_8002DE00(sw, SF_SW_MSG->from);
                }
                result = 1;
                if (type != 29 && type != 106) {
                    result = 3;
                }
                if (SfComputerCallback != 0) {
                    result = ((int32_t (*)(int32_t))SfComputerCallback)(sw->id);
                }
                if (sw->flags & 0x40) {
                    UseObject(sw->id);
                }
                if (result & 1) {
                    ObjectRefMultiSYSPOSTMSG0(sw->id, 20, 3);
                }
                if (result & 2) {
                    if ((sw->flags & 0x40) && type != 65) {
                        SysExeTickQueueTimer((void *)iSwitchReactivate, 20, (int32_t)(uintptr_t)sw);
                    }
                    if (SF_SW_MSG->id == 13) {
                        sw->health->health = sw->health->maxHealth;
                    }
                    sw->flags &= ~0x20;
                }
                if (sw->anim->flags & 8) {
                    sw->anim->flags ^= 4;
                }
                break;
            }
        } else {
            PickupShowLockedMsg(sw->id, type);
        }
        break;
    case 41:
        *SF_SW_MSG->data0 = (sw->flags23 >> 1) & 1;
        *SF_SW_MSG->data1 = sw->flags;
        break;
    case 42:
        sw->flags = *SF_SW_MSG->data1;
        if ((sw->flags & 0x20) && (sw->anim->flags & 8)) {
            EGSAnimShowDetailDef((SfAnimDetail *)(void *)sw->anim);
        }
        if (*SF_SW_MSG->data0 != 0) {
            sw->flags23 |= 2;
            if (type == 58) {
                ref = sw->id;
                linked = 1;
                while (linked) {
                    ref = SF_SW_INFOS[ref].ref;
                    if (ref != -1) {
                        other = SF_SW_INFOS[ref].runtime;
                        if (other != 0) {
                            if (other->npcState == 4) {
                                linked = 0;
                            } else if (other->npcState == 9 && (other->anim->flags & 8)) {
                                EGSAnimShowDetailDef((SfAnimDetail *)(void *)other->anim);
                            }
                        }
                    } else {
                        linked = 0;
                    }
                }
            }
        }
        break;
    case 2:
        SfOvlEntry_8015037C(sw, type);
        break;
    }
#undef SF_SW_MSG
#undef SF_SW_INFOS
#undef SF_SW_MODELS
#undef SF_SW_PLAYER
}

/* 0x80090624: INTERACTObjDispatch (prototype MAP name). Interactive object messages:
   path stepping for moving objects (10), collision setup and teardown, use-prompt enter
   and leave (18/19) with the locked-text callback, use (20/36/39), state save (41) and
   restore (42) of flags and height, and overlay setup (2). */
void INTERACTObjDispatch(uint8_t *message)
{
    typedef struct SfIaFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfIaFrame;
    typedef struct SfIaAnim {
        uint8_t pad00[8];
        uint8_t detail;
        uint8_t pad09;
        uint8_t flags;
        uint8_t pad0b;
        SfIaFrame *frame;
    } SfIaAnim;
    typedef struct SfIaMove {
        uint8_t pad000[268];
        SfTransformVector4 pos;
        uint8_t pad11c[72];
        int32_t pathPoint;
        uint8_t pad168[4];
        int32_t pathStep;
    } SfIaMove;
    typedef struct SfIaObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        int32_t level;
        SfIaAnim *anim;
        SfIaMove *move;
        uint8_t pad10[19];
        uint8_t flags23;
    } SfIaObj;
    typedef struct SfIaInfo {
        int32_t type;
        uint8_t pad04[48];
        SfIaObj *runtime;
        uint8_t pad38[20];
    } SfIaInfo;
    typedef struct SfIaModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfIaModel;
    typedef struct SfIaMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
        int32_t *data0;
        uint16_t *data1;
    } SfIaMsg;
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void UseObject(int32_t id);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void SfOvlEntry_80148BD4(SfIaObj *obj);
    extern void SfOvlEntry_80148588(SfIaObj *obj);
    extern void SfOvlEntry_80148B58(SfIaObj *obj);
    extern void SfOvlEntry_8014FA84(SfIaObj *obj, int32_t type);
    extern int32_t PathGetNumPoints(int16_t *path);
#ifdef SF_PS1_MATCHING
    extern SfIaInfo *sfIaInfos __asm__("gameObjectsInfo");
    extern SfIaModel *sfIaModels __asm__("gameObjectsModelInfo");
    extern int32_t sfIaPlayer __asm__("gPlayerOffset");
    extern SfIaObj *sfIaPlayerObj __asm__("gObjPlayer");
#define SF_IA_INFOS sfIaInfos
#define SF_IA_MODELS sfIaModels
#define SF_IA_PLAYER sfIaPlayer
#define SF_IA_PLAYER_OBJ sfIaPlayerObj
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
    extern uint8_t *gObjPlayer;
#define SF_IA_INFOS ((SfIaInfo *)(void *)gameObjectsInfo)
#define SF_IA_MODELS ((SfIaModel *)(void *)gameObjectsModelInfo)
#define SF_IA_PLAYER gPlayerOffset
#define SF_IA_PLAYER_OBJ ((SfIaObj *)(void *)gObjPlayer)
#endif
#define SF_IA_MSG ((SfIaMsg *)(void *)message)
    SfTransformVector4 pos;
    SfTransformVector4 other;
    SfIaObj *obj = SF_IA_INFOS[SF_IA_MSG->to].runtime;
    int32_t type = obj->id == 666 ? 666 : SF_IA_MODELS[SF_IA_INFOS[obj->id].type].kind;
    const char *text;
    uint16_t flags;

#ifndef SF_PS1_MATCHING
    /* Retail message 42 compares against a stale stack word; give host builds a defined value. */
    other.y = 0;
#endif
    switch (SF_IA_MSG->id) {
    case 10:
        if (obj->move != 0) {
            if (type == 100) {
                SfOvlEntry_80148BD4(obj);
            } else {
                SfOvlEntry_80148588(obj);
            }
        }
        break;
    case 6:
        if (type != 88 || (obj->flags & 0x20)) {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, type == 88 || type == 100);
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, 0);
        }
        break;
    case 5:
        if (type != 88 || (obj->flags & 0x20)) {
            CobjRemoveBulletCollisionBoxGobj(obj);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj);
        }
        break;
    case 18:
        obj->flags |= 0x40;
        if (!(obj->flags & 0x20)) {
            if (!(obj->flags & 0x10) || (type != 100 && type != 108)) {
                PickupAddUseMsg(obj->id, 3);
            }
            if (!(obj->flags & 0x10)) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                other = SF_IA_PLAYER_OBJ->move->pos;
                SysPostMessage((pos.y < other.y + 105 && type != 108) ? 36 : 20, 4, obj->id, SF_IA_PLAYER, 0, 0, 0, 0);
            } else if (SfLockedStringCallback != 0 && type == 88) {
                text = ((const char *(*)(int32_t, int32_t))SfLockedStringCallback)(obj->id, 88);
                if (text != 0) {
                    TextStatusMessage(text, 0);
                }
            }
        }
        break;
    case 19:
        obj->flags &= ~0x40;
        if (!(obj->flags & 0x20)) {
            if (!(obj->flags & 0x10) || (type != 100 && type != 108)) {
                PickupRemoveUseMsg(obj->id);
            }
            if (!(obj->flags & 0x10)) {
                SysPostMessage(25, 3, obj->id, SF_IA_PLAYER, 0, 0, 0, 0);
            }
        }
        break;
    case 20:
    case 36:
    case 39:
        if (!(*(uint32_t *)(void *)obj & 0x30)) {
            obj->flags |= 0x20;
            ((void (*)(int32_t))gObjectInteractionCallback)(obj->id);
            pos.x = obj->anim->frame->x;
            pos.y = obj->anim->frame->y;
            pos.z = obj->anim->frame->z;
            pos.y = -pos.y;
            SysPlaySong(1, 20, 0, (int32_t)(uintptr_t)&pos);
            if (type != 88) {
                if (obj->anim->flags & 8) {
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                }
                EGSDisplayRemoveDamage(obj);
            } else {
                obj->anim->detail &= ~8;
                CobjAddBulletCollisionBoxGobj(obj, 1, 0, 1);
                CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, 0);
            }
            UseObject(obj->id);
        }
        break;
    case 41:
        if (obj->move != 0 && (type == 100 || type == 108)) {
            other.x = obj->anim->frame->x;
            other.y = obj->anim->frame->y;
            other.z = obj->anim->frame->z;
            other.y = -other.y;
            *SF_IA_MSG->data0 = other.y;
        } else {
            *SF_IA_MSG->data0 = 0;
        }
        *SF_IA_MSG->data1 = obj->flags;
        break;
    case 42:
        flags = *SF_IA_MSG->data1;
        obj->flags = flags;
        if (obj->move != 0) {
            if (type == 100) {
                if (flags & 8) {
                    obj->move->pathPoint = PathGetNumPoints((int16_t *)(void *)obj) - 1;
                    obj->move->pathStep = 0;
                    SfOvlEntry_80148B58(obj);
                }
            } else if (type == 108) {
                if (obj->level <= other.y) {
                    obj->flags23 = (obj->flags23 & ~4) | 2;
                }
            } else {
                break;
            }
            other.x = obj->anim->frame->x;
            other.y = obj->anim->frame->y;
            other.z = obj->anim->frame->z;
            other.y = -other.y;
            other.y = *SF_IA_MSG->data0;
            EGSFrameSetPosition((SfFrame *)(void *)obj->anim->frame, 0, (const SfVector3 *)(void *)&other);
        }
        if (type != 88 && (obj->anim->flags & 8) && (*(uint32_t *)(void *)obj & 0x28) == 0x20) {
            EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
        }
        break;
    case 2:
        SfOvlEntry_8014FA84(obj, type);
        break;
    }
#undef SF_IA_MSG
#undef SF_IA_INFOS
#undef SF_IA_MODELS
#undef SF_IA_PLAYER
#undef SF_IA_PLAYER_OBJ
}


/* SF1 unit: demo_map_matches part 75 of 270 */
/* 0x80090CDC: sub_80090CDC (authored name; counterpart unnamed in both MAPs). Plays song 42 (or 43 on levels 5-8 for any id other than 36) at a copy of the player position through SysPlaySong, then queues sub_8008CF34 on the tick timer after 8 ticks. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80090CDC(int32_t id)
{
    typedef struct SfSpVec { int32_t w[4]; } SfSpVec;
    typedef struct SfSpObj { uint8_t pad_00[12]; SfSpVec *pos; } SfSpObj;
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, SfSpVec *pos);
    extern void sub_8008CF34(void);
    extern int16_t gSysInfo;
    SfSpVec pos = *((SfSpObj *)gObjPlayer)->pos;
    int32_t song;
    if (id == 36 || !(gSysInfo == 5 || gSysInfo == 6 || gSysInfo == 7 || gSysInfo == 8))
        song = 42;
    else
        song = 43;
    SysPlaySong(2, song, 0, &pos);
    SysExeTickQueueTimer(sub_8008CF34, 8, 0);
}
#endif


/* SF1 unit: demo_map_matches part 261 of 270 */
/* US 0x80090D88: pickup object message dispatcher; message 2 calls the INIT overlay. */
#ifdef SF_PS1_MATCHING
void sub_80090D88(void *event)
{
    typedef struct {
        uint8_t reserved_00[20];
        int32_t x, y, z;
    } PickupFrame;
    typedef struct {
        uint8_t reserved_00[10];
        uint8_t flags;
        uint8_t reserved_0b;
        PickupFrame *frame;
    } PickupAnimation;
    typedef struct {
        uint8_t reserved_00[268];
        SfOffset4 position;
    } PickupMovement;
    typedef struct {
        uint8_t flags;
        uint8_t use;
        int16_t id;
        uint32_t reserved_04;
        PickupAnimation *animation;
        PickupMovement *movement;
    } Pickup;
    typedef struct {
        int32_t model;
        uint8_t reserved_04[20];
        int32_t x, y, z;
        uint8_t reserved_24[16];
        Pickup *object;
        uint8_t reserved_38[20];
    } PickupRecord;
    typedef struct {
        uint8_t reserved_00[4];
        uint8_t *modelInfo;
        uint8_t reserved_08[12];
    } PickupModel;
    typedef struct {
        uint16_t type;
        uint16_t reserved_02;
        int32_t from;
        int32_t to;
        uint32_t *state;
    } PickupEvent;
    extern PickupRecord *pickupRecords __asm__("gameObjectsInfo");
    extern PickupModel *pickupModels __asm__("gameObjectsModelInfo");
    extern Pickup *pickupPlayer __asm__("gObjPlayer");
    extern int32_t CobjAddBulletCollisionBoxGobj(void *, uint8_t, int32_t, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *);
    extern void PickupObjectAddUseMsgs(uint8_t *, uint32_t);
    extern void PickupRemoveUseMsg(int16_t);
    extern uint8_t PickupObjectTake(uint8_t);
    extern void sub_80090CDC(int32_t);
    extern void SfOvlEntry_80150148(Pickup *);
    PickupEvent *message = event;
    Pickup *object = pickupRecords[message->to].object;
#define PICKUP_HAS_MODEL (*pickupModels[pickupRecords[message->to].model].modelInfo != 0)

    switch (message->type) {
    case 6:
        if (PICKUP_HAS_MODEL) {
            CobjAddBulletCollisionBoxGobj(object, 1, 0, 0);
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 0);
        }
        break;
    case 5:
        if (PICKUP_HAS_MODEL) {
            CobjRemoveBulletCollisionBoxGobj(object);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
        }
        break;
    case 18:
        if (!(object->flags & 0x20)) {
            struct { int32_t x, y, z; } position;
            SfOffset4 playerPosition;
            if (PICKUP_HAS_MODEL) {
                position.x = object->animation->frame->x;
                position.y = object->animation->frame->y;
                position.z = object->animation->frame->z;
                position.y = -position.y;
            } else {
                PickupRecord *record = (PickupRecord *)((uint32_t)object->id * sizeof(PickupRecord)
                                                       + (uintptr_t)pickupRecords);
                position.x = record->x;
                position.y = record->y;
                position.z = record->z;
            }
            playerPosition = pickupPlayer->movement->position;
            SysPostMessage(position.y < (int32_t)playerPosition.word[1] + 105 ? 22 : 23,
                           4, object->id, gPlayerOffset, 0, 0, 0, 0);
            PickupObjectAddUseMsgs((uint8_t *)object, object->use);
        }
        break;
    case 19:
        if (!(object->flags & 0x20)) {
            PickupRemoveUseMsg(object->id);
            SysPostMessage(25, 4, object->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 22:
    case 23:
    case 39:
        if (!(object->flags & 0x20) && message->from == gPlayerOffset && PickupObjectTake(1)) {
            sub_80090CDC(message->type != 23 ? 36 : 65);
        }
        break;
    case 41:
        *message->state = object->flags;
        break;
    case 42:
        object->flags = *message->state;
        if ((object->flags & 0x20) && PICKUP_HAS_MODEL && (object->animation->flags & 8))
            EGSAnimShowDetailDef((SfAnimDetail *)object->animation);
        break;
    case 2:
        SfOvlEntry_80150148(object);
        break;
    }
#undef PICKUP_HAS_MODEL
}
#endif


/* SF1 unit: egs_misc_b part 8 of 28 */
void iSwitchReactivate(SfSwitch *sw)
{
    if (sw != 0 && (sw->flags & 0x40)) {
        sw->flags &= ~0x20;
        PickupAddUseMsg(sw->id, 4);
        SysPostMessage(20, 3, sw->id, gPlayerOffset, 0, 0, 0, 0);
    }
}


/* SF1 unit: demo_map_matches part 106 of 270 */
/* 0x80091AEC: ObjectBombDamagedCallback (prototype SIPHON.MAP name ObjectBombDamagedCallback; kept as ObjectBombDamagedCallback because the PARK2 overlay binding declares a different return type). Bomb damaged callback: on the first hit of a model-type-46 bomb object it sets the bomb flag and plays XA 106 through SysPlayXA. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectBombDamagedCallback(int16_t id)
{
    typedef struct SfQrObject {
        uint8_t flags_00;
        uint8_t flags_01;
    } SfQrObject;
    typedef struct SfQrRecord {
        int32_t definition_00;
        uint8_t pad04[48];
        SfQrObject *object_34;
        uint8_t pad38[20];
    } SfQrRecord;
    typedef struct SfQrModel {
        int16_t type_00;
        uint8_t pad02[18];
    } SfQrModel;
    extern SfQrRecord *gameObjectsInfoWords;
    extern SfQrModel *gameObjectsModelInfoWords;
    extern uint8_t SfByte_80116844;
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);

    if (!SfByte_80116844 && !(gameObjectsInfoWords[id].object_34->flags_01 & 0x80) && id != 666
        && gameObjectsModelInfoWords[gameObjectsInfoWords[id].definition_00].type_00 == 46) {
        SfByte_80116844 = 1;
        SysPlayXA(106, 0, 1);
    }
}
#endif

/* 0x80091B9C: ObjectBombDeath (prototype SIPHON.MAP name ObjectBombDeath; already bound under this name for its callers). Bomb death: latches the death XA once, marks the bomb as detonated, posts the level failure through sub_80017970 once, then kills everyone around the player through DamageKillAllPeople (message 18). DamageKillAllPeople (retail 0x8006A398) is the prototype and demo SIPHON.MAP name of the call target: the prototype ObjectBombDeath makes the same call with 0x12, and the routine follows a DamageDestroyImmediately-sized span as in both MAPs. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectBombDeath(int32_t reason, int32_t xa, int32_t secondary, int32_t id)
{
    extern uint8_t SfByte_80116848;
    extern uint8_t SfByte_80116960;
    extern int32_t SfWord_80116B4C;
    extern uint8_t SfByte_80116B24;
    extern int32_t gPlayerOffset;
    extern void sub_80017970(int16_t objective, int32_t message, int32_t mode);
    extern void DamageKillAllPeople(int32_t object, int32_t message);

    if (!SfByte_80116848) {
        SfWord_80116B4C = xa;
        SfByte_80116848 = 1;
        xa = -1;
    } else {
        xa = -1;
    }
    SfByte_80116960 = 1;
    if (!SfByte_80116B24) {
        SfByte_80116B24 = 1;
        sub_80017970((int16_t)reason, xa, (uint8_t)secondary);
    }
    DamageKillAllPeople(gPlayerOffset, 18);
}
#endif


