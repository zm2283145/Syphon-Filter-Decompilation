/* SF1 unit: demo_map_matches part 150 of 270 */
/* 0x80087B10: FriendlyInit (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Friendly collision box setup: builds the eight box corner vertices and the six box faces (vertex indices, face flags and face normals) used for friendly-fire tests, then hands the box to CollisionInitFakeFacePool. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyInit(void)
{
    typedef struct SfFiVertex { int16_t x, y, z, pad; } SfFiVertex;
    typedef struct SfFiFace {
        uint8_t head[8];
        int32_t count;
        uint8_t *flags;
        SfFiVertex *normalPtr;
        SfFiVertex normal;
        SfFiVertex *verts[4];
    } SfFiFace;
    extern SfFiVertex sfFiVerts[][2][2][2] __asm__("mCollisionBoxVertices");
    extern uint8_t sfFiFlags[][3][2] __asm__("mCollisionBoxFaceFlags");
    extern SfFiFace sfFiFaces[][3][2] __asm__("mCollisionBoxFaces");
    extern void sfFiFinish(void) __asm__("CollisionInitFakeFacePool");
    SfFiVertex *quad[4];
    int32_t box;
    int32_t axis;
    int32_t side;

    for (box = 0; box < 10; box++) {
        for (axis = 0; axis < 3; axis++) {
            for (side = 0; side < 2; side++) {
                switch (axis) {
                case 0:
                    quad[0] = &sfFiVerts[box][side][0][0];
                    quad[1] = &sfFiVerts[box][side][0][1];
                    quad[2] = &sfFiVerts[box][side][1][1];
                    quad[3] = &sfFiVerts[box][side][1][0];
                    break;
                case 1:
                    quad[0] = &sfFiVerts[box][0][side][0];
                    quad[1] = &sfFiVerts[box][1][side][0];
                    quad[2] = &sfFiVerts[box][1][side][1];
                    quad[3] = &sfFiVerts[box][0][side][1];
                    break;
                case 2:
                    quad[0] = &sfFiVerts[box][0][0][side];
                    quad[1] = &sfFiVerts[box][0][1][side];
                    quad[2] = &sfFiVerts[box][1][1][side];
                    quad[3] = &sfFiVerts[box][1][0][side];
                    break;
                }
                sfFiFaces[box][axis][side].count = 4;
                switch (side) {
                case 0:
                    sfFiFaces[box][axis][side].verts[0] = quad[0];
                    sfFiFaces[box][axis][side].verts[1] = quad[1];
                    sfFiFaces[box][axis][side].verts[2] = quad[2];
                    sfFiFaces[box][axis][side].verts[3] = quad[3];
                    break;
                case 1:
                    sfFiFaces[box][axis][side].verts[0] = quad[0];
                    sfFiFaces[box][axis][side].verts[1] = quad[3];
                    sfFiFaces[box][axis][side].verts[2] = quad[2];
                    sfFiFaces[box][axis][side].verts[3] = quad[1];
                    break;
                }
                sfFiFaces[box][axis][side].flags = &sfFiFlags[box][axis][side];
                sfFiFaces[box][axis][side].normalPtr = &sfFiFaces[box][axis][side].normal;
            }
        }
    }
    sfFiFinish();
}
#endif


/* SF1 unit: demo_map_matches part 79 of 270 */
/* 0x80087DA0: CollisionInitFakeFacePool (authored name; counterpart unnamed in both MAPs). Initialises the 30-entry collision fake-face pool that follows mCollisionFakeFacePool: links each face to its four zeroed vertices, its zeroed normal and its cleared flag byte, then calls CollisionClearFakeFaces. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void CollisionInitFakeFacePool(void)
{
    typedef struct FakeVert {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } FakeVert;
    typedef struct FakeFace {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        uint8_t *flag;
        FakeVert *normal;
        FakeVert normal_data;
        FakeVert *verts[4];
    } FakeFace;
    typedef struct FakeFacePool {
        FakeFace faces[30];
        FakeVert verts[30][4];
    } FakeFacePool;
    extern FakeFacePool SfData_8012CD3C;
    extern uint8_t SfData_8012D624[30];
    extern void CollisionClearFakeFaces(void);
    FakeFace *face;
    int32_t i;
    int32_t j;

    for (i = 0; i < 30; i++) {
        face = &SfData_8012CD3C.faces[i];
        face->unk08 = 0;
        for (j = 0; j < 4; j++) {
            face->verts[j] = &SfData_8012CD3C.verts[i][j];
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].x = 0;
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].y = 0;
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].z = 0;
        }
        face->normal = &face->normal_data;
        face->normal_data.x = 0;
        face->normal_data.y = 0;
        face->normal_data.z = 0;
        face->flag = &SfData_8012D624[i];
        SfData_8012D624[i] = 0;
        face->unk00 = 0;
        face->unk04 = 0;
    }
    CollisionClearFakeFaces();
}
#endif


/* SF1 unit: main_a_retail part 16 of 278 */
/* CollisionClearFakeFaces: retail 0x80087E64, 16 bytes; prototype 0x80086BE8 (SIPHON.MAP). */
void CollisionClearFakeFaces(void)
{
    extern int32_t mCollisionFakeFacePool;
    mCollisionFakeFacePool = 0;
}


/* SF1 unit: demo_map_matches part 113 of 270 */
/* 0x80087E74: CollisionGobjAddFakeFace (prototype and demo SIPHON.MAP name CollisionGobjAddFakeFace (prototype 0x80086BF8, demo 0x8008ABCC); kept as CollisionGobjAddFakeFace because existing callers bind it under this name). Adds a fake collision face to a game object's face list: takes the next of the 30 mCollisionFakeFacePool faces, copies the polygon's vertices and normal, stores the flags byte, clears the face's bit halfword and sets its bit 15 (SfCobjBitSet), then links the face at the head of the object's anim face list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CollisionGobjAddFakeFace(uint8_t *gobjPtr, uint8_t *polyPtr, uint8_t flags)
{
    typedef struct { int16_t x; int16_t y; int16_t z; } FakeVertex;
    typedef struct {
        int32_t count;
        uint8_t *flags;
        int16_t *normalPtr;
        int16_t normal[3];
        uint16_t bits;
        FakeVertex *verts[4];
    } FakeCollisionFace;
    typedef struct FakeFace {
        struct FakeFace *prev;
        struct FakeFace *next;
        FakeCollisionFace face;
    } FakeFace;
    typedef struct { int32_t count; FakeFace faces[30]; } FakeFacePool;
    typedef struct { int32_t count; SfGteVector v[4]; int32_t nx; int32_t ny; int32_t nz; } FriendlyPoly;
    extern FakeFacePool sfFakeFacePool __asm__("mCollisionFakeFacePool");
    FriendlyPoly *poly = (FriendlyPoly *)polyPtr;
    FakeFace *f;
    FakeCollisionFace *face;
    uint8_t *anim;
    int32_t i;

    if (sfFakeFacePool.count < 30) {
        f = &sfFakeFacePool.faces[sfFakeFacePool.count];
        face = &f->face;
        face->count = poly->count;
        for (i = 0; i < poly->count; i++) {
            face->verts[i]->x = poly->v[i].vx;
            face->verts[i]->y = poly->v[i].vy;
            face->verts[i]->z = poly->v[i].vz;
        }
        face->normal[0] = poly->nx;
        face->normal[1] = poly->ny;
        face->normal[2] = poly->nz;
        face->normalPtr = face->normal;
        *face->flags = flags;
        f->face.bits = 0;
        SfCobjBitSet(&f->face.bits, 15);
        f->prev = NULL;
        anim = *(uint8_t **)(gobjPtr + 8);
        f->next = *(FakeFace **)(anim + 40);
        anim = *(uint8_t **)(gobjPtr + 8);
        *(FakeFace **)(anim + 40) = f;
        if (f->next != NULL) {
            f->next->prev = f;
        }
        sfFakeFacePool.count++;
    }
}
#endif


/* SF1 unit: collision_y */
#include "sf/collision_face_y.h"

void CollisionNegateYValues(SfYSource *source, uint8_t mode)
{
    SfYFaceList *node = source->model->first;
    int32_t i, j;

    if (mode == 1) {
        int32_t count = SfNegatedYCount;

        for (i = 0; i < count; ++i)
            SfNegatedYValues[i]->y = (uint16_t)-SfNegatedYValues[i]->y;
        SfNegatedYCount = 0;
        while (node) {
            node->value->y = (uint16_t)-node->value->y;
            node = node->next;
        }
        return;
    }

    while (node) {
        int32_t count = node->member_count;

        for (i = 0; i < count; ++i) {
            SfYValue *value = node->members[i];

            for (j = 0; j < SfNegatedYCount; ++j) {
                if (SfNegatedYValues[j] == value)
                    break;
            }
            if (j >= SfNegatedYCount) {
                int32_t slot = SfNegatedYCount;

                if (slot >= 400)
                    return;
                SfNegatedYCount = slot + 1;
                value->y = (uint16_t)-value->y;
                SfNegatedYValues[slot] = value;
            }
        }
        node->value->y = (uint16_t)-node->value->y;
        node = node->next;
    }
}

