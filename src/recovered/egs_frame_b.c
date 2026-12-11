#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* angle words narrowed to SVECTOR halfwords as compiled */
#endif
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* Retail MAIN frame/geometry/device wrappers (main-b). Names from prototype SIPHON.MAP. */

int32_t EGSFrameRotateLocalYXZ(void *frame, void *angles)
{
    return EGSFrameRotateYXZ(frame, frame, angles);
}

int32_t EGSFrameSetRotationLocalYXZ(void *frame, void *angles)
{
    return EGSFrameSetRotationYXZ(frame, frame, angles);
}

int32_t EGSFrameSetIdentityRotationMatrix(void *frame, void *reference)
{
    return EGSFrameSetRotationMatrix(frame, reference, &gEGSIdentityMatrix);
}

int32_t EGSFrameSetIdentityMatrix(void *frame, void *reference)
{
    return EGSFrameSetMatrix(frame, reference, &gEGSIdentityMatrix);
}

int32_t EGSGeometry_ReverseTransformPoint(void *a, void *b, void *c)
{
    EGSMath_VectorApplyReverseMatrix(a, b, c);
    return 0;
}

int32_t EGSGeometry_TransformVector(const SfVector3 *input, SfMatrix32 *matrix, SfVector3 *output)
{
    ApplyMatrixLV(matrix, input, output);
    return 0;
}

int32_t EGSDeviceControllerStop(void)
{
    PadStopCom();
    return 0;
}

