/* SF1 unit: main_a_retail part 79 of 278 */
/* PlayerCASInit: retail 0x80023214, 204 bytes; prototype 0x80024F10 (SIPHON.MAP). */
void PlayerCASInit(uint8_t * gobj, int32_t mode)
{
    extern void CASInit(int32_t id, void *table, void *state, int32_t count);
    extern uint8_t gActionInfo[16];
    extern uint8_t gCASAnimInfo[16];
    if (*(void **)(gobj + 16) == 0)
        CASInit(*(int16_t *)(gobj + 2), gActionInfo, gCASAnimInfo, 20);
    else
        CASReset(*(int16_t *)(gobj + 2));
    (*(uint8_t **)(gobj + 16))[8] = 1;
    if (mode == 2)
        (*(uint8_t **)(gobj + 16))[9] = 3;
    else if (mode == 1)
        (*(uint8_t **)(gobj + 16))[9] = 2;
    else if (mode == 0)
        (*(uint8_t **)(gobj + 16))[9] = 1;
    else if (mode == 4)
        (*(uint8_t **)(gobj + 16))[9] = 4;
}


/* SF1 unit: main_a_retail part 238 of 278 */
/* NPCActionDoneCAS: retail 0x800232E0, 156 bytes; prototype 0x80024FDC (SIPHON.MAP). */
void NPCActionDoneCAS(int16_t id, int32_t action)
{
    extern int32_t gPlayerOffsetWords[];
    extern uint32_t gameObjectsInfoWords[];
    uint8_t *gobj;
    uint8_t *npc;
    if (id == gPlayerOffsetWords[0])
        return;
    gobj = *(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76 + 52);
    switch (action) {
    case 10: case 11: case 46: case 47: case 48: case 62: case 72: case 76: case 85:
        npc = *(uint8_t **)(gobj + 28);
        if (npc != 0 && *(int32_t *)(npc + 60) == action)
            *(int32_t *)(npc + 60) = 0;
        break;
    case 51:
        *(int32_t *)(*(uint8_t **)(gobj + 28) + 60) = 0;
        break;
    }
}