/* SF1 unit: demo_map_matches part 244 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x80088154: dispatches proximity and hit queries for a friendly object. */
int32_t FriendlyGobjQueryHotBoxes(void *gobj)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfHotboxPoint;
    typedef struct {
        union {
            int32_t (*xz)(uint8_t **node, void *query, uint8_t *hit);
            int32_t (*box)(void *node, void *query, uint8_t *hit);
        } test;
        uint8_t opaque04[4];
        SfHotboxPoint point;
        void *self;
        int32_t radius;
        uint8_t opaque20[108];
    } SfHotboxQuery;
    typedef struct {
        int16_t sector;
        int32_t type;
        uint8_t flags;
        SfHotboxQuery proximity, hit;
    } SfHotboxRequest;
    extern int16_t gGabeSector;
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t use_move);
    extern int32_t CobjHandleHotBoxXZ(uint8_t **node, void *query, uint8_t *hit);
    extern int32_t CobjHandleHotBox(void *node, void *query, uint8_t *hit);
    extern int32_t CobjLoop(SfHotboxRequest *request);
    SfHotboxPoint point = **(SfHotboxPoint **)((uint8_t *)gobj + 12);
    SfHotboxRequest request;

    point.y = FriendlyGobjGetReferenceY(gobj, 1) + 105;
    request.sector = gGabeSector;
    request.type = 4;
    request.flags = 0;
    request.proximity.test.xz = CobjHandleHotBoxXZ;
    request.proximity.point = point;
    request.proximity.self = gobj;
    request.proximity.radius = 9600;
    request.hit.test.box = CobjHandleHotBox;
    request.hit.point = point;
    request.hit.self = gobj;
    request.hit.radius = 2560;
    CobjLoop(&request);
    return 0;
}
#endif


/* SF1 unit: egs_misc_b part 22 of 28 */
int32_t FriendlyGobjRunCollideLoopOnScratchpad(void *gobj)
{
    SF_SPAD_CALL1(GobjCollideLoop, gobj);
    return 0;
}