int32_t EGSFrameRotateParentYXZ(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameRotateYXZ(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameRotateYXZ(frame, 0, value);
}

int32_t EGSFrameRevolveParentYXZ(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameRevolveYXZ(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameRevolveYXZ(frame, 0, value);
}

int32_t EGSFrameSetRotationParentYXZ(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetRotationYXZ(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetRotationYXZ(frame, 0, value);
}

int32_t EGSFrameSetRotationMatrixParent(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetRotationMatrix(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetRotationMatrix(frame, 0, value);
}

int32_t EGSFrameSetMatrixParent(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetMatrix(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetMatrix(frame, 0, value);
}

int32_t EGSFrameSetPositionParent(SfFrame *frame, const SfVector3 * value)
{
    if (frame->node != 0)
        return EGSFrameSetPosition(frame, (((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetPosition(frame, 0, value);
}

int32_t EGSFrameMoveParent(SfFrame *frame, const SfVector3 * value)
{
    if (frame->node != 0)
        return EGSFrameMove(frame, (((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameMove(frame, 0, value);
}

int32_t EGSGeometry_VectorGetXZAngleFromXAxis(const int32_t *vector, int32_t *angle)
{
    *angle = ratan2(-vector[2], vector[0]);
    return 0;
}

int32_t EGSGeometry_VectorGetXYAngleFromYAxis(const int32_t *vector, int32_t *angle)
{
    *angle = ratan2(-vector[0], vector[1]);
    return 0;
}

int32_t EGSGeometry_VectorGetYZAngleFromZAxis(const int32_t *vector, int32_t *angle)
{
    *angle = ratan2(-vector[1], vector[2]);
    return 0;
}

int32_t EGSGeometry_VectorGetXYAngleFromXAxis(const int32_t *vector, int32_t *angle)
{
    *angle = ratan2(vector[1], vector[0]);
    return 0;
}

int32_t EGSGeometry_VectorGetYZAngleFromYAxis(const int32_t *vector, int32_t *angle)
{
    *angle = ratan2(vector[2], vector[1]);
    return 0;
}

int32_t EGSMath_VectorScaleByPowerOf2(const int32_t *input, int32_t shift, int32_t *output)
{
    output[0] = input[0] << shift;
    output[1] = input[1] << shift;
    output[2] = input[2] << shift;
    return 0;
}

int32_t EGSGeometry_VectorToRotationMatrix(uint32_t vector, void *a1, void *a2)
{
    int32_t unit[4];

    GTEMath_VectorNormal(vector, (uint32_t)(uintptr_t)unit);
    EGSGeometry_UnitVectorToRotationMatrix((SfRotVec *)unit, (int32_t)(uintptr_t)a1, (SfMatrix32 *)a2);
    return 1;
}

int32_t EGSGeometryFIX_VectorGetAngleFromYZPlane(SfOffset4 *vector, int32_t *angle)
{
    int32_t yz;

    EGSMathFIX_VectorGetYZComponent(vector, &yz);
    *angle = ratan2((int32_t)vector->word[0], yz);
    return 0;
}

int32_t EGSGeometry_FaceGetUnitNormal(SfNormalFace *face)
{
    int32_t result = EGSGeometry_FaceGetNonUnitNormal(face);

    if (result == 0) {
        GTEMath_VectorNormal((uint32_t)(uintptr_t)face->normal_44, (uint32_t)(uintptr_t)face->normal_44);
        face->unit_54 = 1;
    }
    return result;
}

int32_t EGSGeometryINT_VectorToAngleYX(const int32_t *vector, int32_t *angles)
{
    angles[1] = ratan2(vector[0], vector[2]);
    EGSGeometryINT_VectorGetAngleFromXZPlane(vector, angles);
    angles[2] = 0;
    return 0;
}

int32_t EGSFrameCreateWithNode(void **frame, void *a1)
{
    int32_t result = EGSFrameCreate(frame, a1);

    if (result != 0)
        return result;
    result = EGSFrameCreateNode(*frame, a1);
    if (result != 0)
        return result;
    return 0;
}

int32_t EGSGeometryINT_GetDistancePointToPoint(const int32_t *a, const int32_t *b, int32_t *distance)
{
    int32_t delta[3];

    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    EGSMathINT_VectorModulus(delta, distance);
    return 0;
}

int32_t EGSGeometryINT_GetXZDistancePoint2Point(const int32_t *a, const int32_t *b, int32_t *distance)
{
    int32_t delta[3];

    delta[0] = a[0] - b[0];
    delta[1] = a[1] - b[1];
    delta[2] = a[2] - b[2];
    delta[1] = 0;
    EGSMathINT_VectorModulus(delta, distance);
    return 0;
}

int32_t EGSGeometry_IsIntersectPoint2BoundingBox(void *point, void *a, void *b, void *c, void *d)
{
    int32_t box[8];

    EGSGeometry_GetBoundingBox(a, b, box);
    EGSGeometry_IsIntersectPoint2UnrotBox(point, box, c, d);
    return 0;
}

int32_t EGSGeometry_IsIntersectXZPoint2BoundingBox(const int32_t *point, void *a, void *b, int32_t margin, uint8_t *hit)
{
    int32_t box[8];

    EGSGeometry_GetBoundingBox(a, b, box);
    EGSGeometry_IsIntersectXZPoint2UnrotBox(point, box, margin, hit);
    return 0;
}

int32_t EGSFrameRotationMatrixOrthonormalizeYXZ(SfOrthoFrame *frame)
{
    if (frame == 0)
        return 24;
    if (frame->node != 0) {
        EGSMath_RotationMatrixOrthonormalizeYXZ(frame->node, frame->node);
        frame->node->dirty = 1;
    } else {
        EGSMath_RotationMatrixOrthonormalizeYXZ(frame, frame);
    }
    return 0;
}

int32_t EGSFrameRotationMatrixOrthonormalize(SfOrthoFrame *frame)
{
    if (frame == 0)
        return 24;
    if (frame->node != 0) {
        MatrixNormal_0(frame->node, frame->node);
        frame->node->dirty = 1;
    } else {
        MatrixNormal_0(frame, frame);
    }
    return 0;
}

int32_t EGSGeometry_RayToMatrix(SfRay *ray, void *a1, SfRayMatrix *matrix)
{
    int32_t unit[4];

    GTEMath_VectorNormal((uint32_t)(uintptr_t)ray->direction, (uint32_t)(uintptr_t)unit);
    EGSGeometry_UnitVectorToRotationMatrix((SfRotVec *)unit, (int32_t)(uintptr_t)a1, (SfMatrix32 *)matrix);
    matrix->t[0] = ray->origin[0];
    matrix->t[1] = ray->origin[1];
    matrix->t[2] = ray->origin[2];
    return 1;
}

int32_t EGSGeometry_TransformPoint(const SfVector3 *point, SfMatrix32 *matrix, SfVector3 *output)
{
    ApplyMatrixLV(matrix, point, output);
    ((int32_t *)output)[0] += ((int32_t *)matrix)[5];
    ((int32_t *)output)[1] += ((int32_t *)matrix)[6];
    ((int32_t *)output)[2] += ((int32_t *)matrix)[7];
    return 0;
}

int32_t EGSGeometry_IsIntersectBoundingBox2BoundingBox(void *a, void *b, void *c, void *d, int32_t margin, uint8_t *hit)
{
    int32_t first[8], second[8];

    EGSGeometry_GetBoundingBox(a, b, first);
    EGSGeometry_GetBoundingBox(c, d, second);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox(first, second, margin, hit);
    return 0;
}

int32_t EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(const int32_t *a, const int32_t *b, int32_t margin, uint8_t *hit)
{
    if (b[4] + margin < a[0] || a[4] < b[0] - margin || b[6] + margin < a[2] || a[6] < b[2] - margin)
        goto miss;
    *hit = 1;
    return 0;
miss:
    *hit = 0;
    return 0;
}

int32_t EGSGeometry_IsIntersectXZPoint2UnrotBox(const int32_t *p, const int32_t *box, int32_t margin, uint8_t *hit)
{
    if (p[0] < box[0] - margin || box[4] + margin < p[0] || p[2] < box[2] - margin || box[6] + margin < p[2])
        goto miss;
    *hit = 1;
    return 0;
miss:
    *hit = 0;
    return 0;
}

int32_t EGSGeometry_IsIntersectXZBoundingBox2BoundingBox(void *a, void *b, void *c, void *d, int32_t margin, uint8_t *hit)
{
    int32_t first[8], second[8];

    EGSGeometry_GetBoundingBox(a, b, first);
    EGSGeometry_GetBoundingBox(c, d, second);
    EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(first, second, margin, hit);
    return 0;
}

int32_t EGSMath_VectorScaleDownByPowerOf2(const int32_t *input, int32_t shift, int32_t *output)
{
    if (input[0] >= 0)
        output[0] = input[0] >> shift;
    else
        output[0] = -(-input[0] >> shift);
    if (input[1] >= 0)
        output[1] = input[1] >> shift;
    else
        output[1] = -(-input[1] >> shift);
    if (input[2] >= 0)
        output[2] = input[2] >> shift;
    else
        output[2] = -(-input[2] >> shift);
    return 0;
}

int32_t EGSGeometry_TransformSegment(const SfVector3 *segment, SfMatrix32 *matrix, SfVector3 *output)
{
    ApplyMatrixLV(matrix, segment, output);
    ((int32_t *)output)[0] += ((int32_t *)matrix)[5];
    ((int32_t *)output)[1] += ((int32_t *)matrix)[6];
    ((int32_t *)output)[2] += ((int32_t *)matrix)[7];
    ApplyMatrixLV(matrix, (const SfVector3 *)((uint8_t *)segment + 16), (SfVector3 *)((uint8_t *)output + 16));
    return 0;
}

int32_t EGSGeometry_IsIntersectUnrotBox2UnrotBox(int32_t *a, int32_t *b, int32_t margin, uint8_t *hit)
{
    if (b[4] + margin < a[0] || a[4] < b[0] - margin || b[5] + margin < a[1] || a[5] < b[1] - margin || b[6] + margin < a[2] || a[6] < b[2] - margin)
        goto miss;
    *hit = 1;
    return 0;
miss:
    *hit = 0;
    return 0;
}

int32_t EGSGeometry_IsIntersectPoint2UnrotBox(void *point, int32_t *box, void *a2, void *a3)
{
    const int32_t *p = point;
    int32_t margin = (int32_t)(uintptr_t)a2;
    uint8_t *hit = a3;

    if (p[0] < box[0] - margin || box[4] + margin < p[0] || p[1] < box[1] - margin || box[5] + margin < p[1] || p[2] < box[2] - margin || box[6] + margin < p[2])
        goto miss;
    *hit = 1;
    return 0;
miss:
    *hit = 0;
    return 0;
}

int32_t EGSFrameLookAtPoint(void *frame, void *relative, const int32_t *point, void *a3)
{
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, SfRotVec *direction, int32_t roll);
    int32_t position[4];
    int32_t direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, relative, (SfVector3 *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, relative, (SfRotVec *)direction, (int32_t)(uintptr_t)a3);
    return result;
}

int32_t EGSGeometry_GetDistancePoint2Plane(const int32_t *point, const int32_t *plane, int32_t *distance)
{
    int32_t d[3];

    d[0] = point[0] - plane[0];
    d[1] = point[1] - plane[1];
    d[2] = point[2] - plane[2];
    *distance = EGSMathFIXMul(d[0], plane[4]) + EGSMathFIXMul(d[1], plane[5]) + EGSMathFIXMul(d[2], plane[6]);
    return 0;
}

int32_t EGSGeometry_GetDistancePointToPlane(const int32_t *point, const int32_t *origin, const int32_t *normal, int32_t *distance)
{
    int32_t d[3];

    d[0] = point[0] - origin[0];
    d[1] = point[1] - origin[1];
    d[2] = point[2] - origin[2];
    *distance = EGSMathFIXMul(d[0], normal[0]) + EGSMathFIXMul(d[1], normal[1]) + EGSMathFIXMul(d[2], normal[2]);
    return 0;
}

int32_t EGSGeometry_ScalarInterpolate(int32_t from, int32_t to, int32_t step, uint8_t linear, int32_t *out, int32_t *remain)
{
    int32_t delta = to - from;

    if (linear == 1) {
        *out = EGSMathFIXMul(delta, step);
    } else {
        if (step < 0)
            step = -step;
        if (delta >= 0) {
            if (delta < step)
                *out = delta;
            else
                *out = step;
        } else {
            if (-delta < step)
                *out = delta;
            else
                *out = -step;
        }
    }
    *remain = delta - *out;
    return 0;
}

int32_t EGSGeometry_VectorInterpolate(const int32_t *from, const int32_t *to, const int32_t *step, uint8_t linear, int32_t *out, int32_t *remain)
{
    EGSGeometry_ScalarInterpolate(from[0], to[0], step[0], linear, &out[0], &remain[0]);
    EGSGeometry_ScalarInterpolate(from[1], to[1], step[1], linear, &out[1], &remain[1]);
    EGSGeometry_ScalarInterpolate(from[2], to[2], step[2], linear, &out[2], &remain[2]);
    return 0;
}

int32_t EGSFrameLookAt(void *frame, void *target, void *a2)
{
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, SfRotVec *direction, int32_t roll);
    int32_t from[4], to[4], direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, 0, (SfVector3 *)from);
    if (result == 0)
        result = EGSFrameGetPosition(target, 0, (SfVector3 *)to);
    direction[0] = to[0] - from[0];
    direction[1] = to[1] - from[1];
    direction[2] = to[2] - from[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, 0, (SfRotVec *)direction, (int32_t)(uintptr_t)a2);
    return result;
}

int32_t EGSCollideGetTransformedBox(uint8_t *gobj, uint32_t unused, void *box)
{
    extern void sub_800DE958(int32_t *box, uint32_t *matrix, void *out);
    int32_t local[8];
    uint32_t matrix[8];
    SfAddress frame = *(SfAddress *)(gobj + 12);

    (void)unused;
    EGSCollideGetUntransformedBox((const SfAnim *)gobj, (SfBounds *)local);
    EGSFrameGetMatrix(frame, 0, matrix);
    sub_800DE958(local, matrix, box);
    return 0;
}

/* Point and reference-up variant of EGSFrameLookAtPoint (SIPHON.MAP). The
 * point parameter is a plain pointer: const changes gcc 2.7.2's scheduling. */
int32_t EGSFrameLookAtPoint_WithReferenceUpDirection(void *frame, void *relative, int32_t *point, void *a3, void *a4)
{
    int32_t position[4];
    int32_t direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, relative, (SfVector3 *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation_WithReferenceUpDirection(frame, relative, (SfRotVec *)direction, (SfRotVec *)a3, (int32_t)(uintptr_t)a4);
    return result;
}

/* EGSMath_VectorApplyRotationMatrix (SIPHON.MAP): copy the vector through when
 * the matrix is the identity (pEGSMathIdentityMatrix, SIPHON.MAP), else apply
 * it with the SDK ApplyMatrixLV. Plain (non-const) pointers, as compiled. */
int32_t EGSMath_VectorApplyRotationMatrix(SfVec4 *vector, SfMatrix32 *matrix, SfVec4 *output)
{
    int32_t *m = (int32_t *)matrix;
    int32_t *id = pEGSMathIdentityMatrix;

    if (m[0] == id[0] && m[1] == id[1] && m[2] == id[2] && m[3] == id[3]
        && ((int16_t *)m)[8] == ((int16_t *)id)[8])
        *output = *vector;
    else
        ApplyMatrixLV(matrix, (SfVector3 *)vector, (SfVector3 *)output);
    return 0;
}

/* EGSFrameSetRotationYXZ (SIPHON.MAP): same YXZ angle-to-matrix step as EGSGeometry_VectorRotateYXZ. */
int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles)
{
    SfMatrix32 m;
    SfRotAngles rot;
    SfMatrix32 *mp;

    rot.vx = -((int32_t *)angles)[0];
    rot.vy = ((int32_t *)angles)[1];
    rot.vz = -((int32_t *)angles)[2];
    mp = &m;
    RotMatrixYXZ(&rot, mp);
    mp->rotation[1] = -mp->rotation[1];
    mp->rotation[3] = -mp->rotation[3];
    mp->rotation[5] = -mp->rotation[5];
    mp->rotation[7] = -mp->rotation[7];
    return EGSFrameSetRotationMatrix(frame, reference, mp);
}

/* EGSFrameRotateYXZ / EGSFrameRevolveYXZ (SIPHON.MAP): apply a YXZ angle rotation to a frame's
 * rotation matrix (MulMatrix0) or full matrix (CompMatrixLV), then re-orthonormalize. */
int32_t EGSFrameRotateYXZ(void *frame, void *reference, void *angles)
{
    SfMatrix32 current;
    SfMatrix32 rotation;
    int32_t result;

    result = EGSFrameGetRotationMatrix((SfMatrix32 *)frame, (SfMatrix32 *)reference, &current);
    sfAngleToMatrixYXZ((int32_t *)angles, &rotation);
    MulMatrix0(&rotation, &current, &current);
    if (result == 0)
        result = EGSFrameSetRotationMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize((SfOrthoFrame *)frame);
    return result;
}

int32_t EGSFrameRevolveYXZ(void *frame, void *reference, void *angles)
{
    SfMatrix32 current;
    SfMatrix32 rotation;
    int32_t result;

    result = EGSFrameGetMatrix((SfAddress)(uintptr_t)frame, (SfAddress)(uintptr_t)reference, (uint32_t *)&current);
    sfAngleToMatrixYXZ((int32_t *)angles, &rotation);
    CompMatrixLV(&rotation, (const SfFrame *)&current, &current);
    if (result == 0)
        result = EGSFrameSetMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize((SfOrthoFrame *)frame);
    return result;
}

/* EGSFrameSetOrientation (SIPHON.MAP): build a rotation matrix whose third column is the unit
 * direction, first column the horizontal perpendicular (z, 0, -x) (or +Z when vertical), second their
 * cross product; apply an optional roll about Z and set it as the frame's rotation. */
int32_t EGSFrameSetOrientation(void *frame, void *relative, SfRotVec *direction, int32_t roll)
{
    SfRotVec up;
    SfRotVec side;
    SfRotVec dir;
    SfMatrix32 m;
    SfMatrix32 rotation;
    SfRotVec angles;

    if (frame == 0 || direction == 0
        || (direction->vx == 0 && direction->vy == 0 && direction->vz == 0) == 1)
        return 1;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)direction, (uint32_t)(uintptr_t)&dir);
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&up, (uint32_t)(uintptr_t)&up);
    OuterProduct12(&dir, &up, &side);
    m.rotation[0] = up.vx;
    m.rotation[3] = up.vy;
    m.rotation[6] = up.vz;
    m.rotation[1] = side.vx;
    m.rotation[4] = side.vy;
    m.rotation[7] = side.vz;
    m.rotation[2] = dir.vx;
    m.rotation[5] = dir.vy;
    m.rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfAngleToMatrixYXZ(&angles.vx, &rotation);
        MulMatrix0(&m, &rotation, &m);
    }
    return EGSFrameSetRotationMatrix(frame, relative, &m);
}

/* EGSFrameSetOrientation_WithReferenceUpDirection (SIPHON.MAP): as EGSFrameSetOrientation, but the
 * first column is reference x direction. */
int32_t EGSFrameSetOrientation_WithReferenceUpDirection(void *frame, void *relative, SfRotVec *direction, SfRotVec *up_reference, int32_t roll)
{
    SfRotVec up;
    SfRotVec side;
    SfRotVec dir;
    SfMatrix32 m;
    SfMatrix32 rotation;
    SfRotVec angles;

    if (frame == 0 || direction == 0
        || (direction->vx == 0 && direction->vy == 0 && direction->vz == 0) == 1)
        return 1;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)direction, (uint32_t)(uintptr_t)&dir);
    OuterProduct12(up_reference, &dir, &up);
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&up, (uint32_t)(uintptr_t)&up);
    OuterProduct12(&dir, &up, &side);
    m.rotation[0] = up.vx;
    m.rotation[3] = up.vy;
    m.rotation[6] = up.vz;
    m.rotation[1] = side.vx;
    m.rotation[4] = side.vy;
    m.rotation[7] = side.vz;
    m.rotation[2] = dir.vx;
    m.rotation[5] = dir.vy;
    m.rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfAngleToMatrixYXZ(&angles.vx, &rotation);
        MulMatrix0(&m, &rotation, &m);
    }
    return EGSFrameSetRotationMatrix(frame, relative, &m);
}

/* EGSGeometry_UnitVectorToRotationMatrix (SIPHON.MAP): EGSFrameSetOrientation's matrix build for an
 * already-unit vector, written straight into the caller's matrix; always returns 1. */
int32_t EGSGeometry_UnitVectorToRotationMatrix(SfRotVec *unit, int32_t roll, SfMatrix32 *matrix)
{
    SfRotVec up;
    SfRotVec side;
    SfRotVec dir;
    SfMatrix32 rotation;
    SfRotVec angles;

    if (unit == 0 || (unit->vx == 0 && unit->vy == 0 && unit->vz == 0) == 1)
        return 1;
    dir = *unit;
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&up, (uint32_t)(uintptr_t)&up);
    OuterProduct12(&dir, &up, &side);
    matrix->rotation[0] = up.vx;
    matrix->rotation[3] = up.vy;
    matrix->rotation[6] = up.vz;
    matrix->rotation[1] = side.vx;
    matrix->rotation[4] = side.vy;
    matrix->rotation[7] = side.vz;
    matrix->rotation[2] = dir.vx;
    matrix->rotation[5] = dir.vy;
    matrix->rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfAngleToMatrixYXZ(&angles.vx, &rotation);
        MulMatrix0(matrix, &rotation, matrix);
    }
    return 1;
}

