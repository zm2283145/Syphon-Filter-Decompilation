/* SF1 unit: level_object_matrix */
#include "sf/recovered.h"
int32_t LevelGetGameObjectMatrix(int32_t index,SfMatrix32 *output)
{
    int32_t result;
    if(index>=SF_LEVEL_MATRIX_COUNT || index<0)return 0;
    else{
        result=1;
#ifdef SF_PS1_MATCHING
        *output=SF_LEVEL_MATRIX_RECORD(index)->matrix_04;
#else
        sf_get_matrix_copy(output,&SF_LEVEL_MATRIX_RECORD(index)->matrix_04,4);
#endif
    }
    return result;
}

/* SF1 unit: main_a_retail part 80 of 278 */
/* LevelGetGameObjectStartPosition: retail 0x800170D8, 104 bytes; prototype 0x80016DA8 (SIPHON.MAP). */
int32_t LevelGetGameObjectStartPosition(int32_t index, int32_t * out)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    int32_t *start;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    start = (int32_t *)((uintptr_t)(index * 76) + (uintptr_t)gameObjectsInfo + 0x18);
    out[0] = start[0];
    out[1] = start[1];
    out[2] = start[2];
    return 1;
}


/* SF1 unit: main_a_retail part 24 of 278 */
/* LevelGetPathInfo: retail 0x80017140, 104 bytes; no prototype map counterpart (authored name). */
int32_t LevelGetPathInfo(int32_t index, int32_t * first, int32_t * second)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    *second = *(int32_t *)((uint8_t *)&gameObjectsInfo[index] + 44);
    *first = *(int32_t *)((uint8_t *)&gameObjectsInfo[index] + 40);
    return 1;
}


/* SF1 unit: main_a_retail part 53 of 278 */
/* LevelLoadHMD: retail 0x800171A8, 156 bytes; prototype 0x80016E78 (SIPHON.MAP). */
void LevelLoadHMD(const char ** names, uint32_t * out, int32_t base)
{
    extern SfHogHandleView4 * gHanHogFile;
    extern SfHogHandleView4 * gHanLvlHogFile;
    SfHogHandleView4 *hog;
    int32_t i;
    if (base == 0)
        hog = gHanHogFile;
    else
        hog = gHanLvlHogFile;
    for (i = 0; names[i] != 0; i++)
        EGSHogGetBlockByName(hog, names[i], &out[base + i]);
}


/* SF1 unit: level_resources */
#include "sf/recovered.h"
uint32_t LevelGetModel(const char *name,uint32_t *output)
{
    uint32_t result=EGSHogGetBlockByName(SF_LEVEL_PERM_HOG,name,output);
    if(result)*SF_HOG_OUTPUT(output)=0;
    return result;
}

uint32_t LevelGetHMDModel(const char *name,uint32_t *output)
{
    return EGSHogGetBlockByName(SF_LEVEL_PERM_HOG,name,output);
}

/* SF1 unit: level_object_class */
#include "sf/recovered.h"

uint32_t LevelGameObjectIsInvisibleClass(int16_t index)
{
    int32_t kind;
    uint32_t definition;
    if(index!=666){
        definition=SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00;
        kind=SF_LEVEL_INVISIBLE_MODEL(definition)->class_00;
    }else kind=666;
    switch(kind){
    case 14:case 24:case 34:case 93:case 95:case 115:case 116:case 119:
        return 1;
    default:return 0;
    }
}

/* SF1 unit: main_a_retail part 121 of 278 */
/* LevelSetupLights: retail 0x80017390, 92 bytes; prototype 0x800170AC (SIPHON.MAP). */
void LevelSetupLights(void)
{
    extern SfCamera * gCamera;
    extern uint8_t * gLevData;
    int32_t display = *(int32_t *)gCamera;
    if (*gLevData) {
        EGSDisplayFogOn(display);
        EGSDisplaySetFogColor(display, (uint32_t)(uintptr_t)(gLevData + 4));
    }
}