/* SF1 unit: demo_map_matches part 83 of 270 */
/* 0x80088290: FriendlyPointInPolygonXZ (authored name; counterpart unnamed in both MAPs). Point-in-convex-polygon test in the x/z plane: for each edge computes the edge normal and the point offset and returns 0 (clearing the inside flag) when the point lies outside; returns 1 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyPointInPolygonXZ(void *point, void *polygon, uint8_t *inside)
{
    typedef struct Poly {
        int32_t count;
        SfGteVector v[1];
    } Poly;
    SfGteVector n;
    SfGteVector r;
    int32_t d[2];
    int32_t i;
    int32_t j;

    *inside = 1;
    for (i = 0; i < ((Poly *)polygon)->count; i++) {
        if (i + 1 == ((Poly *)polygon)->count)
            j = 0;
        else
            j = i + 1;
        n.vx = ((Poly *)polygon)->v[i].vz - ((Poly *)polygon)->v[j].vz;
        n.vz = ((Poly *)polygon)->v[j].vx - ((Poly *)polygon)->v[i].vx;
        r.vx = ((SfGteVector *)point)->vx - ((Poly *)polygon)->v[i].vx;
        r.vz = ((SfGteVector *)point)->vz - ((Poly *)polygon)->v[i].vz;
        d[0] = r.vx * n.vx + r.vz * n.vz;
        if (d[0] > 0) {
            *inside = 0;
            break;
        }
    }
    return 1;
}
#endif


/* SF1 unit: demo_map_matches part 168 of 270 */
/* 0x8008836C: FriendlyGobjProbeFloor (prototype counterpart func_80087088 (friendly.c, static), unnamed in both MAPs). Friendly ground probe: from the object's position plus its ride box offset (lowered by the box height) walks the animation face list, skips faces whose normal Y is at most 0x800, keeps faces with a vertex at or below 64 units above the probe, tests the probe against each such polygon (FriendlyPointInPolygonXZ) and projects it onto the face along Y; the nearest hit no more than 63 units above becomes the floor (written to the move's floor Y and the out pointers). Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyGobjProbeFloor(void *gobjArg, uint8_t *found, void **face, int32_t *floorY, int32_t *dist)
{
    typedef struct { int16_t x, y, z; } SfFgVert;
    typedef struct { int32_t count; int32_t pad04; int16_t *normal; int32_t pad0C[2]; SfFgVert *verts[4]; } SfFgFace;
    typedef struct SfFgFaceNode { int32_t pad00; struct SfFgFaceNode *next; SfFgFace face; } SfFgFaceNode;
    typedef struct { int32_t count; SfGteVector v[4]; int32_t nx, ny, nz; int32_t pad50; } SfFgPoly;
    typedef struct { uint8_t pad00[20]; int32_t height; uint8_t pad18[36]; int32_t ox, oy, oz; } SfFgBox;
    typedef struct { uint8_t pad00[44]; SfFgBox *box; } SfFgRide;
    typedef struct { SfGteVector pos; uint8_t pad10[252]; SfGteVector prev; uint8_t pad11C[16]; int32_t floorY; uint8_t pad130[112]; SfFgRide *ride; } SfFgMove;
    typedef struct { uint8_t pad00[40]; SfFgFaceNode *faces; } SfFgAnim;
    typedef struct { uint8_t pad00[8]; SfFgAnim *anim; SfFgMove *move; } SfFgGobj;
    extern void FriendlyPointInPolygonXZ(SfGteVector *pos, SfFgPoly *poly, uint8_t *near);
    extern void EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfGteVector *pos, SfFgPoly *poly, uint8_t *hit, int32_t *y);
#define gobj ((SfFgGobj *)gobjArg)
    SfGteVector pos;
    SfFgPoly poly;
    uint8_t near;
    uint8_t hit;
    int32_t y;
    SfFgFaceNode *f;
    SfFgFace *cf;
    int32_t top;
    int32_t d;
    int32_t i;
    SfFgPoly *pp;

    f = gobj->anim->faces;
    pos = gobj->move->prev;
    pos.vy -= 9;
    pos = gobj->move->pos;
    pos.vx += gobj->move->ride->box->ox;
    pos.vy += gobj->move->ride->box->oy;
    pos.vz += gobj->move->ride->box->oz;
    pos.vy -= gobj->move->ride->box->height;
    gobj->move->floorY = 0x80000001;
    top = pos.vy + 0x40;
    *found = 0;
    *face = NULL;
    *dist = 0x7FFFFFFF;
    for (; f != NULL; f = f->next) {
        cf = &f->face;
        if (cf->normal[1] <= 0x800)
            continue;
        switch (cf->count) {
        case 3:
            near = 0;
            if (!(top < cf->verts[0]->y && top < cf->verts[1]->y && top < cf->verts[2]->y))
                near = 1;
            break;
        case 4:
            near = 0;
            if (!(top < cf->verts[0]->y && top < cf->verts[1]->y && top < cf->verts[2]->y &&
                  top < cf->verts[3]->y))
                near = 1;
            break;
        default:
            near = 0;
            for (i = 0; i < cf->count; i++) {
                if (top >= cf->verts[i]->y) {
                    near = 1;
                    break;
                }
            }
            break;
        }
        if (near) {
            poly.count = cf->count;
            for (i = 0; i < poly.count; i++) {
                (&poly.v[i])->vx = cf->verts[i]->x;
                (&poly.v[i])->vy = cf->verts[i]->y;
                (&poly.v[i])->vz = cf->verts[i]->z;
            }
            pp = &poly;
            FriendlyPointInPolygonXZ(&pos, pp, &near);
            if (near) {
                EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, pp, &hit, &y);
                d = pos.vy - y;
                if (hit && d >= -0x3F && d < *dist) {
                    gobj->move->floorY = y;
                    *found = 1;
                    *face = cf;
                    *floorY = y;
                    *dist = d;
                }
            }
        }
    }
    return 1;
#undef gobj
}
#endif


/* SF1 unit: demo_map_matches part 174 of 270 */
/* 0x80088770: FriendlyGobjSnapToFloor (prototype counterpart func_800874C0 (friendly.c, static), unnamed in both MAPs). Friendly ground snap: clears the snapped/airborne flag pair for ride kind 1 (or as flags 4 and 0x100000 dictate), probes the floor (FriendlyGobjProbeFloor), stores the found face on the ride, sets or clears bit 7 of the animation byte at +11 for face kind 3, copies the face point and normal into the movement and rebuilds the shadow projection matrix (ShadowCalculateProjectionMatrix), then marks the object grounded when the face is within 64 units and flatter than 0xB50 (or flag 4 is set) for non-kind-1 rides outside flag 0x100000, and airborne when no face is within 64 units. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjSnapToFloor(void *gobjArg)
{
    typedef struct { int32_t kind; uint8_t pad04[4]; int16_t *normal; uint8_t pad0C[2]; int16_t slope; uint8_t pad10[4]; int16_t *point; } SfFgFace;
    typedef struct { int32_t kind; uint8_t pad04[56]; SfFgFace *ground; } SfFgRide;
    typedef struct { uint8_t pad00[308]; uint8_t shadowOk; uint8_t pad135[3]; uint8_t shadowMatrix[32]; } SfFgEdge;
    typedef struct { uint8_t pad00[320]; SfGteVector groundPoint; SfGteVector groundNormal; uint8_t pad160[52]; uint32_t flags; SfFgEdge *edge; uint8_t pad19C[4]; SfFgRide *ride; } SfFgMove;
    typedef struct { uint8_t pad00[11]; uint8_t flagB; } SfFgAnim;
    typedef struct { uint8_t pad00[8]; SfFgAnim *anim; SfFgMove *move; } SfFgObj;
    extern int32_t SfFgProbe(void *gobj, uint8_t *found, SfFgFace **face, int32_t *floorY, int32_t *dist) __asm__("FriendlyGobjProbeFloor");
    extern uint8_t SfFgShadowMatrix(SfGteVector *normal, void *matrix) __asm__("ShadowCalculateProjectionMatrix");
#define gobj ((SfFgObj *)gobjArg)
    uint8_t found;
    SfFgFace *face;
    int32_t floorY;
    int32_t dist;

    if (gobj == 0 || gobj->move == 0 || gobj->move->ride == 0) {
        return;
    }
    if (gobj->move->ride->kind == 1) {
        gobj->move->flags &= ~0x100;
        gobj->move->flags &= ~0x80000;
    } else {
        if (gobj->move->flags & 4) {
            gobj->move->flags &= ~0x100;
        }
        if (gobj->move->flags & 0x100000) {
            gobj->move->flags &= ~0x80000;
        }
    }
    SfFgProbe(gobj, &found, &face, &floorY, &dist);
    gobj->move->ride->ground = face;
    if (face != 0 && face->kind == 3) {
        gobj->anim->flagB |= 0x80;
    } else {
        gobj->anim->flagB &= 0x7F;
    }
    if (face != 0) {
        SfGteVector point;
        SfGteVector normal;
        SfFgMove *move;

        point.vx = face->point[0];
        point.vy = face->point[1];
        point.vz = face->point[2];
        normal.vx = face->normal[0];
        normal.vy = face->normal[1];
        normal.vz = face->normal[2];
        move = gobj->move;
        move->groundPoint = point;
        move->groundNormal = normal;
        gobj->move->edge->shadowOk = SfFgShadowMatrix(&normal, gobj->move->edge->shadowMatrix);
    } else {
        gobj->move->edge->shadowOk = 0;
    }
    if (((found && dist <= 0x40 && face->slope < 0xB50) || (gobj->move->flags & 4)) &&
        gobj->move->ride->kind != 1 && !(gobj->move->flags & 0x100000)) {
        gobj->move->flags &= ~0x100;
        gobj->move->flags |= 0x80000;
    } else if (!found || dist > 0x40) {
        if (gobj->move->ride->kind != 1 && !(gobj->move->flags & 4)) {
            gobj->move->flags |= 0x100;
            gobj->move->flags &= ~0x80000;
        }
    }
#undef gobj
}
#endif


/* SF1 unit: demo_map_matches part 157 of 270 */
/* 0x80088ACC: FriendlyGobjGetReferenceY (prototype SIPHON.MAP name (friendly.c), at the aligned position). Friendly reference height: for an object in CAS state 8 returns the negated Y of the ridden target bone (bone 8 or 2, when riding type 1 with the 0x400000 model flag) or of bone 8, less 212; otherwise returns the movement floor Y, or the stored reference Y less 9 (or the position Y less 105) when the object is jumping, climbing, off the floor by more than 64 or riding. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t useMove)
{
    typedef struct SfFrFrame { uint8_t pad00[20]; int32_t t[3]; } SfFrFrame;
    typedef struct SfFrModel { uint8_t pad00[40]; uint32_t flags; } SfFrModel;
    typedef struct SfFrAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[7];
        SfFrModel *model;
        uint8_t pad14[4];
        SfFrFrame **frames;
    } SfFrAnim;
    typedef struct SfFrTarget { uint8_t pad00[60]; int32_t bone; } SfFrTarget;
    typedef struct SfFrRide { int32_t type; uint8_t pad04[4]; SfFrTarget *target; } SfFrRide;
    typedef struct SfFrMove {
        SfGteVector pos;
        uint8_t pad10[252];
        SfGteVector ref;
        uint8_t pad11c[16];
        int32_t floorY;
        uint8_t pad130[100];
        uint32_t flags;
        uint8_t pad198[8];
        SfFrRide *ride;
    } SfFrMove;
    typedef struct SfFrCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfFrCas;
    typedef struct SfFrGobj {
        uint8_t pad00[8];
        SfFrAnim *anim;
        SfFrMove *move;
        SfFrCas *cas;
        uint8_t pad14[14];
        uint8_t npcState;
    } SfFrGobj;
#define SF_G ((SfFrGobj *)gobj)
    SfGteVector a;
    SfGteVector b;
    SfGteVector c;
    SfFrRide *ride;
    SfFrAnim *anim;
    int32_t floorY;

    ride = 0;
    if (SF_G != 0 && SF_G->move != 0) {
        if (SF_G->move->ride != 0) {
            ride = SF_G->move->ride;
        }
    }
    if (SF_G->cas->active == 8) {
        if ((uint8_t)(SF_G->npcState - 1) < 2 && ((anim = SF_G->anim)->model->flags & 0x400000) &&
            !(anim->flags & 0x10) && SF_G->move != 0 && ride != 0 && ride->type == 1 &&
            ride->target != 0 && (ride->target->bone == 8 || ride->target->bone == 2)) {
            a.vx = anim->frames[ride->target->bone]->t[0];
            a.vy = SF_G->anim->frames[ride->target->bone]->t[1];
            a.vz = SF_G->anim->frames[ride->target->bone]->t[2];
            a.vy = -a.vy;
            return a.vy - 212;
        }
        b.vx = SF_G->anim->frames[8]->t[0];
        b.vy = SF_G->anim->frames[8]->t[1];
        b.vz = SF_G->anim->frames[8]->t[2];
        b.vy = -b.vy;
        c.vx = SF_G->anim->frames[8]->t[0];
        c.vy = SF_G->anim->frames[8]->t[1];
        c.vz = SF_G->anim->frames[8]->t[2];
        c.vy = -c.vy;
        if (b.vy < c.vy) {
            return c.vy - 212;
        }
        return b.vy - 212;
    }
    floorY = SF_G->move->floorY;
    a = SF_G->move->ref;
    a.vy -= 9;
    if ((SF_G->cas->flags & 0x9000) || SF_G->cas->active == 4 || SF_G->cas->active == 10 ||
        (SF_G->cas->flags & 0x800000) || (SF_G->move->flags & 0x100) ||
        floorY == (int32_t)0x80000001 || a.vy - floorY > 64 || (ride != 0 && ride->type == 1)) {
        if (useMove) {
            return a.vy;
        }
        b = SF_G->move->pos;
        return b.vy - 105;
    }
    return floorY;
#undef SF_G
}
#endif


/* SF1 unit: claude_main_r3 part 22 of 35 */
/* 0x80088E58: FriendlyAddEdgeInHeightRange (authored name). Adds an item to a 16-entry depth list when its span relative to the list base is in view (near edge below 33, far edge at least -48 or forced) and stores its rounded midpoint depth. Match-main round 3, reconstructed from the US retail executable. */
void FriendlyAddEdgeInHeightRange(int32_t unused, uint8_t *list, uint8_t *item, uint8_t force)
{
    typedef struct SfSpItem {
        uint8_t pad00[4];
        int32_t a;
        uint8_t pad08[12];
        int32_t b;
        uint8_t pad18[40];
        int32_t depth;
    } SfSpItem;
    typedef struct SfSpList {
        uint8_t pad00[36];
        int32_t count;
        SfSpItem *items[139];
        int32_t base;
    } SfSpList;
    SfSpList *l = (SfSpList *)list;
    SfSpItem *it = (SfSpItem *)item;
    int32_t base = l->base;
    int32_t sum = it->a + it->b;
    int32_t depth = (sum >= 0 ? sum >> 1 : -(-sum >> 1)) - base;
    int32_t lo;
    int32_t hi;
    int32_t n;

    (void)unused;
    if (it->a < it->b) {
        lo = it->a - base;
        hi = it->b - base;
    } else {
        lo = it->b - base;
        hi = it->a - base;
    }
    if (lo < 33 && (hi >= -48 || force)) {
        n = l->count;
        if (n < 16) {
            l->count = n + 1;
            l->items[n] = it;
            it->depth = depth;
        }
    }
}


