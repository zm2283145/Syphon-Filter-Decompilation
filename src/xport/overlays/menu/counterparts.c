/* Guest twins of the MENU.OVL counterpart routines in src/overlays/menu.c. */
#include "sf/overlay_menu.h"

#ifdef SF_PS1_MATCHING
/* MENU 0x80143B50; page 7 stream completion, with zero-based sprite index. */
void sf_MenuStreamNextMapTexture(uint32_t index)
{
    extern int16_t sf_menu_map_stream_page;
    extern int16_t sf_menu_map_stream_screen_x, sf_menu_map_stream_screen_y;
    extern uint8_t *sf_menu_map_stream_buffer;
    extern SfSpriteRecord44 *sf_menu_map_stream_sprites;
    extern const char sf_menu_map_stream_filename[];
    extern int sf_menu_map_stream_draw_sync(int);
    extern int sf_menu_map_stream_sprintf(char *, const char *, ...);
    extern void sf_menu_map_stream_failed(uint32_t);
    SfSpriteRecord44 *sprite = &sf_menu_map_stream_sprites[index];
    struct {
        char filename[24];
        SfSpriteRecord44 texture;
    } scratch;

    if (sf_menu_map_stream_page == 7) {
        SfSpriteRecord44 *texture = &scratch.texture;
        texture->word[0] = (uint32_t)(uintptr_t)sf_menu_map_stream_buffer;
        EGSTextureCreate(texture);
        ++index;
        EGSTextureCreateSprite((uint8_t *)texture, (uint8_t *)sprite,
                               (int16_t)(sf_menu_map_stream_screen_x - 57),
                               (int16_t)(sf_menu_map_stream_screen_y - 5), 0, 0);
        sf_menu_map_stream_draw_sync(0);
        EGSTextureLoad((uint8_t *)texture);
        sprite->word[9] = 3;
        sf_menu_map_stream_sprintf(scratch.filename, sf_menu_map_stream_filename, (unsigned long)(index + 1));
        if (StreamHogBlock(scratch.filename, (uint32_t)(uintptr_t)sf_menu_map_stream_buffer, 0xf000, index,
                           (uint32_t)(uintptr_t)sf_MenuStreamNextMapTexture) != 0)
            sf_menu_map_stream_failed(index);
    }
}

/* MENU 0x8013F670: unlink the two lines and two quads of a volume slider. */
void sf_MenuDeleteSliderPolys(uint32 *box)
{
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    uint32 *poly;

    if (box[0])
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, box);
    poly = box + 6;
    if (*poly)
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, poly);
    poly = box + 12;
    if (*poly)
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, poly);
    poly = box + 21;
    if (*poly)
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, poly);
}

/* MENU 0x801414A0. Prototype func_8013B2B0. Retail plays a confirmation
 * sound and indexes the toggle actions from item 4. */
sint32 sf_MenuEnableCheat(void)
{
    struct MenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct MenuItem sf_menu_cheat_items_80145E9C[13];
    extern uint8 gSystemStopDebugDisplay;
    extern sint32 gColorCollisionFaces;
    extern sint32 npcPCInvisibleFlag;
    extern void sf_MenuColorToggleText(void *item, sint32 enabled, sint32 frame);
    extern sint16 SysPlaySong(sint32 type, sint32 song, sint32 source, sint32 position);
    extern void NPCSetDebugNoDamage(sint32 value);
    extern void NPCPutAllOnRadar(sint32 on);
    struct MenuItem *item = &sf_menu_cheat_items_80145E9C[sf_menu_cursor_80145DA4];

    if (item->count != 3)
        return 0;
    sf_MenuColorToggleText(item, 1, 1);
    SysPlaySong(5, 2, 0, 0);
    switch (sf_menu_cursor_80145DA4) {
    case 4:
        NPCSetDebugNoDamage(0);
        break;
    case 10:
        NPCPutAllOnRadar(1);
        break;
    case 7:
        gSystemStopDebugDisplay = 0;
        break;
    case 9:
        gColorCollisionFaces = 1;
        break;
    case 11:
        npcPCInvisibleFlag = 1;
        break;
    }
    return 1;
}

/* MENU 0x80141590. Prototype func_8013B38C. Disable the selected toggle. */
sint32 sf_MenuDisableCheat(void)
{
    struct MenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct MenuItem sf_menu_cheat_items_80145E9C[13];
    extern uint8 gSystemStopDebugDisplay;
    extern sint32 gColorCollisionFaces;
    extern sint32 npcPCInvisibleFlag;
    extern void sf_MenuColorToggleText(void *item, sint32 enabled, sint32 frame);
    extern sint16 SysPlaySong(sint32 type, sint32 song, sint32 source, sint32 position);
    extern void NPCSetDebugNoDamage(sint32 value);
    extern void NPCPutAllOnRadar(sint32 on);
    struct MenuItem *item = &sf_menu_cheat_items_80145E9C[sf_menu_cursor_80145DA4];

    if (item->count != 3)
        return 0;
    sf_MenuColorToggleText(item, 0, 1);
    SysPlaySong(5, 2, 0, 0);
    switch (sf_menu_cursor_80145DA4) {
    case 4:
        NPCSetDebugNoDamage(1);
        break;
    case 10:
        NPCPutAllOnRadar(0);
        break;
    case 7:
        gSystemStopDebugDisplay = 1;
        break;
    case 9:
        gColorCollisionFaces = 0;
        break;
    case 11:
        npcPCInvisibleFlag = 0;
        break;
    }
    return 1;
}

/* MENU 0x8014167C: audio page cursor callback. */
void sf_MenuMoveAudioOptionCursor(sint32 cursor)
{
    struct SfMoAudioItem { sint32 count; void *strings; uint16 *text_ids; };
    struct SfMoVolumeBox { uint8 bytes[120]; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoAudioItem sf_menu_audio_options_80146028[11];
    extern struct SfMoVolumeBox *sf_menu_boxes_80146460;
    extern void MenuBoxHighlight(void *, sint32);
    extern sint32 GetGlobalExcite(void);
    extern sint32 SysSetMusicExciteLevel(uint8);
    extern uint8 SysSoundGetStereoFlag(void);
    extern void MenuColorToggleText(void *, sint32, sint32);
    extern void MenuMoveSubmenuCursor(sint32);
    extern void sf_menu_func_8013E9A8(sint32, sint32);
    extern void iMenuVolumeMusicStop(void);
    sint32 old = sf_menu_cursor_80145DA4;
    struct SfMoAudioItem *item = &sf_menu_audio_options_80146028[old];
    uint8 stop_music = 1;

    if (old < 4)
        goto move_cursor;
    if (old < 7)
        goto clear_old_volume;
    if (old == 7)
        goto clear_old_stereo;
    goto move_cursor;
clear_old_volume:
    {
        uint32 channel = (uint32)old - 4u;
        uint32 offset = ((channel << 4) - channel) << 3;
        MenuBoxHighlight((uint8 *)sf_menu_boxes_80146460 + offset, 0);
    }
    if ((uint8)GetGlobalExcite() < 10)
        SysSetMusicExciteLevel(10);
    goto move_cursor;
clear_old_stereo:
    MenuColorToggleText(item, SysSoundGetStereoFlag(), 0);
move_cursor:
    MenuMoveSubmenuCursor(cursor);
    if (cursor != 127) {
        if ((uint32)sf_menu_cursor_80145DA4 - 4u >= 4u)
            sf_menu_func_8013E9A8(0, 4);
        else
            sf_menu_func_8013E9A8(4, 9);
        old = sf_menu_cursor_80145DA4;
        item = &sf_menu_audio_options_80146028[old];
        if (old < 4)
            goto update_music;
        if (old < 7)
            goto highlight_volume;
        if (old == 7)
            goto highlight_stereo;
        goto update_music;
highlight_volume:
        {
            uint32 channel = (uint32)old - 4u;
            uint32 offset = ((channel << 4) - channel) << 3;
            stop_music = 0;
            MenuBoxHighlight((uint8 *)sf_menu_boxes_80146460 + offset, 1);
        }
        goto update_music;
highlight_stereo:
        stop_music = 0;
        MenuColorToggleText(item, SysSoundGetStereoFlag(), 1);
update_music:
        if (stop_music)
            iMenuVolumeMusicStop();
        else
            SysPauseSound(0);
    }
}
#endif

/* MENU 0x8013DF54; prototype name iMenuVolumeMusicStop. */
void sf_iMenuVolumeMusicStop(void)
{
    extern void sf_menu_SysPauseSound(sint32 pause);
    extern void sf_menu_SysStopSong(sint32 channel, sint32 mode);
    extern uint8 sf_menu_SysSoundIsXAPlaying(void);
    extern void sf_menu_SysStopXA(void);

    sf_menu_SysPauseSound(1);
    sf_menu_SysStopSong(1, 0);
    if (sf_menu_SysSoundIsXAPlaying()) {
        sf_menu_SysStopXA();
    }
}

/* MENU 0x8013DF9C. Prototype MapLocateSubway (0x8013825C), slots 0 and 1.
 * Retail projects even when the player is outside the selected map. */
sint32 sf_MapLocateSubway(sint32 section, uint32 position_address, uint32 point_address)
{
    const sint32 *position = SF_DRAFT_PTR(sint32, position_address);
    uint32 *point = SF_DRAFT_PTR(uint32, point_address);
    sint32 visible = 0;

    if (section == 0) {
        *point = (uint16)(position[2] / 111 - 61) | ((uint32)(position[0] / 111 - 53) << 16);
        if (position[1] >= 1951)
            visible = position[0] >= -2849;
    } else if (section == 2) {
        *point = (uint16)(position[0] / 33 - 37) | ((uint32)(position[2] / -34 + 107) << 16);
        if ((uint32)position[1] - 1031u < 920u)
            visible = 1;
    } else {
        if (position[1] > 0)
            *point = (uint16)(position[0] / 110 - 23) | ((uint32)(position[2] / -138 - 4) << 16);
        else
            *point = (uint16)(position[0] / 118 + 31) | ((uint32)(position[2] / -140 - 6) << 16);
        if (position[1] < 1031)
            visible = 1;
    }
    return visible;
}

/* MENU 0x8013E180. Authored name. Retail uses slot 2, which is null in the prototype. */
sint32 sf_MenuMapLocate_8013E180(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 1057 + 12) | ((position[2] / -1094 + 37) << 16);
    return 1;
}

/* MENU 0x8013E1E0; counterpart MapLocatePark by order and shape; retail constants recalibrated. Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocatePark(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 278 + -4) | ((position[2] / -276 + -3) << 16);
    return 1;
}

/* MENU 0x8013E240; counterpart MapLocateMuseum (same constants). Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateMuseum(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 95 + 69) | ((position[2] / -95 + -18) << 16);
    return 1;
}

/* MENU 0x8013E2A4; counterpart MapLocateMuseum2 by order and shape; retail constants recalibrated. Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateMuseum2(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 76 + 28) | ((position[2] / -77 + -168) << 16);
    return 1;
}

/* MENU 0x8013E304; counterpart MapLocateBaseExt by order and shape; retail constants recalibrated. Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateBaseExt(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 111 + -12) | ((position[2] / -108 + -40) << 16);
    return position[1] >= -179;
}

/* MENU 0x8013E374; authored name; retail-only map-locate routine between the BaseExt and Church slots. Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MenuMapLocate_8013E374(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 86 + -7) | ((position[2] / -89 + -17) << 16);
    return 1;
}

/* MENU 0x8013E3D8; counterpart MapLocateChurch (same constants). Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateChurch(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[2] / 144 + 27) | ((position[0] / 120 + -11) << 16);
    return 1;
}

/* MENU 0x8013E43C; counterpart MapLocateChurch2 by order and shape; retail constants recalibrated. Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateChurch2(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[2] / 136 + 64) | ((position[0] / 135 + 37) << 16);
    return 1;
}

/* MENU 0x8013E4A0; counterpart MapLocateWhouse (same constants). Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateWhouse(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 123 + -2) | ((position[2] / -150 + 14) << 16);
    return position[1] >= 373;
}

/* MENU 0x8013E50C; counterpart MapLocateInWhouse by order and shape; retail constants recalibrated. Negative divisors reproduce the retail subtract-then-add order. */
sint32 sf_MapLocateInWhouse(uint32 map, uint32 position_address, uint32 out_address)
{
    sint32 *position = SF_DRAFT_PTR(sint32, position_address);

    (void)map;
    *SF_DRAFT_PTR(uint32, out_address) = (uint16)(position[0] / 79 + -25) | ((position[2] / -95 + 47) << 16);
    return 1;
}

/* MENU 0x8013E570. Prototype MapLocateSilo (0x80138750), last locator slot.
 * Retail switches between two projections at world X = 4937. */
sint32 sf_MapLocateSilo(sint32 section, uint32 position_address, uint32 point_address)
{
    const sint32 *position = SF_DRAFT_PTR(sint32, position_address);
    uint32 *point = SF_DRAFT_PTR(uint32, point_address);
    sint32 visible;

    if (section == 0) {
        *point = (uint16)(position[0] / 29 - 244) | ((uint32)(position[1] / -29 + 41) << 16);
        visible = 0;
        if (position[0] < 4937)
            return visible;
        visible = 1;
    } else {
        *point = (uint16)(position[2] / -84 - 124) | ((uint32)(position[0] / -83 - 19) << 16);
        visible = 1;
        if (position[0] < 4937)
            return visible;
        visible = 0;
    }
    return visible;
}

/* MENU 0x8013EF1C; authored name; prototype counterpart func_80138DE0 (menu stack push). */
void sf_MenuPushMenu(sint32 menu)
{
    struct SfMoMenuStack { uint8 menu; uint8 cursor; };
    extern uint8 sf_menu_stack_depth_801462A0;
    extern struct SfMoMenuStack sf_menu_stack_8014649C[11];
    extern sint32 sf_menu_current_8014629C;
    extern sint32 sf_menu_cursor_80145DA4;
    extern void sf_menu_func_8013EC60(sint32 menu);
    sint32 i;

    while (sf_menu_stack_depth_801462A0 >= 10) {
        for (i = 0; i < 10; i++) {
            sf_menu_stack_8014649C[i].menu = sf_menu_stack_8014649C[i + 1].menu;
            sf_menu_stack_8014649C[i].cursor = sf_menu_stack_8014649C[i + 1].cursor;
        }
        sf_menu_stack_depth_801462A0--;
    }
    sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].menu = sf_menu_current_8014629C;
    sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].cursor = sf_menu_cursor_80145DA4;
    sf_menu_stack_depth_801462A0++;
    sf_menu_func_8013EC60(menu);
}

/* MENU 0x80141338; authored name; prototype counterpart func_8013B14C. Retail flag bits differ. */
sint32 sf_MenuGetCheatFlags(void)
{
    extern sint32 NPCDebugGetNoDamageFlag(void);
    extern sint32 gNpcAllOnRadarFlag;
    extern uint8 gSystemStopDebugDisplay;
    extern sint32 gColorCollisionFaces;
    extern sint32 npcPCInvisibleFlag;
    sint32 flags = (NPCDebugGetNoDamageFlag() != 0) << 4;

    if (gNpcAllOnRadarFlag) {
        flags |= 0x400;
    }
    if (!gSystemStopDebugDisplay) {
        flags |= 0x80;
    }
    if (gColorCollisionFaces) {
        flags |= 0x200;
    }
    if (npcPCInvisibleFlag) {
        flags |= 0x800;
    }
    return flags;
}

/* MENU 0x80141B9C. Prototype func_8013B8F8. Update both the previous
 * and new labels, skipping separators when moving between bindings. */
void sf_MenuMoveJoyMapCursor(sint32 cursor)
{
    struct MenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct MenuItem sf_menu_joy_items_801461C0[SF_MENU_PAD_LAST + 1];
    extern sint32 EGSDeviceControllerVibrate(sint32 mode, sint32 a, sint32 b);
    extern uint8 JoystickGetFlightControls(void);
    extern void sf_MenuColorToggleText(void *item, sint32 enabled, sint32 frame);
    extern void sf_MenuMoveSubmenuCursor(sint32 cursor);
    extern void sf_menu_func_8013E9A8(sint32 first, sint32 second);
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    struct MenuItem *item = &sf_menu_joy_items_801461C0[sf_menu_cursor_80145DA4];
    sint32 help;

    switch (sf_menu_cursor_80145DA4) {
    case 0:
        sf_MenuColorToggleText(item, EGSDeviceControllerVibrate(5, 0, 0) == 7, 0);
        break;
    case 1:
        sf_MenuColorToggleText(item, JoystickGetFlightControls(), 0);
        break;
    case SF_MENU_PAD_LAST:
        TextSetStringIntensity(item->textIds[2], 110, 130, 200);
        /* fall through */
    default:
        TextSetStringIntensity(item->textIds[1], 110, 130, 200);
        break;
    }
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    if (cursor == 12) {
        cursor = 24 - sf_menu_cursor_80145DA4;
    } else
#endif
    if (sf_MenuJoyMapChanged()) {
        if (cursor < 4)
            cursor = SF_MENU_PAD_LAST;
        else if (cursor > SF_MENU_PAD_LAST)
            cursor = 4;
    } else if (cursor == 3) {
        cursor = 6 - sf_menu_cursor_80145DA4;
    }
    sf_MenuMoveSubmenuCursor(cursor);
    if (sf_menu_cursor_80145DA4 == SF_MENU_PAD_LAST) {
        help = 0;
    } else {
        help = 4;
        if (sf_menu_cursor_80145DA4 >= 4)
            help = 7;
    }
    sf_menu_func_8013E9A8(help, 9);
    item = &sf_menu_joy_items_801461C0[sf_menu_cursor_80145DA4];
    switch (sf_menu_cursor_80145DA4) {
    case 0:
        sf_MenuColorToggleText(item, EGSDeviceControllerVibrate(5, 0, 0) == 7, 1);
        break;
    case 1:
        sf_MenuColorToggleText(item, JoystickGetFlightControls(), 1);
        break;
    case SF_MENU_PAD_LAST:
        TextSetStringIntensity(item->textIds[0], 240, 140, 140);
        break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    case 12:
#endif
        TextSetStringIntensity(item->textIds[1], 180, 180, 240);
        break;
    }
}

/* MENU 0x80142790. The four input records at 0x801463BC select
 * level access, ammo, the flag checked by DamageGobjCAS2, or the
 * level-zero zoom. SUBWAY initializes its object index to -1.
 * A missing object also takes the near branch. */
void sf_MenuApplyCheatCode(sint32 action)
{
    struct Point { sint32 coord[4]; };
    struct Player { uint8 prefix[12]; const struct Point *position; };
    extern uint8 sf_menu_level_count_801462AA;
    extern uint8 SfByte_801168D1;
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern sint32 sf_subway_zoom_object_80149B04;
    extern void WeaponUnlimitedAmmo(void);
    extern void sf_MenuSwitchTo(sint32 menu);
    extern void SysPlayXA(sint32 track, void *source, sint32 queue);
    extern sint32 LevelStartZoom(sint32 index);

    switch (action) {
    case 0:
        sf_menu_level_count_801462AA = 20;
        break;
    case 1:
        WeaponUnlimitedAmmo();
        sf_menu_sprite_page_80145DA8 = -1;
        sf_MenuSwitchTo(6);
        break;
    case 2:
        if (SfByte_801168D1) {
            SysPlayXA(175, 0, 0);
            SfByte_801168D1 = 0;
        } else {
            SysPlayXA(171, 0, 0);
            SfByte_801168D1 = 1;
        }
        break;
    case 3: {
        sint32 cue, index, distance;

        if (gSysInfo != 0)
            goto default_cue;
        index = sf_subway_zoom_object_80149B04;
        if (index != -1) {
            struct Point target, origin;
            target.coord[0] = gameObjectsInfo[(sint16)index].matrix_04.translation[0];
            target.coord[1] = gameObjectsInfo[(sint16)index].matrix_04.translation[1];
            target.coord[2] = gameObjectsInfo[(sint16)index].matrix_04.translation[2];
            origin = *((struct Player *)gObjPlayer)->position;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32)(uintptr_t)&origin,
                (uint32)(uintptr_t)&target, (uint32)(uintptr_t)&distance);
        } else {
            distance = 0;
        }
        if (distance < 160) {
            LevelStartZoom(0);
            cue = 169;
        } else {
default_cue:
            cue = 184;
        }
        SysPlayXA(cue, 0, 0);
        break;
    }
    }
}

/* MENU 0x80141DE0; authored name; prototype counterpart func_8013BB3C. */
uint32 sf_MenuMatchCheatCode(void)
{
#ifdef SF_PS1_MATCHING
    extern uint8 sf_menu_code_801463D4[9];
    extern uint8 sf_menu_codes_801463E0[2][9];
#else
#define sf_menu_code_801463D4 SF_DRAFT_PTR(uint8, 0x801463D4u)
#define sf_menu_codes_801463E0 ((uint8 (*)[9])sf_draft_guest_ptr(0x801463E0u))
#endif
    uint32 n;
    sint32 i;

    for (n = 0; n < 2; n++) {
        for (i = 0; i < 9; i++) {
            if (sf_menu_code_801463D4[i] != sf_menu_codes_801463E0[n][i]) {
                break;
            }
        }
        if (i == 9) {
            break;
        }
    }
    return n;
#ifndef SF_PS1_MATCHING
#undef sf_menu_code_801463D4
#undef sf_menu_codes_801463E0
#endif
}

/* MENU 0x801447DC; authored name; prototype counterpart func_8013E184. Retail has 13 items. */
void sf_MenuShowCheatStates(void)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern struct SfMoMenuItem sf_menu_cheat_items_80145E9C[13];
    extern sint32 MenuGetCheatFlags(void);
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    struct SfMoMenuItem *item = sf_menu_cheat_items_80145E9C;
    sint32 flags = MenuGetCheatFlags();
    uint32 i;

    for (i = 0; i < 13; i++, item++) {
        switch (item->count) {
            case 1:
                break;
            case 3:
                if ((flags & (1 << i)) == (1 << i)) {
                    TextSetStringIntensity(item->textIds[1], 0x5A, 0xA0, 0x5A);
                    TextSetStringIntensity(item->textIds[2], 0x64, 0x3C, 0x3C);
                } else {
                    TextSetStringIntensity(item->textIds[1], 0x3C, 0x64, 0x3C);
                    TextSetStringIntensity(item->textIds[2], 0xA0, 0x5A, 0x5A);
                }
                break;
        }
    }
}

