#ifndef SF_REGIONAL_GEOMETRY_H
#define SF_REGIONAL_GEOMETRY_H

/* Shared PAL viewport. Radar sprite counts follow each translation. */
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
#define SF_PAL_VIDEO 1
#define SF_VIEW_HEIGHT 256
#define SF_LETTERBOX_HEIGHT 176
#define SF_RADAR_CENTER_XY 0x58FF67
#define SF_HUD_VERTICAL_OFFSET 8
#define SF_TEXT_WINDOW_Y 0x5F
#else
#define SF_PAL_VIDEO 0
#define SF_VIEW_HEIGHT 240
#define SF_LETTERBOX_HEIGHT 160
#define SF_RADAR_CENTER_XY 0x50FF67
#define SF_HUD_VERTICAL_OFFSET 0
#define SF_TEXT_WINDOW_Y 0x5A
#endif

/* Japan initialises the PAL nine-sprite countdown text (it also uses the
 * PAL countdown format string in InterfaceCountdownDisplay). */
#if defined(SF_VERSION_NTSC_J) || SF_PAL_VIDEO
#define SF_COUNTDOWN_SPRITES 9
#else
#define SF_COUNTDOWN_SPRITES 8
#endif

#if defined(SF_VERSION_PAL_I)
#define SF_RADAR_TEXT_SPRITES 25
#define SF_RADAR_TARGET_OFFSET 8
#define SF_RADAR_DANGER_OFFSET 17
#elif defined(SF_VERSION_PAL_E)
#define SF_RADAR_TEXT_SPRITES 18
#define SF_RADAR_TARGET_OFFSET 6
#define SF_RADAR_DANGER_OFFSET 12
#elif defined(SF_VERSION_PAL_F)
#define SF_RADAR_TEXT_SPRITES 17
#define SF_RADAR_TARGET_OFFSET 6
#define SF_RADAR_DANGER_OFFSET 11
#elif defined(SF_VERSION_PAL_G)
#define SF_RADAR_TEXT_SPRITES 20
#define SF_RADAR_TARGET_OFFSET 10
#define SF_RADAR_DANGER_OFFSET 14
#elif defined(SF_VERSION_PAL_S)
#define SF_RADAR_TEXT_SPRITES 21
#define SF_RADAR_TARGET_OFFSET 6
#define SF_RADAR_DANGER_OFFSET 14
#elif defined(SF_VERSION_NTSC_J)
/* InterfaceSetup initialises 18 radar text sprites in Japan. The two
 * offsets keep the US values, as the Japanese InterfaceMetersUpdate requires. */
#define SF_RADAR_TEXT_SPRITES 18
#define SF_RADAR_TARGET_OFFSET 6
#define SF_RADAR_DANGER_OFFSET 12
#else
#define SF_RADAR_TEXT_SPRITES 19
#define SF_RADAR_TARGET_OFFSET 6
#define SF_RADAR_DANGER_OFFSET 12
#endif

#endif
