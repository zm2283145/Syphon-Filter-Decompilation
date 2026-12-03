/* Authored WHOUSE overlay grouping; original translation units/types unknown. */
#include "sf/overlay_whouse.h"

/* Authored name; no prototype MAP counterpart. */
sint32 sf_WhouseFenceMessageId(void)
{
    sint32 r = -1;
    if (gElectricFenceFlag)
        r = 0x21;
    return r;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *sf_WhouseGetData(void)
{
    return sf_whouse_data_80146634;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *sf_WhouseSelectData(sint32 object, sint16 code)
{
    uint8 *p = sf_whouse_data_80146634;
    (void)object;
    if (code)
        p = 0;
    return p;
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseStartGenerators(void)
{
    sub_8006BC98(0, 7, 0, 0);
    sub_8006D6E0(0, 0x18);
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseStopChannels(void)
{
    sub_8006BE10(0, 7);
    sub_8006BE10(0, 0x18);
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_WhouseSelectMessage(sint32 object, sint16 code)
{
    (void)object;
    if (code == 0)
        return (sint32)(uintptr_t)sf_whouse_data_80146634;
    if (code == 3)
        return sf_whouse_word_80148514;
    if (code == 4)
        return gPowerSwitchMsg;
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseShowObjectiveCount(void)
{
    StringObjectiveObjectsRemaining2(sf_whouse_data_80148578, sf_whouse_word_8014850C, sf_whouse_word_80116318,
                                     sf_whouse_data_80146634, sf_whouse_half_80148610, sf_whouse_half_8014860C);
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_WhouseObjectiveFlag4(void)
{
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 4)) {
        sub_8006C620(0x84, 0, 1);
        return 1;
    }
    sub_80017BB0();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_WhouseObjectiveFlags5(void)
{
    if (!sf_whouse_byte_80116B24) {
        if (gObjectives) {
            if (*(sint32 *)(gObjectives + 0x10) & 4) {
                if (*(sint32 *)(gObjectives + 0x10) & 1)
                    return 1;
            }
        }
    }
    sub_80017BB0();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseMovieOnId(sint16 index)
{
    sint32 v = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    if (!sf_whouse_byte_80116B24 && v == sf_whouse_half_80116AAE)
        ObjectDoMovieEx(sf_whouse_movie_80146E44, 0x2D, index, index);
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseAlarmOnId(sint16 a, sint16 id)
{
    if (id == sf_whouse_word_80116AB0 && !sf_whouse_alarm_started && a == sf_whouse_half_80116AAE
        && !(**(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(a) + 0x34) & 0x20)) {
        sf_whouse_alarm_started = 1;
        sub_8006C620(0x80, 0, 1);
    }
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseAlarmTriggered(sint16 id)
{
    if (id == sf_whouse_half_80116AAE && !(**(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(id) + 0x34) & 0x20)) {
        if ((uint8)SysSoundIsXAPlaying())
            sub_8006C7CC();
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x14) |= 1;
        sub_80017970(0, 0x81, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseFinishObjective(void)
{
    uint8 *o;
    sub_8002CFAC(sf_whouse_half_80148608, sf_whouse_half_80116946);
    GameCameraRequestCutToBehind();
    CASRequestAction(sf_whouse_half_80116AAE, 0x56);
    o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_whouse_half_80116AAE) + 0x34);
    o[0] |= 0x20;
    o[0x23] |= 8;
    if (gObjectives)
        *(sint32 *)(gObjectives + 0x24) &= ~1;
    LevelObjectiveComplete(0);
}
