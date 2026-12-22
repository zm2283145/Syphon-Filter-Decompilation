/* SF1 unit: overlay_baseext */
/* Authored BASEEXT overlay grouping; original translation unit unknown.
 * BaseextAlert is the SIPHON.MAP name; the other routine names are authored.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_baseext.h"

#ifdef SF_PS1_MATCHING
const uint8 *BaseextObjectivesIncomplete(sint16 entity, sint16 action)
{
    (void)entity;
    (void)action;
    SysPlayXA(26, 0, 1);
    return gObjectivesIncompleteMsg;
}

const uint8 *BaseextGetObjectText(sint16 index, sint16 ignored)
{
    sint32 class_id;
    if (index != 666)
        class_id = gameObjectsModelInfo[gameObjectsInfo[index].definition_00].class_00;
    else
        class_id = 666;
    if (class_id == 88)
        return BaseextClass88Text;
    if (class_id == 29 || class_id == 124)
        return BaseextClass29Or124Text;
    return 0;
}

void BaseextCompleteObjective1(sint16 entity)
{
    (void)entity;
    if (!gMissionFailed)
        SaveInternalTimer(BaseextAlertTick);
    LevelObjectiveComplete(1);
}

void BaseextAlert(void)
{
    uint32 saved = BaseextAlertTick;

    if (saved == 0 || saved >= gSystemTick) {
        BaseextProcessObjects(0);
    }
}

void BaseextConfigureFlashlight(sint32 ignored, uint32 *light)
{
    EGSDisplayFlashlightInit((uint32_t)light);
    EGSDisplayFlashlightParams((uint32_t)light, 120, 14, 4);
    light[7] = 255;
}

sint32 BaseextGetValue28(void)
{
    return 28;
}

void BaseextForwardByteArg(sint32 value, uint8 byte)
{
    sub_8005653C(value, byte);
}

void BaseextStopSong15(void)
{
    SysStopSong(0, 15);
}

void BaseextForwardObjectAction(sint16 object, sint16 action)
{
    BaseextObjectAction(object, action, 0);
}
void BaseextPlaySong15(void)
{
    SysPlaySong(0, 15, 0, 0);
}
sint32 BaseextLinkedObjectFlag5(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint32 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = (*(uint8 *)objects[link].gobj_34 >> 5) & 1;
    return result;
}
void BaseextObjectivesRemainingA(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *BaseextCountTextsA[3]; /* title, plural and singular formats */

    StringObjectiveObjectsRemaining2(BaseextRemainingTextA, (uint32)BaseextCountTextsA[0], (uint32)BaseextCountTextsA[1], (void *)BaseextCountTextsA[2], BaseextRemainingCounts[3], BaseextRemainingCounts[2]);
#else
    StringObjectiveObjectsRemaining2(BaseextRemainingTextA, BaseextRemainingWordsA[0], BaseextRemainingWordsA[2],
                                     BaseextRemainingFormat, BaseextRemainingCounts[3], BaseextRemainingCounts[2]);
#endif
}

void BaseextObjectivesRemainingB(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *BaseextCountTextsB[3]; /* title, plural and singular formats */

    StringObjectiveObjectsRemaining2(BaseextRemainingTextB, (uint32)BaseextCountTextsB[0], (uint32)BaseextCountTextsB[1], (void *)BaseextCountTextsB[2], BaseextRemainingCounts[1], BaseextRemainingCounts[0]);
#else
    StringObjectiveObjectsRemaining2(BaseextRemainingTextB, BaseextRemainingWordsB[0], BaseextRemainingWordsB[1],
                                     BaseextRemainingFormat, BaseextRemainingCounts[1], BaseextRemainingCounts[0]);
#endif
}

void iBaseextDetonateExplosives(SfBaseextObject *object)
{
    uint8 scratch[16];
    ObjectBigExplosionFX(object->index_02, scratch, 4096, 5, 10);
    if (((SfBaseextObjectSub *)object->sub_18)->health_08 > 0)
        ((SfBaseextObjectSub *)object->sub_18)->health_08 = -1;
}

void BaseextRemoveFlashlightObject(SfBaseextObject *object)
{
    MovementRemoveGobj(object);
    EGSDisplayFlashlightOff(((SfOverlayObject76 *)gameObjectsInfo)[object->index_02].link_30);
}
#else
typedef int sf_overlay_baseext_ps1_only;
#endif

/* SF1 unit: overlay_baseext_counterparts */
/* BASEEXT.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_baseext.h"

#ifdef SF_PS1_MATCHING
/* BASEEXT 0x8014A2C4: updates the X and Z components of the resident wind vector. */
void BaseExtUpdatePhaseVector(void)
{
    extern uint32 D_BASEEXT_8014B944, D_BASEEXT_8014B948;
    extern sint32 sf_phase_x_8012FA20, sf_phase_z_8012FA28;
    extern sint32 sf_phase_cos(sint32 angle);
    extern sint32 sf_phase_sin(sint32 angle);
    sint32 modulation = sf_phase_cos((sint32)D_BASEEXT_8014B944);
    sint32 wave = sf_phase_sin((sint32)D_BASEEXT_8014B948);
    sint32 angle, sine, radius, x, z;
    uint32 phase_y, phase_x;

    angle = 512 + (wave >> 5);
    sine = modulation + 16384;
    radius = (wave + sine) >> 6;
    modulation = sf_phase_cos(angle);
    sine = sf_phase_sin(angle);
    x = radius * modulation;
    z = radius * sine;
    phase_x = D_BASEEXT_8014B944;
    phase_y = D_BASEEXT_8014B948;
    D_BASEEXT_8014B944 = phase_x + 3;
    D_BASEEXT_8014B948 = phase_y + 4;
    sf_phase_x_8012FA20 = x >> 12;
    sf_phase_z_8012FA28 = z >> 12;
}

