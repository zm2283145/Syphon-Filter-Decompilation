/* SF1 unit: pickup part 1 of 2 */
#include "sf/main_a_retail.h"

/* StringTakeAmmoMsg: formats item name, ammo kind, plural suffix and the "taken" text (all retail data). */
int32_t StringTakeAmmoMsg(char *output, int16_t count, int16_t item, uint8_t named, uint8_t plural)
{
    extern char *gUseMsgs[];
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sprintf(out, format, a, b, c, d)
#else
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), (uint32_t)(uintptr_t)(d))
#endif
    char *kind = sub_8008B668(item, named, plural);

    return SF_USE_SPRINTF6(output, SfTakeAmmoFormat, gUseMsgs[item], kind,
                           count != 1 ? SfPluralSuffix : SfEmptyString, SfTakenText);
#undef SF_USE_SPRINTF6
}

int32_t StringObjectiveObjectsRemaining2(char *output, const char *format, const char *unit,
                                         int32_t detail, int32_t completed, int32_t total)
{
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sprintf(out, format, a, b, c, d)
#else
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), (uint32_t)(uintptr_t)(d))
#endif
    int32_t remaining = total;

    if (completed != total)
        remaining = total - completed;
    return SF_USE_SPRINTF6(output, format, remaining, remaining == total ? SfEmptyString : unit,
                           remaining != 1 ? SfPluralSuffix : SfEmptyString, detail);
#undef SF_USE_SPRINTF6
}


/* SF1 unit: counterpart_matches part 3 of 127 */
/* 0x8008B7C8 */
void StringMaxedAmmoMsg(char *buffer, int16_t item, uint8_t named, uint8_t plural)
{
    extern char *gUseMsgs[];
    extern const char *SfWord_80116154;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_MAXED_SPRINTF(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_MAXED_SPRINTF(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif

    SF_MAXED_SPRINTF(buffer, SfWord_80116154, gUseMsgs[item], sub_8008B668(item, named, plural));
#undef SF_MAXED_SPRINTF
}


/* SF1 unit: claude_main_r3 part 12 of 35 */
/* 0x8008B8B0: StringUndamagedFlakJacket (existing binding name; prototype MAP StringUndamagedFlakJacket, UnfilteredSyphon strings.c). Formats use message 24 into the buffer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void StringUndamagedFlakJacket(char *buffer)
{
    extern char *gUseMsgs[];
    extern const char *SfWord_80116158;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
    sprintf(buffer, SfWord_80116158, gUseMsgs[24]);
#else
    sf_host_sprintf6(buffer, SfWord_80116158, (uint32_t)(uintptr_t)gUseMsgs[24], 0, 0, 0);
#endif
}

/* 0x8008B82C: StringTakeObjectMsg (existing binding name; prototype MAP StringTakeObjectMsg, UnfilteredSyphon strings.c). Formats the take-object message with the plural suffix for items 18 and 19 when count is not 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void StringTakeObjectMsg(char *buffer, int32_t count, int16_t id)
{
    extern char *gUseMsgs[];
    extern const char *SfWord_8011614C;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
    sprintf(buffer, SfWord_8011614C, gUseMsgs[id],
            (id == 18 || id == 19) ? (count != 1 ? SfPluralSuffix : SfEmptyString) : SfEmptyString, SfTakenText);
#else
    sf_host_sprintf6(buffer, SfWord_8011614C, (uint32_t)(uintptr_t)gUseMsgs[id],
            (uint32_t)(uintptr_t)((id == 18 || id == 19) ? (count != 1 ? SfPluralSuffix : SfEmptyString) : SfEmptyString),
            (uint32_t)(uintptr_t)SfTakenText, 0);
#endif
}


/* SF1 unit: counterpart_matches part 38 of 127 */
/* 0x8008B8DC: StringObjectiveMsg (prototype MAP name). Formats the objective status line from two completion flags. */
void StringObjectiveMsg(char *buffer, int32_t unused, uint32_t primary, uint32_t secondary)
{
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_OBJECTIVE_SPRINTF3(out, format, a, b, c) sprintf(out, format, a, b, c)
#define SF_OBJECTIVE_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_OBJECTIVE_SPRINTF3(out, format, a, b, c) \
    sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), 0)
#define SF_OBJECTIVE_SPRINTF2(out, format, a, b) \
    sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern char *SfWord_80116194;
    extern char *SfWord_8011619C;
    extern char *SfWord_801161A8;
    extern char *SfWord_801161AC;
    extern char *SfWord_801161B0;
    extern char *SfWord_801161BC;
    extern char *SfWord_801161C0;
    (void)unused;
    if ((uint8_t)primary && (uint8_t)secondary) {
        SF_OBJECTIVE_SPRINTF2(buffer, SfWord_80116194, SfWord_801161AC, SfWord_801161C0);
        return;
    }
    SF_OBJECTIVE_SPRINTF3(buffer, SfWord_8011619C, SfWord_801161A8, (uint8_t)primary ? SfWord_801161AC : SfWord_801161B0,
                          (uint8_t)secondary ? SfWord_801161C0 : SfWord_801161BC);
#undef SF_OBJECTIVE_SPRINTF3
#undef SF_OBJECTIVE_SPRINTF2
}