/* MENU 0x80144994; authored name; prototype counterpart func_8013E324. */
void sf_MenuSetupJoyMapItems(void)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern uint8 sf_menu_code_801463D4[9];
    extern sint32 sf_menu_gJoyMap_8010BAF4[9];
    extern struct SfMoMenuItem sf_menu_joy_items_801461C0[SF_MENU_PAD_LAST + 1];
    extern char *sf_menu_code_names_80145D8C[3];
    extern char *sf_menu_gButtonStrings_8010BB18[9];
    extern uint16 TextReplaceString(uint16 text, char *string);
    extern uint32 MenuMatchCheatCode(void);
    extern sint32 EGSDeviceControllerVibrate(sint32 a, sint32 b, sint32 c);
    extern void sf_menu_func_8013F298(struct SfMoMenuItem *item, sint32 value, sint32 mode);
    extern uint8 sf_menu_JoystickGetFlightControls(void);
    extern void TextSetStringJustification(uint16 text, sint32 mode);
    sint32 i;
    sint32 action;
    struct SfMoMenuItem *item;
    uint16 id;

    for (i = 0; i < 9; i++) {
        sf_menu_code_801463D4[i] = sf_menu_gJoyMap_8010BAF4[i];
    }
    sf_menu_joy_items_801461C0[2].textIds[1] = TextReplaceString(sf_menu_joy_items_801461C0[2].textIds[1], sf_menu_code_names_80145D8C[MenuMatchCheatCode()]);
    item = sf_menu_joy_items_801461C0;
    sf_menu_func_8013F298(item, EGSDeviceControllerVibrate(5, 0, 0) == 7, 0);
    item++;
    sf_menu_func_8013F298(item, sf_menu_JoystickGetFlightControls(), 0);
    for (i = 0; i < SF_MENU_PAD_ACTIONS; i++) {
        action = sf_menu_code_801463D4[i];
        if (action >= 0) {
            id = TextReplaceString(sf_menu_joy_items_801461C0[action + 4].textIds[1], sf_menu_gButtonStrings_8010BB18[i]);
            do {
                TextSetStringJustification(id, 0);
                sf_menu_joy_items_801461C0[action + 4].textIds[1] = id;
            } while (0);
        }
    }
}

/* MENU 0x8013F5FC; authored name; prototype counterpart func_80139470. */
void sf_MenuSetBoxWidth(void *object, sint32 value)
{
    struct SfMoMenuLine { uint8 opaque00[16]; sint16 x0; sint16 y0; sint16 x1; sint16 pad16; };
    struct SfMoMenuQuad { uint8 opaque00[36]; };
    struct SfMoMenuBox { struct SfMoMenuLine lines[2]; struct SfMoMenuQuad quads[2]; };
    extern void sf_menu_InterfacePlaceQuad(struct SfMoMenuQuad *quad, sint32 xy, sint32 a, sint32 b);
    struct SfMoMenuBox *box = object;
    sint32 xy;
    sint32 x = box->lines[0].x0 + value;

    xy = (x & 0xFFFF) | (box->lines[0].y0 << 16);
    box->lines[0].x1 = x;
    box->lines[1].x1 = x;
    sf_menu_InterfacePlaceQuad(&box->quads[0], xy, 3, 1);
    sf_menu_InterfacePlaceQuad(&box->quads[1], xy, 5, 2);
}

/* MENU 0x8013FCB4; authored name; prototype counterpart func_80139C54. */
void sf_MenuConfirmSelection(void)
{
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint32 sf_menu_confirm_mode_80146284;
    extern void (*sf_menu_confirm_callback_80146288)(sint32 yes);
    extern void sf_menu_func_8013F020(void);
    sint32 cursor = sf_menu_cursor_80145DA4;

    sf_menu_func_8013F020();
    switch (sf_menu_confirm_mode_80146284) {
        case 0:
        case 1:
            if (sf_menu_confirm_callback_80146288 != 0) {
                sf_menu_confirm_callback_80146288(1);
            }
            break;
        case 2:
            if (cursor != 0) {
                sf_menu_confirm_callback_80146288(1);
            }
            break;
    }
}

/* MENU 0x8013F3C4; authored name; prototype counterpart func_80139230. Retail colour 0xC8826E. */
void sf_MenuBuildSliderBox(void *object, sint32 y, sint32 width, sint32 value)
{
    struct SfMoMenuLine { uint32 tag_00; sint32 z_04; uint8 opaque08[7]; uint8 code_0f; uint8 opaque10[8]; };
    struct SfMoMenuQuad { uint32 tag_00; sint32 z_04; uint8 opaque08[7]; uint8 code_0f; uint8 opaque10[20]; };
    struct SfMoMenuBox { struct SfMoMenuLine lines[2]; struct SfMoMenuQuad quads[2]; };
    extern void *sf_menu_gInterfaceWindow_80116998;
    extern void sf_menu_EGSDisplayBuildLineF(void *line, uint32 rgb, sint32 xy0, sint32 xy1);
    extern void sf_menu_EGSDisplayAddPoly(void *window, void *poly);
    extern void sf_menu_EGSDisplayBuildPoly4F(void *quad, uint32 rgb, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_menu_InterfacePlaceQuad(void *quad, sint32 xy, sint32 a, sint32 b);
    struct SfMoMenuBox *box = object;
    struct SfMoMenuQuad *quad = box->quads;
    struct SfMoMenuLine *line = box->lines;
    sint32 i = 0;
    sint32 top = (y - 5) << 16;
    sint32 half = width;
    sint32 xy0;
    sint32 x1;

    half /= 2;
    for (; i < 2; i++, line++) {
        if (i == 0) {
            xy0 = ((-half - 0x39) & 0xFFFF) | top;
        } else {
            xy0 = ((half - 0x39) & 0xFFFF) | top;
        }
        x1 = value - half - 0x39;
        sf_menu_EGSDisplayBuildLineF(line, 0xC8826E, xy0, (x1 & 0xFFFF) | top);
        line->code_0f |= 2;
        line->z_04 = 5;
        sf_menu_EGSDisplayAddPoly(sf_menu_gInterfaceWindow_80116998, line);
    }
    for (i = 0; i < 2; i++, quad++) {
        sf_menu_EGSDisplayBuildPoly4F(quad, 0xC8826E, 0, 0, 0, 0);
        quad->z_04 = i + 3;
        quad->code_0f |= 2;
        sf_menu_EGSDisplayAddPoly(sf_menu_gInterfaceWindow_80116998, quad);
        sf_menu_InterfacePlaceQuad(quad, (x1 & 0xFFFF) | ((y - 5) << 16), i * 2 + 3, i + 1);
    }
}

/* MENU 0x80144340; authored name; prototype counterpart func_8013DC98 (objective list). */
void sf_MenuBuildObjectiveList(void)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    struct SfMoObjectives { uint8 opaque00[8]; sint32 count_08; char **texts_0c; uint8 opaque10[16]; uint32 done_20; uint32 active_24; };
#ifdef SF_PS1_MATCHING
    extern struct SfMoObjectives *sf_menu_gObjectives_8011699C;
#else
#define sf_menu_gObjectives_8011699C (*(struct SfMoObjectives * *)sf_draft_guest_ptr(0x8011699Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMoMenuItem sf_menu_objective_items_80145DAC[13];
#else
#define sf_menu_objective_items_80145DAC ((struct SfMoMenuItem *)sf_draft_guest_ptr(0x80145DACu))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_menu_objective_ids_80146408[32];
#else
#define sf_menu_objective_ids_80146408 ((uint16 *)sf_draft_guest_ptr(0x80146408u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_text_80145D78;
#else
#define sf_menu_text_80145D78 (*(char * *)sf_draft_guest_ptr(0x80145D78u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_text_80145D7C;
#else
#define sf_menu_text_80145D7C (*(char * *)sf_draft_guest_ptr(0x80145D7Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_text_80145D54;
#else
#define sf_menu_text_80145D54 (*(char * *)sf_draft_guest_ptr(0x80145D54u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_objective_strings_80146180[8][2];
#else
#define sf_menu_objective_strings_80146180 ((char * (*)[2])sf_draft_guest_ptr(0x80146180u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint8 sf_menu_item_counts_801462A7[12];
#else
#define sf_menu_item_counts_801462A7 ((uint8 *)sf_draft_guest_ptr(0x801462A7u))
#endif
    struct SfMoMenuItem *item = sf_menu_objective_items_80145DAC;
    uint16 *ids = sf_menu_objective_ids_80146408;
    sint32 i;
    sint32 done;

    item->count = 1;
    item->textIds = ids++;
    item->strings = &sf_menu_text_80145D78;
    item++;
    for (i = 0; i < sf_menu_gObjectives_8011699C->count_08; i++) {
        if (sf_menu_gObjectives_8011699C != 0 && (sf_menu_gObjectives_8011699C->active_24 & (1 << i)) && !(sf_menu_gObjectives_8011699C->done_20 & (1 << i))) {
            sf_menu_objective_strings_80146180[i][1] = sf_menu_gObjectives_8011699C->texts_0c[i];
            item->count = 2;
            item->strings = sf_menu_objective_strings_80146180[i];
            item->textIds = ids;
            ids += 2;
            item++;
        }
    }
    done = 0;
    for (i = 0; i < sf_menu_gObjectives_8011699C->count_08; i++) {
        if (sf_menu_gObjectives_8011699C != 0 && (sf_menu_gObjectives_8011699C->active_24 & (1 << i)) && (sf_menu_gObjectives_8011699C->done_20 & (1 << i))) {
            if (done == 0) {
                item->count = 1;
                item->textIds = ids++;
                item->strings = &sf_menu_text_80145D7C;
                item++;
            }
            done++;
            sf_menu_objective_strings_80146180[i][1] = sf_menu_gObjectives_8011699C->texts_0c[i];
            item->count = 2;
            item->strings = sf_menu_objective_strings_80146180[i];
            item->textIds = ids;
            ids += 2;
            item++;
        }
    }
    if (item == &sf_menu_objective_items_80145DAC[1]) {
        item->count = 1;
        item++;
        sf_menu_objective_items_80145DAC[1].strings = &sf_menu_text_80145D54;
        sf_menu_objective_items_80145DAC[1].textIds = ids;
    }
    sf_menu_item_counts_801462A7[11] = (uint8)(item - sf_menu_objective_items_80145DAC);
#ifndef SF_PS1_MATCHING
#undef sf_menu_gObjectives_8011699C
#undef sf_menu_objective_items_80145DAC
#undef sf_menu_objective_ids_80146408
#undef sf_menu_text_80145D78
#undef sf_menu_text_80145D7C
#undef sf_menu_text_80145D54
#undef sf_menu_objective_strings_80146180
#undef sf_menu_item_counts_801462A7
#endif
}

/* MENU 0x80144004; authored name; prototype counterpart func_8013D95C (primary objective list). */
void sf_MenuBuildPrimaryObjectiveList(void)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    struct SfMoObjectives { sint32 count_00; char **texts_04; uint8 opaque08[8]; uint32 completed_10; uint32 failed_14; uint32 active_18; };
#ifdef SF_PS1_MATCHING
    extern struct SfMoObjectives *sf_menu_gObjectives_8011699C;
#else
#define sf_menu_gObjectives_8011699C (*(struct SfMoObjectives * *)sf_draft_guest_ptr(0x8011699Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMoMenuItem sf_menu_objective_items_80145DAC[13];
#else
#define sf_menu_objective_items_80145DAC ((struct SfMoMenuItem *)sf_draft_guest_ptr(0x80145DACu))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_menu_objective_ids_80146408[32];
#else
#define sf_menu_objective_ids_80146408 ((uint16 *)sf_draft_guest_ptr(0x80146408u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_text_80145D6C;
#else
#define sf_menu_text_80145D6C (*(char * *)sf_draft_guest_ptr(0x80145D6Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_text_80145D70;
#else
#define sf_menu_text_80145D70 (*(char * *)sf_draft_guest_ptr(0x80145D70u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_text_80145D74;
#else
#define sf_menu_text_80145D74 (*(char * *)sf_draft_guest_ptr(0x80145D74u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_menu_objective_strings_80146180[8][2];
#else
#define sf_menu_objective_strings_80146180 ((char * (*)[2])sf_draft_guest_ptr(0x80146180u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint8 sf_menu_item_counts_801462A7[12];
#else
#define sf_menu_item_counts_801462A7 ((uint8 *)sf_draft_guest_ptr(0x801462A7u))
#endif
    struct SfMoMenuItem *item = sf_menu_objective_items_80145DAC;
    uint16 *ids = sf_menu_objective_ids_80146408;
    sint32 i;
    sint32 done;

#define SF_MO_OBJ sf_menu_gObjectives_8011699C
#define SF_MO_ADD(i)                                                             \
    sf_menu_objective_strings_80146180[i][1] = SF_MO_OBJ->texts_04[i];          \
    item->count = 2;                                                            \
    item->strings = sf_menu_objective_strings_80146180[i];                      \
    item->textIds = ids;                                                        \
    ids += 2;                                                                   \
    item++;
    item->count = 1;
    item->textIds = ids++;
    item->strings = &sf_menu_text_80145D6C;
    item++;
    for (i = 0; i < SF_MO_OBJ->count_00; i++) {
        if (SF_MO_OBJ != 0 && (SF_MO_OBJ->active_18 & (1 << i)) && !(SF_MO_OBJ->completed_10 & (1 << i)) &&
            !(SF_MO_OBJ->failed_14 & (1 << i))) {
            SF_MO_ADD(i)
        }
    }
    done = 0;
    for (i = 0; i < SF_MO_OBJ->count_00; i++) {
        if (SF_MO_OBJ != 0 && (SF_MO_OBJ->active_18 & (1 << i)) && (SF_MO_OBJ->completed_10 & (1 << i)) &&
            !(SF_MO_OBJ->failed_14 & (1 << i))) {
            if (done == 0) {
                item->count = 1;
                item->textIds = ids++;
                item->strings = &sf_menu_text_80145D70;
                item++;
            }
            done++;
            SF_MO_ADD(i)
        }
    }
    done = 0;
    for (i = 0; i < SF_MO_OBJ->count_00; i++) {
        if (SF_MO_OBJ != 0 && (SF_MO_OBJ->active_18 & (1 << i)) && (SF_MO_OBJ->failed_14 & (1 << i))) {
            if (done == 0) {
                item->count = 1;
                item->textIds = ids++;
                item->strings = &sf_menu_text_80145D74;
                item++;
            }
            done++;
            SF_MO_ADD(i)
        }
    }
    sf_menu_item_counts_801462A7[10] = (uint8)(item - sf_menu_objective_items_80145DAC);
#undef SF_MO_ADD
#undef SF_MO_OBJ
#ifndef SF_PS1_MATCHING
#undef sf_menu_gObjectives_8011699C
#undef sf_menu_objective_items_80145DAC
#undef sf_menu_objective_ids_80146408
#undef sf_menu_text_80145D6C
#undef sf_menu_text_80145D70
#undef sf_menu_text_80145D74
#undef sf_menu_objective_strings_80146180
#undef sf_menu_item_counts_801462A7
#endif
}

/* MENU 0x8013F188; prototype MAP name MenuShowMessage (prototype func_80139044 in UnfilteredSyphon menu.c). Shows a message/confirm box and sets its choices. */
void sf_MenuShowMessage(char *msg, uint32 type, sint32 cursor, void (*done)(sint32 yes))
{
    extern uint32 sf_menu_confirm_mode_80146284;
    extern sint32 sf_menu_current_8014629C;
    extern void (*sf_menu_confirm_callback_80146288)(sint32 yes);
    extern char *sf_menu_message_80146268;
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint8 sf_menu_item_counts_801462A7[12];
    extern sint32 sf_menu_choice_count_80146278;
    extern char **sf_menu_choice_strings_8014627C;
    extern char *sf_menu_text_80145D28[2];
    extern void sf_menu_func_8013EC60(sint32 menu);
    extern void MenuPushMenu(sint32 menu);
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);

    sf_menu_confirm_mode_80146284 = type;
    if (sf_menu_current_8014629C == 5) {
        sf_menu_func_8013EC60(5);
    } else {
        MenuPushMenu(5);
    }
    sf_menu_confirm_callback_80146288 = done;
    sf_menu_message_80146268 = msg;
    sf_menu_cursor_80145DA4 = cursor;
    switch (type) {
        case 0:
            sf_menu_func_8013E9A8(8, 9);
        case 1:
            sf_menu_item_counts_801462A7[6] = 1;
            sf_menu_choice_count_80146278 = 0;
            sf_menu_choice_strings_8014627C = 0;
            break;
        case 2:
            sf_menu_func_8013E9A8(0, 4);
            sf_menu_item_counts_801462A7[6] = 2;
            sf_menu_choice_count_80146278 = 2;
            sf_menu_choice_strings_8014627C = sf_menu_text_80145D28;
            break;
    }
}

/* MENU 0x801413BC; authored name. Prototype counterpart is labelled funcEvSpIOEx in UnfilteredSyphon menu.c (a nearest-symbol label, not the BIOS/libcard event routine): the body is game menu code (cheat menu cursor move: MenuGetCheatFlags, cheat item table 0x80145E9C), no library code. */
void sf_MenuCheatCursorMove(sint32 delta)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoMenuItem sf_menu_cheat_items_80145E9C[13];
    extern sint32 MenuGetCheatFlags(void);
    extern void sf_menu_func_8013F298(struct SfMoMenuItem *item, sint32 value, sint32 mode);
    extern void sf_menu_func_8013FE80(sint32 delta);
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);
    sint32 flags = MenuGetCheatFlags();
    struct SfMoMenuItem *item = &sf_menu_cheat_items_80145E9C[sf_menu_cursor_80145DA4];

    if (item->count == 3) {
        sf_menu_func_8013F298(item, (flags & (1 << sf_menu_cursor_80145DA4)) == (1 << sf_menu_cursor_80145DA4), 0);
    }
    sf_menu_func_8013FE80(delta);
    sf_menu_func_8013E9A8(0, 4);
    item = &sf_menu_cheat_items_80145E9C[sf_menu_cursor_80145DA4];
    if (item->count == 3) {
        sf_menu_func_8013F298(item, (flags & (1 << sf_menu_cursor_80145DA4)) == (1 << sf_menu_cursor_80145DA4), 1);
    }
}

/* MENU 0x80140E34; authored name; prototype func_8013ACAC (weapons page cursor move; retail adds the weapon 14 check). */
void sf_MenuWeaponsMoveCursor(sint32 delta)
{
    struct SfMoSprite44 { uint8 opaque00[40]; sint32 shown_28; };
    struct SfMoWeaponInfo { uint8 opaque00; uint8 clipSize_01; uint8 opaque02[2]; uint32 flags_04; uint8 opaque08[24]; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoSprite44 *sf_menu_map_sprites_801464B4;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern uint8 sf_menu_window_80145DA3;
    extern char sf_menu_text_80145D98[];
    extern uint8 *sf_menu_strings_80146454;
    extern struct SfMoWeaponInfo sf_menu_weapon_info_8010C38C[];
    extern void TextRemoveWindowNow(sint32 window);
    extern void sf_menu_func_8013FE80(sint32 delta);
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);
    extern sint32 WeaponGetNextID(sint32 weapon);
    extern void TextAddStringMulti(sint32 window, sint32 count, char *text, sint32 a, void *strings, uint16 *ids);
    extern void WeaponMakeRoundsString(sint32 id, sint32 weapon);
    uint16 ids[2];
    sint32 n;
    sint32 weapon;

    if (sf_menu_map_sprites_801464B4[sf_menu_cursor_80145DA4].shown_28 != 0) {
        EGSDisplayDeleteSprite(sf_menu_gInterfaceWindow_80116998, (SfDisplaySprite *)&sf_menu_map_sprites_801464B4[sf_menu_cursor_80145DA4]);
    }
    TextRemoveWindowNow(sf_menu_window_80145DA3);
    sf_menu_func_8013FE80(delta);
    sf_menu_func_8013E9A8(0, 4);
    if (delta != 0x7F) {
        n = sf_menu_cursor_80145DA4;
        weapon = 1;
        for (n--; n != -1; n--) {
            weapon = WeaponGetNextID(weapon);
        }
        EGSDisplayAddSprite(sf_menu_gInterfaceWindow_80116998, (SfDisplaySprite *)&sf_menu_map_sprites_801464B4[sf_menu_cursor_80145DA4]);
        if ((weapon == 24 || sf_menu_weapon_info_8010C38C[weapon].clipSize_01 * ((sf_menu_weapon_info_8010C38C[weapon].flags_04 & 7) + 1) != 0) && weapon != 14) {
            TextAddStringMulti(sf_menu_window_80145DA3, 2, sf_menu_text_80145D98, -1, sf_menu_strings_80146454 + SF_MENU_WEAPON_SPRITE * 44, ids);
            WeaponMakeRoundsString(ids[1], weapon);
        }
    }
}

