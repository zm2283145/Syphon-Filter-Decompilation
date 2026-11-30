#ifndef SF_INTEGER_MATH_CONTEXT_H
#define SF_INTEGER_MATH_CONTEXT_H
#include <stdint.h>
/* Authored arithmetic context; no original declarations claimed. */
typedef signed long long SfLinearWide;
#define SF_LINEAR_PRODUCT(a,b) ((uint32_t)((SfLinearWide)(a)*(SfLinearWide)(b)))
#endif
