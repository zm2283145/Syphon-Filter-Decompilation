/* SF1 unit: collision_y_state */
#include "sf/collision_face_y.h"

int32_t SfNegatedYCount;
SfYValue *SfNegatedYValues[400];

/* SF1 unit: claude_main_r12 part 5 of 7 */
/* 0x8006D708: CollisionGobjUpdatePushMotion (prototype collision.c func_8006D9F4, a static with no MAP entry). Per-frame update of a pushing/held collision object: refreshes the collision state (CollisionGobjUpdateDetectorFollow, CollisionGobjSetHandDetector), runs the detector motion of the current (in mode 3) and secondary detectors, updates velocity and (retail: only when the anim flag 2 is set) movement, re-selects the push detector in mode 3, then offsets the active detector (SfCdActiveDetector: the grab detector, else the current one) by the object position/delta and, for the grab detector, collects contacts with CollisionDetectorCollideFaces and applies the push correction. Retail differs from the prototype in the callee split, the movement-update condition and the contact routine. Clean C (the prototype's never-set blocked flag stays). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/collision.c, used with the author's permission) as orientation. PS1-only: host builds keep their stub. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjUpdatePushMotion(SfCdGobj *obj)
{
    extern void CollisionGobjUpdateDetectorFollow(SfCdGobj *);
    extern void CollisionGobjSetHandDetector(SfCdGobj *, int32_t);
    extern void sfDetMotion_(SfCdGobj *, int32_t, SfCdDet *, void *, int32_t, SfCdVec *) __asm__("CollisionPhysicsGobj_DetectorMotion");
    extern void sfUpdVel_(SfCdGobj *, int32_t, int32_t) __asm__("MovementGobjUpdateVelocity");
    extern void sfUpdMove_(SfCdGobj *, int32_t, int32_t) __asm__("MovementGobjUpdateMovement");
    extern void sfSetPush_(SfCdGobj *, int32_t) __asm__("SfSelectLinkedEntry");
    extern void CollisionDetectorCollideFaces(SfCdGobj *, SfCdDet *, int32_t, void *, int32_t *);
    SfCdVec pos;
    SfCdVec delta;
    SfCdInfo *info;
    SfCdDet *det;
    SfCdDet *cur;
    uint8_t blocked = 0;

    info = obj->move->coll;
    CollisionGobjUpdateDetectorFollow(obj);
    CollisionGobjSetHandDetector(obj, 1);
    det = info->unk20;
    if (det != NULL && obj->move->coll->mode == 3) {
        sfDetMotion_(obj, 0, det, det->records, det->unk16C, &info->unk3C);
    }
    det = info->unk30;
    if (det != NULL) {
        sfDetMotion_(obj, 0, det, det->records, det->unk16C, &info->unk3C);
    }
    sfUpdVel_(obj, 1, 0);
    if (obj->anim->flags0A & 2) {
        sfUpdMove_(obj, 1, 0);
    }
    if (obj->move->coll->mode == 3) {
        if (info->push == NULL) {
            sfSetPush_(obj, -1);
        }
        info->unk20 = info->push;
        sfSetPush_(obj, 0);
    }
    CollisionGobjSetHandDetector(obj, 0);
    pos = obj->move->curPos;
    delta = obj->move->nextDelta;
    det = SfCdActiveDetector(info);
    cur = info->unk20;
    if (det != NULL) {
        det->unk13C.vx = pos.vx + det->curPos.vx;
        det->unk13C.vy = pos.vy + det->curPos.vy;
        det->unk13C.vz = pos.vz + det->curPos.vz;
        det->unk14C.vx = delta.vx + det->nextDelta.vx;
        det->unk14C.vy = delta.vy + det->nextDelta.vy;
        det->unk14C.vz = delta.vz + det->nextDelta.vz;
        det->unk15C.vx = 0;
        det->unk15C.vy = 0;
        det->unk15C.vz = 0;
        if (det != info->hold) {
            det->unk16C = 0;
            cur->unk16C = 0;
        } else {
            CollisionDetectorCollideFaces(obj, det, 0x7FFFFFFF, cur->records, &cur->unk16C);
        }
        if (cur->unk16C != 0 && !blocked) {
            delta.vx += det->unk15C.vx;
            delta.vy += det->unk15C.vy;
            delta.vz += det->unk15C.vz;
            obj->move->nextDelta = delta;
        }
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 8 of 278 */
/* SfSelectLinkedEntry: retail 0x8006DA20, 192 bytes; no prototype map counterpart (authored name). */
void SfSelectLinkedEntry(const void * actor_view, int32_t mode)
{
    typedef struct Entry {
        uint8_t opaque_00[20];
        uint32_t previous_14;
        uint8_t opaque_18[40];
        uint32_t current_40;
        uint8_t opaque_44[304];
        struct Entry *next;
    } Entry;
    typedef struct State {
        uint8_t opaque_00[40];
        Entry *selected;
        uint8_t opaque_2c[12];
        Entry *head;
    } State;
    typedef struct Control {
        uint8_t opaque_00[416];
        State *selection;
    } Control;
    typedef struct Actor {
        uint8_t opaque_00[12];
        Control *control;
    } Actor;
    const Actor *actor = (const Actor *)actor_view;
    Control *control;
    State *state;
    Entry *cursor;
    if (actor == 0)
        return;
    control = actor->control;
    if (control == 0)
        return;
    state = control->selection;
    if (state == 0)
        return;
    if (mode < 0) {
        int32_t best = 0x7fffffff;
        cursor = state->head;
        while (cursor != 0) {
            int32_t score = (int32_t)(cursor->current_40 - cursor->previous_14);
            if (score < best) {
                best = score;
                state->selected = cursor;
            }
            cursor = cursor->next;
        }
    } else if (mode == 0) {
        state->selected = 0;
    } else {
        int32_t ordinal = 1;
        cursor = state->head;
        while (ordinal != mode && cursor != 0) {
            ++ordinal;
            cursor = cursor->next;
        }
        state->selected = cursor;
    }
}


/* SF1 unit: demo_map_matches part 144 of 270 */
/* 0x8006DAE0: CollisionGobjUpdateDetectorFollow (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8006DDB4 (collision.c) is unnamed in the prototype SIPHON.MAP). Collision detector follow update: transforms each attached detector's offset through its frame (or the object's animation frame), stores the object-relative position in the detector's movement info, and in mode 3 limits the follow detector's step to 16 units. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjUpdateDetectorFollow(void *arg)
{
    typedef struct SfCdDet {
        void *frame;
        SfGteVector offset;
        uint8_t pad20[40];
        SfGteVector cur;
        uint8_t pad76[48];
        SfGteVector next;
        SfGteVector delta;
        uint8_t pad156[216];
        struct SfCdDet *link;
    } SfCdDet;
    typedef struct SfCdInfo {
        int32_t mode;
        uint8_t pad4[32];
        SfCdDet *follow;
        uint8_t pad40[12];
        SfCdDet *anim;
        SfCdDet *push;
    } SfCdInfo;
    typedef struct SfCdRuntime { SfGteVector pos; uint8_t pad16[400]; SfCdInfo *info; } SfCdRuntime;
    typedef struct SfCdAnim { uint8_t pad0[12]; void *frame; } SfCdAnim;
    typedef struct SfCdObj { uint8_t pad0[8]; SfCdAnim *anim; SfCdRuntime *rt; } SfCdObj;
    extern const SfGteVector sfCdZero __asm__("SfCollisionZeroQuad");
    extern void sfCdTransform(SfGteVector *, void *, void *, SfGteVector *) __asm__("EGSFrameTransformPoint");
    extern void sfCdUpdateCurrent(SfGteVector *) __asm__("MovementBasicInfoUpdateCurrent");
    extern void sfCdUpdate(SfGteVector *, SfGteVector *) __asm__("MovementBasicInfoUpdate");
    extern void sfCdModulus(SfGteVector *, int32_t *) __asm__("EGSMath_VectorModulus");
    extern void sfCdScale(SfGteVector *, int32_t, SfGteVector *) __asm__("EGSMathINT_VectorScaleToLength");
    SfCdObj *obj = (SfCdObj *)arg;
    SfGteVector pos;
    SfGteVector off = sfCdZero;
    SfGteVector world;
    SfGteVector rel;
    SfGteVector d;
    int32_t len;
    SfCdInfo *info;
    SfCdDet *det;

    info = obj->rt->info;
    pos = obj->rt->pos;
    det = info->follow;
    if (det != NULL) {
        sfCdTransform(&det->offset, det->frame, NULL, &world);
        rel.vx = world.vx - pos.vx;
        rel.vy = world.vy - pos.vy;
        rel.vz = world.vz - pos.vz;
        rel.vx += off.vx;
        rel.vy += off.vy;
        rel.vz += off.vz;
        sfCdUpdateCurrent(&det->cur);
        sfCdUpdate(&det->cur, &rel);
        if (obj->rt->info->mode == 3) {
            d.vx = det->next.vx - det->cur.vx;
            d.vy = det->next.vy - det->cur.vy;
            d.vz = det->next.vz - det->cur.vz;
            sfCdModulus(&d, &len);
            if (len > 16) {
                sfCdScale(&det->delta, 16, &d);
            }
            rel.vx = det->cur.vx + d.vx;
            rel.vy = det->cur.vy + d.vy;
            rel.vz = det->cur.vz + d.vz;
            sfCdUpdate(&det->cur, &rel);
        }
    }
    det = info->anim;
    if (det != NULL) {
        sfCdTransform(&det->offset, obj->anim->frame, NULL, &world);
        rel.vx = world.vx - pos.vx;
        rel.vy = world.vy - pos.vy;
        rel.vz = world.vz - pos.vz;
        sfCdUpdateCurrent(&det->cur);
        sfCdUpdate(&det->cur, &rel);
    }
    for (det = info->push; det != NULL; det = det->link) {
        if (det != info->follow) {
            sfCdTransform(&det->offset, det->frame, NULL, &world);
            rel.vx = world.vx - pos.vx;
            rel.vy = world.vy - pos.vy;
            rel.vz = world.vz - pos.vz;
            rel.vx += off.vx;
            rel.vy += off.vy;
            rel.vz += off.vz;
            sfCdUpdateCurrent(&det->cur);
            sfCdUpdate(&det->cur, &rel);
        }
    }
    return 1;
}
#endif


/* SF1 unit: claude_main_r7_forced part 4 of 10 */
/* 0x8006DDEC: CollisionGobjSetHandDetector (counterpart of the prototype collision.c func_8006E0BC, unnamed in SIPHON.MAP). Attaches or detaches an object's hand-held collision detector at the CAS hip motion: attach (1) restores the saved detector, moves it to the hip height in the object frame, sets the carry velocity from the hip offsets (reversed or doubled while retreating), copies the floor detector's records, makes it the floor detector and sets its three flags; detach (0, no hip motion) saves it and re-bases it on the floor detector. Both paths store the object height above its lowest point. Retail drops the prototype's walk-key test and sets the flags to 1. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjSetHandDetector(uint8_t *gobjPtr, uint8_t attach)
{
    typedef struct SfHdDet {
        uint8_t pad00[20];
        int32_t height;
        int32_t base;
        uint8_t pad1C[32];
        uint32_t translation[17];
        int32_t nextY;
        uint8_t pad84[232];
        int32_t count;
        void **records;
    } SfHdDet;
    typedef struct SfHdInfo {
        uint8_t pad00[12];
        int32_t vx, vy, vz;
        uint8_t pad18[5];
        uint8_t flag1D, flag1E, flag1F;
        uint8_t pad20[4];
        SfHdDet *floor;
        uint8_t pad28[4];
        SfHdDet *hold;
        SfHdDet *holdSaved;
    } SfHdInfo;
    typedef struct SfHdMove {
        uint8_t pad00[272];
        int32_t lowest[4];
        int32_t top[4];
        uint8_t pad130[112];
        SfHdInfo *coll;
    } SfHdMove;
    typedef struct SfHdCas {
        uint32_t flags;
    } SfHdCas;
    typedef struct SfHdAnim {
        uint8_t pad00[12];
        uint32_t frame;
    } SfHdAnim;
    typedef struct SfHdGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfHdAnim *anim;
        SfHdMove *move;
        SfHdCas *cas;
    } SfHdGobj;
    extern int8_t *CASGetHipMotion(int16_t id);
    extern uint8_t sfFullRetreat(uint8_t *gobj) __asm__("JoystickGobjIsInFullRetreat");
#define gobj ((SfHdGobj *)gobjPtr)
    SfGteVector v;
    /* FORCED: unused1 and unused2 are never referenced; they only give the 88-byte frame retail reserves (v at sp+16,
       the 32 bytes at sp+32..63 unreferenced), as the two unused locals of the prototype func_8006E0BC do. Without them the body is
       identical but the frame is 64 bytes (best natural result 144/158 words, only the frame offsets differ). */
    SfGteVector unused1;
    int16_t unused2[4];
    SfHdInfo *info;
    SfHdDet *det;
    int8_t *hip;
    int32_t i;

    info = gobj->move->coll;
    hip = CASGetHipMotion(gobj->id);
    if (hip != 0) {
        if (attach == 1) {
            if (info->hold == 0) {
                info->hold = info->holdSaved;
                info->holdSaved = 0;
            }
            det = info->hold;
            if (det != 0) {
                v.vx = 0;
                v.vy = det->height - hip[1];
                v.vz = 0;
                EGSFrameTransformVector((SfVector3 *)&v, gobj->anim->frame, 0, (SfVector3 *)&v);
                MovementBasicInfoUpdateCurrent((uint32_t)(uintptr_t)det->translation);
                MovementBasicInfoUpdate(det->translation, (SfOffset4 *)&v);
                info->vx = -(hip[0] << 12);
                info->vy = 0;
                info->vz = -(hip[2] << 12);
                if (sfFullRetreat(gobjPtr)) {
                    if (gobj->cas->flags & 0x100000) {
                        info->vz = -info->vz;
                    } else if (gobj->cas->flags & 4) {
                        info->vz = -(info->vz * 2);
                    }
                }
                if (info->floor != 0) {
                    det->count = info->floor->count;
                    for (i = 0; i < det->count; i++) {
                        det->records[i] = info->floor->records[i];
                    }
                } else {
                    det->count = 0;
                }
                info->floor = det;
                info->flag1D = 1;
                info->flag1E = 1;
                info->flag1F = 1;
                det->base = gobj->move->top[0] - gobj->move->lowest[0];
            }
        }
    } else if (attach == 0) {
        if (info->holdSaved == 0) {
            info->holdSaved = info->hold;
            info->hold = 0;
        }
        det = info->hold;
        if (det != 0 && info->floor != 0) {
            v.vx = 0;
            v.vy = 0;
            v.vz = 0;
            v.vy = info->floor->nextY - info->floor->height + det->height;
            MovementBasicInfoUpdateCurrent((uint32_t)(uintptr_t)det->translation);
            MovementBasicInfoUpdate(det->translation, (SfOffset4 *)&v);
            det->base = gobj->move->top[0] - gobj->move->lowest[0];
        }
    }
    return 1;
