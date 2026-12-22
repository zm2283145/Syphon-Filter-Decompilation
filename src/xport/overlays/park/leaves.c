/* Authored PARK overlay guest grouping. */
#include "sf/overlay_park.h"

void sf_ParkCompleteObjective1(void)
{
    SF_DRAFT_PTR(uint8, *SF_GUEST_VIEW(uint32, SF_PARK_OBJECT_ADDRESS, ParkObject))[35] |= 8;
    sf_LevelObjectiveComplete(1);
}

void sf_ParkStopSongs22_23(void)
{
    sf_SysStopSong(0, 22);
    sf_SysStopSong(0, 23);
}

void sf_ParkForwardByteArg(sint32 value, uint8 byte)
{
    sf_sub_8005653C(value, byte);
}

uint32 sf_ParkCommArrayMessage(sint32 entity, sint16 action)
{
    (void)entity;
    if (action == 1)
        return *SF_GUEST_VIEW(uint32, SF_PARK_COMM_ARRAY_MSG_ADDRESS, gCommArrayMsg);
    return 0;
}

void sf_ParkPlaySongs22_23(void)
{
    sf_SysPlaySong(0, 22, 0, 0);
    sf_SysSoundPlayPeriodicSong(0, 23);
}

void sf_ParkNpcTrigger(sint16 entity)
{
    if (!*SF_GUEST_VIEW(uint8, SF_PARK_BUSY_ADDRESS, ParkBusy) && entity == SF_PARK_OBJECT_HALVES[1]) {
        sf_NPCCombatModeCallback(0);
        sf_NPCShootHostage(SF_PARK_OBJECT_HALVES[1]);
    }
}
