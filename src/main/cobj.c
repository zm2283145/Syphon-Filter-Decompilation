/* SF1 unit: main_a_retail part 49 of 278 */
/* iCollisionPhysicsFaceGetFrictionForceValue: retail 0x80073190, 84 bytes; prototype 0x80072CEC (SIPHON.MAP). */
int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t * face, int32_t * out)
{
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *modulus);
    int32_t modulus;
    EGSMath_VectorModulus(face + 104, &modulus);
    *out = EGSMathFIXMul(*(int32_t *)(face + 132), modulus);
    return 1;
}


/* SF1 unit: main_a_retail part 124 of 278 */
/* iCollisionPhysicsGetKineticFrictionForce: retail 0x800731E4, 244 bytes; prototype 0x80072D40 (SIPHON.MAP). */
int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t * velocity, int32_t friction, int32_t * force)
{
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *modulus);
    extern int32_t EGSMathFIXDiv(int32_t dividend, int32_t divisor);
    int32_t modulus;
    EGSMath_VectorModulus(velocity, &modulus);
    if (friction < modulus) {
        force[0] = EGSMathFIXMul(velocity[0], -friction);
        force[1] = EGSMathFIXMul(velocity[1], -friction);
        force[2] = EGSMathFIXMul(velocity[2], -friction);
        force[0] = EGSMathFIXDiv(force[0], modulus);
        force[1] = EGSMathFIXDiv(force[1], modulus);
        force[2] = EGSMathFIXDiv(force[2], modulus);
    } else {
        force[0] = -velocity[0];
        force[1] = -velocity[1];
        force[2] = -velocity[2];
    }
    return 1;
}


/* SF1 unit: demo_map_matches part 137 of 270 */
/* 0x800732D8: CobjContactNormalPush (authored name; the prototype counterpart func_80072E34 (cobj.c) is unnamed in the prototype SIPHON.MAP). Collision push-out: sums the contact normals whose Y is at least the physics minimum, then adds each qualifying normal scaled by -0xCCCC (or by 0x0CCCC000 / |sum| when there are several) to the output vector. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CobjContactNormalPush(void *physics, void **contacts, int32_t count, void *out)
{
    typedef struct SfCcV4 { int32_t x, y, z, pad; } SfCcV4;
    typedef struct SfCcV3 { int32_t x, y, z; } SfCcV3;
    typedef struct SfCcContact { uint8_t unknown_00[68]; SfCcV3 normal; } SfCcContact;
    typedef struct SfCcPhys { uint8_t unknown_00[36]; int32_t minNormalY; } SfCcPhys;
    extern void sfCcModulus(SfCcV4 *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    extern int32_t sfCcMul(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    SfCcV4 sum = { 0, 0, 0, 0 };
    SfCcV4 push;
    int32_t len;
    int32_t i;
    int32_t n = 0;
    int32_t scale;
    int32_t *v;

    for (i = 0; i < count; i++) {
        if (((SfCcContact *)contacts[i])->normal.y >= ((SfCcPhys *)physics)->minNormalY) {
            sum.x += ((SfCcContact *)contacts[i])->normal.x;
            sum.y += ((SfCcContact *)contacts[i])->normal.y;
            n++;
            sum.z += ((SfCcContact *)contacts[i])->normal.z;
        }
    }
    if (n > 0) {
        scale = 0xCCCC;
        if (n >= 2) {
            sfCcModulus(&sum, &len);
            scale = 0x0CCCC000 / len;
        }
        for (i = 0; i < count; i++) {
            if (((SfCcContact *)contacts[i])->normal.y >= ((SfCcPhys *)physics)->minNormalY) {
                v = &push.x;
                v[0] = sfCcMul(((SfCcContact *)contacts[i])->normal.x, -scale);
                v[1] = sfCcMul(((SfCcContact *)contacts[i])->normal.y, -scale);
                v[2] = sfCcMul(((SfCcContact *)contacts[i])->normal.z, -scale);
                ((SfCcV3 *)out)->x += push.x;
                ((SfCcV3 *)out)->y += push.y;
                ((SfCcV3 *)out)->z += push.z;
            }
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 165 of 270 */
/* 0x800734E4: CollisionPhysicsGobj_DetectorMotion (prototype and demo SIPHON.MAP name CollisionPhysicsGobj_DetectorMotion (cobj.c), at the aligned position). Collision detector motion response: combines the object's momentum exchange and its own drive with the detector, projects them onto the contact faces, decides static or kinetic contact from the projected speed (with hysteresis on the previous state), sets each contact's friction coefficient from the detector's floor or wall coefficients, sums the friction and registers the resulting force on the object and the negated force on the other object; returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t CollisionPhysicsGobj_DetectorMotion(void *self, void *other, void *physArg, void *contactsArg, int32_t count, uint8_t *kineticOut)
{
    typedef struct { int32_t x, y, z, w; } SfDmVec;
    typedef struct {
        uint8_t pad0[0x24];
        int32_t floorMinY, floorMaxY;
        int32_t wallStatic, wallKinetic, floorStatic, floorKinetic;
    } SfDmPhys;
    typedef struct {
        uint8_t pad0[0x44];
        SfDmVec normal;
        int32_t pad54;
        SfDmVec motion;
        uint8_t pad68[0x14];
        int32_t staticCoef, kineticCoef, coef;
    } SfDmContact;
    typedef struct { uint8_t pad0[0x10]; int32_t noProject; uint8_t pad14[0x18]; void *hold; } SfDmColl;
    typedef struct { uint8_t pad0[0x1A0]; SfDmColl *coll; } SfDmMove;
    typedef struct { uint8_t pad0[12]; SfDmMove *move; } SfDmGobj;
    extern void CollisionGobjExchangeMomentum(void *self, void *other, SfDmVec *a, SfDmVec *b);
    extern void CollisionGobjDetectorDrive(void *self, void *phys, SfDmVec *a, SfDmVec *b);
    extern void sub_8007159C(SfDmVec *v, SfDmVec *proj, SfDmVec *axis, int32_t *limit, SfDmContact **hits, int32_t *count);
    extern void iCollisionPhysicsVectorProjectOnFaces(SfDmVec *v, SfDmContact **hits, int32_t count, SfDmVec *axis, SfDmVec *out, int32_t *len);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *contact, int32_t *out);
    extern int32_t iCollisionPhysicsGetKineticFrictionForce(SfDmVec *v, int32_t force, SfDmVec *out);
    extern void CobjContactNormalPush(SfDmPhys *phys, SfDmContact **hits, int32_t count, SfDmVec *force);
    extern void PhysicsGobjRegisterForce(void *gobj, SfDmVec *force);
#define phys ((SfDmPhys *)physArg)
#define hits ((SfDmContact **)contactsArg)
#define SF_DM_COEF(hit, a, b)                       \
    if ((a) == 0x1000) {                            \
        (hit)->coef = (b);                          \
    } else if ((b) == 0x1000) {                     \
        (hit)->coef = (a);                          \
    } else {                                        \
        (hit)->coef = EGSMathFIXMul((a), (b));      \
    }
    SfDmVec a, b, c, d, e, f, axis, force;
    int32_t limit[2];
    SfDmVec h, fr, kin;
    int32_t len, friction;
    SfDmColl *coll;
    uint8_t prev, kinetic;
    int32_t staticSum, i;

    prev = *kineticOut;
    *kineticOut = 0;
    coll = ((SfDmGobj *)self)->move->coll;
    if (count == 0)
        return 1;
    CollisionGobjExchangeMomentum(self, other, &a, &b);
    CollisionGobjDetectorDrive(self, phys, &c, &d);
    if (coll->hold == NULL) {
        a.x += c.x; a.y += c.y; a.z += c.z;
        b.x += d.x; b.y += d.y; b.z += d.z;
    } else {
        a.y += c.y;
        b.y += d.y;
    }
    sub_8007159C(&b, &f, &axis, limit, hits, &count);
    e.x = b.x - f.x;
    e.y = b.y - f.y;
    e.z = b.z - f.z;
    if (count == 0)
        return 1;
    if (coll->hold != NULL && count != 3) {
        c.y = 0;
        d.y = 0;
        iCollisionPhysicsVectorProjectOnFaces(&c, hits, count, &axis, &c, NULL);
        iCollisionPhysicsVectorProjectOnFaces(&d, hits, count, &axis, &d, NULL);
        a.x += c.x; a.y += c.y; a.z += c.z;
        b.x += d.x; b.y += d.y; b.z += d.z;
    }
    force.x = 0;
    force.y = 0;
    force.z = 0;
    iCollisionPhysicsVectorProjectOnFaces(&a, hits, count, &axis, &h, &len);
    for (i = 0; i < count; i++)
        hits[i]->motion = h;
    if (prev == 0 ? len >= 0x3321 : len >= 0x1981) {
        kinetic = 1;
    } else {
        kinetic = 0;
    }
    staticSum = 0;
    fr.x = 0;
    fr.y = 0;
    fr.z = 0;
    for (i = 0; i < count; i++) {
        if (hits[i]->normal.y >= phys->floorMinY && hits[i]->normal.y <= phys->floorMaxY) {
            if (kinetic == 0) {
                SF_DM_COEF(hits[i], hits[i]->staticCoef, phys->floorStatic)
            } else {
                SF_DM_COEF(hits[i], hits[i]->kineticCoef, phys->floorKinetic)
            }
        } else if (kinetic == 0) {
            SF_DM_COEF(hits[i], hits[i]->staticCoef, phys->wallStatic)
        } else {
            SF_DM_COEF(hits[i], hits[i]->kineticCoef, phys->wallKinetic)
        }
        iCollisionPhysicsFaceGetFrictionForceValue((uint8_t *)hits[i], &friction);
        if (kinetic == 1) {
            iCollisionPhysicsGetKineticFrictionForce(&hits[i]->motion, friction, &kin);
            fr.x += kin.x;
            fr.y += kin.y;
            fr.z += kin.z;
        } else {
            staticSum += friction;
        }
    }
    if (kinetic == 1) {
        force.x = -e.x; force.y = -e.y; force.z = -e.z;
        force.x += fr.x; force.y += fr.y; force.z += fr.z;
    } else if (limit[0] < staticSum) {
        force.x = -b.x; force.y = -b.y; force.z = -b.z;
    } else {
        kinetic = 1;
        force.x = -e.x; force.y = -e.y; force.z = -e.z;
    }
    if (coll->noProject == 0)
        CobjContactNormalPush(phys, hits, count, &force);
    PhysicsGobjRegisterForce(self, &force);
    if (other != NULL) {
        force.x = -force.x; force.y = -force.y; force.z = -force.z;
        PhysicsGobjRegisterForce(other, &force);
    }
    *kineticOut = kinetic;
    return 1;
#undef SF_DM_COEF
#undef phys
#undef hits
}
#endif


/* SF1 unit: main_a_retail part 7 of 278 */
/* SfListPrependUnique: retail 0x80073B28, 80 bytes; no prototype map counterpart (authored name). */
int32_t SfListPrependUnique(void * node_view, void * head_view)
{
    typedef struct Node {
        uint8_t opaque_00[16];
        struct Node *next;
    } Node;
    Node *node = (Node *)node_view;
    Node **head = (Node **)head_view;
    Node *cursor = *head;
    while (cursor != 0) {
        if (cursor == node)
            break;
        cursor = cursor->next;
    }
    if (cursor == node)
        return 0;
    node->next = *head;
    *head = node;
    return 1;
}


