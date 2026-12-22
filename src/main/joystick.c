/* SF1 unit: claude_main_r3 part 7 of 35 */
/* 0x800346D0: JoystickRequestBindingAction (retail inventory name). Requests the CAS action of a record (word 4) for the joystick-controlled object when the record count (halfword 20) is positive. Match-main round 3, reconstructed from the US retail executable. */
void JoystickRequestBindingAction(uint8_t *action)
{
    typedef struct SfCjObj {
        uint8_t pad00[2];
        int16_t id;
    } SfCjObj;
    typedef struct SfCjInfo {
        int32_t type;
        uint8_t pad04[48];
        SfCjObj *runtime;
        uint8_t pad38[20];
    } SfCjInfo;
#ifdef SF_PS1_MATCHING
    extern SfCjInfo *sfCjInfos __asm__("gameObjectsInfo");
#define SF_CJ_INFOS sfCjInfos
#else
#define SF_CJ_INFOS ((SfCjInfo *)(void *)gameObjectsInfo)
#endif
    extern int32_t gCASJoystickGobjID;
    extern void CASRequestAction(int32_t id, int32_t action);
    SfCjObj *obj = SF_CJ_INFOS[gCASJoystickGobjID].runtime;

    if (*(int16_t *)(action + 20) > 0)
        CASRequestAction(obj->id, *(int32_t *)(action + 4));
#undef SF_CJ_INFOS
}


/* SF1 unit: claude_main_r1 part 10 of 29 */
/* 0x80034734: JoystickClearExtraBindings (retail inventory name). Clears joystick bindings 9..15 of one pad in mJoyBtnInfo. Reconstructed from the US retail executable. */
void JoystickClearExtraBindings(int32_t pad)
{
    uint32_t i;
    uint8_t *binding;

    for (i = 9; i < 16; i++) {
        binding = (uint8_t *)&mJoyBtnInfo[pad][i];
        *(int32_t *)(binding + 0) = 0;
        *(int32_t *)(binding + 4) = 0;
        binding[8] = 0;
        *(int32_t *)(binding + 12) = 0;
        *(int16_t *)(binding + 20) = 0;
    }
}


