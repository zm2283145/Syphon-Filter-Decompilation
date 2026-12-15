/* SF1 unit: physics */
#include "sf/recovered.h"

int32_t PhysicsGobjBasicInit(const SfPhysicsGobj *object, uint32_t parameter, uint32_t mode)
{
    SfPhysicsState *physics;
    if (object != NULL) {
        physics = (SfPhysicsState *)(uintptr_t)object->physics;
        if (physics != NULL)
            goto initialize_state;
    }
    return 0;

initialize_state:
#ifdef SF_PS1_MATCHING
    physics->parameter_104 = parameter;
    /* Reload: the preceding store can overlap the owner's pointer. */
    ((SfPhysicsState *)(uintptr_t)object->physics)->mode = (uint8_t)mode;
#else
    /* Both accesses are ordered: the parameter store can replace the owner
     * pointer itself, despite the two independently authored struct views. */
    ((volatile SfPhysicsState *)physics)->parameter_104 = parameter;
    ((volatile SfPhysicsState *)(uintptr_t)((const volatile SfPhysicsGobj *)object)->physics)->mode = (uint8_t)mode;
#endif
    return 1;
}

/* SF1 unit: main_a_retail part 160 of 278 */
/* PhysicsGobjInit: retail 0x80022418, 148 bytes; prototype 0x80024010 (SIPHON.MAP). */
int32_t PhysicsGobjInit(uint8_t *gobj, int32_t mass, uint8_t flags)
{
    extern void *EGSMemMalloc(int32_t size);
    uint8_t *physics;
    if (gobj == 0)
        return 0;
    physics = *(uint8_t **)(gobj + 12);
    if (physics == 0)
        return 0;
    if (*(void **)(physics + 412) == 0 && (*(void **)(physics + 412) = EGSMemMalloc(8)) == 0)
        return 0;
    PhysicsGobjBasicInit((const SfPhysicsGobj *)gobj, (uint32_t)mass, flags);
    return 1;
}

/* PhysicsGobjUpdate: retail 0x800224AC, 160 bytes; prototype 0x800240A4 (SIPHON.MAP). */
int32_t PhysicsGobjUpdate(uint8_t *gobj)
{
    extern int32_t gPhysicsGravityAcceleration[3];
    uint8_t *physics;
    if (gobj == 0 || (physics = *(uint8_t **)(gobj + 12)) == 0)
        return 0;
    if (*(void **)(physics + 412) == 0)
        return 0;
    if (physics[257] == 1) {
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 112) += gPhysicsGravityAcceleration[0];
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 116) += gPhysicsGravityAcceleration[1];
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 120) += gPhysicsGravityAcceleration[2];
    }
    return 1;
}


