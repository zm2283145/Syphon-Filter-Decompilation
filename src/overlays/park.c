/* SF1 unit: overlay_park */
/* Authored PARK overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_park.h"

#ifdef SF_PS1_MATCHING
void ParkCompleteObjective1(void)
{
    ParkObject[35] |= 8;
    LevelObjectiveComplete(1);
}

void ParkStopSongs22_23(void)
{
    SysStopSong(0, 22);
    SysStopSong(0, 23);
}

void ParkForwardByteArg(sint32 value, uint8 byte)
{
    sub_8005653C(value, byte);
}

uint32 ParkCommArrayMessage(sint32 entity, sint16 action)
{
    if (action == 1)
        return gCommArrayMsg;
    return 0;
}
void ParkPlaySongs22_23(void)
{
    SysPlaySong(0, 22, 0, 0);
    SysSoundPlayPeriodicSong(0, 23);
}
void ParkNpcTrigger(sint16 entity)
{
    if (!ParkBusy && entity == ((sint16 *)ParkObject)[1]) {
        NPCCombatModeCallback(0);
        NPCShootHostage(((sint16 *)ParkObject)[1]);
    }
}
#else
typedef int sf_overlay_park_ps1_only;
#endif

/* SF1 unit: overlay_park_counterparts */
/* PARK.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_park.h"

#ifdef SF_PS1_MATCHING
/* PARK 0x80147E2C: updates the X and Z components of the resident wind vector. */
void ParkUpdatePhaseVector(void)
{
    extern uint32 D_PARK_80149D90, D_PARK_80149D94;
    extern sint32 sf_phase_x_8012FA20, sf_phase_z_8012FA28;
    extern sint32 sf_phase_cos(sint32 angle);
    extern sint32 sf_phase_sin(sint32 angle);
    sint32 modulation = sf_phase_cos((sint32)D_PARK_80149D90);
    sint32 wave = sf_phase_sin((sint32)D_PARK_80149D94);
    sint32 angle, sine, radius, x, z;
    uint32 phase_y, phase_x;

    angle = 512 + (wave >> 5);
    sine = modulation + 16384;
    radius = (wave + sine) >> 6;
    modulation = sf_phase_cos(angle);
    sine = sf_phase_sin(angle);
    x = radius * modulation;
    z = radius * sine;
    phase_x = D_PARK_80149D90;
    phase_y = D_PARK_80149D94;
    D_PARK_80149D90 = phase_x + 3;
    D_PARK_80149D94 = phase_y + 4;
    sf_phase_x_8012FA20 = x >> 12;
    sf_phase_z_8012FA28 = z >> 12;
}

void ParkUpdateSineOffset(void *object)
{
    struct OffsetObject { uint8 header[26]; sint16 offset; };
    extern uint32 sf_park_angle_80149D98, sf_park_angle_80149D9C;
    extern sint32 sf_park_sine(sint32 angle);
    extern void sf_park_func_80147E2C(void *object);
    struct OffsetObject *state = object;
    sint32 first = sf_park_sine(sf_park_angle_80149D98);
    sint32 second = sf_park_sine(sf_park_angle_80149D9C);

    state->offset = (first >> 3) + (sint16)((second >> 3) - 24576);
    sf_park_angle_80149D98 += 192;
    sf_park_angle_80149D9C += 256;
    sf_park_func_80147E2C(object);
}

/* PARK 0x801469E8; authored name; prototype func_801413B8 (objectives-remaining message). */
void ParkObjectivesRemaining(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *ParkCountTexts[3]; /* title, plural and singular formats */
#endif
    extern uint8 ParkRemainingText[];
    extern uint32 ParkRemainingWord;
    extern uint32 gRemainingMsg;
    extern uint32 ParkRemainingFormatMany;
    extern uint32 ParkRemainingFormatLast;
    extern uint8 ParkRemainingTotal;
    extern uint8 ParkRemainingDone;
    extern void StringObjectiveObjectsRemaining2(void *text, uint32 first, uint32 second, uint32 format, uint32 third, uint32 fourth);

#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    StringObjectiveObjectsRemaining2(ParkRemainingText, (uint32)ParkCountTexts[0], (uint32)ParkCountTexts[1], (uint32)ParkCountTexts[2], ParkRemainingDone, ParkRemainingTotal);
#else
    StringObjectiveObjectsRemaining2(ParkRemainingText, ParkRemainingWord, gRemainingMsg,
                                     ParkRemainingDone != ParkRemainingTotal - 1 ? ParkRemainingFormatMany : ParkRemainingFormatLast,
                                     ParkRemainingDone, ParkRemainingTotal);
#endif
}