#undef gobj
}
#endif


/* SF1 unit: main_a_retail part 149 of 278 */
/* CollisionGobjGetInfo: retail 0x8006E084, 52 bytes; prototype 0x8006E39C (SIPHON.MAP). */
uint8_t CollisionGobjGetInfo(void *gobj, uint8_t **info)
{
    uint8_t *collision;
    if (gobj == 0)
        return 0;
    collision = *(uint8_t **)((uint8_t *)gobj + 12);
    if (collision != 0) {
        *info = *(uint8_t **)(collision + 416);
        return 1;
    }
    return 0;
}


/* SF1 unit: main_a_retail part 171 of 278 */
/* CollisionGobjSetMode: retail 0x8006E0B8, 32 bytes; prototype 0x8006E450 (SIPHON.MAP). */
int32_t CollisionGobjSetMode(uint8_t *gobj, int32_t *mode)
{
    **(int32_t **)(*(uint8_t **)(gobj + 12) + 416) = *mode;
    return 1;
}


/* SF1 unit: main_a_retail part 159 of 278 */
/* CollisionGobjBasicInit: retail 0x8006E0D8, 120 bytes; prototype 0x8006E470 (SIPHON.MAP). */
int32_t CollisionGobjBasicInit(uint8_t *gobj, int32_t mode, int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y)
{
    if (gobj == 0 || (gobj = *(uint8_t **)(gobj + 12)) == 0)
        return 0;
    gobj[265] = 2;
    *(int32_t *)(gobj + 300) = mode;
    if (min_x < 0)
        min_x = 0;
    if (max_x < 0)
        max_x = 4096;
    if (min_y < 0)
        min_y = 0;
    if (max_y < 0)
        max_y = 4096;
    *(int32_t *)(gobj + 304) = min_x;
    *(int32_t *)(gobj + 308) = max_x;
    *(int32_t *)(gobj + 312) = min_y;
    *(int32_t *)(gobj + 316) = max_y;
    *(int32_t *)(gobj + 404) = 0;
    return 1;
}


/* SF1 unit: counterpart_matches part 72 of 128 */
/* 0x8006E150: CollisionGobjInit (prototype and demo MAP name). Performs the basic collision setup, allocates and clears the 68-byte collision record and applies the requested mode; returns 0 on failure. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t CollisionGobjInit(uint8_t *gobj, int32_t mode)
{
    extern int32_t CollisionGobjBasicInit(uint8_t *gobj, int32_t mode, int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y);
    extern int32_t CollisionGobjSetMode(uint8_t *gobj, int32_t *mode);
    uint8_t *obj;
    uint8_t *col;

    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0) {
        return 0;
    }
    CollisionGobjBasicInit(gobj, (int32_t)0x80000001, -1, -1, -1, -1);
    obj = *(uint8_t **)(gobj + 12);
    col = EGSMemMalloc(68);
    *(uint8_t **)(obj + 416) = col;
    if (col == 0) {
        return 0;
    }
    *(int32_t *)(*(uint8_t **)(obj + 416) + 8) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 12) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 16) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 20) = 0;
    (*(uint8_t **)(obj + 416))[28] = 1;
    (*(uint8_t **)(obj + 416))[29] = 0;
    (*(uint8_t **)(obj + 416))[30] = 0;
    (*(uint8_t **)(obj + 416))[31] = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 36) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 40) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 44) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 52) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 56) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 60) = 0;
    (*(uint8_t **)(obj + 416))[64] = 0;
    CollisionGobjSetMode(gobj, (int32_t *)(uintptr_t)mode);
    return 1;
}


/* SF1 unit: main_a_retail part 239 of 278 */
/* CollisionDetectorInitParams: retail 0x8006E28C, 428 bytes; prototype 0x8006E5F4 (SIPHON.MAP). */
int32_t CollisionDetectorInitParams(void * detector_view, const void * params_view, const void * gobj)
{
    typedef struct { int32_t word[4]; } SfCdiQuad;
    typedef struct {
        SfAddress frame_00; SfCdiQuad offset_04; int32_t w_14; int32_t pad_18; int32_t w_1c[8];
        uint8_t move_3c[128]; uint8_t rot_bc[128];
        int32_t z_13c[3]; int32_t pad_148; int32_t z_14c[3]; int32_t pad_158; int32_t z_15c[3]; int32_t pad_168;
        int32_t w_16c; int32_t w_170; int32_t z_174;
    } SfCdiDetector;
    typedef struct { SfAddress frame_00; SfCdiQuad offset_04; int32_t w_14; int32_t w_18[8]; int32_t w_38; } SfCdiParams;
    SfVector3 offset;
    SfOffset4 position;
    SfOffset4 zero = { { 0, 0, 0, 0 } };
    SfCdiDetector *det = (SfCdiDetector *)detector_view;
    SfCdiParams *params = (SfCdiParams *)params_view;
    if (det == 0)
        return 0;
    det->frame_00 = params->frame_00;
    det->offset_04 = params->offset_04;
    det->w_14 = params->w_14;
    det->w_1c[0] = params->w_18[0];
    det->w_1c[1] = params->w_18[1];
    det->w_1c[2] = params->w_18[2];
    det->w_1c[3] = params->w_18[3];
    det->w_1c[4] = params->w_18[4];
    det->w_1c[5] = params->w_18[5];
    det->w_1c[6] = params->w_18[6];
    det->w_1c[7] = params->w_18[7];
    EGSFrameTransformPoint((const SfVector3 *)&det->offset_04, det->frame_00, 0, &offset);
    if (gobj != 0) {
        MovementGobjGetPosition(gobj, (int32_t *)position.word);
        offset.word[0] -= position.word[0];
        offset.word[1] -= position.word[1];
        offset.word[2] -= position.word[2];
    }
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->move_3c, (uint32_t)(uintptr_t)&offset);
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->rot_bc, (uint32_t)(uintptr_t)&zero);
    det->z_13c[0] = 0; det->z_13c[1] = 0; det->z_13c[2] = 0;
    det->z_14c[0] = 0; det->z_14c[1] = 0; det->z_14c[2] = 0;
    det->z_15c[0] = 0; det->z_15c[1] = 0; det->z_15c[2] = 0;
    det->w_16c = 0;
    det->w_170 = params->w_38;
    det->z_174 = 0;
    return 1;
}


/* SF1 unit: main_a_retail part 110 of 278 */
/* CollisionDetectorCreate: retail 0x8006E438, 108 bytes; prototype 0x8006E7A0 (SIPHON.MAP). */
int32_t CollisionDetectorCreate(void ** detector, int32_t a, int32_t b)
{
    extern int32_t CollisionDetectorInitParams(void * detector_view, const void * params_view, const void * gobj);
    if (detector != 0) {
        *detector = EGSMemMalloc(376);
        if (*detector != 0) {
            CollisionDetectorInitParams(*detector, (const void *)(uintptr_t)a, (const void *)(uintptr_t)b);
            return 1;
        }
    }
    return 0;
}

/* CollisionGobjGetPushDetectorList: retail 0x8006E4A4, 88 bytes; prototype 0x8006E80C (SIPHON.MAP). */
int32_t CollisionGobjGetPushDetectorList(void * gobj, void ** list)
{
    extern uint8_t CollisionGobjGetInfo(void *gobj, uint8_t **info);
    uint8_t *info;
    uint8_t found = CollisionGobjGetInfo(gobj, &info);
    if (info == 0 || !found)
        return 0;
    *list = *(void **)(info + 56);
    return 1;
}


/* SF1 unit: main_a_retail part 154 of 278 */
/* CollisionGobjSetPushDetectorList: retail 0x8006E4FC, 80 bytes; prototype 0x8006E864 (SIPHON.MAP). */
int32_t CollisionGobjSetPushDetectorList(void *gobj, void *list)
{
    uint8_t *info;
    uint8_t found = CollisionGobjGetInfo(gobj, &info);
    if (info == 0 || found == 0)
        return 0;
    *(void **)(info + 56) = list;
    return 1;
}


/* SF1 unit: main_a_retail part 21 of 278 */
/* CollisionDetectorAddToList: retail 0x8006E54C, 92 bytes; prototype 0x8006E8B4 (SIPHON.MAP). */
int32_t CollisionDetectorAddToList(void * node_view, int32_t index, void * head_view)
{
    uint8_t *node = (uint8_t *)node_view;
    uint8_t **head = (uint8_t **)head_view;
    uint8_t *previous = 0;
    int32_t count = 0;
    uint8_t *current = *head;
    while (current != 0) {
        if (count >= index && index >= 0)
            break;
        previous = current;
        current = *(uint8_t **)(current + 0x174);
        count++;
    }
    if (previous != 0)
        *(uint8_t **)(previous + 0x174) = node;
    else
        *head = node;
    *(uint8_t **)(node + 0x174) = current;
    return 1;
}


/* SF1 unit: main_a_retail part 25 of 278 */
/* CollisionDetectorRemoveFromList: retail 0x8006E5A8, 100 bytes; prototype 0x8006E910 (SIPHON.MAP). */
int32_t CollisionDetectorRemoveFromList(void * node_view, void * head_view)
{
    uint8_t *node = (uint8_t *)node_view;
    uint8_t **head = (uint8_t **)head_view;
    uint8_t *previous;
    if (*head == node) {
        *head = *(uint8_t **)(node + 0x174);
    } else {
        previous = *head;
        while (previous != 0) {
            uint8_t *next = *(uint8_t **)(previous + 0x174);
            if (next == node)
                break;
            previous = next;
        }
        if (previous == 0)
            return 0;
        *(uint8_t **)(previous + 0x174) = *(uint8_t **)(node + 0x174);
    }
    *(uint8_t **)(node + 0x174) = 0;
    return 1;
}


/* SF1 unit: main_a_retail part 188 of 278 */
/* CollisionDetectorReorderInList: retail 0x8006E60C, 88 bytes; prototype 0x8006E974 (SIPHON.MAP). */
int32_t CollisionDetectorReorderInList(void *node_view, int32_t index, void *head_view)
{
    CollisionDetectorRemoveFromList(node_view, head_view);
    CollisionDetectorAddToList(node_view, index, head_view);
    return 1;
}

/* CollisionGobjGetMode: retail 0x8006E664, 68 bytes; prototype 0x8006E9CC (SIPHON.MAP). */
int32_t CollisionGobjGetMode(uint8_t *gobj, int32_t *mode)
{
    uint8_t *info;
    int32_t *current;
    if (gobj == 0)
        return 0;
    info = *(uint8_t **)(gobj + 12);
    if (info == 0)
        return 0;
    current = *(int32_t **)(info + 416);
    if (current != 0) {
        *mode = *current;
        return 1;
    }
    return 0;
}


