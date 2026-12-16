/* SF1 unit: main_a_retail part 177 of 278 */
/* PathGetVelocity: retail 0x80022940, 84 bytes; prototype 0x8002463C (SIPHON.MAP). */
int32_t PathGetVelocity(int16_t *path)
{
    extern const char SfPathSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    int32_t velocity;
    int32_t info = 0;
    if ((uint8_t)LevelGetPathInfo(path[1], &velocity, &info) != 1)
        EGSDebugAssert(1, 0, SfPathSourceFile, 284);
    return velocity;
}

/* PathGetNumPoints: retail 0x80022994, 92 bytes; prototype 0x80024690 (SIPHON.MAP). */
int32_t PathGetNumPoints(int16_t *path)
{
    extern const char SfPathSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    int32_t velocity;
    int32_t info = 0;
    if ((uint8_t)LevelGetPathInfo(path[1], &velocity, &info) != 1)
        EGSDebugAssert(1, 0, SfPathSourceFile, 307);
    return *(int32_t *)(uintptr_t)info;
}

/* PathGetPoint: retail 0x800229F0, 184 bytes; prototype 0x800246EC (SIPHON.MAP). */
void PathGetPoint(void *path, int32_t index, int32_t *point)
{
    typedef struct { int16_t x, y, z, pad; } SfPathPoint;
    typedef struct { int32_t count; SfPathPoint *points; } SfPathInfo;
    extern const char SfPathSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    int32_t velocity;
    int32_t info = 0;
    SfPathInfo *p;
    if ((uint8_t)LevelGetPathInfo(((int16_t *)path)[1], &velocity, &info) != 1)
        EGSDebugAssert(1, 0, SfPathSourceFile, 329);
    p = (SfPathInfo *)(uintptr_t)info;
    point[0] = p->points[index].x;
    point[1] = p->points[index].y;
    point[2] = p->points[index].z;
}


/* SF1 unit: path_point */
#include "sf/path_point.h"

#ifndef SF_PROTOTYPE_19981111
int32_t PathSetPositionToPoint(void *actor, uint32_t point)
{
    SfVector3 position;
    uint32_t object;
    (void)sf_lower_path_coordinate(actor, point, &position);
    object = SF_PATH_INPUT_WORD(actor, 8u);
    return EGSFrameSetPosition(SF_PATH_FRAME(SF_PATH_WORD(object + 12u)), 0u, &position);
}
#endif

/* SF1 unit: main_a_retail part 50 of 278 */
/* PathObjectIsAtPoint: retail 0x80022AE8, 132 bytes; prototype 0x800247E4 (SIPHON.MAP). */
int32_t PathObjectIsAtPoint(uint8_t * gobj, int32_t point)
{
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    typedef struct Frame { uint8_t opaque_00[12]; Matrix *matrix; } Frame;
    extern void PathGetPoint(void *gobj, int32_t point, int32_t *position);
    int32_t position[3];
    int32_t target[4];
    position[0] = (*(Frame **)(gobj + 8))->matrix->x;
    position[1] = (*(Frame **)(gobj + 8))->matrix->y;
    position[2] = (*(Frame **)(gobj + 8))->matrix->z;
    position[1] = -position[1];
    PathGetPoint(gobj, point, target);
    return position[1] == target[1];
}


/* SF1 unit: main_a_retail part 134 of 278 */
/* PathObjectIsAtClosestPoint: retail 0x80022B6C, 420 bytes; prototype 0x80024868 (SIPHON.MAP). */
int32_t PathObjectIsAtClosestPoint(uint8_t *path, uint8_t *object, int16_t first, int16_t second, uint8_t fallback)
{
#ifdef SF_PS1_MATCHING
#define SF_PATH_DISTANCE(from, to) ({ int32_t to_ = (to), from_ = (from), d_; if (from_ < to_) d_ = to_ - from_; else d_ = from_ - to_; d_; })
#else
#define SF_PATH_DISTANCE(from, to) ((from) < (to) ? (to) - (from) : (from) - (to))
#endif
    extern void PathGetPoint(void *gobj, int32_t point, int32_t *position);
    int32_t here[4], point_a[4], point_b[4], there[4];
    int32_t d1, d2, d3, d4;
#define SF_GOBJ_FRAME(gobj) (*(SfFrame **)(*(uint8_t **)((gobj) + 8) + 12))

    here[0] = (int32_t)SF_GOBJ_FRAME(path)->x_14;
    here[1] = (int32_t)SF_GOBJ_FRAME(path)->y_18;
    here[2] = (int32_t)SF_GOBJ_FRAME(path)->z_1c;
    here[1] = -here[1];
    PathGetPoint(path, first, point_a);
    PathGetPoint(path, second, point_b);
    if (here[1] != point_a[1] && here[1] != point_b[1])
        return fallback;
    there[0] = (int32_t)SF_GOBJ_FRAME(object)->x_14;
    there[1] = (int32_t)SF_GOBJ_FRAME(object)->y_18;
    there[2] = (int32_t)SF_GOBJ_FRAME(object)->z_1c;
    there[1] = -there[1];
    d1 = SF_PATH_DISTANCE(here[1], point_a[1]);
    d2 = SF_PATH_DISTANCE(here[1], point_b[1]);
    d3 = SF_PATH_DISTANCE(there[1], point_a[1]);
    d4 = SF_PATH_DISTANCE(there[1], point_b[1]);
    return (d1 >= d2) != (d3 < d4);
#undef SF_PATH_DISTANCE
#undef SF_GOBJ_FRAME
}


/* SF1 unit: counterpart_matches part 32 of 128 */
/* 0x80022D10: PathHandleEx (prototype MAP name). Advances an object along its
   level path (one-way or ping-pong between first and last points), sets the
   pending move toward the current point and optionally faces along it. */
