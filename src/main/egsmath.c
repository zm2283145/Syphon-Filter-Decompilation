/* SF1 unit: camera_scalar part 2 of 2 */
#include "sf/recovered.h"
#ifndef SF_PS1_MATCHING
#include <stdlib.h>
#endif

/* Original mapped symbol: EGSMath_ValueModulus. These pointer/int32 types
 * are authored ABI views; no original source declaration was available. */
int32_t EGSMath_ValueModulus(int32_t value, int32_t period, int32_t *output)
{
    int32_t current;
    *output = value;
    if (period == 0)
        return 1;
    if (value < 0)
        *output = (int32_t)((uint32_t)value + (uint32_t)period);
    else if (value >= period)
        *output = (int32_t)((uint32_t)value - (uint32_t)period);
    current = *output;
    if (current < 0 || current >= period) {
#ifndef SF_PS1_MATCHING
        /* Original DIV macro raises BREAK6 on this signed overflow. */
        if (current == (int32_t)0x80000000u && period == -1)
            abort();
#endif
        *output = current % period;
    }
    return 0;
}

/* SF1 unit: math_square_root */
#include "sf/recovered.h"

SF_API uint32_t EGSMathFIX_ValueSquareRoot(uint32_t value, uint32_t *result)
{
    *result = sf_math_square_root12_provider(value);
    return 0;
}

SF_API uint32_t EGSMathINT_ValueSquareRoot(uint32_t value, uint32_t *result)
{
    *result = sf_math_square_root0_provider(value);
    return 0;
}

/* SF1 unit: math_trig */
#include "sf/recovered.h"

SF_API uint32_t EGSMath_ValueArctan(uint32_t first, uint32_t second, uint32_t *result)
{
    *result = sf_math_arctan_provider(first, second);
    return 0;
}

SF_API uint32_t EGSMath_ValueSin(uint32_t value, uint32_t *result)
{
    *result = sf_math_sin_provider(value);
    return 0;
}

SF_API uint32_t EGSMath_ValueCos(uint32_t value, uint32_t *result)
{
    *result = sf_math_cos_provider(value);
    return 0;
}

/* SF1 unit: math_value_tan */
#include "sf/recovered.h"

int32_t EGSMath_ValueTan(int32_t value,int32_t *output)
{
    int32_t sine;
    uint32_t cosine;
    sine=sf_rsin(value);
    cosine=(uint32_t)sub_800EA474(value);
    if(cosine==0)
    {
        *output=0;
        return 7;
    }
    *output=sf_EGSMathFIXDiv(sine,cosine);
    return 0;
}

/* SF1 unit: position part 2 of 2 */
uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output)
{
    output[0] = input[0] << 12;
    output[1] = input[1] << 12;
    output[2] = input[2] << 12;
    return 0;
}

/* SF1 unit: vector_reductions */
#include "sf/recovered.h"
int32_t EGSMath_VectorFIXtoINT(const SfVector3 *input,SfVector3 *output)
{
    uint32_t value=SF_REDUCE_READ(input,0);
    SF_REDUCE_WRITE(output,0,(int32_t)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12));
    value=SF_REDUCE_READ(input,1);
    SF_REDUCE_WRITE(output,1,(int32_t)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12));
    value=SF_REDUCE_READ(input,2);
    SF_REDUCE_WRITE(output,2,(int32_t)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12));
    return 0;
}
int32_t EGSMath_VectorHalf(const SfVector3 *input,SfVector3 *output)
{
    uint32_t value=SF_REDUCE_READ(input,0);
    SF_REDUCE_WRITE(output,0,(int32_t)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1));
    value=SF_REDUCE_READ(input,1);
    SF_REDUCE_WRITE(output,1,(int32_t)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1));
    value=SF_REDUCE_READ(input,2);
    SF_REDUCE_WRITE(output,2,(int32_t)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1));
    return 0;
}

