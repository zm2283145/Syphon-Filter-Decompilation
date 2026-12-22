/* SF1 unit: overlay_cave */
/* Authored CAVE overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_cave.h"

#ifdef SF_PS1_MATCHING
void CaveStopSongs24_9_12(void)
{
    SysStopSong(0, 24);
    SysStopSong(0, 9);
    SysStopSong(0, 12);
}

void *CaveApplyClass111(void *object, uint32 mode)
{
    void *found = iObjectFindNearbyLight(object, 111);
    if (found != 0)
        ObjectLightSetAlive(found, object, mode & 255);
    return found;
}

sint32 CaveReturnMinus1A(void)
{
    return -1;
}

uint32 CaveGetStateWord(void)
{
    return CaveStateWord;
}

void CaveStopSong12(void)
{
    SysStopSong(0, 12);
}

void CaveNoOp(void)
{
}

uint32 CaveElevatorMessage(sint32 entity, sint16 action)
{
    uint32 msg = 0;
    if (action == 4)
        msg = gElevatorCallSwitchMsg;
    return msg;
}

void CavePostObjectMessage24(void)
{
    ObjectRefMultiSYSPOSTMSG0(CaveObjectRef, 24, 3);
}

void CaveCheckObjectiveFailed(void)
{
    if (gObjectives == 0 || !(gObjectives->flags_10 & 2))
        LevelMissionFailed(2, 84, 0);
}

sint32 CaveObjectiveOpen(void)
{
    sint32 result = 0;
    if (!gMissionFailed) {
        if (gObjectives == 0 || !(gObjectives->flags_10 & 1))
            result = 1;
    }
    return result;
}

void CaveStopSongs9_12(void)
{
    SysStopSong(0, 9);
    SysStopSong(0, 12);
}

sint32 CaveReturnMinus1B(void)
{
    return -1;
}

uint32 CaveActionMessage(sint32 entity, sint16 action)
{
    if (action == 5)
        return CaveActionMsg;
    return gObjectivesIncompleteMsg;
}
void CavePlaySong12A(void)
{
    SysPlaySong(0, 12, 0, 0);
}

void CavePlaySong12B(void)
{
    SysPlaySong(0, 12, 0, 0);
}

void CaveQueueXATimers(void)
{
    SysExeTickQueueTimer(CaveTimerCallback, 1200, 0);
    SysExeTickQueueTimer(sub_8006C2E4, 960, CaveXATimerArg);
}
sint32 CaveLinkedObjectActive(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint16 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = ((SfCaveGobjSub *)((SfCaveGobj *)objects[link].gobj_34)->sub_18)->value_08 > 0;
    return result;
}

sint32 CaveLinkedObjectiveOpen(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint32 result = 1;
    if (objects[index].link_30 != -1) {
        if (gObjectives == 0 || !(gObjectives->flags_10 & 1))
            result = 0;
    }
    return result;
}
void CaveDisableObject(SfCaveObject *object)
{
    object->flags_00 &= ~0x48;
    sub_8002BA08(object, 0);
    ((SfCaveGobjSub *)object->sub_18)->value_08 = -1;
    object->flags_23 |= 2;
}

sint32 CaveNpcStartMovie(sint16 entity)
{
    if (!gMissionFailed) {
        sub_8004024C();
        ObjectDoMovieEx(CaveNpcMovie, 45, entity, entity);
    }
    return 0;
}
#else
typedef int sf_overlay_cave_ps1_only;
#endif

/* SF1 unit: overlay_cave_counterparts */
/* CAVE.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_cave.h"

#ifdef SF_PS1_MATCHING
/* CAVE 0x80148D5C; movie completion callback installed at 0x80149204. */
void CaveHandleObjectTransition(int16_t id)
{
    typedef struct {
        uint8_t opaque00[35];
        uint8_t flags;
    } Runtime;
    typedef struct {
        int32_t definition;
        uint8_t opaque04[48];
        Runtime *runtime;
        uint8_t opaque38[20];
    } Record;
    typedef struct {
        int16_t type;
        uint8_t opaque02[18];
    } Definition;
    typedef struct {
        uint8_t opaque00[36];
        uint32_t flags;
    } Objectives;
    extern Record *sf_cave_transition_records;
    extern Definition *sf_cave_transition_definitions;
    extern Objectives *sf_cave_transition_objectives;
    extern int16_t sf_cave_transition_guard;
    extern uint8_t sf_cave_transition_active;
    extern char sf_cave_transition_sector[];
    extern char sf_cave_transition_next_text[];
    extern char *sf_cave_transition_text, *sf_cave_transition_hint;
    extern int32_t TerrainGetSectorIdByName(char *);
    extern void ObjectTeleportPlayer(int16_t, int32_t);
    extern void sf_cave_transition_timer(int32_t);
    extern void LevelObjectiveComplete(int16_t);
    extern void LevelObjectiveAdd(int32_t objective, int32_t quipFrom);
    extern uint16_t TextStatusMessage(char *, int32_t);
    extern void SysSoundSetChaseExciteLevel(int32_t);
    int32_t type = id == 666 ? 666 : sf_cave_transition_definitions[sf_cave_transition_records[id].definition].type;

    if (type == 34) {
        int32_t sector;
        sf_cave_transition_active = 0;
        sector = TerrainGetSectorIdByName(sf_cave_transition_sector);
        ObjectTeleportPlayer(id, sector);
        sf_cave_transition_timer(0);
        if (sf_cave_transition_objectives)
            sf_cave_transition_objectives->flags &= ~2u;
        LevelObjectiveComplete(0);
    } else {
        uint16_t message;
        sf_cave_transition_records[sf_cave_transition_guard].runtime->flags &= ~2u;
        LevelObjectiveAdd(2, -1);
        if (sf_cave_transition_objectives)
            sf_cave_transition_objectives->flags &= ~4u;
        LevelObjectiveComplete(1);
        sf_cave_transition_hint = sf_cave_transition_next_text;
        message = TextStatusMessage(sf_cave_transition_text, 0);
        if (message != 65535)
            TextStringMakeNoise(message, 1);
        SysSoundSetChaseExciteLevel(50);
    }
}

/* CAVE 0x80147060; authored name; prototype func_801417E8 (start a chain of falling objects). */
void CaveStartFallingChain(void *object)
{
    struct SfCvRuntime { uint8 opaque00; uint8 flags_01; sint16 id_02; sint32 tick_04; };
    struct SfCvObject { uint8 opaque00[48]; sint32 link_30; struct SfCvRuntime *gobj_34; uint8 opaque38[20]; };
    extern sint32 gExeTick;
    extern sint16 CaveFallingCount;
    extern uint8 CaveFallingShake[];
    extern sint32 PathGetVelocity(struct SfCvRuntime *rt);
    extern void GameCameraShakeStart(sint32 a, sint32 ticks, sint32 b, void *shake, sint32 c, sint32 d);
    struct SfCvRuntime *rt = (struct SfCvRuntime *)object;
    struct SfCvRuntime *first;
    sint32 next;
    sint32 tick;
    sint32 delay;

    tick = gExeTick;
    rt->tick_04 = tick;
    SysPlaySong(0, 0x18, (sint32)rt, 0);
    SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
    first = rt;
    while ((next = ((struct SfCvObject *)gameObjectsInfo)[rt->id_02].link_30) != -1) {
        rt = ((struct SfCvObject *)gameObjectsInfo)[next].gobj_34;
        if (rt->flags_01 & 0x80) {
            delay = PathGetVelocity(rt);
        } else {
            delay = 10;
        }
        tick += delay;
        rt->tick_04 = tick;
        CaveFallingCount++;
        SysPostMessage(10, 4, first->id_02, next, 0, 0, 0, 0);
    }
    GameCameraShakeStart(0, tick - gExeTick + CaveFallingCount, 1, CaveFallingShake, 0, 0);
}

/* CAVE 0x801476DC; authored name; prototype func_80141C68 (switch/elevator message text). */
uint32 CaveSwitchMessage(sint16 id, sint16 kind)
{
    extern uint32 sf_cave_msg_80149CD8;
    extern uint32 sf_cave_gElevatorCallSwitchMsg;
    extern uint32 sf_cave_msg_80149CD0;
    extern uint32 sf_cave_msg_80149CCC;
    sint32 type;

    if (kind == 1) {
        return sf_cave_msg_80149CD8;
    }
    if (kind == 4) {
        type = id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666;
        if (type == 36 || type == 123) {
            return sf_cave_gElevatorCallSwitchMsg;
        }
        if (type == 28 || type == 122) {
            return sf_cave_msg_80149CD0;
        }
        return sf_cave_msg_80149CCC;
    }
    return 0;
}

