/* SF1 unit: main_a_retail part 136 of 278 */
#ifdef SF_PS1_MATCHING
/* PS1-only: a host definition of main would clash with the host test executables. gcc inserts the __main call itself. */
/* main: retail 0x8001457C, 56 bytes; prototype 0x80014408 (SIPHON.MAP). */
int main(void)
{
    extern int32_t ResetCallback(void);
    extern void MainLoop(void);
    ResetCallback();
#if SF_PAL_VIDEO
    EGSDeviceSetVideoType(1);
#else
    EGSDeviceSetVideoType(0);
#endif
    MainLoop();
    return 0;
}
#endif


/* SF1 unit: claude_main_r9_forced part 1 of 3 */
/* Claude match-main round 9 (2026-12-13): FORCED MAIN routines reconstructed from US retail SCUS_942.40. Each body
   carries a FORCED: comment naming its steering construct and its row a "forced_match" list. Kept apart from the
   clean units. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif
/* 0x800145B4: MainLoop (prototype SIPHON.MAP name, main.c; the existing external binding MainLoop becomes this definition; inventory entry sub_800145B4). The frame loop: clears the tick and two retail-only flags, then forever runs the halted-state handling (halt state 2 resets the state depth, otherwise pops; halt state 5 pushes state 4, else SysInit) and the per-frame dispatch on the system state (movie stop or message, SysExecute plus the player re-add, the TITLE and MENU overlay entries with the stream synchronisation, the loading-string pause screen with the demo load from \COMMON\<level>.DEM, and the stall state), clamps the screen shake offset to 16, recentres the display origin from the graphics resolution, then sorts the display (or switches state and clears the player face list). The jump table and the demo path format string are its .rodata (0x80010000, 64 bytes). The overlay base is a function-scope pointer (otherwise the compiler folds the base plus 0x8000 into one address). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void MainLoop(void)
{
    typedef struct SfMlPad { uint8_t status; uint8_t pad01[3]; uint8_t buttons[4]; } SfMlPad;
    typedef struct SfMlAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0b[29]; void *faceList; } SfMlAnim;
    typedef struct SfMlGobj { uint8_t pad00[8]; SfMlAnim *anim; } SfMlGobj;
    typedef struct SfMlXY { int16_t x, y; } SfMlXY;
    extern uint32_t gSystemTick;
    extern int32_t SfWord_80116B8C;
    extern uint8_t SfByte_80116AF0;
    extern int32_t SfSysState_ __asm__("sf_stream_system_state");
    extern uint8_t gSysHaltState;
    extern int32_t mSystemStateDepth;
    extern uint8_t gMovieOpenFlag;
    extern int32_t SfWord_801163B4;
    extern uint16_t gLoadingString;
    extern uint8_t gSpareTextWindow;
    extern uint8_t *SfWord_801169C4;
    extern char SfData_80115C68[];
    extern int32_t SfWord_80115C6C;
    extern uint8_t SfOverlayLoadBase[];
    extern char *gLevelNames[];
    extern int16_t gSysInfo;
    extern uint16_t SfStreamFlags;
    extern SfMlXY SfMultiOrigin_ __asm__("sf_multi_origin");
    extern uint32_t gExeTick;
    extern void SysStatePop(void);
    extern void SysStatePush(int32_t state);
    extern void SysInit(uint8_t mode);
    extern void EGSDeviceControllerPoll(void);
    extern void SysStopMovie(void);
    extern void SysExecute(void);
    extern int32_t MovementAddGobj_(uint8_t *gobj) __asm__("MovementAddGobj");
    extern int32_t MovementRemoveGobj_(uint8_t *gobj) __asm__("MovementRemoveGobj");
    extern void SfOvlEntry_80149CF4(void);
    extern void MenuExecute(void);
    extern void StreamSynchronous(void);
    extern void CheckStreamRequests(uint8_t noStart);
    extern uint16_t TextReplaceString_(uint16_t id, char *text) __asm__("TextReplaceString");
    extern void TextRemoveString_(int32_t id) __asm__("TextRemoveString");
    extern int32_t TextRemoveWindowNow_(uint32_t index) __asm__("TextRemoveWindowNow");
    extern void InterfaceForceOff(void);
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t SysLoadData_(const char *name, void **buf, int32_t size) __asm__("SysLoadData");
    extern void TextUpdate(void);
    extern void TextSetStringIntensity_(uint16_t id, uint8_t r, uint8_t g, uint8_t b) __asm__("TextSetStringIntensity");
    extern void SysMovieTransitionTick(void);
    extern uint8_t SfSysStateIsPlaying_80016160(void);
    extern void EGSDisplaySort(int32_t draw, uint32_t tick);
#define SF_ML_ABS(v) ({ int32_t v_ = (v); if (v_ < 0) { v_ = -v_; } v_; })
    /* FORCED: shaping_local - halted holds the constant 2 shared by the halt and loop state tests only so the prologue loads it into $s2 before the overlay base, as retail does. Natural attempts: literal 2 / a #define (349/354, only the prologue order of li 2 vs the overlay base differs), the overlay base assigned after the first loop (310/354), at the top of the outer loop or after the flag clears (349/354). Best natural 349/354. */
    int32_t halted = 2;