/* SF1 unit: claude_main_r3 part 17 of 35 */
/* 0x8003477C: JoystickLoadConfig0Defaults (retail inventory name). Loads joystick configuration 0 bindings 0..8 from the default table D_8010BCC0 through gJoyMap, then clears bindings 9..15 with JoystickClearExtraBindings. Match-main round 3, reconstructed from the US retail executable. */
void JoystickLoadConfig0Defaults(void)
{
    extern uint32_t gJoyMap[];
    extern void JoystickClearExtraBindings(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BCC0");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    uint32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[0][i] = sfJbDefaults[gJoyMap[i]];
    JoystickClearExtraBindings(0);
}

/* 0x800348D0: JoystickLoadConfig2Defaults (retail inventory name). Loads joystick configuration 2 bindings 0..8 from the default table D_8010BD98 through gJoyMap, then clears bindings 9..15. Match-main round 3, reconstructed from the US retail executable. */
void JoystickLoadConfig2Defaults(void)
{
    extern uint32_t gJoyMap[];
    extern void JoystickClearExtraBindings(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BD98");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    uint32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[2][i] = sfJbDefaults[gJoyMap[i]];
    JoystickClearExtraBindings(2);
}

/* 0x80034964: JoystickLoadConfig6Defaults (retail inventory name). Loads joystick configuration 6 bindings 0..8 from the default table D_8010BE70 through gJoyMap, then clears bindings 9..15. Match-main round 3, reconstructed from the US retail executable. */
void JoystickLoadConfig6Defaults(void)
{
    extern uint32_t gJoyMap[];
    extern void JoystickClearExtraBindings(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BE70");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    int32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[6][i] = sfJbDefaults[gJoyMap[i]];
    JoystickClearExtraBindings(6);
}


/* SF1 unit: claude_main_r1 part 19 of 29 */
/* 0x80034810: JoystickCopyConfig0To1 (retail inventory name). Copies the 16 default joystick bindings (mJoyBtnInfo configuration 0) to configuration 1. Match-main round 2, reconstructed from the US retail executable. */
void JoystickCopyConfig0To1(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        mJoyBtnInfo[1][i] = mJoyBtnInfo[0][i];
}

/* 0x80034870: JoystickCopyConfig0To3 (retail inventory name). Copies the 16 default joystick bindings (mJoyBtnInfo configuration 0) to configuration 3. Match-main round 2, reconstructed from the US retail executable. */
void JoystickCopyConfig0To3(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        mJoyBtnInfo[3][i] = mJoyBtnInfo[0][i];
}

/* 0x800349F8: JoystickCopyConfig0To7 (retail inventory name). Copies the 16 default joystick bindings (mJoyBtnInfo configuration 0) to configuration 7. Match-main round 2, reconstructed from the US retail executable. */
void JoystickCopyConfig0To7(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        mJoyBtnInfo[7][i] = mJoyBtnInfo[0][i];
}


/* SF1 unit: demo_map_matches part 188 of 270 */
/* 0x80034A58: GameSysJoystickInit (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Initialises the joystick controller block at 0x8010BB3C: enables flight controls on first use, marks it initialised, clears D_80115EB4, runs the six joystick sub-initialisers, selects joystick mode 0, points the button table at mJoyBtnInfo, builds the button-index map from gJoyMap, and resets the movement state, stick records, direction tables (D_8010BF48, D_8010BFB8) and deactivation flags. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameSysJoystickInit(void)
{
/* One of the four 60-byte stick records (JoystickUpdateController's SfJpStick). */
typedef struct SfJoyStickView {
    uint8_t pad00[0x2C];
    int32_t a;
    int32_t b;
    int32_t c;
    uint8_t pad38[4];
} SfJoyStickView;

/* Retail walks the three words at record+0x2C with a 60-byte stride, so the
   loop uses a window that starts there; the fourth window still ends inside
   the movement block. */
typedef struct SfJoyStickClearView {
    int32_t a;
    int32_t b;
    int32_t c;
    uint8_t rest[48];
} SfJoyStickClearView;

typedef struct SfJoyMoveView {
    uint8_t walk;
    uint8_t b1;
    uint8_t b2;
    uint8_t pad03;
    int32_t w4;
    int32_t button[9];
    uint8_t pad2C[0x48 - 0x2C];
    int32_t w48;
    void *dirs;
    SfJoyStickView sticks[4];
    void *dirDefaults;
    int32_t w144;
    int32_t w148;
    int32_t w14C;
    int32_t w150;
    int32_t w154;
    int32_t w158;
    uint8_t b15C;
    uint8_t pad15D[3];
    int32_t w160;
    int32_t w164;
    int32_t w168;
} SfJoyMoveView;

typedef struct SfJoyControllerView {
    uint8_t initialized;
    uint8_t pad01[3];
    int32_t mode;
    int32_t prevMode;
    void *btns;
    uint8_t deactivated;
    uint8_t menuDeactivated;
    int16_t h12;
    SfJoyMoveView move;
} SfJoyControllerView;

    extern SfJoyControllerView SfJoyController_8010BB3C;
    extern uint8_t SfJoystickFlightControls;
    extern int32_t D_80115EB4;
    extern int32_t gJoyMap[9];
    extern int32_t D_8010BF48[];
    extern int32_t D_8010BFB8[];
    extern void JoystickLoadConfig0Defaults(void);
    extern void JoystickCopyConfig0To1(void);
    extern void JoystickCopyConfig0To3(void);
    extern void JoystickLoadConfig2Defaults(void);
    extern void JoystickLoadConfig6Defaults(void);
    extern void JoystickCopyConfig0To7(void);
    extern int32_t GameSysJoystickSetMode(int32_t mode);
    SfJoyControllerView *ctl = &SfJoyController_8010BB3C;
    SfJoyMoveView *move;
    SfJoyStickClearView *st;
    int32_t *btn;
    int32_t i;

    if (ctl->initialized == 0) {
#if defined(SF_VERSION_NTSC_J)
        SfJoystickFlightControls = 0; /* Japan stores 0 here */
#else
        SfJoystickFlightControls = 1;
#endif
    }
    ctl->initialized = 1;
    D_80115EB4 = -1;
    JoystickLoadConfig0Defaults();
    JoystickCopyConfig0To1();
    JoystickCopyConfig0To3();
    JoystickLoadConfig2Defaults();
    JoystickLoadConfig6Defaults();
    JoystickCopyConfig0To7();
    GameSysJoystickSetMode(0);
    SfJoyController_8010BB3C.btns = mJoyBtnInfo;
    for (i = 0, btn = ctl->move.button; i < 9; i++) {
        btn[gJoyMap[i]] = i;
    }
    move = &SfJoyController_8010BB3C.move;
    move->walk = 0;
    SfJoyController_8010BB3C.move.w48 = 4055;
    SfJoyController_8010BB3C.move.b1 = 0;
    SfJoyController_8010BB3C.move.b2 = 0;
    SfJoyController_8010BB3C.move.w4 = 0;
    SfJoyController_8010BB3C.move.dirs = D_8010BF48;
    st = (SfJoyStickClearView *)&move->sticks[0].a;
    for (i = 0; i < 4; i++) {
        st[i].a = 0;
        st[i].b = 0;
        st[i].c = 0;
    }
    SfJoyController_8010BB3C.move.dirDefaults = D_8010BFB8;
    SfJoyController_8010BB3C.move.w144 = 0;
    SfJoyController_8010BB3C.move.w148 = 0;
    SfJoyController_8010BB3C.move.w14C = 0;
    SfJoyController_8010BB3C.move.w150 = 0;
    SfJoyController_8010BB3C.move.w154 = 0;
    SfJoyController_8010BB3C.move.w158 = 0;
    SfJoyController_8010BB3C.move.b15C = 0;
    SfJoyController_8010BB3C.deactivated = 0;
    SfJoyController_8010BB3C.menuDeactivated = 0;
    SfJoyController_8010BB3C.move.w160 = 0;
    SfJoyController_8010BB3C.move.w164 = 0;
    SfJoyController_8010BB3C.move.w168 = 0;
    SfJoyController_8010BB3C.h12 = 0;
}
#endif


/* SF1 unit: main_a_retail part 271 of 278 */
/* iJoystickFadeCB: retail 0x80034C00, 40 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x8004F098. The callback pops the previous system state and returns the result of SysHalt(5). */
int32_t iJoystickFadeCB(void)
{
    extern int32_t SysHalt(uint8_t mode);
    SysStatePop();
    return SysHalt(5);
}


/* SF1 unit: claude_main_r9 part 1 of 2 */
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
    extern void JoystickUpdateController(SfGjController *joy, SfGjPad *pad);
    extern void JoystickUpdateWeaponSelect(SfGjController *joy);
    extern void JoystickRequestBindingAction(void);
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
        /* FORCED: offset_arithmetic - the record address is written as index * sizeof(record) + (uint32_t)base so that gcc emits retail's addu operand order (scaled index first). Natural forms &base[i], base + i, i + base, rec = base; rec += i, a pointer-to-array global (&(*base)[i]), an unsigned index and a separate base local all give 524/525 (addu base, index). */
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
    JoystickUpdateController(&SfJoyController_8010BB3C, pad);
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
                    EGSDisplayQueueInterrupt_(JoystickRequestBindingAction, btn->relTicks, &SfJoyController_8010BB3C.btns[i]);
                } else {
                    CASRequestAction_(gobj->id, btn->releaseAction);
                }
            }
            btn->holdCount = 0;
        }
    }
    if (SfJoyController_8010BB3C.mode == 6) {
        JoystickUpdateWeaponSelect(&SfJoyController_8010BB3C);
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


/* SF1 unit: joystick */
#include "sf/recovered.h"

int32_t GameSysJoystickSetMode(int32_t mode)
{
    int32_t previous = sf_joystick_control.mode;
    int32_t index;
    sf_joystick_control.mode = mode;
    sf_joystick_control.bindings = (SfAddress)(uintptr_t)mJoyBtnInfo[mode];
    for (index = 0; index < 16; ++index)
        ((SfJoystickBinding *)(uintptr_t)sf_joystick_control.bindings)[index].state_word = mJoyBtnInfo[previous][index].state_word;
    return previous;
}

int32_t GameSysJoystickGetMode(void)
{
    return sf_joystick_control.mode;
}

#ifndef SF_PROTOTYPE_19981111
void JoystickSetDirectionalInputType(uint32_t index, uint32_t value)
{
    uint32_t base = SF_JOY_DIRECTION_BASE;
    SF_JOY_DIRECTION_WORD(base + 28u * index + 24u) = value;
}
#endif

/* SF1 unit: main_a_retail part 17 of 278 */
/* JoystickDeactivate: retail 0x800354E8, 20 bytes; prototype 0x800360B4 (SIPHON.MAP). */
void JoystickDeactivate(void)
{
    extern uint8_t SfJoystickDeactivated;
    SfJoystickDeactivated = 1;
}


/* SF1 unit: upstream_named_reuse part 15 of 30 */
void JoystickActivate(void)
{
    FUNCTION_MARKER(0x800354FCu, "SCUS_942.40");
    SF_UPSTREAM_W8(SF_UPSTREAM_JOYSTICK_ACTIVATE_STATE_ADDR, 0u);
}

void JoystickDeactivateMenu(sint8 value)
{
    FUNCTION_MARKER(0x8003558Cu, "SCUS_942.40");
    SF_UPSTREAM_W8(SF_UPSTREAM_JOYSTICK_MENU_STATE_ADDR, (uint8)value);
}


/* SF1 unit: upstream_named_reuse part 11 of 30 */
void JoystickDirInputDeactivate(uint32 value, sint8 flag)
{
    FUNCTION_MARKER(0x8003550Cu, "SCUS_942.40");
    SF_UPSTREAM_W32(SF_UPSTREAM_DIR_INPUT_STATE_ADDR, value);
    *SF_DRAFT_PTR(uint8, SF_UPSTREAM_DIR_INPUT_STATE_ADDR + 4u) = (uint8)flag;
}


/* SF1 unit: upstream_named_reuse part 22 of 30 */
sint32 JoystickIsDirInputDeactivated(void)
{
    FUNCTION_MARKER(0x80035524u, "SCUS_942.40");
    int v0;
    v0 = 0;
    if (SF_UPSTREAM_R32(SF_UPSTREAM_DIR_INPUT_STATE_ADDR) ||
        *SF_DRAFT_PTR(uint8, SF_UPSTREAM_DIR_INPUT_STATE_ADDR + 4u) == 1 ||
        SF_UPSTREAM_R32(SF_UPSTREAM_DIR_INPUT_MODE_ADDR) == 5 ||
        SF_UPSTREAM_R32(SF_UPSTREAM_DIR_INPUT_MODE_ADDR) == 7 ||
        *SF_DRAFT_PTR(uint8, SF_UPSTREAM_JOYSTICK_ACTIVATE_STATE_ADDR) == 1)
        v0 = 1;
    return v0;
}


/* SF1 unit: claude_main_r1 part 13 of 29 */
/* 0x8003559C: JoystickGobjIsInPureStrafe (prototype/SIPHON.MAP name already bound at this address). Nonzero when the object is the joystick-controlled one, the joystick control mode is not 5 and word 0x8010BCA0 is 2 or 3. Reconstructed from the US retail executable. */
int32_t JoystickGobjIsInPureStrafe(uint8_t *gobj)
{
    extern int32_t gCASJoystickGobjID;
    extern int32_t SfWord_8010BCA0;

    if (*(int16_t *)(gobj + 2) != gCASJoystickGobjID) {
        return 0;
    }
    if (sf_joystick_control.mode == 5) {
        return 0;
    }
    return (uint32_t)(SfWord_8010BCA0 - 2) < 2;
}


/* SF1 unit: claude_main_r5 part 1 of 17 */
/* Claude match-main round 5 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800355EC: JoystickGobjIsInPureNonRollingStrafe (prototype MAP name JoystickGobjIsInPureNonRollingStrafe, paired by opcode shape; UnfilteredSyphon joystick.c). True when JoystickGobjIsInPureStrafe holds and the CAS state is not 9 (roll). JoystickGobjIsInPureStrafe is declared with the prototype's byte return, as retail masks the result. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t JoystickGobjIsInPureNonRollingStrafe(uint8_t *gobj)
{
    typedef struct SfNrCas {
        uint8_t pad00[8];
        uint8_t active;
    } SfNrCas;
    typedef struct SfNrGobj {
        uint8_t pad00[16];
        SfNrCas *cas;
    } SfNrGobj;
    extern uint8_t JoystickGobjIsInPureStrafe(uint8_t *gobj);

    if (JoystickGobjIsInPureStrafe(gobj) && ((SfNrGobj *)gobj)->cas->active != 9) {
        return 1;
    }
    return 0;
}
#endif


/* SF1 unit: upstream_named_reuse part 2 of 30 */
BOOL JoystickGobjIsInFullRetreat(sint32 a1)
{
    FUNCTION_MARKER(0x80035638u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    sint32 result;
    result = 0;
    if ((uint32)*SF_DRAFT_PTR(__int16, (a1 + 2)) == (*SF_DRAFT_PTR(uint32, SF_REGIONAL_gCASJoystickGobjID_ADDR)))
        return (unsigned int)(*SF_DRAFT_PTR(uint32, SF_UPSTREAM_RETREAT_STATE_ADDR)) >= 2;
    return result;
}


/* SF1 unit: claude_main_r5 part 8 of 17 */
/* 0x8003566C: JoystickGobjIsInFastWalkBack (prototype MAP name JoystickGobjIsInFastWalkBack; UnfilteredSyphon joystick.c). True for the joystick-controlled object in CAS state 1 while JoystickGobjIsInFullRetreat holds; retail drops the prototype's walk-key test. JoystickGobjIsInFullRetreat is called through an alias declared with the prototype's byte return (retail masks the result; the header declares an int). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t JoystickGobjIsInFastWalkBack(uint8_t *gobjPtr)
{
    typedef struct SfJfCas {
        uint8_t pad00[8];
        uint8_t active;
    } SfJfCas;
    typedef struct SfJfGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        SfJfCas *cas;
    } SfJfGobj;
    extern int32_t gCASJoystickGobjID;
    extern uint8_t sfFullRetreat(uint8_t *gobj) __asm__("JoystickGobjIsInFullRetreat");
#define gobj ((SfJfGobj *)gobjPtr)

    if (gobj->id == gCASJoystickGobjID && gobj->cas->active == 1 && sfFullRetreat(gobjPtr)) {
        return 1;
    }
    return 0;
#undef gobj
}
#endif

/* 0x800356CC: JoystickGobjShouldCollideWithEdges (prototype MAP name JoystickGobjShouldCollideWithEdges; UnfilteredSyphon joystick.c; SF2/SF3 twins on claude/sf2- and sf3-match-main). For the joystick-controlled object in CAS states 4/10/12/2 or with CAS flags 0x1000/0x8000: no edge collision while fast-walking back (JoystickGobjIsInFastWalkBack), while movement flag 0x100 is set with vertical velocity above -94662, with flag 0x80000, or in CAS states 9 and 6. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t JoystickGobjShouldCollideWithEdges(uint8_t *gobjPtr)
{
    typedef struct SfJeCas {
        uint32_t flags;
        uint8_t pad04[4];
        uint8_t active;
    } SfJeCas;
    typedef struct SfJeMove {
        uint8_t pad00[36];
        int32_t velY;
        uint8_t pad28[364];
        uint32_t edgeFlags;
    } SfJeMove;
    typedef struct SfJeGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[8];
        SfJeMove *move;
        SfJeCas *cas;
    } SfJeGobj;
    extern int32_t gCASJoystickGobjID;
    extern uint8_t JoystickGobjIsInFastWalkBack(uint8_t *gobj);
#define gobj ((SfJeGobj *)gobjPtr)
    SfJeMove *move;
    uint8_t state;
    uint32_t flags;

    if (gobj->id != gCASJoystickGobjID) {
        return 0;
    }
    state = gobj->cas->active;
    if (state != 4 && !(gobj->cas->flags & 0x1000) && state != 10 && !(gobj->cas->flags & 0x8000) &&
        state != 12 && state != 2) {
        return 0;
    }
    if (JoystickGobjIsInFastWalkBack(gobjPtr)) {
        return 0;
    }
    move = gobj->move;
    flags = move->edgeFlags;
    if ((flags & 0x100) && move->velY > -94662) {
        return 0;
    }
    if (flags & 0x80000) {
        return 0;
    }
    state = gobj->cas->active;
    if (state == 9 || state == 6) {
        return 0;
    }
    return 1;
#undef gobj
}
#endif

/* 0x800357CC: JoystickUpdateButtonPair (prototype static function at 0x8003642C, UnfilteredSyphon joystick.c func_8003642C, paired by content). Updates a two-button input: samples both bits of the pad bit array (address may be unaligned) while SfWeaponSelectHoldCount is negative, otherwise clears them, and sets the state to 1 (first pressed), 2 (second pressed) or 0. The bit test is the prototype's JoyTestBit inline, written as a statement-expression macro. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void JoystickUpdateButtonPair(uint8_t *inputPtr, uint32_t *pad)
{
    typedef struct SfJiInput {
        uint8_t pad00[21];
        uint8_t down0;
        uint8_t down1;
        uint8_t pad17;
        int32_t state;
        uint8_t pad1c[12];
        int32_t bit1;
        int32_t bit0;
    } SfJiInput;
    extern int32_t SfWeaponSelectHoldCount;
#define input ((SfJiInput *)inputPtr)
#define JoyTestBit(bitsArg, nArg) ({ \
        uint8_t *bits_ = (bitsArg); \
        int32_t n_ = (nArg); \
        uint32_t misalign_ = (uint32_t)bits_ & 3; \
        int32_t word_; \
        int32_t bit_; \
        if (misalign_ != 0) { \
            n_ += misalign_ * 8; \
            bits_ = (uint8_t *)((uint32_t)bits_ & ~3); \
        } \
        word_ = n_ >> 5; \
        bit_ = 1 << (n_ & 0x1F); \
        (((uint32_t *)bits_)[word_] & bit_) != 0; \
    })
    uint8_t *bits;
    uint8_t was0;
    uint8_t was1;

    bits = (uint8_t *)(pad + 1);
    was0 = input->down0;
    was1 = input->down1;
    if (SfWeaponSelectHoldCount < 0) {
        input->down0 = JoyTestBit(bits, input->bit0);
        input->down1 = JoyTestBit(bits, input->bit1);
    } else {
        input->down0 = 0;
        input->down1 = 0;
    }
    if (input->down0) {
        if (input->down1 && was0) {
            if (!was1) {
                input->state = 2;
            }
        } else {
            input->state = 1;
        }
    } else if (input->down1) {
        input->state = 2;
    } else {
        input->state = 0;
    }
#undef input
#undef JoyTestBit
}
#endif


/* SF1 unit: demo_map_matches part 139 of 270 */
/* 0x800358DC: JoystickStickToDirection (authored name; the prototype counterpart func_80036520 (joystick.c) is unnamed in the prototype SIPHON.MAP). Converts a stick vector to an XZ direction: analog input gets a dead zone below 56, normalisation at 127 and linear scaling in between; digital input yields 8-way unit components (2896 on diagonals, 4096 otherwise). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void JoystickStickToDirection(void *stick, uint8_t analog, void *direction)
{
    extern void sfJsModulus(SfTransformVector4 *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    extern void sfJsNormal(SfTransformVector4 *in, SfTransformVector4 *out) __asm__("GTEMath_VectorNormal");
    SfTransformVector4 *in = stick;
    SfTransformVector4 *out = direction;
    int32_t len;

    if (analog) {
        *out = *in;
        out->y = 0;
        sfJsModulus(out, &len);
        if (len < 56) {
            out->x = 0;
            out->y = 0;
            out->z = 0;
        } else if (len >= 127) {
            sfJsNormal(out, out);
        } else {
            out->x = (out->x << 12) * (len - 55);
            out->y = (out->y << 12) * (len - 55);
            out->z = (out->z << 12) * (len - 55);
            out->x = out->x / (len * 72);
            out->y = out->y / (len * 72);
            out->z = out->z / (len * 72);
        }
        return;
    }
    out->y = 0;
    if (in->x != 0 && in->z != 0) {
        out->x = in->x > 0 ? 2896 : in->x < 0 ? -2896 : 0;
        out->z = in->z > 0 ? 2896 : in->z < 0 ? -2896 : 0;
    } else {
        out->x = in->x > 0 ? 4096 : in->x < 0 ? -4096 : 0;
        out->z = in->z > 0 ? 4096 : in->z < 0 ? -4096 : 0;
    }
}
#endif


/* SF1 unit: demo_map_matches part 86 of 270 */
/* 0x80035B24: JoystickUpdateDirSlots (authored name; counterpart unnamed in both MAPs). Per-tick update of a four-slot input record (28-byte slots at +96): re-tests the pending flag at +368 against the three slot words, clears all slot words and the word at +24 when JoystickIsDirInputDeactivated reports directional input deactivated, and counts the timer at +364 down to zero. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void JoystickUpdateDirSlots(uint8_t *obj)
{
    typedef struct Slot {
        int32_t pad0[2];
        int32_t a;
        int32_t b;
        int32_t c;
        int32_t pad1[2];
    } Slot;
    extern int32_t JoystickIsDirInputDeactivated(void);
    Slot *slots = *(Slot **)(obj + 96);
    
    int32_t i;

    if (obj[368] == 1) {
        obj[368] = 0;
        for (i = 0; i < 4; i++) {
            if (slots[i].a || slots[i].b || slots[i].c) {
                obj[368] = 1;
                break;
            }
        }
    }
    if ((uint8_t)JoystickIsDirInputDeactivated()) {
        for (i = 0; i < 4; i++) {
            slots[i].a = 0;
            slots[i].b = 0;
            slots[i].c = 0;
        }
        *(int32_t *)(obj + 24) = 0;
    }
    if (*(int32_t *)(obj + 364) > 0) {
        *(int32_t *)(obj + 364) -= 1;
    }
}
#endif


/* SF1 unit: demo_map_matches part 111 of 270 */
/* 0x80035C04: JoystickReloadDirDefaults (authored name; counterpart is an unnamed static joystick helper in the prototype (UnfilteredSyphon joystick.c func_80036848)). Reloads the four joystick direction slots from the default set selected by the camera mode (GameCameraGetMode): each slot's two words are refreshed from the defaults unless bit 5 of the word is set. The bit test is the prototype's JoyTestBit inline, written as a statement-expression macro. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void JoystickReloadDirDefaults(uint8_t *joyPtr)
{
    typedef struct { int32_t keep0; int32_t keep1; int32_t pad08[4]; int32_t type; } SfJoyDirSlot;
    typedef struct { int32_t value0; int32_t value1; } SfJoyDirDefault;
    typedef struct { uint8_t pad00[24]; int32_t altSet; uint8_t pad1c[68]; SfJoyDirSlot *dirs; uint8_t pad64[240]; SfJoyDirDefault *defaults; } SfJoyDirOwner;
    SfJoyDirOwner *joy = (SfJoyDirOwner *)joyPtr;
#define JoyTestBit(bitsArg, nArg) ({ \
        uint8_t *bits_ = (bitsArg); \
        int32_t n_ = (nArg); \
        uint32_t misalign_ = (uint32_t)bits_ & 3; \
        int32_t word_; \
        int32_t bit_; \
        if (misalign_ != 0) { \
            n_ += misalign_ * 8; \
            bits_ = (uint8_t *)((uint32_t)bits_ & ~3); \
        } \
        word_ = n_ >> 5; \
        bit_ = 1 << (n_ & 0x1F); \
        (((uint32_t *)bits_)[word_] & bit_) != 0; \
    })
    SfJoyDirSlot *dirs = joy->dirs;
    SfJoyDirDefault *defaults;
    SfJoyDirDefault *def;
    int32_t set;
    int32_t i;

    switch (GameCameraGetMode()) {
    case 6:
    case 7:
    case 8:
    case 9:
        set = 4;
        break;
    case 2:
        set = 3;
        break;
    case 1:
    case 4:
        set = 2;
        break;
    default:
        set = joy->altSet != 0;
        break;
    }
    defaults = joy->defaults + set * 4;
    for (i = 0; i < 4; i++) {
        def = &defaults[dirs[i].type];
        if (!JoyTestBit((uint8_t *)&dirs[i].keep0, 5)) {
            dirs[i].keep0 = def->value0;
        }
        if (!JoyTestBit((uint8_t *)&dirs[i].keep1, 5)) {
            dirs[i].keep1 = def->value1;
        }
    }
#undef JoyTestBit
}
#endif


/* SF1 unit: claude_main_r18_forced part 6 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x80035D58: update joystick mode. FORCED: offset_arithmetic and a
 * shaping_local hold the object record address across the empty asm_barrier.
 * Retail clears bit 5 on the stack copies but tests the original buttons. */
void JoystickUpdateInputState(void *arg)
{
    typedef struct SfJmMode { uint8_t pad00[8]; uint8_t mode; } SfJmMode;
    typedef struct SfJmGobj { uint8_t pad00[16]; SfJmMode *cas; } SfJmGobj;
    typedef struct SfJmInfo { uint8_t pad00[52]; SfJmGobj *runtime; uint8_t pad38[20]; } SfJmInfo;
    typedef struct SfJmJoy { uint8_t pad00[24]; int32_t requested; uint8_t pad1C[324]; int32_t prevState; int32_t state; } SfJmJoy;
    typedef struct SfJmButtons { uint32_t held; uint32_t pressed; } SfJmButtons;
    typedef struct SfJmDir { SfJmButtons buttons; int32_t x, y, z; uint8_t pad14[8]; } SfJmDir;
    extern int32_t gCASJoystickGobjID;
    extern SfJmInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    SfJmGobj *gobj;
    SfJmDir *dir;
    uint8_t active;
    int32_t i;
    uintptr_t info;
    SfJmJoy *joy = arg;

    dir = (SfJmDir *)(uintptr_t)SF_JOY_DIRECTION_BASE;
    active = 0;
    info = gCASJoystickGobjID * sizeof(SfJmInfo) + (uintptr_t)gameObjectsInfo_;
    __asm__("" : : "r"(info) : "memory");
    gobj = ((SfJmInfo *)info)->runtime;
    joy->prevState = joy->state;
    if (gobj->cas->mode == 8) {
        joy->state = 0;
        return;
    }
    for (i = 0; i < 4; i++) {
        uint32_t held = dir[i].buttons.held;
        uint32_t pressed = dir[i].buttons.pressed;
        SfJmButtons buttons;

        buttons.held = held;
        buttons.pressed = pressed;
        SF_BIT_ARRAY_CLEAR(&buttons.held, 5);
        SF_BIT_ARRAY_CLEAR(&buttons.pressed, 5);
        if (i != 3 && (held != 0 || pressed != 0) && (dir[i].x != 0 || dir[i].y != 0 || dir[i].z != 0)) {
            active = 1;
            break;
        }
    }
    if (joy->requested != 0) {
        if (active) {
            joy->state = 1;
        } else if (joy->requested == 2) {
            joy->state = 2;
        } else {
            joy->state = 3;
        }
        return;
    }
    if (!active && (uint32_t)(gobj->cas->mode - 1) < 2 && ((uint32_t)joy->state - 2u) < 2) {
        return;
    }
    joy->state = 0;
}
#endif


/* SF1 unit: counterpart_matches part 1 of 128 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#pragma warning(disable: 4146) /* frame axis components are negated as words */
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#pragma warning(disable: 4701) /* box-face hit points are only read after the face test assigns them */
#pragma warning(disable: 4703) /* hot-box node-type switches have no default case, as compiled */
#endif
#if defined(__GNUC__) && __GNUC__ >= 5 && !defined(__clang__)
/* Hot-box node-type switches have no default case, as compiled. */
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif

/* Retail routines with a prototype counterpart, reconstructed independently
   from the US retail executable. Names come from address-order alignment with
   the SCUS-94362 demo SIPHON.MAP (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c)
   where neighbouring routines and sizes agree; other slots keep sub_ names. */

/* 0x80035F44: clears the camera shake magnitude word. */
void sub_80035F44(uint8_t *camera)
{
    *(int32_t *)(camera + 0x168) = 0;
}


/* SF1 unit: demo_map_matches part 142 of 270 */
/* 0x80035F4C: JoystickTransformCameraVector (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_800369AC (joystick.c) is unnamed in the prototype SIPHON.MAP). Joystick local/world vector transform: builds a yaw-only basis from the camera frame matrix (choosing the X or Z axis by tilt) and transforms a vector from camera-local to world space or back, returning zero for a zero XZ input. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void JoystickTransformCameraVector(SfTransformVector4 *local, SfTransformVector4 *world, uint8_t toWorld)
{
    typedef struct SfJsMatrix { int16_t m[3][3]; int32_t t[3]; } SfJsMatrix;
    typedef struct SfJsDisplay { SfJsMatrix *frame; } SfJsDisplay;
    typedef struct SfJsCamera { SfJsDisplay *display; } SfJsCamera;
    extern SfJsCamera *sfJsCamera __asm__("gCamera");
    SfGteVector x;
    SfGteVector y;
    SfGteVector z;
    SfJsMatrix m;
    int32_t *px;
    int32_t *pz;

    if (toWorld == 1 && local->x == 0 && local->z == 0) {
        world->x = 0;
        world->y = 0;
        world->z = 0;
        return;
    }
    if (toWorld == 0 && world->x == 0 && world->z == 0) {
        local->x = 0;
        local->y = 0;
        local->z = 0;
        return;
    }
    m.m[0][0] = sfJsCamera->display->frame->m[0][0];
    m.m[0][1] = -sfJsCamera->display->frame->m[0][1];
    m.m[0][2] = sfJsCamera->display->frame->m[0][2];
    m.m[1][0] = -sfJsCamera->display->frame->m[1][0];
    m.m[1][1] = sfJsCamera->display->frame->m[1][1];
    m.m[1][2] = -sfJsCamera->display->frame->m[1][2];
    m.m[2][0] = sfJsCamera->display->frame->m[2][0];
    m.m[2][1] = -sfJsCamera->display->frame->m[2][1];
    m.m[2][2] = sfJsCamera->display->frame->m[2][2];
    x.vx = m.m[0][0];
    x.vy = m.m[1][0];
    x.vz = m.m[2][0];
    y.vx = m.m[0][1];
    y.vy = m.m[1][1];
    y.vz = m.m[2][1];
    z.vx = m.m[0][2];
    z.vy = m.m[1][2];
    z.vz = m.m[2][2];
    if ((x.vy < 0 ? -x.vy : x.vy) >= 0xB50) {
        x.vx = z.vz;
        z.vy = 0;
        x.vy = 0;
        x.vz = -z.vx;
    } else {
        x.vy = 0;
        z.vx = -x.vz;
        z.vy = 0;
        z.vz = x.vx;
    }
    if (toWorld == 1) {
        px = &x.vx;
        px[0] = EGSMathFIXMul(x.vx, local->x);
        px[1] = EGSMathFIXMul(x.vy, local->x);
        px[2] = EGSMathFIXMul(x.vz, local->x);
        pz = &z.vx;
        pz[0] = EGSMathFIXMul(z.vx, local->z);
        pz[1] = EGSMathFIXMul(z.vy, local->z);
        pz[2] = EGSMathFIXMul(z.vz, local->z);
        world->x = x.vx + z.vx;
        world->y = x.vy + z.vy;
        world->z = x.vz + z.vz;
    } else {
        local->x = EGSMathFIXMul(world->x, x.vx) + EGSMathFIXMul(world->y, x.vy)
                   + EGSMathFIXMul(world->z, x.vz);
        local->y = 0;
        local->z = EGSMathFIXMul(world->x, z.vx) + EGSMathFIXMul(world->y, z.vy)
                   + EGSMathFIXMul(world->z, z.vz);
    }
}
#endif


/* SF1 unit: demo_map_matches part 178 of 270 */
/* 0x800362C4: JoystickUpdateMovement (prototype counterpart func_80036D24 (joystick.c), unnamed in both MAPs). Joystick movement step for the CAS joystick object: inlines the next-angle step (rounded rotation deltas added to the current rotation, wrapped to +/-2048) and the angle-to-matrix conversion to get the facing vector; with direction input disabled registers a zero movement of type 5. Otherwise maps the stick vector to world space through JoystickTransformCameraVector, handles the look modes (3, or 4 without input) by zeroing movement for types 5, 8 and 9 or steering from the animation frame, and then picks movement type 5, 6 or 7 from camera mode 8, the collision mode, the CAS action, the facing dot product, the first-person camera window and the aim-state transitions, demoting to 5 on edge flag 8. Registers the movement, requests CAS action 4, stores speed and input and updates the run counter. Returns 1, or 0 without a runtime object, movement or controller. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t JoystickUpdateMovement(void *joyArg)
{
    typedef struct SfJtVec { int32_t x, y, z, w; } SfJtVec;
    typedef struct SfJtRot { int16_t x, y, z, w; } SfJtRot;
    typedef struct SfJtStick { uint8_t pad0[8]; int32_t word8; uint8_t pad12[4]; SfJtVec unit; int32_t len; } SfJtStick;
    typedef struct SfJtJoy { uint8_t pad0[100]; SfJtStick stick; uint8_t pad136[208]; uint32_t prevAim; uint32_t aim; uint8_t pad352[4]; int32_t lookLock; int32_t mode; uint8_t pad364[16]; int32_t runTicks; } SfJtJoy;
    typedef struct SfJtCtl { uint8_t pad0[8]; SfJtVec input; uint8_t pad24[16]; int32_t speed; uint8_t pad44[16]; int32_t type; } SfJtCtl;
    typedef struct SfJtColl { int32_t mode; } SfJtColl;
    typedef struct SfJtMove { uint8_t pad0[192]; SfJtVec rot; SfJtVec rotStep; uint8_t pad224[180]; uint32_t edge; SfJtCtl *ctl; uint8_t pad412[4]; SfJtColl *coll; } SfJtMove;
    typedef struct SfJtFrame { uint8_t pad0[12]; SfGteMatrix *mat; } SfJtFrame;
    typedef struct SfJtCas { uint32_t flags; uint8_t pad4[4]; uint8_t active; } SfJtCas;
    typedef struct SfJtObj { int16_t pad0; int16_t id; uint8_t pad4[4]; SfJtFrame *anim; SfJtMove *move; SfJtCas *cas; } SfJtObj;
    typedef struct SfJtInfo { uint8_t pad0[52]; SfJtObj *runtime; uint8_t pad56[20]; } SfJtInfo;
    extern SfJtInfo *sfJtInfos __asm__("gameObjectsInfo");
    extern int32_t gCASJoystickGobjID;
    extern const SfJtVec sfJtZero __asm__("SfJoyZeroVector");
    extern void sfJtRotMatrixYXZ(SfJtRot *r, SfGteMatrix *m) __asm__("RotMatrixYXZ");
    extern uint8_t sfJtCamMode(int32_t mode) __asm__("GameCameraCheckMode");
    extern uint8_t sfJtNoDir(void) __asm__("JoystickIsDirInputDeactivated");
    extern int32_t sfJtRegister(SfJtObj *gobj, SfJtVec *world, int32_t type) __asm__("MovementGobjRegisterCharacterMovement");
    extern void JoystickTransformCameraVector(SfJtVec *in, SfJtVec *out, int32_t mode);
#define joy ((SfJtJoy *)joyArg)
#define SF_FIX_INT(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
#define SF_WRAP(a) if ((a) > 2048) (a) -= 4096; else if ((a) < -2048) (a) += 4096
    SfJtVec world = sfJtZero;
    SfJtObj *gobj = sfJtInfos[gCASJoystickGobjID].runtime;
    SfJtStick *stick = &joy->stick;
    SfJtCtl *ctl;
    int32_t type;
    SfJtVec fwd;
    SfJtVec local;
    SfJtVec angle;
    int32_t speed;
    int32_t kind;
    uint8_t fps;
    uint8_t behind;
    int32_t dot;
    inline void dot3(SfJtVec *a, SfJtVec *b, int32_t *out)
    {
        *out = EGSMathFIXMul(a->x, b->x) + EGSMathFIXMul(a->y, b->y) + EGSMathFIXMul(a->z, b->z);
    }

    if (gobj == 0 || gobj->move == 0 || gobj->move->ctl == 0) {
        return 0;
    }
    ctl = gobj->move->ctl;
    type = ctl->type;
    {
        SfJtVec d;

        d.x = SF_FIX_INT(gobj->move->rotStep.x);
        d.y = SF_FIX_INT(gobj->move->rotStep.y);
        d.z = SF_FIX_INT(gobj->move->rotStep.z);
        angle.x = gobj->move->rot.x + d.x;
        SF_WRAP(angle.x);
        angle.y = gobj->move->rot.y + d.y;
        SF_WRAP(angle.y);
        angle.z = gobj->move->rot.z + d.z;
        SF_WRAP(angle.z);
    }
    {
        SfJtRot r;
        SfGteMatrix m;

        r.x = -angle.x;
        r.y = angle.y;
        r.z = -angle.z;
        sfJtRotMatrixYXZ(&r, &m);
        m.m[0][1] = -m.m[0][1];
        m.m[1][0] = -m.m[1][0];
        m.m[1][2] = -m.m[1][2];
        m.m[2][1] = -m.m[2][1];
        fwd.x = m.m[0][2];
        fwd.y = m.m[1][2];
        fwd.z = m.m[2][2];
    }
    fps = sfJtCamMode(0);
    if (sfJtNoDir()) {
        world.x = 0;
        world.y = 0;
        world.z = 0;
        sfJtRegister(gobj, &world, 5);
        local.x = 0;
        local.y = 0;
        local.z = 0;
        ctl->input = local;
        CASRequestAction(gobj->id, 4);
        return 1;
    }
    local = stick->unit;
    if (stick->unit.x != 0 || stick->unit.y != 0 || stick->unit.z != 0) {
        JoystickTransformCameraVector(&stick->unit, &world, 1);
        speed = stick->len;
    } else {
        speed = 0;
        world.x = 0;
        world.y = 0;
        world.z = 0;
    }
    if (joy->mode == 3 || (joy->mode == 4 && local.x == 0 && local.y == 0 && local.z == 0)) {
        if (type == 5 || type == 8 || type == 9) {
            speed = 0;
            world.x = 0;
            world.y = 0;
            world.z = 0;
            local.x = 0;
            local.y = 0;
            local.z = 0;
        } else {
            speed = 0x1000;
            world.x = gobj->anim->mat->m[0][2];
            world.y = gobj->anim->mat->m[1][2];
            world.z = gobj->anim->mat->m[2][2];
            world.y = -world.y;
            JoystickTransformCameraVector(&local, &world, 0);
        }
        kind = type;
    } else if (sfJtCamMode(8)) {
        kind = 5;
    } else if (gobj->move->coll->mode == 1 && gobj->cas->active != 8) {
        kind = 5;
    } else if (!(gobj->cas->active == 4 || gobj->cas->active == 10 || gobj->cas->active == 12) &&
               (world.x != 0 || world.y != 0 || world.z != 0)) {
        if (gobj->cas->active == 8) {
            if ((local.z >= 0 ? local.z : -local.z) < 0xF0A) {
                kind = 6;
            } else {
                kind = 5;
            }
        } else if (!(gobj->cas->active == 1 || gobj->cas->active == 2 || gobj->cas->active == 9)) {
            kind = 5;
        } else {
            dot3(&fwd, &world, &dot);
            if (joy->aim >= 2) {
                dot = -dot;
            }
            behind = dot < 0xDDC;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
            /* PAL: a locked look also stops when behind with a negative stick word 8. */
#define SF_JT_STOP (!fps ? behind : joy->lookLock == 0 ? (local.z >= -0xA49 && local.z <= 0xA49) : (behind && stick->word8 < 0))
#else
#define SF_JT_STOP (fps ? (joy->lookLock == 0 && local.z >= -0xA49 && local.z <= 0xA49) : behind)
#endif
            if ((type == 5 || type == 8 || type == 9) &&
                SF_JT_STOP) {
                kind = 5;
            } else if (joy->prevAim >= 2 && joy->aim < 2) {
                kind = 5;
            } else if (joy->prevAim < 2 && joy->aim >= 2) {
                kind = 5;
            } else if (joy->aim >= 2) {
                kind = 6;
            } else {
                kind = 7;
            }
        }
    } else {
        kind = 5;
    }
    if ((kind == 6 && joy->aim < 2) || (kind == 7 && (gobj->cas->active == 2 || (gobj->cas->flags & 0x100000)))) {
        if (gobj->move->edge & 8) {
            kind = 5;
        }
    }
    sfJtRegister(gobj, &world, kind);
    CASRequestAction(gobj->id, 4);
    ctl->speed = speed;
    ctl->input = local;
    if (kind == 7) {
        joy->runTicks = 10;
    } else if (joy->runTicks > 0) {
        joy->runTicks--;
    } else {
        joy->runTicks = 0;
    }
    return 1;