/* SF1 unit: claude_mainb_r14_forced */
/* Claude SF1 matcher B round 14 (2026-12-13): FORCED MAIN matches (forced_match rows; every steering construct is marked FORCED).
   Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x80088EFC: FriendlyApproxDistance3D (retail-only, no prototype MAP name). Fast 3D distance estimate between two int32 vectors: per-axis deltas (kept in a stack record) and their absolute values, the largest absolute component plus a quarter of the other two. FORCED (asm_barrier, 2 constructs): two empty asm statements after the delta.x and delta.y stores keep retail's store-before-abs order (the abs is gcc's single-insn bgez/move/negu template). Natural form 32/46 words; either barrier alone 37/46 / 36/46. The UnfilteredSyphon reconstruction writes the same abs block as inline asm (gamecam.c shake). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyApproxDistance3D(const int32_t *left, const int32_t *right)
{
    typedef struct {
        int32_t x, y, z;
    } SfDistanceVector;
    SfDistanceVector delta;
    SfDistanceVector distance;
    int32_t largest;
    extern int32_t abs(int32_t value);

    /* FORCED: asm_barrier - the two empty asm statements pin each delta store ahead of its abs (retail stores delta.x/delta.y
     * before the next loads); without them sched moves the stores after the abs template. Natural form (same statements, no
     * barriers): 32/46 words; with only the first barrier 37/46, only the second 36/46. */
    delta.x = left[0] - right[0];
    __asm__("");
    distance.x = abs(delta.x);
    delta.y = left[1] - right[1];
    __asm__("");
    distance.y = abs(delta.y);
    distance.z = abs(delta.z = left[2] - right[2]);

    if (distance.x < distance.y) {
        largest = distance.x;
        distance.x = distance.y;
        distance.y = largest;
    }
    if (distance.x < distance.z) {
        largest = distance.x;
        distance.x = distance.z;
        distance.z = largest;
    }
    return distance.x + ((distance.y + distance.z) >> 2);
}
#endif

/* SF1 unit: demo_map_matches part 242 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x80088FB4: joins nearby friendly-edge rows with aligned normals. */
#ifdef SF_PS1_MATCHING
void FriendlyLinkConnectedEdges(void *context)
{
    typedef struct Row {
        SfTransformVector4 end[2];
        uint8_t reserved20[16];
        SfTransformVector4 facing;
        uint8_t reserved40[12];
        int32_t group;
        struct Row *root, *next;
    } Row;
    typedef struct {
        uint8_t reserved00[640];
        Row rows[32];
        int32_t rowsUsed;
    } EdgeState;
    extern int32_t approxDistance(const SfTransformVector4 *, const SfTransformVector4 *) __asm__("FriendlyApproxDistance3D");
    extern void exactDistance(const SfTransformVector4 *, const SfTransformVector4 *, int32_t *)
        __asm__("EGSGeometryINT_GetDistancePointToPoint");
    EdgeState *state = context;
    Row *rows = state->rows;
    int32_t count = state->rowsUsed;
    int32_t i, j;

#define SF_EDGE_NEAR(a, b) ((uint32_t)(a) - (uint32_t)(b) + 8u < 17u)
#define SF_EDGE_SAME(a, b) (SF_EDGE_NEAR((a).x, (b).x) && \
                            SF_EDGE_NEAR((a).y, (b).y) && \
                            SF_EDGE_NEAR((a).z, (b).z))
    for (i = 0; i < count; ++i) {
        rows[i].root = &rows[i];
        rows[i].next = 0;
    }
    for (i = 0; i < count; ++i) {
        Row *left = &rows[i];
        for (j = i + 1; j < count; ++j) {
            Row *right = &rows[j];
            int32_t measures[4];
            uint8_t connects;
            if (left->root == right->root || left->group != right->group)
                continue;
            if (SF_EDGE_SAME(left->end[0], right->end[0]) ||
                SF_EDGE_SAME(left->end[0], right->end[1]) ||
                SF_EDGE_SAME(left->end[1], right->end[0]) ||
                SF_EDGE_SAME(left->end[1], right->end[1])) {
                connects = 1;
            } else {
                measures[0] = approxDistance(&right->end[0], &right->end[1]);
                measures[1] = approxDistance(&left->end[0], &right->end[0]);
                measures[2] = approxDistance(&left->end[0], &right->end[1]);
                connects = 0;
                if (measures[1] + measures[2] > measures[0] + 40) {
                    measures[1] = approxDistance(&left->end[1], &right->end[0]);
                    measures[2] = approxDistance(&left->end[1], &right->end[1]);
                }
                if (measures[1] + measures[2] <= measures[0] + 40)
                    connects = 1;
                if (!connects)
                    continue;

                connects = 0;
                exactDistance(&right->end[0], &right->end[1], &measures[0]);
                exactDistance(&left->end[0], &right->end[0], &measures[1]);
                exactDistance(&left->end[0], &right->end[1], &measures[2]);
                if (measures[1] + measures[2] > measures[0] + 8) {
                    exactDistance(&left->end[1], &right->end[0], &measures[1]);
                    exactDistance(&left->end[1], &right->end[1], &measures[2]);
                }
                if (measures[1] + measures[2] <= measures[0] + 8)
                    connects = 1;
            }
            if (connects) {
                int32_t x = EGSMathFIXMul(left->facing.x, right->facing.x);
                int32_t y = EGSMathFIXMul(left->facing.y, right->facing.y);
                int32_t z = EGSMathFIXMul(left->facing.z, right->facing.z);
                measures[3] = x + y + z;
                connects = measures[3] >= 3974;
                if (connects) {
                    Row *tail = left->root;
                    Row *row;
                    while (tail->next)
                        tail = tail->next;
                    tail->next = right->root;
                    for (row = right->root; row; row = row->next)
                        row->root = left->root;
                }
            }
        }
    }
#undef SF_EDGE_SAME
#undef SF_EDGE_NEAR
}
#endif
#endif

#ifdef SF_PS1_MATCHING
#ifdef SF_PS1_MATCHING
/* US retail 0x8008AD30: initializes the friendly-edge cache and runs the requested group once. */
void FriendlyGobjPrepareEdgeGroup(void *object, int32_t edge)
{
    typedef struct ShortExtent {
        uint8_t pad_00[4];
        int16_t x;
        uint8_t pad_06[4];
        int16_t y;
        uint8_t pad_0c[4];
        int16_t z;
    } ShortExtent;
    typedef struct ModelPoint {
        uint8_t pad_00[20];
        SfTransformVector4 position;
    } ModelPoint;
    typedef struct Pose {
        uint8_t pad_00[8];
        const ModelPoint *secondary;
        uint8_t pad_0c[20];
        const ModelPoint *primary;
    } Pose;
    typedef struct RenderInfo {
        uint8_t pad_00[12];
        const ShortExtent *extent;
        uint8_t pad_10[8];
        const Pose *pose;
    } RenderInfo;
    typedef struct Motion {
        SfTransformVector4 position;
        uint8_t pad_10[80];
        SfTransformVector4 offset, velocity;
    } Motion;
    typedef struct Actor {
        uint8_t pad_00[8];
        const RenderInfo *render;
        const Motion *motion;
    } Actor;
    typedef struct Slot {
        uint8_t pad_00[32];
        uint8_t ready;
        uint8_t pad_21[3];
        int32_t count;
        uint8_t pad_28[68];
    } Slot;
    typedef struct FoundFace { uint8_t bytes[88]; } FoundFace;
    typedef struct Scratch {
        Slot slots[5];
        uint8_t collected;
        uint8_t pad_21d[3];
        SfTransformVector4 origin, extent, travel, reference, primary, secondary;
        FoundFace faces[32];
        int32_t face_count;
    } Scratch;
    extern Scratch sf_edge_scratch __asm__("SfFriendlyEdges_8010D038");
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *, uint8_t);
    extern void FriendlyLinkConnectedEdges(void *);
    extern void FriendlyClassifyEdgeFace(void *, void *, void *);
    extern void sf_edge_case_3(Actor *, Scratch *) __asm__("FriendlyGobjFilterAndSelectGroup0");
    extern void sf_edge_case_4(Actor *, Scratch *) __asm__("nullsub_9");
    extern void sf_edge_case_5(Actor *, Scratch *) __asm__("FriendlyGobjSelectEdgeGroup2");
    extern void sf_edge_case_6(Actor *, Scratch *) __asm__("FriendlyGobjSelectEdgeGroup3");
    extern void sf_edge_case_7(Actor *, Scratch *) __asm__("FriendlyGobjSelectEdgeGroup4");
    Scratch *scratch = &sf_edge_scratch;
