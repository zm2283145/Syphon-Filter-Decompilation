/* Guest twins of the TITLE.OVL counterpart routines in src/overlays/title.c. */
#include "sf/overlay_title_us.h"

#ifdef SF_PS1_MATCHING
/* TITLE 0x80149328; indexed RGB updates follow MrSapps/UnfilteredSyphon 76bbd940. */
void sf_TitleUpdateCardMenuSprites(void)
{
    extern int32_t sf_title_card_selection;
    extern int32_t sf_title_card_result;
    extern uint8_t sf_title_card_menu_visible;
    extern uint32_t sf_title_card_menu_age;
    extern struct SfTitleSprite sf_title_card_menu_sprites[4];
    extern int32_t sf_title_card_next_mode;
    extern uint32_t sf_title_saved_options[9];
    extern uint32_t sf_title_live_options[9];
    extern void TitleStopMovieSprites(void);
    extern void TitleCardShutdown(void);
    extern void JoystickSetFlightControls(int32_t);
    struct SfTitleRGB c;
    int32_t i;

    if (sf_title_card_selection == 1 && sf_title_card_result != 0)
        sf_title_card_selection = 0;
    if (sf_title_card_menu_visible) {
        for (i = 0; i < SF_TITLE_MENU_PICTURES; ++i) {
            TitleSpriteGetRGB(&c, &sf_title_card_menu_sprites[i]);
            if ((i == 1 && sf_title_card_result != 0) ||
                (i == SF_TITLE_MENU_PICTURES - 1 && sf_title_card_result != 7) ||
                sf_title_card_menu_age >= 629) {
                if (!c.r)
                    continue;
                if (c.r >= 11)
                    c.r -= 10;
                else
                    c.r = 0;
                c.g = c.b = c.r;
                TitleSpritePutRGB(&sf_title_card_menu_sprites[i], &c);
                continue;
            } else if (i == sf_title_card_selection) {
                if (c.r == 200)
                    continue;
                if (c.r < 190)
                    c.r += 10;
                else
                    c.r = 200;
                c.g = c.b = c.r;
                TitleSpritePutRGB(&sf_title_card_menu_sprites[i], &c);
                continue;
            } else {
                if (c.r == 70)
                    continue;
                if (c.r >= 81)
                    c.r -= 10;
                else if (c.r < 60)
                    c.r += 10;
                else
                    c.r = 70;
            }
            c.g = c.b = c.r;
            TitleSpritePutRGB(&sf_title_card_menu_sprites[i], &c);
        }
    } else {
        uint32_t *dst, *src;
        TitleStopMovieSprites();
        TitleCardShutdown();
        sf_title_card_next_mode = 11;
        i = 0;
        dst = sf_title_live_options;
        src = sf_title_saved_options;
        do {
            *dst++ = *src++;
        } while (++i < 9);
#if defined(SF_VERSION_NTSC_J)
        JoystickSetFlightControls(0);
#else
        JoystickSetFlightControls(1);
#endif
    }
}

/* PAL only, Italian 0x80148B90; authored name. The US title has no such routine.
 * Card failure callback: creates the card file. */
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
void sf_TitleCreateMissingCardFile(void)
{
    extern void sf_TitleCreateCardFileConfirm(sint32 yes);

    sf_TitleCreateCardFileConfirm(1);
}
#endif

/* TITLE 0x80147F28; see CardOverwriteAnswered in MrSapps/UnfilteredSyphon 76bbd940. */
void sf_TitleWriteSaveSlot(int32_t confirmed)
{
    struct TitleSummary {
        int32_t levels[5];
        int32_t display_levels[5];
        int16_t last;
        int16_t last_copy;
        uint32_t times[5];
        uint32_t display_times[5];
    };
    extern int32_t sf_title_slot_8014A808;
    extern int32_t sf_title_mode_depth_8014A8EC;
    extern uint16_t gSysInfo[];
    extern struct TitleSummary sf_title_slot_records_8014B470;
    extern char sf_title_save_name_80146D10[];
    extern char sf_title_text_80146D04[];
    extern void SaveBuildMemoryCardBlock(void);
    extern void SaveGetMemoryCardBlock(uint32_t **block, uint32_t *size, uint32_t *word);
    extern int32_t sf_title_MemCardSync(int32_t mode, int32_t *command, int32_t *result);
    extern int32_t sf_title_MemCardWriteFile(int32_t channel, char *name, uint8_t *data, int32_t offset, int32_t bytes);
    extern void TitleQueueMode10(void);
    extern void TitleQueueCardOp(int32_t op);
    extern void TitleModePop(void);
    uint32_t *data;
    uint32_t bytes, ticks;
    int32_t offset, slot;

    if (confirmed) {
        SaveBuildMemoryCardBlock();
        SaveGetMemoryCardBlock(&data, &bytes, &ticks);
        offset = bytes * sf_title_slot_8014A808 + 640;
        sf_title_MemCardSync(0, 0, 0);
        if (!sf_title_MemCardWriteFile(0, sf_title_save_name_80146D10, (uint8_t *)data, offset, bytes))
            EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_SAVE_WRITE);
        slot = sf_title_slot_8014A808;
        mCardSuccessCallback = (uint32_t)(uintptr_t)TitleQueueMode10;
        sf_title_slot_records_8014B470.levels[slot] = (int16_t)gSysInfo[0];
        sf_title_slot_records_8014B470.display_levels[slot] = (int16_t)gSysInfo[0];
        sf_title_slot_records_8014B470.times[slot] = ticks;
        sf_title_slot_records_8014B470.display_times[slot] = ticks;
        TitleQueueCardOp(8);
        TitleQueueCardOp(3);
    } else {
        while (sf_title_mode_depth_8014A8EC >= 2)
            TitleModePop();
    }
}
#endif

void sf_TitleSetupCardScreen(void)
{
    struct SfTiQuad { uint8 bytes[36]; };
    extern void sf_title_InterfaceForceOff(void);
    extern uint8 sf_title_TextAddWindow(sint32 x, sint32 y, sint32 w, sint32 h);
    extern void sf_title_EGSDisplayFadeFull(void);
    extern void sf_title_EGSDisplayFade(sint32 start, sint32 end, sint32 step);
    extern void sf_title_movie_func_8013F52C(void);
    extern void sf_TitleQueueCardOp(sint32 op);
    extern void *sf_title_EGSDisplayPacketAreaMalloc(uint32 bytes);
    extern void sf_title_TextSpriteInitialize(void *sprites, sint32 count);
    extern void sf_title_EGSDisplayBuildPoly4F(struct SfTiQuad *poly, uint32 color, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_title_EGSDisplayAddPoly(uint32 camera, struct SfTiQuad *poly);
    extern uint8 sf_title_window_8014A810, sf_title_window_8014A811;
    extern sint32 sf_title_mode_depth_8014A8EC, sf_title_card_state_8014A818;
    extern void *sf_title_sprites_8014B5A0;
    extern uint8 sf_title_static_sprites_8014B088[];
    extern struct SfTiQuad sf_title_poly_8014B064;
    extern uint32 sf_title_poly_depth_8014B068;
    extern uint8 sf_title_poly_flags_8014B073;
    extern uint32 sf_title_gTextCamera;
    extern sint32 sf_title_selection_8014B240[6];
    struct SfTiQuad *poly;
    sint32 *first;
    sint32 *second;
    sint32 i;

    sf_title_InterfaceForceOff();
    sf_title_window_8014A810 = sf_title_TextAddWindow(-106, -38, 204, 79);
    sf_title_window_8014A811 = sf_title_TextAddWindow(0, -22, 98, 63);
    sf_title_EGSDisplayFadeFull();
    sf_title_EGSDisplayFade(-1, 51, 0);
    sf_title_mode_depth_8014A8EC = 0;
    sf_title_movie_func_8013F52C();
    sf_title_card_state_8014A818 = 7;
    sf_TitleQueueCardOp(1);
    sf_title_sprites_8014B5A0 = sf_title_EGSDisplayPacketAreaMalloc(SF_TITLE_BUFFER_BYTES);
    sf_title_TextSpriteInitialize(sf_title_sprites_8014B5A0, 210);
    sf_title_TextSpriteInitialize(sf_title_static_sprites_8014B088, SF_TITLE_FIXED_SPRITES);
    poly = &sf_title_poly_8014B064;
    sf_title_EGSDisplayBuildPoly4F(poly, 0xB46450, 0, 0, 0, 0);
    sf_title_poly_depth_8014B068 = 1;
    sf_title_poly_flags_8014B073 |= 2;
    sf_title_EGSDisplayAddPoly(sf_title_gTextCamera, poly);
    first = sf_title_selection_8014B240;
    second = first + 1;
    for (i = 0; i < 3; i++) {
        second[i * 2] = 0;
        first[i * 2] = 0;
    }
}

void sf_TitlePlayIntro(void)
{
    struct SfTiSprite { uint8 bytes[44]; };
    struct SfTiMovie { uint8 bytes[156]; };
    extern sint32 sf_title_InterfaceSetMode(sint32 mode);
    extern void sf_title_InterfaceForceOff(void);
    extern uint8 InterfaceAnimate(void);
    extern sint32 sf_title_EGSDisplayAddSprite(uint32 camera, struct SfTiSprite *sprite);
    extern void sf_title_SysPlayIntroMovie(struct SfTiMovie *movie);
    extern void EGSDisplayTextOverMovies(uint8 on);
    extern void EGSDeviceControllerVibrate(sint32 port, sint32 small, sint32 large);
    extern sint32 sf_title_selection_8014B240[6];
    extern sint32 sf_title_first_sprite_used_8014B518;
    extern struct SfTiSprite sf_title_movie_sprites_8014B4F0[SF_TITLE_MENU_PICTURES];
    extern uint32 sf_title_gTextCamera;
    extern struct SfTiMovie sf_title_intro_movie_8014A6CC;
    extern uint8 SfByte_801168D0;
    extern uint8 SfByte_801168D1;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern uint8 SfTitleVibrationWasOn; /* authored name: set when the demo starts */
#endif
#if defined(SF_VERSION_NTSC_J)
    extern sint32 sf_title_busy_8014A840;
#endif
    struct SfTiSprite *sprite;
    sint32 i;
    sint32 *selection;

#if defined(SF_VERSION_NTSC_J)
    sf_title_busy_8014A840 = 1;
#endif
    sf_title_InterfaceSetMode(0);
    sf_title_InterfaceForceOff();
    InterfaceAnimate();
    selection = sf_title_selection_8014B240;
    selection[1] = 0;
    selection[0] = 0;
    *(sint16 *)selection = 1;
    if (sf_title_first_sprite_used_8014B518 == 0) {
        i = 0;
        sprite = sf_title_movie_sprites_8014B4F0;
        do {
            sf_title_EGSDisplayAddSprite(sf_title_gTextCamera, sprite);
            sprite++;
            i++;
        } while (i < SF_TITLE_MENU_PICTURES);
    }
    sf_title_SysPlayIntroMovie(&sf_title_intro_movie_8014A6CC);
    EGSDisplayTextOverMovies(1);
    SfByte_801168D0 = 0;
    SfByte_801168D1 = 0;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    if (SfTitleVibrationWasOn)
#endif
        EGSDeviceControllerVibrate(3, 0, 0);
}

void sf_TitleSelectCardAction(void)
{
    extern sint32 sf_title_cur_item_8014A8F0;
    extern sint32 sf_title_card_state_8014A818;
    extern uint32 sf_title_mode_8014A8B0;
    extern void sf_TitleCardShutdown(void);
    extern sint32 sf_title_func_80148070(sint32 result);
    extern void sf_TitleQueueCardOp(sint32 op);
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern void TitleCreateMissingCardFile(void);
#endif
    sint32 state;

    SysPlaySong(5, 1, 0, 0);
    switch (sf_title_cur_item_8014A8F0) {
    case 0:
    default:
        sf_TitleCardShutdown();
        sf_title_mode_8014A8B0 = 10;
        break;
    case 1:
        state = sf_title_card_state_8014A818;
        if (state == 1)
            goto confirm;
        if (state == 0)
            goto open_slots;
        if (state == 4)
            goto format;
        goto report_card;
    }
    return;

confirm:
    sf_title_func_80148070(1);
#if defined(SF_VERSION_NTSC_J)
    sf_title_card_state_8014A818 = state;
#endif
    return;
format:
    sf_title_func_80148070(4);
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J) /* PAL goes on to read the card again */
    mCardFailedCallback = (uint32)TitleCreateMissingCardFile;
#else
    return;
#endif
report_card:
    sf_TitleQueueCardOp(3);
open_slots:
    sf_TitleQueueCardOp(7);
    sf_TitleQueueCardOp(5);
}