/* EGSFrameAddNode (SIPHON.MAP; SF2 EGSFrameAddNode without the UpdateNode call): link a frame under a new parent
 * (creating nodes on demand); unless the node is dirty, re-set its matrix from the frame's own copy with the
 * Y-axis terms negated. */
int32_t EGSFrameAddNode(void *frame, void *parent)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    Mat mat;
    int32_t err;

    if (frame == 0 && parent == 0)
        return 24;
    if (parent != 0 && *(uint8_t **)((uint8_t *)parent + 32) == 0
        && (err = EGSFrameCreateNode(parent, 0)) != 0)
        return err;
    if (frame == 0)
        return 0;
    if (*(uint8_t **)((uint8_t *)frame + 32) == 0) {
        if ((err = EGSFrameCreateNode(frame, parent)) != 0)
            return err;
    } else {
        if (*(uint8_t **)(*(uint8_t **)((uint8_t *)frame + 32) + 32) != 0)
            EGSFrameRemoveNode(frame);
        *(uint8_t **)(*(uint8_t **)((uint8_t *)frame + 32) + 32) = (uint8_t *)parent;
        if (parent != 0) {
            *(uint8_t **)(*(uint8_t **)((uint8_t *)frame + 32) + 36) = *(uint8_t **)(*(uint8_t **)((uint8_t *)parent + 32) + 40);
            *(uint8_t **)(*(uint8_t **)((uint8_t *)parent + 32) + 40) = (uint8_t *)frame;
        }
        if (*(*(uint8_t **)((uint8_t *)frame + 32) + 44) != 0)
            return 0;
        mat.m[0][0] = ((Mat *)frame)->m[0][0];
        mat.m[0][1] = -((Mat *)frame)->m[0][1];
        mat.m[0][2] = ((Mat *)frame)->m[0][2];
        mat.m[1][0] = -((Mat *)frame)->m[1][0];
        mat.m[1][1] = ((Mat *)frame)->m[1][1];
        mat.m[1][2] = -((Mat *)frame)->m[1][2];
        mat.m[2][0] = ((Mat *)frame)->m[2][0];
        mat.m[2][1] = -((Mat *)frame)->m[2][1];
        mat.m[2][2] = ((Mat *)frame)->m[2][2];
        mat.t[0] = ((Mat *)frame)->t[0];
        mat.t[1] = -((Mat *)frame)->t[1];
        mat.t[2] = ((Mat *)frame)->t[2];
        EGSFrameSetMatrix(frame, 0, (SfMatrix32 *)&mat);
    }
    return 0;
}

