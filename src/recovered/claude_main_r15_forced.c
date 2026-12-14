/* Claude match-main round 15 (2026-12-13): FORCED MAIN matches (see each comment and the row's forced_match). Reconstructed
   from US retail SCUS_942.40, each started from its MrSapps/UnfilteredSyphon prototype counterpart. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800C973C: sub_800C973C (counterpart of the prototype SIPHON.MAP EGSDisplaySort, egsdisp.c; inventory name kept; SF2/SF3 twins EGSDisplaySort). Per-frame display sort: retail stream mode (with three or more cameras the packet area of draw buffer 1 shrinks or grows by 8188 bytes when SfStreamFlags bit 0 changes, asserting against the OT tag, then DrawSync), frame counters, the player gouraud light (OuterProduct12 + three GsSetFlatLight), interrupt queue, work base, flashlight entry list with the retail head index, texture animations, Gabe view reset, the camera loop (now from the last camera down; camera frames copied only for active cameras; OT clear only for active cameras; iEGSDisplaySort gets the tick), gamma OT clear and fade (now also in the first 8 ticks), fog scrim pair with the random fog flashlight (sub_800C9140 = the 6-argument retail EGSDisplaySortFogScrim), EGSDisplaySubdividePolys on the scratchpad stack, packet load, buffer swap, infrared image re-link (depth clamp, tag, AddPrim below 8189), movie path, frame-rate wait, and (retail) the stream overload fallback (PlayerRollSndCASAnimCB, clear the stream bit, DrawSync) instead of EGSDeviceRender. ORIGINAL INLINE ASM: scratchpad stack switch (SF_SPAD_STACK_ENTER/LEAVE) around the EGSDisplaySubdividePolys call, words 0x800CA290-0x800CA2A0 and 0x800CA2A8-0x800CA2B0 (the call itself is C). FORCED (3 constructs, the same three the publisher flagged in SF3's EGSDisplaySort twin): duplicate-alias local lv for the image record, the prototype's temporary-plus-recomputed angle ternary, and the gFLArray[n].angle store beside the e pointer (each removal test in its comment; best natural form 216/951 words, 3800 B). Borderline (kept as ordinary C): image start/end/mark typed int32_t (retail compares them signed), the if + do/while form of the image loop (the for form leaves the alias copy in a filled delay slot), static const up vector (its own rodata, 0x800138B0/16). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsdisp.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_800C973C(uint8_t run, int32_t tick)
{
    typedef struct SfEdVec { int32_t vx, vy, vz, pad; } SfEdVec;
    typedef struct SfEdMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfEdMat;
    typedef struct SfEdFrame { SfEdMat matrix; } SfEdFrame;
    typedef struct SfEdNode { void *data; void *prev; struct SfEdNode *next; } SfEdNode;
    typedef struct SfEdFl { uint8_t pad00[4]; uint32_t headFlag; SfEdFrame *frame; uint8_t pad0c[16]; int32_t color; SfEdMat ws; } SfEdFl;
    typedef struct SfEdFLEntry { int32_t x, y, z; uint32_t angle; } SfEdFLEntry;
    typedef struct SfEdCoord { int32_t flg; SfEdMat coord; } SfEdCoord;
    typedef struct SfEdView { SfEdMat view; SfEdCoord *super; } SfEdView;
    typedef struct SfEdAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0b; SfEdFrame *frame; uint8_t pad10[24]; int32_t unk28; } SfEdAnim;
    typedef struct SfEdCam {
        SfEdFrame *frame;
        uint16_t projection;
        uint16_t flags;
        uint8_t pad08;
        uint8_t index;
        uint8_t pad0a[10];
        int32_t id;
        SfEdCoord coord;
        uint8_t pad3c[44];
        SfEdView view;
        void *anims;
        void *sprites;
        void *glines;
        void *polys;
        SfEdAnim *refAnim;
        uint8_t padA0[64];
        uint8_t ambient[3];
        uint8_t padE3;
        uint8_t fog[16];
    } SfEdCam;
    typedef struct SfEdOt { uint32_t length; uint32_t *org; uint8_t pad08[8]; uint8_t *tag; } SfEdOt;
    typedef struct SfEdImage { uint8_t pad00[4]; int32_t start; int32_t end; uint8_t pad0c[4]; int32_t mark; uint8_t pad14[44]; int32_t enabled; } SfEdImage;
    typedef struct SfEdFog { uint8_t pad00[20]; int32_t w14; uint8_t pad18[4]; int32_t w1c, w20, w24, w28, w2c, w30; } SfEdFog;
    extern SfEdCam gCam_[] __asm__("gCameraArray");
    extern SfEdOt gOtbl_[] __asm__("gOtbl");
    extern SfEdOt gammaOT_[] __asm__("SfDisplayGammaOts");
    extern SfEdImage gImages_[] __asm__("gImages");
    extern int32_t gImagePtr_ __asm__("gImagePtr");
    extern uint8_t *gOutPacket_[] __asm__("gOutPacket");
    extern uint8_t *sfPacketAreaEnd_ __asm__("sf_packet_area_end");
    extern uint8_t *GsOUT_PACKET_P_ __asm__("GsOUT_PACKET_P");
    extern int32_t gPacketAreaSize_ __asm__("gPacketAreaSize");
    extern int32_t gPacketAreaFull_ __asm__("gPacketAreaFull");
    extern int32_t gGameTick_ __asm__("SfWord_80116448");
    extern uint16_t gCameraID_ __asm__("gCameraID");
    extern int16_t gCurrentCamera_ __asm__("SfHalf_8011644E");
    extern int32_t gFogFlag_ __asm__("gFogFlag");
    extern int32_t gTerrainFog_ __asm__("gTerrainFog");
    extern uint8_t gFogFlashTrigger_ __asm__("SfSoundExciteRequest");
    extern int16_t gDisplayBuffer_ __asm__("SfDisplayBufferIndex");
    extern int16_t gCurrentDrawBuffer_ __asm__("gCurrentDrawBuffer");
    extern int16_t gSortBuffer_ __asm__("gSortBuffer");
    extern SfEdNode *gFlashlightList_ __asm__("gFlashlightList");
    extern uint8_t gFogScrimFlag_ __asm__("gFrameRate");
    extern int32_t gFlashEffect_ __asm__("gFlashEffect");
    extern void *gTextureAnimationList_ __asm__("gTextureAnimationList");
    extern int16_t gFrameRate_ __asm__("SfHalf_80116484");
    extern int32_t dTicks_ __asm__("dTicks");
    extern int16_t gLoadP_ __asm__("gLoadP");
    extern int16_t gMaxPackets_ __asm__("gMaxPackets");
    extern int32_t gResetGabeView_ __asm__("SfWord_801164F8");
    extern int32_t gLastVSync_ __asm__("SfWord_801164FC");
    extern int16_t gFLHead_ __asm__("SfHalf_80116974");
    extern int32_t gFLCount_ __asm__("SfWord_80116A58");
    extern uint8_t gRunFlag_ __asm__("SfByte_80116A90");
    extern int32_t gSubdivideCount_ __asm__("gSubdivideCount");
    extern char gErrorString_[8] __asm__("gErrorString");
    extern uint8_t sfPacketAreaReady_ __asm__("sfPacketAreaReady");
    extern SfEdFog *gFogInfo_ __asm__("gFogInfo");
    extern int32_t lastCounterTick_ __asm__("lastCounterTick");
    extern int32_t lastCounterTickSort_ __asm__("lastCounterTickSort");
    extern uint16_t SfStreamFlags_ __asm__("SfStreamFlags");
    extern SfEdFLEntry gFLArray[];
    extern SfEdMat GsIDMATRIX2;
    extern SfEdView gGabeView;
    extern SfEdCoord gGabeCoord_ __asm__("SfData_8013C5D8");
    extern SfEdVec gPCGouraudLight;
    extern SfEdVec gFoo;
    extern SfEdMat gCameraWSMatrix;
    extern SfEdMat GsWSMATRIX_ __asm__("GsWSMATRIX");
    extern uint32_t SfIrImageTags[];
    extern uint32_t SfInterruptFlashlight_[] __asm__("SfInterruptFlashlight");
    extern void GsSetFlatLight_(int32_t id, SfEdVec *v) __asm__("GsSetFlatLight");
    extern void GsSetWorkBase_(uint8_t *base) __asm__("sub_800E9F74");
    extern void GsInitCoordinate2_(void *super, SfEdCoord *base) __asm__("GsInitCoordinate2");
    extern void GsSetLightMode_(int32_t mode) __asm__("GsSetLightMode");
    extern void GsSetFogParam_(void *fog) __asm__("GsSetFogParam");
    extern int32_t iEGSDisplaySort_(SfEdCam *camera, uint8_t sortHMDs, int32_t tick) __asm__("sub_800C84F4");
    extern void EGSDisplaySortFade_(SfEdOt *ot) __asm__("EGSDisplaySortFade");
    extern void EGSDisplaySortFogScrim_(int32_t a, int32_t b, int32_t c, int32_t d, SfEdOt *ot, int32_t flag) __asm__("sub_800C9140");
    extern void FogFlashlightOff_(void) __asm__("sub_800C9714");
    extern void EGSDisplayFlashlightInit_(uint32_t *light) __asm__("EGSDisplayFlashlightInit");
    extern void EGSDisplayFlashlightFrame_(uint32_t *light, SfEdFrame *frame, int32_t z) __asm__("EGSDisplayFlashlightFrame");
    extern void EGSDisplayFlashlightParams_(uint32_t *light, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayFlashlightParams");
    extern void EGSDisplayFlashlightOn_(uint32_t *light) __asm__("EGSDisplayFlashlightOn");
    extern void EGSDisplayQueueInterrupt_(void (*fn)(void), int32_t delay, int32_t arg) __asm__("EGSDisplayQueueInterrupt");
    extern int rand_(void) __asm__("rand");
    extern void EGSDisplaySubdividePolys_(void) __asm__("EGSDisplaySubdividePolys");
    extern void AddPrim_(uint32_t *ot, void *p) __asm__("AddPrim");
    extern void StreamPacketFull_(void) __asm__("PlayerRollSndCASAnimCB");
    static const SfEdVec upInit = {0, 0x1000, 0, 0};
    SfEdVec dir;
    SfEdVec up;
    SfEdVec fd;
    SfEdMat m;
    SfEdVec c1;
    SfEdVec c2;
    SfEdAnim *ref;
    uint8_t movie;
    uint8_t stream = 0;
    SfEdNode *node;
    SfEdFl *fl;
    SfEdFLEntry *e;
    SfEdCam *camera;
    SfEdOt *ot;
    SfEdImage *img;
    int32_t j;
    int32_t p;
    int32_t mark;
    int32_t angle;
    int32_t depth;
    int32_t left;
    int32_t i;
    int32_t load;
    uint16_t t;

    movie = gCam_[0].flags & 2;
    if (gCameraID_ >= 3) {
        stream = SfStreamFlags_ & 1;
    }
    ref = 0;
    if (run) {
        ref = gCam_[0].refAnim;
    }
    if (sfPacketAreaReady_ != stream && gCameraID_ >= 3) {
        if (stream) {
            gPacketAreaSize_ -= 8188;
            sfPacketAreaEnd_ -= 8188;
            if (sfPacketAreaEnd_ + gPacketAreaSize_ >= gOtbl_[7].tag) {
                sf_ui_assert(1, 0, SfEgsdispSourceFile, 1378);
            }
        } else {
            gPacketAreaSize_ += 8188;
            sfPacketAreaEnd_ += 8188;
            if (sfPacketAreaEnd_ + gPacketAreaSize_ >= gOtbl_[5].tag) {
                sf_ui_assert(1, 0, SfEgsdispSourceFile, 1384);
            }
        }
        sfPacketAreaReady_ = stream;
        DrawSync(0);
    }
    gGameTick_ = tick;
    gSubdivideCount_ = 0;
    gErrorString_[0] = 0;
    gPacketAreaFull_ = 0;
    gRunFlag_ = run;
    lastCounterTickSort_ = lastCounterTick_;
    if (ref != 0) {
        up = upInit;
        dir.vx = ref->frame->matrix.m[0][2];
        dir.vy = ref->frame->matrix.m[1][2];
        dir.vz = ref->frame->matrix.m[2][2];
        dir.vy = 0;
        OuterProduct12(&dir, &up, &gPCGouraudLight);
        GsSetFlatLight_(0, &gFoo);
        GsSetFlatLight_(1, &gPCGouraudLight);
        GsSetFlatLight_(2, &gFoo);
    }
    if (!movie) {
        EGSDisplayCheckInterruptQueue(run);
        movie = gCam_[0].flags & 2;
    }
    GsSetWorkBase_(gOutPacket_[gCurrentDrawBuffer_]);
    if (!movie) {
        node = gFlashlightList_;
        gFLCount_ = 0;
        gFLHead_ = -1;
        for (; node != 0; node = node->next) {
            int32_t n;
            uint32_t a;

            fl = node->data;
            fd.vx = fl->frame->matrix.m[0][2];
            fd.vy = fl->frame->matrix.m[1][2];
            fd.vz = fl->frame->matrix.m[2][2];
            fd.vy = -fd.vy;
            if (fl->headFlag & 1) {
                fd.vx = -fd.vx;
                fd.vy = -fd.vy;
                fd.vz = -fd.vz;
                gFLHead_ = gFLCount_;
            }
            angle = ratan2(fd.vz, fd.vx);
            e = gFLArray;
            n = gFLCount_;
            e += n;
            e->x = fl->frame->matrix.t[0];
            e->y = fl->frame->matrix.t[1];
            gFLCount_ = n + 1;
            e->z = fl->frame->matrix.t[2];
            e->y = -e->y;
            a = angle & 0xFFFF;
            /* FORCED: temporary 'a' with 'angle & 0xFFFF' recomputed in the else arm (prototype form); the plain ternary or the temporary in both arms merges the arms (3792 / 3800 B) */
            /* FORCED: duplicate access form - stores through gFLArray[n] although e points at the same entry; e->angle gives 3796 B */
            gFLArray[n].angle = (fl->color == 0xFF) ? a | 0x80000000 : angle & 0xFFFF;
        }
        if (gTextureAnimationList_ != 0 && run) {
            EGSDisplayRunTextureAnimations();
        }
        if (gResetGabeView_) {
            gGabeView.view = GsIDMATRIX2;
            gResetGabeView_ = 0;
            GsInitCoordinate2_(0, &gGabeCoord_);
            gGabeView.super = &gGabeCoord_;
        }
    }
    for (i = gCameraID_ - 1; i >= 0; i--) {
        camera = &gCam_[i];
        if (i != 0 && (camera->flags & 1)) {
            camera->frame->matrix = gCam_[0].frame->matrix;
        }
        if (camera->id > 0) {
            camera->anims = gCam_[0].anims;
            camera->sprites = gCam_[0].sprites;
            camera->polys = gCam_[0].polys;
        }
        gSortBuffer_ = gCurrentDrawBuffer_ + camera->index * 2;
        if (gOtbl_[gSortBuffer_].length == 0) {
            continue;
        }
        gCurrentCamera_ = i;
        if (!movie && gFlashlightList_ != 0) {
            for (node = gFlashlightList_; node != 0; node = node->next) {
                SfEdFl *fl = node->data;

                m = fl->frame->matrix;
                if (fl->headFlag & 1) {
                    fd.vx = m.m[0][0];
                    fd.vy = m.m[1][0];
                    fd.vz = m.m[2][0];
                    c1.vx = m.m[0][1];
                    c1.vy = m.m[1][1];
                    c1.vz = m.m[2][1];
                    c2.vx = m.m[0][2];
                    c2.vy = m.m[1][2];
                    c2.vz = m.m[2][2];
                    fd.vx = -fd.vx;
                    fd.vy = -fd.vy;
                    fd.vz = -fd.vz;
                    c2.vx = -c2.vx;
                    c2.vy = -c2.vy;
                    c2.vz = -c2.vz;
                    m.m[0][0] = fd.vx;
                    m.m[1][0] = fd.vy;
                    m.m[2][0] = fd.vz;
                    m.m[0][1] = c1.vx;
                    m.m[1][1] = c1.vy;
                    m.m[2][1] = c1.vz;
                    m.m[0][2] = c2.vx;
                    m.m[1][2] = c2.vy;
                    m.m[2][2] = c2.vz;
                }
                gGabeCoord_.flg = 0;
                gGabeCoord_.coord = m;
                GsSetView2(&gGabeView);
                fl->ws = GsWSMATRIX_;
            }
        }
        if (!movie || (camera == &gCam_[1] && (gCam_[1].flags & 4))) {
            if (camera->flags & 1) {
                GsClearOt(0, 0, &gOtbl_[gSortBuffer_]);
            }
            if (camera->id >= 0) {
                GsSetProjection(camera->projection);
                camera->coord.flg = 0;
                camera->coord.coord = camera->frame->matrix;
                GsSetView2(&camera->view);
                if (gFlashlightList_ != 0 || gFlashEffect_ > 0 || (camera->flags & 0x10)) {
                    gCameraWSMatrix = GsWSMATRIX_;
                }
                gFogFlag_ = gTerrainFog_;
                GsSetLightMode_(1);
                GsSetFogParam_(gCam_[0].fog);
            }
            EGSDisplaySetGTEAmbient(camera->ambient[0] * 16, camera->ambient[1] * 16, camera->ambient[2] * 16);
            if (camera->flags & 1) {
                iEGSDisplaySort_(camera, run, tick);
            }
        }
    }
    ot = &gammaOT_[gCurrentDrawBuffer_];
    left = gOutPacket_[gCurrentDrawBuffer_] + gPacketAreaSize_ - GsOUT_PACKET_P_;
    GsClearOt(0, 0, ot);
    if (gGameTick_ < 8 || left > 100) {
        EGSDisplaySortFade_(ot);
    }
    if (!movie && gFogScrimFlag_ && gRunFlag_ && left > 5200) {
        uint8_t ir = gCam_[0].flags & 0x10;
        int32_t a;

        if (!ir || (a = gFogInfo_->w28) == 0) {
            a = gFogInfo_->w24;
        }
        EGSDisplaySortFogScrim_(gFogInfo_->w1c, a, gFogInfo_->w14, 0, ot, 0);
        if (gFogInfo_->w2c && gFogFlashTrigger_) {
            gFogFlashTrigger_ = 0;
            a = (ir && gFogInfo_->w30) ? gFogInfo_->w30 : gFogInfo_->w2c;
            EGSDisplaySortFogScrim_(gFogInfo_->w20, a, 4, 2047, &gOtbl_[gSortBuffer_], 1);
            EGSDisplayFlashlightInit_(SfInterruptFlashlight_);
            EGSDisplayFlashlightFrame_(SfInterruptFlashlight_, gCam_[0].frame, 0);
            EGSDisplayFlashlightParams_(SfInterruptFlashlight_, rand_() % 30 + 60, 31, 31);
            EGSDisplayFlashlightOn_(SfInterruptFlashlight_);
            EGSDisplayQueueInterrupt_(FogFlashlightOff_, rand_() % 2 + 2, 0);
        }
    }
    if (gGameTick_ != 0x7FFFFFFF) {
        SF_SPAD_STACK_ENTER();
        EGSDisplaySubdividePolys_();
        SF_SPAD_STACK_LEAVE();
    }
    if (gGameTick_ < 60) {
        load = gMaxPackets_;
        if (load >= 10000) {
            load = 9999;
        }
        gLoadP_ = load;
    } else {
        gLoadP_ = (GsOUT_PACKET_P_ - gOutPacket_[gCurrentDrawBuffer_]) / 40;
    }
    t = gDisplayBuffer_;
    gDisplayBuffer_ = gCurrentDrawBuffer_;
    gCurrentDrawBuffer_ = t;
    if (!movie) {
        if (gOtbl_[0].length != 0) {
            VSync(1);
            DrawSync(0);
            if (gCam_[0].flags & 0x10) {
                for (i = 1; i < 4; i++) {
                    j = (gImagePtr_ + i) % 5;
                    img = &gImages_[j];
                    p = img->start;
                    if (img->enabled && p != 0 && p != img->end) {
                        SfEdImage *lv; /* FORCED: duplicate-alias local - second name for img (retail keeps a copy in s7 for the in-loop mark reload; without it movie is not spilled, 3744 B) */

                        mark = img->mark;
                        /* FORCED: block_barrier - the loop is written as a guarded do-while so the alias copy lv = img sits in the guard
                           (publisher round 10: the for form leaves the copy in a filled delay slot and does not match). */
                        if (p < img->end) {
                            lv = img;
                            do {
                                if (p == mark) {
                                    mark = lv->mark;
                                }
                                depth = ((int32_t *)p)[5] - i * 8;
                                if (depth >= 0 && depth < 4) {
                                    depth = 4;
                                }
                                ((uint32_t *)p)[1] = SfIrImageTags[i - 1];
                                if (depth < 8189) {
                                    AddPrim_(gOtbl_[gDisplayBuffer_].org + (depth >> 2), (void *)p);
                                }
                                p += 24;
                            } while (p < img->end);
                        }
                    }
                }
            }
        }
    }
    if (movie) {
        if (gCam_[0].refAnim) {
            gCam_[0].refAnim->unk28 = 0;
            gCam_[0].refAnim->flags &= ~2;
        }
        DrawSync(0);
        VSync(0);
        EGSDeviceRender();
        return 1;
    }
    if (!gRunFlag_) {
        VSync(2);
    } else {
        while (VSync(-1) < gLastVSync_ + (run ? gFrameRate_ : 2)) {
        }
    }
    gLastVSync_ = VSync(-1);
    if (!stream || gLoadP_ < gMaxPackets_) {
        EGSDeviceRender();
    } else {
        StreamPacketFull_();
        SfStreamFlags_ &= ~1;
        DrawSync(0);
    }
    dTicks_++;
    return 0;
}
#endif