/* SF1 unit: claude_main_r15_forced part 3 of 3 */
/* 0x8006E6A8: CollisionGobjPlaneContactTest (retail-only collision.c helper, no prototype counterpart; inventory name kept). Plane test of a character's foot and head points against a contact plane: the foot point is the object's root (or, while the CAS action is 8, bone 8 with bone 2 as the head point and the grab radius instead of the radius), each offset by ofs with Y negated; the plane normal is normalised (GTEMath_VectorNormal), the foot is tested against the plane through pos and the head against the plane through pos + dir; each hit sets its flag and the push vector to the normal scaled by the penetration, the push is halved when both hit, and the flags are stored when their pointers are set. Called by CollisionGobjUpdateModeGrab (grab follow) and FriendlyGobjSelectGroupEdge. FORCED (1 construct, shaping_local): an authored inline dot helper (the prototype friendly.c FriendlyDot form, result by address) keeps dist in the frame so it is reloaded after each EGSMathFIXMul call as in retail; the plain dot expression keeps it in a register (1192 B, 174/302, local/proto/cand/r15e02.c). Reconstructed from US retail SCUS_942.40 (fresh C). PS1-only. */
#ifdef SF_PS1_MATCHING
void CollisionGobjPlaneContactTest(void *gobjArg, int32_t radius, int32_t grabRadius, void *ofsArg, void *posArg, void *dirArg, uint8_t *hitFoot, uint8_t *hitHead, void *pushArg)
{
    typedef struct SfCvAnim { uint8_t pad00[12]; SfGteMatrix *frame; uint8_t pad10[8]; SfGteMatrix **bones; } SfCvAnim;
    typedef struct SfCvCas { uint8_t pad00[8]; uint8_t active; } SfCvCas;
    typedef struct SfCvGobj { uint8_t pad00[8]; SfCvAnim *anim; uint8_t pad0c[4]; SfCvCas *cas; } SfCvGobj;
    extern void sfVectorNormal_(SfGteVector *in, SfGteVector *out) __asm__("GTEMath_VectorNormal");
    /* FORCED: shaping_local - authored inline dot helper (the prototype friendly.c FriendlyDot form) taking the result by address, so dist lives in the frame and is reloaded after each call as in retail; the plain expression keeps dist in a register (1192 B, 174/302) */
    auto inline void SfCvDot(SfGteVector *a, SfGteVector *b, int32_t *out);
    inline void SfCvDot(SfGteVector *a, SfGteVector *b, int32_t *out)
    {
        *out = EGSMathFIXMul(a->vx, b->vx) + EGSMathFIXMul(a->vy, b->vy) + EGSMathFIXMul(a->vz, b->vz);
    }
#define gobj ((SfCvGobj *)gobjArg)
#define ofs ((SfGteVector *)ofsArg)
#define pos ((SfGteVector *)posArg)
#define dir ((SfGteVector *)dirArg)
#define push ((SfGteVector *)pushArg)
    SfGteVector foot;
    SfGteVector head;
    SfGteVector n;
    SfGteVector top;
    SfGteVector rel;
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

/* SF1 unit: demo_map_matches part 238 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x8006EC64: installs or releases grab movement mode 1. */
uint8_t CollisionGobjSetModeGrab(uint8_t *object, void *probe)
{
    typedef struct {
        int32_t current;
        int32_t previous;
    } SfGrabMode;
    typedef struct {
        uint8_t reserved[416];
        SfGrabMode *grab_mode;
    } SfGrabMovement;
    extern uint8_t CollisionGobjAttachGrabProbe(uint8_t *object, void *probe);
#define SF_GRAB_MOVEMENT (*(SfGrabMovement **)(object + 12))

    if (!object || !SF_GRAB_MOVEMENT || !SF_GRAB_MOVEMENT->grab_mode)
        return 0;
    if (CollisionGobjAttachGrabProbe(object, probe) == 0)
        return 0;

    if (probe == 0) {
        SfGrabMode *mode = SF_GRAB_MOVEMENT->grab_mode;
        if (mode->current == 1)
            mode->current = mode->previous;
    } else {
        SfGrabMode *mode = SF_GRAB_MOVEMENT->grab_mode;
        int32_t current = mode->current;
        if (current != 1)
            mode->previous = current;
        SF_GRAB_MOVEMENT->grab_mode->current = 1;
    }
    return 1;
#undef SF_GRAB_MOVEMENT
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x8006EB60: attaches a grab probe, preserving state for the same slot. */
uint8_t CollisionGobjAttachGrabProbe(uint8_t *object, void *probe_arg)
{
    typedef struct {
        int32_t words[4];
    } SfGrabVector;
    typedef struct SfGrabProbe {
        int32_t requested_slot;
        uint8_t use_previous_slot;
        uint8_t reserved05[27];
        void *callback;
        void *callback_arg;
        uint8_t active;
        uint8_t reserved41[3];
        SfGrabVector point;
        int32_t slot;
        SfGrabVector direction;
        int32_t timer;
    } SfGrabProbe;
    typedef struct {
        int32_t current;
        int32_t previous;
        SfGrabProbe *probe;
    } SfGrabMode;
    typedef struct {
        uint8_t reserved[416];
        SfGrabMode *grab_mode;
    } SfGrabMovement;
#define SF_PROBE_MODE ((*(SfGrabMovement **)(object + 12))->grab_mode)
    SfGrabProbe *probe = probe_arg;
    uint8_t result = 1;

    if (probe) {
        SfGrabProbe *previous = SF_PROBE_MODE->probe;
        int32_t previous_slot = -1;

        probe->timer = 0;
        if (previous)
            previous_slot = previous->slot;
        if (probe->use_previous_slot && previous_slot >= 0)
            probe->slot = previous_slot;
        else
            probe->slot = probe->requested_slot;

        if ((uint32_t)probe->slot < 15) {
            probe->callback = 0;
            probe->callback_arg = 0;
            if (probe->slot == previous_slot) {
                probe->active = previous->active;
                probe->point = previous->point;
                probe->direction = previous->direction;
            } else {
                probe->active = 0;
            }
        } else {
            probe = 0;
            result = 0;
        }
    }
    SF_PROBE_MODE->probe = probe;
    return result;
#undef SF_PROBE_MODE
}
#endif


/* SF1 unit: claude_main_r12 part 6 of 7 */
/* 0x8006ED44: CollisionGobjUpdateModeGrab (prototype collision.c func_8006EABC, a static with no MAP entry). Grab mode update: refreshes the collision state, places the grab detector at the object, ends the grab after its duration (CollisionGobjSetModeGrab) and otherwise (retail additions) calls the grab callback on the first tick, records the grabbed bone position as target and start once, adds the frame-transformed offset, optionally follows a moving target through CollisionGobjPlaneContactTest, moves the start point toward the target (halved while the CAS action is 8, else clipped to length 11) and pushes the object by 3/4 of the remaining bone offset; the tick count saturates. Retail differs from the prototype in these additions (the prototype adds the clipped delta directly). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/collision.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjUpdateModeGrab(SfGbGobj *obj)
{
    extern void CollisionGobjUpdateDetectorFollow(SfGbGobj *);
    extern void CollisionGobjSetHandDetector(SfGbGobj *, int32_t);
    extern int32_t CollisionGobjSetModeGrab(SfGbGobj *, SfGbGrab *);
    extern void CollisionGobjPlaneContactTest(SfGbGobj *, int32_t, int32_t, SfGbVec *, SfGbVec *, SfGbVec *, int32_t, int32_t, SfGbVec *);
    extern void sfBasicReset_(void *, void *) __asm__("MovementBasicInfoReset");
    extern void sfFrameVec_(SfGbVec *, SfGbFrame *, void *, SfGbVec *) __asm__("EGSFrameTransformVector");
    extern void sfClip_(SfGbVec *, int32_t, SfGbVec *) __asm__("EGSMathINT_VectorClipToLength");
    SfGbVec fpos;
    SfGbVec off;
    SfGbVec t;
    SfGbVec r;
    SfGbVec d;
    SfGbVec e;
    SfGbFrame *frame;
    SfGbGrab *grab;

    if (obj == NULL || obj->move == NULL) {
        return 0;
    }
    if (obj->move->coll == NULL) {
        return 0;
    }
    CollisionGobjUpdateDetectorFollow(obj);
    CollisionGobjSetHandDetector(obj, 1);
    CollisionGobjSetHandDetector(obj, 0);
    obj->move->coll->hold->unk13C.vx = obj->move->curPos.vx + obj->move->coll->hold->curPos.vx;
    obj->move->coll->hold->unk13C.vy = obj->move->curPos.vy + obj->move->coll->hold->curPos.vy;
    obj->move->coll->hold->unk13C.vz = obj->move->curPos.vz + obj->move->coll->hold->curPos.vz;
    grab = obj->move->coll->grab;
    if (grab == NULL) {
        return 0;
    }
    if (grab->duration >= 0 && grab->ticks >= grab->duration) {
        CollisionGobjSetModeGrab(obj, NULL);
        return 1;
    }
    if (grab->ticks == 0 && grab->callback != NULL) {
        grab->callback(obj, grab->arg);
    }
    sfBasicReset_(obj->move, NULL);
    sfBasicReset_(obj->move->rotation, NULL);
    frame = obj->anim->frames[grab->bone];
    fpos.vx = frame->pos[0];
    fpos.vy = frame->pos[1];
    fpos.vz = frame->pos[2];
    fpos.vy = -fpos.vy;
    if (grab->ticks == 0 && !grab->keepTarget) {
        grab->target = fpos;
        grab->keepTarget = 1;
        grab->start = fpos;
    }
    if (grab->offset.vx != 0 || grab->offset.vy != 0 || grab->offset.vz != 0) {
        sfFrameVec_(&grab->offset, frame, NULL, &off);
        grab->target.vx += off.vx;
        grab->target.vy += off.vy;
        grab->target.vz += off.vz;
    }
    if (grab->follow) {
        t.vx = grab->target.vx - fpos.vx;
        t.vy = grab->target.vy - fpos.vy;
        t.vz = grab->target.vz - fpos.vz;
        CollisionGobjPlaneContactTest(obj, 32, 4, &t, &obj->move->aux->a, &obj->move->aux->b, 0, 0, &r);
        grab->target.vx += r.vx;
        grab->target.vy += r.vy;
        grab->target.vz += r.vz;
    }
    d.vx = grab->target.vx - grab->start.vx;
    d.vy = grab->target.vy - grab->start.vy;
    d.vz = grab->target.vz - grab->start.vz;
    if (obj->cas->active == 8) {
        d.vx = SF_GB_HALVE(d.vx);
        d.vy = SF_GB_HALVE(d.vy);
        d.vz = SF_GB_HALVE(d.vz);
    } else {
        sfClip_(&d, 11, &d);
    }
    grab->start.vx += d.vx;
    grab->start.vy += d.vy;
    grab->start.vz += d.vz;
    e.vx = grab->start.vx - fpos.vx;
    e.vy = grab->start.vy - fpos.vy;
    e.vz = grab->start.vz - fpos.vz;
    e.vx *= 0xC00;
    e.vy *= 0xC00;
    e.vz *= 0xC00;
    obj->move->nextDelta.vx += e.vx;
    obj->move->nextDelta.vy += e.vy;
    obj->move->nextDelta.vz += e.vz;
    if (grab->ticks < 0x7FFFFFFF) {
        grab->ticks++;
    }
    return 1;
}
#endif


/* SF1 unit: claude_main_r18_forced part 9 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x8006F288: first-tick callback split from CollisionGobjSetModeEdgeGrab
 * (MrSapps/UnfilteredSyphon 8950f27, collision.c). FORCED: shaping_local
 * cross pair and X/Z snapshots in sfGrabProject, separate height copy,
 * and const Y-factor views to schedule the two vector scales. */
void CollisionGobjEdgeGrabCallback(uint8_t *actor, void *probe)
{
    typedef struct {
        SfGbGrab grab;
        int32_t side, up, out, unused;
        uint8_t isEdge, pad[3];
        int32_t face;
    } EdgeGrab;
    typedef struct { uint8_t unknown[20]; SfGbVec pos; } Frame;
    typedef struct { uint8_t pad[12]; Frame *frame; uint8_t reserved[8]; Frame **frames; } Animation;
    typedef struct { uint8_t pad[408]; uint8_t *charMove; } Move;
    typedef struct { uint8_t pad[8]; Animation *anim; Move *move; } Gobj;
    extern int32_t grabPoint(SfGbVec *, Frame *, Frame *, SfGbVec *) __asm__("EGSFrameTransformPoint");
    extern int32_t grabPosition(Frame *, void *, SfGbVec *) __asm__("EGSFrameSetPosition");
    extern int32_t grabOrientation(Frame *, void *, SfGbVec *, int32_t) __asm__("EGSFrameSetOrientation");
    extern int32_t grabNormalize(SfGbVec *, SfGbVec *) __asm__("GTEMath_VectorNormal");
    Gobj *obj = (Gobj *)actor;
    EdgeGrab *eg = probe;
    SfGbVec n, p, fp;
    Frame local;
    SfGrabLine line;
    SfGbVec target;
    uint8_t hit;
    int32_t height;
    SfGrabEdge *edge;
    Frame *frame;
    int32_t zero;

    if (eg == NULL || obj == NULL || obj->move == NULL) {
        return;
    }
    edge = (SfGrabEdge *)(obj->move->charMove + 124);
    if (eg->face != 0) {
        if (eg->face == 1) {
            n.vx = 0u - edge->normal.vx;
            n.vy = 0u - edge->normal.vy;
            n.vz = 0u - edge->normal.vz;
        } else {
            n = edge->normal;
        }
    }
    if (eg->isEdge == 1 && !eg->grab.keepTarget) {
        frame = obj->anim->frames[eg->grab.bone];
        zero = eg->grab.offset.vx == 0 && eg->grab.offset.vy == 0 && eg->grab.offset.vz == 0;
        if (zero == 1) {
            p.vx = frame->pos.vx;
            p.vy = frame->pos.vy;
            p.vz = frame->pos.vz;
            p.vy = 0u - p.vy;
        } else {
            grabPoint(&eg->grab.offset, frame, NULL, &p);
        }
        if (eg->face != 0) {
            local.pos.pad = 0; /* SfFrame.node */
            fp.vx = obj->anim->frame->pos.vx;
            fp.vy = obj->anim->frame->pos.vy;
            fp.vz = obj->anim->frame->pos.vz;
            fp.vy = 0u - fp.vy;
            grabPosition(&local, NULL, &fp);
            grabOrientation(&local, 0, &n, 0);
            grabPoint(&p, NULL, obj->anim->frame, &p);
            grabPoint(&p, &local, NULL, &p);
        }
        line.start = p;
        line.dir = edge->normal;
        sfGrabProject(&line, edge, &hit, &target, &height);
        /* Copy only the representation: on a miss there is no height to evaluate. */
        __builtin_memcpy(&target.vy, &height, sizeof(height));
        if (hit) {
            target.vy += (uint32_t)eg->up;
            if (eg->side != 0 || eg->out != 0) {
                SfGbVec dirn;
                SfGbVec tmp;

                dirn = edge->dir;
                dirn.vy = 0;
                grabNormalize(&dirn, &dirn);
                tmp.vx = EGSMathFIXMul(dirn.vx, eg->side);
                tmp.vy = EGSMathFIXMul(dirn.vy, ((const EdgeGrab *)eg)->side);
                tmp.vz = EGSMathFIXMul(dirn.vz, eg->side);
                target.vx += (uint32_t)tmp.vx;
                target.vy += (uint32_t)tmp.vy;
                target.vz += (uint32_t)tmp.vz;
                if (eg->out != 0) {
                    SfGbVec perp;
                    SfGbVec tmp2;

                    perp.vx = 0u - dirn.vz;
                    perp.vy = 0;
                    perp.vz = dirn.vx;
                    tmp2.vx = EGSMathFIXMul(perp.vx, eg->out);
                    tmp2.vy = EGSMathFIXMul(perp.vy, ((const EdgeGrab *)eg)->out);
                    tmp2.vz = EGSMathFIXMul(perp.vz, eg->out);
                    target.vx += (uint32_t)tmp2.vx;
                    target.vy += (uint32_t)tmp2.vy;
                    target.vz += (uint32_t)tmp2.vz;
                }
            }
            eg->grab.target = target;
            eg->grab.keepTarget = 1;
            eg->grab.start.vx = frame->pos.vx;
            eg->grab.start.vy = frame->pos.vy;
            eg->grab.start.vz = frame->pos.vz;
            eg->grab.start.vy = 0u - eg->grab.start.vy;
        }
    }
    if (eg->face != 0 && obj != NULL && obj->move != NULL && obj->move->charMove != NULL) {
        *(SfGbVec *)(obj->move->charMove + 44) = n;
    }
}
#endif


/* SF1 unit: demo_map_matches part 235 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x8006F818, prototype MAP 0x8006EECC. */
int32_t CollisionGobjSetModeEdgeGrab(uint8_t *object, void *probe)
{
    extern uint8_t CollisionGobjSetModeGrab(uint8_t *object, void *probe);
    extern void CollisionGobjEdgeGrabCallback(uint8_t *object, void *probe);

    CollisionGobjSetModeGrab(object, probe);
    *(uint32_t *)((uint8_t *)probe + 32) = (uint32_t)(uintptr_t)CollisionGobjEdgeGrabCallback;
    *(void **)((uint8_t *)probe + 36) = probe;
    return 1;
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x8006F854, prototype MAP 0x8006F450. */
void CollisionGobjReleaseModeGrabCAS(int16_t id, int32_t message)
{
    extern uint8_t CollisionGobjSetModeGrab(uint8_t *object, void *probe);

    (void)message;
    CollisionGobjSetModeGrab(*(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52), 0);
}
#endif


/* SF1 unit: game_shape_ports part 12 of 14 */
int32_t CollisionGobjUpdatePushMotion(void);

/* 0x8006F8A0: same instruction shape as Syphon Filter 2 (SCUS-94451) CollisionInit at 0x8008F824. Retail name unknown. */
int32_t CollisionGobjUpdateModePush(void)
{
    CollisionGobjUpdatePushMotion();
    return 1;
}


/* SF1 unit: demo_map_matches part 177 of 270 */
/* 0x8006F8C0: CollisionGobjClassifyLanding (prototype counterpart func_8006F4BC (collision.c), unnamed in both MAPs). Post-collision fall classifier called by CollisionGobjBasicUpdate_Human: clears collision flags 0x200, 0x400, 0x800 and 0x200000, then from the previous flags, the drop below the character ground height (zero while grabbing or with no ground) and the vertical velocity marks a landing (0x400 when bit 0x100000 is set, otherwise 0x200000 plus 0x200 for drops over 0x510) when bit 9 was set or a drop over 704 follows a fall without bit 19; otherwise, for a fall or a vertical speed below -0x11F9A, sets 0x800 for drops over 0x120 while supported or grabbing, or 0x200000 when not; finally resets the ground height to the lowest point when supported, grabbing or without ground. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjClassifyLanding(void *objArg)
{
    typedef struct SfCcGrab { int32_t state; } SfCcGrab;
    typedef struct SfCcChar { uint8_t pad0[304]; int32_t groundY; } SfCcChar;
    typedef struct SfCcMove { uint8_t pad0[32]; SfGteVector vel; uint8_t pad48[220]; SfGteVector lowest; uint8_t pad284[120]; uint32_t collFlags; SfCcChar *charMove; uint8_t pad412[4]; SfCcGrab *grab; } SfCcMove;
    typedef struct SfCcObj { uint8_t pad0[12]; SfCcMove *move; } SfCcObj;
#define obj ((SfCcObj *)objArg)
#define SF_GRABBING(o) ((o) && (o)->move && (o)->move->grab && (o)->move->grab->state == 1)
    SfGteVector vel;
    SfGteVector low;
    uint32_t flags;
    uint8_t b9;
    uint8_t b19;
    uint8_t b21;
    int32_t groundY;
    int32_t drop;

    flags = obj->move->collFlags;
    obj->move->collFlags &= ~0x200;
    obj->move->collFlags &= ~0x400;
    obj->move->collFlags &= ~0x800;
    obj->move->collFlags &= ~0x200000;
    b9 = (flags >> 9) & 1;
    b19 = (flags >> 19) & 1;
    vel = obj->move->vel;
    b21 = (flags >> 21) & 1;
    groundY = obj->move->charMove->groundY;
    low = obj->move->lowest;
    if (SF_GRABBING(obj) || groundY == 0x80000001) {
        drop = 0;
    } else {
        drop = groundY - low.vy;
    }
    if (b9 || (drop > 704 && b21 && !b19)) {
        if (obj->move->collFlags & 0x100000) {
            obj->move->collFlags |= 0x400;
        } else {
            obj->move->collFlags |= 0x200000;
            if (drop > 0x510) {
                obj->move->collFlags |= 0x200;
            }
        }
    } else if (b21 || vel.vy < -0x11F9A) {
        if ((obj->move->collFlags & 0x100000) || SF_GRABBING(obj)) {
            if (drop > 0x120) {
                obj->move->collFlags |= 0x800;
            }
        } else {
            obj->move->collFlags |= 0x200000;
        }
    }
    if ((obj->move->collFlags & 0x100000) || SF_GRABBING(obj) || groundY == 0x80000001) {
        obj->move->charMove->groundY = low.vy;
    }
    return 1;
#undef SF_GRABBING
#undef obj
}
#endif


/* SF1 unit: claude_main_r3 part 35 of 35 */
/* 0x8006FB70: sub_8006FB70 (retail inventory name). Updates movement flags 0x100 and 0x80000 from flag bits 4 and 0x100000 and the speed against 0x40000. Match-main round 3, reconstructed from the US retail executable. */
void sub_8006FB70(uint8_t *obj, int32_t speed)
{
    typedef struct SfStMove {
        uint8_t pad000[404];
        uint32_t flags;
    } SfStMove;
    typedef struct SfStObj {
        uint8_t pad00[12];
        SfStMove *move;
    } SfStObj;
    SfStObj *o = (SfStObj *)obj;
    SfStMove *m;
    uint32_t v;

    m = o->move;
    v = m->flags;
    if (v & 4)
        m->flags = v & ~0x100;
    m = o->move;
    v = m->flags;
    if (v & 0x100000)
        m->flags = v & ~0x80000;
    if (speed <= 0x40000 || (o->move->flags & 4)) {
        m = o->move;
        v = m->flags;
        if (!(v & 0x100000))
            m->flags = v | 0x80000;
    }
    if (speed > 0x40000) {
        SfStMove *last = o->move;

        v = last->flags;
        if (!(v & 4))
            last->flags = v | 0x100;
    }
}

/* SF1 unit: demo_map_matches part 159 of 270 */
/* 0x8006FC48: CollisionGobjApplyBounce (prototype counterpart func_8006F810 (collision.c), unnamed in both MAPs). Collision bounce response: for NPC states 1 and 2 adds the negated current Y velocity to the pending acceleration; otherwise, when collision flag 4 is set, scales the pending velocity plus acceleration by the damping factor (0x1000 = none, 0 = stop) and the boost factor (0x1000 = double), then subtracts it from the pending acceleration. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CollisionGobjApplyBounce(uint8_t *gobj)
{
    typedef struct SfCbMove {
        uint8_t pad000[160];
        SfGteVector curVel;
        uint8_t pad0B0[48];
        SfGteVector nextVel;
        SfGteVector nextAccel;
        uint8_t pad100[56];
        int32_t boost;
        int32_t damp;
        uint8_t pad140[84];
        uint32_t collFlags;
    } SfCbMove;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
#define SF_CB_MOVE (*(SfCbMove **)(gobj + 12))
    SfGteVector v;
    SfGteVector w;
    int32_t f;

    if (gobj[34] == 1 || gobj[34] == 2) {
        v = SF_CB_MOVE->curVel;
        v.vx = 0;
        v.vz = 0;
        v.vy = -v.vy;
        SF_CB_MOVE->nextAccel.vx += v.vx;
        SF_CB_MOVE->nextAccel.vy += v.vy;
        SF_CB_MOVE->nextAccel.vz += v.vz;
    } else if (SF_CB_MOVE->collFlags & 4) {
        v.vx = SF_CB_MOVE->nextVel.vx + SF_CB_MOVE->nextAccel.vx;
        v.vy = SF_CB_MOVE->nextVel.vy + SF_CB_MOVE->nextAccel.vy;
        v.vz = SF_CB_MOVE->nextVel.vz + SF_CB_MOVE->nextAccel.vz;
        w = v;
        f = SF_CB_MOVE->damp;
        if (f != 0x1000) {
            if (f != 0) {
                w.vx = EGSMathFIXMul(w.vx, f);
                w.vy = EGSMathFIXMul(w.vy, f);
                w.vz = EGSMathFIXMul(w.vz, f);
            } else {
                w.vx = 0;
                w.vy = 0;
                w.vz = 0;
            }
        }
        f = SF_CB_MOVE->boost;
        if (f != 0) {
            if (f != 0x1000) {
                f += 0x1000;
                w.vx = EGSMathFIXMul(w.vx, f);
                w.vy = EGSMathFIXMul(w.vy, f);
                w.vz = EGSMathFIXMul(w.vz, f);
            } else {
                w.vx *= 2;
                w.vy *= 2;
                w.vz *= 2;
            }
        }
        w.vx = -w.vx;
        w.vy = -w.vy;
        w.vz = -w.vz;
        SF_CB_MOVE->nextAccel.vx += w.vx;
        SF_CB_MOVE->nextAccel.vy += w.vy;
        SF_CB_MOVE->nextAccel.vz += w.vz;
    }
#undef SF_CB_MOVE
}
#endif


/* SF1 unit: counterpart_matches part 100 of 128 */
/* 0x8006FED0: CollisionGobjBasicUpdate_Human (prototype and demo MAP name). Floor and wall collision for human characters: clamps the pending move against the floor (using the hip motion of the current animation frame), derives the ground normal from two edge samples (OuterProduct0) and refreshes the shadow matrix (ShadowCalculateProjectionMatrix), applies slope push, bounce and friction to the acceleration, then runs the position/velocity/movement updates and the post-collision helpers CollisionGobjClassifyLanding and sub_8006FB70. The zero quad is the 16-byte constant at 0x800122B4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void CollisionGobjBasicUpdate_Human(uint8_t *gobj)
{
    typedef struct SfHumQuad { int32_t x; int32_t y; int32_t z; int32_t w; } SfHumQuad;
    typedef struct SfHumChar {
        uint8_t opaque000[68];
        uint8_t dirty_044;
        uint8_t pad_045[3];
        SfHumQuad end0_048;
        SfHumQuad end1_058;
        int32_t len_068;
        SfHumQuad dir_06c;
        uint8_t opaque07c[48];
        int32_t push_z_0ac;
        int32_t push_y_0b0;
        uint8_t opaque0b4[128];
        uint8_t shadow_ok_134;
        uint8_t pad_135[3];
        int16_t shadow_138[16];
    } SfHumChar;
    typedef struct SfHumMove {
        SfHumQuad pos_000;
        uint8_t opaque010[64];
        SfHumQuad delta_050;
        SfHumQuad vel_060;
        SfHumQuad acc_070;
        uint8_t opaque080[140];
        SfHumQuad lowest_10c;
        uint8_t opaque11c[16];
        int32_t height_12c;
        uint8_t opaque130[16];
        SfHumQuad edge_base_140;
        SfHumQuad edge_normal_150;
        uint8_t opaque160[52];
        uint32_t flags_194;
        SfHumChar *chr_198;
    } SfHumMove;
    typedef struct SfHumFrame { int16_t m[9]; } SfHumFrame;
    typedef struct SfHumAnim { uint8_t opaque0[12]; SfHumFrame *frame; } SfHumAnim;
    typedef struct SfHumGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[4]; SfHumAnim *anim; SfHumMove *move; } SfHumGobj;
#define SF_HUM_MOVE (((SfHumGobj *)gobj)->move)
#define SF_HUM_FRAME (((SfHumGobj *)gobj)->anim->frame->m)
#define SF_HUM_FIX(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
#define SF_HUM_ABS(v) ((v) >= 0 ? (v) : -(v))
#define SF_HUM_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SF_HUM_DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
    /* The zero quad is the 16-byte constant at 0x800122B4. */
#ifdef SF_PS1_MATCHING
    extern const SfHumQuad sfHumZeroQuad __asm__("SfCollisionZeroQuad");
#else
    static const SfHumQuad sfHumZeroQuad = { 0, 0, 0, 0 };
#endif
    extern uint8_t *CASGetHipMotion(int32_t id);
    extern void OuterProduct0(void *a, void *b, void *out);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    extern int32_t MovementGobjUpdateVelocity(const void *gobj, uint32_t first, uint32_t second);
    extern int32_t ShadowCalculateProjectionMatrix(void *normal, void *matrix);
    extern void CollisionGobjClassifyLanding(uint8_t *gobj);
    extern void sub_8006FB70(uint8_t *gobj, int32_t height);
    extern void CollisionGobjApplyBounce(uint8_t *gobj);
    SfHumQuad pos;
    SfHumQuad push;
    SfHumQuad e0;
    SfHumQuad e1;
    SfHumQuad base;
    SfHumQuad nrm;
    SfHumQuad dir;
    SfHumQuad tmp;
    SfHumQuad d;
    SfHumQuad q;
    int32_t dist0;
    int32_t dist1;
    int32_t len;
    SfHumMove *move;
    SfHumChar *chr;
    int8_t *hip;
    int32_t k;
    int32_t y;

    push = sfHumZeroQuad;
    if (gobj != 0 && SF_HUM_MOVE != 0 && SF_HUM_MOVE->chr_198 != 0) {
        move = SF_HUM_MOVE;
        chr = move->chr_198;
        pos = move->pos_000;
        hip = (int8_t *)CASGetHipMotion(((SfHumGobj *)gobj)->id);
        if (hip != 0) {
            push.z -= hip[2] << 12;
            push.x -= hip[0] << 12;
            pos.y -= hip[1];
        } else {
            d = sfHumZeroQuad;
            q = move->lowest_10c;
            q.y -= 9;
            pos.y = q.y + d.y;
        }
        e0 = move->chr_198->end0_048;
        e1 = move->chr_198->end1_058;
        if (chr->dirty_044) {
            d.x = e1.x - e0.x;
            d.y = e1.y - e0.y;
            d.z = e1.z - e0.z;
            if (d.x == 0 && d.z == 0) {
                nrm.y = 0x1000;
                nrm.x = 0;
                nrm.z = 0;
                base.x = e0.x;
                base.y = SF_HUM_MIN(e0.y, e1.y);
                base.z = e0.z;
            } else {
                q.y = 0;
                q.x = d.z;
                q.z = -d.x;
                OuterProduct0(&d, &q, &nrm);
                GTEMath_VectorNormal((uint32_t)(uintptr_t)&nrm, (uint32_t)(uintptr_t)&nrm);
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&e0, (uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&dist0);
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&e1, (uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&dist1);
                if (dist0 <= dist1) {
                    base = e0;
                } else {
                    base = e1;
                }
            }
            dir.y = 0;
            dir.x = d.x;
            dir.z = d.z;
            EGSMath_VectorModulus(&dir, &len);
            if (len != 0) {
                dir.x = EGSMathFIXDiv(dir.x, len);
                dir.y = dir.y;
                dir.z = EGSMathFIXDiv(dir.z, len);
            } else {
                dir.x = 0;
                dir.y = 0;
                dir.z = 0;
            }
            len <<= 12;
            move->edge_base_140 = base;
            move->edge_normal_150 = nrm;
            chr->len_068 = len;
            chr->dir_06c = dir;
            chr->dirty_044 = 0;
            chr->shadow_ok_134 = ShadowCalculateProjectionMatrix(&nrm, chr->shadow_138);
        } else {
            base = move->edge_base_140;
            nrm = move->edge_normal_150;
            len = chr->len_068;
            dir = chr->dir_06c;
        }
        {
            SfHumQuad acc;
            SfHumQuad fwd;
            SfHumQuad right;
            SfHumQuad tmp2;
            int32_t dot;
            int32_t dot2;
            int32_t h;
            int32_t h2;

            if (SF_HUM_MOVE->flags_194 & 4) {
                acc = sfHumZeroQuad;
                if (SF_HUM_MOVE->flags_194 & 0x100000) {
                    push.z -= chr->push_z_0ac;
                    push.y -= chr->push_y_0b0;
                    fwd.x = SF_HUM_FRAME[2];
                    fwd.y = SF_HUM_FRAME[5];
                    fwd.z = SF_HUM_FRAME[8];
                    fwd.y = -fwd.y;
                    right.x = fwd.z;
                    right.y = 0;
                    right.z = -fwd.x;
                    if (push.x != 0) {
                        tmp.x = EGSMathFIXMul(right.x, push.x);
                        tmp.y = EGSMathFIXMul(right.y, push.x);
                        tmp.z = EGSMathFIXMul(right.z, push.x);
                        acc.x += tmp.x;
                        acc.y += tmp.y;
                        acc.z += tmp.z;
                    }
                    if (push.z != 0) {
                        tmp.x = EGSMathFIXMul(fwd.x, push.z);
                        tmp.y = EGSMathFIXMul(fwd.y, push.z);
                        tmp.z = EGSMathFIXMul(fwd.z, push.z);
                        acc.x += tmp.x;
                        acc.y += tmp.y;
                        acc.z += tmp.z;
                    }
                    (void)&dot;
                    dot = SF_HUM_DOT(acc, nrm);
                    tmp2.x = EGSMathFIXMul(nrm.x, dot);
                    tmp2.y = EGSMathFIXMul(nrm.y, dot);
                    tmp2.z = EGSMathFIXMul(nrm.z, dot);
                    acc.x -= tmp2.x;
                    acc.y -= tmp2.y;
                    acc.z -= tmp2.z;
                    acc.y += push.y;
                }
                fwd = move->vel_060;
                acc.x += fwd.x;
                acc.y += fwd.y;
                acc.z += fwd.z;
                right = move->acc_070;
                acc.x += right.x;
                acc.y += right.y;
                acc.z += right.z;
                (void)&dot2;
                dot2 = SF_HUM_DOT(acc, nrm);
                if (dot2 < 0) {
                    if (chr->push_y_0b0 == 0) {
                        k = 0xCCCC;
                        if (SF_HUM_MOVE->flags_194 & 0x100000) {
                            fwd.x = EGSMathFIXMul(nrm.x, 0xCCCC);
                            fwd.y = EGSMathFIXMul(nrm.y, 0xCCCC);
                            fwd.z = EGSMathFIXMul(nrm.z, 0xCCCC);
                            acc.x += fwd.x;
                            acc.y += fwd.y;
                            acc.z += fwd.z;
                        } else {
                            acc.x = EGSMathFIXMul(nrm.x, dot2 + k);
                            acc.y = EGSMathFIXMul(nrm.y, dot2 + k);
                            acc.z = EGSMathFIXMul(nrm.z, dot2 + k);
                        }
                    }
                    acc.x = -acc.x;
                    acc.y = -acc.y;
                    acc.z = -acc.z;
                    SF_HUM_MOVE->acc_070.x += acc.x;
                    SF_HUM_MOVE->acc_070.y += acc.y;
                    SF_HUM_MOVE->acc_070.z += acc.z;
                }
            }
            MovementGobjUpdateVelocity(gobj, 1, 0);
            MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 1, 0);
            SF_HUM_MOVE->flags_194 &= ~0x100;
            SF_HUM_MOVE->flags_194 &= ~4;
            SF_HUM_MOVE->flags_194 &= ~0x100000;
            right = sfHumZeroQuad;
            fwd = SF_HUM_MOVE->delta_050;
            tmp.x = pos.x - base.x;
            tmp.y = pos.y - base.y;
            tmp.z = pos.z - base.z;
            tmp.x <<= 12;
            tmp.y <<= 12;
            tmp.z <<= 12;
            tmp.x += fwd.x;
            tmp.y += fwd.y;
            tmp.z += fwd.z;
            (void)&h;
            h = SF_HUM_DOT(tmp, nrm);
            if (h <= 0x4CC0) {
                (void)&h2;
                h2 = -SF_HUM_DOT(fwd, nrm);
                SF_HUM_MOVE->flags_194 |= 4;
                if (nrm.y >= 0xB50) {
                    SF_HUM_MOVE->flags_194 |= 0x100000;
                }
                right.x = EGSMathFIXMul(nrm.x, -h);
                right.y = EGSMathFIXMul(nrm.y, -h);
                right.z = EGSMathFIXMul(nrm.z, -h);
            }
            SF_HUM_MOVE->delta_050.x += right.x;
            SF_HUM_MOVE->delta_050.y += right.y;
            SF_HUM_MOVE->delta_050.z += right.z;
            chr->push_z_0ac = 0;
            chr->push_y_0b0 = 0;
            {
                SfHumQuad dl;
                SfHumQuad p;
                SfHumQuad r;
                SfHumQuad perp;
                int32_t cross;
                int32_t side;

                if (len != 0 || e0.y == e1.y) {
                    tmp2 = sfHumZeroQuad;
                    dl = SF_HUM_MOVE->delta_050;
                    dl.x = SF_HUM_FIX(dl.x);
                    dl.y = SF_HUM_FIX(dl.y);
                    dl.z = SF_HUM_FIX(dl.z);
                    p.x = pos.x + dl.x;
                    p.y = pos.y + dl.y;
                    p.z = pos.z + dl.z;
                    r.x = p.x - e0.x;
                    r.y = p.y - e0.y;
                    r.z = p.z - e0.z;
                    if (e0.x != e1.x || e0.y != e1.y || e0.z != e1.z) {
                        (void)&cross;
                        cross = r.x * dir.x + r.z * dir.z;
                        if (cross < -6) {
                            tmp2.x = -(r.x << 12);
                            tmp2.y = r.y > 0 ? 0 : -(r.y << 12);
                            tmp2.z = -(r.z << 12);
                            if (nrm.y < 0xB50 && e0.y <= e1.y) {
                                SF_HUM_MOVE->chr_198->dirty_044 = 1;
                                SF_HUM_MOVE->chr_198->end0_048 = e0;
                                SF_HUM_MOVE->chr_198->end1_058 = e0;
                            }
                        } else if (cross > len + 6) {
                            tmp2.x = (e1.x - p.x) << 12;
                            tmp2.y = ((e1.y - p.y) > 0 ? (e1.y - p.y) : 0) << 12;
                            tmp2.z = (e1.z - p.z) << 12;
                            if (nrm.y < 0xB50 && e0.y >= e1.y) {
                                SF_HUM_MOVE->chr_198->dirty_044 = 1;
                                SF_HUM_MOVE->chr_198->end0_048 = e1;
                                SF_HUM_MOVE->chr_198->end1_058 = e1;
                            }
                        } else {
                            perp.x = dir.z;
                            perp.y = 0;
                            perp.z = -dir.x;
                            (void)&side;
                            side = r.x * perp.x + r.z * perp.z;
                            if (SF_HUM_ABS(side) > 0x6660) {
                                tmp2.x = EGSMathFIXMul(perp.x, -side);
                                tmp2.y = EGSMathFIXMul(perp.y, -side);
                                tmp2.z = EGSMathFIXMul(perp.z, -side);
                            }
                        }
                    } else {
                        tmp2.x = -(r.x << 12);
                        tmp2.y = 0;
                        tmp2.z = -(r.z << 12);
                    }
                    SF_HUM_MOVE->delta_050.x += tmp2.x;
                    SF_HUM_MOVE->delta_050.y += tmp2.y;
                    SF_HUM_MOVE->delta_050.z += tmp2.z;
                }
                MovementGobjUpdatePosition(gobj, 1, 0);
                dl = SF_HUM_MOVE->pos_000;
                p.x = e1.x - e0.x;
                p.y = e1.y - e0.y;
                p.z = e1.z - e0.z;
                if (p.x == 0 && p.z == 0) {
                    y = SF_HUM_MIN(e0.y, e1.y);
                } else if (SF_HUM_ABS(p.x) > SF_HUM_ABS(p.z)) {
                    y = e0.y + p.y * (dl.x - e0.x) / p.x;
                } else {
                    y = e0.y + p.y * (dl.z - e0.z) / p.z;
                }
                SF_HUM_MOVE->height_12c = y;
                CollisionGobjClassifyLanding(gobj);
                sub_8006FB70(gobj, h);
                CollisionGobjApplyBounce(gobj);
            }
        }
    }
#undef SF_HUM_MOVE
#undef SF_HUM_FRAME
#undef SF_HUM_FIX
#undef SF_HUM_ABS
#undef SF_HUM_MIN
#undef SF_HUM_DOT
}


/* SF1 unit: counterpart_matches part 33 of 128 */
/* 0x80070F74: CollisionGobjBasicUpdate_NonHuman (prototype MAP name). Floor
   collision for non-human objects: pushes the pending move back above the
   floor height, flags ground contact, applies bounce and friction to the
   acceleration, then runs the position/velocity/movement updates. The zero
   quad is the 16-byte constant at 0x800122B4. */
void CollisionGobjBasicUpdate_NonHuman(uint8_t *gobj)
{
    typedef struct SfCollisionBasicMove {
        SfTransformVector4 pos_000;
        uint8_t opaque010[64];
        int32_t delta_050[3];
        int32_t pad_05c;
        SfTransformVector4 vel_060;
        SfTransformVector4 acc_070;
        uint8_t opaque080[137];
        uint8_t mode_109;
        uint8_t pad_10a[2];
        SfTransformVector4 lowest_10c;
        uint8_t opaque11c[16];
        int32_t floor_12c;
        int32_t bounce_130;
        int32_t friction_134;
        uint8_t opaque138[92];
        uint32_t flags_194;
    } SfCollisionBasicMove;
#define SF_COLL_BASIC_MOVE ((SfCollisionBasicMove *)*(uint8_t **)(gobj + 12))
#define SF_COLL_BASIC_FIX(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
    extern const SfTransformVector4 SfCollisionZeroQuad;
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    extern int32_t MovementGobjUpdateVelocity(const void *gobj, uint32_t first, uint32_t second);
    extern void CollisionGobjApplyBounce(uint8_t *gobj);
    SfTransformVector4 push;
    SfTransformVector4 base;
    SfTransformVector4 v;
    SfTransformVector4 vel;
    SfTransformVector4 acc;
    int32_t bounce;
    int32_t friction;
    SfCollisionBasicMove *move = SF_COLL_BASIC_MOVE;

    (void)&bounce;
    push = SfCollisionZeroQuad;
    SF_COLL_BASIC_MOVE->flags_194 &= ~4;
    SF_COLL_BASIC_MOVE->flags_194 &= ~0x100000;
    if (move->mode_109 == 3) {
        base = move->lowest_10c;
    } else {
        base = move->pos_000;
    }
    push.y = move->floor_12c - base.y - SF_COLL_BASIC_FIX(move->delta_050[1]);
    if ((push.y < 0 ? -push.y : push.y) <= 0x7FFFE) {
        push.y <<= 12;
        if (push.y >= -0x4CC0 && move->delta_050[1] <= 0x54C0) {
            v.x = SF_COLL_BASIC_MOVE->vel_060.x + SF_COLL_BASIC_MOVE->acc_070.x;
            v.y = SF_COLL_BASIC_MOVE->vel_060.y + SF_COLL_BASIC_MOVE->acc_070.y;
            v.z = SF_COLL_BASIC_MOVE->vel_060.z + SF_COLL_BASIC_MOVE->acc_070.z;
            if (v.y <= 0x54C0) {
                SF_COLL_BASIC_MOVE->flags_194 |= 4;
                SF_COLL_BASIC_MOVE->flags_194 |= 0x100000;
            }
            move->delta_050[0] += push.x;
            move->delta_050[1] += push.y;
            move->delta_050[2] += push.z;
            if (SF_COLL_BASIC_MOVE->flags_194 & 4) {
                v = SfCollisionZeroQuad;
                vel = move->vel_060;
                acc = move->acc_070;
                vel.x += acc.x;
                vel.y += acc.y;
                vel.z += acc.z;
                bounce = move->bounce_130;
                friction = move->friction_134;
                v.y = 0;
                if (vel.y < 0) {
                    v.y = -vel.y;
                }
                if (bounce != 0 && vel.y < 0) {
                    bounce = EGSMathFIXMul(vel.y, -bounce);
                    v.y += bounce;
                }
                if (friction != 0 && vel.y < 0) {
                    vel.y = 0;
                    acc.x = EGSMathFIXMul(vel.x, -friction);
                    acc.y = EGSMathFIXMul(vel.y, -friction);
                    acc.z = EGSMathFIXMul(vel.z, -friction);
                    v.x += acc.x;
                    v.y += acc.y;
                    v.z += acc.z;
                }
                move->acc_070.x += v.x;
                move->acc_070.y += v.y;
                move->acc_070.z += v.z;
            }
        }
    }
    MovementGobjUpdatePosition(gobj, 1, 0);
    MovementGobjUpdateVelocity(gobj, 1, 0);
    MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 1, 0);
    CollisionGobjApplyBounce(gobj);
#undef SF_COLL_BASIC_MOVE
#undef SF_COLL_BASIC_FIX
}


