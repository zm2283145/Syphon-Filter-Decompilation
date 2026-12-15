/* SF1 unit: egs_frame_b part 9 of 24 */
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


/* SF1 unit: egs_ports_b part 9 of 10 */
int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right, int32_t *distance)
{
    int32_t x = left[0] - right[0];
    int32_t z;
    int32_t sum;
    int32_t diff;
    int32_t half;
    int32_t quarter;

    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    *distance = sum;
    return 0;
}

int32_t EGSGeometry_RotationMatrixToAngleYXZ(const int16_t *m, int32_t *angles)
{
    int32_t x[4];
    int32_t y[4];
    int32_t z[4];
    int32_t r[4];

    x[0] = m[0];
    x[1] = m[3];
    x[2] = m[6];
    y[0] = m[1];
    y[1] = m[4];
    y[2] = m[7];
    z[0] = m[2];
    z[1] = m[5];
    z[2] = m[8];
    (void)y;
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)z, (uint32_t *)angles);
    if (!z[0] && !z[2])
        angles[1] = 0;
    else
        angles[1] = ratan2(z[0], z[2]);
    r[0] = angles[0];
    r[1] = angles[1];
    r[2] = 0;
    EGSGeometry_VectorReverseRotateYXZ(x, r, x);
    angles[2] = ratan2(x[1], x[0]);
    return 0;
}

int32_t EGSGeometry_PointProjectOnPlane(int32_t *point, int32_t *plane, int32_t *out)
{
    int32_t v[3];
    int32_t dist;
    int32_t *p = v;

    EGSGeometry_GetDistancePoint2Plane(point, plane, &dist);
    p[0] = EGSMathFIXMul(plane[4], dist);
    p[1] = EGSMathFIXMul(plane[5], dist);
    p[2] = EGSMathFIXMul(plane[6], dist);
    out[0] = point[0] - v[0];
    out[1] = point[1] - v[1];
    out[2] = point[2] - v[2];
    return 0;
}


/* SF1 unit: upstream_named_reuse part 25 of 30 */
sint32 EGSGeometry_GetFuzzyDistancePoint2Point(uint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800E0364u, "SCUS_942.40");
    sint32 v3;
    sint32 v4;
    sint32 v5;
    sint32 v6;
    sint32 v7;
    sint32 v8;
    sint32 v9;
    sint32 v10;
    sint32 v11;
    v3 = (sint32)(SF_UPSTREAM_R32(a1) - SF_UPSTREAM_R32(a2));
    if (v3 < 0)
        v3 = (sint32)(SF_UPSTREAM_R32(a2) - SF_UPSTREAM_R32(a1));
    v4 = (sint32)SF_UPSTREAM_R32(a1 + 4u);
    v5 = (sint32)SF_UPSTREAM_R32(a2 + 4u);
    v6 = (sint32)((uint32)v4 - (uint32)v5);
    if (v6 < 0)
        v6 = (sint32)((uint32)v5 - (uint32)v4);
    v7 = (sint32)SF_UPSTREAM_R32(a1 + 8u);
    v8 = (sint32)SF_UPSTREAM_R32(a2 + 8u);
    v9 = (sint32)((uint32)v7 - (uint32)v8);
    if (v9 < 0)
        v9 = (sint32)((uint32)v8 - (uint32)v7);
    if (v3 < v6)
    {
        v10 = v3;
        v3 = v6;
        v6 = v10;
    }
    if (v3 < v9)
    {
        v11 = v3;
        v3 = v9;
        v9 = v11;
    }
    SF_UPSTREAM_W32(a3, (uint32)v3 +
        (uint32)((sint32)((uint32)v6 + (uint32)v9) >> 2));
    return 0;
}


/* SF1 unit: counterpart_matches part 11 of 127 */
/* 0x800E03F8 */
int32_t EGSGeometryINT_GetDistancePoint2Line(int32_t *point, int32_t *line, int32_t *distance)
{
    int32_t delta[4];
    int32_t direction[4];
    int32_t along[4];
    int32_t foot[4];
    int32_t offset[4];
    int32_t dot;

    delta[0] = point[0] - line[0];
    delta[1] = point[1] - line[1];
    delta[2] = point[2] - line[2];
    GTEMath_VectorNormal((uint32_t)(uintptr_t)(line + 4), (uint32_t)(uintptr_t)direction);
    sfVectorDotFIX(delta, direction, &dot);
    along[0] = EGSMathFIXMul(direction[0], dot);
    along[1] = EGSMathFIXMul(direction[1], dot);
    along[2] = EGSMathFIXMul(direction[2], dot);
    foot[0] = line[0] + along[0];
    foot[1] = line[1] + along[1];
    foot[2] = line[2] + along[2];
    offset[0] = point[0] - foot[0];
    offset[1] = point[1] - foot[1];
    offset[2] = point[2] - foot[2];
    EGSMath_VectorModulus(offset, distance);
    return 0;
}

