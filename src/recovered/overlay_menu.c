/* Authored MENU overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_menu.h"

#ifdef SF_PS1_MATCHING
void MenuDrawFrame(sint16 *rect)
{
    sub_8013EB30(rect[0] - 3, rect[1] - 2, rect[2] + 6, rect[3] + 4);
}

void MenuHaltGame(sint32 yes)
{
    (void)yes;
    sub_80145418();
    InterfaceSetMode(0);
    MenuFlags &= ~1;
    SysHalt(5);
}

void MenuRestartLevel(sint32 yes)
{
    (void)yes;
    sub_80145418();
    InterfaceSetMode(0);
    LevelDoRestart();
}

void MenuReturnToLevelStart(sint32 yes)
{
    (void)yes;
    SaveReturnToSOL();
    sub_80145418();
    InterfaceSetMode(0);
    SysChangeLevel(gSysInfo);
}

void MenuSelectNext(void)
{
    sub_8014057C(MenuSelection + 1);
}

void MenuCopyPosition(void)
{
    MenuPositionX = MenuSourceX;
    MenuPositionY = MenuSourceY;
    sub_8013F020();
}

void MenuNoOp(void)
{
}

void MenuStopAudio(void)
{
    SysPauseSound(0);
    SysStopSong(1, 0);
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
}

sint32 MenuJoyMapChanged(void)
{
    sint32 i;
    for (i = 0; i < 9; i++) {
        if (MenuJoyCopy[i] != gJoyMap[i])
            return 1;
    }
    return 0;
}

void MenuSelectCurrentLevel(void)
{
    MenuSelection = gSysInfo;
}
#else
typedef int sf_overlay_menu_ps1_only;
#endif