/* SF1 unit: game_shape_ports part 13 of 14 */
/* 0x80073B78: same instruction shape as Syphon Filter 2 (SCUS-94451) iCobjAdd at 0x8009739C. Retail name unknown. */
uint32_t SfCobjAddGobjToList(uint8_t *info_, uint8_t *list_)
{
    typedef struct SfCobjNode {
        uint32_t owner_00;
        uint8_t pad_04[3];
        uint8_t pooled_07;
        uint8_t pad_08[8];
        struct SfCobjNode *next_10;
    } SfCobjNode;
    extern void *SfCobjInfoUnusedListAddr;
    extern uint32_t SfListPrependUnique(SfCobjNode *info, SfCobjNode **list);
    SfCobjNode *info = (SfCobjNode *)info_;
    SfCobjNode **list = (SfCobjNode **)list_;
    SfCobjNode *node;
    SfCobjNode *fresh;

    if (SfCobjInfoUnusedListAddr == 0)
        return 0;
    node = *list;
    while (node != 0 && node->owner_00 != info->owner_00)
        node = node->next_10;
    if (node->owner_00 == info->owner_00)
        return 0;
    fresh = SfCobjInfoUnusedListAddr;
    SfCobjInfoUnusedListAddr = fresh->next_10;
    *fresh = *info;
    fresh->pooled_07 = 1;
    SfListPrependUnique(fresh, list);
    return 1;
}

/* 0x80073C44: same instruction shape as Syphon Filter 2 (SCUS-94451) iCobjRemove at 0x80097468. Retail name unknown. */
int32_t SfCobjRemoveGobjFromList(SfAddress gobj, uint8_t **list)
{
    extern void *SfCobjInfoUnusedListAddr;
    uint8_t *entry = *list;
    uint8_t *previous = 0;
    uint8_t *unused;
    while (entry) {
        if (*(SfAddress *)entry == gobj) {
            break;
        }
        previous = entry;
        entry = *(uint8_t **)(entry + 0x10);
    }
    if (entry == 0) {
        return 0;
    }
    if (previous == 0) {
        *list = *(uint8_t **)(entry + 0x10);
    } else {
        *(uint8_t **)(previous + 0x10) = *(uint8_t **)(entry + 0x10);
    }
    if (entry[7] == 1) {
        unused = SfCobjInfoUnusedListAddr;
        SfCobjInfoUnusedListAddr = entry;
        *(uint8_t **)(entry + 0x10) = unused;
    } else {
        *(uint8_t **)(entry + 0x10) = 0;
    }
    return 1;
}

/* 0x80076990: same instruction shape as Syphon Filter 2 (SCUS-94451) InitBxv at 0x80098C44. Name aligned by demo SIPHON.MAP sha256 a53e94af (bracket), prototype SIPHON.MAP (bracket). */
void InitBxv(SfAddress gobj)
{
    extern void InitBxv2(SfAddress faces, SfAddress gobj, int32_t damage, uint32_t flags);
    InitBxv2(gobj + 48, gobj, (*(uint32_t *)(uintptr_t)(gobj + 0x28u) & 0x8000) ? 666 : 0, 0);
}


/* SF1 unit: main_a_retail part 164 of 278 */
/* CobjAddBulletCollisionBoxGobj: retail 0x80073CD8, 88 bytes; prototype 0x8007384C (SIPHON.MAP). */
int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled)
{
    typedef struct {
        void *gobj;
        uint8_t type, kind, flags, pad17;
        uint8_t b18;
        uint8_t pad19[3];
        int32_t box;
        int32_t zero;
    } SfCobjEntry;
    extern void SfCobjAddGobjToList(void *entry, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjEntry entry;
    uint8_t f;
    f = (enabled != 0) << 1;
    entry.gobj = gobj;
    entry.kind = kind;
    entry.type = 2;
    entry.flags = f;
    entry.pad17 = 0;
    entry.box = box;
    entry.b18 = 0;
    entry.zero = 0;
    SfCobjAddGobjToList(&entry, gCobjDummySector_Gobj + 44);
    return 1;
}

/* CobjAddWindowGobj: retail 0x80073D30, 88 bytes; prototype 0x800738A4 (SIPHON.MAP). */
int32_t CobjAddWindowGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled)
{
    typedef struct {
        void *gobj;
        uint8_t type, kind, flags, pad17;
        uint8_t b18;
        uint8_t pad19[3];
        int32_t box;
        int32_t zero;
    } SfCobjEntry;
    extern void SfCobjAddGobjToList(void *entry, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjEntry entry;
    uint8_t f;
    f = (enabled != 0) << 1;
    entry.gobj = gobj;
    entry.kind = kind;
    entry.type = 2;
    entry.flags = f;
    entry.pad17 = 0;
    entry.box = box;
    entry.b18 = 0;
    entry.zero = 0;
    SfCobjAddGobjToList(&entry, gCobjDummySector_Gobj + 48);
    return 1;
}


/* SF1 unit: collision_box_flags */
#include "sf/recovered.h"
int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner,uint32_t unused_1,uint32_t unused_2,uint8_t enable_bit_1,uint8_t enable_bit_2)
{
    (void)unused_1;
    (void)unused_2;
    if(enable_bit_1)SF_COBJ_FLAGS(owner)->flags_0b|=2u;
    if(enable_bit_2)SF_COBJ_FLAGS(owner)->flags_0b|=4u;
    return 1;
}
int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner)
{
    SF_COBJ_FLAGS(owner)->flags_0b&=0xf9u;
    return 1;
}

/* SF1 unit: main_a_retail part 150 of 278 */
/* CobjRemoveBulletCollisionBoxGobj: retail 0x80073DF8, 40 bytes; prototype 0x8007396C (SIPHON.MAP). */
int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj)
{
    extern void SfCobjRemoveGobjFromList(void *gobj, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjRemoveGobjFromList(gobj, gCobjDummySector_Gobj + 44);
    return 1;
}

/* CobjRemoveWindowGobj: retail 0x80073E20, 40 bytes; prototype 0x80073994 (SIPHON.MAP). */
int32_t CobjRemoveWindowGobj(void *gobj)
{
    extern void SfCobjRemoveGobjFromList(void *gobj, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjRemoveGobjFromList(gobj, gCobjDummySector_Gobj + 48);
    return 1;
}


/* SF1 unit: main_a_retail part 240 of 278 */
/* CobjInit: retail 0x80073E48, 384 bytes; prototype 0x800739BC (SIPHON.MAP). */
int32_t CobjInit(void)
{
    typedef struct SfCiInfo { uint8_t data_00[20]; } SfCiInfo;
    typedef struct SfCiSector {
        SfAddress w_00;
        uint8_t pad_04[0x10];
        SfAddress w_14;
        uint8_t b_18;
        uint8_t b_19;
        uint8_t b_1a;
        uint8_t b_1b;
        uint8_t b_1c;
        uint8_t pad_1d[3];
        int32_t w_20;
        int32_t w_24;
        int32_t list_28[5];
    } SfCiSector;
    extern uint8_t *mCobjInfoUnusedList;
#ifdef SF_PS1_MATCHING
    /* retail passes the unused-list address with lui/addiu while the store is gp-relative */
    extern SfCiInfo cobjInfoAllocation[] __asm__("mCobjInfoAllocation");
    extern SfCiSector cobjDummyRotBox __asm__("gCobjDummySector_RotBox");
    extern SfCiSector cobjDummyGobj __asm__("gCobjDummySector_Gobj");
    extern SfCiSector *terrSector __asm__("gTerrSector");
    extern uint8_t *cobjUnusedListAddr[] __asm__("SfCobjInfoUnusedListAddr");
#else
#define cobjInfoAllocation ((SfCiInfo *)mCobjInfoAllocation)
#define cobjDummyRotBox (*(SfCiSector *)gCobjDummySector_RotBox)
#define cobjDummyGobj (*(SfCiSector *)gCobjDummySector_Gobj)
#define terrSector ((SfCiSector *)gTerrSector)
#define cobjUnusedListAddr (&mCobjInfoUnusedList)
#endif
    extern int32_t gTerrSectorCount;
    int32_t i;
    int32_t j;

    mCobjInfoUnusedList = 0;
    for (i = 1; i < 115; i++) {
        SfListPrependUnique(cobjInfoAllocation[i].data_00, cobjUnusedListAddr);
    }
    cobjDummyRotBox.w_00 = 0;
    cobjDummyRotBox.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        cobjDummyRotBox.list_28[i] = 0;
    }
    cobjDummyGobj.w_00 = 0;
    cobjDummyGobj.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        cobjDummyGobj.list_28[i] = 0;
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        terrSector[i].w_14 = terrSector[i].w_00;
        terrSector[i].b_18 = 3;
        terrSector[i].b_19 = 1;
        terrSector[i].b_1a = 0;
        terrSector[i].b_1b = 0;
        terrSector[i].w_20 = 0;
        terrSector[i].b_1c = 0;
        terrSector[i].w_24 = 0;
        for (j = 4; j >= 0; j--) {
            terrSector[i].list_28[j] = 0;
        }
    }
    return 1;
#ifndef SF_PS1_MATCHING
#undef cobjInfoAllocation
#undef cobjDummyRotBox
#undef cobjDummyGobj
#undef terrSector
#undef cobjUnusedListAddr
#endif
}


