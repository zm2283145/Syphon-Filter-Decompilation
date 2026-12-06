/* LEVSPEC.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_levspec.h"

#ifdef SF_PS1_MATCHING
/* LEVSPEC 0x80147234; prototype MAP name iChurchInit (prototype 0x80142674); retail adds level 12 movie callbacks and a third objective text. */
void iChurchInit(void)
{
    struct SfLsObjectiveTexts { uint32 opaque00; char **texts_04; };
    struct SfLsObjectiveState { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[12]; sint32 loaded_18; uint8 opaque1c[8]; uint32 bits_24; };
    struct SfLsHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfLsRuntime { uint8 flags_00; uint8 opaque01[23]; struct SfLsHealth *health_18; };
    struct SfLsObject { sint32 definition_00; uint8 opaque04[48]; struct SfLsRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfLsModel { sint16 class_00; uint8 opaque02[18]; };
    extern struct SfLsObjectiveTexts sf_levspec_objectives_80147608;
    extern sint32 sf_levspec_word_801476B0;
    extern sint32 sf_levspec_word_801476B4;
    extern sint32 sf_levspec_word_801476B8;
    extern sint32 sf_levspec_word_801476BC;
    extern char sf_levspec_text_80130130[];
#define SF_LS_OBJ ((struct SfLsObjectiveState *)gObjectives)
    extern sint16 sf_levspec_level_80130C88;
    extern sint32 gLevelGameObjCount;
    extern uint8 gWeaponsAvailable[];
    extern sint16 gDefaultLevelDmgFX;
    extern void SaveObjectivesNTimersReinit(struct SfLsObjectiveTexts *objectives, sint32 mode);
    extern void sub_80017ED8(sint32 objective, sint32 value);
    extern void DamageSetDestroyedCallback(void *callback);
    extern void LevelSetEOLCallback(void *callback);
    extern void ObjectSetSpecialObjectCallback(void *callback);
    extern void ObjectSetMovieDoneCallback(void *callback);
    extern void sf_levspec_CASRequestAction(sint32 id, sint32 action);
    extern void WeaponAdd(sint32 weapon, sint32 count);
    sint32 i;
    sint32 bit;
    sint32 count;
    uint32 *words;
    uint32 misalign;
    sint32 word;
    uint32 mask;
    struct SfLsRuntime *rt;
    sint32 type;

    sf_levspec_word_801476B0 = 0;
    sf_levspec_word_801476B4 = 0;
    sf_levspec_word_801476B8 = 0;
    sf_levspec_word_801476BC = 0;
    sf_levspec_objectives_80147608.texts_04[0] = (char *)sf_levspec_text_80147630;
    sf_levspec_objectives_80147608.texts_04[1] = (char *)sf_levspec_text_80147670;
    sf_levspec_objectives_80147608.texts_04[2] = sf_levspec_text_80130130;
    SaveObjectivesNTimersReinit(&sf_levspec_objectives_80147608, 0);
    if (SF_LS_OBJ->loaded_18 == 0) {
        sub_80017ED8(0, -1);
        sub_80017ED8(1, -1);
        sub_80017ED8(2, -1);
        sub_80017ED8(3, -1);
        if (gObjectives != 0) {
            count = SF_LS_OBJ->count_08;
            for (bit = 0; bit < count; bit++) {
                if (gObjectives != 0) {
                    SF_LS_OBJ->bits_24 |= 1 << bit;
                }
            }
        }
    }
    DamageSetDestroyedCallback((void *)LevspecObjectKilled);
    LevelSetEOLCallback((void *)LevspecObjectivesDone);
    UseSetLevSpecObjCallback((SfMainBCallback)LevspecObjectHit);
    UseSetComputerCallback((SfMainBCallback)LevspecStatusMessage);
    SetLockedStringCallback((SfMainBCallback)LevspecLockedMessage);
    SetUseStringCallback((SfMainBCallback)LevspecSelectWord);
    PickupSetKeyCallback((SfMainBCallback)LevspecUpdateObjective);
    if (sf_levspec_level_80130C88 == 12) {
        ObjectSetSpecialObjectCallback((void *)LevspecObjectMovie);
        ObjectSetMovieDoneCallback((void *)LevspecCameraCut);
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        rt = ((struct SfLsObject *)gameObjectsInfo)[i].gobj_34;
        type = i != 666 ? ((struct SfLsModel *)gameObjectsModelInfo)[((struct SfLsObject *)gameObjectsInfo)[i].definition_00].class_00 : 666;
        if (type == 101) {
            sf_levspec_word_801476B0++;
            if (rt->health_18->health_08 <= 0) {
                sf_levspec_word_801476B4++;
            }
        } else if (type == 92) {
            sf_levspec_word_801476B8++;
            sf_levspec_CASRequestAction(i, 0x58);
            if (rt->flags_00 & 0x20) {
                sf_levspec_word_801476BC++;
            }
        }
    }
    words = (uint32 *)gWeaponsAvailable;
    bit = 0x19;
    misalign = (uint32)words & 3;
    if (misalign) {
        bit = misalign * 8 + 0x19;
        words = (uint32 *)((uint32)words & ~3);
    }
    word = bit >> 5;
    mask = 1 << (bit & 0x1F);
    if (!(words[word] & mask)) {
        WeaponAdd(0x19, 1);
    }
    LevspecObjectiveCount1();
    LevspecObjectiveCount2();
    gDefaultLevelDmgFX = 11;
#undef SF_LS_OBJ
}

#else
typedef int sf_overlay_levspec_counterparts_ps1_only;
#endif