/* MENU 0x8013EC60; authored name; prototype func_80138B1C (switch menu page; retail colors 110/130/200 and page 5 justification). Status text id is element 35 of the u16 text id array at 0x80146408 (prototype D_8013FE20[35]). */
void sf_MenuSwitchTo(sint32 menu)
{
    struct SfMoMenuStack { uint8 menu; uint8 cursor; };
    extern sint32 sf_menu_current_8014629C;
    extern void (*sf_menu_exit_handlers_80146388[13])(void);
    extern uint8 sf_menu_ids_80146294[8];
    extern struct SfMoMenuStack sf_menu_stack_8014649C[8];
    extern uint8 sf_menu_stack_depth_801462A0;
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint16 sf_menu_objective_ids_80146408[36];
    extern void *sf_menu_items_801462A4;
    extern void *sf_menu_item_tables_801462B8[13];
    extern void (*sf_menu_handlers_8013DD44[13])(sint32 delta);
    extern uint8 sf_menu_window_80145DA0;
    extern uint8 sf_menu_window_80145DA3;
    extern uint32 sf_menu_wait_80146290;
    extern uint32 gSystemTick;
    extern uint32 sf_menu_confirm_mode_80146284;
    extern void TextRemoveString(uint16 id);
    extern void TextRemoveWindow(uint8 window);
    extern void sf_menu_TextSetWindowColor(sint32 window, sint32 red, sint32 green, sint32 blue);
    extern void TextSetWindowJustification(uint8 window, sint32 justify);
    extern void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    sint32 old = sf_menu_current_8014629C;
    uint8 sub;

    if (sf_menu_exit_handlers_80146388[old] != 0 && (menu != 0 || old != sf_menu_ids_80146294[sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].cursor])) {
        sf_menu_exit_handlers_80146388[old]();
    }
    if (old == 0) {
        sub = sf_menu_ids_80146294[sf_menu_cursor_80145DA4];
        if (sf_menu_exit_handlers_80146388[sub] != 0 && menu != sub) {
            sf_menu_exit_handlers_80146388[sub]();
        }
    } else if (sf_menu_objective_ids_80146408[35] != 0xFFFF) {
        TextRemoveString(sf_menu_objective_ids_80146408[35]);
        sf_menu_objective_ids_80146408[35] = 0xFFFF;
    }
    if ((menu == 0 && old == sf_menu_ids_80146294[sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].cursor]) ||
        (old == 0 && menu == sf_menu_ids_80146294[sf_menu_cursor_80145DA4])) {
        if (old == 0) {
            sf_menu_cursor_80145DA4 = 0;
            sf_menu_current_8014629C = menu;
            sf_menu_items_801462A4 = sf_menu_item_tables_801462B8[menu];
            sf_menu_handlers_8013DD44[menu](0);
        }
        if (menu == 0) {
            sf_menu_handlers_8013DD44[old](0x7F);
        }
        sf_menu_current_8014629C = menu;
    } else {
        TextRemoveWindow(sf_menu_window_80145DA0);
        TextRemoveWindow(sf_menu_window_80145DA3);
        sf_menu_current_8014629C = menu;
        sf_menu_cursor_80145DA4 = 0;
        sf_menu_wait_80146290 = gSystemTick + 10;
    }
    sf_menu_items_801462A4 = sf_menu_item_tables_801462B8[sf_menu_current_8014629C];
    sf_menu_TextSetWindowColor(sf_menu_window_80145DA0, 110, 130, 200);
    if (menu == 5 && sf_menu_confirm_mode_80146284 != 1) {
        TextSetWindowJustification(sf_menu_window_80145DA0, 0);
    } else {
        TextSetWindowJustification(sf_menu_window_80145DA0, -1);
    }
    SysPlaySong(5, 1, 0, 0);
}

/* MENU 0x80143628; authored name; prototype func_8013D04C (weapons page items; retail sprite page 6). */
void sf_MenuWeaponsInit(void)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    struct SfMoSprite44 { uint8 opaque00[8]; sint16 w_08; sint16 h_0a; uint8 opaque0c[32]; };
    struct SfMoWeaponInfo { uint8 opaque00[16]; sint16 nameMsg_10; uint8 opaque12[14]; };
    extern struct SfMoMenuItem sf_menu_objective_items_80145DAC[];
    extern char *gUseMsgs[];
    extern uint16 sf_menu_objective_ids_80146408[36];
    extern struct SfMoWeaponInfo sf_menu_weapon_info_8010C38C[];
    extern uint8 sf_menu_item_counts_801462A7[12];
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern sint16 sf_menu_sprite_state_80145DAA;
    extern struct SfMoSprite44 *sf_menu_map_sprites_801464B4;
    extern char sf_menu_text_8013DF20[];
    extern void *sf_menu_tim_buffer_80146460;
    extern sint32 WeaponGetNextID(sint32 weapon);
    extern void StreamHogBlock(char *name, void *buffer, sint32 size, sint32 mode, void (*done)(void));
    extern void sf_menu_func_801432F8(void);
    struct SfMoMenuItem *item = sf_menu_objective_items_80145DAC;
    sint32 weapon = 1;
    sint32 i;

    do {
        item->count = 1;
        item->strings = &gUseMsgs[sf_menu_weapon_info_8010C38C[weapon].nameMsg_10];
        item->textIds = &sf_menu_objective_ids_80146408[weapon];
        item++;
    } while ((weapon = WeaponGetNextID(weapon)) != 1);
    sf_menu_item_counts_801462A7[7] = item - sf_menu_objective_items_80145DAC;
    if (sf_menu_sprite_page_80145DA8 != 6) {
        for (i = 0; i < 16; i++) {
            sf_menu_map_sprites_801464B4[i].h_0a = 0;
            sf_menu_map_sprites_801464B4[i].w_08 = 0;
        }
        sf_menu_sprite_page_80145DA8 = 6;
        sf_menu_sprite_state_80145DAA = 0;
        StreamHogBlock(sf_menu_text_8013DF20, sf_menu_tim_buffer_80146460, 0xF000, 0, sf_menu_func_801432F8);
    }
}

/* MENU 0x80145354; authored name; prototype func_8013EDC8 (menu state reset; retail differs in flags and counters). */
void sf_MenuResetState(void)
{
    extern uint16 MenuFlags;
    extern uint8 sf_menu_window_80145DA0;
    extern uint8 sf_menu_window_80145DA1;
    extern uint8 sf_menu_window_80145DA2;
    extern uint8 sf_menu_window_80145DA3;
    extern sint32 sf_menu_word_801463CC;
    extern sint32 sf_menu_word_801463D0;
    extern sint32 sf_menu_word_801464B0;
    extern uint16 sf_menu_objective_ids_80146408[36];
    extern sint32 sf_menu_current_8014629C;
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint8 sf_menu_stack_depth_801462A0;
    extern uint32 sf_menu_open_tick_8014628C;
    extern uint32 gSystemTick;

    MenuFlags = (MenuFlags & ~1) | 0x80;
    EGSDeviceControllerVibrate(2, 0, 0);
    SysStopXA();
    SysPauseSound(1);
    sf_menu_window_80145DA0 = 0xFF;
    sf_menu_window_80145DA1 = 0xFF;
    sf_menu_window_80145DA2 = 0xFF;
    sf_menu_window_80145DA3 = 0xFF;
    sf_menu_word_801463CC = 9;
    sf_menu_word_801463D0 = 9;
    sf_menu_word_801464B0 = 0;
    sf_menu_objective_ids_80146408[35] = 0xFFFF;
    sf_menu_current_8014629C = 0;
    sf_menu_cursor_80145DA4 = 0;
    sf_menu_stack_depth_801462A0 = 0;
    sf_menu_open_tick_8014628C = gSystemTick;
}

void sf_MenuPreviewSpeech(void)
{
    extern void SysPlayXA(sint32 track, void *source, sint32 queue);
    extern uint32 gSystemTick;
    extern sint32 sf_menu_word_801464B0;
    extern uint32 sf_menu_direction_input_state_8010C3B8;

    SysPauseSound(0);
    if ((uint32)sf_menu_word_801464B0 <= gSystemTick && !(uint8)SysSoundIsXAPlaying()) {
        SysStopSong(1, 0);
        SysPlayXA(166, 0, 0);
        sf_menu_word_801464B0 = (sint32)(gSystemTick + ((sf_menu_direction_input_state_8010C3B8 >> 26) & 31));
    }
}

void sf_MenuRefreshObjectiveSprites(void)
{
    extern sint16 sf_menu_sprite_state_80145DAA;
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern void StreamSynchronous(void);

    if (sf_menu_sprite_state_80145DAA == 0) {
        sf_menu_sprite_page_80145DA8 = -1;
        StreamSynchronous();
        if (sf_menu_sprite_state_80145DAA != 0)
            sf_menu_sprite_page_80145DA8 = 6;
    }
}

void sf_MenuTruncateTextItems(sint32 index)
{
    struct SfMoMenuItem { sint32 count; void *strings; uint16 *textIds; };
    extern void *sf_menu_items_801462A4;
    extern uint8 sf_menu_window_80145DA0;
    extern uint8 sf_menu_window_80145DA3;
    extern void TextRemoveWindowNow(sint32 window);
    extern void sf_menu_func_8014573C(sint32 count);
    sint32 remaining;

    while (index >= 0 && *((struct SfMoMenuItem *)sf_menu_items_801462A4)[index].textIds == 0xFFFF)
        --index;
    remaining = index + 1;
    while (index >= 0) {
        *((struct SfMoMenuItem *)sf_menu_items_801462A4)[index].textIds = 0xFFFF;
        --index;
    }
    TextRemoveWindowNow(sf_menu_window_80145DA0);
    TextRemoveWindowNow(sf_menu_window_80145DA3);
    sf_menu_func_8014573C(remaining);
}

void sf_MenuInitializeVolumeBoxes(void)
{
    struct SfMoBox120 { uint8 storage[120]; };
    struct SfMoMenuItem;
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern struct SfMoBox120 *sf_menu_boxes_80146460;
    extern struct SfMoMenuItem sf_menu_stereo_option;
    extern sint32 SysSoundGetMasterVolume(sint32 channel);
    extern uint8 SysSoundGetStereoFlag(void);
    extern void sf_MenuBuildSliderBox(void *object, sint32 y, sint32 width, sint32 value);
    extern void sf_menu_func_8013F298(struct SfMoMenuItem *item, sint32 value, sint32 mode);
    sint32 channel;

    if (sf_menu_sprite_page_80145DA8 == 6)
        sf_menu_sprite_page_80145DA8 = -1;
    for (channel = 0; channel < 3; channel++) {
        sint32 volume = SysSoundGetMasterVolume(channel);
        sf_MenuBuildSliderBox(&sf_menu_boxes_80146460[channel], (channel * 16) + SF_MENU_VOLUME_BOX_Y, 128, volume);
    }
    sf_menu_func_8013F298(&sf_menu_stereo_option, SysSoundGetStereoFlag(), 0);
}

void sf_MenuColorToggleText(void *item, sint32 enabled, sint32 frame)
{
    struct SfMoMenuItem { sint32 count; void *strings; uint16 *textIds; };
    extern sint16 *TextStringRect(uint16 text, sint32 all);
    struct SfMoMenuItem *text = item;

    if (frame) {
        uint16 selected;
        if (enabled) {
            TextSetStringIntensity(text->textIds[1], 140, 240, 140);
            TextSetStringIntensity(text->textIds[2], 160, 90, 90);
            selected = text->textIds[1];
        } else {
            TextSetStringIntensity(text->textIds[1], 90, 160, 90);
            TextSetStringIntensity(text->textIds[2], 240, 140, 140);
            selected = text->textIds[2];
        }
        sf_MenuDrawFrame((uint32)(uintptr_t)TextStringRect(selected, 0));
    } else if (enabled) {
        TextSetStringIntensity(text->textIds[1], 90, 160, 90);
        TextSetStringIntensity(text->textIds[2], 100, 60, 60);
    } else {
        TextSetStringIntensity(text->textIds[1], 60, 100, 60);
        TextSetStringIntensity(text->textIds[2], 160, 90, 90);
    }
}

/* MENU 0x8014118C. Prototype func_8013AFC8 uses the cursor directly.
 * Retail restores all three channels from the signed high byte. */
void sf_MenuCloseBrightnessEditor(void)
{
    struct MenuBrightnessBox { uint32 line[6]; uint32 quad[12]; };
    extern struct MenuBrightnessBox *sf_menu_brightness_box_80146460;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    struct MenuBrightnessBox *box = sf_menu_brightness_box_80146460;
    uint32 *quad = box->quad;
    uint32 level;

    EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, box->line);
    EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, quad);
    level = ((const sint8 *)&gAmbientLight)[3];
    gAmbientLight = (level << 16) + (level << 8) + level;
}

/* MENU 0x801411F8. Counterpart of prototype func_8013B04C. Retail
 * removes one quad, restores six labels and adjusts the screen origin. */
void sf_MenuClosePositionEditor(void)
{
    extern uint32 *sf_menu_quad_8014648C;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern uint16 sf_menu_position_text_80146490[6];
    extern uint16 sf_menu_source_position_8011658C[];
    extern sint16 sf_menu_screen_origin_8012C7B0[];
    sint32 i;

    InterfaceSetMode(4);
    EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, sf_menu_quad_8014648C);
    for (i = 0; i < SF_MENU_MAIN_ENTRIES; i++)
        TextSetStringIntensity(sf_menu_position_text_80146490[i], 110, 130, 200);

    sf_menu_screen_origin_8012C7B0[0] -= sf_menu_source_position_8011658C[0] - MenuPositionX;
    sf_menu_screen_origin_8012C7B0[1] -= sf_menu_source_position_8011658C[1] - MenuPositionY;
    sf_menu_source_position_8011658C[0] = MenuPositionX;
    sf_menu_source_position_8011658C[1] = MenuPositionY;
    MenuFlags &= ~1;
}

/* MENU 0x80144AF0. Prototype func_8013E480. Save the previous
 * brightness in the high byte so exiting without accepting restores it. */
void sf_MenuOpenBrightnessEditor(void)
{
    struct MenuBrightnessBox { uint32 line[6]; uint32 quad[12]; };
    extern struct MenuBrightnessBox *sf_menu_brightness_box_80146460;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern uint16 *sf_menu_brightness_label_80145E98;
    extern sint32 sf_menu_cursor_80145DA4;
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern void sf_MenuMoveSubmenuCursor(sint32 cursor);
    extern void sf_menu_func_8013E9A8(sint32 first, sint32 second);
    struct MenuBrightnessBox *box = sf_menu_brightness_box_80146460;
    uint32 *quad;
    uint32 level;

    sf_MenuMoveSubmenuCursor(0);
    sf_menu_func_8013E9A8(2, 5);
    sf_menu_sprite_page_80145DA8 = -1;
    level = gAmbientLight;
    sf_menu_cursor_80145DA4 = level & 0xFF;
    gAmbientLight = level << 24;
    EGSDisplayBuildLineF((uint32)(uintptr_t)box->line, 0xFF5C00, 0, 0);
    quad = box->quad;
    EGSDisplayBuildPoly4G((uint32)(uintptr_t)quad, 0x5A1E1E,
                         0xFFABFF77, 0xFFAB0017, 0x0041FF77, 0x00410017, 0x5A1E1E, 0, 0);
    box->line[1] = 1;
    quad[1] = 2;
    EGSDisplayAddPoly(sf_menu_gInterfaceWindow_80116998, box->line);
    EGSDisplayAddPoly(sf_menu_gInterfaceWindow_80116998, quad);
    TextSetStringIntensity(*sf_menu_brightness_label_80145E98, 180, 180, 240);
}

void sf_MenuOpenPositionEditor(void)
{
    struct SfMoPoly36 { uint32 tag; uint8 bytes[11]; uint8 code; uint8 other[20]; };
    extern struct SfMoPoly36 *sf_menu_quad_8014648C;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern uint16 sf_menu_position_text_80146490[6];
    extern char *sf_menu_position_title_80145D88;
    extern void *sf_menu_strings_80146454;
    extern uint16 sf_menu_position_title_id_8014644E;
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);
    extern uint16 TextAddPersistentString(char *str, void *sprites, sint16 x, sint16 y);
    extern void TextSetStringJustification(sint32 text, sint32 justification);
    extern sint16 *TextStringRect(uint16 text, sint32 all);
    uint16 title;
    sint16 *rect;
    sint32 i;

    InterfaceSetMode(1);
    sf_menu_func_8013E9A8(9, 9);
    for (i = 0; i < SF_MENU_MAIN_ENTRIES; i++)
        TextSetStringIntensity(sf_menu_position_text_80146490[i], 0, 0, 0);
    title = TextAddPersistentString(sf_menu_position_title_80145D88, sf_menu_strings_80146454, 0, 0);
    TextSetStringJustification(title, 0);
    TextSetStringIntensity(title, 130, 160, 200);
    rect = TextStringRect(title, 0);
    EGSDisplayBuildPoly4F((uint32)(uintptr_t)sf_menu_quad_8014648C, 0,
                         ((rect[0] - 5) & 0xFFFF) | ((uint32)(rect[1] - 4) << 16),
                         ((rect[0] + rect[2] + 5) & 0xFFFF) | ((uint32)(rect[1] - 4) << 16),
                         ((rect[0] - 5) & 0xFFFF) | ((uint32)(rect[1] + rect[3] + 4) << 16),
                         ((rect[0] + rect[2] + 5) & 0xFFFF) | ((uint32)(rect[1] + rect[3] + 4) << 16));
    sf_menu_quad_8014648C->code |= 2;
    EGSDisplayAddPoly(sf_menu_gInterfaceWindow_80116998, &sf_menu_quad_8014648C->tag);
    sf_menu_position_title_id_8014644E = title;
    MenuPositionX = MenuSourceX;
    MenuPositionY = MenuSourceY;
    MenuFlags |= 1;
}

/* MENU 0x8013FD44. Prototype func_80139CE4 sets all three channels here.
 * Retail saves just the high byte for the exit callback. */
void sf_MenuAcceptBrightness(void)
{
    extern sint32 sf_menu_cursor_80145DA4;
    extern void sf_MenuPopMenu(void);

    gAmbientLight = (uint32)sf_menu_cursor_80145DA4 << 24;
    sf_MenuPopMenu();
}

void sf_MenuMoveBrightnessCursor(sint32 cursor)
{
    struct SfMoLine { uint32 header[4]; uint32 left, right; };
    extern struct SfMoLine *sf_menu_brightness_line_80146460;
    extern sint32 sf_menu_cursor_80145DA4;
    extern sint16 SysPlaySong(sint32 type, sint32 song, sint32 source, sint32 position);
    struct SfMoLine *line = sf_menu_brightness_line_80146460;
    uint32 y;

    if ((uint32)cursor < 31) {
        SysPlaySong(5, 2, 0, 0);
        sf_menu_cursor_80145DA4 = cursor;
        y = (uint32)(cursor * 5 - 85) << 16;
        line->left = y | 0xFF6F;
        line->right = y | 31;
    }
}

void sf_MenuPreviewPositionalSound(void)
{
    struct SoundPosition { sint32 coords[4]; };
    struct SoundActor { uint8 before[12]; struct SoundPosition *position; };
    extern sint16 SysPlaySong(sint32 type, sint32 song, sint32 source, sint32 position);
    extern uint32 gSystemTick;
    extern sint32 sf_menu_word_801464B0;
    extern uint32 sf_menu_direction_input_state_8010C3B8;
    struct SoundPosition position;

    SysPauseSound(0);
    if ((uint32)sf_menu_word_801464B0 <= gSystemTick) {
        position = *((struct SoundActor *)gObjPlayer)->position;
        SysPlaySong(1, 0, 0, (sint32)(uintptr_t)&position);
        sf_menu_word_801464B0 = (sint32)(gSystemTick + ((sf_menu_direction_input_state_8010C3B8 >> 26) & 31));
    }
    if ((uint8)SysSoundIsXAPlaying())
        SysStopXA();
}

sint32 sf_MenuAdjustAudioOption(sint32 delta)
{
    struct SfMoMenuItem { sint32 count; void *strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoMenuItem sf_menu_audio_options_80146028[8];
    extern void sf_MenuVolumeChange(sint32 delta);
    extern void sf_MenuStopAudio(void);
    extern void sf_MenuPreviewPositionalSound(void);
    extern void sf_MenuPreviewSpeech(void);
    extern void sf_MenuColorToggleText(void *item, sint32 enabled, sint32 frame);
    extern sint16 SysPlaySong(sint32 type, sint32 song, sint32 source, sint32 position);
    extern void SysSoundSetStereoFlag(uint8 stereo);
    struct SfMoMenuItem *item = &sf_menu_audio_options_80146028[sf_menu_cursor_80145DA4];

    switch (sf_menu_cursor_80145DA4) {
    case 4:
        sf_MenuVolumeChange(delta);
        sf_MenuPreviewPositionalSound();
        return 1;
    case 5:
        sf_MenuVolumeChange(delta);
        sf_MenuStopAudio();
        return 1;
    case 6:
        sf_MenuVolumeChange(delta);
        sf_MenuPreviewSpeech();
        return 1;
    case 7:
        SysPlaySong(5, 2, 0, 0);
        delta = (uint32)delta >> 31;
        SysSoundSetStereoFlag(delta);
        sf_MenuColorToggleText(item, delta, 1);
        return 1;
    default:
        return 0;
    }
}

/* MENU 0x801419F4; authored name; prototype func_8013B780 (volume change for the sound page). */
void sf_MenuMoveSubmenuCursor(sint32 cursor)
{
    struct MenuTextItem { sint32 count; void *strings; uint16 *textIds; };
    extern sint32 sf_menu_current_8014629C;
    extern sint32 sf_menu_cursor_80145DA4;
    extern void (*sf_menu_handlers_8013DD44[])(sint32);
    extern uint8 sf_menu_submenu_counts_801462A8[];
    extern void *sf_menu_items_801462A4;
    extern uint32 sf_menu_wait_80146290;
    extern uint32 gSystemTick;
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);
    extern sint16 *TextStringRect(uint16 text, sint32 all);
    struct MenuTextItem *item;
    uint16 text;

    SysPlaySong(5, 2, 0, 0);
    if (sf_menu_handlers_8013DD44[sf_menu_current_8014629C] == sf_MenuMoveSubmenuCursor)
        sf_menu_func_8013E9A8(0, 4);
    if (gSystemTick >= sf_menu_wait_80146290 &&
        sf_menu_cursor_80145DA4 < sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C]) {
        sint32 offset = sf_menu_cursor_80145DA4 * (sint32)sizeof(struct MenuTextItem);
        const uint8 *base = sf_menu_items_801462A4;
        const struct MenuTextItem *previous = (const struct MenuTextItem *)(base + offset);
        text = *previous->textIds;
        if (text != 0xFFFF)
            TextSetStringIntensity(text, 110, 130, 200);
    }
    if (cursor != 127) {
        if (cursor < 0)
            cursor = sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C] - 1;
        else if (cursor >= sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C])
            cursor = 0;
        sf_menu_cursor_80145DA4 = cursor;
        if (gSystemTick >= sf_menu_wait_80146290) {
            item = &((struct MenuTextItem *)sf_menu_items_801462A4)[cursor];
            text = *item->textIds;
            if (text != 0xFFFF) {
                sf_MenuDrawFrame((uint32)(uintptr_t)TextStringRect(text, 0));
                TextSetStringIntensity(*item->textIds, 180, 180, 240);
            } else {
                sf_MenuTruncateTextItems(cursor);
            }
        }
    }
}

