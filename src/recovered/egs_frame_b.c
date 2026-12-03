#include "sf/recovered.h"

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
