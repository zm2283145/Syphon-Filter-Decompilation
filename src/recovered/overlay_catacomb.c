/* Authored CATACOMB overlay grouping; original translation units/types unknown. */
#include "sf/overlay_catacomb.h"

/* Called before their definitions (the header declares them only outside prototype builds). */
void CatacombShowStatus(void);
void CatacombMarkObjective(void);

/* Authored name; no prototype MAP counterpart. */
void CatacombStopChannel(void)
{
    sub_8006BE10(0, 0xC);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombStartGenerator(void)
{
    sub_8006BC98(0, 0xC, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombPlayMovie(sint32 value)
{
    ObjectDoMovieEx(sf_catacomb_movie_80146958, 0x2D, value, value);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombDestroyOnId(sint16 id)
{
    if (id == sf_catacomb_half_80116AAE)
        DamageDestroyImmediately(-1, id);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombDestroyOnId2(sint16 id)
{
    if (id == sf_catacomb_half_80116B00)
        DamageDestroyImmediately(-1, id);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombTriggerOnId(sint16 id)
{
    if (id == sf_catacomb_ids_80147CB8[1]) {
        CatacombShowStatus();
        CatacombMarkObjective();
    }
}

/* Authored name; no prototype MAP counterpart. */
void CatacombShowStatus(void)
{
    uint16 message;
    if (!sf_catacomb_byte_80116A95) {
        sf_catacomb_byte_80116A95 = 1;
        message = (uint16)TextStatusMessage(sf_catacomb_word_801162F0, 0);
        if (message != 0xFFFF)
            sub_800861AC(message, 1);
        sub_8005A17C();
        sub_80046A54(0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void CatacombMarkObjective(void)
{
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1))
        return;
    if (gObjectives) {
        if (*(sint32 *)(gObjectives + 0x20) & 1)
            return;
        *(sint32 *)(gObjectives + 0x14) |= 1;
    }
    sub_80017970(0, -2, 0);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombCheckFlag(sint32 object, sint16 id)
{
    (void)object;
    if (!((sf_catacomb_table_8010C390[id * 8] >> 14) & 1)) {
        CatacombShowStatus();
        CatacombMarkObjective();
    }
}

/* Authored name; no prototype MAP counterpart. */
void CatacombPlayMovieAndFlag(sint32 value)
{
    uint8 *o;
    NPCSetCopDeactivateCallback(0);
    o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116AAE) + 0x34);
    o[0x23] |= 2;
    ObjectDoMovieEx(sf_catacomb_movie_80146964, 0x2D, value, value);
}

/* Authored name; no prototype MAP counterpart. */
sint32 CatacombObjectivesDone(void)
{
    if (!sf_catacomb_byte_80116B24) {
        if (gObjectives) {
            if (*(sint32 *)(gObjectives + 0x10) & 1) {
                if (*(sint32 *)(gObjectives + 0x10) & 2) {
                    sub_8006C620(4, *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116B00) + 0x34), 0);
                    return 1;
                }
            }
        }
    }
    sub_80017BB0();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void CatacombObjectEvent(sint16 index)
{
    if (sf_catacomb_byte_80116B24)
        return;
    if (index != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x65) {
        CatacombMarkObjective();
        return;
    }
    if (index == sf_catacomb_half_80116AAE)
        sub_80017970(1, -2, 0);
    else if (index == sf_catacomb_half_80116B00)
        sub_80017970(2, -2, 0);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombDistanceCheck(uint8 *object)
{
    SfCatacombVec16 a, b;
    uint32 distance;
    if (*(sint16 *)(*(uint8 **)(object + 0x18) + 8) <= 0)
        return;
    b = **(SfCatacombVec16 **)(gObjPlayer + 0xC);
    a = **(SfCatacombVec16 **)(object + 0xC);
    EGSGeometry_GetFuzzyXZDistancePoint2Point(&a, &b, &distance);
    if (distance >= 0x5A1)
        sub_8006CC94(*(sint16 *)(object + 2) == sf_catacomb_half_80116AAE ? sf_catacomb_msg_80147B3C : sf_catacomb_msg_80147BD4, object);
    SysExeTickQueueTimer((void *)CatacombDistanceCheck, 2, object);
}

/* Authored name; no prototype MAP counterpart. */
sint32 CatacombTriggerMovies(sint16 id)
{
    if (id == sf_catacomb_ids_80147CBC[1]) {
        if (sf_catacomb_byte_80147CCC)
            CatacombPlayMovie(sf_catacomb_word_80147CC4);
    } else if (id == sf_catacomb_ids_80147CC0[1]) {
        SysExeTickQueueTimer((void *)CatacombDistanceCheck, 0, *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116AAE) + 0x34));
        if (sf_catacomb_byte_80147CD0)
            CatacombPlayMovieAndFlag(sf_catacomb_word_80147CC8);
    }
    return 1;
}

/* Authored name; no prototype MAP counterpart. */
void CatacombGuardActivate(sint16 index)
{
    uint8 *object;
    sint32 mode;
    if (index == sf_catacomb_half_80116AAE) {
        object = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34);
        NPCSetCopDeactivateCallback((uint32)(uintptr_t)CatacombDestroyOnId);
        SysExeTickQueueTimer((void *)CatacombDistanceCheck, 2, object);
        mode = 0x124;
    } else if (index == sf_catacomb_half_80116B00) {
        object = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34);
        NPCSetCopDeactivateCallback((uint32)(uintptr_t)CatacombDestroyOnId2);
        SysExeTickQueueTimer((void *)CatacombDistanceCheck, 2, object);
        mode = 3;
    } else
        return;
    sub_8006C620(mode, object, 0);
    sub_8003B020(0);
}

/* Authored name; no prototype MAP counterpart. */
void CatacombGuardHit(sint16 index, sint16 killer)
{
    uint8 *object;
    if (index == sf_catacomb_half_80116AAE) {
        if (killer == sf_catacomb_word_80116AB0)
            sub_8006CC94(sf_catacomb_msg_80147B88, *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34));
    } else if (index == sf_catacomb_half_80116B00) {
        object = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34);
        if (killer != sf_catacomb_word_80116AB0) {
            if (rand() & 3)
                sub_8006CC94(sf_catacomb_msg_80147C6C, object);
        } else
            sub_8006CC94(sf_catacomb_msg_80147C20, object);
    }
}

