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
