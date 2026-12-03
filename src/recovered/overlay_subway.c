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
void SubwayCompleteObjective(sint16 objective)
{
    sint16 result = SubwayObjectiveResult(objective);
    if (result != 1)
        SysPlayXA(110, 0, 1);
    LevelObjectiveComplete(result);
}

void SubwayShutdown(void)
{
    sub_8003B030();
    sub_800CA750();
    SysStatePop();
    sub_80016568(SubwayExitWindow);
    SubwayExitHook = SubwayExitCallback;
}
#else
typedef int sf_overlay_subway_ps1_only;
#endif