/* MENU 0x801402CC. Prototype func_8013A220. The map supplies paired
 * rows. Skip single-label headings when moving through a mixed list.
 * A request of 0x7F clears the old highlight without selecting a row. */
void sf_MenuMovePairedItemCursor(sint32 cursor)
{
    struct MenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern sint32 sf_menu_current_8014629C;
    extern uint8 sf_menu_submenu_counts_801462A8[];
    extern void *sf_menu_items_801462A4;
    extern struct MenuItem sf_menu_objective_items_80145DAC[13];
    extern const char sf_menu_heading_file_8013DD84[];
    extern sint16 SysPlaySong(sint32 type, sint32 song, sint32 source, sint32 position);
    extern void sf_menu_func_8013E9A8(sint32 first, sint32 second);
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    extern void EGSDebugAssert(uint8 halt, const char *message, const char *file, sint32 line);
    extern sint16 *TextStringRect(uint16 text, sint32 all);
    extern void sf_MenuTruncateTextItems(sint32 index);
    sint32 dir = cursor - sf_menu_cursor_80145DA4;
    struct MenuItem *item;

    if (sf_menu_current_8014629C != 0) {
        SysPlaySong(5, 2, 0, 0);
        sf_menu_func_8013E9A8(4, 9);
    }
    if (dir != 0) {
        if (sf_menu_cursor_80145DA4 < sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C]) {
            item = &((struct MenuItem *)sf_menu_items_801462A4)[sf_menu_cursor_80145DA4];
            if (item->textIds[0] != 0xFFFF)
                TextSetStringIntensity(item->textIds[0], 110, 130, 200);
            if (item->textIds[1] != 0xFFFF)
                TextSetStringIntensity(item->textIds[1], 110, 130, 200);
        }
    } else {
        dir = 1;
    }
    if (cursor == 0x7F)
        return;
    if (cursor < 0)
        cursor = sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C] - 1;
    else if (cursor >= sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C])
        cursor = 0;
    if (sf_menu_objective_items_80145DAC[cursor].count == 1) {
        do {
            cursor += dir;
            if (cursor <= 0)
                cursor = sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C] - 1;
            else if (cursor >= sf_menu_submenu_counts_801462A8[sf_menu_current_8014629C])
                cursor = 0;
        } while (sf_menu_objective_items_80145DAC[cursor].count == 1);
    }
    item = &((struct MenuItem *)sf_menu_items_801462A4)[cursor];
    sf_menu_cursor_80145DA4 = cursor;
    if (item->textIds[0] != 0xFFFF) {
        if (item->textIds[1] == 0xFFFF)
            EGSDebugAssert(1, 0, sf_menu_heading_file_8013DD84, SF_MENU_LINE_PAIRED_CURSOR);
        sf_MenuDrawFrame((uint32)(uintptr_t)TextStringRect(item->textIds[1], 0));
        TextSetStringIntensity(item->textIds[0], 180, 180, 240);
        TextSetStringIntensity(item->textIds[1], 180, 180, 240);
    } else {
        sf_MenuTruncateTextItems(cursor);
    }
}

/* MENU 0x8014057C. Authored name, Nov 11 prototype MENU counterpart at 0x8013A4F8.
 * Retail reserves objective zero for the return from the first page. */
void sf_MenuSelectBriefingObjective(sint32 cursor)
{
    struct SfMoBriefing {
        char *lines[3];
        sint32 count;
        char **objectives;
    };
    struct SfMoMenuItem {
        sint32 count;
        char **strings;
        uint16 *textIds;
    };
    extern struct SfMoBriefing *sf_menu_gBriefings_801168D4;
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint32 sf_menu_wait_80146290;
    extern uint32 gSystemTick;
    extern uint8 sf_menu_item_counts_801462A7[13];
    extern struct SfMoMenuItem sf_menu_objective_items_80145DAC[13];
    extern void sf_MenuPopMenu(void);
    extern void sf_menu_func_8013E9A8(sint32 row, sint32 menu);
    extern void TextRemoveString(uint16 id);
    char **objectives;
    sint32 row, menu;
    sint32 lastItem;

    if (cursor >= sf_menu_gBriefings_801168D4->count - 1)
        return;
    if (sf_menu_wait_80146290 >= gSystemTick)
        return;

    if (cursor < 0) {
        cursor = -1;
        sf_MenuPopMenu();
    } else {
        sf_menu_cursor_80145DA4 = cursor;
    }

    lastItem = sf_menu_item_counts_801462A7[12] - 1;
    TextRemoveString(*sf_menu_objective_items_80145DAC[lastItem].textIds);
    sf_menu_item_counts_801462A7[12] = 1;
    if (cursor + 2 == sf_menu_gBriefings_801168D4->count) {
        row = 4;
        menu = 9;
    } else if (cursor <= 0) {
        row = 1;
        menu = 6;
    } else {
        row = 1;
        menu = 4;
    }
    sf_menu_func_8013E9A8(row, menu);
    sf_menu_wait_80146290 = gSystemTick + 10;
    objectives = sf_menu_gBriefings_801168D4->objectives;
    sf_menu_objective_items_80145DAC[0].strings = &objectives[cursor + 1];
    SysPlaySong(5, 2, 0, 0);
}

void sf_MenuSetListCursor(sint32 cursor)
{
    extern sint32 sf_menu_item_count_80146278;
    extern uint32 sf_menu_context_80146284;
    extern uint16 *sf_menu_text_ids_80146280;
    extern sint32 sf_menu_cursor_80145DA4;
    extern void MenuSetScaledFrameBounds(sint32 left, sint32 top, sint32 right, sint32 bottom);
    extern sint16 *TextStringRect(uint16 text, sint32 all);
    uint16 *ids;

    if (sf_menu_context_80146284 < 2) {
        MenuSetScaledFrameBounds(0, 0, 0, 0);
    } else {
        sint32 count;

        SysPlaySong(5, 2, 0, 0);
        count = sf_menu_item_count_80146278;
        ids = sf_menu_text_ids_80146280;
        if (cursor >= count)
            cursor = 0;
        else if (cursor < 0)
            cursor = count - 1;
        TextSetStringIntensity(ids[sf_menu_cursor_80145DA4], 110, 130, 200);
        sf_menu_cursor_80145DA4 = cursor;
        TextSetStringIntensity(ids[cursor], 180, 180, 240);
        sf_MenuDrawFrame((uint32)(uintptr_t)TextStringRect(ids[sf_menu_cursor_80145DA4], 0));
    }
}

/* MENU 0x8013F7A0. Prototype func_80139738. Retail separates the two
 * zoom entries from the objective updates and shifts the last options. */
void sf_MenuSelectDebugOption(void)
{
    struct MenuObjectives {
        uint32 reserved[4];
        uint32 completed, field14, field18, field1C, field20, field24;
    };
    struct MenuHealth { uint8 reserved[6]; sint16 armor, health; };
    struct MenuState { uint32 flags[2]; uint8 active; };
    struct MenuPlayer {
        sint16 reserved, id;
        uint8 opaque04[12];
        struct MenuState *state;
        uint32 opaque14;
        struct MenuHealth *health;
    };
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint8 sf_menu_level_count_801462AA;
    extern struct MenuObjectives *gObjectives;
    extern uint8 gMissionFailed;
    extern sint32 gPlayerOffset;
    extern void sf_MenuPushMenu(sint32 menu);
    extern sint32 LevelStartZoom(sint32 index);
    extern void CASReset(sint32 index);
    extern void WeaponUnlimitedAmmo(void);
    extern sint32 sub_80017698(uint8 force);
    struct MenuPlayer *player;

    switch (sf_menu_cursor_80145DA4) {
    case 0:
        sf_menu_level_count_801462AA = 20;
        sf_MenuPushMenu(2);
        break;
    case 1:
        LevelStartZoom(0);
        sf_sub_80145418();
        break;
    case 2:
        LevelStartZoom(1);
        sf_sub_80145418();
        break;
    case 3:
        gObjectives->completed = gObjectives->field18 = gObjectives->field1C = 255;
        gObjectives->field14 = gMissionFailed = 0;
        gObjectives->field24 = 255;
        gObjectives->field20 = 0;
        sf_sub_80145418();
        break;
    case 6:
        player = SF_DRAFT_PTR(struct MenuPlayer, SF_CAS_OBJECT_STATE(gPlayerOffset));
        player->health->health = 150;
        player->health->armor = 600;
        if (player->state->active == 6)
            CASReset(player->id);
        sf_sub_80145418();
        break;
    case 8:
        WeaponUnlimitedAmmo();
        /* fall through */
    case 5:
        sf_sub_80145418();
        break;
    case 12:
        sf_sub_80145418();
        sub_80017698(1);
        break;
    }
}

/* MENU 0x8013F948. Retail expands the prototype func_801399C4 callback
 * to 11 switch destinations. The four unused choices return immediately. */
void sf_MenuOpenLevelOption(void)
{
    extern sint32 sf_menu_cursor_80145DA4;
    extern char *sf_menu_text_80145D60;
    extern char *sf_menu_text_80145D64;
    extern char *sf_menu_text_80145D68;
    extern uint8 sf_menu_level_count_801462AA;
    extern void sf_MenuShowMessage(char *msg, uint32 type, sint32 cursor, void (*done)(sint32 yes));
    extern void sf_MenuPushMenu(sint32 menu);
    extern uint32 SaveGetHighestLevel(void);

    switch (sf_menu_cursor_80145DA4) {
    case 0:
        sf_MenuShowMessage(sf_menu_text_80145D64, 2, 0, sf_MenuReturnToLevelStart);
        break;
    case 1:
        sf_MenuShowMessage(sf_menu_text_80145D68, 2, 0, sf_MenuRestartLevel);
        break;
    case 3:
        sf_MenuShowMessage(sf_menu_text_80145D60, 2, 0, sf_MenuHaltGame);
        break;
    case 2:
        sf_menu_level_count_801462AA = SaveGetHighestLevel() + 1;
        sf_MenuPushMenu(2);
        break;
    case 10:
        sf_MenuPushMenu(4);
        break;
    case 8:
        sf_MenuPushMenu(8);
        break;
    case 9:
        sf_MenuPushMenu(12);
        sf_sub_8013EB30(0, 0, 0, 0);
        break;
    }
}

void sf_MenuStartSelectedLevel(void)
{
    extern sint32 sf_menu_cursor_80145DA4;
    extern void sf_MenuClose(void);
    extern void WeaponRemove(sint32 weapon);
    extern void sf_menu_reinit_player_at_entry(void);
    sint32 weapon;

    sf_MenuClose();
    SysChangeLevel(sf_menu_cursor_80145DA4);
    InterfaceSetMode(0);
    for (weapon = 0; weapon < 26; weapon++)
        WeaponRemove(weapon);
    sf_menu_reinit_player_at_entry();
}

void sf_MenuVolumeChange(sint32 delta)
{
    struct SfMoBox120 { uint8 opaque00[120]; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoBox120 *sf_menu_boxes_80146460;
    extern sint32 SysSoundGetMasterVolume(sint32 channel);
    extern void SysSoundSetMasterVolume(sint32 channel, sint16 volume);
    extern void MenuSetBoxWidth(struct SfMoBox120 *box, sint32 value);
    sint32 channel = sf_menu_cursor_80145DA4 - 4;
    sint16 vol = SysSoundGetMasterVolume(channel) + delta;

    if (vol < 0) {
        vol = 0;
    }
    if (vol >= 0x80) {
        vol = 0x7F;
    }
    SysSoundSetMasterVolume(channel, vol);
    MenuSetBoxWidth(&sf_menu_boxes_80146460[channel], vol);
}

/* MENU 0x80140FC4; authored name; prototype func_8013AE30 (reset the three volume boxes). */
void sf_MenuResetVolumeBoxes(void)
{
    struct SfMoBox120 { uint8 opaque00[120]; };
    extern struct SfMoBox120 *sf_menu_boxes_80146460;
    extern void sf_menu_func_8013F670(struct SfMoBox120 *box);
    sint32 i;

    for (i = 0; i < 3; i++) {
        sf_menu_func_8013F670(&sf_menu_boxes_80146460[i]);
    }
}

/* MENU 0x8013F714; authored name; prototype func_801396B4 (main page select). */
void sf_MenuMainSelect(void)
{
    struct SfMoSprite44 { uint8 opaque00[8]; uint16 w_08; uint8 opaque0a[34]; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoSprite44 *sf_menu_map_sprites_801464B4;
    extern uint8 sf_menu_ids_80146294[8];
    extern void MenuPushMenu(sint32 menu);
    sint32 cursor = sf_menu_cursor_80145DA4;

    if (cursor != SF_MENU_ENTRY(1) && cursor != SF_MENU_ENTRY(2) && (cursor != 0 || sf_menu_map_sprites_801464B4->w_08)) {
        MenuPushMenu(sf_menu_ids_80146294[cursor]);
    }
}

/* MENU 0x8013FA58. Retail shares this check between the two selection
 * callbacks. Prototype func_80139A50 only tests cas->active against 8.
 * Keep the redundant comparison that survived the retail mode checks. */
uint8 sf_MenuPlayerReady(void)
{
    struct MenuPlayerState {
        uint32 flags;
        uint32 movementFlags;
        uint8 active;
    };
    struct MenuPlayer {
        uint8 reserved[16];
        uint32 state;
    };
#ifdef SF_PS1_MATCHING
    const struct MenuPlayer *player = (const struct MenuPlayer *)gObjPlayer;
#else
    const struct MenuPlayer *player = SF_DRAFT_PTR(struct MenuPlayer, *SF_DRAFT_PTR(uint32, 0x80116B9Cu));
#endif
    const struct MenuPlayerState *state = SF_DRAFT_PTR(struct MenuPlayerState, player->state);
    uint8 active = state->active;

    if (active == 1 || active == 2) {
        if (active != 8 && !(state->flags & 0x3800)) {
            if (!(state->movementFlags & 0x80))
                return 1;
        }
    }
    return 0;
}

/* MENU 0x8013FAC0; authored name; prototype func_80139A50 (weapon select confirmed). */
void sf_MenuWeaponSelectConfirm(sint32 yes)
{
    struct SfMoMenuStack { uint8 menu; uint8 cursor; };
    struct SfMoSprite44 { uint8 opaque00[40]; sint32 shown_28; };
    extern struct SfMoMenuStack sf_menu_stack_8014649C[8];
    extern uint8 sf_menu_stack_depth_801462A0;
    extern struct SfMoSprite44 *sf_menu_map_sprites_801464B4;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern char *sf_menu_text_80145D58;
    extern uint8 sf_MenuPlayerReady(void);
    extern sint32 WeaponGetNextID(sint32 weapon);
    extern void sub_80145418(void);
    extern void WeaponSelect(uint8 *player, sint32 weapon, sint32 mode);
    extern void MenuShowMessage(char *msg, uint32 type, sint32 cursor, void (*done)(sint32 yes));
    sint32 n = sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].cursor;
    sint32 weapon = 1;

    (void)yes;
    if (sf_MenuPlayerReady()) {
        if (sf_menu_map_sprites_801464B4[n].shown_28 != 0) {
            EGSDisplayDeleteSprite(sf_menu_gInterfaceWindow_80116998, (SfDisplaySprite *)&sf_menu_map_sprites_801464B4[n]);
        }
        for (n--; n != -1; n--) {
            weapon = WeaponGetNextID(weapon);
        }
        sub_80145418();
        WeaponSelect(gObjPlayer, weapon, 0);
    } else {
        MenuShowMessage(sf_menu_text_80145D58, 0, 0, 0);
    }
}

/* MENU 0x8013FBB8; authored name; prototype func_80139B54 (ask to select the weapon). */
void sf_MenuWeaponSelectAsk(void)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern char *sf_menu_strings_80146460;
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMoMenuItem sf_menu_objective_items_80145DAC[16];
    extern uint16 sf_menu_objective_ids_80146408[36];
    extern void StreamSynchronous(void);
    extern void MenuShowMessage(char *msg, uint32 type, sint32 cursor, void (*done)(sint32 yes));
    extern void MenuWeaponSelectConfirm(sint32 yes);
    extern uint8 sf_MenuPlayerReady(void);
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);
    sint32 i;

    for (i = 0; i < 26; i++) {
        do {
            if (((char **)sf_menu_strings_80146460)[i] < sf_menu_strings_80146460 || ((char **)sf_menu_strings_80146460)[i] > sf_menu_strings_80146460 + 0xF000) {
                StreamSynchronous();
            }
        } while (0);
    }
    MenuShowMessage(((char **)sf_menu_strings_80146460)[sf_menu_objective_items_80145DAC[sf_menu_cursor_80145DA4].textIds - sf_menu_objective_ids_80146408], 1, 0, MenuWeaponSelectConfirm);
    if (sf_MenuPlayerReady()) {
        sf_menu_func_8013E9A8(3, 4);
    } else {
        sf_menu_func_8013E9A8(4, 9);
    }
}

/* MENU 0x80145ACC; prototype MAP name MenuExecute. */
void sf_MenuExecute(void)
{
    extern uint32 gSystemTick;
    extern uint32 sf_menu_open_tick_8014628C;
    extern sint32 gPacketAreaMallocSize;
    extern uint32 sf_menu_wait_80146290;
    extern sint32 sf_menu_current_8014629C;
    extern sint32 sf_menu_word_8014647C;
    extern sint32 sf_menu_word_80146480;
    extern void MenuResetState(void);
    extern void sf_menu_func_80144F1C(void);
    extern void sf_menu_func_8014573C(sint32 a);
    extern void sf_menu_func_8013E664(void);
    extern void sf_menu_func_80144C18(void);
    extern void sf_menu_func_80142950(void);
    extern void TextUpdate(void);
    extern void InterfaceAnimate(void);

    if (gSystemTick < sf_menu_open_tick_8014628C) {
        MenuResetState();
        if (gPacketAreaMallocSize != 0) {
            InterfaceSetMode(0);
        }
    }
    if (gPacketAreaMallocSize == 0) {
        InterfaceSetMode(4);
        sf_menu_func_80144F1C();
        sf_menu_wait_80146290 = gSystemTick;
    }
    if (gSystemTick == sf_menu_wait_80146290) {
        sf_menu_func_8014573C(-1);
    }
    if (gSystemTick >= sf_menu_open_tick_8014628C) {
        if (sf_menu_current_8014629C == 7) {
            sf_menu_func_8013E664();
        }
        if (sf_menu_word_8014647C != 0 || sf_menu_word_80146480 != 0) {
            sf_menu_func_80144C18();
        }
        sf_menu_func_80142950();
        TextUpdate();
        InterfaceAnimate();
    }
}

/* MENU 0x80141014; authored name; prototype func_8013AE8C (remove weapon page sprites and polys; retail waits for the sprite stream first). */
void sf_MenuWeaponsRemove(void)
{
    struct SfMoSprite44 { uint8 opaque00[40]; sint32 shown_28; };
    struct SfMoPoly36 { sint32 data_00; uint8 opaque04[32]; };
    struct SfMoPolyPair { struct SfMoPoly36 q[2]; };
    extern sint16 sf_menu_sprite_state_80145DAA;
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern struct SfMoSprite44 *sf_menu_map_sprites_801464B4;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern struct SfMoPoly36 *sf_menu_polys_80146484;
    extern struct SfMoPolyPair *sf_menu_poly_pairs_80146488;
    extern uint16 sf_menu_objective_ids_80146408[36];
    extern void StreamSynchronous(void);
    extern void TextRemoveString(uint16 id);
    sint32 i;

    if (sf_menu_sprite_state_80145DAA == 0) {
        sf_menu_sprite_page_80145DA8 = -1;
        StreamSynchronous();
        if (sf_menu_sprite_state_80145DAA != 0) {
            sf_menu_sprite_page_80145DA8 = 7;
        }
    }
    for (i = 0; i < 16; i++) {
        if (sf_menu_map_sprites_801464B4[i].shown_28 != 0) {
            EGSDisplayDeleteSprite(sf_menu_gInterfaceWindow_80116998, (SfDisplaySprite *)&sf_menu_map_sprites_801464B4[i]);
        }
    }
    if (sf_menu_polys_80146484->data_00 != 0) {
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)&sf_menu_polys_80146484[0]);
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)&sf_menu_polys_80146484[1]);
    }
    for (i = 0; i < 8; i++) {
        if (sf_menu_poly_pairs_80146488[i].q[0].data_00 != 0) {
            EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)&sf_menu_poly_pairs_80146488[i].q[0]);
            EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)&sf_menu_poly_pairs_80146488[i].q[1]);
        }
    }
    if (sf_menu_objective_ids_80146408[35] != 0xFFFF) {
        TextRemoveString(sf_menu_objective_ids_80146408[35]);
        sf_menu_objective_ids_80146408[35] = 0xFFFF;
    }
}

/* MENU 0x80145418; authored name; prototype func_8013EE78 (close the menu). */
#if defined(SF_VERSION_NTSC_J)
/* MENU 0x8013E60C in Japan; authored name. Other releases do this inside MenuClose. */
void sf_MenuRemoveObjectiveText(uint16 id)
{
    extern char sf_menu_text_8013D634[];
    extern uint16 TextReplaceString(uint16 id, char *text);
    extern void TextRemoveString(uint16 id);

    TextRemoveString(TextReplaceString(id, sf_menu_text_8013D634));
}
#endif