void sf_TitleMoveMenuHighlight(sint32 cursor)
{
    struct SfMoMenuEntry { sint32 count; char **strings; uint16 *textIds; };
    extern uint32 sf_title_mode_8014A8B0;
    extern sint32 sf_title_card_ready_8014A838;
    extern sint32 sf_title_menu_items_8014A8B4[7];
    extern struct SfMoMenuEntry *sf_title_menus_8014A8D0[8];
    extern sint32 sf_title_cur_item_8014A8F0;
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    extern void sf_title_func_80148610(uint16 text);
    uint32 mode = sf_title_mode_8014A8B0;
    sint32 count;
    uint16 *ids;

    if (mode == 1 && sf_title_card_ready_8014A838 != 2)
        return;
    count = sf_title_menu_items_8014A8B4[mode];
    ids = sf_title_menus_8014A8D0[mode][1].textIds;
    if (cursor < count && cursor >= 0) {
        TextSetStringIntensity(ids[sf_title_cur_item_8014A8F0], 0x6E, 0x82, 0xC8);
        sf_title_cur_item_8014A8F0 = cursor;
        TextSetStringIntensity(ids[cursor], 0xB4, 0xB4, 0xF0);
        sf_title_func_80148610(ids[sf_title_cur_item_8014A8F0]);
    }
}

void sf_TitleMoveSaveSlot(sint32 cursor)
{
    extern sint32 sf_title_card_state_8014A818;
    extern sint32 sf_title_cur_item_8014A8F0;
    extern uint32 sf_title_mode_8014A8B0;
    extern sint32 sf_title_menu_items_8014A8B4[7];
    extern sint32 sf_title_new_menu_8014B468;

    if (cursor == 1 && sf_title_card_state_8014A818)
        cursor = cursor - sf_title_cur_item_8014A8F0 + 1;
    if (cursor < sf_title_menu_items_8014A8B4[sf_title_mode_8014A8B0] && cursor >= 0) {
        if (!sf_title_new_menu_8014B468)
            SysPlaySong(5, 2, 0, 0);
        sf_title_cur_item_8014A8F0 = cursor;
    }
}

void sf_TitleSelectSaveSlot(void)
{
    extern sint32 sf_title_slot_count_8014A8C4;
    extern sint32 sf_title_cur_item_8014A8F0;
    extern sint32 sf_title_slot_8014A808;
    extern char sf_title_text_80146D04[];
    extern void sf_TitleModePush(uint32 mode);
    extern void sf_TitleModePop(void);

    if (sf_title_cur_item_8014A8F0 < sf_title_slot_count_8014A8C4 - 1) {
        SysPlaySong(5, 1, 0, 0);
        sf_title_slot_8014A808 = sf_title_cur_item_8014A8F0 - 1;
        if ((uint32)sf_title_slot_8014A808 >= 5)
            EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_SAVE_SLOT);
        sf_TitleModePush(5);
    } else {
        SysPlaySong(5, 0, 0, 0);
        sf_TitleResetState();
        sf_TitleModePop();
    }
}

/* TITLE 0x801473A4; authored name; prototype counterpart func_80141CE0 (selection rectangle target). */
void sf_TitleSetSelectionTarget(sint32 x, sint32 y, sint32 w, sint32 h)
{
    struct SfMoRect { sint16 x, y, w, h; };
#ifdef SF_PS1_MATCHING
    extern struct SfMoRect sf_title_selection_8014B240[3];
#define SF_MO_WORD(field) (*(sint32 *)&sf_title_selection_8014B240[1].field)
#else
#define sf_title_selection_8014B240 SF_DRAFT_PTR(struct SfMoRect, 0x8014B240u)
#define SF_MO_WORD_x (*SF_DRAFT_PTR(sint32, 0x8014B248u))
#define SF_MO_WORD_w (*SF_DRAFT_PTR(sint32, 0x8014B24Cu))
#define SF_MO_WORD(field) SF_MO_WORD_##field
#endif

    SF_MO_WORD(x) = ((x << 6) & 0xFFFF) | (y << 22);
    SF_MO_WORD(w) = ((w << 6) & 0xFFFF) | (h << 22);
    sf_title_selection_8014B240[2].x = (sf_title_selection_8014B240[1].x - sf_title_selection_8014B240[0].x) / 8;
    sf_title_selection_8014B240[2].y = (sf_title_selection_8014B240[1].y - sf_title_selection_8014B240[0].y) / 8;
    sf_title_selection_8014B240[2].w = (sf_title_selection_8014B240[1].w - sf_title_selection_8014B240[0].w) / 8;
    sf_title_selection_8014B240[2].h = (sf_title_selection_8014B240[1].h - sf_title_selection_8014B240[0].h) / 8;
#undef SF_MO_WORD
#ifndef SF_PS1_MATCHING
#undef SF_MO_WORD_x
#undef SF_MO_WORD_w
#endif
#ifndef SF_PS1_MATCHING
#undef sf_title_selection_8014B240
#endif
}

/* TITLE 0x8014748C; authored name; prototype counterpart func_80141DC8. */
void sf_TitleSlideSelection(void)
{
    struct SfMoRect { sint16 x, y, w, h; };
    struct SfMoPolyF4 { uint32 tag; uint32 rgb; sint32 xy0, xy1, xy2, xy3; };
#ifdef SF_PS1_MATCHING
    extern struct SfMoRect sf_title_selection_8014B240[3];
#else
#define sf_title_selection_8014B240 ((struct SfMoRect *)sf_draft_guest_ptr(0x8014B240u))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMoPolyF4 sf_title_highlight_8014B06C;
#else
#define sf_title_highlight_8014B06C (*(struct SfMoPolyF4 *)sf_draft_guest_ptr(0x8014B06Cu))
#endif
    sint32 x, y, x2, y2;

#define SF_MO_ABS(v) ((v) < 0 ? -(v) : (v))
#define SF_MO_SLIDE(f)                                                                                         \
    if (SF_MO_ABS(sf_title_selection_8014B240[2].f) > SF_MO_ABS(sf_title_selection_8014B240[0].f - sf_title_selection_8014B240[1].f)) { \
        sf_title_selection_8014B240[2].f = 0;                                                                   \
        sf_title_selection_8014B240[0].f = sf_title_selection_8014B240[1].f;                                    \
    } else {                                                                                                    \
        sf_title_selection_8014B240[0].f += sf_title_selection_8014B240[2].f;                                   \
    }
    SF_MO_SLIDE(x);
    SF_MO_SLIDE(y);
    SF_MO_SLIDE(w);
    SF_MO_SLIDE(h);
    x = sf_title_selection_8014B240[0].x >> 6;
    y = sf_title_selection_8014B240[0].y >> 6;
    x2 = x + (sf_title_selection_8014B240[0].w >> 6);
    y2 = y + (sf_title_selection_8014B240[0].h >> 6);
    sf_title_highlight_8014B06C.xy0 = (x & 0xFFFF) | (y << 16);
    sf_title_highlight_8014B06C.xy1 = (x2 & 0xFFFF) | (y << 16);
    sf_title_highlight_8014B06C.xy2 = (x & 0xFFFF) | (y2 << 16);
    sf_title_highlight_8014B06C.xy3 = (x2 & 0xFFFF) | (y2 << 16);
#undef SF_MO_SLIDE
#undef SF_MO_ABS
#ifndef SF_PS1_MATCHING
#undef sf_title_selection_8014B240
#undef sf_title_highlight_8014B06C
#endif
}

/* TITLE 0x80147B0C; authored name; prototype counterpart func_801423B0. Retail assert line 1104. */
void sf_TitleQueueCardOp(sint32 op)
{
    extern sint16 sf_title_card_tail_8014A814;
    extern sint16 sf_title_card_head_8014A816;
    extern sint32 sf_title_card_ops_8014A928[10];
    extern char sf_title_text_80146D04[];

    if (++sf_title_card_head_8014A816 >= 10) {
        sf_title_card_head_8014A816 = 0;
    }
    sf_title_card_ops_8014A928[sf_title_card_head_8014A816] = op;
    if (!(sf_title_card_head_8014A816 != sf_title_card_tail_8014A814)) EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_CARD_QUEUE);
}

/* TITLE 0x80147B90; authored name; prototype counterpart func_80142434. Retail empty-queue value 9. */
sint32 sf_TitleNextCardOp(void)
{
#ifdef SF_PS1_MATCHING
    extern sint16 sf_title_card_tail_8014A814;
#else
#define sf_title_card_tail_8014A814 (*(sint16 *)sf_draft_guest_ptr(0x8014A814u))
#endif
#ifdef SF_PS1_MATCHING
    extern sint16 sf_title_card_head_8014A816;
#else
#define sf_title_card_head_8014A816 (*(sint16 *)sf_draft_guest_ptr(0x8014A816u))
#endif
#ifdef SF_PS1_MATCHING
    extern sint32 sf_title_card_ops_8014A928[10];
#else
#define sf_title_card_ops_8014A928 ((sint32 *)sf_draft_guest_ptr(0x8014A928u))
#endif

    if (sf_title_card_tail_8014A814 == sf_title_card_head_8014A816) {
        return 9;
    }
    if (++sf_title_card_tail_8014A814 >= 10) {
        sf_title_card_tail_8014A814 = 0;
    }
    return sf_title_card_ops_8014A928[sf_title_card_tail_8014A814];
#ifndef SF_PS1_MATCHING
#undef sf_title_card_tail_8014A814
#undef sf_title_card_head_8014A816
#undef sf_title_card_ops_8014A928
#endif
}