/* 0x80038098: sub_80038098 (counterpart of the prototype joystick.c func_80038720, static, no MAP name; inventory name kept). Aim-stick state machine: retail keeps the 'still' test (type 5 or 8/9) but no longer uses it (both stick limits are +-0x0A49), tests only camera mode 0 and the CAS action 1/2, steps the turn counter while it stays above -3.0 (double compare) and falls back to state 1 instead of the CAS-flag / state-3 branches. FORCED (1 construct, asm_barrier): an empty asm statement uses 'still' so the dead test survives as in retail (without it gcc deletes the test and the type load: 492 B, 29/134). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/joystick.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_80038098(void *joystick)
{
    typedef struct SfJaVec { int32_t vx, vy, vz, pad; } SfJaVec;
    typedef struct SfJaStick { SfJaVec dir; SfJaVec unit; uint8_t pad20[20]; int32_t turn; uint8_t pad38[4]; } SfJaStick;
    typedef struct SfJaJoy { uint8_t pad000[100]; SfJaStick sticks[4]; uint8_t pad154[4]; uint32_t prevAimState; uint32_t aimState; uint8_t pad160[4]; int32_t unk164; int32_t unk168; } SfJaJoy;
    typedef struct SfJaCharMove { uint8_t pad00[60]; int32_t type; } SfJaCharMove;
    typedef struct SfJaMove { uint8_t pad000[408]; SfJaCharMove *charMove; } SfJaMove;
    typedef struct SfJaCas { uint8_t pad00[8]; uint8_t active; } SfJaCas;
    typedef struct SfJaGobj { uint8_t pad00[12]; SfJaMove *move; SfJaCas *cas; } SfJaGobj;
    typedef struct SfJaInfo { uint8_t pad00[0x34]; SfJaGobj *runtime; uint8_t pad38[20]; } SfJaInfo;
    extern SfJaInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfJoyGobjID_ __asm__("gCASJoystickGobjID");
    extern uint8_t sfCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    SfJaJoy *joy = joystick;
    int32_t still = 0;
    uint32_t state = joy->aimState;
    SfJaGobj *gobj = sfInfo_[sfJoyGobjID_].runtime;
    SfJaVec v = joy->sticks[3].unit;
    int32_t type = gobj->move->charMove->type;
    SfJaStick *aim = &joy->sticks[3];
    int32_t lowY;
    int32_t highY;
    uint32_t next;

    if (type == 5 || (uint32_t)(type - 8) < 2) {
        still = 1;
    }
    __asm__("" : : "r"(still)); /* FORCED: empty asm barrier keeping the dead 'still' test alive (retail computes still into a0 and never reads it; without the barrier the test and the type load are deleted: 492 B, 29/134, local/proto/cand/r15b06.c) */
    lowY = -0xA49;
    highY = 0xA49;
    if (joy->aimState >= 2 && joy->unk168 == 3) {
        next = 4;
        if (state == 5) {
            next = 5;
        }
    } else if ((gobj->cas->active != 1 && gobj->cas->active != 2) || !sfCheckMode_(0) || joy->unk164 != 0) {
        next = 0;
    } else if (v.vx != 0 || v.vy != 0 || v.vz != 0) {
        if (state < 2) {
            if (lowY <= v.vz) {
                next = 0;
                goto out;
            }
        } else if (highY < v.vz) {
            next = 0;
            goto out;
        }
        if (state == 1) {
            aim->turn = -1;
            next = 2;
        } else if (state == 2) {
            if ((double)aim->turn > -3.0) {
                aim->turn = aim->turn - 1;
                next = 2;
            } else {
                next = 4;
            }
        } else if (state == 4) {
            next = 4;
        } else {
            next = 5;
        }
    } else if (state == 2) {
        next = 3;
    } else {
        next = 1;
    }