/* SF1 unit: demo_map_matches part 202 of 270 */
/* 0x80071384: CollisionGobjPhysicsStep (authored name; retail-only routine with no counterpart in either MAP). Retail-only physics step for a moving object: clears the transient move flags, runs the mode-1 or mode-3 integrator, resets the state accumulators, applies any pending push vector (12-bit scaled) to the position, then updates movement and collision. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjPhysicsStep(void *arg)
{
    typedef struct SfPhState {
        int32_t mode;
        uint8_t pad04[8];
        int32_t a;
        int32_t b;
        int32_t c;
        uint8_t pad18[4];
        uint8_t on0;
        uint8_t on1;
        uint8_t on2;
        uint8_t on3;
    } SfPhState;
    typedef struct SfPhMove {
        uint8_t pad00[80];
        int32_t pos[3];
        uint8_t pad5C[296];
        int32_t push[3];
        uint8_t pad190[4];
        uint32_t flags;
        uint8_t pad198[8];
        SfPhState *state;
    } SfPhMove;
    typedef struct SfPhInfo { uint8_t pad00[10]; uint8_t flags; } SfPhInfo;
    typedef struct SfPhObj { uint8_t pad00[8]; SfPhInfo *info; SfPhMove *move; } SfPhObj;
    extern void CollisionGobjUpdateModeGrab(SfPhObj *obj);
    extern void CollisionGobjUpdateModePush(SfPhObj *obj);
    extern void CollisionGobjClassifyLanding(SfPhObj *obj);
    extern int32_t MovementGobjUpdatePosition(SfPhObj *obj, int32_t a, int32_t b);
    extern void CollisionGobjApplyBounce(SfPhObj *obj);
    SfPhObj *obj = (SfPhObj *)arg;
    SfPhState *state;
    int32_t *push;

    if (obj == 0 || obj->move == 0 || obj->move->state == 0) {
        return 0;
    }
    obj->move->flags &= ~0x100000;
    obj->move->flags &= ~4;
    obj->move->flags &= ~2;
    switch (obj->move->state->mode) {
    case 1:
        CollisionGobjUpdateModeGrab(obj);
        break;
    case 3:
        CollisionGobjUpdateModePush(obj);
        break;
    default:
        return 0;
    }
    CollisionGobjClassifyLanding(obj);
    state = obj->move->state;
    state->a = 0;
    state->b = 0;
    state->c = 0;
    state->on0 = 1;
    state->on1 = 1;
    state->on2 = 1;
    state->on3 = 1;
    push = obj->move->push;
    if (push[0] != 0 || push[1] != 0 || push[2] != 0) {
        push[0] <<= 12;
        push[1] <<= 12;
        push[2] <<= 12;
        obj->move->pos[0] += push[0];
        obj->move->pos[1] += push[1];
        obj->move->pos[2] += push[2];
        push[0] = 0;
        push[1] = 0;
        push[2] = 0;
    }
    if ((obj->info->flags & 2) || obj->move->state->mode == 1) {
        MovementGobjUpdatePosition(obj, 1, 0);
    }
    CollisionGobjApplyBounce(obj);
    return 1;
}
#endif


/* 0x8007159C: sub_8007159C (counterpart of the prototype collision.c func_8007112C, unnamed in SIPHON.MAP). Contact projection for a moving object, called from cobj.c with the requested motion and its list of contacts. Picks up to three contact planes the motion pushes into, reorders the list so they come first and returns their count, the remaining slide vector, and (for one or three planes) the slide axis and length; two planes slide along their crease. It then shares the blocked part of the motion between the chosen contacts as a push vector and a 12-bit weight. FORCED: shaping_local x2 (the by-address dot products and the addressed share local) and spelled_arithmetic x1 (*& on six offset-0 member stores); each is marked in the body. Natural best 806/822 words. Contact layout after MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/collision.c CollHit, used with the author's permission); the function itself is still assembly there. Reconstructed from the US retail executable. PS1-only: host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
int32_t sub_8007159C(SfGteVector *motion, SfGteVector *slideOut, SfGteVector *axis, int32_t *slideLength, void *hitList, int32_t *hitCount)
{
    typedef struct SfCollisionHit {
        uint8_t pad00[0x44];
        SfGteVector normal;
        uint8_t pad54[0x14];
        SfGteVector push;
        int32_t weight;
    } SfCollisionHit;
    extern int32_t SfProjMul(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern int32_t SfProjDiv(int32_t a, int32_t b) __asm__("EGSMathFIXDiv");
    extern void SfProjModulus(SfGteVector *v, int32_t *length) __asm__("EGSMath_VectorModulus");
    extern void SfProjNormal(SfGteVector *in, SfGteVector *out) __asm__("GTEMath_VectorNormal");
    extern void SfProjCross(SfGteVector *a, SfGteVector *b, SfGteVector *out) __asm__("OuterProduct12");
    extern void SfProjSolve2(SfGteVector *rows, int32_t *params) __asm__("EGSMathINT_SolveLinear2VectorEquationForParameters");
    extern void SfProjSolve3(SfGteVector *rows, int32_t *params) __asm__("EGSMathINT_SolveLinear3VectorEquationForParameters");
    extern SfGteVector SfCollisionSolveRows_8011E940[4];
    extern int32_t SfCollisionSolveParams_8011E980[6];
#define hits ((SfCollisionHit **)hitList)
#define rows SfCollisionSolveRows_8011E940
#define params SfCollisionSolveParams_8011E980
#define SF_PROJ_DOT(a, b) (SfProjMul((a).vx, (b).vx) + SfProjMul((a).vy, (b).vy) + SfProjMul((a).vz, (b).vz))
/* FORCED (shaping_local): the dot products go through the result's address, as an inlined by-address helper would. */
#define SF_PROJ_DOT_INTO(a, b, out) (*(out) = SF_PROJ_DOT(*(a), *(b)))
#define SF_PROJ_ABS(x) ((x) >= 0 ? (x) : -(x))
#define SF_PROJ_MIN_PUSH (-0x3320)    /* later passes need a dot below -3.2 (1.0 = 0x1000) */
#define SF_PROJ_MAX_ALIGNMENT 0xF0B   /* skip planes within about 20 degrees of one already chosen */
    SfGteVector blocked;
    SfGteVector slide;
    SfGteVector probe;
    SfGteVector normal;
    SfGteVector chosen[3];
    int32_t dot;
    int32_t alignment;
    int32_t blockedLength;
    int32_t share;
    int32_t contacts;
    int32_t best;
    int32_t minDot;
    int32_t i;
    SfCollisionHit **nextSlot;
    SfCollisionHit *swap;

    /* Choose up to three contact planes. Each pass takes the remaining hit whose normal most
       opposes the current direction and moves it to the front of the list. */
    contacts = 0;
    nextSlot = hits;
    do {
        switch (contacts) {
        case 0:
            probe = *motion;
            break;
        case 1:
            probe = slide;
            break;
        case 2:
            probe = slide;
            break;
        }
        best = -1;
        minDot = 0x7FFFFFFF;
        for (i = contacts; i < *hitCount; i++) {
            normal = hits[i]->normal;
            SF_PROJ_DOT_INTO(&probe, &normal, &dot);
            if (((contacts == 0 && dot < 0) || dot < SF_PROJ_MIN_PUSH) && dot < minDot) {
                switch (contacts) {
                case 0:
                    best = i;
                    minDot = dot;
                    break;
                case 1:
                    SF_PROJ_DOT_INTO(&chosen[0], &normal, &alignment);
                    if (SF_PROJ_ABS(alignment) < SF_PROJ_MAX_ALIGNMENT) {
                        best = i;
                        minDot = dot;
                    }
                    break;
                case 2:
                    SF_PROJ_DOT_INTO(&chosen[0], &normal, &alignment);
                    if (SF_PROJ_ABS(alignment) < SF_PROJ_MAX_ALIGNMENT) {
                        SF_PROJ_DOT_INTO(&chosen[1], &normal, &alignment);
                        if (SF_PROJ_ABS(alignment) < SF_PROJ_MAX_ALIGNMENT) {
                            best = i;
                            minDot = dot;
                        }
                    }
                    break;
                }
            }
        }
        if (best >= 0) {
            chosen[contacts] = hits[best]->normal;
            switch (contacts) {
            case 0:
                /* One plane: remove the motion's component along its normal. */
                blocked.vx = SfProjMul(chosen[0].vx, minDot);
                blocked.vy = SfProjMul(chosen[0].vy, minDot);
                blocked.vz = SfProjMul(chosen[0].vz, minDot);
                slide.vx = motion->vx - blocked.vx;
                slide.vy = motion->vy - blocked.vy;
                slide.vz = motion->vz - blocked.vz;
                break;
            case 1:
                /* Two planes: slide only along the crease where they meet. FORCED (spelled_arithmetic):
                   storing a member at offset 0 through *& makes GCC treat it as a plain memory store,
                   so the scheduler orders it against the other loads and stores as retail does. */
                SfProjCross(&chosen[1], &chosen[0], axis);
                SfProjNormal(axis, axis);
                *slideLength = SF_PROJ_DOT(*motion, *axis);
                *&slide.vx = SfProjMul(axis->vx, *slideLength);
                slide.vy = SfProjMul(axis->vy, *slideLength);
                slide.vz = SfProjMul(axis->vz, *slideLength);
                blocked.vx = motion->vx - slide.vx;
                blocked.vy = motion->vy - slide.vy;
                blocked.vz = motion->vz - slide.vz;
                break;
            case 2:
                /* Three planes: the motion is stopped completely. */
                blocked = *motion;
                slide.vx = 0;
                slide.vy = 0;
                slide.vz = 0;
                break;
            }
            swap = hits[best];
            hits[best] = *nextSlot;
            *nextSlot = swap;
            nextSlot++;
            contacts++;
        }
    } while (contacts < 3 && best >= 0);
    switch (contacts) {
    case 1:
        SfProjModulus(&slide, slideLength);
        if (*slideLength != 0) {
            axis->vx = SfProjDiv(slide.vx, *slideLength);
            axis->vy = SfProjDiv(slide.vy, *slideLength);
            axis->vz = SfProjDiv(slide.vz, *slideLength);
            break;
        }
        axis->vx = 0;
        axis->vy = 0;
        axis->vz = 0;
        break;
    case 2:
        break;
    case 3:
        *slideLength = 0;
        axis->vx = 0;
        axis->vy = 0;
        axis->vz = 0;
        break;
    }
    *hitCount = contacts;
    /* With no contacts, slide was never written and its unspecified value is copied out;
       the caller only uses it when contacts were found. See docs/BYTEMATCH.md. */
    *slideOut = slide;
    /* Share the blocked motion between the chosen contacts. With two or three, solve for the
       weights that rebuild the blocked direction from their normals. Each contact gets its
       weight and its push (its normal scaled by the blocked length and the weight). */
    switch (*hitCount) {
    case 1:
        hits[0]->push = blocked;
        hits[0]->weight = 0x1000;
        break;
    case 2:
        rows[0] = hits[0]->normal;
        rows[1] = hits[1]->normal;
        SfProjModulus(&blocked, &blockedLength);
        /* FORCED (shaping_local): taking share's address keeps it in a stack slot as retail does. */
        (void)&share;
        rows[2].vx = SfProjDiv(blocked.vx, blockedLength);
        rows[2].vy = SfProjDiv(blocked.vy, blockedLength);
        rows[2].vz = SfProjDiv(blocked.vz, blockedLength);
        SfProjSolve2(rows, params);
        share = SfProjDiv(params[1], params[0]);
        hits[0]->weight = share;
        rows[0].vx = SfProjMul(rows[0].vx, blockedLength);
        rows[0].vy = SfProjMul(rows[0].vy, blockedLength);
        rows[0].vz = SfProjMul(rows[0].vz, blockedLength);
        /* FORCED (spelled_arithmetic): *& on the offset-0 push store, as above. */
        *&hits[0]->push.vx = SfProjMul(rows[0].vx, share);
        hits[0]->push.vy = SfProjMul(rows[0].vy, share);
        hits[0]->push.vz = SfProjMul(rows[0].vz, share);
        share = SfProjDiv(params[3], params[2]);
        hits[1]->weight = share;
        rows[1].vx = SfProjMul(rows[1].vx, blockedLength);
        rows[1].vy = SfProjMul(rows[1].vy, blockedLength);
        rows[1].vz = SfProjMul(rows[1].vz, blockedLength);
        *&hits[1]->push.vx = SfProjMul(rows[1].vx, share);
        hits[1]->push.vy = SfProjMul(rows[1].vy, share);
        hits[1]->push.vz = SfProjMul(rows[1].vz, share);
        break;
    case 3:
        rows[0] = hits[0]->normal;
        rows[1] = hits[1]->normal;
        rows[2] = hits[2]->normal;
        SfProjModulus(&blocked, &blockedLength);
        (void)&share;
        rows[3].vx = SfProjDiv(blocked.vx, blockedLength);
        rows[3].vy = SfProjDiv(blocked.vy, blockedLength);
        rows[3].vz = SfProjDiv(blocked.vz, blockedLength);
        SfProjSolve3(rows, params);
        share = SfProjDiv(params[1], params[0]);
        hits[0]->weight = share;
        rows[0].vx = SfProjMul(rows[0].vx, blockedLength);
        rows[0].vy = SfProjMul(rows[0].vy, blockedLength);
        rows[0].vz = SfProjMul(rows[0].vz, blockedLength);
        *&hits[0]->push.vx = SfProjMul(rows[0].vx, share);
        hits[0]->push.vy = SfProjMul(rows[0].vy, share);
        hits[0]->push.vz = SfProjMul(rows[0].vz, share);
        share = SfProjDiv(params[3], params[2]);
        hits[1]->weight = share;
        rows[1].vx = SfProjMul(rows[1].vx, blockedLength);
        rows[1].vy = SfProjMul(rows[1].vy, blockedLength);
        rows[1].vz = SfProjMul(rows[1].vz, blockedLength);
        *&hits[1]->push.vx = SfProjMul(rows[1].vx, share);
        hits[1]->push.vy = SfProjMul(rows[1].vy, share);
        hits[1]->push.vz = SfProjMul(rows[1].vz, share);
        share = SfProjDiv(params[5], params[4]);
        hits[2]->weight = share;
        rows[2].vx = SfProjMul(rows[2].vx, blockedLength);
        rows[2].vy = SfProjMul(rows[2].vy, blockedLength);
        rows[2].vz = SfProjMul(rows[2].vz, blockedLength);
        *&hits[2]->push.vx = SfProjMul(rows[2].vx, share);
        hits[2]->push.vy = SfProjMul(rows[2].vy, share);
        hits[2]->push.vz = SfProjMul(rows[2].vz, share);
        break;
    }
    return 1;
