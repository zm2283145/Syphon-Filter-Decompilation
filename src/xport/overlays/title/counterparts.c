/* Guest twins of the TITLE.OVL counterpart routines in src/recovered/overlay_title_counterparts.c. */
#include "sf/overlay_title.h"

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
    if (!(sf_title_card_head_8014A816 != sf_title_card_tail_8014A814)) EGSDebugAssert(1, 0, sf_title_text_80146D04, 0x450);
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

    if (sf_title_gSystemTick >= sf_title_movie_interrupt_8014A80C && (sf_title_cur_item_8014A8F0 != 0 || !sf_title_movie_open_80141A20)) {
        SysStopMovie();
        if (++sf_title_cur_item_8014A8F0 < 3) {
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

    if (sf_title_cur_item_8014A8F0 == 0) {
        UnpauseTerrainStream();
        SysPlayMovie(&sf_title_movies_8014A4F8[0]);
        sf_title_movie_interrupt_8014A80C = sf_title_gSystemTick + 40;
    } else {
        TitleAdvanceAttractMovie();
    }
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
