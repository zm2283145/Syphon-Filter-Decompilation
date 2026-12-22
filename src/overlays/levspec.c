/* SF1 unit: overlay_levspec */
/* Authored LEVSPEC overlay grouping; original translation units/types unknown. */
#include "sf/overlay_levspec.h"

/* Authored name; prototype static helper has no MAP symbol. */
sint32 LevspecLockedMessage(sint32 object, sint16 code)
{
    sint32 msg;
    (void)object;
    if (code == 10)
        msg = gElectronicallyLockedMsg;
    else
        msg = gLockCodeRequiredMsg;
    return msg;
}

/* Authored name; prototype static helper has no MAP symbol. */
sint32 LevspecSelectWord(sint32 object, sint16 code)
{
    sint32 word;
    (void)object;
    if (code == 3)
        word = sf_levspec_selected_word;
    else
        word = sf_levspec_default_word;
    return word;
}

/* Authored name; prototype static helper has no MAP symbol. */
sint32 LevspecStatusMessage(sint16 id)
{
    TextStatusMessage(sf_levspec_word_80147604, 0);
    ObjectRefMultiSYSPOSTMSG0(id, 0x1B, 3);
    return 0;
}

/* Authored name; prototype static helper has no MAP symbol. */
void LevspecObjectiveCount1(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *LevspecCountTexts1[3]; /* title, plural and singular formats */

    StringObjectiveObjectsRemaining2(sf_levspec_text_80147630, (sint32)LevspecCountTexts1[0], (sint32)LevspecCountTexts1[1], (void *)LevspecCountTexts1[2], sf_levspec_word_801476B4, sf_levspec_word_801476B0);
#else
    StringObjectiveObjectsRemaining2(sf_levspec_text_80147630, sf_levspec_word_801475EC, sf_levspec_word_80116318,
                                     sf_levspec_format_80146634, sf_levspec_word_801476B4, sf_levspec_word_801476B0);
#endif
}

/* Authored name; prototype static helper has no MAP symbol. */
void LevspecObjectiveCount2(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *LevspecCountTexts2[3]; /* title, plural and singular formats */

    StringObjectiveObjectsRemaining2(sf_levspec_text_80147670, (sint32)LevspecCountTexts2[0], (sint32)LevspecCountTexts2[1], (void *)LevspecCountTexts2[2], sf_levspec_word_801476BC, sf_levspec_word_801476B8);
#else
    StringObjectiveObjectsRemaining2(sf_levspec_text_80147670, sf_levspec_word_801475F0, sf_levspec_word_80116318,
                                     sf_levspec_format_80146634, sf_levspec_word_801476BC, sf_levspec_word_801476B8);
#endif
}

/* Authored name; prototype static helper has no MAP symbol. */
sint32 LevspecObjectivesDone(void)
{
    if (!sf_levspec_byte_80116B24) {
        if (gObjectives) {
            sint32 flags = *(sint32 *)(gObjectives + 0x10);
            if (flags & 1) {
                if (flags & 2)
                    return 1;
            }
        }
    }
    LevelReportMissionFailed();
    return 0;
}

/* Authored name; prototype static helper has no MAP symbol. */
void LevspecObjectMovie(sint16 index)
{
    if (index != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x22)
        ObjectDoMovieEx(sf_levspec_movie_80146B58, 0x2D, index, index);
}

/* Authored name; prototype static helper has no MAP symbol. */
void LevspecUpdateObjective(void)
{
    if (sf_levspec_word_80116B2C != sf_levspec_word_80116B20) {
        if (!sf_levspec_byte_80116B24 && *(sint16 *)(*(uint8 **)(gObjPlayer + 0x18) + 8) > 0
            && (*(uint8 **)(gObjPlayer + 0x10))[8] != 6) {
            sub_80017530(sf_levspec_word_801162E0, sf_levspec_strlen(sf_levspec_word_801162E0) * 2 + 0x18);
            sub_80092808();
        }
    } else {
        LevelObjectiveComplete(2);
    }
}

/* Authored name; prototype static helper has no MAP symbol. */
void LevspecCameraCut(sint16 index)
{
    sint32 target;
    sub_8002CFAC(index, sub_80082044(sf_levspec_name_80146B60));
    target = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    if (target != -1) {
        uint8 *o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(target) + 0x34);
        *(sint16 *)(*(uint8 **)(o + 0x18) + 8) = -1;
        ObjectRemoveAndIgnoreBulletHoles(o);
        o[0x23] |= 2;
    }
    GameCameraRequestCutToBehind();
}