/* SF1 unit: main_a_retail part 175 of 278 */
/* LevelPlaySOLMovie: retail 0x800173EC, 112 bytes; prototype 0x80017108 (SIPHON.MAP). */
void LevelPlaySOLMovie(void)
{
    typedef struct {
        char name[128];
        int16_t width;
        int16_t height;
        int16_t x;
        int16_t y;
        uint8_t flag_88;
        uint8_t flag_89;
        uint8_t opaque_8a[22];
    } SfMoviePlayRequest;
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern char SfSOLMovieFormat[];
    extern void SysPlayMovie(SfMoviePlayRequest *request);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_SOL_SPRINTF sprintf
#else
#define SF_SOL_SPRINTF sf_host_sprintf_s
#endif
    SfMoviePlayRequest movie;
    SF_SOL_SPRINTF(movie.name, SfSOLMovieFormat, gLevelNames[gSysInfo]);
#undef SF_SOL_SPRINTF
    movie.width = 320;
    movie.height = 240;
    movie.y = 40;
    movie.x = 0;
    movie.flag_88 = 1;
    movie.flag_89 = 0;
    SysPlayMovie(&movie);
}


/* SF1 unit: main_a_retail part 2 of 278 */
/* SYSCameraInit: retail 0x80018008, 12 bytes; prototype 0x80017C48 (SIPHON.MAP). */
void SYSCameraInit(void)
{
    extern int16_t SfCameraInitHalfword;
    SfCameraInitHalfword = 0;
}

/* LevelSetEOLCallback: retail 0x8001745C, 16 bytes; prototype 0x800171B8 (SIPHON.MAP). */
void * LevelSetEOLCallback(void * callback)
{
    extern void * SfLevelEOLCallback;
    void *previous = SfLevelEOLCallback;
    SfLevelEOLCallback = callback;
    return previous;
}

/* Legacy API name. This US setter at 0x8001746C changes the movie callback
 * read by LevelDoEOLMovie. The objective provider is one word later and its
 * setter is sub_8001747C. Keep this API and its address paired. */
void * LevelSetObjectiveInstructionsCallback(void * callback)
{
    extern void * SfLevelObjectiveInstructionsCallback;
    void *previous = SfLevelObjectiveInstructionsCallback;
    SfLevelObjectiveInstructionsCallback = callback;
    return previous;
}


/* SF1 unit: claude_main_r4 part 18 of 19 */
/* US 0x80017D78, prototype MAP 0x800178EC. See MrSapps/UnfilteredSyphon
 * 8950f27, src/main/level.c. SUBWAY schedules this entry through the
 * script camera timer. The provider can clear itself during the call.
 * Retail checks the returned text and enables noise for valid handles. */
#ifdef SF_PS1_MATCHING
void LevelAddingObjectiveInstruction(void)
{
    extern char *(*objectiveInstructions)(void) __asm__("D_80115CC4");
    extern uint16_t TextStatusMessage(char *message, int32_t ticks);
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);
    char *message = objectiveInstructions ? objectiveInstructions() : 0;
    uint16_t item;

    if (message != 0) {
        item = TextStatusMessage(message, 100);
        if (item != 0xFFFF)
            TextStringMakeNoise(item, 1);
    }
}
#endif

/* US 0x8001747C. LevelSetObjectiveInstructionsCallback in the prototype
 * MAP (0x800171C8). Retain the numeric binding to distinguish the existing
 * host API at 0x8001746C, which swaps the adjacent movie callback. */
#ifdef SF_PS1_MATCHING
int32_t sub_8001747C(int32_t value)
{
    extern int32_t D_80115CC4;
    int32_t old = D_80115CC4;

    D_80115CC4 = value;
    return old;
}
#endif