/* SF1 unit: egs_math_b part 4 of 4 */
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
/* SF1 unit: egs_ports_b part 6 of 10 */
int32_t EGSMathINT_VectorScaleToLength(const int32_t *in, int32_t length, int32_t *out)
{
    int32_t modulus;
    int32_t m;

    EGSMath_VectorModulus((void *)in, &modulus);
    m = modulus;
    if (m == 0) {
        return 7;
    }
    out[0] = in[0] * length / m;
    out[1] = in[1] * length / m;
    out[2] = in[2] * length / m;
    return 0;
}

int32_t iEGSFrameUpdateHierarchyAbove(SfHierFrame *frame)
{
    SfHierNode *node;
    SfHierFrame *parent;
    SfHierFrame *child;
    int32_t result;

    if (frame == 0) {
        return 24;
    }
    node = frame->node;
    if (node == 0) {
        return 43;
    }
    parent = node->parent;
    if (parent != 0) {
        result = iEGSFrameUpdateHierarchyAbove(parent);
        if (result != 0) {
            return result;
        }
        if (frame->node->dirty == 1) {
            CompMatrixLV((SfMatrix32 *)parent, (const SfFrame *)frame->node, (SfMatrix32 *)frame);
        }
    } else if (node->dirty == 1) {
        frame->matrix = node->matrix;
    }
    frame->node->dirty = 0;
    child = frame->node->first_child;
    while (child != 0) {
        if (child->node == 0) {
            return 43;
        }
        child->node->dirty = 1;
        child = child->node->next_sibling;
    }
    return 0;
}


/* SF1 unit: egs_math_b part 1 of 4 */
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


/* SF1 unit: egs_frame_b part 6 of 24 */
int32_t EGSMath_VectorScaleByPowerOf2(const int32_t *input, int32_t shift, int32_t *output)
{
    output[0] = input[0] << shift;
    output[1] = input[1] << shift;
    output[2] = input[2] << shift;
    return 0;
}


/* SF1 unit: egs_frame_b part 12 of 24 */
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


/* SF1 unit: claude_main_r5 part 12 of 17 */
/* 0x800D9C90: EGSMathFIX_VectorScaleForMultiplication (prototype MAP name EGSMathFIX_VectorScaleForMultiplication, shape 1.000; UnfilteredSyphon egsmath.c). Rescales a vector by its largest absolute component so products fit: <<8 up to 0x1000, <<2 up to 0x40000, >>4 up to 0x1000000, else >>11. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSMathFIX_VectorScaleForMultiplication(int32_t *inPtr, int32_t *outPtr)
{
    typedef struct SfVsVec {
        int32_t vx, vy, vz, pad;
    } SfVsVec;
#define in ((SfVsVec *)inPtr)
#define out ((SfVsVec *)outPtr)
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    int32_t ax, ay, az, max;

    ax = ABS(in->vx);
    ay = ABS(in->vy);
    az = ABS(in->vz);
    max = MAX(ax, MAX(ay, az));
    if (max <= 0x1000) {
        out->vx = in->vx << 8;
        out->vy = in->vy << 8;
        out->vz = in->vz << 8;
    } else if (max <= 0x40000) {
        out->vx = in->vx << 2;
        out->vy = in->vy << 2;
        out->vz = in->vz << 2;
    } else if (max <= 0x1000000) {
        out->vx = in->vx >> 4;
        out->vy = in->vy >> 4;
        out->vz = in->vz >> 4;
    } else {
        out->vx = in->vx >> 11;
        out->vy = in->vy >> 11;
        out->vz = in->vz >> 11;
    }
    return 0;
#undef in
#undef out
#undef ABS
#undef MAX
}
#endif


/* SF1 unit: math */
#include "sf/recovered.h"

int32_t EGSMath_VectorNegate(const SfVector3 *source, SfVector3 *output)
{
    /* Unsigned storage gives the R3000's defined wraparound at INT_MIN.
     * Keep reads/writes sequential for partially overlapping vectors. */
#ifdef SF_PS1_MATCHING
    output->word[0] = 0u - source->word[0];
    output->word[1] = 0u - source->word[1];
    output->word[2] = 0u - source->word[2];
#else
    const volatile uint32_t *input = source->word;
    volatile uint32_t *destination = output->word;
    destination[0] = 0u - input[0];
    destination[1] = 0u - input[1];
    destination[2] = 0u - input[2];
#endif
    return 0;
}