/* SF1 unit: demo_map_matches part 35 of 270 */
/* 0x8008BB2C: StringInitMessages (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Resets both sub-objective status records and formats the objectives-remaining and eliminate-target message strings. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringInitMessages(void)
{
    typedef struct SfSubObjString { uint16_t handle; uint16_t pad2; char *fmt; } SfSubObjString;
    extern SfSubObjString sfSubObjInfo[] __asm__("mStringSubObjectiveInfo");
    extern char SfEmptyString[];
    extern char SfPluralSuffix[];
    extern int32_t sfWord80116B2C[] __asm__("SfWord_80116B2C");
    extern char *SfStrPtr_801161D0;
    extern char *SfStrPtr_801161CC;
    extern char *SfStrPtr_80116348;
    extern char *SfStrTbl_8010DE84[];
    extern char SfText_80130130[];
    extern char gEliminateRhoemerMsg[];
    int32_t i;

    for (i = 0; i < 2; i++) {
        sfSubObjInfo[i].handle = 0xFFFF;
        sfSubObjInfo[i].fmt = 0;
    }
    sprintf(SfText_80130130, SfStrPtr_801161D0, SfStrTbl_8010DE84[0],
            sfWord80116B2C[0] != 1 ? SfPluralSuffix : SfEmptyString);
    sprintf(gEliminateRhoemerMsg, SfStrPtr_801161CC, SfStrPtr_80116348);
}
#endif

/* 0x8008B96C: StringMissionCompletedMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Empty mission-completed message hook. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringMissionCompletedMsg(char *buf)
{
}
#endif


/* SF1 unit: demo_map_matches part 18 of 270 */
/* 0x8008B974: StringMissionFailedMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Formats the mission-failed message into a stack buffer and reports it through LevelObjectivesIncomplete. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringMissionFailedMsg(void)
{
    extern int sprintf(char *buf, const char *fmt, ...);
    extern void LevelObjectivesIncomplete(const char *message);
    extern char *SfWord_80116198;
    extern char *SfWord_801161A8;
    extern char SfEmptyString[];
    extern char *SfWord_801161BC;
    char buf[32];

    sprintf(buf, SfWord_80116198, SfWord_801161A8, SfEmptyString, SfWord_801161BC);
    LevelObjectivesIncomplete(buf);
}
#endif

/* 0x8008BCAC: StringReplaceContactMeiXingMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Removes the contact-Mei-Xing status string if it is still showing, optionally posts a replacement status message with noise, and clears the handle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringReplaceContactMeiXingMsg(char *msg)
{
    extern uint16_t gContactMeiXingMsgH;
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void TextRemoveString(uint16_t handle);
    extern int32_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);

    if (TextIsStringShowing(gContactMeiXingMsgH)) {
        TextRemoveString(gContactMeiXingMsgH);
    }
    if (msg != NULL) {
        TextStringMakeNoise(TextStatusMessage(msg, 0), 1);
    }
    gContactMeiXingMsgH = 0xFFFF;
}
#endif


/* SF1 unit: demo_map_matches part 30 of 270 */
/* 0x8008B9B4: StringInteractObjectsRemaining (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Formats the objects-remaining message, replaces the previous sub-objective status string and records the new handle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringInteractObjectsRemaining(char *fmt, int32_t left)
{
    typedef struct { uint16_t handle; uint16_t pad2; char *fmt; } SfSubObjectiveString;
    extern SfSubObjectiveString mStringSubObjectiveInfo[2];
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void TextRemoveString(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    char buf[128];
    int32_t i;
    int32_t slot = 2;

    sprintf(buf, fmt, left, left != 1 ? SfPluralSuffix : SfEmptyString);
    for (i = 0; i < 2; i++) {
        if (!TextIsStringShowing(mStringSubObjectiveInfo[i].handle)) {
            slot = i;
        } else if (mStringSubObjectiveInfo[i].fmt == fmt) {
            TextRemoveString(mStringSubObjectiveInfo[i].handle);
        }
    }
    if (slot != 2) {
        mStringSubObjectiveInfo[slot].fmt = fmt;
        mStringSubObjectiveInfo[slot].handle = TextStatusMessage(buf, 0);
    }
}
#endif


/* SF1 unit: demo_map_matches part 24 of 270 */
/* 0x8008BBCC: StringContactMeiXingMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Formats the contact-Mei-Xing message with the button mapped to action 1 and a level-dependent suffix, posts it as a status message with noise and queues its removal timer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t StringContactMeiXingMsg(void)
{
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);
    extern void SysExeTickQueueTimer(uint32_t callback, int32_t delay, uint32_t argument);
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void);
    extern uint16_t gContactMeiXingMsgH;
    extern uint32_t gJoyMap[];
    extern char *SfData_8010BB18[];
    extern uint16_t sfMeiXingLevel[] __asm__("gSysInfo");
    extern char *SfWord_801161C8;
    extern char *SfWord_801161C4;
    extern char *SfWord_80116324;
    extern char SfData_801216D8[];
    uint32_t i;
    uint32_t action = 1;
    char *button;

    for (i = 0; i < 9; i++) {
        if (gJoyMap[i] == action) {
            button = SfData_8010BB18[i];
            goto found;
        }
    }
    button = NULL;
found:
    sprintf(SfData_801216D8, SfWord_801161C8, button,
            (sfMeiXingLevel[0] != 10 && sfMeiXingLevel[0] != 11 && sfMeiXingLevel[0] != 12 && sfMeiXingLevel[0] != 13)
                ? SfWord_80116324 : SfWord_801161C4);
    gContactMeiXingMsgH = TextStatusMessage(SfData_801216D8, 100);
    SysExeTickQueueTimer((uint32_t)LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactMeiXingMsgH, 1);
    return gContactMeiXingMsgH;
}
#endif


/* SF1 unit: counterpart_matches part 73 of 127 */
/* 0x8008BD14: PickupInitData (prototype and demo MAP name). Clears the two use-message slots, the four pickup slots and the 27-entry key table, zeroes the pickup counters, resyncs the long-text tick with gExeTick and clears the locked-string, use-string, key, switch, bomb, level-object and computer callbacks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PickupInitData(void)
{
    struct SfPickupSlot6 {
        uint16_t id;
        int16_t a;
        int16_t b;
    };
    struct SfPickupSlot8 {
        int16_t id;
        uint8_t a;
        uint8_t b;
        int16_t c;
        int16_t d;
    };
    extern uint16_t SfHalf_80121764[];
    extern uint8_t SfByte_8012179C[];
    extern int32_t SfWord_8011683C;
    extern int32_t SfWord_80116840;
    extern uint32_t SfWord_80116B2C;
    extern uint32_t SfWord_80116B20;
    extern uint16_t SfHalf_80116834;
    extern uint8_t SfByte_80116838;
    extern uint8_t SfByte_80116844;
    extern uint8_t SfByte_80116848;
    extern uint8_t SfByte_80116960;
#ifdef SF_PS1_MATCHING
    extern struct SfPickupSlot6 sfPickupSlots6[] __asm__("SfHalf_80121758");
    extern struct SfPickupSlot8 sfPickupSlots8[] __asm__("SfHalf_80121738");
    extern uint32_t sfPickupExeTick __asm__("gExeTick");
    extern uint32_t sfPickupLongTextTick __asm__("gNextTickAllowMsgLongText");
#else
    extern uint32_t gExeTick;
#define sfPickupSlots6 ((struct SfPickupSlot6 *)sf_draft_guest_ptr(0x80121758u))
#define sfPickupSlots8 ((struct SfPickupSlot8 *)sf_draft_guest_ptr(0x80121738u))
#define sfPickupExeTick gExeTick
#define sfPickupLongTextTick gNextTickAllowMsgLongText
#endif
    int32_t i;

    for (i = 0; i < 2; i++) {
        sfPickupSlots6[i].id = 0xFFFF;
        sfPickupSlots6[i].b = -1;
        sfPickupSlots6[i].a = -1;
    }
    for (i = 0; i < 4; i++) {
        sfPickupSlots8[i].id = -1;
        sfPickupSlots8[i].a = 0;
        sfPickupSlots8[i].b = 0;
        sfPickupSlots8[i].c = 0;
        sfPickupSlots8[i].d = 0;
    }
    SfWord_8011683C = 0;
    SfWord_80116840 = 0;
    SfWord_80116B2C = 0;
    SfWord_80116B20 = 0;
    sfPickupLongTextTick = sfPickupExeTick;
    for (i = 0; i < 27; i++) {
        SfHalf_80121764[i] = 0xFFFF;
        SfByte_8012179C[i] = 0;
    }
    SfHalf_80116834 = 0xFFFF;
    SfByte_80116838 = 0;
    SfByte_80116844 = 0;
    SfByte_80116848 = 0;
    SfByte_80116960 = 0;
    SetLockedStringCallback(0);
    SetUseStringCallback(0);
    PickupSetKeyCallback(0);
    UseSetSwitchCallback(0);
    UseSetBombCallback(0);
    UseSetLevSpecObjCallback(0);
    UseSetComputerCallback(0);
}