/* 0x8001748C: LevelDoEOLMovie (prototype MAP name LevelDoEOLMovie; UnfilteredSyphon level.c; kept under its existing binding name). Pops the system state, runs the optional callback D_80115CC0, formats the end-of-level movie path from gLevelNames[level] and plays it (320x240, half size 40, true colour, done message 33 to 0xFFFE/0xFFFE). Retail adds the callback to the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void LevelDoEOLMovie(int32_t movie)
{
    typedef struct SfEolInfo {
        char name[128];
        int16_t width;
        int16_t height;
        int16_t unk84;
        int16_t halfSize;
        uint8_t trueColor;
        uint8_t doneMsgId;
        uint8_t pad8A[2];
        int32_t doneMsgFrom;
        int32_t doneMsgTo;
        uint8_t pad94[12];
    } SfEolInfo;
    extern void (*D_80115CC0)(void);
    extern char D_80115D68[];
    extern char *gLevelNames[];
    extern int16_t sfEolLevel[] __asm__("gSysInfo");
    extern void SysStatePop(void);
    extern void SysPlayMovie(SfEolInfo *info);
    SfEolInfo info;

    SysStatePop();
    if (D_80115CC0 != 0) {
        D_80115CC0();
    }
    sprintf(info.name, D_80115D68, gLevelNames[sfEolLevel[0]]);
    info.width = 320;
    info.height = 240;
    info.halfSize = 40;
    info.trueColor = 1;
    info.doneMsgId = 33;
    info.unk84 = 0;
    info.doneMsgFrom = 0xFFFE;
    info.doneMsgTo = 0xFFFE;
    SysPlayMovie(&info);
}
#endif


/* SF1 unit: counterpart_matches part 77 of 128 */
/* 0x80017530: LevelMissionCtrMsg (prototype and demo MAP name). Opens the centred mission-message window, adds the string at full intensity with the typing noise and returns the display time. Retail takes the time from the caller instead of deriving it from the string length. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t LevelMissionCtrMsg(char *msg, int32_t ticks)
{
    extern uint8_t TextAddWindow(int16_t x, int16_t y, int16_t width, int16_t height);
    extern void TextSetWindowJustification(uint32_t index, int32_t justification);
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b);
    uint8_t window;
    uint16_t id;

    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    id = TextAddString(window, msg, ticks, 0);
    TextSetStringIntensity(id, 255, 255, 255);
    TextStringMakeNoise(id, 1);
    return ticks;
}

/* 0x800175C8: Static callback inside the demo MAP span of LevelMissionCtrMsg (no MAP symbol). Requeues itself while XA audio plays; then stops the song on level 19 and calls LevelDoEOLMovie(0) (LevelDoEOLMovie by demo MAP order; unconfirmed). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LevelEOLMovieWaitXA(void)
{
    extern int32_t SysSoundIsXAPlaying(void);
    extern void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    extern void LevelDoEOLMovie(int32_t movie);
    extern uint16_t gSysInfo[];

    if ((uint8_t)SysSoundIsXAPlaying()) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)LevelEOLMovieWaitXA, 1, 0xE0C00000u);
        return;
    }
    if ((int16_t)gSysInfo[0] == 19) {
        sf_lower_stop_song_request(3, 0);
    }
    LevelDoEOLMovie(0);
}

/* 0x80017630: Static helper inside the demo MAP span of LevelMissionCtrMsg (no MAP symbol). When the player is alive it raises the end-of-level flag, pushes system state 5 and queues LevelEOLMovieWaitXA; otherwise it restarts the level. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LevelEOLFadeDone(void)
{
    extern uint8_t *gObjPlayer;
#ifdef SF_PS1_MATCHING
    extern uint8_t gInEOLState __asm__("SfByte_801168D8");
#else
    /* Host: MSVC has no asm labels; use the host definition directly. */
    extern uint8_t SfByte_801168D8;
#define gInEOLState SfByte_801168D8
#endif
    extern void SysStatePush(int32_t state);
    extern void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
    extern void LevelEOLMovieWaitXA(void);
    extern void LevelDoRestart(void);

    if (*(int16_t *)(*(uint8_t **)(gObjPlayer + 24) + 8) > 0) {
        gInEOLState = 1;
        SysStatePush(5);
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)LevelEOLMovieWaitXA, 1, 0xE0C00000u);
    } else {
        LevelDoRestart();
    }
}