/* CAVE 0x80147F58; authored name; prototype func_80142004 (activate burning objects and shake the camera). */
void CaveIgniteObjects(void)
{
    struct SfCvRuntime { uint8 opaque00[35]; uint8 flags_23; };
    extern sint32 sf_cave_gLevelGameObjCount;
    extern uint32 *sf_cave_gCamera_80115D84;
    extern uint32 sf_cave_shake_80149D88[];
    extern void sf_cave_GSActivateGameObject(struct SfCvRuntime *rt, uint32 camera, sint32 mode);
    extern void sf_cave_GameCameraShakeStart(sint32 a, sint32 b, sint32 c, uint32 *d, sint32 e, sint32 f);
    sint32 i;
    sint32 type;

    for (i = 0; i < sf_cave_gLevelGameObjCount; i++) {
        type = i != 666 ? gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00 : 666;
        if (type == 0x30) {
            ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 &= ~2;
            ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 |= 1;
            sf_cave_GSActivateGameObject((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34, *sf_cave_gCamera_80115D84, 0);
        }
        if (type == 0x36) {
            ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 |= 2;
        }
    }
    sf_cave_GameCameraShakeStart(0, 0x140, 1, sf_cave_shake_80149D88, 0, 0);
}

/* CAVE 0x80148730; authored name; prototype func_80142804 (player hits an object of class 108: XA once; retail track 0x27). */
void CaveHitXA(sint16 id, sint16 by)
{
    extern uint8 sf_cave_hit_xa_80149E64;

    if (by == gPlayerOffset && !sf_cave_hit_xa_80149E64 && id != 666
        && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 108) {
        sf_cave_hit_xa_80149E64 = 1;
        SysPlayXA(0x27, 0, 1);
    }
}

/* CAVE 0x801480D0; authored name; prototype func_8014217C (fade the fires and smoke of class 0x36 objects). */
void CaveFadeFires(sint32 unused)
{
    struct SfCvRuntime { uint8 opaque00[35]; uint8 flags_23; };
    extern sint32 sf_cave_gLevelGameObjCount;
    extern void sf_cave_LevelGetPathInfo(sint32 id, sint32 *start, sint32 *path);
    extern sint32 sf_cave_ParticleFireFade(sint16 id);
    extern sint32 sf_cave_ParticleSmokeFade(sint16 id);
    int i;
    int type;
    sint32 start;
    sint32 path;
    sint32 burning;

    for (i = 0; i < sf_cave_gLevelGameObjCount; i++) {
        type = i != 666 ? gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00 : 666;
        if (type == 0x36) {
            sf_cave_LevelGetPathInfo(i, &start, &path);
            if (start == 1) {
                burning = sf_cave_ParticleFireFade(i);
            } else {
                burning = sf_cave_ParticleSmokeFade(i);
            }
            if (burning == 0) {
                ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 |= 2;
            }
        }
    }
}

/* CAVE 0x80148588; prototype SIPHON.MAP name SiloMissileAction (missile climb: exhaust particles, thrust, then stop; retail clears 0x8011692C). */
void SiloMissileAction(void *object)
{
    struct SfCvVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfCvVec3 { sint32 vx; sint32 vy; sint32 vz; };
    struct SfCvFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfCvAnim { uint8 opaque00[12]; struct SfCvFrame *frame_0c; };
    struct SfCvMove { uint8 opaque00[112]; struct SfCvVec3 vel_70; };
    struct SfCvRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 unk_04; struct SfCvAnim *anim_08; struct SfCvMove *move_0c;
                         uint8 opaque10[19]; uint8 flags_23; };
    extern sint32 sf_cave_gExeTick_80116A88;
    extern uint8 sf_cave_gExploDir_8010B780[];
    extern struct SfCvVec3 sf_cave_missile_accel_80146F70;
    extern uint8 sf_cave_byte_8011692C;
    extern void sf_cave_ParticleExplosion(sint16 id, struct SfCvVec *pos, void *dir, sint32 size, sint32 arg4);
    extern void sf_cave_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
    extern void sf_cave_MovementRemoveGobj(struct SfCvRuntime *rt);
#define rt ((struct SfCvRuntime *)object)
    struct SfCvVec pos;

    pos.vx = rt->anim_08->frame_0c->x_14;
    pos.vy = rt->anim_08->frame_0c->y_18;
    pos.vz = rt->anim_08->frame_0c->z_1c;
    pos.vy = -pos.vy;
    if (!(sf_cave_gExeTick_80116A88 & 3)) {
        pos.vy -= 0x7A0;
        sf_cave_ParticleExplosion(rt->id_02, &pos, sf_cave_gExploDir_8010B780, 0x1000, 0);
        pos.vy -= 0x120;
        sf_cave_ParticleExplosion(rt->id_02, &pos, sf_cave_gExploDir_8010B780, 0x800, 0);
    }
    if (rt->unk_04 > pos.vy) {
        rt->move_0c->vel_70.vx += sf_cave_missile_accel_80146F70.vx;
        rt->move_0c->vel_70.vy += sf_cave_missile_accel_80146F70.vy;
        rt->move_0c->vel_70.vz += sf_cave_missile_accel_80146F70.vz;
        sf_cave_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
    } else {
        rt->flags_23 = (rt->flags_23 & ~4) | 2;
        rt->flags_00 &= ~8;
        sf_cave_MovementRemoveGobj(rt);
        SysStopSong(0, 0x18);
        sf_cave_byte_8011692C = 0;
    }
#undef rt
}

/* CAVE 0x80147668; authored name; adds objective 1 for unlinked objects, else objective 0. */
void CaveObjectiveTarget(sint16 id)
{
    extern void sf_cave_LevelObjectiveAdd(sint32 objective, sint32 arg);

    if (((SfOverlayObject76 *)gameObjectsInfo)[id].link_30 != -1) {
        sf_cave_LevelObjectiveAdd(0, id);
    } else {
        sf_cave_LevelObjectiveAdd(1, id);
    }
}

/* CAVE 0x80147AB8; authored name; fog zone: distance 8000 in zone 1, else the level fog. */
void CaveFogZone(sint16 id)
{
    struct SfCvLevData { uint8 opaque00; uint8 fogArg_01; sint16 fogDist_02; };
    extern struct SfCvLevData *sf_cave_gLevData_80116A60;

    if (((SfOverlayObject76 *)gameObjectsInfo)[id].mode_28 == 1) {
        EGSDisplaySetTerrainFog(8000, sf_cave_gLevData_80116A60->fogArg_01);
    } else {
        EGSDisplaySetTerrainFog(sf_cave_gLevData_80116A60->fogDist_02, sf_cave_gLevData_80116A60->fogArg_01);
    }
}

/* CAVE 0x80147D48; authored name; kills every visible NPC in state 2. */
void CaveKillVisibleNpcs(void)
{
    struct SfCvHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfCvRuntime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[20]; struct SfCvHealth *health_18; uint8 opaque1c[6]; uint8 npcState_22; };
    struct SfCvDisplayObj { uint8 opaque00[20]; uint16 idFlags_14; };
    struct SfCvNode { struct SfCvDisplayObj *data_00; uint8 opaque04[4]; struct SfCvNode *next_08; };
    struct SfCvDisplay { uint8 opaque00[140]; struct SfCvNode *objects_8c; };
    extern void *sf_cave_gCamera_80115D84;
    extern sint16 sf_cave_killer_80149E60;
    extern void sf_cave_CameraGetDisplay(void *camera, struct SfCvDisplay **display);
    extern void sf_cave_DamageGOBJ(sint32 a, sint16 by, sint16 id, sint16 amount, sint32 kind);
    struct SfCvDisplay *display;
    struct SfCvNode *node;
    struct SfCvRuntime *rt;
    uint16 flags;

    sf_cave_CameraGetDisplay(sf_cave_gCamera_80115D84, &display);
    for (node = display->objects_8c; node != 0; node = node->next_08) {
        flags = node->data_00->idFlags_14;
        if (flags & 0x2000) {
            rt = (struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[flags & 0x3FF].gobj_34;
            if (rt->npcState_22 == 2) {
                sf_cave_DamageGOBJ(-1, sf_cave_killer_80149E60, rt->id_02, rt->health_18->health_08, 0x11);
            }
        }
    }
}