#define SF_EDGE_ACTOR ((Actor *)object)

    if (!scratch->collected) {
        int32_t i;
        scratch->collected = 1;
        scratch->origin = SF_EDGE_ACTOR->motion->position;
        scratch->primary.x = SF_EDGE_ACTOR->render->pose->primary->position.x;
        scratch->primary.y = SF_EDGE_ACTOR->render->pose->primary->position.y;
        scratch->primary.z = SF_EDGE_ACTOR->render->pose->primary->position.z;
        scratch->primary.y = -scratch->primary.y;
        scratch->secondary.x = SF_EDGE_ACTOR->render->pose->secondary->position.x;
        scratch->secondary.y = SF_EDGE_ACTOR->render->pose->secondary->position.y;
        scratch->secondary.z = SF_EDGE_ACTOR->render->pose->secondary->position.z;
        scratch->secondary.y = -scratch->secondary.y;
        scratch->reference = scratch->origin;
        scratch->reference.y = FriendlyGobjGetReferenceY((uint8_t *)object, 0);
        scratch->extent.x = SF_EDGE_ACTOR->render->extent->x;
        scratch->extent.y = SF_EDGE_ACTOR->render->extent->y;
        scratch->extent.z = SF_EDGE_ACTOR->render->extent->z;
        scratch->extent.y = -scratch->extent.y;
        scratch->travel.x = SF_EDGE_ACTOR->motion->offset.x + SF_EDGE_ACTOR->motion->velocity.x;
        scratch->travel.y = SF_EDGE_ACTOR->motion->offset.y + SF_EDGE_ACTOR->motion->velocity.y;
        scratch->travel.z = SF_EDGE_ACTOR->motion->offset.z + SF_EDGE_ACTOR->motion->velocity.z;
#define SF_TRUNCATE_TRAVEL(n) ((n) >= 0 ? (n) >> 12 : -(-(n) >> 12))
        scratch->travel.x = SF_TRUNCATE_TRAVEL(scratch->travel.x);
        scratch->travel.y = SF_TRUNCATE_TRAVEL(scratch->travel.y);
        scratch->travel.z = SF_TRUNCATE_TRAVEL(scratch->travel.z);
#undef SF_TRUNCATE_TRAVEL
        FriendlyLinkConnectedEdges(scratch);
        scratch->slots[0].ready = 0;
        scratch->slots[1].ready = 0;
        scratch->slots[2].ready = 0;
        scratch->slots[3].ready = 0;
        scratch->slots[4].ready = 0;
        scratch->slots[0].count = 0;
        scratch->slots[1].count = 0;
        scratch->slots[2].count = 0;
        scratch->slots[3].count = 0;
        scratch->slots[4].count = 0;
        for (i = 0; i < scratch->face_count; ++i)
            FriendlyClassifyEdgeFace(object, scratch, &scratch->faces[i]);
    }

    switch (edge) {
    case 3:
        if (!scratch->slots[0].ready) {
            scratch->slots[0].ready = 1;
            sf_edge_case_3(object, scratch);
        }
        break;
    case 4:
        if (!scratch->slots[1].ready) {
            scratch->slots[1].ready = 1;
            sf_edge_case_4(object, scratch);
        }
        break;
    case 5:
        if (!scratch->slots[2].ready) {
            scratch->slots[2].ready = 1;
            sf_edge_case_5(object, scratch);
        }
        break;
    case 6:
        if (!scratch->slots[3].ready) {
            scratch->slots[3].ready = 1;
            sf_edge_case_6(object, scratch);
        }
        break;
    case 7:
        if (!scratch->slots[4].ready) {
            scratch->slots[4].ready = 1;
            sf_edge_case_7(object, scratch);
        }
        break;
    }
#undef SF_EDGE_ACTOR
}
#endif
#endif


/* SF1 unit: demo_map_matches part 135 of 270 */
/* 0x80089440: FriendlyClassifyEdgeFace (authored name; the prototype counterpart func_80087C28 (friendly.c) is unnamed in the prototype SIPHON.MAP). Classifies a found collision face by its height span relative to the reference Y and the vertical velocity, adding it to one of five 16-entry face groups and recording its mid height; returns when the target group is full. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyClassifyEdgeFace(void *context, void *collect, void *found)
{
    typedef struct SfFcFace { int32_t unknown_00; int32_t y0; uint8_t unknown_08[12]; int32_t y1; uint8_t unknown_18[40]; int32_t mid; uint8_t unknown_44[8]; uint32_t kind; } SfFcFace;
    typedef struct SfFcGroup { int32_t count; SfFcFace *faces[16]; uint8_t unknown_44[40]; } SfFcGroup;
    typedef struct SfFcCollect { uint8_t unknown_000[36]; SfFcGroup groups[5]; uint8_t unknown_240[4]; int32_t vy; uint8_t unknown_248[12]; int32_t refY; } SfFcCollect;
    SfFcCollect *c = collect;
    SfFcFace *face = found;
    int32_t ref;
    int32_t mid;
    int32_t sum;
    int32_t lo;
    int32_t hi;

    ref = c->refY;
    sum = face->y0 + face->y1;
    if (sum >= 0) {
        mid = (sum >> 1) - ref;
    } else {
        mid = -(-sum >> 1) - ref;
    }
    if (face->y0 < face->y1) {
        lo = face->y0 - ref;
        hi = face->y1 - ref;
    } else {
        lo = face->y1 - ref;
        hi = face->y0 - ref;
    }
    if (face->kind >= 3 && ((c->vy >= 0 && hi >= 200 && lo <= c->vy + 224) || (hi >= c->vy + 200 && lo <= 224))) {
        if (c->groups[3].count >= 16) {
            return;
        }
        c->groups[3].faces[c->groups[3].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 2 && lo < 80) {
        if (lo <= 32 && hi >= -48) {
            if (c->groups[0].count >= 16) {
                return;
            }
            c->groups[0].faces[c->groups[0].count++] = face;
            face->mid = mid;
        }
        if (c->groups[1].count >= 16) {
            return;
        }
        c->groups[1].faces[c->groups[1].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 2 && hi >= 80 && lo <= 200) {
        if (c->groups[2].count >= 16) {
            return;
        }
        c->groups[2].faces[c->groups[2].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 3 && hi >= 224 && lo <= 416) {
        if (c->groups[4].count >= 16) {
            return;
        }
        c->groups[4].faces[c->groups[4].count++] = face;
        face->mid = mid;
    }
}
#endif


/* SF1 unit: egs_ports_b part 1 of 10 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* int32_t to int16_t stores mirror the original narrowing */
#endif

/* Retail MAIN engine routines shared with Syphon Filter 2/3 (main-b batch 8).
 * Bodies ported from the byte-exact SF2/SF3 reconstructions and re-verified
 * against SF1 retail. Function names come from the prototype SIPHON.MAP;
 * iFriendlySolveForYOn2dLine and iEGSFrameUpdateHierarchyAbove are static in
 * the SF1 map and carry the SF2/SF3 SYPHON.MAP names. */

int32_t iFriendlySolveForYOn2dLine(int32_t x1, int32_t y1, int32_t dx, int32_t dy, int32_t x)
{
    int32_t delta = x - x1;

    if (dx != 0) {
        return y1 + dy * delta / dx;
    }
    return 0;
}


