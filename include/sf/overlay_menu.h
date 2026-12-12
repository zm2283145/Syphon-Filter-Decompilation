#ifndef SF_OVERLAY_MENU_H
#define SF_OVERLAY_MENU_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* MENU.OVL (US retail, load 0x8013D630). SIPHON.MAP names: InterfaceSetMode,
 * SysHalt, LevelDoRestart, SaveReturnToSOL, SysChangeLevel, SysPauseSound,
 * SysStopSong, SysSoundIsXAPlaying, SysStopXA, gSysInfo, gJoyMap,
 * gAmbientLight. Menu* names are authored; sub_ names follow the retail
 * inventory convention. */
#define SF_MENU_FLAGS_ADDRESS 0x8012D69Eu          /* authored view */
#define SF_MENU_SYS_INFO_ADDRESS 0x80130C88u
#define SF_MENU_SELECTION_ADDRESS 0x80145DA4u      /* authored view */
#define SF_MENU_POSITION_X_ADDRESS 0x80145DA4u     /* authored view */
#define SF_MENU_POSITION_Y_ADDRESS 0x80145DA6u     /* authored view */
#define SF_MENU_SOURCE_X_ADDRESS 0x8011658Cu       /* authored view */
#define SF_MENU_SOURCE_Y_ADDRESS 0x8011658Eu       /* authored view */
#define SF_MENU_AMBIENT_LIGHT_ADDRESS 0x800D37F4u
#define SF_MENU_JOY_COPY_ADDRESS 0x801463D4u       /* authored view */
#define SF_MENU_JOY_MAP_ADDRESS 0x8010BAF4u

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern uint16 MenuFlags;
extern sint16 gSysInfo;
extern sint32 MenuSelection;
extern sint16 MenuPositionX;
extern sint16 MenuPositionY;
extern uint16 MenuSourceX;
extern uint16 MenuSourceY;
extern uint8 MenuJoyCopy[];
extern uint32 gJoyMap[];
void sub_8013EB30(sint32 x, sint32 y, sint32 w, sint32 h);
void sub_80145418(void);
sint32 InterfaceSetMode(sint32 mode);
sint32 SysHalt(uint8 mode);
void LevelDoRestart(void);
void SaveReturnToSOL(void);
void SysChangeLevel(sint32 level);
void sub_8014057C(sint32 value);
void sub_8013F020(void);
void SysPauseSound(sint32 mode);
void SysStopSong(sint32 kind, sint32 channel);
void SysStopXA(void);
void sf_sub_8013EB30(sint32 x, sint32 y, sint32 w, sint32 h);
void sf_sub_80145418(void);
void sf_InterfaceSetMode(sint32 mode);
void sf_SysHalt(sint32 code);
void sf_LevelDoRestart(void);
void sf_SaveReturnToSOL(void);
void sf_SysChangeLevel(sint32 level);
void sf_sub_8014057C(sint32 value);
void sf_sub_8013F020(void);
void sf_SysPauseSound(sint32 mode);
void sf_SysStopSong(sint32 kind, sint32 channel);
sint32 sf_SysSoundIsXAPlaying(void);
void sf_SysStopXA(void);
#define SF_MENU_FLAGS_VIEW MenuFlags
#define SF_MENU_JOY_COPY_VIEW MenuJoyCopy
#define SF_MENU_JOY_MAP_VIEW gJoyMap
#else
#define SF_MENU_FLAGS_VIEW (*SF_DRAFT_PTR(uint16, SF_MENU_FLAGS_ADDRESS))
#define SF_MENU_JOY_COPY_VIEW SF_DRAFT_PTR(uint8, SF_MENU_JOY_COPY_ADDRESS)
#define SF_MENU_JOY_MAP_VIEW SF_DRAFT_PTR(uint32, SF_MENU_JOY_MAP_ADDRESS)
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void MenuDrawFrame(sint16 *rect);
SF_API void MenuHaltGame(sint32 yes);
SF_API void MenuRestartLevel(sint32 yes);
SF_API void MenuReturnToLevelStart(sint32 yes);
SF_API void MenuSelectNext(void);
SF_API void MenuCopyPosition(void);
SF_API void MenuNoOp(void);
SF_API void MenuStopAudio(void);
SF_API sint32 MenuJoyMapChanged(void);
SF_API void MenuSelectCurrentLevel(void);
SF_API void sf_MenuDrawFrame(uint32 rect);
SF_API void sf_MenuHaltGame(sint32 yes);
SF_API void sf_MenuRestartLevel(sint32 yes);
SF_API void sf_MenuReturnToLevelStart(sint32 yes);
SF_API void sf_MenuSelectNext(void);
SF_API void sf_MenuCopyPosition(void);
SF_API void sf_MenuNoOp(void);
SF_API void sf_MenuStopAudio(void);
SF_API sint32 sf_MenuJoyMapChanged(void);
SF_API void sf_MenuSelectCurrentLevel(void);
#endif
#endif
