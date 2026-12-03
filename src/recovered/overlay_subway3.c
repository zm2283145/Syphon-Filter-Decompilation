/* Authored SUBWAY3 overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_subway3.h"

#ifdef SF_PS1_MATCHING
void Subway3PlayXA225(void)
{
    SysPlayXA(225, Subway3XAEntity, 0);
}

void Subway3QueuePlayXA225(void)
{
    SysExeTickQueueTimer(Subway3PlayXA225, 20, 0);
}

void Subway3StopSong24(void)
{
    SysStopSong(0, 24);
}
void Subway3FailOnAction(sint32 entity, sint16 action)
{
    if (!gMissionFailed && (action == 19 || action == 16))
        LevelMissionFailed(0, -2, 0);
}
#else
typedef int sf_overlay_subway3_ps1_only;
#endif
