#include "sf/recovered.h"

uint32_t TextComputeChecksum(const uint8_t *text)
{
    uint32_t checksum;
    uint8_t character = *text;
    checksum = 0;
    while (character != 0) {
        checksum = character + checksum;
        ++text;
        character = *text;
    }
    return (uint8_t)checksum;
}