/* SF1 unit: counterpart_matches part 34 of 127 */
/* 0x80073FC8: CobjHandleHotBoxLosXZ (prototype MAP name). Hot-box line of sight
   test in the XZ plane: rejects boxes outside the query radius/reach, moves the
   query segment into the box frame (inverse matrix for rotated boxes, origin
   offset for axis-aligned model bounds), then flags the query as blocked when
   the segment start lies inside the box or the ray crosses it. Node types:
   1 = rotated box, 2 = animated object, 3 = static model bounds. */
int32_t CobjHandleHotBoxLosXZ(void *node_view, void *query_view, uint8_t *hit)
{
    typedef struct SfHbVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfHbVec;
    typedef struct SfHbMtx {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHbMtx;
    typedef struct SfHbBox {
        SfHbVec lo;
        SfHbVec hi;
    } SfHbBox;
    typedef struct SfHbSeg {
        SfHbVec a;
        SfHbVec b;
    } SfHbSeg;
    typedef struct SfHbRot {
        uint8_t pad00[4];
        SfHbVec center;
        SfHbMtx frame;
        SfHbVec size;
    } SfHbRot;
    typedef struct SfHbModel {
        uint8_t pad00[12];
        SfHbMtx *frame;
        SfHbBox *bounds;
    } SfHbModel;
    typedef struct SfHbGobj {
        uint8_t pad00[8];
        SfHbModel *model;
    } SfHbGobj;
    typedef struct SfHbNode {
        void *obj;
        uint8_t type;
    } SfHbNode;
    typedef struct SfHbQuery {
        int32_t unk00;
        void *last;
        void *self;
        void *ignore;
        int32_t unk10;
        SfHbSeg seg;
        SfHbVec point;
        int32_t radius;
        int32_t unk48;
        int32_t margin;
        int32_t unk50;
        uint8_t blocked;
    } SfHbQuery;
    extern int32_t EGSGeometry_GetIntersectRaySegment2UnrotBox(void *ray_view, int32_t *box_view, int32_t margin, uint8_t *hit, void *point_view, void *normal_view);
#define node ((SfHbNode *)node_view)
#define q ((SfHbQuery *)query_view)
    SfHbVec point;
    SfHbVec center;
    SfHbVec d;
    SfHbVec half;
    SfHbVec v;
    int32_t radius;
    int32_t adx;
    int32_t adz;
    int32_t reach;
    int32_t span;
    int32_t margin;
    uint8_t type;

    q->last = q->self;
    *hit = 0;
    type = node->type;
    radius = q->radius;
    point = q->point;
    switch (type) {
    case 1:
        center = ((SfHbRot *)node->obj)->center;
        break;
    case 2:
        center.x = ((SfHbGobj *)node->obj)->model->frame->t[0];
        center.y = ((SfHbGobj *)node->obj)->model->frame->t[1];
        center.z = ((SfHbGobj *)node->obj)->model->frame->t[2];
        center.y = -center.y;
        break;
    case 3: {
        SfHbBox *b = ((SfHbModel *)node->obj)->bounds;

        center.x = b->hi.x + b->lo.x;
        center.y = b->hi.y + b->lo.y;
        center.z = b->hi.z + b->lo.z;
        center.x = center.x >= 0 ? center.x >> 1 : -(-center.x >> 1);
        center.y = center.y >= 0 ? center.y >> 1 : -(-center.y >> 1);
        center.z = center.z >= 0 ? center.z >> 1 : -(-center.z >> 1);
        break;
    }
    }
    d.x = center.x - point.x;
    adx = abs(d.x);
    if (radius < adx) {
        return 1;
    }
    d.z = center.z - point.z;
    adz = abs(d.z);
    if (radius < adz) {
        return 1;
    }
    margin = q->margin;
    switch (type) {
    case 1:
        v = ((SfHbRot *)node->obj)->size;
        half.x = v.x >> 1;
        half.y = v.y >> 1;
        half.z = v.z >> 1;
        break;
    case 2: {
        SfHbBox *b = ((SfHbGobj *)node->obj)->model->bounds;

        half.x = b->hi.x - b->lo.x;
        half.y = b->hi.y - b->lo.y;
        half.z = b->hi.z - b->lo.z;
        break;
    }
    case 3: {
        SfHbBox *b = ((SfHbModel *)node->obj)->bounds;

        half.x = b->hi.x - b->lo.x;
        half.y = b->hi.y - b->lo.y;
        half.z = b->hi.z - b->lo.z;
        half.x >>= 1;
        half.y >>= 1;
        half.z >>= 1;
        break;
    }
    }
    reach = half.x + half.z + margin;
    if (reach < adx || reach < adz) {
        return 1;
    }
    span = adz;
    if (span < adx) {
        span = adx;
    }
    if (reach < span) {
        return 1;
    }
    if (type == 2 && node->obj == q->self) {
        return 1;
    }
    {
        SfHbSeg seg;
        SfHbMtx inv;
        SfHbBox box;
        SfHbVec at;
        SfHbVec normal;
        uint8_t aligned;
        SfHbMtx *m;

        (void)&aligned;
        (void)&m;
        seg = q->seg;
        switch (type) {
        case 1:
            aligned = 0;
            break;
        case 2:
            aligned = 0;
            break;
        case 3:
            aligned = 1;
            break;
        }
        if (!aligned) {
            switch (type) {
            case 1:
                m = &((SfHbRot *)node->obj)->frame;
                break;
            case 2:
                inv.m[0][0] = ((SfHbGobj *)node->obj)->model->frame->m[0][0];
                inv.m[0][1] = -((SfHbGobj *)node->obj)->model->frame->m[0][1];
                inv.m[0][2] = ((SfHbGobj *)node->obj)->model->frame->m[0][2];
                inv.m[1][0] = -((SfHbGobj *)node->obj)->model->frame->m[1][0];
                inv.m[1][1] = ((SfHbGobj *)node->obj)->model->frame->m[1][1];
                inv.m[1][2] = -((SfHbGobj *)node->obj)->model->frame->m[1][2];
                inv.m[2][0] = ((SfHbGobj *)node->obj)->model->frame->m[2][0];
                inv.m[2][1] = -((SfHbGobj *)node->obj)->model->frame->m[2][1];
                inv.m[2][2] = ((SfHbGobj *)node->obj)->model->frame->m[2][2];
                inv.t[0] = ((SfHbGobj *)node->obj)->model->frame->t[0];
                inv.t[1] = -((SfHbGobj *)node->obj)->model->frame->t[1];
                inv.t[2] = ((SfHbGobj *)node->obj)->model->frame->t[2];
                EGSMath_MatrixInvert((const SfFrame *)&inv, (SfMatrix32 *)&inv);
                m = &inv;
                break;
            case 3:
                inv.m[0][0] = ((SfHbModel *)node->obj)->frame->m[0][0];
                inv.m[0][1] = -((SfHbModel *)node->obj)->frame->m[0][1];
                inv.m[0][2] = ((SfHbModel *)node->obj)->frame->m[0][2];
                inv.m[1][0] = -((SfHbModel *)node->obj)->frame->m[1][0];
                inv.m[1][1] = ((SfHbModel *)node->obj)->frame->m[1][1];
                inv.m[1][2] = -((SfHbModel *)node->obj)->frame->m[1][2];
                inv.m[2][0] = ((SfHbModel *)node->obj)->frame->m[2][0];
                inv.m[2][1] = -((SfHbModel *)node->obj)->frame->m[2][1];
                inv.m[2][2] = ((SfHbModel *)node->obj)->frame->m[2][2];
                inv.t[0] = ((SfHbModel *)node->obj)->frame->t[0];
                inv.t[1] = -((SfHbModel *)node->obj)->frame->t[1];
                inv.t[2] = ((SfHbModel *)node->obj)->frame->t[2];
                EGSMath_MatrixInvert((const SfFrame *)&inv, (SfMatrix32 *)&inv);
                m = &inv;
                break;
            }
            EGSGeometry_TransformRay((const uint8_t *)&seg, (SfMatrix32 *)m, (uint8_t *)&seg);
        } else {
            switch (type) {
            case 1:
                v.x = -((SfHbRot *)node->obj)->frame.t[0];
                v.y = -((SfHbRot *)node->obj)->frame.t[1];
                v.z = -((SfHbRot *)node->obj)->frame.t[2];
                break;
            case 2:
                v.x = ((SfHbGobj *)node->obj)->model->frame->t[0];
                v.y = ((SfHbGobj *)node->obj)->model->frame->t[1];
                v.z = ((SfHbGobj *)node->obj)->model->frame->t[2];
                v.y = -v.y;
                break;
            case 3: {
                SfHbBox *b = ((SfHbModel *)node->obj)->bounds;

                v.x = b->hi.x + b->lo.x;
                v.y = b->hi.y + b->lo.y;
                v.z = b->hi.z + b->lo.z;
                v.x = v.x >= 0 ? v.x >> 1 : -(-v.x >> 1);
                v.y = v.y >= 0 ? v.y >> 1 : -(-v.y >> 1);
                v.z = v.z >= 0 ? v.z >> 1 : -(-v.z >> 1);
                break;
            }
            }
            seg.a.x -= v.x;
            seg.a.y -= v.y;
            seg.a.z -= v.z;
        }
        switch (type) {
        case 1:
            box.lo.x = 0;
            box.lo.y = 0;
            box.lo.z = 0;
            box.hi = ((SfHbRot *)node->obj)->size;
            break;
        case 2: {
            int32_t swap;

            box = *((SfHbGobj *)node->obj)->model->bounds;
            swap = box.lo.y;
            box.lo.y = box.hi.y;
            box.hi.y = swap;
            box.lo.y = -box.lo.y;
            box.hi.y = -box.hi.y;
            break;
        }
        case 3: {
            int32_t swap;
            SfHbVec c;

            box = *((SfHbModel *)node->obj)->bounds;
            swap = box.lo.y;
            box.lo.y = box.hi.y;
            box.hi.y = swap;
            box.lo.y = -box.lo.y;
            box.hi.y = -box.hi.y;
            c.x = box.hi.x + box.lo.x;
            c.y = box.hi.y + box.lo.y;
            c.z = box.hi.z + box.lo.z;
            c.x = c.x >= 0 ? c.x >> 1 : -(-c.x >> 1);
            c.y = c.y >= 0 ? c.y >> 1 : -(-c.y >> 1);
            c.z = c.z >= 0 ? c.z >> 1 : -(-c.z >> 1);
            box.lo.x -= c.x;
            box.lo.y -= c.y;
            box.lo.z -= c.z;
            box.hi.x -= c.x;
            box.hi.y -= c.y;
            box.hi.z -= c.z;
            break;
        }
        }
        if (seg.a.x >= box.lo.x && seg.a.x <= box.hi.x && seg.a.z >= box.lo.z && seg.a.z <= box.hi.z) {
            *hit = 1;
            at = seg.a;
            normal.x = 0;
            normal.y = 0;
            normal.z = 0;
        } else {
            box.hi.y = 0x27100;
            box.lo.y = -0x27100;
            EGSGeometry_GetIntersectRaySegment2UnrotBox(&seg, (int32_t *)&box, 0, hit, &at, &normal);
        }
        if (*hit && (type != 2 || node->obj != q->ignore)) {
            q->blocked = 1;
        }
    }
    return 1;
#undef node
#undef q
}


/* SF1 unit: main_a_retail part 45 of 278 */
/* CobjHandleHotBoxXZ: retail 0x80074D08, 76 bytes; prototype 0x8007487C (SIPHON.MAP). */
int32_t CobjHandleHotBoxXZ(uint8_t ** cobj, void * unused, uint8_t * out)
{
    extern uint8_t mFaceCollisionSectors[];
    uint8_t *box = *(uint8_t **)(*(uint8_t **)(cobj[0] + 16) + 32);
    (void)unused;
    if (box == (uint8_t *)-1)
        *out = 0;
    else
        *out = mFaceCollisionSectors[*(int16_t *)(box + 2)] != 0;
    return 1;
}


/* SF1 unit: claude_main_r5 part 6 of 17 */
/* 0x80074D54: CobjHandleHotBox (prototype MAP name; UnfilteredSyphon cobj.c). Hot-box point query: rejects boxes whose centre is outside the query radius or whose half sizes cannot reach the point, moves the point into the box frame (inverse matrix for rotated boxes and objects, origin offset for axis-aligned model bounds) and sets *hit when it lies inside the box, posting message 0x1A for flagged game objects. The prototype's static inline hot-box helpers (centre, half size, rotation, origin, box) are written as local block macros over node types 1 (rotated box), 2 (game object) and 3 (model bounds). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CobjHandleHotBox(void *node_view, void *query_view, uint8_t *hit)
{
    typedef struct SfHhVec {
        int32_t vx, vy, vz, pad;
    } SfHhVec;
    typedef struct SfHhMtx {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHhMtx;
    typedef struct SfHhBounds {
        SfHhVec min;
        SfHhVec max;
    } SfHhBounds;
    typedef struct SfHhRot {
        uint32_t flags;
        SfHhVec center;
        SfHhMtx mtx;
        SfHhVec size;
    } SfHhRot;
    typedef struct SfHhModel {
        uint8_t pad00[12];
        SfHhMtx *frame;
        SfHhBounds *bounds;
    } SfHhModel;
    typedef struct SfHhGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfHhModel *anim;
    } SfHhGobj;
    typedef struct SfHhNode {
        SfHhGobj *gobj;
        uint8_t type;
        uint8_t unk05;
        uint8_t flags;
    } SfHhNode;
    typedef struct SfHhQuery {
        int32_t unk00;
        SfHhGobj *unk04;
        SfHhVec point;
        SfHhGobj *self;
        int32_t radius;
    } SfHhQuery;
#define node ((SfHhNode *)node_view)
#define q ((SfHhQuery *)query_view)
#define HB_ROT(n) ((SfHhRot *)(n)->gobj)
#define HB_GOBJ(n) ((n)->gobj->anim)
#define HB_MODEL(n) ((SfHhModel *)(n)->gobj)
#define HALVE(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
#define HB_FLIP_MATRIX(dst, src)        \
    (dst).m[0][0] = (src)->m[0][0];    \
    (dst).m[0][1] = -(src)->m[0][1];   \
    (dst).m[0][2] = (src)->m[0][2];    \
    (dst).m[1][0] = -(src)->m[1][0];   \
    (dst).m[1][1] = (src)->m[1][1];    \
    (dst).m[1][2] = -(src)->m[1][2];   \
    (dst).m[2][0] = (src)->m[2][0];    \
    (dst).m[2][1] = -(src)->m[2][1];   \
    (dst).m[2][2] = (src)->m[2][2];    \
    (dst).t[0] = (src)->t[0];          \
    (dst).t[1] = -(src)->t[1];         \
    (dst).t[2] = (src)->t[2];
#define HB_GET_INV_MATRIX(n, type, mtx, out)                 \
    switch (type) {                                         \
    case 1:                                                 \
        *(out) = &HB_ROT(n)->mtx;                           \
        break;                                              \
    case 2:                                                 \
        HB_FLIP_MATRIX(mtx, HB_GOBJ(n)->frame);             \
        EGSMath_MatrixInvert((const SfFrame *)&(mtx), (SfMatrix32 *)&(mtx)); \
        *(out) = &(mtx);                                    \
        break;                                              \
    case 3:                                                 \
        HB_FLIP_MATRIX(mtx, HB_MODEL(n)->frame);            \
        EGSMath_MatrixInvert((const SfFrame *)&(mtx), (SfMatrix32 *)&(mtx)); \
        *(out) = &(mtx);                                    \
        break;                                              \
    }
#define CobjHotBoxGetCenter(nd, type, out) \
    { \
        SfHhBounds *b; \
        switch (type) { \
        case 1: \
            *(out) = HB_ROT(nd)->center; \
            break; \
        case 2: \
            (out)->vx = HB_GOBJ(nd)->frame->t[0]; \
            (out)->vy = HB_GOBJ(nd)->frame->t[1]; \
            (out)->vz = HB_GOBJ(nd)->frame->t[2]; \
            (out)->vy = -(out)->vy; \
            break; \
        case 3: \
            b = HB_MODEL(nd)->bounds; \
            (out)->vx = b->max.vx + b->min.vx; \
            (out)->vy = b->max.vy + b->min.vy; \
            (out)->vz = b->max.vz + b->min.vz; \
            (out)->vx = HALVE((out)->vx); \
            (out)->vy = HALVE((out)->vy); \
            (out)->vz = HALVE((out)->vz); \
            break; \
        } \
    }
#define CobjHotBoxGetHalfSize(nd, type, sz, out) \
    { \
        SfHhBounds *b; \
        SfHhBounds *m; \
        switch (type) { \
        case 1: \
            *(sz) = HB_ROT(nd)->size; \
            (out)->vx = (sz)->vx >> 1; \
            (out)->vy = (sz)->vy >> 1; \
            (out)->vz = (sz)->vz >> 1; \
            break; \
        case 2: \
            b = HB_GOBJ(nd)->bounds; \
            (out)->vx = b->max.vx - b->min.vx; \
            (out)->vy = b->max.vy - b->min.vy; \
            (out)->vz = b->max.vz - b->min.vz; \
            break; \
        case 3: \
            m = HB_MODEL(nd)->bounds; \
            (out)->vx = m->max.vx - m->min.vx; \
            (out)->vy = m->max.vy - m->min.vy; \
            (out)->vz = m->max.vz - m->min.vz; \
            (out)->vx = (out)->vx >> 1; \
            (out)->vy = (out)->vy >> 1; \
            (out)->vz = (out)->vz >> 1; \
            break; \
        } \
    }
#define CobjHotBoxIsUnrotated(nd, type, out) \
    switch (type) { \
    case 1: \
        *(out) = 0; \
        break; \
    case 2: \
        *(out) = 0; \
        break; \
    case 3: \
        *(out) = 1; \
        break; \
    }
#define CobjHotBoxGetOrigin(nd, type, out) \
    { \
        SfHhBounds *b; \
        switch (type) { \
        case 1: \
            (out)->vx = -HB_ROT(nd)->mtx.t[0]; \
            (out)->vy = -HB_ROT(nd)->mtx.t[1]; \
            (out)->vz = -HB_ROT(nd)->mtx.t[2]; \
            break; \
        case 2: \
            (out)->vx = HB_GOBJ(nd)->frame->t[0]; \
            (out)->vy = HB_GOBJ(nd)->frame->t[1]; \
            (out)->vz = HB_GOBJ(nd)->frame->t[2]; \
            (out)->vy = -(out)->vy; \
            break; \
        case 3: \
            b = HB_MODEL(nd)->bounds; \
            (out)->vx = b->max.vx + b->min.vx; \
            (out)->vy = b->max.vy + b->min.vy; \
            (out)->vz = b->max.vz + b->min.vz; \
            (out)->vx = HALVE((out)->vx); \
            (out)->vy = HALVE((out)->vy); \
            (out)->vz = HALVE((out)->vz); \
            break; \
        } \
    }
#define CobjHotBoxGetBox(nd, type, box) \
    { \
        SfHhVec c; \
        int32_t t; \
        int32_t u; \
        switch (type) { \
        case 1: \
            (box)->min.vx = 0; \
            (box)->min.vy = 0; \
            (box)->min.vz = 0; \
            (box)->max = HB_ROT(nd)->size; \
            break; \
        case 2: \
            *(box) = *HB_GOBJ(nd)->bounds; \
            t = (box)->min.vy; \
            (box)->min.vy = (box)->max.vy; \
            (box)->max.vy = t; \
            (box)->min.vy = -(box)->min.vy; \
            (box)->max.vy = -(box)->max.vy; \
            break; \
        case 3: \
            *(box) = *HB_MODEL(nd)->bounds; \
            u = (box)->min.vy; \
            (box)->min.vy = (box)->max.vy; \
            (box)->max.vy = u; \
            (box)->min.vy = -(box)->min.vy; \
            (box)->max.vy = -(box)->max.vy; \
            c.vx = (box)->max.vx + (box)->min.vx; \
            c.vy = (box)->max.vy + (box)->min.vy; \
            c.vz = (box)->max.vz + (box)->min.vz; \
            c.vx = HALVE(c.vx); \
            c.vy = HALVE(c.vy); \
            c.vz = HALVE(c.vz); \
            (box)->min.vx -= c.vx; \
            (box)->min.vy -= c.vy; \
            (box)->min.vz -= c.vz; \
            (box)->max.vx -= c.vx; \
            (box)->max.vy -= c.vy; \
            (box)->max.vz -= c.vz; \
            break; \
        } \
    }
    SfHhVec point;
    SfHhVec center;
    SfHhVec d;
    SfHhVec half;
    SfHhVec v;
    int32_t radius;
    int32_t adx;
    int32_t ady;
    int32_t adz;
    int32_t sum;
    int32_t far;
    uint8_t type;

    q->unk04 = q->self;
    *hit = 0;
    type = node->type;
    radius = q->radius;
    point = q->point;
    CobjHotBoxGetCenter(node, type, &center);
    d.vx = center.vx - point.vx;
    adx = d.vx >= 0 ? d.vx : -d.vx;
    if (radius < adx) {
        return 1;
    }
    d.vy = center.vy - point.vy;
    ady = d.vy >= 0 ? d.vy : -d.vy;
    if (radius < ady) {
        return 1;
    }
    d.vz = center.vz - point.vz;
    adz = d.vz >= 0 ? d.vz : -d.vz;
    if (radius < adz) {
        return 1;
    }
    CobjHotBoxGetHalfSize(node, type, &v, &half);
    sum = half.vx + half.vy + half.vz;
    if (sum < adx || sum < ady || sum < adz) {
        return 1;
    }
    if (ady < adx) {
        far = adz;
        if (far < adx) {
            far = adx;
        }
    } else {
        far = adz;
        if (far < ady) {
            far = ady;
        }
    }
    if (half.vx > half.vy) {
        if (half.vy < half.vz) {
            sum = half.vx + half.vz;
        } else {
            sum = half.vy + half.vx;
        }
    } else if (half.vx < half.vz) {
        sum = half.vy + half.vz;
    } else {
        sum = half.vy + half.vx;
    }
    if (sum < far) {
        return 1;
    }
    if (type == 2 && node->gobj == q->self) {
        return 1;
    }
    {
        SfHhMtx mtx;
        SfHhBounds box;
        uint8_t unrotated;
        SfHhMtx *m;

        CobjHotBoxIsUnrotated(node, type, &unrotated);
        if (!unrotated) {
            HB_GET_INV_MATRIX(node, type, mtx, &m);
            ApplyMatrixLV((SfMatrix32 *)m, (const SfVector3 *)&point, (SfVector3 *)&point);
            point.vx += m->t[0];
            point.vy += m->t[1];
            point.vz += m->t[2];
        } else {
            CobjHotBoxGetOrigin(node, type, &v);
            point.vx -= v.vx;
            point.vy -= v.vy;
            point.vz -= v.vz;
        }
        CobjHotBoxGetBox(node, type, &box);
        if (point.vx >= box.min.vx && point.vx <= box.max.vx && point.vy >= box.min.vy && point.vy <= box.max.vy &&
            point.vz >= box.min.vz && point.vz <= box.max.vz) {
            *hit = 1;
            if (type == 2 && (node->flags & 2)) {
                SysPostMessage(0x1A, 1, q->self->id, node->gobj->id, 0, 0, 0, 0);
            }
        }
    }
    return 1;
#undef node
#undef q
#undef HB_ROT
#undef HB_GOBJ
#undef HB_MODEL
#undef HALVE
#undef HB_FLIP_MATRIX
#undef HB_GET_INV_MATRIX
#undef CobjHotBoxGetCenter
#undef CobjHotBoxGetHalfSize
#undef CobjHotBoxIsUnrotated
#undef CobjHotBoxGetOrigin
#undef CobjHotBoxGetBox
}
#endif


/* SF1 unit: claude_mainb_r15 part 1 of 2 */
/* Claude SF1 matcher B round 15 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80075B08: CobjLoop = CobjLoop (SIPHON.MAP prototype CobjLoop 0x8007567C, same 888-byte size; the address name is kept because existing callers bind CobjLoop). Runs a collision query over the two dummy sectors (game objects, rotated boxes), the query's own sector and its neighbour list in the level data: optional sector filter, then for kinds 0/4 of a terrain sector the sector's rotated boxes (kind 0: boxes with flag bit 0; kind 4: hot boxes, flag 0x10, callback HotboxCallback, inside flag = bit 9), otherwise the sector's object list for the kind; node filter + callback on enter/leave, stop on first hit when asked. Written fresh from the retail disassembly with the SF3 CobjLoop (SF3 recovered cobj_loop.c) as the structural model, without SF3's bit arrays and scratchpad call. Header byte-pointer globals (gLevData, gTerrSector, dummy sectors) are read through block-scope struct types (borderline, ordinary typed access). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t CobjLoop(void *qv)
{
    typedef struct CobjNode {
        void *box;
        uint8_t type;
        uint8_t unk05;
        uint8_t flags;
        uint8_t pooled;
        uint8_t unk08;
        uint8_t pad09[3];
        void (*callback)(struct CobjNode *node, int32_t kind, int32_t arg);
        struct CobjNode *next;
    } CobjNode;

    typedef struct CobjTerrSector {
        void *model;
        uint8_t pad04[16];
        void *collisionModel;
        uint8_t pad18[16];
        CobjNode *lists[5];
    } CobjTerrSector;

    typedef struct CobjQuery {
        int16_t sector;
        int32_t kind;
        uint8_t stopOnHit;
        void (*sectorFilter)(void *model, void *self, uint8_t *ok);
        uint8_t pad10[0x88];
        void (*nodeFilter)(CobjNode *node, void *self, uint8_t *ok);
        int32_t arg;
    } CobjQuery;

    typedef struct CobjLevData {
        uint8_t pad00[144];
        uint8_t sectorNeighbors[64][15];
    } CobjLevData;

    typedef struct CobjRotBox {
        uint32_t flags;
        uint8_t pad04[68];
    } CobjRotBox;

    extern uint8_t *gLevData;
    extern uint8_t *gTerrSector;
    extern int32_t gTerrSectorCount;
    extern uint8_t gCobjDummySector_Gobj[];
    extern uint8_t gCobjDummySector_RotBox[64];
    extern void HotboxCallback(CobjNode *node, int32_t kind, int32_t arg);

    CobjQuery *q = qv;
    uint8_t ok;
    uint32_t count;
    CobjRotBox *boxes;
    uint8_t *links = ((CobjLevData *)gLevData)->sectorNeighbors[q->sector];
    CobjTerrSector *ts;
    CobjNode *obj;
    int32_t i;
    uint32_t j;
    uint8_t rotbox;
    uint8_t done;
    int32_t kind;
    int32_t n;
    void (*cb)(CobjNode *, int32_t, int32_t);

    for (i = -3; ; i++) {
        switch (i) {
        default:
            if (i == -1) {
                n = q->sector;
                if (n < gTerrSectorCount && n >= 0)
                    ts = &((CobjTerrSector *)gTerrSector)[n];
                else
                    ts = NULL;
            } else {
                n = links[i];
                if (n < gTerrSectorCount)
                    ts = &((CobjTerrSector *)gTerrSector)[n];
                else
                    ts = NULL;
            }
            break;
        case -2:
            ts = (CobjTerrSector *)gCobjDummySector_RotBox;
            break;
        case -3:
            ts = (CobjTerrSector *)gCobjDummySector_Gobj;
            break;
        }
        if (ts == NULL)
            return 1;
        if (q->sectorFilter != NULL && ts->collisionModel != NULL)
            q->sectorFilter(&ts->collisionModel, &q->sectorFilter, &ok);
        else
            ok = 1;
        if (!ok)
            continue;
        {
        CobjNode node;
        rotbox = 0;
        j = 0;
        kind = q->kind;
        node.box = NULL;
        node.type = 1;
        node.unk05 = 1;
        node.flags = 0;
        node.pooled = 0;
        node.callback = NULL;
        node.unk08 = 0;
        node.next = NULL;
        if (i >= -1 && (kind == 4 || kind == 0)) {
            rotbox = 1;
            EGSDisplayGetSectorRotBoxList(ts->model, &count, (uint8_t **)&boxes);
            obj = &node;
        } else {
            obj = ts->lists[kind];
        }
        while (obj != NULL) {
            done = 0;
            if (rotbox) {
                for (;;) {
                    if (j >= count) {
                        done = 1;
                        break;
                    }
                    node.box = &boxes[j];
                    if (kind == 0 && (boxes[j].flags & 1)) {
                        node.callback = NULL;
                        break;
                    }
                    if (kind == 4 && (boxes[j].flags & 0x10)) {
                        node.callback = HotboxCallback;
                        obj->unk08 = (boxes[j].flags >> 9) & 1;
                        break;
                    }
                    j++;
                }
                if (done)
                    break;
            }
            if (q->nodeFilter != NULL) {
                ok = 0;
                q->nodeFilter(obj, &q->nodeFilter, &ok);
                cb = obj->callback;
                if (cb != NULL && (ok ? obj->unk08 == 0 : obj->unk08 == 1))
                    cb(obj, q->kind, q->arg);
                if (ok && q->stopOnHit == 1)
                    return 1;
            }
            if (rotbox)
                j++;
            else
                obj = obj->next;
        }
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 182 of 270 */
/* 0x80075E80: CobjHotboxSweepGabeSector (authored name; retail-only routine with no prototype counterpart). Hotbox sweep for the player's current sector (gGabeSector, skipped for sector 0): builds a collision node bound to HotboxCallback, fetches the sector's rotated boxes and invokes the node callback with kind 4 for every box carrying flag 0x10 and hot bit 9, recording that bit in the node. Retail-only, with no prototype counterpart. Returns 1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t CobjHotboxSweepGabeSector(void)
{
    typedef struct SfHbNode { void *gobj; uint8_t type; uint8_t unk05; uint8_t flags; uint8_t pooled; uint8_t unk08; uint8_t pad9[3]; int32_t (*callback)(struct SfHbNode *node, int32_t kind, int32_t arg); struct SfHbNode *next; } SfHbNode;
    typedef struct SfHbSector { void *model; uint8_t pad4[56]; } SfHbSector;
    extern int16_t gGabeSector;
    extern SfHbSector *hbSectors __asm__("gTerrSector");
    extern int32_t gTerrSectorCount;
    extern int32_t hbHotboxCallback(SfHbNode *node, int32_t kind, int32_t arg) __asm__("HotboxCallback");
    extern void hbGetRotBoxes(void *model, uint32_t *count, uint32_t **boxes) __asm__("EGSDisplayGetSectorRotBoxList");
    SfHbNode node;
    SfHbSector *ts;
    uint32_t count;
    uint32_t *boxes;
    uint32_t i;
    int32_t sector;

    sector = gGabeSector;
    if (sector != 0) {
        node.gobj = NULL;
        node.type = 1;
        node.unk05 = 1;
        node.flags = 0;
        node.pooled = 0;
        node.callback = hbHotboxCallback;
        node.unk08 = 0;
        node.next = NULL;
        if (sector < gTerrSectorCount && sector >= 0) {
            ts = &hbSectors[sector];
        } else {
            ts = NULL;
        }
        hbGetRotBoxes(ts->model, &count, &boxes);
        for (i = 0; i < count; i++) {
            uint32_t *box = (uint32_t *)((uint8_t *)boxes + i * 72);

            node.gobj = box;
            if (*box & 0x10) {
                int32_t hot = (*box >> 9) & 1;

                node.unk08 = hot;
                if (hot) {
                    node.callback(&node, 4, 0);
                }
            }
        }
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 256 of 278 */
/* HMDLOSLoop: retail 0x80075F98, 516 bytes; prototype 0x800759F4 (SIPHON.MAP). */
uint32_t HMDLOSLoop(uint8_t *gobj)
{
    typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
    typedef struct SfLosBox {
        uint8_t pad_00[0x48];
        uint8_t out_48[0x10];
        SfLosVec4 normal_58;
        SfLosVec4 point_68;
        uint8_t pad_78[0x18];
        uint8_t *sub_90;
        uint8_t pad_94[4];
        uint8_t sub_98[0x0C];
        uint8_t *frame_a4;
        uint8_t pad_a8[0x10];
    } SfLosBox;
    typedef struct SfLosHitRec {
        uint8_t pad_00[0x10];
        SfLosVec4 normal_10;
        SfLosVec4 point_20;
    } SfLosHitRec;
    extern int16_t losEndPointZ;
    extern void *losBlocker;
    extern int32_t losAnimFace[];
    extern uint8_t losRay[];
    extern uint8_t gWeaponInfo[32];
    extern void InitBxv2(SfLosBox *box, uint8_t *faces, int32_t damage, uint32_t flags);
    extern void LOSSetupGTE(uint8_t *frame);
    extern int32_t LOSRotBoxV(SfLosBox *box, int32_t dist, void *out, void *result);
    SfLosBox box;
    int32_t last;
    int32_t i;
    uint32_t mask;

    last = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 32) + 4);
    box.sub_90 = box.sub_98;
    losAnimFace[0] = 3;
    losAnimFace[2] = (int32_t)(uintptr_t)&losAnimFace[3];
    mask = 0;
    for (i = last; i >= 0; i--) {
        uint8_t *frame = ((uint8_t **)*(uint8_t **)(gobj + 24))[i];
        uint8_t *hmd = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 32);
        uint8_t *faces = hmd + *(int32_t *)(hmd + 20) + i * 32;
        if (i == last) {
            uint8_t *g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(uint16_t *)(gobj + 20) & 0x3FF] + 52);
