/* Claude SF1 matcher B round 15 (2026-12-13): FORCED MAIN matches (forced_match rows; every steering construct is marked FORCED).
   Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80095464: sub_80095464 (retail-only, no prototype MAP name; next to the shadow code). Point-in-face test: projects the face onto the plane of the dominant axis of its normal (largest of abs(normal) via MAX), takes the point's two other coordinates in whole units (rounded toward zero; the leading one negated when the normal points the positive way, with the edge differences flipped to keep the winding) and the vertex offsets from vertex 0, then returns sub_800952A4(probe, projected, margin). Written fresh from the retail disassembly (Copilot draft round193-polygon-projection.c scored 4/354): abs() is the libc builtin (gcc expand_abs gives retail's move/negu pattern), MAX/WHOLE/REVERSE are block-local macros. FORCED (shaping_local, 1 construct): an unused 8-byte local only gives retail's 128-byte frame; natural form 350/354 words (frame 120). PS1-only. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80095464(int32_t *point, void *faceArg, int32_t margin)
{
    typedef struct SfPpVertex {
        int16_t x, y, z;
    } SfPpVertex;
    typedef struct SfPpFace {
        int32_t count;
        uint32_t pad04;
        SfPpVertex *normal;
        uint8_t pad0c[8];
        SfPpVertex *points[5];
    } SfPpFace;
    typedef struct SfPpPoint {
        int32_t count, x, y, z;
    } SfPpPoint;
    extern int abs(int);
    extern int32_t sub_800952A4(int32_t *probe, SfPpPoint *points, int32_t margin);
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define WHOLE(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
#define REVERSE(v) ((v) >= 0 ? -((v) >> 12) : -(v) >> 12)
    SfPpFace *face = faceArg;
    SfPpVertex *normal;
    int32_t probe[4];
    SfPpPoint projected[5];
    /* FORCED: shaping_local - spare is never referenced; it only gives the 128-byte frame retail reserves (8 dead bytes above
       projected). Without it the frame is 120 bytes: 350/354 words, the only difference. */
    SfPpVertex spare;
    int32_t ax, ay, az, largest;
    int32_t i;

    normal = face->normal;
    ax = abs(normal->x);
    ay = abs(normal->y);
    az = abs(normal->z);
    largest = MAX(ax, MAX(ay, az));
    projected[0].count = face->count;
    if (largest == ax) {
        if (face->normal->x < 0) {
            probe[0] = WHOLE(point[1]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[i]->y - face->points[0]->y;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        } else {
            probe[0] = REVERSE(point[1]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[0]->y - face->points[i]->y;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        }
    } else if (largest == ay) {
        if (face->normal->y >= 0) {
            probe[0] = WHOLE(point[0]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[i]->x - face->points[0]->x;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        } else {
            probe[0] = REVERSE(point[0]);
            probe[2] = WHOLE(point[2]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[0]->x - face->points[i]->x;
                projected[i].z = face->points[i]->z - face->points[0]->z;
            }
        }
    } else {
        if (face->normal->z < 0) {
            probe[0] = WHOLE(point[0]);
            probe[2] = WHOLE(point[1]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[i]->x - face->points[0]->x;
                projected[i].z = face->points[i]->y - face->points[0]->y;
            }
        } else {
            probe[0] = REVERSE(point[0]);
            probe[2] = WHOLE(point[1]);
            projected[0].x = 0;
            projected[0].z = 0;
            for (i = 1; i < face->count; i++) {
                projected[i].x = face->points[0]->x - face->points[i]->x;
                projected[i].z = face->points[i]->y - face->points[0]->y;
            }
        }
    }
    return sub_800952A4(probe, projected, margin);
#undef MAX
#undef WHOLE
#undef REVERSE
}
#endif
