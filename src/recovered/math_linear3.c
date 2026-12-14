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