#define SF_HMD_OWNER_INFO ((uint8_t *)&gameObjectsInfo[*(int16_t *)(g + 2)])
            int32_t off;
            if (SF_HMD_OWNER_INFO[36] != 0) {
                off = SF_HMD_OWNER_INFO[36] * 32;
            } else {
                uint32_t f = *(uint32_t *)(SF_HMD_OWNER_INFO + 36) & 0x3000;
                if (f != 0x1000)
                    off = f == 0x2000 ? 640 : 0;
                else
                    off = 608;
            }
#undef SF_HMD_OWNER_INFO
            faces = *(uint8_t **)(gWeaponInfo + off + 4);
            if (faces == 0) {
                mask <<= 1;
                continue;
            }
            frame = ((uint8_t **)*(uint8_t **)(gobj + 24))[8];
        }
        box.frame_a4 = frame;
        InitBxv2(&box, faces, 0, 0);
        LOSSetupGTE(frame);
        mask <<= 1;
        if (LOSRotBoxV(&box, losEndPointZ, box.out_48, losRay)) {
            ((SfLosHitRec *)losBlocker)->point_20 = box.point_68;
            mask |= 1;
            ((SfLosHitRec *)losBlocker)->normal_10 = box.normal_58;
        }
    }
    return mask;
}