/* CAVE 0x80147E68; authored name; missile failure: kills the player, fire wave, kills visible NPCs. */
void CaveKillPlayer(void)
{
    struct SfCvHealth { uint8 opaque00[6]; uint16 max_06; sint16 health_08; };
    struct SfCvRuntime { uint8 opaque00[24]; struct SfCvHealth *health_18; };
    extern struct SfCvRuntime *sf_cave_gObjPlayer_80116B9C;
    extern void sf_cave_DamageGOBJ(sint32 a, sint16 by, sint16 id, sint16 amount, sint32 kind);
    extern void sf_cave_ParticleFireWaveDeath(void);
    extern void sf_cave_CaveKillVisibleNpcs(void);
    struct SfCvHealth *health = sf_cave_gObjPlayer_80116B9C->health_18;

    gMissionFailed = 1;
    if (health->health_08 > 0) {
        sf_cave_DamageGOBJ(-1, gPlayerOffset, gPlayerOffset, health->max_06 + health->health_08, 0x11);
        sf_cave_ParticleFireWaveDeath();
        sf_cave_CaveKillVisibleNpcs();
    }
}

/* CAVE 0x80147294; authored name; counts silo charges: status text and camera shake on the first, stronger shake on the second, objective on the third. */
sint32 CaveSiloCharge(sint16 id)
{
    struct SfCvObject { uint8 opaque00[52]; void *gobj_34; uint8 opaque38[20]; };
    extern struct SfCvObject *sfCvInfo __asm__("gameObjectsInfo");
    extern uint8 sf_cave_charge_count_80149E44;
    extern uint32 sf_cave_msg_80149CDC;
    extern uint8 sf_cave_shake_80149DB0[];
    extern uint8 sf_cave_shake_80149D58[];
    extern uint8 sf_cave_shake_80149D68[];
    extern void sf_cave_CaveApplyClass111(void *rt, sint32 a);
    extern void sf_cave_TextStatusMessage(uint32 msg, sint32 a);
    extern void sf_cave_GameCameraShakeStart(void *camera, sint32 ticks, sint32 b, void *shake, sint32 c, sint32 d);
    extern void sf_cave_SysPlaySong(sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_cave_GameCameraShakeModifyMagnitude(void *camera, void *shake);
    extern void sf_cave_sub_80017698(sint32 a);

    sf_cave_charge_count_80149E44++;
    sf_cave_CaveApplyClass111(sfCvInfo[id].gobj_34, 0);
    switch (sf_cave_charge_count_80149E44) {
    case 1:
        sf_cave_TextStatusMessage(sf_cave_msg_80149CDC, 0);
        sf_cave_GameCameraShakeStart(sf_cave_shake_80149DB0, -1, 1, sf_cave_shake_80149D58, 0, 0);
        sf_cave_SysPlaySong(0, 0x18, 0, 0);
        break;
    case 2:
        sf_cave_TextStatusMessage(sf_cave_msg_80149CDC, 0);
        sf_cave_GameCameraShakeModifyMagnitude(sf_cave_shake_80149DB0, sf_cave_shake_80149D68);
        break;
    case 3:
        sf_cave_sub_80017698(0);
        break;
    }
    return 0;
}

/* CAVE 0x801487E4; authored name; class 108 object destroyed: disables the linked object, stops XA, big explosion, kills the player and queues the timer callback. */
void CaveSiloDestroyed(sint16 id)
{
    struct SfCvObject { sint32 model_00; uint8 opaque04[44]; sint32 link_30; void *gobj_34; uint8 opaque38[20]; };
    struct SfCvModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfCvObject *sfCvInfo __asm__("gameObjectsInfo");
    extern struct SfCvModel *sf_cave_models_80116B98;
    extern sint16 sf_cave_npc_id2_80116B00;
    extern uint8 sf_cave_byte_80116960;
    extern sint32 sf_cave_killer_id_80149E60;
    extern void sf_cave_sub_80017698(sint32 a);
    extern void sf_cave_sub_80017970(sint32 a, sint32 b, sint32 c);
    extern void sf_cave_CaveDisableObject(void *rt);
    extern uint8 sf_cave_SysSoundIsXAPlaying(void);
    extern void sf_cave_sub_8006C7CC(void);
    extern void sf_cave_ObjectBigExplosionFX(sint16 id, void *pos, sint32 a, sint32 b, sint32 c);
    extern void sf_cave_CaveKillPlayer();
    extern void sf_cave_SysExeTickQueueTimer(void (*cb)(), sint32 ticks, sint32 arg);
    extern void sf_cave_CaveTimerCallback();
    sint32 ref;
    sint32 pos[4];

    if (id == sf_cave_npc_id2_80116B00 && !sf_cave_byte_80116960) {
        sf_cave_sub_80017698(0);
        return;
    }
    if (id == 666 || sf_cave_models_80116B98[sfCvInfo[id].model_00].type_00 != 108) {
        return;
    }
    sf_cave_byte_80116960 = 1;
    sf_cave_sub_80017970(0, -1, 0);
    ref = sfCvInfo[sf_cave_killer_id_80149E60].link_30;
    if (ref != -1) {
        sf_cave_CaveDisableObject(sfCvInfo[ref].gobj_34);
    }
    if (sf_cave_SysSoundIsXAPlaying()) {
        sf_cave_sub_8006C7CC();
    }
    sf_cave_ObjectBigExplosionFX(id, pos, 0x1000, 5, 10);
    sf_cave_CaveKillPlayer(0);
    sf_cave_SysExeTickQueueTimer(sf_cave_CaveTimerCallback, 0, 0);
}

/* CAVE 0x80148F0C; authored name; use-text callback: linked class 11 object text, else fixed messages for kinds 1 and 3. */
uint32 CaveUseText(sint16 id, sint16 kind)
{
    struct SfCvObject { sint32 model_00; uint8 opaque04[44]; sint32 link_30; uint8 opaque34[24]; };
    struct SfCvModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfCvObject *sfCvInfo __asm__("gameObjectsInfo");
    extern struct SfCvModel *sf_cave_models_80116B98;
    extern uint32 sf_cave_text_80116308;
    extern uint32 sf_cave_msg_80149CE8;
    extern uint32 sf_cave_msg_80149CE4;
    sint32 ref;
    sint32 type;

    if (kind == 4) {
        ref = sfCvInfo[id].link_30;
        type = ref == -1 ? -1 : (ref == 666 ? 666 : sf_cave_models_80116B98[sfCvInfo[ref].model_00].type_00);
        return type == 11 ? sf_cave_text_80116308 : 0;
    }
    if (kind == 1) {
        return sf_cave_msg_80149CE8;
    }
    return kind == 3 ? sf_cave_msg_80149CE4 : 0;
}

/* CAVE 0x80148A18; authored name; silo activation (two object messages, objective bit, tick timers) guarded by the level flag at 0x80116B24. */
void CaveSiloActivate(sint16 id)
{
    struct SfCaObjective { uint8 opaque00[16]; uint32 flags_10; uint8 opaque14[4]; uint32 flags_18; };
    extern struct SfCaObjective *sf_cave_objective_8011699C;
    extern uint8 sf_cave_flag_80116B24;
    extern sint32 sf_cave_msg_80149E50;
    extern sint32 sf_cave_msg_80149E5C;
    extern void sf_cave_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_cave_SysExeTickQueueTimer(void (*cb)(), sint32 a, sint32 b);
    extern void sf_cave_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_cave_func_8006C2E4();
    extern void sf_cave_func_8006C7CC(void);
    extern void sf_cave_func_801481F4();

    if (sf_cave_flag_80116B24 == 0) {
        sf_cave_SysPostMessage(27, 5, id, sf_cave_msg_80149E5C, 0, 0, 0, 0);
        if (sf_cave_objective_8011699C != 0) {
            if (!(sf_cave_objective_8011699C->flags_18 & 1)) {
                sf_cave_LevelObjectiveAdd(0, -1);
            }
            sf_cave_objective_8011699C->flags_10 |= 1;
        }
        sf_cave_SysPostMessage(18, 5, id, sf_cave_msg_80149E50, 0, 0, 0, 0);
        sf_cave_SysExeTickQueueTimer(sf_cave_func_801481F4, 0, 0);
        sf_cave_SysExeTickQueueTimer(sf_cave_func_8006C2E4, 0, 0);
        sf_cave_func_8006C7CC();
    }
}

/* CAVE 0x80148B8C; authored name; use handler for two switch objects (0x80149E50 starts a movie, 0x80149E54 queues a timer and posts messages), otherwise clears info bit 0x20 or forwards the use to the linked ref. */
void CaveUseSwitchPair(sint16 id)
{
    struct SfCbObjective { uint8 opaque00[16]; uint32 flags_10; };
    struct SfCbInfo { uint8 opaque00[36]; uint16 flags_24; uint8 opaque26[10]; sint32 ref_30; uint8 opaque34[24]; };
    extern struct SfCbObjective *sf_cave_objective_8011699C;
    extern uint8 sf_cave_flag_80116B24;
    extern sint32 sf_cave_id_80149E50;
    extern sint32 sf_cave_id_80149E54;
    extern sint32 sf_cave_id_80149E58;
    extern uint8 sf_cave_flag_80149E6C;
    extern struct SfCbInfo *sf_cave_info_80115CCC;
    extern char sf_cave_str_80146FB0[];
    extern char sf_cave_str_80146FB8[];
    extern void sf_cave_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_cave_SysExeTickQueueTimer(void (*cb)(), sint32 a, sint32 b);
    extern void sf_cave_func_8002A2A0(char *name, sint32 a, sint32 b, sint32 c);
    extern void sf_cave_func_8002CFAC(sint32 id, sint32 v);
    extern sint32 sf_cave_func_80082044(char *name);
    extern void sf_cave_func_80147D48(void);
    extern void sf_cave_func_80147E68();
    sint32 ref;
    struct SfCbInfo *info;    if (id == sf_cave_id_80149E50) {
        if (sf_cave_flag_80116B24 == 0 && sf_cave_objective_8011699C != 0 && (sf_cave_objective_8011699C->flags_10 & 1)) {
            sf_cave_flag_80149E6C = 1;
            sf_cave_func_8002A2A0(sf_cave_str_80146FB0, 45, id, id);
        } else {
            info = &sf_cave_info_80115CCC[id];
            info->flags_24 &= ~0x20;
        }
    } else if (id == sf_cave_id_80149E54) {
        if (sf_cave_flag_80116B24 == 0 && sf_cave_objective_8011699C != 0 && (sf_cave_objective_8011699C->flags_10 & 1)) {
            sf_cave_SysExeTickQueueTimer(sf_cave_func_80147E68, 0, 0);
            sf_cave_func_8002CFAC(id, sf_cave_func_80082044(sf_cave_str_80146FB8));
            sf_cave_func_80147D48();
            sf_cave_SysPostMessage(18, 3, sf_cave_id_80149E58, sf_cave_id_80149E58, 0, 0, 0, 0);
        } else {
            info = &sf_cave_info_80115CCC[id];
            info->flags_24 &= ~0x20;
        }
    } else {
        ref = sf_cave_info_80115CCC[id].ref_30;
        if (ref != -1) {
            sf_cave_SysPostMessage(24, 3, id, ref, 0, 0, 0, 0);
        }
    }
}

/* CAVE 0x801473BC; authored name; retail counterpart of prototype func_80141A48 (UnfilteredSyphon), extended with a type-12 linked-object path guarded by 0x80149E4C. */
sint32 CaveUseLinkedTrigger(sint16 id)
{
    struct SfCdAnim { uint8 opaque00[6]; uint16 h_06; uint16 h_08; };
    struct SfCdObj { uint8 opaque00[24]; struct SfCdAnim *anim_18; uint8 opaque1C[7]; uint8 flags_23; };
    struct SfCdRt { uint8 opaque00[2]; sint16 id_02; };
    struct SfCdInfo { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfCdRt *rt_34; uint8 opaque38[20]; };
    struct SfCdModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfCdInfo *sf_cave_info_80115CCC;
    extern struct SfCdModel *sf_cave_models_80116B98;
    extern sint32 sf_cave_word_80149CD4;
    extern uint8 sf_cave_flag_80149E48;
    extern uint8 sf_cave_flag_80149E4C;
    extern void sf_cave_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_cave_func_80017C24(sint32 a);
    extern void sf_cave_func_80085D04(sint32 a, sint32 b);
    extern struct SfCdObj *sf_cave_func_80147238(struct SfCdRt *rt, sint32 a);
    struct SfCdRt *rt;
    struct SfCdObj *obj;
    sint32 type;
    sint32 ref;

    if (id != 666) {
        type = sf_cave_models_80116B98[sf_cave_info_80115CCC[id].model_00].type_00;
    } else {
        type = 666;
    }
    if (type == 29 || type == 124) {
        ref = sf_cave_info_80115CCC[id].ref_30;
        rt = sf_cave_info_80115CCC[ref].rt_34;
        sf_cave_SysPostMessage(27, 3, id, rt->id_02, 0, 0, 0, 0);
        sf_cave_flag_80149E48 = 1;
        obj = sf_cave_func_80147238(rt, 1);
        if (obj != 0) {
            obj->flags_23 &= ~2;
            obj->anim_18->h_08 = obj->anim_18->h_06;
        }
        sf_cave_func_80017C24(0);
        return 0;
    }
    ref = sf_cave_info_80115CCC[id].ref_30;
    rt = sf_cave_info_80115CCC[ref].rt_34;
    if (sf_cave_flag_80149E4C == 0 && ref != 666 && sf_cave_models_80116B98[sf_cave_info_80115CCC[ref].model_00].type_00 == 12) {
        sf_cave_flag_80149E4C = 1;
        sf_cave_func_80085D04(sf_cave_word_80149CD4, 0);
        sf_cave_SysPostMessage(27, 3, id, rt->id_02, 0, 0, 0, 0);
    }
    return 3;
}

/* CAVE 0x80147B68; authored name; level setup that installs the CAVE song/fog/elevator callbacks and selects the active type-115 fog zone. */
void CaveLevelSetup(sint32 mode)
{
    struct SfClInfo { sint32 model_00; uint8 opaque04[32]; uint16 flags_24; uint8 opaque26[2]; sint32 w_28; uint8 opaque2C[32]; };
    struct SfClModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfClInfo *sf_cave_info_80115CCC;
    extern struct SfClModel *sf_cave_models_80116B98;
    extern sint32 sf_cave_count_80116A5C;
    extern sint16 sf_cave_state_80116A20;
    extern void (*sf_cave_cb_80115C80)();
    extern sint16 sf_cave_h_80149E38;
    extern sint16 sf_cave_h_80149E3C;
    extern sint32 sf_cave_data_80149D08;
    extern void sf_cave_func_80092308(void *a, sint32 b);
    extern void sf_cave_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_cave_func_8001746C(void (*cb)());
    extern void sf_cave_func_8002D2E8(void (*cb)());
    extern void sf_cave_func_80024278(void (*cb)());
    extern void sf_cave_func_8008BE90(void (*cb)());
    extern void sf_cave_func_8002D2F8(sint32 id, sint32 type);
    extern void sf_cave_song_801471D0();
    extern void sf_cave_stop_80147A94();
    extern void sf_cave_fog_80147AB8(sint16 id, sint32 type);
    extern void sf_cave_noop_80147B3C();
    extern void sf_cave_elev_80147B44();
    sint32 i;
    sint32 type;
    sint32 on;
    sint32 off;
    sint32 id;
    struct SfClInfo *info;

    on = -1;
    off = -1;
    sf_cave_h_80149E38 = 1;
    sf_cave_h_80149E3C = 0;
    sf_cave_func_80092308(&sf_cave_data_80149D08, 0);
    sf_cave_LevelObjectiveAdd(2, -1);
    if (mode == 3) {
        sf_cave_song_801471D0();
    } else {
        sf_cave_cb_80115C80 = sf_cave_song_801471D0;
    }
    sf_cave_func_8001746C(sf_cave_stop_80147A94);
    sf_cave_func_8002D2E8(sf_cave_fog_80147AB8);
    sf_cave_func_80024278(sf_cave_noop_80147B3C);
    sf_cave_func_8008BE90(sf_cave_elev_80147B44);
    for (i = 0; i < sf_cave_count_80116A5C; i++) {
        if (i != 666) {
            type = sf_cave_models_80116B98[sf_cave_info_80115CCC[i].model_00].type_00;
        } else {
            type = 666;
        }
        if (type == 115) {
            if (sf_cave_info_80115CCC[i].w_28 == 1) {
                on = i;
            } else {
                off = i;
            }
        }
    }
    if (on != -1 && off != -1) {
        info = &sf_cave_info_80115CCC[(sint16)off];
        if (!(info->flags_24 & 0x20)) {
            id = on;
        } else {
            id = off;
        }

        sf_cave_func_8002D2F8(id, 115);
        sf_cave_fog_80147AB8(id, 115);
    }
    sf_cave_state_80116A20 = 11;
}

/* CAVE 0x801477BC; authored name; CAVE level init: fog setup, counter reset, callback installation and per-object state for types 4, 28 and 12. */
void CaveLevelInit(sint32 mode)
{
    struct SfCiRt { uint8 flags_00; };
    struct SfCiFog { uint8 opaque00[8]; uint8 b_08; uint8 b_09; };
    struct SfCiObjective { uint8 opaque00[24]; sint32 w_18; };
    struct SfCiInfo { sint32 model_00; uint8 opaque04[48]; struct SfCiRt *rt_34; uint8 opaque38[20]; };
    struct SfCiModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfCiInfo *sf_cave_info_80115CCC;
    extern struct SfCiModel *sf_cave_models_80116B98;
    extern sint32 sf_cave_count_80116A5C;
    extern sint16 sf_cave_state_80116A20;
    extern void (*sf_cave_cb_80115C80)();
    extern struct SfCiObjective *sf_cave_objective_8011699C;
    extern sint16 sf_cave_h_80149E38;
    extern sint16 sf_cave_h_80149E3C;
    extern uint8 sf_cave_b_80149E40;
    extern uint8 sf_cave_b_80149E44;
    extern uint8 sf_cave_b_80149E48;
    extern uint8 sf_cave_b_80149E4C;
    extern sint32 sf_cave_data_80149CEC;
    extern sint32 sf_cave_data_80149CF0;
    extern sint32 sf_cave_data_80149D08;
    extern struct SfCiFog *sf_cave_func_800CC7C4(void *a, void *b, sint32 c, sint32 d, sint32 e);
    extern void sf_cave_func_80092308(void *a, sint32 b);
    extern void sf_cave_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_cave_func_8001746C(void (*cb)());
    extern void sf_cave_func_8008DE18(void (*cb)());
    extern void sf_cave_UseSetSwitchCallback(void (*cb)());
    extern void sf_cave_func_8002D2C8(void (*cb)());
    extern void sf_cave_func_8002D2D8(void (*cb)());
    extern void sf_cave_func_8002D56C(void (*cb)());
    extern void sf_cave_func_8008BE80(void (*cb)());
    extern void sf_cave_func_8008BE90(void (*cb)());
    extern void sf_cave_apply_80147238(struct SfCiRt *rt, sint32 mode);
    extern void sf_cave_song_801471D0();
    extern void sf_cave_cb_801471FC();
    extern void sf_cave_cb_80147294();
    extern void sf_cave_cb_801473BC();
    extern void sf_cave_cb_801475F0();
    extern void sf_cave_cb_80147668();
    extern void sf_cave_cb_801476C4();
    extern void sf_cave_cb_801476CC();
    extern void sf_cave_cb_801476DC();
    struct SfCiFog *fog;
    struct SfCiRt *rt;
    sint32 i;
    sint32 type;

    fog = sf_cave_func_800CC7C4(&sf_cave_data_80149CEC, &sf_cave_data_80149CF0, 6, 3, 0);
    fog->b_08 = fog->b_09 = 16;
    sf_cave_b_80149E40 = 0;
    sf_cave_b_80149E44 = 0;
    sf_cave_h_80149E38 = 1;
    sf_cave_h_80149E3C = 0;
    sf_cave_b_80149E48 = 0;
    sf_cave_b_80149E4C = 0;
    sf_cave_func_80092308(&sf_cave_data_80149D08, 0);
    if (sf_cave_objective_8011699C->w_18 == 0) {
        sf_cave_LevelObjectiveAdd(2, -1);
    }
    if (mode == 3) {
        sf_cave_song_801471D0();
    } else {
        sf_cave_cb_80115C80 = sf_cave_song_801471D0;
    }
    sf_cave_func_8001746C(sf_cave_cb_801471FC);
    sf_cave_func_8008DE18(sf_cave_cb_80147294);
    sf_cave_UseSetSwitchCallback(sf_cave_cb_801473BC);
    sf_cave_func_8002D2C8(sf_cave_cb_801475F0);
    sf_cave_func_8002D2D8(sf_cave_cb_80147668);
    sf_cave_func_8002D56C(sf_cave_cb_801476C4);
    sf_cave_func_8008BE80(sf_cave_cb_801476CC);
    sf_cave_func_8008BE90(sf_cave_cb_801476DC);
    for (i = 0; i < sf_cave_count_80116A5C; i++) {
        rt = sf_cave_info_80115CCC[i].rt_34;
        if (i != 666) {
            type = sf_cave_models_80116B98[sf_cave_info_80115CCC[i].model_00].type_00;
        } else {
            type = 666;
        }
        if (type == 4) {
            sf_cave_b_80149E40++;
            sf_cave_apply_80147238(rt, !(rt->flags_00 & 0x20));
            if (rt->flags_00 & 0x20) {
                sf_cave_b_80149E44++;
            }
        } else if (type == 28) {
            sf_cave_apply_80147238(rt, !(rt->flags_00 & 0x10));
            sf_cave_b_80149E48 = !(rt->flags_00 & 0x10);
        } else if (type == 12) {
            sf_cave_b_80149E4C = !(rt->flags_00 & 0x10);
        }
    }
    sf_cave_state_80116A20 = 11;
}

/* CAVE 0x8014960C; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); falling-rock message handler (jump table 0x80146FBC in D_CAVE_80146FB8); retail plays the landing sound through SysPlaySong and damages the player through 0x8006A330. */
void FALLINGObjDispatch(void *message)
{
    struct SfCvfVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfCvfMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; };
    struct SfCvfFrame { uint8 opaque00[20]; struct SfCvfVec pos_14; };
    struct SfCvfAnim { uint8 opaque00[9]; uint8 rate_09; uint8 opaque0a[2]; struct SfCvfFrame *frame_0c; };
    struct SfCvfHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfCvfMove { uint8 opaque00[4]; sint32 pos_y_04; uint8 opaque08[24]; struct SfCvfVec vel_20; uint8 opaque2c[213]; uint8 unk_101;
        uint8 opaque102[6]; uint8 unk_108; uint8 opaque109[35]; sint32 unk_12c; uint8 opaque130[100]; uint32 flags_194; };
    struct SfCvfGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint32 unk_04; struct SfCvfAnim *anim_08; struct SfCvfMove *move_0c;
        uint8 opaque10[8]; struct SfCvfHealth *health_18; uint8 opaque1c[6]; uint8 unk_22; };
    struct SfCvfObj { uint8 opaque00[48]; sint32 ref_30; struct SfCvfGobj *runtime_34; uint8 opaque38[20]; };
    extern struct SfCvfObj *sf_cvfall_info;
    extern uint32 sf_cvfall_tick_80116A88;
    extern struct SfCvfGobj *sf_cvfall_player_80116B9C;
    extern uint8 sf_cvfall_explodir_8010B780[];
    extern uint8 sf_cvfall_shake_80149DF4[];
    extern uint8 sf_cvfall_shakeparm_80149D68[];
    extern sint16 sf_cvfall_total_80149E38;
    extern sint16 sf_cvfall_count_80149E3C;
    extern void sf_cvfall_PathGetPoint(struct SfCvfGobj *gobj, sint32 index, struct SfCvfVec *out);
    extern void sf_cvfall_MovementAddGobj(struct SfCvfGobj *gobj);
    extern void sf_cvfall_SysSetSongVolPan(sint32 a, sint32 song, struct SfCvfGobj *gobj, sint32 b, sint32 c);
    extern void sf_cvfall_MovementRemoveGobj(struct SfCvfGobj *gobj);
    extern void sf_cvfall_PathSetPositionToPoint(struct SfCvfGobj *gobj, sint32 index);
    extern void sf_cvfall_SysPlaySong(sint32 a, sint32 b, struct SfCvfGobj *gobj, sint32 c);
    extern void sf_cvfall_ParticleSmoke(sint32 a, struct SfCvfVec *pos, void *dir, sint32 b, sint32 c);
    extern void sf_cvfall_GameCameraShakeStop(void *shake);
    extern void sf_cvfall_SysStopSong(sint32 a, sint32 song);
    extern void sf_cvfall_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_cvfall_GameCameraShakeStart(void *shake, sint32 a, sint32 b, void *parm, sint32 c, sint32 d);
    extern sint32 sf_cvfall_PathGetVelocity(struct SfCvfGobj *gobj);
    extern void sf_cvfall_StartFallingChain(struct SfCvfGobj *gobj);
    extern void sf_cvfall_SysExeTickQueueTimer(void (*cb)(struct SfCvfGobj *), sint32 ticks, struct SfCvfGobj *arg);
    extern void sf_cvfall_crush_8006A330(struct SfCvfGobj *victim, struct SfCvfGobj *by, sint32 fx);
    extern void sf_cvfall_CobjAddBulletCollisionBoxGobj(struct SfCvfGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_cvfall_CobjAddCollisionBoxGobj(struct SfCvfGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_cvfall_CobjRemoveBulletCollisionBoxGobj(struct SfCvfGobj *gobj);
    extern void sf_cvfall_CobjRemoveCollisionBoxGobj(struct SfCvfGobj *gobj);
    extern void sf_cvfall_MovementGobjInit(struct SfCvfGobj *gobj, sint32 a, struct SfCvfVec *pos, sint32 c, sint32 d);
    extern void sf_cvfall_PhysicsGobjBasicInit(struct SfCvfGobj *gobj, sint32 a, sint32 b);
    extern void sf_cvfall_CollisionGobjBasicInit(struct SfCvfGobj *gobj, sint32 y, sint32 a, sint32 b, sint32 c, sint32 d);
    extern sint32 sf_cvfall_PathGetNumPoints(struct SfCvfGobj *gobj);
    extern void sf_cvfall_EGSFrameSetPosition(struct SfCvfFrame *frame, sint32 a, struct SfCvfVec *pos);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    extern void InitAttachObjectPath(struct SfCvfGobj *gobj, sint32 mode);
    struct SfCvfMsg *msg = (struct SfCvfMsg *)message;
    struct SfCvfVec pt;
    struct SfCvfVec pos;
    struct SfCvfGobj *rt;
    struct SfCvfGobj *other;
    struct SfCvfMove *move;
    struct SfCvfHealth *health;
    sint32 ref;
    uint8 done;
    uint8 landed;

    rt = sf_cvfall_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 10:
        move = rt->move_0c;
        if (move == 0) {
            break;
        }
        done = 0;
        if (sf_cvfall_tick_80116A88 > rt->unk_04) {
            if ((rt->flags1_01 & 7) == 0) {
                rt->flags1_01 = (rt->flags1_01 & 0xF8) | 2;
                sf_cvfall_PathGetPoint(rt, 1, &pt);
                sf_cvfall_MovementAddGobj(rt);
                rt->move_0c->unk_12c = pt.vy;
            } else if ((rt->flags1_01 & 7) == 2) {
                if (((move->unk_108 && (move->flags_194 & 0x100000)) || !move->unk_101)
                    && (uint32)(move->vel_20.vx + 0x2000) <= 0x4000 && (uint32)(move->vel_20.vy + 0x2000) <= 0x4000
                    && (uint32)(move->vel_20.vz + 0x2000) <= 0x4000) {
                    landed = 1;
                } else {
                    landed = 0;
                }
                if (!landed) {
                    sf_cvfall_SysSetSongVolPan(0, 24, rt, -1, -1);
                } else {
                    rt->flags1_01 = (rt->flags1_01 & 0xF8) | 4;
                    sf_cvfall_MovementRemoveGobj(rt);
                    sf_cvfall_PathSetPositionToPoint(rt, 1);
                    done = 1;
                    if (!(++sf_cvfall_count_80149E3C & 2)) {
                        sf_cvfall_SysPlaySong(0, 1, rt, 0);
                    } else {
                        sf_cvfall_SysPlaySong(0, 0, rt, 0);
                        pos.vx = rt->anim_08->frame_0c->pos_14.vx;
                        pos.vy = rt->anim_08->frame_0c->pos_14.vy;
                        pos.vz = rt->anim_08->frame_0c->pos_14.vz;
                        pos.vy = -pos.vy;
                        sf_cvfall_ParticleSmoke(-1, &pos, sf_cvfall_explodir_8010B780, 0x1000, 1);
                    }
                    if (sf_cvfall_total_80149E38 == sf_cvfall_count_80149E3C) {
                        pos.vx = rt->anim_08->frame_0c->pos_14.vx;
                        pos.vy = rt->anim_08->frame_0c->pos_14.vy;
                        sf_cvfall_count_80149E3C = 0;
                        sf_cvfall_total_80149E38 = 1;
                        pos.vz = rt->anim_08->frame_0c->pos_14.vz;
                        pos.vy = -pos.vy;
                        sf_cvfall_ParticleSmoke(-1, &pos, sf_cvfall_explodir_8010B780, 0x1000, 1);
                        sf_cvfall_GameCameraShakeStop(sf_cvfall_shake_80149DF4);
                        sf_cvfall_SysStopSong(0, 24);
                    }
                }
            }
        }
        if (!done) {
            sf_cvfall_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
        }
        break;
    case 18:
    case 20:
        health = rt->health_18;
        if (health->health_08 > 0) {
            health->health_08 = -1;
            ref = sf_cvfall_info[rt->id_02].ref_30;
            if (ref != -1) {
                do {
                    other = sf_cvfall_info[ref].runtime_34;
                    other->health_18->health_08 = -1;
                    ref = sf_cvfall_info[other->id_02].ref_30;
                } while (ref != -1);
            }
            sf_cvfall_GameCameraShakeStart(sf_cvfall_shake_80149DF4, -1, 1, sf_cvfall_shakeparm_80149D68, 0, 0);
            sf_cvfall_SysExeTickQueueTimer(sf_cvfall_StartFallingChain, (rt->flags1_01 & 0x80) ? sf_cvfall_PathGetVelocity(rt) : 10, rt);
        }
        break;
    case 26:
        if ((rt->flags1_01 & 7) == 2) {
            if (sf_cvfall_player_80116B9C->health_18->health_08 > 0) {
                sf_cvfall_crush_8006A330(sf_cvfall_player_80116B9C, rt, 15);
            }
        }
        break;
    case 6:
        sf_cvfall_CobjAddBulletCollisionBoxGobj(rt, 1, 0, 0);
        sf_cvfall_CobjAddCollisionBoxGobj(rt, 1, 0, 1, 1);
        break;
    case 5:
        sf_cvfall_CobjRemoveBulletCollisionBoxGobj(rt);
        sf_cvfall_CobjRemoveCollisionBoxGobj(rt);
        break;
    case 2:
        rt->unk_22 = 0;
        LevelCreateGOBJ(rt->id_02, 0);
        InitAttachObjectPath(rt, 1);
        if (rt->move_0c != 0) {
            rt->flags1_01 |= 0x80;
        } else {
            rt->flags1_01 &= 0x7F;
        }
        rt->unk_22 = 6;
        rt->anim_08->rate_09 = 0x40;
        rt->unk_04 = 0;
        rt->flags1_01 &= 0xF8;
        sf_cvfall_PathGetPoint(rt, 0, &pt);
        sf_cvfall_MovementGobjInit(rt, 0, &pt, 0, 0);
        sf_cvfall_PhysicsGobjBasicInit(rt, 0x2000, 1);
        sf_cvfall_CollisionGobjBasicInit(rt, rt->move_0c->pos_y_04, 0x333, 0x800, 0x800, 0x333);
        break;
    case 42:
        if (rt->health_18->health_08 <= 0) {
            sf_cvfall_PathGetPoint(rt, sf_cvfall_PathGetNumPoints(rt) - 1, &pos);
            sf_cvfall_EGSFrameSetPosition(rt->anim_08->frame_0c, 0, &pos);
        }
        break;
    }
}

