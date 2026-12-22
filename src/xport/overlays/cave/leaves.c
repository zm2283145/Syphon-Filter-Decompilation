/* Authored CAVE overlay guest grouping. */
#include "sf/overlay_cave.h"

void sf_CaveStopSongs24_9_12(void)
{
    sf_SysStopSong(0, 24);
    sf_SysStopSong(0, 9);
    sf_SysStopSong(0, 12);
}

uint32 sf_CaveApplyClass111(uint32 object, uint32 mode)
{
    uint32 found = sf_iObjectFindNearbyLight(object, 111);
    if (found != 0)
        sf_ObjectLightSetAlive(found, object, mode & 255);
    return found;
}

sint32 sf_CaveReturnMinus1A(void)
{
    return -1;
}

uint32 sf_CaveGetStateWord(void)
{
    return *SF_GUEST_VIEW(uint32, SF_CAVE_STATE_WORD_ADDRESS, CaveStateWord);
}

void sf_CaveStopSong12(void)
{
    sf_SysStopSong(0, 12);
}

void sf_CaveNoOp(void)
{
}

uint32 sf_CaveElevatorMessage(sint32 entity, sint16 action)
{
    uint32 msg = 0;
    (void)entity;
    if (action == 4)
        msg = *SF_GUEST_VIEW(uint32, SF_CAVE_ELEVATOR_MSG_ADDRESS, gElevatorCallSwitchMsg);
    return msg;
}

void sf_CavePostObjectMessage24(void)
{
    sf_ObjectRefMultiSYSPOSTMSG0(*SF_GUEST_VIEW(sint16, SF_CAVE_OBJECT_REF_ADDRESS, CaveObjectRef), 24, 3);
}

void sf_CaveCheckObjectiveFailed(void)
{
    uint32 objectives = *SF_GUEST_VIEW(uint32, SF_CAVE_OBJECTIVES_ADDRESS, gObjectives);
    if (objectives == 0 || !(SF_DRAFT_PTR(SfCaveObjectiveView, objectives)->flags_10 & 2))
        sf_LevelMissionFailed(2, 84, 0);
}

sint32 sf_CaveObjectiveOpen(void)
{
    sint32 result = 0;
    if (!*SF_GUEST_VIEW(uint8, SF_CAVE_MISSION_FAILED_ADDRESS, gMissionFailed)) {
        uint32 objectives = *SF_GUEST_VIEW(uint32, SF_CAVE_OBJECTIVES_ADDRESS, gObjectives);
        if (objectives == 0 || !(SF_DRAFT_PTR(SfCaveObjectiveView, objectives)->flags_10 & 1))
            result = 1;
    }
    return result;
}

void sf_CaveStopSongs9_12(void)
{
    sf_SysStopSong(0, 9);
    sf_SysStopSong(0, 12);
}

sint32 sf_CaveReturnMinus1B(void)
{
    return -1;
}

uint32 sf_CaveActionMessage(sint32 entity, sint16 action)
{
    (void)entity;
    if (action == 5)
        return *SF_GUEST_VIEW(uint32, SF_CAVE_ACTION_MSG_ADDRESS, CaveActionMsg);
    return *SF_GUEST_VIEW(uint32, SF_CAVE_OBJECTIVES_INCOMPLETE_MSG_ADDRESS, gObjectivesIncompleteMsg);
}

void sf_CavePlaySong12A(void)
{
    sf_SysPlaySong(0, 12, 0, 0);
}

void sf_CavePlaySong12B(void)
{
    sf_SysPlaySong(0, 12, 0, 0);
}

void sf_CaveQueueXATimers(void)
{
    sf_SysExeTickQueueTimer(sf_CaveTimerCallback, 1200, 0);
    sf_SysExeTickQueueTimer(sf_sub_8006C2E4, 960, SF_CAVE_XA_TIMER_ARG_GUEST);
}

sint32 sf_CaveLinkedObjectActive(sint16 index)
{
    SfOverlayObject76 *objects = SF_DRAFT_PTR(SfOverlayObject76, *SF_GUEST_VIEW(uint32, SF_CAVE_OBJECTS_INFO_ADDRESS, gameObjectsInfo));
    sint16 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = SF_DRAFT_PTR(SfCaveGobjSub, SF_DRAFT_PTR(SfCaveGobj, objects[link].gobj_34)->sub_18)->value_08 > 0;
    return result;
}

sint32 sf_CaveLinkedObjectiveOpen(sint16 index)
{
    SfOverlayObject76 *objects = SF_DRAFT_PTR(SfOverlayObject76, *SF_GUEST_VIEW(uint32, SF_CAVE_OBJECTS_INFO_ADDRESS, gameObjectsInfo));
    sint32 result = 1;
    if (objects[index].link_30 != -1) {
        uint32 objectives = *SF_GUEST_VIEW(uint32, SF_CAVE_OBJECTIVES_ADDRESS, gObjectives);
        if (objectives == 0 || !(SF_DRAFT_PTR(SfCaveObjectiveView, objectives)->flags_10 & 1))
            result = 0;
    }
    return result;
}

void sf_CaveDisableObject(uint32 object)
{
    SfCaveObject *view = SF_DRAFT_PTR(SfCaveObject, object);
    view->flags_00 &= ~0x48;
    sf_sub_8002BA08(object, 0);
    SF_DRAFT_PTR(SfCaveGobjSub, view->sub_18)->value_08 = -1;
    view->flags_23 |= 2;
}

sint32 sf_CaveNpcStartMovie(sint16 entity)
{
    if (!*SF_GUEST_VIEW(uint8, SF_CAVE_MISSION_FAILED_ADDRESS, gMissionFailed)) {
        sf_sub_8004024C();
        sf_ObjectDoMovieEx(SF_CAVE_NPC_MOVIE_GUEST, 45, entity, entity);
    }
    return 0;
}