/* EGSGeometryINT_VectorGetAngleFromYZPlane (SIPHON.MAP): angle of the integer vector out of the YZ plane,
 * ratan2(x, |yz|). The YZ length goes through an addressable local (sfVectorYZLength), as the original kept it on
 * the stack. */
int32_t EGSGeometryINT_VectorGetAngleFromYZPlane(const int32_t *vector, int32_t *angle)
{
    int32_t yz;

    sfVectorYZLength(vector, &yz);
    *angle = ratan2(vector[0], yz);
    return 0;
}

/* EGSGeometry_VectorProjectOnUnitVector (SIPHON.MAP): project the vector onto the unit vector (fixed point):
 * output = unit * dot(vector, unit). The dot product goes through an addressable local (sfVectorDotFIX). */
int32_t EGSGeometry_VectorProjectOnUnitVector(const int32_t *vector, SfFixVector3 *unit, SfFixVector3 *output)
{
    int32_t dot;

    sfVectorDotFIX(vector, &unit->x, &dot);
    output->x = EGSMathFIXMul(unit->x, dot);
    output->y = EGSMathFIXMul(unit->y, dot);
    output->z = EGSMathFIXMul(unit->z, dot);
    return 0;
}

int32_t EGSGeometry_ReverseTransformSegment(const uint8_t *segment, const SfFrame *matrix, uint8_t *output)
{
    SfMatrix32 inverse;
    SfVector3 *origin = (SfVector3 *)output;

    EGSMath_MatrixInvert(matrix, &inverse);
    ApplyMatrixLV(&inverse, (const SfVector3 *)segment, origin);
    origin->word[0] += inverse.translation[0];
    origin->word[1] += inverse.translation[1];
    origin->word[2] += inverse.translation[2];
    ApplyMatrixLV(&inverse, (const SfVector3 *)(segment + 16), (SfVector3 *)(output + 16));
    return 1;
}

