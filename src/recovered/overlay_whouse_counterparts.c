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
    extern void sf_whouse_sub_80050AB0(void);
    extern void DamageKillAllPeople(sint32 by, sint16 kind);

    if (sf_whouse_countdown_player->health_18->health_08 > 0)
        sf_whouse_countdown_death_line = 273;
    if (!sf_whouse_countdown_failed)
        LevelMissionFailed(0, -1, 0);
    GameCameraShakeStart(0, 5, 1, gExploShakeVector, 0, 0);
    EGSDisplaySetFlashTime(10);
    sf_whouse_sub_80050AB0();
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
    extern void sf_whouse_sub_80017ED8(sint32 a, sint32 b);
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
        sf_whouse_sub_80017ED8(0, -1);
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

#else
typedef int sf_overlay_whouse_counterparts_ps1_only;
#endif