#if !defined(SF_VERSION_NTSC_J) && !defined(SF_VERSION_PAL_I) && !defined(SF_VERSION_PAL_E) && !defined(SF_VERSION_PAL_S)
    uint8_t *demo = SfOverlayLoadBase;
#endif
#if SF_PAL_VIDEO
    extern int32_t SfPalFrameSync;
#endif
#if defined(SF_VERSION_NTSC_J)
    /* Minimum access view of the text camera; only the view's y and height are written here. */
    typedef struct SfMlTextView { int16_t x, y, w, h; } SfMlTextView;
    typedef struct SfMlTextCamera { uint8_t pad00[12]; SfMlTextView *view; } SfMlTextCamera;
    extern SfMlTextCamera *gTextCamera;
#endif
    SfMlPad *pad;
    uint32_t blink;
    uint8_t paused;
    int32_t state;
    uint16_t x;
    uint16_t y;
    uint16_t w;
    uint16_t h;

    gSystemTick = 0;
    SfWord_80116B8C = 0;
    SfByte_80116AF0 = 0;
    for (;;) {
        do {
            if (SfSysState_ == halted) {
                if (gSysHaltState == halted) {
                    mSystemStateDepth = 1;
                    gSysHaltState = 4;
                } else {
                    SysStatePop();
                }
            }
            if (gSysHaltState == 5) {
                SysStatePush(4);
            } else {
                SysInit(gSysHaltState);
            }
        } while (SfSysState_ == halted);
        do {
            gSystemTick++;
            EGSDeviceControllerPoll();
            switch (SfSysState_) {
            case 3:
                if (!gMovieOpenFlag) {
                    SysStopMovie();
                } else {
                    SysPostMessage(4, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
                }
                break;
            case 0:
            case 5:
                SysExecute();
                SfWord_801163B4++;
                MovementAddGobj_(gObjPlayer);
                break;
            case 4:
                SfOvlEntry_80149CF4();
                break;
            case 7:
                MenuExecute();
                state = SfSysState_;
                if (state != 7) {
                    SfSysState_ = 0;
                    StreamSynchronous();
                    SfSysState_ = state;
                } else {
                    CheckStreamRequests(0);
                }
                break;
            case 8:
                EGSDeviceControllerRead(&pad, 0);
                if ((pad->status != 0xFF && SF_BIT_ARRAY_TEST(pad->buttons, 6)) || SfByte_80116AF0) {
                    TextRemoveString_(TextReplaceString_(gLoadingString, SfData_80115C68));
                    TextRemoveWindowNow_(gSpareTextWindow);
                    InterfaceForceOff();
                    gLoadingString = 0xFFFF;
                    gSpareTextWindow = 0xFF;
                    EGSDisplayMalloc(EGSMemAvail());
                    SfWord_801169C4 = 0;
                    if (SfByte_80116AF0) {
                        char name[32];

#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_S)
                        SfWord_801169C4 = SfOverlayLoadBase + 0x8000;
#else
                        SfWord_801169C4 = demo + 0x8000;
#endif
                        sprintf(name, "\\COMMON\\%s.DEM;1", gLevelNames[gSysInfo]);
                        SysLoadData_(name, (void **)&SfWord_801169C4, 4096);
                    }
#if defined(SF_VERSION_NTSC_J)
                    /* Japan restores the text camera's full-height view first. */
                    gTextCamera->view->y = 0;
                    gTextCamera->view->h = 240;
#endif
                    SysStatePop();
                    goto blink;
                }
                TextUpdate();
            blink:
                if (!(gSystemTick & 0xF) && gLoadingString != 0xFFFF) {
                    blink = (gSystemTick & 0x10) >> 4;
                    TextSetStringIntensity_(gLoadingString, blink * 200, blink * 200, blink * 255);
                }
                break;
            case 9:
                MovementRemoveGobj_(gObjPlayer);
                SfStreamFlags &= ~1;
                CheckStreamRequests(0);
                SysMovieTransitionTick();
                break;
            }
            y = SfScreenOffset.y;
            x = SfScreenOffset.x;
            if (SF_ML_ABS((int16_t)SfScreenOffset.x) > 16 || SF_ML_ABS((int16_t)y) > 16) {
                x = y = 0;
                SfScreenOffset.y = 0;
                SfScreenOffset.x = 0;
#if defined(SF_VERSION_PAL_E)
                EGSDebugAssert(1, 0, "s/main.c", 419);
#elif defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
                EGSDebugAssert(1, 0, "s/main.c", 424);
#endif
            }
            EGSDeviceGraphicsGetResolution(&w, &h);
            SfMultiOrigin_.x = x + ((int16_t)w >> 1);
            SfMultiOrigin_.y = y + ((int16_t)h >> 1);
            if (SfWord_80115C6C == SfSysState_) {
                paused = SfSysStateIsPlaying_80016160();
                EGSDisplaySort(paused == 0, paused ? 0x7FFFFFFF : gExeTick);
            } else {
                EGSDisplayNoSort();
                if (SfSysState_ != 6) {
                    SfWord_80115C6C = SfSysState_;
                } else {
                    SysStatePop();
                }
                if (gObjPlayer != 0 && ((SfMlGobj *)gObjPlayer)->anim != 0) {
                    ((SfMlGobj *)gObjPlayer)->anim->faceList = 0;
                    ((SfMlGobj *)gObjPlayer)->anim->flags &= ~2;
                }
            }
#if SF_PAL_VIDEO
            SfPalFrameSync = VSync(1);
#endif
        } while (SfSysState_ != halted);
    }
#undef SF_ML_ABS
}
#endif


