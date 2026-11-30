#include "sf/recovered.h"

void EGSMiscMemset(uint32_t *destination, uint32_t reserved, uint32_t byte_count)
{
    uint32_t fill = 0xffffffffu;
    /* The observed routine ignores a1 and leaves trailing 1-3 bytes intact. */
    (void)reserved;
    while (byte_count >= 4u) {
        *destination = fill;
        byte_count -= 4u;
        ++destination;
    }
}
