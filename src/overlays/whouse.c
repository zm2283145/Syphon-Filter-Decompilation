/* SF1 unit: overlay_whouse */
/* Authored WHOUSE overlay grouping; original translation units/types unknown. */
#include "sf/overlay_whouse.h"

/* Authored name; no prototype MAP counterpart. */
sint32 WhouseFenceMessageId(void)
{
    sint32 r = -1;
    if (gElectricFenceFlag)
        r = 0x21;
    return r;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *WhouseGetData(void)
{
    return sf_whouse_data_80146634;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *WhouseSelectData(sint32 object, sint16 code)
{
    uint8 *p = sf_whouse_data_80146634;
    (void)object;
    if (code)
        p = 0;
    return p;
}

/* Authored name; no prototype MAP counterpart. */
void WhouseStartGenerators(void)
{
    sub_8006BC98(0, 7, 0, 0);
    SysSoundQueueExciteSong(0, 0x18);
}

/* Authored name; no prototype MAP counterpart. */
void WhouseStopChannels(void)
{
    sub_8006BE10(0, 7);
    sub_8006BE10(0, 0x18);
}

/* Authored name; no prototype MAP counterpart. */
sint32 WhouseSelectMessage(sint32 object, sint16 code)
{
    (void)object;
    if (code == 0)
        return (sint32)(uintptr_t)sf_whouse_data_80146634;
    if (code == 3)
        return sf_whouse_word_80148514;
    if (code == 4)
        return gPowerSwitchMsg;
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void WhouseShowObjectiveCount(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *WhouseCountTexts[3]; /* title, plural and singular formats */

    StringObjectiveObjectsRemaining2(sf_whouse_data_80148578, (sint32)WhouseCountTexts[0], (sint32)WhouseCountTexts[1], (void *)WhouseCountTexts[2], sf_whouse_half_80148610, sf_whouse_half_8014860C);
#else
    StringObjectiveObjectsRemaining2(sf_whouse_data_80148578, sf_whouse_word_8014850C, sf_whouse_word_80116318,
                                     sf_whouse_data_80146634, sf_whouse_half_80148610, sf_whouse_half_8014860C);
#endif
}

/* Authored name; no prototype MAP counterpart. */
sint32 WhouseObjectiveFlag4(void)
{
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 4)) {
        sub_8006C620(0x84, 0, 1);
        return 1;
    }
    LevelReportMissionFailed();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
sint32 WhouseObjectiveFlags5(void)
{
    if (!sf_whouse_byte_80116B24) {
        if (gObjectives) {
            if (*(sint32 *)(gObjectives + 0x10) & 4) {
                if (*(sint32 *)(gObjectives + 0x10) & 1)
                    return 1;
            }
        }
    }
    LevelReportMissionFailed();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void WhouseMovieOnId(sint16 index)
{
    sint32 v = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    if (!sf_whouse_byte_80116B24 && v == sf_whouse_half_80116AAE)
        ObjectDoMovieEx(sf_whouse_movie_80146E44, 0x2D, index, index);
}

/* Authored name; no prototype MAP counterpart. */
void WhouseAlarmOnId(sint16 a, sint16 id)
{
    if (id == sf_whouse_word_80116AB0 && !sf_whouse_alarm_started && a == sf_whouse_half_80116AAE
        && !(**(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(a) + 0x34) & 0x20)) {
        sf_whouse_alarm_started = 1;
        sub_8006C620(0x80, 0, 1);
    }
}

/* Authored name; no prototype MAP counterpart. */
void WhouseAlarmTriggered(sint16 id)
{
    if (id == sf_whouse_half_80116AAE && !(**(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(id) + 0x34) & 0x20)) {
        if ((uint8)SysSoundIsXAPlaying())
            sub_8006C7CC();
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x14) |= 1;
        sub_80017970(0, 0x81, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void WhouseFinishObjective(void)
{
    uint8 *o;
    sub_8002CFAC(sf_whouse_half_80148608, sf_whouse_half_80116946);
    GameCameraRequestCutToBehind();
    CASRequestAction(sf_whouse_half_80116AAE, 0x56);
    o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_whouse_half_80116AAE) + 0x34);
    o[0] |= 0x20;
    o[0x23] |= 8;
    if (gObjectives)
        *(sint32 *)(gObjectives + 0x24) &= ~1;
    LevelObjectiveComplete(0);
}

/* Authored name; no prototype MAP counterpart. */
sint32 WhouseFenceShutdown(sint16 index)
{
    sint32 cls;
    sint32 i;
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls != 0x24 && cls != 0x7B)
        return 3;
    gElectricFenceFlag = 0;
    for (i = 0; i < SF_LEVEL_MATRIX_COUNT; i++) {
        if (i != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(i)->definition_00)->class_00 == 0x60)
            SysPostMessage(0x1B, 4, index, i, 0, 0, 0, 0);
    }
    LevelObjectiveComplete(1);
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void WhouseCrateDestroyed(sint16 index)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void StringInteractObjectsRemaining(char *out, char *many, char *one, sint32 left);
    extern char WhouseCrateText[];
    extern char *WhouseCrateFormats[2]; /* plural and singular */
#endif
    sint32 cls;
    sint16 count;
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls == 0x59) {
        count = ++sf_whouse_half_80148610;
        if (count < sf_whouse_half_8014860C) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
            StringInteractObjectsRemaining(WhouseCrateText, WhouseCrateFormats[0], WhouseCrateFormats[1], sf_whouse_half_8014860C - count);
#else
            sub_8008B9B4(sf_whouse_word_80148510, sf_whouse_half_8014860C - count);
#endif
            WhouseShowObjectiveCount();
            if (sf_whouse_half_80148610 == 1 && sf_whouse_half_80130C88 == 0xE) {
                sub_8006C9D4(-1, 0x7E);
                GameSysSetLetterBoxMode(1);
                sub_800354E8();
                CASRequestAction(sf_whouse_word_80116AB0, 0x5C);
                sf_whouse_byte_80116944 = 1;
            }
            if (!sf_whouse_byte_80116B24 && *(sint16 *)(*(uint8 **)(gObjPlayer + 0x18) + 8) > 0
                && (*(uint8 **)(gObjPlayer + 0x10))[8] != 6) {
                sub_80017530(sf_whouse_word_801162E0, sf_whouse_strlen(sf_whouse_word_801162E0) * 2 + 0x18);
                sub_80092808();
            }
        } else {
            WhouseShowObjectiveCount();
            if (sf_whouse_half_80130C88 == 0xF) {
                sub_8006C9D4(-1, 0x83);
                GameSysSetLetterBoxMode(1);
                sub_800354E8();
                CASRequestAction(sf_whouse_word_80116AB0, 0x5C);
                sf_whouse_byte_80116944 = 1;
            }
            LevelObjectiveComplete(2);
        }
    }
}