/* SF1 unit: main_a_retail part 242 of 278 */
/* LOSGetCameraBlocker: retail 0x8007619C, 484 bytes; prototype 0x80075BF4 (SIPHON.MAP). */
int32_t LOSGetCameraBlocker(SfOffset4 *point, SfOffset4 *normal)
{
    extern uint32_t losSortedCount[1];
    extern uint8_t *losHitsSorted[];
    extern int16_t losEndPointZ;
    extern uint32_t gameObjectsInfoWords[];
    extern uint32_t gameObjectsModelInfoWords[];
    uint32_t i;
    uint8_t *blocker = 0;
    for (i = 0; i < losSortedCount[0]; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t type;
        if (!(*(uint32_t *)(hit + 4) < (uint32_t)losEndPointZ))
            break;
        type = *(int32_t *)(hit + 8);
        if (type == 0) {
            blocker = hit;
            break;
        }
        if (type == 1) {
            int16_t id = *(int16_t *)(*(uint8_t **)(hit + 72) + 20);
            if (id != 0) {
                uint8_t *gobj = *(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + (id & 0x3ff) * 76 + 52);
                int32_t index = *(int16_t *)(gobj + 2);
                int32_t model;
                int32_t kind;
                int32_t found;
                if (index != 666)
                    model = *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + *(int32_t *)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + index * 76) * 20);
                else
                    model = 666;
                kind = (*(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + (*(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3ff) * 76 + 52))[34];
                found = 0;
                if (model == 44 || model == 98 || model == 56 || model == 30 || kind == 9)
                    found = 1;
                if (found) {
                    blocker = hit;
                    break;
                }
            }
        }
    }
    if (blocker != 0) {
        *point = *(SfOffset4 *)(blocker + 32);
        *normal = *(SfOffset4 *)(blocker + 16);
        return 1;
    }
    return 0;
}


