/* Guest twins of the MENU.OVL counterpart routines in src/recovered/overlay_menu_counterparts.c. */
#include "sf/overlay_menu.h"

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

/* MENU 0x8013E180; authored name; map-locate routine in the prototype MapLocateSubway slot, retail single-map form with recalibrated constants. Negative divisors reproduce the retail subtract-then-add order. */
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
    extern sint32 sf_menu_word_80115FE8;
    extern uint8 sf_menu_byte_80115C8A;
    extern sint32 sf_menu_word_801164B4;
    extern sint32 sf_menu_word_80115FF0;
    sint32 flags = (NPCDebugGetNoDamageFlag() != 0) << 4;

    if (sf_menu_word_80115FE8) {
        flags |= 0x400;
    }
    if (!sf_menu_byte_80115C8A) {
        flags |= 0x80;
    }
    if (sf_menu_word_801164B4) {
        flags |= 0x200;
    }
    if (sf_menu_word_80115FF0) {
        flags |= 0x800;
    }
    return flags;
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
    extern struct SfMoMenuItem sf_menu_joy_items_801461C0[13];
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
    for (i = 0; i < 9; i++) {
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
