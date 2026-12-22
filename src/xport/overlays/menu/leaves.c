/* Authored MENU overlay guest grouping. */
#include "sf/overlay_menu.h"

void sf_MenuDrawFrame(uint32 rect)
{
    sint16 *view = SF_DRAFT_PTR(sint16, rect);
    sf_sub_8013EB30(view[0] - 3, view[1] - 2, view[2] + 6, view[3] + 4);
}

void sf_MenuHaltGame(sint32 yes)
{
    (void)yes;
    sf_sub_80145418();
    sf_InterfaceSetMode(0);
    SF_MENU_FLAGS_VIEW &= ~1;
    sf_SysHalt(5);
}

void sf_MenuRestartLevel(sint32 yes)
{
    (void)yes;
    sf_sub_80145418();
    sf_InterfaceSetMode(0);
    sf_LevelDoRestart();
}

void sf_MenuReturnToLevelStart(sint32 yes)
{
    (void)yes;
    sf_SaveReturnToSOL();
    sf_sub_80145418();
    sf_InterfaceSetMode(0);
    sf_SysChangeLevel(*SF_GUEST_VIEW(sint16, SF_MENU_SYS_INFO_ADDRESS, gSysInfo));
}

void sf_MenuSelectNext(void)
{
    sf_sub_8014057C(*SF_GUEST_VIEW(sint32, SF_MENU_SELECTION_ADDRESS, MenuSelection) + 1);
}

void sf_MenuCopyPosition(void)
{
    *SF_GUEST_VIEW(sint16, SF_MENU_POSITION_X_ADDRESS, MenuPositionX) = *SF_GUEST_VIEW(uint16, SF_MENU_SOURCE_X_ADDRESS, MenuSourceX);
    *SF_GUEST_VIEW(sint16, SF_MENU_POSITION_Y_ADDRESS, MenuPositionY) = *SF_GUEST_VIEW(uint16, SF_MENU_SOURCE_Y_ADDRESS, MenuSourceY);
    sf_sub_8013F020();
}

void sf_MenuNoOp(void)
{
}

void sf_MenuStopAudio(void)
{
    sf_SysPauseSound(0);
    sf_SysStopSong(1, 0);
    if ((uint8)sf_SysSoundIsXAPlaying())
        sf_SysStopXA();
}

sint32 sf_MenuJoyMapChanged(void)
{
    sint32 i;
    for (i = 0; i < 9; i++) {
        if (SF_MENU_JOY_COPY_VIEW[i] != SF_MENU_JOY_MAP_VIEW[i])
            return 1;
    }
    return 0;
}

void sf_MenuSelectCurrentLevel(void)
{
    *SF_GUEST_VIEW(sint32, SF_MENU_SELECTION_ADDRESS, MenuSelection) = *SF_GUEST_VIEW(sint16, SF_MENU_SYS_INFO_ADDRESS, gSysInfo);
}