/* 0x800E06B8 */
int32_t EGSGeometry_GetOrientationPoint2Plane(int32_t *point, int32_t *plane, int32_t *side)
{
    extern void EGSMathFIX_VectorScaleForMultiplication(int32_t *in, int32_t *out);
    int32_t delta[4];
    int32_t normal[4];
    int32_t scaled[4];
    int32_t dot;
    int32_t sign;

    delta[0] = point[0] - plane[0];
    delta[1] = point[1] - plane[1];
    delta[2] = point[2] - plane[2];
    EGSMathFIX_VectorScaleForMultiplication(delta, scaled);
    EGSMathFIX_VectorScaleForMultiplication(plane + 4, normal);
    dot = EGSMathFIXMul(scaled[0], normal[0]) + EGSMathFIXMul(scaled[1], normal[1]) + EGSMathFIXMul(scaled[2], normal[2]);
    *side = dot;
    if (dot != 0) {
        sign = 1;
        if (dot < 0) {
            sign = -1;
        }
    } else {
        sign = 0;
    }
    *side = sign;
    return 0;
}

/* 0x800E0890 */
int32_t EGSGeometryFIX_VectorReflect(int32_t *vector, void *plane_normal, int32_t *reflected)
{
    int32_t normal[4];
    int32_t projected[4];
    int32_t dot;

    GTEMath_VectorNormal((uint32_t)(uintptr_t)plane_normal, (uint32_t)(uintptr_t)normal);
    sfVectorDotFIX(vector, normal, &dot);
    projected[0] = EGSMathFIXMul(normal[0], dot * 2);
    projected[1] = EGSMathFIXMul(normal[1], dot * 2);
    projected[2] = EGSMathFIXMul(normal[2], dot * 2);
    reflected[0] = vector[0] - projected[0];
    reflected[1] = vector[1] - projected[1];
    reflected[2] = vector[2] - projected[2];
    return 0;
}

/* 0x800E1D6C */
int32_t EGSGeometry_FaceGetNonUnitNormal(SfNormalFace *normal_face)
{
    extern void EGSMathFIX_VectorScaleForMultiplication(int32_t *in, int32_t *out);
    extern void OuterProduct12(void *a, void *b, void *c);
    uint8_t *face = (uint8_t *)normal_face;
    int32_t *v0 = (int32_t *)(face + 4);
    int32_t *v1 = (int32_t *)(face + 0x14);
    int32_t *v2 = (int32_t *)(face + 0x24);
    int32_t edge_a[4];
    int32_t edge_b[4];
    int32_t scaled_a[4];
    int32_t scaled_b[4];
    int32_t result;

    if ((uint32_t)(*(int32_t *)face - 3) < 2) {
        edge_a[0] = v2[0] - v1[0];
        edge_a[1] = v2[1] - v1[1];
        edge_a[2] = v2[2] - v1[2];
        edge_b[0] = v0[0] - v1[0];
        edge_b[1] = v0[1] - v1[1];
        edge_b[2] = v0[2] - v1[2];
        EGSMathFIX_VectorScaleForMultiplication(edge_a, scaled_a);
        EGSMathFIX_VectorScaleForMultiplication(edge_b, scaled_b);
        OuterProduct12(scaled_a, scaled_b, face + 0x44);
        face[0x54] = 0;
        result = 0;
    } else {
        result = 1;
    }
    return result;
}


/* SF1 unit: egs_frame_b part 15 of 24 */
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


