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

/* 0x800C84F4: sub_800C84F4 (counterpart of the prototype SIPHON.MAP iEGSDisplaySort, egsdisp.c; inventory name kept). Sorts one camera: clears the sort counters, sets gPacketAreaEnd from the draw buffer packet area, skips the sprite and polygon lists before the second display frame or for camera 0 while the stream flag is set (retail), sorts the sprites (fast sprites for camera 1, otherwise a texture-page packet plus GsSortSprite), runs the point-source setup, HMD, EMD and Gs sorters (the Gs sorter on the scratchpad stack), sorts the line list, then copies the polygon packets into the packet area with the malformed-primitive check, clamping the OT depth and adding a texture-page packet for semi-transparent primitives (retail: whenever the primitive is flagged 0x02000000 in its code word). No video-mode border box in this revision. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t sub_800C84F4(void *cameraArg, uint8_t sortHMDs)
{
    typedef struct SfDsNode { void *data; uint8_t pad04[4]; struct SfDsNode *next; } SfDsNode;
    typedef struct SfDsCamera {
        uint8_t pad00[6];
        uint16_t flags;
        uint8_t pad08;
        uint8_t index;
        uint8_t otShift;
        uint8_t pad0b[129];
        SfDsNode *anims;
        SfDsNode *sprites;
        SfDsNode *glines;
        SfDsNode *polys;
        void *refAnim;
        uint16_t polysSorted;
        uint16_t unkA2;
    } SfDsCamera;
    typedef struct SfDsSprite { uint8_t pad00[12]; uint16_t tpage; uint8_t pad0e[22]; uint32_t pri; } SfDsSprite;
    typedef struct SfDsPrim { uint8_t pad00[4]; uint32_t tag; uint32_t len; uint32_t code; uint32_t data[8]; } SfDsPrim;
    typedef struct SfDsOt { uint32_t length; uint32_t *org; uint8_t pad08[12]; } SfDsOt;
    typedef struct SfDsStr8 { char s[8]; } SfDsStr8;
    extern int16_t gCurrentDrawBuffer;
    extern int16_t gSortBuffer;
    extern int32_t gSubsectorsSorted;
    extern int32_t gSubsectorPolysSorted;
    extern uint8_t *gOutPacket_[] __asm__("gOutPacket");
    extern int32_t gPacketAreaSize_ __asm__("gPacketAreaSize");
    extern uint8_t *gPacketAreaEnd_ __asm__("gPacketAreaEnd");
    extern int32_t gPacketAreaFull_ __asm__("gPacketAreaFull");
    extern int32_t SfWord_80116448;
    extern uint16_t SfStreamFlags_ __asm__("SfStreamFlags");
    extern uint8_t *GsOUT_PACKET_P_ __asm__("GsOUT_PACKET_P");
    extern SfDsOt gOtbl_[] __asm__("gOtbl");
    extern SfDsStr8 D_801164E4_ __asm__("D_801164E4");
    extern SfDsStr8 gErrorString_ __asm__("gErrorString");
    extern void GsSortFastSprite_(SfDsSprite *sp, SfDsOt *ot, uint16_t pri) __asm__("GsSortFastSprite");
    extern void GsSortSprite_(SfDsSprite *sp, SfDsOt *ot, uint16_t pri) __asm__("GsSortSprite");
    extern void GsSortGLine_(void *line, SfDsOt *ot, uint16_t pri) __asm__("GsSortGLine");
    extern void a_prim_(uint32_t *ot, void *prim) __asm__("a_prim");
    extern void InitPointSources_(void *anim) __asm__("InitPointSources");
    extern void FinalizePointSources_(void) __asm__("FinalizePointSources");
    extern void sub_800D0058(SfDsCamera *camera, SfDsNode *anims, int32_t buffer);
    extern void sub_800D3100(SfDsCamera *camera, SfDsNode *anims, int32_t buffer);
    extern void sub_800CDE88(SfDsCamera *camera, SfDsNode *anims, uint16_t buffer);
    extern void EGSMiscMemcpy_(void *dst, void *src, int32_t words) __asm__("EGSMiscMemcpy");
    extern uint16_t GetTPage_(int32_t tp, int32_t abr, int32_t x, int32_t y) __asm__("GetTPage");
    extern void SetDrawTPage_(void *p, int32_t dfe, int32_t dtd, int32_t tpage) __asm__("SetDrawTPage");
#define camera ((SfDsCamera *)cameraArg)
    uint8_t *end;
    SfDsNode *sprites = camera->sprites;
    SfDsNode *polys = camera->polys;
    SfDsNode *glines = camera->glines;
    SfDsNode *anims;
    uint8_t skip = 0;
    uint32_t maxDepth = 1 << camera->otShift;
    uint8_t *pkt;
    uint8_t *spkt;
    SfDsSprite *sp;
    SfDsPrim *prim;
    int32_t len;
    int32_t code;
    int32_t words;
    int32_t abr;
    uint32_t tag;
    uint16_t tpage;

    gSubsectorsSorted = 0;
    gSubsectorPolysSorted = 0;
    camera->polysSorted = 0;
    camera->unkA2 = 0;
    gPacketAreaEnd_ = gOutPacket_[gCurrentDrawBuffer] + gPacketAreaSize_;
    end = gPacketAreaEnd_;
    anims = camera->anims;
    if (SfWord_80116448 < 2 || (camera->index == 0 && (SfStreamFlags_ & 1))) {
        skip = 1;
    }
    for (; sprites != 0 && !skip; sprites = sprites->next) {
        spkt = GsOUT_PACKET_P_;
        sp = sprites->data;
        if (end < spkt + 0x40) {
            gPacketAreaFull_ = 1;
            break;
        }
        if (sp->pri >= maxDepth) {
            sp->pri = maxDepth - 1;
        }
        if (sp->tpage < 0x20) {
            if (camera->index == 1) {
                GsSortFastSprite_(sp, &gOtbl_[gSortBuffer], sp->pri);
            } else {
                spkt[3] = 1;
                ((uint32_t *)spkt)[1] = 0xE1000200;
                a_prim_(gOtbl_[gSortBuffer].org + sp->pri, spkt);
                GsOUT_PACKET_P_ = spkt + 8;
                GsSortSprite_(sp, &gOtbl_[gSortBuffer], sp->pri);
            }
        }
    }
    if (!(camera->flags & 2) && anims != 0) {
        if (camera->index == 0) {
            InitPointSources_(camera->refAnim);
        }
        if (sortHMDs) {
            sub_800D0058(camera, anims, gSortBuffer);
        }
        if (camera->index == 0) {
            FinalizePointSources_();
        }
        sub_800D3100(camera, anims, gSortBuffer);
        /* FORCED: scratch_call_asm - the scratchpad call to sub_800CDE88 (SortGs counterpart) is one asm statement: stack switch, the three argument moves, the jal and the restore, with the caller-saved registers clobbered (retail keeps the buffer argument in a saved register across the switch and leaves the jal delay slot empty). Natural attempts with SF_SPAD_STACK_ENTER/LEAVE around a plain C call: direct gSortBuffer argument 29/362, a local copy of gSortBuffer 29/362, LEAVE_WAIT 30/362 (earlier body forms 27/362): the call outside the asm frees a saved register, so the function keeps maxDepth in a register and the frame shrinks by 8. Best natural 30/362. */
        __asm__(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tjal sub_800CDE88\n\tlui $29, 0x1f80\n\tlw $29, 0($29)"
                         : : "r"(camera), "r"(anims), "r"((uint16_t)gSortBuffer)
                         : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory");
    }
    camera->polysSorted += gSubsectorPolysSorted;
    for (; glines != 0; glines = glines->next) {
        void *line = glines->data;

        if (end < GsOUT_PACKET_P_ + 0x20) {
            gPacketAreaFull_ = 1;
            break;
        }
        GsSortGLine_(line, &gOtbl_[gSortBuffer], 1);
    }
    pkt = GsOUT_PACKET_P_;
    while (polys != 0 && !skip) {
        prim = polys->data;
        len = ((uint8_t *)&prim->len)[3];
        tag = prim->code;
        words = len + 1;
        code = ((int32_t)tag >> 24) & 0xFD;
        if (end < pkt + 0x28) {
            gPacketAreaFull_ = 1;
            break;
        }
        if ((len == 2 && code != 0x68) || (len == 3 && code != 0x40) || (len == 6 && code != 0x30)
            || (len == 4 && code != 0x20 && code != 0x50) || code == 0 || len <= 0 || (code & 0x80)) {
            gErrorString_ = D_801164E4_;
            polys = polys->next;
            continue;
        }
        EGSMiscMemcpy_(pkt, &prim->len, words);
        if (prim->tag >= maxDepth) {
            prim->tag = maxDepth - 1;
        }
        a_prim_(gOtbl_[gSortBuffer].org + prim->tag, pkt);
        pkt += words * 4;
        if ((tag & 0x6000000) == 0x2000000) {
            if ((code == 0x28 && (abr = prim->data[4]) != 4) || (code == 0x38 && (abr = prim->data[7]) != 4)) {
                tpage = GetTPage_(2, abr, 0, 0);
            } else {
                tpage = GetTPage_(2, 0, 0, 0);
            }
            SetDrawTPage_(pkt, 0, 1, tpage);
            a_prim_(gOtbl_[gSortBuffer].org + prim->tag, pkt);
            pkt += 8;
        }
        polys = polys->next;
    }
    GsOUT_PACKET_P_ = pkt;
    return 0;
