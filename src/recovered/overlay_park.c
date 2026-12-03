/* Authored PARK overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_park.h"

#ifdef SF_PS1_MATCHING
void ParkCompleteObjective1(void)
{
    ParkObject[35] |= 8;
    LevelObjectiveComplete(1);
}

void ParkStopSongs22_23(void)
{
    SysStopSong(0, 22);
    SysStopSong(0, 23);
}

void ParkForwardByteArg(sint32 value, uint8 byte)
{
    sub_8005653C(value, byte);
}

uint32 ParkCommArrayMessage(sint32 entity, sint16 action)
{
    if (action == 1)
        return gCommArrayMsg;
    return 0;
}
void ParkPlaySongs22_23(void)
{
    SysPlaySong(0, 22, 0, 0);
    SysSoundPlayPeriodicSong(0, 23);
}
void ParkNpcTrigger(sint16 entity)
{
    if (!ParkBusy && entity == ((sint16 *)ParkObject)[1]) {
        NPCCombatModeCallback(0);
        NPCShootHostage(((sint16 *)ParkObject)[1]);
    }
}
#else
typedef int sf_overlay_park_ps1_only;
#endif