/* SF1 unit: demo_map_matches part 193 of 270 */
/* 0x80014B3C: iSysDisplayWindows (demo SIPHON.MAP name at the aligned position before iSysCloseWindows; not in the prototype MAP). Retail demo-mode overlay text: while the demo flag (0x80116AF0) is set, re-creates the DEMO string every 64 ticks with a random colour and toggles its blink state, deleting it again on the alternate phase; once the flag clears, removes any remaining string and resets the window. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void iSysDisplayWindows(void)
{
    extern uint8_t SfDemoWindowId;
    extern uint16_t sfDemoTextId __asm__("SfHalf_80116628");
    extern uint8_t sfDemoBlink __asm__("SfByte_8011662C");
    extern uint8_t sfDemoShow __asm__("SfByte_80116AF0");
    extern uint32_t sfDemoTick __asm__("gSystemTick");
    extern char sfDemoBlank[] __asm__("SfData_80115C70");
    extern char sfDemoText[] __asm__("SfData_80115C8C");
    extern uint8_t sfDemoSprites[] __asm__("SfData_80118250");
    extern void TextSpriteInitialize(uint8_t *sprites, int32_t count);
    extern int32_t TextAddString(uint8_t window, char *text, int32_t slot, uint8_t *sprites);
    extern int32_t rand(void);

    if (sfDemoShow != 0) {
        char *text = sfDemoText;

        if (SfDemoWindowId == 255) {
            SfDemoWindowId = TextAddWindow(-20, -90, 50, 45);
            TextSpriteInitialize(sfDemoSprites, 5);
            sfDemoTextId = TextAddString(SfDemoWindowId, text, -1, sfDemoSprites);
            TextSetStringIntensity(sfDemoTextId, 255, 96, 160);
        } else {
            int32_t r;
            int32_t g;
            int32_t b;
            if (sfDemoTick & 7) {
                return;
            }
            if (sfDemoBlink != 0) {
                sfDemoBlink = 0;
                sfDemoTextId = TextReplaceString(sfDemoTextId, sfDemoBlank);
                return;
            }
            sfDemoTextId = TextReplaceString(sfDemoTextId, text);
            r = rand() % 255 & 0xFF;
            g = rand() % 255 & 0xFF;
            b = rand() % 255 & 0xFF;
            TextSetStringIntensity(sfDemoTextId, r, g, b);
        }
        sfDemoBlink = 1;
    }
}
#endif


/* SF1 unit: main_a_retail part 272 of 278 */
/* iSysCloseWindows: retail 0x80014CF0, 52 bytes. SF2 disc 8.1 SYPHON.MAP name at 0x8002A564. */
void iSysCloseWindows(void)
{
    extern uint8_t SfDemoWindowId;
    if (SfDemoWindowId != 255) {
        TextRemoveWindow(SfDemoWindowId);
        SfDemoWindowId = 255;
    }
}


