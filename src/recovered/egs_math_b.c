#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"
#ifndef SF_PS1_MATCHING
#ifndef abs
#define abs(x) ((x) < 0 ? -(x) : (x)) /* host: no C library; gcc 2.7.2 treats abs as a builtin */
#endif
#endif

/* Retail MAIN vector-length helpers, camera projection setters and SaveCreateContinue
 * (main-b batch 14). Same bodies as the SF2/SF3 matches, written with SF1 declarations;
 * names from SIPHON.MAP (iSaveCreateContinue: the SF2/SF3 SYPHON.MAP name of the static
 * interrupt routine queued by SaveCreateContinue). SfClipVector is an authored view. */

int32_t EGSMathFIX_VectorScaleToLength(int32_t *vec, int32_t length, int32_t *out)
{
    int32_t v[3];
    int32_t mod;
    int32_t *p = v;

    EGSMath_VectorModulus(vec, &mod);
    if (mod != 0) {
        p[0] = sf_EGSMathFIXDiv(vec[0], (uint32_t)mod);
        p[1] = sf_EGSMathFIXDiv(vec[1], (uint32_t)mod);
        p[2] = sf_EGSMathFIXDiv(vec[2], (uint32_t)mod);
        out[0] = EGSMathFIXMul(v[0], length);
        out[1] = EGSMathFIXMul(v[1], length);
        out[2] = EGSMathFIXMul(v[2], length);
        return 0;
    }
    return 7;
}

int32_t EGSMathFIX_VectorClipToLength(SfClipVector *v, int32_t max, SfClipVector *out)
{
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = sf_EGSMathFIXDiv(v->vx, (uint32_t)len);
            out->vy = sf_EGSMathFIXDiv(v->vy, (uint32_t)len);
            out->vz = sf_EGSMathFIXDiv(v->vz, (uint32_t)len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}

int32_t EGSMathINT_VectorClipToLength(SfClipVector *v, int32_t max, SfClipVector *out)
{
    int32_t len;

    if (max == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
    } else {
        EGSMath_VectorModulus(v, &len);
        max = abs(max);
        if (max < len) {
            out->vx = sf_EGSMathFIXDiv(v->vx, (uint32_t)len);
            out->vy = sf_EGSMathFIXDiv(v->vy, (uint32_t)len);
            out->vz = sf_EGSMathFIXDiv(v->vz, (uint32_t)len);
            out->vx = EGSMathFIXMul(out->vx, max);
            out->vy = EGSMathFIXMul(out->vy, max);
            out->vz = EGSMathFIXMul(out->vz, max);
        } else {
            *out = *v;
        }
    }
    return 0;
}

int32_t EGSCameraSetProjectionAngle(uint8_t *camera, int32_t angle)
{
    int32_t distance;
    int32_t error;

    if ((error = EGSDisplayProjectionAngleToDistance(angle, &distance)) != 0)
        return error;
    *(int16_t *)(camera + 4) = (int16_t)distance;
    return 0;
}

int32_t EGSCameraView(void)
{
    return 0;
}

int32_t SaveCreateContinue(void)
{
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)iSaveCreateContinue, 2, 0xe0c00000);
    return 1;
}

/* EGSMath_MatrixInvert / EGSMath_VectorApplyReverseMatrix (SIPHON.MAP), the SF2 math_matrix_inverse.c
 * bodies on SF1 declarations. Host builds keep the registered GetMatrix dependency boundary
 * (tools/host_compat/frame_matrix_dependencies.c and its contract variants) as the native
 * EGSMath_MatrixInvert owner, so the matched body is compiled for the PS1 build only. */
#ifdef SF_PS1_MATCHING
int32_t EGSMath_MatrixInvert(const SfFrame *input, SfMatrix32 *output)
{
    SfVector3 translation;

    TransposeMatrix((SfMatrix32 *)(uintptr_t)input, output);
    output->translation[0] = input->x_14;
    output->translation[1] = input->y_18;
    output->translation[2] = input->z_1c;
    translation.word[0] = input->x_14;
    translation.word[1] = input->y_18;
    translation.word[2] = input->z_1c;
    translation.word[0] = 0u - translation.word[0];
    translation.word[1] = 0u - translation.word[1];
    translation.word[2] = 0u - translation.word[2];
    ApplyMatrixLV(output, &translation, &translation);
    output->translation[0] = translation.word[0];
    output->translation[1] = translation.word[1];
    output->translation[2] = translation.word[2];
    return 0;
}
#endif

