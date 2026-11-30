/* Minimal authored test runtime for MSVC's optimized fill loops. */
#include <stddef.h>

void *memset(void *destination, int value, size_t length);
#ifdef _MSC_VER
#pragma function(memset)
#endif

void *memset(void *destination, int value, size_t length)
{
    /* Volatile prevents the compiler from turning this helper into itself. */
    volatile unsigned char *cursor = (volatile unsigned char *)destination;
    while (length != 0) {
        *cursor++ = (unsigned char)value;
        --length;
    }
    return destination;
}