#undef SF_JT_STOP
#undef SF_WRAP
#undef SF_FIX_INT
#undef joy
}
#endif


/* SF1 unit: demo_map_matches part 265 of 270 */
#ifdef SF_PS1_MATCHING
/* 0x80036A1C, joystick look and camera update. US retail reconstruction
 * from the team's input draft and the permitted MrSapps/UnfilteredSyphon
 * 76bbd940 joystick.c (iJoyLookStick and JoyBitMask). See docs/UPSTREAM.md.
 * FORCED: shaping_local for the shared vector slots, address-taken projections,
 * speed spill and folded state test. block_barrier separates the first two
 * mode flags. offset_arithmetic uses the retail stick and camera access views.
 * spelled_arithmetic keeps signed fixed-point truncation and wrap explicit. */
int32_t JoystickUpdateLook(void *controller)
{
    typedef struct {
        int32_t word[4];
    } JoyVec;
    uint32_t entry_camera, counter_word, mode_word;
    uint32_t actor;
    uint32_t move, look;
    uint8_t still;
    uint8_t firstPerson;
    uint8_t behind;
    int zoomOut;
    int minZoom;
    int zoomIn;
    int maxZoom;
    uint32_t sniper;
    uint32_t zoomCamera;
    int ticks;
    int32_t *override;
    int eyeZ;
    int strafe;
    int rightTicks;
    int leftTicks;
    uint32_t panCamera;
    uint32_t maskCamera;
    int maxSpeed;
    uint32_t motionState;
    int action;
    int flags;
    int unitX;
    uint32_t turnState;
    int turnAction;
    int turnFlags;
    int unitZ;
    int moveX;
    int fov;
    uint32_t fovCamera;
    int forwardX;
    int forwardY;
    int sideX;
    int sideY;
    int limit;
    int adjusted;
    int lateral;
    /* Only X, Y and Z are fields. CameraAccessMoveInfo(3, 6, 1) consumes
     * three words through CameraMoveAddAngle, with X and Y enabled here.
     * The 16-byte PS1 copy includes padding, never a fourth input. */
    typedef struct {
        int32_t axis[3];
        unsigned : 32;
    } CameraPacket;
    typedef char JoyPacketIs16Bytes[(sizeof(CameraPacket) == 16) ? 1 : -1];
    CameraPacket packet;
#define cam packet.axis
    SfOffset4 axes;
    uint8_t *pad[2];
    union {
        JoyVec vector;
        SfOffset4 bits;
    } basis;
#define basis_vector basis.vector

    /* Zoom and the later line-of-sight and motion vectors occupy
     * overlapping stack slots with disjoint lifetimes. */
    union {
        JoyVec sniper;
        struct {
            int32_t reserved[2];
            int32_t target[4];
            JoyVec cur;
        } motion;
    } statevec;
#define zoom statevec.sniper
#define los statevec.motion.target
#define motion_vector statevec.motion.cur
    /* The compiler spills the scaled speed at offset 116. */
    struct {
        int hole, speed;
    } timing;
#define speed timing.speed
    {
        JoyVec rate;
        int32_t side[4];
        int along;
        int across;
#define r_u8(addr) (*(uint8_t *)(addr))
#define w_u8(addr, v) (r_u8(addr) = (v))
#define r_u32(addr) (*(uint32_t *)(addr))
#define w_u32(addr, v) (r_u32(addr) = (v))
        auto inline int32_t JoySpeedUnits(int32_t scale);
        inline int32_t JoySpeedUnits(int32_t scale)
        {
            int32_t product = (int32_t)((uint32_t)scale << 2);
            if (product < 0)
                return (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)product) >> 12));
            return product >> 12;
        }

        auto inline void JoyStoreVector(uint32_t camera, uint32_t offset, const SfOffset4 *values);
        inline void JoyStoreVector(uint32_t camera, uint32_t offset, const SfOffset4 *values)
        {
            *(SfOffset4 *)(camera + offset) = *values;
        }

        auto inline int32_t JoyDirection(uint32_t object, uint8_t reverse);
        inline int32_t JoyDirection(uint32_t object, uint8_t reverse)
        {
            int32_t x, z;
            if (reverse) {
                z = (int32_t)r_u32(object + 24u);
                x = (int32_t)r_u32(object + 16u);
                z = (int32_t)(0u - (uint32_t)z);
            } else {
                x = (int32_t)r_u32(object + 16u);
                z = (int32_t)r_u32(object + 24u);
            }
            return (int32_t)sf_math_arctan_provider(x, z);
        }

        extern int32_t gCASJoystickGobjID;
        extern const SfOffset4 D_80011440, SfJoyZeroVector, D_80011460, D_80011470, D_80011480;
        extern void InterfaceSetSniperDoodads(int32_t, int32_t, int32_t);
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
#define JOY_DEAD_ZONE 227
#define JOY_DEAD_ZONE_RANGE 4096
#else
#define JOY_DEAD_ZONE 284
#define JOY_DEAD_ZONE_RANGE 2960
#endif
#define JOY_ANGLE(r) ((int32_t)((r) ? 0u - JoyDirection(look, 1) : (uint32_t)JoyDirection(look, 0)))
#define JOY_ABS(x) ((x) >= 0 ? (x) : (int32_t)(0u - (uint32_t)(x)))
#define JOY_SCALE(a, b, k)                                                                                        \
    ((uint32_t)((int32_t)((uint32_t)JoySpeedUnits(speed) * ((uint32_t)JOY_ABS(JOY_ANGLE(a)) - (uint32_t)(b))) /   \
                (k))                                                                                              \
     << 12)

        auto inline int32_t JoyStillAndTurn(SfJpGobj * actor);
        inline int32_t JoyStillAndTurn(SfJpGobj * actor)
        {
            int8_t still = 0;
            if (SfJpTurnIsStill(actor) && SfJpCasIsStill(actor))
                still = 1;
            return still;
        }

        auto inline uint32_t JoyBitMask(uint8_t * bits, int32_t idx);
        inline uint32_t JoyBitMask(uint8_t * bits, int32_t idx)
        {
            uint32_t misalign = (uint32_t)bits & 3u;
            int32_t word;
            uint32_t bit;
            if (misalign != 0) {
                idx = (int32_t)((uint32_t)idx + misalign * 8u);
                bits = (uint8_t *)((uint32_t)bits & ~3u);
            }
            word = idx >> 5;
            bit = 1u << (idx & 31);
            return r_u32((uint32_t)bits + (uint32_t)word * 4u) & bit;
        }

        (void)&along;
        (void)&across;
        /* The two 60-byte stick records begin at offsets 160 and 220. */
        move = (uint32_t)controller + 160u;
        actor = r_u32((uint32_t)&gameObjectsInfo[gCASJoystickGobjID] + 52u);
        axes = SfJoyZeroVector;
        look = (uint32_t)controller + 220u;
        still = JoyStillAndTurn((SfJpGobj *)actor);
        /* Keep the still result ahead of the first camera-mode test. */
        do {
        } while (0);
        firstPerson = 0;
        if ((uint8_t)GameCameraCheckMode(6) || (uint8_t)GameCameraCheckMode(7) ||
            (uint8_t)GameCameraCheckMode(8) || (uint8_t)GameCameraCheckMode(9))
            firstPerson = 1;
        behind = (uint8_t)GameCameraCheckMode(0);
        /* Update zoom and pass the camera angles and FOV to the HUD. */
        if (gSniperMode - 2u < 2u) {
            EGSDeviceControllerRead(pad, 0);
            if (JoyBitMask(pad[0] + 4u, (int32_t)r_u32((uint32_t)controller + 32u))) {
                zoomOut = (int32_t)r_u32((uint32_t)controller + 372u);
                minZoom = (int32_t)((uint32_t)zoomOut - 45u);
                if (zoomOut <= 0) {
                    if (minZoom < -45)
                        minZoom = -45;
                    w_u32((uint32_t)controller + 372u, (uint32_t)minZoom);
                    goto apply_zoom;
                }
            } else {
                if (JoyBitMask(pad[0] + 4u, (int32_t)r_u32((uint32_t)controller + 48u))) {
                    zoomIn = (int32_t)r_u32((uint32_t)controller + 372u);
                    if (zoomIn >= 0) {
                        maxZoom = 45;
                        if ((int32_t)((uint32_t)zoomIn + 45u) < 46)
                            maxZoom = (int32_t)((uint32_t)zoomIn + 45u);
                        w_u32((uint32_t)controller + 372u, (uint32_t)maxZoom);
                        goto apply_zoom;
                    }
                }
            }
            w_u32((uint32_t)controller + 372u, 0u);
        apply_zoom:
            entry_camera = (uint32_t)SniperGetCam();
            counter_word = r_u32((uint32_t)controller + 372u);
            w_u32(entry_camera + 3356u, counter_word);
            entry_camera = (uint32_t)SniperGetCam();
            w_u8(entry_camera + 3392u, 1u);
            sniper = (uint32_t)SniperGetCam();
            CameraAccessMoveInfo((SfCamera *)sniper, 3, 8, 1);
            CameraAccessFrameInfo((uint8_t *)gCamera, 0, 0, 4);
            basis_vector = *(const JoyVec *)((uint32_t)gCamera + 3356u);
            zoomCamera = (uint32_t)SniperGetCam();
            if (!r_u32(zoomCamera + 3028u))
                zoom.word[0] = (int32_t)r_u32(zoomCamera + 3036u);
            else
                zoom = *(const JoyVec *)(zoomCamera + 3036u);
            InterfaceSetSniperDoodads(basis_vector.word[0], basis_vector.word[1], zoom.word[0]);
        } else
            w_u32((uint32_t)controller + 372u, 0u);

        /* A sustained pan substitutes the camera X/Z for the actor test point. */
        if ((uint8_t)GameCameraCheckMode(6) || (uint8_t)GameCameraCheckMode(7) ||
            (uint8_t)GameCameraCheckMode(8)) {
            basis.bits = SfJoyZeroVector;
            ticks = (int32_t)r_u32((uint32_t)controller + 376u);
            if (ticks < 0)
                ticks = (int32_t)(0u - (uint32_t)ticks);
            override = 0;
            if ((unsigned int)ticks >= 0x14) {
                LOSGetGobjLOSTestPoint((void *)actor, los);
                motion_vector.word[0] = (int32_t)r_u32(r_u32(r_u32((uint32_t)gCamera)) + 20u);
                motion_vector.word[1] = (int32_t)r_u32(r_u32(r_u32((uint32_t)gCamera)) + 24u);
                override = los;
                eyeZ = (int32_t)r_u32(r_u32(r_u32((uint32_t)gCamera)) + 28u);
                motion_vector.word[1] = (int32_t)(0u - (uint32_t)motion_vector.word[1]);
                los[0] = motion_vector.word[0];
                motion_vector.word[2] = eyeZ;
                los[2] = eyeZ;
            }
            LOSOverride(override);
            strafe = (int32_t)r_u32((uint32_t)controller + 24u);
            if (strafe == 1) {
                basis_vector.word[0] = 128;
                rightTicks = (int32_t)r_u32((uint32_t)controller + 376u);
                if (rightTicks <= 0)
                    w_u32((uint32_t)controller + 376u, 1u);
                else if (rightTicks < 20)
                    w_u32((uint32_t)controller + 376u, (uint32_t)rightTicks + 1u);
            } else if (strafe == 2) {
                basis_vector.word[0] = -128;
                leftTicks = (int32_t)r_u32((uint32_t)controller + 376u);
                if (leftTicks >= 0)
                    w_u32((uint32_t)controller + 376u, 0xFFFFFFFFu);
                else if (leftTicks >= -19)
                    w_u32((uint32_t)controller + 376u, (uint32_t)leftTicks - 1u);
            } else {
                basis_vector.word[0] = 0;
                w_u32((uint32_t)controller + 376u, 0u);
            }
            axes.word[0] = 1;
            axes.word[1] = 0;
            axes.word[2] = 0;
            panCamera = (uint32_t)gCamera;
            *(JoyVec *)(panCamera + 3356u) = basis_vector;
            maskCamera = (uint32_t)gCamera;
            JoyStoreVector(maskCamera, 3376u, &axes);
            w_u8((uint32_t)gCamera + 3392u, 0u);
            CameraAccessMoveInfo(gCamera, 1, 1, 1);
        } else {
            w_u32((uint32_t)controller + 376u, 0u);
            LOSOverride(0);
        }
        /* Scale the turn speed by the stick angle and source dead zone. */
        mode_word = gSniperMode;
        if (mode_word - 2u < 2u || mode_word == 4u) {
            maxSpeed = 184320;
            speed = 184320;
            goto apply_length;
        }
        if (firstPerson) {
            GameCameraCheckMode(9);
            maxSpeed = 311296;
        } else if (behind) {
            {
                int resting = SfJpGobjIsStill((SfJpGobj *)actor);
                /* Both cases use the same base speed in retail. Reuse the
                 * acceleration test below to preserve the extra active-byte
                 * read at +1588. The folded comparisons are source shaping. */
                uint8_t active;
                if (resting &&
                    ((uint32_t)(active = r_u8(r_u32(actor + 16u) + 8u)) - 1u < 2u || (uint8_t)active == 9))
                    maxSpeed = 311296;
                else
                    maxSpeed = 311296;
            }
            motionState = r_u32(actor + 16u);
            action = r_u8(motionState + 8u);
            if (action != 10) {
                flags = (int32_t)r_u32(motionState);
                if ((flags & 0x8000) == 0 && action != 12 && action != 7 && (flags & 0x2000) == 0 && action != 4 &&
                    (flags & 0x1000) == 0)
                    maxSpeed = (int32_t)((uint32_t)maxSpeed * 3) / 2;
            }
        } else
            maxSpeed = 311296;

        unitX = (int32_t)r_u32(look + 16u);
        speed = maxSpeed;
        if (!unitX && !r_u32(look + 20u)) {
            if (!r_u32(look + 24u))
                goto apply_length;
        }
        turnState = r_u32(actor + 16u);
        turnAction = r_u8(turnState + 8u);
        if (turnAction == 10 || ((turnFlags = (int32_t)r_u32(turnState)) & 0x8000) || turnAction == 12 ||
            turnAction == 7 || (turnFlags & 0x2000)) {
            unitZ = (int32_t)r_u32(look + 24u);
            if (JOY_ABS(unitZ) >= 2634)
                speed = 0;
        } else {
            if (turnAction == 4 || (turnFlags & 0x1000) != 0) {
                speed = 0;
                goto apply_length;
            }
            if (r_u32((uint32_t)controller + 356u)) {
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                /* Japan and PAL: a digital or centred stick axis gets the dead zone and a quarter-speed limit. */
                if (r_u32(look + 36u) == 1 || r_u32(look + 40u) == 1 || r_u32(look + 36u) == 0 ||
                    r_u32(look + 40u) == 0) {
                    int32_t angle = JOY_ABS(JOY_ANGLE(0));
                    if (angle < 228 || angle > 1820)
                        angle = 0;
                    else {
                        angle -= 227;
                        if (angle > 1024)
                            angle = 1024;
                    }
                    speed = (uint32_t)((int32_t)((uint32_t)((int32_t)((uint32_t)speed << 2) >= 0
                                                                ? (int32_t)((uint32_t)speed << 2) >> 12
                                                                : (int32_t)(0u - (uint32_t)((int32_t)(0u - ((uint32_t)speed << 2)) >> 12))) *
                                                 (uint32_t)angle) / 4096) << 12;
                } else
#endif
                {
                    int32_t units = JoySpeedUnits(speed);
                    if (JOY_ABS(JOY_ANGLE(0)) <= 1024)
                        speed = (uint32_t)((int32_t)((uint32_t)units * (uint32_t)JOY_ABS(JOY_ANGLE(0))) / 4096) << 12;
                    else
                        speed = (uint32_t)(units / 4) << 12;
                }
            } else if (!still) {
                if (r_u32(look + 36u) == 1 || r_u32(look + 40u) == 1 || r_u32(look + 36u) == 0 ||
                    r_u32(look + 40u) == 0) {
                    if (r_u32((uint32_t)controller + 348u) >= 2) {
                        if ((int32_t)((uint32_t)JOY_ABS(JOY_ANGLE(1)) - (uint32_t)JOY_DEAD_ZONE) > 0)
                            speed = JOY_SCALE(1, JOY_DEAD_ZONE, JOY_DEAD_ZONE_RANGE);
                        else
                            speed = 0;
                    } else if ((int32_t)((uint32_t)JOY_ABS(JOY_ANGLE(0)) - (uint32_t)JOY_DEAD_ZONE) > 0)
                        speed = JOY_SCALE(0, JOY_DEAD_ZONE, JOY_DEAD_ZONE_RANGE);
                    else
                        speed = 0;
                } else if (r_u32((uint32_t)controller + 348u) >= 2)
                    speed = JOY_SCALE(1, 0, 4096);
                else
                    speed = JOY_SCALE(0, 0, 4096);
            }
        }

    apply_length:
        if (firstPerson)
            speed = EGSMathFIXMul(speed, (int32_t)r_u32(move + 32u));
        else
            speed = EGSMathFIXMul(speed, (int32_t)r_u32(look + 32u));
        if ((r_u32(look + 36u) == 1 || r_u32(look + 40u) == 1 || !r_u32(look + 36u) || !r_u32(look + 40u)) &&
            !still && behind && !r_u32((uint32_t)controller + 356u)) {
            {
                uint32_t motion;
                moveX = (int32_t)r_u32(move);
                w_u32(move + 52u, 0u);
                if (moveX <= 0) {
                    if (moveX < 0)
                        motion = 0u - (uint32_t)speed;
                    else
                        motion = 0u;
                } else
                    motion = (uint32_t)speed;
                w_u32(move + 44u, motion);
            }
        } else {
            if (firstPerson) {
                mode_word = gSniperMode;
                if (mode_word - 2u < 2u || mode_word == 4u) {
                    rate.word[1] = 294;
                    rate.word[2] = 4096;
                    fovCamera = (uint32_t)SniperGetCam();
                    if (!r_u32(fovCamera + 3028u))
                        rate.word[0] = (int32_t)r_u32(fovCamera + 3036u);
                    else
                        rate = *(JoyVec *)(fovCamera + 3036u);
                    fov = rate.word[0];
                    rate.word[1] = (int32_t)((uint32_t)rate.word[1] * (uint32_t)fov) / 827;
                } else if ((uint8_t)GameCameraCheckMode(9)) {
                    rate.word[1] = 256;
                    rate.word[2] = 3072;
                } else if (gSniperMode == 5u) {
                    rate.word[1] = 341;
                    rate.word[2] = 4096;
                } else {
                    rate.word[1] = 128;
                    rate.word[2] = 614;
                }
            } else {
                int resting = SfJpGobjIsStill((SfJpGobj *)actor);
                if (resting && (((SfJpGobj *)actor)->cas->active == 1 || ((SfJpGobj *)actor)->cas->active == 2 ||
                                ((SfJpGobj *)actor)->cas->active == 9))
                    rate.word[1] = 409;
                else
                    rate.word[1] = 273;
                rate.word[2] = 4096;
            }

            if (rate.word[1] >= 4097)
                rate.word[1] = 4096;
            if (rate.word[2] >= 4097)
                rate.word[2] = 4096;
            rate.word[1] = EGSMathFIXMul(rate.word[1], speed);
            rate.word[2] = EGSMathFIXMul(rate.word[2], maxSpeed);
            if (speed && rate.word[1] < 61)
                rate.word[1] = 61;
            if (maxSpeed && rate.word[2] < 61)
                rate.word[2] = 61;
            /* Resolve the old turn along the input and its perpendicular.
             * Approach the requested speed while damping the side component. */
            motion_vector = *(JoyVec *)(move + 44u);
            basis_vector = *(JoyVec *)(move + 16u);
            if (!basis_vector.word[0] && !basis_vector.word[1] && !basis_vector.word[2] &&
                (motion_vector.word[0] || motion_vector.word[1] || motion_vector.word[2])) {
                GTEMath_VectorNormal((uint32_t)(&motion_vector.word[0]), (uint32_t)(&basis_vector.word[0]));
                basis_vector.word[0] = (int32_t)(0u - (uint32_t)basis_vector.word[0]);
                basis_vector.word[1] = (int32_t)(0u - (uint32_t)basis_vector.word[1]);
                basis_vector.word[2] = (int32_t)(0u - (uint32_t)basis_vector.word[2]);
            }
            side[1] = 0;
            side[0] = basis_vector.word[2];
            side[2] = (int32_t)(0u - (uint32_t)basis_vector.word[0]);
            forwardX = EGSMathFIXMul(motion_vector.word[0], basis_vector.word[0]);
            forwardY = EGSMathFIXMul(motion_vector.word[1], basis_vector.word[1]);
            along = (int32_t)((uint32_t)forwardX + (uint32_t)forwardY +
                              (uint32_t)EGSMathFIXMul(motion_vector.word[2], basis_vector.word[2]));
            sideX = EGSMathFIXMul(motion_vector.word[0], side[0]);
            sideY = EGSMathFIXMul(motion_vector.word[1], side[1]);
            across = (int32_t)((uint32_t)sideX + (uint32_t)sideY +
                               (uint32_t)EGSMathFIXMul(motion_vector.word[2], side[2]));
            if (along > speed) {
                adjusted = (int32_t)((uint32_t)along - (uint32_t)rate.word[2]);
                limit = adjusted;
                if (speed >= limit)
                    limit = speed;
                along = limit;
            } else if (along >= 0) {
                limit = speed;
                if ((int32_t)((uint32_t)along + (uint32_t)rate.word[1]) < limit)
                    limit = (int32_t)((uint32_t)along + (uint32_t)rate.word[1]);
                along = limit;
            } else {
                adjusted = (int32_t)((uint32_t)along + (uint32_t)rate.word[2]);
                if (adjusted > 0)
                    adjusted = 0;
                along = adjusted;
            }
            if (across > 0) {
                lateral = (int32_t)((uint32_t)across - (uint32_t)rate.word[1]);
                if (lateral < 0)
                    lateral = 0;
                across = lateral;
            } else if (across < 0) {
                lateral = (int32_t)((uint32_t)across + (uint32_t)rate.word[1]);
                if (lateral > 0)
                    lateral = 0;
                across = lateral;
            }
            basis_vector.word[0] = EGSMathFIXMul(basis_vector.word[0], along);
            basis_vector.word[1] = EGSMathFIXMul(basis_vector.word[1], along);
            basis_vector.word[2] = EGSMathFIXMul(basis_vector.word[2], along);
            side[0] = EGSMathFIXMul(side[0], across);
            side[1] = EGSMathFIXMul(side[1], across);
            side[2] = EGSMathFIXMul(side[2], across);
            w_u32(move + 44u, (uint32_t)basis_vector.word[0] + (uint32_t)side[0]);
            w_u32(move + 48u, (uint32_t)basis_vector.word[1] + (uint32_t)side[1]);
            w_u32(move + 52u, (uint32_t)basis_vector.word[2] + (uint32_t)side[2]);
        }

        {
            SfOffset4 literal;
            /* Convert fixed-point requests to signed steps, retaining a
             * one-unit step for nonzero movement below the unit threshold. */
            cam[0] = r_u32(move + 52u);
            cam[1] = r_u32(move + 44u);
            cam[2] = 0;
            {
                if ((cam[0] >= 0 ? cam[0] : (int32_t)(0u - (uint32_t)cam[0])) > 4096)
                    cam[0] = (cam[0] >= 0 ? cam[0] >> 12
                                          : (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)cam[0]) >> 12)));
                else
                    cam[0] = (cam[0] > 0 ? 1 : cam[0] >> 31);
            }
            {
                if ((cam[1] >= 0 ? cam[1] : (int32_t)(0u - (uint32_t)cam[1])) > 4096)
                    cam[1] = (cam[1] >= 0 ? cam[1] >> 12
                                          : (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)cam[1]) >> 12)));
                else
                    cam[1] = (cam[1] > 0 ? 1 : cam[1] >> 31);
            }
            if (!r_u8((uint32_t)controller + 384u))
                cam[0] = 0u - cam[0];
            if (r_u32((uint32_t)controller + 348u) == 3u)
                cam[1] = 2048;
            axes.word[0] = 1u;
            axes.word[1] = 1u;
            axes.word[2] = 0;
            *(CameraPacket *)((uint32_t)gCamera + 3356u) = packet;
            JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
            w_u8((uint32_t)gCamera + 3392u, 1u);
            CameraAccessMoveInfo(gCamera, 3, 6, 1);
            if ((uint8_t)GameCameraCheckMode(0)) {

                literal = D_80011460;
                axes.word[0] = 1u;
                axes.word[1] = 0;
                axes.word[2] = 0;
                JoyStoreVector((uint32_t)gCamera, 3356u, &literal);
                JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
                w_u8((uint32_t)gCamera + 3392u, 0u);
                CameraAccessMoveInfo(gCamera, 1, 6, 2);
            }
            if ((uint8_t)GameCameraCheckMode(0)) {
                if (SfJpTurnIsStill((SfJpGobj *)actor)) {
                    SfOffset4 multiplier, scaled, mask;
                    /* Apply the still-turn camera limits and fixed-point multipliers. */
                    literal = D_80011470;
                    multiplier = D_80011480;
                    axes.word[0] = 1u;
                    axes.word[1] = 0u;
                    axes.word[2] = 1u;
                    JoyStoreVector((uint32_t)gCamera, 3356u, &literal);
                    JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
                    w_u8((uint32_t)gCamera + 3392u, 0u);
                    CameraAccessMoveInfo(gCamera, 1, 0, 6);
                    scaled = literal;
                    if ((int32_t)scaled.word[0] > 0) {
                        int32_t p = (int32_t)(scaled.word[0] * multiplier.word[0]);
                        if (p >= 0)
                            scaled.word[0] = (uint32_t)(p >> 12);
                        else
                            scaled.word[0] = 0u - (uint32_t)((int32_t)(0u - (uint32_t)p) >> 12);
                    }
                    if ((int32_t)scaled.word[1] > 0) {
                        int32_t p = (int32_t)(scaled.word[1] * multiplier.word[1]);
                        if (p >= 0)
                            scaled.word[1] = (uint32_t)(p >> 12);
                        else
                            scaled.word[1] = 0u - (uint32_t)((int32_t)(0u - (uint32_t)p) >> 12);
                    }
                    if ((int32_t)scaled.word[2] > 0) {
                        int32_t p = (int32_t)(scaled.word[2] * multiplier.word[2]);
                        if (p >= 0)
                            scaled.word[2] = (uint32_t)(p >> 12);
                        else
                            scaled.word[2] = 0u - (uint32_t)((int32_t)(0u - (uint32_t)p) >> 12);
                    }
                    JoyStoreVector((uint32_t)gCamera, 3356u, &scaled);
                    JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
                    w_u8((uint32_t)gCamera + 3392u, 0u);
                    CameraAccessMoveInfo(gCamera, 1, 3, 6);
                    mask = D_80011440;
                    scaled.word[0] = literal.word[0];
                    scaled.word[1] = literal.word[0];
                    scaled.word[2] = literal.word[0];
                    JoyStoreVector((uint32_t)gCamera, 3356u, &scaled);
                    JoyStoreVector((uint32_t)gCamera, 3376u, &mask);
                    w_u8((uint32_t)gCamera + 3392u, 0u);
                    CameraAccessMoveInfo(gCamera, 1, 2, 6);
                }
            }
        }
        return 1;
    }
