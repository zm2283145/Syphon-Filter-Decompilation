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
    extern void sub_80066934(int32_t);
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
    sub_80066934(sf_subway2_agent_801478B4->id);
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

#else
typedef int sf_overlay_subway2_counterparts_ps1_only;
#endif