out:
    joy->prevAimState = state;
    joy->aimState = next;
}
#endif

/* 0x8006E6A8: sub_8006E6A8 (retail-only collision.c helper, no prototype counterpart; inventory name kept). Plane test of a character's foot and head points against a contact plane: the foot point is the object's root (or, while the CAS action is 8, bone 8 with bone 2 as the head point and the grab radius instead of the radius), each offset by ofs with Y negated; the plane normal is normalised (GTEMath_VectorNormal), the foot is tested against the plane through pos and the head against the plane through pos + dir; each hit sets its flag and the push vector to the normal scaled by the penetration, the push is halved when both hit, and the flags are stored when their pointers are set. Called by sub_8006ED44 (grab follow) and sub_80089684. FORCED (1 construct, shaping_local): an authored inline dot helper (the prototype friendly.c FriendlyDot form, result by address) keeps dist in the frame so it is reloaded after each EGSMathFIXMul call as in retail; the plain dot expression keeps it in a register (1192 B, 174/302, local/proto/cand/r15e02.c). Reconstructed from US retail SCUS_942.40 (fresh C). PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8006E6A8(void *gobjArg, int32_t radius, int32_t grabRadius, void *ofsArg, void *posArg, void *dirArg, uint8_t *hitFoot, uint8_t *hitHead, void *pushArg)
{
    typedef struct SfCvVec { int32_t vx, vy, vz, pad; } SfCvVec;
    typedef struct SfCvFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfCvFrame;
    typedef struct SfCvAnim { uint8_t pad00[12]; SfCvFrame *frame; uint8_t pad10[8]; SfCvFrame **bones; } SfCvAnim;
    typedef struct SfCvCas { uint8_t pad00[8]; uint8_t active; } SfCvCas;
    typedef struct SfCvGobj { uint8_t pad00[8]; SfCvAnim *anim; uint8_t pad0c[4]; SfCvCas *cas; } SfCvGobj;
    extern void sfVectorNormal_(SfCvVec *in, SfCvVec *out) __asm__("GTEMath_VectorNormal");
    /* FORCED: shaping_local - authored inline dot helper (the prototype friendly.c FriendlyDot form) taking the result by address, so dist lives in the frame and is reloaded after each call as in retail; the plain expression keeps dist in a register (1192 B, 174/302) */
    auto inline void SfCvDot(SfCvVec *a, SfCvVec *b, int32_t *out);
    inline void SfCvDot(SfCvVec *a, SfCvVec *b, int32_t *out)
    {
        *out = EGSMathFIXMul(a->vx, b->vx) + EGSMathFIXMul(a->vy, b->vy) + EGSMathFIXMul(a->vz, b->vz);
    }
