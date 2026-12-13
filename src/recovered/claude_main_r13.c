/* Claude match-main round 13 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40, each started from its
   MrSapps/UnfilteredSyphon prototype counterpart. Kept in its own translation unit so block-scope views do not collide with
   the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8003F634: sub_8003F634 (prototype interface.c func_8003FBE4, a static with no MAP entry; called by InterfaceUpdate). Target cursor update: targeting comes from the player's target id (target mode only); retail adds the sniper-cursor condition (sniper mode 1 and the player not in CAS state 8, or in state 8 with CAS flag 0x200000 and holding neither weapon 19 nor 20, using the prototype cobj.c HMDLOS_WEAPON form of the weapon lookup with the player's own weapon from gCurrentWeapon). While a cursor is wanted and the player lives it creates/switches the cursor (sub_8003E6E0 / iDeleteTargetCursor), aims it at the target (sub_8003F2F0) or at SniperGetTarget (retail: one call that also returns the sniper target id), clamps it (sub_8003F4B0) and marks it fresh when it moved more than 16 units; otherwise it fades it (sub_8003E908(-1)) and keeps the last position. Then projects the point and lays the cursor out (sub_8003E984 for mode 1; mode 2 = retail sub_8003EE3C with a size from sub_800D0028 of the sniper target's model, 0 without one) and recolours the twelve cursor lines with a random flicker. The recolour loop is the prototype's byte-offset loop (i = 0x108 down to 0 by 0x18 over the colour words, taken as-is). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void sub_8003F634(void)
{
    typedef struct SfTuCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfTuCas;
    typedef struct SfTuTarget { int16_t targetId; } SfTuTarget;
    typedef struct SfTuHealth { uint8_t pad00[8]; int16_t health; } SfTuHealth;
    typedef struct SfTuAnim { uint8_t pad00[8]; uint8_t *hmd; } SfTuAnim;
    typedef struct SfTuGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; SfTuCas *cas; SfTuTarget *target; SfTuHealth *healthInfo; } SfTuGobj;
    typedef struct SfTuInfo { uint8_t pad00[0x24]; union { uint8_t weapon; uint32_t flags; } w24; uint8_t pad28[12]; SfTuAnim *runtime; uint8_t pad38[20]; } SfTuInfo;
    extern SfTuInfo *sfTuInfo_ __asm__("gameObjectsInfo");
    extern SfTuGobj *sfTuPlayer_ __asm__("gObjPlayer");
    extern int32_t sfTuPlayerOffset_ __asm__("gPlayerOffset");
    extern int32_t sfTuCurrentWeapon_ __asm__("gCurrentWeapon");

    /* Weapon an object carries (prototype cobj.c HMDLOS_WEAPON) */
    #define SF_TU_NPC_WEAPON(id)                                                              \
        (sfTuInfo_[id].w24.weapon != 0                                                          \
             ? sfTuInfo_[id].w24.weapon                                                         \
             : ((sfTuInfo_[id].w24.flags & 0x3000) != 0x1000 ? ((sfTuInfo_[id].w24.flags & 0x3000) == 0x2000 ? 20 : 0) : 19))
    #define SF_TU_PLAYER_WEAPON() \
        (sfTuPlayer_->id != sfTuPlayerOffset_ ? SF_TU_NPC_WEAPON(sfTuPlayer_->id) : sfTuCurrentWeapon_)
    typedef struct SfTuLine { int32_t link; int32_t depth; uint32_t tag; int32_t color; int32_t xy0; int32_t xy1; } SfTuLine;
    extern uint8_t sfTuTargetMode_ __asm__("SfByte_80116B7C");
    extern int32_t sfTuSniperMode_ __asm__("gSniperMode");
    extern int16_t sfTuCursorMode_ __asm__("SfHalf_801169EE");
    extern int16_t sfTuCursorX_ __asm__("mTargetCursorPosition");
    extern int16_t sfTuCursorY_ __asm__("SfHalf_801169EA");
    extern int16_t sfTuCursorZ_ __asm__("SfHalf_801169EC");
    extern int32_t sfTuCursorScale_ __asm__("SfTargetCursorActive");
    extern void **sfTuCamera_ __asm__("gCamera");
    extern SfTuLine sfTuLines_[36] __asm__("SfTargetCursorPolys");
    extern void sub_8003E6E0(int32_t targeting);
    extern void iDeleteTargetCursor(void);
    extern int32_t sub_8003E908(int32_t step);
    extern void sub_8003F2F0(SfTcVec *pos);
    extern SfTcVec *sfTuSniperTarget_(int32_t *id) __asm__("SniperGetTarget");
    extern void sfTuToScreen_(SfTcVec *in, void *display, SfTcVec *out) __asm__("EGSDisplayTransformWorldPointToScreen");
    extern void sub_8003E984(SfTcVec *pos, int32_t fresh);
    extern void sub_8003F4B0(SfTcVec *pos);
    extern void sub_8003EE3C(SfTcVec *pos, int32_t fresh, int32_t size);
    SfTcVec pos;
    SfTcVec *aim;
    int32_t targeting = 0;
    int32_t sniper;
    int32_t fresh;
    int32_t targetId;
    int32_t r;
    int32_t c;
    int32_t i;

    if (sfTuTargetMode_) {
        targeting = (uint32_t)~sfTuPlayer_->target->targetId >> 31;
    }
    sniper = 0;
    if (sfTuSniperMode_ == 1 &&
        (sfTuPlayer_->cas->active != 8 ||
         ((sfTuPlayer_->cas->flags & 0x200000) && SF_TU_PLAYER_WEAPON() != 19 && SF_TU_PLAYER_WEAPON() != 20))) {
        sniper = 1;
    }
    fresh = 0;
    targetId = -1;
    if ((targeting || sniper) && sfTuPlayer_->healthInfo->health > 0) {
        if ((targeting || sniper) && sfTuCursorMode_ == 0) {
            sub_8003E6E0(targeting);
        } else if (targeting) {
            if (sfTuCursorMode_ == 2) {
                iDeleteTargetCursor();
                sub_8003E6E0(1);
            }
        } else if (sfTuCursorMode_ == 1) {
            iDeleteTargetCursor();
            sub_8003E6E0(0);
        }
        if (sfTuCursorMode_) {
            sub_8003E908(1);
            if (targeting) {
                sub_8003F2F0(&pos);
            } else {
                aim = sfTuSniperTarget_(&targetId);
                pos.vx = aim->vx;
                pos.vy = aim->vy;
                pos.vz = aim->vz;
            }
            if (targeting && sfTuCursorScale_ >= 4) {
                sub_8003F4B0(&pos);
            }
            if ((uint32_t)(pos.vx - sfTuCursorX_ + 16) < 33 && (uint32_t)(pos.vy - sfTuCursorY_ + 16) < 33 &&
                (uint32_t)(pos.vz - sfTuCursorZ_ + 16) < 33) {
                if (sfTuCursorScale_ < 4) {
                    fresh = 1;
                }
            } else {
                sfTuCursorX_ = pos.vx;
                sfTuCursorY_ = pos.vy;
                sfTuCursorZ_ = pos.vz;
                fresh = 1;
            }
        }
    } else {
        if (!sub_8003E908(-1)) {
            return;
        }
        fresh = 1;
        pos.vx = sfTuCursorX_;
        pos.vy = sfTuCursorY_;
        pos.vz = sfTuCursorZ_;
    }
    sfTuToScreen_(&pos, *sfTuCamera_, &pos);
    pos.vy = -pos.vy;
    if (sfTuCursorMode_) {
        if (sfTuCursorMode_ == 1) {
            sub_8003E984(&pos, fresh);
        } else {
            sub_8003EE3C(&pos, fresh, targetId < 0 ? 0 : (int16_t)sub_800D0028(sfTuInfo_[targetId].runtime->hmd));
        }
        r = rand() & 0x1F;
        c = ((r + 0x21) << 16) | ((r | 0xE0) << 8) | (r + 0x21) | 0x40000000;
        for (i = 0x108; i >= 0; i -= 0x18) {
            *(int32_t *)((uint8_t *)&sfTuLines_[0].color + i) = c;
        }
    }
