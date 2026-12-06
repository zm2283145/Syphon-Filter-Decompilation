/* PARK.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_park.h"

#ifdef SF_PS1_MATCHING
/* PARK 0x801469E8; authored name; prototype func_801413B8 (objectives-remaining message). */
void ParkObjectivesRemaining(void)
{
    extern uint8 ParkRemainingText[];
    extern uint32 ParkRemainingWord;
    extern uint32 gRemainingMsg;
    extern uint32 ParkRemainingFormatMany;
    extern uint32 ParkRemainingFormatLast;
    extern uint8 ParkRemainingTotal;
    extern uint8 ParkRemainingDone;
    extern void StringObjectiveObjectsRemaining2(void *text, uint32 first, uint32 second, uint32 format, uint32 third, uint32 fourth);

    StringObjectiveObjectsRemaining2(ParkRemainingText, ParkRemainingWord, gRemainingMsg,
                                     ParkRemainingDone != ParkRemainingTotal - 1 ? ParkRemainingFormatMany : ParkRemainingFormatLast,
                                     ParkRemainingDone, ParkRemainingTotal);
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

#else
typedef int sf_overlay_park_counterparts_ps1_only;
#endif