/* SF1 unit: demo_map_matches part 85 of 270 */
/* 0x80017698: sub_80017698 (prototype SIPHON.MAP name LevelDoEOL; UnfilteredSyphon level.c; kept under its existing binding name sub_80017698 because overlay sources call it by that name). LevelDoEOL: unless already ending, asks the optional SfLevelEOLCallback (skipped when forced), then sets both end-of-level flags, resets the interface mode, saves the player's health and armour, stops controller vibration, deactivates the joystick menu, marks the EOL fade started and fades out into LevelEOLFadeDone; returns 1 when started. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_80017698(uint8_t force)
{
    typedef struct SfEolHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
    } SfEolHealth;
    typedef struct SfEolObj {
        uint8_t pad00[24];
        SfEolHealth *healthInfo;
    } SfEolObj;
    extern uint8_t (*SfLevelEOLCallback)(void);
    extern uint8_t SfByte_80115CC8;
    extern uint8_t SfByte_80115CC9;
    extern uint8_t SfByte_80116B25;
    extern int32_t SfWord_801169CC;
    extern int32_t SfWord_80116A0C;
    extern SfEolObj *sfEolPlayer __asm__("gObjPlayer");
    extern void LevelEOLFadeDone(void);
    extern void EGSDisplayFadeStart(int32_t a, int32_t b, void (*callback)(void));

    if (force || SfLevelEOLCallback == 0 || SfLevelEOLCallback()) {
        if (!SfByte_80115CC9 && !SfByte_80115CC8) {
            SfByte_80115CC8 = 1;
            SfByte_80115CC9 = 1;
            InterfaceSetMode(0);
            SfWord_801169CC = sfEolPlayer->healthInfo->health;
            SfWord_80116A0C = sfEolPlayer->healthInfo->armor;
            EGSDeviceControllerVibrate(2, 0, 0);
            JoystickDeactivateMenu(1);
            SfByte_80116B25 = 1;
            EGSDisplayFadeStart(1, 4, LevelEOLFadeDone);
            return 1;
        }
    }
    return 0;
}
#endif


/* SF1 unit: counterpart_matches part 60 of 128 */
/* 0x80017778: LevelDoRestart (prototype and demo MAP name: the slot before LevelZoom2 in both maps). Stops XA, runs the restart hook and halts in mode 3. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LevelDoRestart(void)
{
    extern void SysStopXA(void);
    extern int32_t SysHalt(uint8_t mode);
    extern void sub_8003B030(void);

    SysStopXA();
    sub_8003B030();
    SysHalt(3);
}


/* SF1 unit: main_a_retail part 195 of 278 */
/* LevelZoom2: retail 0x800177A8, 36 bytes; prototype 0x800174A8 (SIPHON.MAP). */
void LevelZoom2(uint8_t *level)
{
    extern void TerrainZoom(int32_t *position, int32_t sector);
    TerrainZoom((int32_t *)level, *(int32_t *)(level + 12));
}


/* SF1 unit: claude_main_r3 part 8 of 35 */
/* 0x800177CC: LevelStartZoom (retail inventory name). When zoom entry index of the level data (16-byte entries from offset 12) is nonzero, queues LevelZoom2 with it, cuts the camera behind the player and returns 1; else returns 0. Match-main round 3, reconstructed from the US retail executable. */
int32_t LevelStartZoom(int32_t index)
{
    typedef struct SfLvZoom {
        int32_t a;
        int32_t b;
        int32_t c;
        int32_t d;
    } SfLvZoom;
    typedef struct SfLvData {
        uint8_t pad00[12];
        SfLvZoom zoom[1];
    } SfLvData;
#ifdef SF_PS1_MATCHING
    extern SfLvData *sfLvData __asm__("gLevData");
#define SF_LV_DATA sfLvData
#else
#define SF_LV_DATA ((SfLvData *)(void *)gLevData)
#endif
    extern void LevelZoom2(uint8_t *level);
    SfLvZoom *entry = &SF_LV_DATA->zoom[index];

    if (entry->a != 0 || entry->b != 0 || entry->c != 0) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)LevelZoom2, 1, (uint32_t)(uintptr_t)entry);
        GameCameraRequestCutToBehind();
        return 1;
    }
    return 0;
#undef SF_LV_DATA
}


/* SF1 unit: claude_main_r1 part 8 of 29 */
/* 0x80017844: LevelRequestRestart (retail inventory name). One-shot restart request: sets the small-data latch, deletes the bomb marker, resets the interface mode and queues LevelDoRestart through EGSDisplayFadeStart(1, 8, LevelDoRestart). Reconstructed from the US retail executable. */
void LevelRequestRestart(int32_t unused)
{
    extern uint8_t SfByte_80115CCA;
    extern void InterfaceDeleteBomb(void);
    extern void InterfaceSetMode(int32_t mode);
    extern void LevelDoRestart(void);
    extern void EGSDisplayFadeStart(int32_t a, int32_t b, void (*callback)(void));

    (void)unused;
    if (SfByte_80115CCA == 0) {
        SfByte_80115CCA = 1;
        InterfaceDeleteBomb();
        InterfaceSetMode(0);
        EGSDisplayFadeStart(1, 8, LevelDoRestart);
    }
}


