/* Authored LEVSPEC overlay grouping; original translation units/types unknown. */
#include "sf/overlay_levspec.h"

/* Authored name; prototype static helper has no MAP symbol. */
sint32 sf_LevspecLockedMessage(sint32 object, sint16 code)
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
sint32 sf_LevspecSelectWord(sint32 object, sint16 code)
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
sint32 sf_LevspecStatusMessage(sint16 id)
{
    TextStatusMessage(sf_levspec_word_80147604, 0);
    ObjectRefMultiSYSPOSTMSG0(id, 0x1B, 3);
    return 0;
}

/* Authored name; prototype static helper has no MAP symbol. */
void sf_LevspecObjectiveCount1(void)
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
void sf_LevspecObjectiveCount2(void)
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
sint32 sf_LevspecObjectivesDone(void)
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
void sf_LevspecObjectMovie(sint16 index)
{
    if (index != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x22)
        ObjectDoMovieEx(sf_levspec_movie_80146B58, 0x2D, index, index);
}

/* Authored name; prototype static helper has no MAP symbol. */
void sf_LevspecUpdateObjective(void)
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
void sf_LevspecCameraCut(sint16 index)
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
void sf_LevspecObjectHit(sint16 index)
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
void sf_LevspecObjectKilled(sint16 index, sint16 killer)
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