/* SF1 unit: egs_ports_b2 part 2 of 10 */
/* EGSGeometry_VectorProjectOnPlane (from SF2 core_round37.c) */
uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first SF_REG("$16");
    register int32_t axis SF_REG("$4");
    register uint32_t coefficient SF_REG("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    SF_ASM("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    SF_ASM("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first;
    SF_ASM_VOLATILE("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = coefficient;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    SF_ASM_VOLATILE("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)dot);
    SF_ASM_VOLATILE("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)dot);
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

/* EGSGeometry_VectorReflectAboutUnitNormal (from SF2 core_round37.c) */
uint32_t EGSGeometry_VectorReflectAboutUnitNormal(const uint32_t *vector,
                                                 const uint32_t *normal,
                                                 uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first SF_REG("$16");
    register int32_t axis SF_REG("$4");
    register uint32_t coefficient SF_REG("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    SF_ASM("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    SF_ASM("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first << 1;
    SF_ASM_VOLATILE("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = first;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    SF_ASM_VOLATILE("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)(dot << 1));
    SF_ASM_VOLATILE("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)(dot << 1));
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}


/* SF1 unit: egs_ports_b2 part 8 of 10 */
/* EGSGeometry_VectorRotateYXZ / EGSGeometry_VectorReverseRotateYXZ (SIPHON.MAP): SF1 negates X/Z angles and four
 * off-diagonal matrix terms instead of SF2's plain rotation. */
int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output)
{
    SfMatrix32 m;
    SfRotAngles rot;
    SfMatrix32 *mp;

    if (vector[0] != 0 || vector[1] != 0 || vector[2] != 0) {
        rot.vx = -angles[0];
        rot.vy = angles[1];
        rot.vz = -angles[2];
        mp = &m;
        RotMatrixYXZ(&rot, mp);
        mp->rotation[1] = -mp->rotation[1];
        mp->rotation[3] = -mp->rotation[3];
        mp->rotation[5] = -mp->rotation[5];
        mp->rotation[7] = -mp->rotation[7];
        ApplyMatrixLV(mp, (const SfVector3 *)vector, (SfVector3 *)output);
        return 0;
    }
    *(SfRotVec *)output = *(SfRotVec *)vector;
    return 0;
}

int32_t EGSGeometry_VectorReverseRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output)
{
    SfMatrix32 m;
    SfRotAngles rot;
    SfMatrix32 *mp;

    if (vector[0] != 0 || vector[1] != 0 || vector[2] != 0) {
        rot.vx = -angles[0];
        rot.vy = angles[1];
        rot.vz = -angles[2];
        mp = &m;
        RotMatrixYXZ(&rot, mp);
        mp->rotation[1] = -mp->rotation[1];
        mp->rotation[3] = -mp->rotation[3];
        mp->rotation[5] = -mp->rotation[5];
        mp->rotation[7] = -mp->rotation[7];
        ApplyTransposeMatrixLV((uint32_t *)mp, (SfOffset4 *)vector, (SfOffset4 *)output);
        return 0;
    }
    *(SfRotVec *)output = *(SfRotVec *)vector;
    return 0;
}
int32_t EGSGeometry_AngleToVectorYX(int32_t *angles, int32_t *output)
{
    SfMatrix32 m;
    SfRotAngles rot;

    rot.vx = -angles[0];
    rot.vy = angles[1];
    rot.vz = -angles[2];
    RotMatrixYXZ(&rot, &m);
    m.rotation[1] = -m.rotation[1];
    m.rotation[3] = -m.rotation[3];
    m.rotation[5] = -m.rotation[5];
    m.rotation[7] = -m.rotation[7];
    output[0] = (int16_t)m.rotation[2];
    output[1] = (int16_t)m.rotation[5];
    output[2] = (int16_t)m.rotation[8];
    return 0;
}


/* SF1 unit: egs_ports_b2 part 5 of 10 */
/* EGSGeometryINT_VectorGetAngleFromXZPlane (SIPHON.MAP; same body as the SF2 match):
 * the horizontal length goes through a 2-word local addressed via a pointer. */
int32_t EGSGeometryINT_VectorGetAngleFromXZPlane(const int32_t *vector, int32_t *angle)
{
    int32_t length[2];
    int32_t *p = length;

    p[0] = SquareRoot0(vector[0] * vector[0] + vector[2] * vector[2]);
    *angle = -ratan2(vector[1], length[0]);
    return 0;
}


/* SF1 unit: geometry */
#include "sf/recovered.h"

/* Original mapped names are preserved; pointer layouts are authored views. */
SfOffset4 *ApplyTransposeMatrixLV(uint32_t *matrix, SfOffset4 *input, SfOffset4 *output);

int32_t EGSGeometry_ReverseTransformVector(SfOffset4 *input, uint32_t *matrix, SfOffset4 *output)
{
    ApplyTransposeMatrixLV(matrix, input, output);
    return 0;
}

#include "sf/recovered.h"

int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,uint32_t *output)
{
    int32_t horizontal;
    EGSMathFIX_VectorGetXZComponent(input,&horizontal);
#ifdef SF_PS1_MATCHING
    *output=0u-(uint32_t)ratan2((int32_t)input->word[1],horizontal);
#else
    /* The callback may change Y. Preserve the original post-call word read
     * and wrapping negation even for an arbitrary INT_MIN atan result. */
    *(volatile uint32_t *)output=0u-(uint32_t)ratan2((int32_t)((const volatile uint32_t *)input->word)[1],horizontal);
#endif
    return 0;
}

int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=(uint32_t)ratan2((int32_t)input->word[0],(int32_t)input->word[2]);
#else
    int32_t x=(int32_t)((const volatile uint32_t *)input->word)[0];
    int32_t z=(int32_t)((const volatile uint32_t *)input->word)[2];
    *(volatile uint32_t *)output=(uint32_t)ratan2(x,z);
#endif
    return 0;
}

