/* SF1 unit: overlay_subway2 */
/* Authored SUBWAY2 overlay grouping; original translation units/types unknown. */
#include "sf/overlay_subway2.h"

/* Authored name; no prototype MAP counterpart. */
sint32 Subway2GetWord(void)
{
    return sf_subway2_word_80147878;
}

/* Authored name; no prototype MAP counterpart. */
void Subway2CompleteObjective(void)
{
    sf_subway2_byte_801478C4 = 0;
    LevelObjectiveComplete(1);
}

/* Authored name; no prototype MAP counterpart. */
void Subway2StopChannels(void)
{
    sub_8006BE10(0, 7);
    sub_8006BE10(0, 0xD);
}

/* Authored name; no prototype MAP counterpart. */
void Subway2StartGenerators(void)
{
    sub_8006BC98(0, 7, 0, 0);
    sub_8006BC98(0, 0xD, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void Subway2BombDamaged(sint16 entity, sint16 id)
{
    if (id == sf_subway2_word_80116AB0) {
        sub_80066A74(entity, id);
        sf_subway2_ObjectBombDamagedCallback(entity, id);
    }
}

/* Authored name; no prototype MAP counterpart. */
sint32 Subway2SelectMessage(sint16 id, sint16 code)
{
    if (code == 3) {
        if (id != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(id)->definition_00)->class_00 == 0x57)
            return sf_subway2_word_8010DE88;
        return sf_subway2_word_8014787C;
    }
    if (code == 4)
        return sf_subway2_word_80147880;
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
sint32 Subway2BombDisarm(sint16 index)
{
    uint8 *object;
    sint32 link;
    sint32 found;
    uint16 handle;
    if (index != 0x29A) {
        if (SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x7B) {
            link = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
            if (link != -1) {
                found = ObjectInvisibleMatchToRefID(link, 0x5D);
                if (found != link) {
                    object = (uint8 *)SF_LEVEL_INVISIBLE_OBJECT((sint16)found);
                    if ((*(uint16 *)(object + 0x24) & 0x20) || !sf_subway2_byte_801478CC)
                        sub_8006C620(0x76, 0, 1);
                }
            }
            handle = (uint16)TextStatusMessage(sf_subway2_word_80147884, 0);
            if (handle != 0xFFFF)
                sub_800861AC(handle, 1);
            sf_subway2_byte_801478C8 = 1;
            return 1;
        }
    }
    return 3;
}

/* Authored name; no prototype MAP counterpart. */
void Subway2BombPickup(sint16 index)
{
    sint32 cls;
    uint8 *flags;
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls == 0x57) {
        flags = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_subway2_half_801478B8) + 0x34);
        *flags &= 0xEF;
        WeaponAdd(0x18, 1);
        TextStatusMessage(sf_subway2_word_80147874, 0);
        sub_8006C620(0x7B, 0, 1);
        LevelObjectiveComplete(0);
    } else if (cls == 0x58) {
        if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1)) {
            sub_800453A4(0x18);
            sf_subway2_byte_801478C0 = 1;
            InterfaceStartCountdown(5, 0, SF_SUBWAY2_FUNC_80146930);
        }
    }
}

/* Authored name; no prototype MAP counterpart. */
void Subway2ObjectHit(sint16 index, sint16 other)
{
    uint8 *flags;
    sint16 cls;
    flags = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34);
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls == 0x35) {
        if (!sf_subway2_byte_80116960)
            sub_80066B08(index, other, *(sint16 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30), 0, 1);
    } else if (cls == 0x2E) {
        if (!(flags[1] & 0x80))
            ObjectBombDeath(1, 0x6B, 0);
    } else if (cls == 0x58) {
        if ((flags[0] & 0x20) && sf_subway2_byte_801478C0)
            sf_subway2_func_80146930();
    }
}

