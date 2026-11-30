#include "sf/recovered.h"
#ifdef SF_PS1_MATCHING
int abs(int value);
#endif

/* The inspected callers ignore v0. These authored void declarations avoid
 * assigning meaning to incidental register contents on return. */
void sub_80019630(int32_t value, uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    if (abs(value) > 4096)
#else
    /* MIPS negation wraps for INT_MIN; signed C abs() is undefined there. */
    uint32_t magnitude = value < 0 ? 0u - (uint32_t)value : (uint32_t)value;
    if ((int32_t)magnitude > 4096)
#endif
        EGSMath_ValueModulus(value, 4096, &value);
    if (value > 2048)
        value = (int32_t)((uint32_t)value - 4096u);
    else if (value < -2048)
        value = (int32_t)((uint32_t)value + 4096u);
    *output = (uint32_t)value;
}

void sub_800196AC(int32_t position, int32_t orientation, uint32_t *output)
{
    int32_t difference = (int32_t)((uint32_t)position - (uint32_t)orientation);
    if (difference > 2048)
        *output = (uint32_t)position - 4096u;
    else if (difference < -2048)
        *output = (uint32_t)position + 4096u;
    else
        *output = (uint32_t)position;
}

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