int32_t EGSGeometry_TransformLine(const uint8_t *input, SfMatrix32 *matrix, uint8_t *output)
{
    sfTransformOriginDirection(input, matrix, output);
    return 0;
}

int32_t EGSGeometry_ReverseTransformLine(const uint8_t *input, const SfFrame *matrix, uint8_t *output)
{
    EGSGeometry_ReverseTransformSegment(input, matrix, output);
    return 0;
}

int32_t EGSGeometry_TransformRay(const uint8_t *input, SfMatrix32 *matrix, uint8_t *output)
{
    sfTransformOriginDirection(input, matrix, output);
    return 0;
}

int32_t EGSGeometry_ReverseTransformRay(const uint8_t *input, const SfFrame *matrix, uint8_t *output)
{
    EGSGeometry_ReverseTransformSegment(input, matrix, output);
    return 0;
}

int32_t EGSGeometry_GetBoxPoints(int32_t *box, SfRotAngles *points, SfMatrix32 *matrix)
{
    SfRotVec size;
    SfMatrix32 m;
    SfRotVec col;
    SfRotAngles *p;
    int i;

    if (box == 0 || points == 0)
        return 1;
    points[0].vx = box[0];
    points[0].vy = box[1];
    points[0].vz = box[2];
    if (matrix != 0) {
        ApplyMatrixSV(matrix, points, points);
        points[0].vx += matrix->translation[0];
        points[0].vy += matrix->translation[1];
        points[0].vz += matrix->translation[2];
        size.vx = (int32_t)((uint32_t)box[4] - (uint32_t)box[0]);
        size.vy = (int32_t)((uint32_t)box[5] - (uint32_t)box[1]);
        size.vz = (int32_t)((uint32_t)box[6] - (uint32_t)box[2]);
        m = *matrix;
        ScaleMatrix(&m, &size);
    } else {
        m = gEGSIdentityMatrix;
        size.vx = (int32_t)((uint32_t)box[4] - (uint32_t)box[0]);
        size.vy = (int32_t)((uint32_t)box[5] - (uint32_t)box[1]);
        size.vz = (int32_t)((uint32_t)box[6] - (uint32_t)box[2]);
        m.rotation[0] = size.vx;
        m.rotation[4] = size.vy;
        m.rotation[8] = size.vz;
    }
    for (i = 1; i < 8; i++) {
        p = &points[i];
        *p = *points;
        if (i & 1) {
            col.vx = (int16_t)m.rotation[0];
            col.vy = (int16_t)m.rotation[3];
            col.vz = (int16_t)m.rotation[6];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 2) {
            col.vx = (int16_t)m.rotation[1];
            col.vy = (int16_t)m.rotation[4];
            col.vz = (int16_t)m.rotation[7];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
        if (i & 4) {
            col.vx = (int16_t)m.rotation[2];
            col.vy = (int16_t)m.rotation[5];
            col.vz = (int16_t)m.rotation[8];
            p->vx += col.vx;
            p->vy += col.vy;
            p->vz += col.vz;
        }
    }
    return 0;
}

int32_t EGSFrameSetMatrix(SfFrame *frame, SfMatrix32 *parent_matrix, SfMatrix32 *m)
{
    SfMatrix32 inv;
    SfMatrix32 tmp;
    SfFrameMatrixNode *node;
    int32_t ret;

    if (frame == 0)
        return 24;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    node = (SfFrameMatrixNode *)(uintptr_t)frame->node;
    if (node != 0) {
        if ((uintptr_t)parent_matrix == node->parent) {
            node->matrix = *m;
        } else if (parent_matrix == 0 && node->parent != 0) {
            EGSMath_MatrixInvert((const SfFrame *)(uintptr_t)node->parent, &inv);
            CompMatrixLV(&inv, (const SfFrame *)m, (SfMatrix32 *)(uintptr_t)frame->node);
        } else if (parent_matrix != 0 && node->parent == 0) {
            CompMatrixLV(parent_matrix, (const SfFrame *)m, (SfMatrix32 *)node);
        } else {
            CompMatrixLV(parent_matrix, (const SfFrame *)m, &tmp);
            EGSMath_MatrixInvert((const SfFrame *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent, &inv);
            CompMatrixLV(&inv, (const SfFrame *)&tmp, (SfMatrix32 *)(uintptr_t)frame->node);
        }
        ((SfFrameMatrixNode *)(uintptr_t)frame->node)->dirty_2c = 1;
    } else if (parent_matrix != 0) {
        CompMatrixLV(parent_matrix, (const SfFrame *)m, (SfMatrix32 *)frame);
    } else {
        *(SfMatrix32 *)frame = *m;
    }
    ret = 0;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    return ret;
}

#ifdef SF_PS1_MATCHING
/* The three independent US entries have identical bodies; their original names are unverified. */
int32_t sub_800DD9A8(const uint8_t *input, SfAddress frame, SfAddress relative, uint8_t *output)
{
#include "sf/frame_pair_match.h"
}

int32_t sub_800DDA48(const uint8_t *input, SfAddress frame, SfAddress relative, uint8_t *output)
{
#include "sf/frame_pair_match.h"
}

int32_t sub_800DDAE8(const uint8_t *input, SfAddress frame, SfAddress relative, uint8_t *output)
{
#include "sf/frame_pair_match.h"
}
#endif
int32_t EGSFrameSetRotationMatrix(SfFrame *frame, SfMatrix32 *parent, SfMatrix32 *m)
{
    SfMatrix32 inv;
    SfMatrix32 tmp;
    SfFrameMatrixNode *node;
    int32_t ret;

    if (frame == 0)
        return 24;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    node = (SfFrameMatrixNode *)(uintptr_t)frame->node;
    if (node != 0) {
        if ((uintptr_t)parent == node->parent) {
            node->matrix.rotation[0] = m->rotation[0];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[1] = m->rotation[1];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[2] = m->rotation[2];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[3] = m->rotation[3];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[4] = m->rotation[4];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[5] = m->rotation[5];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[6] = m->rotation[6];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[7] = m->rotation[7];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[8] = m->rotation[8];
        } else if (parent == 0 && node->parent != 0) {
            TransposeMatrix((SfMatrix32 *)(uintptr_t)node->parent, &inv);
            inv.translation[0] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[0];
            inv.translation[1] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[1];
            inv.translation[2] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[2];
            MulMatrix0(&inv, m, (SfMatrix32 *)(uintptr_t)frame->node);
        } else if (parent != 0 && node->parent == 0) {
            MulMatrix0(parent, m, (SfMatrix32 *)node);
        } else {
            MulMatrix0(parent, m, &tmp);
            TransposeMatrix((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent, &inv);
            inv.translation[0] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[0];
            inv.translation[1] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[1];
            inv.translation[2] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[2];
            MulMatrix0(&inv, &tmp, (SfMatrix32 *)(uintptr_t)frame->node);
        }
        ((SfFrameMatrixNode *)(uintptr_t)frame->node)->dirty_2c = 1;
    } else if (parent != 0) {
        MulMatrix0(parent, m, (SfMatrix32 *)frame);
    } else {
        ((SfMatrix32 *)frame)->rotation[0] = m->rotation[0];
        ((SfMatrix32 *)frame)->rotation[1] = m->rotation[1];
        ((SfMatrix32 *)frame)->rotation[2] = m->rotation[2];
        ((SfMatrix32 *)frame)->rotation[3] = m->rotation[3];
        ((SfMatrix32 *)frame)->rotation[4] = m->rotation[4];
        ((SfMatrix32 *)frame)->rotation[5] = m->rotation[5];
        ((SfMatrix32 *)frame)->rotation[6] = m->rotation[6];
        ((SfMatrix32 *)frame)->rotation[7] = m->rotation[7];
        ((SfMatrix32 *)frame)->rotation[8] = m->rotation[8];
    }
    ret = 0;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    return ret;
}