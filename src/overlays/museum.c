/* SF1 unit: overlay_museum */
/* Authored MUSEUM overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_museum.h"

#ifdef SF_PS1_MATCHING
void MuseumOnPlayerContact(sint16 entity, sint16 player)
{
    if (player == gPlayerOffset &&
        !gMissionFailed &&
        entity == gLevelSpecificNpcID)
        MuseumNpcInteraction(0);
}

void MuseumStopSong12(void)
{
    SysStopSong(0, 12);
}

sint32 MuseumMissionNotFailed(void)
{
    if (gMissionFailed) {
        LevelReportMissionFailed();
        return 0;
    }
    return 1;
}

void MuseumNoOp(void)
{
}
void MuseumPlaySong12(void)
{
    SysPlaySong(0, 12, 0, 0);
}
void MuseumQueueNpcInteraction(sint16 entity)
{
    if (!gMissionFailed && entity == gLevelSpecificNpcID)
        SysExeTickQueueTimer(MuseumNpcInteraction, 2, 0);
}

sint32 MuseumLinkedObjectReady(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint16 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = (*(uint32 *)objects[link].gobj_34 & 0x22) != 0x20;
    return result;
}

void MuseumNpcStartMovie(sint16 entity)
{
    if (!gMissionFailed) {
        SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
        ((uint8 *)objects[gLevelSpecificNpcID].gobj_34)[35] |= 2;
        ObjectDoMovieEx(MuseumMovieData, 45, entity, entity);
    }
}

void MuseumWeaponCheck(sint32 unused, sint16 weapon)
{
    if (!gMissionFailed && !((gWeaponInfo[weapon].flags_0c >> 14) & 1))
        MuseumNpcInteraction(0);
}

sint32 MuseumObjectMode(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint32 result = 13;
    if (objects[index].mode_28 == 1)
        result = -1;
    return result;
}
#else
typedef int sf_overlay_museum_ps1_only;
#endif

/* SF1 unit: overlay_museum_counterparts */
/* MUSEUM.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_museum.h"

#ifdef SF_PS1_MATCHING
/* MUSEUM 0x801469F0; authored name; prototype func_80141744 (release the path mover, clear level callbacks, raise the alert). */
void MuseumReleaseMoverAndClearCallbacks(void)
{
    extern sint16 MuseumMoverObject;
    extern void DamageSetDamagedCallback(void *callback);
    extern void WeaponSetWeaponFiredCallback(void *callback);
    extern void npcSetLevelAlert(void);
    sint32 ref;

    ref = ((SfOverlayObject76 *)gameObjectsInfo)[MuseumMoverObject].link_30;
    if (ref != -1) {
        SysPostMessage(0x14, 1, MuseumMoverObject, ref, 0, 0, 0, 0);
    }
    DamageSetDamagedCallback(0);
    NPCCombatModeCallback(0);
    WeaponSetWeaponFiredCallback(0);
    npcSetLevelAlert();
}

/* MUSEUM 0x80146A78; authored name (header MuseumNpcInteraction); prototype func_801417CC (Phagan flees, mission failed; retail message 0x37). */
void MuseumNpcInteraction(sint16 event)
{
    struct SfMuHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfMuNpc { uint8 opaque00[71]; uint8 nameMsg_47; };
    struct SfMuRuntime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[20]; struct SfMuHealth *health_18; struct SfMuNpc *npc_1c; };
    struct SfMuObjectives { uint8 opaque00[16]; uint32 completed_10; uint32 flags_14; };
    struct SfMuObject { uint8 opaque00[36]; uint8 flags_24; uint8 opaque25[15]; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfMuObjectives *gObjectives;
    extern void MuseumReleaseMoverAndClearCallbacks(void);
    extern void CASRequestAction(sint16 id, sint32 action);
    extern void NPCSetAwarenessLevel(struct SfMuRuntime *rt, sint32 level, sint32 a, sint32 b);
    extern void LevelMissionFailed(sint16 reason, sint32 message, sint32 mode);
    struct SfMuRuntime *npc;

    MuseumReleaseMoverAndClearCallbacks();
    if (!gMissionFailed && (gObjectives == 0 || !(gObjectives->completed_10 & 1))) {
        npc = ((struct SfMuObject *)gameObjectsInfo)[gLevelSpecificNpcID].gobj_34;
        if (npc->health_18->health_08 > 0) {
            ((struct SfMuObject *)gameObjectsInfo)[npc->id_02].flags_24 = 4;
            CASRequestAction(npc->id_02, 0x25);
            npc->npc_1c->nameMsg_47 = 0x50;
            NPCSetAwarenessLevel(npc, 2, 1, 0);
        }
        if (gObjectives != 0) {
            gObjectives->flags_14 |= 1;
        }
        LevelMissionFailed(event, 0x37, 0);
    }
}

