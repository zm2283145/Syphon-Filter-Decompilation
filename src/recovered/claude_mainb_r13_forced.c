/* Claude SF1 matcher B round 13 (2026-12-13): FORCED MAIN matches (see each comment and the row's forced_match). Reconstructed
   from US retail SCUS_942.40. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x800950C4: sub_800950C4 (authored name; called by sub_80096A30 when byte 56 stays set). Motion segment setup for an object state: when the limit reaches the duration, start/end points along the shape's direction (EGSMathFIXMul by duration - elapsed + offset and by duration) and their difference; otherwise the per-tick motion (EGSMathFIXDiv of motion by duration) scaled by elapsed - offset, start = step - motion, end = start, difference zero. offset = state->offset * 4096. The state is viewed through a block-scope struct #define over the byte pointer parameter (borderline, same convention as earlier MAIN rows). FORCED (shaping_local, 2 locals): the first FIXDiv result is held in a temporary and motion[1] is loaded before the scaled.x store, so the store fills the second FIXDiv call's delay slot like retail. Natural best 117/120 words (match-main r10c19, only that store slot differs). PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_800950C4(uint8_t *object)
{
    typedef struct {
        int32_t x, y, z, w;
    } MotionVector;
    typedef struct {
        uint8_t reserved[8];
        int16_t *direction;
    } MotionShape;
    typedef struct {
        uint8_t reserved[16];
        int32_t offset;
        int32_t motion[3];
        uint8_t reserved20[4];
        MotionShape *shape;
        uint8_t reserved28[12];
        int32_t limit;
        uint8_t reserved38[4];
        int32_t elapsed;
        int32_t duration;
        uint8_t reserved44[16];
        MotionVector start;
        MotionVector end;
        int32_t difference[3];
    } MotionState;
#define state ((MotionState *)object)
    MotionVector direction;
    MotionVector step;
    MotionVector scaled;
    int32_t offset = state->offset * 4096;
    int32_t duration = state->duration;
    int32_t elapsed = state->elapsed;
    int16_t *shapeDirection = state->shape->direction;

    if (state->limit >= duration) {
        int32_t time;

        time = duration - elapsed + offset;
        direction.x = shapeDirection[0];
        direction.y = shapeDirection[1];
        direction.z = shapeDirection[2];
        state->start.x = EGSMathFIXMul(direction.x, time);
        state->start.y = EGSMathFIXMul(direction.y, time);
        state->start.z = EGSMathFIXMul(direction.z, time);
        state->end.x = EGSMathFIXMul(direction.x, duration);
        state->end.y = EGSMathFIXMul(direction.y, duration);
        state->end.z = EGSMathFIXMul(direction.z, duration);
        state->difference[0] = state->start.x - state->end.x;
        state->difference[1] = state->start.y - state->end.y;
        state->difference[2] = state->start.z - state->end.z;
    } else {
        /* FORCED: shaping_local x, m1 - the first FIXDiv result is held in a temporary and motion[1] is loaded before the scaled.x
         * store, so the store lands in the second FIXDiv call's delay slot like retail (natural form: 117/120 words). */
        int32_t x = EGSMathFIXDiv(state->motion[0], duration);
        int32_t m1 = state->motion[1];

        scaled.x = x;
        scaled.y = EGSMathFIXDiv(m1, duration);
        scaled.z = EGSMathFIXDiv(state->motion[2], duration);
        step.x = EGSMathFIXMul(scaled.x, elapsed - offset);
        step.y = EGSMathFIXMul(scaled.y, elapsed - offset);
        step.z = EGSMathFIXMul(scaled.z, elapsed - offset);
        state->start.x = step.x - state->motion[0];
        state->start.y = step.y - state->motion[1];
        state->start.z = step.z - state->motion[2];
        state->end = state->start;
        state->difference[0] = 0;
        state->difference[1] = 0;
        state->difference[2] = 0;
    }
}
#endif