void sf_MenuClose(void)
{
    struct SfMoPoly36 { uint8 opaque00[36]; };
    struct SfMoLine24 { uint8 opaque00[24]; };
    extern uint16 sf_menu_objective_ids_80146408[36];
    extern char sf_menu_text_8013D634[];
    extern uint8 sf_menu_window_80145DA0;
    extern uint8 sf_menu_window_80145DA1;
    extern uint8 sf_menu_window_80145DA2;
    extern uint8 sf_menu_window_80145DA3;
    extern uint32 gSystemTick;
    extern uint32 sf_menu_wait_80146290;
    extern sint32 sf_menu_current_8014629C;
    extern void (*sf_menu_exit_handlers_80146388[13])(void);
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint8 sf_menu_ids_80146294[8];
    extern struct SfMoPoly36 *gMenuPolys;
    extern struct SfMoPoly36 *sf_menu_quad_8014648C;
    extern struct SfMoLine24 *gMenuLines;
    extern SfDisplayView *sf_menu_gInterfaceWindow_80116998;
    extern sint32 sf_menu_open_tick_8014628C;
    extern void *sf_menu_strings_80146454;
    extern SfClearRect sf_menu_vram_rect_8013DCA4;
    extern uint32 *sf_menu_vram_save_80146464;
    extern uint16 sf_menu_level_80130C88;
    extern sint16 sf_menu_sprite_page_80145DA8;
    extern uint32 sf_menu_file_8014645C;
    extern uint16 MenuFlags;
    extern void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    extern uint16 TextReplaceString(uint16 id, char *text);
    extern void TextRemoveString(uint16 id);
    extern void TextRemoveWindowNow(sint32 window);
    extern void MenuWeaponsRemove(void);
    extern void TextActivateAllWindows(sint32 on);
    extern void InterfaceWeaponChange(void);
    extern void SysStatePop(void);
    extern void StreamVramPage(sint32 page, sint32 mode);
    extern void EGSDisplayFadeFull(void);
#if defined(SF_VERSION_NTSC_J)
    extern void MenuRemoveObjectiveText(uint16 id);
#endif
    extern void EGSDisplayFade(sint32 a, sint32 b, void *c);
    void (*leave)(void);
    struct SfMoPoly36 *quad;
    struct SfMoLine24 *line;

    SysPlaySong(5, 2, 0, 0);
    if (sf_menu_objective_ids_80146408[35] != 0xFFFF) {
#if defined(SF_VERSION_NTSC_J)
        MenuRemoveObjectiveText(sf_menu_objective_ids_80146408[35]);
#else
        TextRemoveString(TextReplaceString(sf_menu_objective_ids_80146408[35], sf_menu_text_8013D634));
#endif
        sf_menu_objective_ids_80146408[35] = 0xFFFF;
    }
    TextRemoveWindowNow(sf_menu_window_80145DA0);
    TextRemoveWindowNow(sf_menu_window_80145DA1);
    if (gSystemTick >= sf_menu_wait_80146290) {
        leave = sf_menu_exit_handlers_80146388[sf_menu_current_8014629C];
        if (leave != 0 || (sf_menu_current_8014629C == 0 && (leave = sf_menu_exit_handlers_80146388[sf_menu_ids_80146294[sf_menu_cursor_80145DA4]]) != 0)) {
            leave();
        }
    }
    for (quad = gMenuPolys; quad < gMenuPolys + 31; quad++) {
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)quad);
    }
    for (quad = sf_menu_quad_8014648C; quad < sf_menu_quad_8014648C + 1; quad++) {
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)quad);
    }
    for (line = gMenuLines; line < gMenuLines + SF_MENU_LINES; line++) {
        EGSDisplayDeletePoly(sf_menu_gInterfaceWindow_80116998, (uint32_t *)line);
    }
    TextRemoveWindowNow(sf_menu_window_80145DA2);
    TextRemoveWindowNow(sf_menu_window_80145DA3);
    MenuWeaponsRemove();
    sf_menu_open_tick_8014628C = -1;
    sf_menu_wait_80146290 = -1;
    sf_menu_strings_80146454 = 0;
    gMenuPolys = 0;
    gMenuLines = 0;
    TextActivateAllWindows(1);
    InterfaceSetMode(1);
    EGSDisplayPacketAreaFree();
    InterfaceWeaponChange();
    SysStatePop();
    DrawSync(0);
    LoadImage(&sf_menu_vram_rect_8013DCA4, sf_menu_vram_save_80146464);
    StreamVramPage(14, 0);
    StreamVramPage(15, 0);
    StreamVramPage(30, 0);
    if (sf_menu_level_80130C88 == 11 || sf_menu_level_80130C88 == 12) {
        StreamVramPage(31, 0);
    }
    sf_menu_sprite_page_80145DA8 = -1;
    EGSFileClose(&sf_menu_file_8014645C);
    MenuFlags = (MenuFlags | 1) & ~0x80;
    EGSDisplayFadeFull();
    EGSDisplayFade(-1, 30, 0);
}

/* MENU 0x80140058; authored name; prototype func_80139FFC (main page cursor move; retail has six items). */
void sf_MenuMainMoveCursor(sint32 cursor)
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    struct SfMoSprite44 { uint8 opaque00[8]; uint16 w_08; uint8 opaque0a[34]; };
    struct SfMoBriefing { char *lines_00[3]; sint32 count_0c; };
    struct SfMoLine24 { uint8 opaque00[12]; uint32 color_0c; uint8 opaque10[8]; };
    extern struct SfMoBriefing *gBriefings;
    extern struct SfMoSprite44 *sf_menu_map_sprites_801464B4;
    extern sint32 sf_menu_cursor_80145DA4;
    extern uint8 sf_menu_ids_80146294[8];
    extern void (*sf_menu_exit_handlers_80146388[13])(void);
    extern struct SfMoMenuItem sf_menu_main_items_80145E48[5];
    extern struct SfMoLine24 *gMenuLines;
    extern uint8 sf_menu_window_80145DA0;
    extern uint8 sf_menu_window_80145DA3;
    extern uint32 gSystemTick;
    extern uint32 sf_menu_wait_80146290;
    extern void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    extern void sf_menu_func_8013E9A8(sint32 a, sint32 b);
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    extern void TextRemoveWindow(uint8 window);
    extern void sf_menu_func_8013EB30(sint32 x, sint32 y, sint32 w, sint32 h);
    sint32 i;
    sint32 first = 0x70;
    sint32 row;
    struct SfMoLine24 *lines;

    SysPlaySong(5, 2, 0, 0);
    if (cursor < 0) {
        cursor = SF_MENU_MAIN_ENTRIES - 1;
    } else if ((uint32)cursor >= SF_MENU_MAIN_ENTRIES) {
        cursor = 0;
    }
    if (cursor == SF_MENU_ENTRY(1) || cursor == SF_MENU_ENTRY(2) || (cursor == 0 && !sf_menu_map_sprites_801464B4->w_08) ||
        (cursor == SF_MENU_ENTRY(3) && gBriefings->count_0c < 2)) {
        sf_menu_func_8013E9A8(6, 9);
    } else if (cursor == SF_MENU_ENTRY(3)) {
        sf_menu_func_8013E9A8(1, 6);
    } else {
        sf_menu_func_8013E9A8(0, 6);
    }
    if (cursor != sf_menu_cursor_80145DA4) {
        if (sf_menu_exit_handlers_80146388[sf_menu_ids_80146294[sf_menu_cursor_80145DA4]] != 0) {
            sf_menu_exit_handlers_80146388[sf_menu_ids_80146294[sf_menu_cursor_80145DA4]]();
        }
        TextSetStringIntensity(sf_menu_main_items_80145E48[sf_menu_cursor_80145DA4].textIds[0], 110, 130, 200);
        row = sf_menu_cursor_80145DA4 * 4;
        lines = gMenuLines;
        for (i = 0; i < 4; i++) {
            lines[row + (first + i)].color_0c = 0x40C8826E;
        }
        sf_menu_cursor_80145DA4 = cursor;
        TextRemoveWindow(sf_menu_window_80145DA0);
        TextRemoveWindow(sf_menu_window_80145DA3);
        sf_menu_wait_80146290 = gSystemTick + 10;
    }
    TextSetStringIntensity(sf_menu_main_items_80145E48[sf_menu_cursor_80145DA4].textIds[0], 180, 180, 240);
    row = sf_menu_cursor_80145DA4 * 4;
    lines = gMenuLines;
    for (i = 0; i < 4; i++) {
        lines[row + (first + i)].color_0c = 0x40F0B4B4;
    }
    sf_menu_func_8013EB30(60, sf_menu_cursor_80145DA4 * 16 + 12, 100, 11);
}

/* MENU 0x8013F020; authored name; prototype counterpart func_80138EE4 (menu stack pop; retail calls the mode-0 handler only). */
void sf_MenuPopMenu(void)
{
    struct SfMoMenuStack { uint8 menu; uint8 cursor; };
    extern uint8 sf_menu_stack_depth_801462A0;
    extern struct SfMoMenuStack sf_menu_stack_8014649C[11];
    extern sint32 sf_menu_current_8014629C;
    extern sint32 sf_menu_cursor_80145DA4;
    extern void (*sf_menu_handlers_8013DD44[13])(sint32 delta);
    extern void iMenuVolumeMusicStop(void);
    extern void sf_menu_func_8013EC60(sint32 menu);
    extern void sf_menu_MenuClose(void);

    iMenuVolumeMusicStop();
    if (sf_menu_stack_depth_801462A0 != 0) {
        sf_menu_stack_depth_801462A0--;
        sf_menu_func_8013EC60(sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].menu);
        sf_menu_cursor_80145DA4 = sf_menu_stack_8014649C[sf_menu_stack_depth_801462A0].cursor;
        if (sf_menu_current_8014629C == 0) {
            sf_menu_handlers_8013DD44[sf_menu_current_8014629C](sf_menu_cursor_80145DA4);
        }
    } else {
        sf_menu_MenuClose();
    }
}

/* MENU 0x8013F558; authored name; prototype counterpart func_801393C4 (box highlight colours; retail colours differ). The host guest updates the same guest primitives. */
void sf_MenuBoxHighlight(uint32 object, sint32 selected)
{
#ifdef SF_PS1_MATCHING
    struct SfMoLine { uint8 opaque00[12]; uint8 r0; uint8 g0; uint8 b0; uint8 code; uint8 opaque10[8]; };
    struct SfMoQuad { uint8 opaque00[12]; uint8 r0; uint8 g0; uint8 b0; uint8 code; uint8 opaque10[20]; };
    struct SfMoBox { struct SfMoLine lines[2]; struct SfMoQuad quads[2]; };
#define SF_MO_SET_COLOR_CODE(p, c) (*(uint32 *)&(p)->r0 = (c))
#define SF_MO_SET_SEMI_TRANS(p, abe) ((abe) ? ((p)->code = (p)->code | 0x02) : ((p)->code = (p)->code & ~0x02))
    struct SfMoBox *box = (struct SfMoBox *)object;
    uint32 color = 0xC8826E;
    struct SfMoLine *line;
    sint32 trans;

    if (selected) {
        color = 0xF0B4B4;
    }
    line = box->lines;
    trans = selected == 0;
    SF_MO_SET_COLOR_CODE(line, color | 0x40000000);
    SF_MO_SET_SEMI_TRANS(line, trans);
    line++;
    SF_MO_SET_COLOR_CODE(line, color | 0x40000000);
    SF_MO_SET_SEMI_TRANS(line, 1);
    SF_MO_SET_SEMI_TRANS(&box->quads[0], 1);
    SF_MO_SET_COLOR_CODE(&box->quads[1], color | 0x28000000);
    SF_MO_SET_SEMI_TRANS(&box->quads[1], trans);
#undef SF_MO_SET_COLOR_CODE
#undef SF_MO_SET_SEMI_TRANS
#else
    /* Host build: the same colour/semi-transparency updates on the guest box (lines at +8, 24 bytes
     * each; quads at +0x38, 36 bytes each; colour word at +4 and code byte at +7 of each primitive). */
    uint32 color = selected ? 0xF0B4B4u : 0xC8826Eu;
    uint8 *code;

    *SF_DRAFT_PTR(uint32, object + 0xCu) = color | 0x40000000u;
    code = SF_DRAFT_PTR(uint8, object + 0xFu);
    *code = (uint8)(selected == 0 ? (*code | 2u) : (*code & ~2u));
    *SF_DRAFT_PTR(uint32, object + 0x24u) = color | 0x40000000u;
    code = SF_DRAFT_PTR(uint8, object + 0x27u);
    *code = (uint8)(*code | 2u);
    code = SF_DRAFT_PTR(uint8, object + 0x3Fu);
    *code = (uint8)(*code | 2u);
    *SF_DRAFT_PTR(uint32, object + 0x60u) = color | 0x28000000u;
    code = SF_DRAFT_PTR(uint8, object + 0x63u);
    *code = (uint8)(selected == 0 ? (*code | 2u) : (*code & ~2u));
#endif
}

/* MENU 0x80144594; authored name; prototype counterpart func_8013DEEC (briefing item list; retail uses the briefing objectives pointer). The host guest writes the same guest RAM. */
void sf_MenuBuildBriefingList(void)
{
#ifdef SF_PS1_MATCHING
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    struct SfMoBriefing { char *lines[3]; sint32 count_0c; char **objectives_10; };
    struct SfMoStrings { uint8 opaque00[40]; sint32 unk_28; };
    extern struct SfMoStrings *sf_menu_strings_80146454;
    extern struct SfMoMenuItem sf_menu_objective_items_80145DAC[13];
    extern uint16 sf_menu_objective_ids_80146408[32];
    extern struct SfMoBriefing *sf_menu_gBriefings_801168D4;
    extern uint8 sf_menu_item_counts_801462A7[13];
    struct SfMoMenuItem *items = sf_menu_objective_items_80145DAC;
    uint16 *ids;
    char **names;
    sint32 i;

    if (sf_menu_strings_80146454->unk_28 == 0) {
        sint32 one;

        i = 0;
        one = 1;
        ids = sf_menu_objective_ids_80146408;
        names = sf_menu_gBriefings_801168D4->lines;
        for (; i < 3; i++) {
            items[i].textIds = ids++;
            items[i].strings = names++;
            items[i].count = one;
        }
        items[3].count = 1;
        items[3].strings = sf_menu_gBriefings_801168D4->objectives_10;
        items[3].textIds = &sf_menu_objective_ids_80146408[3];
        sf_menu_item_counts_801462A7[12] = 4;
    }
#else
    /* Host build: the same item list on guest RAM (12-byte items at 0x80145DAC: count, strings, text
     * ids; text ids at 0x80146408; gBriefings 0x801168D4, objectives pointer at +0x10). */
    uint32 brief;
    uint32 item;
    sint32 i;

    if (*SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, 0x80146454u) + 0x28u) == 0) {
        brief = *SF_DRAFT_PTR(uint32, 0x801168D4u);
        for (i = 0; i < 3; i++) {
            item = 0x80145DACu + (uint32)i * 12u;
            *SF_DRAFT_PTR(uint32, item + 8u) = 0x80146408u + (uint32)i * 2u;
            *SF_DRAFT_PTR(uint32, item + 4u) = brief + (uint32)i * 4u;
            *SF_DRAFT_PTR(sint32, item) = 1;
        }
        *SF_DRAFT_PTR(sint32, 0x80145DACu + 36u) = 1;
        *SF_DRAFT_PTR(uint32, 0x80145DACu + 40u) = *SF_DRAFT_PTR(uint32, brief + 0x10u);
        *SF_DRAFT_PTR(uint32, 0x80145DACu + 44u) = 0x8014640Eu;
        *SF_DRAFT_PTR(uint8, 0x801462B3u) = 4;
    }
#endif
}

/* MENU 0x80144F1C; authored name; prototype func_8013E98C (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Opens the in-game menu: letterbox, packet-area carve-up (text sprites, map, VRAM save, quads, lines), the four text windows, the six main items with their frame lines, the VRAM save, the level map hog stream and the first cursor. */
void sf_MenuOpen(void)
{
    struct SfMoQuad36 { uint8 opaque00[4]; sint32 z_04; uint8 opaque08[28]; };
    struct SfMoLine24 { uint8 opaque00[24]; };
    struct SfMoItem { void *opaque00; char **strings_04; uint16 *ids_08; };
    extern uint8 *sf_mopen_strings_80146450;
    extern uint8 *sf_mopen_chars_80146454;
    extern uint8 *sf_mopen_pool_80146458;
    extern uint8 *sf_mopen_map_801464B4;
    extern uint8 *sf_mopen_vram_80146460;
    extern uint8 *sf_mopen_base_80146464;
    extern uint8 *sf_mopen_quad_8014648C;
    extern uint8 *sf_mopen_quad2_80146484;
    extern uint8 *sf_mopen_pairs_80146488;
    extern struct SfMoQuad36 *gMenuPolys;
    extern uint8 *gMenuLines;
    extern sint32 sf_mopen_header_80146468;
    extern uint8 sf_mopen_window0_80145DA0;
    extern uint8 sf_mopen_window1_80145DA1;
    extern uint8 sf_mopen_window2_80145DA2;
    extern uint8 sf_mopen_window3_80145DA3;
    extern struct SfMoItem sf_mopen_items_80145E48[6];
    extern struct SfMoItem *sf_mopen_item_801462A4;
    extern uint8 sf_mopen_vram_rect_8013DCA4[];
    extern char sf_mopen_format_8013DF44[];
    extern char *gLevelNames[];
    extern struct SfMoSys { sint16 level; sint16 opaque02; } sf_mopen_sysinfo_80130C88;
    extern sint16 sf_mopen_xy_80146474;
    extern sint16 sf_mopen_xy_80146476;
    extern sint16 sf_mopen_xy_80146478;
    extern sint16 sf_mopen_xy_8014647A;
    extern void sf_mopen_GameSysSetLetterBoxMode(sint32 mode);
    extern sint32 sf_mopen_SfLevelGetLoadHeader(void);
    extern void sf_mopen_OpenHogForStreaming(char *path, sint32 header);
    extern void sf_mopen_TextSpriteInitialize(uint8 *chars, sint32 count);
    extern uint8 sf_mopen_TextAddWindow(sint32 x, sint32 y, sint32 w, sint32 h);
    extern void sf_mopen_TextSetWindowJustification(uint8 window, sint32 justify);
    extern void sf_mopen_TextSetWindowMini(uint8 window, sint32 mini);
    extern void sf_mopen_TextSetWindowColor(uint8 window, sint32 r, sint32 g, sint32 b);
    extern void sf_mopen_TextActivateAllWindows(sint32 on);
    extern uint16 sf_mopen_TextAddString(uint8 window, char *text, sint32 limit, uint8 *chars);
    extern void sf_mopen_TextSetStringSpeed(uint16 id, sint32 speed);
    extern sint32 sf_mopen_TextStringLength(uint16 id, sint32 a);
    extern void sf_mopen_EGSDisplayBuildPoly4F(void *poly, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
    extern void sf_mopen_EGSDisplayBuildLineF(void *line, sint32 color, sint32 a, sint32 b);
    extern void sf_mopen_EGSDisplayFadeOff(void);
    extern uint8 *sf_mopen_EGSDisplayPacketAreaMalloc(sint32 size);
    extern sint32 sf_mopen_DrawSync(sint32 mode);
    extern sint32 sf_mopen_StoreImage(void *rect, uint8 *dst);
    extern sint32 sf_mopen_sprintf(char *out, char *format, ...);
    extern void MenuMainMoveCursor(sint32 a);
    extern void sf_mopen_MenuClose(void);
    char path[32];
    uint8 *mem;
    uint8 *chars;
    uint8 *base;
    uint8 *p;
    struct SfMoLine24 *lines;
    struct SfMoItem *item;
    uint32 i;
    sint32 j;
    sint32 top;
    sint32 bottom;
    sint32 a, b;

    sf_mopen_GameSysSetLetterBoxMode(3);
    mem = sf_mopen_EGSDisplayPacketAreaMalloc(SF_MENU_PACKET_BYTES);
    chars = sf_mopen_strings_80146450 = mem + SF_MENU_ITEM_SPRITES * 44;
    p = mem + (SF_MENU_ITEM_SPRITES + 45) * 44;
    sf_mopen_pool_80146458 = p;
    p = mem + (SF_MENU_ITEM_SPRITES + 45 + SF_MENU_HEADING_SPRITES) * 44;
    sf_mopen_chars_80146454 = mem;
    mem += (SF_MENU_ITEM_SPRITES + 45 + SF_MENU_HEADING_SPRITES) * 44 + 0x2C0;
    sf_mopen_map_801464B4 = p;
    sf_mopen_vram_80146460 = mem;
    base = mem + 0xF000;
    sf_mopen_quad_8014648C = base + 0x400;
    sf_mopen_quad2_80146484 = base + 0x424;
    gMenuPolys = (struct SfMoQuad36 *)(base + 0x46C);
    sf_mopen_pairs_80146488 = base + 0x8C8;
    sf_mopen_base_80146464 = base;
    gMenuLines = base + 0xB08;
    lines = (struct SfMoLine24 *)(base + 0x1588);
    sf_mopen_header_80146468 = sf_mopen_SfLevelGetLoadHeader();
    sf_mopen_TextSpriteInitialize(sf_mopen_strings_80146450, 45);
    sf_mopen_TextSpriteInitialize(sf_mopen_chars_80146454, SF_MENU_ITEM_SPRITES);
    sf_mopen_TextSpriteInitialize(sf_mopen_pool_80146458, SF_MENU_HEADING_SPRITES);
    sf_mopen_TextActivateAllWindows(0);
    sf_mopen_window0_80145DA0 = sf_mopen_TextAddWindow(-0x8C, -0x58, 0xA5, SF_MENU_ITEM_WINDOW_HEIGHT);
    sf_mopen_window1_80145DA1 = sf_mopen_TextAddWindow(0x3C, 0xE, 0x64, 0x64);
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J) /* PAL opens these two windows when a page needs them */
    sf_mopen_window3_80145DA3 = sf_mopen_TextAddWindow(0x2C, -0x50, 0x6D, 0x46);
    sf_mopen_window2_80145DA2 = sf_mopen_TextAddWindow(-0x8C, 0x50, 0xA5, 0xA);
#endif
    sf_mopen_TextSetWindowColor(sf_mopen_window0_80145DA0, 0x6E, 0x82, 0xC8);
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    sf_mopen_TextSetWindowColor(sf_mopen_window3_80145DA3, 0x6E, 0x82, 0xC8);
#endif
    sf_mopen_TextSetWindowColor(sf_mopen_window1_80145DA1, 0x6E, 0x82, 0xC8);
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    sf_mopen_TextSetWindowColor(sf_mopen_window2_80145DA2, 0x82, 0xA0, 0xC8);
#endif
    sf_mopen_TextSetWindowJustification(sf_mopen_window1_80145DA1, 0);
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    sf_mopen_TextSetWindowMini(sf_mopen_window3_80145DA3, 1);
#endif
    item = sf_mopen_item_801462A4 = sf_mopen_items_80145E48;
    for (i = 0, top = 0xC, bottom = 0x17; i < SF_MENU_MAIN_ENTRIES; top += 16, bottom += 16, i++, item++) {
        *item->ids_08 = sf_mopen_TextAddString(sf_mopen_window1_80145DA1, *item->strings_04, -1, chars);
        if (*item->ids_08 == 0xFFFF) {
            sf_mopen_MenuClose();
            break;
        }
        sf_mopen_TextSetStringSpeed(*item->ids_08, 0x800);
        chars += sf_mopen_TextStringLength(*item->ids_08, 1) * 44;
        for (j = 0; j < 4; j++) {
            a = ((j & 2) ? 0xA0 : 0x3C) | ((j & 2) ? bottom << 16 : top << 16);
            b = ((j & 1) ? 0xA0 : 0x3C) | (!(j & 1) ? bottom << 16 : top << 16);
            sf_mopen_EGSDisplayBuildLineF(&lines[j + i * 4], 0xC8826E, a, b);
        }
    }
    sf_mopen_DrawSync(0);
    sf_mopen_StoreImage(sf_mopen_vram_rect_8013DCA4, sf_mopen_base_80146464);
    sf_mopen_EGSDisplayBuildPoly4F(&gMenuPolys[30], 0, 0, 0, 0, 0);
    gMenuPolys[30].z_04 = 5;
    sf_mopen_sprintf(path, sf_mopen_format_8013DF44, gLevelNames[sf_mopen_sysinfo_80130C88.level]);
    sf_mopen_OpenHogForStreaming(path, sf_mopen_header_80146468);
    MenuMainMoveCursor(0);
    sf_mopen_xy_80146474 = 0x3C;
    sf_mopen_xy_80146476 = 0xC;
    sf_mopen_xy_80146478 = 0;
    sf_mopen_xy_8014647A = 0xB;
    sf_mopen_EGSDisplayFadeOff();
}

