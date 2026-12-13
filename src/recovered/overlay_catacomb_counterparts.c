/* CATACOMB.OVL routines reconstructed from the US retail overlay (load 0x80146630) by matching the retail
 * disassembly; MrSapps/UnfilteredSyphon (upstream 8950f27; used with the author's permission via Discord,
 * per the user; see docs/UPSTREAM.md) prototype counterparts were used as orientation where they exist.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_catacomb.h"

#ifdef SF_PS1_MATCHING
/* CATACOMB 0x80146978; authored name; posts the door/guard messages for mode 0 or completes objective 0 and posts the second door messages. */
void CatacombPostDoorMessages(sint32 mode)
{
    struct SfCcObjectives { uint8 pad[16]; sint32 completed_10, unk_14, flags_18, flags_1C; };
    extern struct SfCcObjectives *sf_catacomb_objectives_8011699C;
    extern void sf_catacomb_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);

    if (mode == 0) {
        if (sf_catacomb_ids_80147CB8 && sf_catacomb_ids_80147CBC) {
            sf_catacomb_SysPostMessage(20, 4, sf_catacomb_ids_80147CB8[1], sf_catacomb_ids_80147CBC[1], 0, 0, 0, 0);
            sf_catacomb_SysPostMessage(18, 3, sf_catacomb_word_80116AB0, sf_catacomb_word_80147CC4, 0, 0, 0, 0);
        }
    } else {
        if (sf_catacomb_objectives_8011699C) {
            if (!(sf_catacomb_objectives_8011699C->flags_18 & 1))
                sub_80017ED8(0, -1);
            sf_catacomb_objectives_8011699C->completed_10 |= 1;
            if (sf_catacomb_objectives_8011699C) {
                sf_catacomb_objectives_8011699C->flags_18 |= 2;
                sf_catacomb_objectives_8011699C->flags_1C |= 2;
            }
        }
        if (sf_catacomb_half_80116AAE != -1 && sf_catacomb_ids_80147CC0) {
            sf_catacomb_SysPostMessage(20, 4, sf_catacomb_half_80116AAE, sf_catacomb_ids_80147CC0[1], 0, 0, 0, 0);
            sf_catacomb_SysPostMessage(18, 3, sf_catacomb_word_80116AB0, sf_catacomb_word_80147CC8, 0, 0, 0, 0);
        }
    }
}