/* SF1 unit: overlay_subway2_counterparts */
/* SUBWAY2.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_subway2.h"

#ifdef SF_PS1_MATCHING
/* SUBWAY2 0x80146930; health scopes adapted from MrSapps/UnfilteredSyphon 76bbd940, Subway2BlowPassage. */
void Subway2FinishBombCountdown(void)
{
    typedef struct {
        uint8_t prefix[6];
        int16_t armor, health;
    } Health;
    typedef struct {
        uint8_t prefix[2];
        int16_t id;
        uint8_t before_health[20];
        Health *healthInfo;
        uint8_t before_flags[7];
        uint8_t flags;
    } Object;
    typedef struct {
        uint8_t prefix[52];
        Object *object;
        uint8_t tail[20];
    } Record;
    extern Record *sf_subway2_countdown_objects_80115CCC;
    extern int16_t sf_subway2_rubble_801478BC;
    extern Object *sf_subway2_agent_801478B4;
    extern void ObjectBigExplosionFX(int16_t, int32_t *, int32_t, int32_t, int32_t);
    extern void DamageExplosion(int32_t, void *, uint8_t);
    extern void NPCActivateGobj(int32_t);
    extern void SysPlayXA(int32_t, void *, int32_t);
    extern void InterfaceCountdownAbort(void);
    int32_t position[4];
    int16_t id;
    Object *passage = sf_subway2_countdown_objects_80115CCC[sf_subway2_half_801478B8].object;
    Object *rubble = sf_subway2_countdown_objects_80115CCC[sf_subway2_rubble_801478BC].object;

    {
        Health *h = passage->healthInfo;
        h->armor = -1;
        h->health = -1;
    }
    passage->flags |= 2;
    {
        Health *h = rubble->healthInfo;
        h->armor = 1;
        h->health = 1;
    }
    id = sf_subway2_half_801478B8;
    ObjectBigExplosionFX(id, position, 6144, 5, 10);
    DamageExplosion(id, position, 0);
    NPCActivateGobj(sf_subway2_agent_801478B4->id);
    SysPlayXA(115, 0, 1);
    InterfaceCountdownAbort();
    sf_subway2_byte_801478C0 = 0;
    sf_subway2_byte_801478C4 = 1;
}

/* SUBWAY2 0x80146C68; authored name; no prototype counterpart paired (exit check: XA 0xE7 when objective 1 is done, else the failure path or the comm-array status message and bomb). */
sint32 Subway2ExitCheck(void)
{
    struct SfS2Objectives { uint8 opaque00[16]; sint32 completed_10; };
    extern uint8 sf_subway2_mission_failed_80116B24;
    extern struct SfS2Objectives *sf_subway2_gObjectives_8011699C;
    extern char *sf_subway2_msg_80147888;
    extern void sf_subway2_SysPlayXA(sint32 track, sint32 entity, sint32 force);
    extern void sf_subway2_sub_8008B974(void);
    extern uint32 sf_subway2_TextStatusMessage(char *text, sint32 mode);
    extern void sf_subway2_ObjectBombDeath3(sint32 a, sint32 b, sint32 c);
    sint32 ret;

    if (!sf_subway2_mission_failed_80116B24 && sf_subway2_gObjectives_8011699C != 0
        && (sf_subway2_gObjectives_8011699C->completed_10 & 2)) {
        ret = 1;
        sf_subway2_SysPlayXA(0xE7, 0, 1);
    } else {
        if (sf_subway2_mission_failed_80116B24) {
            sf_subway2_sub_8008B974();
        } else {
            sf_subway2_TextStatusMessage(sf_subway2_msg_80147888, 0);
            sf_subway2_ObjectBombDeath3(1, 0x7A, 1);
        }
        ret = 0;
    }
    return ret;
}

