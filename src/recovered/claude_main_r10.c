/* Claude match-main round 10 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800E2814: EGSGeometry_GetBoundingBox (prototype SIPHON.MAP name, egsgeom.c; inventory entry). Axis-aligned bounding box of n VECTOR points: returns 1 for a null point list, a non-positive count or a null result; otherwise starts min and max at the first point, widens them with every further point and copies the box out (min then max), returning 0. Retail writes the minimum as point <= min ? point : min and the maximum as point < max ? max : point (the operand order gcc keeps). The parameters follow the existing main_b.h prototype (count passed as void *, box as int32_t *), read through casts. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometry_GetBoundingBox(void *points, void *count, int32_t *result)
{
    typedef struct SfBbVec { int32_t vx, vy, vz, pad; } SfBbVec;
    typedef struct SfBbBox { SfBbVec min, max; } SfBbBox;
    SfBbBox box;
    int32_t i;
#define pts ((SfBbVec *)points)
#define out ((SfBbBox *)result)
#define n ((int32_t)(uintptr_t)count)

    if (pts == 0 || n <= 0 || out == 0) {
        return 1;
    }
    box.min = *pts;
    box.max = *pts;
    for (i = 1; i < n; i++) {
        box.min.vx = pts[i].vx <= box.min.vx ? pts[i].vx : box.min.vx;
        box.min.vy = pts[i].vy <= box.min.vy ? pts[i].vy : box.min.vy;
        box.min.vz = pts[i].vz <= box.min.vz ? pts[i].vz : box.min.vz;
        box.max.vx = pts[i].vx < box.max.vx ? box.max.vx : pts[i].vx;
        box.max.vy = pts[i].vy < box.max.vy ? box.max.vy : pts[i].vy;
        box.max.vz = pts[i].vz < box.max.vz ? box.max.vz : pts[i].vz;
    }
    *out = box;
    return 0;
#undef pts
#undef out
#undef n
}
#endif
