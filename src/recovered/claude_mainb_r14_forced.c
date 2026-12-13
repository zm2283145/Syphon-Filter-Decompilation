/* Claude SF1 matcher B round 14 (2026-12-13): FORCED MAIN matches (forced_match rows; every steering construct is marked FORCED).
   Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x80088EFC: sub_80088EFC (retail-only, no prototype MAP name). Fast 3D distance estimate between two int32 vectors: per-axis deltas (kept in a stack record) and their absolute values, the largest absolute component plus a quarter of the other two. FORCED (asm_barrier, 2 constructs): two empty asm statements after the delta.x and delta.y stores keep retail's store-before-abs order (the abs is gcc's single-insn bgez/move/negu template). Natural form 32/46 words; either barrier alone 37/46 / 36/46. The UnfilteredSyphon reconstruction writes the same abs block as inline asm (gamecam.c shake). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_80088EFC(const int32_t *left, const int32_t *right)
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