/* 0x800E1E64: EGSGeometryINT_PointProjectOnFacePlaneAlongY (SIPHON.MAP name; prototype egsgeom.c). Projects a point onto a triangle face's plane along Y: edge vectors from vertex 1, the 2x2 determinant n.vx and the two cross terms, then *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx and *ok = 1 when n.vx != 0, else *ok = 0; returns 0. FORCED (duplicate_alias + shaping_local, 3 constructs, as in the prototype reconstruction): n.vx and n.vz are written through an int32_t view of n and n.vy through a pointer local, so the scheduler keeps retail's store order and registers. Natural best 63/104 words. Note: the sibling 0x800E1C18 is HELD by the owner for an aliased store; this row is delivered FORCED and flags the same family for the owner's decision. Point and face are block-scope struct views through #defines over the parameters (borderline, MAIN convention). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int EGSGeometryINT_PointProjectOnFacePlaneAlongY(void *point, void *face_view, uint8_t *ok, int32_t *y)
{
    typedef struct { int32_t vx, vy, vz, pad; } GeoVector;
    typedef struct { int32_t type; GeoVector v[3]; } GeoFace;
#define p ((GeoVector *)point)
#define face ((GeoFace *)face_view)
    GeoVector o;
    GeoVector e0;
    GeoVector e1;
    GeoVector n;
    uint8_t hit;

    o = face->v[1];
    e0.vx = face->v[2].vx - face->v[1].vx;
    e0.vy = face->v[2].vy - face->v[1].vy;
    e0.vz = face->v[2].vz - face->v[1].vz;
    e1.vx = face->v[0].vx - face->v[1].vx;
    e1.vy = face->v[0].vy - face->v[1].vy;
    e1.vz = face->v[0].vz - face->v[1].vz;
    /* FORCED: duplicate_alias - n.vx and n.vz are written through an int32_t view of n, and shaping_local q - n.vy is written through
     * a pointer local (a plain, not in-struct store), so sched keeps retail's store order and registers. Natural form (n.vx/n.vy/n.vz =): 63/104 words. */
    ((int32_t *)&n)[0] = e1.vx * e0.vz - e1.vz * e0.vx;
    {
        int32_t *q = &n.vy;

        *q = (p->vz - o.vz) * e1.vx - (p->vx - o.vx) * e1.vz;
    }
    ((int32_t *)&n)[2] = (p->vx - o.vx) * e0.vz - (p->vz - o.vz) * e0.vx;
    if (n.vx != 0) {
        *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx;
        hit = 1;
    } else {
        hit = 0;
    }
    *ok = hit;
    return 0;
#undef p
#undef face
}
#endif

/* 0x800E2004: EGSGeometryINT_PointProjectOnPlaneAlongY (SIPHON.MAP name; prototype egsgeom.c). Projects a point onto a plane (point + normal) along Y: picks the dominant normal axis (|n| max) to build two in-plane edge vectors, the 2x2 determinant n.vx and the two cross terms, then *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx and *ok = 1 when n.vx != 0, else *ok = 0; returns 0. FORCED (duplicate_alias + shaping_local, 3 constructs, as in the prototype reconstruction): n.vx and n.vz are written through an int32_t view of n and n.vy through a pointer local, so the scheduler keeps retail's store order and registers. Natural best 115/156 words. Note: the sibling 0x800E1C18 is HELD by the owner for an aliased store; this row is delivered FORCED and flags the same family for the owner's decision. Point and face are block-scope struct views through #defines over the parameters (borderline, MAIN convention). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int EGSGeometryINT_PointProjectOnPlaneAlongY(void *point, void *plane_view, uint8_t *ok, int32_t *y)
{
    typedef struct { int32_t vx, vy, vz, pad; } GeoVector;
    typedef struct { GeoVector point; GeoVector normal; } GeoPlane;
#define p ((GeoVector *)point)
#define plane ((GeoPlane *)plane_view)
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    GeoVector o;
    GeoVector e0;
    GeoVector e1;
    GeoVector n;
    int32_t ax, ay, az, max;
    uint8_t hit;

    o = plane->point;
    n = plane->normal;
    ax = ABS(n.vx);
    ay = ABS(n.vy);
    az = ABS(n.vz);
    max = MAX(ax, MAX(ay, az));
    if (max == ax) {
        e0.vz = 0;
        e1.vy = 0;
        e0.vx = -n.vy;
        e0.vy = n.vx;
        e1.vx = -n.vz;
        e1.vz = n.vx;
    } else if (max == ay) {
        e0.vx = 0;
        e1.vz = 0;
        e0.vy = -n.vz;
        e0.vz = n.vy;
        e1.vx = n.vy;
        e1.vy = -n.vx;
    } else {
        e0.vy = 0;
        e1.vx = 0;
        e0.vx = n.vz;
        e0.vz = -n.vx;
        e1.vy = n.vz;
        e1.vz = -n.vy;
    }
    /* FORCED: duplicate_alias - n.vx and n.vz are written through an int32_t view of n, and shaping_local q - n.vy is written through
     * a pointer local (a plain, not in-struct store), so sched keeps retail's store order and registers. Natural form (n.vx/n.vy/n.vz =): 115/156 words. */
    ((int32_t *)&n)[0] = e1.vx * e0.vz - e1.vz * e0.vx;
    {
        int32_t *q = &n.vy;

        *q = (p->vz - o.vz) * e1.vx - (p->vx - o.vx) * e1.vz;
    }
    ((int32_t *)&n)[2] = (p->vx - o.vx) * e0.vz - (p->vz - o.vz) * e0.vx;
    if (n.vx != 0) {
        *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx;
        hit = 1;
    } else {
        hit = 0;
    }
    *ok = hit;
    return 0;
#undef p
#undef plane
#undef ABS
#undef MAX
}
#endif