/* SF1 unit: claude_mainb_r16 part 2 of 2 */
/* 0x8008A41C: retail form of the prototype friendly.c edge collector func_80088EE4; no MAP name.
 * FriendlyGobjCollectEdgesOnScratchpad forwards the object through the scratchpad stack switch. Snapshot its movement,
 * collect up to 32 distinct oriented edges, and classify five 0x6C-byte face groups.
 * Retail also clears the move flags and derives solidity from the object type and flags. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjCollectEdges(void *gobjv)
{
    typedef struct EmVertex {
        int16_t x, y, z, pad;
    } EmVertex;
    typedef struct EmFace {
        int32_t count;
        uint8_t *flags;
        int16_t *normalPtr;
        int16_t normal[3];
        int16_t pad;
        EmVertex *verts[4];
    } EmFace;
    typedef struct EmFakeFace {
        struct EmFakeFace *prev;
        struct EmFakeFace *next;
        EmFace face;
    } EmFakeFace;
    typedef struct EmFound {
        SfGteVector p0;
        SfGteVector p1;
        SfGteVector delta;
        SfGteVector normal;
        int32_t midY;
        int32_t facing;
        uint8_t left, right, pad4A[2];
        uint32_t kind;
        uint8_t pad50[8];
    } EmFound;
    typedef struct EmGroup {
        int32_t flagBit;
        int32_t leftBit;
        int32_t rightBit;
        int32_t facingMin, facingMax, distMin, distMax;
        int32_t unk1C, unk20;
        int32_t count;
        EmFound *faces[16];
        EmFound *best;
    } EmGroup;
    typedef struct EmCollect {
        EmGroup groups[5];
        uint8_t unk21C;
        uint8_t pad21D[3];
        SfGteVector pos;
        int32_t dir[3];
        uint8_t pad23C[4];
        int32_t vel[3];
        uint8_t pad24C[4];
        SfGteVector ref;
        SfGteVector head;
        SfGteVector chest;
        EmFound found[32];
        int32_t foundCount;
    } EmCollect;
    typedef struct EmAnim {
        uint8_t pad00[12];
        SfGteMatrix *frame;
        uint8_t pad10[8];
        SfGteMatrix **frames;
        uint8_t pad1C[12];
        EmFakeFace *faceList;
    } EmAnim;
    typedef struct EmMove {
        SfGteVector pos;
        uint8_t pad010[0x50];
        SfGteVector unk60;
        SfGteVector unk70;
        uint8_t pad080[0x114];
        uint32_t flags194;
    } EmMove;
    typedef struct EmType {
        uint32_t flags;
        uint8_t pad04[4];
        uint8_t kind;
    } EmType;
    typedef struct EmGobj {
        uint8_t pad00[8];
        EmAnim *anim;
        EmMove *move;
        EmType *type;
    } EmGobj;
    extern EmCollect SfFriendlyEdges_8010D038;
    extern int32_t FriendlyGobjGetReferenceY(EmGobj *gobj, uint8_t useMove);
    extern void FriendlyAddEdgeInHeightRange(EmGobj *gobj, EmCollect *c, EmFound *found, uint8_t flag);
    extern void FriendlyGobjAddEdgeWalls(EmGobj *gobj, EmCollect *c, uint8_t flag);
#define EM_CLEAR(bit)                                \
    if (bit) {                                       \
        gobj->move->flags194 &= ~(1 << (bit));       \
    }
#define EM_WHOLE(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
    EmGobj *gobj = gobjv;
    EmCollect *c = &SfFriendlyEdges_8010D038;
    EmFakeFace *f;
    EmFace *cf;
    EmFound *found;
    EmVertex **verts;
    SfGteVector normal;
    SfGteVector v;
    uint8_t *edgeFlags;
    uint8_t flags;
    uint8_t solid;
    int32_t n, i, j, k;

    c->unk21C = 0;
    c->foundCount = 0;
    EM_CLEAR(c->groups[0].flagBit);
    EM_CLEAR(c->groups[0].rightBit);
    EM_CLEAR(c->groups[0].leftBit);
    EM_CLEAR(c->groups[1].flagBit);
    EM_CLEAR(c->groups[1].rightBit);
    EM_CLEAR(c->groups[1].leftBit);
    EM_CLEAR(c->groups[2].flagBit);
    EM_CLEAR(c->groups[2].rightBit);
    EM_CLEAR(c->groups[2].leftBit);
    EM_CLEAR(c->groups[3].flagBit);
    EM_CLEAR(c->groups[3].rightBit);
    EM_CLEAR(c->groups[3].leftBit);
    EM_CLEAR(c->groups[4].flagBit);
    EM_CLEAR(c->groups[4].rightBit);
    EM_CLEAR(c->groups[4].leftBit);
    c->pos = gobj->move->pos;
    c->head.vx = gobj->anim->frames[8]->t[0];
    c->head.vy = gobj->anim->frames[8]->t[1];
    c->head.vz = gobj->anim->frames[8]->t[2];
    c->head.vy = -c->head.vy;
    c->chest.vx = gobj->anim->frames[2]->t[0];
    c->chest.vy = gobj->anim->frames[2]->t[1];
    c->chest.vz = gobj->anim->frames[2]->t[2];
    c->chest.vy = -c->chest.vy;
    c->ref = c->pos;
    c->ref.vy = FriendlyGobjGetReferenceY(gobj, 0);
    c->dir[0] = gobj->anim->frame->m[0][2];
    c->dir[1] = gobj->anim->frame->m[1][2];
    c->dir[2] = gobj->anim->frame->m[2][2];
    c->dir[1] = -c->dir[1];
    c->vel[0] = gobj->move->unk60.vx + gobj->move->unk70.vx;
    c->vel[1] = gobj->move->unk60.vy + gobj->move->unk70.vy;
    c->vel[2] = gobj->move->unk60.vz + gobj->move->unk70.vz;
    c->vel[0] = EM_WHOLE(c->vel[0]);
    c->vel[1] = EM_WHOLE(c->vel[1]);
    c->vel[2] = EM_WHOLE(c->vel[2]);
    for (f = gobj->anim->faceList; f != NULL; f = f->next) {
        flags = *f->face.flags;
        cf = &f->face;
        if (flags == 0) {
            continue;
        }
        if (f->face.count == 4) {
            edgeFlags = f->face.flags - 1;
        } else {
            edgeFlags = f->face.flags - 12;
        }
        if (*edgeFlags & 8) {
            continue;
        }
        n = cf->count;
        normal.vx = cf->normalPtr[0];
        normal.vy = cf->normalPtr[1];
        normal.vz = cf->normalPtr[2];
        verts = cf->verts;
        for (i = 0; i < n; i++) {
            if (!((flags >> (i * 2)) & 3)) {
                continue;
            }
            if (c->foundCount >= 32) {
                return;
            }
            found = &c->found[c->foundCount];
            k = i + 1;
            if (k == n) {
                k = 0;
            }
            if (normal.vy > 0x800) {
                found->p0.vx = verts[i]->x;
                found->p0.vy = verts[i]->y;
                found->p0.vz = verts[i]->z;
                found->p1.vx = verts[k]->x;
                found->p1.vy = verts[k]->y;
                found->p1.vz = verts[k]->z;
            } else {
                found->p0.vx = verts[k]->x;
                found->p0.vy = verts[k]->y;
                found->p0.vz = verts[k]->z;
                found->p1.vx = verts[i]->x;
                found->p1.vy = verts[i]->y;
                found->p1.vz = verts[i]->z;
            }
            found->delta.vx = found->p1.vx - found->p0.vx;
            found->delta.vy = found->p1.vy - found->p0.vy;
            found->delta.vz = found->p1.vz - found->p0.vz;
            for (j = 0; j < c->foundCount; j++) {
                if (c->found[j].p0.vx == found->p0.vx && c->found[j].p0.vy == found->p0.vy &&
                    c->found[j].p0.vz == found->p0.vz && c->found[j].p1.vx == found->p1.vx &&
                    c->found[j].p1.vy == found->p1.vy && c->found[j].p1.vz == found->p1.vz) {
                    break;
                }
            }
            if (j < c->foundCount) {
                continue;
            }
            v.vx = -found->delta.vz;
            v.vy = 0;
            v.vz = found->delta.vx;
            GTEMath_VectorNormal((uint32_t)&v, (uint32_t)&found->normal);
            found->kind = (flags >> (i * 2)) & 3;
            c->foundCount++;
        }
    }
    solid = 0;
    if (gobj->type->kind == 4 || (gobj->type->flags & 0x1000) || gobj->type->kind == 10 ||
        (gobj->type->flags & 0x8000) || gobj->type->kind == 12) {
        solid = 1;
    }
    c->groups[0].count = 0;
    for (i = 0; i < c->foundCount; i++) {
        FriendlyAddEdgeInHeightRange(gobj, c, &c->found[i], solid);
    }
    FriendlyGobjAddEdgeWalls(gobj, c, solid);
#undef EM_CLEAR
#undef EM_WHOLE
}
#endif

/* US 0x80089684, friendly edge selection (Claude ef6). All four wrappers
 * dispatch for side effects in FriendlyGobjPrepareEdgeGroup; no result is consumed.
 * FORCED: shaping_local. The per-item threshold update is dead, but removing
 * it adds a word. The dot helpers use addressable outputs, and the second
 * pass reuses its probe for the selected segment's endpoints. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjSelectGroupEdge(SfEfGobj *gobj, SfEfCollect *c, SfEfGroup *g)
{
    typedef SfEfVec Vec;
    typedef SfEfEdge Edge;
    extern Vec SfFriendlyScratch_8010DDBC;
    extern void CollisionGobjPlaneContactTest(void *gobj, int32_t probe, int32_t height, void *offset, void *pos, void *dir,
                             uint8_t *left, uint8_t *right, void *push);
    SfEfLine edge;
    int32_t facing;
    int32_t dist;
    uint8_t hit;
    uint8_t left, right;
    int32_t index = 0;
    Edge *best;
    Edge *e;
    Edge *it;
    uint32_t pass;
#define DROP()                                                                \
    {                                                                         \
        Edge *t = g->items[index];                                            \
        g->items[index] = g->items[g->count - 1];                             \
        g->items[g->count - 1] = t;                                           \
        g->count--;                                                           \
    }
#define SOLVE(u, v, t) iFriendlySolveForYOn2dLine(best->a.u, best->a.v, best->dir.u, best->dir.v, t)

    best = 0;
    for (; index < g->count;) {
        e = g->items[index];
        sfEfDotWhole(&c->dir, &e->normal, &facing);
        if (facing < g->dotMin || facing > g->dotMax) {
            DROP();
            continue;
        }
        e->dot = facing;
        edge.start = e->a;
        edge.dir = e->normal;
        dist = sfEfPlaneDist(&c->pos, &edge.start, &edge.dir);
        if (dist < g->distMin || dist > g->distMax) {
            DROP();
            continue;
        }
        index++;
    }
    {
        SfEfLine probe;

        for (pass = 0; !best && pass < 2; pass++) {
            for (index = 0; index < g->count; index++) {
                int32_t threshold = 0x7fffffff;

                e = g->items[index];
                edge.start = e->a;
                edge.dir = e->dir;
                if (!pass) {
                    probe.start = c->pos;
                    probe.dir = e->normal;
                    sfEfSegment(&probe, &edge, &hit, 0);
                } else {
                    Vec offset;

                    offset.x = e->normal.z;
                    offset.y = 0;
                    offset.z = -e->normal.x;
                    offset.x = EGSMathFIXMul(offset.x, 40);
                    offset.y = EGSMathFIXMul(offset.y, 40);
                    offset.z = EGSMathFIXMul(offset.z, 40);
                    probe.start.x = c->pos.x - offset.x;
                    probe.start.y = c->pos.y - offset.y;
                    probe.start.z = c->pos.z - offset.z;
                    probe.dir = e->normal;
                    sfEfSegment(&probe, &edge, &hit, 0);
                    if (!hit) {
                        probe.start.x = c->pos.x + offset.x;
                        probe.start.y = c->pos.y + offset.y;
                        probe.start.z = c->pos.z + offset.z;
                        sfEfSegment(&probe, &edge, &hit, 0);
                    }
                }
                if (hit && (!best || e->dot < threshold)) {
                    best = e;
                    threshold = e->dot;
                }
            }
        }
        gobj->move->flags194 &= ~(1 << g->flagBit);
        gobj->move->flags194 &= ~(1 << g->leftBit);
        gobj->move->flags194 &= ~(1 << g->rightBit);
        g->best = best;
        if (best) {
            Vec size;
            int32_t low, high;

            size.x = abs(best->dir.x);
            size.y = abs(best->dir.y);
            size.z = abs(best->dir.z);
            low = 0x7fffffff;
            high = -0x7fffffff;
            for (it = best->head; it; it = it->next) {
                int32_t a, b;

                if (size.x > size.z) {
                    a = it->a.x;
                    b = it->b.x;
                } else {
                    a = it->a.z;
                    b = it->b.z;
                }
                if (a < low)
                    low = a;
                if (b < low)
                    low = b;
                if (a > high)
                    high = a;
                if (b > high)
                    high = b;
            }
            if (size.x > size.z) {
                if (best->dir.x < 0)
                    sfEfSwap(&low, &high);
                probe.start.x = low;
                probe.start.y = SOLVE(x, y, low);
                probe.start.z = SOLVE(x, z, low);
                probe.dir.x = high;
                probe.dir.y = SOLVE(x, y, high);
                probe.dir.z = SOLVE(x, z, high);
            } else {
                if (best->dir.z < 0)
                    sfEfSwap(&low, &high);
                probe.start.x = SOLVE(z, x, low);
                probe.start.y = SOLVE(z, y, low);
                probe.start.z = low;
                probe.dir.x = SOLVE(z, x, high);
                probe.dir.y = SOLVE(z, y, high);
                probe.dir.z = high;
            }
            best->a = probe.start;
            best->b = probe.dir;
            best->dir.x = probe.dir.x - probe.start.x;
            best->dir.y = probe.dir.y - probe.start.y;
            best->dir.z = probe.dir.z - probe.start.z;
            gobj->move->flags194 |= 1 << g->flagBit;
            CollisionGobjPlaneContactTest(gobj, g->probe, (gobj->type->flags & 2) ? 24 : 12, &SfFriendlyScratch_8010DDBC, &best->a, &best->dir,
                         &left, &right, 0);
            if (left) {
                best->left = 0;
            } else {
                best->left = 1;
                gobj->move->flags194 |= 1 << g->leftBit;
            }
            if (right) {
                best->right = 0;
            } else {
                best->right = 1;
                gobj->move->flags194 |= 1 << g->rightBit;
            }
        }
    }
#undef DROP
#undef SOLVE
}
#endif

/* SF1 unit: demo_map_matches part 214 of 270 */
/* Retail 0x8008A0AC, 624 bytes. Builds four-vertex collision walls
 * from collected edges, offsetting each endpoint eight fixed-point units
 * along its normal. Retail selects a 384- or 64-unit wall height from the
 * third argument. Corresponds to prototype friendly.c's unnamed 0x80088BAC
 * helper, whose height is always 64. The collector's retail count and face
 * array are at +36/+40. The 84-byte polygon follows the prototype access
 * layout, including its unknown final word; no independent Data credit.
 * Original helper and local field names remain unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjAddEdgeWalls(void *object, void *collector, uint8_t high)
{
    typedef struct SfEdgeFace { SfTransformVector4 a, b, unknown20, normal; } SfEdgeFace;
    typedef struct SfEdgeCollector { uint8_t pad00[36]; int32_t count; SfEdgeFace *faces[16]; } SfEdgeCollector;
    typedef struct SfEdgePolygon { int32_t count; SfTransformVector4 vertices[4]; int32_t nx, ny, nz, unknown50; } SfEdgePolygon;
    extern uint8_t JoystickGobjShouldCollideWithEdges(void *object);
    extern void CollisionGobjAddFakeFace(uint8_t *, uint8_t *, uint8_t);
    SfEdgePolygon polygon;
    SfTransformVector4 a, b, normal, offset;
    SfEdgeFace **edges;
    int32_t i, count;

    if (JoystickGobjShouldCollideWithEdges(object)) {
        count = ((SfEdgeCollector *)collector)->count;
        polygon.count = 4;
        edges = ((SfEdgeCollector *)collector)->faces;
        for (i = 0; i < count; i++) {
            a = edges[i]->a;
            b = edges[i]->b;
            normal = edges[i]->normal;
            offset.x = EGSMathFIXMul(normal.x, 8);
            offset.y = EGSMathFIXMul(normal.y, 8);
            offset.z = EGSMathFIXMul(normal.z, 8);
            a.x += offset.x;
            a.y += offset.y;
            a.z += offset.z;
            b.x += offset.x;
            b.y += offset.y;
            b.z += offset.z;
            polygon.vertices[0] = b;
            polygon.vertices[1] = a;
            polygon.vertices[2] = a;
            polygon.vertices[3] = b;
            polygon.vertices[2].y += high ? 384 : 64;
            polygon.vertices[3].y += high ? 384 : 64;
            polygon.nx = -normal.x;
            polygon.ny = -normal.y;
            polygon.nz = -normal.z;
            CollisionGobjAddFakeFace(object, (uint8_t *)&polygon, 0);
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 72 of 270 */
/* 0x8008A31C: FriendlyGobjFilterAndSelectGroup0 (authored name; counterpart unnamed in both MAPs). Moves items whose state word (+76) is below 2 to the end of the list and shrinks its count, then calls FriendlyGobjSelectGroupEdge with the list as both list and target. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjFilterAndSelectGroup0(void *object, void *arg)
{
    SfEfGroup *list = arg;
    SfEfEdge *item;
    int32_t i;

    for (i = 0; i < list->count; i++) {
        item = list->items[i];
        if (item->kind < 2) {
            list->items[i] = list->items[list->count - 1];
            list->items[list->count - 1] = item;
            list->count--;
        }
    }
    FriendlyGobjSelectGroupEdge(object, (SfEfCollect *)list, list);
}
#endif


/* SF1 unit: egs_misc_b part 12 of 28 */
void nullsub_9(void)
{
}

