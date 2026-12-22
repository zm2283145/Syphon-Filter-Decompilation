/* SF1 unit: demo_map_matches part 76 of 270 */
/* 0x8008B668: StringGetAmmoKind (authored name; counterpart unnamed in both MAPs). Formats the first weapon-name table entry into the shared buffer SfData_80121718 and returns the empty string, the ' shell' or ' bullet' suffix pointer, or the formatted buffer for item 20, by the two flag bytes. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
char *StringGetAmmoKind(int16_t id, uint8_t named, uint8_t shell)
{
    extern int sprintf(char *buffer, const char *format, ...);
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    extern char SfData_8011637C[];
    extern char *SfWord_8010DE68[];
    extern char *SfWord_8011617C;
    extern char *SfWord_80116188;
    extern char SfEmptyString[];
    char *s;

    sprintf(SfData_80121718, SfWord_80116164, SfData_8011637C, SfWord_8010DE68[0]);
    if (named) {
        if (shell) {
            if (id != 20)
                s = SfWord_8011617C;
            else
                s = SfData_80121718;
        } else {
            s = SfWord_80116188;
        }
    } else {
        s = SfEmptyString;
    }
    return s;
}
#endif


/* SF1 unit: pickup part 1 of 2 */
#include "sf/main_a_retail.h"

/* StringTakeAmmoMsg: formats item name, ammo kind, plural suffix and the "taken" text (all retail data). */
int32_t StringTakeAmmoMsg(char *output, int16_t count, int16_t item, uint8_t named, uint8_t plural)
{
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* Japan and PAL: hand back a fixed string; the two grenade kinds have separate plural strings. */
    extern char *SfJpTakeAmmoMsgs[];
    char *text;

    if ((item != 18 && item != 19) || count == 1)
        text = SfJpTakeAmmoMsgs[item];
    else if (item == 18)
        text = SfJpTakeAmmoMsgs[28];
    else
        text = SfJpTakeAmmoMsgs[29];
    *(char **)output = text;
#else
    extern char *gUseMsgs[];
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sprintf(out, format, a, b, c, d)
#else
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), (uint32_t)(uintptr_t)(d))
#endif
    char *kind = StringGetAmmoKind(item, named, plural);

    return SF_USE_SPRINTF6(output, SfTakeAmmoFormat, gUseMsgs[item], kind,
                           count != 1 ? SfPluralSuffix : SfEmptyString, SfTakenText);
#undef SF_USE_SPRINTF6
#endif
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
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* Japan and PAL: unit and detail are the plural and singular formats for a partial count. */
    if (remaining != total) {
        format = (const char *)detail;
        if (remaining >= 2)
            format = unit;
    }
    return sprintf(output, format, remaining);
#else
    return SF_USE_SPRINTF6(output, format, remaining, remaining == total ? SfEmptyString : unit,
                           remaining != 1 ? SfPluralSuffix : SfEmptyString, detail);
#endif
#undef SF_USE_SPRINTF6
}