/* SF1 unit: claude_main_r14 part 1 of 3 */
/* Claude match-main round 14 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40, each started from its
   MrSapps/UnfilteredSyphon prototype counterpart. Kept in its own translation unit so block-scope views do not collide with
   the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002337C: PLAYERObjDispatch (prototype player.c PLAYERObjDispatch (SIPHON.MAP); placeholder name kept because the object dispatch table data_data_801028_a4.c refers to it by this name). Player object message dispatcher, 43-entry jump table at 0x80010B58: 2 create (INIT overlay entry 0x80153D88 = prototype func_80025A98, target init, CAS init from the held weapon's hold type, sniper camera, hang marker), 10 update (retail adds the taser-hit rumble, skips the sniper HMD animation for weapons 19/20, and toggles the weapon model's flag 8 from CAS flag 0x100 and the hold type), 11 sniper toggle (retail adds the taser/stream/sniper-allowed tests), 30 (retail skips weapon 18 and weapon 21 without the flashlight), 20-25/35/36 use info, 7/8 shoot, 32 game over, 13 damage rumble and fire (retail damage values and the death hand-off to the menu), 26 push, 37/38 elevator ride (retail rumble and flags), 40, 43/44 radio (retail camera offset/up block). Prototype constructs taken as-is: GOBJINFO_NPC_WEAPON (damage.c) and GOBJ_TYPE (gameobj.h) macros, the msg+4 halfword-target load. The format string and the two camera vectors are compiler-generated .rodata placed before another function's 20-byte constant (0x80010B44, used by sub_800246C0) while the jump table comes after it: the row declares two rodata_slots (literals 0x80010B14/48, jump table 0x80010B58/172). FORCED (spelled_arithmetic, offset_arithmetic; publisher round 10 reclassification): the spelled-out rand() % 5 and the msg+4 byte-offset load are steering forms that the UnfilteredSyphon reconstruction itself annotates as such (player.c lines 596/614); the plain forms (r % 5, msg->from) do not match. See the FORCED comments in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/player.c, used with the author's permission) as orientation; SF3 PLAYERObjDispatch twin consulted. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void PLAYERObjDispatch(void *msgArg)
{
    typedef struct SfPoMsg { uint16_t id; uint16_t pad02; int32_t from; int32_t to; } SfPoMsg;
    typedef struct SfPoVec { int32_t vx, vy, vz, pad; } SfPoVec;
    typedef struct SfPoAnim { uint8_t unk00[12]; void *frame; uint8_t pad10[6]; int16_t riding; } SfPoAnim;
    typedef struct SfPoMove { uint8_t pad00[404]; uint32_t collFlags; } SfPoMove;
    typedef struct SfPoCas { uint32_t flags; uint32_t flags2; } SfPoCas;
    typedef struct SfPoTarget { uint16_t pad00; int16_t kind; uint8_t pad04[176]; int32_t unkB4; int32_t unkB8; } SfPoTarget;
    typedef struct SfPoHealth { int16_t pad00[3]; int16_t onFire; int16_t health; int16_t pad0A; int16_t damage; } SfPoHealth;
    typedef struct SfPoGobj { uint8_t flags0; uint8_t pad01; int16_t id; uint8_t pad04[4]; SfPoAnim *anim; SfPoMove *move; SfPoCas *cas; SfPoTarget *target; SfPoHealth *healthInfo; uint8_t pad1C[6]; uint8_t npcState; } SfPoGobj;
    typedef struct SfPoInfo { int32_t modelIndex; uint8_t pad04[32]; union { uint8_t weapon; uint32_t flags; } w24; uint8_t pad28[12]; SfPoGobj *runtime; uint8_t pad38[20]; } SfPoInfo;
    typedef struct SfPoModelInfo { int16_t type; uint8_t pad02[18]; } SfPoModelInfo;
    typedef struct SfPoWeapon { uint8_t pad00[12]; uint32_t lo : 3; uint32_t holdType : 3; uint32_t hi : 26; uint8_t pad10[16]; } SfPoWeapon;
    typedef struct SfPoCamera { uint8_t pad00[0xD1C]; SfPoVec offset; uint8_t pad0D2C[4]; SfPoVec up; uint8_t flag; } SfPoCamera;
    extern SfPoInfo *sfPoInfo_ __asm__("gameObjectsInfo");
    extern SfPoModelInfo *sfPoModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfPoWeapon sfPoWeapons_[] __asm__("gWeaponInfo");
    extern int32_t sfPoPlayerOffset_ __asm__("gPlayerOffset");
    extern int32_t sfPoCurrentWeapon_ __asm__("gCurrentWeapon");
    extern int16_t sfPoLevel_ __asm__("gSysInfo");
    extern uint8_t sfPoTargetMode_ __asm__("SfByte_80116B7C");
    extern int32_t sfPoTaserHit_ __asm__("SfWord_80115E28");
    extern uint8_t sfPoPushed_ __asm__("SfByte_80115E24");
    extern int32_t sfPoCASJoystickGobjID_ __asm__("gCASJoystickGobjID");
    extern int32_t sfPoHangPc_ __asm__("HANGpc");
    extern int16_t sfPoTaserState_ __asm__("particleTaserState");
    extern int32_t sfPoSniperMode_ __asm__("gSniperMode");
    extern int32_t sfPoSystemState_ __asm__("gSystemState");
    extern uint8_t sfPoSniperOk_ __asm__("SfByte_80116925");
    extern int16_t sfPoUseInfo_ __asm__("mUseInfo");
    extern int16_t sfPoUseTarget_ __asm__("SfUseInfoTarget");
    extern uint8_t sfPoOnFire_ __asm__("gPlayerOnFireFlag");
    extern uint8_t sfPoNotKilled_ __asm__("SfByte_80116B70");
    extern uint8_t sfPoRiding_ __asm__("SfByte_80116B32");
    extern uint8_t sfPoRadio_ __asm__("gPlayerRadioFlag");
    extern int32_t sfPoFlashlight_ __asm__("gPlayerFlashlight");
    extern uint8_t sfPoShootReleased_ __asm__("mShootInfo");
    extern SfPoCamera *sfPoCamera_ __asm__("gCamera");
    extern void sfPoCreate_(SfPoGobj *gobj, void **frame, SfPoMove *move) __asm__("SfOvlEntry_80153D88");
    extern void sfPoTargetInit_(SfPoGobj *gobj, void *a, int32_t b, int32_t c) __asm__("TargetInitGobj");
    extern void sfPoCASInit_(SfPoGobj *gobj, int32_t hold) __asm__("PlayerCASInit");
    extern void sfPoSniperSetupCamera_(void) __asm__("SniperSetupCamera");
    extern void sfPoCAS_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfPoPost_(int32_t msg, int32_t a, int32_t from, int32_t to, int32_t b, int32_t c, int32_t d, int32_t e) __asm__("sub_80015364");
    extern int sfPoSprintf_(char *buf, char *fmt, ...) __asm__("sprintf");
    extern void sfPoTextAddMarker_(uint16_t id, char *text, int32_t time, int32_t flags) __asm__("TextAddMarker");
    extern void sfPoUnhang_(void) __asm__("EGSDeviceUnhang");
    extern void sfPoThreat_(SfPoGobj *gobj) __asm__("SysSoundUpdate");
    extern void sfPoTaser_(SfPoGobj *gobj, int32_t on) __asm__("WeaponTaser");
    extern void sfPoVibrate_(int32_t port, int32_t a, int32_t b) __asm__("EGSDeviceControllerVibrate");
    extern void sfPoAnimateHMD_(SfPoAnim *anim) __asm__("EGSDisplayAnimateHMD");
    extern void sfPoAnimate_(SfPoGobj *gobj, int32_t a, int32_t b) __asm__("AnimateGobj");
    extern int32_t sfPoCamMode_(void) __asm__("GameCameraGetMode");
    extern uint8_t *sfPoWeaponAnim_(SfPoGobj *gobj) __asm__("SfWeaponPlayerValue_800456AC");
    extern void sfPoCamTarget_(int32_t a, int32_t b, int32_t c, int32_t d) __asm__("GameCameraSetModeFollowAndWatch");
    extern void sfPoSniperSetMode_(int32_t mode) __asm__("SniperSetMode");
    extern void sfPoShoot_(SfPoGobj *gobj, int32_t action) __asm__("iPlayerShoot");
    extern void sfPoGameOver_(int32_t a) __asm__("LevelFailIfNotEnding");
    extern int sfPoRand_(void) __asm__("rand");
    extern void sfPoFireMove_(int32_t id) __asm__("NPCPutFireOnNPCMove");
    extern void sfPoFireShow_(int32_t id) __asm__("NPCPutFireOnNPCShow");
    extern void sfPoDamage_(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind) __asm__("DamageGOBJ");
    extern void sfPoJoyDeactivateMenu_(int32_t a) __asm__("JoystickDeactivateMenu");
    extern void sfPoWeaponSelect_(int32_t a, int32_t b) __asm__("InterfaceWeaponSelect");
    extern void sfPoJoyDeactivate_(void) __asm__("JoystickDeactivate");
    extern void sfPoJoyActivate_(void) __asm__("JoystickActivate");
    extern void sfPoCamElevator_(int32_t on, int32_t a, int32_t b) __asm__("GameCameraSetModeGetBehind");
    extern void sfPoCamDeath_(int32_t on, int32_t a, SfPoGobj *gobj, int32_t b, void *c, void *d, void *e, int32_t f) __asm__("sub_8001D494");
    extern void sfPoCamMoveInfo_(SfPoCamera *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    extern void sfPoQueuedXA_(int32_t id, int32_t gobj) __asm__("SysSoundPlayQueuedXA");
    extern SfPoGobj *sfPoPrimary_(void) __asm__("GameCameraGetPrimaryGobj");
    extern void sfPoGetBehind_(void) __asm__("GameCameraRequestGetBehind");
    extern void sfPoLetterBox_(int32_t on) __asm__("GameSysSetLetterBoxMode");
/* prototype damage.c GOBJINFO_NPC_WEAPON and gameobj.h GOBJ_TYPE, as-is */
#define SF_PO_NPC_WEAPON(info)                                                                 \
    ((info)->w24.weapon != 0 ? (info)->w24.weapon                                               \
     : ((info)->w24.flags & 0x3000) != 0x1000 ? (((info)->w24.flags & 0x3000) == 0x2000 ? 0x14 : 0) \
                                                : 0x13)