/* SF1 unit: overlay_whouse_counterparts */
/* WHOUSE.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_whouse.h"

#ifdef SF_PS1_MATCHING
/* WHOUSE 0x80146EB0: expiry callback registered by WhouseLevelAlert. */
void WhouseCountdownExpired(void)
{
    struct SfWhCountdownHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfWhCountdownPlayer { uint8 opaque00[24]; struct SfWhCountdownHealth *health_18; };
    extern struct SfWhCountdownPlayer *sf_whouse_countdown_player;
    extern sint32 sf_whouse_countdown_death_line;
    extern uint8 sf_whouse_countdown_failed;
    extern sint32 gExploShakeVector[4];
    extern sint32 sf_whouse_countdown_player_id;
    extern void LevelMissionFailed(sint16 reason, sint32 xa, uint8 secondary);
    extern void GameCameraShakeStart(uint8 *shake, sint32 magnitude, sint32 duration,
                                     sint32 *amplitude, uint8 *frame, sint32 *position);
    extern void EGSDisplaySetFlashTime(sint32 time);
    extern void sf_whouse_ParticleFireWaveDeath(void);
    extern void DamageKillAllPeople(sint32 by, sint16 kind);

    if (sf_whouse_countdown_player->health_18->health_08 > 0)
        sf_whouse_countdown_death_line = 273;
    if (!sf_whouse_countdown_failed)
        LevelMissionFailed(0, -1, 0);
    GameCameraShakeStart(0, 5, 1, gExploShakeVector, 0, 0);
    EGSDisplaySetFlashTime(10);
    sf_whouse_ParticleFireWaveDeath();
    DamageKillAllPeople(sf_whouse_countdown_player_id, 17);
}