/* SF1 unit: los_height_selection */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x80076380: select a sort adjustment from nearby LOS hit heights. */
int32_t sub_80076380(uint8_t *animation)
{
    typedef struct Collider {
        uint8_t fields[20];
        uint16_t key;
    } Collider;
    typedef struct Hit {
        int32_t unknown, height, kind, pad[2], distance;
        uint8_t extra[48];
        const Collider *collider;
    } Hit;
    typedef struct ObjectState {
        int16_t pending, id;
        uint8_t fields[30];
        uint8_t type;
    } ObjectState;
    typedef struct ObjectInfo {
        int32_t model;
        uint8_t fields[48];
        const ObjectState *state;
        uint8_t extra[20];
    } ObjectInfo;
    typedef struct ObjectModel {
        int16_t type;
        uint8_t fields[18];
    } ObjectModel;
    extern int16_t endpoint __asm__("losEndPointZ");
    extern uint32_t sortedCount __asm__("losSortedCount");
    extern const Hit *sorted[] __asm__("losHitsSorted");
    extern const ObjectInfo *objects __asm__("gameObjectsInfo");
    extern const ObjectModel *models __asm__("gameObjectsModelInfo");
    int32_t below = -1, above = -1;
    int16_t low = 0, high = 0;
    uint32_t i;
    int32_t center = endpoint - 16;

    (void)animation;
    for (i = 0; i < sortedCount; ++i) {
        const Hit *hit = sorted[i];
        int32_t height = hit->height;
        if (center < height) {
            if (hit->distance < 500) {
                above = height;
                break;
            }
        } else if (height < center) {
            uint8_t usable = 1;
            if (hit->kind == 1) {
                const ObjectState *state = objects[hit->collider->key & 1023].state;
                int32_t id = state->id;
                int32_t type = id == 666 ? 666 : models[objects[id].model].type;
                int32_t kind = state->type;
                usable = 0;
                if (type == 44 || type == 98 || type == 56 ||
                    type == 30 || type == 108 || type == 32 || kind == 9) {
                    usable = 1;
                }
            }
            if (usable) {
                below = hit->height;
            }
        }
    }
    if (below >= 0 && center - below < 500) {
        low = below;
    }
    if (above >= 0 && above - center < 500) {
        high = above;
    }
    if (high != 0 && low != 0) {
        int32_t gap = high - low;
        int32_t shift, top, bottom, difference;
        uint8_t ascending;
        int32_t step, result;
        if (gap < 90) {
            return 0;
        }
        if (gap >= 150) {
            shift = 2;
            if (gap >= 500) {
                shift = gap < 800;
            }
        } else {
            shift = 3;
        }
        top = high - center;
        bottom = center - low;
        ascending = bottom < top;
        step = 16 >> shift;
        difference = top - bottom;
        if (difference >= 0 ? difference < 10 : bottom - top < 10) {
            return 0;
        }
        if (shift == 3 && !ascending) {
            return -3;
        }
        result = step;
        if (!ascending) {
            result = -result;
        }
        return result;
    }
    if (low != 0 && center - low < 125) {
        return 16;
    }
    return -16;
}
#endif