/* PARK 0x80146A64; authored name; prototype func_8014152C (detonate the visible bombs; retail ObjectBombDeath3(2, 0x3F, 0)). */
void ParkDetonateBombs(void)
{
    struct SfPkObjectives { uint8 opaque00[32]; sint32 flags_20; };
    struct SfPkDisplayObj { uint8 opaque00[20]; uint16 id_14; };
    struct SfPkNode { struct SfPkDisplayObj *data_00; uint8 opaque04[4]; struct SfPkNode *next_08; };
    struct SfPkCamera { uint8 opaque00[140]; struct SfPkNode *objects_8c; };
    struct SfPkHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfPkRuntime { uint8 flags_00; uint8 flags_01; uint8 opaque02[22]; struct SfPkHealth *health_18; };
    struct SfPkObject { uint8 opaque00[52]; struct SfPkRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern struct SfPkCamera **sf_park_gCamera_80115D84;
    extern void sf_park_ObjectDetonateBomb(struct SfPkRuntime *rt);
    extern void sf_park_ObjectBombDeath3(sint32 a, sint32 b, sint32 c);
    struct SfPkNode *node;
    sint32 id;
    struct SfPkRuntime *rt;

    if (sf_park_gObjectives_8011699C == 0 || !(sf_park_gObjectives_8011699C->flags_20 & 2)) {
        for (node = (*sf_park_gCamera_80115D84)->objects_8c; node != 0; node = node->next_08) {
            id = node->data_00->id_14;
            if ((id & 0x2000) && (id &= 0x3FF) != 666) {
                if (gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 46) {
                    rt = ((struct SfPkObject *)gameObjectsInfo)[id].gobj_34;
                    if (!(rt->flags_01 & 0x80) && rt->health_18->health_08 > 0) {
                        sf_park_ObjectDetonateBomb(rt);
                    }
                }
            }
        }
        sf_park_ObjectBombDeath3(2, 0x3F, 0);
    }
}

/* PARK 0x80146B94; authored name; prototype func_8014165C (object damaged by the player; retail XA 0x47). */
void ParkObjectDamaged(sint16 id, sint16 by)
{
    struct SfPkObjectives { uint8 opaque00[16]; sint32 completed_10; };
    extern uint8 sf_park_meixing_xa_80149E10;
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern void sf_park_SysPlayXA(sint16 track, const void *entity, sint32 force);
    extern void sf_park_NPCCopDamagedCallback(sint16 id, sint16 by);
    extern void sf_park_ObjectBombDamagedCallback(sint16 id, sint16 by);

    if (by == gPlayerOffset) {
        if (id != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 4) {
            if (!sf_park_meixing_xa_80149E10 && (sf_park_gObjectives_8011699C == 0 || !(sf_park_gObjectives_8011699C->completed_10 & 4))) {
                sf_park_meixing_xa_80149E10 = 1;
                sf_park_SysPlayXA(0x47, 0, 1);
            }
        } else {
            sf_park_NPCCopDamagedCallback(id, by);
            sf_park_ObjectBombDamagedCallback(id, by);
        }
    }
}

/* PARK 0x80147590; prototype SIPHON.MAP name iMuseumInit. */
void iMuseumInit(sint16 id)
{
    struct SfPkObjectives { uint8 opaque00[28]; sint32 flags_1c; uint8 opaque20[4]; sint32 flags_24; };
    struct SfPkObject { uint8 opaque00[48]; sint16 ref_30; uint8 opaque32[26]; };
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern void sf_park_LevelObjectiveAdd(sint32 objective, sint32 id);
    sint16 ref;
    sint16 type;

    ref = ((struct SfPkObject *)gameObjectsInfo)[id].ref_30;
    if (ref != -1) {
        type = ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666;
        if (type == 4) {
            sf_park_LevelObjectiveAdd(2, id);
            if (sf_park_gObjectives_8011699C != 0) {
                sf_park_gObjectives_8011699C->flags_24 |= 8;
                sf_park_gObjectives_8011699C->flags_1c &= ~4;
            }
        }
    } else {
        sf_park_LevelObjectiveAdd(1, id);
    }
}

/* PARK 0x80146CF4; authored name; prototype func_801417C4 (hostage taker starts; retail XA 0x41, action 0x5C and the radio flag). */
void ParkHostageTakerStart(void)
{
    struct SfPkObjectives { uint8 opaque00[16]; sint32 completed_10; };
    extern void *sf_park_gHitNPCCallback_80116B0C;
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern uint8 sf_park_gPlayerRadioFlag_80116944;
    extern void sf_park_NPCInitHostageTaker(sint16 id);
    extern void sf_park_SysSoundQueueXA(sint32 entity, sint32 track);
    extern void sf_park_GameSysSetLetterBoxMode(sint32 mode);
    extern void sf_park_JoystickDeactivate(void);
    extern void sf_park_CASRequestAction(sint32 id, sint32 action);

    NPCCombatModeCallback(0);
    sf_park_gHitNPCCallback_80116B0C = 0;
    sf_park_NPCInitHostageTaker(SF_PARK_OBJECT_HALVES[1]);
    if (!ParkBusy && (sf_park_gObjectives_8011699C == 0 || !(sf_park_gObjectives_8011699C->completed_10 & 2))) {
        sf_park_SysSoundQueueXA(-1, 0x41);
        sf_park_GameSysSetLetterBoxMode(1);
        sf_park_JoystickDeactivate();
        sf_park_CASRequestAction(gPlayerOffset, 0x5C);
        sf_park_gPlayerRadioFlag_80116944 = 1;
        ParkCompleteObjective1();
    }
}

/* PARK 0x80146DAC; authored name; prototype func_80141870 (object destroyed: hostage, cop, bomb and Mei-Xing cases; retail XA/text ids differ). */
void ParkObjectKilled(sint16 id, sint16 by)
{
    struct SfPkObjectives { uint8 opaque00[16]; sint32 completed_10; uint8 opaque14[12]; sint32 flags_20; };
    struct SfPkRuntime { uint8 flags_00; uint8 flags_01; };
    struct SfPkObject { uint8 opaque00[48]; sint32 ref_30; struct SfPkRuntime *gobj_34; uint8 opaque38[20]; };
    extern uint8 sf_park_detonated_80116960;
    extern sint16 sf_park_npc_id_80116AAE;
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern void sf_park_SysSoundQueueXA(sint32 entity, sint32 track);
    extern void sf_park_StringContactMeiXingMsg(void);
    extern void sf_park_ParkHostageTakerStart(void);
    extern void sf_park_NPCCopKilledWashington(sint16 id, sint16 by, sint32 ref, sint32 zero, sint32 result);
    extern void sf_park_LevelMissionFailed(sint32 reason, sint32 message, sint32 mode);
    extern void sf_park_InterfaceCountdownReset(sint32 mode);
    extern void sf_park_ObjectBombDeath3(sint32 a, sint32 b, sint32 c);
    int type;
    sint32 ref;

    type = (sint16)id != 666 ? gameObjectsModelInfo[gameObjectsInfo[(sint16)id].definition_00].class_00 : 666;
    if (type == 1) {
        if (!sf_park_detonated_80116960) {
            if ((sint16)id == sf_park_npc_id_80116AAE) {
                sf_park_SysSoundQueueXA(-1, 0x4A);
                sf_park_StringContactMeiXingMsg();
                LevelObjectiveComplete(3);
            } else if ((sint16)id == SF_PARK_OBJECT_HALVES[1]) {
                sf_park_ParkHostageTakerStart();
            }
        }
    } else if (type == 53) {
        if (!sf_park_detonated_80116960) {
            ref = ((struct SfPkObject *)gameObjectsInfo)[(sint16)id].ref_30;
            if (ref != -1 && ref != 666
                && gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 == 46) {
                sf_park_NPCCopKilledWashington(id, by, ref, 0, 0);
            } else if (!ParkBusy) {
                ParkBusy = 1;
                sf_park_LevelMissionFailed(1, 0x42, 1);
            }
        }
    } else if (type == 46) {
        if (!(sf_park_gObjectives_8011699C != 0 ? (sf_park_gObjectives_8011699C->flags_20 & 2) : 0)
            && !(sf_park_gObjectives_8011699C != 0 ? (sf_park_gObjectives_8011699C->flags_20 & 4) : 0)
            && !(((struct SfPkObject *)gameObjectsInfo)[(sint16)id].gobj_34->flags_01 & 0x80)) {
            sf_park_InterfaceCountdownReset(0);
            sf_park_ObjectBombDeath3(1, 0x6B, 0);
        }
    } else if (type == 4) {
        if (sf_park_gObjectives_8011699C == 0 || (!(sf_park_gObjectives_8011699C->completed_10 & 4) && !(sf_park_gObjectives_8011699C->flags_20 & 8))) {
            sf_park_SysSoundQueueXA(-1, 0x48);
            sf_park_StringContactMeiXingMsg();
            sf_park_LevelMissionFailed(3, -1, 0);
        }
    }
}

/* PARK 0x8014708C; authored name; no prototype counterpart paired (level exit check: XA 0x4B when objectives 0, 1 and 3 are done). */
sint32 ParkExitCheck(void)
{
    struct SfPkObjectives { uint8 opaque00[16]; sint32 completed_10; };
    extern uint8 sf_park_mission_failed_80116B24;
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern void sf_park_SysPlayXA(sint16 track, const void *entity, sint32 force);
    extern void sf_park_LevelReportMissionFailed(void);

#define SF_PK_DONE(n) (sf_park_gObjectives_8011699C != 0 ? (sf_park_gObjectives_8011699C->completed_10 & (1 << (n))) : 0)
    if (!sf_park_mission_failed_80116B24 && SF_PK_DONE(0) && SF_PK_DONE(1) && SF_PK_DONE(3)) {
        sf_park_SysPlayXA(0x4B, 0, 1);
        return 1;
    }
    sf_park_LevelReportMissionFailed();
    return 0;
#undef SF_PK_DONE
}

/* PARK 0x801474F8; authored name; prototype func_80141EFC (quip object check; retail asks SysSoundIsThisRightQuip). */
sint32 ParkQuipCheck(sint16 id)
{
    struct SfPkObjectives { uint8 opaque00[28]; sint32 flags_1c; };
    struct SfPkObject { uint8 opaque00[40]; sint32 xa_28; uint8 opaque2c[32]; };
    extern sint16 sf_park_level_80130C88;
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern uint8 sf_park_SysSoundIsThisRightQuip(sint32 level, sint32 quip, sint32 xa);
    sint32 xa;

    xa = ((struct SfPkObject *)gameObjectsInfo)[id].xa_28;
    if (xa >= 100) {
        xa -= 100;
    }
    if (sf_park_SysSoundIsThisRightQuip(sf_park_level_80130C88, 0x46, xa) && sf_park_gObjectives_8011699C != 0) {
        sf_park_gObjectives_8011699C->flags_1c |= 4;
    }
    return 1;
}

/* PARK 0x801473F4; authored name; prototype func_80141E30 (Mei-Xing contact; retail XA 0x49, action 0x5C, radio flag, objective 3 inactive). */
sint32 ParkMeixingContact(void)
{
    struct SfPkObjectives { uint8 opaque00[32]; sint32 flags_20; sint32 active_24; };
    struct SfPkRuntime { uint8 opaque00[35]; uint8 flags_23; };
    struct SfPkObject { uint8 opaque00[52]; struct SfPkRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern uint8 sf_park_gPlayerRadioFlag_80116944;
    extern sint16 sf_park_npc_id_80116AAE;
    extern char *sf_park_msg_80148BD8;
    extern void sf_park_SysSoundQueueXA(sint32 entity, sint32 track);
    extern void sf_park_GameSysSetLetterBoxMode(sint32 mode);
    extern void sf_park_JoystickDeactivate(void);
    extern void sf_park_CASRequestAction(sint32 id, sint32 action);
    extern void sf_park_LevelObjectiveAdd(sint32 objective, sint32 arg);
    extern uint32 sf_park_TextStatusMessage(char *text, sint32 mode);

    if (sf_park_gObjectives_8011699C == 0 || !(sf_park_gObjectives_8011699C->flags_20 & 8)) {
        sf_park_SysSoundQueueXA(-1, 0x49);
        sf_park_GameSysSetLetterBoxMode(1);
        sf_park_JoystickDeactivate();
        sf_park_CASRequestAction(gPlayerOffset, 0x5C);
        sf_park_gPlayerRadioFlag_80116944 = 1;
        sf_park_LevelObjectiveAdd(3, -1);
        ((struct SfPkObject *)gameObjectsInfo)[sf_park_npc_id_80116AAE].gobj_34->flags_23 &= ~2;
        if (sf_park_gObjectives_8011699C != 0) {
            sf_park_gObjectives_8011699C->active_24 &= ~8;
        }
        LevelObjectiveComplete(2);
    } else {
        sf_park_TextStatusMessage(sf_park_msg_80148BD8, 0);
    }
    return 1;
}

/* PARK 0x801471D0; authored name; prototype func_80141C6C counterpart (bomb defused: a cop linked to the bomb plays XA 0x43 and starts the hazmat run; otherwise counts the defused bomb, with the retail checkpoint save gated on player health and state; the last bomb aborts the countdown, queues XA 0x4E and clears objective flag 4). */
void ParkBombDefused(sint16 id, sint16 by)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void StringInteractObjectsRemaining(char *out, char *many, char *one, sint32 left);
    extern char ParkDefuseText[];
    extern char *ParkDefuseFormats[2]; /* plural and singular */
#endif
    struct SfPkObjectives { uint8 opaque00[32]; sint32 flags_20; sint32 active_24; };
    struct SfPkHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfPkState { uint8 opaque00[8]; uint8 mode_08; };
    struct SfPkRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; uint8 opaque04[12]; struct SfPkState *state_10; uint8 opaque14[4]; struct SfPkHealth *health_18; };
    extern struct SfPkObjectives *sf_park_gObjectives_8011699C;
    extern uint8 sf_park_mission_failed_80116B24;
    extern struct SfPkRuntime *sf_park_gObjPlayer_80116B9C;
    extern char *sf_park_checkpoint_msg_801162E0;
    extern uint32 sf_park_defuse_msg_80148BD4;
    extern uint8 ParkRemainingTotal;
    extern uint8 ParkRemainingDone;
    extern struct SfPkRuntime *sf_park_ObjectMatchToRefID(sint32 id, sint32 type);
    extern void sf_park_SysPlayXA(sint16 track, const void *entity, sint32 force);
    extern void sf_park_NPCHazmatStart(sint16 id);
    extern void sf_park_StringInteractObjectsRemaining(uint32 text, sint32 count);
    extern void sf_park_ParkObjectivesRemaining(void);
    extern sint32 sf_park_strlen(const char *text);
    extern void sf_park_LevelMissionCtrMsg(char *text, sint32 time);
    extern void sf_park_SaveCreateContinue(void);
    extern void sf_park_InterfaceCountdownAbort(void);
    extern void sf_park_SysSoundQueueXA(sint32 entity, sint32 track);
    extern void sf_park_StringContactMeiXingMsg(void);
    struct SfPkRuntime *cop;
    sint16 linked;
    uint8 defused;

    cop = sf_park_ObjectMatchToRefID(id, 53);
    if (by == gPlayerOffset) {
        linked = cop->id_02;
        if (linked != id && linked != 666
            && gameObjectsModelInfo[gameObjectsInfo[linked].definition_00].class_00 == 53) {
            sf_park_SysPlayXA(0x43, 0, 1);
            sf_park_NPCHazmatStart(cop->id_02);
            return;
        }
    }
    defused = ++ParkRemainingDone;
    if (sf_park_gObjectives_8011699C == 0 || !(sf_park_gObjectives_8011699C->flags_20 & 4)) {
        if (defused < ParkRemainingTotal) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
            StringInteractObjectsRemaining(ParkDefuseText, ParkDefuseFormats[0], ParkDefuseFormats[1], ParkRemainingTotal - defused);
#else
            sf_park_StringInteractObjectsRemaining(sf_park_defuse_msg_80148BD4, ParkRemainingTotal - defused);
#endif
            sf_park_ParkObjectivesRemaining();
            if (!sf_park_mission_failed_80116B24 && sf_park_gObjPlayer_80116B9C->health_18->health_08 > 0
                && sf_park_gObjPlayer_80116B9C->state_10->mode_08 != 6) {
                sf_park_LevelMissionCtrMsg(sf_park_checkpoint_msg_801162E0, sf_park_strlen(sf_park_checkpoint_msg_801162E0) * 2 + 24);
                sf_park_SaveCreateContinue();
            }
        } else {
            sf_park_InterfaceCountdownAbort();
            sf_park_ParkObjectivesRemaining();
            sf_park_SysSoundQueueXA(-1, 0x4E);
            sf_park_StringContactMeiXingMsg();
            if (sf_park_gObjectives_8011699C != 0) {
                sf_park_gObjectives_8011699C->active_24 &= ~4;
            }
            LevelObjectiveComplete(0);
        }
    }
}