/* TITLE 0x80148B1C; authored name; prototype counterpart func_80143084. Retail waits 40 ticks. */
void sf_TitleAdvanceAttractMovie(void)
{
    struct SfMoMovie { uint8 opaque[156]; };
    extern uint32 sf_title_gSystemTick;
    extern uint32 sf_title_movie_interrupt_8014A80C;
    extern uint32 sf_title_cur_item_8014A8F0;
    extern uint8 sf_title_movie_open_80141A20;
    extern struct SfMoMovie sf_title_movies_8014A4F8[3];
    extern void SysStopMovie(void);
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(struct SfMoMovie *movie);
    extern void sf_title_func_8014775C(uint32 mode);

    if (sf_title_gSystemTick >= sf_title_movie_interrupt_8014A80C && (sf_title_cur_item_8014A8F0 >= SF_TITLE_FIRST_SKIPPABLE || !sf_title_movie_open_80141A20)) {
        SysStopMovie();
        if (++sf_title_cur_item_8014A8F0 < SF_TITLE_ATTRACT_MOVIES) {
            UnpauseTerrainStream();
            SysPlayMovie(&sf_title_movies_8014A4F8[sf_title_cur_item_8014A8F0]);
            sf_title_movie_interrupt_8014A80C = sf_title_gSystemTick + 40;
        } else {
            sf_title_func_8014775C(0);
        }
    }
}

/* TITLE 0x80149048; authored name; prototype counterpart func_801435A8. Retail intensities differ. */
void sf_TitleHighlightMenu(void)
{
    struct SfMoMenuEntry { sint32 count; char **strings; uint16 *textIds; };
    extern uint32 sf_title_mode_8014A8B0;
    extern sint32 sf_title_menu_items_8014A8B4[7];
    extern struct SfMoMenuEntry *sf_title_menus_8014A8D0[8];
    extern sint32 sf_title_cur_item_8014A8F0;
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    struct SfMoMenuEntry *menu;
    sint32 i;

    menu = sf_title_menus_8014A8D0[sf_title_mode_8014A8B0];
    TextSetStringIntensity(*menu[0].textIds, 0xB4, 0xB4, 0xF0);
    menu++;
    if (sf_title_menu_items_8014A8B4[sf_title_mode_8014A8B0] >= 2 && menu->count >= 2) {
        for (i = 0; i < menu->count; i++) {
            if (i == sf_title_cur_item_8014A8F0) {
                TextSetStringIntensity(menu->textIds[i], 0xB4, 0xB4, 0xF0);
            } else {
                TextSetStringIntensity(menu->textIds[i], 0x6E, 0x82, 0xC8);
            }
        }
    }
}

/* TITLE 0x80149154; authored name; prototype counterpart func_801436B4. */
void sf_TitleStartAttractMovie(void)
{
    struct SfMoMovie { uint8 opaque[156]; };
    extern uint32 sf_title_gSystemTick;
    extern uint32 sf_title_movie_interrupt_8014A80C;
    extern uint32 sf_title_cur_item_8014A8F0;
    extern struct SfMoMovie sf_title_movies_8014A4F8[3];
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(struct SfMoMovie *movie);
    extern void TitleAdvanceAttractMovie(void);

#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    UnpauseTerrainStream();
    SysPlayMovie(&sf_title_movies_8014A4F8[sf_title_cur_item_8014A8F0]);
    sf_title_movie_interrupt_8014A80C = sf_title_gSystemTick + 40;
#else
    if (sf_title_cur_item_8014A8F0 == 0) {
        UnpauseTerrainStream();
        SysPlayMovie(&sf_title_movies_8014A4F8[0]);
        sf_title_movie_interrupt_8014A80C = sf_title_gSystemTick + 40;
    } else {
        TitleAdvanceAttractMovie();
    }
#endif
}

/* TITLE 0x80149BEC; authored name; prototype counterpart func_80143EF8. Retail has five save slots. */
void sf_TitleBuildSlotMenu(void)
{
    struct SfMoMenuEntry { sint32 count; char **strings; uint16 *textIds; };
#ifdef SF_PS1_MATCHING
    extern sint32 sf_title_card_state_8014A818;
#else
#define sf_title_card_state_8014A818 (*(sint32 *)sf_draft_guest_ptr(0x8014A818u))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMoMenuEntry sf_title_slot_menu_8014A85C[7];
#else
#define sf_title_slot_menu_8014A85C ((struct SfMoMenuEntry *)sf_draft_guest_ptr(0x8014A85Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_title_strings_8014B458[10];
#else
#define sf_title_strings_8014B458 ((uint16 *)sf_draft_guest_ptr(0x8014B458u))
#endif
#ifdef SF_PS1_MATCHING
    extern sint32 sf_title_slot_levels_8014B470[5];
#else
#define sf_title_slot_levels_8014B470 ((sint32 *)sf_draft_guest_ptr(0x8014B470u))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_title_level_names_8010DDCC[];
#else
#define sf_title_level_names_8010DDCC ((char * *)sf_draft_guest_ptr(0x8010DDCCu))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_title_text_8014A4EC;
#else
#define sf_title_text_8014A4EC (*(char * *)sf_draft_guest_ptr(0x8014A4ECu))
#endif
#ifdef SF_PS1_MATCHING
    extern char *sf_title_text_8014A4E4;
#else
#define sf_title_text_8014A4E4 (*(char * *)sf_draft_guest_ptr(0x8014A4E4u))
#endif
#ifdef SF_PS1_MATCHING
    extern sint32 sf_title_menu_items_8014A8B4[7];
#else
#define sf_title_menu_items_8014A8B4 ((sint32 *)sf_draft_guest_ptr(0x8014A8B4u))
#endif
    sint32 i;

    if (sf_title_card_state_8014A818 == 7) {
        sf_title_card_state_8014A818 = 0;
    }
    for (i = 0; i < 5;) {
        i++;
        sf_title_slot_menu_8014A85C[i].count = 1;
        sf_title_slot_menu_8014A85C[i].textIds = &sf_title_strings_8014B458[i];
        if (sf_title_slot_levels_8014B470[i - 1] > 0) {
            sf_title_slot_menu_8014A85C[i].strings = &sf_title_level_names_8010DDCC[sf_title_slot_levels_8014B470[i - 1]];
        } else {
            sf_title_slot_menu_8014A85C[i].strings = &sf_title_text_8014A4EC;
        }
    }
    i++;
    sf_title_slot_menu_8014A85C[i].count = 1;
    sf_title_slot_menu_8014A85C[i].strings = &sf_title_text_8014A4E4;
    sf_title_slot_menu_8014A85C[i].textIds = &sf_title_strings_8014B458[i];
    sf_title_menu_items_8014A8B4[4] = i + 1;
#ifndef SF_PS1_MATCHING
#undef sf_title_card_state_8014A818
#undef sf_title_slot_menu_8014A85C
#undef sf_title_strings_8014B458
#undef sf_title_slot_levels_8014B470
#undef sf_title_level_names_8010DDCC
#undef sf_title_text_8014A4EC
#undef sf_title_text_8014A4E4
#undef sf_title_menu_items_8014A8B4
#endif
}

/* TITLE 0x8014A3D0; authored name; prototype counterpart func_80144544. */
void sf_TitleSelectSlotMode(void)
{
    extern sint32 sf_title_slot_8014A808;
    extern uint32 sf_title_mode_8014A8B0;
    extern sint32 sf_title_slot_levels_8014B470[3];
    extern void sf_title_func_80147A70(void);

    if (sf_title_slot_levels_8014B470[sf_title_slot_8014A808] != 0) {
        sf_title_func_80147A70();
        sf_title_mode_8014A8B0 = 9;
    } else {
        sf_title_func_80147A70();
        sf_title_mode_8014A8B0 = 8;
    }
}

/* TITLE 0x8014775C; authored name; prototype func_80142098 (push the title mode; retail removes the text windows). */
void sf_TitleModePush(uint32 mode)
{
    extern sint32 sf_title_mode_depth_8014A8EC;
    extern char sf_title_text_80146D04[];
    extern sint32 sf_title_cur_item_8014A8F0;
    extern sint16 sf_title_mode_stack_8014B5D0[10][2];
    extern sint32 sf_title_new_menu_8014B468;
    extern uint8 sf_title_window_8014A810;
    extern uint8 sf_title_window_8014A811;
    extern void TextRemoveWindowNow(sint32 window);

    if (!(sf_title_mode_depth_8014A8EC < 10)) {
        EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_MODE_DEPTH);
    }
    if (!(mode < 7)) {
        EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_MODE_RANGE);
    }
#if !SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)
    if (mTitleMode != 3)
#endif
    {
        sf_title_mode_stack_8014B5D0[sf_title_mode_depth_8014A8EC][1] = mTitleMode;
        sf_title_mode_stack_8014B5D0[sf_title_mode_depth_8014A8EC][0] = sf_title_cur_item_8014A8F0;
        sf_title_mode_depth_8014A8EC++;
    }
    sf_title_new_menu_8014B468 = 1;
    mTitleMode = mode;
    if (sf_title_window_8014A810 != 0xFF) {
        TextRemoveWindowNow(sf_title_window_8014A810);
        TextRemoveWindowNow(sf_title_window_8014A811);
    }
    sf_title_cur_item_8014A8F0 = 0;
}

/* TITLE 0x8014785C; authored name (TitlePopMode is the existing wrapper); prototype func_8014216C (pop the title mode). */
void sf_TitleModePop(void)
{
    extern sint32 sf_title_mode_depth_8014A8EC;
    extern sint32 sf_title_cur_item_8014A8F0;
    extern sint16 sf_title_mode_stack_8014B5D0[10][2];
    extern sint32 sf_title_new_menu_8014B468;
    extern uint8 sf_title_window_8014A810;
    extern uint8 sf_title_window_8014A811;
    extern void sf_title_func_80147C08(void);
    extern void TextRemoveWindowNow(sint32 window);

    if (sf_title_mode_depth_8014A8EC >= 2) {
        if (mTitleMode != 1 && mTitleMode != 5) {
            sf_title_func_80147C08();
        }
        sf_title_new_menu_8014B468 = 1;
        sf_title_mode_depth_8014A8EC--;
        sf_title_cur_item_8014A8F0 = sf_title_mode_stack_8014B5D0[sf_title_mode_depth_8014A8EC][0];
        mTitleMode = sf_title_mode_stack_8014B5D0[sf_title_mode_depth_8014A8EC][1];
        if (sf_title_window_8014A810 != 0xFF) {
            TextRemoveWindowNow(sf_title_window_8014A810);
            TextRemoveWindowNow(sf_title_window_8014A811);
        }
    }
}