/* CATACOMB 0x801475C4; prototype SIPHON.MAP name iCatacombInit (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Level init: generator/object slots reset, objective timers, first objective, level callbacks (generator start on mode 3, guard hit/object events, EOL, channel stop, movies, doors, guard release), alert state from the objective flags, the object scan (type 34 trigger ids, type 101 linked objects) and the two NPC setups (names, flags, linked object). FORCED (offset_arithmetic, block_barrier, shaping_local): see the comments in the body. */
void iCatacombInit(sint32 mode)
{
    struct SfCcNpc { uint8 opaque00[32]; uint32 flags_20; uint8 opaque24[35]; uint8 name_47; uint8 mode_48; };
    struct SfCcRuntime { uint8 opaque00[28]; struct SfCcNpc *npc_1c; uint8 opaque20[3]; uint8 flags_23; };
    struct SfCcObject { sint32 model_00; uint8 opaque04[36]; sint32 kind_28; uint8 opaque2c[4]; sint32 ref_30; struct SfCcRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfCcModel { sint16 type_00; uint8 opaque02[18]; };
    struct SfCcObjective { uint8 opaque00[16]; uint32 done_10; uint8 opaque14[4]; sint32 count_18; uint8 opaque1c[8]; uint32 flags_24; };
    extern struct SfCcRuntime *sf_ccinit_obj_80147CB8, *sf_ccinit_obj_80147CBC, *sf_ccinit_obj_80147CC0;
    extern sint32 sf_ccinit_id_80147CC4, sf_ccinit_id_80147CC8;
    extern uint8 sf_ccinit_seen_80147CCC, sf_ccinit_seen_80147CD0;
    extern uint8 sf_ccinit_data_80147B14[];
    extern struct SfCcObjective *sf_ccinit_objective_8011699C;
    extern void (*sf_ccinit_cb_80115C80)();
    extern uint8 sf_ccinit_alerted_80116A95;
    extern sint32 sf_ccinit_count_80116A5C;
    extern struct SfCcObject *sfCciInfo __asm__("gameObjectsInfo");
    extern struct SfCcModel *sfCciModels __asm__("gameObjectsModelInfo");
    extern sint16 sf_ccinit_npc_id_80116AAE, sf_ccinit_npc2_id_80116B00;
    extern sint32 sf_ccinit_npc_text_80116330, sf_ccinit_npc2_text_80116324;
    extern sint32 sf_ccinit_npc_name_80116934[], sf_ccinit_npc2_name_80116970[];
    extern sint16 sf_ccinit_dmgfx_80116A20;
    extern void sf_ccinit_SaveObjectivesNTimersReinit(void *timers, sint32 *timer);
    extern void sf_ccinit_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_ccinit_DamageSetDamagedCallback(void (*cb)());
    extern void sf_ccinit_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_ccinit_LevelSetEOLCallback(void (*cb)());
    extern void sf_ccinit_SetCallback8001746C(void (*cb)());
    extern void sf_ccinit_UseSetComputerCallback(void (*cb)());
    extern void sf_ccinit_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_ccinit_ObjectSetMovieDoneCallback(void (*cb)());
    extern void sf_ccinit_NPCCombatModeCallback(void (*cb)());
    extern void sf_ccinit_WeaponSetWeaponFiredCallback(void (*cb)());
    extern void sf_ccinit_npcSetLevelAlert(void);
    extern void sf_ccinit_NPCSetCopDeactivateCallback(void (*cb)());
    struct SfCcRuntime *rt;
    struct SfCcObject *o; /* FORCED: shaping_local */
    sint32 t; /* FORCED: shaping_local */
    int i;
    sint32 type;
    sint32 ref;
#define SF_CC_DONE(n) (sf_ccinit_objective_8011699C != 0 ? (sf_ccinit_objective_8011699C->done_10 & (1 << (n))) : 0)

    sf_ccinit_obj_80147CB8 = 0;
    sf_ccinit_obj_80147CBC = 0;
    sf_ccinit_obj_80147CC0 = 0;
    sf_ccinit_id_80147CC4 = -1;
    sf_ccinit_id_80147CC8 = -1;
    sf_ccinit_SaveObjectivesNTimersReinit(sf_ccinit_data_80147B14, 0);
    if (sf_ccinit_objective_8011699C->count_18 == 0) {
        sf_ccinit_LevelObjectiveAdd(0, -1);
        if (sf_ccinit_objective_8011699C != 0) {
            sf_ccinit_objective_8011699C->flags_24 |= 3;
        }
    }
    if (mode == 3) {
        CatacombStartGenerator();
    } else {
        sf_ccinit_cb_80115C80 = (void (*)())CatacombStartGenerator;
    }
    sf_ccinit_DamageSetDamagedCallback((void (*)())CatacombGuardHit);
    sf_ccinit_DamageSetDestroyedCallback((void (*)())CatacombObjectEvent);
    sf_ccinit_LevelSetEOLCallback((void (*)())CatacombObjectivesDone);
    sf_ccinit_SetCallback8001746C((void (*)())CatacombStopChannel);
    sf_ccinit_UseSetComputerCallback((void (*)())CatacombTriggerMovies);
    sf_ccinit_ObjectSetSpecialObjectCallback((void (*)())CatacombDoorEvent);
    sf_ccinit_ObjectSetMovieDoneCallback((void (*)())CatacombGuardReleased);
    sf_ccinit_seen_80147CCC = sf_ccinit_objective_8011699C != 0 ? sf_ccinit_objective_8011699C->done_10 & 1 : 0;
    sf_ccinit_seen_80147CD0 = sf_ccinit_objective_8011699C != 0 ? sf_ccinit_objective_8011699C->done_10 & 2 : 0;
    if (sf_ccinit_objective_8011699C == 0 || !(sf_ccinit_objective_8011699C->done_10 & 1)) {
        sf_ccinit_NPCCombatModeCallback((void (*)())CatacombTriggerOnId);
        sf_ccinit_WeaponSetWeaponFiredCallback((void (*)())CatacombCheckFlag);
    } else {
        sf_ccinit_alerted_80116A95 = 1;
        sf_ccinit_npcSetLevelAlert();
        sub_8003B020((sint32)CatacombGuardActivate);
        sf_ccinit_NPCSetCopDeactivateCallback(sf_ccinit_objective_8011699C == 0 || !(sf_ccinit_objective_8011699C->done_10 & 2)
            ? (void (*)())CatacombDestroyOnId : (void (*)())CatacombDestroyOnId2);
    }
    for (i = 0; i < sf_ccinit_count_80116A5C; i++) {
        type = i == 666 ? 666 : sfCciModels[sfCciInfo[i].model_00].type_00;
        if (type == 34) {
            if (sfCciInfo[i].ref_30 == -1) {
                if (sfCciInfo[i].kind_28 == 1) {
                    sf_ccinit_id_80147CC4 = i;
                } else if (sfCciInfo[i].kind_28 == 2) {
                    sf_ccinit_id_80147CC8 = i;
                }
            }
        } else if (type == 101) {
            sf_ccinit_obj_80147CB8 = sfCciInfo[i].gobj_34;
            ref = sfCciInfo[i].ref_30;
            if (ref != -1) {
                sf_ccinit_obj_80147CBC = sfCciInfo[ref].gobj_34;
            }
        }
    }
    if (sf_ccinit_npc_id_80116AAE != -1) {
        /* FORCED: offset_arithmetic + shaping_local o - the NPC object address computed as integer arithmetic into a pointer local
         * (index first, like retail's addu); block_barrier - the empty do-while after it keeps the address addu ahead of the text load;
         * shaping_local t - single-use text temporary so the text load lands in v1 between the addu and the object load, like retail.
         * Natural form (rt = gameObjectsInfo[id].gobj_34; name = text;): 319/327 words. */
        o = (struct SfCcObject *)(sf_ccinit_npc_id_80116AAE * sizeof(struct SfCcObject) + (uint32)sfCciInfo);
        do {} while (0);
        t = sf_ccinit_npc_text_80116330;
        rt = o->gobj_34;
        sf_ccinit_npc_name_80116934[0] = t;
        rt->npc_1c->name_47 = 85;
        if (!SF_CC_DONE(0) || SF_CC_DONE(1)) {
            rt->flags_23 |= 2;
        }
        rt->npc_1c->flags_20 |= 1;
        rt->npc_1c->mode_48 = 2;
        ref = sfCciInfo[sf_ccinit_npc_id_80116AAE].ref_30;
        if (ref != -1) {
            sf_ccinit_obj_80147CC0 = sfCciInfo[ref].gobj_34;
        }
    }
    if (sf_ccinit_npc2_id_80116B00 != -1) {
        /* FORCED: same constructs as the first NPC block (offset_arithmetic, block_barrier, shaping_local o/t). */
        o = (struct SfCcObject *)(sf_ccinit_npc2_id_80116B00 * sizeof(struct SfCcObject) + (uint32)sfCciInfo);
        do {} while (0);
        t = sf_ccinit_npc2_text_80116324;
        rt = o->gobj_34;
        sf_ccinit_npc2_name_80116970[0] = t;
        rt->npc_1c->name_47 = 84;
        if (sf_ccinit_objective_8011699C == 0 || !(sf_ccinit_objective_8011699C->done_10 & 2)) {
            rt->flags_23 |= 2;
        }
        rt->npc_1c->flags_20 |= 1;
        rt->npc_1c->mode_48 = 2;
    }
    sf_ccinit_dmgfx_80116A20 = 11;
#undef SF_CC_DONE
}

#else
typedef int sf_overlay_catacomb_counterparts_ps1_only;
#endif