/* PARK 0x80147F8C; authored name; level particle emitter at the player (gravity -10518, 80 particles; retail stores extra=5 after the NULL test as the original does). */
void ParkInitializeParticles(void)
{
    struct SfPkVec { sint32 x, y, z, pad; };
    struct SfPkMove { struct SfPkVec position; };
    struct SfPkRuntime { uint8 pad[12]; struct SfPkMove *move; };
    struct SfPkObj { uint8 pad[52]; struct SfPkRuntime *runtime; uint8 tail[20]; };
    struct SfPkGroup {
        uint8 pad[26];
        sint16 gravity, floor;
        uint8 gap[5], size, tail[8];
        sint32 renderMode, extra;
    };
    extern sint32 gPlayerOffset, gParticleSmokeSize;
    extern struct SfPkObj *sf_park_particle_gameObjectsInfo;
    extern const struct SfPkVec sf_park_particle_mask_801469A8;
    extern const struct SfPkVec sf_park_particle_direction_801469B8;
    extern void sf_smoke_EmitterMask(struct SfPkVec *origin, struct SfPkVec *mask);
    extern void sf_smoke_LifeColor(sint32 life, sint32 color);
    extern void sf_smoke_Direction(struct SfPkVec *direction, sint32 spread, sint32 mode);
    extern struct SfPkGroup *sf_smoke_Allocate(sint32 count, void *owner);
    extern void sf_smoke_Start(struct SfPkGroup *group, sint32 count);
    struct SfPkVec mask, origin, direction;
    struct SfPkGroup *group;

    mask = sf_park_particle_mask_801469A8;
    direction = sf_park_particle_direction_801469B8;
    origin = sf_park_particle_gameObjectsInfo[gPlayerOffset].runtime->move->position;
    origin.y += 255;
    sf_smoke_EmitterMask(&origin, &mask);
    sf_smoke_LifeColor(1, 0x202020);
    gParticleSmokeSize = 512;
    sf_smoke_Direction(&direction, 0, 0);
    group = sf_smoke_Allocate(80, 0);
    if (group) {
        group->gravity = -10518;
        group->renderMode = 1;
        group->size = 0;
        group->floor = 0;
        group->extra = 3;
        sf_smoke_Start(group, 80);
    }
    group->extra = 5;
}