void nullsub_10(void)
{
}

#ifdef SF_PS1_MATCHING
void FriendlyGobjSelectEdgeGroup2(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    FriendlyGobjSelectGroupEdge(object, c, &c->groups[2]);
}
#endif

#ifdef SF_PS1_MATCHING
void FriendlyGobjSelectEdgeGroup3(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    FriendlyGobjSelectGroupEdge(object, c, &c->groups[3]);
}
#endif

#ifdef SF_PS1_MATCHING
void FriendlyGobjSelectEdgeGroup4(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    FriendlyGobjSelectGroupEdge(object, c, &c->groups[4]);
}
#endif


/* SF1 unit: demo_map_matches part 243 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x8008B164: queries the found edge and optionally copies its vectors. */
uint8_t FriendlyGobjGetFoundEdge(void *object, int32_t edge, uint8_t take)
{
    typedef struct {
        int32_t components[4];
    } SfEdgeVector;
    typedef struct {
        SfEdgeVector position, unused_10, normal, direction;
    } SfFoundEdge;
    typedef struct {
        uint8_t pad00[104];
        SfFoundEdge *found;
    } SfEdgeSlot;
    typedef struct {
        uint8_t pad00[124];
        SfEdgeVector position, normal, direction;
    } SfEdgeOutput;
    typedef struct {
        uint8_t pad00[404];
        uint32_t edges;
        SfEdgeOutput *output;
    } SfEdgeMovement;
    extern SfEdgeSlot SfFriendlyEdges_8010D038[];
    extern void FriendlyGobjPrepareEdgeGroup(void *object, int32_t edge);
#define SF_EDGE_MOVEMENT (*(SfEdgeMovement **)((uint8_t *)object + 12))
    SfFoundEdge *found = 0;
    int32_t mode = 0;
    SfEdgeSlot *slots = SfFriendlyEdges_8010D038;
    SfEdgeMovement *movement;
    SfEdgeOutput *output;

    if (edge == 15) {
        mode = 1;
        edge = 6;
    } else if (edge == 14) {
        mode = 2;
        edge = 6;
    } else if (edge == 6) {
        mode = 3;
    }
    FriendlyGobjPrepareEdgeGroup(object, edge);
    /* The retail caller contract requires a live object and movement state here. */
    movement = SF_EDGE_MOVEMENT;
    if (!(movement->edges & (1U << edge)))
        goto no_edge;
    if (!object)
        goto no_edge;
    if (movement) {
        if (!movement->output)
            goto no_edge;
        output = movement->output;

        switch (edge) {
        case 3:
            found = slots[0].found;
            break;
        case 4:
            found = slots[1].found;
            break;
        case 5:
            found = slots[2].found;
            break;
        case 6:
            if ((mode == 1 && (SF_EDGE_MOVEMENT->edges & 0x8000)) ||
                (mode == 2 && (SF_EDGE_MOVEMENT->edges & 0x4000)) || mode == 3)
                found = slots[3].found;
            break;
        case 7:
            found = slots[4].found;
            break;
        }
        if (!found)
            goto no_edge;
        if (!take)
            return 1;
        output->position = found->position;
        output->normal = found->normal;
        output->direction = found->direction;
        return 1;
    }
no_edge:
    return 0;
#undef SF_EDGE_MOVEMENT
}
#endif


