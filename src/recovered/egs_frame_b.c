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
    EGSGeometry_UnitVectorToRotationMatrix(unit, a1, a2);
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
    EGSGeometry_UnitVectorToRotationMatrix(unit, a1, matrix);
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
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, int32_t *direction, void *a3);
    int32_t position[4];
    int32_t direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, relative, (SfVector3 *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, relative, direction, a3);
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
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, int32_t *direction, void *a3);
    int32_t from[4], to[4], direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, 0, (SfVector3 *)from);
    if (result == 0)
        result = EGSFrameGetPosition(target, 0, (SfVector3 *)to);
    direction[0] = to[0] - from[0];
    direction[1] = to[1] - from[1];
    direction[2] = to[2] - from[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, 0, direction, a2);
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
        result = EGSFrameSetOrientation_WithReferenceUpDirection(frame, relative, direction, a3, a4);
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