/* WHOUSE 0x80147848; iWhouseInit (prototype name); prototype iWhouseInit (level init: alert state, objectives, callbacks, sniffer and crate scan, NPC name). */
void iWhouseInit(void)
{
    struct SfWhNpc { uint8 opaque00[71]; uint8 name_47; };
    struct SfWhRuntime { uint8 flags_00; uint8 opaque01[7]; void *anim_08; uint8 opaque0c[22]; uint8 state_22; uint8 flags_23; };
    struct SfWhObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfWhRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfWhModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfWhObjective { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[4]; uint32 done_10; uint8 opaque14[4]; sint32 added_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfWhTexts { sint32 unk_00; void **texts_04; };
    extern struct SfWhObject *sfWhInfo __asm__("gameObjectsInfo");
    extern sint32 sf_whouse_npc_name_80116934;
    extern struct SfWhObjective *sf_whouse_objective_8011699C;
    extern sint16 sf_whouse_half_80116A20;
    extern uint8 sf_whouse_byte_80116A3C;
    extern sint32 sf_whouse_count_80116A5C;
    extern uint8 sf_whouse_alerted_80116A95;
    extern sint16 sf_whouse_npc_id_80116AAE;
    extern struct SfWhModel *sf_whouse_models_80116B98;
    extern sint32 sf_whouse_npc_text_80148514;
    extern struct SfWhTexts sf_whouse_data_80148540;
    extern uint8 sf_whouse_text_80148578[];
    extern sint32 sf_whouse_word_80148604;
    extern sint16 sf_whouse_ref_80148608;
    extern sint16 sf_whouse_sniffers_8014860C;
    extern sint16 sf_whouse_sniffers_set_80148610;
    extern uint8 sf_whouse_byte_80148614;
    extern void sf_whouse_LevelSetEOLCallback(void (*cb)());
    extern void sf_whouse_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_whouse_ObjectSetMovieDoneCallback(void (*cb)());
    extern void sf_whouse_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_whouse_SfObjectSetCallback8002D56C(void (*cb)());
    extern void sf_whouse_npcSetLevelAlert(void);
    extern void sf_whouse_DamageSetDamagedCallback(void (*cb)());
    extern void sf_whouse_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_whouse_SetLockedStringCallback(void (*cb)());
    extern void sf_whouse_SetUseStringCallback(void (*cb)());
    extern void sf_whouse_UseSetComputerCallback(void (*cb)());
    extern void sf_whouse_UseSetSwitchCallback(void (*cb)());
    extern void sf_whouse_func_80092308(struct SfWhTexts *texts, sint32 *timer);
    extern void sf_whouse_EGSDisplayRegisterSnifferAnim(void *anim);
    struct SfWhRuntime *rt;
    struct SfWhRuntime *npc;
    int i;
    int j;
    int n;
    int type;

    sf_whouse_ref_80148608 = -1;
    sf_whouse_word_80148604 = 0;
    sf_whouse_sniffers_8014860C = 0;
    sf_whouse_sniffers_set_80148610 = 0;
    sf_whouse_byte_80148614 = 0;
    sf_whouse_alerted_80116A95 = 1;
    sf_whouse_npcSetLevelAlert();
    sf_whouse_data_80148540.texts_04[2] = sf_whouse_text_80148578;
    sf_whouse_func_80092308(&sf_whouse_data_80148540, 0);
    if (sf_whouse_objective_8011699C->added_18 == 0) {
        sf_whouse_LevelObjectiveAdd(0, -1);
        sf_whouse_LevelObjectiveAdd(1, -1);
        sf_whouse_LevelObjectiveAdd(2, -1);
        sf_whouse_LevelObjectiveAdd(3, -1);
        if (sf_whouse_objective_8011699C != 0) {
            n = sf_whouse_objective_8011699C->count_08;
            for (j = 0; j < n; j++) {
                if (sf_whouse_objective_8011699C != 0) {
                    sf_whouse_objective_8011699C->flags_24 |= 1 << j;
                }
            }
        }
    }
    sf_whouse_DamageSetDamagedCallback((void (*)())WhouseAlarmOnId);
    sf_whouse_DamageSetDestroyedCallback((void (*)())WhouseAlarmTriggered);
    sf_whouse_LevelSetEOLCallback((void (*)())WhouseObjectiveFlags5);
    sf_whouse_UseSetSwitchCallback((void (*)())WhouseCrateDestroyed);
    sf_whouse_UseSetComputerCallback((void (*)())WhouseFenceShutdown);
    sf_whouse_ObjectSetSpecialObjectCallback((void (*)())WhouseMovieOnId);
    sf_whouse_ObjectSetMovieDoneCallback((void (*)())WhouseFinishObjective);
    sf_whouse_SfObjectSetCallback8002D56C(WhouseFenceMessageId);
    sf_whouse_SetLockedStringCallback((void (*)())WhouseGetData);
    sf_whouse_SetUseStringCallback((void (*)())WhouseSelectMessage);
    for (i = 0; i < sf_whouse_count_80116A5C; i++) {
        rt = sfWhInfo[i].gobj_34;
        type = i == 666 ? 666 : sf_whouse_models_80116B98[sfWhInfo[i].model_00].type_00;
        if (type == 0x59) {
            if (++sf_whouse_sniffers_8014860C == 1) {
                sf_whouse_EGSDisplayRegisterSnifferAnim(rt->anim_08);
            }
            if (rt->flags_00 & 0x20) {
                sf_whouse_sniffers_set_80148610++;
            }
        } else if (type == 0x24 || type == 0x7B) {
            if (rt->flags_00 & 0x20) {
                sf_whouse_byte_80116A3C = 0;
            }
        }
    }
    WhouseShowObjectiveCount();
    if (sf_whouse_npc_id_80116AAE != -1) {
        npc = sfWhInfo[sf_whouse_npc_id_80116AAE].gobj_34;
        if (npc->state_22 == 2) {
            if (sf_whouse_objective_8011699C == 0 || !(sf_whouse_objective_8011699C->done_10 & 1)) {
                sf_whouse_npc_name_80116934 = sf_whouse_npc_text_80148514;
            } else {
                npc->flags_23 |= 2;
            }
            sf_whouse_ref_80148608 = sfWhInfo[sf_whouse_npc_id_80116AAE].ref_30;
        }
    }
    sf_whouse_half_80116A20 = 11;
}

/* WHOUSE 0x80146FBC; authored name; prototype counterpart of the level alert handler (objectives reset, countdown, generators). */
void WhouseLevelAlert(sint32 mode)
{
    struct SfWhObjectives { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[12]; sint32 done_18; uint8 opaque1c[8]; uint32 flags_24; };
    extern uint8 sf_whouse_alerted_80116A95;
    extern struct SfWhObjectives *sf_whouse_objectives_8011699C;
    extern uint8 sf_whouse_data_80148518[];
    extern void (*sf_whouse_cb_80115C80)();
    extern uint8 sf_whouse_byte_8011692C;
    extern sint16 sf_whouse_gDefaultLevelDmgFX;
    extern void sf_whouse_npcSetLevelAlert(void);
    extern void sf_whouse_SaveObjectivesNTimersReinit(void *objectives, sint32 *timer);
    extern void sf_whouse_LevelObjectiveAdd(sint32 a, sint32 b);
    extern sint32 sf_whouse_InterfaceCountdownGet(void);
    extern void sf_whouse_InterfaceStartCountdownAfterGameCam(sint32 seconds, sint32 a, void (*done)());
    extern void sf_whouse_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_whouse_cb_80146EB0();
    struct SfWhObjectives *obj;
    sint32 count;
    sint32 i;

    sf_whouse_alerted_80116A95 = 1;
    sf_whouse_npcSetLevelAlert();
    sf_whouse_SaveObjectivesNTimersReinit(sf_whouse_data_80148518, 0);
    if (sf_whouse_objectives_8011699C->done_18 == 0) {
        sf_whouse_LevelObjectiveAdd(0, -1);
        if (sf_whouse_objectives_8011699C != 0) {
            count = sf_whouse_objectives_8011699C->count_08;
            for (i = 0; i < count; i++) {
                obj = sf_whouse_objectives_8011699C;
                if (obj != 0) {
                    obj->flags_24 |= 1 << i;
                }
            }
        }
        sf_whouse_InterfaceStartCountdownAfterGameCam(900, 0, sf_whouse_cb_80146EB0);
    } else {
        sf_whouse_InterfaceStartCountdownAfterGameCam((sint16)((sint16)sf_whouse_InterfaceCountdownGet() / 20), 0, sf_whouse_cb_80146EB0);
    }
    if (mode == 3) {
        WhouseStartGenerators();
    } else {
        sf_whouse_cb_80115C80 = WhouseStartGenerators;
    }
    sf_whouse_byte_8011692C = 1;
    sf_whouse_LevelSetObjectiveInstructionsCallback(WhouseStopChannels);
    sf_whouse_gDefaultLevelDmgFX = 20;
}

/* WHOUSE 0x80147C90; authored name; second warehouse level init (alert, objectives 2-3, EOL/switch/use-string callbacks, sniffer scan); counterpart of iWhouseInit. */
void iWhouse2Init(void)
{
    struct SfWhRuntime { uint8 flags_00; uint8 opaque01[7]; void *anim_08; uint8 opaque0c[22]; uint8 state_22; uint8 flags_23; };
    struct SfWhObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfWhRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfWhModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfWhObjective { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[4]; uint32 done_10; uint8 opaque14[4]; sint32 added_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfWhTexts { sint32 unk_00; void **texts_04; };
    extern struct SfWhObject *sfWhInfo __asm__("gameObjectsInfo");
    extern struct SfWhObjective *sf_whouse_objective_8011699C;
    extern sint16 sf_whouse_half_80116A20;
    extern uint8 sf_whouse_byte_80116A3C;
    extern sint32 sf_whouse_count_80116A5C;
    extern uint8 sf_whouse_alerted_80116A95;
    extern struct SfWhModel *sf_whouse_models_80116B98;
    extern struct SfWhTexts sf_whouse_data_80148540;
    extern uint8 sf_whouse_text_80148578[];
    extern sint16 sf_whouse_sniffers_8014860C;
    extern sint16 sf_whouse_sniffers_set_80148610;
    extern void sf_whouse_LevelSetEOLCallback(void (*cb)());
    extern void sf_whouse_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_whouse_npcSetLevelAlert(void);
    extern void sf_whouse_SetUseStringCallback(void (*cb)());
    extern void sf_whouse_UseSetSwitchCallback(void (*cb)());
    extern void sf_whouse_func_80092308(struct SfWhTexts *texts, sint32 *timer);
    extern void sf_whouse_EGSDisplayRegisterSnifferAnim(void *anim);
    struct SfWhRuntime *rt;
    int i;
    int type;

    sf_whouse_sniffers_8014860C = 0;
    sf_whouse_sniffers_set_80148610 = 0;
    sf_whouse_alerted_80116A95 = 1;
    sf_whouse_npcSetLevelAlert();
    sf_whouse_data_80148540.texts_04[2] = sf_whouse_text_80148578;
    sf_whouse_func_80092308(&sf_whouse_data_80148540, 0);
    if (sf_whouse_objective_8011699C->added_18 == 0) {
        sf_whouse_LevelObjectiveAdd(2, -1);
        sf_whouse_LevelObjectiveAdd(3, -1);
    }
    sf_whouse_LevelSetEOLCallback((void (*)())WhouseObjectiveFlag4);
    sf_whouse_UseSetSwitchCallback((void (*)())WhouseCrateDestroyed);
    sf_whouse_SetUseStringCallback((void (*)())WhouseSelectData);
    sf_whouse_byte_80116A3C = 0;
    for (i = 0; i < sf_whouse_count_80116A5C; i++) {
        rt = sfWhInfo[i].gobj_34;
        type = i == 666 ? 666 : sf_whouse_models_80116B98[sfWhInfo[i].model_00].type_00;
        if (type == 0x59) {
            if (++sf_whouse_sniffers_8014860C == 1) {
                sf_whouse_EGSDisplayRegisterSnifferAnim(rt->anim_08);
            }
            if (rt->flags_00 & 0x20) {
                sf_whouse_sniffers_set_80148610++;
            }
        }
    }
    WhouseShowObjectiveCount();
    sf_whouse_half_80116A20 = 11;
}

/* WHOUSE 0x80147E68; authored name (prototype func_8014216C, the moving-platform message handler); 25-entry jump table 0x80146E4C (D_WHOUSE_80146E4C); retail adds the fall counter, platform songs and camera shake. */
void WhousePlatformObjDispatch(void *message)
{
    struct SfWhpVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfWhpMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; };
    struct SfWhpAnim { uint8 opaque00[9]; uint8 rate_09; uint8 opaque0a[2]; sint16 *matrix_0c; };
    struct SfWhpPath { uint8 opaque00[4]; sint32 progress_04; uint8 opaque08[24]; sint32 vel_x_20; sint32 vel_y_24; sint32 vel_z_28; uint8 opaque2c[4];
        struct SfWhpVec pos_30; uint8 opaque40[112]; struct SfWhpVec target_b0; uint8 opaquec0[48]; struct SfWhpVec push_f0; uint8 opaque100[1];
        uint8 unk_101; uint8 opaque102[6]; uint8 unk_108; uint8 opaque109[35]; sint32 end_12c; uint8 opaque130[100]; uint32 flags_194; };
    struct SfWhpGobj { uint8 timer_00; uint8 flags1_01; sint16 id_02; sint32 unk_04; struct SfWhpAnim *anim_08; struct SfWhpPath *path_0c;
        uint8 opaque10[18]; uint8 unk_22; };
    struct SfWhpObj { uint8 opaque00[52]; struct SfWhpGobj *runtime_34; uint8 opaque38[20]; };
    extern struct SfWhpObj *sf_whplat_info;
    extern sint32 sf_whplat_tick_80116A88;
    extern sint32 sf_whplat_falls_801485FC;
    extern sint32 sf_whplat_song_80148600;
    extern uint8 sf_whplat_shake_801485B8[];
    extern uint8 sf_whplat_shakeparm_80148568[];
    extern sint32 sf_whplat_PathGetVelocity(struct SfWhpGobj *gobj);
    extern void sf_whplat_PathGetPoint(struct SfWhpGobj *gobj, sint32 index, struct SfWhpVec *out);
    extern void sf_whplat_SysPlaySong(sint32 a, sint32 song, struct SfWhpGobj *gobj, sint32 b);
    extern void sf_whplat_MatrixNormal_0(sint16 *in, sint16 *out);
    extern void sf_whplat_MovementRemoveGobj(struct SfWhpGobj *gobj);
    extern void sf_whplat_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_whplat_MovementAddGobj(struct SfWhpGobj *gobj);
    extern void sf_whplat_GameCameraShakeStart(void *shake, sint32 a, sint32 b, void *parm, sint16 *frame, sint32 d);
    extern void sf_whplat_CobjAddCollisionBoxGobj(struct SfWhpGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_whplat_CobjRemoveCollisionBoxGobj(struct SfWhpGobj *gobj);
    extern void sf_whplat_MovementGobjInit(struct SfWhpGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_whplat_PhysicsGobjBasicInit(struct SfWhpGobj *gobj, sint32 a, sint32 b);
    extern void sf_whplat_CollisionGobjBasicInit(struct SfWhpGobj *gobj, sint32 y, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    extern void InitAttachObjectPath(struct SfWhpGobj *gobj, sint32 mode);
    struct SfWhpMsg *msg = (struct SfWhpMsg *)message;
    struct SfWhpGobj *m;
    struct SfWhpPath *path;
    struct SfWhpPath *p2;
    struct SfWhpVec v;
    struct SfWhpVec w;
    struct SfWhpVec d;
    sint32 limit;
    sint32 z;
    uint8 done;
    uint8 stopped;
    sint16 *mat;
    m = sf_whplat_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 10:
        path = m->path_0c;
        if (path == 0) {
            break;
        }
        done = 0;
        if ((m->flags1_01 & 7) == 1) {
            m->timer_00++;
            if (m->flags1_01 & 0x80) {
                limit = (double)sf_whplat_PathGetVelocity(m);
            } else {
                limit = 13;
            }
            if (m->timer_00 >= limit) {
                m->flags1_01 = (m->flags1_01 & 0xF8) | 2;
                v.vx = v.vy = 0;
                v.vz = 0x16C16;
                m->path_0c->push_f0.vx += v.vx;
                m->path_0c->push_f0.vy += v.vy;
                m->path_0c->push_f0.vz += v.vz;
                sf_whplat_PathGetPoint(m, 1, &v);
                m->path_0c->end_12c = m->unk_04 = v.vy;
            } else if (m->timer_00 & 1) {
                z = 0x4FA4F;
                if (m->timer_00 & 2) {
                    z = -0x4FA4F;
                }
                w.vz = z;
                w.vx = w.vy = 0;
                m->path_0c->push_f0.vx += w.vx;
                m->path_0c->push_f0.vy += w.vy;
                m->path_0c->push_f0.vz += w.vz;
            }
        } else if ((m->flags1_01 & 7) == 2 && path->progress_04 < path->end_12c + 75) {
            v = path->pos_30;
            w = m->path_0c->target_b0;
            if ((uint32)v.vy <= 10000 && w.vz == 0) {
                m->flags1_01 = (m->flags1_01 & 0xF8) | 3;
                d.vx = d.vy = 0;
                d.vz = -0xE38E3;
                m->path_0c->push_f0.vx += d.vx;
                m->path_0c->push_f0.vy += d.vy;
                m->path_0c->push_f0.vz += d.vz;
                if (--sf_whplat_falls_801485FC <= 0) {
                    sf_whplat_falls_801485FC = 0;
                }
                sf_whplat_SysPlaySong(0, 1, m, 0);
            }
        } else if ((m->flags1_01 & 7) == 3) {
            p2 = m->path_0c;
            if (((p2->unk_108 && (p2->flags_194 & 0x100000)) || !p2->unk_101)
                && (uint32)(p2->vel_x_20 + 0x2000) <= 0x4000 && (uint32)(p2->vel_y_24 + 0x2000) <= 0x4000
                && (uint32)(p2->vel_z_28 + 0x2000) <= 0x4000) {
                stopped = 1;
            } else {
                stopped = 0;
            }
            if (stopped) {
                mat = m->anim_08->matrix_0c;
                done = 1;
                mat[1] = 0;
                mat[7] = 0;
                mat[3] = 0;
                mat[5] = 0;
                sf_whplat_MatrixNormal_0(mat, mat);
                m->flags1_01 = (m->flags1_01 & 0xF8) | 4;
                sf_whplat_MovementRemoveGobj(m);
            }
        }
        if (!done) {
            sf_whplat_SysPostMessage(10, 4, m->id_02, m->id_02, 0, 0, 0, 0);
        }
        break;
    case 26:
        if ((m->flags1_01 & 7) == 0) {
            m->timer_00 = 0;
            m->flags1_01 = (m->flags1_01 & 0xF8) | 1;
            sf_whplat_MovementAddGobj(m);
            sf_whplat_SysPostMessage(10, 4, m->id_02, m->id_02, 0, 0, 0, 0);
            sf_whplat_SysPlaySong(0, sf_whplat_song_80148600, m, 0);
            if (sf_whplat_song_80148600 < 37) {
                sf_whplat_song_80148600++;
            } else {
                sf_whplat_song_80148600 = 31;
            }
            sf_whplat_GameCameraShakeStart(sf_whplat_shake_801485B8, 20, 1, sf_whplat_shakeparm_80148568, m->anim_08->matrix_0c, 0);
            sf_whplat_falls_801485FC++;
        }
        break;
    case 6:
        if ((m->flags1_01 & 7) < 2) {
            m->timer_00 = 0;
            m->unk_04 = sf_whplat_tick_80116A88;
        }
        sf_whplat_CobjAddCollisionBoxGobj(m, 1, 0, 1, 1);
        break;
    case 5:
        sf_whplat_CobjRemoveCollisionBoxGobj(m);
        break;
    case 2:
        m->unk_22 = 0;
        LevelCreateGOBJ(m->id_02, 0);
        InitAttachObjectPath(m, 1);
        if (m->path_0c != 0) {
            m->flags1_01 |= 0x80;
        } else {
            m->flags1_01 &= 0x7F;
        }
        m->timer_00 = 0;
        m->flags1_01 &= 0xF8;
        m->anim_08->rate_09 = 0x40;
        sf_whplat_MovementGobjInit(m, 0, 0, 0, 0);
        sf_whplat_PhysicsGobjBasicInit(m, 0x2000, 1);
        sf_whplat_CollisionGobjBasicInit(m, m->path_0c->progress_04, 0x666, 0x800, 1, 0xC00);
        sf_whplat_falls_801485FC = 0;
        sf_whplat_song_80148600 = 31;
        break;
    }
}

#else
typedef int sf_overlay_whouse_counterparts_ps1_only;
#endif