/* SF1 unit: claude_main_r1 part 25 of 29 */
/* 0x80017890: LevelShowFailureAndRestart (retail inventory name). One-shot: shows the pending mission message (unless suppressed) for twice its length plus 224 ticks, calls LevelRequestRestart(0) and queues LevelRestartTimerCallback. Match-main round 2, reconstructed from the US retail executable. */
void LevelShowFailureAndRestart(void)
{
    extern uint8_t SfByte_80115CC8;
    extern uint8_t SfByte_80115CC9;
    extern char *SfWord_801162DC;
    extern size_t strlen(const char *s);
    extern int32_t LevelMissionCtrMsg(char *msg, int32_t ticks);
    extern void LevelRequestRestart(int32_t a);
    extern void LevelRestartTimerCallback(void);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);

    if (SfByte_80115CC9 == 0) {
        SfByte_80115CC9 = 1;
        if (SfByte_80115CC8 == 0)
            LevelMissionCtrMsg(SfWord_801162DC, (int32_t)strlen(SfWord_801162DC) * 2 + 224);
        LevelRequestRestart(0);
        SysExeTickQueueTimer((void *)(uintptr_t)LevelRestartTimerCallback, 0, 0);
    }
}


/* SF1 unit: demo_map_matches part 210 of 270 */
/* Retail 0x80017904, 56 bytes. Calls the existing game-over handler only while both message latches are clear. The function name remains authored.
 * Reconstructed from US retail. */
#ifdef SF_PS1_MATCHING
void LevelFailIfNotEnding(void)
{
    extern uint8_t SfByte_80115CC8;
    extern uint8_t SfByte_80115CC9;
    extern void LevelShowFailureAndRestart(void);
    if (!SfByte_80115CC9 && !SfByte_80115CC8)
        LevelShowFailureAndRestart();
}
#endif

/* Retail 0x8001793C, 52 bytes. Timer callback that disables menu input and forwards its argument to the existing restart request. The argument is forwarded unchanged and its original name is unknown.
 * Reconstructed from US retail. */
#ifdef SF_PS1_MATCHING
void LevelRestartTimerCallback(int32_t argument)
{
    extern void LevelRequestRestart(int32_t argument);
    JoystickDeactivateMenu(1);
    LevelRequestRestart(argument);
}
#endif

/* Retail 0x80017970, 456 bytes. Prototype SIPHON.MAP names LevelMissionFailed. Records the appropriate objective-failure bit, handles XA interruption and level-specific failure speech, displays the message and queues the restart callback. Retail uses track 269 and 200-tick message and timer intervals.
 * Reconstructed from US retail. MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) supplied prototype orientation.
 * Record fields are authored access views. Original allocation extents remain unknown. */