#undef basis_vector
#undef cam
#undef zoom
#undef los
#undef motion_vector
#undef speed
#undef r_u8
#undef w_u8
#undef r_u32
#undef w_u32
#undef JOY_ANGLE
#undef JOY_DEAD_ZONE
#undef JOY_DEAD_ZONE_RANGE
#undef JOY_ABS
#undef JOY_SCALE
}
#endif


/* SF1 unit: claude_main_r15_forced part 2 of 3 */
/* 0x80038098: JoystickUpdateAimState (counterpart of the prototype joystick.c func_80038720, static, no MAP name; inventory name kept). Aim-stick state machine: retail keeps the 'still' test (type 5 or 8/9) but no longer uses it (both stick limits are +-0x0A49), tests only camera mode 0 and the CAS action 1/2, steps the turn counter while it stays above -3.0 (double compare) and falls back to state 1 instead of the CAS-flag / state-3 branches. FORCED (1 construct, asm_barrier): an empty asm statement uses 'still' so the dead test survives as in retail (without it gcc deletes the test and the type load: 492 B, 29/134). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/joystick.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void JoystickUpdateAimState(void *joystick)
{
    typedef struct SfJaStick { SfGteVector dir; SfGteVector unit; uint8_t pad20[20]; int32_t turn; uint8_t pad38[4]; } SfJaStick;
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
    SfGteVector v = joy->sticks[3].unit;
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


/* SF1 unit: claude_main_r16_forced part 3 of 3 */
/* 0x800382B0: JoystickUpdateFacing (prototype joystick.c func_800389E0, joystick facing control for the CAS joystick gobj). Builds the camera forward and right vectors from the camera yaw, cancels actions 5/7 while any stick is deflected, then picks the turn direction: clear, keep, face forward, follow the velocity, or strafe left/right per the side mode, with the strafe turn type 8/9 set from the strafe stick in the first-person camera; aim state 3 forces action 7 and forward facing, aim state >= 2 halves the default camera distance. FORCED (3 constructs): register_hint x2 (joy in $19, move in $20; natural best 482/513 local/proto/cand/r16d03.c) and shaping_local (the JoyGobjIsStill split into SfJpTurnIsStill/SfJpCasIsStill with an int8_t flag, include/sf/main_a_inline.h; the prototype single uint8_t helper gives 472/513 r13b05). PS1-only. */
#ifdef SF_PS1_MATCHING
void JoystickUpdateFacing(void *joystick)
{
    typedef struct SfJpStick { SfJpVec dir; SfJpVec unit; uint8_t pad20[28]; } SfJpStick;
    typedef struct SfJpJoy { uint8_t pad000[100]; SfJpStick sticks[3]; uint8_t pad118[68]; uint32_t aimState; uint8_t pad160[4]; int32_t sideMode; int32_t camMode; } SfJpJoy;
    typedef struct SfJpCamera { uint8_t pad000[0x94C]; int32_t angleFull; uint8_t pad950[0x34]; SfJpVec angle; uint8_t pad994[0x388]; SfJpVec move; uint8_t padD2C[0x14]; uint8_t moveCommit; } SfJpCamera;
    typedef struct SfJpInfo { uint8_t pad00[0x34]; SfJpGobj *runtime; uint8_t pad38[20]; } SfJpInfo;
    extern SfJpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t gCASJoystickGobjID;
    extern SfJpCamera *sfCamera_ __asm__("gCamera");
    extern uint8_t sfCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    extern uint8_t sfCheckJoyMode_(int32_t mode) __asm__("GameCameraCheckJoystickMode");
    extern SfJpGobj *sfPrimary_(void) __asm__("GameCameraGetPrimaryGobj");
    extern void sfDefaultDistance_(int32_t *dist) __asm__("GameCameraGetLeadDistance");
    extern void sfMoveInfo_(SfJpCamera *camera, int32_t op, int32_t index, int32_t arg) __asm__("CameraAccessMoveInfo");
    /* FORCED: register_hint x2 - joy in $19 and move in $20 as retail; without them gcc swaps joy/strafe/move/action
       (natural best 482/513 r16d03, 472/513 with uint8_t still r13b05). */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    register SfJpJoy *joy __asm__("$20") = joystick; /* FORCED: register_hint (PAL retail keeps joy in s4) */
    register SfJpStick *move __asm__("$18") = &joy->sticks[0]; /* FORCED: register_hint (PAL retail keeps move in s2) */
#else
    register SfJpJoy *joy __asm__("$19") = joystick;
    register SfJpStick *move __asm__("$20") = &joy->sticks[0]; /* FORCED: register_hint */
#endif
    SfJpStick *strafe = &joy->sticks[1];
    SfJpGobj *gobj = sfInfo_[gCASJoystickGobjID].runtime;
    SfJpStick *look = &joy->sticks[2];
    SfJpTurn *cm;
    uint8_t fpsCam;
    int32_t action;
    SfJpVec angle;
    SfJpVec fwd;
    SfJpVec right;

    if (gobj == NULL || gobj->move == NULL || gobj->move->turn == NULL) {
        return;
    }
    cm = gobj->move->turn;
    fpsCam = sfCheckMode_(0);
    action = GameCameraGetAction();
    if (sfCamera_->angleFull == 0) {
        angle.vx = sfCamera_->angle.vx;
    } else {
        angle = sfCamera_->angle;
    }
    angle.vx = 0;
    angle.vz = 0;
    SfJpAngleToForward(&angle, &fwd);
    right.vx = fwd.vz;
    right.vy = 0;
    right.vz = -fwd.vx;
    if ((action == 7 || action == 5) &&
        (move->unit.vx != 0 || move->unit.vy != 0 || move->unit.vz != 0 ||
         strafe->unit.vx != 0 || strafe->unit.vy != 0 || strafe->unit.vz != 0 ||
         look->unit.vx != 0 || look->unit.vy != 0 || look->unit.vz != 0)) {
        action = 0;
    }
    if (gobj->cas->active != 4 && !(gobj->cas->flags & 0x1000) &&
        !(gobj != NULL && gobj->move != NULL && gobj->move->coll != NULL && gobj->move->coll->mode == 1)) {
        if (action == 5) {
            goto clear;
        }
        if (action == 7) {
            goto done;
        }
        if (!(gobj->cas->active == 1 || gobj->cas->active == 2 || gobj->cas->active == 9)) {
            goto inactive;
        }
        if (fpsCam && cm->type == 5 && (gobj->cas->flags & 2) && gobj->cas->active != 9 &&
            !(gobj->cas->flags & 0x400) && strafe->dir.vx != 0) {
            cm->type = strafe->dir.vx > 0 ? 9 : 8;
        }
        if (joy->aimState >= 2 && sfCheckMode_(2)) {
            cm->dir.vx = -cm->vel.vx;
            cm->dir.vy = -cm->vel.vy;
            cm->dir.vz = -cm->vel.vz;
            goto done;
        }
        if ((sfCheckMode_(6) || sfCheckMode_(7) || sfCheckMode_(8) || sfCheckMode_(9)) && SfJpGobjIsStill(gobj) &&
            !(move->dir.vx != 0 || move->dir.vy != 0 || move->dir.vz != 0)) {
            goto faceFwd;
        }
        if (sfCheckJoyMode_(1) || sfPrimary_() != sfInfo_[gCASJoystickGobjID].runtime) {
            if (cm->vel.vx != 0 || cm->vel.vy != 0 || cm->vel.vz != 0) {
                goto followVel;
            }
            goto done;
        }
        if (!fpsCam || joy->camMode == 3) {
            goto clear;
        }
        if (joy->sideMode != 0) {
            if (gobj->cas->active == 9 || (gobj->cas->flags & 0x400)) {
                if (joy->sideMode == 2) {
                    cm->dir.vx = -right.vx;
                    cm->dir.vy = -right.vy;
                    cm->dir.vz = -right.vz;
                    goto done;
                }
                if (joy->sideMode == 3) {
                    cm->dir = right;
                    goto done;
                }
            } else if (SfJpTurnIsStill(gobj)
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                       /* PAL: only while the move stick is centred */
                       && move->dir.vx == 0 && move->dir.vy == 0 && move->dir.vz == 0
#endif
                       ) {
                goto faceFwd;
            }
        followVel:
            cm->dir = cm->vel;
            goto done;
        }
        if ((SfJpGobjIsStill(gobj) && gobj->cas->active != 9 && !(gobj->cas->flags & 0x400)) ||
            look->dir.vx != 0 || look->dir.vy != 0 || look->dir.vz != 0) {
            goto faceFwd;
        }
        goto done;
    inactive:
        if (fpsCam) {
        faceFwd:
            cm->dir = fwd;
            goto done;
        }
    clear:
        cm->dir.vx = 0;
        cm->dir.vy = 0;
        cm->dir.vz = 0;
    }
done:
    if (joy->aimState == 3) {
        action = 7;
        cm->dir = fwd;
    }
    if (joy->aimState >= 2 && (fpsCam || sfCheckMode_(2))) {
        int32_t dist;

        sfDefaultDistance_(&dist);
        dist = dist >= 0 ? dist >> 1 : -(-dist >> 1);
        sfCamera_->move.vx = dist;
        sfCamera_->moveCommit = 0;
        sfMoveInfo_(sfCamera_, 1, 5, 1);
    }
    GameCameraSetAction(action);
}
#endif

