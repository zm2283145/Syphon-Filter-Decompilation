/* Authored SUBWAY overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_subway.h"

#ifdef SF_PS1_MATCHING
void SubwayStopSongs(void)
{
    SysStopSong(0, 24);
    SysStopSong(1, 25);
    SysStopSong(1, 26);
    SysStopSong(1, 27);
}

uint32 SubwayObjectiveInstructions(void)
{
    LevelSetObjectiveInstructionsCallback(0);
    return gObjectiveInstructionsMsg;
}

uint32 SubwayLockedMessage(sint32 entity, sint16 action)
{
    uint32 msg = 0;
    if (action == 84)
        msg = gLockedMsg;
    return msg;
}
#else
typedef int sf_overlay_subway_ps1_only;
#endif