/* SF1 unit: egs_misc_b part 13 of 28 */
void FriendlyGobjCollectGameObjectBoxFaces(void *object)
{
    FriendlyGobjRunCollideLoopOnScratchpad(object);
}

void FriendlyGobjNegateFaceListYs(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_80087FE4((int32_t)(uintptr_t)object, 0);
    SF_SPAD_STACK_LEAVE_WAIT();
}

void FriendlyGobjUnNegateFaceListYs(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_80087FE4((int32_t)(uintptr_t)object, 1);
    SF_SPAD_STACK_LEAVE_WAIT();
}

void FriendlyGobjCollectEdgesOnScratchpad(void *object)
{
    SF_SPAD_STACK_ENTER();
    FriendlyGobjCollectEdges(object);
    SF_SPAD_STACK_LEAVE_WAIT();
}


/* SF1 unit: egs_misc_b part 23 of 28 */
void FriendlyGobjQueryAndSnapToFloor(void *gobj)
{
    FriendlyGobjQueryHotBoxes(gobj);
    SF_SPAD_CALL1(FriendlyGobjSnapToFloor, gobj);
    SF_SPAD_CALL1(nullsub_10, gobj);
    SF_SPAD_CALL0_WAIT(sub_80087E64);
}


/* SF1 unit: egs_misc_b part 27 of 28 */
/* FriendlyPreparePlayerAndCameraFaceListsBeforeUse / FriendlyRevertPlayerAndCameraFaceListsAfterUse (SIPHON.MAP):
 * negate (prepare) or restore (revert) the Y of the player's face lists and of the camera animation's model
 * (gCameraAnim, when its model word is set) around friendly collision use; prepare optionally also collects the
 * player's box faces (FriendlyGobjCollectGameObjectBoxFaces, SIPHON.MAP name by layout). */
void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect)
{
    if (gObjPlayer != 0) {
        FriendlyGobjNegateFaceListYs(gObjPlayer);
        if (collect)
            FriendlyGobjCollectGameObjectBoxFaces(gObjPlayer);
    }
    sfFriendlyCameraFaceLists(&gCameraAnim, FriendlyGobjNegateFaceListYs);
}

void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    if (gObjPlayer != 0)
        FriendlyGobjUnNegateFaceListYs(gObjPlayer);
    sfFriendlyCameraFaceLists(&gCameraAnim, FriendlyGobjUnNegateFaceListYs);
}


/* SF1 unit: claude_main_r1 part 29 of 29 */
/* 0x8008B5BC: UseMsgGetItemText (retail inventory name). Returns the use message of an item; for items 18 and 19 formats it with the plural suffix by the gWeaponInfo[19]/[20] count byte into the shared buffer SfData_80121718. Match-main round 3 (kept in this unit, where gWeaponInfo has no host array bound), reconstructed from the US retail executable. */
char *UseMsgGetItemText(int16_t item)
{
    typedef struct SfAmInfo {
        uint8_t pad00[10];
        uint8_t count;
        uint8_t pad0b[21];
    } SfAmInfo;
#ifdef SF_PS1_MATCHING
    extern SfAmInfo sfAmInfo[] __asm__("gWeaponInfo");
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_AM_INFO sfAmInfo
#define SF_AM_COUNT(k) SF_AM_INFO[k].count
#define SF_AM_SPRINTF(o, f, a, b) sprintf(o, f, a, b)
#else
    extern uint8_t gWeaponInfo[];
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_AM_INFO ((SfAmInfo *)(void *)gWeaponInfo)
#define SF_AM_COUNT(k) SF_AM_INFO[k].count
#define SF_AM_SPRINTF(o, f, a, b) sf_host_sprintf6(o, f, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern char *gUseMsgs[];
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    char *msg = gUseMsgs[item];

    if (item == 18) {
        SF_AM_SPRINTF(SfData_80121718, SfWord_80116164, msg, SF_AM_COUNT(19) != 1 ? SfPluralSuffix : SfEmptyString);
        msg = SfData_80121718;
    } else if (item == 19) {
        SF_AM_SPRINTF(SfData_80121718, SfWord_80116164, msg, SF_AM_COUNT(20) != 1 ? SfPluralSuffix : SfEmptyString);
        msg = SfData_80121718;
    }
    return msg;
#undef SF_AM_INFO
#undef SF_AM_COUNT
#undef SF_AM_SPRINTF
}

/* SF1 unit: demo_map_matches part 76 of 270 */
/* 0x8008B668: sub_8008B668 (authored name; counterpart unnamed in both MAPs). Formats the first weapon-name table entry into the shared buffer SfData_80121718 and returns the empty string, the ' shell' or ' bullet' suffix pointer, or the formatted buffer for item 20, by the two flag bytes. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
char *sub_8008B668(int16_t id, uint8_t named, uint8_t shell)
{
    extern int sprintf(char *buffer, const char *format, ...);
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    extern char SfData_8011637C[];
    extern char *SfWord_8010DE68[];
    extern char *SfWord_8011617C;
    extern char *SfWord_80116188;
    extern char SfEmptyString[];
    char *s;

    sprintf(SfData_80121718, SfWord_80116164, SfData_8011637C, SfWord_8010DE68[0]);
    if (named) {
        if (shell) {
            if (id != 20)
                s = SfWord_8011617C;
            else
                s = SfData_80121718;
        } else {
            s = SfWord_80116188;
        }
    } else {
        s = SfEmptyString;
    }
    return s;
}
#endif