/* MENU 0x8014573C; authored name; prototype func_8013F144 (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Builds the current submenu's item strings from START (negative: run the submenu's enter hook first) into the menu text window; on a full text pool it truncates the submenu count (retail) or skips the rest for submenu 7. */
void sf_MenuBuildItems(sint32 start)
{
    struct SfMiChar { uint8 opaque00[40]; sint32 unk_28; };
    struct SfMiItem { sint32 count; char **strings; uint16 *ids; };
    extern struct SfMiChar *sf_mitems_chars_80146454;
    extern uint8 sf_mitems_window0_80145DA0;
    extern uint8 sf_mitems_window3_80145DA3;
    extern uint16 sf_mitems_ids_80146408[35];
    extern sint32 sf_mitems_current_8014629C;
    extern sint32 sf_mitems_cursor_80145DA4;
    extern uint8 sf_mitems_menu_ids_80146294[8];
    extern void (*sf_mitems_enter_80146320[13])(void);
    extern struct SfMiItem *sf_mitems_tables_801462B8[13];
    extern uint8 sf_mitems_counts_801462A8[13];
    extern struct SfMiItem sf_mitems_objectives_80145DAC[13];
    extern void (*sf_mitems_after_80146354[13])(void);
    extern void (*sf_mitems_handlers_8013DD44[13])(sint32 cursor);
    extern char sf_mitems_file_8013DD84[];
    extern void sf_mitems_TextSetWindowMini(uint8 window, sint32 mini);
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern uint8 sf_mitems_TextAddWindow(sint32 x, sint32 y, sint32 w, sint32 h);
    extern void sf_mitems_TextSetWindowColor(uint8 window, sint32 r, sint32 g, sint32 b);
#endif
    extern uint16 sf_mitems_TextAddString(uint8 window, char *text, sint32 limit, struct SfMiChar *chars);
    extern void sf_mitems_TextAddStringMulti(uint8 window, sint32 count, char **strings, sint32 limit, struct SfMiChar *chars, uint16 *ids);
    extern void sf_mitems_TextStringMakeNoise(uint16 id, sint32 a);
    extern sint32 sf_mitems_TextStringLength(uint16 id, sint32 a);
    extern void sf_mitems_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    struct SfMiChar *chars = sf_mitems_chars_80146454;
    struct SfMiItem *item;
    sint32 menu;
    sint32 i;
    uint8 window;

    if (sf_mitems_window0_80145DA0 != 0xFF) {
        uint16 none = 0xFFFF;

        for (i = 34; i >= 0; i--) {
            sf_mitems_ids_80146408[i] = none;
        }
        if (sf_mitems_current_8014629C == 0) {
            menu = sf_mitems_menu_ids_80146294[sf_mitems_cursor_80145DA4];
        } else {
            menu = sf_mitems_current_8014629C;
        }
        if (start < 0) {
            start = 0;
            if (sf_mitems_enter_80146320[menu] != 0) {
                sf_mitems_enter_80146320[menu]();
            }
        }
        item = &sf_mitems_tables_801462B8[menu][start];
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        if (menu == 6 || menu == 7 || menu == 8) {
            sf_mitems_window3_80145DA3 = sf_mitems_TextAddWindow(0x2C, -0x50, 0x6D, 0x46);
            sf_mitems_TextSetWindowColor(sf_mitems_window3_80145DA3, 0x6E, 0x82, 0xC8);
            sf_mitems_TextSetWindowMini(sf_mitems_window3_80145DA3, 1);
        }
#endif
        if (menu == 7 || menu == 8) {
            window = sf_mitems_window3_80145DA3;
            sf_mitems_TextSetWindowMini(window, 1);
        } else {
            window = sf_mitems_window0_80145DA0;
        }
        if (sf_mitems_current_8014629C == 11 || (sf_mitems_current_8014629C == 0 && sf_mitems_menu_ids_80146294[sf_mitems_cursor_80145DA4] == 11)) {
            while ((chars++)->unk_28 != 0) {
            }
            chars--;
        }
        if (item != 0) {
            for (i = start; i < sf_mitems_counts_801462A8[menu]; i++, item++) {
                if (sf_mitems_tables_801462B8[menu] == sf_mitems_objectives_80145DAC && item >= &sf_mitems_objectives_80145DAC[13]) {
                    break;
                }
                if (item->count != 0) {
                    if (item->count == 1) {
                        *item->ids = sf_mitems_TextAddString(window, *item->strings, -1, chars);
                    } else {
                        sf_mitems_TextAddStringMulti(window, item->count, item->strings, -1, chars, item->ids);
                    }
                    if (*item->ids == 0xFFFF) {
                        if (sf_mitems_current_8014629C == 7 || (sf_mitems_current_8014629C == 0 && sf_mitems_menu_ids_80146294[sf_mitems_cursor_80145DA4] == 7)) {
                            i = sf_mitems_counts_801462A8[menu];
                            continue;
                        }
                        sf_mitems_counts_801462A8[menu] = i;
                        return;
                    }
                    sf_mitems_TextStringMakeNoise(*item->ids, 1);
                    chars += sf_mitems_TextStringLength(*item->ids, 1);
                    if (chars >= sf_mitems_chars_80146454 + SF_MENU_ITEM_SPRITES) {
                        sf_mitems_EGSDebugAssert(1, 0, sf_mitems_file_8013DD84, SF_MENU_LINE_BUILD_ITEMS);
                    }
                }
            }
        }
        if (sf_mitems_after_80146354[menu] != 0) {
            sf_mitems_after_80146354[menu]();
        }
        if (sf_mitems_current_8014629C != 0) {
            sf_mitems_handlers_8013DD44[sf_mitems_current_8014629C](sf_mitems_cursor_80145DA4);
        }
    }
}

/* MENU 0x801432F8; authored name; prototype func_8013CD40 (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Weapon page icon load and weapon description streaming chain (its own StreamHogBlock completion callback: TAG < 26 loads the next weapon's TIM, otherwise splits WEAPDESC.TXT into the 26 description strings); retail names weapons 18 and 20 directly. */
void sf_MenuLoadWeaponDescriptions(uint32 tag)
{
    struct SfMwItem { sint32 count; char **strings; uint16 *ids; };
    struct SfMwIcon { uint8 opaque00[36]; sint32 unk_24; uint8 opaque28[4]; };
    struct SfMwTexture { uint8 *tim; uint8 opaque04[44]; };
    struct SfMwPos { uint16 x; uint16 y; };
    struct SfMwWeapon { char *name; uint8 opaque04[28]; };
    /* The two fixed names are word-aligned string literals in MENU .rdata (12 and 13 bytes with the NUL);
       retail copies them with the builtin block move of a literal strcpy. */
    struct SfMwName12 { sint32 w[3]; };
    struct SfMwName13 { sint32 w[3]; char c; };
    struct SfMwExt { char c[4]; };
    extern struct SfMwItem sf_mwdesc_items_80145DAC[26];
    extern uint16 sf_mwdesc_ids_80146408[35];
    extern struct SfMwIcon *sf_mwdesc_map_801464B4;
    extern char **sf_mwdesc_strings_80146460;
    extern struct SfMwPos sf_mwdesc_pos_8012C7B0;
    extern sint16 sf_mwdesc_page_80145DA8;
    extern sint16 sf_mwdesc_ready_80145DAA;
    extern struct SfMwWeapon sf_mwdesc_weapons_8010C384[32];
    extern char sf_mwdesc_file_8013DD84[];
    extern struct SfMwName12 sf_mwdesc_name20_8013DEF0;
    extern struct SfMwName13 sf_mwdesc_name18_8013DEFC;
    extern struct SfMwExt sf_mwdesc_ext_8013DF0C;
    extern char sf_mwdesc_text_8013DF10[];
    extern void sf_mwdesc_EGSTextureCreate(struct SfMwTexture *tex);
    extern void sf_mwdesc_EGSTextureCreateSprite(struct SfMwTexture *tex, struct SfMwIcon *icon, sint16 x, sint16 y, sint32 a, sint32 b);
    extern void sf_mwdesc_EGSTextureLoad(struct SfMwTexture *tex);
    extern sint32 sf_mwdesc_DrawSync(sint32 mode);
    extern sint32 sf_mwdesc_WeaponGetNextID(sint32 weapon);
    extern char *sf_mwdesc_strcpy(char *out, char *text);
    extern void sf_mwdesc_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern sint32 sf_mwdesc_StreamHogBlock(char *name, void *dst, sint32 size, sint32 tag, void (*done)(uint32 tag));
    char name[24];
    struct SfMwTexture tex;
    sint32 weapon;
    sint32 i;
    sint32 busy;
    struct SfMwIcon *icon;
    char *p;
    char **strings;

    if (tag < 26) {
        weapon = sf_mwdesc_items_80145DAC[tag].ids - sf_mwdesc_ids_80146408;
        icon = &sf_mwdesc_map_801464B4[tag];
        tex.tim = (uint8 *)sf_mwdesc_strings_80146460;
        sf_mwdesc_EGSTextureCreate(&tex);
        sf_mwdesc_EGSTextureCreateSprite(&tex, icon, sf_mwdesc_pos_8012C7B0.x + 99, sf_mwdesc_pos_8012C7B0.y - 45, 0, 0);
        sf_mwdesc_EGSTextureLoad(&tex);
        icon->unk_24 = 3;
        sf_mwdesc_DrawSync(0);
        if (sf_mwdesc_page_80145DA8 == 6) {
            do {
                weapon = sf_mwdesc_WeaponGetNextID(weapon);
                tag++;
                if (weapon != 1) {
                    switch (weapon) {
                    case 20:
                        __builtin_memcpy(name, &sf_mwdesc_name20_8013DEF0, 12);
                        break;
                    case 18:
                        __builtin_memcpy(name, &sf_mwdesc_name18_8013DEFC, 13);
                        break;
                    default:
                        sf_mwdesc_strcpy(name, sf_mwdesc_weapons_8010C384[weapon].name);
                        i = 0;
                        while (name[i] != '.') {
                            if (name[i] == '\0') {
                                sf_mwdesc_EGSDebugAssert(1, 0, sf_mwdesc_file_8013DD84, SF_MENU_LINE_WEAPON_TEXT);
                            }
                            i++;
                        }
                        i++;
                        *(struct SfMwExt *)&name[i] = sf_mwdesc_ext_8013DF0C;
                        break;
                    }
                    busy = sf_mwdesc_StreamHogBlock(name, sf_mwdesc_strings_80146460, 0xF000, tag, sf_MenuLoadWeaponDescriptions);
                } else {
                    busy = sf_mwdesc_StreamHogBlock(sf_mwdesc_text_8013DF10, sf_mwdesc_strings_80146460 + 26, 0xF000, -1, sf_MenuLoadWeaponDescriptions);
                }
            } while (busy != 0 && weapon != 1);
        }
    } else {
        p = (char *)(sf_mwdesc_strings_80146460 + 26);
        strings = sf_mwdesc_strings_80146460;
        for (i = 0; i < 26; i++) {
            while (!(*p >= '0' && *p <= '9') && !(*p >= 'A' && *p <= 'Z') && *p != '.') {
                p++;
            }
            *strings++ = p;
            while (*p != '*') {
                p++;
            }
            *p = '\0';
        }
        sf_mwdesc_ready_80145DAA = 1;
    }
}

/* MENU 0x80144C18; authored name; prototype func_8013E5B0 (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Steps the menu highlight rectangle (10.6 fixed point) toward its target, snapping and clearing the step when within half a step, and writes the highlight quad corners (retail drops the prototype's step setup). */
void sf_MenuStepHighlight(void)
{
    struct SfMhRect { sint16 x; sint16 y; sint16 w; sint16 h; };
    struct SfMhQuad { uint8 opaque00[16]; sint32 xy0; sint32 xy1; sint32 xy2; sint32 xy3; uint8 opaque20[4]; };
#define SF_MH_ABS(v) ((v) < 0 ? -(v) : (v))
#define SF_MH_STEP(cur, target, step) \
    if (SF_MH_ABS((step) / 2) < SF_MH_ABS((target) - (cur))) { \
        (cur) += (step); \
    } else { \
        (step) = 0; \
        (cur) = (target); \
    }
#define SF_MH_XY(x, y) (((x) & 0xFFFF) | ((y) << 16))
#ifdef SF_PS1_MATCHING
    extern struct SfMhRect sf_mhstep_target_8014646C;
#else
#define sf_mhstep_target_8014646C (*(struct SfMhRect *)sf_draft_guest_ptr(0x8014646Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMhRect sf_mhstep_cur_80146474[];
#else
#define sf_mhstep_cur_80146474 ((struct SfMhRect *)sf_draft_guest_ptr(0x80146474u))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMhRect sf_mhstep_step_8014647C;
#else
#define sf_mhstep_step_8014647C (*(struct SfMhRect *)sf_draft_guest_ptr(0x8014647Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMhQuad *gMenuPolys;
#else
#define gMenuPolys (*(struct SfMhQuad * *)sf_draft_guest_ptr(0x80115F34u))
#endif
    sint32 x, y, w, h;
    struct SfMhQuad *quad;

    SF_MH_STEP(sf_mhstep_cur_80146474[0].x, sf_mhstep_target_8014646C.x, sf_mhstep_step_8014647C.x);
    SF_MH_STEP(sf_mhstep_cur_80146474[0].y, sf_mhstep_target_8014646C.y, sf_mhstep_step_8014647C.y);
    SF_MH_STEP(sf_mhstep_cur_80146474[0].w, sf_mhstep_target_8014646C.w, sf_mhstep_step_8014647C.w);
    SF_MH_STEP(sf_mhstep_cur_80146474[0].h, sf_mhstep_target_8014646C.h, sf_mhstep_step_8014647C.h);
    x = sf_mhstep_cur_80146474[0].x >> 6;
    y = sf_mhstep_cur_80146474[0].y >> 6;
    w = sf_mhstep_cur_80146474[0].w >> 6;
    h = sf_mhstep_cur_80146474[0].h >> 6;
    quad = &gMenuPolys[30];
    quad->xy0 = SF_MH_XY(x, y);
    quad->xy1 = SF_MH_XY(x + w, y);
    quad->xy2 = SF_MH_XY(x, y + h);
    quad->xy3 = SF_MH_XY(x + w, y + h);
#undef SF_MH_ABS
#undef SF_MH_STEP
#undef SF_MH_XY
#ifndef SF_PS1_MATCHING
#undef sf_mhstep_target_8014646C
#undef sf_mhstep_cur_80146474
#undef sf_mhstep_step_8014647C
#undef gMenuPolys
#endif
}

/* MENU 0x80143C6C; authored name; prototype counterpart func_8013DC98 builds the same objective list (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Map page setup: open-objective list (optional level title row first), item count, and on first entry the map sprite reset, highlight quads and the map texture stream (MenuStreamNextMapTexture callback). */
void sf_MenuMapInit(void)
{
    struct SfMmObjectives { sint32 count; char **texts; uint8 opaque08[8]; uint32 done_10; uint32 failed_14; uint32 known_18; sint32 unk_1C; };
    struct SfMmSys { sint16 level; uint8 opaque02[30]; };
    struct SfMmItem { sint32 count; char **strings; uint16 *ids; };
    struct SfMmPair { char *label; char *text; };
    struct SfMmSprite { uint8 opaque00[8]; sint16 unk_08; sint16 unk_0A; uint8 opaque0c[32]; };
    struct SfMmQuad { uint8 opaque00[4]; sint32 z_04; uint8 opaque08[28]; };
    struct SfMmQuadPair { struct SfMmQuad q[2]; };
    extern struct SfMmObjectives *gObjectives;
    extern struct SfMmSys sf_mmap_sysinfo_80130C88;
    extern char sf_mmap_file_8013DD84[];
    extern void *sf_mmap_maps_801460E0[20];
    extern sint32 sf_mmap_extra_80146130[20];
    extern struct SfMmItem sf_mmap_items_80145DAC[13];
    extern struct SfMmPair sf_mmap_pairs_80146180[13];
    extern char *sf_mmap_title_80145D24;
    extern uint16 sf_mmap_ids_80146408[35];
    extern uint8 sf_mmap_count_801462AF;
    extern sint16 sf_mmap_page_80145DA8;
    extern sint16 sf_mmap_state_80145DAA;
    extern struct SfMmSprite *sf_mmap_sprites_801464B4;
    extern struct SfMmQuad *sf_mmap_quad_80146484;
    extern struct SfMmQuadPair *sf_mmap_pairs_80146488;
    extern void *sf_mmap_buffer_80146460;
    extern char sf_mmap_name_8013DF38[];
    extern void sf_mmap_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern void MenuWeaponsRemove(void);
    extern void sf_mmap_EGSDisplayBuildPoly4F(void *poly, sint32 color, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_mmap_FlushAllStreamRequests(void);
    extern sint32 sf_mmap_StreamHogBlock(char *name, void *dst, sint32 size, sint32 tag, void (*done)(uint32 tag));
    extern void MenuStreamNextMapTexture(uint32 tag);
    extern void sf_mmap_MenuMapStreamFailed(sint32 page);
    struct SfMmItem *item;
    struct SfMmPair *pair;
    sint32 i;

    if (gObjectives == 0) {
        sf_mmap_EGSDebugAssert(1, 0, sf_mmap_file_8013DD84, SF_MENU_LINE_MAP_A);
    }
    if (gObjectives->count >= 9) {
        sf_mmap_EGSDebugAssert(1, 0, sf_mmap_file_8013DD84, SF_MENU_LINE_MAP_B);
    }
    if (sf_mmap_maps_801460E0[sf_mmap_sysinfo_80130C88.level] == 0) {
        gObjectives->unk_1C = 0;
    }
    item = sf_mmap_items_80145DAC;
    pair = sf_mmap_pairs_80146180;
    if (sf_mmap_extra_80146130[sf_mmap_sysinfo_80130C88.level] != 0) {
        pair->text = sf_mmap_title_80145D24;
        item->count = 2;
        item->strings = &pair->label;
        pair++;
        item->ids = sf_mmap_ids_80146408;
        item++;
    }
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives != 0 && (gObjectives->known_18 & (1 << i)) && !(gObjectives->done_10 & (1 << i)) && !(gObjectives->failed_14 & (1 << i))) {
            pair->text = gObjectives->texts[i];
            item->count = 2;
            item->strings = &pair->label;
            pair++;
            item->ids = &sf_mmap_ids_80146408[(i + 1) * 2];
            item++;
        }
    }
    sf_mmap_count_801462AF = item - sf_mmap_items_80145DAC;
    if (sf_mmap_page_80145DA8 != 7) {
        MenuWeaponsRemove();
        sf_mmap_state_80145DAA = 0;
        for (i = 0; i < 16; i++) {
            sf_mmap_sprites_801464B4[i].unk_0A = 0;
            sf_mmap_sprites_801464B4[i].unk_08 = 0;
        }
        sf_mmap_EGSDisplayBuildPoly4F(&sf_mmap_quad_80146484[0], 0x5CFFFF, 0, 0, 0, 0);
        sf_mmap_EGSDisplayBuildPoly4F(&sf_mmap_quad_80146484[1], 0, 0, 0, 0, 0);
        sf_mmap_quad_80146484[0].z_04 = 1;
        sf_mmap_quad_80146484[1].z_04 = 2;
        for (i = 0; i < 8; i++) {
            sf_mmap_EGSDisplayBuildPoly4F(&sf_mmap_pairs_80146488[i].q[0], 0, 0, 0, 0, 0);
            sf_mmap_EGSDisplayBuildPoly4F(&sf_mmap_pairs_80146488[i].q[1], 0, 0, 0, 0, 0);
            sf_mmap_pairs_80146488[i].q[1].z_04 = 2;
        }
        sf_mmap_FlushAllStreamRequests();
        sf_mmap_page_80145DA8 = 7;
        if (sf_mmap_StreamHogBlock(sf_mmap_name_8013DF38, sf_mmap_buffer_80146460, 0xF000, 0, MenuStreamNextMapTexture) != 0) {
            sf_mmap_MenuMapStreamFailed(0);
        }
    } else {
        sf_mmap_MenuMapStreamFailed(-1);
    }
}