/* SF1 unit: demo_map_matches part 171 of 270 */
/* 0x80038AB4: JoystickUpdateController (prototype counterpart func_8003915C (joystick.c, static), unnamed in both MAPs). Joystick controller update: latches button A from the pad bit array, refreshes the pad state (JoystickUpdateButtonPair), clears the four stick outputs, converts the d-pad (and, when analog is present, both analog sticks) into the four direction sources, maps each source's X/Z bit masks onto the stick outputs (a source with both bits set claims both axes), normalises each stick and clamps its length to 0x1000, then runs the six per-controller update passes. Retail drops the prototype's button-B latch. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void JoystickUpdateController(void *joyArg, uint8_t *pad)
{
    typedef struct { uint32_t xbits; uint32_t zbits; int32_t x; int32_t y; int32_t z; uint8_t pad14[8]; } SfJpDir;
    typedef struct { SfGteVector dir; SfGteVector unit; int32_t len; int32_t srcX; int32_t srcZ; uint8_t pad2C[16]; } SfJpStick;
    typedef struct { uint8_t pad00[20]; uint8_t downA; uint8_t pad15[3]; int32_t mode; int32_t bitA; uint8_t pad20[64]; SfJpDir *dirs; SfJpStick sticks[4]; } SfJpJoy;
    extern void SfJp_JoystickUpdateButtonPair(void *joy, void *pad) __asm__("JoystickUpdateButtonPair");
    extern void SfJp_JoystickStickToDirection(void *src, int32_t flag, void *dst) __asm__("JoystickStickToDirection");
    extern void SfJp_JoystickUpdateDirSlots(void *joy) __asm__("JoystickUpdateDirSlots");
    extern void SfJp_JoystickReloadDirDefaults(void *joy) __asm__("JoystickReloadDirDefaults");
    extern void SfJp_EGSMath_VectorModulus(SfGteVector *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    extern void SfJp_GTEMath_VectorNormal(SfGteVector *v, SfGteVector *out) __asm__("GTEMath_VectorNormal");
    extern void SfJp_JoystickUpdateInputState(void *joy) __asm__("JoystickUpdateInputState");
    extern void SfJp_sub_80035F44(void *joy) __asm__("sub_80035F44");
    extern void SfJp_JoystickUpdateAimState(void *joy) __asm__("JoystickUpdateAimState");
    extern void SfJp_JoystickUpdateMovement(void *joy) __asm__("JoystickUpdateMovement");
    extern void SfJp_JoystickUpdateLook(void *joy) __asm__("JoystickUpdateLook");
    extern void SfJp_JoystickUpdateFacing(void *joy) __asm__("JoystickUpdateFacing");
#define joy ((SfJpJoy *)joyArg)
    SfJpDir *dirs = joy->dirs;
    SfJpStick *sticks = joy->sticks;
    int32_t i;
    int32_t j;
    uint32_t xbit;
    uint32_t zbit;
    uint8_t both;
    auto inline uint8_t sfJpTest(uint8_t *bits, int32_t n);
    auto inline uint32_t sfJpMask(uint8_t *bits, int32_t n);
    inline uint8_t sfJpTest(uint8_t *bits, int32_t n)
    {
        uint32_t misalign = (uint32_t)bits & 3;
        int32_t word;
        int32_t bit;
        if (misalign != 0) {
            n += misalign * 8;
            bits = (uint8_t *)((uint32_t)bits & ~3);
        }
        word = n >> 5;
        bit = 1 << (n & 0x1F);
        return (((uint32_t *)bits)[word] & bit) != 0;
    }
    inline uint32_t sfJpMask(uint8_t *bits, int32_t n)
    {
        uint32_t misalign = (uint32_t)bits & 3;
        int32_t word;
        int32_t bit;
        if (misalign != 0) {
            n += misalign * 8;
            bits = (uint8_t *)((uint32_t)bits & ~3);
        }
        word = n >> 5;
        bit = 1 << (n & 0x1F);
        return ((uint32_t *)bits)[word] & bit;
    }

    joy->downA = sfJpTest(pad + 4, joy->bitA);
    SfJp_JoystickUpdateButtonPair(joy, pad);
    for (i = 0; i < 4; i++) {
        sticks[i].dir.vx = 0;
        sticks[i].dir.vy = 0;
        sticks[i].dir.vz = 0;
        sticks[i].srcZ = -1;
        sticks[i].srcX = -1;
    }
    SfJp_JoystickStickToDirection(pad + 0xC, 0, &dirs[2].x);
    if (joy->mode == 1) {
        dirs[3].x = 0x1000;
    } else if (joy->mode == 2) {
        dirs[3].x = -0x1000;
    } else {
        dirs[3].x = 0;
    }
    dirs[3].y = 0;
    dirs[3].z = 0;
    if (pad[2]) {
        SfJp_JoystickStickToDirection(pad + 0x1C, 1, &dirs[1].x);
        SfJp_JoystickStickToDirection(pad + 0x2C, 1, &dirs[0].x);
    } else {
        dirs[1].x = 0;
        dirs[1].y = 0;
        dirs[1].z = 0;
        dirs[0].x = 0;
        dirs[0].y = 0;
        dirs[0].z = 0;
    }
    SfJp_JoystickUpdateDirSlots(joy);
    SfJp_JoystickReloadDirDefaults(joy);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            xbit = sfJpMask((uint8_t *)&dirs[i].xbits, j);
            zbit = sfJpMask((uint8_t *)&dirs[i].zbits, j);
            both = 0;
            if (xbit && zbit && (dirs[i].x != 0 || dirs[i].z != 0)) {
                both = 1;
            }
            if (both || (xbit && dirs[i].x != 0)) {
                sticks[j].dir.vx = dirs[i].x;
                sticks[j].srcX = i;
            }
            if (both || (zbit && dirs[i].z != 0)) {
                sticks[j].dir.vz = dirs[i].z;
                sticks[j].srcZ = i;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        SfJp_EGSMath_VectorModulus(&sticks[i].dir, &sticks[i].len);
        if (sticks[i].len != 0) {
            SfJp_GTEMath_VectorNormal(&sticks[i].dir, &sticks[i].unit);
        } else {
            sticks[i].unit.vx = 0;
            sticks[i].unit.vy = 0;
            sticks[i].unit.vz = 0;
        }
        if (sticks[i].len > 0x1000) {
            sticks[i].dir = sticks[i].unit;
        }
    }
    SfJp_JoystickUpdateInputState(joy);
    SfJp_sub_80035F44(joy);
    SfJp_JoystickUpdateAimState(joy);
    SfJp_JoystickUpdateMovement(joy);
    SfJp_JoystickUpdateLook(joy);
    SfJp_JoystickUpdateFacing(joy);
#undef joy
}
#endif


/* SF1 unit: claude_main_r15 part 2 of 2 */
/* 0x80038E1C: JoystickGobjTurn (counterpart of the prototype SIPHON.MAP JoystickGobjTurn, joystick.c; inventory name kept because src/xport host drafts reference it). Turns the joystick character toward its movement direction (returned in out): turn speeds, the predicted YXZ angle from the angular velocity, the forward vector, the arctangent heading, EGSGeometry_AngleInterpolate, the active-9 / strafe big-turn handling, then the yaw push into move->unkF0 (still: (6v + 10s) / 22; camera mode 0: / 20, or (retail) / 28 while the strafe mode word SfWord_8010BCA0 is set; else / 32). Retail differences: the strafe test reads SfWord_8010BCA0 == 2 or 3 directly (prototype called JoystickGobjIsInPureStrafe), only camera mode 0 is tested, and the still test drops the CAS flag. The prototype's static inline helpers are shared in include/sf/main_a_inline.h (SfJoyAngleToMatrixYXZ, SfJoyAngleToForward, SfJoyArctan, SfJoyGobjIsStill). Borderline (please screen): SfJoyGobjIsStill is the prototype JoyGobjIsStill minus its CAS-flag test (retail semantics; retail copies its result with a move, so it was an inline there too); written without a helper the routine is 1520 B, 256/381 (local/proto/cand/r15d03.c). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/joystick.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void JoystickGobjTurn(void *outArg)
{
    typedef struct SfJtInfo { uint8_t pad00[0x34]; SfJtGobj *runtime; uint8_t pad38[20]; } SfJtInfo;
    extern SfJtInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfJoyGobjID_ __asm__("gCASJoystickGobjID");
    extern int32_t sfStrafeMode_ __asm__("SfWord_8010BCA0");
    extern int32_t sfStrafeSide_ __asm__("SfWord_8010BB54");
    extern const SfJtVec sfZero_ __asm__("SfJoyZeroVector");
    extern uint8_t sfCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfAngleInterpolate_(int32_t from, int32_t to, int32_t speed, int32_t mode, int32_t *step, int32_t *remain) __asm__("EGSGeometry_AngleInterpolate");
#define JOY_ABS(x) ((x) >= 0 ? (x) : -(x))
#define JOY_FIX_TO_INT(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define out ((SfJtVec *)outArg)
    SfJtGobj *gobj = sfInfo_[sfJoyGobjID_].runtime;
    SfJtTurn *cm;
    SfJtVec vel;
    SfJtVec angle;
    SfJtVec fwd;
    int32_t yaw;
    int32_t target;
    int32_t step;
    int32_t remain;
    int32_t speed;
    int32_t diff;

    if (gobj == 0 || gobj->move == 0 || gobj->move->turn == 0) {
        return;
    }
    cm = gobj->move->turn;
    if (cm->dir.vx != 0 || cm->dir.vy != 0 || cm->dir.vz != 0) {
        *out = cm->dir;
    } else {
        *out = cm->vel;
    }
    if (gobj->cas->flags & 0xC000000) {
        cm->turnSpeedMoving = 0xC00;
    } else {
        cm->turnSpeedMoving = 0x400;
    }
    cm->turnSpeedStill = 0xC00;
    cm->turnSpeedMoving = 0xC00;
    cm->turnSpeedStill = 0xC00;
    cm->turnSpeedMoving = 0xC00;
    vel = gobj->move->unkA0;
    angle = gobj->move->rot;
    angle.vx += JOY_FIX_TO_INT(vel.vx);
    angle.vy += JOY_FIX_TO_INT(vel.vy);
    angle.vz += JOY_FIX_TO_INT(vel.vz);
    SfJoyAngleToForward(&angle, &fwd);
    {
        SfJtVec push = sfZero_;

        if (out->vx != 0 || out->vy != 0 || out->vz != 0) {
            yaw = angle.vy;
            SfJoyArctan(out->vx, out->vz, &target);
            if (cm->type == 5 || cm->type == 8 || cm->type == 9 || cm->type == 6) {
                speed = cm->turnSpeedStill;
            } else {
                speed = cm->turnSpeedMoving;
            }
            sfAngleInterpolate_(yaw, target, speed, 1, &step, &remain);
            diff = step + remain;
            if (gobj->cas->active == 9) {
                if (JOY_ABS(diff) >= 0x78F) {
                    step = 0;
                }
            } else if (JOY_ABS(diff) >= 0x78F && (sfStrafeMode_ == 2 || sfStrafeMode_ == 3)) {
                if ((sfStrafeSide_ == 1 && diff < 0) || (sfStrafeSide_ == 2 && diff > 0)) {
                    step = -step;
                }
            }
            step <<= 12;
            if (SfJoyGobjIsStill(gobj)) {
                push.vy = (vel.vy * 6 + step * 10) / 22;
            } else if (sfCheckMode_(0)) {
                if (sfStrafeMode_ == 0) {
                    push.vy = (vel.vy * 8 + step * 4) / 20;
                } else {
                    push.vy = (vel.vy * 8 + step * 4) / 28;
                }
            } else {
                push.vy = (vel.vy * 8 + step * 4) / 32;
            }
            gobj->move->unkF0.vx += push.vx;
            gobj->move->unkF0.vy += push.vy;
            gobj->move->unkF0.vz += push.vz;
        }
    }
    if (cm->dir.vx != 0 || cm->dir.vy != 0 || cm->dir.vz != 0) {
        *out = cm->dir;
    } else {
        *out = cm->vel;
    }
#undef out
#undef JOY_ABS
#undef JOY_FIX_TO_INT
}
#endif

/* SF1 unit: demo_map_matches part 249 of 270 */
/* US retail 0x80039410: samples the weapon-select buttons and passes the held state and direction to InterfaceWeaponSelect. */
#ifdef SF_PS1_MATCHING
int32_t JoystickUpdateWeaponSelect(const uint8_t *input)
{
    typedef struct {
        uint8_t unused[40];
        int32_t previous_bit, next_bit;
    } SfWeaponPadBinding;
    extern int32_t EGSDeviceControllerRead(void *out, uint32_t port);
    extern void InterfaceWeaponSelect(uint8_t held, int32_t direction);
    extern uint16_t SfHalf_80115EDE;
    extern int32_t gJoyMap[9];
#define SF_PAD_MASK(base, index) ({ \
        uint8_t *bits = (base); \
        int32_t n = (index); \
        uint32_t offset = (uintptr_t)bits & 3; \
        int32_t word; \
        uint32_t mask; \
        if (offset != 0) { \
            n += offset * 8; \
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3); \
        } \
        word = n >> 5; \
        mask = 1u << (n & 31); \
        ((uint32_t *)bits)[word] & mask; \
    })
    uint8_t *pad;
    int32_t direction = 0;
    uint32_t slot;
    uint8_t held;

    EGSDeviceControllerRead(&pad, 0);
    if (SfHalf_80115EDE != *(uint16_t *)(pad + 4)) {
        uint8_t *buttons = pad + 4;
        uint8_t previous = SF_PAD_MASK(buttons, ((const SfWeaponPadBinding *)input)->previous_bit);
        uint8_t next = SF_PAD_MASK(buttons, ((const SfWeaponPadBinding *)input)->next_bit);
        if (previous) {
            if (!next)
                direction = -1;
        } else if (next) {
            direction = 1;
        }
        SfHalf_80115EDE = *(uint16_t *)(pad + 4);
    }

    for (slot = 0; slot < 9; ++slot) {
        if (gJoyMap[slot] == 8)
            break;
    }
    held = 0;
    if (slot < 9) {
        uint8_t *buttons = pad + 4;
        if (SF_PAD_MASK(buttons, slot) && !SF_PAD_MASK(buttons, 11)) {
            held = 1;
            if (pad[0] != 255)
                goto select;
        }
        held = 0;
    }