/* TITLE 0x80147C34; authored name; prototype func_801424D8 (show a title message; retail assert line 1165). */
void sf_TitleShowMessage(char *msg, uint32 type, sint32 cursor, void (*cb)(sint32 item))
{
    struct SfMoMenuItem { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_title_busy_8014A840;
    extern char *sf_title_message_8014A81C;
    extern uint8 sf_title_window_8014A810;
    extern sint32 sf_title_new_menu_8014B468;
    extern void (*sf_title_message_callback_8014A83C)(sint32 item);
    extern uint32 sf_title_message_type_8014A838;
    extern struct SfMoMenuItem sf_title_message_items_8014A820[2];
    extern char sf_title_text_80146D04[];
    extern char *sf_title_choices_8014A4D4[];
    extern char *sf_title_choices_8014A4CC[];
    extern void TitleModePush(uint32 mode);
    extern void TextRemoveWindowNow(sint32 window);

    (void)cursor;
    if (sf_title_busy_8014A840 == 0) {
        if (mTitleMode != 1) {
            TitleModePush(1);
        } else {
            if (msg == sf_title_message_8014A81C) {
                return;
            }
            TextRemoveWindowNow(sf_title_window_8014A810);
            sf_title_new_menu_8014B468 = 1;
        }
        sf_title_message_callback_8014A83C = cb;
        sf_title_message_8014A81C = msg;
        sf_title_message_type_8014A838 = type;
        switch (type) {
        case 0:
            EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_MESSAGE_TYPE);
            break;
        case 1:
            sf_title_message_items_8014A820[1].count = type;
            sf_title_message_items_8014A820[1].strings = sf_title_choices_8014A4D4;
            break;
        case 4:
            sf_title_message_items_8014A820[1].count = 0;
            sf_title_message_items_8014A820[1].strings = 0;
            break;
        case 2:
            sf_title_message_items_8014A820[1].count = type;
            sf_title_message_items_8014A820[1].strings = sf_title_choices_8014A4CC;
            break;
        }
    }
}

/* TITLE 0x801489D8; authored name; prototype func_80142F84 (message box finished). */
void sf_TitleMessageDone(void)
{
    extern uint32 sf_title_message_type_8014A838;
    extern sint32 sf_title_cur_item_8014A8F0;
    extern void (*sf_title_message_callback_8014A83C)(sint32 item);
    extern void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    extern void TitleModePop(void);
    sint32 item;
    void (*cb)(sint32 item);

    if (sf_title_message_type_8014A838 != 4) {
        SysPlaySong(5, 1, 0, 0);
        item = sf_title_cur_item_8014A8F0;
        TitleModePop();
        cb = sf_title_message_callback_8014A83C;
        sf_title_message_type_8014A838 = 0;
        if (cb != 0) {
            sf_title_message_callback_8014A83C = 0;
            cb(item);
        }
    }
}

/* TITLE 0x80148E70; authored name; prototype func_8014335C (slot menu selection; retail highlights through 0x80148610). */
void sf_TitleSlotMenuSelect(sint32 item)
{
    struct SfMoMenuEntry { sint32 count; char **strings; uint16 *textIds; };
    extern sint32 sf_title_slot_count_8014A8C4;
    extern struct SfMoMenuEntry sf_title_slot_menu_8014A85C[2];
    extern sint32 sf_title_cur_item_8014A8F0;
    extern struct SfMoMenuEntry *sf_title_menus_8014A8D0[8];
    extern void TextSetStringIntensity(uint16 text, sint32 r, sint32 g, sint32 b);
    extern void sf_title_func_80148610(uint16 text);
    struct SfMoMenuEntry *entry;

    if (item <= 0) {
        item = sf_title_slot_count_8014A8C4 - 1;
    } else if (item >= sf_title_slot_count_8014A8C4) {
        item = 1;
    }
    entry = &sf_title_slot_menu_8014A85C[0];
    TextSetStringIntensity(*entry->textIds, 0xB4, 0xB4, 0xF0);
    entry = &sf_title_slot_menu_8014A85C[sf_title_cur_item_8014A8F0];
    TextSetStringIntensity(*entry->textIds, 0x6E, 0x82, 0xC8);
    entry = &sf_title_menus_8014A8D0[mTitleMode][item];
    sf_title_cur_item_8014A8F0 = item;
    TextSetStringIntensity(*entry->textIds, 0xB4, 0xB4, 0xF0);
    sf_title_func_80148610(*entry->textIds);
}

/* TITLE 0x80149558; authored name; prototype func_80143920 (build the current title menu; retail per-mode justification). */
void sf_TitleBuildMenu(void)
{
    struct SfMoMenuEntry { sint32 count; char **strings; uint16 *textIds; };
    struct SfMoSprite44 { uint8 opaque00[44]; };
    extern struct SfMoMenuEntry *sf_title_menus_8014A8D0[8];
    extern uint16 sf_title_strings_8014B458[10];
    extern uint8 sf_title_window_8014A810;
    extern sint32 sf_title_menu_items_8014A8B4[7];
    extern struct SfMoSprite44 *sf_title_sprites_8014B5A0;
    extern char sf_title_text_80146D04[];
    extern void (*sf_title_enter_handlers_80146C5C[7])(void);
    extern void (*sf_title_cursor_handlers_80146C40[7])(sint32 item);
    extern sint32 sf_title_cur_item_8014A8F0;
    extern sint32 sf_title_new_menu_8014B468;
    extern void TitleSetSelectionTarget(sint32 x, sint32 y, sint32 w, sint32 h);
    extern void sf_title_TextSetWindowColor(sint32 window, sint32 red, sint32 green, sint32 blue);
    extern void TextSetWindowJustification(uint8 window, sint32 justify);
    extern uint16 TextAddString(sint32 window, char *text, sint32 a, void *sprites);
    extern void TextAddStringMulti(sint32 window, sint32 count, char **text, sint32 a, void *sprites, uint16 *ids);
    struct SfMoMenuEntry *menu;
    sint32 i;
    sint32 sprites;

    sprites = 0;
    menu = sf_title_menus_8014A8D0[mTitleMode];
    TitleSetSelectionTarget(0, 0, 0, 0);
    for (i = 7; i >= 0; i--) {
        sf_title_strings_8014B458[i] = 0xFFFF;
    }
    if (sf_title_window_8014A810 != 0xFF) {
        sf_title_TextSetWindowColor(sf_title_window_8014A810, 110, 130, 200);
        if (menu != 0) {
            if (mTitleMode == 0) {
                TextSetWindowJustification(sf_title_window_8014A810, 1);
            } else {
                TextSetWindowJustification(sf_title_window_8014A810, 0);
            }
            for (i = 0; i < sf_title_menu_items_8014A8B4[mTitleMode]; i++, menu++) {
                if (menu->count != 0) {
                    if (menu->count == 1) {
                        *menu->textIds = TextAddString(sf_title_window_8014A810, *menu->strings, -1, &sf_title_sprites_8014B5A0[sprites]);
                    } else {
                        TextAddStringMulti(sf_title_window_8014A810, menu->count, menu->strings, -1, &sf_title_sprites_8014B5A0[sprites], menu->textIds);
                    }
                    if (!(*menu->textIds != 0xFFFF)) {
                        EGSDebugAssert(1, 0, sf_title_text_80146D04, SF_TITLE_LINE_MENU_TEXT);
                    }
                    sprites += TextStringLength(*menu->textIds, 1);
                    if (mTitleMode == 4) {
                        if (i == 0) {
                            TextSetWindowJustification(sf_title_window_8014A810, -1);
                        } else if (i == 5) {
                            TextSetWindowJustification(sf_title_window_8014A810, 0);
                        }
                    }
                }
            }
        }
    }
    if (sf_title_enter_handlers_80146C5C[mTitleMode] != 0) {
        sf_title_enter_handlers_80146C5C[mTitleMode]();
    }
    if (sf_title_cursor_handlers_80146C40[mTitleMode] != 0) {
        sf_title_cursor_handlers_80146C40[mTitleMode](sf_title_cur_item_8014A8F0);
    }
    sf_title_new_menu_8014B468 = 0;
}

/* TITLE 0x80147A70; authored name; prototype func_80142324 (memory-card screen shutdown). MemCardStop is PsyQ LIBMCRD code placed in MOVIE.OVL (called, not credited). */
void sf_TitleCardShutdown(void)
{
    extern uint32 sf_title_gTextCamera;
    extern uint32 sf_title_gInterfaceWindow;
    extern uint32 sf_title_poly_8014B064[];
    extern uint32 sf_title_bkgd_8014B5A8[];
    extern sint32 sf_title_card_state_8014A818;
    extern uint8 sf_title_window_8014A810;
    extern uint8 sf_title_window_8014A811;
    extern void sf_title_MemCardStop(void);
    extern sint32 sf_title_EGSDisplayDeletePoly(uint32 view, uint32 *poly);
    extern sint32 sf_title_InterfaceSetMode(sint32 mode);
    extern void TextRemoveWindowNow(sint32 window);

    sf_title_MemCardStop();
    sf_title_card_state_8014A818 = 8;
    sf_title_EGSDisplayDeletePoly(sf_title_gTextCamera, sf_title_poly_8014B064);
    sf_title_InterfaceSetMode(0);
    TextRemoveWindowNow(sf_title_window_8014A810);
    TextRemoveWindowNow(sf_title_window_8014A811);
    EGSDisplayPacketAreaFree();
    if (sf_title_bkgd_8014B5A8[0] != 0) {
        sf_title_EGSDisplayDeletePoly(sf_title_gInterfaceWindow, sf_title_bkgd_8014B5A8);
    }
}

/* TITLE 0x80147D78; authored name; prototype func_80142600 (format-card confirmation). MemCardSync/MemCardFormat are PsyQ LIBMCRD code placed in MOVIE.OVL (called, not credited). */
void sf_TitleFormatCardConfirm(sint32 yes)
{
    extern sint16 sf_title_card_tail_8014A814;
    extern sint16 sf_title_card_head_8014A816;
    extern sint32 sf_title_card_state_8014A818;
    extern sint32 sf_title_card_ops_8014A928[10];
    extern sint32 sf_title_MemCardSync(sint32 mode, sint32 *cmd, sint32 *result);
    extern sint32 sf_title_MemCardFormat(sint32 channel);
    extern sint32 sf_title_func_80148070(sint32 result);
    extern void sf_title_func_80148230(sint32 op);

    if (yes) {
        sf_title_MemCardSync(0, 0, 0);
        if (sf_title_func_80148070(sf_title_MemCardFormat(0))) {
            sf_title_card_state_8014A818 = 5;
            sf_title_func_80148230(sf_title_card_tail_8014A814 < sf_title_card_head_8014A816 ? sf_title_card_ops_8014A928[sf_title_card_tail_8014A814] : 9);
        }
    }
}

