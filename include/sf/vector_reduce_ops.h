#ifndef SF_VECTOR_REDUCTION_WORD_OPS_H
#define SF_VECTOR_REDUCTION_WORD_OPS_H
#include <stdint.h>
/* Authored32-bit word arithmetic; callers pass pure values and constant1/12.
 * Target GCC's signed shift is checked against SRA; native/port sign-fill is
 * expressed entirely with unsigned shifts, including the original MIN edge. */
#ifdef SF_PS1_MATCHING
#define SF_REDUCE_SRA(v,n) ((uint32_t)((int32_t)(v)>>(n)))
#else
#define SF_REDUCE_SRA(v,n) (((uint32_t)(v)>>(n))|((0u-((uint32_t)(v)>>31))<<(32u-(n))))
#endif
#endif
