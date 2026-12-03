/* Authored BASEEXT overlay grouping; original translation unit unknown.
 * BaseextAlert is the SIPHON.MAP name; the other routine names are authored.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_baseext.h"

#ifdef SF_PS1_MATCHING
const uint8 *BaseextObjectivesIncomplete(sint16 entity, sint16 action)
{
    (void)entity;
    (void)action;
    SysPlayXA(26, 0, 1);
    return gObjectivesIncompleteMsg;
}

const uint8 *BaseextGetObjectText(sint16 index, sint16 ignored)
{
    sint32 class_id;
    if (index != 666)
        class_id = gameObjectsModelInfo[gameObjectsInfo[index].definition_00].class_00;
    else
        class_id = 666;
    if (class_id == 88)
        return BaseextClass88Text;
    if (class_id == 29 || class_id == 124)
        return BaseextClass29Or124Text;
    return 0;
}

void BaseextCompleteObjective1(sint16 entity)
{
    (void)entity;
    if (!gMissionFailed)
        SaveInternalTimer(BaseextAlertTick);
    LevelObjectiveComplete(1);
}

void BaseextAlert(void)
{
    uint32 saved = BaseextAlertTick;

    if (saved == 0 || saved >= gSystemTick) {
        BaseextProcessObjects(0);
    }
}

void BaseextConfigureFlashlight(sint32 ignored, uint32 *light)
{
    EGSDisplayFlashlightInit((uint32_t)light);
    EGSDisplayFlashlightParams((uint32_t)light, 120, 14, 4);
    light[7] = 255;
}

sint32 BaseextGetValue28(void)
{
    return 28;
}

void BaseextForwardByteArg(sint32 value, uint8 byte)
{
    sub_8005653C(value, byte);
}

void BaseextStopSong15(void)
{
    SysStopSong(0, 15);
}

void BaseextForwardObjectAction(sint16 object, sint16 action)
{
    BaseextObjectAction(object, action, 0);
}
void BaseextPlaySong15(void)
{
    SysPlaySong(0, 15, 0, 0);
}
sint32 BaseextLinkedObjectFlag5(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint32 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = (*(uint8 *)objects[link].gobj_34 >> 5) & 1;
    return result;
}
void BaseextObjectivesRemainingA(void)
{
    StringObjectiveObjectsRemaining2(BaseextRemainingTextA, BaseextRemainingWordsA[0], BaseextRemainingWordsA[2],
                                     BaseextRemainingFormat, BaseextRemainingCounts[3], BaseextRemainingCounts[2]);
}

void BaseextObjectivesRemainingB(void)
{
    StringObjectiveObjectsRemaining2(BaseextRemainingTextB, BaseextRemainingWordsB[0], BaseextRemainingWordsB[1],
                                     BaseextRemainingFormat, BaseextRemainingCounts[1], BaseextRemainingCounts[0]);
}

void iBaseextDetonateExplosives(SfBaseextObject *object)
{
    uint8 scratch[16];
    ObjectBigExplosionFX(object->index_02, scratch, 4096, 5, 10);
    if (((SfBaseextObjectSub *)object->sub_18)->health_08 > 0)
        ((SfBaseextObjectSub *)object->sub_18)->health_08 = -1;
}

void BaseextRemoveFlashlightObject(SfBaseextObject *object)
{
    MovementRemoveGobj(object);
    EGSDisplayFlashlightOff(((SfOverlayObject76 *)gameObjectsInfo)[object->index_02].link_30);
}
#else
typedef int sf_overlay_baseext_ps1_only;
#endif