int32_t EGSMath_VectorApplyReverseMatrix(void *vector, void *matrix, void *output)
{
    SfMatrix32 inverse;

    EGSMath_MatrixInvert((const SfFrame *)matrix, &inverse);
    ApplyMatrixLV(&inverse, (const SfVector3 *)vector, (SfVector3 *)output);
    ((SfVector3 *)output)->word[0] += inverse.translation[0];
    ((SfVector3 *)output)->word[1] += inverse.translation[1];
    ((SfVector3 *)output)->word[2] += inverse.translation[2];
    return 0;
}

/* EGSMathFIX_VectorModulus (SIPHON.MAP): fast fixed-point vector length estimate: sort the absolute components
 * so the largest is first, then largest + (other two) / 4. */
int32_t EGSMathFIX_VectorModulus(int32_t *v, int32_t *out)
{
    int32_t t[3];
    int32_t b, c;

    t[0] = v[0] >= 0 ? v[0] : -v[0];
    b = v[1] >= 0 ? v[1] : -v[1];
    c = v[2] >= 0 ? v[2] : -v[2];
    t[1] = b;
    t[2] = c;
    if (t[0] < t[1]) {
        int32_t s = t[0];
        t[0] = t[1];
        t[1] = s;
    }
    if (t[0] < t[2]) {
        int32_t s = t[0];
        t[0] = t[2];
        t[2] = s;
    }
    *out = t[0] + ((t[1] + t[2]) >> 2);
    return 1;
}

/* EGSMath_VectorApplyMatrix (SIPHON.MAP; SF2 EGSGeometry_TransformPoint source): rotate the vector by the matrix
 * (ApplyMatrixLV) and add its translation. */
int32_t EGSMath_VectorApplyMatrix(const SfVector3 *input, SfMatrix32 *matrix, SfVector3 *output)
{
    ApplyMatrixLV(matrix, input, output);
    output->word[0] += matrix->translation[0];
    output->word[1] += matrix->translation[1];
    output->word[2] += matrix->translation[2];
    return 0;
}

int32_t EGSMath_VectorModulus(void *source, int32_t *out)
{
#define SF_MODULUS_COMPONENT(i) (((int32_t *)source)[i])
    SfRotVec sq = { 0, 0, 0, 0 };
    SfRotVec origin = { 0, 0, 0, 0 };

    if (sfModulusAbs(SF_MODULUS_COMPONENT(0)) > 1712317 || sfModulusAbs(SF_MODULUS_COMPONENT(1)) > 1712317 || sfModulusAbs(SF_MODULUS_COMPONENT(2)) > 1712317) {
        EGSGeometry_GetFuzzyDistancePoint2Point(SF_UPSTREAM_GUEST_ADDRESS(&origin), SF_UPSTREAM_GUEST_ADDRESS(source), SF_UPSTREAM_GUEST_ADDRESS(out));
        return 0;
    }
    if (sfModulusAbs(SF_MODULUS_COMPONENT(0)) >= 26755 || sfModulusAbs(SF_MODULUS_COMPONENT(1)) >= 26755 || sfModulusAbs(SF_MODULUS_COMPONENT(2)) >= 26755) {
        if (SF_MODULUS_COMPONENT(0) != 0)
            sq.vx = EGSMathFIXMul(SF_MODULUS_COMPONENT(0), SF_MODULUS_COMPONENT(0));
        if (SF_MODULUS_COMPONENT(1) != 0)
            sq.vy = EGSMathFIXMul(SF_MODULUS_COMPONENT(1), SF_MODULUS_COMPONENT(1));
        if (SF_MODULUS_COMPONENT(2) != 0)
            sq.vz = EGSMathFIXMul(SF_MODULUS_COMPONENT(2), SF_MODULUS_COMPONENT(2));
        *out = SquareRoot12((int32_t)((uint32_t)sq.vx + (uint32_t)sq.vy + (uint32_t)sq.vz));
    } else {
        *out = SquareRoot0((int32_t)((uint32_t)SF_MODULUS_COMPONENT(0) * (uint32_t)SF_MODULUS_COMPONENT(0) + (uint32_t)SF_MODULUS_COMPONENT(1) * (uint32_t)SF_MODULUS_COMPONENT(1) + (uint32_t)SF_MODULUS_COMPONENT(2) * (uint32_t)SF_MODULUS_COMPONENT(2)));
    }
#undef SF_MODULUS_COMPONENT
    return 0;
}