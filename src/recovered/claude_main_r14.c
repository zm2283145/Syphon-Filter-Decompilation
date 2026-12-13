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

/* 0x8002337C: sub_8002337C (prototype player.c PLAYERObjDispatch (SIPHON.MAP); placeholder name kept because the object dispatch table data_data_801028_a4.c refers to it by this name). Player object message dispatcher, 43-entry jump table at 0x80010B58: 2 create (INIT overlay entry 0x80153D88 = prototype func_80025A98, target init, CAS init from the held weapon's hold type, sniper camera, hang marker), 10 update (retail adds the taser-hit rumble, skips the sniper HMD animation for weapons 19/20, and toggles the weapon model's flag 8 from CAS flag 0x100 and the hold type), 11 sniper toggle (retail adds the taser/stream/sniper-allowed tests), 30 (retail skips weapon 18 and weapon 21 without the flashlight), 20-25/35/36 use info, 7/8 shoot, 32 game over, 13 damage rumble and fire (retail damage values and the death hand-off to the menu), 26 push, 37/38 elevator ride (retail rumble and flags), 40, 43/44 radio (retail camera offset/up block). Prototype constructs taken as-is: GOBJINFO_NPC_WEAPON (damage.c) and GOBJ_TYPE (gameobj.h) macros, the msg+4 halfword-target load. The format string and the two camera vectors are compiler-generated .rodata placed before another function's 20-byte constant (0x80010B44, used by sub_800246C0) while the jump table comes after it: the row declares two rodata_slots (literals 0x80010B14/48, jump table 0x80010B58/172). FORCED (spelled_arithmetic, offset_arithmetic; publisher round 10 reclassification): the spelled-out rand() % 5 and the msg+4 byte-offset load are steering forms that the UnfilteredSyphon reconstruction itself annotates as such (player.c lines 596/614); the plain forms (r % 5, msg->from) do not match. See the FORCED comments in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/player.c, used with the author's permission) as orientation; SF3 PLAYERObjDispatch twin consulted. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void sub_8002337C(void *msgArg)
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
    extern void sfPoTargetInit_(SfPoGobj *gobj, void *a, int32_t b, int32_t c) __asm__("sub_80032784");
    extern void sfPoCASInit_(SfPoGobj *gobj, int32_t hold) __asm__("PlayerCASInit");
    extern void sfPoSniperSetupCamera_(void) __asm__("SniperSetupCamera");
    extern void sfPoCAS_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfPoPost_(int32_t msg, int32_t a, int32_t from, int32_t to, int32_t b, int32_t c, int32_t d, int32_t e) __asm__("sub_80015364");
    extern int sfPoSprintf_(char *buf, char *fmt, ...) __asm__("sprintf");
    extern void sfPoTextAddMarker_(uint16_t id, char *text, int32_t time, int32_t flags) __asm__("TextAddMarker");
    extern void sfPoUnhang_(void) __asm__("EGSDeviceUnhang");
    extern void sfPoThreat_(SfPoGobj *gobj) __asm__("sub_8006D610");
    extern void sfPoTaser_(SfPoGobj *gobj, int32_t on) __asm__("sub_80046A74");
    extern void sfPoVibrate_(int32_t port, int32_t a, int32_t b) __asm__("EGSDeviceControllerVibrate");
    extern void sfPoAnimateHMD_(SfPoAnim *anim) __asm__("EGSDisplayAnimateHMD");
    extern void sfPoAnimate_(SfPoGobj *gobj, int32_t a, int32_t b) __asm__("AnimateGobj");
    extern int32_t sfPoCamMode_(void) __asm__("GameCameraGetMode");
    extern uint8_t *sfPoWeaponAnim_(SfPoGobj *gobj) __asm__("SfWeaponPlayerValue_800456AC");
    extern void sfPoCamTarget_(int32_t a, int32_t b, int32_t c, int32_t d) __asm__("GameCameraSetModeFollowAndWatch");
    extern void sfPoSniperSetMode_(int32_t mode) __asm__("SniperSetMode");
    extern void sfPoShoot_(SfPoGobj *gobj, int32_t action) __asm__("sub_80025DFC");
    extern void sfPoGameOver_(int32_t a) __asm__("sub_80017904");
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

/* 0x80046A74: sub_80046A74 (prototype weapon.c WeaponTaser (SIPHON.MAP); placeholder name kept because the existing callers bind it by this name). The taser: on fire picks the target (sniper hit with its bone bits, retail only while no victim is held and with the 0x7FFF/health tests, or the aim target with the retail range field), starts ParticleTaser, damages struck windows (weapon 14 near damage); while the arc holds (state 2, victim NPC flag 0x200) it shocks the victim (action 0x51, fire/sound/burn when the tick counter passes 30.0, sub_8004D044 at 45.0: retail compares the counter as a double), drives the first-person/hang camera modes with a distance-scaled offset (MAX2(MIN(dist * 3 / 4, 128), 16)) and electrocutes; on release or loss (retail stop flag) it restores the camera, retracts, finishes the victim (0x7FFF damage once the counter reaches 30.0) and stops the song. Prototype constructs taken as-is: GOBJ_TYPE (gameobj.h), MIN and MAX2 (gamecam.c), the bone loop. The camera flags are read as gCameraArray[0].flags through a struct view (as the SF2 twin). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/weapon.c, used with the author's permission) as orientation; SF2/SF3 WeaponTaser twins consulted. PS1-only: host builds keep their existing definition. */
#ifdef SF_PS1_MATCHING
void sub_80046A74(void *gobjArg, uint8_t fire)
{
    typedef struct SfWtVec { int32_t vx, vy, vz, pad; } SfWtVec;
    typedef struct SfWtCas { uint32_t flags; uint32_t flags2; uint8_t state; } SfWtCas;
    typedef struct SfWtTarget { int16_t targetId; int16_t pad02; uint32_t flags; uint8_t pad08[80]; int16_t unk58; int16_t unk5A; uint8_t pad5C[2]; int16_t windowId; uint8_t pad60[4]; SfWtVec bonePoint; SfWtVec bodyPoint; } SfWtTarget;
    typedef struct SfWtHealth { uint8_t pad00[8]; int16_t health; } SfWtHealth;
    typedef struct SfWtNpc { uint8_t pad00[32]; uint32_t flags; } SfWtNpc;
    typedef struct SfWtGobj { uint8_t flags0; uint8_t pad01; int16_t id; uint8_t pad04[8]; SfWtVec *move; SfWtCas *cas; SfWtTarget *target; SfWtHealth *healthInfo; SfWtNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfWtGobj;
    typedef struct SfWtInfo { int32_t modelIndex; uint8_t pad04[32]; uint32_t word24; uint8_t pad28[12]; SfWtGobj *runtime; uint8_t pad38[20]; } SfWtInfo;
    typedef struct SfWtModelInfo { int16_t type; uint8_t pad02[18]; } SfWtModelInfo;
    typedef struct SfWtWeapon { uint8_t pad00[20]; uint32_t lo : 6; uint32_t damageNear : 10; uint32_t hi : 16; uint8_t pad18[8]; } SfWtWeapon;
    typedef struct SfWtCamera { uint8_t pad00[0xD1C]; SfWtVec offset; uint8_t pad0D2C[4]; SfWtVec up; uint8_t flag; } SfWtCamera;
    extern SfWtInfo *sfWtInfo_ __asm__("gameObjectsInfo");
    extern SfWtModelInfo *sfWtModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfWtWeapon sfWtWeapons_[] __asm__("gWeaponInfo");
    extern int32_t sfWtPlayerOffset_ __asm__("gPlayerOffset");
    extern int16_t sfWtTaserState_ __asm__("particleTaserState");
    extern int32_t sfWtSniperMode_ __asm__("gSniperMode");
    extern uint32_t sfWtBonesHit_ __asm__("gSniperBonesHit");
    extern uint32_t sfWtWindowCount_ __asm__("SfWord_80115EA4");
    extern SfWtGobj *sfWtWindows_[] __asm__("sWindowArray");
    extern SfWtCamera *sfWtCamera_ __asm__("gCamera");
    extern SfWtGobj *sfWtPlayer_ __asm__("gObjPlayer");
    extern struct SfWtCamSlotRow { uint8_t pad00[6]; uint16_t flags; uint8_t pad08[152]; } sfWtCams_[] __asm__("gCameraArray");
    extern uint8_t sfWtCamSlot_[] __asm__("SfTaserCameraSlot");
    extern void (*sfWtHitCallback_)(int32_t id) __asm__("SfWeaponTaserHitNpcCallback");
    extern int16_t sfWtSong_ __asm__("SfHalf_80115FC4");
    extern int32_t sfWtTicks_ __asm__("SfWord_80115FC8");
    extern int16_t sfWtGobjID_ __asm__("gTaserGobjID");
    extern uint8_t sfWtReady_ __asm__("SfByte_80116A74");
    extern SfWtVec *sfWtSniperGetTarget_(int32_t *outId) __asm__("SniperGetTarget");
    extern void sfWtDirOff_(int32_t a, int32_t b) __asm__("JoystickDirInputDeactivate");
    extern void sfWtSetTarget_(SfWtGobj *target, int32_t bone) __asm__("ParticleTaserSetTarget");
    extern void sfWtParticle_(SfWtVec *aim) __asm__("ParticleTaser");
    extern void sfWtRetract_(void) __asm__("ParticleTaserRetract");
    extern void sfWtDamagedByPC_(int32_t id) __asm__("sub_80066D74");
    extern void sfWtFlak_(int32_t id) __asm__("DamageShowFlakJacketMsg");
    extern void sfWtDamage_(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type) __asm__("DamageGOBJ");
    extern int32_t sfWtPlaySong_(int32_t a, int32_t song, void *gobj, int32_t d) __asm__("SysPlaySong");
    extern void sfWtStopSong_(int32_t a, int32_t song) __asm__("SysStopSong");
    extern void sfWtCAS_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfWtSound_(int32_t a, int32_t id, void *c, int32_t d) __asm__("NPCSoundGobj");
    extern void sfWtDistXZ_(SfWtVec *a, SfWtVec *b, int32_t *out) __asm__("EGSGeometryINT_GetXZDistancePoint2Point");
    extern void sfWtDist_(SfWtVec *a, SfWtVec *b, int32_t *out) __asm__("EGSGeometryINT_GetDistancePointToPoint");
    extern void sfWtNormal_(SfWtVec *in, SfWtVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfWtRotate_(SfWtVec *in, SfWtVec *angle, SfWtVec *out) __asm__("EGSGeometry_VectorRotateYXZ");
    extern int32_t sfWtFIXMul_(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern uint8_t sfWtCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfWtCamFirstPerson_(int32_t on, SfWtGobj *primary, SfWtVec *pos, void *slot, int32_t arg4) __asm__("GameCameraSetModeFirstPerson");
    extern void sfWtCamHang_(int32_t on, SfWtGobj *a, SfWtGobj *b, int32_t c) __asm__("GameCameraSetModeHang");
    extern void sfWtCamMoveInfo_(SfWtCamera *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    extern void sfWtGetBehind_(void) __asm__("GameCameraRequestGetBehind");
    extern int sfWtRand_(void) __asm__("rand");
    extern void sfWtFireShow_(int32_t id) __asm__("NPCPutFireOnNPCShow");
    extern void sfWtBurn_(int32_t id) __asm__("sub_80056698");
    extern void sfWtTaserEnd_(void) __asm__("sub_8004D044");
    extern void sfWtElectrocute_(SfWtGobj *gobj) __asm__("sub_8007EFD0");
/* prototype gameobj.h GOBJ_TYPE and gamecam.c MIN / MAX2, as-is */
#define SF_WT_TYPE(id) ((id) != 0x29A ? sfWtModelInfo_[sfWtInfo_[id].modelIndex].type : 0x29A)
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define gobj ((SfWtGobj *)gobjArg)
    SfWtGobj *target;
    SfWtGobj *hit;
    SfWtVec *aim;
    int32_t hitId;
    int32_t bone;
    uint32_t bits;
    int32_t b;
    uint32_t i;
    int32_t id;
    int32_t stop = 0;
    if (fire) {
        if (sfWtTaserState_ == 0 && sfWtReady_ != 0) {
            sfWtTicks_ = -1;
            sfWtReady_ = 0;
            target = NULL;
            if (sfWtSniperMode_ != 0 && sfWtGobjID_ == -1) {
                aim = sfWtSniperGetTarget_(&hitId);
                sfWtDirOff_(-1, 0);
                if (hitId >= 0) {
                    target = sfWtInfo_[hitId].runtime;
                }
                if (target != NULL &&
                    ((target->id != sfWtPlayerOffset_ && !(sfWtInfo_[target->id].word24 & 0x4000)) ||
                     (sfWtBonesHit_ & 1) || !(sfWtBonesHit_ & 0x6000)) &&
                    !(target->cas->flags & 0x400) &&
                    (target->npc == NULL || !(target->npc->flags & 2)) && SF_WT_TYPE(hitId) != 2 &&
                    target->healthInfo->health != 0x7FFF && target->healthInfo->health > 0) {
                    bone = -1;
                    sfWtGobjID_ = hitId;
                    bits = sfWtBonesHit_;
                    for (b = 0; b < 15; b++) {
                        if (bits & 1) {
                            bone = b;
                            break;
                        }
                        bits >>= 1;
                    }
                    sfWtSetTarget_(target, bone);
                    sfWtParticle_(aim);
                    sfWtDamagedByPC_(sfWtGobjID_);
                    sfWtPlayer_->target->targetId = hitId;
                    if (sfWtHitCallback_ != NULL) {
                        sfWtHitCallback_(target->id);
                    }
                } else {
                    sfWtGobjID_ = -1;
                    sfWtParticle_(aim);
                    if (hitId >= 0 &&
                        (sfWtInfo_[hitId].runtime->id == sfWtPlayerOffset_ ||
                         (sfWtInfo_[sfWtInfo_[hitId].runtime->id].word24 & 0x4000))) {
                        sfWtFlak_(hitId);
                    }
                }
                if (sfWtWindowCount_ != 0) {
                    for (i = 0; i < sfWtWindowCount_; i++) {
                        id = sfWtWindows_[i]->id;
                        if (SF_WT_TYPE(id) != 0x6D) {
                            sfWtDamage_(sfWtPlayerOffset_, sfWtPlayerOffset_, id, sfWtWeapons_[14].damageNear, 0xF);
                        }
                    }
                }
            } else {
                if (gobj->target->targetId >= 0 && gobj->target->unk58 > 0 && sfWtGobjID_ == -1) {
                    hit = sfWtInfo_[gobj->target->targetId].runtime;
                    if ((uint32_t)(hit->npcState - 1) < 2 && hit->healthInfo->health > 0 && !(hit->cas->flags & 0x400) &&
                        (hit->npc == NULL || !(hit->npc->flags & 2)) && hit->target->targetId >= 0 &&
                        SF_WT_TYPE(hit->target->targetId) != 2) {
                        if (hit->id != sfWtPlayerOffset_ && !(sfWtInfo_[hit->id].word24 & 0x4000)) {
                            target = hit;
                            if (sfWtHitCallback_ != NULL) {
                                sfWtHitCallback_(hit->id);
                            }
                        } else {
                            sfWtFlak_(hit->id);
                        }
                    }
                }
                if (target != NULL) {
                    sfWtSetTarget_(target, -1);
                    sfWtGobjID_ = target->id;
                    sfWtParticle_(&gobj->target->bonePoint);
                } else if (gobj->target->flags & 2) {
                    sfWtParticle_(&gobj->target->bonePoint);
                } else {
                    sfWtParticle_(&gobj->target->bodyPoint);
                }
                id = gobj->target->windowId;
                if (id >= 0 && SF_WT_TYPE(id) != 0x6D) {
                    sfWtDamage_(sfWtPlayerOffset_, sfWtPlayerOffset_, id, sfWtWeapons_[14].damageNear, 0xF);
                }
            }
            sfWtPlaySong_(1, 0x11, gobj, 0);
        } else if (sfWtTaserState_ == 2) {
            if (sfWtGobjID_ != -1 && sfWtInfo_[sfWtGobjID_].runtime->npc != NULL &&
                (sfWtInfo_[sfWtGobjID_].runtime->npc->flags & 0x200)) {
                if (sfWtTicks_ == -1) {
                    if (sfWtInfo_[sfWtGobjID_].runtime->healthInfo->health > 0) {
                        sfWtCAS_(sfWtGobjID_, 0x51);
                        sfWtSound_(1, sfWtGobjID_, NULL, 0xC80);
                        sfWtTicks_ = 0;
                    }
                } else {
                    if (sfWtSniperMode_ == 0) {
                        SfWtVec from;
                        SfWtVec to;
                        SfWtVec dir;
                        SfWtVec out;
                        SfWtVec cam;
                        SfWtVec rot = { 0, 0x11C, 0, 0 };
                        int32_t dist;
                        SfWtGobj *vic;
                        uint8_t close;

                        vic = sfWtInfo_[sfWtGobjID_].runtime;
                        close = 0;
                        if (vic->cas->state == 2 || (vic->cas->flags & 0x100000)) {
                            close = 1;
                        }
                        from = *gobj->move;
                        to = *vic->move;
                        sfWtDistXZ_(&from, &to, &dist);
                        dir.vx = from.vx - to.vx;
                        dir.vy = from.vy - to.vy;
                        dir.vz = from.vz - to.vz;
                        sfWtNormal_(&dir, &dir);
                        sfWtRotate_(&dir, &rot, &out);
                        cam.vx = sfWtFIXMul_(out.vx, MAX2(MIN(dist * 3 / 4, 128), 16));
                        cam.vy = sfWtFIXMul_(out.vy, MAX2(MIN(dist * 3 / 4, 128), 16));
                        cam.vz = sfWtFIXMul_(out.vz, MAX2(MIN(dist * 3 / 4, 128), 16));
                        sfWtDist_(&from, &to, &dist);
                        cam.vx += from.vx;
                        cam.vy += from.vy;
                        cam.vz += from.vz;
                        cam.vy += 0xA0;
                        if (!sfWtCheckMode_(10) && !sfWtCheckMode_(5)) {
                            if ((dist < 0x141 && (sfWtRand_() & 1)) || (dist < 0x1E1 && close)) {
                                sfWtCamFirstPerson_(1, gobj, &cam, sfWtCamSlot_, 1);
                            } else {
                                sfWtCamHang_(1, vic, gobj, 1);
                                if (dist < 0x141 || close) {
                                    sfWtCamera_->offset.vx = 0x9C;
                                    sfWtCamera_->flag = 1;
                                    sfWtCamMoveInfo_(sfWtCamera_, 1, 5, 1);
                                }
                            }
                            sfWtCams_[0].flags |= 0x40;
                        }
                    } else {
                        sfWtDirOff_(-1, 0);
                    }
                    if (sfWtTicks_++ == 30.0) {
                        sfWtFireShow_(sfWtGobjID_);
                        sfWtSound_(1, sfWtGobjID_, NULL, 0x3E80);
                        sfWtBurn_(sfWtGobjID_);
                    } else if (sfWtTicks_ == 45.0) {
                        sfWtTaserEnd_();
                    }
                    if (sfWtSong_ == -1) {
                        sfWtSong_ = sfWtPlaySong_(1, 0x19, sfWtInfo_[sfWtGobjID_].runtime, 0);
                    }
                    sfWtElectrocute_(sfWtInfo_[sfWtGobjID_].runtime);
                    if (gobj->target->unk5A == sfWtGobjID_ && !(gobj->target->flags & 2)) {
                        stop = 1;
                    }
                }
            } else {
                stop = 1;
            }
        }
        if (sfWtReady_ != 0) {
            sfWtDirOff_(-1, 0);
        }
    } else {
        sfWtReady_ = 1;
        stop = 1;
    }
    if (stop) {
        if (sfWtTaserState_ != 0) {
            if (sfWtSniperMode_ == 0) {
                uint8_t behind = 0;

                if (sfWtCheckMode_(10) || sfWtCheckMode_(5)) {
                    behind = 1;
                }
                sfWtCamFirstPerson_(0, gobj, NULL, sfWtCamSlot_, 1);
                sfWtCamHang_(0, gobj, NULL, 1);
                if (behind) {
                    sfWtGetBehind_();
                }
                sfWtCams_[0].flags &= ~0x40;
            }
            sfWtRetract_();
            if (sfWtGobjID_ != -1) {
                if (sfWtInfo_[sfWtGobjID_].runtime->healthInfo->health > 0) {
                    if (sfWtTicks_ >= 30.0) {
                        sfWtDamage_(gobj->id, gobj->id, sfWtGobjID_, 0x7FFF, 0x52);
                    } else {
                        sfWtCAS_(sfWtGobjID_, 0x53);
                    }
                }
                sfWtGobjID_ = -1;
            }
            sfWtDirOff_(0, 0);
            sfWtTicks_ = -1;
        }
        if (sfWtSong_ != -1) {
            sfWtStopSong_(1, sfWtSong_);
            sfWtSong_ = -1;
        }
    }
#undef gobj
#undef MAX2
#undef MIN
#undef SF_WT_TYPE
}
#endif

/* 0x8008EDEC: sub_8008EDEC (prototype pickup.c DOORObjDispatch (SIPHON.MAP); placeholder name kept because the object dispatch table data_data_801028_a4.c refers to it by this name). Door object message dispatcher (41-entry message table and a 121-entry door-type table, both in the rodata slot 0x80012EB0): 10 activate (sub_8008E764), 6/5 collision boxes, 26 touch (retail adds the lift-door path test: PathGetPoint 0/1 heights against the move direction, door and toucher heights, then flips the path point/direction and toggles type-7 flags), 13 damage, 18/19 use messages, 20/21/24 open (retail: type-126 doors also call sub_8008E3BC, linked doors are activated through sub_8008E764 with their own type, type 62 rotates and plays song 27), 27, 41 save state (retail tests flag 0x40 for the path point), 42 restore (retail: flag 8 clears into flag 1, path doors restore point/direction, other doors rotate +-0x400 by flag 2), 2 INIT overlay create 0x8014F04C. Prototype constructs taken as-is: GOBJ_TYPE (gameobj.h), the *(u32 *)gobj flag-word test (object.c form), the explicit memset of the rotation vector. NOTE: retail's door-type switch is a jump table over 6..126, which gcc only emits with at least 12 case labels; the prototype lists 11, so one extra label falling into the break group is required - written as case 7 (a door type this routine tests elsewhere); any unused value in range gives the same bytes. FORCED (dummy_case; publisher round 10 reclassification on the orchestrator ruling): see the FORCED comment at case 0x7. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/pickup.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void sub_8008EDEC(void *msgArg)
{
    typedef struct SfDoVec { int32_t vx, vy, vz, pad; } SfDoVec;
    typedef struct SfDoMsg { uint16_t id; uint16_t pad02; int32_t from; int32_t to; void *data[2]; } SfDoMsg;
    typedef struct SfDoFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfDoFrame;
    typedef struct SfDoAnim { uint8_t unk00[12]; SfDoFrame *frame; } SfDoAnim;
    typedef struct SfDoMove { uint8_t pad00[128]; SfDoVec rot; uint8_t pad90[96]; SfDoVec unkF0; uint8_t pad100[100]; int32_t point; uint8_t pad168[4]; int32_t dir; } SfDoMove;
    typedef struct SfDoHealth { uint8_t pad00[8]; int16_t health; } SfDoHealth;
    typedef struct SfDoGobj { uint8_t flags0; uint8_t flags1; int16_t id; uint8_t pad04[4]; SfDoAnim *anim; SfDoMove *move; uint8_t pad10[8]; SfDoHealth *healthInfo; uint8_t pad1C[4]; uint8_t unk20[2]; uint8_t npcState; uint8_t flags23; } SfDoGobj;
    typedef struct SfDoInfo { int32_t modelIndex; uint8_t pad04[44]; int32_t refId; SfDoGobj *runtime; uint8_t pad38[20]; } SfDoInfo;
    typedef struct SfDoModelInfo { int16_t type; uint8_t pad02[18]; } SfDoModelInfo;
    extern SfDoInfo *sfDoInfo_ __asm__("gameObjectsInfo");
    extern SfDoModelInfo *sfDoModelInfo_ __asm__("gameObjectsModelInfo");
    extern int32_t sfDoPlayerOffset_ __asm__("gPlayerOffset");
    extern void sfDoActivate_(SfDoGobj *door, int32_t type) __asm__("sub_8008E764");
    extern void sfDoOpen_(SfDoGobj *door) __asm__("sub_8008E3F0");
    extern void sfDoOpenSpecial_(SfDoGobj *door) __asm__("sub_8008E3BC");
    extern void sfDoLink_(SfDoGobj *door, int32_t from) __asm__("sub_8008E280");
    extern void sfDoCreate_(SfDoGobj *door, int32_t type) __asm__("SfOvlEntry_8014F04C");
    extern void sfDoAddBullet_(SfDoGobj *g, int32_t a, int32_t b, int32_t c) __asm__("CobjAddBulletCollisionBoxGobj");
    extern void sfDoAddBox_(SfDoGobj *g, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("CobjAddCollisionBoxGobj");
    extern void sfDoRemoveBullet_(SfDoGobj *g) __asm__("CobjRemoveBulletCollisionBoxGobj");
    extern void sfDoRemoveBox_(SfDoGobj *g) __asm__("CobjRemoveCollisionBoxGobj");
    extern void sfDoPost_(int32_t msg, int32_t a, int32_t from, int32_t to, int32_t b, int32_t c, int32_t d, int32_t e) __asm__("sub_80015364");
    extern void sfDoPathGetPoint_(SfDoGobj *g, int32_t i, SfDoVec *out) __asm__("PathGetPoint");
    extern void sfDoPathSet_(SfDoGobj *g, int32_t point) __asm__("PathSetPositionToPoint");
    extern void sfDoShowDetail_(SfDoAnim *anim) __asm__("EGSAnimShowDetailDef");
    extern void sfDoRemoveDamage_(SfDoGobj *g) __asm__("EGSDisplayRemoveDamage");
    extern void sfDoRemoveHoles_(SfDoGobj *g) __asm__("ObjectRemoveAndIgnoreBulletHoles");
    extern void sfDoAddUse_(int32_t id, int32_t a) __asm__("PickupAddUseMsg");
    extern void sfDoRemoveUse_(int32_t id) __asm__("PickupRemoveUseMsg");
    extern void sfDoMoveAdd_(SfDoGobj *g) __asm__("MovementAddGobj");
    extern int32_t sfDoPlaySong_(int32_t a, int32_t song, void *g, int32_t d) __asm__("SysPlaySong");
    extern void sfDoRotateLocal_(SfDoFrame *f, SfDoVec *r) __asm__("EGSFrameRotateLocalYXZ");
    extern void sfDoSetRotation_(SfDoFrame *f, int32_t a, SfDoVec *r) __asm__("EGSFrameSetRotationYXZ");
/* prototype gameobj.h GOBJ_TYPE, as-is */
#define SF_DO_TYPE(id) ((id) != 0x29A ? sfDoModelInfo_[sfDoInfo_[id].modelIndex].type : 0x29A)
#define msg ((SfDoMsg *)msgArg)
    SfDoVec p0;
    SfDoVec p1;
    SfDoVec rot;
    SfDoVec pos;
    SfDoGobj *door = sfDoInfo_[msg->to].runtime;
    int32_t type = SF_DO_TYPE(door->id);
    int32_t ref;
    SfDoGobj *linked;
    int32_t state;
    int32_t *dst;
    switch (msg->id) {
    case 10:
        if (!(door->flags0 & 0x10)) {
            sfDoActivate_(door, type);
        }
        break;
    case 6:
        if (!(door->flags1 & 0x80)) {
            sfDoAddBullet_(door, 1, 0, (door->unk20[0] >> 4) & 1);
        }
        sfDoAddBox_(door, 1, 0, 1, 1);
        break;
    case 5:
        if (!(door->flags1 & 0x80)) {
            sfDoRemoveBullet_(door);
        }
        sfDoRemoveBox_(door);
        break;
    case 26:
        if ((door->flags1 & 7) != 4) {
            sfDoPost_(0x1A, 4, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
        }
        if (type != 0x7E && (*(uint32_t *)door & 0x8048) == 0x48) {
            SfDoGobj *other = sfDoInfo_[msg->from].runtime;

            if (door->flags0 & 0x80) {
                SfDoMove *move = door->move;

                sfDoPathGetPoint_(door, 0, &p0);
                sfDoPathGetPoint_(door, 1, &p1);
                if ((p0.vy < p1.vy && move->dir == 1) || (p1.vy < p0.vy && move->dir == 0)) {
                    rot.vx = door->anim->frame->t[0];
                    rot.vy = door->anim->frame->t[1];
                    rot.vz = door->anim->frame->t[2];
                    rot.vy = -rot.vy;
                    pos.vx = other->anim->frame->t[0];
                    pos.vy = other->anim->frame->t[1];
                    pos.vz = other->anim->frame->t[2];
                    pos.vy = -pos.vy;
                    if (pos.vy < rot.vy) {
                        door->flags0 &= 0x7F;
                        if (move->dir == 0) {
                            move->point = 0;
                            move->dir = 1;
                        } else {
                            move->point = 1;
                            move->dir = 0;
                        }
                        if (type == 7) {
                            door->flags0 ^= 5;
                        }
                    }
                }
            }
        }
        break;
    case 13:
        if (door->healthInfo->health <= 0 && (door->unk20[0] & 0x10)) {
            if (door->anim->unk00[0xA] & 8) {
                sfDoShowDetail_(door->anim);
                sfDoRemoveDamage_(door);
            } else {
                door->flags23 |= 2;
                sfDoRemoveHoles_(door);
            }
        }
        break;
    case 18:
        if (!(door->flags0 & 0x10)) {
            if (!(door->flags0 & 0x20) && type != 0x61 && type != 0x54) {
                sfDoPost_(0x18, 3, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
            }
        } else {
            sfDoAddUse_(door->id, 3);
        }
        break;
    case 19:
        if (!(door->flags0 & 0x20)) {
            if (!(door->flags0 & 0x10)) {
                if (type != 0x61 && type != 0x54) {
                    sfDoPost_(0x19, 3, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
                }
            } else {
                sfDoRemoveUse_(door->id);
            }
        }
        break;
    case 20:
        if ((door->flags0 & 8) && (type == 7 || type == 0x3B)) {
            break;
        }
        if (type == 0x61 || type == 0x54) {
            door->flags0 &= ~0x10;
            door->flags23 |= 2;
            door->healthInfo->health = -1;
            break;
        }
        /* fall through */
    case 21:
        door->flags0 |= 8;
        if (!(door->flags1 & 0x80)) {
            sfDoRemoveHoles_(door);
        }
        if (type != 0x3E) {
            sfDoOpen_(door);
            if (type == 0x7E) {
                sfDoOpenSpecial_(door);
            }
            sfDoActivate_(door, type);
            break;
        }
        /* fall through */
    case 24:
        if (door->flags0 & 0x10) {
            break;
        }
        sfDoOpen_(door);
        switch (type) {
        case 0x49:
        case 0x71:
        case 0x76:
        case 0x60:
        case 0xA:
        case 0x6:
        case 0x7E:
            sfDoLink_(door, msg->from);
            ref = door->id;
            while ((ref = sfDoInfo_[ref].refId) != -1) {
                linked = sfDoInfo_[ref].runtime;
                if (linked != NULL && linked->npcState == 9) {
                    linked->flags0 |= 0x28;
                    sfDoLink_(linked, msg->from);
                    if (!(linked->flags1 & 0x80)) {
                        sfDoRemoveHoles_(linked);
                    }
                    if (type == 0x7E) {
                        sfDoOpenSpecial_(door);
                    }
                    sfDoActivate_(linked, SF_DO_TYPE(ref));
                }
            }
            break;
        case 0x3E:
            if (door->flags0 & 0x20) {
                return;
            }
            door->flags1 = (door->flags1 & ~7) | 2;
            sfDoMoveAdd_(door);
            rot.vy = 0;
            rot.vz = 0;
            rot.vx = 0x44444;
            door->move->unkF0.vx += rot.vx;
            door->move->unkF0.vy += rot.vy;
            door->move->unkF0.vz += rot.vz;
            sfDoPlaySong_(0, 0x1B, door, 0);
            break;
        /* FORCED: dummy_case - an extra no-effect label in the break group: gcc 2.7.2 emits retail's 6..126 jump table only with
           >= 12 case labels and the prototype lists 11; the value 7 is unverifiable (any unused value in range gives the same bytes).
           Natural 11-label form: compare tree, 2,892 B, 310/723 words. */
        case 0x7:
        case 0x3B:
        case 0x54:
        case 0x61:
            break;
        }
        door->flags0 |= 0x28;
        if (!(door->flags1 & 0x80)) {
            sfDoRemoveHoles_(door);
        }
        if (msg->id == 0x18) {
            sfDoPost_(0x19, 3, door->id, sfDoPlayerOffset_, 0, 0, 0, 0);
        }
        sfDoActivate_(door, type);
        break;
    case 27:
        if (door->flags0 & 0x10) {
            door->flags0 &= ~0x10;
        }
        break;    case 41:
        state = (door->flags23 >> 1) & 1;
        dst = (int32_t *)msg->data[0];
        if (door->flags0 & 0x40) {
            state |= door->move->point << 16;
        }
        *dst = state;
        if ((door->flags0 & 1) && type != 0x3E) {
            door->flags0 ^= 2;
        }
        *(int16_t *)msg->data[1] = door->flags0 | (door->flags1 << 8);
        if ((door->flags0 & 1) && type != 0x3E) {
            door->flags0 ^= 2;
        }
        break;
    case 42:
        if (*(int16_t *)msg->data[0] != 0) {
            door->flags23 |= 2;
        } else if (door->healthInfo->health <= 0 && (door->anim->unk00[0xA] & 8)) {
            sfDoShowDetail_(door->anim);
        }
        door->flags0 = ((uint8_t *)msg->data[1])[0];
        door->flags1 = ((uint8_t *)msg->data[1])[1];
        if (type != 0x3E) {
            if (door->flags0 & 8) {
                door->flags0 = (door->flags0 & ~8) ^ 1;
            }
            if (door->flags0 & 0x40) {
                door->move->point = ((int16_t *)msg->data[0])[1];
                door->move->dir = door->move->point != 0;
                sfDoPathSet_(door, door->move->point);
            } else if (door->flags0 & 1) {
                memset(&pos, 0, sizeof(pos));
                pos.vx = 0;
                pos.vy = !(door->flags0 & 2) ? -0x400 : 0x400;
                pos.vz = 0;
                rot = pos;
                sfDoRotateLocal_(door->anim->frame, &rot);
                door->flags0 ^= 2;
            }
        } else if (door->flags0 & 1) {
            door->flags1 = (door->flags1 & ~7) | 4;
            rot = door->move->rot;
            rot.vx += 0x3F4;
            if (rot.vx > 0x800) {
                rot.vx -= 0x1000;
            } else if (rot.vx < -0x800) {
                rot.vx += 0x1000;
            }
            sfDoSetRotation_(door->anim->frame, 0, &rot);
        }
        break;
    case 2:
        sfDoCreate_(door, type);
        break;
    }
#undef msg
#undef SF_DO_TYPE
}
#endif