/* SF1 unit: demo_map_matches part 169 of 270 */
/* 0x80076630: InitBxv2 (prototype SIPHON.MAP name InitBxv2 (cobj.c), at the aligned position). Builds an eight-vertex bounding box from a model's min/max bounds. A positive pad grows every axis; a negative pad grows only the smallest axis (optionally raising max Y by 160 first, and choosing Y when max Y is 166). A zero or 666 pad keeps the bounds and stores a radius (half or all of the largest extent, plus 160) in vertex 0's spare field. Sets the box flags to 0x80 and clears the trailing word. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InitBxv2(void *bxvArg, void *modelArg, int32_t pad, uint8_t raise)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfBxVec;
    typedef struct { SfBxVec min; SfBxVec max; } SfBxBounds;
    typedef struct { int32_t vx, vy, vz; } SfBxSize;
    typedef struct { int16_t vx, vy, vz, pad; } SfBxVert;
    typedef struct { int32_t unk00; SfBxVert verts[8]; int32_t unk44; } SfBxBxv;
#define bxv ((SfBxBxv *)bxvArg)
#define model ((SfBxBounds *)modelArg)
    SfBxBounds b;
    SfBxSize size;
    SfBxVert *v = bxv->verts;
    int32_t small;
    uint8_t all;
    int32_t m;

    b = *model;
    small = 0;
    if (pad != 0 && pad != 666) {
        all = pad > 0;
        if (!all) {
            size.vx = b.max.vx - b.min.vx;
            size.vy = b.max.vy - b.min.vy;
            size.vz = b.max.vz - b.min.vz;
            pad = -pad;
            if (raise)
                b.max.vy += 0xA0;
            if (b.max.vy == 166) {
                small = size.vy;
            } else {
                m = size.vy;
                if (size.vz < m)
                    m = size.vz;
                small = size.vx;
                if (m < size.vx)
                    small = m;
            }
        }
        if (all || small == size.vx) {
            b.max.vx += pad;
            b.min.vx -= pad;
        }
        if (all || small == size.vy) {
            b.max.vy += pad;
            b.min.vy -= pad;
        }
        if (all || small == size.vz) {
            b.max.vz += pad;
            b.min.vz -= pad;
        }
    } else {
        size.vx = b.max.vx - b.min.vx;
        size.vy = b.max.vy - b.min.vy;
        size.vz = b.max.vz - b.min.vz;
        if (size.vy >= size.vz ? size.vx < size.vy : size.vx < size.vz)
            small = size.vy < size.vz ? size.vz : size.vy;
        else
            small = size.vx;
        if (pad == 0)
            v[0].pad = (small >> 1) + 0xA0;
        else
            v[0].pad = small + 0xA0;
    }
    bxv->unk00 = 0x80;
    bxv->unk44 = 0;
    v[4].vx = b.min.vx;
    v[4].vy = b.min.vy;
    v[4].vz = b.min.vz;
    v[5].vx = b.max.vx;
    v[5].vy = b.min.vy;
    v[5].vz = b.min.vz;
    v[6].vx = b.min.vx;
    v[6].vy = b.min.vy;
    v[6].vz = b.max.vz;
    v[7].vx = b.max.vx;
    v[7].vy = b.min.vy;
    v[7].vz = b.max.vz;
    v[0].vx = b.min.vx;
    v[0].vy = b.max.vy;
    v[0].vz = b.min.vz;
    v[1].vx = b.max.vx;
    v[1].vy = b.max.vy;
    v[1].vz = b.min.vz;
    v[2].vx = b.min.vx;
    v[2].vy = b.max.vy;
    v[2].vz = b.max.vz;
    v[3].vx = b.max.vx;
    v[3].vy = b.max.vy;
    v[3].vz = b.max.vz;
#undef bxv
#undef model
}
#endif


/* SF1 unit: counterpart_matches part 49 of 127 */
/* 0x800769CC: GTELOSFinish (prototype MAP name). Resolves the queued LOS sector hits
   against animated face planes and records the resulting hits; retail
   caps the hit count instead of asserting. */
void GTELOSFinish(void *query, uint8_t windows, uint8_t flags)
{
    typedef struct SfLosSectorHit {
        uint8_t *face;
        int32_t verts;
    } SfLosSectorHit;
    typedef struct SfLosHitRecord {
        uint8_t pad_00[8];
        int32_t type;
        void *box;
        int32_t normal[4];
        int32_t point[4];
        uint8_t pad_30[28];
        uint8_t *window;
    } SfLosHitRecord;
    extern uint32_t losSectorHitCount;
    extern SfLosSectorHit losSectorHitArray[];
    extern int32_t losAnimFace[];
    extern int32_t losRay[];
    extern uint32_t losHitCount;
#ifdef SF_PS1_MATCHING
    extern SfLosHitRecord losHitArray[];
#define SF_GLF_HITS losHitArray
#else
    /* Host: LOSSortHits declares losHitArray with its own view in this file. */
    extern uint8_t *SfHostLosHitArray(void);
#define SF_GLF_HITS ((SfLosHitRecord *)(void *)SfHostLosHitArray())
#endif
    extern int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(void *ray, void *face, void *point, void *normal);
    extern void GobjLOSLoop(void *gobj, int32_t mode, int32_t flags);
    extern void LOSVerifyHits(void *gobj);
    uint32_t i;
    SfLosSectorHit *sh;
    uint8_t *face;
    SfLosHitRecord *hit;
    int32_t kind;

    for (i = 0; i < losSectorHitCount; i++) {
        sh = &losSectorHitArray[i];
        face = sh->face;
        kind = 3;
        if (*(int32_t *)face < 0)
            kind = 4;
        losAnimFace[0] = kind;
        losAnimFace[2] = (int32_t)(uintptr_t)&losAnimFace[3];
        hit = &SF_GLF_HITS[losHitCount];
        if (kind == 3) {
            losAnimFace[5] = sh->verts + (face[7] << 3) / 3;
            losAnimFace[6] = sh->verts + (face[10] << 3) / 3;
            losAnimFace[7] = sh->verts + (face[11] << 3) / 3;
        } else if (kind == 4) {
            losAnimFace[5] = sh->verts + (face[7] << 3) / 3;
            losAnimFace[6] = sh->verts + (face[10] << 3) / 3;
            losAnimFace[7] = sh->verts + (face[8] << 3) / 3;
#ifdef SF_PS1_MATCHING
            /* Retail losAnimFace spans 36 bytes; the host view stops at 32. */
            losAnimFace[8] = sh->verts + (face[11] << 3) / 3;
#endif
        }
        if (LOSGeometry_GetIntersectLine2AnimFacePlane(losRay, losAnimFace, hit->point, hit->normal) == 0) {
            hit->window = face;
            hit->type = 0;
            hit->box = 0;
            if (losHitCount < 19)
                losHitCount++;
        }
    }
    GobjLOSLoop(query, 1, flags);
    if (windows)
        GobjLOSLoop(query, 2, 0);
    LOSVerifyHits(query);
#undef SF_GLF_HITS
}