#define SF_PO_WEAPON(g) ((g)->id != sfPoPlayerOffset_ ? SF_PO_NPC_WEAPON(&sfPoInfo_[(g)->id]) : sfPoCurrentWeapon_)
#define SF_PO_TYPE(id) ((id) != 0x29A ? sfPoModelInfo_[sfPoInfo_[id].modelIndex].type : 0x29A)
#define msg ((SfPoMsg *)msgArg)
    SfPoGobj *gobj = sfPoInfo_[msg->to].runtime;
    void *frame = NULL;
    SfPoMove *move;
    SfPoGobj *primary;
    int32_t rumble;
    int32_t ticks;
    int32_t shortTicks;
    int32_t r;

    frame = gobj->anim->frame;
    move = gobj->move;
    switch (msg->id) {
    case 2:
        sfPoCreate_(gobj, &frame, move);
        if (sfPoLevel_ == 9) {
            sfPoTargetInit_(gobj, NULL, 3, 1);
        } else {
            sfPoTargetInit_(gobj, NULL, 1, 1);
        }
        gobj->target->kind = 2;
        gobj->target->unkB4 = 4;
        gobj->target->unkB8 = 0;
        sfPoTargetMode_ = 0;
        sfPoTaserHit_ = 0;
        sfPoCASInit_(gobj, sfPoWeapons_[SF_PO_WEAPON(gobj)].holdType);
        sfPoCASJoystickGobjID_ = gobj->id;
        sfPoSniperSetupCamera_();
        sfPoCAS_(gobj->id, 1);
        sfPoPost_(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        if (sfPoHangPc_ != 0) {
            char buf[24];

            sfPoSprintf_(buf, "Hung at 0x%8lX", sfPoHangPc_);
            sfPoTextAddMarker_(gobj->id, buf, 200, 0);
            sfPoUnhang_();
        }
        break;
    case 10:
        sfPoThreat_(gobj);
        sfPoCAS_(gobj->id, 2);
        if (sfPoTaserHit_ != 0) {
            if (sfPoTaserState_ != 0) {
                sfPoTaser_(gobj, 0);
            }
            sfPoTaserHit_ = 1;
            sfPoVibrate_(1, 80, 3);
        }
        if (sfPoSniperMode_ != 0 && SF_PO_WEAPON(gobj) != 19 && SF_PO_WEAPON(gobj) != 20) {
            sfPoAnimateHMD_(gobj->anim);
        }
        sfPoAnimate_(gobj, 1, 0);
        if ((gobj->cas->flags & 0x100002) == 0x100002) {
            gobj->anim->unk00[0xB] |= 1;
        } else {
            gobj->anim->unk00[0xB] &= ~1;
        }
        if ((gobj->cas->flags2 & 0x100) && (sfPoWeapons_[SF_PO_WEAPON(gobj)].holdType != 2 || sfPoCamMode_() == 0)) {
            sfPoWeaponAnim_(gobj)[8] |= 8;
        } else {
            sfPoWeaponAnim_(gobj)[8] &= ~8;
        }
        if (sfPoPushed_ == 0 && (gobj->move->collFlags & 0x40000)) {
            gobj->move->collFlags &= ~0x40000;
        }
        sfPoPushed_ = 0;
        sfPoPost_(10, 2, gobj->id, gobj->id, 0, 0, 0, 0);
        break;    case 11:
        if ((gobj->cas->flags & 0x10) && sfPoTaserState_ == 0 && sfPoSystemState_ == 0 && sfPoSniperOk_ != 0) {
            sfPoTargetMode_ = 0;
            sfPoCAS_(gobj->id, 0xC);
            sfPoCAS_(gobj->id, 0x2B);
            sfPoCamTarget_(0, 0, 0, 0);
            sfPoSniperSetMode_(1);
        } else if (!(gobj->cas->flags & 0x10)) {
            sfPoSniperSetMode_(0);
            sfPoCAS_(gobj->id, 0x2D);
        }
        break;
    case 30:
        if (gobj->cas->flags & 0x2000000) {
            if (SF_PO_NPC_WEAPON(&sfPoInfo_[gobj->id]) != 18
                && !(SF_PO_NPC_WEAPON(&sfPoInfo_[gobj->id]) == 21 && sfPoFlashlight_ == 0)) {
                sfPoCAS_(gobj->id, 0x2B);
            }
        }
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 35:
    case 36:
        sfPoUseInfo_ = msg->id;
        /* FORCED: offset_arithmetic - the target is read through a byte offset (msg + 4) instead of msg->from so the load stays
           after the mUseInfo store (UnfilteredSyphon player.c:596 annotates the same steering); msg->from does not match. */
        sfPoUseTarget_ = *(int32_t *)((uint8_t *)msg + 4);
        break;
    case 25:
        sfPoUseInfo_ = 0;
        sfPoUseTarget_ = -1;
        break;
    case 7:
        sfPoShoot_(gobj, 7);
        break;
    case 8:
        sfPoShoot_(gobj, 8);
        break;
    case 32:
        sfPoGameOver_(-1);
        break;
    case 13:
        rumble = 0xE1;
        r = sfPoRand_();
        /* FORCED: spelled_arithmetic - rand() % 5 written as r - r / 5 * 5 (UnfilteredSyphon player.c:614 annotates the same
           steering: the % form reuses ticks for the quotient); r % 5 does not match. */
        ticks = r - r / 5 * 5;
        shortTicks = ticks + 5;
        if (gobj->healthInfo->damage < 50) {
            rumble = 0x7F;
        }
        sfPoVibrate_(0, 1, (uint8_t)shortTicks);
        sfPoVibrate_(1, rumble, (uint8_t)(ticks + 10));
        if (msg->from != 0xFFFE && msg->from == 0x29A) {
            if (sfPoOnFire_ == 2) {
                sfPoFireMove_(sfPoPlayerOffset_);
                if (gobj->cas->flags & 0x400) {
                    sfPoPost_(13, 4, msg->from, gobj->id, 0, 0, 0, 0);
                    if (gobj->healthInfo->onFire != 0) {
                        sfPoDamage_(-1, -1, gobj->id, 30, 0x4D);
                    } else {
                        sfPoDamage_(-1, -1, gobj->id, 30, 0x10);
                    }
                } else {
                    sfPoOnFire_ = 0;
                }
            } else {
                sfPoPost_(13, 4, msg->from, gobj->id, 0, 0, 0, 0);
                if (sfPoOnFire_ == 0) {
                    sfPoFireShow_(sfPoPlayerOffset_);
                    sfPoOnFire_ = 1;
                }
                if (sfPoNotKilled_) {
                    if (!(gobj->cas->flags & 0x400)) {
                        sfPoDamage_(-1, -1, gobj->id, 60, 0x4D);
                    } else {
                        sfPoOnFire_ = 2;
                    }
                }
                sfPoFireMove_(sfPoPlayerOffset_);
            }
        }
        if (gobj->healthInfo->health <= 0) {
            sfPoJoyDeactivateMenu_(1);
            sfPoWeaponSelect_(0, 0);
            sfPoTaser_(gobj, 0);
        }
        break;
    case 26:
        if (SF_PO_TYPE(msg->from) == 0x20 || sfPoInfo_[msg->from].runtime->npcState == 9) {
            sfPoPushed_ = 1;
            gobj->move->collFlags |= 0x40000;
        }
        break;
    case 37:
        sfPoInfo_[msg->from].runtime->anim->riding = 16;
        if (sfPoSniperMode_ != 0) {
            sfPoCAS_(gobj->id, 0xD);
        }
        sfPoCAS_(gobj->id, 5);
        sfPoJoyDeactivate_();
        sfPoCamElevator_(1, 0, 0);
        sfPoVibrate_(0, 1, 3);
        sfPoTaserHit_ = 1;
        sfPoRiding_ = 1;
        break;
    case 38:
        sfPoInfo_[msg->from].runtime->anim->riding = 0;
        sfPoCamElevator_(0, 0, 0);
        sfPoVibrate_(1, 1, 3);
        sfPoJoyActivate_();
        sfPoTaserHit_ = 0;
        sfPoRiding_ = 0;
        break;
    case 40:
        if (sfPoSniperMode_ == 0) {
            if (sfPoTaserState_ != 0) {
                sfPoTaser_(gobj, 0);
            }
            sfPoCAS_(gobj->id, 0x2E);
        }
        break;
    case 43:
        if (sfPoOnFire_ == 0) {
            if (sfPoCamMode_() != 11) {
                if (sfPoSniperMode_ != 0) {
                    sfPoCAS_(gobj->id, 0xD);
                }
                sfPoTargetMode_ = 0;
                sfPoCamTarget_(0, 0, 0, 0);
                sfPoCamDeath_(1, 9, gobj, 0, NULL, NULL, NULL, 0);
                {
                    SfPoVec offset = { 0x355, 0, 0, 0 };
                    SfPoVec up = { 1, 0, 0, 0 };

                    sfPoCamera_->offset = offset;
                    sfPoCamera_->up = up;
                }
                sfPoCamera_->flag = 1;
                sfPoCamMoveInfo_(sfPoCamera_, 1, 7, 1);
                sfPoCamera_->offset.vx = 288;
                sfPoCamera_->flag = 1;
                sfPoCamMoveInfo_(sfPoCamera_, 1, 5, 1);
            }
            sfPoQueuedXA_(0x2C, gobj->id);
            sfPoRadio_ = 1;
            sfPoShootReleased_ = 1;
        }
        break;
    case 44:
        if (sfPoCamMode_() == 11) {
            primary = sfPoPrimary_();
            sfPoPost_(0x13, 4, primary->id, primary->id, 0, 0, 0, 0);
        } else {
            sfPoCamDeath_(0, 9, gobj, 0, NULL, NULL, NULL, 1);
            sfPoGetBehind_();
            sfPoLetterBox_(0);
            sfPoJoyActivate_();
        }
        if (gobj->cas->flags & 0x80000000) {
            sfPoCAS_(gobj->id, 0x63);
        } else {
            sfPoCAS_(gobj->id, 0x5D);
        }
        sfPoRadio_ = 0;
        break;
    }
#undef msg
#undef SF_PO_TYPE
#undef SF_PO_WEAPON
#undef SF_PO_NPC_WEAPON
}
#endif