#undef hits
#undef rows
#undef params
#undef SF_PROJ_DOT
#undef SF_PROJ_DOT_INTO
#undef SF_PROJ_ABS
#undef SF_PROJ_MIN_PUSH
#undef SF_PROJ_MAX_ALIGNMENT
}
#endif


/* SF1 unit: claude_main_r7_forced part 8 of 10 */
/* 0x80072274: CollisionGobjExchangeMomentum (counterpart of the prototype collision.c func_80071E04, unnamed in SIPHON.MAP). Momentum exchange between an object and the object it touches: mass-scales both velocities, writes the relative velocity, and returns in the last argument the object's mass-scaled acceleration minus the change toward the shared velocity (the mass-weighted mean when the other object has mass, its velocity otherwise, zero without one). FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjExchangeMomentum(void *aPtr, void *bPtr, void *relPtr, void *outPtr)
{
    typedef struct SfRmMove {
        uint8_t pad00[96];
        SfGteVector vel;
        SfGteVector accel;
        uint8_t pad80[132];
        int32_t mass;
    } SfRmMove;
    typedef struct SfRmGobj {
        uint8_t pad00[12];
        SfRmMove *move;
    } SfRmGobj;
#define a ((SfRmGobj *)aPtr)
#define b ((SfRmGobj *)bPtr)
#define rel ((SfGteVector *)relPtr)
#define out ((SfGteVector *)outPtr)
    SfGteVector va;
    SfGteVector vb;
    SfGteVector aa;
    SfGteVector ab;
    SfGteVector pa;
    SfGteVector pb;
    SfGteVector sum;
    SfGteVector vc;
    SfGteVector dv;
    int32_t ratio;
    int32_t ma;
    int32_t mb;

    /* FORCED: taking ratio's address keeps it in a stack slot (sp+160, spilled around the three EGSMathFIXMul calls
       through $5) as retail does, as in the prototype func_80071E04. Without it ratio lives in s0 and the frame is
       184 bytes (best natural result 136/250 words). */
    (void)&ratio;
    va = a->move->vel;
    aa = a->move->accel;
    ma = a->move->mass;
    if (ma == 0x1000) {
        pa = va;
    } else {
        pa.vx = EGSMathFIXMul(va.vx, ma);
        pa.vy = EGSMathFIXMul(va.vy, ma);
        pa.vz = EGSMathFIXMul(va.vz, ma);
    }
    if (b != 0 && b->move != 0) {
        vb = b->move->vel;
        ab = b->move->accel;
        rel->vx = va.vx - vb.vx;
        rel->vy = va.vy - vb.vy;
        rel->vz = va.vz - vb.vz;
        mb = b->move->mass;
        if (mb > 0) {
            if (mb == 0x1000) {
                pb = vb;
            } else {
                pb.vx = EGSMathFIXMul(vb.vx, mb);
                pb.vy = EGSMathFIXMul(vb.vy, mb);
                pb.vz = EGSMathFIXMul(vb.vz, mb);
            }
            sum.vx = pa.vx + pb.vx;
            sum.vy = pa.vy + pb.vy;
            sum.vz = pa.vz + pb.vz;
            ratio = EGSMathFIXDiv(ma, ma + mb);
            vc.vx = EGSMathFIXMul(sum.vx, ratio);
            vc.vy = EGSMathFIXMul(sum.vy, ratio);
            vc.vz = EGSMathFIXMul(sum.vz, ratio);
        } else if (ma == 0x1000) {
            vc = vb;
        } else {
            vc.vx = EGSMathFIXMul(vb.vx, ma);
            vc.vy = EGSMathFIXMul(vb.vy, ma);
            vc.vz = EGSMathFIXMul(vb.vz, ma);
        }
    } else {
        ab.vx = 0;
        ab.vy = 0;
        ab.vz = 0;
        *rel = va;
        vc.vx = 0;
        vc.vy = 0;
        vc.vz = 0;
    }
    dv.vx = vc.vx - pa.vx;
    dv.vy = vc.vy - pa.vy;
    dv.vz = vc.vz - pa.vz;
    if (ma == 0x1000) {
        *out = aa;
    } else {
        out->vx = EGSMathFIXMul(aa.vx, ma);
        out->vy = EGSMathFIXMul(aa.vy, ma);
        out->vz = EGSMathFIXMul(aa.vz, ma);
    }
    out->vx -= dv.vx;
    out->vy -= dv.vy;
    out->vz -= dv.vz;
    return 1;
