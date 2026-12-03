/* Authored MUSEUM overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_museum.h"

#ifdef SF_PS1_MATCHING
void MuseumOnPlayerContact(sint16 entity, sint16 player)
{
    if (player == gPlayerOffset &&
        !gMissionFailed &&
        entity == gLevelSpecificNpcID)
        MuseumNpcInteraction(0);
}

void MuseumStopSong12(void)
{
    SysStopSong(0, 12);
}

sint32 MuseumMissionNotFailed(void)
{
    if (gMissionFailed) {
        sub_80017BB0();
        return 0;
    }
    return 1;
}

void MuseumNoOp(void)
{
}
void MuseumPlaySong12(void)
{
    SysPlaySong(0, 12, 0, 0);
}
void MuseumQueueNpcInteraction(sint16 entity)
{
    if (!gMissionFailed && entity == gLevelSpecificNpcID)
        SysExeTickQueueTimer(MuseumNpcInteraction, 2, 0);
}

sint32 MuseumLinkedObjectReady(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint16 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = (*(uint32 *)objects[link].gobj_34 & 0x22) != 0x20;
    return result;
}

void MuseumNpcStartMovie(sint16 entity)
{
    if (!gMissionFailed) {
        SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
        ((uint8 *)objects[gLevelSpecificNpcID].gobj_34)[35] |= 2;
        ObjectDoMovieEx(MuseumMovieData, 45, entity, entity);
    }
}

void MuseumWeaponCheck(sint32 unused, sint16 weapon)
{
    if (!gMissionFailed && !((gWeaponInfo[weapon].flags_0c >> 14) & 1))
        MuseumNpcInteraction(0);
}

sint32 MuseumObjectMode(sint16 index)
{
    SfOverlayObject76 *objects = (SfOverlayObject76 *)gameObjectsInfo;
    sint32 result = 13;
    if (objects[index].mode_28 == 1)
        result = -1;
    return result;
}
#else
typedef int sf_overlay_museum_ps1_only;
#endif