/* SF1 unit: demo_map_matches part 8 of 270 */
/* 0x80024190: iPlayerFlashlightChangeState (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Turns the player's flashlight on (EGSDisplayFlashlightOn, its point source SfPlayerFlashlightPointSource and the gun-flash glow, called with two arguments as in retail) or off (the matching off calls, clearing flag 0x10 of the player animation and EndFlash), then calls sub_8008C720 and the optional flashlight-change callback in SfWord_8011694C. The existing retail binding sub_80024190 is kept as a caller alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void iPlayerFlashlightChangeState(uint8_t on)
{
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfPlayerFlashlightPointSource[];
    extern int32_t EGSDisplayFlashlightOff(uint32_t *light);
    extern void sub_8008C720(void);
    extern void sfFlashlightGunFlash(void *owner, int32_t kind) __asm__("EGSAnimGunFlash");
    extern void (*SfWord_8011694C)(int32_t on);

    if (on) {
        EGSDisplayFlashlightOn((uint32_t *)&gPlayerFlashlight);
        EGSDisplayPointSourceOn((uint32_t)(uintptr_t)SfPlayerFlashlightPointSource);
        sfFlashlightGunFlash(*(void **)(gObjPlayer + 8), 666);
    } else {
        EGSDisplayFlashlightOff((uint32_t *)&gPlayerFlashlight);
        EGSDisplayPointSourceOff((uint32_t)(uintptr_t)SfPlayerFlashlightPointSource);
        (*(uint8_t **)(gObjPlayer + 8))[10] &= ~0x10;
        EndFlash(*(int32_t *)(gObjPlayer + 8));
    }
    sub_8008C720();
    if (SfWord_8011694C)
        SfWord_8011694C(on);
}
#endif


/* SF1 unit: game_shape_ports part 4 of 14 */
/* 0x80024278: same instruction shape as this executable EGSMemSetHeap at 0x800DE4EC. Name aligned by demo SIPHON.MAP sha256 a53e94af (order). */
void PlayerSetFlashlightChangeStateCallback(uint32_t address)
{
    extern uint32_t SfWord_8011694C;
    SfWord_8011694C = address;
}