/* SF1 unit: counterpart_matches part 3 of 128 */
/* 0x8008B7C8 */
void StringMaxedAmmoMsg(char *buffer, int16_t item, uint8_t named, uint8_t plural)
{
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* Japan and PAL: the two grenade kinds use the plural strings. */
    extern char *SfJpMaxedAmmoMsgs[];
    char *text;

    if (item != 18 && item != 19)
        text = SfJpMaxedAmmoMsgs[item];
    else if (item == 18)
        text = SfJpMaxedAmmoMsgs[28];
    else
        text = SfJpMaxedAmmoMsgs[29];
    *(char **)buffer = text;
#else
    extern char *gUseMsgs[];
    extern const char *SfWord_80116154;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_MAXED_SPRINTF(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_MAXED_SPRINTF(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif

    SF_MAXED_SPRINTF(buffer, SfWord_80116154, gUseMsgs[item], StringGetAmmoKind(item, named, plural));
#undef SF_MAXED_SPRINTF
#endif
}


/* SF1 unit: claude_main_r3 part 12 of 35 */
/* 0x8008B8B0: StringUndamagedFlakJacket (existing binding name; prototype MAP StringUndamagedFlakJacket, UnfilteredSyphon strings.c). Formats use message 24 into the buffer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void StringUndamagedFlakJacket(char *buffer)
{
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern char *SfJpMaxedAmmoMsgs[];

    *(char **)buffer = SfJpMaxedAmmoMsgs[24];
#else
    extern char *gUseMsgs[];
    extern const char *SfWord_80116158;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
    sprintf(buffer, SfWord_80116158, gUseMsgs[24]);
#else
    sf_host_sprintf6(buffer, SfWord_80116158, (uint32_t)(uintptr_t)gUseMsgs[24], 0, 0, 0);
#endif
#endif
}

/* 0x8008B82C: StringTakeObjectMsg (existing binding name; prototype MAP StringTakeObjectMsg, UnfilteredSyphon strings.c). Formats the take-object message with the plural suffix for items 18 and 19 when count is not 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void StringTakeObjectMsg(char *buffer, int32_t count, int16_t id)
{
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* Japan and PAL: hand back a fixed string; the two grenade kinds have separate plural strings. */
    extern char *SfJpTakeObjectMsgs[];
    char *text;

    if ((id != 18 && id != 19) || count == 1)
        text = SfJpTakeObjectMsgs[id];
    else if (id == 18)
        text = SfJpTakeObjectMsgs[28];
    else
        text = SfJpTakeObjectMsgs[29];
    *(char **)buffer = text;
#else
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
#endif
}


/* SF1 unit: counterpart_matches part 39 of 128 */
/* 0x8008B8DC: StringObjectiveMsg (prototype MAP name). Formats the objective status line from two completion flags. */
void StringObjectiveMsg(char *buffer, int32_t unused, uint32_t primary, uint32_t secondary)
{
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* Japan and PAL: three fixed strings instead of an assembled sentence. */
    extern char *SfJpObjectiveMsg0;
    extern char *SfJpObjectiveMsg1;
    extern char *SfJpObjectiveMsg2;
    char *text;

    if ((uint8_t)primary) {
        if (!(uint8_t)secondary)
            text = SfJpObjectiveMsg1;
        else
            text = SfJpObjectiveMsg2;
    } else {
        text = SfJpObjectiveMsg0;
    }
    *(char **)buffer = text;
#else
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
#endif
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
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern char *SfJpObjectiveCountMsg;
    extern char *SfJpObjectiveCountSingle;
    extern char *SfJpObjectiveCountPlural;
#endif
    int32_t i;

    for (i = 0; i < 2; i++) {
        sfSubObjInfo[i].handle = 0xFFFF;
        sfSubObjInfo[i].fmt = 0;
    }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    SfJpObjectiveCountMsg = sfWord80116B2C[0] < 2 ? SfJpObjectiveCountSingle : SfJpObjectiveCountPlural;
#else
    sprintf(SfText_80130130, SfStrPtr_801161D0, SfStrTbl_8010DE84[0],
            sfWord80116B2C[0] != 1 ? SfPluralSuffix : SfEmptyString);
    sprintf(gEliminateRhoemerMsg, SfStrPtr_801161CC, SfStrPtr_80116348);
#endif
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
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern const char *SfMissionFailedMessage;

    LevelObjectivesIncomplete(SfMissionFailedMessage);
#else
    char buf[32];

    sprintf(buf, SfWord_80116198, SfWord_801161A8, SfEmptyString, SfWord_801161BC);
    LevelObjectivesIncomplete(buf);
#endif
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
void StringInteractObjectsRemaining(
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    char *buf, char *fmt, char *single, /* Japan and PAL: the caller supplies the buffer and both formats */
#else
    char *fmt,
#endif
    int32_t left)
{
    typedef struct { uint16_t handle; uint16_t pad2; char *fmt; } SfSubObjectiveString;
    extern SfSubObjectiveString mStringSubObjectiveInfo[2];
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void TextRemoveString(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
    char buf[128];
#endif
    int32_t i;
    int32_t slot = 2;

#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    sprintf(buf, left < 2 ? single : fmt, left);
#else
    sprintf(buf, fmt, left, left != 1 ? SfPluralSuffix : SfEmptyString);
#endif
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
    extern char *SfContactLianFormat;
    extern char *SfContactMarkinsonFormat;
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
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    sprintf(SfData_801216D8,
            (sfMeiXingLevel[0] == 10 || sfMeiXingLevel[0] == 11 || sfMeiXingLevel[0] == 12 || sfMeiXingLevel[0] == 13)
                ? SfContactMarkinsonFormat : SfContactLianFormat, button);
#else
    sprintf(SfData_801216D8, SfWord_801161C8, button,
            (sfMeiXingLevel[0] != 10 && sfMeiXingLevel[0] != 11 && sfMeiXingLevel[0] != 12 && sfMeiXingLevel[0] != 13)
                ? SfWord_80116324 : SfWord_801161C4);
#endif
    gContactMeiXingMsgH = TextStatusMessage(SfData_801216D8, 100);
    SysExeTickQueueTimer((uint32_t)LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactMeiXingMsgH, 1);
    return gContactMeiXingMsgH;
}
#endif