/* SF1 unit: claude_main_r1 part 6 of 29 */
/* 0x80014D24: SysChangeLevel (retail inventory name). Sets the level number (gSysInfo[0]), forcing 0 when it is 21 or more, after clearing byte 0x801163B1 and calling SysHalt(4). Reconstructed from the US retail executable. */
void SysChangeLevel(uint32_t level)
{
    extern uint16_t gSysInfo[];
    extern uint8_t SfByte_801163B1;
    extern void SysHalt(int32_t code);

    if (level >= 21) {
        level = 0;
    }
    SfByte_801163B1 = 0;
    SysHalt(4);
    gSysInfo[0] = level;
}


/* SF1 unit: counterpart_matches part 59 of 128 */
/* 0x80014D6C: SysInit (prototype and demo MAP name). System start-up for
 * a mode: resets the tick, memory and debug state, quiets flagged object
 * timers on mode 3, brings up the devices and MOVIE.OVL on mode 1 or
 * reinitializes the display otherwise, loads INIT.OVL, runs the subsystem
 * initializers and clears the 100-entry system message queue. Retail hands
 * the mode to an INIT.OVL entry point where the prototype posted a
 * message. Reconstructed from US retail with MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) as orientation;
 * the overlay names are compiler-generated .rodata strings. */