/* TITLE 0x80147E00; authored name; prototype func_80142688 (create-save-file confirmation). MemCardSync/MemCardCreateFile/MemCardWriteFile are PsyQ LIBMCRD code placed in MOVIE.OVL (called, not credited). */
void sf_TitleCreateCardFileConfirm(sint32 yes)
{
    extern sint16 sf_title_card_tail_8014A814;
    extern sint16 sf_title_card_head_8014A816;
    extern sint32 sf_title_card_state_8014A818;
    extern sint32 sf_title_card_ops_8014A928[10];
    extern char sf_title_save_name_80146D10[];
    extern uint8 sf_title_file_header_801469A4[];
    extern sint32 sf_title_slot_levels_8014B470[10];
    extern sint16 sf_title_last_slot_8014B498;
    extern sint16 sf_title_last_slot2_8014B49A;
    extern sint32 sf_title_MemCardSync(sint32 mode, sint32 *cmd, sint32 *result);
    extern sint32 sf_title_MemCardCreateFile(sint32 channel, char *name, sint32 blocks);
    extern sint32 sf_title_MemCardWriteFile(sint32 channel, char *name, uint8 *data, sint32 offset, sint32 bytes);
    extern sint32 sf_title_func_80148070(sint32 result);
    extern void sf_title_func_80148230(sint32 op);
    extern void sf_title_func_80147C08(void);
    sint32 i;

    if (yes) {
        sf_title_MemCardSync(0, 0, 0);
        if (sf_title_func_80148070(sf_title_MemCardCreateFile(0, sf_title_save_name_80146D10, 1))) {
            sf_title_card_state_8014A818 = 0;
            sf_title_MemCardWriteFile(0, sf_title_save_name_80146D10, sf_title_file_header_801469A4, 0, 0x280);
            for (i = 0; i < 5; i++) {
                sf_title_slot_levels_8014B470[i] = 0;
                sf_title_slot_levels_8014B470[i + 5] = 0;
            }
            sf_title_last_slot_8014B498 = 0;
            sf_title_last_slot2_8014B49A = 0;
            TitleBuildSlotMenu();
            sf_title_MemCardSync(0, 0, 0);
            sf_title_func_80148230(sf_title_card_tail_8014A814 < sf_title_card_head_8014A816 ? sf_title_card_ops_8014A928[sf_title_card_tail_8014A814] : 9);
        }
    } else {
        sf_title_func_80147C08();
    }
}

/* TITLE 0x801486A8; authored name (inventory sub_801486A8); stops the movie and deletes the four movie sprites. */
void sf_TitleStopMovieSprites(void)
{
    struct SfTiSprite { uint8 opaque00[20]; sint32 unk_14; uint8 opaque18[16]; sint32 used_28; };
    extern uint32 sf_title_gTextCamera;
    extern struct SfTiSprite sf_title_movie_sprites_8014B4F0[4];
    extern void sf_title_SysStopMovie(void);
    extern void sf_title_EGSDisplayDeleteSprite(uint32 camera, struct SfTiSprite *sprite);
    struct SfTiSprite *sprite;
    int i;

    sf_title_SysStopMovie();
    for (i = 0; i < SF_TITLE_MENU_PICTURES; i++) {
        sprite = &sf_title_movie_sprites_8014B4F0[i];
        sprite->unk_14 = 0;
        if (sprite->used_28) {
            sf_title_EGSDisplayDeleteSprite(sf_title_gTextCamera, sprite);
        }
    }
}

/* TITLE 0x80149830; authored name; starts the title songs when none is playing. */
void sf_TitleStartMusic(sint32 playing)
{
    extern uint8 sf_title_music_on_801168D0;
    extern void sf_title_SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);

    if (!playing) {
        sf_title_music_on_801168D0 = 1;
        sf_title_SysPlaySong(5, 2, 0, 0);
        sf_title_SysPlaySong(5, 0, 0, 0);
    }
}

/* TITLE 0x8014A430; authored name (MAIN reaches this entry through its host stub TitleSaveScreen): open the memory-card save screen. */
void sf_TitleOpenSaveScreen(void)
{
    extern sint32 sf_title_cur_item_8014A8F0;
    extern void sf_title_func_80147924(void);
    extern void sf_title_func_8014775C(uint32 mode);
    extern void sf_title_InterfaceForceOff(void);
    extern sint32 sf_title_InterfaceSetMode(sint32 mode);
    extern void sf_title_TitleQueueCardOp(sint32 op);

    sf_title_func_80147924();
    sf_title_func_8014775C(2);
    sf_title_InterfaceForceOff();
    sf_title_InterfaceSetMode(7);
    sf_title_TitleQueueCardOp(0);
    sf_title_cur_item_8014A8F0 = 1;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    mCardFailedCallback = (uint32)TitleResetState;
#endif
}

/* TITLE 0x80148770; authored name (prototype func_80142D8C, main menu X pressed); retail adds the intro XA wait and the full-card block count (MOVIE LIBMCRD MemCardSync/MemCardGetDirentry called, not credited). */
void sf_TitleMainMenuSelect(void)
{
    struct SfTimDir { uint8 opaque00[24]; sint32 size_18; uint8 opaque1c[12]; };
    extern void *sf_timain_sprites_8014B5A0;
    extern sint32 sf_timain_item_8014A8F0;
    extern uint8 sf_timain_music_801168D0;
    extern sint16 sf_timain_tail_8014A814;
    extern sint16 sf_timain_head_8014A816;
    extern sint32 sf_timain_state_8014A818;
    extern char sf_timain_mask_80146DDC[];
    extern sint32 sf_timain_busy_8014A840;
    extern sint32 sf_timain_fullmsg_8014A4F0;
    extern void *sf_timain_success_8014A8F4;
    extern void sf_timain_SysPlaySong(sint32 a, sint32 song, sint32 b, sint32 c);
    extern void TitleStopMovieSprites(void);
    extern void sf_timain_TextSpriteInitialize(void *sprites, sint32 n);
    extern void sf_timain_InterfaceSetMode(sint32 mode);
    extern sint32 sf_timain_VSync(sint32 mode);
    extern void sf_timain_SysPlayXA(sint32 a, sint32 b, sint32 c);
    extern uint8 sf_timain_SysSoundIsXAPlaying(void);
    extern sint32 sf_timain_MemCardSync(sint32 mode, sint32 *cmd, sint32 *result);
    extern sint32 sf_timain_MemCardGetDirentry(sint32 chan, char *name, struct SfTimDir *dir, sint32 *files, sint32 ofs, sint32 max);
    extern sint32 TitleNextCardOp(void);
    extern void sf_timain_run_80148230(sint32 op);
    extern sint32 sf_timain_check_80148070(sint32 result);
    extern void TitleShowMessage(sint32 msg, sint32 a, sint32 b, void (*cb)(sint32));
    extern void TitleEnterMode8(sint32 yes);
    extern void TitleQueueCardOp(sint32 op);
    extern void TitleSelectSlotMode(void);
    extern void TitleModePush(sint32 mode);
    struct SfTimDir dir[15];
    sint32 files;
    sint32 j;
    sint32 blocks;
    sint32 start;

    sf_timain_SysPlaySong(5, 1, 0, 0);
    TitleStopMovieSprites();
    sf_timain_TextSpriteInitialize(sf_timain_sprites_8014B5A0, 210);
#if !SF_PAL_VIDEO
    if (sf_timain_item_8014A8F0 != 2)
#endif
    {
        sf_timain_InterfaceSetMode(7);
    }
    switch (sf_timain_item_8014A8F0) {
    case 0:
        if (sf_timain_music_801168D0) {
            start = sf_timain_VSync(-1);
            sf_timain_SysPlayXA(177, 0, 1);
            while (sf_timain_SysSoundIsXAPlaying() && sf_timain_VSync(-1) - start < 2000) {
            }
        }
        while (sf_timain_tail_8014A814 < sf_timain_head_8014A816) {
            sf_timain_MemCardSync(0, 0, 0);
            sf_timain_run_80148230(TitleNextCardOp());
        }
        sf_timain_MemCardSync(0, 0, 0);
        if (sf_timain_state_8014A818 == 5
            && sf_timain_check_80148070(sf_timain_MemCardGetDirentry(0, sf_timain_mask_80146DDC, dir, &files, 0, 15))) {
            blocks = 0;
            for (j = 0; j < files; j++) {
                blocks += (dir[j].size_18 + 0x1FFF) / 0x2000;
            }
            if (blocks >= 15) {
                sf_timain_busy_8014A840 = 0;
                TitleShowMessage(sf_timain_fullmsg_8014A4F0, 2, 1, TitleEnterMode8);
                break;
            }
        }
        TitleEnterMode8(1);
        break;
    case 1:
#if defined(SF_VERSION_NTSC_J)
        sf_timain_busy_8014A840 = 0;
#endif
        TitleQueueCardOp(7);
        TitleQueueCardOp(3);
        TitleQueueCardOp(4);
        sf_timain_MemCardSync(0, 0, 0);
        sf_timain_success_8014A8F4 = (void *)TitleSelectSlotMode;
        break;
#if !SF_PAL_VIDEO
    case 2:
        TitleModePush(6);
        break;
#endif
    }
}

/* TITLE 0x80148230; authored name (prototype func_80142A54, runs one queued memory-card operation; 9-entry jump table 0x80146D64 in D_TITLE_80146D20; MOVIE LIBMCRD calls not credited). */
void sf_TitleRunCardOp(sint32 op)
{
    struct SfTirHeader { sint32 level_00[10]; sint16 last_28; sint16 last2_2a; };
    extern char sf_tirun_name_80146D10[];
    extern struct SfTirHeader sf_tirun_header_8014B470;
    extern sint32 sf_tirun_slot_8014A808;
    extern uint8 sf_tirun_savebuf_8014B258[];
    extern sint32 sf_tirun_overwrite_8014A4F4;
    extern char sf_tirun_file_80146D04[];
    extern char *sf_tirun_msgs_8014A4A4[];
    extern sint32 sf_tirun_MemCardExist(sint32 chan);
    extern sint32 sf_tirun_MemCardAccept(sint32 chan);
    extern sint32 sf_tirun_MemCardReadFile(sint32 chan, char *name, void *buf, sint32 offset, sint32 bytes);
    extern sint32 sf_tirun_MemCardWriteFile(sint32 chan, char *name, void *buf, sint32 offset, sint32 bytes);
    extern void sf_tirun_SaveGetDataBuffer(void **buf, sint32 *size, sint32 mode);
    extern void TitleShowMessage(sint32 msg, sint32 a, sint32 b, void (*cb)(sint32));
    extern void TitleWriteSaveSlot(sint32 yes);
    extern void TitleModePush(sint32 mode);
    extern void sf_tirun_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    void *buf;
    sint32 size;
    sint32 ok;

    ok = 0;
    if (op == 9) {
        return;
    }
    switch (op) {
    case 0:
        ok = sf_tirun_MemCardExist(0);
        break;
    case 1:
        ok = sf_tirun_MemCardAccept(0);
        break;
    case 2:
        ok = sf_tirun_MemCardReadFile(0, sf_tirun_name_80146D10, &sf_tirun_header_8014B470, 0x200, 128);
        break;
    case 3:
        sf_tirun_header_8014B470.last_28 = sf_tirun_header_8014B470.last2_2a = sf_tirun_slot_8014A808;
        ok = sf_tirun_MemCardWriteFile(0, sf_tirun_name_80146D10, &sf_tirun_header_8014B470, 0x200, 128);
        break;
    case 4:
        if (sf_tirun_header_8014B470.level_00[sf_tirun_slot_8014A808] != 0) {
            sf_tirun_SaveGetDataBuffer(&buf, &size, 0);
            ok = sf_tirun_MemCardReadFile(0, sf_tirun_name_80146D10, buf, size * sf_tirun_slot_8014A808 + 0x280, size);
        } else {
            ok = 1;
        }
        break;
    case 5:
        if (sf_tirun_header_8014B470.level_00[sf_tirun_slot_8014A808] > 0) {
            TitleShowMessage(sf_tirun_overwrite_8014A4F4, 2, 0, TitleWriteSaveSlot);
        } else {
            TitleWriteSaveSlot(1);
        }
        ok = 1;
        break;
    case 7:
#if defined(SF_VERSION_NTSC_J)
        if (mTitleMode != 4)
#endif
        TitleModePush(4);
        ok = 1;
        break;
    case 8:
        sf_tirun_SaveGetDataBuffer(&buf, &size, 0);
        ok = sf_tirun_MemCardReadFile(0, sf_tirun_name_80146D10, sf_tirun_savebuf_8014B258, size * sf_tirun_slot_8014A808 + 0x280, size);
        break;
    }
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    if (ok && *sf_tirun_msgs_8014A4A4[op] != 0)
#else
    if (!ok) {
        sf_tirun_EGSDebugAssert(1, 0, sf_tirun_file_80146D04, SF_TITLE_LINE_CARD_OP);
    }
    if (*sf_tirun_msgs_8014A4A4[op] != 0)
#endif
    {
        TitleShowMessage((sint32)sf_tirun_msgs_8014A4A4[op], 4, 0, 0);
    }
}

