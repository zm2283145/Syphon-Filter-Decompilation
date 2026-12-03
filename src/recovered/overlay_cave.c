/* Authored CAVE overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_cave.h"

#ifdef SF_PS1_MATCHING
void CaveStopSongs24_9_12(void)
{
    SysStopSong(0, 24);
    SysStopSong(0, 9);
    SysStopSong(0, 12);
}

void *CaveApplyClass111(void *object, uint32 mode)
{
    void *found = iObjectFindNearbyLight(object, 111);
    if (found != 0)
        sub_8002C2E8(found, object, mode & 255);
    return found;
}

sint32 CaveReturnMinus1A(void)
{
    return -1;
}

uint32 CaveGetStateWord(void)
{
    return CaveStateWord;
}

void CaveStopSong12(void)
{
    SysStopSong(0, 12);
}

void CaveNoOp(void)
{
}

uint32 CaveElevatorMessage(sint32 entity, sint16 action)
{
    uint32 msg = 0;
    if (action == 4)
        msg = gElevatorCallSwitchMsg;
    return msg;
}

void CavePostObjectMessage24(void)
{
    ObjectRefMultiSYSPOSTMSG0(CaveObjectRef, 24, 3);
}

void CaveCheckObjectiveFailed(void)
{
    if (gObjectives == 0 || !(gObjectives->flags_10 & 2))
        LevelMissionFailed(2, 84, 0);
}

sint32 CaveObjectiveOpen(void)
{
    sint32 result = 0;
    if (!gMissionFailed) {
        if (gObjectives == 0 || !(gObjectives->flags_10 & 1))
            result = 1;
    }
    return result;
}

void CaveStopSongs9_12(void)
{
    SysStopSong(0, 9);
    SysStopSong(0, 12);
}

sint32 CaveReturnMinus1B(void)
{
    return -1;
}

uint32 CaveActionMessage(sint32 entity, sint16 action)
{
    if (action == 5)
        return CaveActionMsg;
    return gObjectivesIncompleteMsg;
}
void CavePlaySong12A(void)
{
    SysPlaySong(0, 12, 0, 0);
}

void CavePlaySong12B(void)
{
    SysPlaySong(0, 12, 0, 0);
}

void CaveQueueXATimers(void)
{
    SysExeTickQueueTimer(CaveTimerCallback, 1200, 0);
    SysExeTickQueueTimer(sub_8006C2E4, 960, CaveXATimerArg);
}
sint32 CaveLinkedObjectActive(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint16 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = ((SfCaveGobjSub *)((SfCaveGobj *)objects[link].gobj_34)->sub_18)->value_08 > 0;
    return result;
}

sint32 CaveLinkedObjectiveOpen(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint32 result = 1;
    if (objects[index].link_30 != -1) {
        if (gObjectives == 0 || !(gObjectives->flags_10 & 1))
            result = 0;
    }
    return result;
}
void CaveDisableObject(SfCaveObject *object)
{
    object->flags_00 &= ~0x48;
    sub_8002BA08(object, 0);
    ((SfCaveGobjSub *)object->sub_18)->value_08 = -1;
    object->flags_23 |= 2;
}

sint32 CaveNpcStartMovie(sint16 entity)
{
    if (!gMissionFailed) {
        sub_8004024C();
        ObjectDoMovieEx(CaveNpcMovie, 45, entity, entity);
    }
    return 0;
}
#else
typedef int sf_overlay_cave_ps1_only;
#endif