/* MENU 0x80143780; authored name. Map screen: finds the map section that contains the player through the per-level map function table (0x80146130), points the two-quad arrow along the player's heading (ratan2 of the screen delta, one of eight 6-byte shapes at 0x801460AC), then refreshes the map and re-enters the current menu handler; levels without a map show the no-map title instead. */
void sf_MenuMapUpdatePlayerArrow(sint32 count)
{
#define SHIFT_TO_ZERO(x, n) ((x) < 0 ? -(-(x) >> (n)) : (x) >> (n))
    struct SfMaVec { sint32 vx, vy, vz, pad; };
    struct SfMaPoint { sint16 x, y; };
    struct SfMaFrame { uint8 pad00[4]; sint16 x; uint8 pad06[10]; sint16 z; };
    struct SfMaAnim { uint8 pad00[12]; struct SfMaFrame *frame; };
    struct SfMaMove { struct SfMaVec pos; };
    struct SfMaRt { uint8 pad00[8]; struct SfMaAnim *anim; struct SfMaMove *move; };
    struct SfMaQuad { uint8 pad00[16]; sint32 xy0, xy1, xy2, xy3; uint8 pad20[4]; };
    struct SfMaSysInfo { sint16 level; uint8 pad02[30]; };
    extern struct SfMaSysInfo sf_marrow_sysinfo_80130C88;
    extern sint32 (*sf_marrow_mapfuncs_80146130[20])(sint32 index, struct SfMaVec *pos, struct SfMaPoint *screen);
    extern struct SfMaRt *sf_marrow_gObjPlayer;
    extern struct SfMaQuad *sf_marrow_quad_80146484;
    extern uint8 sf_marrow_section_801460DD[];
    extern sint8 sf_marrow_arrows_801460AC[8][6];
    extern sint32 sf_marrow_cursor_80145DA4;
    extern sint16 sf_marrow_state_80145DAA;
    extern sint32 sf_menu_current_8014629C;
    extern void (*sf_menu_handlers_8013DD44[13])(sint32 delta);
    extern char *sf_marrow_text_80145D80;
    extern uint8 *sf_menu_strings_80146454;
    extern uint16 sf_marrow_title_8014644E[];
    extern sint32 sf_marrow_ratan2(sint32 y, sint32 x);
    extern void sf_marrow_MenuMapRefresh(sint32 delta);
    extern uint16 sf_marrow_TextAddPersistentString(char *text, void *sprites, sint32 x, sint32 y);
    extern void sf_marrow_TextSetStringSpeed(uint16 id, sint32 speed);
    extern void sf_marrow_TextSetStringJustification(uint16 id, sint32 justify);
    extern void sf_marrow_TextSetStringIntensity(uint16 id, sint32 r, sint32 g, sint32 b);
    struct SfMaPoint p[2];
    struct SfMaVec pos;
    sint32 d[6];
    struct SfMaQuad *quad;
    struct SfMaFrame *frame;
    sint32 cursor;
    sint32 j;
    sint32 k;
    sint32 angle;
    sint32 idx;

    if (sf_marrow_mapfuncs_80146130[sf_marrow_sysinfo_80130C88.level] != 0) {
        for (cursor = 0; cursor < count; cursor++) {
            pos = sf_marrow_gObjPlayer->move->pos;
            quad = sf_marrow_quad_80146484;
            if (sf_marrow_mapfuncs_80146130[sf_marrow_sysinfo_80130C88.level](cursor, &pos, &p[0])) {
                sf_marrow_section_801460DD[0] = cursor;
                frame = sf_marrow_gObjPlayer->anim->frame;
                pos.vx += frame->x;
                pos.vz += frame->z;
                sf_marrow_mapfuncs_80146130[sf_marrow_sysinfo_80130C88.level](cursor, &pos, &p[1]);
                pos.vy = p[1].y - p[0].y;
                pos.vx = p[1].x - p[0].x;
                angle = sf_marrow_ratan2(pos.vy, pos.vx);
                angle += 256;
                if (angle < 0) {
                    angle += 4096;
                }
                angle <<= 3;
                idx = SHIFT_TO_ZERO(angle, 12);
                for (j = 0; j < 6; j++) {
                    d[j] = sf_marrow_arrows_801460AC[idx][j];
                }
                for (j = 0; j < 2; j++) {
                    quad[j].xy0 = ((p[0].x + d[2] - 57) & 0xFFFF) | ((p[0].y + d[3] - 5) << 16);
                    quad[j].xy1 = ((p[0].x + d[0] - 57) & 0xFFFF) | ((p[0].y + d[1] - 5) << 16);
                    quad[j].xy2 = ((p[0].x - 57) & 0xFFFF) | ((p[0].y - 5) << 16);
                    quad[j].xy3 = ((p[0].x + d[4] - 57) & 0xFFFF) | ((p[0].y + d[5] - 5) << 16);
                    for (k = 0; k < 6; k++) {
                        if (d[k] > 0) {
                            d[k]++;
                        } else if (d[k] < 0) {
                            d[k]--;
                        }
                    }
                }
                break;
            }
        }
        if (cursor == count) {
            sf_marrow_section_801460DD[0] = 0xFF;
        }
        /* Refresh resets the cursor. Pass the saved selection back to the menu handler. */
        cursor = sf_marrow_cursor_80145DA4;
        sf_marrow_state_80145DAA = 1;
        sf_marrow_MenuMapRefresh(0x7F);
        sf_menu_handlers_8013DD44[sf_menu_current_8014629C](cursor);
        return;
    }
    sf_marrow_title_8014644E[0] = sf_marrow_TextAddPersistentString(sf_marrow_text_80145D80, sf_menu_strings_80146454 + SF_MENU_MAP_TITLE_SPRITE * 44, -57, -17);
    if (sf_marrow_title_8014644E[0] != 0xFFFF) {
        sf_marrow_TextSetStringSpeed(sf_marrow_title_8014644E[0], 0x2000);
        sf_marrow_TextSetStringJustification(sf_marrow_title_8014644E[0], 0);
        sf_marrow_TextSetStringIntensity(sf_marrow_title_8014644E[0], 240, 180, 180);
    }
    sf_marrow_section_801460DD[0] = 0xFF;
    sf_marrow_state_80145DAA = 1;
#undef SHIFT_TO_ZERO
}

/* MENU 0x8013EB30; authored name (MENU counterpart of the TITLE selection-rectangle target, prototype title.c func_80141CE0 used as orientation). Sets the frame target rectangle (x, y, w, h scaled by 64, packed) and the per-step deltas (target - current) / 4. */
void sf_MenuSetScaledFrameBounds(sint32 x, sint32 y, sint32 w, sint32 h)
{
    struct SfMfbRect { sint16 x, y, w, h; };
#ifdef SF_PS1_MATCHING
    extern struct SfMfbRect sf_mfb_rects_8014646C[3];
#define SF_MFB_WORD(field) (*(sint32 *)&sf_mfb_rects_8014646C[0].field)
#else
#define sf_mfb_rects_8014646C SF_DRAFT_PTR(struct SfMfbRect, 0x8014646Cu)
#define SF_MFB_WORD_x (*SF_DRAFT_PTR(sint32, 0x8014646Cu))
#define SF_MFB_WORD_w (*SF_DRAFT_PTR(sint32, 0x80146470u))
#define SF_MFB_WORD(field) SF_MFB_WORD_##field
#endif
    sint32 dx;
    sint32 dy;
    sint32 dw;
    sint32 dh;

    SF_MFB_WORD(x) = ((x << 6) & 0xFFFF) | (y << 22);
    dx = sf_mfb_rects_8014646C[0].x - sf_mfb_rects_8014646C[1].x;
    dy = sf_mfb_rects_8014646C[0].y - sf_mfb_rects_8014646C[1].y;
    SF_MFB_WORD(w) = ((w << 6) & 0xFFFF) | (h << 22);
    dw = sf_mfb_rects_8014646C[0].w - sf_mfb_rects_8014646C[1].w;
    dh = sf_mfb_rects_8014646C[0].h - sf_mfb_rects_8014646C[1].h;
    sf_mfb_rects_8014646C[2].x = (sint16)(dx / 4);
    sf_mfb_rects_8014646C[2].y = (sint16)(dy / 4);
    sf_mfb_rects_8014646C[2].w = (sint16)(dw / 4);
    sf_mfb_rects_8014646C[2].h = (sint16)(dh / 4);
#undef SF_MFB_WORD
#ifndef SF_PS1_MATCHING
#undef SF_MFB_WORD_x
#undef SF_MFB_WORD_w
#undef sf_mfb_rects_8014646C
#endif
}

/* MENU 0x801407D8; name MenuMapRefresh (already used for this address by the credited MenuMapUpdatePlayerArrow row); prototype counterpart func_8013A744 (MrSapps/UnfilteredSyphon menu.c, orientation; retail decides). Map page refresh: without the map sprites it defers to StreamSynchronous; cursor 0x7F resets the map and the paired cursor; otherwise moves the paired cursor, shows the map that holds the selected objective (or the player) and removes the position title, else keeps the previous selection's map and shows or replaces the position title; then places the objective markers of the shown map (highlighting the selected one) or the player marker. Retail adds the sprite-state gate and the previous-map fallback. */
void sf_MenuMapRefresh(sint32 cursor)
{
    struct MenuItem { sint32 count; char **strings; uint16 *textIds; };
    struct MapLocation { uint8 unk00; uint8 map; sint8 x; sint8 y; };
    struct SfMmObjectives { uint8 pad00[28]; uint32 flags_1c; };
    struct SfMmSprite { uint8 pad00[40]; sint32 unk28; };
    struct SfMmQuad { uint32 tag; sint32 z; uint32 pad08; uint32 code; uint8 pad10[20]; };
    struct SfMmPair { struct SfMmQuad q[2]; };
    struct SfMmSysInfo { sint16 level; uint8 pad[30]; };
    extern sint16 sf_menu_sprite_state_80145DAA;
    extern uint8 sf_mmap_count_801462AF;
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct SfMmQuad *sf_menu_polys_80146484;
    extern struct MenuItem sf_menu_objective_items_80145DAC[13];
    extern uint16 sf_menu_objective_ids_8014640A[];
    extern struct SfMmSysInfo sf_mmap_sysinfo_80130C88;
    extern struct MapLocation *sf_mmap_locations_801460E0[];
    extern struct MapLocation sf_mmap_player_loc_801460DC;
    extern struct SfMmObjectives *sf_mmap_objectives_8011699C;
    extern struct SfMmSprite *sf_menu_map_sprites_801464B4;
    extern uint8 *sf_menu_gInterfaceWindow_80116998;
    extern uint16 sf_menu_position_title_id_8014644E[];
    extern char *sf_marrow_text_80145D80;
    extern char *sf_mmap_text_80145D84;
    extern uint8 *sf_menu_strings_80146454;
    extern struct SfMmPair *sf_menu_poly_pairs_80146488;
    extern void StreamSynchronous(void);
    extern void MenuMovePairedItemCursor(sint32 cursor);
    extern void MenuWeaponsRemove(void);
    extern void TextRemoveString(uint16 id);
    extern uint16 TextAddPersistentString(char *text, void *chars, sint32 x, sint32 y);
    extern void TextSetStringJustification(uint16 id, sint32 justify);
    extern void TextSetStringIntensity(uint16 id, sint32 r, sint32 g, sint32 b);
    extern uint16 TextReplaceString(uint16 id, char *text);
    extern void InterfacePlaceQuad(void *quad, sint32 xy, sint32 a, sint32 b);
#define SF_MM_INDEX(row) ((sf_menu_objective_items_80145DAC[row].textIds - sf_menu_objective_ids_8014640A) / 2)
#define SF_MM_LOC(row) ((row) != 0 ? &sf_mmap_locations_801460E0[sf_mmap_sysinfo_80130C88.level][SF_MM_INDEX(row)] : &sf_mmap_player_loc_801460DC)
#define SF_MM_ON_MAP(row) (sf_mmap_objectives_8011699C != 0 && (sf_mmap_objectives_8011699C->flags_1c & (1 << SF_MM_INDEX(row))))
    sint32 old;
    struct MapLocation *loc;
    sint32 map;
    sint32 i;
    sint32 xy;
    uint8 *chars;

    if (sf_menu_sprite_state_80145DAA == 0) {
        StreamSynchronous();
        return;
    }
    if (sf_mmap_count_801462AF == 0) {
        return;
    }
    old = sf_menu_cursor_80145DA4;
    if (cursor == 0x7F) {
        sf_MenuMapRefresh(0);
        MenuMovePairedItemCursor(0x7F);
        sf_menu_polys_80146484->code = 0x285CFFFF;
        return;
    }
    MenuMovePairedItemCursor(cursor);
    loc = SF_MM_LOC(sf_menu_cursor_80145DA4);
    map = loc->map;
    if (map != 0xFF && (sf_menu_cursor_80145DA4 == 0 || SF_MM_ON_MAP(sf_menu_cursor_80145DA4))) {
        MenuWeaponsRemove();
        sf_menu_map_sprites_801464B4[map].unk28 = EGSListAdd((uint32 *)(sf_menu_gInterfaceWindow_80116998 + 0x90), (uint32)&sf_menu_map_sprites_801464B4[map]);
        if (sf_menu_position_title_id_8014644E[0] != 0xFFFF) {
            TextRemoveString(sf_menu_position_title_id_8014644E[0]);
            sf_menu_position_title_id_8014644E[0] = 0xFFFF;
        }
    } else {
        if (SF_MM_ON_MAP(old)) {
            loc = SF_MM_LOC(old);
            map = loc->map;
        } else {
            map = 0xFF;
        }
        if (sf_menu_position_title_id_8014644E[0] == 0xFFFF) {
            chars = sf_menu_strings_80146454 + SF_MENU_MAP_TITLE_SPRITE * 44;
            if (sf_menu_cursor_80145DA4 == 0) {
                sf_menu_position_title_id_8014644E[0] = TextAddPersistentString(sf_marrow_text_80145D80, chars, -0x39, -0x11);
            } else {
                sf_menu_position_title_id_8014644E[0] = TextAddPersistentString(sf_mmap_text_80145D84, chars, -0x39, -0xD);
            }
            if (sf_menu_position_title_id_8014644E[0] != 0xFFFF) {
                TextSetStringSpeed(sf_menu_position_title_id_8014644E[0], 0x2000);
                TextSetStringJustification(sf_menu_position_title_id_8014644E[0], 0);
                TextSetStringIntensity(sf_menu_position_title_id_8014644E[0], 0xF0, 0xB4, 0xB4);
            }
        } else if (old == 0 || sf_menu_cursor_80145DA4 == 0) {
            if (sf_menu_cursor_80145DA4 == 0) {
                sf_menu_position_title_id_8014644E[0] = TextReplaceString(sf_menu_position_title_id_8014644E[0], sf_marrow_text_80145D80);
            } else {
                sf_menu_position_title_id_8014644E[0] = TextReplaceString(sf_menu_position_title_id_8014644E[0], sf_mmap_text_80145D84);
            }
        }
    }
    if (map != 0xFF) {
        for (i = 0; i < sf_mmap_count_801462AF; i++) {
            if (sf_menu_objective_items_80145DAC[i].count > 0) {
                loc = SF_MM_LOC(i);
                if (loc->map == map) {
                    xy = ((loc->x - 0x39) & 0xFFFF) | ((loc->y - 5) << 16);
                    if (i != 0 && SF_MM_ON_MAP(i)) {
                        if (sf_menu_cursor_80145DA4 == i) {
                            sf_menu_poly_pairs_80146488[i - 1].q[0].z = 0;
                        } else {
                            sf_menu_poly_pairs_80146488[i - 1].q[0].code = 0x28C08000;
                            sf_menu_poly_pairs_80146488[i - 1].q[0].z = 1;
                        }
                        InterfacePlaceQuad(&sf_menu_poly_pairs_80146488[i - 1].q[0], xy, 1, 1);
                        InterfacePlaceQuad(&sf_menu_poly_pairs_80146488[i - 1].q[1], xy, 2, 2);
                    } else if (sf_menu_polys_80146484->tag == 0) {
                        EGSDisplayAddPoly((SfDisplayView *)sf_menu_gInterfaceWindow_80116998, (uint32 *)&sf_menu_polys_80146484[0]);
                        EGSDisplayAddPoly((SfDisplayView *)sf_menu_gInterfaceWindow_80116998, (uint32 *)&sf_menu_polys_80146484[1]);
                    }
                }
            }
        }
    }
#undef SF_MM_INDEX
#undef SF_MM_LOC
#undef SF_MM_ON_MAP
}

/* Prototype menu.c static inline MenuBlendColour (MrSapps/UnfilteredSyphon menu.c, orientation): blends two 0x00BBGGRR colours with a cosine pulse on the system tick. Inline only (emits no code of its own); supplied to the MenuPulseHighlight row through "inline_helpers". */
static inline uint32 sf_MenuBlendColour(uint32 a, uint32 b)
{
    extern sint32 sf_mpulse_rcos(sint32 a);
    extern uint32 sf_mpulse_tick_801169A4;
    uint8 out[4];
    sint32 t;
    sint32 i;

    t = (sf_mpulse_rcos(sf_mpulse_tick_801169A4 << 8) + 0x1000) >> 5;
    out[3] = 0;
    for (i = 0; i < 3; i++) {
        out[i] = (t * ((uint8 *)&a)[i] + (0x100 - t) * ((uint8 *)&b)[i]) >> 8;
    }
    return *(uint32 *)out;
}

/* MENU 0x8013E664; authored name; prototype counterpart func_801387B0 (MrSapps/UnfilteredSyphon menu.c, orientation; retail decides). Map/objective highlight pulse: with a selected objective, pulses the colour of its marker quad pair and of the player quad (three expansions of the inline MenuBlendColour, as retail) and, when the marker is placed, re-places it with a size that cycles with the tick; otherwise pulses the player quad only. Clean C with the prototype inline helper. */
void sf_MenuPulseHighlight(void)
{
    struct SfMpQuad { uint32 tag; uint8 pad04[8]; uint32 rgbc; uint8 pad10[20]; };
    struct SfMpPair { struct SfMpQuad q[2]; };
    struct SfMpItem { sint16 *text; uint8 pad04[8]; };
    struct SfMpLoc { uint8 pad00[2]; sint8 x; sint8 y; };
    extern sint32 sf_mpulse_cursor_80145DA4;
    extern uint32 sf_mpulse_tick_801169A4;
    extern struct SfMpPair *sf_mpulse_pairs_80146488;
    extern struct SfMpQuad *sf_mpulse_quad_80146484;
    extern sint16 sf_mpulse_level_80130C88;
    extern struct SfMpItem sf_mpulse_items_80145DB4[];
    extern sint16 sf_mpulse_text_8014640A[];
    extern struct SfMpLoc *sf_mpulse_maps_801460E0[20];
    extern struct SfMpLoc sf_mpulse_none_801460DC;
    extern sint32 sf_mpulse_rcos(sint32 a);
    extern void sf_mpulse_InterfacePlaceQuad(void *pair, sint32 xy, sint32 w, sint32 h);
    struct SfMpLoc *loc;
    sint32 size;
    sint32 xy;

    if (sf_mpulse_cursor_80145DA4 > 0) {
        sf_mpulse_pairs_80146488[sf_mpulse_cursor_80145DA4 - 1].q[0].rgbc = sf_MenuBlendColour(0x5C5CFF, 0xFFFF) | 0x28000000;
        sf_mpulse_quad_80146484->rgbc = sf_MenuBlendColour(0xA4A45C, 0xC05C00) | 0x28000000;
        if (sf_mpulse_cursor_80145DA4 != 0) {
            loc = sf_mpulse_maps_801460E0[sf_mpulse_level_80130C88]
                + (sf_mpulse_items_80145DB4[sf_mpulse_cursor_80145DA4].text - sf_mpulse_text_8014640A) / 2;
        } else {
            loc = &sf_mpulse_none_801460DC;
        }
        if (sf_mpulse_pairs_80146488[sf_mpulse_cursor_80145DA4 - 1].q[0].tag != 0) {
            xy = ((loc->x - 57) & 0xFFFF) | ((loc->y - 5) << 16);
            size = (sf_mpulse_tick_801169A4 >> 1) & 3;
            if (size >= 2) {
                size = 5 - size;
            } else {
                size = size + 1;
            }
            sf_mpulse_InterfacePlaceQuad(&sf_mpulse_pairs_80146488[sf_mpulse_cursor_80145DA4 - 1],
                xy, size, size);
        }
        return;
    }
    sf_mpulse_quad_80146484->rgbc = sf_MenuBlendColour(0x5CFFFF, 0x5CFF) | 0x28000000;
}

/* MENU 0x8013E9A8; authored name. Menu heading: when the (page, sub-page) pair changes, removes the old heading window (deferred for page 9), then builds "page - sub-page" (or the page label alone) with sprintf/strcpy, adds it to the heading window with noise and asserts the text pool did not overflow. FORCED (register_hint, shaping_local): see the FORCED comments in the body. */
void sf_MenuRefreshHeading(sint32 first, sint32 second)
{
    extern sint32 sf_mhead_cur_801463CC[];
    extern uint8 sf_mhead_window_80145DA2;
    extern char *sf_mhead_labels_80145D30[];
    extern char sf_mhead_format_8013DD78[];
    extern char sf_mhead_file_8013DD84[];
    extern uint8 *sf_mhead_pool_80146458;
    extern void sf_mhead_TextRemoveWindow(uint8 window);
    extern void sf_mhead_TextRemoveWindowNow(uint8 window);
    extern sint32 sf_mhead_sprintf(char *out, char *format, ...);
    extern char *sf_mhead_strcpy(char *out, char *text);
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern uint8 sf_mhead_TextAddWindow(sint32 x, sint32 y, sint32 w, sint32 h);
    extern void sf_mhead_TextSetWindowColor(uint8 window, sint32 r, sint32 g, sint32 b);
#endif
    extern void sf_mhead_TextSetWindowJustification(uint8 window, sint32 justify);
    extern uint16 sf_mhead_TextAddString(uint8 window, char *text, sint32 limit, void *pool);
    extern void sf_mhead_TextStringMakeNoise(uint16 id, sint32 a);
    extern sint32 sf_mhead_TextStringLength(uint16 id, sint32 a);
    extern void sf_mhead_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    /* FORCED: shaping_local - the pointer local current (used for both elements of the pair) only shapes codegen: indexing
       sf_mhead_cur_801463CC directly gives 94/98 words (the first store moves after the window test); with current but without
       the register hint below: 96/98 words. */
    sint32 *current = sf_mhead_cur_801463CC;
    char title[40];
    uint16 id;
    uint8 *pool;

    if (current[0] == first && current[1] == second) {
        return;
    }
    current[0] = first;
    current[1] = second;
    if (sf_mhead_window_80145DA2 != 255) {
        /* FORCED: register_hint - retail tests first == 9 with the constant in v1 (li v1,9); natural C puts it in v0 (best natural 96/98 words) */
        register sint32 nine asm("$3") = 9;
        if (first == nine) {
            sf_mhead_TextRemoveWindow(sf_mhead_window_80145DA2);
        } else {
            sf_mhead_TextRemoveWindowNow(sf_mhead_window_80145DA2);
        }
    }
    if (first == 9) {
        return;
    }
    if (second != 9) {
        sf_mhead_sprintf(title, sf_mhead_format_8013DD78, sf_mhead_labels_80145D30[first], sf_mhead_labels_80145D30[second]);
    } else {
        sf_mhead_strcpy(title, sf_mhead_labels_80145D30[first]);
    }
    pool = sf_mhead_pool_80146458;
#if defined(SF_VERSION_PAL_E)
    sf_mhead_window_80145DA2 = sf_mhead_TextAddWindow(-140, 80, 165, 10);
    sf_mhead_TextSetWindowColor(sf_mhead_window_80145DA2, 130, 160, 200);
#elif SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    if (first == 7) {
        sf_mhead_window_80145DA2 = sf_mhead_TextAddWindow(-140, 72, 165, 18);
    } else {
        sf_mhead_window_80145DA2 = sf_mhead_TextAddWindow(-140, 80, 165, 10);
    }
    sf_mhead_TextSetWindowColor(sf_mhead_window_80145DA2, 130, 160, 200);