/* Authored name; no prototype MAP counterpart. */
void CatacombDoorEvent(sint16 index)
{
    sint32 state;
    if (sf_catacomb_byte_80116B24)
        return;
    state = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x28);
    if (state == 1) {
        sf_catacomb_byte_80147CCC = 1;
        if (*(uint8 *)sf_catacomb_ids_80147CBC & 0x20)
            CatacombPlayMovie(sf_catacomb_word_80147CC4);
    } else if (state == 2) {
        SysExeTickQueueTimer((void *)CatacombDistanceCheck, 0, *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116AAE) + 0x34));
        sf_catacomb_byte_80147CD0 = 1;
        if (*(uint8 *)sf_catacomb_ids_80147CC0 & 0x20)
            CatacombPlayMovieAndFlag(sf_catacomb_word_80147CC8);
    }
}

/* Authored name; no prototype MAP counterpart. */
void CatacombGuardReleased(sint16 index)
{
    sint32 state;
    uint8 *object;
    state = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x28);
    if (state == 1) {
        if (!sf_catacomb_byte_80116A95)
            CatacombShowStatus();
        sub_8002CFAC(index, sub_80082044(sf_catacomb_name_8014696C));
        GameCameraRequestCutToBehind();
        sub_8003B020((sint32)(uintptr_t)CatacombGuardActivate);
        object = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116AAE) + 0x34);
        object[0x23] &= 0xFD;
        sub_80017ED8(1, -1);
        sub_80017ED8(2, -1);
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x24) = (*(sint32 *)(gObjectives + 0x24) | 4) & ~1;
        LevelObjectiveComplete(0);
    } else if (state == 2) {
        sub_8002CFAC(index, sub_80082044(sf_catacomb_name_80146970));
        GameCameraRequestCutToBehind();
        sub_8003B020((sint32)(uintptr_t)CatacombGuardActivate);
        object = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116B00) + 0x34);
        object[0x23] &= 0xFD;
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x24) &= ~2;
        LevelObjectiveComplete(1);
    }
}