/* PARK 0x80148804; authored name (demo MAP label sfPfcSplash); water splash from the player's foot frame (1 or 7), two sideways particle bursts; retail keeps the overwritten y store. */
void ParkPlayerSplash(sint32 right)
{
    struct SfSpVec { sint32 vx, vy, vz, pad; };
    struct SfSpFrame { sint16 m[3][3]; sint16 pad12; sint32 pos[3]; };
    struct SfSpMotion { uint8 pad00[4]; sint16 a, b, c; };
    struct SfSpAnim { uint8 pad00[12]; struct SfSpFrame *frame; uint8 pad10[8]; struct SfSpFrame **frames; struct SfSpMotion *motion; };
    struct SfSpState { uint32 flags; };
    struct SfSpPlayer { uint8 pad00[8]; struct SfSpAnim *anim; uint8 pad0c[4]; struct SfSpState *state; };
    struct SfSpGroup {
        uint8 pad[26];
        sint16 gravity, floor;
        uint8 gap[5], size, pad24[2]; sint8 unk26; uint8 tail[5];
        sint32 renderMode, extra;
    };
    extern sint32 gParticleSmokeSize;
    extern struct SfSpPlayer *sf_splash_gObjPlayer;
    extern sint16 sf_splash_depth_80116AE4, sf_splash_water_80116B58;
    extern const struct SfSpVec sf_splash_direction_801469C8, sf_splash_mask_801469D8;
    extern void sf_splash_Angle(sint32 angle, sint32 spread, sint32 offset);
    extern void sf_splash_LifeColor(sint32 life, sint32 color);
    extern void sf_splash_EmitterMask(struct SfSpVec *origin, struct SfSpVec *mask);
    extern void sf_splash_Direction(struct SfSpVec *direction, sint32 spread, sint32 mode);
    extern struct SfSpGroup *sf_splash_Allocate(sint32 count, void *owner);
    extern void sf_splash_Start(struct SfSpGroup *group, sint32 count);
    struct SfSpVec pos, dir, mask;
    struct SfSpGroup *group;
    sint32 speed, color, frame, t;

    dir = sf_splash_direction_801469C8;
    mask = sf_splash_mask_801469D8;
    if (sf_splash_depth_80116AE4 + 16 < 120) {
        speed = (sf_splash_gObjPlayer->anim->motion->a + sf_splash_gObjPlayer->anim->motion->b + sf_splash_gObjPlayer->anim->motion->c) >> 1;
        if (speed > 4096)
            speed = 4096;
        speed = (speed >> 6) + 64;
        color = ((speed + (speed >> 2)) << 16) + (speed << 8) + speed;
        frame = 1;
        if (right)
            frame = 7;
        pos.vx = sf_splash_gObjPlayer->anim->frames[frame]->pos[0];
        pos.vy = sf_splash_gObjPlayer->anim->frames[frame]->pos[1];
        pos.vz = sf_splash_gObjPlayer->anim->frames[frame]->pos[2];
        pos.vy = -pos.vy;
        pos.vy = sf_splash_water_80116B58;
        sf_splash_Angle(1365, 0, 255);
        sf_splash_LifeColor(8, color);
        dir.vx = sf_splash_gObjPlayer->anim->frame->m[0][2];
        dir.vy = sf_splash_gObjPlayer->anim->frame->m[1][2];
        dir.vz = sf_splash_gObjPlayer->anim->frame->m[2][2];
        dir.vy = -dir.vy;
        t = dir.vx;
        dir.vx = dir.vz;
        dir.vz = -t;
        gParticleSmokeSize = 1672;
        dir.vy = (sf_splash_gObjPlayer->state->flags & 8) ? 512 : 256;
        pos.vx += dir.vx >> 9;
        pos.vz += dir.vz >> 9;
        sf_splash_EmitterMask(&pos, &mask);
        sf_splash_Direction(&dir, 2047, 3);
        group = sf_splash_Allocate(8, 0);
        if (group) {
            group->size = 2;
            group->gravity = -10518;
            group->renderMode = 7;
            group->extra = 3;
            group->floor = sf_splash_water_80116B58;
            sf_splash_Start(group, 8);
            group->unk26 = -10;
        }
        dir.vx = -dir.vx;
        dir.vz = -dir.vz;
        pos.vx += dir.vz >> 8;
        pos.vz += dir.vx >> 8;
        sf_splash_EmitterMask(&pos, &mask);
        sf_splash_Direction(&dir, 2047, 3);
        group = sf_splash_Allocate(8, 0);
        if (group) {
            group->size = 2;
            group->gravity = -10518;
            group->renderMode = 7;
            group->extra = 3;
            group->floor = sf_splash_water_80116B58;
            sf_splash_Start(group, 8);
            group->unk26 = -10;
        }
    }
}