/* Authored name; prototype static helper has no MAP symbol. */
void LevspecObjectHit(sint16 index)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void StringInteractObjectsRemaining(char *out, char *many, char *one, sint32 left);
    extern char LevspecHitText[];
    extern char *LevspecHitFormats[2]; /* plural and singular */
#endif
    uint8 *o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34);
    if (*(sint16 *)(*(uint8 **)(o + 0x18) + 8) <= 0)
        return;
    sf_levspec_word_801476BC++;
    sub_8006BC98(0, 0x17, (sint32)(uintptr_t)o, 0);
    if (sf_levspec_word_801476BC < sf_levspec_word_801476B8) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        StringInteractObjectsRemaining(LevspecHitText, LevspecHitFormats[0], LevspecHitFormats[1], sf_levspec_word_801476B8 - sf_levspec_word_801476BC);
#else
        sub_8008B9B4(sf_levspec_word_801475F8, sf_levspec_word_801476B8 - sf_levspec_word_801476BC);
#endif
        LevspecObjectiveCount2();
    } else {
        LevspecObjectiveCount2();
        LevelObjectiveComplete(1);
    }
    CASRequestAction(index, 10);
    (*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34))[0x23] |= 8;
}

/* Authored name; no prototype MAP counterpart. */
void LevspecObjectKilled(sint16 index, sint16 killer)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void StringInteractObjectsRemaining(char *out, char *many, char *one, sint32 left);
    extern char LevspecKilledText[];
    extern char *LevspecKilledFormats[2]; /* plural and singular */
#endif
    sint32 cls;
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls == 0x65) {
        sf_levspec_word_801476B4++;
        if (sf_levspec_word_801476B4 < sf_levspec_word_801476B0) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
            StringInteractObjectsRemaining(LevspecKilledText, LevspecKilledFormats[0], LevspecKilledFormats[1], sf_levspec_word_801476B0 - sf_levspec_word_801476B4);
#else
            sub_8008B9B4(sf_levspec_word_801475F4, sf_levspec_word_801476B0 - sf_levspec_word_801476B4);
#endif
            LevspecObjectiveCount1();
        } else {
            LevspecObjectiveCount1();
            LevelObjectiveComplete(0);
        }
    } else if (cls == 0x5C) {
        sub_8008C464(index);
        SysPostMessage(0x19, 3, index, sf_levspec_word_80116AB0, 0, 0, 0, 0);
        if (!sf_levspec_byte_80116B24) {
            if (killer == sf_levspec_word_80116AB0) {
                if (!gObjectives || !(*(sint32 *)(gObjectives + 0x20) & 1))
                    sub_80017970(0, -2, 0);
                if (gObjectives)
                    *(sint32 *)(gObjectives + 0x14) |= 2;
            } else {
                if (!gObjectives || !(*(sint32 *)(gObjectives + 0x14) & 2))
                    sub_80017970(1, -2, 1);
            }
        }
    }
}

/* SF1 unit: overlay_levspec_counterparts */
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
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *SfJpObjectiveCountMsg;
#else
    extern char sf_levspec_text_80130130[];
#endif
#define SF_LS_OBJ ((struct SfLsObjectiveState *)gObjectives)
    extern sint16 sf_levspec_level_80130C88;
    extern sint32 gLevelGameObjCount;
    extern uint8 gWeaponsAvailable[];
    extern sint16 gDefaultLevelDmgFX;
    extern void SaveObjectivesNTimersReinit(struct SfLsObjectiveTexts *objectives, sint32 mode);
    extern void LevelObjectiveAdd(sint32 objective, sint32 value);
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
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    sf_levspec_objectives_80147608.texts_04[2] = SfJpObjectiveCountMsg;
#else
    sf_levspec_objectives_80147608.texts_04[2] = sf_levspec_text_80130130;
#endif
    SaveObjectivesNTimersReinit(&sf_levspec_objectives_80147608, 0);
    if (SF_LS_OBJ->loaded_18 == 0) {
        LevelObjectiveAdd(0, -1);
        LevelObjectiveAdd(1, -1);
        LevelObjectiveAdd(2, -1);
        LevelObjectiveAdd(3, -1);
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

