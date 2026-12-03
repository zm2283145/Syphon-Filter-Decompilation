/* Authored CATACOMB overlay grouping; original translation units/types unknown. */
#include "sf/overlay_catacomb.h"

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombStopChannel(void)
{
    sub_8006BE10(0, 0xC);
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombStartGenerator(void)
{
    sub_8006BC98(0, 0xC, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombPlayMovie(sint32 value)
{
    ObjectDoMovieEx(sf_catacomb_movie_80146958, 0x2D, value, value);
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombDestroyOnId(sint16 id)
{
    if (id == sf_catacomb_half_80116AAE)
        DamageDestroyImmediately(-1, id);
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombDestroyOnId2(sint16 id)
{
    if (id == sf_catacomb_half_80116B00)
        DamageDestroyImmediately(-1, id);
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombTriggerOnId(sint16 id)
{
    if (id == sf_catacomb_ids_80147CB8[1]) {
        CatacombShowStatus();
        CatacombMarkObjective();
    }
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombShowStatus(void)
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
void sf_CatacombMarkObjective(void)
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
void sf_CatacombCheckFlag(sint32 object, sint16 id)
{
    (void)object;
    if (!((sf_catacomb_table_8010C390[id * 8] >> 14) & 1)) {
        CatacombShowStatus();
        CatacombMarkObjective();
    }
}

/* Authored name; no prototype MAP counterpart. */
void sf_CatacombPlayMovieAndFlag(sint32 value)
{
    uint8 *o;
    NPCSetCopDeactivateCallback(0);
    o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_catacomb_half_80116AAE) + 0x34);
    o[0x23] |= 2;
    ObjectDoMovieEx(sf_catacomb_movie_80146964, 0x2D, value, value);
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_CatacombObjectivesDone(void)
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
void sf_CatacombObjectEvent(sint16 index)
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
void sf_CatacombDistanceCheck(uint8 *object)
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
sint32 sf_CatacombTriggerMovies(sint16 id)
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