/* CAVE 0x801481F4; authored name (already declared in include/sf/overlay_cave.h as the 1200-tick timer callback). Silo launch: unless already done or in transition and while the silo still has health, disables its linked object, resets the linked gantry movers, starts the missile on its path, ignites and fades fires, then fails the mission (objective 0 not done) or starts the 180 s countdown, and queues CaveKillPlayer. */
void CaveTimerCallback(void)
{
    struct SfCtVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfCtHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfCtMove { uint8 opaque00[356]; sint32 unk_164; uint8 opaque168[4]; sint32 unk_16C; };
    struct SfCtGobj { uint8 flags_00; uint8 opaque01; sint16 id_02; sint32 y_04; uint8 opaque08[4]; struct SfCtMove *move_0C; uint8 opaque10[8];
        struct SfCtHealth *health_18; };
    struct SfCtObj { uint8 opaque00[48]; sint32 link_30; struct SfCtGobj *gobj_34; uint8 opaque38[20]; };
    struct SfCtObjectives { uint8 opaque00[16]; uint32 done_10; };
    extern uint8 sf_cvtimer_done_80149E68;
    extern uint8 sf_cvtimer_busy_80149E6C;
    extern sint32 sf_cvtimer_silo_80149E60;
    extern struct SfCtObj *sf_cvtimer_info_80115CCC;
    extern sint32 sf_cvtimer_ref_80149E50;
    extern uint8 sf_cvtimer_byte_8011692C;
    extern struct SfCtObjectives *sf_cvtimer_objectives_8011699C;
    extern sint32 sf_cvtimer_player_80116AB0;
    extern void sf_cvtimer_CaveDisableObject(struct SfCtGobj *gobj);
    extern void sf_cvtimer_PathSetPositionToPoint(struct SfCtGobj *gobj, sint32 point);
    extern void sf_cvtimer_ObjectRefMultiSYSPOSTMSG0(sint16 ref, sint32 msg, sint32 a);
    extern void sf_cvtimer_MovementAddGobj(struct SfCtGobj *gobj);
    extern sint32 sf_cvtimer_PathGetNumPoints(struct SfCtGobj *gobj);
    extern void sf_cvtimer_PathGetPoint(struct SfCtGobj *gobj, sint32 point, struct SfCtVec *out);
    extern void sf_cvtimer_SysPlaySong(sint32 a, sint32 b, void *c, sint32 d);
    extern void sf_cvtimer_CaveIgniteObjects(void);
    extern void sf_cvtimer_CaveFadeFires(sint32 a);
    extern void sf_cvtimer_SysPostMessage(sint32 id, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern uint8 sf_cvtimer_PickupIsUseMsgActive(sint16 id);
    extern void sf_cvtimer_PickupRemoveUseMsg(sint16 id);
    extern void sf_cvtimer_LevelMissionFailed(sint32 a, sint32 msg, sint32 b);
    extern void sf_cvtimer_SysExeTickQueueTimer(void (*fn)(void), sint32 ticks, sint32 a);
    extern void sf_cvtimer_InterfaceStartCountdown(sint32 seconds, sint32 a, void (*done)(void));
    extern void sf_cvtimer_CavePostObjectMessage24(void);
    extern void sf_cvtimer_CaveCheckObjectiveFailed(void);
    extern void sf_cvtimer_CaveKillPlayer(void);
    struct SfCtGobj *gobj;
    struct SfCtVec p;
    sint32 link;

    if (sf_cvtimer_done_80149E68 == 0 && sf_cvtimer_busy_80149E6C == 0) {
        if (sf_cvtimer_info_80115CCC[sf_cvtimer_silo_80149E60].gobj_34->health_18->health_08 > 0) {
            link = sf_cvtimer_info_80115CCC[sf_cvtimer_silo_80149E60].link_30;
            if (link != -1) {
                sf_cvtimer_CaveDisableObject(sf_cvtimer_info_80115CCC[link].gobj_34);
            }
            link = sf_cvtimer_info_80115CCC[sf_cvtimer_ref_80149E50].link_30;
            if (link != -1) {
                do {
                    struct SfCtGobj *g = sf_cvtimer_info_80115CCC[link].gobj_34;

                    g->flags_00 = (g->flags_00 & 0xF7) | 5;
                    g->move_0C->unk_164 = 0;
                    g->move_0C->unk_16C = 0;
                    sf_cvtimer_PathSetPositionToPoint(g, 0);
                    link = sf_cvtimer_info_80115CCC[link].link_30;
                } while (link != -1);
                sf_cvtimer_ObjectRefMultiSYSPOSTMSG0(sf_cvtimer_ref_80149E50, 20, 3);
            }
            gobj = sf_cvtimer_info_80115CCC[sf_cvtimer_silo_80149E60].gobj_34;
            gobj->flags_00 |= 0x18;
            sf_cvtimer_MovementAddGobj(gobj);
            sf_cvtimer_PathGetPoint(gobj, sf_cvtimer_PathGetNumPoints(gobj) - 1, &p);
            gobj->y_04 = p.vy;
            sf_cvtimer_SysPlaySong(0, 24, gobj, 0);
            sf_cvtimer_byte_8011692C = 1;
            sf_cvtimer_CaveIgniteObjects();
            sf_cvtimer_CaveFadeFires(0);
            sf_cvtimer_SysPostMessage(10, 4, sf_cvtimer_silo_80149E60, sf_cvtimer_silo_80149E60, 0, 0, 0, 0);
            sf_cvtimer_done_80149E68 = 1;
            if (sf_cvtimer_objectives_8011699C == 0 || !(sf_cvtimer_objectives_8011699C->done_10 & 1)) {
                if (sf_cvtimer_PickupIsUseMsgActive(gobj->id_02)) {
                    sf_cvtimer_PickupRemoveUseMsg(gobj->id_02);
                    sf_cvtimer_SysPostMessage(25, 5, gobj->id_02, sf_cvtimer_player_80116AB0, 0, 0, 0, 0);
                }
                sf_cvtimer_LevelMissionFailed(1, 83, 0);
            } else {
                sf_cvtimer_SysExeTickQueueTimer(sf_cvtimer_CavePostObjectMessage24, 320, 0);
                sf_cvtimer_InterfaceStartCountdown(180, 0, sf_cvtimer_CaveCheckObjectiveFailed);
            }
            sf_cvtimer_SysExeTickQueueTimer(sf_cvtimer_CaveKillPlayer, 150, 0);
        }
    }
}

/* CAVE 0x80149034; prototype SIPHON.MAP name iCaveInit (the retail CAVE bank is the missile-silo level; body follows retail) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Level init: objective/id resets, objectives and XA timers on a fresh start, level callbacks, the per-object scan (fires, silo, gantry ids, guard health), Phagan's linked NPC and, after a reload past objective 0, the silo launch re-run (CaveTimerCallback, called with its timer argument 0). */
void iCaveInit(sint32 mode)
{
    struct SfCiHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfCiBox { uint8 opaque00[40]; uint32 flags_28; };
    struct SfCiAnim { uint8 opaque00[10]; uint8 flags_0a; uint8 opaque0b[5]; struct SfCiBox *box_10; };
    struct SfCiMove { uint8 opaque00[356]; sint32 unk_164; uint8 opaque168[4]; sint32 unk_16C; };
    struct SfCiRt { uint8 opaque00[8]; struct SfCiAnim *anim_08; struct SfCiMove *move_0C; uint8 opaque10[8]; struct SfCiHealth *health_18;
        uint8 opaque1c[5]; uint8 unk_21; uint8 state_22; uint8 flags23_23; };
    struct SfCiObj { sint32 model_00; uint8 opaque04[36]; sint32 mode_28; uint8 opaque2c[4]; sint32 ref_30; struct SfCiRt *runtime_34; uint8 opaque38[20]; };
    struct SfCiModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfCiObjectives { uint8 opaque00[16]; uint32 completed_10; uint8 opaque14[4]; sint32 count_18; uint8 opaque1c[8]; uint32 known_24; };
    struct SfCiTexts { sint32 unk_00; void **texts_04; };
    extern sint32 sf_cvinit_ref_80149E50;
    extern sint32 sf_cvinit_id_80149E54;
    extern sint32 sf_cvinit_id_80149E58;
    extern sint32 sf_cvinit_msg_80149E5C;
    extern sint32 sf_cvinit_silo_80149E60;
    extern uint8 sf_cvinit_xa_80149E64;
    extern struct SfCiTexts sf_cvinit_data_80149D30;
    extern struct SfCiObjectives *sf_cvinit_objectives_8011699C;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *SfRescueMsg;
#else
    extern uint8 sf_cvinit_msg_80127D70[];
#endif
    extern void *sf_cvinit_briefing_801168D4;
    extern uint8 sf_cvinit_next_80149C90[];
    extern void (*sf_cvinit_moviecb_80115C80)();
    extern uint8 sf_cvinit_done_80149E68;
    extern uint8 sf_cvinit_busy_80149E6C;
    extern sint32 sf_cvinit_count_80116A5C;
    extern struct SfCiObj *sf_cvinit_info_80115CCC;
    extern struct SfCiModel *sf_cvinit_models_80116B98;
    extern sint16 sf_cvinit_npc2_80116B00;
    extern void *sf_cvinit_npc2name_80116970;
    extern void *sf_cvinit_str_80116348;
    extern sint16 sf_cvinit_dmgfx_80116A20;
    extern void sf_cvinit_SaveObjectivesNTimersReinit(struct SfCiTexts *texts, sint32 *timer);
    extern void sf_cvinit_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_cvinit_SysExeTickQueueTimer(void (*fn)(), sint32 ticks, void (*b)());
    extern void sf_cvinit_GameCamCheckScriptCamDoneCallback();
    extern void sf_cvinit_CaveQueueXATimers();
    extern void sf_cvinit_SysSoundSetChaseExciteLevel(sint32 level);
    extern void sf_cvinit_CavePlaySong12B();
    extern void sf_cvinit_DamageSetDamagedCallback(void (*cb)());
    extern void sf_cvinit_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_cvinit_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_cvinit_UseSetBombCallback(void (*cb)());
    extern void sf_cvinit_UseSetLevSpecObjCallback(void (*cb)());
    extern void sf_cvinit_ObjectSetQuipObjectCallback(void (*cb)());
    extern void sf_cvinit_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_cvinit_SfObjectSetCallback8002D56C(void (*cb)());
    extern void sf_cvinit_ObjectSetMovieDoneCallback(void (*cb)());
    extern void sf_cvinit_SetLockedStringCallback(void (*cb)());
    extern void sf_cvinit_SetUseStringCallback(void (*cb)());
    extern void sf_cvinit_CaveHitXA();
    extern void sf_cvinit_CaveSiloDestroyed();
    extern void sf_cvinit_CaveStopSongs9_12();
    extern void sf_cvinit_CaveNpcStartMovie();
    extern void sf_cvinit_CaveSiloActivate();
    extern void sf_cvinit_CaveLinkedObjectiveOpen();
    extern void sf_cvinit_CaveUseSwitchPair();
    extern void sf_cvinit_CaveReturnMinus1B();
    extern void sf_cvinit_CaveHandleObjectTransition();
    extern void sf_cvinit_CaveActionMessage();
    extern void sf_cvinit_CaveUseText();
    extern void sf_cvinit_MovementGobjInit(struct SfCiRt *rt, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_cvinit_PhysicsGobjBasicInit(struct SfCiRt *rt, sint32 a, sint32 b);
    extern sint32 sf_cvinit_PathGetNumPoints(struct SfCiRt *rt);
    extern void sf_cvinit_PathSetPositionToPoint(struct SfCiRt *rt, sint32 point);
    extern void sf_cvinit_CaveTimerCallback(sint32 arg);
    int i;
    sint32 type;
    struct SfCiRt *rt;
    sint32 link;

    sf_cvinit_ref_80149E50 = -1;
    sf_cvinit_id_80149E54 = -1;
    sf_cvinit_id_80149E58 = -1;
    sf_cvinit_msg_80149E5C = -1;
    sf_cvinit_silo_80149E60 = -1;
    sf_cvinit_xa_80149E64 = 0;
    sf_cvinit_SaveObjectivesNTimersReinit(&sf_cvinit_data_80149D30, 0);
    if (sf_cvinit_objectives_8011699C->count_18 == 0) {
        sf_cvinit_LevelObjectiveAdd(0, -1);
        sf_cvinit_LevelObjectiveAdd(1, -1);
        if (sf_cvinit_objectives_8011699C != 0) {
            sf_cvinit_objectives_8011699C->known_24 |= 7;
        }
        sf_cvinit_SysExeTickQueueTimer(sf_cvinit_GameCamCheckScriptCamDoneCallback, 20, sf_cvinit_CaveQueueXATimers);
    }
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    sf_cvinit_data_80149D30.texts_04[2] = SfRescueMsg;
#else
    sf_cvinit_data_80149D30.texts_04[2] = sf_cvinit_msg_80127D70;
#endif
    if (sf_cvinit_objectives_8011699C != 0 && (sf_cvinit_objectives_8011699C->completed_10 & 2)) {
        sf_cvinit_briefing_801168D4 = sf_cvinit_next_80149C90;
        sf_cvinit_SysSoundSetChaseExciteLevel(50);
    }
    if (mode == 3) {
        sf_cvinit_CavePlaySong12B();
    } else {
        sf_cvinit_moviecb_80115C80 = sf_cvinit_CavePlaySong12B;
    }
    sf_cvinit_DamageSetDamagedCallback(sf_cvinit_CaveHitXA);
    sf_cvinit_DamageSetDestroyedCallback(sf_cvinit_CaveSiloDestroyed);
    sf_cvinit_LevelSetObjectiveInstructionsCallback(sf_cvinit_CaveStopSongs9_12);
    sf_cvinit_LevelSetObjectiveInstructionsCallback(sf_cvinit_CaveStopSongs9_12);
    sf_cvinit_UseSetBombCallback(sf_cvinit_CaveNpcStartMovie);
    sf_cvinit_UseSetLevSpecObjCallback(sf_cvinit_CaveSiloActivate);
    sf_cvinit_ObjectSetQuipObjectCallback(sf_cvinit_CaveLinkedObjectiveOpen);
    sf_cvinit_ObjectSetSpecialObjectCallback(sf_cvinit_CaveUseSwitchPair);
    sf_cvinit_SfObjectSetCallback8002D56C(sf_cvinit_CaveReturnMinus1B);
    sf_cvinit_ObjectSetMovieDoneCallback(sf_cvinit_CaveHandleObjectTransition);
    sf_cvinit_SetLockedStringCallback(sf_cvinit_CaveActionMessage);
    sf_cvinit_SetUseStringCallback(sf_cvinit_CaveUseText);
    sf_cvinit_done_80149E68 = sf_cvinit_objectives_8011699C != 0 ? sf_cvinit_objectives_8011699C->completed_10 & 2 : 0;
    sf_cvinit_busy_80149E6C = 0;
    for (i = 0; i < sf_cvinit_count_80116A5C; i++) {
        type = i == 666 ? 666 : sf_cvinit_models_80116B98[sf_cvinit_info_80115CCC[i].model_00].type_00;
        if (type == 48) {
            sf_cvinit_info_80115CCC[i].runtime_34->flags23_23 |= 2;
        } else if (type == 54) {
            if (sf_cvinit_objectives_8011699C != 0 && (sf_cvinit_objectives_8011699C->completed_10 & 1)) {
                sf_cvinit_info_80115CCC[i].runtime_34->flags23_23 |= 2;
            }
        } else if (type == 34) {
            switch (sf_cvinit_info_80115CCC[i].mode_28) {
            case 2:
                sf_cvinit_ref_80149E50 = i;
                break;
            case 3:
                sf_cvinit_id_80149E54 = i;
                break;
            }
        } else if (type == 108) {
            rt = sf_cvinit_info_80115CCC[i].runtime_34;
            sf_cvinit_silo_80149E60 = i;
            rt->anim_08->flags_0a |= 0x20;
            rt->anim_08->box_10->flags_28 |= 0x8000;
            rt->unk_21 = 250;
            rt->flags23_23 |= 4;
            sf_cvinit_MovementGobjInit(rt, 0, 0, 0, 0);
            sf_cvinit_PhysicsGobjBasicInit(rt, 0x1000, 0);
        } else if (type == 5) {
            struct SfCiHealth *health;

            rt = sf_cvinit_info_80115CCC[i].runtime_34;
            health = rt->health_18;
            sf_cvinit_msg_80149E5C = i;
            health->armor_06 = 0x7FFF;
            health->health_08 = 0x7FFF;
            if (sf_cvinit_info_80115CCC[i].ref_30 != -1) {
                sf_cvinit_id_80149E58 = sf_cvinit_info_80115CCC[i].ref_30;
            }
        }
    }
    if (sf_cvinit_npc2_80116B00 != -1) {
        struct SfCiRt *npc = sf_cvinit_info_80115CCC[sf_cvinit_npc2_80116B00].runtime_34;

        if (npc->state_22 == 2) {
            sf_cvinit_npc2name_80116970 = sf_cvinit_str_80116348;
            npc->health_18->health_08 = 0x7FFF;
            if (sf_cvinit_objectives_8011699C == 0 || !(sf_cvinit_objectives_8011699C->completed_10 & 2)) {
                npc->flags23_23 |= 2;
            }
        }
    }
    if (sf_cvinit_objectives_8011699C != 0 && (sf_cvinit_objectives_8011699C->completed_10 & 1)
        && !(sf_cvinit_objectives_8011699C->completed_10 & 2)) {
        link = sf_cvinit_info_80115CCC[sf_cvinit_ref_80149E50].ref_30;
        while (link != -1) {
            rt = sf_cvinit_info_80115CCC[link].runtime_34;
            rt->move_0C->unk_16C = 0;
            rt->move_0C->unk_164 = sf_cvinit_PathGetNumPoints(rt) - 1;
            sf_cvinit_PathSetPositionToPoint(rt, 0);
            link = sf_cvinit_info_80115CCC[link].ref_30;
        }
        sf_cvinit_CaveTimerCallback(0);
    }
    sf_cvinit_dmgfx_80116A20 = 15;
}

#else
typedef int sf_overlay_cave_counterparts_ps1_only;
#endif