/* SUBWAY2 0x801471F8; authored name; prototype func_80141AC0 (objective target object: add objectives 0 and 1 and mark every objective active). */
void Subway2ObjectiveTarget(sint16 id)
{
    struct SfS2Objectives { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[24]; sint32 done_24; };
    struct SfS2Object { uint8 opaque00[48]; sint16 ref_30; uint8 opaque32[26]; };
    extern struct SfS2Objectives *sf_subway2_gObjectives_8011699C;
    extern void sf_subway2_LevelObjectiveAdd(sint32 objective, sint32 arg);
    int i;
    sint32 count;

    if (((struct SfS2Object *)gameObjectsInfo)[id].ref_30 != -1) {
        sf_subway2_LevelObjectiveAdd(0, id);
        sf_subway2_LevelObjectiveAdd(1, -1);
        if (sf_subway2_gObjectives_8011699C != 0) {
            count = sf_subway2_gObjectives_8011699C->count_08;
            for (i = 0; i < count; i++) {
                if (sf_subway2_gObjectives_8011699C != 0) {
                    sf_subway2_gObjectives_8011699C->done_24 |= 1 << i;
                }
            }
        }
    }
}

/* SUBWAY2 0x80146FD8; authored name; prototype func_801418BC (quip-object callback). */
sint32 Subway2QuipObject(sint16 id)
{
    struct SfS2Quip { uint8 opaque00[8]; sint16 quip_08; };
    struct SfS2Runtime { uint8 flags_00; uint8 flags_01; uint8 opaque02[22]; struct SfS2Quip *quip_18; };
    struct SfS2Object { sint32 model_00; uint8 opaque04[32]; uint16 flags_24; uint8 opaque26[10]; sint32 ref_30; struct SfS2Runtime *gobj_34; uint8 opaque38[20]; };
    struct SfS2Model { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfS2Object *sfS2Info __asm__("gameObjectsInfo");
    extern struct SfS2Model *sf_subway2_models_80116B98;
    extern sint32 sf_subway2_word_8012F9B8;
    extern uint8 sf_subway2_byte_801478C0;
    extern uint8 sf_subway2_byte_801478C4;
    extern uint8 sf_subway2_byte_801478C8;
    extern uint8 sf_subway2_byte_801478CC;
    extern sint32 sf_subway2_ObjectInvisibleMatchToRefID(sint16 id, sint32 type);
    sint32 ref;
    sint32 ret;
    sint32 type;
    sint32 other;
    struct SfS2Object *info;

    ref = sfS2Info[id].ref_30;
    ret = 1;
    if (ref != -1) {
        type = ref == 666 ? 666 : sf_subway2_models_80116B98[sfS2Info[ref].model_00].type_00;
        if (type == 0x5D) {
            if ((info = &sfS2Info[(sint16)ref], info->flags_24 & 0x20) || sf_subway2_byte_801478C8 || sf_subway2_word_8012F9B8 == 0) {
                ret = 0;
            } else {
                sf_subway2_byte_801478CC = 1;
            }
        } else if (type != 0x2E) {
            if (sf_subway2_byte_801478C0 || sf_subway2_byte_801478C4 || sfS2Info[ref].gobj_34->quip_18->quip_08 == -1) {
                ret = 0;
            } else {
                other = sf_subway2_ObjectInvisibleMatchToRefID((sint16)ref, 0x5D);
                if (other != ref && (info = &sfS2Info[(sint16)other], info->flags_24 & 0x20)) {
                    ret = 0;
                }
            }
        } else if (sfS2Info[ref].gobj_34->flags_01 & 0x80) {
            ret = 0;
        }
    }
    return ret;
}

/* SUBWAY2 0x8014736C; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); level init: objectives, callbacks and the bomb/device/cop/switch scan (retail adds the reload start, the cop-deactivate callback and the class-93 switch flag). */
void iSubway2Init(sint32 mode)
{
    struct SfS2Health { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfS2Rt { uint8 flags0_00; uint8 opaque01; sint16 id_02; uint8 opaque04[20]; struct SfS2Health *health_18; uint8 opaque1c[7]; uint8 flags23_23; };
    struct SfS2Obj { sint32 model_00; uint8 opaque04[32]; uint16 flags_24; uint8 opaque26[10]; sint32 ref_30; struct SfS2Rt *runtime_34; uint8 opaque38[20]; };
    struct SfS2Model { sint16 type_00; uint8 opaque02[18]; };
    struct SfS2Objectives { uint8 opaque00[16]; uint32 completed_10; uint8 opaque14[4]; sint32 count_18; };
    struct SfS2Texts { sint32 unk_00; void **texts_04; };
    extern struct SfS2Rt *sf_s2init_cop_801478B4;
    extern sint16 sf_s2init_bomb_801478B8;
    extern sint16 sf_s2init_device_801478BC;
    extern uint8 sf_s2init_b_801478C0;
    extern uint8 sf_s2init_b_801478C4;
    extern uint8 sf_s2init_b_801478C8;
    extern uint8 sf_s2init_b_801478CC;
    extern struct SfS2Texts sf_s2init_data_8014788C;
    extern struct SfS2Objectives *sf_s2init_objectives_8011699C;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *SfRescueMsg;
#else
    extern uint8 sf_s2init_msg_80127D70[];
#endif
    extern uint8 sf_s2init_reload_80116AF0;
    extern void (*sf_s2init_moviecb_80115C80)();
    extern uint8 sf_s2init_bigfire_8011692C;
    extern sint32 sf_s2init_count_80116A5C;
    extern struct SfS2Obj *sf_s2init_info;
    extern struct SfS2Model *sf_s2init_models;
    extern sint32 sf_s2init_innocents_8011698C;
    extern sint16 sf_s2init_dmgfx_80116A20;
    extern void sf_s2init_InterfaceViralRadarInit(void);
    extern void sf_s2init_SaveObjectivesNTimersReinit(struct SfS2Texts *texts, sint32 *timer);
    extern void sf_s2init_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_s2init_StartGenerators(void);
    extern void sf_s2init_DamageSetDamagedCallback(void (*cb)());
    extern void sf_s2init_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_s2init_SetCallback8001746C(void (*cb)());
    extern void sf_s2init_LevelSetEOLCallback(void (*cb)());
    extern void sf_s2init_NPCSetCopDeactivateCallback(void (*cb)());
    extern void sf_s2init_cop_80066848();
    extern void sf_s2init_UseSetSwitchCallback(void (*cb)());
    extern void sf_s2init_UseSetLevSpecObjCallback(void (*cb)());
    extern void sf_s2init_UseSetComputerCallback(void (*cb)());
    extern void sf_s2init_ObjectSetQuipObjectCallback(void (*cb)());
    extern void sf_s2init_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_s2init_SetLockedStringCallback(void (*cb)());
    extern void sf_s2init_SetUseStringCallback(void (*cb)());
    extern struct SfS2Rt *sf_s2init_ObjectMatchToRefID(sint16 id, sint32 kind);
    extern void sf_s2init_cb_80146A44();
    extern void sf_s2init_cb_80146AA0();
    extern void sf_s2init_cb_80146C38();
    extern void sf_s2init_cb_80146C68();
    extern void sf_s2init_cb_80146D20();
    extern void sf_s2init_cb_80146D48();
    extern void sf_s2init_cb_80146E9C();
    extern void sf_s2init_cb_80146FD8();
    extern void sf_s2init_cb_801471F8();
    extern void sf_s2init_cb_801472B0();
    extern void sf_s2init_cb_801472C0();
    int i;
    struct SfS2Rt *rt;
    sint32 type;
    sint32 linked_type;
    struct SfS2Health *health;
    sint32 ref;
    struct SfS2Obj *obj;
    sf_s2init_cop_801478B4 = 0;
    sf_s2init_bomb_801478B8 = -1;
    sf_s2init_device_801478BC = -1;
    sf_s2init_b_801478C0 = 0;
    sf_s2init_b_801478C4 = 0;
    sf_s2init_b_801478C8 = 0;
    sf_s2init_InterfaceViralRadarInit();
    sf_s2init_SaveObjectivesNTimersReinit(&sf_s2init_data_8014788C, 0);
    if (sf_s2init_objectives_8011699C->count_18 == 0) {
        sf_s2init_LevelObjectiveAdd(2, -1);
    }
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    sf_s2init_data_8014788C.texts_04[2] = SfRescueMsg;
#else
    sf_s2init_data_8014788C.texts_04[2] = sf_s2init_msg_80127D70;
#endif
    if (mode == 3 || sf_s2init_reload_80116AF0) {
        sf_s2init_StartGenerators();
    } else {
        sf_s2init_moviecb_80115C80 = sf_s2init_StartGenerators;
    }
    sf_s2init_bigfire_8011692C = 1;
    sf_s2init_DamageSetDamagedCallback(sf_s2init_cb_80146A44);
    sf_s2init_DamageSetDestroyedCallback(sf_s2init_cb_80146AA0);
    sf_s2init_SetCallback8001746C(sf_s2init_cb_80146C38);
    sf_s2init_LevelSetEOLCallback(sf_s2init_cb_80146C68);
    sf_s2init_NPCSetCopDeactivateCallback(sf_s2init_cop_80066848);
    sf_s2init_UseSetSwitchCallback(sf_s2init_cb_80146D20);
    sf_s2init_UseSetLevSpecObjCallback(sf_s2init_cb_80146D48);
    sf_s2init_UseSetComputerCallback(sf_s2init_cb_80146E9C);
    sf_s2init_ObjectSetQuipObjectCallback(sf_s2init_cb_80146FD8);
    sf_s2init_ObjectSetSpecialObjectCallback(sf_s2init_cb_801471F8);
    sf_s2init_SetLockedStringCallback(sf_s2init_cb_801472B0);
    sf_s2init_SetUseStringCallback(sf_s2init_cb_801472C0);
    for (i = 0; i < sf_s2init_count_80116A5C; i++) {
        rt = sf_s2init_info[i].runtime_34;
        type = i == 666 ? 666 : sf_s2init_models[sf_s2init_info[i].model_00].type_00;
        if (type == 88) {
            sf_s2init_bomb_801478B8 = i;
            if (sf_s2init_objectives_8011699C == 0 || !(sf_s2init_objectives_8011699C->completed_10 & 1)) {
                rt->flags0_00 |= 0x10;
            }
        } else if (type == 118) {
            sf_s2init_device_801478BC = i;
            if (sf_s2init_objectives_8011699C == 0 || !(sf_s2init_objectives_8011699C->completed_10 & 2)) {
                health = rt->health_18;
                health->armor_06 = 0x7FFF;
                health->health_08 = 0x7FFF;
            }
        } else if (type == 46) {
            sf_s2init_cop_801478B4 = sf_s2init_ObjectMatchToRefID(i, 53);
            linked_type = sf_s2init_cop_801478B4->id_02 == 666 ? 666
                : sf_s2init_models[sf_s2init_info[sf_s2init_cop_801478B4->id_02].model_00].type_00;
            rt->flags0_00 |= 0x20;
            if (sf_s2init_cop_801478B4->id_02 == i || linked_type != 53) {
                sf_s2init_cop_801478B4 = 0;
            } else {
                sf_s2init_cop_801478B4->flags23_23 |= 2;
            }
            if (sf_s2init_cop_801478B4->health_18->health_08 <= 0) {
                sf_s2init_innocents_8011698C++;
            }
        } else if (type == 123) {
            sf_s2init_b_801478C8 = rt->flags0_00 & 0x20;
        } else if (type == 93) {
            ref = sf_s2init_info[i].ref_30;
            if (ref != -1) {
                linked_type = ref == 666 ? 666 : sf_s2init_models[sf_s2init_info[ref].model_00].type_00;
                if (linked_type == 93) {
                    obj = &sf_s2init_info[(sint16)ref];
                    if (obj->flags_24 & 0x20) {
                        sf_s2init_b_801478CC = 1;
                    }
                }
            }
        }
    }
    sf_s2init_dmgfx_80116A20 = 11;
}

#else
typedef int sf_overlay_subway2_counterparts_ps1_only;
#endif