int32_t PathHandleEx(uint8_t *gobj, int32_t unused, int32_t orient, uint8_t ping_pong,
                     int16_t first, int16_t last, uint8_t *reached_end)
{
    typedef struct SfPathHandleMove {
        uint8_t opaque000[356];
        int32_t point_164;
        int32_t stall_168;
        int32_t reverse_16c;
        uint8_t opaque170[16];
        int32_t speed_180;
        int32_t step_184[3];
    } SfPathHandleMove;
    extern const char SfPathSourceFile[12];
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void GameSysRequestMove(uint32_t gobj);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, void *direction, int32_t roll);
#ifdef SF_PROTOTYPE_19981111
    extern int32_t PathSetPositionToPoint(void *actor, uint32_t point);
#endif
    int32_t cur[4];
    int32_t target[4];
    int32_t dir[4];
    int32_t speed;
    uint8_t *path = 0;
    SfAddress frame = 0;
    int32_t dist;
    SfPathHandleMove *move = *(SfPathHandleMove **)(gobj + 12);
    const SfAnim *anim;
    int32_t lo;
    int32_t hi;

    (void)unused;
    if (move == 0) {
        sf_ui_assert(1, 0, SfPathSourceFile, 467);
    }
    if ((uint8_t)LevelGetPathInfo(*(int16_t *)(gobj + 2), &speed, (int32_t *)&path) != 1) {
        sf_ui_assert(1, 0, SfPathSourceFile, 471);
    }
    anim = *(const SfAnim **)(gobj + 8);
    speed = move->speed_180;
    if (EGSAnimGetFrame(anim, &frame) != 0) {
        return 0;
    }
    if (EGSFrameGetPosition((const SfFrame *)(uintptr_t)frame, 0, (SfVector3 *)cur) != 0) {
        return 0;
    }
    target[0] = *(int16_t *)(*(uint8_t **)(path + 4) + move->point_164 * 8 + 0);
    target[1] = *(int16_t *)(*(uint8_t **)(path + 4) + move->point_164 * 8 + 2);
    target[2] = *(int16_t *)(*(uint8_t **)(path + 4) + move->point_164 * 8 + 4);
    EGSGeometryINT_GetDistancePointToPoint(cur, target, &dist);
    lo = first != -1 ? first : 0;
    *reached_end = 0;
    if (last == -1) {
        hi = *(int32_t *)path - 1;
    } else {
        hi = last;
    }
    if (dist <= speed) {
        if (ping_pong) {
            if (move->reverse_16c == 0) {
                if (++move->point_164 > hi) {
                    *reached_end = 1;
                    move->point_164 = hi;
                    move->reverse_16c = 1;
                }
            } else {
                if (--move->point_164 < lo) {
                    *reached_end = 1;
                    move->point_164 = lo;
                    move->reverse_16c = 0;
                }
            }
        } else {
            if (move->reverse_16c == 0) {
                if (++move->point_164 > hi) {
                    *reached_end = 1;
                    move->point_164 = lo;
                    PathSetPositionToPoint(gobj, lo);
                }
            } else {
                if (--move->point_164 < lo) {
                    *reached_end = 1;
                    move->point_164 = hi;
                    PathSetPositionToPoint(gobj, hi);
                }
            }
            if (EGSFrameGetPosition((const SfFrame *)(uintptr_t)frame, 0, (SfVector3 *)cur) != 0) {
                return 0;
            }
        }
        EGSGeometryINT_GetDistancePointToPoint(cur, target, &dist);
        move->stall_168 = 0;
    } else {
        move->stall_168++;
    }
    if (*reached_end) {
        move->step_184[0] = target[0] - cur[0];
        move->step_184[1] = target[1] - cur[1];
        move->step_184[2] = target[2] - cur[2];
    } else {
        dir[0] = target[0] - cur[0];
        dir[1] = target[1] - cur[1];
        dir[2] = target[2] - cur[2];
        GTEMath_VectorNormal((uint32_t)(uintptr_t)dir, (uint32_t)(uintptr_t)dir);
        move->step_184[0] = EGSMathFIXMul(dir[0], speed >= dist ? dist : speed);
        move->step_184[1] = EGSMathFIXMul(dir[1], speed >= dist ? dist : speed);
        move->step_184[2] = EGSMathFIXMul(dir[2], speed >= dist ? dist : speed);
    }
    if (move->step_184[0] != 0 || move->step_184[1] != 0 || move->step_184[2] != 0) {
        if (orient == 2) {
            EGSFrameSetOrientation(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, move->step_184, 0);
        }
        GameSysRequestMove((uint32_t)(uintptr_t)gobj);
    }
    return 1;
}


/* SF1 unit: main_a_retail part 178 of 278 */
/* PathHandleOneWay: retail 0x80023130, 228 bytes; prototype 0x80024E2C (SIPHON.MAP). */
uint8_t PathHandleOneWay(void *gobj, int32_t speed, int32_t mode, uint8_t *done, uint8_t *reached)
{
    extern int32_t PathHandleEx(void *gobj, int32_t speed, int32_t mode, int32_t direction, int32_t first, int32_t last, uint8_t *reached);
    uint8_t *path;
    int32_t result;
    if (gobj != 0 && (path = *(uint8_t **)((uint8_t *)gobj + 12)) != 0) {
        if (*(int32_t *)(path + 356) == PathGetNumPoints(gobj) - 1 && *(int32_t *)(path + 364) == 1) {
            result = 1;
            *reached = 0;
            *done = 1;
        } else {
            result = PathHandleEx(gobj, speed, mode, 1, -1, -1, reached);
            *done = *reached;
        }
    } else {
        result = 0;
        *reached = 0;
        *done = 1;
    }
    return (uint8_t)result;
}