#undef a
#undef b
#undef rel
#undef out
}
#endif

/* 0x8007265C: CollisionGobjDetectorDrive (counterpart of the prototype collision.c func_800721EC, the detector drive; unnamed in SIPHON.MAP). For the detector the object stands on: builds the drive force from the object's facing (or copies the stored drive when not attached), derives the velocity by the mass, adds the floor detector's next and current velocity on the unlocked axes (projected on the facing or its right when one axis is locked), clamps upward components, and in pure strafe removes the camera-right component of both. Retail adds the attached test (info+28) and reads the axis locks from info+29..31. FORCED (shaping_local, duplicate_alias): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjDetectorDrive(uint8_t *gobjPtr, void *det, void *velPtr, void *outPtr)
{
    typedef struct SfDmDet {
        uint8_t pad00[92];
        SfGteVector curVel;
        uint8_t pad6C[48];
        SfGteVector nextVel;
    } SfDmDet;
    typedef struct SfDmInfo {
        uint8_t pad00[12];
        SfGteVector drive;
        uint8_t attached;
        int8_t lock[3];
        uint8_t pad20[4];
        SfDmDet *floor;
    } SfDmInfo;
    typedef struct SfDmMove {
        uint8_t pad00[260];
        int32_t mass;
        uint8_t pad108[152];
        SfDmInfo *coll;
    } SfDmMove;
    typedef struct SfDmFrame {
        int16_t m[3][3];
    } SfDmFrame;
    typedef struct SfDmAnim {
        uint8_t pad00[12];
        SfDmFrame *frame;
    } SfDmAnim;
    typedef struct SfDmGobj {
        uint8_t pad00[8];
        SfDmAnim *anim;
        SfDmMove *move;
    } SfDmGobj;
    extern SfGteMatrix ***sfDmCamera __asm__("gCamera");
    extern uint8_t sfDmPureStrafe(uint8_t *gobj) __asm__("JoystickGobjIsInPureStrafe");
#define obj ((SfDmGobj *)gobjPtr)
#define vel ((SfGteVector *)velPtr)
#define out ((SfGteVector *)outPtr)
#define SF_DM_DOT(a, b) (EGSMathFIXMul((a).vx, (b).vx) + EGSMathFIXMul((a).vy, (b).vy) + EGSMathFIXMul((a).vz, (b).vz))
#define SF_DM_CAM (**sfDmCamera)
    SfGteVector fwd;
    SfGteVector right;
    SfGteVector t;
    SfGteVector g;
    int8_t free[3];
    int32_t mass;
    SfDmInfo *info;

    /* FORCED: (1) d1..d6 have their addresses taken ((void)&dN) so that each dot product lives in its own stack
       slot (sp+88..100, 168/172) and is reloaded through $5 around the EGSMathFIXMul calls, as in retail and the
       prototype func_800721EC; (2) the second multiplier of each drive term is read through a const view of info,
       which lets the t.vx store sink past that load into the call's delay slot as retail schedules it. Without them
       the best natural result is 94/586 words (size 2,320). */
    mass = obj->move->mass;
    info = obj->move->coll;
    vel->vx = 0;
    vel->vy = 0;
    vel->vz = 0;
    out->vx = 0;
    out->vy = 0;
    out->vz = 0;
    if (det == info->floor) {
        fwd.vx = obj->anim->frame->m[0][2];
        fwd.vy = obj->anim->frame->m[1][2];
        fwd.vz = obj->anim->frame->m[2][2];
        fwd.vy = -fwd.vy;
        right.vx = fwd.vz;
        right.vy = 0;
        right.vz = -fwd.vx;
        if (info->attached) {
            if (info->drive.vx != 0) {
                t.vx = EGSMathFIXMul(right.vx, info->drive.vx);
                t.vy = EGSMathFIXMul(right.vy, ((const SfDmInfo *)info)->drive.vx);
                t.vz = EGSMathFIXMul(right.vz, info->drive.vx);
                out->vx += t.vx;
                out->vy += t.vy;
                out->vz += t.vz;
            }
            if (info->drive.vz != 0) {
                t.vx = EGSMathFIXMul(fwd.vx, info->drive.vz);
                t.vy = EGSMathFIXMul(fwd.vy, ((const SfDmInfo *)info)->drive.vz);
                t.vz = EGSMathFIXMul(fwd.vz, info->drive.vz);
                out->vx += t.vx;
                out->vy += t.vy;
                out->vz += t.vz;
            }
            out->vy += info->drive.vy;
        } else {
            *out = info->drive;
        }
        *vel = *out;
        if (mass != 0x1000 && mass != 0) {
            vel->vx = EGSMathFIXDiv(vel->vx, mass);
            vel->vy = EGSMathFIXDiv(vel->vy, mass);
            vel->vz = EGSMathFIXDiv(vel->vz, mass);
        }
        free[0] = info->lock[0] == 0;
        free[1] = info->lock[1] == 0;
        free[2] = info->lock[2] == 0;
        if (free[0] || free[1] || free[2]) {
            g = info->floor->nextVel;
            if (free[0]) {
                if (free[2]) {
                    out->vx += g.vx;
                    out->vz += g.vz;
                } else {
                    int32_t d1;

                    (void)&d1;
                    d1 = SF_DM_DOT(g, right);
                    t.vx = EGSMathFIXMul(right.vx, d1);
                    t.vy = EGSMathFIXMul(right.vy, d1);
                    t.vz = EGSMathFIXMul(right.vz, d1);
                    out->vx += t.vx;
                    out->vy += t.vy;
                    out->vz += t.vz;
                }
            } else {
                int32_t d2;

                (void)&d2;
                d2 = SF_DM_DOT(g, fwd);
                t.vx = EGSMathFIXMul(fwd.vx, d2);
                t.vy = EGSMathFIXMul(fwd.vy, d2);
                t.vz = EGSMathFIXMul(fwd.vz, d2);
                out->vx += t.vx;
                out->vy += t.vy;
                out->vz += t.vz;
            }
            if (free[1]) {
                out->vy += g.vy;
            }
            if (mass != 0x1000 && mass != 0) {
                out->vx = EGSMathFIXMul(out->vx, mass);
                out->vy = EGSMathFIXMul(out->vy, mass);
                out->vz = EGSMathFIXMul(out->vz, mass);
            }
            if (out->vy <= 0) {
                out->vy = 0;
            }
            g = info->floor->curVel;
            if (free[0]) {
                if (free[2]) {
                    vel->vx += g.vx;
                    vel->vz += g.vz;
                } else {
                    int32_t d3;

                    (void)&d3;
                    d3 = SF_DM_DOT(g, right);
                    t.vx = EGSMathFIXMul(right.vx, d3);
                    t.vy = EGSMathFIXMul(right.vy, d3);
                    t.vz = EGSMathFIXMul(right.vz, d3);
                    vel->vx += t.vx;
                    vel->vy += t.vy;
                    vel->vz += t.vz;
                }
            } else {
                int32_t d4;

                (void)&d4;
                d4 = SF_DM_DOT(g, fwd);
                t.vx = EGSMathFIXMul(fwd.vx, d4);
                t.vy = EGSMathFIXMul(fwd.vy, d4);
                t.vz = EGSMathFIXMul(fwd.vz, d4);
                vel->vx += t.vx;
                vel->vy += t.vy;
                vel->vz += t.vz;
            }
            if (free[1]) {
                vel->vy += g.vy;
            }
            if (vel->vy <= 0) {
                vel->vy = 0;
            }
        }
    }
    if (sfDmPureStrafe(gobjPtr)) {
        SfGteVector axis;
        SfGteVector proj;
        SfGteMatrix cam;
        int32_t d5;
        int32_t d6;

        (void)&d5;
        (void)&d6;
        cam.m[0][0] = SF_DM_CAM->m[0][0];
        cam.m[0][1] = -SF_DM_CAM->m[0][1];
        cam.m[0][2] = SF_DM_CAM->m[0][2];
        cam.m[1][0] = -SF_DM_CAM->m[1][0];
        cam.m[1][1] = SF_DM_CAM->m[1][1];
        cam.m[1][2] = -SF_DM_CAM->m[1][2];
        cam.m[2][0] = SF_DM_CAM->m[2][0];
        cam.m[2][1] = -SF_DM_CAM->m[2][1];
        cam.m[2][2] = SF_DM_CAM->m[2][2];
        proj.vx = cam.m[0][0];
        proj.vy = cam.m[1][0];
        proj.vz = cam.m[2][0];
        axis.vx = -proj.vz;
        axis.vy = 0;
        axis.vz = proj.vx;
        d5 = SF_DM_DOT(*out, axis);
        proj.vx = EGSMathFIXMul(axis.vx, d5);
        proj.vy = EGSMathFIXMul(axis.vy, d5);
        proj.vz = EGSMathFIXMul(axis.vz, d5);
        out->vx -= proj.vx;
        out->vy -= proj.vy;
        out->vz -= proj.vz;
        d6 = SF_DM_DOT(*vel, axis);
        proj.vx = EGSMathFIXMul(axis.vx, d6);
        proj.vy = EGSMathFIXMul(axis.vy, d6);
        proj.vz = EGSMathFIXMul(axis.vz, d6);
        vel->vx -= proj.vx;
        vel->vy -= proj.vy;
        vel->vz -= proj.vz;
    }
    return 1;