void BaseextProcessObjects(sint32 mode)
{
    struct Health { uint8 pad[8]; sint16 current; };
    struct Runtime {
        uint8 flags, pad[7];
        void *anim;
        uint8 tail[12];
        struct Health *health;
    };
    struct Object { sint32 definition; uint8 pad[48]; struct Runtime *runtime; uint8 tail[20]; };
    struct Model { sint16 type; uint8 pad[18]; };
    extern const char *sf_baseext_alert_text_801162F0;
    extern uint8 sf_baseext_alert_ready_8014BAD0, sf_baseext_level_alerted_80116A95;
    extern uint32 sf_baseext_alert_tick_8014BAAC;
    extern sint32 gPlayerOffset, sf_baseext_object_count_80116A5C;
    extern struct Object *sf_baseext_alert_objects_80115CCC;
    extern struct Model *sf_baseext_alert_models_80116B98;
    extern void (*sf_baseext_alert_callback_80115C80)(void);
    extern uint16 sf_baseext_TextStatusMessage(const char *text, sint32 flags);
    extern void sf_baseext_TextStringMakeNoise(uint16 id, sint32 active);
    extern void sf_baseext_alert_song(sint32 type, sint32 song, sint32 id, sint32 repeat);
    extern void sf_baseext_alert_post(sint32 what, sint32 mode, sint32 source, sint32 target,
                                     sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_baseext_alert_timer(void (*fn)(sint32), sint32 delay, sint32 arg);
    extern void sf_baseext_alert_interrupt(void (*fn)(void *), sint32 delay, void *arg);
    extern void BaseextLightCheck(void *arg);
    extern void sf_baseext_npcSetLevelAlert(void);
    struct Runtime *runtime;
    struct Object *object;
    sint32 i, type;
    uint16 text;

    if (!mode) {
        text = sf_baseext_TextStatusMessage(sf_baseext_alert_text_801162F0, 0);
        if (text != 0xFFFF)
            sf_baseext_TextStringMakeNoise(text, 1);
    }
    if (sf_baseext_alert_ready_8014BAD0)
        BaseextPlaySong15();
    else
        sf_baseext_alert_callback_80115C80 = BaseextPlaySong15;
    for (i = 0; i < sf_baseext_object_count_80116A5C; ++i) {
        object = (struct Object *)(i * sizeof(*object) + (uintptr_t)sf_baseext_alert_objects_80115CCC);
        runtime = object->runtime;
        type = i == 666 ? 666 : sf_baseext_alert_models_80116B98[object->definition].type;
        if (runtime && runtime->health->current > 0) {
            if (type == 22) {
                if (!mode && (runtime->flags & 0x40))
                    sf_baseext_alert_song(0, 20, 0, 0);
                goto post;
            }
            if (type == 110 && !(runtime->flags & 2)) {
post:
                sf_baseext_alert_post(20, 2, 0xFFFE, i, 0, 0, 0, 0);
            }
        }
    }
    sf_baseext_alert_timer(BaseextProcessObjects, 0, 0);
    sf_baseext_alert_interrupt(BaseextLightCheck, 0,
                               sf_baseext_alert_objects_80115CCC[gPlayerOffset].runtime->anim);
    sf_baseext_level_alerted_80116A95 = 1;
    sf_baseext_alert_tick_8014BAAC = 1;
    sf_baseext_npcSetLevelAlert();
}

void BaseExtInitializeSmoke(void)
{
    struct SfBeVec { sint32 x, y, z, pad; };
    struct SfBeMove { struct SfBeVec position; };
    struct SfBeRuntime { uint8 pad[12]; struct SfBeMove *move; };
    struct SfBeObject { uint8 pad[52]; struct SfBeRuntime *runtime; uint8 tail[20]; };
    struct SfBeGroup {
        uint8 pad[26];
        sint16 gravity, floor;
        uint8 gap[5], size, tail[8];
        sint32 renderMode, extra;
    };
    extern sint32 gPlayerOffset, gParticleSmokeSize;
    extern struct SfBeObject *sf_smoke_gameObjectsInfo;
    extern void *sf_baseext_particle_group_80116B80;
    extern const struct SfBeVec sf_baseext_smoke_mask_80147080;
    extern const struct SfBeVec sf_baseext_smoke_direction_80147090;
    extern void sf_smoke_EmitterMask(struct SfBeVec *origin, struct SfBeVec *mask);
    extern void sf_smoke_Angle(sint32 angle, sint32 spread, sint32 offset);
    extern void sf_smoke_LifeColor(sint32 life, sint32 color);
    extern void sf_smoke_Direction(struct SfBeVec *direction, sint32 spread, sint32 mode);
    extern struct SfBeGroup *sf_smoke_Allocate(sint32 count, void *owner);
    extern void sf_smoke_Start(struct SfBeGroup *group, sint32 count);
    struct SfBeVec mask, origin, direction;
    struct SfBeGroup *group;

    if (sf_baseext_particle_group_80116B80)
        return;
    mask = sf_baseext_smoke_mask_80147080;
    direction = sf_baseext_smoke_direction_80147090;
    origin = sf_smoke_gameObjectsInfo[gPlayerOffset].runtime->move->position;
    origin.y = 755;
    gParticleSmokeSize = 512;
    sf_smoke_EmitterMask(&origin, &mask);
    sf_smoke_Angle(1365, 1023, 255);
    sf_smoke_LifeColor(3, 0xFFFFFF);
    sf_smoke_Direction(&direction, 0, 0);
    group = sf_smoke_Allocate(80, 0);
    if (group) {
        group->size = 8;
        group->gravity = -2630;
        group->floor = 0;
        group->renderMode = 2;
        group->extra = 0;
        sf_smoke_Start(group, 80);
        group->extra = 5;
        sf_baseext_particle_group_80116B80 = group;
    }
}

void BaseExtReleaseParticleGroup(void)
{
    extern void *sf_baseext_particle_group_80116B80;
    extern void sf_baseext_ParticleGroupFree(void *group);

    if (sf_baseext_particle_group_80116B80 != 0) {
        sf_baseext_ParticleGroupFree(sf_baseext_particle_group_80116B80);
        sf_baseext_particle_group_80116B80 = 0;
    }
}

void BaseExtUpdateSineOffset(void *object)
{
    struct OffsetObject { uint8 header[26]; sint16 offset; };
    extern uint32 sf_baseext_angle_8014B94C, sf_baseext_angle_8014B950;
    extern sint32 sf_baseext_sine(sint32 angle);
    extern void sf_baseext_func_8014A2C4(void *object);
    struct OffsetObject *state = object;
    sint32 first = sf_baseext_sine(sf_baseext_angle_8014B94C);
    sint32 second = sf_baseext_sine(sf_baseext_angle_8014B950);

    state->offset = (first >> 3) + (sint16)((second >> 3) - 24576);
    sf_baseext_angle_8014B94C += 192;
    sf_baseext_angle_8014B950 += 256;
    sf_baseext_func_8014A2C4(object);
}

/* BASEEXT 0x8014731C; authored name (header BaseextObjectAction); prototype func_80141C0C (charge / fuel tank damage link). */
uint8 BaseextObjectAction(sint16 id, sint16 by, sint16 reason)
{
    typedef struct SfBxHealth { uint8 opaque00[8]; sint16 health_08; } SfBxHealth;
    typedef struct SfBxRuntime { uint8 flags_00; uint8 opaque01[23]; SfBxHealth *health_18; } SfBxRuntime;
    typedef struct SfBxRef { uint8 opaque00[2]; sint16 id_02; } SfBxRef;
    extern SfBxRef *ObjectMatchToRefID(sint16 id, sint32 type);
    extern void BaseextDetonateLinked(sint16 id, sint16 reason);
    extern void DamageGOBJ(sint32 a, sint16 by, sint16 id, sint32 health, sint32 kind);
    uint8 ret;
    sint16 type;
    sint16 ref;

    ret = 1;
    type = id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666;
    if (type == 88) {
        if (((SfBxRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[id].gobj_34)->flags_00 & 0x20) {
            ref = ObjectMatchToRefID(id, 103)->id_02;
            if (id != ref) {
                BaseextDetonateLinked(ref, reason);
            }
        }
    } else if (type == 103 && (ref = ((SfOverlayObject76 *)gameObjectsInfo)[id].link_30) != -1) {
        if ((ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666) == 88) {
            BaseextDetonateLinked(id, reason);
            DamageGOBJ(-1, by, ref, ((SfBxRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[ref].gobj_34)->health_18->health_08, 0x11);
        }
    } else {
        ret = 0;
    }
    return ret;
}

/* BASEEXT 0x801470F4; authored name; prototype func_801419E4 (player hits a fuel tank or charge: XA once; retail track 0x26). */
void BaseextFuelTankHitXA(sint16 id, sint16 by)
{
    extern uint8 sf_baseext_fuel_xa_8014BAC8;
    sint32 type;

    if (by == gPlayerOffset && !sf_baseext_fuel_xa_8014BAC8 && id != 666
        && ((type = gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00) == 103 || type == 88)) {
        sf_baseext_fuel_xa_8014BAC8 = 1;
        SysPlayXA(0x26, 0, 1);
    }
}

/* BASEEXT 0x80147210; prototype SIPHON.MAP name iBaseextExplosivesDeath. */
void iBaseextExplosivesDeath(sint16 reason)
{
    extern uint8 sf_baseext_detonated_80116960;
    extern uint8 sf_baseext_SysSoundIsXAPlaying(void);
    extern void sf_baseext_SysStopXA(void);
    extern void sf_baseext_LevelMissionFailed(sint32 reason, sint32 message, sint32 mode);
    extern void sf_baseext_ParticleFireWaveDeath(void);
    extern void sf_baseext_DamageKillAllPeople(sint32 by, sint32 kind);

    if (sf_baseext_SysSoundIsXAPlaying()) {
        sf_baseext_SysStopXA();
    }
    sf_baseext_detonated_80116960 = 1;
    if (!gMissionFailed) {
        gMissionFailed = 1;
        if (reason != -1) {
            sf_baseext_LevelMissionFailed(reason, -1, 0);
        }
    }
    sf_baseext_ParticleFireWaveDeath();
    sf_baseext_DamageKillAllPeople(gPlayerOffset, 0x11);
}

/* BASEEXT 0x801472A0; authored name (already the external name used by BaseextObjectAction); prototype func_80141B90. */
void BaseextDetonateLinked(sint16 id, sint16 reason)
{
    extern sint16 gSysInfo;
    extern void iBaseextExplosivesDeath(sint16 reason);

    iBaseextDetonateExplosives((SfBaseextObject *)((SfOverlayObject76 *)gameObjectsInfo)[id].gobj_34);
    iBaseextExplosivesDeath(reason);
    if (gSysInfo == 10) {
        InterfaceCountdownReset(0);
    }
}

/* BASEEXT 0x80147524; authored name; prototype func_80141E14 (object hit: alert or schedule BaseextProcessObjects). */
void BaseextObjectHit(sint16 id, sint16 by)
{
    struct SfBxRuntime { uint8 opaque00[34]; uint8 state_22; };
    extern void sf_baseext_SysExeTickQueueTimer(void (*fn)(sint32 mode), uint32 delay, sint32 b);
    sint32 type;

    if (!BaseextObjectAction(id, by, 0)) {
        type = id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666;
        if (type == 33 || type == 61) {
            BaseextAlert();
            return;
        }
        if (BaseextAlertTick == 0 || !(BaseextAlertTick < gSystemTick)) {
            if (((struct SfBxRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[id].gobj_34)->state_22 == 2 || type == 22) {
                if (BaseextAlertTick == 1) {
                    BaseextAlertTick = gSystemTick + 12000;
                } else {
                    BaseextAlertTick = BaseextAlertTick - 1200;
                }
                if (BaseextAlertTick > gSystemTick) {
                    sf_baseext_SysExeTickQueueTimer(BaseextProcessObjects, BaseextAlertTick - gSystemTick, 0);
                } else {
                    BaseextProcessObjects(0);
                }
            }
        }
    }
}

/* BASEEXT 0x801476CC; authored name; prototype func_80141FBC (light-level check re-queued by display interrupt; retail XA 0xB1). */
void BaseextLightCheck(void *anim)
{
    struct SfBxLight { uint8 opaque00[4]; sint16 r_04; sint16 g_06; sint16 b_08; };
    struct SfBxAnim { uint8 opaque00[28]; struct SfBxLight *light_1c; };
    extern uint8 sf_baseext_light_wait_8014AF44;
    extern void sf_baseext_SysExeTickQueueTimer(void (*fn)(sint32 mode), uint32 delay, sint32 b);
    extern uint8 sf_baseext_SysSoundIsXAPlaying(void);
    extern void sf_baseext_SysStopXA(void);
    extern void sf_baseext_EGSDisplayQueueInterrupt(void (*fn)(void *object), sint32 frames, void *object);
    struct SfBxLight *light;

    light = ((struct SfBxAnim *)anim)->light_1c;
    if (light->r_04 + light->g_06 + light->b_08 >= 0xFA1) {
        if (sf_baseext_light_wait_8014AF44) {
            BaseextAlertTick = 1;
            sf_baseext_SysExeTickQueueTimer(BaseextProcessObjects, 0, 0);
            if (sf_baseext_SysSoundIsXAPlaying()) {
                sf_baseext_SysStopXA();
            }
            SysPlayXA(0xB1, 0, 1);
            BaseextProcessObjects(0);
        } else {
            sf_baseext_EGSDisplayQueueInterrupt(BaseextLightCheck, 2, anim);
            sf_baseext_light_wait_8014AF44 = 1;
            return;
        }
    } else {
        sf_baseext_EGSDisplayQueueInterrupt(BaseextLightCheck, 5, anim);
    }
    sf_baseext_light_wait_8014AF44 = 0;
}

/* BASEEXT 0x80147A54; authored name; prototype func_801422DC (unsilenced shot alerts the base; retail XA 0xB1). */
void BaseextShotFired(sint16 id, sint16 weapon)
{
    struct SfBxWeapon { uint32 flags_00; uint8 opaque04[28]; };
    extern struct SfBxWeapon sf_baseext_weapon_info_8010C390[];
    extern uint8 sf_baseext_level_alerted_80116A95;
    extern uint8 sf_baseext_SysSoundIsXAPlaying(void);
    extern void sf_baseext_SysStopXA(void);

    if (!((sf_baseext_weapon_info_8010C390[weapon].flags_00 >> 14) & 1) && !sf_baseext_level_alerted_80116A95) {
        if (id != gPlayerOffset) {
            if (sf_baseext_SysSoundIsXAPlaying()) {
                sf_baseext_SysStopXA();
            }
            SysPlayXA(0xB1, 0, 1);
        }
        BaseextAlert();
    }
}

/* BASEEXT 0x80148824; authored name; prototype func_80143124 (detonate the visible charge; retail reason 1). */
void BaseextDetonateAll(void)
{
    struct SfBxDisplayObj { uint8 opaque00[20]; uint16 id_14; };
    struct SfBxNode { struct SfBxDisplayObj *data_00; uint8 opaque04[4]; struct SfBxNode *next_08; };
    struct SfBxCamera { uint8 opaque00[140]; struct SfBxNode *objects_8c; };
    struct SfBxHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfBxRuntime { uint8 opaque00[24]; struct SfBxHealth *health_18; };
    extern uint8 sf_baseext_detonated_80116960;
    extern struct SfBxCamera **sf_baseext_gCamera_80115D84;
    extern void iBaseextExplosivesDeath(sint16 reason);
    struct SfBxNode *node;
    sint32 id;
    struct SfBxRuntime *rt;

    if (!sf_baseext_detonated_80116960) {
        for (node = (*sf_baseext_gCamera_80115D84)->objects_8c; node != 0; node = node->next_08) {
            id = node->data_00->id_14;
            if ((id & 0x2000) && (id &= 0x3FF) != 666
                && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 88) {
                rt = (struct SfBxRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[id].gobj_34;
                if (rt->health_18->health_08 > 0) {
                    iBaseextDetonateExplosives((SfBaseextObject *)rt);
                }
                break;
            }
        }
        iBaseextExplosivesDeath(1);
    }
}

/* BASEEXT 0x80148D70; authored name; prototype func_801435C0 (objective complete with objective-bit bookkeeping). */
void BaseextCompleteObjectiveBit(sint16 objective)
{
    struct SfBxObjectives { uint8 opaque00[16]; sint32 completed_10; uint8 opaque14[4]; sint32 shown_18; };
    extern struct SfBxObjectives *sf_baseext_gObjectives_8011699C;
    extern sint32 sf_baseext_msg_8014BAB0;
    extern void sf_baseext_LevelObjectiveAdd(sint32 objective, sint32 mode);
    extern void sf_baseext_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
    sint32 bit;

    if (sf_baseext_gObjectives_8011699C != 0) {
        bit = 1 << objective;
        if (!(sf_baseext_gObjectives_8011699C->shown_18 & bit)) {
            sf_baseext_LevelObjectiveAdd(objective, -1);
        }
        sf_baseext_gObjectives_8011699C->completed_10 |= bit;
    }
    if (!gMissionFailed && sf_baseext_gObjectives_8011699C != 0 && (sf_baseext_gObjectives_8011699C->completed_10 & 1)) {
        sf_baseext_SysPostMessage(0x1B, 5, gPlayerOffset, sf_baseext_msg_8014BAB0, 0, 0, 0, 0);
    }
    LevelObjectiveComplete(objective);
}

/* BASEEXT 0x80148E5C; authored name; prototype func_801436AC (player hits a missile: XA once; retail track 0x27). */
void BaseextMissileHitXA(sint16 id, sint16 by)
{
    extern uint8 sf_baseext_missile_xa_8014BACC;

    if (by == gPlayerOffset && !sf_baseext_missile_xa_8014BACC && id != 666
        && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 100) {
        sf_baseext_missile_xa_8014BACC = 1;
        SysPlayXA(0x27, 0, 1);
    }
}

/* BASEEXT 0x80148F10; authored name; prototype func_80143760 (missile destroyed: mission failed; retail reason 0). */
void BaseextMissileDetonated(sint16 id)
{
    struct SfBxVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    extern uint8 sf_baseext_detonated_80116960;
    extern uint8 sf_baseext_SysSoundIsXAPlaying(void);
    extern void sf_baseext_SysStopXA(void);
    extern void sf_baseext_LevelMissionFailed(sint32 reason, sint32 message, sint32 mode);
    extern void sf_baseext_ParticleFireWaveDeath(void);
    extern void sf_baseext_DamageKillAllPeople(sint32 by, sint32 kind);
    struct SfBxVec pos;

    if (id != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 100) {
        if (sf_baseext_SysSoundIsXAPlaying()) {
            sf_baseext_SysStopXA();
        }
        sf_baseext_detonated_80116960 = 1;
        sf_baseext_LevelMissionFailed(0, -1, 0);
        sf_baseext_ParticleFireWaveDeath();
        ObjectBigExplosionFX(id, &pos, 0x1000, 5, 10);
        sf_baseext_DamageKillAllPeople(gPlayerOffset, 0x11);
    }
}

/* BASEEXT 0x801496A0; authored name; prototype func_80144024 (spinning light: movement + flashlight on). */
void BaseextSpinLightInit(void *object)
{
    struct SfBxVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfBxMove { uint8 opaque00[224]; struct SfBxVec spin_e0; };
    struct SfBxRuntime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[8]; struct SfBxMove *move_0c; };
    extern void sf_baseext_MovementAddGobj(void *object);
    extern sint32 sf_baseext_EGSDisplayFlashlightOn(sint32 light);
    struct SfBxRuntime *rt = (struct SfBxRuntime *)object;
    struct SfBxVec spin;

    sf_baseext_MovementAddGobj(rt);
    spin.vz = 0;
    spin.vx = 0;
    spin.vy = 0xE38E3;
    rt->move_0c->spin_e0 = spin;
    sf_baseext_EGSDisplayFlashlightOn(((SfOverlayObject76 *)gameObjectsInfo)[rt->id_02].link_30);
}

/* BASEEXT 0x80147AF0; authored name; no prototype counterpart paired (level exit check: objectives 0, 1 and 2 done, else the incomplete-objectives path). */
sint32 BaseextExitCheck(void)
{
    struct SfBxObjectives { uint8 opaque00[16]; sint32 completed_10; };
    extern struct SfBxObjectives *sf_baseext_gObjectives_8011699C;
    extern void sf_baseext_LevelReportMissionFailed(void);
#define SF_BX_DONE(n) (sf_baseext_gObjectives_8011699C != 0 ? (sf_baseext_gObjectives_8011699C->completed_10 & (1 << (n))) : 0)

    if (!gMissionFailed && SF_BX_DONE(0) && SF_BX_DONE(1) && SF_BX_DONE(2)) {
        return 1;
    }
    sf_baseext_LevelReportMissionFailed();
    return 0;
#undef SF_BX_DONE
}

/* BASEEXT 0x80147D50; authored name; finds the nearby light (class 0x6B) of an object and triggers it while it is alive and lit. */
void BaseextLightTrigger(sint32 id)
{
    struct SfBxHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfBxRuntime { uint8 flags_00; uint8 opaque01[23]; struct SfBxHealth *health_18; };
    extern struct SfBxRuntime *sf_baseext_iObjectFindNearbyLight(sint32 id, sint32 cls);
    extern void sf_baseext_ObjectLightSetAlive(struct SfBxRuntime *rt, sint32 id, sint32 mode);
    struct SfBxRuntime *rt;

    rt = sf_baseext_iObjectFindNearbyLight(id, 0x6B);
    if (rt != 0 && rt->health_18->health_08 > 0 && (rt->flags_00 & 8)) {
        sf_baseext_ObjectLightSetAlive(rt, id, 0);
    }
}

/* BASEEXT 0x80148B58; authored name; starts songs 13 and 11 on the object and posts message 10. */
void BaseextAlarmStart(void *object)
{
    struct SfBxRuntime { uint8 flags_00; uint8 opaque01; sint16 id_02; };
    extern void sf_baseext_SysPlaySong(sint32 kind, sint32 song, void *from, sint32 mode);
    extern void sf_baseext_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
#define rt ((struct SfBxRuntime *)object)

    rt->flags_00 |= 8;
    sf_baseext_SysPlaySong(0, 13, rt, 0);
    sf_baseext_SysPlaySong(0, 11, rt, 0);
    sf_baseext_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
#undef rt
}

/* BASEEXT 0x80149234; authored name; locked-door string for action 12 (XA 0x4C). */
uint32 BaseextLockedMessage(sint32 entity, sint16 action)
{
    extern uint32 sf_baseext_msg_801162EC;

    if (action == 12) {
        SysPlayXA(0x4C, 0, 1);
        return sf_baseext_msg_801162EC;
    }
    return 0;
}

/* BASEEXT 0x801481F8; iBaseextInit (prototype name); prototype 0x80142B0C (level init: callbacks, objectives, charge and missile counts, specific NPC name). */
void iBaseextInit(sint32 mode)
{
    struct SfBeNpc { uint8 opaque00[71]; uint8 name_47; };
    struct SfBeAnim { uint8 opaque00[8]; uint8 flags_08; };
    struct SfBeRuntime { uint8 flags_00; uint8 opaque01[7]; struct SfBeAnim *anim_08; void *move_0c; uint8 opaque10[12]; struct SfBeNpc *npc_1c; };
    struct SfBeObject { sint32 model_00; uint8 opaque04[32]; uint16 flags_24; uint8 opaque26[10]; sint32 ref_30; struct SfBeRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfBeObjective { uint8 opaque00[16]; uint32 done_10; uint8 opaque14[4]; sint32 count_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfBeTexts { sint32 unk_00; void **texts_04; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern uint32 sf_baseext_weapons_80115FBC[];
    extern sint32 sf_baseext_npc_name_80116934;
    extern struct SfBeObjective *sf_baseext_objective_8011699C;
    extern sint32 sf_baseext_tick_801169A4;
    extern sint16 sf_baseext_half_80116A20;
    extern sint32 sf_baseext_count_80116A5C;
    extern uint8 sf_baseext_alerted_80116A95;
    extern sint16 sf_baseext_breath_80116A9C;
    extern sint16 sf_baseext_npc_id_80116AAE;
    extern sint32 sf_baseext_player_80116AB0;
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern void *sf_baseext_gObjPlayer_80116B9C;
    extern sint32 sf_baseext_npc_text_8014AEB8;
    extern struct SfBeTexts sf_baseext_data_8014AEF4;
    extern uint8 sf_baseext_fog_8014B8F8[];
    extern uint8 sf_baseext_text_8014B954[];
    extern sint32 sf_baseext_timer_8014BAAC;
    extern sint32 sf_baseext_missiles_8014BAB4;
    extern sint32 sf_baseext_armed_8014BAB8;
    extern sint32 sf_baseext_charges_8014BABC;
    extern sint32 sf_baseext_set_8014BAC0;
    extern uint8 sf_baseext_byte_8014BAC4;
    extern uint8 sf_baseext_byte_8014BAC8;
    extern uint8 sf_baseext_byte_8014BAD0;
    extern void sf_baseext_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_baseext_SysExeTickQueueTimer(void (*cb)(), sint32 ticks, sint32 arg);
    extern void sf_baseext_LevelSetEOLCallback(void (*cb)());
    extern void sf_baseext_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_baseext_LevelObjectiveAdd(sint32 a, sint32 b);
    extern sint32 sf_baseext_PathGetNumPoints(struct SfBeRuntime *rt);
    extern uint8 sf_baseext_PathObjectIsAtPoint(struct SfBeRuntime *rt, sint32 point);
    extern void sf_baseext_ObjectSetQuipObjectCallback(void (*cb)());
    extern void sf_baseext_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_baseext_SfObjectSetCallback8002D56C(void (*cb)());
    extern void sf_baseext_SfObjectSetCallback8002D57C(void (*cb)());
    extern void sf_baseext_WeaponAdd(sint32 weapon, sint32 count);
    extern void sf_baseext_WeaponSetWeaponFiredCallback(void (*cb)());
    extern void sf_baseext_DamageSetDamagedCallback(void (*cb)());
    extern void sf_baseext_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_baseext_StopSong(sint32 a, sint32 b);
    extern void sf_baseext_SetLockedStringCallback(void (*cb)());
    extern void sf_baseext_SetUseStringCallback(void (*cb)());
    extern void sf_baseext_PickupSetKeyCallback(void (*cb)());
    extern void sf_baseext_UseSetLevSpecObjCallback(void (*cb)());
    extern void sf_baseext_UseSetComputerCallback(void (*cb)());
    extern void sf_baseext_func_80092308(struct SfBeTexts *texts, sint32 *timer);
    extern void sf_baseext_EGSDisplayQueueInterrupt(void (*cb)(), sint32 a, struct SfBeAnim *anim);
    extern void sf_baseext_EGSDisplayRegisterFogScrim(void *info);
    extern void sf_baseext_func_801470A0(void);
    extern void sf_baseext_cb_801470F4();
    extern void sf_baseext_cb_80147524();
    extern void sf_baseext_cb_801476CC();
    extern void sf_baseext_func_801477E4();
    extern void sf_baseext_cb_80147A54();
    extern void sf_baseext_cb_80147AF0();
    extern void sf_baseext_cb_80147B58();
    extern void sf_baseext_cb_80147B7C();
    extern void sf_baseext_cb_80147DBC();
    extern void sf_baseext_cb_80147F28();
    extern void sf_baseext_func_80147F98();
    extern void sf_baseext_cb_801480C8();
    extern void sf_baseext_cb_801480D0();
    extern void sf_baseext_cb_801480F0();
    extern void sf_baseext_cb_80148120();
    extern void sf_baseext_cb_801481BC();
    extern void sf_baseext_func_8014A424(void);
    struct SfBeAnim *anim;
    struct SfBeRuntime *rt;
    int i;
    int type;
    uint8 armed;
    uint32 *words;
    sint32 bit;
    sint32 misalign;
    sint32 word;
    uint32 mask;
    struct SfBeObject *info;

    anim = sfBeInfo[sf_baseext_player_80116AB0].gobj_34->anim_08;
    sf_baseext_EGSDisplayRegisterFogScrim(sf_baseext_fog_8014B8F8);
    sf_baseext_timer_8014BAAC = 0;
    sf_baseext_charges_8014BABC = 0;
    sf_baseext_set_8014BAC0 = 0;
    sf_baseext_byte_8014BAC8 = 0;
    sf_baseext_byte_8014BAC4 = 1;
    sf_baseext_func_8014A424();
    sf_baseext_breath_80116A9C = 1;
    sf_baseext_data_8014AEF4.texts_04[0] = sf_baseext_text_8014B954;
    sf_baseext_func_80092308(&sf_baseext_data_8014AEF4, &sf_baseext_timer_8014BAAC);
    if (sf_baseext_objective_8011699C->count_18 == 0) {
        sf_baseext_LevelObjectiveAdd(0, -1);
        sf_baseext_LevelObjectiveAdd(1, -1);
        sf_baseext_LevelObjectiveAdd(3, -1);
        if (sf_baseext_objective_8011699C != 0) {
            sf_baseext_objective_8011699C->flags_24 |= 1;
        }
    }
    sf_baseext_DamageSetDamagedCallback(sf_baseext_cb_801470F4);
    sf_baseext_DamageSetDestroyedCallback(sf_baseext_cb_80147524);
    sf_baseext_LevelSetEOLCallback(sf_baseext_cb_80147AF0);
    sf_baseext_LevelSetObjectiveInstructionsCallback(sf_baseext_cb_80147B58);
    sf_baseext_UseSetLevSpecObjCallback(sf_baseext_cb_80147B7C);
    sf_baseext_UseSetComputerCallback(sf_baseext_cb_80147DBC);
    sf_baseext_ObjectSetQuipObjectCallback(sf_baseext_cb_80147F28);
    sf_baseext_ObjectSetSpecialObjectCallback(sf_baseext_func_80147F98);
    sf_baseext_SfObjectSetCallback8002D56C(sf_baseext_cb_801480C8);
    sf_baseext_SfObjectSetCallback8002D57C(sf_baseext_cb_801480D0);
    sf_baseext_SetLockedStringCallback(sf_baseext_cb_801480F0);
    sf_baseext_SetUseStringCallback(sf_baseext_cb_80148120);
    sf_baseext_PickupSetKeyCallback(sf_baseext_cb_801481BC);
    sf_baseext_WeaponSetWeaponFiredCallback(sf_baseext_cb_80147A54);
    sf_baseext_EGSDisplayQueueInterrupt(sf_baseext_cb_801476CC, 0x28, anim);
    sf_baseext_StopSong(0, 0x1C);
    sf_baseext_StopSong(0, 0xF);
    sf_baseext_byte_8014BAD0 = mode == 3;
    if (sf_baseext_timer_8014BAAC != 0) {
        if (sf_baseext_timer_8014BAAC != 1) {
            sf_baseext_SysExeTickQueueTimer(sf_baseext_func_801477E4, sf_baseext_timer_8014BAAC - sf_baseext_tick_801169A4, 0);
        } else {
            sf_baseext_func_801477E4(sf_baseext_gObjPlayer_80116B9C);
        }
    }
    sf_baseext_byte_8014BAD0 = 1;
    for (i = 0; i < sf_baseext_count_80116A5C; i++) {
        rt = sfBeInfo[i].gobj_34;
        type = i == 666 ? 666 : sf_baseext_models_80116B98[sfBeInfo[i].model_00].type_00;
        if (!sf_baseext_alerted_80116A95 && i != 666 && sf_baseext_models_80116B98[sfBeInfo[i].model_00].type_00 == 0x6E) {
            sf_baseext_SysPostMessage(0x14, 2, 0xFFFE, i, 0, 0, 0, 0);
        } else if (type == 0x58) {
            sf_baseext_charges_8014BABC++;
            if (rt->flags_00 & 0x20) {
                sf_baseext_set_8014BAC0++;
                rt->anim_08->flags_08 &= ~8;
            }
        } else if (type == 0x64) {
            armed = (*(uint32 *)rt & 0x28) == 0x20;
            sf_baseext_missiles_8014BAB4++;
            if (armed) {
                if (rt->move_0c != 0 && !sf_baseext_PathObjectIsAtPoint(rt, sf_baseext_PathGetNumPoints(rt) - 1)) {
                    armed = 0;
                }
                if (armed) {
                    sf_baseext_armed_8014BAB8++;
                }
            }
        } else if (type == 0x5F) {
            if (sfBeInfo[i].ref_30 == -1) {
                info = &sfBeInfo[(sint16)i];
                if (info->flags_24 & 0x20) {
                    sf_baseext_func_80147F98((sint16)i);
                }
            }
        }
    }
    if (sf_baseext_objective_8011699C == 0 || !(sf_baseext_objective_8011699C->done_10 & 1)) {
        words = sf_baseext_weapons_80115FBC;
        bit = 0x18;
        misalign = (uint32)words & 3;
        if (misalign) {
            bit = misalign * 8 + 0x18;
            words = (uint32 *)((uint32)words & ~3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 0x1F);
        if (!(words[word] & mask)) {
            sf_baseext_WeaponAdd(0x18, sf_baseext_charges_8014BABC);
        }
    }
    sf_baseext_func_801470A0();
    if (sf_baseext_npc_id_80116AAE != -1 && sf_baseext_npc_id_80116AAE != 666 &&
        sf_baseext_models_80116B98[sfBeInfo[sf_baseext_npc_id_80116AAE].model_00].type_00 == 1) {
        sf_baseext_npc_name_80116934 = sf_baseext_npc_text_8014AEB8;
        sfBeInfo[sf_baseext_npc_id_80116AAE].gobj_34->npc_1c->name_47 = 0xB;
    }
    sf_baseext_half_80116A20 = 11;
}

/* BASEEXT 0x80148958; iBaseext2Init (prototype name); prototype 0x80143258 (second-part level init: callbacks and charge objects). */
void iBaseext2Init(sint32 mode)
{
    struct SfBeAnim { uint8 opaque00[8]; uint8 flags_08; };
    struct SfBeRuntime { uint8 flags_00; uint8 opaque01[7]; struct SfBeAnim *anim_08; };
    struct SfBeObject { sint32 model_00; uint8 opaque04[48]; struct SfBeRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfBeObjective { uint8 opaque00[36]; uint32 flags_24; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern struct SfBeObjective *sf_baseext_objective_8011699C;
    extern sint16 sf_baseext_half_80116A20;
    extern sint32 sf_baseext_count_80116A5C;
    extern sint16 sf_baseext_breath_80116A9C;
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern void *sf_baseext_gObjPlayer_80116B9C;
    extern uint8 sf_baseext_data_8014AEF4[];
    extern uint8 sf_baseext_fog_8014B8F8[];
    extern uint8 sf_baseext_byte_8014BAC8;
    extern uint8 sf_baseext_byte_8014BAD0;
    extern void sf_baseext_SysLevelHook_80017ED8(sint32 a, sint32 b);
    extern void sf_baseext_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_baseext_SfObjectSetCallback8002D56C(void (*cb)());
    extern void sf_baseext_SfObjectSetCallback8002D57C(void (*cb)());
    extern void sf_baseext_InterfaceStartCountdownAfterGameCam(sint32 a, sint32 b, void (*cb)());
    extern void sf_baseext_DamageSetDamagedCallback(void (*cb)());
    extern void sf_baseext_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_baseext_StopSong(sint32 a, sint32 b);
    extern void sf_baseext_func_80092308(void *data, sint32 b);
    extern void sf_baseext_EGSDisplayRegisterFogScrim(void *info);
    extern void sf_baseext_damaged_801470F4();
    extern void sf_baseext_func_801477E4(void *player);
    extern void sf_baseext_objective_80147B58();
    extern void sf_baseext_cb_801480C8();
    extern void sf_baseext_cb_801480D0();
    extern void sf_baseext_countdown_80148824();
    extern void sf_baseext_destroyed_80148928();
    extern void sf_baseext_func_8014A424(void);
    struct SfBeObject *info;
    struct SfBeRuntime *rt;
    sint16 i;

    sf_baseext_EGSDisplayRegisterFogScrim(sf_baseext_fog_8014B8F8);
    sf_baseext_byte_8014BAC8 = 0;
    sf_baseext_InterfaceStartCountdownAfterGameCam(180, 0, sf_baseext_countdown_80148824);
    sf_baseext_func_8014A424();
    sf_baseext_breath_80116A9C = 1;
    sf_baseext_func_80092308(sf_baseext_data_8014AEF4, 0);
    sf_baseext_StopSong(0, 0x1C);
    sf_baseext_StopSong(0, 0xF);
    sf_baseext_byte_8014BAD0 = mode == 3;
    sf_baseext_func_801477E4(sf_baseext_gObjPlayer_80116B9C);
    sf_baseext_SysLevelHook_80017ED8(4, -1);
    if (sf_baseext_objective_8011699C) {
        sf_baseext_objective_8011699C->flags_24 |= 3;
    }
    sf_baseext_DamageSetDamagedCallback(sf_baseext_damaged_801470F4);
    sf_baseext_DamageSetDestroyedCallback(sf_baseext_destroyed_80148928);
    sf_baseext_LevelSetObjectiveInstructionsCallback(sf_baseext_objective_80147B58);
    sf_baseext_SfObjectSetCallback8002D56C(sf_baseext_cb_801480C8);
    sf_baseext_SfObjectSetCallback8002D57C(sf_baseext_cb_801480D0);
    for (i = 0; i < sf_baseext_count_80116A5C; i++) {
        if (i != 666) {
            if (sf_baseext_models_80116B98[sfBeInfo[i].model_00].type_00 == 0x58) {
                rt = sfBeInfo[i].gobj_34;
                rt->anim_08->flags_08 &= ~8;
                rt->flags_00 |= 0x20;
            }
        }
    }
    sf_baseext_half_80116A20 = 11;
}

/* BASEEXT 0x80147F98; authored name; prototype counterpart of the special-object callback (state change on linked objects). */
void BaseextSpecialObject(sint16 id)
{
    struct SfBeObject { sint32 model_00; uint8 opaque04[36]; sint32 state_28; uint8 opaque2c[4]; sint32 ref_30; uint8 opaque34[24]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern uint8 sf_baseext_byte_8014BAC4;
    extern void sf_baseext_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_baseext_ObjectUpdateAmbientObjectSetting(sint16 id, sint32 type);
    extern void sf_baseext_func_8014A424(void);
    extern void sf_baseext_func_8014A59C(void);
    sint32 ref;
    sint32 type;
    sint32 state;

    ref = sfBeInfo[id].ref_30;
    if (ref != -1) {
        type = ref == 666 ? 666 : sf_baseext_models_80116B98[sfBeInfo[ref].model_00].type_00;
        if (type == 0x1D) {
            sf_baseext_LevelObjectiveAdd(2, id);
        }
    } else {
        state = sfBeInfo[id].state_28;
        sf_baseext_ObjectUpdateAmbientObjectSetting(id, 0x5F);
        if (state == 2) {
            if (!sf_baseext_byte_8014BAC4) {
                sf_baseext_byte_8014BAC4 = 1;
                sf_baseext_func_8014A424();
            }
        } else if (sf_baseext_byte_8014BAC4) {
            sf_baseext_byte_8014BAC4 = 0;
            sf_baseext_func_8014A59C();
        }
    }
}

/* BASEEXT 0x80148BD4; authored name; prototype counterpart of the alarm switch callback (path, message, alarm song, linked alarm start). */
void BaseextAlarmSwitch(void *object)
{
    struct SfBeSwitch { uint8 flags_00; uint8 opaque01; sint16 id_02; };
    struct SfBeObject { uint8 opaque00[48]; sint32 ref_30; void *gobj_34; uint8 opaque38[20]; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern void sf_baseext_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_baseext_PathHandleEx(void *object, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, uint8 *done);
    extern void sf_baseext_SysPlaySong(sint32 a, sint32 b, void *object, sint32 d);
    extern void sf_baseext_StopSong(sint32 a, sint32 b);
    extern uint8 sf_baseext_PickupIsUseMsgActive(sint16 id);
    extern void BaseextAlarmStart(void *gobj);
    struct SfBeSwitch *sw;
    uint8 done;
    sint32 ref;

    sw = object;
    sf_baseext_PathHandleEx(sw, 0, 1, 1, -1, -1, &done);
    if (!done) {
        sf_baseext_SysPostMessage(10, 4, sw->id_02, sw->id_02, 0, 0, 0, 0);
        return;
    }
    sw->flags_00 &= 0xE7;
    if ((sw->flags_00 & 0x40) && !sf_baseext_PickupIsUseMsgActive(sw->id_02)) {
        sf_baseext_SysPostMessage(0x12, 5, sw->id_02, sw->id_02, 0, 0, 0, 0);
    }
    sf_baseext_StopSong(0, 11);
    sf_baseext_SysPlaySong(0, 12, sw, 0);
    ref = sfBeInfo[sw->id_02].ref_30;
    if (ref != -1) {
        BaseextAlarmStart(sfBeInfo[ref].gobj_34);
    }
}

/* BASEEXT 0x80148FFC; authored name; prototype counterpart of the missile-armed check. */
void BaseextMissileArmed(sint16 id)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void StringInteractObjectsRemaining(char *out, char *many, char *one, sint32 left);
    extern char BaseextMissileText[];
    extern char *BaseextMissileFormats[2]; /* plural and singular */
#endif
    struct SfBeObject { sint32 model_00; uint8 opaque04[72]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern sint32 sf_baseext_text_8014AED4;
    extern sint32 sf_baseext_missiles_8014BAB4;
    extern sint32 sf_baseext_armed_8014BAB8;
    extern void sf_baseext_SysPlayXA(sint32 track, sint32 entity, sint32 force);
    extern void sf_baseext_SysSoundQueueXA(sint32 a, sint32 track);
    extern void sf_baseext_sub_8008B9B4(sint32 text, sint32 count);
    extern void sf_baseext_StringContactMeiXingMsg(void);
    sint32 armed;

    if (id != 666 && sf_baseext_models_80116B98[sfBeInfo[id].model_00].type_00 == 100) {
        armed = ++sf_baseext_armed_8014BAB8;
        if (armed < sf_baseext_missiles_8014BAB4) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
            StringInteractObjectsRemaining(BaseextMissileText, BaseextMissileFormats[0], BaseextMissileFormats[1], sf_baseext_missiles_8014BAB4 - armed);
#else
            sf_baseext_sub_8008B9B4(sf_baseext_text_8014AED4, sf_baseext_missiles_8014BAB4 - armed);
#endif
            BaseextObjectivesRemainingB();
            if (sf_baseext_armed_8014BAB8 == 1) {
                sf_baseext_SysSoundQueueXA(-1, 0x22);
                sf_baseext_StringContactMeiXingMsg();
            }
        } else {
            BaseextObjectivesRemainingB();
            sf_baseext_SysPlayXA(0x23, 0, 1);
            BaseextCompleteObjectiveBit(0);
        }
    }
}

/* BASEEXT 0x8014927C; authored name; prototype counterpart of the use-string callback (switch and elevator texts). */
sint32 BaseextUseText(sint16 id)
{
    struct SfBeRuntime { uint8 opaque00[34]; uint8 state_22; };
    struct SfBeObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfBeRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern sint32 sf_baseext_gElevatorCallSwitchMsg;
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern sint32 sf_baseext_text_8014AEC8;
    extern sint32 sf_baseext_text_8014AED0;
    sint32 ref;
    sint32 type;

    if (id != 666 && sf_baseext_models_80116B98[sfBeInfo[id].model_00].type_00 == 100) {
        return sf_baseext_text_8014AED0;
    }
    if (sfBeInfo[id].gobj_34->state_22 == 14) {
        ref = sfBeInfo[id].ref_30;
        if (ref != -1) {
            type = ref == 666 ? 666 : sf_baseext_models_80116B98[sfBeInfo[ref].model_00].type_00;
            if (type == 100) {
                return sf_baseext_text_8014AEC8;
            }
            if (type == 12) {
                return sf_baseext_gElevatorCallSwitchMsg;
            }
        }
    }
    return 0;
}

/* BASEEXT 0x80147B7C; authored name; prototype counterpart of the level-specific use callback (charge placement count, XA cues, objective completion). */
void BaseextUseLevSpecObj(sint16 id)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void StringInteractObjectsRemaining(char *out, char *many, char *one, sint32 left);
    extern char BaseextChargeText[];
    extern char *BaseextChargeFormats[2]; /* plural and singular */
#endif
    struct SfBeObject { sint32 model_00; uint8 opaque04[72]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfBeHealth { uint8 opaque00[8]; sint16 value_08; };
    struct SfBeState { uint8 opaque00[8]; uint8 mode_08; };
    struct SfBePlayer { uint8 opaque00[16]; struct SfBeState *state_10; uint8 opaque14[4]; struct SfBeHealth *health_18; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern struct SfBePlayer *sf_baseext_gObjPlayer_80116B9C;
    extern char *sf_baseext_text_801162E0;
    extern uint8 sf_baseext_byte_80116B24;
    extern sint32 sf_baseext_counter_8014AEC0;
    extern sint32 sf_baseext_timer_8014BAAC;
    extern sint32 sf_baseext_charges_8014BABC;
    extern sint32 sf_baseext_set_8014BAC0;
    extern void sf_baseext_sub_8008B9B4(sint32 counter, sint32 remaining);
    extern void sf_baseext_func_801470A0(void);
    extern void sf_baseext_SysPlayXA(sint32 track, sint32 a, sint32 b);
    extern void sf_baseext_WeaponSpecialUse(sint32 weapon);
    extern void sf_baseext_SaveInternalTimer(sint32 timer);
    extern sint32 sf_baseext_strlen(char *text);
    extern void sf_baseext_sub_80017530(char *text, sint32 width);
    extern void sf_baseext_sub_80092808(void);
    extern void sf_baseext_sub_800453A4(sint32 weapon);
    extern void sf_baseext_LevelObjectiveComplete(sint32 objective);

    if (id == 666 || sf_baseext_models_80116B98[sfBeInfo[id].model_00].type_00 != 0x58) {
        return;
    }
    if (++sf_baseext_set_8014BAC0 < sf_baseext_charges_8014BABC) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        StringInteractObjectsRemaining(BaseextChargeText, BaseextChargeFormats[0], BaseextChargeFormats[1], sf_baseext_charges_8014BABC - sf_baseext_set_8014BAC0);
#else
        sf_baseext_sub_8008B9B4(sf_baseext_counter_8014AEC0, sf_baseext_charges_8014BABC - sf_baseext_set_8014BAC0);
#endif
        sf_baseext_func_801470A0();
        if (sf_baseext_set_8014BAC0 == 1) {
            sf_baseext_SysPlayXA(0x20, 0, 1);
        }
        sf_baseext_WeaponSpecialUse(0x18);
        if (sf_baseext_byte_80116B24) {
            return;
        }
        sf_baseext_SaveInternalTimer(sf_baseext_timer_8014BAAC);
        if (sf_baseext_byte_80116B24) {
            return;
        }
        if (sf_baseext_gObjPlayer_80116B9C->health_18->value_08 <= 0) {
            return;
        }
        if (sf_baseext_gObjPlayer_80116B9C->state_10->mode_08 == 6) {
            return;
        }
        sf_baseext_sub_80017530(sf_baseext_text_801162E0, sf_baseext_strlen(sf_baseext_text_801162E0) * 2 + 24);
        sf_baseext_sub_80092808();
        return;
    }
    sf_baseext_func_801470A0();
    sf_baseext_sub_800453A4(0x18);
    sf_baseext_SysPlayXA(0x21, 0, 1);
    if (!sf_baseext_byte_80116B24) {
        sf_baseext_SaveInternalTimer(sf_baseext_timer_8014BAAC);
    }
    sf_baseext_LevelObjectiveComplete(0);
}

/* BASEEXT 0x801493CC; authored name; prototype iBunkerInit (bunker level init: texture animation, objectives, song stops, level callbacks, missile/switch census). */
void BaseextBunkerInit(sint32 mode)
{
    struct SfBeTexAnim { uint8 opaque00[8]; uint8 rate_08; uint8 rate_09; };
    struct SfBeObject { sint32 model_00; uint8 opaque04[48]; uint32 *gobj_34; uint8 opaque38[20]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfBeObjective { uint8 opaque00[24]; sint32 count_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfBeTexts { sint32 unk_00; void **texts_04; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern struct SfBeObjective *sf_baseext_objective_8011699C;
    extern sint16 sf_baseext_half_80116A20;
    extern sint32 sf_baseext_count_80116A5C;
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern void *sf_baseext_gObjPlayer_80116B9C;
    extern uint8 sf_baseext_anim_8014AED8[];
    extern uint8 sf_baseext_anim_8014AEDC[];
    extern struct SfBeTexts sf_baseext_data_8014AF1C;
    extern uint8 sf_baseext_text_8014B994[];
    extern sint32 sf_baseext_switch_8014BAB0;
    extern sint32 sf_baseext_missiles_8014BAB4;
    extern sint32 sf_baseext_armed_8014BAB8;
    extern uint8 sf_baseext_byte_8014BACC;
    extern uint8 sf_baseext_byte_8014BAD0;
    extern void sf_baseext_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_baseext_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_baseext_DamageSetDamagedCallback(void (*cb)());
    extern void sf_baseext_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_baseext_StopSong(sint32 a, sint32 b);
    extern void sf_baseext_func_8006D3BC(sint32 a);
    extern void sf_baseext_SetLockedStringCallback(void (*cb)());
    extern void sf_baseext_SetUseStringCallback(void (*cb)());
    extern void sf_baseext_UseSetLevSpecObjCallback(void (*cb)());
    extern void sf_baseext_UseSetComputerCallback(void (*cb)());
    extern void sf_baseext_func_80092308(struct SfBeTexts *texts, sint32 *timer);
    extern struct SfBeTexAnim *sf_baseext_EGSDisplayInitTextureAnimation(void *a, void *b, sint32 c, sint32 d, sint32 e);
    extern void sf_baseext_func_801477E4();
    extern void sf_baseext_cb_80147B58();
    extern void sf_baseext_cb_80148E5C();
    extern void sf_baseext_cb_80148F10();
    extern void sf_baseext_cb_80148FFC();
    extern void sf_baseext_cb_80149100();
    extern void sf_baseext_cb_80149234();
    extern void sf_baseext_cb_8014927C();
    struct SfBeTexAnim *texAnim;
    uint32 *rt;
    uint32 flags;
    int i;
    int type;

    texAnim = sf_baseext_EGSDisplayInitTextureAnimation(sf_baseext_anim_8014AED8, sf_baseext_anim_8014AEDC, 6, 3, 0);
    texAnim->rate_09 = 0x10;
    texAnim->rate_08 = 0x10;
    sf_baseext_switch_8014BAB0 = -1;
    sf_baseext_missiles_8014BAB4 = 0;
    sf_baseext_armed_8014BAB8 = 0;
    sf_baseext_byte_8014BACC = 0;
    sf_baseext_data_8014AF1C.texts_04[0] = sf_baseext_text_8014B994;
    sf_baseext_func_80092308(&sf_baseext_data_8014AF1C, 0);
    sf_baseext_StopSong(0, 0x1C);
    sf_baseext_StopSong(0, 0xF);
    sf_baseext_byte_8014BAD0 = mode == 3;
    sf_baseext_func_801477E4(sf_baseext_gObjPlayer_80116B9C);
    if (sf_baseext_objective_8011699C->count_18 == 0) {
        sf_baseext_LevelObjectiveAdd(0, -1);
        sf_baseext_LevelObjectiveAdd(1, -1);
        if (sf_baseext_objective_8011699C != 0) {
            sf_baseext_objective_8011699C->flags_24 |= 1;
        }
    }
    sf_baseext_DamageSetDamagedCallback(sf_baseext_cb_80148E5C);
    sf_baseext_DamageSetDestroyedCallback(sf_baseext_cb_80148F10);
    sf_baseext_LevelSetObjectiveInstructionsCallback(sf_baseext_cb_80147B58);
    sf_baseext_UseSetLevSpecObjCallback(sf_baseext_cb_80148FFC);
    sf_baseext_UseSetComputerCallback(sf_baseext_cb_80149100);
    sf_baseext_SetLockedStringCallback(sf_baseext_cb_80149234);
    sf_baseext_SetUseStringCallback(sf_baseext_cb_8014927C);
    for (i = 0; i < sf_baseext_count_80116A5C; i++) {
        rt = sfBeInfo[i].gobj_34;
        type = i == 666 ? 666 : sf_baseext_models_80116B98[sfBeInfo[i].model_00].type_00;
        if (type == 100) {
            flags = *rt;
            sf_baseext_missiles_8014BAB4++;
            if ((flags & 0x28) == 0x20) {
                sf_baseext_armed_8014BAB8++;
            }
        } else if (type == 12) {
            sf_baseext_switch_8014BAB0 = i;
        }
    }
    BaseextObjectivesRemainingB();
    sf_baseext_half_80116A20 = 2;
    sf_baseext_func_8006D3BC(100);
}

/* BASEEXT 0x80149100; authored name; prototype func_80143994 (switch-use callback: light trigger or alarm start by linked object type). */
sint32 BaseextUseSwitch(sint16 id)
{
    struct SfBeObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; void *gobj_34; uint8 opaque38[20]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern sint32 sf_baseext_sound_8014AECC;
    extern void sf_baseext_func_80085D04(sint32 a, sint32 b);
    extern void BaseextLightTrigger(sint32 id);
    extern void BaseextAlarmStart(void *gobj);
    sint32 ref;
    sint32 type;

    ref = sfBeInfo[id].ref_30;
    if (ref != -1) {
        type = ref == 666 ? 666 : sf_baseext_models_80116B98[sfBeInfo[ref].model_00].type_00;
        if (type == 18) {
            BaseextLightTrigger((sint32)sfBeInfo[id].gobj_34);
            return 1;
        }
        if (type == 100) {
            BaseextAlarmStart(sfBeInfo[ref].gobj_34);
            sf_baseext_func_80085D04(sf_baseext_sound_8014AECC, 0);
            return 0;
        }
    }
    return 3;
}

/* BASEEXT 0x80147DBC; authored name; light-switch use callback (light trigger, XA 29, objective update by linked object type). */
sint32 BaseextUseLight(sint16 id)
{
    struct SfBeGobj { uint8 opaque00[34]; uint8 state_22; };
    struct SfBeObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfBeGobj *gobj_34; uint8 opaque38[20]; };
    struct SfBeModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfBeObject *sfBeInfo __asm__("gameObjectsInfo");
    extern uint8 sf_baseext_flag_80116B24;
    extern struct SfBeModel *sf_baseext_models_80116B98;
    extern sint32 sf_baseext_word_8014BAAC;
    extern void sf_baseext_func_80017C24(sint32 a);
    extern void sf_baseext_SysPlayXA(sint32 a, sint32 b, sint32 c);
    extern void sf_baseext_func_800923E8(sint32 a);
    extern void BaseextLightTrigger(sint32 id);
    sint32 ref;
    sint32 type;

    ref = sfBeInfo[id].ref_30;
    if (ref != -1) {
        type = ref == 666 ? 666 : sf_baseext_models_80116B98[sfBeInfo[ref].model_00].type_00;
        if (type != 125) {
            if (sfBeInfo[ref].gobj_34->state_22 == 9) {
                return 1;
            }
        } else {
            BaseextLightTrigger((sint32)sfBeInfo[id].gobj_34);
            sf_baseext_SysPlayXA(29, 0, 1);
            if (sf_baseext_flag_80116B24 == 0) {
                sf_baseext_func_800923E8(sf_baseext_word_8014BAAC);
            }
            sf_baseext_func_80017C24(2);
            return sf_baseext_flag_80116B24 == 0;
        }
    }
    return 3;
}

/* BASEEXT 0x8014AB64; authored name after the prototype main ParticleBreath (SIPHON.MAP); retail moved the breath puff into the cold-level overlays (demo MAP label SfPuBreathA). */
void BaseextParticleBreath(sint32 id)
{
#define SHIFT_TO_ZERO(x, n) ((x) >= 0 ? (x) >> (n) : -(-(x) >> (n)))
    struct SfBrVec { sint32 vx, vy, vz; };
    struct SfBrFrame { sint16 m[3][3]; sint16 pad12; struct SfBrVec pos; };
    struct SfBrAnim { uint8 pad00[24]; struct SfBrFrame **frames; };
    struct SfBrRuntime { uint8 pad00[8]; struct SfBrAnim *anim; };
    struct SfBrObject { uint8 pad00[52]; struct SfBrRuntime *runtime; uint8 tail[20]; };
    struct SfBrGroup { uint8 pad00[28]; sint16 unk1C; sint16 head; uint8 pad20[3]; uint8 unk23; uint8 pad24[2]; uint8 unk26; };
    struct SfBrParticle {
        struct SfBrVec pos; sint32 pad0C; struct SfBrVec vel; uint8 pad1C[8];
        sint16 state; sint16 pad26; uint8 prim[56]; sint16 unk60; sint16 pad62; sint16 unk64; sint16 pad66;
    };
    extern sint32 gPlayerOffset, gParticleSmokeSize;
    extern struct SfBrObject *sf_breath_gameObjectsInfo;
    extern sint32 sf_breath_gSniperMode;
    extern struct SfBrTextures { void *sprite; uint8 unk04[12]; uint16 unk10; uint16 pad12; } sf_breath_textures_8010C254;
    extern struct SfBrParticle sf_breath_particles_80137740[];
    extern void sf_breath_LifeColorNoInfrared(sint32 life, sint32 color);
    extern struct SfBrGroup *sf_breath_iParticleExplosion(sint32 owner, struct SfBrVec *pos, sint32 count, sint32 kind, sint32 a, sint32 b, sint32 c);
    extern sint32 sf_breath_AnimSide(struct SfBrAnim *anim);
    extern sint32 sf_breath_rand(void);
    extern void sf_breath_SetSpriteTransparency(void *prim, sint32 on);
    struct SfBrVec dir;
    struct SfBrVec pos;
    struct SfBrRuntime *gobj = sf_breath_gameObjectsInfo[id].runtime;
    struct SfBrGroup *g;
    struct SfBrParticle *p;
    sint32 side;

    if (id == gPlayerOffset && sf_breath_gSniperMode) {
        return;
    }
    pos.vx = gobj->anim->frames[0]->pos.vx;
    pos.vy = gobj->anim->frames[0]->pos.vy;
    pos.vz = gobj->anim->frames[0]->pos.vz;
    pos.vy = -pos.vy + 8;
    dir.vx = gobj->anim->frames[0]->m[0][2];
    dir.vy = gobj->anim->frames[0]->m[1][2];
    dir.vz = gobj->anim->frames[0]->m[2][2];
    dir.vy = -dir.vy;
    sf_breath_LifeColorNoInfrared(8, 0x1E1E1E);
    gParticleSmokeSize = 0x10;
    g = sf_breath_iParticleExplosion(-1, &pos, 1, 0, -1, 0xFFF, 0);
    if (g != 0) {
        g->unk23 = 3;
        p = &sf_breath_particles_80137740[g->head];
        side = sf_breath_AnimSide(gobj->anim);
        g->unk26 = side;
        if (id == gPlayerOffset) {
            g->unk26 = side + 0x1E;
        }
        g->unk1C = 3;
        p->unk64 = sf_breath_textures_8010C254.unk10 - 1;
        p->vel.vx = -SHIFT_TO_ZERO(dir.vx, 10);
        p->vel.vy = -dir.vy << 2;
        p->vel.vz = -SHIFT_TO_ZERO(dir.vz, 10);
        p->pos.vx = pos.vx + (p->vel.vx << 2);
        p->pos.vy = pos.vy;
        p->pos.vz = pos.vz + (p->vel.vz << 2);
        p->state = (sf_breath_rand() & 7) + 12;
        p->unk60 = p->state;
        sf_breath_SetSpriteTransparency(p->prim, 1);
    }
#undef SHIFT_TO_ZERO
}

/* BASEEXT 0x80149790; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); alert-light message handler (jump table 0x80146E8C in D_BASEEXT_80146E8C). */
void ALERTLIGHTObjDispatch(void *message)
{
    struct SfBxaMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; };
    struct SfBxaAnim { uint8 opaque00[9]; uint8 rate_09; uint8 opaque0a[2]; void *frame_0c; uint8 opaque10[8]; sint32 unk_18; };
    struct SfBxaHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfBxaPath { uint8 opaque00[4]; sint32 cur_y_04; };
    struct SfBxaGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfBxaAnim *anim_08; struct SfBxaPath *path_0c;
        void *cas_10; uint8 opaque14[4]; struct SfBxaHealth *health_18; uint8 opaque1c[5]; uint8 unk_21; uint8 unk_22; uint8 flags23_23; };
    struct SfBxaObj { uint8 opaque00[48]; void *ref_30; struct SfBxaGobj *runtime_34; uint8 opaque38[20]; };
    extern struct SfBxaObj *sf_bxal_info;
    extern uint8 sf_bxal_target_8014B9D4[];
    extern void sf_bxal_SpinLightInit(struct SfBxaGobj *gobj);
    extern void sf_bxal_RemoveFlashlightObject(struct SfBxaGobj *gobj);
    extern void sf_bxal_ConfigureFlashlight(struct SfBxaGobj *gobj, void *light);
    extern void sf_bxal_CobjAddBulletCollisionBoxGobj(struct SfBxaGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_bxal_CobjRemoveBulletCollisionBoxGobj(struct SfBxaGobj *gobj);
    extern void sf_bxal_EGSAnimHideDetailDef(struct SfBxaAnim *anim);
    extern void sf_bxal_EGSAnimShowDetailDef(struct SfBxaAnim *anim);
    extern void sf_bxal_TargetInitGobj(struct SfBxaGobj *gobj, void *target, sint32 a, sint32 b);
    extern void sf_bxal_MovementGobjInit(struct SfBxaGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_bxal_PhysicsGobjBasicInit(struct SfBxaGobj *gobj, sint32 a, sint32 b);
    extern void sf_bxal_CollisionGobjBasicInit(struct SfBxaGobj *gobj, sint32 y, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void *sf_bxal_EGSMemMalloc(sint32 size);
    extern void sf_bxal_EGSDisplayFlashlightFrame(void *light, void *frame, sint32 a);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    struct SfBxaMsg *msg = (struct SfBxaMsg *)message;
    struct SfBxaGobj *rt;
    void *light;

    rt = sf_bxal_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 6:
        rt->flags0_00 |= 0x40;
        if (rt->health_18->health_08 > 0 && (rt->flags0_00 & 2)) {
            sf_bxal_SpinLightInit(rt);
        }
        sf_bxal_CobjAddBulletCollisionBoxGobj(rt, 1, 0, 0);
        break;
    case 5:
        rt->flags0_00 &= ~0x40;
        if (rt->health_18->health_08 > 0 && (rt->flags0_00 & 2)) {
            sf_bxal_RemoveFlashlightObject(rt);
        }
        sf_bxal_CobjRemoveBulletCollisionBoxGobj(rt);
        break;
    case 13:
    case 42:
        if (rt->health_18->health_08 <= 0) {
            rt->flags23_23 |= 2;
            rt->flags0_00 &= ~2;
            sf_bxal_RemoveFlashlightObject(rt);
        }
        break;
    case 20:
        if (rt->health_18->health_08 > 0) {
            rt->flags0_00 ^= 2;
            if (rt->flags0_00 & 2) {
                sf_bxal_EGSAnimHideDetailDef(rt->anim_08);
                if (rt->flags0_00 & 0x40) {
                    sf_bxal_SpinLightInit(rt);
                }
            } else {
                sf_bxal_EGSAnimShowDetailDef(rt->anim_08);
                if (rt->flags0_00 & 0x40) {
                    sf_bxal_RemoveFlashlightObject(rt);
                }
            }
        }
        break;
    case 2:
        LevelCreateGOBJ(rt->id_02, 0);
        rt->unk_22 = 0xC;
        sf_bxal_TargetInitGobj(rt, sf_bxal_target_8014B9D4, 0, 0);
        rt->cas_10 = 0;
        rt->unk_21 = 0xA0;
        rt->anim_08->unk_18 = 0;
        rt->anim_08->rate_09 = 0x17;
        rt->flags0_00 |= 2;
        rt->flags0_00 &= ~0xC0;
        sf_bxal_MovementGobjInit(rt, 0, 0, 0, 0);
        sf_bxal_PhysicsGobjBasicInit(rt, 0x2000, 1);
        sf_bxal_CollisionGobjBasicInit(rt, rt->path_0c->cur_y_04, 0x666, 0x1000, 0x800, 0);
        light = sf_bxal_EGSMemMalloc(0x40);
        sf_bxal_info[rt->id_02].ref_30 = light;
        sf_bxal_ConfigureFlashlight(rt, light);
        sf_bxal_EGSDisplayFlashlightFrame(light, rt->anim_08->frame_0c, 0);
        break;
    }
}

/* BASEEXT 0x80149A64; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); sweeping spotlight message handler (jump table 0x80146F34 in D_BASEEXT_80146E8C); flags1 low 7 bits are the switch-off timer. */
void SPOTLIGHTObjDispatch(void *message)
{
    struct SfBxsVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfBxsMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; };
    struct SfBxsFrame { uint8 opaque00[20]; struct SfBxsVec pos_14; };
    struct SfBxsAnim { uint8 opaque00[9]; uint8 rate_09; uint8 flags_0a; uint8 flags_0b; struct SfBxsFrame *frame_0c; uint8 opaque10[8]; sint32 unk_18; };
    struct SfBxsHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfBxsMove { struct SfBxsVec pos_00; uint8 opaque0c[376]; struct SfBxsVec pending_184; };
    struct SfBxsGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfBxsAnim *anim_08; struct SfBxsMove *move_0c;
        void *cas_10; uint8 opaque14[4]; struct SfBxsHealth *health_18; uint8 opaque1c[4]; uint8 unk_20; uint8 unk_21; uint8 unk_22; uint8 flags23_23; };
    struct SfBxsObj { uint8 opaque00[48]; void *ref_30; struct SfBxsGobj *runtime_34; uint8 opaque38[20]; };
    extern struct SfBxsObj *sf_bxsp_info;
    extern uint8 sf_bxsp_target_8014B9D4[];
    extern uint8 sf_bxsp_pathscale_8010B760[];
    extern void sf_bxsp_PathHandleEx(struct SfBxsGobj *gobj, void *scale, sint32 a, sint32 b, sint32 c, sint32 d, uint8 *out);
    extern void sf_bxsp_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_bxsp_EGSFrameLookAtPoint(struct SfBxsFrame *frame, sint32 a, struct SfBxsVec *point, sint32 b);
    extern void sf_bxsp_CobjAddBulletCollisionBoxGobj(struct SfBxsGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_bxsp_CobjRemoveBulletCollisionBoxGobj(struct SfBxsGobj *gobj);
    extern void sf_bxsp_EGSDisplayFlashlightOn(void *light);
    extern void sf_bxsp_EGSDisplayFlashlightOff(void *light);
    extern void sf_bxsp_EGSAnimShowDetailDef(struct SfBxsAnim *anim);
    extern void sf_bxsp_TargetInitGobj(struct SfBxsGobj *gobj, void *target, sint32 a, sint32 b);
    extern void sf_bxsp_PathGetPoint(struct SfBxsGobj *gobj, sint32 a, struct SfBxsVec *point);
    extern void *sf_bxsp_EGSMemMalloc(sint32 size);
    extern void sf_bxsp_EGSDisplayFlashlightInit(void *light);
    extern void sf_bxsp_EGSDisplayFlashlightFrame(void *light, struct SfBxsFrame *frame, sint32 a);
    extern void sf_bxsp_EGSDisplayFlashlightParams(void *light, sint32 a, sint32 b, sint32 c);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    extern void InitAttachObjectPath(struct SfBxsGobj *gobj, sint32 mode);
    struct SfBxsMsg *msg = (struct SfBxsMsg *)message;
    struct SfBxsGobj *rt;
    struct SfBxsFrame *frame;
    struct SfBxsMove *move;
    void *light;
    struct SfBxsVec saved;
    uint8 done;
    sint32 timer;

    rt = sf_bxsp_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 10:
        if ((rt->health_18->health_08 > 0 && (rt->flags0_00 & 2)) || (timer = (rt->flags1_01 & 0x7F) - 1, rt->flags1_01 = (rt->flags1_01 & 0x80) | (timer & 0x7F), (rt->flags1_01 & 0x7F) != 0)) {
            frame = rt->anim_08->frame_0c;
            move = rt->move_0c;
            saved.vx = frame->pos_14.vx;
            saved.vy = frame->pos_14.vy;
            saved.vz = frame->pos_14.vz;
            frame->pos_14.vx = move->pos_00.vx;
            frame->pos_14.vy = move->pos_00.vy;
            frame->pos_14.vz = move->pos_00.vz;
            sf_bxsp_PathHandleEx(rt, sf_bxsp_pathscale_8010B760, 1, 0, -1, -1, &done);
            frame->pos_14.vx += rt->move_0c->pending_184.vx;
            frame->pos_14.vy += rt->move_0c->pending_184.vy;
            frame->pos_14.vz += rt->move_0c->pending_184.vz;
            rt->move_0c->pending_184.vx = 0;
            rt->move_0c->pending_184.vy = 0;
            rt->move_0c->pending_184.vz = 0;
            rt->move_0c->pos_00.vx = frame->pos_14.vx;
            rt->move_0c->pos_00.vy = frame->pos_14.vy;
            rt->move_0c->pos_00.vz = frame->pos_14.vz;
            frame->pos_14.vx = saved.vx;
            frame->pos_14.vy = saved.vy;
            frame->pos_14.vz = saved.vz;
            sf_bxsp_EGSFrameLookAtPoint(frame, 0, &move->pos_00, 0);
            if (rt->flags0_00 & 0x40) {
                sf_bxsp_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
            }
        }
        break;
    case 6:
        rt->flags0_00 |= 0x40;
        if (rt->health_18->health_08 > 0 && (rt->flags0_00 & 2)) {
            sf_bxsp_EGSDisplayFlashlightOn(sf_bxsp_info[rt->id_02].ref_30);
            sf_bxsp_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
        }
        sf_bxsp_CobjAddBulletCollisionBoxGobj(rt, 1, 0, 0);
        break;
    case 5:
        rt->flags0_00 &= ~0x40;
        if (rt->health_18->health_08 > 0 && (rt->flags0_00 & 2)) {
            sf_bxsp_EGSDisplayFlashlightOff(sf_bxsp_info[rt->id_02].ref_30);
        }
        sf_bxsp_CobjRemoveBulletCollisionBoxGobj(rt);
        break;
    case 13:
    case 42:
        if (rt->health_18->health_08 <= 0) {
            sf_bxsp_EGSAnimShowDetailDef(rt->anim_08);
            rt->anim_08->unk_18 = 0;
            rt->anim_08->rate_09 = 0x14;
            if (rt->flags0_00 & 2) {
                rt->flags0_00 &= ~2;
                sf_bxsp_EGSDisplayFlashlightOff(sf_bxsp_info[rt->id_02].ref_30);
            }
        }
        break;
    case 20:
        if (rt->health_18->health_08 > 0) {
            rt->flags0_00 ^= 2;
            if (rt->flags0_00 & 2) {
                rt->anim_08->unk_18 = 0;
                rt->anim_08->rate_09 = 0x1C;
                if (rt->flags0_00 & 0x40) {
                    sf_bxsp_EGSDisplayFlashlightOn(sf_bxsp_info[rt->id_02].ref_30);
                }
            } else {
                rt->anim_08->unk_18 = 0;
                rt->anim_08->rate_09 = 0x14;
                if (rt->flags0_00 & 0x40) {
                    sf_bxsp_EGSDisplayFlashlightOff(sf_bxsp_info[rt->id_02].ref_30);
                }
            }
        }
        break;
    case 2:
        LevelCreateGOBJ(rt->id_02, 0);
        rt->unk_22 = 0xC;
        sf_bxsp_TargetInitGobj(rt, sf_bxsp_target_8014B9D4, 0, 0);
        rt->cas_10 = 0;
        rt->unk_21 = 0xC8;
        rt->anim_08->unk_18 = 0;
        rt->anim_08->rate_09 = 0x1C;
        rt->anim_08->flags_0b |= 1;
        rt->flags0_00 |= 2;
        rt->flags0_00 &= ~0xC0;
        if (rt->anim_08->flags_0a & 8) {
            rt->unk_20 |= 0x80;
        }
        InitAttachObjectPath(rt, 1);
        if (rt->move_0c != 0) {
            sf_bxsp_PathGetPoint(rt, 0, &rt->move_0c->pos_00);
            rt->move_0c->pos_00.vy = -rt->move_0c->pos_00.vy;
        }
        light = sf_bxsp_EGSMemMalloc(0x40);
        sf_bxsp_info[rt->id_02].ref_30 = light;
        sf_bxsp_EGSDisplayFlashlightInit(light);
        sf_bxsp_EGSDisplayFlashlightFrame(light, rt->anim_08->frame_0c, 0);
        sf_bxsp_EGSDisplayFlashlightParams(light, 0x96, 0xC, 6);
        rt->flags1_01 = (rt->flags1_01 & 0x80) | 12;
        break;
    }
}

/* BASEEXT 0x8014A098; authored name (no prototype counterpart); alarm-box message handler: collision box on activate, alert plus mission failure when triggered, detail swap on destruction (jump table 0x80146FDC in D_BASEEXT_80146E8C). */
void BaseextAlarmBoxObjDispatch(void *message)
{
    struct SfBxbMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; };
    struct SfBxbModel { uint8 opaque00[40]; uint32 flags_28; };
    struct SfBxbAnim { uint8 opaque00[9]; uint8 rate_09; uint8 flags_0a; uint8 flags_0b; uint8 opaque0c[4]; struct SfBxbModel *model_10; uint8 opaque14[4]; sint32 unk_18; };
    struct SfBxbHealth { uint8 opaque00[6]; sint16 max_06; sint16 health_08; };
    struct SfBxbGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfBxbAnim *anim_08; uint8 opaque0c[12];
        struct SfBxbHealth *health_18; uint8 opaque1c[6]; uint8 unk_22; uint8 flags23_23; };
    struct SfBxbObj { uint8 opaque00[52]; struct SfBxbGobj *runtime_34; uint8 opaque38[20]; };
    struct SfBxbObjectives { uint8 opaque00[16]; uint32 done_10; };
    extern struct SfBxbObj *sf_bxbox_info;
    extern struct SfBxbObjectives *sf_bxbox_objectives_8011699C;
    extern uint8 sf_bxbox_failed_80116B24;
    extern void sf_bxbox_CobjAddCollisionBoxGobj(struct SfBxbGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_bxbox_CobjRemoveCollisionBoxGobj(struct SfBxbGobj *gobj);
    extern void BaseextAlert(void);
    extern void sf_bxbox_LevelMissionFailed(sint32 a, sint32 b, sint32 c);
    extern void sf_bxbox_EGSAnimShowDetailDef(struct SfBxbAnim *anim);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    struct SfBxbMsg *msg = (struct SfBxbMsg *)message;
    struct SfBxbGobj *m;
    struct SfBxbHealth *h;

    m = sf_bxbox_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 6:
        if (m->health_18->health_08 > 0) {
            sf_bxbox_CobjAddCollisionBoxGobj(m, 1, 0, 0, 1);
        }
        break;
    case 5:
        if (m->health_18->health_08 > 0) {
            sf_bxbox_CobjRemoveCollisionBoxGobj(m);
        }
        break;
    case 26:
        if (m->health_18->health_08 > 0) {
            if (sf_bxbox_objectives_8011699C == 0 || !(sf_bxbox_objectives_8011699C->done_10 & 4)) {
                BaseextAlert();
                if (sf_bxbox_failed_80116B24 == 0) {
                    sf_bxbox_LevelMissionFailed(2, 28, 1);
                }
            }
        }
        break;
    case 42:
        if (m->health_18->health_08 > 0) {
            break;
        }
    case 20:
    case 21:
        if (!(m->anim_08->flags_0a & 8)) {
            m->flags23_23 |= 2;
        } else {
            sf_bxbox_EGSAnimShowDetailDef(m->anim_08);
        }
        m->health_18->health_08 = -1;
        break;
    case 2:
        m->unk_22 = 0;
        LevelCreateGOBJ(m->id_02, 0);
        h = m->health_18;
        h->max_06 = 0x7FFF;
        h->health_08 = 0x7FFF;
        m->anim_08->unk_18 = 0;
        m->anim_08->rate_09 = 0x17;
        m->anim_08->flags_0a |= 0x20;
        m->anim_08->model_10->flags_28 |= 0x8000;
        m->anim_08->flags_0b |= 8;
        break;
    }
}

/* BASEEXT 0x8014A5D0; retail copy of the prototype main ParticleUpdateSnow (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Snow flakes: a box of flat triangles around the camera display frame; retail takes the frame from CameraGetDisplay, updates the sine offset with BaseExtUpdateSineOffset, and fades the flake brightness in and out through a BASEEXT .bss counter while the player is indoors (byte 0x80116ACE). */
void BaseextParticleUpdateSnow(void *group)
{
    struct SfSnVec { sint32 vx, vy, vz; };
    struct SfSnFrame { sint16 m[3][3]; sint16 pad12; struct SfSnVec pos; };
    struct SfSnBox { uint8 pad00[4]; sint16 x, y, z; };
    struct SfSnAnim { uint8 pad00[28]; struct SfSnBox *box; };
    struct SfSnRuntime { uint8 pad00[8]; struct SfSnAnim *anim; };
    struct SfSnObject { uint8 pad00[52]; struct SfSnRuntime *runtime; uint8 tail[20]; };
    struct SfSnGroup { uint8 pad00[26]; uint16 wind; uint8 pad1C[2]; sint16 head; uint8 pad20[6]; sint8 unk26; };
    struct SfSnPoly { uint32 tag; sint32 z; uint8 pad08[4]; union { uint32 word; struct { uint8 r, g, b, code; } c; } rgbc0; sint32 xy0, xy1, xy2; };
    struct SfSnParticle {
        struct SfSnVec pos; uint8 pad0C[26]; sint16 next; struct SfSnPoly prim; uint8 pad44[18]; sint16 size; uint8 pad58[4];
        sint16 unk5C; uint8 pad5E[4]; uint16 unk62; uint16 unk64; uint8 pad66[2];
    };
    extern sint32 gPlayerOffset;
    extern struct SfSnObject *sf_snow_gameObjectsInfo;
    extern void *sf_snow_gCamera;
    extern uint8 sf_snow_inside_80116ACE;
    extern sint16 sf_snow_floor_80116B58;
    extern struct SfSnVec sf_snow_wind_8012FA20;
    extern sint16 sf_snow_level_80130C88;
    extern sint16 sf_snow_floors_8010C714[20][7];
    extern struct SfSnParticle sf_snow_particles_80137740[];
    extern sint16 sf_snow_fade_8014B940;
    extern void sf_snow_CameraGetDisplay(void *camera, struct SfSnFrame ***display);
    extern void sf_snow_BaseExtUpdateSineOffset(void *group);
    extern void sf_snow_EGSDisplayTransformWorldToScreen(struct SfSnVec *pos, struct SfSnVec *screen);
    extern sint32 sf_snow_rand(void);
    extern sint32 sf_snow_rcos(sint32 a);
    extern sint32 sf_snow_rsin(sint32 a);
#define g ((struct SfSnGroup *)group)
    struct SfSnVec center;
    struct SfSnVec dir;
    struct SfSnFrame **display;
    sint32 i;
    sint32 size;
    sint32 fall;
    sint32 floor;
    sint32 depth;
    sint32 bias;
    sint32 height;
    sint32 c;
    sint32 angle;
    sint32 x;
    sint32 y;
    uint32 color;
    struct SfSnParticle *p;
    struct SfSnPoly *poly;
    struct SfSnBox *box;

    sf_snow_CameraGetDisplay(sf_snow_gCamera, &display);
    i = g->head;
    sf_snow_BaseExtUpdateSineOffset(group);
    box = sf_snow_gameObjectsInfo[gPlayerOffset].runtime->anim->box;
    size = (box->x + box->y + box->z) >> 1;
    fall = ((sint16)g->wind >> 12) + ((sint16)g->wind >> 13);
    if (size > 0x1000) {
        size = 0x1000;
    }
    size = (size >> 7) + 16;
    if (sf_snow_floor_80116B58 >= 0) {
        floor = sf_snow_floors_8010C714[sf_snow_level_80130C88][0];
    } else {
        floor = 0;
    }
    center.vx = (*display)->pos.vx;
    center.vy = (*display)->pos.vy;
    center.vz = (*display)->pos.vz;
    center.vy = -center.vy;
    dir.vx = (*display)->m[0][2];
    dir.vy = (*display)->m[1][2];
    dir.vz = (*display)->m[2][2];
    dir.vy = -dir.vy;
    center.vx += (dir.vx >> 2) - (dir.vx >> 4);
    center.vz += (dir.vz >> 2) - (dir.vz >> 4);
    while (i >= 0) {
        struct SfSnVec screen;

        p = &sf_snow_particles_80137740[i];
        if (p->pos.vy < floor) {
            p->pos.vx = center.vx + (sf_snow_rand() & 0x3FF) - 0x1FF;
            p->pos.vy = floor + (height = i * 4 + 500);
            p->pos.vz = center.vz + (sf_snow_rand() & 0x3FF) - 0x1FF;
        }
        if (p->pos.vx < center.vx - 0x1FF) {
            p->pos.vx += 0x3FF;
        }
        if (center.vx + 0x1FF < p->pos.vx) {
            p->pos.vx -= 0x3FF;
        }
        if (p->pos.vz < center.vz - 0x1FF) {
            p->pos.vz += 0x3FF;
        }
        if (center.vz + 0x1FF < p->pos.vz) {
            p->pos.vz -= 0x3FF;
        }
        p->pos.vx += (sf_snow_wind_8012FA20.vx - i + 40) >> 4;
        p->pos.vy += fall - ((i - 40) >> 4);
        p->pos.vz += (sf_snow_wind_8012FA20.vz - i + 40) >> 4;
        angle = (sint16)(p->unk62 += p->unk64);
        sf_snow_EGSDisplayTransformWorldToScreen(&p->pos, &screen);
        poly = &p->prim;
        if (sf_snow_inside_80116ACE) {
            screen.vz = 0x800;
            if (sf_snow_fade_8014B940 < 16) {
                sf_snow_fade_8014B940++;
                screen.vz = (sf_snow_fade_8014B940 << 7) + 0x800;
            }
        } else {
            if (sf_snow_fade_8014B940 > 0) {
                sf_snow_fade_8014B940--;
                screen.vz += sf_snow_fade_8014B940 << 7;
            }
            sf_snow_fade_8014B940 = 0;
        }
        depth = (screen.vz >> 2) - (screen.vz >> 4);
        depth += (bias = g->unk26 - 16);
        if (depth >= 0) {
            poly->z = depth;
        } else {
            poly->z = 0;
        }
        if (screen.vz > 0x800) {
            screen.vz = 0x800;
        }
        c = ((size * ((0x800 - screen.vz) >> 3)) >> 6) + 16;
        if (c > 255) {
            c = 255;
        }
        color = (c << 16) + (c << 8) + c;
        x = screen.vx + (sf_snow_rcos(angle) >> 11);
        y = (screen.vy + (sf_snow_rsin(angle) >> 11)) << 16;
        poly->xy0 = (uint16)x - y;
        x = screen.vx + (sf_snow_rcos(angle + p->size) >> 11);
        y = (screen.vy + (sf_snow_rsin(angle + p->size) >> 11)) << 16;
        poly->xy1 = (uint16)x - y;
        x = screen.vx + (sf_snow_rcos(angle + p->unk5C) >> 11);
        y = (screen.vy + (sf_snow_rsin(angle + p->unk5C) >> 11)) << 16;
        poly->xy2 = (uint16)x - y;
        if (color & 0xFF000000) {
            poly->rgbc0.word = (color & 0xFFFFFF) | 0x20000000;
        } else {
            poly->rgbc0.word = color | 0x20000000;
        }
        poly->rgbc0.c.code |= 2;
        i = p->next;
    }
#undef g
}

#else
typedef int sf_overlay_baseext_counterparts_ps1_only;
#endif

