/* Authored BASEEXT overlay guest grouping; guest-memory views of the native C. */
#include "sf/overlay_baseext.h"

uint32 sf_BaseextObjectivesIncomplete(sint16 entity, sint16 action)
{
    (void)entity;
    (void)action;
    sf_SysPlayXA(26, 0, 1);
    return *SF_DRAFT_PTR(uint32, SF_BASEEXT_OBJECTIVES_INCOMPLETE_MSG_ADDRESS);
}

uint32 sf_BaseextGetObjectText(sint16 index, sint16 ignored)
{
    sint32 class_id;
    uint32 definition;
    (void)ignored;
    if (index != 666) {
        definition = SF_DRAFT_PTR(SfLevelObjectRecord76,
            *SF_DRAFT_PTR(uint32, SF_BASEEXT_OBJECTS_INFO_ADDRESS) + 76u * (uint32)(sint32)index)->definition_00;
        class_id = SF_DRAFT_PTR(SfLevelModelRecord20,
            *SF_DRAFT_PTR(uint32, SF_BASEEXT_MODEL_INFO_ADDRESS) + 20u * definition)->class_00;
    } else
        class_id = 666;
    if (class_id == 88)
        return *SF_DRAFT_PTR(uint32, SF_BASEEXT_CLASS88_TEXT_ADDRESS);
    if (class_id == 29 || class_id == 124)
        return *SF_DRAFT_PTR(uint32, SF_BASEEXT_CLASS29_124_TEXT_ADDRESS);
    return 0;
}

void sf_BaseextCompleteObjective1(sint16 entity)
{
    (void)entity;
    if (!*SF_DRAFT_PTR(uint8, SF_BASEEXT_MISSION_FAILED_ADDRESS))
        sf_SaveInternalTimer(*SF_DRAFT_PTR(uint32, SF_BASEEXT_ALERT_TICK_ADDRESS));
    sf_LevelObjectiveComplete(1);
}

void sf_BaseextAlert(void)
{
    uint32 saved = *SF_DRAFT_PTR(uint32, SF_BASEEXT_ALERT_TICK_ADDRESS);

    if (saved == 0 || saved >= *SF_DRAFT_PTR(uint32, SF_BASEEXT_SYSTEM_TICK_ADDRESS)) {
        sf_BaseextProcessObjects(0);
    }
}

void sf_BaseextConfigureFlashlight(sint32 ignored, uint32 light)
{
    (void)ignored;
    sf_EGSDisplayFlashlightInit(light);
    sf_EGSDisplayFlashlightParams(light, 120, 14, 4);
    SF_DRAFT_PTR(uint32, light)[7] = 255;
}

sint32 sf_BaseextGetValue28(void)
{
    return 28;
}

void sf_BaseextForwardByteArg(sint32 value, uint8 byte)
{
    sf_sub_8005653C(value, byte);
}

void sf_BaseextStopSong15(void)
{
    sf_SysStopSong(0, 15);
}

void sf_BaseextForwardObjectAction(sint16 object, sint16 action)
{
    sf_BaseextObjectAction(object, action, 0);
}

void sf_BaseextPlaySong15(void)
{
    sf_SysPlaySong(0, 15, 0, 0);
}

sint32 sf_BaseextLinkedObjectFlag5(sint16 index)
{
    SfOverlayObject76 *objects = SF_DRAFT_PTR(SfOverlayObject76, *SF_DRAFT_PTR(uint32, SF_BASEEXT_OBJECTS_INFO_ADDRESS));
    sint32 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = (*SF_DRAFT_PTR(uint8, objects[link].gobj_34) >> 5) & 1;
    return result;
}
