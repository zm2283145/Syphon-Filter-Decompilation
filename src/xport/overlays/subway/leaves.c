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
    return *SF_DRAFT_PTR(uint32, SF_SUBWAY_OBJECTIVE_INSTRUCTIONS_MSG_ADDRESS);
}

uint32 sf_SubwayLockedMessage(sint32 entity, sint16 action)
{
    uint32 msg = 0;
    (void)entity;
    if (action == 84)
        msg = *SF_DRAFT_PTR(uint32, SF_SUBWAY_LOCKED_MSG_ADDRESS);
    return msg;
}