/* TITLE 0x80148610; authored name; highlights a menu text: grows its rect by 3/2 pixels, plays the cursor sound unless a new menu is opening, and slides the selection box to it (prototype inline in func_8014335C). */
void sf_TitleHighlightText(uint16 id)
{
    struct SfTihRect { sint16 x; sint16 y; sint16 w; sint16 h; };
    extern sint32 sf_tihl_new_menu_8014B468;
    extern struct SfTihRect *sf_tihl_TextStringRect(uint16 id, sint32 mode);
    extern void sf_tihl_SysPlaySong(sint32 a, sint32 song, sint32 b, sint32 c);
    extern void TitleSetSelectionTarget(sint32 x, sint32 y, sint32 w, sint32 h);
    struct SfTihRect *rect;

    rect = sf_tihl_TextStringRect(id, 0);
    rect->x -= 3;
    rect->y -= 2;
    rect->w += 6;
    rect->h += 4;
    if (sf_tihl_new_menu_8014B468 == 0) {
        sf_tihl_SysPlaySong(5, 2, 0, 0);
    }
    TitleSetSelectionTarget(rect->x, rect->y, rect->w, rect->h);
}

/* TITLE 0x801491B8; authored name; builds the five save-slot play-time texts (h:mm from frames / 1200) or empty strings. */
void sf_TitleBuildSlotTimes(void)
{
    struct SfTisRecords { sint32 used_00[10]; sint16 last_28; uint8 opaque2a[2]; uint32 time_2c[5]; };
    extern sint32 sf_tislot_state_8014A818;
    extern struct SfTisRecords sf_tislot_records_8014B470;
    extern uint8 sf_tislot_window_8014A811;
    extern sint32 sf_tislot_item_8014A8F0;
    extern char sf_tislot_format_80146DE0[];
    extern char sf_tislot_empty_80146634[];
    extern void sf_tislot_TextSetWindowJustification(uint8 window, sint32 justify);
    extern void sf_tislot_TextSetWindowColor(uint8 window, sint32 r, sint32 g, sint32 b);
    extern uint16 sf_tislot_TextAddString(uint8 window, char *text, sint32 limit, void *pool);
    extern void sf_tislot_TextSetStringSpeed(uint16 id, sint32 speed);
    extern sint32 sf_tislot_sprintf(char *out, char *format, ...);
    char text[8];
    sint32 i;
    sint32 minutes;

    if (sf_tislot_state_8014A818 != 0) {
        return;
    }
    sf_tislot_item_8014A8F0 = sf_tislot_records_8014B470.last_28 + 1;
    sf_tislot_TextSetWindowJustification(sf_tislot_window_8014A811, 1);
    sf_tislot_TextSetWindowColor(sf_tislot_window_8014A811, 110, 130, 200);
    for (i = 0; i < 5; i++) {
        if (sf_tislot_records_8014B470.used_00[i] != 0) {
            minutes = sf_tislot_records_8014B470.time_2c[i] / 1200;
            sf_tislot_sprintf(text, sf_tislot_format_80146DE0, minutes / 60, minutes % 60);
            sf_tislot_TextSetStringSpeed(sf_tislot_TextAddString(sf_tislot_window_8014A811, text, -1, 0), 1024);
        } else {
            sf_tislot_TextAddString(sf_tislot_window_8014A811, sf_tislot_empty_80146634, -1, 0);
        }
    }
}