void SysInit(uint8_t mode)
{
    typedef struct SfSysInitEntry { int16_t type; uint8_t pad_02[26]; } SfSysInitEntry;
    typedef struct SfSysInitQueue { int32_t count; SfSysInitEntry entries[100]; } SfSysInitQueue;
    typedef struct SfSysInitTimer { uint8_t pad_00[16]; int32_t active; } SfSysInitTimer;
    typedef struct SfSysInitAnim { uint8_t pad_00[32]; SfSysInitTimer *timer; uint8_t pad_24[4]; uint32_t flags; } SfSysInitAnim;
    typedef struct SfSysInitModel { uint8_t pad_00[16]; SfSysInitAnim *anim; } SfSysInitModel;
    typedef struct SfSysInitRuntime { uint8_t pad_00[8]; SfSysInitModel *model; } SfSysInitRuntime;
    typedef struct SfSysInitObject { uint8_t pad_00[52]; SfSysInitRuntime *runtime; uint8_t pad_38[20]; } SfSysInitObject;
#ifdef SF_PS1_MATCHING
    extern uint32_t gSystemTick;
    extern SfSysInitQueue SfSysMessageQueue;
#define SF_SYSI_TICK gSystemTick
#define SF_SYSI_QUEUE SfSysMessageQueue
#define SF_SYSI_OBJECTS ((SfSysInitObject *)gameObjectsInfo)
#else
    extern uint32_t gSystemTick[];
    extern uint8_t SfSysMessageQueue[];
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
#define SF_SYSI_TICK gSystemTick[0]
#define SF_SYSI_QUEUE (*(SfSysInitQueue *)(void *)SfSysMessageQueue)
#define SF_SYSI_OBJECTS ((SfSysInitObject *)(void *)gameObjectsInfo)
#endif
    extern int32_t mSystemStateDepth;
    extern uint8_t sf_upstream_heap_boundary[];
    extern uint8_t gLevelReady;
    extern uint8_t SfDemoWindowId;
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    extern int32_t EGSDisplayInit(void);
    extern void EGSDisplayReinitCameras(void);
    extern void PauseTerrainStream(void);
    extern void BreakDraw(void);
    extern int32_t SysLoadOverlay(const char *name, void *base, uint8_t flags);
    extern void SYSCasInit(void);
    extern void SYSCameraInit(void);
    extern void SYSMovementInit(void);
    extern void SYSGameInit(void);
    extern void ShadowInit(void);
    extern void GameSysTableHook(void);
    extern void SfInitOvl_8014D7AC(uint8_t mode);
    extern void TerrainUpdateActivation(uint8_t on);
    extern void SysStatePush(int32_t state);
    int32_t i;
    int32_t offset;

    SF_SYSI_TICK = 0;
    EGSDebugInit(0);
    EGSMemInit(0x801FF000);
    EGSDebugInit(0);
    if (mode == 3) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            SfSysInitRuntime *rt = SF_SYSI_OBJECTS[i].runtime;
            SfSysInitAnim *anim = 0;

            if (rt != 0) {
                if (rt->model != 0) {
                    anim = rt->model->anim;
                }
                if (anim != 0 && (anim->flags & 0x400000)) {
                    anim->timer->active = 0;
                }
            }
        }
    }
    if (mode == 1) {
        EGSDeviceGraphicsInit(384, SF_VIEW_HEIGHT, 0);
        EGSDeviceCounterInitSystemClock();
        EGSDeviceCdInit();
        SysLoadTextureCacheOverlay("MOVIE.OVL", 0);
        EGSDeviceControllerInit();
        EGSDisplayInit();
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        /* PAL and Japan also initialise the sound library here. */
        {
            extern void SsInit(void);
            SsInit();
        }
#endif
        if (mSystemStateDepth != mode) {
            mSystemStateDepth = mode;
        }
    } else {
        EGSDisplayInit();
        EGSDisplayReinitCameras();
        EGSDeviceRender();
        EGSDeviceRender();
        PauseTerrainStream();
        UnpauseTerrainStream();
        BreakDraw();
    }
    SysLoadOverlay("INIT.OVL", sf_upstream_heap_boundary, 0);
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    ShadowInit();
    for (offset = 99 * 28; offset >= 0; offset -= 28) {
        *(int16_t *)((uint8_t *)SF_SYSI_QUEUE.entries + offset) = 0;
    }
    SF_SYSI_QUEUE.count = 0;
    GameSysTableHook();
    gLevelReady = 0;
    SfInitOvl_8014D7AC(mode);
    if (mode != 1) {
        TerrainUpdateActivation(1);
    } else {
        SysStatePush(4);
    }
    SfDemoWindowId = 255;
#undef SF_SYSI_TICK
#undef SF_SYSI_QUEUE
#undef SF_SYSI_OBJECTS
}


/* SF1 unit: main_a_retail part 63 of 278 */
/* CopyMsgToSysQueue: retail 0x80014F9C, 92 bytes; prototype 0x80014B48 (SIPHON.MAP). */
void CopyMsgToSysQueue(void * message)
{
    typedef struct Queue { int32_t count; uint8_t messages[32][28]; } Queue;
    extern Queue SfSysMessageQueue;
    extern void EGSMiscMemcpy(void *destination, void *source, int32_t words);
    EGSMiscMemcpy(SfSysMessageQueue.messages[SfSysMessageQueue.count], message, 7);
    SfSysMessageQueue.count++;
}