/* SF1 unit: egs_frame_b part 19 of 24 */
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


/* SF1 unit: egs_shape_ports part 3 of 3 */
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
#define OuterProduct12_l(a, b, r) OuterProduct12((a), (b), (r))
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

/* SF1 unit: vector_components */
#include "sf/recovered.h"

int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input,int32_t *output)
{
    int32_t squared[2];
#ifdef SF_PS1_MATCHING
    int32_t first=EGSMathFIXMul((int32_t)input->word[0],(int32_t)input->word[0]);
    int32_t z=(int32_t)input->word[2];
    squared[0]=first;
    squared[1]=EGSMathFIXMul(z,z);
    *output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#else
    int32_t x=(int32_t)((const volatile uint32_t *)input->word)[0];
    int32_t z;
    squared[0]=EGSMathFIXMul(x,x);
    z=(int32_t)((const volatile uint32_t *)input->word)[2];
    squared[1]=EGSMathFIXMul(z,z);
    *(volatile int32_t *)output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#endif
    return 0;
}

int32_t EGSMathINT_VectorGetXZComponent(SfOffset4 *input,int32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=SquareRoot0((int32_t)((uint32_t)((SfVectorProduct64)(int32_t)input->word[0]*(int32_t)input->word[0])+
                                (uint32_t)((SfVectorProduct64)(int32_t)input->word[2]*(int32_t)input->word[2])));
#else
    uint32_t x=((const volatile uint32_t *)input->word)[0];
    uint32_t z=((const volatile uint32_t *)input->word)[2];
    *(volatile int32_t *)output=SquareRoot0((int32_t)(x*x+z*z));
#endif
    return 0;
}

int32_t EGSMathFIX_VectorGetXYComponent(SfOffset4 *input,int32_t *output)
{
    int32_t squared[2];
#ifdef SF_PS1_MATCHING
    int32_t first=EGSMathFIXMul((int32_t)input->word[0],(int32_t)input->word[0]);
    int32_t y=(int32_t)input->word[1];
    squared[0]=first;
    squared[1]=EGSMathFIXMul(y,y);
    *output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#else
    int32_t x=(int32_t)((const volatile uint32_t *)input->word)[0];
    int32_t y;
    squared[0]=EGSMathFIXMul(x,x);
    y=(int32_t)((const volatile uint32_t *)input->word)[1];
    squared[1]=EGSMathFIXMul(y,y);
    *(volatile int32_t *)output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#endif
    return 0;
}

int32_t EGSMathFIX_VectorGetYZComponent(SfOffset4 *input,int32_t *output)
{
    int32_t squared[2];
#ifdef SF_PS1_MATCHING
    int32_t first=EGSMathFIXMul((int32_t)input->word[1],(int32_t)input->word[1]);
    int32_t z=(int32_t)input->word[2];
    squared[0]=first;
    squared[1]=EGSMathFIXMul(z,z);
    *output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#else
    int32_t y=(int32_t)((const volatile uint32_t *)input->word)[1];
    int32_t z;
    squared[0]=EGSMathFIXMul(y,y);
    z=(int32_t)((const volatile uint32_t *)input->word)[2];
    squared[1]=EGSMathFIXMul(z,z);
    *(volatile int32_t *)output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#endif
    return 0;
}

int32_t EGSMathINT_VectorGetXYComponent(SfOffset4 *input,int32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=SquareRoot0((int32_t)((uint32_t)((SfVectorProduct64)(int32_t)input->word[0]*(int32_t)input->word[0])+
                                (uint32_t)((SfVectorProduct64)(int32_t)input->word[1]*(int32_t)input->word[1])));
#else
    uint32_t x=((const volatile uint32_t *)input->word)[0];
    uint32_t y=((const volatile uint32_t *)input->word)[1];
    *(volatile int32_t *)output=SquareRoot0((int32_t)(x*x+y*y));
#endif
    return 0;
}

