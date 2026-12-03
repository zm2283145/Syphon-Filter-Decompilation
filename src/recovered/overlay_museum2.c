/* Authored MUSEUM2 overlay grouping; original translation units/types unknown. */
#include "sf/overlay_museum2.h"

/* Called before their definitions (the header declares them only outside prototype builds). */
void Museum2DisarmGuard(void);
void Museum2GuardDefeated(void);

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2LockedMessage(void)
{
    return gLockCodeRequiredMsg;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2StopChannel(void)
{
    sub_8006BE10(0, 0xC);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2StartGenerator(void)
{
    sub_8006BC98(0, 0xC, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2ClearObjectiveFlag(sint16 id)
{
    if (id == sf_museum2_half_80116AAE) {
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x24) &= ~1;
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation5(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B38, sf_museum2_anim_info_80147BF0, 9, 0x3C, 5);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation1(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B28, sf_museum2_anim_info_80147B60, 9, 0x3C, 1);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation3(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B30, sf_museum2_anim_info_80147BA8, 9, 0x3C, 3);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation2(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B2C, sf_museum2_anim_info_80147B84, 9, 0x3C, 2);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2StartAlarm(sint32 mode)
{
    uint8 *npc;
    (void)mode;
    if (sf_museum2_alarm_started)
        return;
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 2))
        return;
    npc = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116B00) + 0x34);
    sf_museum2_alarm_started = 1;
    sub_80059FCC(npc, 2, 1, 0);
    sub_80056F0C(*(sint16 *)(npc + 2));
    sf_museum2_word_80116B0C = 0;
    if ((uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    SysExeTickQueueTimer((void *)Museum2StartAlarm, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2ObjectiveCheck(void)
{
    if (!sf_museum2_byte_80116B24 && gObjectives && (*(sint32 *)(gObjectives + 0x10) & 2)) {
        sub_8006C620(0x34, 0, 1);
        return 1;
    }
    sub_80017BB0();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardHit(sint16 id)
{
    if (id == sf_museum2_half_80116B00 && *(sint16 *)(*(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116AAE) + 0x34) + 0x18) + 8) > 0) {
        if (!gObjectives || !(*(sint32 *)(gObjectives + 0x10) & 2)) {
            Museum2GuardDefeated();
            Museum2DisarmGuard();
        }
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2DisarmGuard(void)
{
    uint8 *o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116AAE) + 0x34);
    sub_80056994(sf_museum2_half_80116B00);
    (*(uint8 **)(o + 0x1C))[0x47] = 9;
    o[0x23] &= ~1;
    NPCSetCopDeactivateCallback((uint32)(uintptr_t)Museum2ClearObjectiveFlag);
    SysExeTickQueueTimer((void *)Museum2StartAlarm, 0, 0);
    sf_museum2_word_80116B0C = 0;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardDefeated(void)
{
    uint8 *n;
    sub_80061328(sf_museum2_half_80116B00);
    if ((uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    sub_8006C620(0x35, 0, 1);
    n = *(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116B00) + 0x34) + 0x1C);
    *(sint32 *)(n + 0x20) |= 0x80000;
    CASRequestAction(sf_museum2_half_80116B00, 0x61);
    LevelObjectiveComplete(1);
    if (**(sint16 **)(gObjPlayer + 0x14) >= 0)
        sub_8003320C(gObjPlayer, 0);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2CameraCut(sint16 index)
{
    sint32 target;
    sub_8002CFAC(index, sub_80082044(sf_museum2_name_80146834));
    target = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    if (target != -1) {
        uint8 *o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(target) + 0x34);
        *(sint16 *)(*(uint8 **)(o + 0x18) + 8) = -1;
        o[0x23] |= 2;
    }
    GameCameraRequestCutToBehind();
}

/* Authored name; no prototype MAP counterpart. */
void Museum2ObjectMovie(sint16 index)
{
    if (index != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x22) {
        ObjectDoMovieEx(sf_museum2_movie_8014682C, 0x2D, index, index);
        sub_800CD818(0x188);
    } else {
        sub_8006C2E4(sf_museum2_data_80147C4C);
        SysExeTickQueueTimer((void *)Museum2StartAlarm, 0x17C, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2TriggerOnId(sint16 id)
{
    if (id == sf_museum2_half_80116B00)
        Museum2StartAlarm(0);
}

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2ObjectiveOpen(void)
{
    sint32 r = 0;
    if (!sf_museum2_byte_80116B24) {
        if (!gObjectives || !(*(sint32 *)(gObjectives + 0x10) & 2))
            r = 1;
    }
    return r;
}

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2ObjectiveOpenForId(sint16 id)
{
    sint32 r = 0;
    if (id != sf_museum2_half_80116B00 || !gObjectives || !(*(sint32 *)(gObjectives + 0x10) & 2))
        r = 1;
    return r;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2SoundObject(sint32 object)
{
    if ((uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    sub_8006C620(object, 0, 1);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2UpdateObjective(void)
{
    if (sf_museum2_word_80116B2C != sf_museum2_word_80116B20) {
        if (!sf_museum2_byte_80116B24 && *(sint16 *)(*(uint8 **)(gObjPlayer + 0x18) + 8) > 0
            && (*(uint8 **)(gObjPlayer + 0x10))[8] != 6) {
            sub_80017530(sf_museum2_word_801162E0, sf_museum2_strlen(sf_museum2_word_801162E0) * 2 + 0x18);
            sub_80092808();
        }
    } else {
        LevelObjectiveComplete(0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardEvent(sint16 id, sint32 flags)
{
    if (id != sf_museum2_half_80116B00)
        return;
    if ((flags & 0x8100) || sf_museum2_word_80115FB8 == 0xE) {
        if (SF_MUSEUM2_GUARD_HP() > 0 && !(gObjectives && (*(sint32 *)(gObjectives + 0x10) & 2))) {
            Museum2GuardDefeated();
            Museum2DisarmGuard();
        }
    } else if (flags & 1) {
        if (SF_MUSEUM2_GUARD_HP() > 0)
            Museum2DisarmGuard();
    } else {
        Museum2StartAlarm(0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardKilled(sint16 index)
{
    if (sf_museum2_byte_80116B24)
        return;
    if (index == sf_museum2_half_80116AAE) {
        Museum2SoundObject(0x33);
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x14) |= 2;
        sub_80017970(0, -1, 0);
    }
    if (sf_museum2_byte_80116B24)
        return;
    if (index == sf_museum2_half_80116B00) {
        Museum2SoundObject(0x32);
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x14) |= 2;
        sub_80017970(1, -1, 0);
    }
}