/* SF1 unit: egs_frame_b part 23 of 24 */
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


/* SF1 unit: egs_frame_b part 7 of 24 */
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


/* SF1 unit: egs_frame_b part 5 of 24 */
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


/* SF1 unit: egs_frame_b part 21 of 24 */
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


/* SF1 unit: egs_frame_b part 11 of 24 */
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


/* SF1 unit: demo_map_matches part 28 of 270 */
/* 0x800E1480: EGSGeometry_AngleInterpolate (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Steps a 12-bit angle toward a target by a fixed-point fraction (mode 0) or a fixed step (mode 1), taking the shorter way round, and returns whether the target was reached. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometry_AngleInterpolate(int32_t from, int32_t to, int32_t step, uint8_t mode, int32_t *out, int32_t *remain)
{
    int32_t d = to - from;

    if (d > 0x800) {
        d -= 0x1000;
    } else if (d < -0x800) {
        d += 0x1000;
    }
    if (mode == 1) {
        *out = EGSMathFIXMul(d, step);
    } else {
        step = abs(step);
        if (d >= 0) {
            if (d < step) {
                *out = d;
            } else {
                *out = step;
            }
        } else if (-d < step) {
            *out = d;
        } else {
            *out = -step;
        }
    }
    *remain = d - *out;
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 96 of 270 */
/* 0x800E154C: EGSGeometryFIX_VectorSplitAlongAxis (authored name; counterpart unnamed in both MAPs). Splits a 3-vector into its component along a unit vector (the FIX dot product times the unit vector, via sfVectorDotFIX and EGSMathFIXMul) and the remaining component across it; returns 0. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometryFIX_VectorSplitAlongAxis(int32_t *vector, SfFixVector3 *unit, SfFixVector3 *along, SfFixVector3 *across)
{
    int32_t dot;

    sfVectorDotFIX(vector, &unit->x, &dot);
    along->x = EGSMathFIXMul(unit->x, dot);
    along->y = EGSMathFIXMul(unit->y, dot);
    along->z = EGSMathFIXMul(unit->z, dot);
    across->x = vector[0] - along->x;
    across->y = vector[1] - along->y;
    across->z = vector[2] - along->z;
    return 0;
}
#endif


/* SF1 unit: counterpart_matches part 17 of 127 */
/* 0x800E18B4 */
int32_t EGSGeometryFIX_VectorProjectOnPlaneAlongY(int32_t *point, int32_t *normal, int32_t *out)
{
    typedef struct SfFixVector { int32_t x; int32_t y; int32_t z; int32_t pad; } SfFixVector;
    extern void OuterProduct12(void *a, void *b, void *c);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    SfFixVector up = { 0, 0x1000, 0, 0 };
    SfFixVector across;
    SfFixVector slope;
    int32_t scaled;
    int32_t ax;
    int32_t product;
    int32_t divisor;
    int32_t az;

    OuterProduct12(&up, point, &across);
    OuterProduct12(&across, normal, &slope);
    out[0] = point[0];
    out[2] = point[2];
    ax = slope.x;
    if (ax != 0 || slope.z != 0) {
        az = slope.z;
        if (ax < 0) ax = -ax;
        if (az < 0) az = -az;
        ax = ax < az;
        if (!ax) {
            product = EGSMathFIXMul(out[0], slope.y);
            divisor = slope.x;
        } else {
            product = EGSMathFIXMul(out[2], slope.y);
            divisor = slope.z;
        }
        /* Retail keeps the product in an addressable stack slot. */
        *(&scaled) = product;
        out[1] = EGSMathFIXDiv(scaled, divisor);
    } else {
        out[1] = 0;
    }
    return 0;
}