#ifdef SF_PS1_MATCHING
void LevelMissionFailed(int16_t reason, int32_t xa, uint8_t secondary)
{
    typedef struct SfMissionHealth { uint8_t pad00[8]; int16_t health; } SfMissionHealth;
    typedef struct SfMissionPlayer { uint8_t pad00[24]; SfMissionHealth *health; } SfMissionPlayer;
    typedef struct SfMissionObjectives { uint8_t pad00[20]; uint32_t secondary_failures; uint8_t pad18[8]; uint32_t primary_failures; } SfMissionObjectives;
    extern SfMissionPlayer *sfMissionPlayer __asm__("gObjPlayer");
    extern SfMissionObjectives *sfMissionObjectives __asm__("SfNpcObjectiveState");
    extern uint8_t gMissionFailed __asm__("SfByte_80116B24");
    extern uint8_t mMissionFailedMsgFlag __asm__("SfByte_80115CC8");
    extern uint16_t sfMissionLevel __asm__("gSysInfo");
    extern uint32_t sfMissionTick __asm__("gExeTick");
    extern uint32_t mNextTickAllowMsgMissionFailed;
    extern void SysStopXA(void);
    extern void sfMissionPlayXA(int32_t track, int32_t entity, int32_t force) __asm__("SysPlayXA");
    extern int32_t LevelMissionCtrMsg(char *message, int32_t ticks);
    extern void LevelRestartTimerCallback(int32_t argument);
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* PAL: the objective text comes back as a pointer to a translated string. */
    extern void StringObjectiveMsg(char **message, int16_t reason, uint8_t secondary, int32_t complete);
    char *message = 0;
#else
    extern void StringObjectiveMsg(char *buffer, int16_t reason, uint8_t secondary, int32_t complete);
    char message[32];
#endif

    if (sfMissionPlayer->health->health <= 0)
        return;
    if (!secondary) {
        if (sfMissionObjectives) {
            if (sfMissionObjectives->primary_failures & (1u << reason))
                return;
            sfMissionObjectives->primary_failures |= 1u << reason;
        }
    } else if (sfMissionObjectives) {
        if (sfMissionObjectives->secondary_failures & (1u << reason))
            return;
        sfMissionObjectives->secondary_failures |= 1u << reason;
    }
    if (!gMissionFailed)
        gMissionFailed = 1;
    if (!mMissionFailedMsgFlag)
        mMissionFailedMsgFlag = 1;
    if (xa != -1) {
        if ((uint8_t)SysSoundIsXAPlaying())
            SysStopXA();
        if (xa == -2) {
            if (sfMissionLevel == 10 || sfMissionLevel == 11 || sfMissionLevel == 12 || sfMissionLevel == 13)
                PlayerFailMission();
            else
                sfMissionPlayXA(269, 0, 1);
        } else {
            sfMissionPlayXA(xa, 0, 1);
        }
    }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    StringObjectiveMsg(&message, (int16_t)reason, secondary, 0);
#else
    StringObjectiveMsg(message, (int16_t)reason, secondary, 0);
#endif
    if (sfMissionTick > mNextTickAllowMsgMissionFailed) {
        mNextTickAllowMsgMissionFailed = sfMissionTick + LevelMissionCtrMsg(message, 200) + 16;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgMissionFailed);
    }
    SysExeTickQueueTimer((void *)(uintptr_t)LevelRestartTimerCallback, 200, 0);
}
#endif


/* SF1 unit: main_a_retail part 109 of 278 */
/* LevelObjectivesIncomplete: retail 0x80017B38, 120 bytes; prototype 0x80017874 (SIPHON.MAP). */
void LevelObjectivesIncomplete(const char * message)
{
    extern uint32_t gExeTick;
    extern uint32_t mNextTickAllowMsgIncompleteObjectives;
    extern size_t strlen(const char *text);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
    SF_FAR_ALIAS(uint32_t, tick, gExeTick);
    if (*tick > mNextTickAllowMsgIncompleteObjectives) {
        SF_FAR_ALIAS(uint32_t, now, gExeTick);
        int32_t duration = (int32_t)strlen(message) * 2 + 24;
        mNextTickAllowMsgIncompleteObjectives = *now + duration + 16;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgIncompleteObjectives);
        TextStatusMessage(message, duration);
    }
}


/* SF1 unit: demo_map_matches part 246 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x80017BB0: reports a mission failure, with a level-specific voice cue. */
void LevelReportMissionFailed(void)
{
    extern uint8_t SfByte_80116B24;
    extern uint16_t sfMissionLevel __asm__("gSysInfo");
    extern const char *SfMissionFailureMessage_801162EC;
    extern void StringMissionFailedMsg(void);
    extern void LevelObjectivesIncomplete(const char *message);
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);
    uint16_t level;

    if (SfByte_80116B24) {
        StringMissionFailedMsg();
    } else {
        level = sfMissionLevel;
        if ((uint32_t)(level - 10) >= 2 && (uint32_t)(level - 12) >= 2)
            SysPlayXA(76, 0, 1);
        LevelObjectivesIncomplete(SfMissionFailureMessage_801162EC);
    }
}
#endif

