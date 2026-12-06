/* SUBWAY2.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_subway2.h"

#ifdef SF_PS1_MATCHING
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

#else
typedef int sf_overlay_subway2_counterparts_ps1_only;
#endif
