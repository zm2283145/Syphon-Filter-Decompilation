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

/* US 1.0 tests the generation before checking the slot limit. */
SfAddress SfTextLookupStringHandle(uint16_t handle)
{
    int32_t slot = (uint8_t)handle;
    int32_t generation = handle >> 8;
    SfAddress record = SF_TEXT_RECORD_BASE + 28 * slot;
    if (generation != SF_TEXT_BYTE(record + 21))
        return 0;
    return slot < 40 ? record : 0;
}

uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled)
{
#ifdef SF_PROTOTYPE_19981111
    uint32_t slot = (uint8_t)handle;
    SfAddress record;
    if (slot >= 50)
        record = 0;
    else
        record = SF_TEXT_RECORD_BASE + 28 * slot;
#else
    SfAddress record = SfTextLookupStringHandle(handle);
#endif
    if (record) {
        uint32_t flags;
        if (enabled)
            flags = SF_TEXT_BYTE(record + 20) | 4;
        else
            flags = SF_TEXT_BYTE(record + 20) & 0xfb;
        SF_TEXT_BYTE(record + 20) = (uint8_t)flags;
        return flags;
    }
    return enabled;
}

uint32_t TextSetStringSpeed(uint16_t handle, uint16_t speed)
{
    uint32_t previous;
#ifdef SF_PROTOTYPE_19981111
    uint32_t slot = (uint8_t)handle;
    SfAddress record;
    if (slot >= 50)
        record = 0;
    else
        record = SF_TEXT_RECORD_BASE + 28 * slot;
#else
    SfAddress record = SfTextLookupStringHandle(handle);
#endif
    previous = 0;
    if (record) {
        previous = SF_TEXT_HALF(record + 22);
        SF_TEXT_HALF(record + 22) = speed;
    }
    return previous;
}

uint32_t TextStringLength(uint16_t handle, int32_t include_chain)
{
    uint32_t length;
#ifdef SF_PROTOTYPE_19981111
    uint32_t slot = (uint8_t)handle;
    SfAddress record;
    if (slot >= 50)
        record = 0;
    else
        record = SF_TEXT_RECORD_BASE + 28 * slot;
#else
    SfAddress record = SfTextLookupStringHandle(handle);
#endif
#ifndef SF_PROTOTYPE_19981111
    length = 0;
#endif
    if (include_chain) {
#ifdef SF_PROTOTYPE_19981111
        length = 0;
#endif
        while (record) {
            length += SF_TEXT_HALF(record + 12);
            record = SF_TEXT_WORD(record + 24);
        }
    } else {
#if defined(SF_PROTOTYPE_19981111) && !defined(SF_PS1_MATCHING)
        /* The prototype reads physical RAM at 0xC for an invalid slot. */
        if (!record)
            record = 0x80000000u;
#endif
#ifndef SF_PROTOTYPE_19981111
        if (record)
#endif
            length = SF_TEXT_HALF(record + 12);
    }
    return length;
}
