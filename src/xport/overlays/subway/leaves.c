/* Authored SUBWAY overlay guest grouping. */
#include "sf/overlay_subway.h"

void sf_SubwayStopSongs(void)
{
    sf_SysStopSong(0, 24);
    sf_SysStopSong(1, 25);
    sf_SysStopSong(1, 26);
    sf_SysStopSong(1, 27);
}

uint32 sf_SubwayObjectiveInstructions(void)
{
    sf_LevelSetObjectiveInstructionsCallback(0);
    return *SF_GUEST_VIEW(uint32, SF_SUBWAY_OBJECTIVE_INSTRUCTIONS_MSG_ADDRESS, gObjectiveInstructionsMsg);
}

uint32 sf_SubwayLockedMessage(sint32 entity, sint16 action)
{
    uint32 msg = 0;
    (void)entity;
    if (action == 84)
        msg = *SF_GUEST_VIEW(uint32, SF_SUBWAY_LOCKED_MSG_ADDRESS, gLockedMsg);
    return msg;
}

void sf_SubwayCompleteObjective(sint16 objective)
{
    sint16 result = sf_SubwayObjectiveResult(objective);
    if (result != 1)
        sf_SysPlayXA(110, 0, 1);
    sf_LevelObjectiveComplete(result);
}

void sf_SubwayShutdown(void)
{
    sf_sub_8003B030();
    sf_EGSDisplayFadeClear();
    sf_SysStatePop();
    sf_sub_80016568(SF_SUBWAY_EXIT_WINDOW_GUEST);
    SF_SUBWAY_EXIT_HOOK_VIEW = SF_SUBWAY_EXIT_CALLBACK_GUEST;
}