/* PARK 0x801480E4; retail copy of the prototype main ParticleDisplayRain (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Rain streaks as line primitives around the camera display frame; drops that reach the floor splash for three frames, or are hidden at once while the player is indoors (byte 0x80116ACE). The two wind divisions carry the divide-by-zero/overflow traps, so the row uses the reviewed --expand-div assembler flag. */
void ParkParticleDisplayRain(void *group)
{
    struct SfRnVec { sint32 vx, vy, vz, pad; };
    struct SfRnWind { sint32 vx, vy, vz; };
    struct SfRnFrame { sint16 m[3][3]; sint16 pad12; sint32 x, y, z; };
    struct SfRnBox { uint8 pad00[4]; sint16 x, y, z; };
    struct SfRnAnim { uint8 pad00[24]; struct SfRnFrame **frames; struct SfRnBox *box; };
    struct SfRnRuntime { uint8 pad00[8]; struct SfRnAnim *anim; };
    struct SfRnObject { uint8 pad00[52]; struct SfRnRuntime *runtime; uint8 tail[20]; };
    struct SfRnGroup { uint8 pad00[26]; uint16 wind; uint8 pad1C[2]; sint16 head; uint8 pad20[6]; sint8 unk26; };
    struct SfRnLine { uint32 tag; sint32 z; uint8 pad08[4]; union { uint32 word; struct { uint8 r, g, b, code; } c; } rgbc0;
        sint32 xy0; uint32 rgb1; sint32 xy1; };
    struct SfRnParticle {
        struct SfRnVec pos; uint8 pad10[20]; sint16 state; sint16 next;
        union { struct SfRnLine line; struct { uint32 tag; sint32 depth; uint8 pad08[8]; sint32 xy0; uint32 pad14; sint32 xy1; } p; } prim;
        uint8 pad44[36];
    };
    extern sint32 gPlayerOffset;
    extern struct SfRnObject *sf_rain_gameObjectsInfo;
    extern void *sf_rain_gCamera;
    extern sint32 sf_rain_gSniperMode, sf_rain_gCurrentWeapon;
    extern uint8 sf_rain_inside_80116ACE;
    extern sint16 sf_rain_floor_80116B58;
    extern struct SfRnWind sf_rain_wind_8012FA20;
    extern struct SfRnParticle sf_rain_particles_80137740[];
    extern void sf_rain_CameraGetDisplay(void *camera, struct SfRnFrame ***display);
    extern void sf_rain_ParkUpdateSineOffset(void *group);
    extern sint32 sf_rain_ParticleFindFloor(sint32 y);
    extern void sf_rain_EGSDisplayTransformWorldToScreen(struct SfRnVec *pos, struct SfRnVec *screen);
    extern sint32 sf_rain_rand(void);
#define g ((struct SfRnGroup *)group)
    struct SfRnVec cam;
    struct SfRnVec old;
    struct SfRnVec dir;
    struct SfRnVec screen;
    struct SfRnFrame **display;
    struct SfRnRuntime *gobj = sf_rain_gameObjectsInfo[gPlayerOffset].runtime;
    sint32 i;
    struct SfRnBox *box;
    sint32 size;
    sint32 fall;
    sint32 top;
    sint32 windX;
    sint32 windZ;
    sint32 floor;
    sint32 c;
    uint32 color;
    uint32 head;
    uint32 tail;
    sint32 odd;
    sint32 width;
    sint32 x;
    sint32 d;
    sint32 depth;
    sint32 height;
    struct SfRnParticle *p;
    struct SfRnLine *line;

    sf_rain_CameraGetDisplay(sf_rain_gCamera, &display);
    i = g->head;
    sf_rain_ParkUpdateSineOffset(group);
    box = gobj->anim->box;
    size = (box->x + box->y + box->z) >> 1;
    windX = sf_rain_wind_8012FA20.vx >> 3;
    fall = (sint16)g->wind >> 8;
    windZ = sf_rain_wind_8012FA20.vz >> 3;
    if (size > 0x1000) {
        size = 0x1000;
    }
    c = (size >> 6) + 0x10;
    color = (c << 16) + (c << 8) + c;
    if (color & 0xFF000000) {
        head = (color & 0xFFFFFF) | 0x50000000;
    } else {
        head = color | 0x50000000;
    }
    c >>= 1;
    tail = (c << 16) + (c << 8) + c;
    if (sf_rain_gSniperMode && sf_rain_gCurrentWeapon == 12) {
        head &= 0xFF00FF00;
        tail &= 0xFF00;
    }
    {
        struct SfRnVec player;

        player.vx = gobj->anim->frames[13]->x;
        player.vy = gobj->anim->frames[13]->y;
        player.vz = gobj->anim->frames[13]->z;
        top = player.vy = -player.vy;
    }
    floor = sf_rain_ParticleFindFloor(sf_rain_floor_80116B58);
    cam.vx = (*display)->x;
    cam.vy = (*display)->y;
    cam.vz = (*display)->z;
    cam.vy = -cam.vy;
    dir.vx = (*display)->m[0][2];
    dir.vy = (*display)->m[1][2];
    dir.vz = (*display)->m[2][2];
    dir.vy = -dir.vy;
    cam.vx += dir.vx >> 3;
    cam.vz += dir.vz >> 3;
    while (i >= 0) {
        p = &sf_rain_particles_80137740[i];
        line = &p->prim.line;
        odd = i & 1;
        if (p->state <= odd) {
            p->pos.vx = cam.vx + (sf_rain_rand() & 0x3FF) - 0x1FF;
            p->pos.vy = top - (height = (i & 0x1F) - 0x104);
            p->pos.vz = cam.vz + (sf_rain_rand() & 0x3FF) - 0x1FF;
            p->state = 3;
            line->rgbc0.word = head;
            line->rgb1 = tail;
        }
        if (p->pos.vx < cam.vx - 0x1FF) {
            p->pos.vx += 0x3FF;
        }
        if (cam.vx + 0x1FF < p->pos.vx) {
            p->pos.vx -= 0x3FF;
        }
        if (p->pos.vz < cam.vz - 0x1FF) {
            p->pos.vz += 0x3FF;
        }
        if (cam.vz + 0x1FF < p->pos.vz) {
            p->pos.vz -= 0x3FF;
        }
        old = p->pos;
        p->pos.vy += fall;
        if (p->pos.vy <= floor) {
            if (sf_rain_inside_80116ACE) {
                p->prim.p.xy0 = p->prim.p.xy1 = 0x4000400;
                p->state = 1;
            } else {
                width = (4 - p->state) << 1;
                if (p->state == 3) {
                    p->pos.vx = old.vx + windX * (floor - old.vy) / fall;
                    p->pos.vz = old.vz + windZ * (floor - old.vy) / fall;
                    if (!odd) {
                        line->rgb1 = head & 0xFFFFFF;
                        if (tail & 0xFF000000) {
                            line->rgbc0.word = (tail & 0xFFFFFF) | 0x50000000;
                        } else {
                            line->rgbc0.word = tail | 0x50000000;
                        }
                    }
                }
                p->pos.vy = floor;
                sf_rain_EGSDisplayTransformWorldToScreen(&p->pos, &screen);
                if (screen.vz > 0) {
                    width >>= (cam.vy - floor) >> 8;
                    line->xy0 = -(screen.vy << 16) + (uint16)(screen.vx - width);
                    line->xy1 = -(screen.vy << 16) + (uint16)(screen.vx + width);
                    {
                        sint32 bias;

                        depth = (screen.vz >> 2) - (screen.vz >> 4) + (bias = g->unk26 - 16);
                    }
                    if (depth >= 0) {
                        line->z = depth;
                    } else {
                        line->z = 0;
                    }
                } else {
                    line->xy0 = line->xy1 = 0x4000400;
                }
            }
            p->state--;
        } else {
            p->pos.vx += windX;
            p->pos.vz += windZ;
            sf_rain_EGSDisplayTransformWorldToScreen(&old, &screen);
            if (screen.vz > 0) {
                x = screen.vx;
                p->prim.p.xy1 = -(screen.vy << 16) + (uint16)x;
                sf_rain_EGSDisplayTransformWorldToScreen(&p->pos, &screen);
                if (screen.vz > 0 && (d = screen.vx - x, (d >= 0 ? d : -d) < 0x40)) {
                    p->prim.p.xy0 = -(screen.vy << 16) + (uint16)screen.vx;
                    {
                        sint32 bias;

                        depth = (screen.vz >> 2) - (screen.vz >> 4) + (bias = g->unk26 - 16);
                    }
                    if (depth >= 0) {
                        p->prim.p.depth = depth;
                    } else {
                        p->prim.p.depth = 0;
                    }
                } else {
                    line->xy0 = line->xy1 = 0x4000400;
                }
            } else {
                p->prim.p.xy0 = p->prim.p.xy1 = 0x4000400;
            }
        }
        line->rgbc0.c.code |= 2;
        i = p->next;
    }
#undef g
}