/* SF1 unit: claude_main_r4 part 9 of 19 */
/* 0x8002254C: PhysicsGobjRegisterForce (prototype MAP name; UnfilteredSyphon physics.c). Adds a force to an object's movement velocity, divided by the mass (EGSMathFIXDiv) unless the mass is 0x1000 or not positive; returns 0 without movement. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t PhysicsGobjRegisterForce(uint8_t *gobj, int32_t *force)
{
    typedef struct SfPfMove {
        uint8_t pad000[112];
        int32_t vel[3];
        uint8_t pad07C[136];
        int32_t mass;
    } SfPfMove;
    typedef struct SfPfObj {
        uint8_t pad00[12];
        SfPfMove *move;
    } SfPfObj;
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
#define obj ((SfPfObj *)gobj)
    int32_t accel[3];
    int32_t *v;
    int32_t mass;

    if (obj == 0 || obj->move == 0)
        return 0;
    mass = obj->move->mass;
    if (mass > 0 && mass != 0x1000) {
        v = &accel[0];
        v[0] = EGSMathFIXDiv(force[0], mass);
        v[1] = EGSMathFIXDiv(force[1], mass);
        v[2] = EGSMathFIXDiv(force[2], mass);
        obj->move->vel[0] += accel[0];
        obj->move->vel[1] += accel[1];
        obj->move->vel[2] += accel[2];
    } else {
        obj->move->vel[0] += force[0];
        obj->move->vel[1] += force[1];
        obj->move->vel[2] += force[2];
    }
    return 1;
#undef obj
}
#endif


/* SF1 unit: main_a_retail part 250 of 278 */
/* PhysicsApplyFrictionToVelocity: retail 0x80022674, 716 bytes; prototype 0x8002426C (SIPHON.MAP). */
int32_t PhysicsApplyFrictionToVelocity(int32_t friction, int32_t *vel, int32_t mode, int32_t *plane, int32_t *out)
{
    extern int32_t EGSMathFIXDiv(int32_t dividend, int32_t divisor);
    int32_t mag;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a zero-vector test here (no SIPHON.MAP name). */
#define SF_PHYSICS_VECTOR_IS_ZERO(v) ({ int32_t *_v = (v); _v[0] == 0 && _v[1] == 0 && _v[2] == 0; })
#else
#define SF_PHYSICS_VECTOR_IS_ZERO(v) ((v)[0] == 0 && (v)[1] == 0 && (v)[2] == 0)
#endif
    if (friction <= 0 || (plane != 0 && SF_PHYSICS_VECTOR_IS_ZERO(plane) == 1) || (vel != 0 && SF_PHYSICS_VECTOR_IS_ZERO(vel) == 1)) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    } else {
        switch (mode) {
        case 0:
            EGSMath_VectorModulus(vel, &mag);
            if (friction < mag) {
                friction = -friction;
                out[0] = EGSMathFIXMul(vel[0], friction);
                out[1] = EGSMathFIXMul(vel[1], friction);
                out[2] = EGSMathFIXMul(vel[2], friction);
                out[0] = EGSMathFIXDiv(out[0], mag);
                out[1] = EGSMathFIXDiv(out[1], mag);
                out[2] = EGSMathFIXDiv(out[2], mag);
            } else {
                EGSMath_VectorNegate((const SfVector3 *)vel, (SfVector3 *)out);
            }
            break;
        case 1:
            if (friction < 4096) {
                friction = -friction;
                out[0] = EGSMathFIXMul(vel[0], friction);
                out[1] = EGSMathFIXMul(vel[1], friction);
                out[2] = EGSMathFIXMul(vel[2], friction);
            } else {
                EGSMath_VectorNegate((const SfVector3 *)vel, (SfVector3 *)out);
            }
            break;
        case 2: {
            int32_t scale;
            EGSMath_VectorModulus(vel, &mag);
            /* the scale lives in its own stack slot (taken by address) and is negated per call */
            *&scale = EGSMathFIXMul(friction, mag);
            if (scale < 4096) {
                out[0] = EGSMathFIXMul(vel[0], -*&scale);
                out[1] = EGSMathFIXMul(vel[1], -*&scale);
                out[2] = EGSMathFIXMul(vel[2], -*&scale);
            } else {
                EGSMath_VectorNegate((const SfVector3 *)vel, (SfVector3 *)out);
            }
            break;
        }
        }
        if (out[0] == 0)
            out[0] = vel[0] > 0 ? -1 : (int32_t)((uint32_t)vel[0] >> 31);
        if (out[1] == 0)
            out[1] = vel[1] > 0 ? -1 : (int32_t)((uint32_t)vel[1] >> 31);
        if (out[2] == 0)
            out[2] = vel[2] > 0 ? -1 : (int32_t)((uint32_t)vel[2] >> 31);
        if (plane != 0)
            EGSGeometry_VectorProjectOnPlane((const uint32_t *)out, (const uint32_t *)plane, (uint32_t *)out);
    }
#undef SF_PHYSICS_VECTOR_IS_ZERO
    return 1;
}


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