select:
    InterfaceWeaponSelect(held, direction);
    return 1;
#undef SF_PAD_MASK
}
#endif


/* SF1 unit: demo_map_matches part 236 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x80039600, prototype MAP 0x80039CD4. */
void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags)
{
    extern int32_t gCASJoystickGobjID;
    extern void MovementGobjTeleport(uint8_t *gobj, void *position, void *direction, int32_t roll);
    extern void JoystickDirInputDeactivate(uint32_t value, int8_t flag);

    if (gobj == *(void **)((uint8_t *)&gameObjectsInfo[gCASJoystickGobjID] + 52)) {
        MovementGobjTeleport(gobj, position, orientation, flags);
        GameCameraRequestGetBehind();
        JoystickDirInputDeactivate(5, 0);
    }
}
#endif


/* SF1 unit: main_a_retail part 69 of 278 */
/* JoystickGobjTeleport_ByXZLookAtPoint: retail 0x8003966C, 108 bytes; prototype 0x80039D40 (SIPHON.MAP). */
void JoystickGobjTeleport_ByXZLookAtPoint(void * gobj, void * position, void * look, int32_t roll)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gCASJoystickGobjID;
    if (gobj == *(void **)((uint8_t *)&gameObjectsInfo[gCASJoystickGobjID] + 52)) {
        MovementGobjTeleport_ByXZLookAtPoint(gobj, position, look, roll);
        GameCameraRequestGetBehind();
        JoystickDirInputDeactivate(5, 0);
    }
}


/* SF1 unit: main_a_retail part 146 of 278 */
/* JoystickGetFlightControls: retail 0x800396F8, 16 bytes; prototype 0x80039DCC (SIPHON.MAP). */
uint8_t JoystickGetFlightControls(void)
{
    extern uint8_t SfJoystickFlightControls;
    return SfJoystickFlightControls;
}


/* SF1 unit: main_a_retail part 15 of 278 */
/* JoystickSetFlightControls: retail 0x80039708, 16 bytes; prototype 0x80039DDC (SIPHON.MAP). */
void JoystickSetFlightControls(int32_t value)
{
    extern uint8_t SfJoystickFlightControls;
    SfJoystickFlightControls = (uint8_t)value;
}