#ifdef SF_PS1_MATCHING
/* US retail 0x80017C24: records an objective completion and shows its notification. */
void LevelObjectiveComplete(int16_t objective)
{
    typedef struct {
        uint8_t pad00[8];
        uint8_t mode;
    } SfObjectiveAction;
    typedef struct {
        uint8_t pad00[8];
        int16_t count;
    } SfObjectiveList;
    typedef struct {
        uint8_t pad00[16];
        SfObjectiveAction *action;
        uint8_t pad14[4];
        SfObjectiveList *list;
    } SfObjectivePlayer;
    typedef struct {
        uint8_t pad00[16];
        uint32_t notified;
        uint8_t pad14[4];
        uint32_t reported;
    } SfObjectiveStatus;
    extern SfObjectivePlayer *sfObjectivePlayer __asm__("gObjPlayer");
    extern SfObjectiveStatus *sfObjectiveStatus __asm__("SfNpcObjectiveState");
    extern char *sfObjectiveReminder __asm__("SfWord_801162E0");
    extern uint8_t SfByte_80116B24;
    extern uint32_t gExeTick;
    extern void LevelObjectiveAdd(int32_t objective, int32_t source);
    extern uint32_t TextStatusMessage(const char *msg, int32_t ticks);
    extern int32_t LevelMissionCtrMsg(char *msg, int32_t ticks);
    extern size_t strlen(const char *msg);
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern void StringObjectiveMsg(char **msg, int32_t objective, uint32_t primary, uint32_t secondary);
    char *message = 0;
#else
    extern void StringObjectiveMsg(char *msg, int32_t objective, uint32_t primary, uint32_t secondary);
    char message[32];
#endif
    int32_t duration;

    if (sfObjectivePlayer->list->count > 0) {
        if (sfObjectiveStatus) {
            uint32_t mask = 1U << objective;
            if (!(sfObjectiveStatus->reported & mask))
                LevelObjectiveAdd(objective, -1);
            sfObjectiveStatus->notified |= mask;
        }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        StringObjectiveMsg(&message, objective, 1, 1);
#else
        StringObjectiveMsg(message, objective, 1, 1);
#endif
        duration = strlen(message) * 2 + 24;
        SetNextTickAllowMsgLongText(gExeTick + duration + 16);
        TextStatusMessage(message, duration);
        if (!SfByte_80116B24 && sfObjectivePlayer->list->count > 0 &&
            sfObjectivePlayer->action->mode != 6) {
            LevelMissionCtrMsg(sfObjectiveReminder, strlen(sfObjectiveReminder) * 2 + 24);
            SaveCreateContinue();
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 274 of 278 */
/* iLevelAddingObjectiveMsgDelayed: retail 0x80017DD4, 68 bytes. SF2 disc 8.1 SYPHON.MAP name at 0x8002E870. */
void iLevelAddingObjectiveMsgDelayed(int32_t argument)
{
    extern int32_t gObjectiveAddedMsg;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint32_t TextStatusMessage(const char *message, int32_t duration);
#ifdef SF_HOST_TEST
    extern uint32_t SfLevelSetStringNoiseHost(uint16_t handle, uint8_t enabled);
#define SF_LEVEL_SET_STRING_NOISE SfLevelSetStringNoiseHost
#else
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);
#define SF_LEVEL_SET_STRING_NOISE TextStringMakeNoise
#endif
    uint16_t item = (uint16_t)TextStatusMessage((const char *)(uintptr_t)(uint32_t)gObjectiveAddedMsg, 0);
    (void)argument;
    if (item != 65535) {
        SF_LEVEL_SET_STRING_NOISE(item, 1);
    }
#undef SF_LEVEL_SET_STRING_NOISE
    gAddingObjectiveViaQuip = 0;
}


/* SF1 unit: game_shape_ports part 2 of 14 */
/* 0x80017E18: same instruction shape as Syphon Filter 2 (SCUS-94451) iLevelAddingObjectiveMsgDelayedByXA at 0x8002e628. Existing authored name. */
void SfLevelContactDelayedCallback(void)
{
    extern uint8_t gPlayerRadioFlag;
    extern void SysExeTickQueueTimer(SfAddress entry, uint32_t second, uint32_t third);
    extern void iLevelAddingObjectiveMsgDelayed(uint32_t value);
    if (gPlayerRadioFlag) {
        SysExeTickQueueTimer(
            (SfAddress)(uintptr_t)SfLevelContactDelayedCallback, 1, 0);
    } else {
        iLevelAddingObjectiveMsgDelayed(0);
    }
}


/* SF1 unit: main_a_retail part 35 of 278 */
/* LevelRemoveContactMeiXingMsgForRadio: retail 0x80017E60, 68 bytes; prototype 0x80017A68 (SIPHON.MAP). */
void LevelRemoveContactMeiXingMsgForRadio(void)
{
    extern uint8_t gAddingObjectiveViaQuip;
    extern void StringReplaceContactMeiXingMsg(int32_t message);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t argument);
    extern void SfLevelContactDelayedCallback(void);
    StringReplaceContactMeiXingMsg(0);
    if (gAddingObjectiveViaQuip) {
        gAddingObjectiveViaQuip = 0;
        SysExeTickQueueTimer((void *)(uintptr_t)SfLevelContactDelayedCallback, 40, 0);
    }
}


/* SF1 unit: main_a_retail part 263 of 278 */
/* LevelRemoveContactMeiXingMsgForAddingObjectiveMsg: retail 0x80017EA4, 52 bytes; prototype 0x80017AAC (SIPHON.MAP). */
void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    extern uint8_t gAddingObjectiveViaQuip;
    extern int32_t gObjectiveAddedMsg;
    extern void StringReplaceContactMeiXingMsg(int32_t message);
    if (gAddingObjectiveViaQuip) {
        int32_t message = gObjectiveAddedMsg;
        gAddingObjectiveViaQuip = 0;
        StringReplaceContactMeiXingMsg(message);
    }
}