/* PARK 0x801476D4; prototype SIPHON.MAP name iParkInit (prototype 0x801420F0; MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Level init: fog scrim, counters, viral radar, rain particles, objective texts and timers (first visit adds objectives 0 and 4 and starts the 1200-second bomb countdown, later visits resume it), park songs and level callbacks, then the object scan (hostage taker or its guards, dead linked objects, the bomb count and the defused count with their linked cops), the remaining-objectives update and the target NPC name. FORCED (register_hint, asm_barrier, shaping_local, block_barrier): see the comments in the body. */
void iParkInit(void)
{
    struct SfPiNpc { uint8 opaque00[71]; uint8 name_47; };
    struct SfPiHealth { uint8 opaque00[8]; sint16 health_08; };
    union SfPiHead { uint32 word; uint8 bytes[4]; struct { uint8 flags_00, flags_01; sint16 id_02; } f; };
    struct SfPiRuntime { union SfPiHead head; uint8 opaque04[20]; struct SfPiHealth *health_18; struct SfPiNpc *npc_1c; uint8 opaque20[2]; uint8 state_22; uint8 flags_23; };
    struct SfPiObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfPiRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfPiModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfPiObjective { uint8 opaque00[16]; uint32 done_10; uint8 opaque14[4]; sint32 count_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfPiTexts { sint32 unk_00; void **texts_04; };
    extern uint8 sf_pkinit_fog_80149D48[];
    extern struct SfPiRuntime *sf_pkinit_object_80149E00;
    extern uint8 sf_pkinit_busy_80149E14;
    extern uint8 sf_pkinit_total_80149E04, sf_pkinit_done_80149E08, sf_pkinit_byte_80149E0C, sf_pkinit_byte_80149E10;
    extern struct SfPiTexts sf_pkinit_data_80148BE0;
    extern uint8 sf_pkinit_text_80149DA0[];
    extern struct SfPiObjective *sf_pkinit_objective_8011699C;
    extern sint32 sf_pkinit_count_80116A5C;
    extern struct SfPiObject *sf_pkinit_info;
    extern struct SfPiModel *sf_pkinit_models;
    extern sint32 sf_pkinit_dead_8011698C;
    extern sint16 sf_pkinit_npc_id_80116AAE;
    extern sint32 sf_pkinit_npc_text_80148BDC, sf_pkinit_npc_name_80116934;
    extern sint16 sf_pkinit_dmgfx_80116A20;
    extern void sf_pkinit_RegisterFogScrim(void *fog);
    extern void sf_pkinit_func_8003CD50(void);
    extern void sf_pkinit_SaveObjectivesNTimersReinit(struct SfPiTexts *texts, sint32 *timer);
    extern void sf_pkinit_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_pkinit_InterfaceStartCountdown(sint16 seconds, sint32 a, void (*cb)());
    extern sint16 sf_pkinit_InterfaceCountdownGet(void);
    extern void sf_pkinit_DamageSetDamagedCallback(void (*cb)());
    extern void sf_pkinit_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_pkinit_LevelSetEOLCallback(void (*cb)());
    extern void sf_pkinit_SetCallback8001746C(void (*cb)());
    extern void sf_pkinit_NPCCombatModeCallback(void (*cb)());
    extern void sf_pkinit_NPCSetCopDeactivateCallback(void (*cb)());
    extern void sf_pkinit_func_80066848();
    extern void sf_pkinit_UseSetSwitchCallback(void (*cb)());
    extern void sf_pkinit_UseSetComputerCallback(void (*cb)());
    extern void sf_pkinit_ObjectSetQuipObjectCallback(void (*cb)());
    extern void sf_pkinit_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_pkinit_SetCallback8002D57C(void (*cb)());
    extern void sf_pkinit_SetUseStringCallback(void (*cb)());
    extern void sf_pkinit_NPCInitHostageTaker(sint16 id);
    extern struct SfPiRuntime *sf_pkinit_ObjectGetLinked(sint16 id, sint32 kind);
    extern struct SfPiRuntime *sf_pkinit_ObjectMatchToRefID(sint16 id, sint32 kind);
    void ParkInitializeParticles(void);
    void ParkObjectivesRemaining(void);
    void ParkDetonateBombs(void);
    void iMuseumInit(sint16 id);
    void ParkObjectDamaged(sint16 id, sint16 by);
    void ParkObjectKilled(sint16 id, sint16 by);
    sint32 ParkExitCheck(void);
    void ParkBombDefused(sint16 id, sint16 by);
    sint32 ParkMeixingContact(void);
    sint32 ParkQuipCheck(sint16 id);
    struct SfPiRuntime *rt;
    struct SfPiRuntime *linked;
    int i;
    sint32 type;
    sint32 ltype;
    sint32 ref;
    /* FORCED: register_hint + shaping_local k666 - the 666 test constant held in s3 ($19) like retail (natural allocation swaps it with the
       hoisted 53 in s4). Best natural form: 1876/1880 bytes (cand pk_init24/pv1). */
    register sint32 k666 asm("$19");

    sf_pkinit_RegisterFogScrim(sf_pkinit_fog_80149D48);
    sf_pkinit_object_80149E00 = 0;
    sf_pkinit_total_80149E04 = 0;
    sf_pkinit_done_80149E08 = 0;
    sf_pkinit_byte_80149E0C = 0;
    sf_pkinit_byte_80149E10 = 0;
    sf_pkinit_busy_80149E14 = 0;
    sf_pkinit_func_8003CD50();
    ParkInitializeParticles();
    sf_pkinit_data_80148BE0.texts_04[0] = sf_pkinit_text_80149DA0;
    sf_pkinit_SaveObjectivesNTimersReinit(&sf_pkinit_data_80148BE0, 0);
    if (sf_pkinit_objective_8011699C->count_18 == 0) {
        sf_pkinit_LevelObjectiveAdd(0, -1);
        sf_pkinit_LevelObjectiveAdd(4, -1);
        if (sf_pkinit_objective_8011699C != 0) {
            sf_pkinit_objective_8011699C->flags_24 |= 7;
        }
        sf_pkinit_InterfaceStartCountdown(1200, 0, (void (*)())ParkDetonateBombs);
    } else if (sf_pkinit_objective_8011699C == 0 || !(sf_pkinit_objective_8011699C->done_10 & 1)) {
        sf_pkinit_InterfaceStartCountdown(sf_pkinit_InterfaceCountdownGet() / 20, 0, (void (*)())ParkDetonateBombs);
    }
    ParkPlaySongs22_23();
    sf_pkinit_DamageSetDamagedCallback((void (*)())ParkObjectDamaged);
    sf_pkinit_DamageSetDestroyedCallback((void (*)())ParkObjectKilled);
    sf_pkinit_LevelSetEOLCallback((void (*)())ParkExitCheck);
    sf_pkinit_SetCallback8001746C((void (*)())ParkStopSongs22_23);
    if (sf_pkinit_objective_8011699C == 0 || !(sf_pkinit_objective_8011699C->done_10 & 2)) {
        sf_pkinit_NPCCombatModeCallback((void (*)())ParkNpcTrigger);
    }
    sf_pkinit_NPCSetCopDeactivateCallback(sf_pkinit_func_80066848);
    sf_pkinit_UseSetSwitchCallback((void (*)())ParkBombDefused);
    sf_pkinit_UseSetComputerCallback((void (*)())ParkMeixingContact);
    sf_pkinit_ObjectSetQuipObjectCallback((void (*)())ParkQuipCheck);
    sf_pkinit_ObjectSetSpecialObjectCallback((void (*)())iMuseumInit);
    sf_pkinit_SetCallback8002D57C((void (*)())ParkForwardByteArg);
    sf_pkinit_SetUseStringCallback((void (*)())ParkCommArrayMessage);
    /* FORCED: block_barrier - the object loop written as a guarded do-while so k666 is set in the loop preheader after the entry test,
       where retail loads 666 (a set before a for loop is moved into an earlier jal delay slot). */
    i = 0;
    if (i < sf_pkinit_count_80116A5C) {
        k666 = 666;
        do {
        type = i == k666 ? 666 : sf_pkinit_models[sf_pkinit_info[i].model_00].type_00;
        if (type == 1) {
            ref = sf_pkinit_info[i].ref_30;
            if (ref == -1 || ref == k666 || sf_pkinit_models[sf_pkinit_info[ref].model_00].type_00 != 53)
                continue;
            sf_pkinit_object_80149E00 = sf_pkinit_info[i].gobj_34;
            if (sf_pkinit_objective_8011699C == 0 || !(sf_pkinit_objective_8011699C->done_10 & 2)) {
                sf_pkinit_NPCInitHostageTaker(sf_pkinit_object_80149E00->head.f.id_02);
            } else {
                do {
                    ltype = ref == k666 ? 666 : sf_pkinit_models[sf_pkinit_info[ref].model_00].type_00;
                    if (ltype == 53) {
                        sf_pkinit_info[ref].gobj_34->flags_23 |= 2;
                    }
                    ref = sf_pkinit_info[ref].ref_30;
                } while (ref != -1);
            }
        } else if (type == 53) {
            ref = sf_pkinit_info[i].ref_30;
            if (ref == -1 || (ref != k666 && sf_pkinit_models[sf_pkinit_info[ref].model_00].type_00 == 53)) {
                {
                /* FORCED: register_hint + asm_barrier + shaping_local l2 - keeps retail's copy of the ObjectGetLinked result into v1. */
                register struct SfPiRuntime *l2 asm("$3") = sf_pkinit_ObjectGetLinked(i, 2);
                __asm__("" : "=r"(l2) : "0"(l2));
                linked = l2;
                }
                if (linked->health_18->health_08 <= 0)
                    sf_pkinit_busy_80149E14 = 1;
            }
        } else if (type == 46) {
            rt = sf_pkinit_info[i].gobj_34;
            sf_pkinit_total_80149E04++;
            if (rt->head.f.flags_01 & 0x80)
                sf_pkinit_done_80149E08++;
            linked = sf_pkinit_ObjectMatchToRefID(i, 53);
            ltype = linked->head.f.id_02 == k666 ? 666 : sf_pkinit_models[sf_pkinit_info[linked->head.f.id_02].model_00].type_00;
            if (linked->head.f.id_02 != i && ltype == 53 && (rt->head.word & 0x8020) != 0x20)
                linked->flags_23 |= 2;
            if (linked->health_18->health_08 <= 0)
                sf_pkinit_dead_8011698C++;
        }
    } while (++i < sf_pkinit_count_80116A5C);
    }
    sf_pkinit_total_80149E04--;
    ParkObjectivesRemaining();
    if (sf_pkinit_npc_id_80116AAE != -1) {
        if (sf_pkinit_info[sf_pkinit_npc_id_80116AAE].gobj_34->state_22 == 2) {
            sf_pkinit_npc_name_80116934 = sf_pkinit_npc_text_80148BDC;
            sf_pkinit_info[sf_pkinit_npc_id_80116AAE].gobj_34->npc_1c->name_47 = 11;
            if (sf_pkinit_objective_8011699C == 0 || !(sf_pkinit_objective_8011699C->done_10 & 4)) {
                sf_pkinit_info[sf_pkinit_npc_id_80116AAE].gobj_34->flags_23 |= 2;
            }
        }
    }
    sf_pkinit_dmgfx_80116A20 = 11;
}

#else
typedef int sf_overlay_park_counterparts_ps1_only;
#endif

