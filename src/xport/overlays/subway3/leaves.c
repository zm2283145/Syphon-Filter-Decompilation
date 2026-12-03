/* Authored SUBWAY3 overlay guest grouping. */
#include "sf/overlay_subway3.h"

void sf_Subway3PlayXA225(void)
{
    sf_SysPlayXA(225, *SF_DRAFT_PTR(uint32, SF_SUBWAY3_XA_ENTITY_ADDRESS), 0);
}

void sf_Subway3QueuePlayXA225(void)
{
    sf_SysExeTickQueueTimer(sf_Subway3PlayXA225, 20, 0);
}

void sf_Subway3StopSong24(void)
{
    sf_SysStopSong(0, 24);
}

void sf_Subway3FailOnAction(sint32 entity, sint16 action)
{
    (void)entity;
    if (!*SF_DRAFT_PTR(uint8, SF_SUBWAY3_MISSION_FAILED_ADDRESS) && (action == 19 || action == 16))
        sf_LevelMissionFailed(0, -2, 0);
}
