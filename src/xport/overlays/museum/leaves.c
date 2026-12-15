/* Authored MUSEUM overlay guest grouping. */
#include "sf/overlay_museum.h"

void sf_MuseumOnPlayerContact(sint16 entity, sint16 player)
{
    if (player == *SF_DRAFT_PTR(sint32, SF_MUSEUM_PLAYER_OFFSET_ADDRESS) &&
        !*SF_DRAFT_PTR(uint8, SF_MUSEUM_MISSION_FAILED_ADDRESS) &&
        entity == *SF_DRAFT_PTR(sint16, SF_MUSEUM_NPC_ID_ADDRESS))
        sf_MuseumNpcInteraction(0);
}

void sf_MuseumStopSong12(void)
{
    sf_SysStopSong(0, 12);
}

sint32 sf_MuseumMissionNotFailed(void)
{
    if (*SF_DRAFT_PTR(uint8, SF_MUSEUM_MISSION_FAILED_ADDRESS)) {
        sf_LevelReportMissionFailed();
        return 0;
    }
    return 1;
}

void sf_MuseumNoOp(void)
{
}

void sf_MuseumPlaySong12(void)
{
    sf_SysPlaySong(0, 12, 0, 0);
}

void sf_MuseumQueueNpcInteraction(sint16 entity)
{
    if (!*SF_DRAFT_PTR(uint8, SF_MUSEUM_MISSION_FAILED_ADDRESS) && entity == *SF_DRAFT_PTR(sint16, SF_MUSEUM_NPC_ID_ADDRESS))
        sf_SysExeTickQueueTimer(sf_MuseumNpcInteraction, 2, 0);
}

sint32 sf_MuseumLinkedObjectReady(sint16 index)
{
    SfOverlayObject76 *objects = SF_DRAFT_PTR(SfOverlayObject76, *SF_DRAFT_PTR(uint32, SF_MUSEUM_OBJECTS_INFO_ADDRESS));
    sint16 result = 1;
    sint32 link = objects[index].link_30;
    if (link != -1)
        result = (*SF_DRAFT_PTR(uint32, objects[link].gobj_34) & 0x22) != 0x20;
    return result;
}

void sf_MuseumNpcStartMovie(sint16 entity)
{
    if (!*SF_DRAFT_PTR(uint8, SF_MUSEUM_MISSION_FAILED_ADDRESS)) {
        SfOverlayObject76 *objects = SF_DRAFT_PTR(SfOverlayObject76, *SF_DRAFT_PTR(uint32, SF_MUSEUM_OBJECTS_INFO_ADDRESS));
        SF_DRAFT_PTR(uint8, objects[*SF_DRAFT_PTR(sint16, SF_MUSEUM_NPC_ID_ADDRESS)].gobj_34)[35] |= 2;
        sf_ObjectDoMovieEx(SF_MUSEUM_MOVIE_DATA_GUEST, 45, entity, entity);
    }
}

void sf_MuseumWeaponCheck(sint32 unused, sint16 weapon)
{
    (void)unused;
    if (!*SF_DRAFT_PTR(uint8, SF_MUSEUM_MISSION_FAILED_ADDRESS) && !((SF_MUSEUM_WEAPON_INFO_VIEW[weapon].flags_0c >> 14) & 1))
        sf_MuseumNpcInteraction(0);
}

sint32 sf_MuseumObjectMode(sint16 index)
{
    SfOverlayObject76 *objects = SF_DRAFT_PTR(SfOverlayObject76, *SF_DRAFT_PTR(uint32, SF_MUSEUM_OBJECTS_INFO_ADDRESS));
    sint32 result = 13;
    if (objects[index].mode_28 == 1)
        result = -1;
    return result;
}
