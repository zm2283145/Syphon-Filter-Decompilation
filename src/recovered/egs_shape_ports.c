#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#endif
#ifndef SF_PS1_MATCHING
#define EGSMathFIXDiv(dividend, divisor) sf_EGSMathFIXDiv((dividend), (uint32_t)(divisor))
#endif

/* EGS engine routines whose retail bodies share an exact relocation-masked
   instruction shape with already matched routines of the same engine
   (see tools/sweep_clone.py). */

/* 0x800C7940: same instruction shape as this executable EGSMemSetHeap at 0x800DE4EC. Retail name unknown. */
void unidentified_code_800C7940(uint32_t address)
{
    extern uint32_t SfWord_80116474;
    SfWord_80116474 = address;
}

/* 0x800CB424: same instruction shape as Syphon Filter 2 (SCUS-94451) EGSDisplayTransformWorldPointToScreen at 0x80015B6C. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (order). */
int32_t EGSDisplayTransformWorldPointToScreen(int32_t *world, void *camera_, int32_t *out)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfMat;
    typedef struct { void *frame; uint16_t focal; } SfProjCam;
#ifdef SF_PS1_MATCHING
    extern uint32_t GetResolution_l(int16_t *w, int16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
#else
    uint32_t (*const GetResolution_l)(int16_t *w, int16_t *h) = (uint32_t (*)(int16_t *w, int16_t *h))EGSDeviceGraphicsGetResolution;
#endif
#ifdef SF_PS1_MATCHING
    extern int32_t GetMatrix_l(void *frame, void *relative, SfMat *m) __asm__("EGSFrameGetMatrix");
#else
    int32_t (*const GetMatrix_l)(void *frame, void *relative, SfMat *m) = (int32_t (*)(void *frame, void *relative, SfMat *m))EGSFrameGetMatrix;
#endif
#ifdef SF_PS1_MATCHING
    extern int ReverseTransform_l(int32_t *point, SfMat *m, int32_t *out) __asm__("EGSGeometry_ReverseTransformPoint");
#else
    int (*const ReverseTransform_l)(int32_t *point, SfMat *m, int32_t *out) = (int (*)(int32_t *point, SfMat *m, int32_t *out))EGSGeometry_ReverseTransformPoint;
#endif
#define camera ((SfProjCam *)camera_)
    SfMat m;
    int16_t w;
    int16_t h;
    int32_t v;

    GetResolution_l(&w, &h);
    GetMatrix_l(camera->frame, 0, &m);
    ReverseTransform_l(world, &m, out);
    if (w == 0 || out[2] == 0)
        return 7;
    out[0] = EGSMathFIXMul(*&v = EGSMathFIXDiv(out[0], out[2]), camera->focal);
    v = EGSMathFIXDiv(out[1], out[2]);
    v = v * (h << 2) / (w * 3);
    out[1] = EGSMathFIXMul(v, camera->focal);
    return 1;
#undef camera
}

/* 0x800CD790: same instruction shape as this executable EGSDisplayPointSourceOff at 0x800cd68c. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (order). */
uint32_t EGSDisplayFlashlightOff(uint32_t slot)
{
    uint32_t node;
    node = SF_POINT_CONTROL(slot)->node;
    if (!node)
        return 0;
    EGSListRemove(gFlashlightList, node);
    SF_POINT_CONTROL(slot)->node = 0;
    return 1;
}

/* 0x800CDB54: same instruction shape as Syphon Filter 2 (SCUS-94451) ssXAAttenuate at 0x800B2694. Retail name unknown. */
void sub_800CDB54(uint32_t value)
{
    extern int16_t SfHalf_80116484;
    SfHalf_80116484 = value;
}

/* 0x800D9F50: same instruction shape as this executable EGSMath_VectorApplyRotationMatrix at 0x800D9E9C. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (order). */
int32_t EGSMath_VectorApplyReverseRotationMatrix(SfVec4 *vector, SfMatrix32 *matrix, SfVec4 *output)
{
    int32_t *m = (int32_t *)matrix;
    int32_t *id = pEGSMathIdentityMatrix;

    if (m[0] == id[0] && m[1] == id[1] && m[2] == id[2] && m[3] == id[3]
        && ((int16_t *)m)[8] == ((int16_t *)id)[8])
        *output = *vector;
    else
        ApplyTransposeMatrixLV((void *)matrix, (void *)vector, (void *)output);
    return 0;
}

/* 0x800DA330: same instruction shape as Syphon Filter 3 (SCUS-94640) EGSMath_RotationMatrixOrthonormalizeYXZ at 0x80023AB0. Name aligned by demo SIPHON.MAP sha256 a53e94af (bracket), prototype SIPHON.MAP (bracket). */
int32_t EGSMath_RotationMatrixOrthonormalizeYXZ(void *matrix, void *result)
{
    int16_t *m = matrix;
    int16_t *out = result;
#ifdef SF_PS1_MATCHING
    extern void OuterProduct12_l(int32_t *a, int32_t *b, int32_t *r) __asm__("OuterProduct12");
#else
    void (*const OuterProduct12_l)(int32_t *a, int32_t *b, int32_t *r) = (void (*)(int32_t *a, int32_t *b, int32_t *r))OuterProduct12;
#endif
    int32_t c0[4];
    int32_t c1[4];
    int32_t c2[4];

    c0[0] = m[0];
    c0[1] = m[3];
    c0[2] = m[6];
    c1[0] = m[1];
    c1[1] = m[4];
    c1[2] = m[7];
    c2[0] = m[2];
    c2[1] = m[5];
    c2[2] = m[8];
    GTEMath_VectorNormal((uint32_t)(uintptr_t)c1, (uint32_t)(uintptr_t)c1);
    OuterProduct12_l(c0, c1, c2);
    GTEMath_VectorNormal((uint32_t)(uintptr_t)c2, (uint32_t)(uintptr_t)c2);
    OuterProduct12_l(c1, c2, c0);
    out[0] = c0[0];
    out[3] = c0[1];
    out[6] = c0[2];
    out[1] = c1[0];
    out[4] = c1[1];
    out[7] = c1[2];
    out[2] = c2[0];
    out[5] = c2[1];
    out[8] = c2[2];
#ifdef SF_PS1_MATCHING
    /* Retail finishes writing the matrix before clearing the return register. */
    __asm__("" ::: "memory", "$2");
#endif
    return 0;
}