/* SF1 unit: demo_map_matches part 97 of 270 */
/* 0x80017ED8: LevelObjectiveAdd (prototype and demo SIPHON.MAP name LevelObjectiveAdd; already bound under this name for its callers). Adds objective `objective` to the NPC objective state: when its bit is not yet set in words 6 and 7 it sets both and, at most once per gExeTick, plays the optional quip (clearing any pending Mei-Xing contact message first) or queues the delayed contact or objective message timer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void LevelObjectiveAdd(int32_t objective, int32_t quipFrom)
{
    extern uint32_t *SfNpcObjectiveState;
    extern uint32_t mLastTickAddedObjectives;
    extern uint32_t gExeTick;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint8_t gPlayerRadioFlag;
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(int32_t unused);
    extern uint16_t ObjectDoQuip(int32_t id);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern void SfLevelContactDelayedCallback(int32_t argument);
    extern void iLevelAddingObjectiveMsgDelayed(int32_t argument);
    uint32_t *state = SfNpcObjectiveState;
    uint32_t bit;
    uint16_t quip;

    if (state != 0) {
        bit = 1 << objective;
        if (!(state[6] & bit)) {
            state[6] |= bit;
            state[7] |= bit;
            if (mLastTickAddedObjectives != gExeTick) {
                if (gAddingObjectiveViaQuip)
                    LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(0);
                gAddingObjectiveViaQuip = 0;
                if ((int16_t)quipFrom != -1)
                    quip = ObjectDoQuip((int16_t)quipFrom);
                else
                    quip = 0xFFFF;
                if (quip != 0xFFFF) {
                    gAddingObjectiveViaQuip = 1;
                } else if (gPlayerRadioFlag) {
                    gAddingObjectiveViaQuip = 1;
                    SysExeTickQueueTimer(SfLevelContactDelayedCallback, 1, 0);
                } else {
                    SysExeTickQueueTimer(iLevelAddingObjectiveMsgDelayed, 1, 0);
                }
                mLastTickAddedObjectives = gExeTick;
            }
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 142 of 278 */
/* LevelSetLevelSpecificNpcID: retail 0x80017FE4, 12 bytes; prototype 0x80017BD4 (SIPHON.MAP). */
void LevelSetLevelSpecificNpcID(int16_t id)
{
    extern int16_t gLevelSpecificNpcID;
    gLevelSpecificNpcID = id;
}

/* LevelSetLevelSpecificNpcID2: retail 0x80017FF0, 12 bytes; prototype 0x80017BE0 (SIPHON.MAP). */
void LevelSetLevelSpecificNpcID2(int16_t id)
{
    extern int16_t gLevelSpecificNpcID2;
    gLevelSpecificNpcID2 = id;
}


/* SF1 unit: main_a_retail part 172 of 278 */
/* SfLevelGetLoadHeader: retail 0x80017FFC, 12 bytes; AUTHORED name (sits where prototype LevelGetMenuHogHeader 0x80017BEC sits, but the body differs). */
uint8_t *SfLevelGetLoadHeader(void)
{
    extern uint8_t *levelLoadHeader;
    return levelLoadHeader;
}


