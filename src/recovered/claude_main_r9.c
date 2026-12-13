/* Claude match-main round 9 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80034C28: GameSysJoystick (prototype SIPHON.MAP name, joystick.c; inventory entry sub_80034C28). Per-frame controller handling for the CAS joystick object: returns before the controller is initialised, before tick 4 or without the object; reads the pad; in demo playback feeds the 6-byte demo records (buttons, x, y, z; analog off) and ends the demo on the end record, any real button or low player health (InterfaceForceOff, TextInitialize, SysStall with iJoystickFadeCB); handles the movie skip and radio confirm counters, the camera mode 11 message 19 post, the per-button hold/press/release actions through CASRequestAction and the release interrupt, mode 6 processing, and the pause request (start button or a missing pad, not in sniper mode, demo or menu lock, from gExeTick 11) or the stored previous buttons. Retail adds the demo playback, the pause conditions and the movie/radio counters to the prototype. The button loop indexes the global controller directly (as the original evidently did: through the joystick pointer the compiler keeps a different operand order). The demo record address is computed as index * sizeof(record) + base, as retail orders the add; the typed forms &p[i], p + i, i + p and p += i all give 524/525 (addu operand order). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void GameSysJoystick(void)
{
    typedef struct SfGjButton {
        int32_t action;
        int32_t releaseAction;
        uint8_t hold;
        uint8_t pad09[3];
        uint32_t holdDelay;
        uint32_t holdCount;
        int16_t relTicks;
        uint8_t pad16[2];
    } SfGjButton;
    typedef struct SfGjController {
        uint8_t initialized;
        uint8_t pad01[3];
        int32_t mode;
        int32_t prevMode;
        SfGjButton *btns;
        uint8_t deactivated;
        uint8_t menuLock;
        uint16_t prevButtons;
    } SfGjController;
    typedef struct SfGjPad {
        uint8_t status;
        uint8_t pad01;
        uint8_t analog;
        uint8_t pad03;
        uint16_t buttons;
        uint8_t pad06[6];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfGjPad;
    typedef struct SfGjDemo { int8_t x, y, z, pad; int16_t buttons; } SfGjDemo;
    typedef struct SfGjHealth { uint8_t pad00[6]; int16_t value; } SfGjHealth;
    typedef struct SfGjGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[20]; SfGjHealth *health; } SfGjGobj;
    typedef struct SfGjInfo { uint8_t pad00[52]; SfGjGobj *runtime; uint8_t pad38[20]; } SfGjInfo;
    extern int32_t gCASJoystickGobjID;
    extern SfGjInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfGjController SfJoyController_8010BB3C;
    extern uint32_t gSystemTick;
    extern uint8_t SfByte_80116AF0;
    extern SfGjDemo *SfWord_801169C4_ __asm__("SfWord_801169C4");
    extern int32_t D_80115EB4;
    extern uint16_t SfHalf_80115EDC;
    extern int32_t SfSysState_ __asm__("sf_stream_system_state");
    extern uint8_t gPlayerRadioFlag_ __asm__("gPlayerRadioFlag");
    extern uint32_t gExeTick_ __asm__("gExeTick");
    extern void srand(uint32_t seed);
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void InterfaceForceOff(void);
    extern void TextInitialize(int32_t mode);
    extern void SysStall(int32_t a, int32_t b, void (*cb)(void));
    extern void iJoystickFadeCB(void);
    extern void SysStopMovie(void);
    extern void PlayerConfirmOrders(void);
    extern SfGjGobj *GameCameraGetPrimaryGobj_(void) __asm__("GameCameraGetPrimaryGobj");
    extern void sub_80038AB4(SfGjController *joy, SfGjPad *pad);
    extern void sub_80039410(SfGjController *joy);
    extern void sub_800346D0(void);
    extern void EGSDisplayQueueInterrupt_(void (*cb)(void), int32_t delay, void *arg) __asm__("EGSDisplayQueueInterrupt");
    extern void CASRequestAction_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void SysStatePush(int32_t state);
    SfGjGobj *gobj = gameObjectsInfo_[gCASJoystickGobjID].runtime;
    SfGjPad *pad;
    uint16_t buttons;
    int32_t i;
    SfGjButton *btn;
    SfGjGobj *primary;

    if (SfJoyController_8010BB3C.initialized == 0 || gSystemTick < 4 || gobj == 0) {
        return;
    }
    EGSDeviceControllerRead(&pad, 0);
    if (SfByte_80116AF0) {
        SfGjDemo *rec;

        if (SfWord_801169C4_ == 0) {
            return;
        }
        if (D_80115EB4 == -1) {
            D_80115EB4 = 0;
            srand(1);
            GameSysSetLetterBoxMode(2);
            GameSysSetLetterBoxMode(0);
        }
        rec = (SfGjDemo *)(D_80115EB4 * sizeof(SfGjDemo) + (uint32_t)SfWord_801169C4_);
        if (rec->buttons == -1 || pad->buttons != 0 || ((SfGjGobj *)gObjPlayer)->health->value < 6) {
            D_80115EB4 = -1;
            SfByte_80116AF0 = 0;
            SfWord_801169C4_ = 0;
            InterfaceForceOff();
            TextInitialize(0);
            SysStall(0, 7, iJoystickFadeCB);
            return;
        }
        pad->buttons = rec->buttons;
        pad->x = rec->x;
        pad->y = rec->y;
        D_80115EB4++;
        pad->z = rec->z;
        pad->analog = 0;
    }
    buttons = pad->buttons;
    if (SfSysState_ == 3) {
        if (SfHalf_80115EDC++ > 40 && (SF_BIT_ARRAY_TEST(&buttons, 6) || buttons == 0x800)) {
            SfHalf_80115EDC = 0;
            SysStopMovie();
        }
        return;
    }
    if (gPlayerRadioFlag_) {
        if (SfHalf_80115EDC++ > 40 && buttons != SfJoyController_8010BB3C.prevButtons) {
            if (SfJoyController_8010BB3C.prevButtons < buttons && SF_BIT_ARRAY_TEST(&buttons, 6)) {
                SfHalf_80115EDC = 0;
                PlayerConfirmOrders();
                return;
            }
            if (buttons != SfJoyController_8010BB3C.prevButtons && buttons < SfJoyController_8010BB3C.prevButtons) {
                SfJoyController_8010BB3C.prevButtons = buttons;
            }
        }
        return;
    }
    if (SfJoyController_8010BB3C.mode == 5 && GameCameraGetMode() == 11 && !gPlayerRadioFlag_ && SfHalf_80115EDC++ > 40
        && buttons != 0 && buttons != SfJoyController_8010BB3C.prevButtons) {
        if (SfJoyController_8010BB3C.prevButtons < buttons && SF_BIT_ARRAY_TEST(&buttons, 6)) {
            primary = GameCameraGetPrimaryGobj_();
            SysPostMessage(19, 4, primary->id, primary->id, 0, 0, 0, 0);
            SfHalf_80115EDC = 0;
        } else if (buttons < SfJoyController_8010BB3C.prevButtons) {
            SfJoyController_8010BB3C.prevButtons = buttons;
        }
    }
    sub_80038AB4(&SfJoyController_8010BB3C, pad);
    if (SfJoyController_8010BB3C.mode == 5 || SfJoyController_8010BB3C.deactivated) {
        return;
    }
    i = 0;
    for (; i < 16; i++) {
        btn = &SfJoyController_8010BB3C.btns[i];
        if (SF_BIT_ARRAY_TEST(&buttons, i)) {
            if (btn->hold && SF_BIT_ARRAY_TEST(&SfJoyController_8010BB3C.prevButtons, i) && btn->holdDelay < btn->holdCount) {
                continue;
            }
            if (btn->holdDelay == 0 || btn->holdCount >= btn->holdDelay) {
                if (btn->holdDelay == 0 || btn->holdCount != 666) {
                    btn->holdCount = 666;
                    btn->relTicks = -(btn->relTicks < 0 ? -btn->relTicks : btn->relTicks);
                    CASRequestAction_(gobj->id, btn->action);
                }
            } else if (btn->holdCount != 666) {
                btn->holdCount++;
            }
        } else if (SF_BIT_ARRAY_TEST(&SfJoyController_8010BB3C.prevButtons, i)) {
            if (btn->holdDelay == 0 || btn->holdCount >= btn->holdDelay) {
                if (btn->relTicks != 0) {
                    btn->relTicks = btn->relTicks < 0 ? -btn->relTicks : btn->relTicks;
                    EGSDisplayQueueInterrupt_(sub_800346D0, btn->relTicks, &SfJoyController_8010BB3C.btns[i]);
                } else {
                    CASRequestAction_(gobj->id, btn->releaseAction);
                }
            }
            btn->holdCount = 0;
        }
    }
    if (SfJoyController_8010BB3C.mode == 6) {
        sub_80039410(&SfJoyController_8010BB3C);
    }
    if (SfJoyController_8010BB3C.mode != 5) {
        if (((SF_BIT_ARRAY_TEST(&buttons, 11) && !SF_BIT_ARRAY_TEST(&SfJoyController_8010BB3C.prevButtons, 11) && !gSniperMode)
             || (pad->status == 0xFF && SfSysState_ != 3))
            && !SfByte_80116AF0 && !SfJoyController_8010BB3C.menuLock && gExeTick_ >= 11) {
            SfJoyController_8010BB3C.prevButtons |= 0x800;
            SysStatePush(7);
        } else {
            SfJoyController_8010BB3C.prevButtons = buttons;
        }
    }
    SfJoyController_8010BB3C.prevMode = SfJoyController_8010BB3C.mode;
}
#endif
