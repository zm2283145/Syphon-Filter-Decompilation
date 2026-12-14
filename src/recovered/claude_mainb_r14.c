/* Claude SF1 matcher B round 14 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started from
   its MrSapps/UnfilteredSyphon prototype counterpart where one exists. */
#include "sf/recovered.h"

/* 0x800E1C18: sub_800E1C18 (prototype SIPHON.MAP name EGSGeometryINT_PlaneGetY; UnfilteredSyphon egsgeom.c). Height of the plane given by an origin and two edge vectors at the XZ position of a point (Cramer's rule): det = ax*bz - az*bx; returns 7 and the point's own y when det is 0, else y = oy + (ay*u + by*v) / det and returns 0. Plain C, the prototype body as written, with the vectors typed as SfFixVector3 (x, y, z). --expand-div for the checked division. Previously HELD (2026-12-06) as a sealed closure, not for any steering construct. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_800E1C18(SfFixVector3 *origin, SfFixVector3 *e0, SfFixVector3 *e1, SfFixVector3 *p, int32_t *y)
{
    int32_t ox = origin->x, oy = origin->y, oz = origin->z;
    int32_t ax = e0->x, ay = e0->y, az = e0->z;
    int32_t bx = e1->x, by = e1->y, bz = e1->z;
    int32_t px = p->x, pz = p->z;
    int32_t det = ax * bz - az * bx;
    int32_t u, v;

    if (det == 0) {
        *y = p->y;
        return 7;
    }
    u = -bx * (pz - oz) + bz * (px - ox);
    v = ax * (pz - oz) - az * (px - ox);
    *y = oy + (ay * u + by * v) / det;
    return 0;
}
#endif