/* SF1 unit: demo_map_matches part 114 of 270 */
/* 0x800E19F0: EGSGeometry_VectorAlignAlongPlane (prototype and demo SIPHON.MAP name EGSGeometry_VectorAlignAlongPlane (prototype 0x800DB578, demo 0x800E0D10); kept as EGSGeometry_VectorAlignAlongPlane because existing callers bind it under this name). Aligns a vector along a plane: removes the component along the unit normal (FIX dot product via sfVectorDotFIX), returns 1 with a zero output when nothing remains, otherwise normalises the remainder (GTEMath_VectorNormal) and rescales it to the input's length (EGSMath_VectorModulus); returns 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometry_VectorAlignAlongPlane(int32_t *vector, SfFixVector3 *normal, int32_t *output)
{
    int32_t d[4];
    int32_t proj[4];
    int32_t *o = proj;
    int32_t dot;
    int32_t len;

    sfVectorDotFIX(vector, &normal->x, &dot);
    o[0] = EGSMathFIXMul(normal->x, dot);
    o[1] = EGSMathFIXMul(normal->y, dot);
    o[2] = EGSMathFIXMul(normal->z, dot);
    d[0] = vector[0] - proj[0];
    d[1] = vector[1] - proj[1];
    d[2] = vector[2] - proj[2];
    if (d[0] == 0 && d[1] == 0 && d[2] == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        return 1;
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)d, (uint32_t)(uintptr_t)d);
    EGSMath_VectorModulus(vector, &len);
    output[0] = EGSMathFIXMul(d[0], len);
    output[1] = EGSMathFIXMul(d[1], len);
    output[2] = EGSMathFIXMul(d[2], len);
    return 0;
}
#endif


/* SF1 unit: claude_main_r5 part 3 of 17 */
/* 0x800E1B60: EGSGeometryFIX_PlaneGetUnitUphillGradient (prototype MAP name EGSGeometryFIX_PlaneGetUnitUphillGradient, paired by opcode shape; UnfilteredSyphon egsgeom.c). Unit uphill gradient of a plane from its unit normal: y = sqrt(1 - ny*ny), x and z = -n.x*ny / y and -n.z*ny / y (zero when y is 0). EGSMathFIX_ValueMultiply is the prototype's product-into-local helper, written as a local macro. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometryFIX_PlaneGetUnitUphillGradient(int32_t *normal, int32_t *out)
{
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
#define EGSMathFIX_ValueMultiply(a, b, r) (*(r) = EGSMathFIXMul((a), (b)))
    int32_t sq;
    int32_t tmp;

    EGSMathFIX_ValueMultiply(normal[1], normal[1], &sq);
    EGSMathFIX_ValueSquareRoot(0x1000 - sq, (uint32_t *)&out[1]);
    if (out[1] == 0) {
        out[0] = 0;
        out[2] = 0;
    } else {
        EGSMathFIX_ValueMultiply(-normal[0], normal[1], &tmp);
        out[0] = EGSMathFIXDiv(tmp, out[1]);
        EGSMathFIX_ValueMultiply(-normal[2], normal[1], &tmp);
        out[2] = EGSMathFIXDiv(tmp, out[1]);
    }
    return 0;
#undef EGSMathFIX_ValueMultiply
}
#endif




/* SF1 unit: claude_mainb_r14 */
/* Claude SF1 matcher B round 14 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started from
   its MrSapps/UnfilteredSyphon prototype counterpart where one exists. */
#include "sf/recovered.h"

/* 0x800E1C18: EGSGeometryINT_PlaneGetY (prototype SIPHON.MAP name EGSGeometryINT_PlaneGetY; UnfilteredSyphon egsgeom.c). Height of the plane given by an origin and two edge vectors at the XZ position of a point (Cramer's rule): det = ax*bz - az*bx; returns 7 and the point's own y when det is 0, else y = oy + (ay*u + by*v) / det and returns 0. Plain C, the prototype body as written, with the vectors typed as SfFixVector3 (x, y, z). --expand-div for the checked division. Previously HELD (2026-12-06) as a sealed closure, not for any steering construct. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometryINT_PlaneGetY(SfFixVector3 *origin, SfFixVector3 *e0, SfFixVector3 *e1, SfFixVector3 *p, int32_t *y)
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

/* SF1 unit: claude_mainb_r13_forced part 2 of 2 */
/* 0x800E1E64: EGSGeometryINT_PointProjectOnFacePlaneAlongY (SIPHON.MAP name; prototype egsgeom.c). Projects a point onto a triangle face's plane along Y: edge vectors from vertex 1, the 2x2 determinant n.vx and the two cross terms, then *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx and *ok = 1 when n.vx != 0, else *ok = 0; returns 0. FORCED (duplicate_alias + shaping_local, 3 constructs, as in the prototype reconstruction): n.vx and n.vz are written through an int32_t view of n and n.vy through a pointer local, so the scheduler keeps retail's store order and registers. Natural best 63/104 words. Note: the sibling 0x800E1C18 is HELD by the owner for an aliased store; this row is delivered FORCED and flags the same family for the owner's decision. Point and face are block-scope struct views through #defines over the parameters (borderline, MAIN convention). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int EGSGeometryINT_PointProjectOnFacePlaneAlongY(void *point, void *face_view, uint8_t *ok, int32_t *y)
{
    typedef struct { int32_t vx, vy, vz, pad; } GeoVector;
    typedef struct { int32_t type; GeoVector v[3]; } GeoFace;
#define p ((GeoVector *)point)
#define face ((GeoFace *)face_view)
    GeoVector o;
    GeoVector e0;
    GeoVector e1;
    GeoVector n;
    uint8_t hit;

    o = face->v[1];
    e0.vx = face->v[2].vx - face->v[1].vx;
    e0.vy = face->v[2].vy - face->v[1].vy;
    e0.vz = face->v[2].vz - face->v[1].vz;
    e1.vx = face->v[0].vx - face->v[1].vx;
    e1.vy = face->v[0].vy - face->v[1].vy;
    e1.vz = face->v[0].vz - face->v[1].vz;
    /* FORCED: duplicate_alias - n.vx and n.vz are written through an int32_t view of n, and shaping_local q - n.vy is written through
     * a pointer local (a plain, not in-struct store), so sched keeps retail's store order and registers. Natural form (n.vx/n.vy/n.vz =): 63/104 words. */
    ((int32_t *)&n)[0] = e1.vx * e0.vz - e1.vz * e0.vx;
    {
        int32_t *q = &n.vy;

        *q = (p->vz - o.vz) * e1.vx - (p->vx - o.vx) * e1.vz;
    }
    ((int32_t *)&n)[2] = (p->vx - o.vx) * e0.vz - (p->vz - o.vz) * e0.vx;
    if (n.vx != 0) {
        *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx;
        hit = 1;
    } else {
        hit = 0;
    }
    *ok = hit;
    return 0;