/* SF1 unit: counterpart_matches part 114 of 127 */
/* 0x80076C58: GTELOSLoop (prototype MAP name; callers in this file still use the configured alias sub_80076C58). Sector line-of-sight walk: normalises the ray direction, nudges the origin back along it when an ignore object is set (not the 666 sentinel) and windows are off, picks the projection, points the LOS frame along the ray, records the end point and its view-space Z, then, when that Z is nonzero, visits the query sector and each sector in its level link list, tests each active terrain model's bounds against both ray ends or its rotated box, and draws the hit sector's LOS polygons before finishing on the scratchpad stack. gLevData, gTerrSectorCount and gTerrSector are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void GTELOSLoop(void *query, uint8_t windows, uint8_t arg2)
{
    typedef struct SfGllVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfGllVec;
    typedef struct SfGllQuery {
        int16_t sector;
        uint8_t pad002[158];
        void *ignore;
        int32_t flag;
        uint8_t pad0a8[4];
        SfGllVec origin;
        SfGllVec dir;
    } SfGllQuery;
    typedef struct SfGllRay {
        int32_t w[8];
    } SfGllRay;
    typedef struct SfGllBounds {
        int32_t min_x;
        int32_t pad04;
        int32_t min_z;
        int32_t pad0c;
        int32_t max_x;
        int32_t pad14;
        int32_t max_z;
        int32_t pad1c;
        int32_t sector;
        uint8_t pad24[12];
        uint8_t box[1];
    } SfGllBounds;
    typedef struct SfGllModel {
        int32_t active;
        uint8_t pad04[12];
        SfGllBounds *bounds;
    } SfGllModel;
    typedef struct SfGllTerrSector {
        SfGllModel *model;
        uint8_t pad04[56];
    } SfGllTerrSector;
    typedef struct SfGllHit {
        uint8_t pad00[72];
        SfGllModel *owner;
        uint8_t pad4c[4];
    } SfGllHit;
    typedef struct SfGllLevData {
        uint8_t pad00[144];
        uint8_t links[1][15];
    } SfGllLevData;
    typedef struct SfGllSectorInfo {
        int32_t info;
        uint8_t b4;
        uint8_t b5;
        uint8_t b6;
        uint8_t b7;
        uint8_t b8;
        uint8_t pad9[3];
        int32_t wc;
        int32_t w10;
    } SfGllSectorInfo;
#ifdef SF_PS1_MATCHING
#define SF_GLL_FINISH(q, w, f) __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tjal GTELOSFinish\n\tlui $29, 0x1f80\n\tlw $29, 0($29)" : : "r"(q), "r"(w), "r"(f) : SF_SPAD_CALL_CLOBBERS)
    extern SfGllHit losHitArray[];
#define SF_GLL_HITS losHitArray
#else
#define SF_GLL_FINISH(q, w, f) GTELOSFinish((q), (w), (f))
    extern uint8_t *SfHostLosHitArray(void);
#define SF_GLL_HITS ((SfGllHit *)(void *)SfHostLosHitArray())
#endif
    extern uint32_t losSectorHitCount;
    extern uint8_t SfLosSkipNearStatic;
    extern uint8_t SfData_80130C98[];
    extern uint8_t SfData_8012DB60[];
    extern void *SfData_80116A34;
    extern int32_t SfData_8012C160[3];
    extern int16_t losEndPointZ;
    extern uint32_t losHitCount;
    extern int16_t SfHalf_80116B38;
    extern int32_t losRay[];
    extern void *losBlocker;
    extern uint8_t *gLevData;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern SfGllSectorInfo D_80128040;
    extern int32_t LOSVectorNormal(void *v, void *out);
    extern void sub_800CD35C(void *frame);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, void *direction, int32_t roll);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result);
    extern void EGSDisplayLOSSectorPolys(int32_t sector, uint8_t steep, uint8_t arg2);
    extern void GTELOSFinish(void *query, uint8_t windows, uint8_t flags);
#define SF_GLL_QUERY ((SfGllQuery *)query)
    SfGllVec normal;
    uint8_t steep = 0;
    void *ignore;
    int32_t flag;
    SfGllVec *origin;
    uint8_t *link;
    int32_t i;
    int32_t sector;
    SfGllModel *model;
    SfGllBounds *b;
    SfGllHit *hit;
    int32_t ox;
    int32_t oz;
    int32_t ex;
    int32_t ez;

    ignore = SF_GLL_QUERY->ignore;
    flag = SF_GLL_QUERY->flag;
    losSectorHitCount = 0;
    SfLosSkipNearStatic = 0;
    origin = &SF_GLL_QUERY->origin;
    LOSVectorNormal(&origin[1], &normal);
    if (ignore != 0 && ignore != (void *)666 && windows == 0) {
        SF_GLL_QUERY->origin.x -= (normal.x >> 6) + (normal.x >> 8);
        SF_GLL_QUERY->origin.y -= (normal.y >> 6) + (normal.y >> 8);
        SfLosSkipNearStatic = 1;
        SF_GLL_QUERY->origin.z -= (normal.z >> 6) + (normal.z >> 8);
        GsSetProjection(500);
    } else {
        GsSetProjection(100);
    }
    EGSFrameSetPosition((SfFrame *)(void *)SfData_80130C98, 0, (const SfVector3 *)(void *)origin);
    EGSFrameSetOrientation(SfData_80130C98, 0, &origin[1], 0);
    sub_800CD35C(SfData_80130C98);
    SfData_80116A34 = SfData_8012DB60;
    SfData_8012C160[0] = origin->x + origin[1].x;
    SfData_8012C160[1] = origin->y + origin[1].y;
    SfData_8012C160[2] = origin->z + origin[1].z;
    losEndPointZ = EGSFastCalculateZ((int16_t)SfData_8012C160[0], (int16_t)SfData_8012C160[1], (int16_t)SfData_8012C160[2]);
    losHitCount = 0;
    SfHalf_80116B38 = 0;
    *(SfGllRay *)losRay = *(SfGllRay *)origin;
    losBlocker = 0;
    if ((normal.y >= 0 ? normal.y : -normal.y) >= 2601 || (flag == 0 && losEndPointZ < 192)) {
        steep = 1;
    }
    ex = SfData_8012C160[0];
    ez = SfData_8012C160[2];
    ox = origin->x;
    oz = origin->z;
    if (losEndPointZ != 0) {
        int16_t x = ox;
        int16_t z = oz;
        int16_t end_x = ex;
        int16_t end_z = ez;
        link = ((SfGllLevData *)gLevData)->links[SF_GLL_QUERY->sector] - 1;
        D_80128040.info = 0;
        D_80128040.b4 = 1;
        D_80128040.b5 = 1;
        D_80128040.b6 = 0;
        D_80128040.b7 = 0;
        D_80128040.wc = 0;
        D_80128040.b8 = 0;
        D_80128040.w10 = 0;
        for (i = -1;; link++, i++) {
            if (i < 0) {
                sector = SF_GLL_QUERY->sector;
            } else {
                sector = *link;
            }
            if (sector > gTerrSectorCount) {
                break;
            }
            model = ((SfGllTerrSector *)gTerrSector)[sector].model;
            if (model->active != 0) {
                b = model->bounds;
                if ((b->min_x < x && x < b->max_x && b->min_z < z && z < b->max_z)
                    || (b->min_x < end_x && end_x < b->max_x && b->min_z < end_z && end_z < b->max_z)
                    || (hit = &SF_GLL_HITS[losHitCount], hit->owner = model,
                        LOSRotBoxV(model->bounds->box, losEndPointZ, hit, origin))) {
                    EGSDisplayLOSSectorPolys(model->bounds->sector, steep, arg2);
                }
            }
        }
        SF_GLL_FINISH(SF_GLL_QUERY, windows, 0);
    }
#ifdef SF_PS1_MATCHING
    __asm__ volatile("nop");
#endif
#undef SF_GLL_QUERY
#undef SF_GLL_FINISH
#undef SF_GLL_HITS
}


/* SF1 unit: main_a_retail_state part 13 of 15 */
void LOSSetupGTE(uint8_t *frame)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)frame;
    (void)sf_draft_call(0x80077BFCu, 1u, args);
}
int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)box;
    args[1] = (uint32_t)dist;
    args[2] = (uint32_t)(uintptr_t)out;
    args[3] = (uint32_t)(uintptr_t)result;
    return (int32_t)sf_draft_call(0x80077278u, 4u, args);
}