/* SF1 unit: claude_main_r9 part 2 of 2 */
/* 0x80014FF8: SysExecute (counterpart of the prototype SIPHON.MAP SysExecute, system.c; the existing external binding SysExecute used by MainLoop becomes this definition; inventory name kept). One game frame: bumps gExeTick, prepares the face lists, runs the camera lead/watch update, the level message 4 post and the move requests on the scratchpad stack, clears the move requests, reverts the face lists and runs CAS; in system states 0 and 5 it also restores the text buffer for 60 frames after the player animation is re-added to the camera (retail-only, unless sniper mode), drains the message queue (global, level and per-object dispatch) and shows the debug windows (iSysDisplayWindows, split out of the prototype body); then the before-display updates, the shadow pass and the camera before-display update on the scratchpad stack. ORIGINAL INLINE ASM: the scratchpad stack switches are SF_SPAD_STACK_ENTER/SF_SPAD_STACK_LEAVE (include/sf/psx_inline.h; C cannot move $sp), the last restore SF_SPAD_STACK_LEAVE_WAIT because the epilogue reads $sp next; every call between them is ordinary C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void SysExecute(void)
{
    typedef struct SfSeMsg { uint16_t id; uint8_t pad02[6]; int32_t to; uint8_t pad0c[16]; } SfSeMsg;
    typedef struct SfSeQueue { int32_t count; SfSeMsg msgs[100]; } SfSeQueue;
    typedef void (*SfSeHandler)(SfSeMsg *msg);
    typedef struct SfSeGlobal { SfSeHandler handle; uint8_t pad04[8]; } SfSeGlobal;
    typedef struct SfSeLevel { uint8_t pad00[4]; SfSeHandler handle; uint8_t pad08[4]; } SfSeLevel;
    typedef struct SfSeInfo { int32_t modelIndex; uint8_t pad04[72]; } SfSeInfo;
    typedef struct SfSeModel { int16_t type; uint8_t pad02[18]; } SfSeModel;
    typedef struct SfSeAnim { int32_t camera; } SfSeAnim;
    typedef struct SfSeGobj { uint8_t pad00[8]; SfSeAnim *anim; } SfSeGobj;
    typedef struct SfSeStr7 { char s[7]; } SfSeStr7;
    extern uint32_t gExeTick_ __asm__("gExeTick");
    extern int32_t SfSysState_ __asm__("sf_stream_system_state");
    extern int32_t D_80115C94;
    extern SfSeStr7 D_80115C98_ __asm__("D_80115C98");
    extern SfSeStr7 D_8010D024_ __asm__("D_8010D024");
    extern int32_t gSniperMode_ __asm__("gSniperMode");
    extern uint8_t gCameraArray_[] __asm__("gCameraArray");
    extern SfSeQueue SfSysMessageQueue_ __asm__("SfSysMessageQueue");
    extern SfSeQueue SfSysMessageQueueNext_ __asm__("SfSysMessageQueueNext");
    extern SfSeHandler gDispatchFunctions_[] __asm__("gDispatchFunctions");
    extern SfSeGlobal SfSysGlobalMessageHandlers_[] __asm__("SfSysGlobalMessageHandlers");
    extern SfSeLevel *SfSysLevelMessageTable_ __asm__("SfSysLevelMessageTable");
    extern SfSeInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfSeModel *gameObjectsModelInfo_ __asm__("gameObjectsModelInfo");
    extern void FriendlyPrepare_(int32_t flag) __asm__("FriendlyPreparePlayerAndCameraFaceListsBeforeUse");
    extern void GameCameraUpdateLeadAndWatchOffsets_(void) __asm__("GameCameraUpdateLeadAndWatchOffsets");
    extern void CameraUpdateBeforeDisplay_(void) __asm__("CameraUpdateBeforeDisplay");
    extern void sub_80015364(int32_t id, int32_t priority, int32_t from, int32_t to, int32_t d0, int32_t d1, int32_t d2, int32_t d3);
    extern void MovementUpdateAfterDisplay_(void) __asm__("MovementUpdateAfterDisplay");
    extern void GameSysProcessMoveRequests_(void) __asm__("GameSysProcessMoveRequests");
    extern void GameSysClearMoveRequests_(void) __asm__("GameSysClearMoveRequests");
    extern void FriendlyRevert_(void) __asm__("FriendlyRevertPlayerAndCameraFaceListsAfterUse");
    extern void CASProcess_(void) __asm__("CASProcess");
    extern void EGSDisplayAddAnim_(void *camera, SfSeAnim *anim) __asm__("EGSDisplayAddAnim");
    extern void SysExeTickUpdateTimers(void);
    extern void SysCopyMessageQueue(SfSeQueue *from, SfSeQueue *to);
    extern void iSysDisplayWindows_(void) __asm__("iSysDisplayWindows");
    extern void MovementUpdateBeforeDisplay_(void) __asm__("MovementUpdateBeforeDisplay");
    extern void ShadowProcess_(void) __asm__("ShadowProcess");
    extern void CameraSaveAndScaleDisplays(void);
    SfSeAnim *anim;
    SfSeMsg *msg;
    SfSeHandler fn;
    SfSeHandler *dispatch;
    SfSeHandler *table;
    SfSeQueue *queue;
    int32_t i;
    int32_t n;
    int32_t to;

    gExeTick_++;
    FriendlyPrepare_(1);
    SF_SPAD_STACK_ENTER();
    GameCameraUpdateLeadAndWatchOffsets_();
    SF_SPAD_STACK_LEAVE();
    CameraUpdateBeforeDisplay_();
    SF_SPAD_STACK_ENTER();
    sub_80015364(4, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    SF_SPAD_STACK_LEAVE();
    MovementUpdateAfterDisplay_();
    SF_SPAD_STACK_ENTER();
    GameSysProcessMoveRequests_();
    SF_SPAD_STACK_LEAVE();
    GameSysClearMoveRequests_();
    FriendlyRevert_();
    CASProcess_();
    if (SfSysState_ == 0 || SfSysState_ == 5) {
        if (D_80115C94 != 0) {
            if (D_80115C94++ > 60) {
                D_80115C94 = 0;
            } else {
                D_8010D024_ = D_80115C98_;
            }
        }
        anim = ((SfSeGobj *)gObjPlayer)->anim;
        if (anim != 0 && anim->camera == 0 && !gSniperMode_) {
            EGSDisplayAddAnim_(gCameraArray_, anim);
            D_80115C94 = 1;
        }
        SysExeTickUpdateTimers();
        queue = &SfSysMessageQueueNext_;
        SysCopyMessageQueue(&SfSysMessageQueue_, queue);
        n = queue->count;
        for (i = 0; i < n; i++) {
            table = gDispatchFunctions_;
            msg = &SfSysMessageQueueNext_.msgs[i];
            queue = &SfSysMessageQueueNext_;
            to = msg->to;
            if (queue->count == 0) {
                break;
            }
            if (to == 0xFFFF) {
                SfSysGlobalMessageHandlers_[msg->id].handle(msg);
            } else if (to == 0xFFFD || to == 0xFFFE) {
                SfSysLevelMessageTable_[msg->id].handle(msg);
            } else {
                if (to != 666) {
                    dispatch = &table[gameObjectsModelInfo_[gameObjectsInfo_[to].modelIndex].type];
                } else {
                    dispatch = &table[666];
                }
                fn = *dispatch;
                if (fn != 0) {
                    fn(msg);
                }
            }
        }
        iSysDisplayWindows_();
    }
    MovementUpdateBeforeDisplay_();
    SF_SPAD_STACK_ENTER();
    ShadowProcess_();
    SF_SPAD_STACK_LEAVE();
    SF_SPAD_STACK_ENTER();
    CameraSaveAndScaleDisplays();
    SF_SPAD_STACK_LEAVE_WAIT();
}
#endif

