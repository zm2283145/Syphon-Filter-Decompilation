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
    extern void sub_80014FF8(void);
    extern int32_t MovementAddGobj_(uint8_t *gobj) __asm__("MovementAddGobj");
    extern int32_t MovementRemoveGobj_(uint8_t *gobj) __asm__("MovementRemoveGobj");
    extern void SfOvlEntry_80149CF4(void);
    extern void MenuExecute(void);
    extern void sub_80082724(void);
    extern void CheckStreamRequests(uint8_t noStart);
    extern uint16_t TextReplaceString_(uint16_t id, char *text) __asm__("TextReplaceString");
    extern void TextRemoveString_(int32_t id) __asm__("TextRemoveString");
    extern int32_t TextRemoveWindowNow_(uint32_t index) __asm__("TextRemoveWindowNow");
    extern void InterfaceForceOff(void);
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t SysLoadData_(const char *name, void **buf, int32_t size) __asm__("SysLoadData");
    extern void TextUpdate(void);
    extern void TextSetStringIntensity_(uint16_t id, uint8_t r, uint8_t g, uint8_t b) __asm__("TextSetStringIntensity");
    extern void sub_80015DC8(void);
    extern uint8_t SfSysStateIsPlaying_80016160(void);
    extern void sub_800C973C(int32_t draw, uint32_t tick);
#define SF_ML_ABS(v) ({ int32_t v_ = (v); if (v_ < 0) { v_ = -v_; } v_; })
    /* FORCED: shaping_local - halted holds the constant 2 shared by the halt and loop state tests only so the prologue loads it into $s2 before the overlay base, as retail does. Natural attempts: literal 2 / a #define (349/354, only the prologue order of li 2 vs the overlay base differs), the overlay base assigned after the first loop (310/354), at the top of the outer loop or after the flag clears (349/354). Best natural 349/354. */
    int32_t halted = 2;
    uint8_t *demo = SfOverlayLoadBase;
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
                sub_80014FF8();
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
                    sub_80082724();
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

                        SfWord_801169C4 = demo + 0x8000;
                        sprintf(name, "\\COMMON\\%s.DEM;1", gLevelNames[gSysInfo]);
                        SysLoadData_(name, (void **)&SfWord_801169C4, 4096);
                    }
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
                sub_80015DC8();
                break;
            }
            y = SfScreenOffset.y;
            x = SfScreenOffset.x;
            if (SF_ML_ABS((int16_t)SfScreenOffset.x) > 16 || SF_ML_ABS((int16_t)y) > 16) {
                x = y = 0;
                SfScreenOffset.y = 0;
                SfScreenOffset.x = 0;
            }
            EGSDeviceGraphicsGetResolution(&w, &h);
            SfMultiOrigin_.x = x + ((int16_t)w >> 1);
            SfMultiOrigin_.y = y + ((int16_t)h >> 1);
            if (SfWord_80115C6C == SfSysState_) {
                paused = SfSysStateIsPlaying_80016160();
                sub_800C973C(paused == 0, paused ? 0x7FFFFFFF : gExeTick);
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
        } while (SfSysState_ != halted);
    }
#undef SF_ML_ABS
}
#endif