#endif
    sf_mhead_TextSetWindowJustification(sf_mhead_window_80145DA2, 0);
    id = sf_mhead_TextAddString(sf_mhead_window_80145DA2, title, -1, pool);
    sf_mhead_TextStringMakeNoise(id, 1);
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    pool += sf_mhead_TextStringLength(id, 1) * 44;
    if (pool > sf_mhead_pool_80146458 + SF_MENU_HEADING_SPRITES * 44)
#else
    if (pool + sf_mhead_TextStringLength(id, 1) * 44 > sf_mhead_pool_80146458 + SF_MENU_HEADING_SPRITES * 44)
#endif
    {
        sf_mhead_EGSDebugAssert(1, 0, sf_mhead_file_8013DD84, SF_MENU_LINE_HEADING);
    }
}

/* Prototype menu.c static inline BitTest (MrSapps/UnfilteredSyphon menu.c, orientation): tests bit n of a bit string whose base may be unaligned (pad buttons are tested through the address of a uint16). Inline only (emits no code of its own); supplied to the MenuJoyMapHandleInput row through "inline_helpers". */
static inline uint32 sf_BitTest(void *base, sint32 n)
{
    uint32 *words = base;
    sint32 bit = n;
    sint32 misalign = (uint32)base & 3;
    sint32 word;
    uint32 mask;

    if (misalign) {
        bit = n + misalign * 8;
        words = (uint32 *)((uint32)base & ~3);
    }
    word = bit >> 5;
    mask = 1 << (bit & 0x1F);
    return words[word] & mask;
}

/* Prototype menu.c static inline BitTestAt (MrSapps/UnfilteredSyphon menu.c, orientation): BitTest with the bit index adjusted in place. Inline only (emits no code of its own); supplied to the MenuJoyMapHandleInput row through "inline_helpers". */
static inline uint32 sf_BitTestAt(void *base, sint32 bit)
{
    uint32 *words = base;
    sint32 misalign = (uint32)base & 3;
    sint32 word;
    uint32 mask;

    if (misalign) {
        bit = bit + misalign * 8;
        words = (uint32 *)((uint32)base & ~3);
    }
    word = bit >> 5;
    mask = 1 << (bit & 0x1F);
    return words[word] & mask;
}

/* Prototype menu.c static inline BitSet (MrSapps/UnfilteredSyphon menu.c, orientation): sets bit n of a bit string whose base may be unaligned. Inline only (emits no code of its own); supplied to the MenuJoyMapHandleInput row through "inline_helpers". */
static inline void sf_BitSet(void *base, sint32 n)
{
    uint32 *words = base;
    sint32 bit = n;
    sint32 misalign = (uint32)base & 3;
    sint32 word;
    uint32 mask;

    if (misalign) {
        bit = n + misalign * 8;
        words = (uint32 *)((uint32)base & ~3);
    }
    word = bit >> 5;
    mask = 1 << (bit & 0x1F);
    words[word] |= mask;
}

/* MENU 0x80141E88; authored name; prototype counterpart func_8013BBE4 (MrSapps/UnfilteredSyphon menu.c, orientation; retail decides). Joystick-config page input (14-entry jump table 0x8013DE74 on the cursor): button rows 4-12 rebind the pressed button (retail scans 8 buttons and plays the menu sound), rows 0/1 toggle vibration and flight controls, row 2 cycles the preset maps, row 13 is the accept/default/cancel prompt (accept checks that every action is bound, otherwise moves the cursor to the first unbound one) with retail colours and sounds; retail pops the menu on button 4 only. Clean C with the prototype inline helpers BitTest, BitTestAt and BitSet (inline_helpers). */
void sf_MenuJoyMapHandleInput(uint16 pressed)
{
    struct MenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_menu_cursor_80145DA4;
    extern struct MenuItem sf_menu_joy_items_801461C0[SF_MENU_PAD_LAST + 1];
    extern char sf_menu_text_8013D634[];
    extern uint8 sf_menu_code_801463D4[9];
    extern uint8 sf_menu_codes_801463E0[2][9];
    extern uint32 sf_menu_joystate_801463F4;
    extern char *sf_menu_gButtonStrings_8010BB18[9];
    extern char *sf_menu_code_names_80145D8C[3];
    extern sint32 sf_menu_gJoyMap_8010BAF4[9];
    extern void MenuPopMenu(void);
    extern uint16 TextReplaceString(uint16 id, char *text);
    extern uint32 MenuMatchCheatCode(void);
    extern void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    extern sint32 EGSDeviceControllerVibrate(sint32 mode, sint32 a, sint32 b);
    extern void MenuColorToggleText(void *item, sint32 enabled, sint32 frame);
    extern void JoystickSetFlightControls(sint32 on);
    extern void GameSysJoystickInit(void);
    extern void MenuSetupJoyMapItems(void);
    extern void MenuMoveJoyMapCursor(sint32 cursor);
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    extern sint16 *TextStringRect(uint16 text, sint32 a);
    struct MenuItem *item = &sf_menu_joy_items_801461C0[sf_menu_cursor_80145DA4];
    uint32 used;
    sint32 i;
    uint32 n;
    sint32 action;

    if (sf_menu_cursor_80145DA4 < 4) {
        if (sf_BitTest(&pressed, 4)) {
            MenuPopMenu();
            return;
        }
    }
    switch (sf_menu_cursor_80145DA4) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    case 12:
#endif
        action = sf_menu_cursor_80145DA4 - 4;
        for (i = 0; i < 8; i++) {
            if (sf_BitTest(&pressed, i)) {
                uint8 old = sf_menu_code_801463D4[i];
                sint32 j;

                if (old != action && old != 0xFF) {
                    sf_menu_joy_items_801461C0[old + 4].textIds[1] =
                        TextReplaceString(sf_menu_joy_items_801461C0[old + 4].textIds[1], sf_menu_text_8013D634);
                }
                for (j = 0; j < 9; j++) {
                    if (sf_menu_code_801463D4[j] == action) {
                        sf_menu_code_801463D4[j] = 0xFF;
                    }
                }
                sf_menu_code_801463D4[i] = action;
                item->textIds[1] = TextReplaceString(item->textIds[1], sf_menu_gButtonStrings_8010BB18[i]);
                item = &sf_menu_joy_items_801461C0[2];
                item->textIds[1] = TextReplaceString(item->textIds[1], sf_menu_code_names_80145D8C[MenuMatchCheatCode()]);
                SysPlaySong(5, 2, 0, 0);
            }
        }
        sf_menu_joystate_801463F4 = 0;
        break;
    case 0:
        if (sf_BitTest(&pressed, 13)) {
            EGSDeviceControllerVibrate(4, 0, 0);
            MenuColorToggleText(item, 0, 1);
            SysPlaySong(5, 2, 0, 0);
        } else if (sf_BitTest(&pressed, 15)) {
            EGSDeviceControllerVibrate(3, 0, 0);
            MenuColorToggleText(item, 1, 1);
            SysPlaySong(5, 2, 0, 0);
        }
        sf_menu_joystate_801463F4 = 0;
        break;
    case 1:
        if (sf_BitTest(&pressed, 13)) {
            JoystickSetFlightControls(0);
            MenuColorToggleText(item, 0, 1);
            SysPlaySong(5, 2, 0, 0);
        } else if (sf_BitTest(&pressed, 15)) {
            JoystickSetFlightControls(1);
            MenuColorToggleText(item, 1, 1);
            SysPlaySong(5, 2, 0, 0);
        }
        sf_menu_joystate_801463F4 = 0;
        break;
    case 2:
        sf_menu_joystate_801463F4 = 0;
        n = MenuMatchCheatCode();
        if (sf_BitTest(&pressed, 13)) {
            n++;
        }
        if (sf_BitTest(&pressed, 15)) {
            n--;
        }
        if (n < 2) {
            for (i = 0; i < 9; i++) {
                sf_menu_gJoyMap_8010BAF4[i] = sf_menu_codes_801463E0[n][i];
            }
            GameSysJoystickInit();
            MenuSetupJoyMapItems();
        }
        break;
    case SF_MENU_PAD_LAST:
        if (sf_BitTest(&pressed, 6)) {
            switch (sf_menu_joystate_801463F4) {
            case 2:
                for (i = 0; i < 9; i++) {
                    sf_menu_gJoyMap_8010BAF4[i] = sf_menu_codes_801463E0[0][i];
                }
                MenuSetupJoyMapItems();
                break;
            case 1:
                used = 0;
                for (i = 0; i < 9; i++) {
                    if (sf_menu_code_801463D4[i] != 0xFF) {
                        sf_BitSet(&used, sf_menu_code_801463D4[i]);
                    }
                }
                for (i = 0; i < 9; i++) {
                    if (!sf_BitTestAt(&used, i)) {
                        break;
                    }
                }
                if (i == 9) {
                    for (i = 0; i < 9; i++) {
                        sf_menu_gJoyMap_8010BAF4[i] = sf_menu_code_801463D4[i];
                    }
                    GameSysJoystickInit();
                    MenuPopMenu();
                } else {
                    MenuMoveJoyMapCursor(i + 4);
                }
                break;
            case 0:
                MenuSetupJoyMapItems();
                MenuMoveJoyMapCursor(2);
                break;
            }
            break;
        }
        if (sf_BitTest(&pressed, 13)) {
            switch (sf_menu_joystate_801463F4) {
            case 0:
                sf_menu_joystate_801463F4 = 1;
                TextSetStringIntensity(item->textIds[0], 110, 130, 200);
                TextSetStringIntensity(item->textIds[1], 140, 240, 140);
                SysPlaySong(5, 2, 0, 0);
                break;
            case 1:
                sf_menu_joystate_801463F4 = 2;
                TextSetStringIntensity(item->textIds[1], 110, 130, 200);
                TextSetStringIntensity(item->textIds[2], 240, 140, 140);
                SysPlaySong(5, 2, 0, 0);
                break;
            }
        } else if (sf_BitTest(&pressed, 15)) {
            switch (sf_menu_joystate_801463F4) {
            case 1:
                sf_menu_joystate_801463F4 = 0;
                TextSetStringIntensity(item->textIds[0], 240, 140, 140);
                TextSetStringIntensity(item->textIds[1], 110, 130, 200);
                SysPlaySong(5, 2, 0, 0);
                break;
            case 2:
                sf_menu_joystate_801463F4 = 1;
                TextSetStringIntensity(item->textIds[1], 140, 240, 140);
                TextSetStringIntensity(item->textIds[2], 110, 130, 200);
                SysPlaySong(5, 2, 0, 0);
                break;
            }
        }
        MenuDrawFrame(TextStringRect(item->textIds[sf_menu_joystate_801463F4], 0));
        break;
    case 3:
        break;
    }
}

/* MENU 0x80142950; authored name (guess: the prototype counterpart is func_8013C530 of MrSapps/UnfilteredSyphon menu.c, the pad/repeat driver, orientation only, not in SIPHON.MAP; retail decides). Reads pad 1 once per menu tick: on a disconnected pad shows the prompt; otherwise edge-detects the buttons with the prototype's inlined BitTest (the existing BitTest definition of this file, row inline_helpers), closes or pops the menu, handles the cheat entry, turns held directions into repeated steps (delay/step counters), then dispatches the direction on the current menu through the 12-entry menu table and the 5-entry direction table (rodata 0x8013DEAC, 17 contiguous entries plus the four trailing pad bytes): list cursors, volume/options, cheats, briefing objectives, the joystick map and (retail) the map-position nudges, which move the map source and the screen origin through unsized array views (retail keeps both addresses in registers and shares the case tails). */
void sf_MenuReadPad(void)
{
    struct SfMpadPad { uint8 status_00; uint8 opaque01[3]; uint16 buttons_04; };
    struct SfMpadCode { uint8 menu; uint8 cursor; uint16 buttons; };
    extern uint32 sf_mpad_tick_801169A4;
    extern uint32 sf_mpad_wait_80146290;
    extern char *sf_mpad_prompt_80145D5C;
    extern uint16 sf_mpad_held_801463FC;
    extern uint16 sf_mpad_ticks_801463FE;
    extern uint16 sf_mpad_count_80146400;
    extern uint16 sf_mpad_delay_80146402;
    extern uint16 sf_mpad_step_80146404;
    extern sint32 sf_mpad_lastdir_801463F8;
    extern sint32 sf_mpad_menu_8014629C;
    extern sint32 sf_mpad_cursor_80145DA4;
    extern uint8 sf_mpad_depth_801462A0;
    extern void (*const sf_mpad_move_8013DD44[14])(sint32 cursor);
    extern void (*sf_mpad_select_801462EC[14])(void);
    extern struct SfMpadCode sf_mpad_codes_801463BC[4];
    extern sint16 sf_mpad_srcx_8011658C[];
    extern sint16 sf_mpad_srcy_8011658E[];
    extern uint16 sf_mpad_originx_8012C7B0[];
    extern uint16 sf_mpad_originy_8012C7B2[];
    extern sint32 sf_mpad_EGSDeviceControllerRead(void *out, uint32 port);
    extern void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    extern void MenuShowMessage(char *msg, uint32 type, sint32 cursor, void (*done)(sint32 yes));
    extern void MenuClose(void);
    extern void MenuPopMenu(void);
    extern sint32 MenuDisableCheat(void);
    extern sint32 MenuEnableCheat(void);
    extern sint32 MenuAdjustAudioOption(sint32 delta);
    extern void MenuSetListCursor(sint32 cursor);
    extern void MenuMainSelect(void);
    extern void MenuSwitchTo(sint32 menu);
    extern void MenuJoyMapHandleInput(uint16 pressed);
    extern void MenuSelectBriefingObjective(sint32 cursor);
    extern void MenuApplyCheatCode(sint32 action);
    struct SfMpadPad *pad;
    uint16 pressed;
    sint32 dir = 0;
    sint32 handled;
    uint16 buttons;
    uint32 i;

    if (sf_mpad_tick_801169A4 < sf_mpad_wait_80146290) {
        return;
    }
    sf_mpad_EGSDeviceControllerRead(&pad, 0);
    if (pad->status_00 == 0xFF) {
        if (sf_mpad_held_801463FC != 0xFFFF) {
            sf_mpad_held_801463FC = 0xFFFF;
            MenuShowMessage(sf_mpad_prompt_80145D5C, 0, 0, 0);
        }
        return;
    }
    buttons = pad->buttons_04;
    if (sf_mpad_tick_801169A4 == sf_mpad_wait_80146290) {
        sf_mpad_held_801463FC = buttons;
        return;
    }
    if (!(buttons & sf_mpad_held_801463FC)) {
        pressed = buttons & ~sf_mpad_held_801463FC;
    } else {
        pressed = 0;
    }
    if (sf_BitTest(&pressed, 11) || (sf_BitTest(&pressed, 4) && sf_mpad_depth_801462A0 == 0)) {
        MenuClose();
        return;
    }

    if (sf_BitTest(&pressed, 14)) {
        dir = 4;
    }
    if (sf_BitTest(&pressed, 12)) {
        if (dir == 4) {
            dir = 0;
        } else {
            dir = 3;
        }
    }
    if (dir == 0) {
        if (sf_BitTest(&pressed, 15)) {
            dir = 1;
        }
        if (sf_BitTest(&pressed, 13)) {
            if (dir == 1) {
                dir = 0;
            } else {
                dir = 2;
            }
        }
    }

    if (pressed != 0) {
        handled = 0;
        if (sf_mpad_menu_8014629C == 11 && (dir == 3 || dir == 4)) {
            MenuPopMenu();
        }
        if (dir == 4) {
            sf_mpad_move_8013DD44[sf_mpad_menu_8014629C](sf_mpad_cursor_80145DA4 + 1);
        }
        if (dir == 3) {
            sf_mpad_move_8013DD44[sf_mpad_menu_8014629C](sf_mpad_cursor_80145DA4 - 1);
        }
        switch (sf_mpad_menu_8014629C) {
        case 1:
            if (dir == 2) {
                handled = MenuDisableCheat();
            }
            if (dir == 1) {
                handled = MenuEnableCheat();
            }
            break;
        case 3:
            if (dir == 2) {
                handled = MenuAdjustAudioOption(sf_mpad_step_80146404);
            }
            if (dir == 1) {
                handled = MenuAdjustAudioOption(-sf_mpad_step_80146404);
            }
            break;
        case 5:
            if (dir == 2) {
                MenuSetListCursor(sf_mpad_cursor_80145DA4 + 1);
            }
            if (dir == 1) {
                MenuSetListCursor(sf_mpad_cursor_80145DA4 - 1);
            }
            handled = 1;
            break;
        case 4:
        case 8:
        case 11:
            handled = 1;
            break;
        case 12:
            switch (dir) {
            case 0:
                break;
            case 3:
                if (sf_mpad_srcy_8011658E[0] > -16) {
                    sf_mpad_srcy_8011658E[0]--;
                    sf_mpad_originy_8012C7B2[0]--;
                }
                break;
            case 4:
                if (sf_mpad_srcy_8011658E[0] < 16) {
                    sf_mpad_srcy_8011658E[0]++;
                    sf_mpad_originy_8012C7B2[0]++;
                }
                break;
            case 1:
                if (sf_mpad_srcx_8011658C[0] > -16) {
                    sf_mpad_srcx_8011658C[0]--;
                    sf_mpad_originx_8012C7B0[0]--;
                }
                break;
            case 2:
                if (sf_mpad_srcx_8011658C[0] < 16) {
                    sf_mpad_srcx_8011658C[0]++;
                    sf_mpad_originx_8012C7B0[0]++;
                }
                break;
            }
            if (dir != 0) {
                SysPlaySong(5, 2, 0, 0);
            }
            handled = 1;
            break;
        }
        if (!handled) {
            if (sf_mpad_menu_8014629C == 0) {
                if (dir == 1) {
                    MenuMainSelect();
                }
            } else if (dir == 2) {
                while (sf_mpad_depth_801462A0 != 0) {
                    MenuPopMenu();
                }
                if (sf_mpad_menu_8014629C != 0) {
                    MenuSwitchTo(0);
                }
            }
        }
        sf_mpad_ticks_801463FE = 0;
        if (sf_mpad_menu_8014629C == 4) {
            MenuJoyMapHandleInput(pressed);
        } else if (dir == 0) {
            if (sf_BitTest(&pressed, 4)) {
                if (sf_mpad_menu_8014629C == 11) {
                    MenuSelectBriefingObjective(sf_mpad_cursor_80145DA4 - 1);
                } else {
                    MenuPopMenu();
                }
            }
            if (sf_mpad_select_801462EC[sf_mpad_menu_8014629C] != 0 && sf_BitTest(&pressed, 6)) {
                buttons |= 0x800;
                sf_mpad_select_801462EC[sf_mpad_menu_8014629C]();
            }
        }
    }

    if (buttons & 0xF000) {
        if (sf_mpad_held_801463FC != 0 || sf_mpad_lastdir_801463F8 == dir) {
            sf_mpad_held_801463FC = buttons;
            if (++sf_mpad_ticks_801463FE > sf_mpad_delay_80146402) {
                sf_mpad_ticks_801463FE = 0;
                if (sf_mpad_menu_8014629C == 3 && sf_mpad_cursor_80145DA4 >= 4 && sf_mpad_cursor_80145DA4 <= 6) {
                    sf_mpad_count_80146400++;
                }
                sf_mpad_held_801463FC &= 0xFFF;
            }
            if (sf_mpad_count_80146400 >= 5) {
                if (sf_mpad_delay_80146402 != 0) {
                    sf_mpad_count_80146400 = 0;
                    sf_mpad_delay_80146402--;
                } else {
                    sf_mpad_step_80146404 = (sf_mpad_count_80146400 >> 4) + 2;
                }
            }
        } else {
            sf_mpad_held_801463FC = buttons;
            sf_mpad_ticks_801463FE = 0;
            sf_mpad_count_80146400 = 0;
            sf_mpad_step_80146404 = 1;
            sf_mpad_lastdir_801463F8 = dir;
            if (sf_mpad_menu_8014629C == 12) {
                sf_mpad_delay_80146402 = 1;
            } else if (dir == 1 || dir == 2) {
                if (sf_mpad_menu_8014629C == 3 && sf_mpad_cursor_80145DA4 >= 4 && sf_mpad_cursor_80145DA4 <= 6) {
                    sf_mpad_delay_80146402 = 1;
                } else {
                    sf_mpad_delay_80146402 = 0xFFFF;
                }
            } else {
                sf_mpad_delay_80146402 = 6;
            }
        }
    } else {
        sf_mpad_held_801463FC = buttons;
        sf_mpad_lastdir_801463F8 = 0;
        sf_mpad_count_80146400 = 0;
    }
    for (i = 0; i < sizeof(sf_mpad_codes_801463BC) / sizeof(sf_mpad_codes_801463BC[0]); i++) {
        struct SfMpadCode *code = &sf_mpad_codes_801463BC[i];

        if (sf_mpad_menu_8014629C == code->menu && sf_mpad_cursor_80145DA4 == code->cursor && buttons == code->buttons) {
            sf_mpad_select_801462EC[sf_mpad_menu_8014629C]();
            MenuApplyCheatCode(i);
        }
    }
}