#undef SF_TU_PLAYER_WEAPON
#undef SF_TU_NPC_WEAPON
}
#endif

/* 0x80083DF8: sub_80083DF8 (prototype text.c func_80082F20, a static with no MAP entry; called by sub_800869EC for strings with flag 2). Places a pointer-text label on an object: projects the object's anchor (NPCs in state 2: the head bone and the frame position nudged by the frame up column / 128, hidden (sub_80086050) and 0 returned when the NPC has no marker flag 0x200; other modelled objects: the box centre bottom and top through the anim frame, then shifted by the frame position; objects without a model: the record position), clips the two points (sub_80083B1C), clamps the label to the screen, right-justifies it past x 142 with a shortened pointer (flag 0x40), and while the string is live lays out and links the two pointer lines in SfTextLines (unlinks them off-screen, extending a young string's end tick), then moves the string (sub_80083750). Retail returns endTick > gSystemTick. Two prototype constructs are taken as-is: the record address written gobj->id * sizeof + (uint32_t)gameObjectsInfo (natural &gameObjectsInfo[id]: 521/522, addu operand order) and the line pair test through l1 = &line[1], l1[-1].tag (plain line[0]: 453/522). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
int32_t sub_80083DF8(void *string, int32_t index)
{
    typedef struct SfTpVec { int32_t vx, vy, vz, pad; } SfTpVec;
    typedef struct SfTpChar { uint8_t pad00[4]; int16_t x; uint8_t pad06[2]; uint16_t w; uint8_t pad0A[10]; uint8_t r, g, b; uint8_t pad17[21]; } SfTpChar;
    typedef struct SfTpString {
        SfTpChar *chars;
        uint32_t startTick;
        uint32_t endTick;
        uint16_t length;
        uint8_t pad0E[6];
        uint8_t flags;
        uint8_t pad15;
        uint16_t speed;
    } SfTpString;
    typedef struct SfTpLine { int32_t tag; uint8_t pad04[8]; uint32_t color; uint32_t xy0; uint32_t xy1; } SfTpLine;
    typedef struct SfTpFrame { int16_t m[3][3]; int16_t pad; int32_t x, y, z; } SfTpFrame;
    typedef struct SfTpBone { uint8_t pad00[20]; int32_t x, y, z; } SfTpBone;
    typedef struct SfTpSkel { SfTpFrame *frame; uint8_t pad04[52]; SfTpBone *head; } SfTpSkel;
    typedef struct SfTpModel { SfTpVec min; SfTpVec max; } SfTpModel;
    typedef struct SfTpAnim { int32_t active; uint8_t pad04[8]; SfTpBone *frame; SfTpModel *model; uint8_t pad14[4]; SfTpSkel *skel; } SfTpAnim;
    typedef struct SfTpNpc { uint8_t pad00[32]; uint32_t flags; } SfTpNpc;
    typedef struct SfTpGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfTpAnim *anim; uint8_t pad0C[16]; SfTpNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfTpGobj;
    typedef struct SfTpInfo { int32_t model; uint8_t pad04[20]; int32_t t[3]; uint8_t pad24[16]; SfTpGobj *runtime; uint8_t pad38[20]; } SfTpInfo;
    typedef struct SfTpModelData { uint8_t hasModel; } SfTpModelData;
    typedef struct SfTpModelInfo { uint8_t pad00[4]; SfTpModelData *data; uint8_t pad08[12]; } SfTpModelInfo;
    extern SfTpInfo *sfTpInfo_ __asm__("gameObjectsInfo");
    extern SfTpModelInfo *sfTpModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfTpLine sfTpLines_[] __asm__("SfTextLines");
    extern uint32_t gSystemTick;
    extern void *sfTpCamera_ __asm__("gCamera");
    extern void *sfTpTextCamera_ __asm__("gTextCamera");
    extern void sfTpHide_(SfTpString *s) __asm__("sub_80086050");
    extern void sfTpTransform_(SfTpVec *in, SfTpBone *frame, int32_t relative, SfTpVec *out) __asm__("EGSFrameTransformVector");
    extern void sfTpGetDisplay_(void *camera, void **display) __asm__("CameraGetDisplay");
    extern void sfTpSetup_(void *display) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void sfTpToScreen_(SfTpVec *in, SfTpVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfTpClip_(SfTpVec *a, SfTpVec *b) __asm__("sub_80083B1C");
    extern void sfTpAddPoly_(void *camera, SfTpLine *poly) __asm__("EGSDisplayAddPoly");
    extern void sfTpDeletePoly_(void *camera, SfTpLine *poly) __asm__("EGSDisplayDeletePoly");
    extern void sfTpPlace_(SfTpString *s, int32_t x, int32_t y) __asm__("sub_80083750");
#define HALF(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
    SfTpString *s = string;
    SfTpVec pos;
    SfTpVec head;
    SfTpVec mid;
    SfTpVec at;
    void *display;
    SfTpChar *chars;
    SfTpGobj *gobj;
    SfTpFrame *frame;
    SfTpModel *model;
    SfTpInfo *info;
    SfTpLine *line;
    int32_t bone;
    int32_t width;
    int32_t arrow;
    int32_t x;
    int32_t t;
    uint32_t color;

    bone = 0;
    chars = s->chars;
    gobj = sfTpInfo_[s->speed].runtime;
    line = &sfTpLines_[index * 2];
    info = (SfTpInfo *)(gobj->id * sizeof(SfTpInfo) + (uint32_t)sfTpInfo_);
    if (sfTpModelInfo_[info->model].data->hasModel) {
        if (gobj->npcState == 2) {
            if (!(gobj->npc->flags & 0x200)) {
                if (s->endTick > gSystemTick) {
                    sfTpHide_(s);
                }
                return 0;
            }
            head.vx = gobj->anim->skel->head->x;
            head.vy = gobj->anim->skel->head->y;
            head.vz = gobj->anim->skel->head->z;
            head.vy = -head.vy;
            frame = gobj->anim->skel->frame;
            pos.vx = frame->x;
            pos.vy = frame->y;
            pos.vz = frame->z;
            pos.vy = -pos.vy;
            pos.vx -= frame->m[0][1] / 128;
            pos.vy += frame->m[1][1] / 128;
            pos.vz -= frame->m[2][1] / 128;
            bone = 1;
        } else {
            if (gobj->anim->active == 0) {
                return 0;
            }
            model = gobj->anim->model;
            pos.vx = head.vx = (model->min.vx + model->max.vx) / 2;
            pos.vy = -model->min.vy;
            head.vy = -model->max.vy;
            pos.vz = head.vz = (model->min.vz + model->max.vz) / 2;
            sfTpTransform_(&pos, gobj->anim->frame, 0, &pos);
            sfTpTransform_(&head, gobj->anim->frame, 0, &head);
            sfTpGetDisplay_(sfTpCamera_, &display);
            sfTpSetup_(display);
            mid.vx = gobj->anim->frame->x;
            mid.vy = gobj->anim->frame->y;
            mid.vz = gobj->anim->frame->z;
            mid.vy = -mid.vy;
            pos.vx = mid.vx + pos.vx;
            pos.vy = mid.vy + pos.vy;
            pos.vz = mid.vz + pos.vz;
            head.vx = mid.vx + head.vx;
            head.vy = mid.vy + head.vy;
            head.vz = mid.vz + head.vz;
        }
        sfTpToScreen_(&pos, &pos);
        sfTpToScreen_(&head, &head);
    } else {
        pos.vx = info->t[0];
        pos.vy = info->t[1];
        pos.vz = info->t[2];
        sfTpToScreen_(&pos, &pos);
        head.vx = pos.vx;
        head.vy = pos.vy;
        head.vz = pos.vz;
    }
    if (pos.vz > 0 || head.vz > 0) {
        pos.vz = head.vz = head.vz < pos.vz ? pos.vz : head.vz;
        width = chars[s->length - 1].x + chars[s->length - 1].w - chars[0].x;
        if (pos.vx != head.vx || pos.vy != head.vy) {
            sfTpClip_(&pos, &head);
        }
        if (bone) {
            mid.vx = pos.vx;
            mid.vy = pos.vy;
            mid.vz = pos.vz;
        } else {
            mid.vx = pos.vx + head.vx;
            mid.vy = pos.vy + head.vy;
            mid.vz = pos.vz + head.vz;
            mid.vx = HALF(mid.vx);
            mid.vy = HALF(mid.vy);
            mid.vz = HALF(mid.vz);
        }
        at.vy = mid.vy + 8;
        at.vy = at.vy < -80 ? -80 : at.vy;
        at.vy = at.vy <= 80 ? at.vy : 80;
        if (mid.vx + (t = width + 8) > 142) {
            x = 150 - mid.vx;
            arrow = x * 6 / (width + 16);
            at.vx = 142;
            if (arrow < 0) {
                arrow = 0;
            }
            x = width * x / (width + 16);
            if (x < 0) {
                x = 0;
            }
            x = 142 - x;
            s->flags |= 0x40;
        } else {
            s->flags &= ~0x40;
            if (mid.vx + 8 < -142) {
                at.vx = -142;
            } else {
                at.vx = mid.vx + 8;
            }
            x = at.vx;
            arrow = 6;
        }
        if (s->endTick > gSystemTick) {
            line[0].xy0 = (uint16_t)mid.vx | (-mid.vy << 16);
            line[0].xy1 = (x & 0xFFFF) | (-at.vy << 16);
            line[1].xy0 = ((x + arrow) & 0xFFFF) | (-at.vy << 16);
            line[1].xy1 = ((x - (6 - arrow)) & 0xFFFF) | (-at.vy << 16);
            color = ((chars[0].b << 16) + (chars[0].g << 8) + chars[0].r) | 0x40000000;
            line[1].color = color;
            line[0].color = color;
            {
                SfTpLine *l1 = &line[1];
                if (l1[-1].tag == 0) {
                    sfTpAddPoly_(sfTpTextCamera_, &line[0]);
                    sfTpAddPoly_(sfTpTextCamera_, l1);
                }
            }
        }
        at.vy += 8;
    } else {
        if (gSystemTick - s->startTick < 100 && s->endTick < 0xFFFFFFFF) {
            s->endTick++;
        }
        at.vy = 300;
        if (line[0].tag != 0) {
            sfTpDeletePoly_(sfTpTextCamera_, &line[0]);
            sfTpDeletePoly_(sfTpTextCamera_, &line[1]);
        }
    }
    sfTpPlace_(s, at.vx, -at.vy);
    return s->endTick > gSystemTick;
#undef HALF
}
#endif

/* 0x80027584: sub_80027584 (prototype player.c WeaponThrowGrenade (SIPHON.MAP); placeholder name kept because demo_map_matches.c calls it by this name). Throws a grenade from the thrower's hand (anim frame 8): with no target and no aim point the direction is the thrower's facing (frame 0, reversed under CAS flag 0x2000000), and retail re-derives it from the facing yaw (ratan2) and the pitch argument (pitch << 10 rounded >> 12, YXZ rotation, column 2), at fixed speed 0x40000 plus the thrower's velocity; otherwise the destination is the aim point or the target's position (move +0x10C, randomised by the spread argument) and retail hands the arc to the new helper sub_80027094(from, to, pitch, -1024, &vel). Then resets and launches the grenade (MovementGobjReset, launch position/velocity, MovementAddGobj), shows it and queues sub_80026808. The parameter casts are written as #define views of the void * parameters (round-4 technique). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/player.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_80027584(void *thrower, void *victim, int32_t pitch, int32_t power, void *aimAt)
{
    typedef struct SfWgVec { int32_t vx, vy, vz, pad; } SfWgVec;
    typedef struct SfWgFrame { int16_t m[3][3]; int16_t pad; int32_t x, y, z; } SfWgFrame;
    typedef struct SfWgAnim { uint8_t pad00[12]; SfWgFrame *frame; uint8_t pad10[8]; SfWgFrame **frames; } SfWgAnim;
    typedef struct SfWgMove { SfWgVec pos; uint8_t pad10[16]; SfWgVec vel; uint8_t pad30[16]; SfWgVec launchPos; uint8_t pad50[16]; SfWgVec launchVel; uint8_t pad70[156]; SfWgVec aimPos; } SfWgMove;
    typedef struct SfWgCas { uint32_t flags; } SfWgCas;
    typedef struct SfWgGobj { uint8_t active; uint8_t flags1; int16_t id; uint8_t pad04[4]; SfWgAnim *anim; SfWgMove *move; SfWgCas *cas; } SfWgGobj;
    typedef struct SfWgMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfWgMatrix;
    typedef struct SfWgAngles { int16_t vx, vy, vz, pad; } SfWgAngles;
    extern int32_t gPlayerOffset;
    extern SfWgGobj *mGrenadeGobj[2];
    extern void **sfWgCamera_ __asm__("gCamera");
    extern SfWgMatrix *sfWgRotMatrixYXZ_(SfWgAngles *r, SfWgMatrix *m) __asm__("RotMatrixYXZ");
    extern void sfWgArc_(SfWgVec *from, SfWgVec *to, int32_t pitch, int32_t gravity, SfWgVec *vel) __asm__("sub_80027094");
    extern void sfWgReset_(SfWgGobj *gobj, SfWgVec *vel) __asm__("MovementGobjReset");
    extern void sfWgAdd_(SfWgGobj *gobj) __asm__("MovementAddGobj");
    extern void sfWgAddAnim_(void *display, SfWgAnim *anim) __asm__("EGSDisplayAddAnim");
    extern void sfWgQueue_(void (*callback)(), int32_t delay, SfWgGobj *arg) __asm__("EGSDisplayQueueInterrupt");
    extern void sub_80026808();
#define gobj ((SfWgGobj *)thrower)
#define target ((SfWgGobj *)victim)
#define aim ((SfWgVec *)aimAt)
    SfWgVec vel;
    SfWgVec dir;
    SfWgVec ang;
    SfWgVec pos;
    SfWgVec dest;
    SfWgVec base;
    SfWgGobj **slot;
    SfWgGobj *grenade;
    void *display;
    int32_t spread;

    if (gobj->id != gPlayerOffset) {
        slot = &mGrenadeGobj[1];
    } else {
        slot = &mGrenadeGobj[0];
    }
    grenade = *slot;
    pos.vx = gobj->anim->frames[8]->x;
    pos.vy = gobj->anim->frames[8]->y;
    pos.vz = gobj->anim->frames[8]->z;
    pos.vy = -pos.vy;
    if (target == NULL && aim == NULL) {
        if (gobj->cas->flags & 0x2000000) {
            dir.vx = gobj->anim->frames[0]->m[0][2];
            dir.vy = gobj->anim->frames[0]->m[1][2];
            dir.vz = gobj->anim->frames[0]->m[2][2];
            dir.vy = -dir.vy;
            dir.vx = -dir.vx;
            dir.vy = -dir.vy;
            dir.vz = -dir.vz;
        } else {
            dir.vx = gobj->anim->frame->m[0][2];
            dir.vy = gobj->anim->frame->m[1][2];
            dir.vz = gobj->anim->frame->m[2][2];
            dir.vy = -dir.vy;
        }
        ang.vy = ratan2(dir.vx, dir.vz);
        pitch = (pitch << 10) >= 0 ? (pitch << 10) >> 12 : -(-(pitch << 10) >> 12);
        ang.vx = -pitch;
        ang.vz = 0;
        {
            SfWgMatrix m;
            SfWgAngles r;

            r.vx = -ang.vx;
            r.vy = ang.vy;
            r.vz = -ang.vz;
            sfWgRotMatrixYXZ_(&r, &m);
            m.m[0][1] = -m.m[0][1];
            m.m[1][0] = -m.m[1][0];
            m.m[1][2] = -m.m[1][2];
            m.m[2][1] = -m.m[2][1];
            dir.vx = m.m[0][2];
            dir.vy = m.m[1][2];
            dir.vz = m.m[2][2];
        }
        vel.vx = EGSMathFIXMul(dir.vx, 0x40000);
        vel.vy = EGSMathFIXMul(dir.vy, 0x40000);
        vel.vz = EGSMathFIXMul(dir.vz, 0x40000);
        base = gobj->move->vel;
        vel.vx += base.vx;
        vel.vy += base.vy;
        vel.vz += base.vz;
    } else {
        if (aim != NULL) {
            dest.vx = aim->vx;
            dest.vy = aim->vy;
            dest.vz = aim->vz;
        } else {
            if (target->move != NULL) {
                dest = target->move->aimPos;
            } else {
                dest = target->move->pos;
            }
            if (power != 0) {
                spread = power >> 1;
                dest.vx += rand() % power - spread;
                dest.vz += rand() % power - spread;
            }
        }
        sfWgArc_(&pos, &dest, pitch, -1024, &vel);
    }
    base.vx = 0;
    base.vy = 0;
    sfWgReset_(grenade, &base);
    grenade->move->launchPos = pos;
    grenade->move->launchVel = vel;
    sfWgAdd_(grenade);
    display = *sfWgCamera_;
    grenade->flags1 = 0;
    sfWgAddAnim_(display, grenade->anim);
    sfWgQueue_(sub_80026808, 1, grenade);
    grenade->active = 0;
#undef gobj
#undef target
#undef aim
}
#endif