/* TITLE 0x80146DE8; authored name (UnfilteredSyphon title.c AnimateMemCardScreen; the prototype counterpart has no SIPHON.MAP name) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Builds the memory-card drawing (frame 0) and shows or hides it a piece at a time over 12 frames; retail adds the persistent card label string. */
uint8 sf_AnimateMemCardScreen(uint8 on, sint32 frame)
{
    struct SfTcPoly { void *next; sint32 type; uint8 opaque08[4]; sint32 rgbc; uint8 opaque10[20]; };
    struct SfTcLine { void *next; sint32 type; uint8 opaque08[4]; sint32 rgbc; uint8 opaque10[8]; };
#define SF_TC_XY(x, y) (((y) << 16) | ((x) & 0xFFFF))
#define SF_TC_COUNT(a) (sizeof(a) / sizeof((a)[0]))
    extern const sint32 sf_tcard_points_80146C94[14][2];
    extern struct SfTcPoly sf_tcard_polys_8014A950[13];
    extern struct SfTcLine sf_tcard_edges_8014AB24[13][2];
    extern struct SfTcLine sf_tcard_lines_8014AD94[30];
    extern uint16 sf_tcard_text_8014A812;
    extern char sf_tcard_label_80146998[];
    extern uint8 sf_tcard_sprites_8014B088[];
    extern char sf_tcard_empty_80146634[];
    extern void *gTextCamera;
    extern uint16 sf_tcard_TextAddPersistentString(char *text, void *sprites, sint32 x, sint32 y);
    extern void sf_tcard_TextSetStringJustification(uint16 id, sint32 justify);
    extern void sf_tcard_TextSetStringIntensity(uint16 id, sint32 r, sint32 g, sint32 b);
    extern uint16 sf_tcard_TextReplaceString(uint16 id, char *text);
    extern void sf_tcard_TextRemoveString(uint16 id);
    extern void sf_tcard_EGSDisplayAddPoly(void *camera, void *poly);
    extern void sf_tcard_EGSDisplayDeletePoly(void *camera, void *poly);
    extern void sf_tcard_EGSDisplayBuildPoly4F(void *poly, sint32 color, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_tcard_EGSDisplayBuildLineF(void *line, sint32 color, sint32 a, sint32 b);
    sint32 i;
    sint32 x;
    sint32 nPolys;
    sint32 nLines;
    struct SfTcLine *line;

    if (frame <= 0 && on) {
        const sint32 (*pt)[2] = sf_tcard_points_80146C94;
        struct SfTcPoly *poly = sf_tcard_polys_8014A950;
        struct SfTcLine *edge = sf_tcard_edges_8014AB24[0];

        line = sf_tcard_lines_8014AD94;
        for (i = 0; i < SF_TC_COUNT(sf_tcard_polys_8014A950); i++, pt++) {
            sf_tcard_EGSDisplayBuildPoly4F(poly, 0x5A281E, pt[0][0], pt[0][1], pt[1][0], pt[1][1]);
            poly->type = 2;
            poly++;
            sf_tcard_EGSDisplayBuildLineF(edge, 0xB4645A, pt[0][0], pt[1][0]);
            edge->type = 1;
            edge++;
            sf_tcard_EGSDisplayBuildLineF(edge, 0xB4645A, pt[0][1], pt[1][1]);
            edge->type = 1;
            edge++;
        }
        for (i = 0; i < 20; i++) {
            x = i * 12 - 118;
            sf_tcard_EGSDisplayBuildLineF(line, 0x461E28, SF_TC_XY(x, -42), SF_TC_XY(x, 38));
            line->type = 7;
            line++;
        }
        for (i = 0; i < 8; i++) {
            x = i * 10 - 37;
            sf_tcard_EGSDisplayBuildLineF(line, 0x461E28, SF_TC_XY(-124, (uint16)x), SF_TC_XY(120, (uint16)x));
            line->type = 7;
            line++;
        }
        sf_tcard_EGSDisplayBuildLineF(line++, 0xB4645A, SF_TC_XY(-11, 48), SF_TC_XY(128, 48));
        sf_tcard_EGSDisplayBuildLineF(line, 0xB4645A, SF_TC_XY(128, 35), SF_TC_XY(128, 48));
    }
    if (frame < 0) {
        return on;
    }
    if (on) {
        if (sf_tcard_text_8014A812 == 0xFFFF) {
            sf_tcard_text_8014A812 = sf_tcard_TextAddPersistentString(sf_tcard_label_80146998, sf_tcard_sprites_8014B088, -66, 42);
            if (sf_tcard_text_8014A812 != 0xFFFF) {
                sf_tcard_TextSetStringJustification(sf_tcard_text_8014A812, 0);
                sf_tcard_TextSetStringIntensity(sf_tcard_text_8014A812, 0x6E, 0x82, 0xC8);
            }
        }
        nPolys = SF_TC_COUNT(sf_tcard_polys_8014A950) * frame / 12;
        nLines = SF_TC_COUNT(sf_tcard_lines_8014AD94) * frame / 12;
        {
            struct SfTcPoly *polys = sf_tcard_polys_8014A950;

            for (i = 0; i < nPolys; i++) {
                if (polys[i].next == 0) {
                    sf_tcard_EGSDisplayAddPoly(gTextCamera, &polys[i]);
                } else {
                    sf_tcard_polys_8014A950[i].rgbc = 0x285A281E;
                }
                {
                    struct SfTcLine *e = sf_tcard_edges_8014AB24[i];

                    if (e->next == 0) {
                        sf_tcard_EGSDisplayAddPoly(gTextCamera, e);
                        sf_tcard_EGSDisplayAddPoly(gTextCamera, &sf_tcard_edges_8014AB24[i][1]);
                    }
                }
            }
        }
        {
            struct SfTcLine *lines = sf_tcard_lines_8014AD94;

            for (i = 0; i < nLines; i++) {
                if (lines[i].next == 0) {
                    sf_tcard_EGSDisplayAddPoly(gTextCamera, &lines[i]);
                } else {
                    sf_tcard_lines_8014AD94[i].rgbc = 0x40461E28;
                }
            }
        }
    } else {
        if (sf_tcard_text_8014A812 != 0xFFFF) {
            sf_tcard_text_8014A812 = sf_tcard_TextReplaceString(sf_tcard_text_8014A812, sf_tcard_empty_80146634);
            sf_tcard_TextRemoveString(sf_tcard_text_8014A812);
            sf_tcard_text_8014A812 = 0xFFFF;
        }
        nPolys = SF_TC_COUNT(sf_tcard_polys_8014A950) - SF_TC_COUNT(sf_tcard_polys_8014A950) * frame / 12;
        nLines = SF_TC_COUNT(sf_tcard_lines_8014AD94) - SF_TC_COUNT(sf_tcard_lines_8014AD94) * frame / 12;
        for (i = 0; i < nPolys; i++) {
            struct SfTcPoly *poly = &sf_tcard_polys_8014A950[i];

            if (poly->next != 0) {
                sf_tcard_EGSDisplayDeletePoly(gTextCamera, poly);
                sf_tcard_EGSDisplayDeletePoly(gTextCamera, &sf_tcard_edges_8014AB24[i][0]);
                sf_tcard_EGSDisplayDeletePoly(gTextCamera, &sf_tcard_edges_8014AB24[i][1]);
            }
        }
        for (i = 0; i < nLines; i++) {
            line = &sf_tcard_lines_8014AD94[i];
            if (line->next != 0) {
                sf_tcard_EGSDisplayDeletePoly(gTextCamera, line);
            }
        }
    }
    if (nPolys < SF_TC_COUNT(sf_tcard_polys_8014A950)) {
        struct SfTcPoly *poly;

        sf_tcard_polys_8014A950[nPolys].rgbc = 0x28FFB478;
        poly = &sf_tcard_polys_8014A950[nPolys];
        if (poly->next == 0) {
            sf_tcard_EGSDisplayAddPoly(gTextCamera, poly);
        }
    }
    if (nLines < SF_TC_COUNT(sf_tcard_lines_8014AD94)) {
        struct SfTcLine *last = &sf_tcard_lines_8014AD94[nLines];

        last->rgbc = 0x40F0B478;
        if (last->next == 0) {
            sf_tcard_EGSDisplayAddPoly(gTextCamera, last);
        }
    }
#undef SF_TC_XY
#undef SF_TC_COUNT
    return 1;
}

/* TITLE 0x80149880; authored name; prototype func_80143BA8 (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Reads pad 0: the title-music button combination, then the current mode's select handler (bit 6), cursor handlers (down 14/13, up 12/15) and back (bit 4) in mode 4. The bit tests use a local statement-expression macro shaped like the bit-array helpers (pointer first, then index, word-aligned fold). */
void sf_TitleReadPad(void)
{
    struct SfTpSong { uint8 mode; uint8 item; uint16 buttons; };
#define SF_TP_TEST(ptr, idx) ({ \
        uint32 *ptr_ = (uint32 *)(ptr); \
        uint32 *bits_ = ptr_; \
        sint32 index_ = (idx); \
        sint32 word_; \
        uint32 mask_; \
        uint32 tag_ = (uint32)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32 *)((uint32)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern sint32 sf_tpad_mode_8014A8B0;
    extern sint32 sf_tpad_item_8014A8F0;
    extern sint32 sf_tpad_buttons_8014A924;
    extern struct SfTpSong sf_tpad_songs_8014A8FC[1];
    extern void (*sf_tpad_select_80146C24[6])(void);
    extern void (*sf_tpad_cursor_80146C40[6])(sint32 item);
    extern void sf_tpad_EGSDeviceControllerRead(uint8 **pad, sint32 port);
    extern void TitleStartMusic(sint32 song);
    extern void sf_tpad_SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
    extern void TitleModePop(void);
    uint8 *pad;
    uint32 pressed;
    sint32 buttons;
    uint32 i;

    sf_tpad_EGSDeviceControllerRead(&pad, 0);
    buttons = *(uint16 *)(pad + 4);
    for (i = 0; i < sizeof(sf_tpad_songs_8014A8FC) / sizeof(sf_tpad_songs_8014A8FC[0]); i++) {
        struct SfTpSong *song = &sf_tpad_songs_8014A8FC[i];

        if (sf_tpad_mode_8014A8B0 == song->mode && sf_tpad_item_8014A8F0 == song->item && buttons == song->buttons
            && sf_tpad_buttons_8014A924 != buttons) {
            TitleStartMusic(i);
        }
    }
    pressed = buttons & ~sf_tpad_buttons_8014A924;
    sf_tpad_buttons_8014A924 = buttons;
    if (pad[0] != 0xFF && pressed != 0) {
        if (sf_tpad_select_80146C24[sf_tpad_mode_8014A8B0] != 0 && SF_TP_TEST(&pressed, 6)) {
            sf_tpad_select_80146C24[sf_tpad_mode_8014A8B0]();
            return;
        }
        if (sf_tpad_cursor_80146C40[sf_tpad_mode_8014A8B0] != 0) {
            if (SF_TP_TEST(&pressed, 14) || SF_TP_TEST(&pressed, 13)) {
                sf_tpad_cursor_80146C40[sf_tpad_mode_8014A8B0](sf_tpad_item_8014A8F0 + 1);
            }
            if (SF_TP_TEST(&pressed, 12) || SF_TP_TEST(&pressed, 15)) {
                sf_tpad_cursor_80146C40[sf_tpad_mode_8014A8B0](sf_tpad_item_8014A8F0 - 1);
            }
        }
        if (sf_tpad_mode_8014A8B0 == 4 && SF_TP_TEST(&pressed, 4)) {
            sf_tpad_SysPlaySong(5, 0, 0, 0);
            TitleModePop();
        }
    }
#undef SF_TP_TEST
}

/* TITLE 0x80148474; authored name; prototype func_80142C30 (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Loads the four title menu sprites from one hog (retail; the prototype loaded two TIM files), places them and sets them black and semi-transparent. */
void sf_TitleLoadMenuSprites(void)
{
    struct SfTlColor { uint8 r; uint8 g; uint8 b; uint8 a; };
    struct SfTlNames { char *name[SF_TITLE_MENU_PICTURES]; };
    struct SfTlTexture { uint8 opaque00[48]; };
    struct SfTlSprite { uint8 opaque00[20]; uint8 r; uint8 g; uint8 b; uint8 opaque17[21]; };
    extern struct SfTlColor sf_tlspr_black_80146D88;
    extern struct SfTlNames sf_tlspr_names_80146DB8;
    extern char sf_tlspr_file_80146DC8[];
    extern struct SfTlSprite sf_tlspr_sprites_8014B4F0[SF_TITLE_MENU_PICTURES];
    extern void *sf_tlspr_buffer_8014B5A0;
    extern void sf_tlspr_EGSTextureCreate(struct SfTlTexture *tex);
    extern void sf_tlspr_EGSTextureLoad(struct SfTlTexture *tex);
    extern void sf_tlspr_EGSTextureCreateSprite(struct SfTlTexture *tex, struct SfTlSprite *sprite, sint32 x, sint32 y, sint32 a, sint32 b);
    extern void sf_tlspr_EGSTextureSetSpriteTransparency(struct SfTlSprite *sprite, sint32 mode);
    extern sint32 sf_tlspr_EGSFileOpen(char *name, sint32 *file);
    extern sint32 sf_tlspr_EGSHogOpen_Common(sint32 file, sint32 mode, sint32 *hog, void *buffer, sint32 size);
    extern sint32 sf_tlspr_EGSHogGetBlockByName(sint32 hog, char *name, struct SfTlTexture *tex);
    struct SfTlTexture tex;
    struct SfTlColor black = sf_tlspr_black_80146D88;
    struct SfTlNames names = sf_tlspr_names_80146DB8;
    sint32 file;
    sint32 hog;
    sint32 i;
    sint32 x, y;

    sf_tlspr_EGSFileOpen(sf_tlspr_file_80146DC8, &file);
    sf_tlspr_EGSHogOpen_Common(file, 0, &hog, sf_tlspr_buffer_8014B5A0, SF_TITLE_BUFFER_BYTES);
    for (i = 0; i < SF_TITLE_MENU_PICTURES; i++) {
        struct SfTlSprite *sprite;

        sf_tlspr_EGSHogGetBlockByName(hog, names.name[i], &tex);
        sf_tlspr_EGSTextureCreate(&tex);
        sf_tlspr_EGSTextureLoad(&tex);
        switch (i) {
        case 0:
            x = 42;
            y = SF_TITLE_PICTURE_0_Y;
            break;
        case 1:
            x = SF_TITLE_PICTURE_1_X;
            y = SF_TITLE_PICTURE_1_Y;
            break;
#if !SF_PAL_VIDEO
        case 2:
            x = 233;
            y = 157;
            break;
#endif
        default:
            x = SF_TITLE_PICTURE_LAST_X;
            y = SF_TITLE_PICTURE_LAST_Y;
            break;
        }
        sprite = &sf_tlspr_sprites_8014B4F0[i];
        sf_tlspr_EGSTextureCreateSprite(&tex, sprite, x, y, 0, 0);
        {
            const uint8 *c = &black.r;

            sprite->r = c[0];
            sprite->g = c[1];
            sprite->b = c[2];
        }
        sf_tlspr_EGSTextureSetSpriteTransparency(sprite, 1);
    }
}

/* TITLE 0x80149CF4; authored name (UnfilteredSyphon title.c TitleExecute; the prototype counterpart has no SIPHON.MAP name) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Per-frame title driver: leaving the title (load, demo level cycle, new game), first-frame setup, menu build or mode handler plus pad, attract movie, MemCardSync result handling (retail adds the save verify-and-retry) and the selection slide. */
void sf_TitleExecute(void)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern sint32 sf_texec_ControllerVibrate(sint32 a, sint32 b, sint32 c) __asm__("EGSDeviceControllerVibrate");
    extern uint8 SfTitleVibrationWasOn; /* authored name: read by TitlePlayIntro */
#endif
    struct SfTeSprite { uint8 opaque00[40]; uint32 used_28; };
    extern sint32 sf_texec_mode_8014A8B0;
    extern sint32 sf_texec_ifmode_80116984;
    extern struct SfTeSprite sf_texec_sprites_8014B4F0[SF_TITLE_MENU_PICTURES];
    extern void *gTextCamera;
    extern uint8 sf_texec_reload_80116AF0;
    extern sint32 sf_texec_demo_80116B8C;
    extern sint32 sf_texec_levels_80115E34[2];
    extern sint32 sf_texec_word_801163B4;
    extern sint32 sf_texec_busy_8014A840;
    extern uint32 gSystemTick;
    extern sint32 sf_texec_state_8014A818;
    extern sint32 sf_texec_new_menu_8014B468;
    extern void (*sf_texec_handlers_80146C78[12])(void);
    extern uint8 sf_texec_movie_80141A20;
    extern sint32 sf_texec_msgtype_8014A838;
    extern sint16 sf_texec_tail_8014A814;
    extern sint16 sf_texec_head_8014A816;
    extern sint32 sf_texec_ops_8014A928[10];
    extern uint8 sf_texec_savebuf_8014B258[];
    extern sint32 sf_texec_retries_8014A804;
    extern sint32 sf_texec_depth_8014A8EC;
    extern char *sf_texec_message_8014A48C;
    extern void (*sf_texec_failed_8014A8F8)(void);
    extern sint32 sf_texec_slide_8014B250;
    extern sint32 sf_texec_slide_8014B254;
    extern void sf_texec_InterfaceAnimate(void);
    extern void sf_texec_EGSDisplayDeleteSprite(void *camera, void *sprite);
    extern void sf_texec_SysStatePop(void);
    extern void sf_texec_SaveMemoryCardLoaded(void);
    extern void sf_texec_EGSDeviceControllerVibrate(sint32 a, sint32 b, sint32 c);
    extern void sf_texec_SysChangeLevel(sint32 level);
    extern void sf_texec_TitleSetupCardScreen(void);
    extern void sf_texec_TitleLoadMenuSprites(void);
    extern void sf_texec_TitleModePush(sint32 mode);
    extern void sf_texec_TitleBuildMenu(void);
    extern void sf_texec_TitleReadPad(void);
    extern void sf_texec_TitleAdvanceAttractMovie(void);
    extern sint32 sf_texec_MemCardSync(sint32 mode, sint32 *type, sint32 *result);
    extern sint32 sf_texec_TitleNextCardOp(void);
    extern void sf_texec_TitleRunCardOp(sint32 op);
    extern void sf_texec_TitleModePop(void);
    extern void sf_texec_TitleResetState(void);
    extern sint32 sf_texec_TitleCardResult(sint32 result);
    extern void sf_texec_SaveGetDataBuffer(void **buffer, sint32 *size, sint32 a);
    extern sint32 sf_texec_memcmp(void *a, void *b, sint32 n);
    extern void sf_texec_TitleWriteSaveSlot(sint32 a);
    extern void sf_texec_TitleShowMessage(char *text, sint32 a, sint32 b, sint32 c);
    extern void sf_texec_TitleBuildSlotMenu(void);
    extern void sf_texec_TitleSlideSelection(void);
    extern void sf_texec_TextUpdate(void);
    sint32 type;
    sint32 result;
    void *buffer;
    sint32 size;
    sint32 i;

    sf_texec_InterfaceAnimate();
    if ((uint32)sf_texec_mode_8014A8B0 >= 8) {
        if (sf_texec_ifmode_80116984 == 0) {
            for (i = 0; i < SF_TITLE_MENU_PICTURES; i++) {
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
                if (sf_texec_sprites_8014B4F0[i].used_28 != 0)
#else
                if (&sf_texec_sprites_8014B4F0[i].used_28 != 0) /* always true in the US build */
#endif
                {
                    sf_texec_EGSDisplayDeleteSprite(gTextCamera, &sf_texec_sprites_8014B4F0[i]);
                }
            }
            sf_texec_SysStatePop();
            switch (sf_texec_mode_8014A8B0) {
            case 9:
                sf_texec_SaveMemoryCardLoaded();
                break;
            case 11:
                sf_texec_reload_80116AF0 = 1;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
                if (sf_texec_ControllerVibrate(5, 0, 0) == 7) {
                    SfTitleVibrationWasOn = 1;
                    sf_texec_EGSDeviceControllerVibrate(4, 0, 0);
                } else {
                    SfTitleVibrationWasOn = 0;
                }
#else
                sf_texec_EGSDeviceControllerVibrate(4, 0, 0);
#endif
                sf_texec_SysChangeLevel(sf_texec_levels_80115E34[sf_texec_demo_80116B8C++]);
                if (sf_texec_demo_80116B8C == 2) {
                    sf_texec_demo_80116B8C = 0;
                }
                break;
            case 8:
                sf_texec_SysChangeLevel(0);
                sf_texec_word_801163B4 = 0;
                break;
            case 10:
                break;
            }
        }
        return;
    }
    if (sf_texec_mode_8014A8B0 == 7) {
        sf_texec_TitleSetupCardScreen();
        sf_texec_TitleLoadMenuSprites();
        sf_texec_busy_8014A840 = 1;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        sf_texec_TitleModePush(3);
        if (gSystemTick > 40) {
            sf_texec_TitleModePush(0);
        }
#else
        if (gSystemTick < 40) {
            sf_texec_TitleModePush(3);
        } else {
            sf_texec_TitleModePush(0);
        }
#endif
    }
    if (sf_texec_mode_8014A8B0 == 3 || (uint32)sf_texec_mode_8014A8B0 < 2 || sf_texec_state_8014A818 != 7) {
        if (sf_texec_new_menu_8014B468) {
            sf_texec_TitleBuildMenu();
        } else {
            if (sf_texec_handlers_80146C78[sf_texec_mode_8014A8B0] != 0) {
                sf_texec_handlers_80146C78[sf_texec_mode_8014A8B0]();
            }
            if ((uint32)sf_texec_mode_8014A8B0 >= 7) {
                return;
            }
            sf_texec_TitleReadPad();
            if ((uint32)sf_texec_mode_8014A8B0 >= 7) {
                return;
            }
        }
    }
    if (sf_texec_mode_8014A8B0 == 3) {
        if (!sf_texec_movie_80141A20) {
            sf_texec_TitleAdvanceAttractMovie();
        }
        return;
    }
    switch (sf_texec_MemCardSync(1, &type, &result)) {
    case 0:
        break;
    case -1:
        if ((sf_texec_mode_8014A8B0 != 1 || sf_texec_msgtype_8014A838 == 4) && sf_texec_mode_8014A8B0 != 4
            && sf_texec_tail_8014A814 < sf_texec_head_8014A816) {
            sf_texec_TitleRunCardOp(sf_texec_TitleNextCardOp());
        }
#if defined(SF_VERSION_NTSC_J)
        else if (sf_texec_state_8014A818 != 2)
#else
        else
#endif
        {
            sf_texec_TitleRunCardOp(0);
        }
        break;
    case 1:
        if (sf_texec_mode_8014A8B0 == 1 && sf_texec_msgtype_8014A838 == 4 && sf_texec_tail_8014A814 >= sf_texec_head_8014A816) {
            sf_texec_TitleModePop();
        }
        switch ((uint32)type) {
        case 1:
            if (result == 3) {
#if defined(SF_VERSION_NTSC_J)
                sf_texec_TitleCardResult(3);
#else
                sf_texec_state_8014A818 = 7;
                sf_texec_TitleRunCardOp(1);
#endif
            } else if (result == 1) {
                if (sf_texec_state_8014A818 != result) {
                    sf_texec_state_8014A818 = result;
                    while (sf_texec_mode_8014A8B0 != 2 && sf_texec_mode_8014A8B0 != 0 && sf_texec_mode_8014A8B0 != 6) {
                        sf_texec_TitleModePop();
                    }
                    sf_texec_TitleResetState();
                }
            } else if (sf_texec_state_8014A818 == 0) {
                sf_texec_TitleCardResult(result);
            } else if (sf_texec_state_8014A818 == 7) {
                sf_texec_TitleRunCardOp(2);
            }
            break;
        case 2:
            if (sf_texec_TitleCardResult(result) && sf_texec_state_8014A818 == 7) {
                sf_texec_TitleRunCardOp(2);
            }
            break;
        case 3:
            if (sf_texec_state_8014A818 == 7) {
                sf_texec_failed_8014A8F8 = sf_texec_TitleResetState;
            }
            if (sf_texec_TitleCardResult(result)) {
                if (sf_texec_tail_8014A814 < sf_texec_head_8014A816 && sf_texec_ops_8014A928[sf_texec_tail_8014A814] == 8) {
                    sf_texec_SaveGetDataBuffer(&buffer, &size, 0);
                    if (sf_texec_memcmp(sf_texec_savebuf_8014B258, buffer, size) != 0) {
                        sf_texec_TitleResetState();
                        if (++sf_texec_retries_8014A804 < 10) {
                            sf_texec_TitleWriteSaveSlot(1);
                        } else {
                            while (sf_texec_depth_8014A8EC >= 2) {
                                sf_texec_TitleModePop();
                            }
                            sf_texec_TitleShowMessage(sf_texec_message_8014A48C, 1, 0, 0);
                            sf_texec_retries_8014A804 = 0;
                        }
                    } else {
                        sf_texec_retries_8014A804 = 0;
                    }
                } else {
                    sf_texec_TitleBuildSlotMenu();
                }
            }
            break;
        case 4:
            sf_texec_TitleCardResult(result);
            break;
        }
        break;
    }
    if (sf_texec_slide_8014B250 != 0 || sf_texec_slide_8014B254 != 0) {
        sf_texec_TitleSlideSelection();
    }
    sf_texec_TextUpdate();
}