#define gobj ((SfCvGobj *)gobjArg)
#define ofs ((SfCvVec *)ofsArg)
#define pos ((SfCvVec *)posArg)
#define dir ((SfCvVec *)dirArg)
#define push ((SfCvVec *)pushArg)
    SfCvVec foot;
    SfCvVec head;
    SfCvVec n;
    SfCvVec top;
    SfCvVec rel;
    int32_t dist;
    int32_t r;
    uint8_t hit1 = 0;
    uint8_t hit2 = 0;

    if (push != 0) {
        push->vx = 0;
        push->vy = 0;
        push->vz = 0;
    }
    if (gobj->cas->active == 8) {
        foot.vx = gobj->anim->bones[8]->t[0];
        foot.vy = gobj->anim->bones[8]->t[1];
        foot.vz = gobj->anim->bones[8]->t[2];
        foot.vy = -foot.vy;
        foot.vx += ofs->vx;
        foot.vy += ofs->vy;
        foot.vz += ofs->vz;
        head.vx = gobj->anim->bones[2]->t[0];
        head.vy = gobj->anim->bones[2]->t[1];
        head.vz = gobj->anim->bones[2]->t[2];
        head.vy = -head.vy;
        head.vx += ofs->vx;
        head.vy += ofs->vy;
        head.vz += ofs->vz;
        r = grabRadius;
    } else {
        foot.vx = gobj->anim->frame->t[0];
        foot.vy = gobj->anim->frame->t[1];
        foot.vz = gobj->anim->frame->t[2];
        foot.vy = -foot.vy;
        foot.vx += ofs->vx;
        foot.vy += ofs->vy;
        foot.vz += ofs->vz;
        head = foot;
        r = radius;
    }
    sfVectorNormal_(dir, &n);
    top.vx = pos->vx + dir->vx;
    top.vy = pos->vy + dir->vy;
    top.vz = pos->vz + dir->vz;
    rel.vx = pos->vx - foot.vx;
    rel.vy = pos->vy - foot.vy;
    rel.vz = pos->vz - foot.vz;
    SfCvDot(&rel, &n, &dist);
    if (-dist < r) {
        hit1 = 1;
        if (push != 0) {
            /* FORCED: spelled_arithmetic - r - -dist instead of r + dist (publisher round 10: r + dist gives 1,204 B, nonmatching). */
            push->vx = EGSMathFIXMul(n.vx, r - -dist);
            push->vy = EGSMathFIXMul(n.vy, r + dist);
            push->vz = EGSMathFIXMul(n.vz, r + dist);
        }
    }
    rel.vx = top.vx - head.vx;
    rel.vy = top.vy - head.vy;
    rel.vz = top.vz - head.vz;
    SfCvDot(&rel, &n, &dist);
    if (dist < r) {
        hit2 = 1;
        if (push != 0) {
            push->vx = EGSMathFIXMul(n.vx, -r + dist);
            push->vy = EGSMathFIXMul(n.vy, -r + dist);
            push->vz = EGSMathFIXMul(n.vz, -r + dist);
        }
    }
    if (push != 0 && hit1 && hit2) {
        push->vx /= 2;
        push->vy /= 2;
        push->vz /= 2;
    }
    if (hitFoot != 0) {
        *hitFoot = hit1;
    }
    if (hitHead != 0) {
        *hitHead = hit2;
    }
#undef gobj
#undef ofs
#undef pos
#undef dir
#undef push
}
#endif