#undef obj
#undef vel
#undef out
#undef SF_DM_DOT
#undef SF_DM_CAM
}
#endif


/* SF1 unit: main_a_retail part 278 of 278 */
/* iCollisionPhysicsVectorProjectOnFaces: retail 0x80072F84, 524 bytes. Name from SF2 SYPHON.MAP at 0x800949BC.
 * SF1 prototype 0x80072AE0 has the same body after relocating calls and jumps. Projects a vector onto the
 * plane of one contact face, along a contact edge direction (two faces), or to zero (three faces). */
void iCollisionPhysicsVectorProjectOnFaces(int32_t *vector, uint8_t **faces, int32_t count,
                                          SfTransformVector4 *direction, int32_t *result, int32_t *modulus)
{
#define SF_PROJECT_DOT(a, b, output) { \
    int32_t *destination = (output); \
    *destination = (int32_t)((uint32_t)EGSMathFIXMul((a)[0], (b)[0]) + \
                             (uint32_t)EGSMathFIXMul((a)[1], (b)[1]) + \
                             (uint32_t)EGSMathFIXMul((a)[2], (b)[2])); \
    }
    int32_t proj[3];
    int32_t dot;
    int32_t dot2;

    if (count == 1) {
        SF_PROJECT_DOT(vector, (int32_t *)(*faces + 0x44), &dot);
        proj[0] = EGSMathFIXMul(*(int32_t *)(*faces + 0x44), dot);
        proj[1] = EGSMathFIXMul(*(int32_t *)(*faces + 0x48), dot);
        proj[2] = EGSMathFIXMul(*(int32_t *)(*faces + 0x4C), dot);
        result[0] = (int32_t)((uint32_t)vector[0] - (uint32_t)proj[0]);
        result[1] = (int32_t)((uint32_t)vector[1] - (uint32_t)proj[1]);
        result[2] = (int32_t)((uint32_t)vector[2] - (uint32_t)proj[2]);
        if (modulus) {
            EGSMath_VectorModulus(result, modulus);
        }
    } else if (count == 2) {
        SF_PROJECT_DOT(vector, &direction->x, &dot2);
        result[0] = EGSMathFIXMul(direction->x, dot2);
        result[1] = EGSMathFIXMul(direction->y, dot2);
        result[2] = EGSMathFIXMul(direction->z, dot2);
        if (modulus) {
            *modulus = dot2 < 0 ? (int32_t)(0u - (uint32_t)dot2) : dot2;
        }
    } else if (count == 3) {
        result[0] = 0;
        result[1] = 0;
        result[2] = 0;
        if (modulus) {
            *modulus = 0;
        }
    }
#undef SF_PROJECT_DOT
}