int32_t EGSMathINT_VectorGetYZComponent(SfOffset4 *input,int32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=SquareRoot0((int32_t)((uint32_t)((SfVectorProduct64)(int32_t)input->word[1]*(int32_t)input->word[1])+
                                (uint32_t)((SfVectorProduct64)(int32_t)input->word[2]*(int32_t)input->word[2])));
#else
    uint32_t y=((const volatile uint32_t *)input->word)[1];
    uint32_t z=((const volatile uint32_t *)input->word)[2];
    *(volatile int32_t *)output=SquareRoot0((int32_t)(y*y+z*z));
#endif
    return 0;
}

/* SF1 unit: integer_linear */
#include "sf/recovered.h"
int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value,uint32_t *output)
{
    value=(int32_t)(value<0?-(SfLinearWide)value:(SfLinearWide)value);
    if(value<=0x4000)SF_LINEAR_WRITE(output,0,0u);
    else if(value<=0x40000)SF_LINEAR_WRITE(output,0,4u);
    else if(value<=0x400000)SF_LINEAR_WRITE(output,0,8u);
    else if(value<=0x4000000)SF_LINEAR_WRITE(output,0,12u);
    else SF_LINEAR_WRITE(output,0,17u);
    return 0;
}

int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input,uint32_t *output)
{
    int32_t a=SF_LINEAR_READ(input,0),b=SF_LINEAR_READ(input,1),c=SF_LINEAR_READ(input,2);
    int32_t d=SF_LINEAR_READ(input,3),e=SF_LINEAR_READ(input,4),f=SF_LINEAR_READ(input,5);
    uint32_t determinant=SF_LINEAR_PRODUCT(b,d)-SF_LINEAR_PRODUCT(e,a);
    SF_LINEAR_WRITE(output,2,determinant);
    SF_LINEAR_WRITE(output,0,determinant);
    SF_LINEAR_WRITE(output,1,SF_LINEAR_PRODUCT(f,b)-SF_LINEAR_PRODUCT(c,e));
    SF_LINEAR_WRITE(output,3,SF_LINEAR_PRODUCT(c,d)-SF_LINEAR_PRODUCT(f,a));
    return SF_LINEAR_READ(output,0)==0;
}

/* SF1 unit: math_linear3 */
#include "sf/recovered.h"

uint32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const uint32_t *records, uint32_t forwarded_word)
{
    uint32_t coefficients[12];
    int32_t index;
    for (index = 0; index < 4; index++)
    {
        coefficients[index] = records[4 * index];
        coefficients[index + 4] = records[4 * index + 1];
        coefficients[index + 8] = records[4 * index + 2];
    }
    return sf_math_linear3_provider(coefficients, forwarded_word);
}

#ifdef SF_PS1_MATCHING
/* US 0x800DA628. Retail pivot search and signed rescaling from game_batch149.c;
 * elimination adapted from MrSapps/UnfilteredSyphon (8950f27), egsmath.c.
 * FORCED: spelled_arithmetic - conditional wrap instead of modulo three. */
