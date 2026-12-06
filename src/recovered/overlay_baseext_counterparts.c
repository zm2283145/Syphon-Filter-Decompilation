/* BASEEXT.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_baseext.h"

#ifdef SF_PS1_MATCHING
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
    extern void sf_baseext_sub_80017BB0(void);
#define SF_BX_DONE(n) (sf_baseext_gObjectives_8011699C != 0 ? (sf_baseext_gObjectives_8011699C->completed_10 & (1 << (n))) : 0)

    if (!gMissionFailed && SF_BX_DONE(0) && SF_BX_DONE(1) && SF_BX_DONE(2)) {
        return 1;
    }
    sf_baseext_sub_80017BB0();
    return 0;
#undef SF_BX_DONE
}

/* BASEEXT 0x80147D50; authored name; finds the nearby light (class 0x6B) of an object and triggers it while it is alive and lit. */
void BaseextLightTrigger(sint32 id)
{
    struct SfBxHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfBxRuntime { uint8 flags_00; uint8 opaque01[23]; struct SfBxHealth *health_18; };
    extern struct SfBxRuntime *sf_baseext_iObjectFindNearbyLight(sint32 id, sint32 cls);
    extern void sf_baseext_sub_8002C2E8(struct SfBxRuntime *rt, sint32 id, sint32 mode);
    struct SfBxRuntime *rt;

    rt = sf_baseext_iObjectFindNearbyLight(id, 0x6B);
    if (rt != 0 && rt->health_18->health_08 > 0 && (rt->flags_00 & 8)) {
        sf_baseext_sub_8002C2E8(rt, id, 0);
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

#else
typedef int sf_overlay_baseext_counterparts_ps1_only;
#endif