/* TITLE 0x80148070; name TitleCardResult (already used for this address by the credited TitleExecute row); prototype counterpart func_80142888 (MrSapps/UnfilteredSyphon title.c, orientation; retail decides). Memory card operation result: 0 runs the pending success callback once every step is done and returns 1; otherwise records the card state (3 unformatted, 1, 7, 5, 4, other 2; 6 keeps it), runs a pending failure callback, or reacts: 3 starts the format operation, 1/2/6/7 show the message and reset, 5/4 ask create-file/format; retail sets state 2 for any other code (the prototype asserted). Two 7-entry jump tables in one slot (0x80146D24, 0x80146D44) with the interior alignment word. */
sint32 sf_TitleCardResult(sint32 result)
{
    extern sint16 sf_tcres_done_8014A814;
    extern sint16 sf_tcres_total_8014A816;
    extern sint32 sf_tcres_state_8014A818;
    extern void (*sf_tcres_success_8014A8F4)(void);
    extern void (*sf_tcres_failed_8014A8F8)(void);
    extern char *sf_tcres_messages_8014A484[];
    extern void TitleRunCardOp(sint32 op);
    extern void TitleShowMessage(char *msg, uint32 type, sint32 cursor, void (*cb)(sint32 item));
    extern void TitleResetState(void);
    extern void TitleFormatCardConfirm(sint32 yes);
    extern void TitleCreateCardFileConfirm(sint32 yes);
    void (*cb)(void);

    if (result == 0) {
        if (sf_tcres_done_8014A814 >= sf_tcres_total_8014A816) {
            sf_tcres_failed_8014A8F8 = 0;
            cb = sf_tcres_success_8014A8F4;
            if (cb != 0) {
                sf_tcres_success_8014A8F4 = 0;
                cb();
            }
        }
        return 1;
    }
    switch (result) {
    case 3:
        sf_tcres_state_8014A818 = 7;
        break;
    case 1:
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        sf_tcres_state_8014A818 = 7;
#else
        sf_tcres_state_8014A818 = 1;
#endif
        break;
    case 7:
        sf_tcres_state_8014A818 = 6;
        break;
    case 5:
        sf_tcres_state_8014A818 = 5;
        break;
    case 4:
        sf_tcres_state_8014A818 = 4;
        break;
    default:
        sf_tcres_state_8014A818 = 2;
        break;
    case 6:
        break;
    }
    cb = sf_tcres_failed_8014A8F8;
    if (cb != 0) {
        sf_tcres_failed_8014A8F8 = 0;
        cb();
        return 0;
    }
    switch (result) {
    case 3:
        TitleRunCardOp(1);
        break;
    case 1:
    case 2:
    case 6:
    case 7:
        TitleShowMessage(sf_tcres_messages_8014A484[result], 1, 0, 0);
        TitleResetState();
        break;
    case 5:
        TitleShowMessage(sf_tcres_messages_8014A484[result], 2, 0, TitleCreateCardFileConfirm);
        break;
    case 4:
        TitleShowMessage(sf_tcres_messages_8014A484[result], 2, 0, TitleFormatCardConfirm);
        break;
    default:
        sf_tcres_state_8014A818 = 2;
        break;
    }
    return 0;
}