#undef p
#undef face
}
#endif

/* 0x800E2004: EGSGeometryINT_PointProjectOnPlaneAlongY (SIPHON.MAP name; prototype egsgeom.c). Projects a point onto a plane (point + normal) along Y: picks the dominant normal axis (|n| max) to build two in-plane edge vectors, the 2x2 determinant n.vx and the two cross terms, then *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx and *ok = 1 when n.vx != 0, else *ok = 0; returns 0. FORCED (duplicate_alias + shaping_local, 3 constructs, as in the prototype reconstruction): n.vx and n.vz are written through an int32_t view of n and n.vy through a pointer local, so the scheduler keeps retail's store order and registers. Natural best 115/156 words. Note: the sibling 0x800E1C18 is HELD by the owner for an aliased store; this row is delivered FORCED and flags the same family for the owner's decision. Point and face are block-scope struct views through #defines over the parameters (borderline, MAIN convention). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/egsgeom.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int EGSGeometryINT_PointProjectOnPlaneAlongY(void *point, void *plane_view, uint8_t *ok, int32_t *y)
{
    typedef struct { int32_t vx, vy, vz, pad; } GeoVector;
    typedef struct { GeoVector point; GeoVector normal; } GeoPlane;
#define p ((GeoVector *)point)
#define plane ((GeoPlane *)plane_view)
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    GeoVector o;
    GeoVector e0;
    GeoVector e1;
    GeoVector n;
    int32_t ax, ay, az, max;
    uint8_t hit;

    o = plane->point;
    n = plane->normal;
    ax = ABS(n.vx);
    ay = ABS(n.vy);
    az = ABS(n.vz);
    max = MAX(ax, MAX(ay, az));
    if (max == ax) {
        e0.vz = 0;
        e1.vy = 0;
        e0.vx = -n.vy;
        e0.vy = n.vx;
        e1.vx = -n.vz;
        e1.vz = n.vx;
    } else if (max == ay) {
        e0.vx = 0;
        e1.vz = 0;
        e0.vy = -n.vz;
        e0.vz = n.vy;
        e1.vx = n.vy;
        e1.vy = -n.vx;
    } else {
        e0.vy = 0;
        e1.vx = 0;
        e0.vx = n.vz;
        e0.vz = -n.vx;
        e1.vy = n.vz;
        e1.vz = -n.vy;
    }
    /* FORCED: duplicate_alias - n.vx and n.vz are written through an int32_t view of n, and shaping_local q - n.vy is written through
     * a pointer local (a plain, not in-struct store), so sched keeps retail's store order and registers. Natural form (n.vx/n.vy/n.vz =): 115/156 words. */
    ((int32_t *)&n)[0] = e1.vx * e0.vz - e1.vz * e0.vx;
    {
        int32_t *q = &n.vy;

        *q = (p->vz - o.vz) * e1.vx - (p->vx - o.vx) * e1.vz;
    }
    ((int32_t *)&n)[2] = (p->vx - o.vx) * e0.vz - (p->vz - o.vz) * e0.vx;
    if (n.vx != 0) {
        *y = o.vy + (n.vy * e0.vy + n.vz * e1.vy) / n.vx;
        hit = 1;
    } else {
        hit = 0;
    }
    *ok = hit;
    return 0;