#undef camera
}
#endif

/* 0x8008294C: CheckStreamRequests (prototype SIPHON.MAP name, stream.c; the existing external binding CheckStreamRequests becomes this definition). Services the CD stream queue: returns while stream flag 1 is set (retail); on a system state change pauses the drive, flushes the pause list for state 0 and resets the current request and the terrain pause; drops a current request whose data is gone (retail); while the terrain pause or sniper mode 2 holds, prints the WAIT counter into the CD message buffer (stopping XA at 61); otherwise loops: finishes the current read (callback or drop on a sector mismatch), then checks CdSync with a retail timeout (VSync + 120 ticks, NOINTR text; a timeout counts as a disk error: CDERR text and a drive pause), and starts the next request (CdIntToPos, CdControl set-location, CdRead). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void CheckStreamRequests(uint8_t noStart)
{
    typedef struct SfCsReq {
        void *addr;
        int32_t sector;
        int32_t numSectors;
        uint8_t sync;
        uint8_t pad0d[3];
        void (*callback)(struct SfCsReq *req);
        uint8_t pad14[8];
        int32_t free;
    } SfCsReq;
    typedef struct SfCsNode { SfCsReq *data; } SfCsNode;
    extern int32_t SfSysState_ __asm__("sf_stream_system_state");
    extern uint16_t SfStreamFlags_ __asm__("SfStreamFlags");
    extern int32_t gSniperMode_ __asm__("gSniperMode");
    extern uint8_t gPlayerRadioFlag_ __asm__("gPlayerRadioFlag");
    extern SfCsNode *gCurrentStreamReq_ __asm__("gCurrentStreamReq");
    extern uint8_t gTerrainStreamPause_ __asm__("gTerrainStreamPause");
    extern SfCsNode *sf_stream_run_ __asm__("sf_stream_run");
    extern SfCsNode *sf_stream_pause_ __asm__("sf_stream_pause");
    extern uint32_t SfWord_80116098;
    extern int32_t D_801160A4;
    extern int32_t D_801160A8;
    extern int32_t D_801160AC;
    extern char D_801160B0[];
    extern int32_t D_801160B8[2];
    extern int32_t D_801160C0[2];
    extern uint8_t cdResult[8];
    extern int32_t D_8010D024_[7] __asm__("D_8010D024");
    extern char SfStreamSourceFile_[] __asm__("SfStreamSourceFile");
    extern void sf_stream_cd_control_(int32_t com, void *param) __asm__("sf_stream_cd_control");
    extern void FlushStreamReqList_(SfCsNode **list) __asm__("FlushStreamReqList");
    extern int sprintf(char *buf, const char *fmt, ...);
    extern void SysStopXA_(void) __asm__("SysStopXA");
    extern int32_t CdReadSync_(int32_t mode, uint8_t *result) __asm__("CdReadSync");
    extern int32_t CdSync_(int32_t mode, uint8_t *result) __asm__("CdSync");
    extern void EGSListRemove_(SfCsNode **list, SfCsNode *node) __asm__("EGSListRemove");
    extern int32_t VSync_(int32_t mode) __asm__("VSync");
    extern void sf_ui_assert_(int32_t cond, int32_t a, char *file, int32_t line) __asm__("sf_ui_assert");
    extern void CdIntToPos_(int32_t i, void *p) __asm__("CdIntToPos");
    extern int32_t CdControl_(int32_t com, void *param, uint8_t *result) __asm__("CdControl");
    extern int32_t CdRead_(int32_t sectors, void *buf, int32_t mode) __asm__("CdRead");
    int32_t state;
    uint8_t more;
    int32_t readResult;
    int32_t syncResult;
    SfCsReq *req;
    uint8_t loc[4];

    state = SfSysState_;
    more = 1;
    if (SfStreamFlags_ & 1) {
        return;
    }
    if (state != D_801160AC) {
        sf_stream_cd_control_(9, 0);
        if (state == 0) {
            FlushStreamReqList_(&sf_stream_pause_);
        }
        /* FORCED: volatile - the reset of the IRQ-shared stream state stores gCurrentStreamReq and gTerrainStreamPause and then reloads the system state in that order (retail keeps the load-delay nop); written plainly the reload is scheduled above the two stores. Natural attempts: plain accesses 292/293 in size (one word short, positional 24/293), the state copy written before the stores (same), one volatile access only (store or load, 24-25/293). Best natural 292 of 293 words (positional 24/293). */
        *(SfCsNode * volatile *)&gCurrentStreamReq_ = 0;
        *(volatile uint8_t *)&gTerrainStreamPause_ = 0;
        D_801160AC = *(volatile int32_t *)&SfSysState_;
    }
    if (gCurrentStreamReq_ != 0 && gCurrentStreamReq_->data == 0) {
        gCurrentStreamReq_ = 0;
        return;
    }
    if (gTerrainStreamPause_ || gSniperMode_ == 2) {
        if ((SfSysState_ == 0 ? sf_stream_run_ : sf_stream_pause_) == 0) {
            return;
        }
        if (gPlayerRadioFlag_) {
            return;
        }
        sprintf((char *)D_8010D024_, D_801160B0, (D_801160A8 >> 3) + 1);
        if (++D_801160A8 == 61) {
            SysStopXA_();
            D_801160A8 = 0;
        }
        return;
    }
    D_801160A8 = 0;
    while (more) {
        if (gCurrentStreamReq_ != 0) {
            readResult = CdReadSync_(1, cdResult);
            req = gCurrentStreamReq_->data;
            if (req == 0) {
                gCurrentStreamReq_ = 0;
                return;
            }
            if (readResult == 0) {
                *(char *)D_8010D024_ = 0;
                sf_stream_cd_control_(9, 0);
                if (req->sector == D_801160A4) {
                    if (req->callback != 0) {
                        req->callback(req);
                    }
                } else {
                    req->sync = 0;
                    req->free = -1;
                    EGSListRemove_(SfSysState_ == 0 ? &sf_stream_run_ : &sf_stream_pause_, gCurrentStreamReq_);
                    gCurrentStreamReq_ = 0;
                    return;
                }
                EGSListRemove_(SfSysState_ == 0 ? &sf_stream_run_ : &sf_stream_pause_, gCurrentStreamReq_);
                gCurrentStreamReq_ = 0;
                req->free = -1;
                req->sync = 0;
            } else if (readResult < 0) {
                gCurrentStreamReq_ = 0;
                return;
            } else {
                if (req->sync) {
                    continue;
                }
                return;
            }
        }
        if (gCurrentStreamReq_ != 0 && gCurrentStreamReq_->data->sync == 0) {
            return;
        }
        if ((SfSysState_ == 0 ? sf_stream_run_ : sf_stream_pause_) == 0) {
            return;
        }
        if (noStart) {
            return;
        }
        syncResult = CdSync_(1, cdResult);
        *(char *)D_8010D024_ = 0;
        if (syncResult == 0) {
            if (SfWord_80116098 == 0) {
                SfWord_80116098 = VSync_(-1) + 120;
                __builtin_memcpy(D_8010D024_, D_801160B8, 7);
                return;
            }
            if (VSync_(-1) < SfWord_80116098) {
                return;
            }
            syncResult = 5;
        }
        if (syncResult == 5) {
            __builtin_memcpy(D_8010D024_, D_801160C0, 6);
            sf_stream_cd_control_(9, 0);
        }
        SfWord_80116098 = 0;
        if (gCurrentStreamReq_ == 0) {
            gCurrentStreamReq_ = SfSysState_ == 0 ? sf_stream_run_ : sf_stream_pause_;
            if (gCurrentStreamReq_ == 0) {
                sf_ui_assert_(1, 0, SfStreamSourceFile_, 489);
            }
        }
        req = gCurrentStreamReq_->data;
        CdIntToPos_(req->sector, loc);
        CdControl_(2, loc, 0);
        CdRead_(req->numSectors, req->addr, 0x80);
        D_801160A4 = req->sector;
        if (!req->sync) {
            more = 0;
        }
    }
}
#endif