/* MUSEUM 0x80146DA0; authored name; prototype func_80141AA0 (class-65 switch use posts message 0x23 to its target). */
sint32 MuseumSwitchUse(sint16 id)
{
    struct SfMuRuntime { uint8 flags_00; uint8 opaque01; sint16 id_02; };
    struct SfMuObject { uint8 opaque00[48]; sint32 link_30; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    extern void sf_museum_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
    sint32 ref;

    if (id != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 65) {
        ref = ((struct SfMuObject *)gameObjectsInfo)[((struct SfMuObject *)gameObjectsInfo)[id].gobj_34->id_02].link_30;
        if (ref != -1 && !(((struct SfMuObject *)gameObjectsInfo)[ref].gobj_34->flags_00 & 8)) {
            sf_museum_SysPostMessage(0x23, 3, id, ref, 0, 0, 0, 0);
        }
        return 2;
    }
    return 3;
}

/* MUSEUM 0x801470AC; authored name; prototype func_80141D34 (lock-code message; retail XA 0x2D). */
uint32 MuseumLockCodeMessage(sint16 id)
{
    struct SfMuObject { uint8 opaque00[48]; sint32 link_30; uint8 opaque34[24]; };
    extern sint16 sf_museum_npc_id2_80116B00;
    extern uint8 sf_museum_lock_xa_80147D34;
    extern uint32 sf_museum_gLockCodeRequiredMsg;
    extern void sf_museum_SysPlayXA(sint16 track, const void *entity, sint32 force);

    if (id == ((struct SfMuObject *)gameObjectsInfo)[sf_museum_npc_id2_80116B00].link_30 && !sf_museum_lock_xa_80147D34) {
        sf_museum_lock_xa_80147D34 = 1;
        sf_museum_SysPlayXA(0x2D, 0, 1);
    }
    return sf_museum_gLockCodeRequiredMsg;
}

/* MUSEUM 0x80146C10; authored name; prototype func_80141964 (level NPC destroyed; retail XA 0x2C, action 0x5C and the radio flag). */
void MuseumNpcKilled(sint16 id, sint16 by)
{
    extern sint16 sf_museum_npc_id2_80116B00;
    extern uint8 sf_museum_gPlayerRadioFlag_80116944;
    extern uint8 sf_museum_SysSoundIsXAPlaying(void);
    extern void sf_museum_SysStopXA(void);
    extern void sf_museum_SysSoundQueueXA(sint32 entity, sint32 track);
    extern void sf_museum_GameSysSetLetterBoxMode(sint32 mode);
    extern void sf_museum_JoystickDeactivate(void);
    extern void sf_museum_CASRequestAction(sint32 id, sint32 action);

    if (!gMissionFailed && id == gLevelSpecificNpcID) {
        MuseumNpcInteraction(0);
    } else if (id == sf_museum_npc_id2_80116B00) {
        if (sf_museum_SysSoundIsXAPlaying()) {
            sf_museum_SysStopXA();
        }
        sf_museum_SysSoundQueueXA(-1, 0x2C);
        sf_museum_GameSysSetLetterBoxMode(1);
        sf_museum_JoystickDeactivate();
        sf_museum_CASRequestAction(gPlayerOffset, 0x5C);
        sf_museum_gPlayerRadioFlag_80116944 = 1;
    }
}

/* MUSEUM 0x80146F98; authored name; prototype counterpart of the guard surrender handler (camera cut, XA 0x39, objective completion). */
void MuseumGuardSurrender(sint16 id)
{
    struct SfMuRuntime { uint8 opaque00[35]; uint8 flags_23; };
    struct SfMuObject { uint8 opaque00[52]; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfMuObjectives { uint8 opaque00[36]; uint32 flags_24; };
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
    extern sint16 sf_museum_npc_id2_80116B00;
    extern struct SfMuObjectives *sf_museum_objectives_8011699C;
    extern sint32 sf_museum_sub_80082044(void (*cb)());
    extern void sf_museum_sub_8002CFAC(sint16 id, sint32 handle);
    extern void sf_museum_GameCameraRequestCutToBehind(void);
    extern void MuseumReleaseMoverAndClearCallbacks(void);
    extern void sf_museum_SysPlayXA(sint32 track, sint32 a, sint32 b);
    extern void sf_museum_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_museum_LevelObjectiveComplete(sint32 objective);
    extern void sf_museum_cb_80146944();

    sfMuInfo[sf_museum_npc_id2_80116B00].gobj_34->flags_23 &= 0xFD;
    sf_museum_sub_8002CFAC(id, sf_museum_sub_80082044(sf_museum_cb_80146944));
    sf_museum_GameCameraRequestCutToBehind();
    MuseumReleaseMoverAndClearCallbacks();
    sf_museum_SysPlayXA(0x39, 0, 1);
    sf_museum_LevelObjectiveAdd(2, -1);
    if (sf_museum_objectives_8011699C != 0) {
        sf_museum_objectives_8011699C->flags_24 &= ~1;
    }
    sf_museum_LevelObjectiveComplete(0);
}

/* MUSEUM 0x80147134; authored name; prototype counterpart of the use-string callback (model class 0x3B text). */
uint32 MuseumUseText(sint16 id, sint16 kind)
{
    struct SfMuObject { sint32 model_00; uint8 opaque04[44]; sint32 link_30; uint8 opaque34[24]; };
    struct SfMuModel { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
    extern struct SfMuModel *sf_museum_models_80116B98;
    extern uint32 sf_museum_text_80147C2C;
    extern uint32 sf_museum_text_80116308;
    sint32 ref;
    sint32 type;

    if (kind != 4) {
        return 0;
    }
    ref = sfMuInfo[id].link_30;
    type = ref == -1 ? 0x3B : (ref == 666 ? 666 : sf_museum_models_80116B98[sfMuInfo[ref].model_00].type_00);
    return type == 0x3B ? sf_museum_text_80147C2C : sf_museum_text_80116308;
}

/* MUSEUM 0x80147200; authored name; prototype counterpart of the level-specific use callback (lock code contact, objective completion). */
void MuseumUseLevSpecObj(sint16 id)
{
    struct SfMuObject { uint8 opaque00[48]; sint32 link_30; uint8 opaque34[24]; };
    struct SfMuHealth { uint8 opaque00[8]; sint16 value_08; };
    struct SfMuState { uint8 opaque00[8]; uint8 mode_08; };
    struct SfMuPlayer { uint8 opaque00[16]; struct SfMuState *state_10; uint8 opaque14[4]; struct SfMuHealth *health_18; };
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
    extern sint16 sf_museum_npc_id2_80116B00;
    extern uint8 sf_museum_lock_xa_80147D34;
    extern sint32 sf_museum_word_80116B2C;
    extern sint32 sf_museum_word_80116B20;
    extern uint8 sf_museum_byte_80116B24;
    extern struct SfMuPlayer *sf_museum_gObjPlayer_80116B9C;
    extern char *sf_museum_text_801162E0;
    extern void sf_museum_sub_8006C9D4(sint32 a, sint32 b);
    extern void sf_museum_sub_8008BBCC(void);
    extern void sf_museum_LevelObjectiveAdd(sint32 a, sint32 b);
    extern sint32 sf_museum_strlen(char *text);
    extern void sf_museum_sub_80017530(char *text, sint32 width);
    extern void sf_museum_sub_80092808(void);
    extern void sf_museum_LevelObjectiveComplete(sint32 objective);

    if (sfMuInfo[id].link_30 == sfMuInfo[sf_museum_npc_id2_80116B00].link_30) {
        sf_museum_sub_8006C9D4(-1, 0x2E);
        sf_museum_sub_8008BBCC();
        sf_museum_lock_xa_80147D34 = 1;
        sf_museum_LevelObjectiveAdd(1, -1);
    }
    if (sf_museum_word_80116B2C != sf_museum_word_80116B20) {
        if (!sf_museum_byte_80116B24 && sf_museum_gObjPlayer_80116B9C->health_18->value_08 > 0 && sf_museum_gObjPlayer_80116B9C->state_10->mode_08 != 6) {
            sf_museum_sub_80017530(sf_museum_text_801162E0, sf_museum_strlen(sf_museum_text_801162E0) * 2 + 24);
            sf_museum_sub_80092808();
        }
    } else {
        sf_museum_LevelObjectiveComplete(1);
    }
}

/* MUSEUM 0x80147398; authored name; prototype func_80141F94 (level init: objective bits, alarm-mode callback, level callbacks, path-switch reset, named NPCs). */
void MuseumLevelInit(sint32 mode)
{
    struct SfMuNpc { uint8 opaque00[71]; uint8 name_47; };
    struct SfMuPath { uint8 opaque00[356]; sint32 point_164; uint8 opaque168[4]; sint32 active_16c; };
    struct SfMuRuntime { uint8 flags_00; uint8 opaque01[11]; struct SfMuPath *path_0c; uint8 opaque10[12]; struct SfMuNpc *npc_1c; uint8 opaque20[2]; uint8 kind_22; uint8 flags_23; };
    struct SfMuObject { sint32 model_00; uint8 opaque04[44]; sint16 ref_30; uint8 opaque32[2]; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfMuModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfMuObjective { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[4]; uint32 done_10; uint8 opaque14[4]; sint32 count_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfMuTexts { sint32 unk_00; void **texts_04; };
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
    extern void (*sf_museum_cb_80115C80)();
    extern sint32 sf_museum_npc_text_80116330;
    extern sint32 sf_museum_npc_name_80116934;
    extern sint32 sf_museum_npc2_name_80116970;
    extern struct SfMuObjective *sf_museum_objective_8011699C;
    extern sint16 sf_museum_half_80116A20;
    extern sint32 sf_museum_count_80116A5C;
    extern sint16 sf_museum_npc_id_80116AAE;
    extern sint16 sf_museum_npc2_id_80116B00;
    extern struct SfMuModel *sf_museum_models_80116B98;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *SfJpObjectiveCountMsg;
#else
    extern uint8 sf_museum_text_80130130[];
#endif
    extern sint32 sf_museum_npc2_text_80147C28;
    extern struct SfMuTexts sf_museum_data_80147C30;
    extern sint16 sf_museum_switch_80147D30;
    extern uint8 sf_museum_alarm_80147D34;
    extern void sf_museum_LevelSetEOLCallback(void (*cb)());
    extern void sf_museum_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_museum_LevelObjectiveAdd(sint32 a, sint32 b);
    extern sint32 sf_museum_PathGetNumPoints(struct SfMuRuntime *rt);
    extern void sf_museum_PathSetPositionToPoint(struct SfMuRuntime *rt, sint32 point);
    extern void sf_museum_ObjectSetMovieDoneCallback(void (*cb)());
    extern void sf_museum_ObjectSetQuipObjectCallback(void (*cb)());
    extern void sf_museum_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_museum_ObjectSetAmbientSndIdxCallback(void (*cb)());
    extern void sf_museum_WeaponSetWeaponFiredCallback(void (*cb)());
    extern void sf_museum_npcSetLevelAlert(void);
    extern void sf_museum_NPCCombatModeCallback(void (*cb)());
    extern void sf_museum_DamageSetDamagedCallback(void (*cb)());
    extern void sf_museum_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_museum_SetLockedStringCallback(void (*cb)());
    extern void sf_museum_SetUseStringCallback(void (*cb)());
    extern void sf_museum_PickupSetKeyCallback(void (*cb)());
    extern void sf_museum_UseSetSwitchCallback(void (*cb)());
    extern void sf_museum_SaveObjectivesNTimersReinit(struct SfMuTexts *texts, sint32 *timer);
    extern void sf_museum_cb_80146BB4();
    extern void sf_museum_cb_80146C10();
    extern void sf_museum_cb_80146CCC();
    extern void sf_museum_cb_80146CF8();
    extern void sf_museum_cb_80146D1C();
    extern void sf_museum_cb_80146D54();
    extern void sf_museum_cb_80146DA0();
    extern void sf_museum_cb_80146EA8();
    extern void sf_museum_cb_80146F20();
    extern void sf_museum_cb_80146F98();
    extern void sf_museum_cb_80147068();
    extern void sf_museum_cb_801470AC();
    extern void sf_museum_cb_80147134();
    extern void sf_museum_cb_80147200();
    extern void sf_museum_cb_80147344();
    int i;
    sint16 type;
    sint16 ref;
    sint32 bit;
    sint32 count;
    sint32 point;
    struct SfMuRuntime *rt;

    sf_museum_switch_80147D30 = -1;
    sf_museum_alarm_80147D34 = 0;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    sf_museum_data_80147C30.texts_04[1] = SfJpObjectiveCountMsg;
#else
    sf_museum_data_80147C30.texts_04[1] = sf_museum_text_80130130;
#endif
    sf_museum_SaveObjectivesNTimersReinit(&sf_museum_data_80147C30, 0);
    if (sf_museum_objective_8011699C->count_18 == 0) {
        sf_museum_LevelObjectiveAdd(0, -1);
        if (sf_museum_objective_8011699C != 0) {
            count = sf_museum_objective_8011699C->count_08;
            for (bit = 0; bit < count; bit++) {
                if (sf_museum_objective_8011699C != 0) {
                    sf_museum_objective_8011699C->flags_24 |= 1 << bit;
                }
            }
        }
    }
    if (mode == 3) {
        sf_museum_cb_80146CCC();
    } else {
        sf_museum_cb_80115C80 = sf_museum_cb_80146CCC;
    }
    sf_museum_DamageSetDestroyedCallback(sf_museum_cb_80146C10);
    sf_museum_LevelSetObjectiveInstructionsCallback(sf_museum_cb_80146CF8);
    if (sf_museum_objective_8011699C == 0 || !(sf_museum_objective_8011699C->done_10 & 1)) {
        sf_museum_DamageSetDamagedCallback(sf_museum_cb_80146BB4);
        sf_museum_NPCCombatModeCallback(sf_museum_cb_80146D54);
        sf_museum_WeaponSetWeaponFiredCallback(sf_museum_cb_80147344);
    } else {
        sf_museum_npcSetLevelAlert();
    }
    sf_museum_LevelSetEOLCallback(sf_museum_cb_80146D1C);
    sf_museum_UseSetSwitchCallback(sf_museum_cb_80146DA0);
    sf_museum_ObjectSetQuipObjectCallback(sf_museum_cb_80146EA8);
    sf_museum_ObjectSetSpecialObjectCallback(sf_museum_cb_80146F20);
    sf_museum_ObjectSetMovieDoneCallback(sf_museum_cb_80146F98);
    sf_museum_ObjectSetAmbientSndIdxCallback(sf_museum_cb_80147068);
    sf_museum_SetLockedStringCallback(sf_museum_cb_801470AC);
    sf_museum_SetUseStringCallback(sf_museum_cb_80147134);
    sf_museum_PickupSetKeyCallback(sf_museum_cb_80147200);
    for (i = 0; i < sf_museum_count_80116A5C; i++) {
        type = i != 666 ? sf_museum_models_80116B98[sfMuInfo[i].model_00].type_00 : 666;
        if (type == 0x22) {
            ref = sfMuInfo[i].ref_30;
            if (ref != -1 && (ref != 666 ? sf_museum_models_80116B98[sfMuInfo[ref].model_00].type_00 : 666) != 0x77 &&
                (rt = sfMuInfo[ref].gobj_34) != 0 && rt->kind_22 == 9) {
                if (sf_museum_objective_8011699C == 0 || !(sf_museum_objective_8011699C->done_10 & 1)) {
                    rt->flags_00 |= 5;
                    point = sf_museum_PathGetNumPoints(rt) - 1;
                    if (rt->path_0c != 0) {
                        rt->path_0c->active_16c = 1;
                        rt->path_0c->point_164 = point;
                    }
                    sf_museum_PathSetPositionToPoint(rt, point);
                } else {
                    rt->flags_00 &= ~5;
                    if (rt->path_0c != 0) {
                        rt->path_0c->active_16c = 0;
                        rt->path_0c->point_164 = 0;
                    }
                    sf_museum_PathSetPositionToPoint(rt, 0);
                }
                sf_museum_switch_80147D30 = i;
            }
        } else if (type == 0x63 && !sf_museum_alarm_80147D34 && (sfMuInfo[i].gobj_34->flags_00 & 0x20)) {
            sf_museum_alarm_80147D34 = 1;
        }
    }
    if (sf_museum_npc_id_80116AAE != -1) {
        sf_museum_npc_name_80116934 = sf_museum_npc_text_80116330;
        sfMuInfo[sf_museum_npc_id_80116AAE].gobj_34->npc_1c->name_47 = 9;
        if (sf_museum_objective_8011699C != 0 && (sf_museum_objective_8011699C->done_10 & 1)) {
            sfMuInfo[sf_museum_npc_id_80116AAE].gobj_34->flags_23 |= 2;
        }
    }
    if (sf_museum_npc2_id_80116B00 != -1) {
        sf_museum_npc2_name_80116970 = sf_museum_npc2_text_80147C28;
        sfMuInfo[sf_museum_npc2_id_80116B00].gobj_34->npc_1c->name_47 = 0x32;
        if (sf_museum_objective_8011699C == 0 || !(sf_museum_objective_8011699C->done_10 & 1)) {
            sfMuInfo[sf_museum_npc2_id_80116B00].gobj_34->flags_23 |= 2;
        }
    }
    sf_museum_half_80116A20 = 11;
}

/* MUSEUM 0x8014797C; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); message handler of the falling plane target (41-entry jump table 0x8014694C). FORCED (shaping_local): see the comment in the body. */
void TGTMUSEUMObjDispatch(void *message)
{
    struct SfMpVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfMpMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; sint32 *data_0c; };
    struct SfMpFrame { uint8 opaque00[20]; struct SfMpVec pos_14; };
    struct SfMpModel { uint8 opaque00[40]; uint32 flags_28; };
    struct SfMpAnim { uint8 opaque00[10]; uint8 flags_0a; uint8 opaque0b; struct SfMpFrame *frame_0c; struct SfMpModel *model_10; };
    struct SfMpPath { uint8 opaque00[4]; sint32 cur_y_04; };
    struct SfMpGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfMpAnim *anim_08; struct SfMpPath *path_0c;
        sint32 unk_10; uint8 opaque14[14]; uint8 unk_22; };
    struct SfMpObj { uint8 opaque00[52]; struct SfMpGobj *runtime_34; uint8 opaque38[20]; };
    extern struct SfMpObj *sf_mplane_info;
    extern uint8 sf_mplane_target_80147C58[];
    extern void sf_mplane_CobjAddBulletCollisionBoxGobj(struct SfMpGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_mplane_CobjAddCollisionBoxGobj(struct SfMpGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_mplane_CobjRemoveBulletCollisionBoxGobj(struct SfMpGobj *gobj);
    extern void sf_mplane_CobjRemoveCollisionBoxGobj(struct SfMpGobj *gobj);
    extern void sf_mplane_EGSFrameSetPosition3(struct SfMpFrame *frame, sint32 a, struct SfMpVec *pos);
    extern void sf_mplane_TargetInitGobj(struct SfMpGobj *gobj, void *target, sint32 a, sint32 b);
    extern void sf_mplane_MovementGobjInit(struct SfMpGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_mplane_PhysicsGobjBasicInit(struct SfMpGobj *gobj, sint32 a, sint32 b);
    extern void sf_mplane_CollisionGobjBasicInit(struct SfMpGobj *gobj, sint32 y, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    struct SfMpMsg *msg = (struct SfMpMsg *)message;
    struct SfMpGobj *m;
    struct SfMpVec p;
    struct SfMpVec v;

    m = sf_mplane_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 6:
        sf_mplane_CobjAddBulletCollisionBoxGobj(m, 1, 0, 0);
        sf_mplane_CobjAddCollisionBoxGobj(m, 1, 0, 1, 0);
        break;
    case 5:
        sf_mplane_CobjRemoveBulletCollisionBoxGobj(m);
        sf_mplane_CobjRemoveCollisionBoxGobj(m);
        break;
    case 42:
        p.vx = m->anim_08->frame_0c->pos_14.vx;
        p.vy = m->anim_08->frame_0c->pos_14.vy;
        p.vz = m->anim_08->frame_0c->pos_14.vz;
        p.vy = -p.vy;
        p.vy = *msg->data_0c;
        sf_mplane_EGSFrameSetPosition3(m->anim_08->frame_0c, 0, &p);
        break;
    case 41:
        v.vx = m->anim_08->frame_0c->pos_14.vx;
        v.vy = m->anim_08->frame_0c->pos_14.vy;
        v.vz = m->anim_08->frame_0c->pos_14.vz;
        v.vy = -v.vy;
        *msg->data_0c = v.vy;
        break;
    case 2:
        LevelCreateGOBJ(m->id_02, 0);
        m->unk_22 = 3;
        sf_mplane_TargetInitGobj(m, sf_mplane_target_80147C58, 0, 0);
        /* FORCED: shaping_local t1 computes the new flags1 byte before the flags0 update so its load is scheduled first and the two stores stay flags0-then-flags1 like retail; best natural 156/160 (load order of the two flag bytes swapped). */
        {
            uint8 t1 = m->flags1_01 & 0xF8;

            m->flags0_00 &= 0x77;
            m->unk_10 = 0;
            m->flags1_01 = t1;
        }
        sf_mplane_MovementGobjInit(m, 0, 0, 0, 0);
        sf_mplane_PhysicsGobjBasicInit(m, 0x10000, 1);
        sf_mplane_CollisionGobjBasicInit(m, m->path_0c->cur_y_04, 0x666, 0x1000, 0x800, 0xC00);
        m->anim_08->flags_0a |= 0x20;
        m->anim_08->model_10->flags_28 |= 0x8000;
        break;
    }
}

#else
typedef int sf_overlay_museum_counterparts_ps1_only;
#endif