#undef p
#undef plane
#undef ABS
#undef MAX
}
#endif

/* SF1 unit: egs_frame_b part 2 of 24 */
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


/* SF1 unit: egs_frame_b part 13 of 24 */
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


/* SF1 unit: claude_main_r10 */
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

/* SF1 unit: counterpart_matches part 33 of 127 */
/* 0x800E2E98: EGSGeometry_GetIntersectRaySegment2UnrotBox (prototype MAP name).
   Intersects a ray segment (origin + direction) with an axis-aligned box,
   returning the entry point and face normal of the first face hit. Built with
   --expand-div (zero/overflow divide traps). */
int32_t EGSGeometry_GetIntersectRaySegment2UnrotBox(void *ray_view, int32_t *box_view, int32_t margin, uint8_t *hit, void *point_view, void *normal_view)
{
    typedef struct SfRayBoxVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfRayBoxVec;
    typedef struct SfRayBoxPair { SfRayBoxVec a; SfRayBoxVec b; } SfRayBoxPair;
    SfRayBoxPair *ray_in = (SfRayBoxPair *)ray_view;
    SfRayBoxPair *box_in = (SfRayBoxPair *)box_view;
    SfRayBoxVec *out_point = (SfRayBoxVec *)point_view;
    SfRayBoxVec *out_normal = (SfRayBoxVec *)normal_view;
    SfRayBoxPair ray;
    SfRayBoxPair box;
    SfRayBoxVec tip;
    SfRayBoxVec ends[2];
    SfRayBoxPair bounds;
    SfRayBoxVec at;
    uint8_t side;
    int32_t inner;
    int32_t num;
    int32_t den;

    ray = *ray_in;
    box = *box_in;
    tip.x = ray.a.x + ray.b.x;
    tip.y = ray.a.y + ray.b.y;
    tip.z = ray.a.z + ray.b.z;
    out_point->x = out_point->y = out_point->z = 0;
    ends[0] = ray.a;
    ends[1] = tip;
    EGSGeometry_GetBoundingBox(ends, (void *)2, (int32_t *)&bounds);
    inner = abs(margin);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox((int32_t *)&bounds, (int32_t *)box_in, margin, hit);
    if (*hit == 0)
        return 0;
    *hit = 0;
    if (box_in->a.x + inner < ray.a.x && ray.a.x < box_in->b.x - inner
        && box_in->a.y + inner < ray.a.y && ray.a.y < box_in->b.y - inner
        && box_in->a.z + inner < ray.a.z && ray.a.z < box_in->b.z - inner)
        return 0;

    if (ray.b.x > 0 && box.a.x + margin >= ray.a.x && tip.x >= box.a.x - margin) {
        at.x = box.a.x;
        out_normal->x = -0x1000;
        out_normal->y = 0;
        out_normal->z = 0;
        side = 1;
    } else if (ray.b.x < 0 && ray.a.x >= box.b.x - margin && box.b.x + margin >= tip.x) {
        at.x = box.b.x;
        out_normal->x = 0x1000;
        out_normal->y = 0;
        out_normal->z = 0;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.x - ray.a.x;
        den = ray.b.x;
        at.y = ray.a.y + ray.b.y * num / den;
        at.z = ray.a.z + ray.b.z * num / den;
        if (at.y >= box.a.y - margin && box.b.y + margin >= at.y
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z)
            goto hit_found;
    }

    if (ray.b.y > 0 && box.a.y + margin >= ray.a.y && tip.y >= box.a.y - margin) {
        at.y = box.a.y;
        out_normal->x = 0;
        out_normal->y = -0x1000;
        out_normal->z = 0;
        side = 1;
    } else if (ray.b.y < 0 && ray.a.y >= box.b.y - margin && box.b.y + margin >= tip.y) {
        at.y = box.b.y;
        out_normal->x = 0;
        out_normal->y = 0x1000;
        out_normal->z = 0;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.y - ray.a.y;
        den = ray.b.y;
        at.x = ray.a.x + ray.b.x * num / den;
        at.z = ray.a.z + ray.b.z * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z)
            goto hit_found;
    }

    if (ray.b.z > 0 && box.a.z + margin >= ray.a.z && tip.z >= box.a.z - margin) {
        at.z = box.a.z;
        out_normal->x = 0;
        out_normal->y = 0;
        out_normal->z = -0x1000;
        side = 1;
    } else if (ray.b.z < 0 && ray.a.z >= box.b.z - margin && box.b.z + margin >= tip.z) {
        at.z = box.b.z;
        out_normal->x = 0;
        out_normal->y = 0;
        out_normal->z = 0x1000;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.z - ray.a.z;
        den = ray.b.z;
        at.x = ray.a.x + ray.b.x * num / den;
        at.y = ray.a.y + ray.b.y * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.y >= box.a.y - margin && box.b.y + margin >= at.y)
            goto hit_found;
    }
    return 0;

