#include "sf/recovered.h"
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

