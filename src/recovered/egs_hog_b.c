#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4018 4389) /* the SF1 header view keeps a signed count; comparisons are unsigned as compiled */
#endif

/* EGSHog name lookups (SIPHON.MAP), ported from the byte-exact SF2 reconstructions and
 * re-verified against SF1 retail. SfHogHeaderView20 is SF1's authored view of the HOG
 * header (count / entries / names / payload offsets). EGSHogGetIdByName keeps the SF2
 * empty register barrier for its v0 result (SF_REG/SF_ASM, PS1 only). */

int32_t EGSHogGetIdByName(SfHog *hog, const char *name)
{
    SfHogHeaderView20 *header;
    const uint8_t *names;
    uint32_t offset;
    int32_t index;
    register int32_t result SF_REG("$2");
    for (index = 0, offset = 0;
         index < (int32_t)((SfHogHeaderView20 *)(uintptr_t)hog->header)->count;
         ++index) {
        if (!strcmp(name, (const char *)(uintptr_t)(
                hog->header +
                ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names) + offset))
            break;
        names = (const uint8_t *)(uintptr_t)(
            hog->header + ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names);
        while (names[offset++]) {
        }
    }
    header = (SfHogHeaderView20 *)(uintptr_t)hog->header;
    result = index < (int32_t)header->count ? index : -1;
    SF_ASM("" : "=r"(result) : "0"(result));
    return result;
}

int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name)
{
    uint32_t offset;
    int32_t current;
    if (hog == 0 || hog->header == 0 || name == 0)
        return 1;
    if (index < 0 || index >= (int32_t)(
            (SfHogHeaderView20 *)(uintptr_t)hog->header)->count)
        return 14;
    for (current = 0, offset = 0; current < index; ++current) {
        while (((const uint8_t *)(uintptr_t)(
                hog->header +
                ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names))[offset++]) {
        }
    }
    *name = hog->header +
        ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names + offset;
    return 0;
}

int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size)
{
    const uint8_t *current = (const uint8_t *)header + header->prefix.names;
    uint32_t *offsets = (uint32_t *)(
        (const uint8_t *)header + header->prefix.entries);
    uint32_t index;
    for (index = 0; index < (uint32_t)header->prefix.count; ++index) {
        if (!strcmp(name, (const char *)current))
            break;
        while (*current++) {
        }
    }
    if (index >= (uint32_t)header->prefix.count)
        return 0;
    /* Outputs can alias the header or offset table. */
    *offset = header->prefix.payload + offsets[index];
    if (index == (uint32_t)(header->prefix.count - 1))
        *size = header->tail_size_word - offsets[index] - 2048;
    else
        *size = offsets[index + 1] - offsets[index];
    return 1;
}