hit_found:
    *hit = 1;
    *out_point = at;
    return 0;
}

/* 0x800E35F4: EGSGeometry_IsIntersectLineSegment2UnrotBox (prototype MAP name).
   Tests whether a line segment touches an axis-aligned box (with an absolute
   margin), checking both endpoints and then each pair of box faces. Built with
   --expand-div. */
int32_t EGSGeometry_IsIntersectLineSegment2UnrotBox(void *segment_view, int32_t *box_view, int32_t margin, uint8_t *hit)
{
    typedef struct SfLineBoxVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfLineBoxVec;
    typedef struct SfLineBoxPair { SfLineBoxVec a; SfLineBoxVec b; } SfLineBoxPair;
    SfLineBoxPair seg;
    SfLineBoxPair box;
    SfLineBoxVec tip;
    SfLineBoxVec ends[2];
    SfLineBoxPair bounds;
    SfLineBoxVec at;
    uint8_t side;
    int32_t num;
    int32_t den;

    seg = *(SfLineBoxPair *)segment_view;
    box = *(SfLineBoxPair *)box_view;
    margin = abs(margin);
    tip.x = seg.a.x + seg.b.x;
    tip.y = seg.a.y + seg.b.y;
    tip.z = seg.a.z + seg.b.z;
    ends[0] = seg.a;
    ends[1] = tip;
    EGSGeometry_GetBoundingBox(ends, (void *)2, (int32_t *)&bounds);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox((int32_t *)&bounds, box_view, margin, hit);
    if (*hit == 0)
        return 0;
    *hit = 0;
    EGSGeometry_IsIntersectPoint2UnrotBox(&seg.a, box_view, (void *)(uintptr_t)margin, hit);
    if (*hit == 1)
        return 0;
    EGSGeometry_IsIntersectPoint2UnrotBox(&tip, box_view, (void *)(uintptr_t)margin, hit);
    if (*hit == 1)
        return 0;

    if (seg.b.x > 0
        && ((box.a.x + margin >= seg.a.x && tip.x >= box.a.x - margin)
            || (box.a.x + margin >= tip.x && seg.a.x >= box.a.x - margin))) {
        at.x = box.a.x;
        side = 1;
    } else if (seg.b.x < 0
        && ((seg.a.x >= box.b.x - margin && box.b.x + margin >= tip.x)
            || (tip.x >= box.b.x - margin && box.b.x + margin >= seg.a.x))) {
        at.x = box.b.x;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.x - seg.a.x;
        den = seg.b.x;
        at.y = seg.a.y + seg.b.y * num / den;
        at.z = seg.a.z + seg.b.z * num / den;
        if (at.y >= box.a.y - margin && box.b.y + margin >= at.y
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z) {
            *hit = 1;
            return 0;
        }
    }

    if (seg.b.y > 0
        && ((box.a.y + margin >= seg.a.y && tip.y >= box.a.y - margin)
            || (box.a.y + margin >= tip.y && seg.a.y >= box.a.y - margin))) {
        at.y = box.a.y;
        side = 1;
    } else if (seg.b.y < 0
        && ((seg.a.y >= box.b.y - margin && box.b.y + margin >= tip.y)
            || (tip.y >= box.b.y - margin && box.b.y + margin >= seg.a.y))) {
        at.y = box.b.y;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.y - seg.a.y;
        den = seg.b.y;
        at.x = seg.a.x + seg.b.x * num / den;
        at.z = seg.a.z + seg.b.z * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z) {
            *hit = 1;
            return 0;
        }
    }

    if (seg.b.z > 0
        && ((box.a.z + margin >= seg.a.z && tip.z >= box.a.z - margin)
            || (box.a.z + margin >= tip.z && seg.a.z >= box.a.z - margin))) {
        at.z = box.a.z;
        side = 1;
    } else if (seg.b.z < 0
        && ((seg.a.z >= box.b.z - margin && box.b.z + margin >= tip.z)
            || (tip.z >= box.b.z - margin && box.b.z + margin >= seg.a.z))) {
        at.z = box.b.z;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.z - seg.a.z;
        den = seg.b.z;
        at.x = seg.a.x + seg.b.x * num / den;
        at.y = seg.a.y + seg.b.y * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.y >= box.a.y - margin && box.b.y + margin >= at.y) {
            *hit = 1;
            return 0;
        }
    }
    return 0;
}