uint32_t sf_math_linear3_provider(uint32_t *coefficients, uint32_t forwarded_word)
{
#define COEFF(r, c) coefficients[4 * (r) + (c)]
#define MAG(x) ((x) >= 0 ? (x) : (int32_t)(0u - (x)))
#define LARGER(a, b) ((a) < (b) ? (b) : (a))
#define RESCALE(x) ((x) >= 0 ? (x) >> shift : (int32_t)(0u - (uint32_t)((int32_t)(0u - (x)) >> shift)))
    uint32_t *out = (uint32_t *)(uintptr_t)forwarded_word;
    int32_t row, permutation, i0, i1, i2;
    uint32_t shift;
    int32_t e1, e2, e3, f1, f2, f3, g1, g2, z, y, w;

    /* Keep the last permutation if none has a nonzero diagonal. */
    for (row = 0; row < 3; ++row) {
        for (permutation = 0; permutation < 2; ++permutation) {
            i0 = row;
            if (permutation == 0) {
                i1 = row + 1 < 3 ? row + 1 : 0;
                i2 = i1 + 1 < 3 ? i1 + 1 : 0;
            } else {
                i2 = row + 1 < 3 ? row + 1 : 0;
                i1 = i2 + 1 < 3 ? i2 + 1 : 0;
            }
            if (COEFF(i0, 0) && COEFF(i1, 1) && COEFF(i2, 2))
                break;
        }
        if (COEFF(i0, 0) && COEFF(i1, 1) && COEFF(i2, 2))
            break;
    }
    e1 = COEFF(i0, 1) * COEFF(i1, 0) - COEFF(i0, 0) * COEFF(i1, 1);
    e2 = COEFF(i0, 2) * COEFF(i1, 0) - COEFF(i0, 0) * COEFF(i1, 2);
    e3 = COEFF(i0, 3) * COEFF(i1, 0) - COEFF(i0, 0) * COEFF(i1, 3);
    f1 = COEFF(i0, 1) * COEFF(i2, 0) - COEFF(i0, 0) * COEFF(i2, 1);
    f2 = COEFF(i0, 2) * COEFF(i2, 0) - COEFF(i0, 0) * COEFF(i2, 2);
    f3 = COEFF(i0, 3) * COEFF(i2, 0) - COEFF(i0, 0) * COEFF(i2, 3);
    EGSMathINT_ValueGetScaleForMultiplication(
        LARGER(MAG(e1), LARGER(MAG(e2), LARGER(MAG(e3), LARGER(MAG(f1), LARGER(MAG(f2), MAG(f3)))))),
        &shift);
    if (shift != 0) {
        e1 = RESCALE(e1);
        e2 = RESCALE(e2);
        e3 = RESCALE(e3);
        f1 = RESCALE(f1);
        f2 = RESCALE(f2);
        f3 = RESCALE(f3);
    }
    g1 = (uint32_t)e2 * f1 - (uint32_t)e1 * f2;
    g2 = (uint32_t)e3 * f1 - (uint32_t)e1 * f3;
    EGSMathINT_ValueGetScaleForMultiplication(LARGER(MAG(g1), MAG(g2)), &shift);
    if (shift != 0) {
        g1 = RESCALE(g1);
        g2 = RESCALE(g2);
    }
    z = (uint32_t)e1 * g1;
    y = (uint32_t)e3 * g1 - (uint32_t)e2 * g2;
    w = (uint32_t)e1 * g2;
    EGSMathINT_ValueGetScaleForMultiplication(LARGER(MAG(z), LARGER(MAG(y), MAG(w))), &shift);
    if (shift != 0) {
        z = RESCALE(z);
        y = RESCALE(y);
        w = RESCALE(w);
    }
    out[0] = COEFF(i0, 0) * z;
    out[1] = COEFF(i0, 3) * z - COEFF(i0, 2) * w - COEFF(i0, 1) * y;
    out[2] = z;
    out[3] = y;
    out[4] = g1;
    out[5] = g2;
    if (out[0] == 0 || out[2] == 0 || out[4] == 0)
        return 1;
    return 0;
#undef RESCALE
#undef LARGER
#undef MAG
#undef COEFF
}
#endif

/* SF1 unit: claude_main_r5 part 9 of 17 */
/* 0x800DB244: EGSMathINT_SolveLinear2VectorEquationForParameters (prototype MAP name EGSMathINT_SolveLinear2VectorEquationForParameters; ported from the SF2 claude/sf2-match-main twin with SF1 retail's nested MAX). Solves v2 = s*v0 + t*v1: takes the cross product of the first two vectors, drops the coordinate of its largest absolute component and passes the remaining two rows to EGSMathINT_Solve2LinearEquationsIn2Unknowns. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *input, uint32_t *output)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    int32_t n[4];
    int32_t c[2][3];
    int32_t i;
    int32_t m;

    OuterProduct0(input, input + 4, n);
    n[0] = ABS(n[0]);
    n[1] = ABS(n[1]);
    n[2] = ABS(n[2]);
    m = MAX(n[0], MAX(n[1], n[2]));
    if (m == n[2]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4];
            c[1][i] = input[i * 4 + 1];
        }
    } else if (m == n[0]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 1];
            c[1][i] = input[i * 4 + 2];
        }
    } else {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 2];
            c[1][i] = input[i * 4];
        }
    }
    return EGSMathINT_Solve2LinearEquationsIn2Unknowns(&c[0][0], output);
#undef ABS
#undef MAX
}
#endif