/* SF1 unit: counterpart_matches part 78 of 127 */
/* 0x80024284: PlayerLandCASAnimCB (prototype and demo MAP name). Copies the ground position; for the player plays the footstep sound of the floor material (when there is a floor) and vibrates both pads, otherwise plays the default footstep; with footprint effect 2 it registers left and right footprints. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PlayerLandCASAnimCB(int16_t id)
{
    struct SfLandPos {
        int32_t v[4];
    };
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern uint8_t gSoundFootstep[];
    extern int32_t mFootFx;
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large);
    uint8_t *gobj;
    struct SfLandPos pos;
    int32_t *floor;
    uint8_t *material;

    gobj = *(uint8_t **)((uint8_t *)gameObjectsInfo + id * 76 + 52);
    pos = *(struct SfLandPos *)(*(uint8_t **)(gobj + 12) + 336);
    if (id == gPlayerOffset) {
        floor = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 416) + 60);
        if (floor != 0) {
            material = (uint8_t *)(uintptr_t)(uint32_t)floor[1] - (floor[0] == 4 ? 2 : 13);
            SysPlaySong(0, gSoundFootstep[*material & 0x1F] + 2, (int32_t)(uintptr_t)gobj, 0);
        }
        EGSDeviceControllerVibrate(0, 1, 3);
        EGSDeviceControllerVibrate(1, 200, 3);
    } else {
        SysPlaySong(0, gSoundFootstep[0] + 2, (int32_t)(uintptr_t)gobj, 0);
    }
    if (mFootFx == 2) {
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 28), (int)(uintptr_t)SpriteFootFxTextureGet(0), (int)(uintptr_t)&pos);
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 4), (int)(uintptr_t)SpriteFootFxTextureGet(1), (int)(uintptr_t)&pos);
    }
}


/* SF1 unit: demo_map_matches part 47 of 270 */
/* 0x800243FC: PlayerFootCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Footstep callback: plays the floor-material footstep sound for the player (or a half-volume variant for flagged NPCs), triggers the overlay foot splash and registers footprints when enabled. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerFootCB(int16_t id, int32_t arg1, int32_t arg2, uint8_t right)
{
    typedef struct SfPfcPos { int32_t w[4]; } SfPfcPos;
    extern uint8_t *sfPfcInfos __asm__("gameObjectsInfo");
    extern int32_t sfPfcPlayer __asm__("gPlayerOffset");
    extern int32_t sfPfcFootFx __asm__("mFootFx");
    extern uint8_t sfPfcFootstep[] __asm__("gSoundFootstep");
    extern void sfPfcSplash(int32_t right) __asm__("SfOvlEntry_80148804");
    extern void sfPfcPlaySong(int32_t a, int32_t snd, void *gobj, int32_t d) __asm__("SysPlaySong");
    extern void sfPfcGetVolPan(int32_t a, int32_t snd, void *gobj, int16_t *vol, int16_t *pan) __asm__("SysSoundGetSongVolPan");
    extern void sfPfcPlayVolPan(int32_t a, int32_t snd, int32_t vol, int32_t pan) __asm__("SysPlaySongVolPanPitch");
    extern void *sfPfcFootTex(int32_t left) __asm__("SpriteFootFxTextureGet");
    extern void sfPfcFootprint(void *frame, void *tex, SfPfcPos *pos) __asm__("EGSDisplayRegisterFootprint");
    uint8_t *gobj = *(uint8_t **)(sfPfcInfos + id * 76 + 52);
    uint32_t *floor;
    uint32_t flags;
    int32_t snd;
    int32_t r;

    if (id == sfPfcPlayer) {
        if (!(**(uint32_t **)(gobj + 16) & 0x100000)) {
            floor = *(uint32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 416) + 60);
            if (floor != 0) {
                sfPfcPlaySong(0, sfPfcFootstep[*(uint8_t *)(floor[1] - (floor[0] == 4 ? 2 : 13)) & 0x1F] + (right != 0), gobj, 0);
            }
        }
        if (sfPfcFootFx == 1) {
            sfPfcSplash(right);
        }
    } else {
        flags = **(uint32_t **)(gobj + 16);
        if (!(flags & 0x100000)) {
            r = right != 0;
            snd = sfPfcFootstep[0] + r;
            if (flags & 4) {
                int16_t vol;
                int16_t pan;

                sfPfcGetVolPan(0, snd, gobj, &vol, &pan);
                vol >>= 1;
                sfPfcPlayVolPan(0, snd, vol, pan);
            } else {
                sfPfcPlaySong(0, snd, gobj, 0);
            }
        }
    }
    if (sfPfcFootFx == 2) {
        void *frame;
        void *tex;
        SfPfcPos pos;

        frame = *(void **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + (right ? 28 : 4));
        tex = sfPfcFootTex(right == 0);
        pos = *(SfPfcPos *)(*(uint8_t **)(gobj + 12) + 336);
        sfPfcFootprint(frame, tex, &pos);
    }
}
#endif


